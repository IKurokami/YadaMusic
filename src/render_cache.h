// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <algorithm>
#include <bit>
#include <cstdint>
#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace pm {
// Fixed-capacity renderer LRU. The lookup and recency links are packed
// separately from bitmap, layout and geometry objects. A hit touches no
// other payload. Reserving once keeps returned addresses stable on insert.
template<class T> class Cache {
    using Index=uint32_t;
    static constexpr Index none=UINT32_MAX;
    struct Link {
        size_t key,cost;
        Index newer,older,chain;
    };
    std::vector<Index> buckets;
    std::vector<Link> links;
    std::vector<std::optional<T>> values;
    Index first=none,last=none,unused=none;
    size_t limit,budget,used=0;

    Index bucket(size_t key)const{
        // Include the high bit that distinguishes player and thumbnail art.
        uint64_t hash=(key^(uint64_t(key)>>32))*0x9e3779b97f4a7c15ull;
        return Index(hash>>32)&Index(buckets.size()-1);
    }
    void detach(Index id){
        auto& link=links[id];
        if(link.newer!=none)links[link.newer].older=link.older;
        else first=link.older;
        if(link.older!=none)links[link.older].newer=link.newer;
        else last=link.newer;
    }
    void promote(Index id){
        links[id].newer=none;
        links[id].older=first;
        if(first!=none)links[first].newer=id;
        else last=id;
        first=id;
    }
    void erase(Index id){
        auto& link=links[id];
        auto* pos=&buckets[bucket(link.key)];
        while(*pos!=id)pos=&links[*pos].chain;
        *pos=link.chain;
        detach(id);
        used-=link.cost;
        values[id].reset();
        link.chain=unused;
        unused=id;
        --live;
    }
    size_t live=0;
public:
    explicit Cache(size_t n,size_t maxCost=SIZE_MAX):limit(std::max<size_t>(1,n)),budget(maxCost){
        if(limit>UINT32_MAX/2)throw std::length_error("render cache capacity");
    }
    T* find(size_t key){
        if(!live)return nullptr;
        if(links[first].key==key)return std::addressof(*values[first]);
        for(Index id=buckets[bucket(key)];id!=none;id=links[id].chain){
            if(links[id].key!=key)continue;
            detach(id);
            promote(id);
            return std::addressof(*values[id]);
        }
        return nullptr;
    }
    T& add(size_t key,T value,size_t cost=1){
        if(auto item=find(key)){
            *item=std::move(value);
            used-=links[first].cost;
            links[first].cost=cost;
        }else{
            if(buckets.empty()){
                links.reserve(limit);
                values.reserve(limit);
                buckets.assign(std::bit_ceil(limit*2),none);
            }
            if(live==limit)erase(last);
            Index id=unused;
            if(id==none){
                id=Index(links.size());
                values.emplace_back(std::move(value));
                links.emplace_back();
            }else{
                values[id].emplace(std::move(value));
                unused=links[id].chain;
            }
            auto& head=buckets[bucket(key)];
            links[id]={key,cost,none,none,head};
            head=id;
            promote(id);
            ++live;
        }
        // Retain one oversize item, as callers immediately use its address.
        while(live>1&&(cost>budget||used>budget-cost))erase(last);
        used+=cost;
        return *values[first];
    }
    template<class Match> void keepRecent(size_t count,Match match){
        for(Index id=first;id!=none;){
            auto next=links[id].older;
            if(match(links[id].key)){
                if(count)--count;
                else erase(id);
            }
            id=next;
        }
    }
    size_t cost()const{return used;}
    size_t size()const{return live;}
    template<class Keep> void trim(size_t maxCount,size_t maxBytes,Keep keep){
        for(Index id=last;id!=none&&(live>maxCount||used>maxBytes);){
            auto next=links[id].newer;
            if(!keep(links[id].key,*values[id]))erase(id);
            id=next;
        }
    }
    void clear(){
        values.clear();links.clear();
        std::fill(buckets.begin(),buckets.end(),none);
        live=used=0;
        first=last=unused=none;
    }
};
}
