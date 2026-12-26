// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "motion.h"

namespace pm {
// The reported value stays synchronous with input. The lens and the
// elastic end of the track each carry their own velocity.
struct DimmingMotion {
    Spring position,lift,stretch,player;
    unsigned lastFrame{};
    float grab{},excess{};
    double liftedUntil{};
    bool sample{},music{};
    float room=424;
    float center{},width{},height{},extension{};

    // Use the same resting axis for hit testing and drawing. Lifting the
    // thumb changes its shape, never the distance to 0% or 100%.
    static constexpr float restingWidth=46;
    static float inset(float size,float scale){
        return std::min(size*.25f,restingWidth*.5f*scale);
    }
    void begin(float pointer,float valueX,float scale,double time){
        grab=std::abs(pointer-center)<=width*.5f+2*scale?pointer-valueX:0.f;
        liftedUntil=time+.22;
    }
    double map(float x,float start,float travel,float scale,bool end){
        float raw=x-grab-start;
        float length=std::max(1.f,travel);
        excess=end?0:(raw-std::clamp(raw,0.f,length))/scale;
        if(end)grab=0;
        return std::clamp(double(raw/length),0.,1.);
    }
    bool update(unsigned frame,double time,double dt,bool reduce,float left,float size,float scale,
                float value,bool held){
        if(!lastFrame||lastFrame+1!=frame){
            position.jump(value);lift.jump(0);stretch.jump(0);
        }
        lastFrame=frame;
        double seconds=std::clamp(dt,0.,.067);
        position.to(value);
        if(!held)excess=0;
        // Approach a finite extension at either end, retaining the return
        // speed on reversal. The thumb grows as it lifts off the track.
        stretch.to(13*std::tanh(excess/28));
        bool pressed=held||time<liftedUntil;
        lift.to(pressed?1.:0.);
        double distance=std::abs(value-position.x)*size/scale;
        double rate=45.+26.*std::tanh(distance/85.);
        position.step(seconds,{rate*rate,.89},reduce,.00009);
        lift.step(seconds,pressed?Token{546,.65}:Token{242,.77},reduce,.001);
        stretch.step(seconds,held?Token{1240,.89}:Token{244,.74},reduce,.025);
        float pickup=std::max(0.f,lift.get());
        float speed=reduce?0:std::tanh(float(std::abs(position.v))*size/(scale*2700));
        float growth=1+.51f*pickup;
        width=std::min(size,restingWidth*scale*growth*(1+.085f*speed));
        height=27*scale*growth/(1+.07f*speed);
        extension=scale*stretch.get();
        float margin=inset(size,scale);
        center=left+margin+position.unit()*(size-2*margin)+extension;
        return position.active()||stretch.active()||lift.active()||(!held&&pressed);
    }
};
}
