// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "canvas.h"

namespace pm::playerStage {
struct Placement {
    Rect album,title,byline,seek,buttons,actions;
    float font=24;
    bool landscape=false;
};

// The gear stays put as the list scrolls. Only the trailing edge of a
// nearby row yields to it. Use this same rect for drawing and hit testing.
inline Rect queueRow(Rect row,Rect gear){
    constexpr float gap=6.f;
    if(gear.w<=0||row.r()<=gear.x-gap||row.y>=gear.b()+gap)return row;
    const float ease=std::min(24.f,row.h*.5f);
    if(ease<=0)return row;
    const float t=std::clamp(1+(row.b()+gap-gear.y)/ease,0.f,1.f);
    row.w=std::lerp(row.w,std::max(0.f,gear.x-gap-row.x),t*t*(3-2*t));
    return row;
}

// A single moving cover connects the selected occurrence to the player.
inline Rect transfer(Rect from,Rect to,float p){
    auto card=mix(from,to,p);
    const auto arch=std::min(52.f,std::abs(from.cx()-to.cx())*.12f);
    card.y-=4*p*(1-p)*std::min(arch,std::max(0.f,card.y-12));
    return card;
}

// A committed swipe continues at its release offset. The list always
// animates from zero, even for a drag all the way across the cover.
inline float slide(float distance,float progress){
    return std::lerp(distance,1.f,progress);
}
struct ReturnPose {
    Rect photo,mask;
    float phase;
};
inline float arrival(float progress){
    const float t=std::clamp(progress/.48f,0.f,1.f);
    return t+t*t*(1-t)-t*(1-t)*(1-t)*.52f;
}
inline ReturnPose returnSwipe(Rect sleeve,Rect target,float distance,float progress){
    const float u=std::clamp(progress,0.f,1.f);
    const float release=std::clamp(distance,0.f,1.f);
    const float travel=u*u*(3-2*u);
    const float fold=std::clamp((u-.08f)/.81f,0.f,1.f);
    const float scale=fold*fold*(3-2*fold);
    // Preserve the release slice, then peel its mask away as the card
    // shrinks. A full-width throw still returns a visible thumbnail.
    const float releaseEdge=sleeve.x+release*sleeve.w;
    Rect source{releaseEdge,sleeve.y,sleeve.w,sleeve.h};
    auto photo=transfer(target,source,1-travel);
    photo.w=std::lerp(sleeve.w,target.w,scale);
    photo.h=std::lerp(sleeve.h,target.h,scale);
    photo.y+=.5f*(sleeve.h-target.h)*(scale-travel);
    // Let the old image turn into a small card before crossing the text.
    const float unveil=std::clamp((u-.18f)/.58f,0.f,1.f);
    auto mask=mix(sleeve,photo,unveil*unveil*(3-2*unveil));
    return {photo,mask,scale};
}

// Reserve two single-line entries even when the queue ends. Advancing to
// the last track must not move playback controls out from under the pointer.
inline float queueSpace(float available){
    return std::clamp(78.f+(available-490)*.38f,78.f,208.f);
}
// The same targets are used for both directions, including mid-flight reversal.
// Leave space for the glass volume shoulder, caption and queue handle.
inline Placement layout(Rect r,float aspect){
    Placement p;
    aspect=std::clamp(aspect,1.f,16.f/9.f);
    p.landscape=r.w>810||(r.w>=570&&r.w>r.h*1.03f);
    const float inset=std::clamp(r.w*.049f,22.f,92.f);
    const float w=std::min(520.f,p.landscape?r.w*.48f-inset*1.6f:r.w-2*inset);
    const float cx=p.landscape?r.x+r.w*.755f:r.cx();
    const float x=cx-w*.5f;
    const float roomy=std::clamp((r.h-510)/205.f,0.f,1.f);
    const float top=r.y+54;
    const float space=r.h-54-66;
    const float extra=queueSpace(r.h-62);
    const float controls=190+40*roomy;
    const float artWidth=p.landscape?r.w*.51f-2*inset:r.w-2*inset-30;
    const float artHeight=p.landscape?space:std::max(64.f,space-controls-22-extra);
    const float aw=std::min(artWidth,artHeight*aspect);
    const float ah=aw/aspect;
    const float acx=p.landscape?r.x+r.w*.26f:r.cx();
    const float acy=top+artHeight*.5f;
    p.album={acx-14-aw*.5f,acy-ah*.5f,aw,ah};
    const float y=p.landscape?top+(space-controls-extra)*.64f:p.album.b()+22;
    p.title={x,y,w,36};p.byline={x,y+35,w,25};
    p.font=std::clamp(w*.061f,21.f,31.f);
    p.seek={x,y+64+12*roomy,w,28};
    const float height=60+14*roomy;
    p.buttons=Rect{x,y+controls-height,w,height}.center(std::min(314.f,w),height);
    // The dock's secondary controls fold behind playback as it opens.
    p.actions=p.buttons.center(std::min(230.f,w),40);
    return p;
}
}
