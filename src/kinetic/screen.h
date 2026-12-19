// SPDX-License-Identifier: GPL-3.0-only
// The eight events implemented in the JIZURA 0.14.0 frame renderer (MIT)
// have no per-recipe draw routine. Keep their 24 Hz geometry independent
// of the native compositing target to allow exact reference tests.
#pragma once
#include "kinetic/values.h"

namespace pm::kinetic::expr {
struct ScreenEvent {
    struct Patch {
        double sx{},sy{},w{},h{},x{},y{},scale=1,opacity=1;
        int difference{}; // 1 = ghost A, 2 = ghost B
    };
    std::array<Patch,12> patches{};
    unsigned count{};
    double dx{},dy{},dx2{},dy2{},opacity{};
    int columns{},rows{};
    bool invert{};
};
inline ScreenEvent eventAt(V root,Text name,double w,double h,double time,double k,double amp,double beatSince){
    ScreenEvent out;
    const double ticks=time*24,u=h/1080;
    const auto step=uint32_t(std::floor(ticks));
    const V r=root[L"r"_k],rs=root[L"rs"_k],rr=root[L"rr"_k];
    if(name==L"chroma"){
        const double spike=ticks<=14?amp*std::pow(.55,ticks):0;
        const double pulse=beatSince>=0&&beatSince<.25?.9*std::exp(-16*beatSince):0;
        const double amount=.7*(1+spike+pulse)*u;
        out.dx=-3.4*amount;out.dy=-1.3*amount;
        out.dx2=3.2*amount;out.dy2=1.9*amount;
    }else if(name==L"shake"){
        const double a=ticks<=14?amp*std::pow(.62,ticks)*u:0;
        out.dx=rs({step,71}).number()*a*16;
        out.dy=rs({step,72}).number()*a*11;
    }else if(name==L"slice"){
        const auto n=6+uint32_t(root[L"h"_k]({step,3}).number())%7;
        double y=0;
        for(unsigned i=0;i<n&&y<h;++i){
            const double strip=std::max(2.,h*rr({.01,.12,step,i,1}).number());
            if(r({step,i,2}).number()<.55){
                double x=rs({step,i,3}).number()*w*.06*amp;
                if(x)out.patches[out.count++]={0,y,w,strip,x,y};
            }
            y+=strip+h*rr({0,.08,step,i,4}).number();
        }
    }else if(name==L"block"){
        for(int i=0;i<9;++i){
            const double pw=w*rr({.05,.3,step,i,5}).number(),ph=h*rr({.01,.07,step,i,6}).number();
            const double x=r({step,i,7}).number()*(w-pw),y=r({step,i,8}).number()*(h-ph);
            const double sx=std::clamp(x+rs({step,i,9}).number()*w*.08,0.,w-pw);
            const double sy=std::clamp(y+rs({step,i,10}).number()*h*.04,0.,h-ph);
            auto& p=out.patches[out.count++];
            p={sx,sy,pw,ph,x,y};
            if(r({step,i,11}).number()<.35)p.difference=r({step,i,12}).number()<.5?1:2;
        }
    }else if(name==L"invert")out.invert=true;
    else if(name==L"flash")out.opacity=.92*std::pow(1-k,1.5);
    else if(name==L"zoom"){
        const double a=amp*(1-k);
        for(int i=1;i<=6;++i){
            const double s=1+i*.022*a;
            out.patches[out.count++]={0,0,w,h,(w-w*s)/2,(h-h*s)/2,s,.2*(1-i/7.)*std::min(1.,a*1.3)};
        }
    }else if(name==L"mosaic"){
        out.columns=std::max(8,int(std::round(w/42)));
        out.rows=std::max(8,int(std::round(h/42)));
        out.opacity=.85*(1-k);
    }
    return out;
}
}
