// SPDX-License-Identifier: GPL-3.0-only
#include "kinetic/draw.h"
#include "lyric_regions.h"
#include <d2d1effects.h>

namespace pm::kinetic::expr {
void registerModules(V root,uint64_t mask);
namespace {
constexpr View defaults[groups]{L"center",L"cut",L"still",L"cut",L"",L"none",L"none",L"push",L"",L""};
V keyOf(const Frame& frame,Group group){
    auto name=frame.arrangement.keys[group];
    return V(name.empty()?defaults[group]:name);
}
// Build this index once. Each animation then needs the core routines and
// only the modules referenced by this lyric and its optional transition.
uint64_t modulesFor(const Frame& frame){
    using MaskIndex=std::array<std::unordered_map<View,uint64_t>,groups>;
    static const auto index=[]{
        Pool memory;memory.clear();Scope use(memory);
        auto full=record();
        registerPacks(full);
        MaskIndex result;
        for(int group=0;group<groups;++group){
            auto definitions=full[registry(Group(group))];
            auto& map=result[group];
            map.reserve(catalog[group].size());
            for(auto& part:catalog[group]){
                auto module=definitions[V(part.key)][L"module"_k].integer();
                if(module>0)map.emplace(part.key,1ull<<(module-1));
            }
        }
        return result;
    }();
    auto used=[&](const Arrangement& plan){
        uint64_t bits=0;
        for(int g=0;g<groups;++g){
            auto entry=index[g].find(plan.keys[g]);
            if(entry!=index[g].end())bits|=entry->second;
        }
        return bits;
    };
    auto mask=used(frame.arrangement);
    if(!frame.arrangement.keys[Transition].empty()&&frame.time<.36)mask|=used(frame.previousArrangement);
    return mask;
}
V scheme(Color accent){
    // The accent marks on a layout should not look like words already sung.
    auto inkColor=colorValue(mix(accent,Color::rgb(0xffffff),.42f));
    auto light=colorValue(mix(accent,Color::rgb(0xffffff),.62f));
    auto dark=colorValue(mix(accent,Color::rgb(0x08091a),.93f));
    auto outline=colorValue(mix(accent,Color::rgb(0x080820),.61f));
    auto other=accent.b>accent.r?L"#ffcfaf"_v:L"#a3ebff"_v;
    return record({{L"fg"_k,L"#fffdfa"_v},{L"bg"_k,dark},{L"ink"_k,L"#f8f4ff"_v},
        {L"paper"_k,L"#fffbf1"_v},{L"accent"_k,inkColor},{L"accent2"_k,other},
        {L"dim"_k,L"#948c9e"_v},{L"sub"_k,light},{L"ghostA"_k,outline},
        {L"ghostB"_k,L"#37eaff"_v},{L"grad"_k,list({light,inkColor})}});
}
V style(V palette,const Frame& frame){
    auto sans=L"gothic_bold"_v,round=L"round"_v;
    auto display=frame.arrangement.energy>.7f?list({L"dela"_v,L"gothic_black"_v,round}):list({sans,round,sans});
    auto fonts=record({{L"display"_k,display},{L"body"_k,list({sans,round})},{L"serif"_k,list({L"mincho_bold"_v,L"mincho"_v})},
        {L"mono"_k,list({L"mono"_v})},{L"brush"_k,list({L"brush"_v})},{L"pixel"_k,list({L"dot"_v})},
        {L"hand"_k,list({L"brush"_v})},{L"round"_k,list({round})},{L"accent"_k,list({L"dela"_v})}});
    return record({{L"fonts"_k,fonts},{L"schemes"_k,list({palette})},{L"texture"_k,.42},{L"useGrad"_k,true}});
}
V language(const Frame& f){
    if(f.japanese)return L"ja"_v;
    if(f.language.starts_with(L"ko"))return L"ko"_v;
    if(f.language.starts_with(L"zh"))return V(f.language);
    for(auto ch:f.text){
        if(ch>=0xac00&&ch<=0xd7af)return L"ko"_v;
        if(ch>=0x4e00&&ch<=0x9fff)return L"zh-Hans"_v;
    }
    return L"en"_v;
}
// For cursive writing, orthographic syllables, combining marks and emoji,
// let DirectWrite shape the complete run and move it as one unit.
bool joined(View text){
    for(auto ch:text)if((ch>=0x300&&ch<=0x36f)||(ch>=0x590&&ch<=0x10ff)||
        (ch>=0x1780&&ch<=0x17ff)||ch==0x200d||(ch>=0xd800&&ch<=0xdfff)||
        (ch>=0xfe00&&ch<=0xfe0f))return true;
    return false;
}
V joinedLine(Painter& paint,Surface& surface,const Frame& frame,float w,float h,double entrance,double exit){
    float in=entrance<=0?1.f:unit(float(frame.time/entrance));
    float out=exit<=0?0.f:unit(float((frame.time-frame.duration+exit)/exit));
    float lift=std::pow(1-in,3.f),fade=out*out;
    auto area=Rect{0,0,w,h}.center(w*.83f,h*.76f).move(0,h*.045f*(lift-fade));
    auto size=std::min(w*.137f,h*.19f);
    IDWriteTextLayout* layout{};
    DWRITE_TEXT_METRICS metrics{};
    for(int j=0;j<=18;++j){
        layout=paint.canvas.typeset(frame.text,area.w,area.h,size,740,Mid,paint.lineFace,true);
        check(layout->GetMetrics(&metrics));
        if(metrics.width<=area.w&&metrics.height<=area.h*.9f)break;
        size*=.91f;
    }
    float alpha=(1-lift)*(1-fade);
    auto dc=surface.device();
    auto draw=[&](Color c,float dx=0,float dy=0,bool silhouette=false){
        paint.count();
        surface.layer->pen->SetColor(ink(c.alpha(alpha)));
        auto options=D2D1_DRAW_TEXT_OPTIONS_NO_SNAP;
        if(!silhouette)options|=D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT;
        dc->DrawTextLayout({area.x+dx,area.y+dy},layout,surface.layer->pen.Get(),options);
    };
    auto edge=Color::rgb(0x0b0910);
    draw(edge.alpha(.6f),0,size*.04f,true);
    if(paint.lyricsOnly){
        // Unlike the outline-based glyph path, a shaped run goes directly
        // through DrawTextLayout. Trace its edges without splitting a word
        // or applying a contrast adjustment to the cover underneath it.
        auto d=std::max(size*.019f,.8f*h/std::max(1u,paint.height));
        for(float dx:{-d,d})for(float dy:{-d,d})draw(edge.alpha(.76f),dx,dy,true);
    }
    if(!frame.karaoke.tokens.empty()){
        draw(Color::rgb(0xfffdfa));
        paintKaraoke(dc,layout,area,frame.accent.alpha(alpha),frame.karaoke);
    }else if(frame.progress>=frame.text.size())draw(frame.accent);
    else{
        draw(Color::rgb(0xfffdfa));
        sungRegions(layout,area,frame.progress,[&](Rect clip){
            auto depth=surface.layer->clips;
            surface.clip(clip);draw(frame.accent);surface.layer->unwind(depth);
        });
    }
    paint.report.glyphs+=unsigned(frame.text.size());
    auto box=area.center(metrics.width,metrics.height);
    return record({{L"x0"_k,box.x},{L"x1"_k,box.r()},{L"y0"_k,box.y},{L"y1"_k,box.b()},
        {L"cx"_k,box.cx()},{L"cy"_k,box.cy()},{L"boxes"_k,list()}});
}
V prepare(V definition,uint32_t seed,V st){
    auto plan=definition[L"plan"_k];
    return plan?plan({randomStream(seed),st}):record();
}
V decorProps(V key,unsigned seed){
    auto rng=randomStream(seed);
    return record({{L"id"_k,key},{L"seed"_k,seed},{L"n"_k,rng[L"int"_k]({1,3})+(key==L"sparks"_v?4:key==L"shapes"_v?3:0)},
        {L"right"_k,rng()<.5},{L"low"_k,rng()<.5},{L"accent"_k,rng()<.4},{L"corner"_k,rng()<.5},{L"big"_k,rng()<.4},
        {L"mode"_k,rng()<.5?L"count"_v:L"index"_v},{L"from"_k,rng[L"int"_k]({0,20})},{L"to"_k,rng[L"int"_k]({30,999})},
        {L"v"_k,rng[L"int"_k]({0,5})},{L"r"_k,rng()}});
}
}
void Painter::bind(){
    // Pattern recipes supply their own colour, size and tile key. Keep the
    // immutable texture, never a callback or parameter from the frame arena.
    root.at(L"cachedPlate"_k)=formula([this](Arguments args)->V{
        auto key=std::hash<View>{}(args[0].label());
        key=(key*16777619)^line->arrangement.seed;
        if(args.size()==1){
            auto* saved=resources.plates.find(key);
            if(!saved)return {};
            auto size=(*saved)->GetPixelSize();
            auto& s=newSurface(size.width,size.height);
            s.plate=*saved;
            return s.bitmap;
        }
        auto* src=surfaceOf(args[1]);
        if(!src||!src->layer)return {};
        auto size=src->layer->extent;
        auto cost=size_t(size.width)*size.height;
        if(cost>3*1024*1024)return {};
        check(src->end());
        ComPtr<ID2D1Bitmap1> texture;
        auto props=D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,src->layer->bitmap->GetPixelFormat());
        check(src->layer->dc->CreateBitmap(size,nullptr,0,props,&texture));
        check(texture->CopyFromBitmap(nullptr,src->layer->bitmap.Get(),nullptr));
        resources.plates.add(key,std::move(texture),cost);
        return {};
    });
    auto advance=formula([this](Arguments a)->V{
        auto minWidth=a[1]==L" "_v?.34f:.01f;
        return std::clamp(outline(a[1].label(),a[0]).advance,minWidth,16.f);
    });
    root.at(L"metrics"_k)=record({{L"adv"_k,advance}});
    auto layout=root[L"layoutText"_k];
    root.at(L"layoutText"_k)=formula([this,layout](Arguments a)->V{
        auto item=a[0];
        // A ruby layer can add over a third of an em above a kanji.
        // Apply the same leading to fitting and drawing a multi-row item.
        if(line&&line->japanese&&(line->font<=1||line->font==romajiFont)&&
           !item[L"vertical"_k]&&item[L"text"_k].label().contains(L'\n'))
            item.at(L"lead"_k)=std::max(1.64f,value(item,L"lead"_k,1.3f));
        return layout.run(a.values);
    });
    root.at(L"drawItem"_k)=formula([this](Arguments a)->V{return drawItem(a[0],a[1]);});
    auto mainDraw=root[L"mainDraw"_k];
    root.at(L"mainDraw"_k)=formula([this,mainDraw](Arguments a)->V{
        // Layouts can emit one item per character or word. Associate it with
        // the next occurrence before timing, clipping, shadows and echoes
        // duplicate the item. Hidden letters still consume their position.
        auto item=a[1];
        auto content=item[L"text"_k].label();
        if(line&&!content.empty()){
            auto offset=line->text.find(content,lyricCursor);
            if(offset==View::npos)offset=line->text.find(content);
            if(offset!=View::npos){
                item.at(L"sungAt"_k)=offset;
                lyricCursor=offset+content.size();
            }
        }
        return mainDraw.run(a.values);
    });
}
Surface& Painter::render(const Frame& frame){
    setLine(frame);
    lyricCursor=0;
    root.at(L"lang"_k)=language(frame);
    auto& surface=newSurface(width,height);
    if(lyricsOnly)lettering=&surface;
    const auto sc=scheme(frame.accent),st=style(sc,frame);
    auto& a=frame.arrangement;
    const auto seed=a.seed;
    const float scale=height/1080.f,W=width/scale,H=1080.f;
    const double d=frame.duration,t=std::clamp(frame.time,0.,d);
    const auto layout=keyOf(frame,Layout),hold=keyOf(frame,Hold),exit=keyOf(frame,Exit);
    const bool joining=!frame.previous.empty()&&!a.keys[Transition].empty();
    const auto enter=joining?L"cut"_v:keyOf(frame,Enter);
    const auto bg=keyOf(frame,Background),treat=keyOf(frame,Treatment),cam=keyOf(frame,Camera);
    const auto decoration=keyOf(frame,Decor);
    auto def=root[registry(Layout)][layout];
    auto camera=root[registry(Camera)][cam],background=root[registry(Background)][bg];
    auto decorationDef=root[registry(Decor)][decoration];
    auto lyric=V(frame.text);
    auto n=root[L"glyphCount"_k]({lyric});
    auto interval=[&](Group group,V id,Key key,double normal,double fraction){
        auto durationFn=root[registry(group)][id][key];
        double seconds=durationFn?durationFn({d,n}).number(normal):normal;
        if(!std::isfinite(seconds))seconds=normal;
        return std::clamp(seconds,0.,std::min(d*fraction,frame.wordTimed?normal:1.5));
    };
    double entry=enter==L"cut"_v?.12:interval(Enter,enter,L"inDur"_k,frame.wordTimed?.23:.48,.38);
    // Video presets may spend a full second on the exit. A lyric should
    // remain visible through the last sung word, even on quick verses.
    double leaving=exit==L"cut"_v?0:std::min(.38,interval(Exit,exit,L"outDur"_k,frame.wordTimed?.15:.32,.18));
    if(lyricsOnly){
        // A confetti or plate preset would ordinarily start by showing only
        // its prop. Keep that lead-in short so the vocal remains visible.
        entry=std::min(entry,.28);
        leaving=std::min(leaving,.20);
        if(frame.wordTimed&&!frame.karaoke.tokens.empty()){
            // Keep the first syllable visible as it starts. The playback
            // clock already includes the 150 ms rich-sync lead.
            entry=std::min(entry,.11);
            leaving=std::min(leaving,.065);
        }
    }
    auto cut=record({{L"text"_k,lyric},{L"lineText"_k,lyric},{L"note"_k,nullptr},{L"words"_k,root[L"chunkText"_k]({lyric})},
        {L"index"_k,frame.index},{L"line"_k,frame.index},{L"n"_k,n},{L"W"_k,W},{L"H"_k,H},{L"start"_k,0},
        {L"end"_k,d},{L"dur"_k,d},{L"seed"_k,seed},{L"scheme"_k,0},{L"stagger"_k,std::min(.03,d*.11/std::max(1,n.integer()))},
        {L"inDur"_k,entry},{L"outDur"_k,leaving},
        {L"layout"_k,layout},{L"enter"_k,enter},{L"hold"_k,hold},{L"exit"_k,exit},
        {L"treat"_k,treat},{L"cam"_k,cam},{L"bg"_k,bg}});
    // The focus and bubble presets can crop a later word or draw only
    // a decoration at its onset. Keep the complete shaped run for synced
    // vocals, with the same entrance, exit and per-word DirectWrite mask.
    bool whole=joined(frame.text)||(lyricsOnly&&frame.wordTimed&&!frame.karaoke.tokens.empty()&&
        (layout==L"tyLineFocus"_v||layout==L"bubble"_v));
    auto params=whole?record():def[L"plan"_k]({randomStream(seed),cut,st});
    if(layout==L"center"_v){
        // Avoid a stretched face or widely spaced words during fast verses.
        params.at(L"sx"_k)=1;
        params.at(L"track"_k)=frame.japanese?.055:.012;
        params.at(L"accent"_k)=false;
        params.at(L"ox"_k)=params.at(L"oy"_k)=0;
    }
    cut.at(L"params"_k)=params?params:record();
    cut.at(L"treatP"_k)=prepare(root[registry(Treatment)][treat],seed+1,st);
    cut.at(L"camP"_k)=prepare(camera,seed+2,st);
    cut.at(L"bgP"_k)=prepare(background,seed+3,st);
    auto dec=decorProps(decoration,seed+4);
    cut.at(L"decor"_k)=decoration?list({dec}):list();
    auto fx=record({{L"hideNo"_k,false},{L"hideTime"_k,false},{L"motion"_k,a.energy},{L"glitch"_k,a.energy*.5}});
    auto beats=list();
    for(int i=0;i<256&&i*.5<d;++i)beats.push(i*.5);
    auto plan=record({{L"W"_k,W},{L"H"_k,H},{L"style"_k,st},{L"fx"_k,fx},{L"fps"_k,60},
        {L"duration"_k,d},{L"beats"_k,beats},{L"cuts"_k,list({cut})},{L"lines"_k,list({cut})},
        {L"title"_k,V(frame.title)},{L"artist"_k,V(frame.artist)}});
    auto beat=record({{L"len"_k,.5},{L"since"_k,std::fmod(t,.5)},{L"index"_k,int(2*t)}});
    auto opt=record({{L"pass"_k,L"main"_v},{L"t"_k,t},{L"lt"_k,t},{L"ltb"_k,t},
        {L"scale"_k,scale},{L"step"_k,std::floor(t*24)},{L"allowFilter"_k,!lyricsOnly},{L"energy"_k,a.energy},{L"beat"_k,beat}});
    auto env=root[L"makeEnv"_k]({surface.ctx,plan,cut,sc,opt});
    surface.set(Matrix::Scale(scale,scale));
    if(bg!=L"none"_v){
        surface.save();
        surface.opacity=.34f;
        background[L"draw"_k]({env,cut[L"bgP"_k]});
        surface.opacity=1;surface.restore();
    }
    auto view=lyricsOnly?V{}:camera[L"get"_k]({env,cut[L"camP"_k]});
    float zoom=value(view,L"s"_k,1);
    surface.save();
    surface.apply(Matrix::Translation(-W/2,-H/2)*Matrix::Scale(zoom*value(view,L"sx"_k,1),zoom*value(view,L"sy"_k,1))*
        Matrix::Skew(value(view,L"skx"_k),0)*Matrix::Rotation(value(view,L"rot"_k))*
        Matrix::Translation(W/2+value(view,L"x"_k),H/2+value(view,L"y"_k)));
    auto back=decorationDef[L"layer"_k]==L"back"_v;
    if(back)decorationDef[L"draw"_k]({env,nullptr,dec});
    auto bounds=whole?joinedLine(*this,surface,frame,W,H,enter==L"cut"_v?0:entry,leaving):
        def[L"render"_k]({env});
    if(decoration&&!back)decorationDef[L"draw"_k]({env,bounds,dec});
    surface.restore();check(surface.end());
    return surface;
}
}
namespace pm::kinetic {
using namespace expr;
struct Renderer::State {
    Pool arena;
    Resources data;
    explicit State(Canvas& c):data(c.context()){}
};
Renderer::Renderer()=default;
Renderer::~Renderer()=default;
void Renderer::clear(){state.reset();}
Report Renderer::draw(Canvas& canvas,Rect rect,const Frame& frame){
    return render(canvas,rect,frame,false);
}
Report Renderer::drawLyrics(Canvas& canvas,Rect rect,Frame frame){
    // Check the final render request too. An old saved effect, an older
    // arrangement or a pin must never leak into the cover playback pass.
    for(int group=0;group<groups;++group)
        if(!textGroup(group))frame.arrangement.keys[group]={};
    frame.previous={};
    return render(canvas,rect,frame,true);
}
Report Renderer::render(Canvas& canvas,Rect rect,const Frame& frame,bool lyricsOnly){
    if(frame.text.empty()||frame.text.size()>320||frame.arrangement.still||frame.duration<=0||rect.w<16||rect.h<16)return {};
    try{
        const auto modules=modulesFor(frame);
        ComPtr<ID2D1Device> dev;
        canvas.context()->GetDevice(&dev);
        if(!state||dev!=state->data.device)state=std::make_unique<State>(canvas);
        auto& arena=state->arena;
        arena.clear();
        Scope use(arena);
        auto root=record();
        Painter paint(canvas,state->data,root);
        paint.lyricsOnly=lyricsOnly;
        auto previous=std::exchange(current,&paint);
        OnExit restore{[previous]{current=previous;}};
        // A square cover at 4K can otherwise allocate six 1920² layers in
        // a single transition. Give both aspect ratios the same Full HD
        // pixel budget, leaving room for ten overlapping render targets.
        // Keep the scale stable over the line, including its first frame.
        auto ratio=std::min({canvas.dpi/96.f,1920.f/std::max(rect.w,rect.h),
            std::sqrt((1920.f*1080.f)/(rect.w*rect.h))});
        paint.width=std::max(1u,UINT(std::lround(rect.w*ratio)));
        paint.height=std::max(1u,UINT(std::lround(rect.h*ratio)));
        registerModules(root,modules);
        for(int group=0;group<groups;++group){
            auto key=frame.arrangement.keys[group];
            if(!key.empty()&&!root[registry(Group(group))][V(key)])return {};
        }
        paint.bind();
        auto& raw=paint.render(frame);
        if(!paint.report.glyphs&&frame.time>std::min(frame.duration*.25,.5)&&frame.time<frame.duration*.8)return paint.report;
        auto& output=lyricsOnly?raw:paint.compose(raw,frame);
        check(output.end());
        if(!output.layer)return paint.report;
        auto target=rect.raw();
        auto dc=canvas.context();
        auto& halo=paint.shadow;
        if(halo.softness>0){
            ComPtr<ID2D1Effect> shadow;
            check(dc->CreateEffect(CLSID_D2D1Shadow,&shadow));
            shadow->SetInput(0,output.layer->bitmap.Get());
            float scale=paint.height/1080.f;
            auto c=halo.color;
            check(shadow->SetValue(D2D1_SHADOW_PROP_COLOR,D2D1_VECTOR_4F{c.r,c.g,c.b,c.a}));
            check(shadow->SetValue(D2D1_SHADOW_PROP_BLUR_STANDARD_DEVIATION,
                std::clamp(halo.softness*scale*.46f,.25f,28.f)));
            Matrix saved;
            dc->GetTransform(&saved);
            dc->PushAxisAlignedClip(target,D2D1_ANTIALIAS_MODE_ALIASED);
            // The lettering texture is rasterized in physical pixels. DrawImage
            // interprets an effect output in the target's units, whereas the
            // DrawBitmap below has an explicit destination. Match the two even
            // when the scratch texture is capped below the monitor resolution.
            auto units=dc->GetUnitMode();
            float pixels=units==D2D1_UNIT_MODE_DIPS?canvas.dpi/96.f:1.f;
            dc->SetUnitMode(D2D1_UNIT_MODE_PIXELS);
            dc->SetTransform(Matrix::Translation(halo.x*scale,halo.y*scale)*
                Matrix::Scale(rect.w/paint.width,rect.h/paint.height)*Matrix::Translation(rect.x,rect.y)*
                saved*Matrix::Scale(pixels,pixels));
            dc->DrawImage(shadow.Get());
            dc->SetUnitMode(units);
            dc->SetTransform(saved);
            dc->PopAxisAlignedClip();
        }
        dc->DrawBitmap(output.layer->bitmap.Get(),&target,1,D2D1_INTERPOLATION_MODE_LINEAR,nullptr,nullptr);
        paint.report.drawn=true;
        paint.report.bytes=arena.footprint();
        return paint.report;
    }catch(const std::exception& e){
        OutputDebugStringA(e.what());
        clear();
        return {};
    }
}
std::vector<Str> missingEffects(){
    Pool arena;arena.clear();Scope use(arena);
    auto root=record();registerPacks(root);
    constexpr Key function[groups]{L"render"_k,L"apply"_k,L"apply"_k,L"apply"_k,L"draw"_k,L"apply"_k,
        L"draw"_k,L"get"_k,L"draw"_k,L"draw"_k};
    std::vector<Str> missing;
    for(int i=0;i<groups;++i)for(auto& part:catalog[i]){
        auto definition=root[registry(Group(i))][V(part.key)];
        if(definition[function[i]].kind!=V::Formula&&!(i==Effect&&definition[L"builtin"_k]))
            missing.push_back(std::format(L"{} / {}",names[i],part.key));
    }
    return missing;
}
}
