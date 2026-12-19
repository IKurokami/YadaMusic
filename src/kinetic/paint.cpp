// SPDX-License-Identifier: GPL-3.0-only
#include "kinetic/draw.h"
#include <cwchar>

namespace pm::kinetic::expr {
namespace {
unsigned hexDigit(wchar_t ch){
    if(ch>='0'&&ch<='9')return ch-'0';
    ch|=32;
    return ch>='a'&&ch<='f'?ch-'a'+10:0;
}
float byte(Text s,unsigned i){
    if(s.size()<=5)return hexDigit(s[1+i])/15.f;
    return (16*hexDigit(s[i*2+1])+hexDigit(s[i*2+2]))/255.f;
}
std::array<float,4> components(Text s){
    std::array<float,4> out{0,0,0,1};
    wchar_t buf[128]{};
    s.copy(buf,127);
    wchar_t* p=buf;
    for(auto& n:out){
        while(*p&&(*p<L'0'||*p>L'9')&&*p!=L'.'&&*p!=L'-')++p;
        if(!*p)break;
        auto begin=p;n=std::wcstof(p,&p);
        if(p==begin||!std::isfinite(n))break;
    }
    return out;
}
Matrix matrix(V v){
    return Matrix(value(v,L"a"_k,1),value(v,L"b"_k),value(v,L"c"_k),value(v,L"d"_k,1),value(v,L"e"_k),value(v,L"f"_k));
}
}
Color parse(V v){
    Text s=v.label();
    if(s.empty())return Color::rgb(0xffffff);
    if(s.front()=='#'&&(s.size()==4||s.size()==5||s.size()==7||s.size()==9))
        return {byte(s,0),byte(s,1),byte(s,2),s.size()==5||s.size()==9?byte(s,3):1};
    if(s.starts_with(L"rgb")){
        auto c=components(s);
        return {unit(c[0]/255),unit(c[1]/255),unit(c[2]/255),unit(c[3])};
    }
    if(s.starts_with(L"hsl")){
        auto [h,sat,l,a]=components(s);l/=100;sat/=100;
        auto f=[&](float n){
            float k=std::fmod(n+h/30+360,12.f);
            return unit(l-sat*std::min(l,1-l)*std::clamp(std::min(k-3,9-k),-1.f,1.f));
        };
        return {f(0),f(8),f(4),unit(a)};
    }
    if(s==L"transparent")return {};
    if(s==L"black")return Color::rgb(0);
    if(s==L"red")return Color::rgb(0xff0000);
    return Color::rgb(0xffffff);
}
V colorValue(Color c){
    return own(std::format(L"#{:02x}{:02x}{:02x}",int(unit(c.r)*255+.5f),int(unit(c.g)*255+.5f),int(unit(c.b)*255+.5f)));
}
ID2D1StrokeStyle* Resources::style(V context,float width){
    auto round=context[L"lineJoin"_k].label()==L"round";
    auto cap=context[L"lineCap"_k].label();
    auto dash=context[L"dashes"_k];
    if(!round&&cap!=L"round"&&cap!=L"square"&&!dash.size())return nullptr;
    auto edge=cap==L"round"?D2D1_CAP_STYLE_ROUND:cap==L"square"?D2D1_CAP_STYLE_SQUARE:D2D1_CAP_STYLE_FLAT;
    D2D1_STROKE_STYLE_PROPERTIES props{};
    props.startCap=props.endCap=props.dashCap=edge;
    props.lineJoin=round?D2D1_LINE_JOIN_ROUND:D2D1_LINE_JOIN_MITER;
    props.miterLimit=3;
    std::array<float,32> lengths{};
    unsigned n=std::min(32u,dash.size());
    size_t key=unsigned(edge)*2+round;
    if(n>0){
        props.dashStyle=D2D1_DASH_STYLE_CUSTOM;
        props.dashOffset=value(context,L"lineDashOffset"_k)/std::max(.01f,width);
        key=key*31+std::bit_cast<unsigned>(props.dashOffset);
        for(unsigned i=0;i<n;++i){
            lengths[i]=std::max(.01f,num(dash[i])/std::max(.01f,width));
            key=key*31+std::bit_cast<unsigned>(lengths[i]);
        }
    }
    if(auto p=strokes.find(key))return p->Get();
    ComPtr<ID2D1StrokeStyle> result;
    check(factory->CreateStrokeStyle(props,n?lengths.data():nullptr,n,&result));
    return strokes.add(key,std::move(result)).Get();
}
Brush Surface::brush(V style,float a){
    auto dc=device();
    auto type=style[L"type"_k].label();
    auto stops=style[L"stops"_k].items();
    if(type==L"pattern"){
        auto src=surfaceOf(style[L"image"_k]);
        if(src&&src!=this&&src->layer){
            check(src->end());
            ComPtr<ID2D1BitmapBrush1> pattern;
            auto prop=D2D1::BitmapBrushProperties1(D2D1_EXTEND_MODE_WRAP,D2D1_EXTEND_MODE_WRAP);
            check(dc->CreateBitmapBrush(src->layer->bitmap.Get(),prop,D2D1::BrushProperties(unit(a),matrix(style[L"matrix"_k])),&pattern));
            return pattern;
        }
    }
    if(!stops.empty()){
        std::vector<D2D1_GRADIENT_STOP> colors;
        for(auto stop:stops)colors.push_back({unit(num(stop[0u])),ink(parse(stop[1u]))});
        std::stable_sort(colors.begin(),colors.end(),[](auto x,auto y){return x.position<y.position;});
        auto args=style[L"points"_k];
        ComPtr<ID2D1GradientStopCollection> collection;
        check(dc->CreateGradientStopCollection(colors.data(),UINT(colors.size()),&collection));
        if(type==L"radial"){
            auto x=num(args[3u]),y=num(args[4u]),r=std::max(.01f,num(args[5u]));
            ComPtr<ID2D1RadialGradientBrush> result;
            check(dc->CreateRadialGradientBrush(D2D1::RadialGradientBrushProperties({x,y},{num(args[0u])-x,num(args[1u])-y},r,r),
                D2D1::BrushProperties(unit(a)),collection.Get(),&result));
            return result;
        }
        ComPtr<ID2D1LinearGradientBrush> result;
        auto p0=Point{num(args[0u]),num(args[1u])},p1=Point{num(args[2u]),num(args[3u])};
        if(type==L"conic"){
            // Slice the hue wheel into a small, reusable bitmap brush.
            constexpr unsigned size=128;
            std::vector<uint32_t> pixels(size*size);
            for(unsigned y=0;y<size;++y)for(unsigned x=0;x<size;++x){
                float arc=std::atan2(float(y)-size/2,float(x)-size/2)-num(args[0u]);
                float t=arc/(2*std::numbers::pi_v<float>);t-=std::floor(t);
                auto i=std::lower_bound(colors.begin(),colors.end(),t,[](auto s,float f){return s.position<f;});
                auto l=i==colors.begin()?colors.front():*(i-1),r=i==colors.end()?colors.back():*i;
                auto q=unit((t-l.position)/std::max(.001f,r.position-l.position));
                auto k=std::lerp(l.color.a,r.color.a,q)*255;
                auto channel=[&](float u,float v){return unsigned(std::lerp(u,v,q)*k+.5f);};
                pixels[y*size+x]=(unsigned(k+.5f)<<24)|(channel(l.color.r,r.color.r)<<16)|(channel(l.color.g,r.color.g)<<8)|channel(l.color.b,r.color.b);
            }
            ComPtr<ID2D1Bitmap1> image;
            check(dc->CreateBitmap({size,size},pixels.data(),size*4,D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED)),&image));
            ComPtr<ID2D1BitmapBrush1> resultBrush;
            auto m=Matrix::Translation(size*-.5f,size*-.5f)*Matrix::Scale(24,24)*Matrix::Translation(num(args[1u]),num(args[2u]));
            check(dc->CreateBitmapBrush(image.Get(),D2D1::BitmapBrushProperties1(),D2D1::BrushProperties(unit(a),m),&resultBrush));
            return resultBrush;
        }
        check(dc->CreateLinearGradientBrush(D2D1::LinearGradientBrushProperties(p0,p1),
            D2D1::BrushProperties(unit(a)),collection.Get(),&result));
        return result;
    }
    auto c=parse(style);c.a*=unit(a);
    layer->pen->SetColor(ink(c));
    return layer->pen;
}
}
