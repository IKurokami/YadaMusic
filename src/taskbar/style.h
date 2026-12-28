// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "color.h"
#include <array>

namespace pm::taskbar {
inline std::array<unsigned,4> transportColors(const Theme& theme,bool playing){
    auto rgb=[](Color c){
        auto channel=[](float f){return unsigned(std::clamp(f,0.f,1.f)*255+.5f);};
        return (channel(c.r)<<16)|(channel(c.g)<<8)|channel(c.b);
    };
    return {rgb(theme.accent),rgb(theme.onAccent),rgb(playing?theme.selectedPlay():theme.alt),rgb(theme.onAlt)};
}
}
