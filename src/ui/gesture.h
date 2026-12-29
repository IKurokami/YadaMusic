#pragma once
#include <algorithm>
#include <cmath>

namespace pm::gesture {
// Use logical pixels throughout. Give near-diagonal starts a little more
// travel before locking, then keep the same axis until the pointer lifts.
enum class Axis { Pending, Horizontal, Vertical };
inline Axis direction(float dx,float dy,bool contact,bool end){
    float x=std::abs(dx),y=std::abs(dy);
    float slop=contact?8.f:5.5f;
    float distance2=x*x+y*y;
    if(distance2<slop*slop)return Axis::Pending;
    if(!end&&distance2<4*slop*slop&&std::max(x,y)<1.25f*std::min(x,y))return Axis::Pending;
    return x>1.08f*y?Axis::Horizontal:Axis::Vertical;
}
// Never let a short jitter commit a navigation, even at high input rates.
// A deliberate swipe should take a similar hand movement on a wide monitor.
inline bool commit(float distance,double velocity,float span){
    float threshold=std::clamp(.24f*span,72.f,152.f);
    return distance>=28.f&&distance+std::clamp(velocity,-1800.,1800.)*.115>=threshold;
}
inline float resistance(float distance,float reach=36.f){
    return distance/(1.f+std::abs(distance)/reach);
}
// Windows can alternate sub-detents with whole detents during one
// precision scroll. Buffer only the first few units to reject diagonal
// noise, then preserve every delta on the chosen axis through inertia.
struct WheelStream {
    double last=-1;
    int dx{},dy{};
    Axis axis=Axis::Pending;
    bool precision{};
    int filter(double time,int delta,bool horizontal,bool fine){
        if(time-last>.195)*this={};
        last=time;
        precision|=fine;
        if(!precision)return delta;
        Axis input=horizontal?Axis::Horizontal:Axis::Vertical;
        if(axis!=Axis::Pending)return axis==input?delta:0;
        (horizontal?dx:dy)+=delta;
        int x=std::abs(dx),y=std::abs(dy);
        if(std::max(x,y)<5||(std::max(x,y)<16&&std::max(x,y)*4<std::min(x,y)*5))return 0;
        axis=x>y?Axis::Horizontal:Axis::Vertical;
        return axis==Axis::Horizontal?dx:dy;
    }
};
// WM_MOUSEHWHEEL includes the precision touchpad's inertial tail. Count a
// continuous horizontal sweep once, ignoring diagonal noise while scrolling.
struct WheelTabs {
    double last=-1,across{},down{};
    bool latched{};
    int step(double time,double detents,bool fine,bool horizontal){
        if(!fine){
            *this={};
            return !horizontal||detents==0?0:detents>0?1:-1;
        }
        if(time-last>.195)*this={};
        last=time;
        if(latched)return 0;
        if(!horizontal){down+=std::abs(detents);return 0;}
        across+=detents;
        if(std::abs(across)<1.15||std::abs(across)<down*1.6)return 0;
        latched=true;
        return across>0?1:-1;
    }
};
}
