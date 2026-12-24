// Adapted from AndroidX Graphics Shapes (Apache-2.0, Android Open Source Project)
// and MorphingPlayPauseIcon.kt by Anshul Yadav (GPL-3.0-or-later, see licenses/Upstream.md).
#include "shapes.h"
#include <array>
#include <algorithm>
#include <numbers>
namespace pm::shape {
constexpr float eps=1e-6f;
static P mix(P a,P b,float t) {return a+(b-a)*t;}
static Cubic line(P a,P b) {return {a,mix(a,b,1.f/3),mix(a,b,2.f/3),b};}
std::pair<Cubic,Cubic> Cubic::split(float t) const {
    auto l=mix(p,a,t), m=mix(a,b,t), r=mix(b,q,t);
    auto n=mix(l,m,t), o=mix(m,r,t), cut=mix(n,o,t);
    return {{p,l,n,cut},{cut,o,r,q}};
}
float Cubic::length() const {
    P last=p; float sum=0;
    for(int i=1;i<=8;++i) {
        P next=split(i*.125f).first.q;
        sum+=(next-last).len(); last=next;
    }
    return sum;
}
static Cubic arc(P c,P p,P q) {
    P a=p-c,b=q-c;
    float theta=std::atan2(a.cross(b),a.dot(b));
    float k=4.f/3*std::tan(theta*.25f);
    return {p,p+a.normal()*k,q-b.normal()*k,q};
}
static Cubic flank(P corner,P d,float cut,float s,P mid,P c,float r) {
    P start=corner+d*(cut*(1+s)), base=corner+d*cut;
    P end=c+(mix(base,mid,s)-c).unit()*r;
    P tangent=(end-c).normal();
    float den=d.cross(tangent);
    P control=std::abs(den)<eps?base:start+d*((end-start).cross(tangent)/den);
    return {start,mix(start,control,2.f/3),control,end};
}
Path polygon(std::span<const Vertex> vs) {
    const auto count=vs.size();
    if(count<3)return {};
    struct Corner {P l,r;float cut,extra,in,out;Cubic a,b,c;};
    std::vector<Corner> cs(count);
    for(size_t i=0;i<count;++i){
        auto& f=cs[i];auto [v,r,s]=vs[i];
        f.l=(vs[(i+count-1)%count].p-v).unit();
        f.r=(vs[(i+1)%count].p-v).unit();
        float sn=std::abs(f.l.cross(f.r));
        f.cut=sn<.001f?0:r*(1+f.l.dot(f.r))/sn;
        f.extra=f.cut*s;
    }
    // Adjacent corners share edge length, with radius taking priority over smoothing.
    for(size_t i=0;i<count;++i){
        auto j=(i+1)%count;auto& a=cs[i];auto& b=cs[j];
        float size=(vs[j].p-vs[i].p).len(), both=a.cut+b.cut;
        float scale=std::min(1.f,size/std::max(eps,both));
        float smooth=std::clamp((size-both)/std::max(eps,a.extra+b.extra),0.f,1.f);
        a.out=a.cut*scale+a.extra*smooth;
        b.in=b.cut*scale+b.extra*smooth;
    }
    for(size_t i=0;i<count;++i) {
        auto& f=cs[i];auto [p,r,s]=vs[i];
        float cut=std::min({f.in,f.out,f.cut});
        if(cut<eps){f.a=f.b=f.c=line(p,p);continue;}
        r*=cut/f.cut;
        P center=p+(f.l+f.r).unit()*std::hypot(r,cut);
        P mid=p+(f.l+f.r)*(.5f*cut);
        f.a=flank(p,f.l,cut,std::clamp(f.in/f.cut-1,0.f,s),mid,center,r);
        auto back=flank(p,f.r,cut,std::clamp(f.out/f.cut-1,0.f,s),mid,center,r);
        f.b=arc(center,f.a.q,back.q);
        f.c={back.q,back.b,back.a,back.p};
    }
    Path result;result.reserve(count*4);
    for(size_t i=0;i<count;++i){
        const auto& f=cs[i];
        result.insert(result.end(),{f.a,f.b,f.c,line(f.c.q,cs[(i+1)%count].a.p)});
    }
    return result;
}
Path star(int n,float inner,float radius) {
    std::vector<Vertex> points;
    for(int i=0;i<2*n;++i) {
        float a=std::numbers::pi_v<float>*(float(i)/n-.5f),r=i%2?inner:1;
        points.push_back({{r*std::cos(a),r*std::sin(a)},radius});
    }
    auto path=polygon(points);
    float extent=eps;
    for(auto& b:path)for(int i=0;i<=8;i++){
        auto p=b.split(i*.125f).first.q;
        extent=std::max({extent,std::abs(p.x),std::abs(p.y)});
    }
    for(auto& b:path)for(P* p:{&b.p,&b.a,&b.b,&b.q}) *p=P{.5f,.5f}+*p*(.5f/extent);
    return path;
}

// Match ordered corner features before matching measured cubics between them.
// The two icon halves already have canonical corresponding vertices.
Morph::Morph(Path a,Path b) {
    if(a.empty()||b.empty())return;
    if(a.size()==b.size()){
        for(size_t i=0;i<a.size();++i)pairs.emplace_back(a[i],b[i]);
        return;
    }
    // For differing outlines align the nearest matching convex corner to the seam.
    float best=1e9f; size_t offset=0;
    for(size_t j=0;j<b.size();j+=4){
        float d=(a[0].p-b[j].p).len();
        if(d<best){best=d;offset=j;}
    }
    std::rotate(b.begin(),b.begin()+offset,b.end());
    struct Measured {Cubic c;float end;};
    auto measure=[](const Path& p){
        std::vector<Measured> list;float sum=0;
        for(auto& c:p){float l=c.length();if(l>eps)list.push_back({c,sum+=l});}
        for(auto& f:list)f.end/=sum;
        return list;
    };
    auto u=measure(a),v=measure(b);
    size_t i=0,j=0;float start=0;
    while(i<u.size()&&j<v.size()){
        float end=std::min(u[i].end,v[j].end);
        auto take=[&](auto& list,size_t& k){
            auto& m=list[k];
            if(m.end-end<eps){++k;return m.c;}
            float target=m.c.length()*(end-start)/(m.end-start),lo=0,hi=1;
            for(int t=0;t<14;t++){
                float mid=(lo+hi)*.5f;
                if(m.c.split(mid).first.length()<target)lo=mid;else hi=mid;
            }
            auto [first,rest]=m.c.split((hi+lo)*.5f);m.c=rest;return first;
        };
        pairs.emplace_back(take(u,i),take(v,j));start=end;
    }
}
void Morph::sample(float t, Path& out) const {
    out.clear();out.reserve(pairs.size());
    for(auto& [a,b]:pairs)out.push_back({mix(a.p,b.p,t),mix(a.a,b.a,t),mix(a.b,b.b,t),mix(a.q,b.q,t)});
}
static Path quad(std::array<Vertex,4> v){return polygon(v);}
template<Start origin> static const Morph& morphForm(Form form){
    constexpr float r=origin==Start::Circle?.5f:.31f;
    static const auto pill=quad({{{{0,.5f-r},r},{{1,.5f-r},r},{{1,.5f+r},r},{{0,.5f+r},r}}});
    switch(form){
    case Form::SoftSquare:{
        static const Morph m(pill,quad({{{{0,0},.27f,.36f},{{1,0},.27f,.36f},
                                        {{1,1},.27f,.36f},{{0,1},.27f,.36f}}}));
        return m;
    }
    case Form::Diamond:{
        static const Morph m(pill,quad({{{{-.06f,.5f},.21f},{{.5f,-.06f},.21f},
                                        {{1.06f,.5f},.21f},{{.5f,1.06f},.21f}}}));
        return m;
    }
    case Form::Fan:{
        static const Morph m(pill,quad({{{{0,0},.15f},{{1,0},.73f},{{1,1},.15f},{{0,1},.15f}}}));
        return m;
    }
    case Form::Clover:{
        static const Morph m(pill,star(4,.48f,.31f));return m;
    }
    case Form::Sunny:{
        static const Morph m(pill,star(12,.79f,.102f));return m;
    }
    case Form::Hexagon:{
        static constexpr Vertex points[]={
            {{.5f,0},.052f},{{1,.25f},.052f},{{1,.75f},.052f},
            {{.5f,1},.052f},{{0,.75f},.052f},{{0,.25f},.052f}
        };
        static const Morph m(pill,polygon(points));return m;
    }
    default:{
        static const Morph m(pill,star(8,.72f,.175f));return m;
    }
    }
}
const Morph& fromPill(Form form){return morphForm<Start::Pill>(form);}
const Morph& fromCircle(Form form){return morphForm<Start::Circle>(form);}
const Morph& playLeft(){
    static const Morph m(quad({{{{.333f,.208f},.07f},{{.58f,.365f}},{{.58f,.635f}},{{.333f,.792f},.07f}}}),
        quad({{{{.25f,.208f},.07f},{{.417f,.208f},.07f},{{.417f,.792f},.07f},{{.25f,.792f},.07f}}}));
    return m;
}
const Morph& playRight(){
    static const Morph m(quad({{{{.54f,.34f}},{{.792f,.485f},.07f},{{.792f,.515f},.07f},{{.54f,.66f}}}}),
        quad({{{{.583f,.208f},.07f},{{.75f,.208f},.07f},{{.75f,.792f},.07f},{{.583f,.792f},.07f}}}));
    return m;
}
}
