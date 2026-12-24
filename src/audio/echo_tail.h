#pragma once
#include "audio/audio.h"
#include <algorithm>
#include <array>
#include <memory>

namespace pm {
// Replay only previously audible samples. Consuming the capture on the first
// closed block prevents a held fader or release button from retriggering it.
class EchoTail {
    using Frame=std::array<float,2>;
    static constexpr unsigned history=Audio::rate;
    std::unique_ptr<Frame[]> tail=std::make_unique_for_overwrite<Frame[]>(history);
    unsigned writer{},saved{},span{},remaining{};
public:
    bool active()const{return remaining||saved;}
    void clear(){saved=remaining=0;}
    void process(float* data,unsigned frames,bool capture,bool release,unsigned period){
        if(capture){
            remaining=0;
            span=std::clamp(period,1u,history);
            for(unsigned i=0;i<frames;++i){
                tail[writer]={data[2*i],data[2*i+1]};
                if(++writer==history)writer=0;
            }
            saved=std::min(saved+frames,history);
            return;
        }
        if(saved){
            if(release&&saved>=Audio::rate/100){
                span=std::min(span,saved);
                remaining=span*4;
            }
            saved=0;
        }
        for(unsigned i=0;i<frames&&remaining;++i,--remaining){
            unsigned elapsed=span*4-remaining,offset=elapsed%span;
            auto& sample=tail[(writer+history-span+offset)%history];
            float edge=std::min({offset,span-1-offset,96u})/96.f;
            float amount=.5f*edge/(1u<<(elapsed/span));
            for(unsigned c=0;c<2;++c)data[2*i+c]+=sample[c]*amount;
        }
    }
};
}
