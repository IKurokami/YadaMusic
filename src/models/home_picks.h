#pragma once
#include "models/track.h"

namespace pm {
// Keep ties in library order without sorting or copying the entire library.
class HomePicks {
    static constexpr size_t dialLimit=8,quickLimit=48;
    // A large library is visited over multiple UI ticks. Keep the eight
    // candidates by value so a rescan or edit cannot invalidate a pointer.
    struct Pick {Id id;int64_t last;unsigned plays;bool liked;};
    std::array<Pick,dialLimit> dial{};
    size_t count{};
    std::array<Ids,15> ranks;
    static bool newer(const Pick& a,const Pick& b){
        if(a.last!=b.last)return a.last>b.last;
        if(a.liked!=b.liked)return a.liked;
        return a.plays>b.plays;
    }
public:
    void add(const Track& t){
        auto& rank=ranks[4u*t.liked+std::min(t.plays,10u)];
        if(rank.size()<quickLimit)rank.push_back(t.id);
        if(!t.liked&&!t.plays&&!t.last)return;
        Pick candidate{t.id,t.last,t.plays,t.liked};
        if(count==dialLimit&&!newer(candidate,dial.back()))return;
        if(count<dialLimit)++count;
        auto pos=count-1;
        while(pos&&newer(candidate,dial[pos-1])){
            dial[pos]=dial[pos-1];
            --pos;
        }
        dial[pos]=candidate;
    }
    void collect(Ids& speedDial,Ids& quick)const{
        speedDial.clear();
        for(size_t i=0;i<count;++i)speedDial.push_back(dial[i].id);
        quick.clear();
        for(auto it=ranks.rbegin();it!=ranks.rend()&&quick.size()<quickLimit;++it){
            auto n=std::min(quickLimit-quick.size(),it->size());
            quick.insert(quick.end(),it->begin(),it->begin()+n);
        }
    }
};
}
