// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "motion.h"
#include "season.h"
#if YADA_FULL
#include "wing_flight.h"
#endif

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
#if YADA_FULL
    double interruptedAt{};
    float interruptedPhase{},side{},exitHeight{};
    bool interrupted()const{return interruptedAt!=0;}
    // Give the mesh back while the page is still settling, before the
    // offscreen trajectory loses its last valid position.
    static constexpr double recallSeconds=.17;
    bool companionFlight(double now)const{
        if(interrupted())return exitProgress(now)<.69f;
        if(running())return phase(now)<WingFlight::burst+.75f*WingFlight::duration;
        return distance>0&&(!wheelEnd||armed());
    }
    float exitProgress(double time)const{
        if(!interrupted())return 0;
        return std::clamp(float((time-interruptedAt)/.62),0.f,1.f);
    }
    void interrupt(double time,float tap){
        if(!running()||interrupted())return;
        // Continue from the last presented frame. A second tap must never
        // restart the gesture or pass through to a song underneath it.
        float current=phase(time);
        if(current>=WingFlight::fire)return;
        interruptedPhase=current;
        interruptedAt=time;
        exitHeight=std::clamp(drop.get(),.79f,1.f);
        drop.to(exitHeight);
        side=std::clamp(tap,-1.f,1.f);
    }
#endif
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
#if YADA_FULL
        interruptedAt=0;
#endif
        distance=0;latched=false;wheelEnd=0;started=time;landing=0;drop.to(1);
    }
    double returning(double time)const{
        // Keep the normalized clock in double precision until phase() is
        // evaluated. Rounding it first can move the beam back one frame.
        return landing?std::clamp((time-landing)/returnTime(),0.,1.):0.;
    }
    float phase(double time)const{
        if(!running())return -1.f;
#if YADA_FULL
        if(interrupted()){
            float u=exitProgress(time);
            // Decelerate the existing scene without crossing into the beam.
            float coast=std::min(.14f,(WingFlight::fire-interruptedPhase)*.5f);
            return std::min(std::nextafter(WingFlight::fire,0.f),
                            interruptedPhase+coast*(1-(1-u)*(1-u)*(1-u)));
        }
#endif
        return float(std::min(std::max(0.,time-started),scatterTime())+returnTime()*returning(time));
    }
    bool advance(double time,double elapsed,bool busy,bool reduce){
#if YADA_FULL
        if(interrupted()){
            float u=exitProgress(time);
            if(reduce||season::festive()||u>=1){*this={};return false;}
            // Preserve the pull velocity for the glance. Once the nose
            // turns back, close the horizon with zero speed at both ends.
            if(u<.47f)drop.step(std::clamp(elapsed,0.,1./30.),{450,1},false,.002);
            else{
                float q=(1-u)/.53f;
                drop.jump(exitHeight*q*q*(3-2*q));
            }
            return true;
        }
#endif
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
