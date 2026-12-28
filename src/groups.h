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
// Connected lists keep the silhouette of the group when a middle row is
// selected. A lifted item can temporarily round off as it clears its peers.
struct Ends {float leading,trailing;};
inline Ends ends(int index,int count,float outer,float seam,float lift=0){
    auto inside=std::lerp(std::min(seam,outer),outer,std::clamp(lift,0.f,1.f));
    return {index==0?outer:inside,index+1==count?outer:inside};
}
// When a vertical grouped list is scrolled past its real top or bottom,
// promote the first and last visible rows to rounded outer ends so the
// visible group never loses its rounded silhouette.
inline Ends clipEnds(Ends outline,float rowTop,float rowBottom,float viewTop,float viewBottom,float outer){
    float h=std::max(1.f,rowBottom-rowTop);
    float band=std::min(h*.55f,36.f);
    if(band<=.5f)return outline;
    auto smooth=[](float t){t=std::clamp(t,0.f,1.f);return t*t*(3-2*t);};
    float asTop=smooth(1.f-(rowTop-viewTop)/band);
    float asBottom=smooth(1.f-(viewBottom-rowBottom)/band);
    return {std::max(outline.leading,std::lerp(outline.leading,outer,asTop)),
            std::max(outline.trailing,std::lerp(outline.trailing,outer,asBottom))};
}
// Mixed switches, sliders and text rows can have different heights.
// Advance before culling so scrolling never rounds off a middle item.
struct Stack {
    int count=1,index=0;
    Ends next(float outer=22,float seam=6){
        auto outline=ends(index++,count,outer,seam);
        if(index==count)*this={};
        return outline;
    }
};
// Only the four exposed corners of a rectangular grid get the large radius.
struct Corners {
    Ends top,bottom;
    bool uniform()const{
        return top.leading==top.trailing&&top.leading==bottom.leading&&top.leading==bottom.trailing;
    }
};
inline Corners grid(int row,int col,int rows,int cols,float outer,float seam){
    auto outside=ends(col,cols,outer,seam);
    Ends inside{seam,seam};
    return {row==0?outside:inside,row+1==rows?outside:inside};
}
// Handles ragged final rows so the last item in each row and bottommost item
// in each column keep their exposed outer corners rounded.
inline Corners gridCell(int row,int col,int count,int cols,float outer,float seam){
    if(count<=0||cols<=1)return {Ends{outer,outer},Ends{outer,outer}};
    int rows=(count+cols-1)/cols;
    int rowStart=row*cols;
    int inRow=std::min(cols,std::max(0,count-rowStart));
    bool isTop=row==0;
    bool isBottom=row+1==rows||rowStart+cols+col>=count;
    Ends top{isTop&&col==0?outer:seam,isTop&&col+1==inRow?outer:seam};
    Ends bottom{isBottom&&col==0?outer:seam,isBottom&&col+1==inRow?outer:seam};
    return {top,bottom};
}
// Target rounded silhouette for a selected or press-morphed group member.
inline float pillRadius(float w,float h,float outerMax){
    float full=std::min(w,h)*.5f;
    if(h<=72.f)return full;
    return std::min(full,std::max(outerMax+4.f,28.f));
}
inline Ends morphEnds(Ends e,float w,float h,float t){
    t=std::clamp(t,0.f,1.f);
    if(t<=.001f)return e;
    float pill=pillRadius(w,h,std::max(e.leading,e.trailing));
    return {std::lerp(e.leading,pill,t),std::lerp(e.trailing,pill,t)};
}
inline Corners morphCorners(Corners c,float w,float h,float t){
    t=std::clamp(t,0.f,1.f);
    if(t<=.001f)return c;
    float outer=std::max({c.top.leading,c.top.trailing,c.bottom.leading,c.bottom.trailing});
    float pill=pillRadius(w,h,outer);
    return {{std::lerp(c.top.leading,pill,t),std::lerp(c.top.trailing,pill,t)},
            {std::lerp(c.bottom.leading,pill,t),std::lerp(c.bottom.trailing,pill,t)}};
}
// Promote the visible top/bottom outer corners of a scrolled 2D grid.
inline Corners clipCorners(Corners c,float rowTop,float rowBottom,float viewTop,float viewBottom,
                           float outer,bool leftEdge=true,bool rightEdge=true){
    float h=std::max(1.f,rowBottom-rowTop);
    float band=std::min(h*.55f,36.f);
    if(band<=.5f)return c;
    auto smooth=[](float t){t=std::clamp(t,0.f,1.f);return t*t*(3-2*t);};
    float asTop=smooth(1.f-(rowTop-viewTop)/band);
    float asBottom=smooth(1.f-(viewBottom-rowBottom)/band);
    if(leftEdge){
        c.top.leading=std::max(c.top.leading,std::lerp(c.top.leading,outer,asTop));
        c.bottom.leading=std::max(c.bottom.leading,std::lerp(c.bottom.leading,outer,asBottom));
    }
    if(rightEdge){
        c.top.trailing=std::max(c.top.trailing,std::lerp(c.top.trailing,outer,asTop));
        c.bottom.trailing=std::max(c.bottom.trailing,std::lerp(c.bottom.trailing,outer,asBottom));
    }
    return c;
}
inline Ends buttonEnds(int index,int count,float full,bool vertical,float hover,float down,float checked){
    float base=std::min(inner,full*(vertical?.34f:.28f));
    float seam=std::clamp(std::lerp(base+1.8f*hover,pressed,down),2.f,inner+1);
    return ends(index,count,full,seam,checked);
}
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
        // Selected items round all 4 corners smoothly into a full pill.
        // Unselected inside edges soften on hover and tighten under pressure.
        auto outline=buttonEnds(int(i),int(count),full,vertical,a.hover,a.down,a.checked);
        cells[i]={x,width,outline.leading,outline.trailing};
        x+=width+gaps[i];
    }
}
}
