#pragma once
#include "motion.h"
#include <limits>

namespace pm {
// Physical units are DIPs and seconds. The simulated position is unrestricted.
// Resistance is a reversible projection, never fed back as the next raw position.
class ScrollMotion {
public:
    enum class Mode { Rest, Wheel, Touch, Coast, Fine, Edge, Follow, Thumb };
private:
    Mode mode=Mode::Rest;
    Spring raw;
    double pending{},remaining{},limit{},viewport=1,previousTime{};
    static constexpr double scrollBounce=-.15;
    static constexpr double scrollDamping=1.-scrollBounce; // Overdamped (>1): velvet settle, zero overshoot.
    static constexpr double wheelDrag=8.6,attack=42.0,coastDrag=3.9;
    static constexpr Token edgeToken{310,scrollDamping},followToken{310,scrollDamping},fineToken{8200,scrollDamping};
    bool reduced=false;
    double clamp(double p)const{return std::clamp(p,0.,limit);}
    double extent()const{return std::clamp(viewport*.205,32.,118.);}
    double project(double x)const{
        double boundary=clamp(x),d=x-boundary;
        return boundary+d/(1+std::abs(d)/extent());
    }
    void settle(double target){
        mode=Mode::Rest;raw.jump(clamp(target));pending=remaining=0;
    }
    void edge(double bound){
        mode=Mode::Edge;raw.to(bound);pending=remaining=0;
        double maxSpeed=extent()*39;
        raw.v=std::clamp(raw.v,-maxSpeed,maxSpeed);
    }
    struct Sample {double x,v,kick;};
    // Integrate an exponentially decaying velocity plus a short input response.
    // Every wheel delta contributes exactly its distance on an unbounded surface.
    Sample coast(double dt)const{
        double drag=mode==Mode::Coast?coastDrag:wheelDrag;
        double a=std::exp(-drag*dt),b=std::exp(-attack*dt);
        double kick=pending*drag*attack/(attack-drag);
        return {raw.x+(raw.v+kick)*(1-a)/drag-kick*(1-b)/attack,
            raw.v*a+kick*(a-b),pending*b};
    }
    void freeStep(double dt){
        auto end=coast(dt);
        double bound=end.x<0?0:limit;
        bool crosses=(end.x<0&&end.v<=0)||(end.x>limit&&end.v>=0);
        if(!crosses){
            raw.x=end.x;raw.v=end.v;pending=end.kick;
            if(std::abs(raw.v)<.7&&std::abs(pending)<.01){
                if(raw.x!=clamp(raw.x))edge(clamp(raw.x));else settle(raw.goal);
            }
            return;
        }
        // Resolve the impact inside this timestep, rather than adding a frame
        // of overshoot. This is important for high-speed flings at 60 Hz.
        double lo=0,hi=dt;
        bool top=bound==0;
        if((top&&raw.x<=0)||(!top&&raw.x>=limit))hi=0;
        else for(int i=0;i<22;i++){
            double mid=(lo+hi)*.5;
            if((coast(mid).x<bound)==top)hi=mid;else lo=mid;
        }
        auto impact=coast(hi);
        raw.x=hi>0?bound:impact.x;
        raw.v=impact.v+impact.kick*wheelDrag;
        edge(bound);advance(dt-hi);
    }
public:
    float get()const{return float(project(raw.x));}
    double velocity()const{
        double f=1+std::abs(raw.x-clamp(raw.x))/extent();
        return raw.v/(f*f);
    }
    double goal()const{return clamp(raw.goal);}
    double maximum()const{return limit;}
    double page()const{return viewport;}
    Mode phase()const{return mode;}
    bool active()const{return mode!=Mode::Rest&&mode!=Mode::Touch&&mode!=Mode::Thumb;}
    bool held()const{return mode==Mode::Touch||mode==Mode::Thumb;}
    void bounds(double max,double view,bool motionOff){
        max=std::max(0.,max);view=std::max(1.,view);
        bool changed=limit!=max;
        limit=max;viewport=view;reduced=motionOff;
        if(limit<=.01){settle(0);return;}
        if(reduced){
            if(active())settle(raw.goal);
            if(raw.x!=clamp(raw.x))raw.jump(clamp(raw.x));
        }
        if(!changed)return;
        if(mode==Mode::Rest||mode==Mode::Thumb){raw.jump(clamp(raw.x));return;}
        if(mode==Mode::Edge||mode==Mode::Follow)raw.to(clamp(raw.goal));
        if(!held()&&(raw.x<0||raw.x>max)&&mode!=Mode::Fine)edge(clamp(raw.x));
    }
    void reset(){mode=Mode::Rest;previousTime=0;pending=remaining=0;limit=0;raw.jump(0);}
    void jump(double x){settle(x);}
    // Suspend a covered list at the last displayed position. Discard any
    // pending wheel impulse, fling or follow target before it reappears.
    void stop(){settle(raw.x);}
    void to(double goal){
        if(reduced){settle(goal);return;}
        if(mode==Mode::Follow&&raw.goal==clamp(goal))return;
        pending=remaining=0;raw.to(clamp(goal));mode=raw.active()?Mode::Follow:Mode::Rest;
    }
    void wheel(double delta,bool fine){
        if(limit<=.01||delta==0||held())return;
        if(reduced){settle(raw.x+delta);return;}
        if(fine){
            // Precision touchpads already deliver an OS-generated inertial tail.
            // Track their cumulative deltas with a critical spring, never fling twice.
            double from=mode==Mode::Fine?raw.goal:raw.x;
            raw.to(std::clamp(from+delta,-extent()*3,limit+extent()*3));
            mode=Mode::Fine;remaining=.072;pending=0;return;
        }
        if(mode!=Mode::Wheel)pending=0;
        if((raw.x<=0&&delta<0)||(raw.x>=limit&&delta>0)){
            raw.v+=wheelDrag*delta;edge(delta<0?0:limit);return;
        }
        // Let a reverse detent spend the prior momentum before accelerating
        // the other way. Preserve instantaneous velocity through the handoff.
        double tail=raw.v/wheelDrag+pending;
        if(tail*delta<0)pending=-raw.v/wheelDrag;
        pending+=delta;
        double cap=std::max(3*viewport,1900.);
        pending=std::clamp(pending,-cap,cap);
        raw.to(raw.x+raw.v/wheelDrag+pending);mode=Mode::Wheel;
    }
    void grab(bool thumb=false){
        pending=remaining=0;mode=thumb?Mode::Thumb:Mode::Touch;
        // A new contact catches the surface where it is. Inheriting the old
        // fling velocity makes a small reverse drag fly the wrong way.
        raw.jump(thumb?clamp(raw.x):raw.x);
    }
    void drag(double distance,double elapsed){
        if(mode!=Mode::Touch||limit<=.01)return;
        double dx=distance;
        if(reduced){raw.jump(clamp(raw.x+dx));return;}
        double elapsedSec=std::clamp(elapsed,.001,.12);
        double velocity=std::clamp(dx/elapsedSec,-8100.,8100.);
        double weight=1-std::exp(-elapsedSec/.032);
        if(velocity*raw.v<0)weight=std::max(weight,.58);
        raw.v=std::lerp(raw.v,velocity,weight);
        raw.x=std::clamp(raw.x+dx,-extent()*5,limit+extent()*5);
        raw.to(raw.x);
    }
    void thumb(double target){mode=Mode::Thumb;raw.jump(clamp(target));}
    void release(double hold=0){
        if(!held())return;
        if(mode==Mode::Thumb||reduced){settle(raw.x);return;}
        raw.v*=std::exp(-std::max(0.,hold-.016)/.03);
        if(raw.x!=clamp(raw.x)){edge(clamp(raw.x));return;}
        if(std::abs(raw.v)<30){settle(raw.x);return;}
        pending=0;mode=Mode::Coast;raw.to(raw.x+raw.v/coastDrag);
    }
    bool advance(double dt){
        if(!active()||dt<=0)return active();
        if(reduced){settle(raw.goal);return false;}
        switch(mode){
        case Mode::Wheel:case Mode::Coast:freeStep(dt);break;
        case Mode::Edge:case Mode::Follow:{
            bool returning=mode==Mode::Edge;
            double old=raw.x;
            if(!raw.step(dt,returning?edgeToken:followToken,false,.025))settle(raw.goal);
            else if(returning&&(old-raw.goal)*(raw.x-raw.goal)<0){
                // A strong inward release can cross the bound once.
                if((raw.x>0&&raw.goal==0)||(raw.x<limit&&raw.goal==limit)){
                    mode=Mode::Coast;raw.to(raw.x+raw.v/coastDrag);
                }else settle(raw.goal);
            }
            break;
        }
        case Mode::Fine:{
            double slice=std::min(dt,remaining);
            raw.step(slice,fineToken,false,.008);remaining-=slice;
            if(remaining<=0){
                if(raw.x!=clamp(raw.x))edge(clamp(raw.x));
                else if(raw.active()){mode=Mode::Follow;raw.to(clamp(raw.goal));}
                else settle(raw.goal);
                if(dt>slice)advance(dt-slice);
            }
            break;
        }
        default:break;
        }
        return active();
    }
    bool advanceTo(double time){
        if(previousTime>0&&time>previousTime)advance(time-previousTime);
        previousTime=std::max(previousTime,time);return active();
    }
};
struct ScrollThumb {
    float offset{},size{},over{},pos{},max{};
};
// Home-style elastic thumb morphing: shrinks smoothly while overscrolling
// past the top or bottom bound, keeping the outer edge pinned, then grows
// back as the spring rebounds.
inline ScrollThumb scrollThumb(const ScrollMotion& motion,float track,float viewport,
                               float minSize=36.f,float minSquish=24.f,float scale=1.f){
    float max=float(motion.maximum());
    if(max<=0||track<=1)return {};
    float raw=motion.get();
    float pos=std::clamp(raw,0.f,max);
    float over=std::abs(raw-pos)/std::max(.5f,scale);
    float base=std::min(track,std::max(std::min(track,minSize),track*viewport/(viewport+max)));
    float floor=std::min(base,minSquish);
    float size=std::max(floor,base/(1.f+over*.011f));
    return {(track-size)*pos/max,size,over,pos,max};
}
}
