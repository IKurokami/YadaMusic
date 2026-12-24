#pragma once
// SPDX-License-Identifier: GPL-3.0-only
// Queue order and radio extension adapted from ytm-rs src/ui/queue.rs.
#include "models/shuffle.h"
#include <unordered_set>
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
        cursor=*target;return true;
    }
    void reset(Ids entries,size_t selected,bool random,std::mt19937& rng){
        auto previous=cursor<queue.size()?queue[cursor]:0;
        queue=std::move(entries);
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
            original=queue;shuffled=true;
            shuffleSongs(queue,cursor+1,rng,lookup);return;
        }
        auto index=originalAt(cursor);
        if(index<original.size()){queue.swap(original);cursor=index;}
        edited();
    }
    void edited(){original.clear();shuffled=false;}
    // Commit a station change only if at least one new track can play.
    // Freeze the actual playback history, including under shuffle.
    size_t tuneRadio(const Ids& incoming,std::mt19937& rng,Id seed){
        if(cursor>=queue.size())return 0;
        PlaybackQueue next{lookup};
        next.queue.assign(queue.begin(),queue.begin()+cursor+1);
        next.shuffled=shuffled;
        if(shuffled)next.original=next.queue;
        auto count=next.appendRadio(incoming,rng,2500,seed);
        if(count){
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
        if(shuffled)shuffleSongs(queue,start,rng,lookup);
        return queue.size()-start;
    }
    // Insert the whole selection in its displayed order. The playing
    // occurrence is the anchor in both the live and unshuffled queue.
    size_t insertRange(std::span<const Id> entries,bool immediately){
        auto offset=immediately&&!queue.empty()?cursor+1:queue.size();
        if(entries.empty())return offset;
        if(shuffled){
            auto index=immediately?originalAt(cursor):original.size();
            original.insert(original.begin()+std::min(index+1,original.size()),entries.begin(),entries.end());
        }
        queue.insert(queue.begin()+offset,entries.begin(),entries.end());
        return offset;
    }
    void insert(Id id,bool immediately){
        if(id)insertRange({&id,1},immediately);
    }
    bool erase(size_t index){
        if(index>=queue.size())return false;
        auto removedCurrent=index==cursor;
        if(shuffled){
            auto pos=originalAt(index);
            if(pos<original.size())original.erase(original.begin()+pos);
        }
        queue.erase(queue.begin()+index);
        if(cursor>index)--cursor;
        if(cursor==queue.size()&&cursor)--cursor;
        if(queue.empty())edited();
        return removedCurrent;
    }
    bool move(size_t from,size_t to){
        if(!moveEntry(queue,from,to))return false;
        cursor=movedIndex(cursor,from,to);
        return true;
    }
    std::optional<size_t> nextPosition(size_t from)const{
        if(from>=queue.size()||cursor>=queue.size()||from==cursor)return {};
        // Removing a history entry also shifts the playing occurrence.
        return from<cursor?cursor:cursor+1;
    }
};
}
