// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <algorithm>
#include <cmath>

namespace pm {
// Screen-space part of the flight. The same arc drives the projected D3D
// mesh and the Direct2D silhouette. No timer separate from the nova.
struct WingFlight {
    static constexpr float burst=2.16f,duration=.38f;
    float x{},y{},turn{},zoom=1;
    static WingFlight at(float phase,float width,float height){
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
