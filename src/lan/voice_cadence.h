// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "lan/timing.h"

namespace pm::lan {
// Track the listener's audible beat without inserting silence or changing
// vocal pitch as their local music reserve grows or shrinks. Runs on the
// network thread after Opus decode, independently for each remote voice.
struct VoiceCadence {
    static constexpr int rate=48000,frames=rate*timing::voiceFrame/1000;
    static constexpr int step=frames/2,overlap=frames/4;
    double next{},error{};
    unsigned cooldown{};

    // Match a short section of the waveform to itself, then overlap the
    // two positions near the middle of this packet. No boundary changes.
    static int splice(const float* src,float* dst,int sign)noexcept{
        float least=1.e30f;
        int shift=0;
        for(int d=step;d>=step/2;d-=2){
            int left=(frames-overlap+d)/2;
            float cost=0;
            for(int i=0;i<overlap;i+=3){
                float e=src[left+i]-src[left+i-d];
                cost+=e*e;
            }
            if(cost<least){least=cost;shift=sign*d;}
        }
        int start=(frames-overlap+shift)/2;
        std::copy_n(src,start,dst);
        for(int i=0;i<overlap;++i){
            float t=float(i)/(overlap-1);
            dst[start+i]=std::lerp(src[start+i],src[start+i-shift],t*t*(3-2*t));
        }
        std::copy(src+start+overlap-shift,src+frames,dst+start+overlap);
        return shift;
    }
    unsigned prepare(const float* src,float* dst,double wanted,bool aligned,double& due)noexcept{
        int shift=0;
        if(!next||std::abs(wanted-next)>(aligned?.080:.035)){
            next=wanted;error=0;cooldown=0;
        }else if(aligned){
            // Reject capture callback jitter. Follow a sustained change in
            // presentation offset in steps of at most 5 ms every 30 ms.
            error+=.25*(wanted-next-error);
            if(cooldown)--cooldown;
            else if(std::abs(error)>.005){
                shift=splice(src,dst,error>0?1:-1);
                error-=double(shift)/rate;
                cooldown=2;
            }
        }else{error=0;cooldown=0;}
        if(!shift)std::copy_n(src,frames,dst);
        due=next;
        next+=double(frames+shift)/rate;
        return unsigned(frames+shift);
    }
};
}
