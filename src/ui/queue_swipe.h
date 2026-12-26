// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "motion.h"

namespace pm {
// Distances are logical pixels. The reveal is deliberately capped on a
// desktop monitor, so the same hand movement works in both queue layouts.
struct QueueSwipeMotion {
    enum class Phase { Idle, Tracking, Revealed, Returning, Removing };
    Phase phase=Phase::Idle;
    Spring offset,confirmation;
    float width{},origin{};
    int armed{};

    float button()const{return std::clamp(width*.27f,88.f,108.f);}
    float threshold()const{return std::clamp(width*.37f,button()+32.f,176.f);}
    bool open()const{return phase==Phase::Revealed;}
    bool active()const{return phase!=Phase::Idle;}
    void begin(float span){
        width=span;
        origin=offset.get();
        phase=Phase::Tracking;
        armed=0;
        confirmation.to(0);
    }
    void pull(float dx,bool canRemove){
        float x=origin+dx,limit=threshold();
        int side=x<0?-1:1;
        float distance=std::abs(x);
        // A small hysteresis keeps the release cue stable under a fingertip.
        bool enable=side>0||canRemove;
        armed=enable&&distance>=limit-(armed==side?12.f:0.f)?side:0;
        confirmation.to(armed?1:0);
        float reach=std::max(18.f,std::min(82.f,width*.69f-limit));
        if(distance>limit)distance=limit+reach*std::tanh((distance-limit)/reach);
        offset.jump(side*distance);
    }
    void close(double velocity=0){
        phase=Phase::Returning;
        armed=0;
        confirmation.to(0);
        offset.to(0);
        offset.v=std::clamp(velocity,-1500.,1500.);
    }
    // A flick can reveal a button. Velocity alone never removes a song.
    int release(double velocity){
        if(armed)return armed;
        float x=offset.get();
        int side=x<0?-1:1;
        auto speed=side*velocity;
        if(std::abs(x)>=22&&
           std::abs(x)+std::clamp(speed,-900.,900.)*.047>=button()*.51){
            phase=Phase::Revealed;
            offset.to(side*button());
            offset.v=std::clamp(velocity,-1450.,1450.);
        }else close(velocity);
        return 0;
    }
    void remove(double velocity){
        phase=Phase::Removing;
        armed=-1;
        confirmation.to(1);
        offset.to(-width);
        offset.v=std::clamp(velocity,-3400.,0.);
    }
    bool advance(double dt,bool reduce){
        bool exiting=phase==Phase::Removing;
        double last=offset.x;
        bool moved=offset.step(dt,exiting?Token{1250,.78}:Token{610,.87},reduce,.08);
        bool cue=confirmation.step(dt,{740,.72},reduce,.002);
        if(phase==Phase::Returning&&(!moved||offset.x*last<=0)){
            *this={};return false;
        }
        return moved||cue;
    }
};
}
