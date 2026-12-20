// SPDX-License-Identifier: GPL-3.0-only
// Native composition of JIZURA's screen events and cut transitions (MIT).
#include "kinetic/draw.h"
#include "kinetic/screen.h"
#include <d2d1effects.h>

namespace pm::kinetic::expr {
namespace {
void silhouette(Surface& target,ID2D1Bitmap1* source,float x,float y,Color tint){
    auto dc=target.device();
    ComPtr<ID2D1Effect> fx;
    check(dc->CreateEffect(CLSID_D2D1ColorMatrix,&fx));
    fx->SetInput(0,source);
    D2D1_MATRIX_5X4_F m{};
    m._44=tint.a;
    m._51=tint.r;m._52=tint.g;m._53=tint.b;
    check(fx->SetValue(D2D1_COLORMATRIX_PROP_COLOR_MATRIX,m));
    dc->DrawImage(fx.Get(),D2D1::Point2F(x,y));
}
void difference(Surface& target,ID2D1Bitmap1* image,Rect from,Rect to,Color tint){
    auto dc=target.device();
    ComPtr<ID2D1Effect> fx;
    check(dc->CreateEffect(CLSID_D2D1TableTransfer,&fx));
    fx->SetInput(0,image);
    auto channel=[&](UINT32 property,float c){
        float table[256];
        for(int i=0;i<256;++i)table[i]=std::abs(c-i/255.f);
        check(fx->SetValue(property,D2D1_PROPERTY_TYPE_BLOB,reinterpret_cast<const BYTE*>(table),sizeof(table)));
    };
    channel(D2D1_TABLETRANSFER_PROP_RED_TABLE,tint.r);
    channel(D2D1_TABLETRANSFER_PROP_GREEN_TABLE,tint.g);
    channel(D2D1_TABLETRANSFER_PROP_BLUE_TABLE,tint.b);
    dc->DrawImage(fx.Get(),D2D1::Point2F(to.x,to.y),from.raw());
}
void builtin(Surface& target,Surface& source,View name,double k,double amp,double time){
    auto image=source.layer->bitmap.Get();
    float w=float(source.layer->extent.width),h=float(source.layer->extent.height);
    Rect r{0,0,w,h};
    auto ev=eventAt(target.painter.root,name,w,h,time,k,amp,std::fmod(time,.5));
    auto a=Color::rgb(0xff557d),b=Color::rgb(0x37eaff);
    if(name==L"chroma"){
        target.clear(r);
        silhouette(target,image,float(ev.dx),float(ev.dy),b.alpha(.78f));
        silhouette(target,image,float(ev.dx2),float(ev.dy2),a.alpha(.78f));
        target.blit(image,r,r,1);
    }else if(name==L"shake"){
        target.clear(r);
        target.blit(image,r,r.move(float(ev.dx),float(ev.dy)),1);
    }else if(ev.invert){
        target.ctx.at(L"filter"_k)=L"invert(1)"_v;
        target.blit(image,r,r,1);
    }else if(name==L"flash"){
        // Only the lyric layer is illuminated, never the entire cover.
        silhouette(target,image,0,0,Color::rgb(0xfffdfa).alpha(float(ev.opacity)));
    }else if(name==L"mosaic"){
        auto& tiny=target.painter.newSurface(ev.columns,ev.rows);
        Rect sampleArea{0,0,float(ev.columns),float(ev.rows)};
        tiny.blit(image,r,sampleArea,1);check(tiny.end());
        target.ctx.at(L"imageSmoothingEnabled"_k)=false;
        target.blit(tiny.layer->bitmap.Get(),sampleArea,r,float(ev.opacity));
    }else{
        for(unsigned i=0;i<ev.count;++i){
            auto& p=ev.patches[i];
            auto clipped=std::min(float(p.h),h-float(p.sy));
            Rect from{float(p.sx),float(p.sy),float(p.w),clipped};
            Rect to{float(p.x),float(p.y),float(p.w*p.scale),float(clipped*p.scale)};
            if(p.difference)difference(target,image,from,to,p.difference==1?a:b);
            else target.blit(image,from,to,float(p.opacity));
        }
    }
}
}
Surface& Painter::compose(Surface& raw,const Frame& frame){
    const auto& a=frame.arrangement;
    const auto fx=a.keys[Effect],transition=a.keys[Transition];
    auto duration=std::min(.36,frame.duration*.24);
    bool cross=!transition.empty()&&!frame.previous.empty()&&frame.previousDuration>.1&&frame.time<duration;
    auto eventDuration=std::min(1.05,frame.duration*.5);
    bool active=!fx.empty()&&frame.time<eventDuration;
    if(!active&&!cross)return raw;
    auto sc=record({{L"bg"_k,L"#181524"_v},{L"fg"_k,L"#fffafa"_v},{L"accent"_k,colorValue(frame.accent)},
        {L"accent2"_k,L"#97edff"_v},{L"ghostA"_k,L"#f00655"_v},{L"ghostB"_k,L"#28ddee"_v},{L"sub"_k,L"#f5dda9"_v}});
    auto st=record({{L"texture"_k,.55},{L"fonts"_k,record({{L"mono"_k,list({L"mono"_v})},{L"body"_k,list({L"gothic_bold"_v})}})}});
    auto temp=[this](){
        auto existing=pool->make(V{});
        return formula([existing,this](Arguments args){
            if(!*existing)*existing=newSurface(1,1).bitmap;
            auto t=*existing;
            t.at(L"width"_k)=args[0];t.at(L"height"_k)=args[1];return t;
        });
    };
    auto step=uint32_t(frame.time*24);
    auto info=record({{L"cw"_k,width},{L"ch"_k,height},{L"S"_k,raw.bitmap},{L"sc"_k,sc},{L"scPrev"_k,sc},{L"st"_k,st},
        {L"step"_k,step},{L"t"_k,frame.time},{L"scale"_k,height/1080.},{L"seed"_k,a.seed},{L"allowFilter"_k,true},
        {L"tmp"_k,temp()},{L"tmp2"_k,temp()},{L"transparent"_k,true},{L"opt"_k,record({{L"transparent"_k,true}})}});
    Rect area{0,0,float(width),float(height)};
    Surface* result=&raw;
    if(active){
        auto& layer=newSurface(width,height);
        layer.blit(raw.layer->bitmap.Get(),area,area,1);
        auto def=root[registry(Effect)][V(fx)];
        double k=std::clamp(frame.time/eventDuration,0.,1.),amp=std::max(.5f,a.energy);
        if(def[L"builtin"_k])builtin(layer,raw,fx,k,amp,frame.time);
        else{
            V ev=record({{L"amp"_k,amp},{L"t"_k,0},{L"dur"_k,eventDuration},{L"seed"_k,a.seed},{L"type"_k,V(fx)}});
            auto& matte=newSurface(width,height);
            matte.resize();
            layer.matte=&matte;layer.foreground=&raw;layer.backdrop=sc[L"bg"_k];
            def[L"draw"_k]({layer.ctx,ev,k,info});
            // Match JIZURA's transparent export. A filter may recolour
            // letters or move copies of them but must leave the cover clear.
            matte.set(Matrix::Identity());
            if(!layer.erased)matte.blit(raw.layer->bitmap.Get(),area,area,1);
            check(matte.end());layer.matte=nullptr;
            layer.set(Matrix::Identity());
            layer.ctx.at(L"filter"_k)=L"none"_v;
            layer.ctx.at(L"globalCompositeOperation"_k)=L"destination-in"_v;
            layer.blit(matte.layer->bitmap.Get(),area,area,1);
        }
        check(layer.end());
        result=&layer;
        if(!def[L"builtin"_k]||fx==L"invert"){
            // Leave an outline of the original in destructive passes.
            auto& mixLayer=newSurface(width,height);
            mixLayer.blit(raw.layer->bitmap.Get(),area,area,.52f);
            mixLayer.blit(layer.layer->bitmap.Get(),area,area,.78f);
            check(mixLayer.end());
            result=&mixLayer;
        }
    }
    if(cross){
        Frame prev=frame;
        prev.text=frame.previous;
        prev.duration=frame.previousDuration;
        prev.time=std::max(0.,prev.duration-std::min(.35,prev.duration*.25));
        prev.progress=double(prev.text.size());
        prev.arrangement=frame.previousArrangement;
        prev.index=std::max(0,frame.index-1);
        auto& before=render(prev);setLine(frame);
        auto& target=newSurface(width,height);
        target.resize();
        V def=root[registry(Transition)][V(transition)];
        info.at(L"P"_k)=def[L"plan"_k]?def[L"plan"_k]({randomStream(a.seed+8),st}):record();
        def[L"draw"_k]({target.ctx,before.bitmap,result->bitmap,unit(float(frame.time/duration)),info});
        check(target.end());result=&target;
    }
    return *result;
}
}
