#pragma once
#include "audio/audio.h"
#include <cmath>

namespace pm {
// Stereo processing at the decoder's 48 kHz mix rate. The four
// amounts follow the order of the Studio controls, independently of EQ power.
class MasterEnhancements {
    struct Pole {
        float state{};
        float low(float input,float coefficient){
            state+=coefficient*(input-state);
            if(std::abs(state)<1.e-20f)state=0;
            return state;
        }
    };
    struct Presence {
        Pole body,air;
        float detail(float x){
            // A broad presence band, rolling off below 1.6 and above 8 kHz.
            return air.low(x-body.low(x,.189f),.649f);
        }
    } clarity[2];
    struct Room {
        // Unequal reflection times (13.6 and 19.4 ms) spread a mono source.
        // Damped cross-feedback gives a short tail without delaying the dry path.
        std::array<float,653> left{};
        std::array<float,929> right{};
        unsigned a{},b{};
        Pole lowL,lowR,dampL,dampR;
        void reflect(float& l,float& r,float amount){
            float echoL=dampL.low(left[a],.49f),echoR=dampR.low(right[b],.49f);
            left[a]=l-lowL.low(l,.023f)+.39f*echoR;
            right[b]=r-lowR.low(r,.023f)+.39f*echoL;
            if(++a==left.size())a=0;
            if(++b==right.size())b=0;
            l+=amount*.36f*echoL;
            r+=amount*.36f*echoR;
        }
    } room;
    Pole sideBass;
    float envelope{};
    using Levels=std::array<float,4>;
    Levels level{},target{};
    unsigned remaining{};

    void settle(){
        level=target;
        if(!level[0])clarity[0]=clarity[1]={};
        if(!level[1])room={};
        if(!level[2])sideBass={};
        if(!level[3])envelope=0;
    }
public:
    bool active()const{return remaining||target!=Levels{};}
    void configure(const std::array<int,4>& values,bool playing){
        Levels next{};
        for(size_t i=0;i<next.size();++i)next[i]=std::clamp(values[i],0,100)*.01f;
        if(next==target)return;
        target=next;
        if(playing)remaining=Audio::rate/100;
        else settle();
    }
    void process(float* stereo,unsigned frames){
        if(!active())return;
        for(unsigned i=0;i<frames;++i){
            // Carry the 10 ms ramp across blocks and retarget from the
            // current value during a drag. Release delay memory at zero.
            if(remaining){
                float t=1.f/remaining;
                for(size_t k=0;k<level.size();++k)level[k]+=(target[k]-level[k])*t;
                if(!--remaining){
                    settle();
                    if(!active())return;
                }
            }
            auto& l=stereo[2*i];auto& r=stereo[2*i+1];
            if(level[0]){
                l+=level[0]*.85f*clarity[0].detail(l);
                r+=level[0]*.85f*clarity[1].detail(r);
            }
            if(level[1])room.reflect(l,r,level[1]);
            if(level[2]){
                // Widen only the high-passed side. The mono sum is unchanged.
                float side=.5f*(l-r);
                float width=level[2]*.8f*(side-sideBass.low(side,.021f));
                l+=width;r-=width;
            }
            if(level[3]){
                // Stereo-linked upward compression. Lift quiet passages by
                // up to 6 dB, with instant peak detection and a 140 ms release.
                float peak=std::max(std::abs(l),std::abs(r));
                envelope=std::max(peak,envelope*.99985f);
                if(envelope<1.e-20f)envelope=0;
                float lift=std::max(0.f,1-2*envelope);
                float gain=1+level[3]*lift*lift;
                l*=gain;r*=gain;
            }
        }
    }
};
}
