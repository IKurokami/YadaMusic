// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "canvas.h"
#include "taskbar/transition.h"

namespace pm::taskbar {
// One coordinate system for both halves of each moving element. The two
// renderers clip at the taskbar boundary and never send textures over IPC.
struct Flight {
    Rect slot{},title{},artist{},buttons{};
    float density{},ratio{},p{},font{},titleFont{},artistFont{};
    bool two{};
    Controls bar;
    Lift& mini;
    Flight(const Anchor& a,RECT window,float scale,float progress,bool hasArtist,Lift& output):
        slot{(a.bounds.left-window.left)/scale,(a.bounds.top-window.top)/scale,
             (a.bounds.right-a.bounds.left)/scale,(a.bounds.bottom-a.bounds.top)/scale},
        density(scale),ratio((a.dpi/96.f)/scale),p(progress),
        two(hasArtist&&slot.h/ratio>=34),bar(slot.w/ratio,slot.h/ratio,a.vertical),mini(output){
        mini={a.slot,p};
        titleFont=std::clamp(slot.h/ratio*.29f,10.f,14.f)*ratio;
        artistFont=std::clamp(slot.h/ratio*.255f,10.f,12.f)*ratio;
    }
    float travel(unsigned part)const{
        // The byline travels with the title. The transport row follows
        // slightly later, with the same trajectory in reverse on dismissal.
        if(bar.vertical)return p;
        if(slot.y<0)return std::pow(p,part<=Artist?.84f:.76f);
        return std::pow(p,part<=Artist?1.42f:1.74f);
    }
    Rect move(unsigned part,Rect target){
        auto src=bar.placement(part,slot.w/ratio,slot.h/ratio,two);
        float t=travel(part);
        Rect from{slot.x+src.x*ratio,slot.y+src.y*ratio,src.w*ratio,src.h*ratio};
        if(!src.w&&part<=Artist){
            // There is no label in a narrow/vertical slot. Introduce the
            // full text with the sheet instead of squeezing it through zero.
            float dx=bar.vertical?(slot.x<0?-1.f:1.f)*52.f:0.f;
            return target.move(dx*(1-p),bar.vertical?0:(slot.y<0?-1.f:1.f)*42.f*(1-p));
        }
        if(!src.w){
            // Narrow/vertical slots omit text or skip buttons. Unfold them
            // from their closest visible neighbour as space opens.
            auto origin=bar.placement(Play,slot.w/ratio,slot.h/ratio,two);
            from={slot.x+(origin.x+.5f*origin.w)*ratio,slot.y+(origin.y+.5f*origin.h)*ratio,0,0};
        }
        auto current=mix(from,target,t);
        if(part>=Back&&bar.vertical&&bar.count==3){
            // Spread the two skip controls along the diagonal, then settle
            // them into the connected row on either side of play/pause.
            float spread=(float(part)-float(Play))*4*t*(1-t)*std::min(22.f,bar.step*.55f);
            current=current.move(spread,spread*.72f);
        }else if(part<=Artist&&slot.y>=0){
            // Leave room for the cover to clear the bottom edge.
            current.x+=46.f*p*(1-p)*(1-p);
        }
        if(src.w&&current.intersect(slot).w>0&&current.intersect(slot).h>0){
            mini.boxes[part]={(current.x-slot.x)*density,(current.y-slot.y)*density,
                              current.w*density,current.h*density};
        }
        return current;
    }
};
}
