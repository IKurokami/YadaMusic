// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "transition.h"
#include <cmath>
#include <algorithm>
namespace pm::taskbar {
struct Edge {
    enum Side { Bottom,Top,Left,Right } side{};
    RECT bounds{};
    float density{},width{},height{},padding{};
    bool place(RECT area,const Anchor& a){
        auto slot=a.bounds;
        LONG x=slot.left+(slot.right-slot.left)/2,y=slot.top+(slot.bottom-slot.top)/2;
        side=a.vertical?(x<area.left+(area.right-area.left)/2?Left:Right):
            (y<area.top+(area.bottom-area.top)/2?Top:Bottom);
        // Use the actual inner edge, including when auto-hide expands rcWork.
        if(side==Left)area.left=std::max(area.left,slot.right);
        if(side==Right)area.right=std::min(area.right,slot.left);
        if(side==Top)area.top=std::max(area.top,slot.bottom);
        if(side==Bottom)area.bottom=std::min(area.bottom,slot.top);
        float availableX=float(area.right-area.left),availableY=float(area.bottom-area.top);
        density=std::min({a.dpi/96.f,(availableX-8)/354,(availableY-8)/604});
        if(density<.5f)return false;
        float w=std::min(386.f,(availableX-8)/density);
        float h=std::min(740.f,(availableY-8)/density);
        LONG px=std::lround(w*density),py=std::lround(h*density);
        width=px/density;height=py/density;
        padding=std::round(18*density)/density;
        LONG l=std::clamp(x-px/2,area.left,area.right-px);
        LONG t=std::clamp(y-py/2,area.top,area.bottom-py);
        if(side==Left)l=area.left;
        if(side==Right)l=area.right-px;
        if(side==Top)t=area.top;
        if(side==Bottom)t=area.bottom-py;
        bounds={l,t,l+px,t+py};
        return true;
    }
    float nx()const{return side==Left?-1.f:side==Right?1.f:0.f;}
    float ny()const{return side==Top?-1.f:side==Bottom?1.f:0.f;}
    float extent()const{return nx()?width:height;}
    float dx(float reveal)const{return nx()*(1-reveal)*extent();}
    float dy(float reveal)const{return ny()*(1-reveal)*extent();}
};
}
