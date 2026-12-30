#pragma once
// SPDX-License-Identifier: GPL-3.0-only
// Queue order and radio extension adapted from ytm-rs src/ui/queue.rs.
#include "models/shuffle.h"
#include <unordered_set>
#include <unordered_map>
#include <optional>
#include <random>
#include <span>

namespace pm {
// Compact an unindexed or stale list once, tracking the selected occurrence
// by position. Finding its ID afterwards could jump to an earlier duplicate.
inline size_t filterPlayable(Ids& order,size_t selected,auto available){
    size_t kept=0,cursor=SIZE_MAX;
    for(size_t i=0;i<order.size();++i){
        if(!available(order[i]))continue;
        // If a batch's first recording disappeared, start with the next
        // playable row. At the end of the list, fall back to the last one.
        if(i>=selected&&cursor==SIZE_MAX)cursor=kept;
        if(kept!=i)order[kept]=order[i];
        ++kept;
    }
    order.resize(kept);
    return kept?std::min(cursor,kept-1):0;
}
inline bool moveEntry(Ids& list,size_t from,size_t to){
    if(from>=list.size()||to>=list.size()||from==to)return false;
    if(from<to)std::rotate(list.begin()+from,list.begin()+from+1,list.begin()+to+1);
    else std::rotate(list.begin()+to,list.begin()+from,list.begin()+from+1);
    return true;
}
// Visible indices are storage indices for complete playlists. With missing
// files, count only available occurrences up to the later endpoint.
inline bool movePlaylistEntry(Ids& list,const Ids& visible,size_t from,size_t to,auto available){
    if(from>=visible.size()||to>=visible.size()||from==to||list.size()<visible.size())return false;
    size_t source=from,target=to;
    if(list.size()!=visible.size()){
        source=target=list.size();
        for(size_t i=0,row=0;i<list.size();++i)if(available(list[i])){
            if(row==from)source=i;
            if(row==to)target=i;
            if(row++==std::max(from,to))break;
        }
        if(source==list.size()||target==list.size())return false;
    }
    if(list[source]!=visible[from]||list[target]!=visible[to])return false;
    return moveEntry(list,source,target);
}
inline size_t movedIndex(size_t i,size_t from,size_t to){
    if(i==from)return to;
    if(from<i&&i<=to)return i-1;
    if(to<=i&&i<from)return i+1;
    return i;
}
// A queue position identifies an occurrence. Two adjacent entries may have the
// same song ID, including after shuffle, a radio append, or a repeat.
struct PlaybackQueue {
    TrackLookup lookup;
    Ids queue,original;
    size_t cursor{};
    bool shuffled{};
    int repeat{}; // off, all, one
    // Keep one contiguous order for gapless playback, history and room
    // occurrence keys. Only [cursor+1, sourceStart()) was queued by hand.
    // Once it drains, advancing the cursor consumes one source row at a time.
    size_t manualEnd{};
    // A cursor change keeps the order. A new occurrence, a move or a
    // replacement invalidates the preview without a full per-frame scan.
    uint64_t orderVersion{};
    size_t sourceStart()const{
        return cursor<queue.size()?std::clamp(manualEnd,cursor+1,queue.size()):queue.size();
    }
    size_t pending()const{return cursor<queue.size()?sourceStart()-cursor-1:0;}
    void select(size_t index){
        if(index>=manualEnd||(index<cursor&&!pending()))manualEnd=0;
        cursor=index;
    }

