// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "../../sdk/yada_mix_settings.h"

namespace pm::smartMix {
struct Filter {
    int kind;
    int64_t n;
    Str term;
    template<class Song,class Activity> bool matches(const Song& t,const Activity& facts,int64_t now)const{
        switch(kind){
        case Liked:return t.liked;
        case Unliked:return !t.liked;
        case Plays:return t.plays>=n;
        case AtMost:return t.plays<=n;
        case Unplayed:return t.plays==0;
        case Idle:return t.last>0&&now-t.last>=n*86400;
        case Recent:return t.last>0&&t.last<=now&&now-t.last<n*86400;
        case Added:return facts.added>0&&facts.added<=now&&now-facts.added<n*86400;
        case Night:return facts.nights>=n;
        case Year:return facts.priorYear>=n;
        case Artist:return searchKey(t.artist).contains(term);
        case Genre:return searchKey(t.genre).contains(term);
        case Album:return searchKey(t.album).contains(term);
        case Title:return searchKey(t.title).contains(term);
        default:return false;
        }
    }
};
struct Selection {
    std::vector<Filter> filters;
    bool any;
    int order;
    size_t limit;
    // Keep only the best N rows. Equal scores retain the original library order.
    std::set<std::tuple<int64_t,size_t,Id>> best;
    explicit Selection(const Spec& s):any(s.any),order(s.order),limit(limits[s.limit]){
        for(auto& r:s.rules)filters.push_back({r.kind,_wtoi(r.value.c_str()),searchKey(trim(r.value))});
    }
    template<class Song,class Activity> void consider(const Song& t,const Activity& facts,int64_t now,size_t row){
        auto match=[&](const Filter& f){return f.matches(t,facts,now);};
        if(!(any?std::ranges::any_of(filters,match):std::ranges::all_of(filters,match)))return;
        int64_t score=0;
        switch(order){
        case Most:score=-int64_t(t.plays);break;
        case Least:score=t.plays;break;
        case Latest:score=-t.last;break;
        case Oldest:score=t.last;break;
        case Imported:score=-facts.added;break;
        case AfterDark:score=-int64_t(facts.nights);break;
        case PreviousYear:score=-int64_t(facts.priorYear);break;
        }
        auto key=std::tuple{score,row,t.id};
        if(best.size()>=limit&&key>=*best.rbegin())return;
        best.insert(key);
        if(best.size()>limit)best.erase(std::prev(best.end()));
    }
    Ids finish()const{
        Ids ids;ids.reserve(best.size());
        for(auto& item:best)ids.push_back(std::get<2>(item));
        return ids;
    }
};
}
