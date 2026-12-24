// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "models/track.h"

namespace pm {
// The UI snapshots metadata as it changes. The file worker owns the
// second batch, including any changes unrelated to the order just saved.
// An ID appearing in several slots needs exactly one metadata write.
class MusicUpdates {
    std::unordered_map<Id,Track> rows;
public:
    bool empty()const{return rows.empty();}
    size_t size()const{return rows.size();}
    void erase(Id id){rows.erase(id);}
    void remember(const Track& t){rows.insert_or_assign(t.id,t);}
    MusicUpdates take(){
        MusicUpdates next;
        rows.swap(next.rows);
        return next;
    }
    void restore(std::vector<Track> metadata){
        for(auto& t:metadata)rows.insert_or_assign(t.id,std::move(t));
    }
    std::vector<Track> select(MusicUpdates updates,const Ids& ids,unsigned history){
        if(rows.empty())rows.swap(updates.rows);
        else for(auto& [id,t]:updates.rows)rows.insert_or_assign(id,std::move(t));
        std::vector<Track> metadata;
        if(rows.empty())return metadata;
        metadata.reserve(std::min(rows.size(),ids.size()));
        for(auto id:ids){
            auto it=rows.find(id);
            if(it==rows.end())continue;
            it->second.syncHistory(history);
            metadata.push_back(std::move(it->second));
            rows.erase(it);
            if(rows.empty())break;
        }
        return metadata;
    }
};

// Only online recordings are candidates. Work proportional to playlist
// length belongs to the worker, including allocation of the lookup table.
struct MusicReferences {
    enum Use:uint8_t {Unused,Borrowed,Stored};
    Ids records;
    std::vector<Use> uses;
    void index(const std::vector<Ids>& stored,const std::vector<Ids>& borrowed){
        uses.assign(records.size(),Unused);
        std::unordered_map<Id,size_t> positions;
        positions.reserve(records.size());
        for(size_t i=0;i<records.size();++i)positions.emplace(records[i],i);
        auto mark=[&](const std::vector<Ids>& lists,Use use){
            for(auto& list:lists)for(auto id:list){
                auto it=positions.find(id);
                if(it==positions.end())continue;
                uses[it->second]=use;
                positions.erase(it);
                if(positions.empty())return;
            }
        };
        mark(stored,Stored);
        if(!positions.empty())mark(borrowed,Borrowed);
    }
};
}
