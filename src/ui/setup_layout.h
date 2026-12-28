// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <algorithm>

namespace pm {
struct SetupLayout {
    inline static thread_local bool systemDark=false;
    float width,left,buttonH,bottom,barY;
    SetupLayout(float w,float h,float top):
        width(std::min(w-48,448.f)),left((w-width)/2),buttonH(h<555?38.f:45.f),
        bottom(top+h-std::clamp(h*.052f,14.f,50.f)-buttonH),barY(top+(h<555?31:41)){}
};
}
