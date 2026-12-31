// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <algorithm>
#include <cmath>
#include <numbers>

namespace pm::vinyl {
inline constexpr double tau=2*std::numbers::pi;
inline double spin(double angle,double seconds,float speed){
    // A 33 1/3 RPM record completes a turn every 1.8 seconds.
    return std::fmod(angle+std::max(0.,seconds)*tau/1.8*speed,tau);
}
// The spindle is (579,503), the pivot (1222,279) in the plinth artwork.
// Solve the triangle for the angle that keeps the stylus on the groove.
// Coordinates are in original texture pixels, independent of window DPI.
inline constexpr float tubeScale=.45f;
inline float tracking(float progress){
    constexpr float dx=643,dy=224,tipX=23*tubeScale,tipY=1436*tubeScale;
    const float distance=std::hypot(dx,dy),length=std::hypot(tipX,tipY);
    const float radius=std::lerp(444.f,225.f,std::clamp(progress,0.f,1.f));
    const float arc=std::acos((distance*distance+length*length-radius*radius)/(2*distance*length));
    return (std::atan2(dx,dy)-std::atan2(tipX,tipY)-arc)*float(360/tau);
}
// Invert tracking() using the same hinge and stylus geometry. The angular
// grab offset lets the user hold either the tube or the cartridge.
inline float groove(float degrees){
    const float a=degrees*float(tau/360);
    const float x=643-tubeScale*(23*std::cos(a)+1436*std::sin(a));
    const float y=-224+tubeScale*(1436*std::cos(a)-23*std::sin(a));
    return std::clamp((444-std::hypot(x,y))/219,0.f,1.f);
}
struct Arm {
    float x{},y{},unit{},tilt{},sweep{};
    float direction(float px,float py)const{
        return std::atan2(x-px,py-y)*float(360/tau)-tilt;
    }
    bool hit(float px,float py,bool touch)const{
        if(unit<=0)return false;
        const float a=(sweep+tilt)*float(tau/360);
        const float along=(py-y)*std::cos(a)-(px-x)*std::sin(a);
        const float across=(px-x)*std::cos(a)+(py-y)*std::sin(a);
        const float radius=std::max(touch?17.f:9.f,unit*39);
        return along>=98*unit&&along<=650*unit+radius&&std::abs(across)<=radius;
    }
    float pull(float px,float py,float offset)const{
        return std::clamp(direction(px,py)-offset,0.f,tracking(1));
    }
};
inline float ease(float t){
    t=std::clamp(t,0.f,1.f);
    return t*t*(3-2*t);
}
// The two halves mirror each other so a rapid second selection can
// reverse an incoming disc without making the platter jump.
struct Exchange {
    float phase=1;
    void select(){
        if(phase>.5f)phase=1-phase;
    }
    bool active()const{return phase<1;}
    float half()const{return std::min(phase,1-phase);}
    float away()const{return ease((half()-.145f)/.32f);}
    float lift()const{return ease((half()-.10f)/.13f)*(1-ease((half()-.33f)/.12f));}
    float open()const{return ease((half()-.06f)/.16f);}
    float flip()const{return ease((half()-.40f)/.1f);}
    void advance(double seconds){phase=std::min(1.f,phase+float(seconds/1.54));}
};
}
