// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "ui/flow.h"

namespace pm::lift {
struct Layout {
    Rect hero,art,text,menu;
    bool landscape{};
};
// Keep the slot at its old position. Expanded rows retain the cover's
// handedness, while a sleeve gets its own vertical layout. The controls
// below stay within reach of the original contact even on a wide display.
inline Layout layout(Rect window,Rect source,Rect image,int rows,bool video){
    Rect room=window.inset(18);
    float menuHeight=rows*46.f+14,gap=1;
    float maxHeight=room.h-menuHeight-gap;
    float portraitCap=24+(maxHeight-108)*(video?16.f/9:1.f);
    bool row=(source.w>=380&&source.w>source.h*1.55f)||source.h>maxHeight*.85f||source.w+12>portraitCap;
    float width,height;
    if(row){
        menuHeight=68;
        maxHeight=room.h-menuHeight-gap;
        width=std::min(room.w,std::max({522.f,source.w+38,std::min(888.f,source.w*1.13f)}));
        height=std::min(maxHeight,std::max(std::clamp(width*.337f,202.f,295.f),source.h*1.16f));
    }else{
        float cap=video?468:394;
        float desired=std::max({std::min(cap,source.w*1.53f),source.w+20,std::clamp(window.w*.29f,296.f,cap)});
        width=std::min({room.w,desired,portraitCap});
        height=(width-24)*(video?9.f/16:1.f)+108;
    }
    auto total=height+gap+menuHeight;
    float cx=std::lerp(source.cx(),window.cx(),row?.58f:.42f);
    float cy=std::lerp(source.cy(),window.cy()-(menuHeight+gap)*.5f,.61f);
    // A centre item still travels visibly, even if close to its destination.
    if(std::hypot(cx-source.cx(),cy-source.cy())<38)cy=source.cy()-46;
    Rect hero{std::clamp(cx-width/2,room.x,std::max(room.x,room.r()-width)),
              std::clamp(cy-height/2,room.y,std::max(room.y,room.b()-total)),width,height};
    Rect menu{hero.x+14,hero.b()+gap,width-28,menuHeight-14};
    Rect art{},text{};
    if(row){
        float d=std::min(height-28,width*(video?.47f:.395f));
        float w=video?std::min(width*.495f,d*16/9):d;
        float h=video?w*9/16:d;
        bool right=image.cx()>source.cx()+source.w*.12f;
        art={right?hero.r()-w-14:hero.x+14,hero.cy()-h*.5f,w,h};
        float pad=width>620?29.f:20.f;
        text={right?hero.x+pad:art.r()+pad,hero.y+18,width-w-14-2*pad,height-36};
    }else{
        art={hero.x+12,hero.y+12,width-24,height-108};
        text={hero.x+21,art.b()+8,width-42,76};
    }
    return {hero,art,text,menu,row};
}
inline float separation(float t){return flow::smooth(t/.098f);}
inline float menuReveal(float t){return flow::smooth((t-.35f)/.65f);}
// The same continuous path is evaluated in reverse on release. The arch
// lifts the item clear of its neighbours without affecting scroll layout.
inline Rect move(Rect source,Rect destination,float t){
    float arc=4*t*(1-t);
    auto r=mix(source,destination,t);
    return r.move(0,-arc*std::min(13.f,std::min(source.y,destination.y)*.45f));
}
// Expand only the bottom of the very same glass silhouette. There is no
// internal edge, second shadow or Fresnel highlight at the action boundary.
inline Rect envelope(Layout target,Rect plate,float t){
    plate.h+=(target.menu.b()+14-target.hero.b())*menuReveal(t);
    return plate;
}
}
