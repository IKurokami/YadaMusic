// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "ui/flow.h"
#include "motion.h"

namespace pm::roomMotion {
inline constexpr float coveredAt=.81f;
inline bool advance(Spring& reveal,double elapsed,bool reduce){
    // A late present (cold glyphs, a DPI change, an interrupted drag)
    // must not jump from the launch icon straight to the toolbar.
    auto live=reveal.step(std::min(elapsed,1./60.),{202,.89},reduce,.0008);
    if(live&&reveal.unit()==reveal.goal){reveal.jump(reveal.goal);return false;}
    return live;
}
// The same progress is used on dismissal and on a mid-flight reversal.
// Only one set of title bar and playback controls may be visible at once.
struct Frame {
    Rect sheet,wallpaper;
    float background,icon,content,caption;
};
inline Frame at(Rect origin,Rect board,Rect window,float progress){
    const float u=std::clamp(progress,0.f,1.f);
    // The reveal is a clip over a fixed, full-resolution room. It grows
    // from the precise launcher rectangle in either direction.
    auto sheet=mix(origin,board,u);
    float back=std::min(1.f,u/coveredAt);
    // The leading edge reaches the top rail first, then sweeps across
    // the new controls while the inner glass is still opening.
    auto wallpaper=mix(origin,window,back);
    auto vertical=std::min(1.f,u/.61f);
    wallpaper.y=std::lerp(origin.y,window.y,vertical);
    wallpaper.h=std::lerp(origin.h,window.h,vertical);
    return {sheet,wallpaper,back,1-flow::smooth((u-.055f)/.155f),
        flow::smooth((u-.21f)/.135f),flow::smooth((u-.71f)/.265f)};
}
inline Rect windowButton(int i,float width,Rect destination,float progress){
    Rect normal{width-139+44*i,13,42,44};
    return mix(normal,destination.move((i+1)*(destination.w+destination.h*.05f),0),progress);
}
}
