#pragma once
#include "groups.h"
#include <algorithm>
#include <cmath>
#include <array>
#include <cstdint>

namespace pm::overview {
// Estimate vertical speed from the times of the input events. Rendering a
// frame or decoding cover art between events must not turn a flick into a
// hold. Unsigned subtraction also handles a Win32 message clock rollover.
struct Swipe {
    struct Sample { uint32_t ms{};float y{}; };
    std::array<Sample,16> samples{};
    unsigned count=0;
    void push(uint32_t ms,float y){
        if(count&&samples[(count-1)%samples.size()].ms==ms){
            samples[(count-1)%samples.size()].y=y;
            return;
        }
        samples[count++%samples.size()]={ms,y};
    }
    float speed(uint32_t now,float y)const{
        float value=0;
        for(unsigned i=0;i<std::min(count,unsigned(samples.size()));++i){
            auto& s=samples[(count-1-i)%samples.size()];
            auto age=now-s.ms;
            if(age>74&&i)break;
            if(age>=6)value=(y-s.y)*1000.f/age;
            if(age>=55)break;
        }
        return std::clamp(value,-2400.f,2400.f);
    }
};
inline float smooth(float v){
    v=std::clamp(v,0.f,1.f);
    return v*v*(3-2*v);
}
// Recents always groups to the right, even when the player was below the
// page. Expand borders in screen units after scaling the face.
inline groups::Corners cardCorners(groups::Corners page,float progress,float scale,float outset=0){
    auto t=smooth(progress);
    auto row=[&](groups::Ends edges){
        return groups::Ends{std::lerp(edges.leading,page.top.leading,t)*scale+outset,
                            std::lerp(edges.trailing,groups::inner,t)*scale+outset};
    };
    return {row(page.top),row(page.bottom)};
}
inline float pull(float travel,float height){
    float u=std::max(0.f,travel/std::max(1.f,height*.34f));
    constexpr float threshold=.55f;
    if(u<threshold)return u;
    return 1.f-(1.f-threshold)*std::exp(-(u-threshold)/(1.f-threshold));
}
struct Card {
    float x,scale,y,depth,zoom,drift;
};
// Card positions in fractions of the viewport stride. Newer pages overlap
// older ones on the left. The centre slope is one, so the active page tracks
// a drag without gaining speed as its neighbours move into the background.
inline Card pose(float distance,float lag,float progress){
    float depth=smooth(std::abs(distance));
    float delayed=std::clamp(lag,-.85f,.85f)*progress;
    float bend=depth*progress;
    float x=distance+.073f*bend-delayed*depth*.13f;
    float scale=1-.105f*bend-.018f*delayed*delayed;
    float y=12*bend-5*delayed*distance;
    float drift=std::clamp(-.78f*distance+.9f*delayed,-1.f,1.f);
    float zoom=progress*(.049f*depth+.043f*std::abs(delayed));
    return {x,scale,y,depth,zoom,drift};
}
inline int remainingFocus(int selected,int removed,int count){
    return std::clamp(selected-int(removed<selected),0,std::max(0,count-2));
}
inline bool dismiss(float travel,double speed,float height,uint32_t elapsed){
    // A coalesced down/move/up can share one timestamp. Require deliberate
    // travel before trusting either that flick or a high velocity sample.
    if(travel<28)return false;
    if(speed==0&&elapsed<=32&&travel>=40)return true;
    return travel+speed*.13>std::min(height*.19f,180.f);
}
}
