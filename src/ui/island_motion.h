// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "motion.h"

namespace pm {
// Independent springs for the contact, the small player and the lyric stage.
// A drag can take over a still-moving long press without resetting velocity.
struct IslandMotion {
    static constexpr double hold=.33;
    enum class Axis { Free, Pull, Volume, Search, Ignore };
    Axis axis=Axis::Free;
    Spring pressure,core,panel,stage,sway,meter;
    double down{},meterUntil{};
    // The held state has a square sleeve with its playback controls in the
    // lower colour falloff. Keep the controls above the shortest window.
    static constexpr float miniBottom=424;
    float x{},y{},dy{},restBottom=61,grabOffset{},level{},initialVolume{};
    bool touching{},moved{},held{},pinned{},committing{},queued{},searching{},shortcuts{};
    bool overlay()const{return pinned||committing||searching;}
    bool shown()const{return touching||overlay()||panel.active()||panel.x>.001||
                            pressure.active()||core.active()||stage.active()||meter.active()||meter.x>0;}
    bool pulling()const{return touching&&axis==Axis::Pull;}
    static float travel(float h){return std::clamp(.31f*h,158.f,250.f);}
    static float ease(float x){x=std::clamp(x,0.f,1.f);return x*x*(3-2*x);}
    // Transfer the indentation into the expanding panel, before its
    // transport controls appear. Never deform a pinned player's buttons.
    float squeezeWeight()const{
        return (1-ease(panel.unit()/.29f))*(1-ease(meter.unit()/.65f));
    }
    float bottom(float shellBottom,float h)const{
        return std::lerp(shellBottom,h,stage.unit());
    }
    void begin(double time,float px,float py,float rest=61,float visible=0,float volume=0){
        x=px;y=py;down=time;
        axis=Axis::Free;initialVolume=level=volume;
        searching=false;meterUntil=0;meter.to(0);
        dy=0;touching=true;moved=held=false;
        restBottom=rest;
        grabOffset=visible>0?visible-py:0;
        pressure.to(!pinned);sway.to(0);
    }
    void holdIfReady(double time,bool playable){
        if(!touching||moved||held||time-down<hold)return;
        held=true;
        shortcuts=!playable;
        panel.to(1);
    }
    void move(float px,float py,float h,bool playable){
        if(!touching)return;
        dy=py-y;
        if(!moved&&std::hypot(px-x,dy)<7)return;
        float dx=px-x;
        if(!moved){
            if(held&&!pinned)grabOffset=std::lerp(restBottom,miniBottom,panel.unit())-y;
            // Lock on the first deliberate movement, including when a
            // held cover is still opening. Reversing a pull stays a pull.
            if(std::abs(dx)>std::abs(dy)*1.15f)axis=playable?Axis::Volume:Axis::Ignore;
            else if(dy<0)axis=Axis::Search;
            else axis=Axis::Pull;
            moved=true;
        }
        if(axis==Axis::Volume){
            float distance=std::copysign(std::max(0.f,std::abs(dx)-6.f),dx);
            level=std::clamp(initialVolume+distance/260.f,0.f,1.f);
            meter.to(1);
            return;
        }
        if(axis!=Axis::Pull)return;
        sway.to(18*std::tanh(dx/100.f));
        if(!playable)return;
        shortcuts=false;
        // Invert the geometry, not the release threshold. One DIP of pointer
        // travel always moves the free edge by one DIP. A held player keeps
        // the original distance between the grab point and its lower edge.
        float edge=py+grabOffset;
        panel.jump(std::clamp((edge-restBottom)/std::max(1.f,miniBottom-restBottom),0.f,1.f));
        stage.jump(std::clamp((edge-miniBottom)/std::max(1.f,h-miniBottom),0.f,1.f));
    }
    enum class Result { Tap, Close, Player, Lyrics, Shortcuts, Volume, Search, Pulse };
    static float pulseProgress(float y,float height){
        float start=std::min(132.f,height*.24f);
        return std::clamp((y-start)/std::max(1.f,height-26.f-start),0.f,1.f);
    }
    Result release(double time,float speed,float h,bool playable,bool osu=false){
        holdIfReady(time,playable);
        touching=false;pressure.to(0);core.to(0);sway.to(0);
        if(axis==Axis::Volume){
            meterUntil=time+.44;
            pinned=held||pinned;
            panel.to(pinned?1:0);
            return Result::Volume;
        }
        if(axis==Axis::Search&&-dy>=std::clamp(y*.56f,13.f,29.f)){
            cancel();searching=true;
            return Result::Search;
        }
        if(osu&&playable&&axis==Axis::Pull){
            // A fast flick cannot choose a difficulty or launch the viewer.
            bool reachedEnd=pulseProgress(y+dy,h)>=1;
            cancel();
            return reachedEnd?Result::Pulse:Result::Close;
        }
        bool tap=!moved&&!held;
        float distance=travel(h)*(pinned||held?.72f:1.f);
        float projected=dy+std::clamp(speed*.093f,-72.f,91.f);
        bool complete=playable&&axis==Axis::Pull&&dy>(held||pinned?55.f:95.f)&&
            (projected>distance*.74f||speed>960);
        committing=complete;
        pinned=!complete&&(held||pinned)&&(axis!=Axis::Pull||projected>-34);
        panel.to(committing||pinned?1:0);stage.to(committing?1:0);
        if(complete)stage.v=std::clamp(double(speed/std::max(1.f,h-miniBottom)),0.,5.);
        if(tap)return Result::Tap;
        return complete?Result::Lyrics:pinned?(shortcuts?Result::Shortcuts:Result::Player):Result::Close;
    }
    void cancel(){
        touching=committing=pinned=held=moved=queued=searching=false;
        axis=Axis::Free;meterUntil=0;meter.to(0);
        pressure.to(0);core.to(0);panel.to(0);stage.to(0);sway.to(0);
    }
    bool step(double time,double dt,bool reduce,bool playable){
        holdIfReady(time,playable);
        double seconds=std::clamp(dt,0.,.05);
        if(!touching&&time>=meterUntil)meter.to(0);
        meter.step(seconds,{530,.91},reduce,.001);
        // A quick tap only loads the skin. Under sustained contact the
        // slower core yields, then releases without a rubbery overshoot.
        bool pressing=touching&&!pinned&&!moved&&!held&&!reduce;
        pressure.to(pressing);core.to(pressing);
        pressure.step(seconds,{1700,1},reduce,.001);
        core.step(seconds,pressing?Token{147,1}:Token{86,1},reduce,.001);
        sway.step(seconds,{385,.78},reduce,.03);
        panel.step(seconds,held||pinned?Token{189,.83}:Token{319,.815},reduce,.001);
        stage.step(seconds,{248,.916},reduce,.001);
        return touching||committing||searching||panel.active()||stage.active()||pressure.active()||core.active()||
               sway.active()||meter.active()||meter.x>0;
    }
};

// Fast edge capture followed by an inertial tail. The same parameterization
// feeds the page shader and the rebound of the live Island.
struct IslandLanding {
    double start{},duration{};
    float head{},tail{},weight{},progress{};
    static double seconds(double speed,float height){
        return std::clamp(.482-.043*speed/std::max(1.f,height),.315,.434);
    }
    void launch(double time,double speed,float height){
        *this={};start=time;duration=seconds(speed,height);
    }
    float advance(double time){
        progress=std::clamp(float((time-start)/duration),0.f,1.f);
        auto ease=IslandMotion::ease;
        head=ease(progress/.285f);
        tail=ease((progress-.075f)/.756f);
        weight=head*(1-ease((progress-.55f)/.34f));
        return progress;
    }
};
}
