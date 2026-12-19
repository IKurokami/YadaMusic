#pragma once
#include <algorithm>
#include <cmath>

namespace pm::rail {
inline constexpr int count=7;
inline constexpr float top=88;
inline float width(float w){return w<740?76.f:98.f;}
inline int nearest(float position){return std::clamp(int(std::floor(position+.5f)),0,count-1);}
struct Track {
    float w,pitch;
    Track(float windowWidth,float height):
        w(width(windowWidth)),pitch(std::clamp((height-173)/count,54.f,82.f)){}
    float row(int slot)const{return top+pitch*slot;}
    float center(int slot)const{return row(slot)+(pitch-4)*.5f;}
    int hit(float x,float y)const{
        if(x<0||x>=w||y<top||y>=row(count))return -1;
        return std::min(count-1,int((y-top)/pitch));
    }
    bool within(float x)const{return x>=-40&&x<=w+48;}
    // Keep the initial grab point, including a grab on a label. Phase out
    // that offset over one row so the pointer can always reach both ends.
    float position(int start,float downY,float y)const{
        float delta=(y-downY)/pitch;
        float bias=std::clamp((downY-center(start))/pitch,-.5f,.55f);
        float value=start+delta+bias*std::min(1.f,std::abs(delta));
        float edge=std::clamp(value,0.f,float(count-1));
        float extra=value-edge;
        return edge+extra/(1.f+8.f*std::abs(extra));
    }
};
struct Frame {float shift,scale;};
inline Frame frame(float position,int slot,float height){
    // The two visible pages travel as one strip. A smoothstep component
    // slows it near the centre of a stop without ever losing contact.
    float t=position-std::floor(position);
    float linear=position-slot;
    float travel=linear+.68f*t*(1-t)*(2*t-1);
    float distance=std::min(1.f,std::abs(travel));
    return {travel*(height+6.f),1.f-.027f*distance};
}
}
