// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "canvas.h"

namespace pm {
struct CoverFrame {
    static constexpr float pad=6,shoulder=44;
    static Rect fit(Rect room,float aspect){
        auto h=std::min(std::max(1.f,room.h-2*pad),std::max(1.f,room.w-pad-shoulder)/aspect);
        auto photo=room.center(h*aspect,h);
        photo.x=std::min(photo.x,room.r()-shoulder-photo.w);
        return photo;
    }
    static float lipLimit(Rect photo){
        // With a matching window, the width reserved on the sides creates
        // 19 DIPs of space per end for square art but only 8.06 at 16:9.
        float reserved=(pad+shoulder)*.5f*photo.h/std::max(1.f,photo.w)-pad;
        return std::min(photo.h*.04f,std::clamp(reserved+1.f,12.f,24.f));
    }
};
}
