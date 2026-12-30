// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "canvas.h"

namespace pm::mediaMotion {
struct Vertex {
    shape::P start,in,out,finish;
    int end; // 0 continues the path, 1 ends an open path, 2 closes it.
    shape::P point(float t)const{return start+(finish-start)*t;}
};
struct Pose {
    float x,y,scale,angle,opacity,left=-32,right=32;
};
enum Mode {Stroke,Fill,Solid};
struct Layer {
    std::span<const Vertex> vertices;
    std::span<const Pose> poses;
    int start;
    Mode mode;
    Pose at(float frame)const{
        const float time=frame-start;
        if(time<0||time>float(poses.size()-1))return {};
        auto i=size_t(time);
        const auto& a=poses[i];
        if(i+1==poses.size())return a;
        const auto& b=poses[i+1];
        auto blend=[t=time-float(i)](float x,float y){return std::lerp(x,y,t);};
        return {blend(a.x,b.x),blend(a.y,b.y),blend(a.scale,b.scale),blend(a.angle,b.angle),
                blend(a.opacity,b.opacity),blend(a.left,b.left),blend(a.right,b.right)};
    }
    void outline(ID2D1GeometrySink* sink,float t)const{
        auto point=[](shape::P v){return D2D1_POINT_2F{v.x,v.y};};
        auto edge=[&](const Vertex& a,const Vertex& b){
            auto q=b.point(t);
            if(a.out.dot(a.out)+b.in.dot(b.in)==0)sink->AddLine(point(q));
            else sink->AddBezier({point(a.point(t)+a.out),point(q+b.in),point(q)});
        };
        size_t first=0;
        for(size_t i=0;i<vertices.size();++i){
            const auto& v=vertices[i];
            if(i==first)sink->BeginFigure(point(v.point(t)),D2D1_FIGURE_BEGIN_FILLED);
            else edge(vertices[i-1],v);
            if(v.end){
                if(v.end==2)edge(v,vertices[first]);
                sink->EndFigure(v.end==2?D2D1_FIGURE_END_CLOSED:D2D1_FIGURE_END_OPEN);
                first=i+1;
            }
        }
    }
};
struct Clip {std::span<const Layer> layers;float frames;};
#include "media_icons_data.inl"
inline const Clip& clip(wchar_t code){
    switch(code){
    case ic::skip_previous:case ic::skip_next:return skip;
    case ic::shuffle:return shuffle;
    case ic::repeat:return repeat;
    case ic::favorite:return heart;
    default:return play;
    }
}
}
