// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "motion.h"
#include <array>

namespace pm::osu {
// The hand, the glass rim and the controls have separate inertia. Each
// neighbour follows both the gesture and the preceding control, so a
// reversal propagates back through the layout without a new timeline.
struct PulseMotion {
    Spring hand,bend,side,catchPoint;
    std::array<Spring,12> cells;
    bool grabbed{};
    float distance{},edge{};
    float at(int index)const{
        return std::clamp(cells[std::clamp(index,0,11)].get(),-.065f,1.f);
    }
    bool live()const{
        return grabbed||hand.active()||bend.active()||side.active()||catchPoint.active()||
               hand.x!=0||cells.front().x!=0||cells.back().x!=0||
               std::ranges::any_of(cells,[](const Spring& s){return s.active()||s.x!=0;});
    }
    void release(float velocity,float height){
        if(grabbed)hand.v=std::clamp(double(velocity/std::max(1.f,height)),-2.5,2.5);
        grabbed=false;
    }
    bool advance(double dt,bool hold,float amount,float dx,bool ready,bool pending,
                 bool launching,bool open,bool returning,bool reduce){
        if(reduce){*this={};return false;}
        if(!hold&&!pending&&!launching&&!open&&!returning&&!live())return false;
        dt=std::clamp(dt,0.,.05);
        grabbed=hold;
        distance=hold?std::clamp(amount,0.f,1.f):0;
        hand.to(distance);
        side.to(hold?std::tanh(dx/130.f):0);
        catchPoint.to(hold&&ready?1:0);
        bool moving=hand.step(dt,hold?Token{545,.64}:Token{219,.68},false,.0005);
        moving|=side.step(dt,{292,.58},false,.001);
        moving|=catchPoint.step(dt,{472,.47},false,.001);
        // Signed extension changes with both speed and direction. A
        // stationary finger retains the grip but loses the transient bulge.
        bend.to(std::tanh(4.2*(distance-hand.x)+hand.v*.21));
        moving|=bend.step(dt,{408,.58},false,.001);
        edge=std::clamp(hand.get(),-.065f,1.025f);
        float drive=returning?0.f:open||launching?1.f:pending?.94f:
                    std::clamp(.9f*edge+.06f*catchPoint.get(),0.f,1.f);
        float neighbour=drive;
        for(int n=0;n<12;++n){
            int i=returning?11-n:n;
            auto& s=cells[i];
            float gate=i*.032f;
            float direct=std::clamp((drive-gate)/(1-gate),0.f,1.f);
            if(open)s.jump(1);
            else{
                s.to(.42*direct+.58*neighbour);
                moving|=s.step(dt,{(returning?380.:490.)-12*n,.67},false,.0007);
            }
            neighbour=s.get();
        }
        return moving||hold;
    }
};
}
