// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "motion.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <map>
#include <unordered_map>

namespace pm::osu {
// Durations in seconds. Based on osu!lazer Carousel, Panel, PanelBeatmapSet,
// StarCounter and ShearedDropdown. Transitions keep their current value on
// reversal so quick clicks don't restart an animation at its opposite end.
inline float quint(float t){
    float v=1-std::clamp(t,0.f,1.f);
    return 1-v*v*v*v*v;
}
inline float elastic(float t,float period){
    if(t<=0)return 0;
    if(t>=1)return 1;
    return 1-std::exp2(-10*t)*std::cos(6.2831853f*t/period);
}
struct Fade {
    float from{},value{};
    bool target{};
    double changed=-10;
    float step(bool next,double time,float rise,float fall,bool snap,bool& moving){
        if(next!=target){from=value;changed=time;target=next;}
        float t=snap?1.f:float(time-changed)/(next?rise:fall);
        value=std::lerp(from,float(target),quint(t));
        moving|=t<1;
        return value;
    }
};
// Coordinates are relative to a stationary crop. The image lags the
// list as it scrolls and follows the pointer locally within a hovered row.
struct ArtDrift {
    Spring localX,localY;
    float x{},y{};
    void update(float mouseX,float mouseY,float depth,float hoverX,float hoverY,
                double dt,bool snap,bool reduce,bool& moving){
        auto unit=[](float v){return std::clamp(v,-1.f,1.f);};
        localX.to(reduce?0:unit(hoverX));localY.to(reduce?0:unit(hoverY));
        moving|=localX.step(dt,{242,.91},snap||reduce,.002);
        moving|=localY.step(dt,{242,.91},snap||reduce,.002);
        x=reduce?0:10*unit(mouseX)-16*unit(localX.get());
        y=reduce?0:7*unit(mouseY)-32*unit(depth)-10*unit(localY.get());
    }
};
// The library crops to its inset pane. Aria crops to the whole window.
// Finish moving the crop before compositing any pixels from the renderer.
struct BackdropMotion {
    static constexpr float alignedAt=.50f;
    float progress{};
    // The large cover follows the pointer in window space. A list drag or
    // an Island transition owns the pointer until the gesture ends.
    static float followPointer(Spring& axis,float target,bool held,double dt,bool snap,bool& moving){
        if(held)axis.jump(axis.x);
        else axis.to(std::clamp(target,-1.f,1.f));
        moving|=axis.step(dt,{158,.93},snap,.001);
        return std::clamp(axis.get(),-1.f,1.f);
    }
    static float smooth(float t){
        t=std::clamp(t,0.f,1.f);
        return t*t*(3-2*t);
    }
    static float opacity(float stage){
        return smooth((stage-alignedAt)/(.98f-alignedAt));
    }
    float advance(bool entering,float stage,double dt,bool snap,bool& moving){
        float step=float(std::clamp(dt,0.,.04))/.24f;
        if(snap)progress=entering?1.f:0.f;
        else if(entering)progress=std::min(1.f,std::max(progress+step,stage/alignedAt));
        else progress=std::max(0.f,progress-step);
        moving|=progress!=float(entering);
        return smooth(progress);
    }
};
struct CarouselMotion {
    BackdropMotion backdrop;
    struct Group {
        float amount{},from{},extent{};
        double changed{};
        bool open{};
        Fade highlight;
        void set(bool expand,double time){
            if(open==expand)return;
            from=amount;open=expand;changed=time;
        }
        void advance(double time,bool snap,bool& moving){
            float elapsed=std::max(0.f,float(time-changed));
            // 50 ms half-life for vertical displacement. Stop at subpixel
            // precision rather than leaving a tail that keeps repainting.
            float residual=std::exp2(-elapsed/.05f);
            amount=std::lerp(float(open),from,residual);
            if(snap||std::abs(amount-float(open))*extent<.15f)amount=float(open);
            else moving=true;
            highlight.step(open,time,.4f,.4f,snap,moving);
        }
    };
    struct Row {
        Fade highlight,hover;
        ArtDrift art;
        double appeared{},seen{};
    };
    std::map<int,Group> groups;
    std::unordered_map<int,Row> rows;
    Fade menu,search;
    int menuId{},menuStart{};
    unsigned revision{};
    int selected=-1;
    double filtered=-10;
    uint64_t background{},outgoing{};
    double coverStart=-10;
    bool ambient{};
    double particleTime{};
    double lastTick{};
    float height{};
    float before(int index)const{
        float offset=0;
        for(auto& [i,g]:groups){
            if(i>=index)break;
            offset+=g.extent*g.amount;
        }
        return offset;
    }
    void update(unsigned generation,int index,float extent,double time,bool snap,bool& moving){
        if(revision!=generation){
            revision=generation;
            groups.clear();rows.clear();selected=-1;
            filtered=snap?time-1:time;
        }
        if(index!=selected){
            if(selected>=0)groups.at(selected).set(false,time);
            if(index>=0)groups[index].set(true,time);
            selected=index;
        }
        height=0;
        for(auto it=groups.begin();it!=groups.end();){
            auto& g=it->second;
            if(g.open)g.extent=extent;
            g.advance(time,snap,moving);
            height+=g.extent*g.amount;
            if(!g.open&&!g.amount&&!g.highlight.value)it=groups.erase(it);
            else ++it;
        }
        // A covered library (Pulse, Lyrics or a minimized window) does
        // not render rows. Resume them without replaying their entrance.
        double gap=time-lastTick;
        if(gap>.5)for(auto& [key,row]:rows)row.seen+=gap;
        std::erase_if(rows,[&](auto& kv){return time-kv.second.seen>.5;});
        ambient=false;
        if(!snap)particleTime+=std::clamp(time-lastTick,0.,.1);
        lastTick=time;
    }
    Row& row(int key,double time){
        auto [it,inserted]=rows.try_emplace(key);
        if(inserted)it->second.appeared=time;
        it->second.seen=time;
        return it->second;
    }
};
}
