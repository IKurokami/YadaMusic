// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "canvas.h"

namespace pm::flow {
// A pose is a uniform transform in DIPs. Layout, scroll limits and virtual
// list indices stay in the original coordinates. Use the same transform for
// drawing, pointer targets, accessibility and the artwork flight origin.
struct Pose {
    float dx{},dy{},scale=1,artX{},artY{};
    Rect map(Rect r)const{return {r.x*scale+dx,r.y*scale+dy,r.w*scale,r.h*scale};}
    Rect inverse(Rect r)const{return {(r.x-dx)/scale,(r.y-dy)/scale,r.w/scale,r.h/scale};}
    Pose then(Pose child)const{
        return {dx+scale*child.dx,dy+scale*child.dy,scale*child.scale,
            std::clamp(artX+child.artX,-1.f,1.f),std::clamp(artY+child.artY,-1.f,1.f)};
    }
};
enum class Axis { Y, X, None };
inline float smooth(float t){
    t=std::clamp(t,0.f,1.f);return t*t*(3-2*t);
}
inline float reveal(float value,float order){
    auto start=std::clamp(order*.054f,0.f,.38f);
    return smooth((value-start)/(1-start));
}
// The band is measured from the physical viewport, never accumulated from
// wheel deltas. A reversed drag and an instantaneous seek land identically.
inline Pose item(Rect r,Rect view,Axis axis,float opening=1,float order=0){
    bool horizontal=axis==Axis::X;
    float n=horizontal?r.w:r.h;
    float cross=horizontal?r.h:r.w;
    float origin=horizontal?r.x:r.y;
    float start=horizontal?view.x:view.y;
    float extent=horizontal?view.w:view.h;
    if(n<1||cross<1||extent<1)return {};
    // Vertical scroll uses a snappier Material 3 Expressive edge compression
    // curve that tucks items smoothly into the top and bottom viewport borders
    // with stronger parallax while keeping unclipped items crisp at 1.0x.
    float band=n*(horizontal?.86f:.72f);
    float leading=smooth((start-origin)/band);
    float trailing=smooth((origin+n-start-extent)/band);
    float edge=axis==Axis::None?0.f:(trailing-leading)*std::min(1.f,extent/(n*1.3f));
    float cut=std::abs(edge);
    float closed=1-reveal(opening,order);
    float shrink=std::clamp((horizontal?.39f:.42f)/(1.f+(horizontal?.092f:.065f)*cross/n),
                            horizontal?.14f:.22f,horizontal?.36f:.368f);
    float k=1-shrink*cut;
    float pivot=edge<0?start:start+extent;
    float x=horizontal?pivot:r.cx();
    float y=horizontal?r.cy():pivot;
    float shift=closed*std::min(24.f,n*.28f);
    float travel=std::clamp((origin+n*.5f-start)*2/extent-1.f,-1.f,1.f);
    float depth=axis==Axis::None?0.f:std::clamp((horizontal?.32f:.28f)*travel+(horizontal?.68f:.72f)*edge,-1.f,1.f);
    depth=std::clamp(depth+.36f*closed,-1.f,1.f);
    // Apply the opening transform about the item's own centre so that
    // crossing the centre of the viewport never swaps its pivot mid-reveal.
    float inset=.22f*closed;
    return {x*(1-k)+k*(r.cx()*inset+(horizontal?shift:0)),
        y*(1-k)+k*(r.cy()*inset+(horizontal?0:shift)),
        k*(1-inset),horizontal?depth:0,horizontal?0:depth};
}
}
