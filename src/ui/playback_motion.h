#pragma once
#include "scroll.h"

namespace pm::playbackMotion {
// Only the subpixel tail of an automatic follow can ride the media clock.
// A new line starts with zero velocity but still has a large displacement.
inline bool settling(const ScrollMotion& list,float scale){
    return list.phase()==ScrollMotion::Mode::Follow&&
        std::abs(list.goal()-list.get())*scale<.5&&std::abs(list.velocity())*scale<12;
}
// Use whole refresh intervals so steady playback doesn't alternate between
// short and long frames. Zero leaves scheduling at the monitor's native rate.
inline double period(double hz,bool idle,bool playbackOnly,bool live){
    if(!idle||!playbackOnly||live||hz<120)return 0;
    return std::floor(hz/60.)/hz;
}
}
