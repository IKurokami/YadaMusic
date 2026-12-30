// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "models/shuffle.h"

namespace pm {
// An immutable set of just the columns needed by one sort or shuffle.
// Store offsets into one string so collecting rows does not allocate a
// string for each song, and the worker never holds a pointer into tracks.
class OrderRows {
    struct Row {Id id;size_t first,middle,end;bool music;};
    struct Number {Id id;double value;};
    std::vector<Number> numbers;
    std::vector<Row> rows;
    Str text;
public:
    static constexpr int shuffle=-1,plays=4,history=5;
    const int column;
    const bool reverse;
    OrderRows(int by,bool descending,size_t count):column(by),reverse(descending){
        if(by>=3)numbers.reserve(count);
        else{
            rows.reserve(count);
            text.reserve(count*(by==shuffle?40:24));
        }
    }
    void add(const Track& t){
        auto first=text.size(),middle=first;
        // Numeric rows fit four per 64-byte line, with no string offsets.
        if(column>=3){
            double value=column==plays?-double(t.plays):column==history?-double(t.last):t.duration;
            numbers.push_back({t.id,value});
            return;
        }
        switch(column){
        case shuffle:text+=t.artist;middle=text.size();text+=t.album;break;
        case 1:text+=t.artist;break;
        case 2:text+=t.album;break;
        default:text+=t.title;break;
        }
        rows.push_back({t.id,first,middle,text.size(),column==shuffle&&t.music()});
    }
    Ids sorted(){
        if(column>=3){
            auto less=[this](const Number& a,const Number& b){
                return reverse?a.value>b.value:a.value<b.value;
            };
            if(!std::is_sorted(numbers.begin(),numbers.end(),less))
                std::stable_sort(numbers.begin(),numbers.end(),less);
            Ids result;result.reserve(numbers.size());
            for(const auto& row:numbers)result.push_back(row.id);
            return result;
        }
        std::vector<const Row*> order;order.reserve(rows.size());
        for(auto& row:rows)order.push_back(&row);
        auto less=[&](const Row* a,const Row* b){
            if(reverse)std::swap(a,b);
            return CompareStringOrdinal(text.data()+a->first,int(a->end-a->first),
                text.data()+b->first,int(b->end-b->first),TRUE)==CSTR_LESS_THAN;
        };
        // Most initial library views are already in title order. Verify
        // with the same Windows comparison used for sorting and for ties.
        if(!std::is_sorted(order.begin(),order.end(),less))
            std::stable_sort(order.begin(),order.end(),less);
        Ids result;result.reserve(order.size());
        for(auto row:order)result.push_back(row->id);
        return result;
    }
    void randomize(Ids& ids,size_t first,Id previous,std::mt19937& rng)const{
        std::unordered_map<Id,ShuffleNames> names;
        names.reserve(rows.size());
        for(auto& r:rows){
            auto artist=View(text).substr(r.first,r.middle-r.first);
            auto album=View(text).substr(r.middle,r.end-r.middle);
            names.try_emplace(r.id,ShuffleNames{artist,album,r.music});
        }
        shuffleByName(ids,first,rng,[&](Id id){
            auto it=names.find(id);
            return it==names.end()?ShuffleNames{}:it->second;
        },previous);
    }
};
}

