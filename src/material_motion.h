// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "icons.h"
#include <algorithm>
#include <cmath>
#include <numbers>

namespace pm::symbols {
// Coordinates are relative to the centre of a 960-unit em. Keep shape
// changes separate from transforms so rotations don't churn the path cache.
struct Pose {
    float scale=1, dx=0, dy=0, turn=0;
    unsigned frame=0;
    explicit Pose(wchar_t code,float progress){
        if(progress<=0||progress>=1)return;
        const float t=progress;
        const float s=std::sin(std::numbers::pi_v<float>*t);
        const float lift=s*s, swing=lift*(1-2*t);
        switch(code){
        case ic::graphic_eq:case ic::equalizer:case ic::queue_music:
        case ic::more_horiz:case ic::more_vert:case ic::history:
        case ic::explore:case ic::grid_view:
            frame=unsigned(t*96+.5f)%96;break;
        case ic::settings:turn=60*t*t*(3-2*t);break;
        case ic::album:case ic::refresh:case ic::sync:turn=120*swing;break;
        case ic::arrow_back:case ic::arrow_back_ios_new:case ic::chevron_left:dx=-86*lift;break;
        case ic::arrow_forward:case ic::arrow_forward_ios:case ic::chevron_right:dx=86*lift;break;
        case ic::keyboard_arrow_down:case ic::arrow_downward:dy=84*lift;break;
        case ic::keyboard_arrow_up:case ic::arrow_upward:dy=-84*lift;break;
        case ic::headphones:case ic::library_music:turn=-23*swing;dy=-48*lift;break;
        case ic::home:dy=-66*lift;scale+=.06f*lift;break;
        case ic::favorite:scale+=.15f*lift;break;
        case ic::search:scale+=.11f*lift;dx=34*lift;dy=-32*lift;break;
        default:scale+=.085f*lift;dy=-22*lift;break;
        }
    }
};

// Contours in the bundled Google masters, in original font order. Move
// every control point of a contour together, including implied midpoints.
struct Part {
    float x=0,y=0,sy=1,cs=1,sn=0;
    Part(wchar_t code,unsigned frame,unsigned index){
        if(!frame)return;
        const float t=frame/96.f;
        const float pi=std::numbers::pi_v<float>;
        const float pulse=std::sin(pi*t), envelope=pulse*pulse;
        const float phase=t*2*pi;
        if((code==ic::explore&&index==0)||(code==ic::history&&index==1)){
            float a=(code==ic::explore?1.25f:-1.65f)*envelope*std::sin(phase+.85f);
            cs=std::cos(a);sn=std::sin(a);
        }else if(code==ic::graphic_eq||code==ic::equalizer){
            sy+=.31f*envelope*std::sin(phase+index*2.3f);
            if(code==ic::equalizer)y=324*(1-sy);
        }else if(code==ic::queue_music){
            if(!index)y=-94*envelope;
            else x=65*envelope*std::sin(phase-index*.8f);
        }else if(code==ic::more_vert||code==ic::more_horiz){
            float d=84*envelope*std::sin(phase-index*1.25f);
            if(code==ic::more_vert)x=d;else y=d;
        }else if(code==ic::grid_view){
            constexpr int tile[]={0,2,1,3,0,1,3,2,0,2,1,3};
            if(index<12)y=-64*envelope*std::sin(phase-.78f*tile[index]);
        }
    }
};
}
