#pragma once
#include "canvas.h"
#include "motion.h"
#include <numbers>

namespace pm::yada {
// Track the pointer in the card's coordinate system. The velocity survives
// direction changes, so the record settles smoothly even on a quick exit.
struct Motion {
    Spring x,y,focus,level;
    bool update(Rect area,float mx,float my,bool pointer,float rms,double dt,bool reduced){
        bool inside=pointer&&!reduced&&area.has(mx,my);
        x.to(inside?2*(mx-area.cx())/area.w:0);
        y.to(inside?2*(my-area.cy())/area.h:0);
        focus.to(inside?1:0);
        float target=reduced?0:std::clamp(3.6f*rms,0.f,1.f);
        level.to(target);
        bool live=x.step(dt,{270,.86},reduced,.0015);
        live|=y.step(dt,{270,.86},reduced,.0015);
        live|=focus.step(dt,{185,.92},reduced,.0015);
        live|=level.step(dt,target>level.get()?Token{720,.88}:Token{105,.93},reduced,.002);
        return live;
    }
};

inline float recordPhase(double position){
    return float(std::fmod(position*2,2*std::numbers::pi));
}
void record(Canvas&,Rect card,Rect disc,const Motion&,float entrance,float phase);
// Keep just the title bar artwork live when the player scene is cached.
struct Badge {
    Rect box{};
    float dx{},dy{},hover{},drawer{};
    void draw(Canvas&,float phase)const;
};
void coverLight(Canvas&,Rect bounds,float dx,float dy,float amount,float level,float phase);
}
