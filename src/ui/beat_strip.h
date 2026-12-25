// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <cmath>

namespace pm {
// Track positions are in source seconds. Both lanes use the same wall clock.
struct BeatLane {
    double time,rate,bpm,phase;
    double at(double seconds)const{return time+seconds*rate;}
    double period()const{return 60/(bpm*rate);}
    double beats()const{return (time-phase)*bpm/60;}
    double nearest()const{return -std::remainder(beats(),1.)*period();}
    // A positive value means this lane is behind the reference.
    double lag(const BeatLane& reference)const{
        return std::remainder(reference.beats()-beats(),1.)*period();
    }
};
}
