#pragma once
#include <algorithm>
#include <array>
#include <span>
#include <cmath>

namespace pm::groups {
// AndroidX ConnectedButtonGroupSmallTokens + ButtonGroupDefaults.ExpandedRatio.
constexpr float gap=2.f,inner=8.f,pressed=4.f,expanded=.15f;
constexpr size_t capacity=16;
struct State {
    float hover{},down{},checked{},weight=1,minimum=36;
};
struct Cell {
    float start{},size{},leading{},trailing{};
};
// The distance transferred across each seam is antisymmetric, so the outside
// frame never moves. Only immediate neighbors lend width. Simultaneous inputs
// share the lender's available padding instead of shifting its hit target away.
inline void distribute(float main,float cross,bool vertical,std::span<const State> inputs,std::span<Cell> cells){
    const auto count=inputs.size();
    if(!count||count>capacity||cells.size()<count)return;
    std::array<float,capacity> gaps{},size{},give{},desired{},lend{},minSize{};
    float free=main,sum=0,totalMin=0;
    for(size_t i=0;i<count;i++){
        auto& a=inputs[i];
        if(i+1<count){
            auto& b=inputs[i+1];
            gaps[i]=gap+std::clamp((a.checked+b.checked)*.52f+(a.hover+b.hover)*.33f
                -(a.down+b.down)*.65f,-.75f,1.4f);
            free-=gaps[i];
        }
        totalMin+=a.minimum;sum+=a.weight;
    }
    if(free<=0||sum<=0)return;
    float remaining=free,unfrozen=sum;
    for(size_t i=0;i<count;i++){
        minSize[i]=inputs[i].minimum*std::min(1.f,free/std::max(1.f,totalMin));
    }
    // Freeze any item whose label/minimum exceeds its weighted share.
    for(size_t pass=0;pass<count&&unfrozen>.0001f;++pass){
        bool changed=false;
        for(size_t i=0;i<count;++i){
            if(size[i]||inputs[i].weight*remaining/unfrozen>=minSize[i])continue;
            size[i]=minSize[i];remaining-=size[i];unfrozen-=inputs[i].weight;changed=true;
            if(unfrozen<=.0001f)break;
        }
        if(!changed)break;
    }
    for(size_t i=0;i<count;i++){
        auto a=inputs[i];if(!size[i])size[i]=a.weight*remaining/std::max(.0001f,unfrozen);
        desired[i]=size[i]*std::clamp(a.down*expanded+.065f*a.checked+.026f*a.hover,-.02f,.20f);
        if(i&&i+1<count)desired[i]*=.5f;
    }
    for(size_t i=0;i+1<count;i++){
        give[i]=desired[i]-desired[i+1];
        lend[give[i]>0?i+1:i]+=std::abs(give[i]);
    }
    for(size_t i=0;i+1<count;i++){
        size_t donor=give[i]>0?i+1:i;
        give[i]*=std::clamp((size[donor]-minSize[donor])/std::max(.0001f,lend[donor]),0.f,1.f);
    }
    float x=0;
    for(size_t i=0;i<count;i++){
        auto& a=inputs[i];
        float width=size[i]+give[i]-(i?give[i-1]:0);
        if(i+1==count)width=main-x;
        float full=std::min(cross,width)*.5f;
        float hover=std::clamp(a.hover,0.f,1.f);
        float base=std::min(full,inner+(vertical?2.f:3.f)*hover);
        float active=std::lerp(base,full,std::clamp(a.checked,0.f,1.f));
        float radius=std::clamp(std::lerp(active,pressed,a.down),2.f,std::max(2.f,full));
        cells[i]={x,width,i==0?full:radius,i+1==count?full:radius};
        x+=width+gaps[i];
    }
}
}
