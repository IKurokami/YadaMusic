// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "canvas.h"

namespace pm::sur {
// Use the same contour for backgrounds, image clips and feedback overlays.
inline float artworkRadius(float edge){
    return std::min(10.f,edge*.068f);
}
inline float previewRadius(float progress){
    return std::lerp(8.f,15.f,progress);
}
inline float tileRadius(Rect b){
    return std::min({10.f,.18f*b.w,.18f*b.h});
}
inline float controlRadius(Rect b){
    return std::min({7.f,.22f*b.w,.22f*b.h});
}
// Preserve neutral content surfaces. Album colour is confined to the
// translucent sidebar and player so the action blue remains recognizable.
inline Theme palette(bool night,const Theme& album,bool adaptive){
    auto c=[&](uint32_t day,uint32_t dark){return Color::rgb(night?dark:day);};
    auto paper=c(0xffffff,0x202022),ink=c(0x1d1d1f,0xf4f4f6);
    auto blue=c(0x0069db,0x0a84ff);
    auto sidebar=c(0xe9ebf0,0x292a2e),player=c(0xf3f4f7,0x303034);
    if(adaptive){
        sidebar=mix(sidebar,album.tint,.19f);
        player=mix(player,album.panel,.32f);
    }
    return {sidebar,paper,c(0xf3f3f6,0x2d2d30),c(0xe7e7eb,0x3b3b3e),c(0xccccd1,0x505055),
            ink,c(0x5f6067,0xb8b8c0),blue,Color::rgb(0xffffff),c(0xdceaff,0x173e6b),
            c(0x124a8e,0xc5e2ff),c(0x6654ce,0x6960df),Color::rgb(0xffffff),player,player,
            c(0xd62824,0xff6259)};
}
inline void button(Canvas& c,Rect b,Color base,Color ink,float down,float hover,bool prominent=false){
    float radius=controlRadius(b);
    auto face=mix(base,ink,.05f*hover+.1f*down);
    if(base.a>.01f){
        auto top=mix(face,Color::rgb(0xffffff).alpha(base.a),prominent?.105f:.045f);
        c.gradient(b,radius,top,face,true);
    }else if(hover+down>0)c.box(b,radius,ink.alpha(.08f*hover+.12f*down));
}
inline void toggle(Canvas& c,Rect area,const Theme& theme,float t,float down){
    float h=std::min(22.f,area.h),w=std::min(h*1.72f,area.w);
    auto track=area.center(w,h);
    c.box(track,h*.5f,mix(theme.muted,theme.accent,t));
    float d=h-3;
    auto thumb=track.center(d+1.5f*down,d).move((t-.5f)*(w-h),0);
    c.box(thumb,d*.5f,Color::rgb(0xffffff));
}
inline void slider(Canvas& c,Rect area,float value,Color accent,Color rest,bool vertical,float down=0){
    auto line=vertical?area.center(4,area.h-8):area.center(area.w-8,4);
    c.box(line,2,rest);
    auto fill=line;
    if(vertical){fill.h*=value;fill.y=line.b()-fill.h;}
    else fill.w*=value;
    c.box(fill,2,accent);
    float x=vertical?line.cx():fill.r(),y=vertical?fill.y:line.cy();
    c.circle(x,y,8.f+down,rest.g>.58f?accent:Color::rgb(0xffffff));
}
}
