// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "ui/ui.h"

namespace pm::vinyl {
// The title makes room for a small record emerging behind the cover.
// Keep the row's buttons, hit targets and scroll metrics stationary.
inline float revealRecord(Canvas& canvas,const Control& n,Rect cover,Color paper){
    const auto reveal=std::max(n.hover.unit()*.84f,n.select.unit())*(1-.38f*n.press.unit());
    if(reveal<.01f)return 0;
    const float distance=cover.w*.46f*reveal;
    const auto x=cover.cx()+distance,y=cover.cy(),r=cover.w*.45f;
    canvas.circle(x,y+1,r+.7f,Color::rgb(0x06060a).alpha(.48f));
    canvas.circle(x,y,r,Color::rgb(0x101116));
    for(int i=0;i<4;++i)
        canvas.arc(x,y,r*(.55f+i*.12f),-.92f,1.84f,.6f,Color::rgb(0xe1effb).alpha(.18f));
    canvas.arc(x,y,r*.67f,.4f,.3f,r*.58f,Color::rgb(0xe5f3ff).alpha(.24f));
    canvas.circle(x,y,r*.33f,paper);
    return distance;
}
}
