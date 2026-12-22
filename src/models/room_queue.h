// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "models/track.h"
#include <optional>

namespace pm {
// Id identifies a song in the local library. A room key identifies one
// occurrence, including two copies requested by different people.
struct RoomQueue {
    struct Entry {
        Id track{};
        unsigned key{};
        Str addedBy,editedBy;
    };
    std::vector<Entry> rows;
    unsigned serial{};
    void insert(size_t index,const Ids& songs,View actor){
        if(index>rows.size())return;
        std::vector<Entry> added;
        added.reserve(songs.size());
        for(auto id:songs)added.push_back({id,++serial,Str(actor)});
        rows.insert(rows.begin()+index,std::make_move_iterator(added.begin()),std::make_move_iterator(added.end()));
    }
    std::optional<size_t> find(unsigned key)const{
        auto it=std::ranges::find(rows,key,&Entry::key);
        if(it==rows.end())return {};
        return size_t(it-rows.begin());
    }
    // Reconcile bulk edits (shuffle, radio extension, removing a library
    // file). Pair duplicate occurrences in order, just like originalAt().
    bool sync(const Ids& list,View owner){
        if(std::ranges::equal(list,rows,{},{},&Entry::track))return false;
        auto before=std::exchange(rows,{});
        std::unordered_map<Id,std::vector<size_t>> indices;
        for(size_t i=before.size();i>0;--i)indices[before[i-1].track].push_back(i-1);
        rows.reserve(list.size());
        for(auto id:list){
            auto it=indices.find(id);
            if(it==indices.end()||it->second.empty())rows.push_back({id,++serial,Str(owner)});
            else{
                rows.push_back(std::move(before[it->second.back()]));
                it->second.pop_back();
            }
        }
        return true;
    }
    // Single edits are exact, including when the sequence of track IDs
    // does not change at all. Caller supplies the post-edit queue.
    bool edit(const Ids& list,int from,int to,View actor){
        if(from==to||from>=int(rows.size())||to>=int(list.size()))return false;
        if(list.size()+size_t(from>=0)!=rows.size()+size_t(to>=0))return false;
        Entry entry;
        if(from>=0){
            entry=std::move(rows[from]);rows.erase(rows.begin()+from);
            entry.editedBy=actor;
        }else if(to>=0)entry={list[to],++serial,Str(actor)};
        if(to>=0)rows.insert(rows.begin()+to,std::move(entry));
        return true;
    }
};
}