    std::optional<size_t> next()const{
        if(queue.empty()||cursor>=queue.size())return {};
        if(repeat==2)return cursor;
        if(cursor+1<queue.size())return cursor+1;
        if(repeat==1)return 0;
        return {};
    }
    bool advance(Id expected){
        auto target=next();
        if(!target||queue[*target]!=expected)return false;
        select(*target);return true;
    }
    void reset(Ids entries,size_t selected,bool random,std::mt19937& rng){
        auto previous=cursor<queue.size()?queue[cursor]:0;
        queue=std::move(entries);
        manualEnd=0;
        cursor=queue.empty()?0:std::min(selected,queue.size()-1);
        edited();
        if(random&&!queue.empty()){
            original=queue;shuffled=true;
            shuffleSongs(queue,0,rng,lookup,previous);cursor=0;
        }
    }
    size_t originalAt(size_t index)const{
        if(index>=queue.size())return original.size();
        auto id=queue[index];
        auto ordinal=std::count(queue.begin(),queue.begin()+index,id);
        for(size_t i=0;i<original.size();++i)
            if(original[i]==id&&ordinal--==0)return i;
        return original.size();
    }
    void toggle(std::mt19937& rng){
        if(queue.empty()||cursor>=queue.size())return;
        if(!shuffled){
            ++orderVersion;
            original=queue;shuffled=true;
            shuffleSongs(queue,sourceStart(),rng,lookup);return;
        }
        auto index=originalAt(cursor);
        if(index<original.size()){
            auto queued=pending();
            auto next=queue.begin()+cursor+1;
            if(queued&&(index+1+queued>original.size()||
                    !std::equal(next,next+queued,original.begin()+index+1))){
                // A drag or Deck A load during shuffle can change which
                // occurrences belong to the pending block. Keep their order.
                std::unordered_map<Id,size_t> remove;
                for(auto it=next;it!=next+queued;++it)++remove[*it];
                // Prefer unplayed copies of a duplicated recording. Only
                // draw from history when the user moved one from there.
                auto missing=queued;
                auto take=[&](Id id){
                    auto it=remove.find(id);
                    if(it==remove.end()||!it->second)return false;
                    --it->second;--missing;return true;
                };
                auto end=std::remove_if(original.begin()+index+1,original.end(),take);
                original.erase(end,original.end());
                if(missing){
                    auto playing=original.begin()+index;
                    auto last=std::remove_if(original.begin(),playing,take);
                    index=size_t(last-original.begin());
                    original.erase(last,playing);
                }
                original.insert(original.begin()+index+1,next,next+queued);
            }
            queue.swap(original);cursor=index;
            manualEnd=queued?std::min(queue.size(),cursor+1+queued):0;
        }
        edited();
    }
    void edited(){++orderVersion;original.clear();shuffled=false;}
    // A single new seed plays now. Keep the played occurrences and the
    // manual FIFO, even if the new pick has the same ID as one of them.
    size_t pickSeed(Id id){
        const auto at=std::min(cursor+1,queue.size());
        ++orderVersion;
        queue.resize(sourceStart());
        queue.insert(queue.begin()+at,id);
        manualEnd=queue.size();
        if(shuffled)original=queue;
        return at;
    }
    // Commit a station change only if at least one new track can play.
    // Freeze the actual playback history, including under shuffle.
    size_t tuneRadio(const Ids& incoming,std::mt19937& rng,Id seed){
        if(cursor>=queue.size())return 0;
        PlaybackQueue next{lookup};
        next.queue.assign(queue.begin(),queue.begin()+sourceStart());
        next.shuffled=shuffled;
        if(shuffled)next.original=next.queue;
        auto count=next.appendRadio(incoming,rng,next.queue.size()+2500,seed);
        if(count){
            ++orderVersion;
            queue.swap(next.queue);
            original.swap(next.original);
        }
        return count;
    }
    size_t appendRadio(const Ids& incoming,std::mt19937& rng,size_t limit=2500,Id seed=0){
        const auto start=queue.size();
        std::unordered_set<Id> seen(queue.begin(),queue.end());
        if(seed)seen.insert(seed);
        for(auto id:incoming){
            if(queue.size()>=limit)break;
            if(!id||!seen.insert(id).second)continue;
            queue.push_back(id);
            if(shuffled)original.push_back(id);
        }
        if(queue.size()!=start)++orderVersion;
        if(shuffled)shuffleSongs(queue,start,rng,lookup);
        return queue.size()-start;
    }
    // Play next goes before the pending selection. Add to queue is FIFO.
    // Only source extensions belong at the absolute tail, after autoplay.
    size_t insertRange(std::span<const Id> entries,bool immediately,bool atEnd=false){
        auto offset=atEnd?queue.size():immediately&&!queue.empty()?cursor+1:sourceStart();
        if(entries.empty())return offset;
        if(shuffled){
            auto index=atEnd?original.size():originalAt(cursor)+1+(immediately?0:pending());
            original.insert(original.begin()+std::min(index,original.size()),entries.begin(),entries.end());
        }
        if(!atEnd)manualEnd=sourceStart()+entries.size();
        ++orderVersion;
        queue.insert(queue.begin()+offset,entries.begin(),entries.end());
        return offset;
    }
    size_t insert(Id id,bool immediately,bool atEnd=false){
        return id?insertRange({&id,1},immediately,atEnd):queue.size();
    }
    bool erase(size_t index){
        if(index>=queue.size())return false;
        auto removedCurrent=index==cursor;
        if(shuffled){
            auto pos=originalAt(index);
            if(pos<original.size())original.erase(original.begin()+pos);
        }
        if(index<manualEnd)--manualEnd;
        ++orderVersion;
        queue.erase(queue.begin()+index);
        if(cursor>index)--cursor;
        if(cursor==queue.size()&&cursor)--cursor;
        if(queue.empty())edited();
        return removedCurrent;
    }
    template<class Predicate> void eraseTracks(Predicate drop){
        auto remaining=[&](size_t end){
            end=std::min(end,queue.size());
            return end-std::count_if(queue.begin(),queue.begin()+end,drop);
        };
        cursor=remaining(cursor);manualEnd=remaining(manualEnd);
        std::erase_if(original,drop);
        if(std::erase_if(queue,drop))++orderVersion;
        cursor=queue.empty()?0:std::min(cursor,queue.size()-1);
        if(queue.empty())edited();
    }
    void eraseTrack(Id id){eraseTracks([id](Id value){return id==value;});}
    bool move(size_t from,size_t to){
        auto split=sourceStart();
        bool movingCurrent=from==cursor&&!pending();
        if(!moveEntry(queue,from,to))return false;
        ++orderVersion;
        if(from<split&&to>=split)--split;
        else if(from>=split&&to<=split)++split;
        cursor=movedIndex(cursor,from,to);
        manualEnd=!movingCurrent&&split>cursor+1?split:0;
        return true;
    }
    std::optional<size_t> nextPosition(size_t from)const{
        if(from>=queue.size()||cursor>=queue.size()||from==cursor)return {};
        // Removing a history entry also shifts the playing occurrence.
        return from<cursor?cursor:cursor+1;
    }
};
}
