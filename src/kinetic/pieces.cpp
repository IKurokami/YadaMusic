// SPDX-License-Identifier: GPL-3.0-only
// Connected lyric strokes and seeded polygon cuts. Adapted from the
// piece and fragment rules in JIZURA 0.14.0 (MIT), using Direct2D paths.
#include "kinetic/draw.h"

namespace pm::kinetic::expr {
namespace {
struct Ring {
    Geometry shape;
    D2D1_RECT_F bounds{};
    Point inside{};
    float area{};
    unsigned depth{};
    int parent=-1;
};
// Outline() resolves overlapping strokes into non-intersecting contours.
// Keeping curves as geometry avoids a bitmap round trip and preserves the
// small ruby and accent marks when a fullscreen lyric is enlarged.
class Figures final:public ID2D1SimplifiedGeometrySink {
    ID2D1Factory* factory;
    ComPtr<ID2D1PathGeometry> path;
    ComPtr<ID2D1GeometrySink> sink;
    Point origin{};
    HRESULT hr=S_OK;
public:
    std::vector<Ring> rings;
    explicit Figures(ID2D1Factory* f):factory(f){}
    STDMETHOD(QueryInterface)(REFIID id,void** p)override{
        if(!p)return E_POINTER;
        *p=nullptr;
        if(id!=__uuidof(IUnknown)&&id!=__uuidof(ID2D1SimplifiedGeometrySink))return E_NOINTERFACE;
        *p=static_cast<ID2D1SimplifiedGeometrySink*>(this);return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef()override{return 1;}
    ULONG STDMETHODCALLTYPE Release()override{return 1;}
    void STDMETHODCALLTYPE SetFillMode(D2D1_FILL_MODE)override{}
    void STDMETHODCALLTYPE SetSegmentFlags(D2D1_PATH_SEGMENT)override{}
    void STDMETHODCALLTYPE BeginFigure(Point p,D2D1_FIGURE_BEGIN)override{
        if(FAILED(hr))return;
        if(rings.size()>=256){hr=E_BOUNDS;return;}
        origin=p;
        hr=factory->CreatePathGeometry(&path);
        if(SUCCEEDED(hr))hr=path->Open(&sink);
        if(SUCCEEDED(hr))sink->BeginFigure(p,D2D1_FIGURE_BEGIN_FILLED);
    }
    void STDMETHODCALLTYPE AddLines(const Point* p,UINT n)override{
        if(SUCCEEDED(hr)&&sink)sink->AddLines(p,n);
    }
    void STDMETHODCALLTYPE AddBeziers(const D2D1_BEZIER_SEGMENT* p,UINT n)override{
        if(SUCCEEDED(hr)&&sink)sink->AddBeziers(p,n);
    }
    void STDMETHODCALLTYPE EndFigure(D2D1_FIGURE_END)override{
        if(FAILED(hr)||!sink)return;
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        hr=sink->Close();sink.Reset();
        Ring ring;
        ring.shape=path;ring.inside=origin;path.Reset();
        if(SUCCEEDED(hr))hr=ring.shape->GetBounds(nullptr,&ring.bounds);
        if(SUCCEEDED(hr))hr=ring.shape->ComputeArea(nullptr,.04f,&ring.area);
        if(SUCCEEDED(hr)&&ring.area>.001f){
            try{rings.push_back(std::move(ring));}catch(...){hr=E_OUTOFMEMORY;}
        }
    }
    STDMETHOD(Close)()override{return hr;}
};
Geometry combine(ID2D1Factory* factory,const Geometry& a,const Geometry& b){
    ID2D1Geometry* pair[]{a.Get(),b.Get()};
    ComPtr<ID2D1GeometryGroup> group;
    check(factory->CreateGeometryGroup(D2D1_FILL_MODE_ALTERNATE,pair,2,&group));
    return group;
}
void measure(Piece& piece){
    D2D1_RECT_F b;
    check(piece.shape->GetBounds(nullptr,&b));
    piece.w=b.right-b.left;piece.h=b.bottom-b.top;
    piece.center={(b.left+b.right)/2,(b.top+b.bottom)/2};
}
std::vector<Piece> connected(ID2D1Factory* factory,const Geometry& letter){
    Figures figures(factory);
    if(FAILED(letter->Outline(nullptr,.045f,&figures))||FAILED(figures.Close()))return {};
    auto& rings=figures.rings;
    std::ranges::sort(rings,[](const auto& a,const auto& b){return a.area>b.area;});
    // Each odd level is a counter (the hole in an O or 日). A new filled
    // island inside such a hole, e.g. a circled dot, is a separate piece.
    for(int i=0;i<int(rings.size());++i){
        auto& ring=rings[i];
        for(int j=i-1;j>=0;--j){
            const auto& larger=rings[j];
            auto b=larger.bounds;
            auto p=ring.inside;
            if(p.x<b.left||p.y<b.top||p.x>b.right||p.y>b.bottom)continue;
            BOOL contained=FALSE;
            check(larger.shape->FillContainsPoint(p,nullptr,.01f,&contained));
            if(!contained)continue;
            ring.parent=j;ring.depth=larger.depth+1;
            break;
        }
    }
    std::vector<Piece> parts;
    for(int i=0;i<int(rings.size());++i){
        auto& ring=rings[i];
        if(ring.depth%2)continue;
        Piece p{ring.shape,{},0,0,ring.area,0};
        for(size_t j=i+1;j<rings.size();++j)if(rings[j].parent==i){
            p.shape=combine(factory,p.shape,rings[j].shape);
            p.area-=rings[j].area;
        }
        measure(p);
        if(p.area>0)parts.push_back(std::move(p));
    }
    // JIZURA merges specks below 0.0012 square em into their nearest
    // substantial neighbour before ordering components by visible area.
    constexpr auto minArea=100*100*.0012f;
    for(auto& part:parts){
        if(part.area>=minArea)continue;
        Piece* nearest=nullptr;float distance=1.e20f;
        for(auto& other:parts){
            if(other.area<minArea)continue;
            float dx=std::max(0.f,std::abs(part.center.x-other.center.x)-other.w*.5f);
            float dy=std::max(0.f,std::abs(part.center.y-other.center.y)-other.h*.5f);
            float d=dx*dx+dy*dy;
            if(d<distance){distance=d;nearest=&other;}
        }
        if(nearest){
            nearest->shape=combine(factory,nearest->shape,part.shape);
            measure(*nearest);part.shape.Reset();
        }
    }
    std::erase_if(parts,[](auto& p){return !p.shape;});
    // Top-left label order is repeatable after a seek or cache eviction.
    std::ranges::sort(parts,[](auto& a,auto& b){
        auto ay=a.center.y-a.h*.5f,by=b.center.y-b.h*.5f;
        return ay!=by?ay<by:a.center.x-a.w*.5f<b.center.x-b.w*.5f;
    });
    for(unsigned i=0;i<parts.size();++i)parts[i].id=i+1;
    std::stable_sort(parts.begin(),parts.end(),[](auto& a,auto& b){return a.area>b.area;});
    return parts;
}
using Polygon=std::vector<Point>;
Point centerOf(const Polygon& poly){
    Point sum{};
    for(auto p:poly){sum.x+=p.x;sum.y+=p.y;}
    return {sum.x/poly.size(),sum.y/poly.size()};
}
Polygon clipHalf(const Polygon& src,float nx,float ny,float distance,float side){
    auto delta=[&](Point p){return side*(nx*p.x+ny*p.y-distance);};
    Polygon out;
    for(size_t i=0;i<src.size();++i){
        auto a=src[i],b=src[(i+1)%src.size()];
        auto da=delta(a),db=delta(b);
        if(da>=0)out.push_back(a);
        if((da>=0)!=(db>=0)){
            float t=da/(da-db);
            out.push_back({std::lerp(a.x,b.x,t),std::lerp(a.y,b.y,t)});
        }
    }
    return out;
}
std::vector<Piece> shatter(ID2D1Factory* factory,V root,const std::vector<Piece>& parts,uint32_t seed){
    auto rs=root[L"rs"_k];
    std::vector<Piece> result;
    for(auto& p:parts){
        float span=std::max(p.w,p.h);
        int cuts=span>42?2:span>20?1:0;
        if(!cuts){result.push_back(p);continue;}
        float x=p.w*.5f,y=p.h*.5f;
        std::vector<Polygon> polys{{{-x,-y},{x,-y},{x,y},{-x,y}}};
        for(int i=0;i<cuts;++i){
            std::vector<Polygon> next;
            auto angle=(x>y?std::numbers::pi_v<float>*.5f:0.f)+num(rs({seed,p.id,i}))*.5f;
            float nx=std::cos(angle),ny=std::sin(angle);
            auto offset=num(rs({seed,p.id,i,7}))*.12f*span;
            for(auto& poly:polys){
                auto c=centerOf(poly);
                for(float sign:{1.f,-1.f}){
                    auto side=clipHalf(poly,nx,ny,nx*c.x+ny*c.y+offset,sign);
                    if(side.size()>=3)next.push_back(std::move(side));
                }
            }
            polys=std::move(next);
        }
        for(auto& poly:polys){
            auto center=centerOf(poly);
            center.x+=p.center.x;center.y+=p.center.y;
            Path mask;
            for(auto q:poly)mask.add({mask.commands.empty()?Path::Move:Path::Line,{p.center.x+q.x,p.center.y+q.y}});
            mask.add({Path::Close});
            auto polygon=mask.build(factory);
            ComPtr<ID2D1PathGeometry> path;
            ComPtr<ID2D1GeometrySink> sink;
            check(factory->CreatePathGeometry(&path));check(path->Open(&sink));
            check(p.shape->CombineWithGeometry(polygon.Get(),D2D1_COMBINE_MODE_INTERSECT,nullptr,.035f,sink.Get()));
            check(sink->Close());
            result.push_back({path,center,p.w,p.h,p.area/polys.size(),p.id*8+unsigned(result.size())});
        }
    }
    return result;
}
}
std::span<const Piece> Resources::pieces(const Geometry& path,V root,uint32_t shatterSeed){
    auto key=reinterpret_cast<size_t>(path.Get());
    PieceSet* found=components.find(key);
    if(!found){
        PieceSet data;
        data.source=path; // Hold the COM identity through the life of the cache entry.
        data.parts=connected(factory.Get(),path);
        found=&components.add(key,std::move(data));
    }
    if(!shatterSeed)return found->parts;
    if(found->seed!=shatterSeed){
        found->shattered=shatter(factory.Get(),root,found->parts,shatterSeed);
        found->seed=shatterSeed;
    }
    return found->shattered;
}
}
