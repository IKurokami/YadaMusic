// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "models/track.h"
#include <optional>
#include <unordered_set>

namespace pm {
// Id identifies a song in the local library. A room key identifies one
// occurrence, including two copies requested by different people.
struct RoomQueue {
private:
    // All occurrences credited to one person share an immutable name.
    // References survive rehashes. Entries never outlive their own ledger.
    std::unordered_set<Str> names;
    View credit(View name){return *names.emplace(name).first;}
public:
    RoomQueue()=default;
    RoomQueue(RoomQueue&&)=default;
    RoomQueue& operator=(RoomQueue&&)=default;
    struct Entry {
        Id track{};
        unsigned key{};
        View addedBy,editedBy;
    };
    std::vector<Entry> rows;
    unsigned serial{};
    void insert(size_t index,const Ids& songs,View actor){
        if(index>rows.size()||songs.empty())return;
        auto name=credit(actor);
        rows.insert(rows.begin()+index,songs.size(),Entry{});
        for(auto id:songs)rows[index++]={id,++serial,name};
    }
    std::optional<size_t> find(unsigned key)const{
        if(!key)return {};
        if(key<=rows.size()&&rows[key-1].key==key)return key-1;
        auto it=std::ranges::find(rows,key,&Entry::key);
        if(it==rows.end())return {};
        return size_t(it-rows.begin());
    }
    // Reconcile bulk edits (shuffle, radio extension, removing a library
    // file). Pair duplicate occurrences in order, just like originalAt().
    bool sync(const Ids& list,View owner){
        size_t prefix=0;
        while(prefix<list.size()&&prefix<rows.size()&&list[prefix]==rows[prefix].track)++prefix;
        if(prefix==rows.size()&&prefix==list.size())return false;
        if(prefix==list.size()){rows.resize(prefix);return true;}
        auto name=credit(owner);
        if(prefix==rows.size()){
            rows.reserve(list.size());
            for(size_t i=prefix;i<list.size();++i)rows.push_back({list[i],++serial,name});
            return true;
        }
        // Link equal IDs in one contiguous array. Neither the unchanged
        // history nor a vector allocation per song belongs in a shuffle.
        std::unordered_map<Id,size_t> first;
        first.reserve(rows.size()-prefix);
        std::vector<size_t> next(rows.size()-prefix);
        for(size_t i=rows.size();i-->prefix;){
            auto it=first.try_emplace(rows[i].track,SIZE_MAX).first;
            next[i-prefix]=std::exchange(it->second,i);
        }
        std::vector<Entry> result;
        result.reserve(list.size());
        result.insert(result.end(),rows.begin(),rows.begin()+prefix);
        for(size_t i=prefix;i<list.size();++i){
            auto it=first.find(list[i]);
            if(it==first.end()||it->second==SIZE_MAX)result.push_back({list[i],++serial,name});
            else{
                result.push_back(rows[it->second]);
                it->second=next[it->second-prefix];
            }
        }
        rows.swap(result);
        return true;
    }
    // Single edits are exact, including when the sequence of track IDs
    // does not change at all. Caller supplies the post-edit queue.
    bool edit(const Ids& list,int from,int to,View actor){
        if(from==to||from>=int(rows.size())||to>=int(list.size()))return false;
        if(list.size()+size_t(from>=0)!=rows.size()+size_t(to>=0))return false;
        if(from<0&&to<0)return false;
        if(to<0)rows.erase(rows.begin()+from);
        else if(from<0)rows.insert(rows.begin()+to,Entry{list[to],++serial,credit(actor)});
        else{
            // Adjacent moves touch exactly two entries, including at
            // the front of a queue with tens of thousands of songs.
            auto begin=rows.begin();
            if(from<to)std::rotate(begin+from,begin+from+1,begin+to+1);
            else std::rotate(begin+to,begin+from,begin+from+1);
            rows[to].editedBy=credit(actor);
        }
        return true;
    }
};
}
