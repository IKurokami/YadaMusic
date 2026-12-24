// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "canvas.h"
#include <numbers>

namespace pm::roomMotion {
inline constexpr double duration=.40;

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
    Rect sheet,contentRect;
    float radius,icon,content,glass,placeholder,iconAngle,sheetAngle;
};
inline Frame at(Rect origin,Rect board,float boardRadius,float progress){
    // Position and all four edges follow the same eased distance. Scale
    // the room uniformly and crop the excess as the pill changes aspect.
    const float u=std::clamp(progress,0.f,1.f);
    const auto sheet=mix(origin,board,u);
    const float scale=std::max(sheet.w/board.w,sheet.h/board.h);
    const float sourceRadius=std::min(origin.w,origin.h)*.5f;

    const float linearT=1.f-std::sqrt(std::max(0.f,1.f-u));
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
        std::lerp(sourceRadius,boardRadius,u),
        1.f-content,
        content,
        glass,
        std::clamp((linearT-iconEnd)/(1.f-iconEnd),0.f,1.f),
        360.f*spinEase,
        -18.f*(1.f-linearT)*(1.f-linearT)
    };
}

// The wallpaper has its own springs. The card, headphones and window
// controls keep their original reveal, even when the motion reverses.
struct Background {
    static constexpr double flightDuration=.28,zoomDuration=.36,closeDuration=.40;
    static constexpr double openFrequency=2*std::numbers::pi,closeFrequency=3.6;
    static constexpr double bounce=-.15;
    struct Pose {float travel{},zoom{};};
    Pose pose{},from{};
    double elapsed{};
    bool opening{};

    // Negative bounce gives an overdamped spring. Normalize its response
    // to reach the exact target at the end of the allotted time.
    static float spring(double t,double frequency){
        if(t<=0)return 0;
        if(t>=1)return 1;
        auto response=[frequency](double time){
            Spring s;
            s.to(1);
            s.step(time,{frequency*frequency,1-bounce});
            return s.x;
        };
        return float(response(t)/response(1));
    }
    bool visible()const{return pose.zoom>0;}
    bool covered()const{return pose.zoom==1;}
    bool active()const{return opening?!covered():visible();}
    void to(bool open){
        from=pose;
        elapsed=0;
        opening=open;
    }
    bool advance(double dt,bool reduce){
        if(!active())return false;
        if(reduce){pose=opening?Pose{1,1}:Pose{};return false;}
        if(dt<=0)return true;
        if(opening){
            // Let the center lead the growing clip from the first frame.
            // A cold first paint must not skip the flight.
            elapsed+=std::min(dt,1./30.);
            pose.travel=std::lerp(from.travel,1.f,spring(elapsed/flightDuration,openFrequency));
            pose.zoom=std::lerp(from.zoom,1.f,spring(elapsed/zoomDuration,openFrequency));
        }else{
            // A softer spring keeps more of the wallpaper visible during
            // dismissal. Use the same fraction on every edge, even mid-flight.
            elapsed+=dt;
            const float remaining=1-spring(elapsed/closeDuration,closeFrequency);
            pose={from.travel*remaining,from.zoom*remaining};
        }
        return active();
    }

    struct Frame {Rect clip,dest;float radius;};
    Frame at(Rect origin,Rect window)const{
        const float x=std::lerp(origin.cx(),window.cx(),pose.travel);
        const float y=std::lerp(origin.cy(),window.cy(),pose.travel);
        const float w=std::lerp(origin.w,window.w,pose.zoom);
        const float h=std::lerp(origin.h,window.h,pose.zoom);
        const Rect clip{x-w*.5f,y-h*.5f,w,h};
        const float left=1-pose.zoom;
        const float radius=std::min(origin.w,origin.h)*.5f*left;

        // Move the image with its clip. Use a uniform cover scale and keep
        // the parallax drift within the extra margin on each edge.
        const float cover=std::max(w/window.w,h/window.h);
        const float scale=cover*(1.f+.12f*left);
        const float bgW=window.w*scale,bgH=window.h*scale;
        const float maxDx=std::max(0.f,(bgW-w)*.5f),maxDy=std::max(0.f,(bgH-h)*.5f);
        const float drift=.09f*cover*left;
        const float dx=std::clamp((origin.cx()-window.cx())*drift,-maxDx,maxDx);
        const float dy=std::clamp((origin.cy()-window.cy())*drift,-maxDy,maxDy);
        return {clip,clip.center(bgW,bgH).move(dx,dy),radius};
    }
};

inline Rect windowButton(int i,float width,Rect destination,float progress){
    Rect normal{width-139+44*i,13,42,44};
    return mix(normal,destination.move((i+1)*(destination.w+destination.h*.05f),0),progress);
}
}
