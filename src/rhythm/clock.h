#pragma once
#include <algorithm>
#include <cmath>

namespace pm::rhythm {
// Position of the last sample handed to the output and the estimated
// steady-clock time it will play. One mapping serves both drawing and input.
class PlayClock {
    double anchor{},limit{},sampleWall{},lastSync{},current{};
public:
    bool ready()const{return sampleWall!=0;}
    double position()const{return current;}
    void sync(double wall,double sourceEnd,double playsAt,double speed){
        if(playsAt<=sampleWall)return;
        double origin=playsAt-sourceEnd/speed;
        // Filter scheduling jitter once per new audio sample. A long stall
        // or resume must re-anchor before advancing any judgements.
        double drift=origin-anchor;
        if(!ready()||std::abs(drift)>.035)anchor=origin;
        else anchor+=drift*(1-std::exp2(-std::max(0.,wall-lastSync)/.050));
        limit=sourceEnd;
        sampleWall=playsAt;
        lastSync=wall;
    }
    double advance(double wall,double speed){
        // Never extrapolate into an underrun or let a late callback
        // make an approach circle expand again.
        current=std::max(current,std::min(limit,(wall-anchor)*speed));
        return current;
    }
    double event(double wall,double speed)const{
        // Convert the original message time, including messages delivered
        // together after a slow Present. A stalled source stays stopped.
        return std::clamp((wall-anchor)*speed,0.,current);
    }
};
}
