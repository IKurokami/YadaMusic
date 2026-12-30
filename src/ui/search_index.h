// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "models/catalog.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <unordered_set>

namespace pm {
// Keep the provider's original row numbers, including for button actions.
// Grouping only changes presentation, never radio seeds or play order.
struct SearchIndex {
    enum Group : size_t { Tracks, Albums, Artists, Playlists, Videos, Other, Count };
    std::array<std::vector<size_t>,Count> groups;
    std::vector<size_t> featured;
    static Group section(yt::Kind kind){
        using K=yt::Kind;
        switch(kind){
        case K::Song:return Tracks;
        case K::Channel:return Artists;
        case K::Album:return Albums;
        case K::Playlist:case K::Radio:return Playlists;
        case K::Video:return Videos;
        default:return Other;
        }
    }
    // Balance short shelves before an expansion starts. In a five-column
    // viewport, six videos should make two rows of three, never five and one.
    // Paginated filters keep their column count stable as more rows arrive.
    static int columns(Group group,float width,int count,bool overview){
        if(group==Tracks)return 1;
        bool video=group==Videos;
        int maxCols=std::clamp(int((width+15)/(video?235.f:173.f)),width<333?1:2,video?5:7);
        if(!overview||count<1)return maxCols;
        int rows=(count+maxCols-1)/maxCols;
        int balanced=(count+rows-1)/rows;
        int limit=int(std::ceil(width/(video?410.f:302.f)));
        return std::clamp(balanced,std::min(limit,maxCols),maxCols);
    }
    void build(const yt::Result& result,yt::Filter filter){
        for(auto& group:groups)group.clear();
        featured.clear();
        auto all=filter==yt::Filter::All;
        // The immutable result owns these strings for the entire build.
        // Deduplicate by Entry::same without formatting a key per result.
        struct Hash {
            size_t operator()(const yt::Entry* e)const{
                auto hash=std::hash<View>{};
                return hash(e->id)^(hash(e->params)<<1)^(e->track()?0u:unsigned(e->kind));
            }
        };
        auto same=[](const yt::Entry* a,const yt::Entry* b){return a->same(*b);};
        std::unordered_set<const yt::Entry*,Hash,decltype(same)> seen;
        seen.reserve(result.rows.size());
        for(size_t i=0;i<result.rows.size();++i){
            auto& e=result.rows[i];
            if(!e.valid())continue;
            // "Top result" and the matching shelf commonly repeat an
            // entry. Editions and special radio parameters remain distinct.
            if(!seen.insert(&e).second)continue;
            if(all&&featured.empty()){featured.push_back(i);continue;}
            groups[section(e.kind)].push_back(i);
        }
        if(!featured.empty()){
            for(auto g:{Tracks,Videos}){
                auto& rows=groups[g];
                auto take=std::min(5-featured.size(),rows.size());
                featured.insert(featured.end(),rows.begin(),rows.begin()+take);
                rows.erase(rows.begin(),rows.begin()+take);
            }
        }
    }
};

// The placeholder and loaded page share the same breakpoint and dimensions.
struct SearchLead {
    bool split;
    float width,height;
    explicit SearchLead(float w,size_t companions=4)
        :split(w>=782&&companions>=3),
         width(split?std::min(580.f,w*.46f):w),
         height(split?float(companions)*68-5:std::clamp(w*.325f,176.f,220.f)){}
    float diameter()const{return std::min(width*.408f,height-30);}
};
}
