#pragma once
#include "audio/audio.h"
#include <cmath>

namespace pm::automix {
// Keep the beat grid independent of the slider. In particular, dragging
// across a tempo boundary must never halve playback speed.
struct Tempo {
    double grid=1,rate=1;
    int target{},minimum{},maximum{};
};
inline Tempo tempo(const AutoRemix& opt,double bpm,Id token=0){
    Tempo out;
    if(!opt.mode||!(bpm>0))return out;
    bool dance=opt.mode==AutoRemix::Vinahouse;
    if(dance&&bpm<79)out.grid=2;
    double base=bpm*out.grid;
    out.minimum=int(std::ceil(base*.85));
    out.maximum=int(std::floor(base*1.35));
    if(opt.manual(token)){
        // A slow song uses double time only on the Vinahouse grid.
        double from=opt.manualMode==AutoRemix::Vinahouse&&bpm<79?2.:1.;
        int target=int(std::round(opt.manualBpm*out.grid/from));
        out.target=std::clamp(target,out.minimum,out.maximum);
        out.rate=out.target/base;
    }else if(dance){
        // Energize slower material but never slow a fast track to fit a preset.
        double preferred=std::clamp(std::round(base*1.10),130.,155.);
        out.rate=std::clamp(preferred/base,1.,1.25);
        out.target=int(std::round(base*out.rate));
    }else{
        // Mashup follows A. Match B only during a compatible overlap.
        out.target=int(std::round(base));
    }
    return out;
}
inline bool canMatch(const AutoRemix& opt,double follow,double normal){
    const bool dance=opt.mode==AutoRemix::Vinahouse;
    return follow>=(dance?1.:.97)&&follow<=(dance?1.25:1.1)&&
           std::abs(follow/normal-1)<=.065;
}
}
