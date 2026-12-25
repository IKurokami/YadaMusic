// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "lan/timing.h"
#include <memory>

namespace pm::lan {
// Music only. Keep a small stereo history even while singing so a new
// listener delay never has to be filled with a hole in the middle of a song.
// The WASAPI thread is the only reader and writer. No allocation in process().
class AudienceDelay {
    static constexpr unsigned capacity=32768,mask=capacity-1;
    static constexpr unsigned overlap=480,spacing=2400,step=240;
    static_assert(capacity>timing::maxAudience*48+overlap+step);
    std::unique_ptr<float[]> pcm=std::make_unique_for_overwrite<float[]>(2*capacity);
    unsigned cursor{},filled{},delay{},next{},blend{},rest{};
    float sample(unsigned ago,unsigned ch)const noexcept{
        return pcm[2*((cursor-ago)&mask)+ch];
    }
    // Find a closely matching phase within a short range, then crossfade
    // the two read positions. This preserves pitch and stereo coherence
    // during a role change. Stable playback is an exact PCM copy.
    unsigned match(unsigned goal)const noexcept{
        auto distance=unsigned(std::abs(int(goal)-int(delay)));
        if(distance<=step)return goal;
        unsigned best=step;
        float least=1.e30f;
        for(unsigned d=step;d>=step/2;d-=4){
            auto candidate=delay<goal?delay+d:delay-d;
            float error=0;
            for(unsigned j=0;j<240;j+=8){
                float a=sample(delay+j,0)-sample(candidate+j,0);
                float b=sample(delay+j,1)-sample(candidate+j,1);
                error+=a*a+b*b;
            }
            if(error<least){least=error;best=d;}
        }
        return delay<goal?delay+best:delay-best;
    }
public:
    void reset()noexcept{cursor=filled=delay=next=blend=rest=0;}
    unsigned frames()const noexcept{
        return blend?(delay*blend+next*(overlap-blend))/overlap:delay;
    }
    unsigned ms()const noexcept{return (frames()+24)/48;}
    void process(float* data,unsigned count,unsigned targetMs)noexcept{
        auto goal=std::min(targetMs,timing::maxAudience)*48;
        if(!filled)delay=goal;
        if(!goal&&!delay&&!blend){
            // Singers and ordinary rooms pass through untouched. A bulk
            // copy keeps the recent history ready for a mid-song role change.
            while(count){
                auto n=std::min(count,capacity-cursor);
                std::copy_n(data,2*n,pcm.get()+2*cursor);
                cursor=(cursor+n)&mask;
                filled=std::min(capacity,filled+n);
                rest-=std::min(rest,n);
                data+=2*n;count-=n;
            }
            return;
        }
        for(unsigned i=0;i<count;++i,data+=2){
            pcm[2*cursor]=data[0];pcm[2*cursor+1]=data[1];
            if(filled<capacity)++filled;
            if(rest)--rest;
            if(delay!=goal&&!blend&&!rest&&filled>delay+overlap+step){
                next=match(goal);blend=overlap;rest=spacing;
            }
            for(unsigned ch=0;ch<2;++ch){
                float a=filled>delay?sample(delay,ch):0.f;
                if(blend){
                    auto t=1.f-float(blend)/overlap;
                    a=std::lerp(a,sample(next,ch),t*t*(3-2*t));
                }
                data[ch]=a;
            }
            if(blend&&!--blend)delay=next;
            cursor=(cursor+1)&mask;
        }
    }
};

// Latch the listener reserve during a performance. A single RTT spike or
// a breath between words must not continuously retime the music.
struct AudienceBudget {
    unsigned target{};
    unsigned update(bool listening,unsigned desired){
        if(!listening)target=0;
        else if(!target||desired>=target+60)target=desired;
        return target;
    }
};
}
