// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "motion.h"
#include "season.h"

namespace pm {
// Distances are logical pixels. Only explicit travel past the top counts.
// Neither ScrollMotion inertia nor a spring bouncing off the edge can launch.
struct RefreshMotion {
    static constexpr float threshold=132.f;
    static double scatterTime(){return season::festive()?.76:1.68;}
    static double returnTime(){return season::festive()?.82:1.94;}
    static float closeAt(){return season::festive()?.98f:2.67f;}
    static float reach(float height){return std::clamp(height*.274f,0.f,168.f);}
    Spring drop;
    float distance{};
    double wheelEnd{},started{},landing{};
    bool latched{};
    bool running()const{return started>0;}
    bool active()const{return running()||distance>0||drop.active()||drop.x>0;}
    bool armed()const{return latched;}
    bool release(double speed)const{return armed()||(distance>=64&&speed>=1500);}
    void pull(float pixels){
        distance=std::max(0.f,pixels);
        latched=distance>=(latched?threshold*.68f:threshold);
        float t=distance/threshold;
        drop.to(t<=1?t:1+.24f*(1-1/t));
    }
    void wheel(double time,float detents){
        // A single mouse detent is just edge feedback. The quiet interval
        // serves as release for a trackpad or a deliberate wheel sweep.
        if(running())return;
        if(!wheelEnd&&detents<0)return;
        if(time>=wheelEnd&&detents>0)distance=std::max(0.f,drop.get()*threshold);
        // Hysteresis rejects the small opposite deltas at the end of a
        // precision trackpad gesture. A deliberate reversal still unwinds it.
        float gain=detents<0&&latched?30.f:46.f;
        distance=std::clamp(distance+detents*gain,0.f,threshold*1.5f);
        latched=distance>=(latched?threshold*.68f:threshold);
        if(!distance){cancel();return;}
        wheelEnd=time+.19;
        drop.to(std::min(1.1f,distance/threshold));
    }
    void cancel(){
        distance=0;latched=false;wheelEnd=0;drop.to(0);
    }
    void launch(double time){
        distance=0;latched=false;wheelEnd=0;started=time;landing=0;drop.to(1);
    }
    float returning(double time)const{
        return landing?std::clamp(float((time-landing)/returnTime()),0.f,1.f):0.f;
    }
    float phase(double time)const{
        if(!running())return -1.f;
        return float(std::min(std::max(0.,time-started),scatterTime())+returnTime()*returning(time));
    }
    bool advance(double time,double elapsed,bool busy,bool reduce){
        if(running()&&!busy&&!landing)landing=std::max(time,started+scatterTime());
        if(running()&&reduce&&!busy){*this={};return false;}
        if(running()&&returning(time)>=1){*this={};return false;}
        if(phase(time)>=closeAt())drop.to(0);
        // A mouse can deliver the full pull between two presents. Follow a
        // normal drag exactly, but keep the passage through water visible
        // even if the press and release were delivered in the same frame.
        double dt=std::clamp(elapsed,0.,1./30.);
        double previous=drop.x;
        if(distance>0&&!wheelEnd&&!reduce){
            drop.x=std::max(drop.goal,previous-6.*dt);drop.v=0;
        }else drop.step(dt,{305,.87},reduce,.002);
        if(!reduce&&drop.x>previous+3.05*dt){
            drop.x=previous+3.05*dt;
            drop.v=std::min(drop.v,3.05);
        }
        if(!running()&&drop.goal==0&&drop.x<=.002&&!distance){*this={};return false;}
        return active();
    }
};
}
