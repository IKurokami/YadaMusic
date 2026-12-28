// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <algorithm>
#include <cmath>

namespace pm {
// Screen-space part of the flight. The same arc drives the projected D3D
// mesh and the Direct2D silhouette. No timer separate from the nova.
struct WingFlight {
    // First frame of the nose beam in stardust.hlsl, before the burst.
    static constexpr float fire=1.95f;
    static constexpr float burst=2.16f,duration=.38f;
    float x{},y{},turn{},zoom=1;
    // Positive rotation points the nose to the right. Bank toward the
    // contact first, then back out through the top of the sky.
    static WingFlight glance(float u,float side,float width,float height){
        auto ease=[](float t){t=std::clamp(t,0.f,1.f);return t*t*(3-2*t);};
        float look=ease(u/.33f);
        float leave=ease((u-.30f)/.48f);
        float bank=look*(1-ease((u-.31f)/.45f));
        float reach=std::min(width*.075f,height*.21f);
        return {side*reach*(.46f*look-1.35f*leave),
                height*(.071f*bank-1.16f*leave*leave),
                side*(.24f*bank-.36f*leave),1+.035f*bank-.54f*leave};
    }
    static WingFlight at(float phase,float width,float height,float peek=0,float side=0){
        if(peek>0&&phase<fire)return glance(peek,side,width,height);
        if(phase<=burst)return {};
        if(phase>=burst+duration)return {0,0,0,0};
        float u=(phase-burst)/duration;
        float run=u*(.42f+.58f*u);
        float v=std::min(1.f,u/.47f);
        float turn=1.32f*v*v*(3-2*v)+.79f*u;
        float exit=1-u;
        float lift=.147f*(1-exit*exit*exit*exit*exit*exit*exit)-.98f*u*u;
        return {std::min(width*.59f,height*2.66f)*run,height*lift,turn,1-.61f*run};
    }
};
}
