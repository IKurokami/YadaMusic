#pragma once
#include "motion.h"
#include <algorithm>
#include <cmath>

namespace pm::rail {
inline constexpr int count=7;
inline constexpr float top=60;
inline float width(float w,bool bigSur=false){
    if(bigSur)return w>=820?std::clamp(w*.17f,170.f,226.f):76.f;
    return w<740?64.f:72.f;
}
// Reserve independent lanes for the page title and page-specific commands.
// Both search and playback stay inside the centre lane until editing starts.
struct MusicBar {
    float left,centre,width;
    explicit MusicBar(float w){
        left=std::max(138.f,rail::width(w,true)+16);
        float available=w-16-left;
        float pad=std::clamp((available-230.f)*.5f,0.f,194.f);
        width=std::min(526.f,available-2*pad);
        float right=std::clamp(available-width-pad,0.f,194.f);
        centre=std::clamp((w+rail::width(w,true))*.5f,
                          left+pad+width*.5f,std::max(left+pad+width*.5f,w-16-right-width*.5f));
    }
};
inline int nearest(float position){return std::clamp(int(std::floor(position+.5f)),0,count-1);}
// Times are relative to impact. The drop arrives before the ink spreads.
struct Splash {
    static constexpr float flight=.13f, release=.16f;
    double impact=-10,leave=-10;
    bool inside=false,down=false;
    void update(double now,bool over,bool press){
        if(over&&!inside&&now>=leave){
            impact=now+flight;
            leave=now;
        }
        if(press&&!down){
            // A click catches the falling drop, or ripples the existing ink.
            if(impact>now||now-impact>.32)impact=now;
            leave=now+.30;
        }
        if(!over&&inside){
            if(now<impact){*this={};return;}
            leave=std::max(leave,now);
        }
        inside=over;
        down=press;
    }
    float age(double now)const{return float(now-impact);}
    float retreat(double now)const{
        return inside?0.f:std::clamp(float(now-leave)/release,0.f,1.f);
    }
    bool animating(double now)const{
        return age(now)<.72f||(!inside&&now<leave+release);
    }
};
// One continuous strip. Reversing Back retains both position and velocity.
struct StoreSlide {
    Spring position;
    bool seen=false;
    bool advance(bool store,double dt,bool reduce){
        if(!seen||reduce)position.jump(store);
        seen=true;
        position.to(store);
        return position.step(std::min(dt,1./30.),{555,1},reduce,.0006);
    }
    float offset(bool store,float width)const{return ((store?1.f:0.f)-position.unit())*width;}
};
struct Track {
    float w,pitch,start;
    Track(float windowWidth,float height,bool bigSur=false,int extra=0):
        w(width(windowWidth,bigSur)),pitch(bigSur?
            std::clamp((height-160)/(count+1+extra),extra?23.f:40.f,76.f):
            std::clamp((height-top-80)/(count+1+extra),extra?23.f:36.f,62.f)),start(bigSur?88.f:top){}
    float row(int slot)const{return start+pitch*slot;}
    float center(int slot)const{return row(slot)+(pitch-4)*.5f;}
    int hit(float x,float y)const{
        if(x<0||x>=w||y<start||y>=row(count))return -1;
        return std::min(count-1,int((y-start)/pitch));
    }
    bool within(float x)const{return x>=-40&&x<=w+48;}
    // Keep the initial grab point, including a grab on a label. Phase out
    // that offset over one row so the pointer can always reach both ends.
    float position(int slot,float downY,float y)const{
        float delta=(y-downY)/pitch;
        float bias=std::clamp((downY-center(slot))/pitch,-.5f,.55f);
        float value=slot+delta+bias*std::min(1.f,std::abs(delta));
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
