// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "canvas.h"

namespace pm {
// Direct labels follow the exposure of the clear lens. Button labels
// keep the palette of their own material.
inline Color glassInk(const Canvas& canvas,const Theme& theme,float amount=1){
    if(canvas.solidMaterials||canvas.glassDim==0)return theme.ink;
    float light=1-.006f*canvas.glassDim*amount;
    auto base=theme.low;
    float backdrop=(.213f*base.r+.715f*base.g+.072f*base.b)*light;
    return backdrop<.46f&&theme.ink.g<.5f?Color::rgb(0xffffff):theme.ink;
}
}
