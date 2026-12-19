// SPDX-License-Identifier: GPL-3.0-only
#include "kinetic/draw.h"

namespace pm::kinetic::expr {
namespace {
constexpr float pi=std::numbers::pi_v<float>;
Point operator+(Point a,Point b){return {a.x+b.x,a.y+b.y};}
Point operator-(Point a,Point b){return {a.x-b.x,a.y-b.y};}
Point operator*(Point a,float b){return {a.x*b,a.y*b};}
float length(Point a){return std::hypot(a.x,a.y);}
float cross(Point a,Point b){return a.x*b.y-a.y*b.x;}
}
void Path::add(Command cmd){
    if(commands.size()>32000)throw std::length_error("Lyric path limit");
    if(commands.empty()&&cmd.kind==Line)cmd.kind=Move;
    if(cmd.kind!=Close)current=cmd.p;
    cmd.space=space;
    commands.push_back(cmd);
}
void Path::arc(Point center,float rx,float ry,float angle,float a0,float a1,bool ccw){
    if(rx<0||ry<0)return;
    const auto cs=std::cos(angle),sn=std::sin(angle);
    auto point=[&](float a){
        auto x=rx*std::cos(a),y=ry*std::sin(a);
        return Point{cs*x-sn*y,sn*x+cs*y};
    };
    float amount=a1-a0;
    if(ccw)amount=-amount;
    if(amount>=pi*2-1.e-6f)amount=pi*2;
    if(amount<0)amount=std::fmod(amount,pi*2)+pi*2;
    if(ccw)amount=-amount;
    add({Line,center+point(a0)});
    auto parts=std::max(1,int(std::ceil(std::abs(amount)/(pi*.5f))));
    auto step=amount/parts,k=4.f/3.f*std::tan(.25f*step);
    for(int j=0;j<parts;++j){
        auto a=a0+step*j,b=a+step;
        auto p=center+point(b);
        add({Cubic,p,current+point(a+pi*.5f)*k,p-point(b+pi*.5f)*k});
    }
}
void Path::arcTo(Point mid,Point end,float radius){
    auto a=current-mid,b=end-mid;
    float la=length(a),lb=length(b);
    if(la<.001f||lb<.001f||radius<=0||std::abs(cross(a,b))<.001f){
        add({Line,mid});return;
    }
    a=a*(1/la);b=b*(1/lb);
    auto half=.5f*std::acos(std::clamp(a.x*b.x+a.y*b.y,-1.f,1.f));
    float offset=radius/std::max(.001f,std::tan(half));
    Point center=mid+(a+b)*(radius/std::max(.001f,length(a+b)*std::sin(half)));
    auto va=mid+a*offset-center,vb=mid+b*offset-center;
    arc(center,radius,radius,0,std::atan2(va.y,va.x),std::atan2(vb.y,vb.x),cross(a,b)>0);
}
void Path::apply(Text op,Arguments a){
    auto p=[&](int i){return Point{num(a[i]),num(a[i+1])};};
    if(op==L"beginPath"){commands.clear();current={};}
    else if(op==L"moveTo")add({Move,p(0)});
    else if(op==L"lineTo")add({Line,p(0)});
    else if(op==L"closePath")add({Close});
    else if(op==L"bezierCurveTo")add({Cubic,p(4),p(0),p(2)});
    else if(op==L"quadraticCurveTo")add({Quadratic,p(2),p(0)});
    else if(op==L"arcTo")arcTo(p(0),p(2),num(a[4]));
    else if(op==L"arc")arc(p(0),num(a[2]),num(a[2]),0,num(a[3]),num(a[4]),bool(a[5]));
    else if(op==L"ellipse")arc(p(0),num(a[2]),num(a[3]),num(a[4]),num(a[5]),num(a[6]),bool(a[7]));
    else if(op==L"rect"||op==L"roundRect"){
        auto x=num(a[0]),y=num(a[1]),w=num(a[2]),h=num(a[3]);
        auto r=std::max(0.f,std::min({num(a[4],num(a[4][0u])),w*.5f,h*.5f}));
        add({Move,{x+r,y}});
        arcTo({x+w,y},{x+w,y+h},r);
        arcTo({x+w,y+h},{x,y+h},r);
        arcTo({x,y+h},{x,y},r);
        arcTo({x,y},{x+w,y},r);
        add({Close});
    }
}
Geometry Path::build(ID2D1Factory* factory,bool evenOdd,Matrix local)const{
    ComPtr<ID2D1PathGeometry> g;
    ComPtr<ID2D1GeometrySink> sink;
    check(factory->CreatePathGeometry(&g));check(g->Open(&sink));
    sink->SetFillMode(evenOdd?D2D1_FILL_MODE_ALTERNATE:D2D1_FILL_MODE_WINDING);
    bool open=false;
    // A clip may be defined in glyph-local coordinates inside a save/restore
    // pair and applied after the transform has been restored.
    auto inverse=local;
    bool invertible=inverse.Invert();
    for(auto cmd:commands){
        if(invertible&&std::memcmp(&local,&cmd.space,sizeof(Matrix))!=0){
            auto relative=cmd.space*inverse;
            cmd.p=relative.TransformPoint(cmd.p);
            cmd.a=relative.TransformPoint(cmd.a);
            cmd.b=relative.TransformPoint(cmd.b);
        }
        if(cmd.kind==Close){
            if(open)sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            open=false;
        }else if(!open||cmd.kind==Move){
            if(open)sink->EndFigure(D2D1_FIGURE_END_OPEN);
            open=true;sink->BeginFigure(cmd.p,D2D1_FIGURE_BEGIN_FILLED);
        }else if(cmd.kind==Line)sink->AddLine(cmd.p);
        else if(cmd.kind==Quadratic)sink->AddQuadraticBezier({cmd.a,cmd.p});
        else sink->AddBezier({cmd.a,cmd.b,cmd.p});
    }
    if(open)sink->EndFigure(D2D1_FIGURE_END_OPEN);
    check(sink->Close());
    return g;
}
V makePath(){
    if(!current)return {};
    V v(V::Native,pool->make(Fields{}));
    v.data->pointer=&current->paths.emplace_back();
    v.at(L"path"_k)=true;
    v.data->method=[](V self,Key k,Arguments a)->V{
        static_cast<Path*>(self.data->pointer)->apply(k.text,a);return {};
    };
    return v;
}
V matrixValue(Matrix m){
    auto v=record({{L"a"_k,m._11},{L"b"_k,m._12},{L"c"_k,m._21},{L"d"_k,m._22},{L"e"_k,m._31},{L"f"_k,m._32}});
    v.at(L"scale"_k)=formula([m](Arguments a){return matrixValue(Matrix::Scale(num(a[0]),num(a[1],num(a[0])))*m);});
    v.at(L"translate"_k)=formula([m](Arguments a){return matrixValue(Matrix::Translation(num(a[0]),num(a[1]))*m);});
    v.at(L"rotate"_k)=formula([m](Arguments a){return matrixValue(Matrix::Rotation(num(a[0]))*m);});
    return v;
}
V makeMatrix(V a){
    return matrixValue(Matrix(num(a[0u],1),num(a[1u]),num(a[2u]),num(a[3u],1),num(a[4u]),num(a[5u])));
}
}
