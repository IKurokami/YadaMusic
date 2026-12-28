#pragma once
#include "groups.h"
#include "motion.h"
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
inline bool spread(float width,float height){return width>=980&&height>=560;}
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
// Measure the pull from the actual grab point to the rim, in DIPs.
// The top edge may already be touching when the finger is still far away.
struct Tether {
    Spring response;
    float approach{},pressure{},grip=.6f,travel{},contact{},wave{};
    void grab(float top,float bottom,float y,float h){
        contact=std::max(16.f,top-bottom);
        travel=std::max({64.f,contact,y-bottom});
        grip=std::clamp((y-top)/std::max(1.f,h),.18f,.94f);
    }
    float onset()const{return std::max(contact*.82f,travel*.32f);}
    float progress(float up)const{return std::clamp(up/std::max(1.f,travel),0.f,1.f);}
    // A deliberate flick can finish early, but a short tug always returns.
    bool commit(float up,double speed,uint32_t elapsed)const{
        if(up<52||speed<-240)return false;
        float p=progress(up);
        if(p>=.67f)return true;
        return p>=.34f&&(speed>920||(speed==0&&elapsed<=32));
    }
    float trailingDistance(float up)const{
        float d=std::max(0.f,up-onset());
        return .66f*d*d/(d+22.f);
    }
    void pull(float up){
        float start=onset();
        float ease=smooth((up-start)/std::max(1.f,travel-start));
        approach=ease*ease;
        pressure=smooth((progress(up)-.65f)/.35f);
        response.to(approach);
    }
    float strength()const{return std::max(approach,response.unit());}
    bool step(double dt,bool reduce){
        bool moving=response.step(dt,{365,1.0},reduce,.0003);
        if(strength()>0&&!reduce){
            wave=std::fmod(wave+float(dt)*(4.6f+pressure*3),6.2831853f);
            return true;
        }
        return moving;
    }
};
// A short chain transmits acceleration in both directions. Snapshot the
// neighbours before integration so reversing the draw order has no effect.
struct StackMotion {
    Spring open,slide;
    double nextOpen{},nextSlide{};
    void target(double lift,double pan,const StackMotion* front,const StackMotion* back){
        auto couple=[&](double goal,Spring StackMotion::*member){
            if(front)goal+=.24*((front->*member).x-goal);
            if(back)goal+=.075*((back->*member).x-goal);
            return goal;
        };
        nextOpen=couple(lift,&StackMotion::open);
        nextSlide=couple(pan,&StackMotion::slide);
    }
    bool advance(double dt,int rank,bool reduce){
        double mass=1+.10*std::min(rank,4);
        open.to(nextOpen);slide.to(nextSlide);
        bool moving=open.step(dt,{610/mass,.72},reduce,.0003);
        return slide.step(dt,{535/mass,.81},reduce,.0003)||moving;
    }
};
// Advance from the held silhouette, including when the head is already
// inside the horizon. The tail starts slowly and never reverses direction.
struct Absorption {
    float head,tail,phase;
    static Absorption at(float time,float held){
        float tip=smooth(time/.305f);
        float pull=std::clamp(time/.91f,0.f,1.f);
        return {std::lerp(held,1.f,tip),pull*pull*(1.85f-.85f*pull),
                std::lerp(.255f*held,1.f,time)};
    }
};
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
    // Compress the older side of the deck, keeping the front card's
    // derivative at one on both sides of the centre.
    float tucked=distance;
    if(distance<0)tucked=.12f*std::expm1(6.8f*distance)+.52f*std::expm1(.354f*distance);
    float x=std::lerp(distance,tucked,progress)-delayed*depth*.09f;
    float scale=1-.091f*bend-.043f*smooth(-distance-1)*progress-.018f*delayed*delayed;
    float y=11*bend-4*delayed*std::clamp(distance,-2.f,2.f);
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
