// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "ui/flow.h"
#include "motion.h"

namespace pm::roomMotion {
inline constexpr float coveredAt=.81f;
inline float emphasizedDecelerate(float t){
    t=std::clamp(t,0.f,1.f);
    if(t<=0.f||t>=1.f)return t;
    // Material 3 EmphasizedDecelerate cubic-bezier(0.05, 0.7, 0.1, 1.0)
    // used by Pixel Launcher app-open container transforms.
    auto bezier=[](float s,float p1,float p2){
        float inv=1.f-s;
        return 3.f*inv*inv*s*p1+3.f*inv*s*s*p2+s*s*s;
    };
    float lo=0.f,hi=1.f;
    for(int i=0;i<14;++i){
        float mid=(lo+hi)*.5f;
        if(bezier(mid,.05f,.1f)<t)lo=mid;else hi=mid;
    }
    return bezier((lo+hi)*.5f,.7f,1.f);
}
inline bool advance(Spring& reveal,double elapsed,bool reduce){
    // A late present (cold glyphs, a DPI change, an interrupted drag)
    // must not skip the flight, square expansion, 1-turn spin, or burst.
    constexpr double duration=.58;
    if(!reveal.active())return false;
    if(reduce){reveal.jump(reveal.goal);return false;}
    double dt=std::min(std::max(elapsed,0.),1./60.);
    if(dt<=0)return true;
    double step=dt/duration;
    double dir=reveal.goal>reveal.x?1.:-1.;
    double next=reveal.x+dir*step;
    if((dir>0&&next>=reveal.goal)||(dir<0&&next<=reveal.goal)){
        reveal.jump(reveal.goal);
        return false;
    }
    reveal.x=next;
    reveal.v=dir/duration;
    return true;
}
// The same progress is used on dismissal and on a mid-flight reversal.
// Outer wallpaper keeps its expanding clip reveal with a subtle parallax
// drift and zoom settle; the inner card flies at launcher size, expands
// into a rounded square, spins 1 full revolution (360 deg), and starts
// bursting open before the spin finishes so the inner content briefly
// rotates along with the card as it settles upright at center.
struct Frame {
    Rect sheet,wallpaper,contentRect,wallpaperDest;
    float background,icon,content,caption,angle,radiusBlend,burstBlend;
};
inline Frame at(Rect origin,Rect board,Rect window,float progress){
    const float u=std::clamp(progress,0.f,1.f);
    constexpr float flyEnd=.19f,squareEnd=.30f,burstStart=.72f,spinEnd=.92f;
    constexpr float pi=3.14159265358979323846f;
    const float ox=origin.cx(),oy=origin.cy();
    const float bx=board.cx(),by=board.cy();
    const float minSide=std::clamp(origin.h*1.4f,72.f,120.f);
    const float squareSide=std::clamp(std::min(board.w,board.h)*.24f,minSide,168.f);

    // One continuous cubic ease-out carries the card smoothly from the
    // launcher into dead center with zero velocity kink between phases.
    float sTravel=std::clamp(u/burstStart,0.f,1.f);
    float inv=1.f-sTravel;
    float travel=1.f-inv*inv*inv;
    float cx=std::lerp(ox,bx,travel);
    float cy=std::lerp(oy,by,travel);

    float w=origin.w,h=origin.h;
    float angle=0.f,radiusBlend=0.f,burstBlend=0.f;
    // Continuous 1-turn (360 deg) spin overlapping the opening burst.
    if(u>squareEnd){
        float st=std::clamp((u-squareEnd)/(spinEnd-squareEnd),0.f,1.f);
        float spin=st*st*st*(st*(st*6.f-15.f)+10.f);
        angle=360.f*spin;
    }
    if(u<=flyEnd){
        // Keep exact launcher dimensions during initial flight.
    }else if(u<=squareEnd){
        float t=flow::smooth((u-flyEnd)/(squareEnd-flyEnd));
        w=std::lerp(origin.w,squareSide,t);
        h=std::lerp(origin.h,squareSide,t);
        radiusBlend=t*.35f;
    }else if(u<=burstStart){
        w=h=squareSide;
        radiusBlend=.35f;
    }else{
        float t=(u-burstStart)/(1.f-burstStart);
        float e=emphasizedDecelerate(t);
        float pop=1.f+.022f*std::sin(t*pi)*t;
        cx=bx;cy=by;
        w=std::lerp(squareSide,board.w,e)*pop;
        h=std::lerp(squareSide,board.h,e)*pop;
        radiusBlend=.35f+.65f*e;
        burstBlend=e;
    }
    Rect sheet{cx-w*.5f,cy-h*.5f,w,h};
    Rect contentRect=board;
    if(board.w>0&&board.h>0){
        float k=std::max(.52f,std::max(sheet.w/board.w,sheet.h/board.h));
        contentRect=sheet.center(board.w*k,board.h*k);
    }
    float back=std::min(1.f,u/coveredAt);
    // The leading edge reaches the top rail first, then sweeps across
    // the new controls while the inner card spins and bursts open.
    auto wallpaper=mix(origin,window,back);
    auto vertical=std::min(1.f,u/.61f);
    wallpaper.y=std::lerp(origin.y,window.y,vertical);
    wallpaper.h=std::lerp(origin.h,window.h,vertical);
    // Subtle zoom-out and launcher-anchored parallax strictly covering `window`.
    float bgEase=emphasizedDecelerate(u);
    float bgScale=1.f+.055f*(1.f-bgEase);
    float bgW=window.w*bgScale,bgH=window.h*bgScale;
    float maxDx=(bgW-window.w)*.5f,maxDy=(bgH-window.h)*.5f;
    float bgDx=std::clamp((ox-window.cx())*.038f*(1.f-bgEase),-maxDx,maxDx);
    float bgDy=std::clamp((oy-window.cy())*.038f*(1.f-bgEase),-maxDy,maxDy);
    Rect wallpaperDest=window.center(bgW,bgH).move(bgDx,bgDy);
    return {
        sheet,
        wallpaper,
        contentRect,
        wallpaperDest,
        back,
        1.f-flow::smooth((u-.68f)/.04f),
        flow::smooth((u-.72f)/.18f),
        flow::smooth((u-.71f)/.265f),
        angle,
        radiusBlend,
        burstBlend
    };
}
inline Rect windowButton(int i,float width,Rect destination,float progress){
    Rect normal{width-139+44*i,13,42,44};
    return mix(normal,destination.move((i+1)*(destination.w+destination.h*.05f),0),progress);
}
}
