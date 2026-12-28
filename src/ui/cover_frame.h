// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "ui/flow.h"

namespace pm {
struct CoverFrame {
    static constexpr float pad=6,shoulder=44;
    static constexpr float landed=.91f;
    static float volumeReveal(float p){
        return flow::smooth(std::clamp((p-landed)/(1.f-landed),0.f,1.f));
    }
    static Rect fit(Rect room,float aspect){
        auto h=std::min(std::max(1.f,room.h-2*pad),std::max(1.f,room.w-pad-shoulder)/aspect);
        auto photo=room.center(h*aspect,h);
        photo.x=std::min(photo.x,room.r()-shoulder-photo.w);
        return photo;
    }
    static float radius(Rect photo){
        return std::clamp(std::min(photo.w,photo.h)*.052f,19.f,38.f);
    }
    static Rect dock(Rect room,float reveal,float height=96){
        auto bar=room.center(std::min(1056.f,room.w-28),height);
        bar.y=room.b()-height-11+19*(1-reveal);
        return bar;
    }
    static float lipLimit(Rect photo){
        // With a matching window, the width reserved on the sides creates
        // 19 DIPs of space per end for square art but only 8.06 at 16:9.
        float reserved=(pad+shoulder)*.5f*photo.h/std::max(1.f,photo.w)-pad;
        return std::min(photo.h*.04f,std::clamp(reserved+1.f,12.f,24.f));
    }
    static Rect rim(Rect photo,Lens& lens,float reveal,float top=0,float padding=pad){
        auto box=photo.inset(-padding);
        // Extend the glass to the edge only for narrow letterbox gaps.
        float gap=std::max(0.f,box.y-top);
        lens.rimExtension=gap*(1-flow::smooth((gap-lipLimit(photo))/12))*reveal;
        box.y-=lens.rimExtension;box.h+=2*lens.rimExtension;
        return box;
    }
};
}
