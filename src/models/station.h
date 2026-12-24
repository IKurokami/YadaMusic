// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "models/track.h"
#include <random>
#include <unordered_set>

namespace pm {
// The tuner has already deduplicated the pool. Draw without replacement
// and only shuffle as much of each list as the station actually consumes.
inline Ids makeStation(std::vector<Ids> artists,Ids pool,int variety,std::mt19937& rng){
    constexpr size_t limit=60;
    std::unordered_set<Id> chosen,played;
    if(variety)for(auto& group:artists)chosen.insert(group.begin(),group.end());
    auto draw=[&](Ids& ids){
        size_t slot=std::uniform_int_distribution<size_t>(0,ids.size()-1)(rng);
        auto id=ids[slot];
        ids[slot]=ids.back();ids.pop_back();
        return id;
    };
    Ids result;
    result.reserve(limit);
    auto widen=[&](size_t count){
        while(count&&!pool.empty()&&result.size()<limit){
            auto id=draw(pool);
            if(chosen.contains(id))continue;
            result.push_back(id);--count;
        }
    };
    std::shuffle(artists.begin(),artists.end(),rng);
    while(!artists.empty()&&result.size()<limit){
        for(auto& group:artists){
            if(group.empty()||result.size()==limit)continue;
            auto id=draw(group);
            if(!played.insert(id).second)continue; // a collaboration
            result.push_back(id);
            if(variety)widen(variety==2?2:1);
        }
        std::erase_if(artists,[](const auto& group){return group.empty();});
    }
    if(variety==2&&!result.empty()&&result.size()<20)widen(20-result.size());
    return result;
}
}
