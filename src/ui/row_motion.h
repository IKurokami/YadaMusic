// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "motion.h"
#include <cstdint>
#include <span>
#include <unordered_map>

namespace pm {
// Offsets are measured in rows. The queue page and the pinned Up next
// list have different strides and can show different parts of the order.
struct RowMotion {
    int first{},end{},raised=-1;
    Spring emphasis;
    std::unordered_map<int,Spring> offsets;

    float offset(int slot)const{
        auto it=offsets.find(slot);
        return it==offsets.end()?0.f:it->second.get();
    }
    // Library, playlist and history edits can change more than one row.
    // Compare only the visible slice, pairing duplicate occurrences in order.
    void reflow(std::span<const uint64_t> before,std::span<const uint64_t> after){
        if(before.empty()||std::ranges::equal(before,after))return;
        std::unordered_map<uint64_t,int> next;
        auto old=std::move(offsets);
        offsets.clear();
        raised=-1;
        for(int i=0;i<int(after.size());++i){
            int& start=next[after[i]];
            auto rest=before.subspan(start);
            int previous=start+int(std::ranges::find(rest,after[i])-rest.begin());
            auto& shift=offsets[first+i];
            if(previous==int(before.size())){
                shift.x=i==0?-.45:.45;
                continue;
            }
            start=previous+1;
            if(auto it=old.find(first+previous);it!=old.end())shift=it->second;
            shift.x+=previous-i;
            shift.to(0);
        }
    }
    // A missing source means insertion, a missing target means removal.
    // Map new slots back to their previous positions, preserving velocity
    // when another edit arrives before the previous movement has settled.
    void edit(int from,int to,bool reduce){
        if(reduce||first>=end||from==to)return;
        auto old=std::move(offsets);
        offsets.clear();
        raised=to;emphasis.jump(to>=0?1:0);emphasis.to(0);
        for(int i=first;i<=end;++i){
            int before=i;
            if(i==to){
                if(from<0)continue;
                before=from;
            }else{
                if(to>=0&&i>to)--before;
                if(from>=0&&before>=from)++before;
            }
            auto previous=old.find(before);
            if(i==before&&previous==old.end())continue;
            auto& shift=offsets[i];
            if(previous!=old.end())shift=previous->second;
            shift.x+=before-i;
            shift.to(0);
        }
    }
    bool advance(double dt,bool reduce){
        dt=std::min(dt,1./30.);
        if(!emphasis.step(dt,{88,1},reduce,.001))raised=-1;
        bool changed=false;
        for(auto it=offsets.begin();it!=offsets.end();){
            bool moving=it->second.step(dt,{315,.94},reduce,.0006);
            changed|=moving;
            if(moving||it->second.goal!=0)++it;
            else it=offsets.erase(it);
        }
        return changed||raised>=0;
    }
};
}
