// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "ui/flow.h"
#include "plugins/store.h"
#include "motion.h"

namespace pm::storeMotion {
// Only structural changes start a transition. Playback ticks, requests,
// pointer motion and settings writes must not restart the page entrance.
struct Route {
    std::string id,category;
    plugins::Operation section=plugins::Overview,filter=plugins::Browse,confirm=plugins::Cancel;
    int file{},sheet{},gallery{};
    bool operator==(const Route&)const=default;
    bool code()const{return section==plugins::Code&&confirm==plugins::Cancel;}
    static Route read(const plugins::Store& s){
        return {s.selected,s.category,s.section,s.filter,s.confirm,s.file,s.sheet,s.gallery};
    }
};
enum class Change {Entry,Filter,Open,Back,Tab,Editor,File,Prompt,Gallery};
inline int rank(plugins::Operation filter){
    using namespace plugins;
    return filter==Browse?0:filter==Categories?1:filter==Installed?2:3;
}
struct Transition {
    Route route;
    Change kind=Change::Entry;
    float progress=1,direction=1;
    double elapsed{},duration{};
    bool seen{};
    bool active()const{return progress<1;}
    bool advance(const plugins::Store& s,double dt,bool immediate){
        bool changed=!seen||route.id!=s.selected||route.category!=s.category||
            route.section!=s.section||route.filter!=s.filter||route.confirm!=s.confirm||
            route.file!=s.file||route.sheet!=s.sheet||route.gallery!=s.gallery;
        if(changed){
            auto next=Route::read(s);
            direction=1;
            if(!seen)kind=Change::Entry;
            else if(route.id!=next.id){
                kind=next.id.empty()?Change::Back:Change::Open;
                if(kind==Change::Back)direction=-1;
            }else if(route.confirm!=next.confirm){
                kind=Change::Prompt;
                direction=next.confirm==plugins::Cancel?-1.f:1.f;
            }else if(route.section!=next.section){
                kind=route.code()||next.code()?Change::Editor:Change::Tab;
                direction=next.section<route.section?-1.f:1.f;
            }else if(route.file!=next.file||route.sheet!=next.sheet){
                kind=Change::File;
                direction=next.file<route.file||next.sheet<route.sheet?-1.f:1.f;
            }else if(route.gallery!=next.gallery)kind=Change::Gallery;
            else{
                kind=Change::Filter;
                direction=rank(next.filter)<rank(route.filter)?-1.f:1.f;
            }
            seen=true;
            route=std::move(next);
            duration=kind==Change::Open||kind==Change::Back?.39:kind==Change::File?.17:kind==Change::Tab||kind==Change::Filter?.235:
                     kind==Change::Prompt?.22:.32;
            elapsed=0;
        }else elapsed+=std::clamp(dt,0.,.05);
        if(immediate)elapsed=duration;
        progress=duration>0?float(std::min(1.,elapsed/duration)):1.f;
        return changed;
    }
    float remaining(int index=0)const{
        const float lag=std::clamp(index,0,7)*.045f;
        float t=1-std::clamp((progress-lag)/(1-lag),0.f,1.f);
        return t*t*t;
    }
    flow::Pose enter(Rect box,int index=0)const{
        if(!active())return {};
        float t=remaining(index);
        bool child=index>0;
        float dx=child||kind==Change::Entry||kind==Change::Prompt?0.f:direction*t*
            (kind==Change::File?15.f:kind==Change::Open||kind==Change::Back?55.f:29.f);
        float dy=child?19.f:kind==Change::Prompt?direction*24.f:kind==Change::Entry?17.f:0.f;
        float shrink=t*(child?.018f:kind==Change::Open||kind==Change::Prompt?.033f:0.f);
        return {dx+box.cx()*shrink,dy*t+box.cy()*shrink,1-shrink};
    }
};
// Track both ends, so tabs with different widths can reverse in flight.
struct Indicator {
    Spring left,top,right;
    bool ready{};
    Rect update(Rect goal,double dt,bool snap,bool& moving){
        if(!ready||snap){
            left.jump(goal.x);top.jump(goal.y);right.jump(goal.r());ready=true;
        }
        left.to(goal.x);top.to(goal.y);right.to(goal.r());
        const double step=std::clamp(dt,0.,1./30.);
        moving|=left.step(step,{650,.94},snap,.02);
        moving|=right.step(step,{650,.94},snap,.02);
        moving|=top.step(step,{650,.94},snap,.02);
        return {left.get(),top.get(),std::max(1.f,right.get()-left.get()),goal.h};
    }
};
// All anchors are in client DIPs. The destination is measured again each
// frame, so it follows the real row even during a scroll or a reversal.
struct Flight {
    std::string id;
    Rect from{},to{},last{};
    float coverFrom{},coverTo{},coverNow{};
    bool featured{};
    void launch(std::string owner,Rect source,bool banner){
        const bool reverse=id==owner&&last.w>0;
        from=reverse?last:source;
        coverFrom=reverse?coverNow:float(banner);
        id=std::move(owner);
        to={};
    }
    Rect sample(float progress){
        float t=1-std::pow(1-std::clamp(progress,0.f,1.f),3.f);
        float arc=4*t*(1-t);
        auto r=mix(from,to,t);
        const float distance=std::hypot(from.cx()-to.cx(),from.cy()-to.cy());
        const float lift=std::min(48.f,distance*.105f)*arc;
        r=r.move((to.cy()>from.cy()?1.f:-1.f)*lift*.62f,-lift*.64f);
        const float swell=1+.085f*arc;
        coverNow=std::lerp(coverFrom,coverTo,flow::smooth(t));
        return last=r.center(r.w*swell,r.h*swell);
    }
};
struct State {
    Transition scene;
    Flight flight;
    Rect tappedArt{},header{},tap{};
    double tappedAt=-1;
    int tapKey{};
    Canvas::Pane outgoing;
    Indicator tabs,categories,files,rail;
    Indicator choices[48];
    Spring groups[4]{1,1,1,1};
    Rect viewport{},blendClip{};
    float listScroll{};
    bool listSaved{},apple{};
};
}
