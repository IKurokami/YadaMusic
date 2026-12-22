// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "canvas.h"

namespace pm::roomMotion {
inline constexpr double duration=.40;
inline constexpr float bgDuration=.27f;
inline constexpr float bgShare=bgDuration/float(duration);
inline constexpr float coveredAt=1.f-(1.f-bgShare)*(1.f-bgShare);

// Quadratic ease-out in either direction. Remaining distance is time
// squared, so a reversal can start at the current pose without a new clock.
inline bool advance(Spring& reveal,double elapsed,bool reduce){
    if(!reveal.active())return false;
    if(reduce){reveal.jump(reveal.goal);return false;}
    if(elapsed<=0)return true;
    const double distance=reveal.goal-reveal.x;
    // Limit the jump after a late present, but keep real time down to 30 Hz.
    const double left=std::sqrt(std::abs(distance))-std::min(elapsed,1./30.)/duration;
    if(left<=1e-6){
        reveal.jump(reveal.goal);
        return false;
    }
    reveal.x=reveal.goal-std::copysign(left*left,distance);
    reveal.v=std::copysign(2*left/duration,distance);
    return true;
}

struct Frame {
    Rect sheet,contentRect,wallpaper,wallpaperDest;
    float radius,clipRadius,icon,content,glass,placeholder,iconAngle,sheetAngle,background;
};
inline Frame at(Rect origin,Rect board,Rect window,float boardRadius,float progress){
    // Position and all four edges follow the same eased distance. Scale
    // the room uniformly and crop the excess as the pill changes aspect.
    const float u=std::clamp(progress,0.f,1.f);
    const auto sheet=mix(origin,board,u);
    const float scale=std::max(sheet.w/board.w,sheet.h/board.h);
    const float sourceRadius=std::min(origin.w,origin.h)*.5f;

    // Recover linear wall-clock progress t/duration from quadratic ease-out u
    // so the background expands from the app center in ~0.27s while the inner
    // card completes its flight and settle in ~0.40s.
    const float linearT=1.f-std::sqrt(std::max(0.f,1.f-u));
    const float bgLinear=std::clamp(linearT/bgShare,0.f,1.f);
    const float bgEase=bgLinear*(2.f-bgLinear);

    // Background jumps into the center of the app and scales outward.
    const float clipScale=std::lerp(.14f,1.f,bgEase);
    const auto wallpaper=window.center(window.w*clipScale,window.h*clipScale);
    const float clipRadius=std::min(window.w,window.h)*.07f*(1.f-bgEase);

    // Strong parallax drift + zoom settle on the wallpaper, strictly clamped
    // so it always covers the full window with no blank margin.
    const float bgZoom=1.f+.12f*(1.f-bgEase);
    const float bgW=window.w*bgZoom,bgH=window.h*bgZoom;
    const float maxDx=(bgW-window.w)*.5f,maxDy=(bgH-window.h)*.5f;
    const float bgDx=std::clamp((origin.cx()-window.cx())*.09f*(1.f-bgEase),-maxDx,maxDx);
    const float bgDy=std::clamp((origin.cy()-window.cy())*.09f*(1.f-bgEase),-maxDy,maxDy);
    const Rect wallpaperDest=window.center(bgW,bgH).move(bgDx,bgDy);

    // Full 360-degree spin on the headphones flying from the clicked button,
    // timed against linearT so the turn remains vivid and legible at 0.40s.
    constexpr float iconEnd=.72f;
    const float spinT=std::clamp(linearT/iconEnd,0.f,1.f);
    const float spinEase=spinT*spinT*(3.f-2.f*spinT);
    const float content=std::clamp((linearT-.16f)/(iconEnd-.16f),0.f,1.f);
    // Activate live optical Liquid Glass almost immediately so refraction
    // visibly tracks the moving parallax wallpaper throughout the spin.
    const float glass=std::clamp((linearT-.03f)/.25f,0.f,1.f);
    return {
        sheet,
        sheet.center(board.w*scale,board.h*scale),
        wallpaper,
        wallpaperDest,
        std::lerp(sourceRadius,boardRadius,u),
        clipRadius,
        1.f-content,
        content,
        glass,
        std::clamp((linearT-iconEnd)/(1.f-iconEnd),0.f,1.f),
        360.f*spinEase,
        -18.f*(1.f-linearT)*(1.f-linearT),
        bgEase
    };
}
inline Rect windowButton(int i,float width,Rect destination,float progress){
    Rect normal{width-139+44*i,13,42,44};
    return mix(normal,destination.move((i+1)*(destination.w+destination.h*.05f),0),progress);
}
}
