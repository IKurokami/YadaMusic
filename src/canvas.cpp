#include "canvas.h"
#include "ui/sur_symbols.h"
#include "startup.h"
#include "dib.h"
#include "letter_wave.h"
#include "media_icons.h"
#include "lyric_regions.h"
#include <numbers>
#include "material_motion.h"
#include <bit>
namespace pm {
using namespace D2D1;
namespace {
D2D1_COLOR_F rgba(Color c){return ColorF(c.r,c.g,c.b,c.a);}
size_t keyOf(std::initializer_list<size_t> fields){
    size_t n=14695981039346656037ull;
    for(auto f:fields)n=(n^f)*1099511628211ull;
    return n;
}
size_t quant(float f){return size_t(std::lround(f*8));}
size_t colorKey(Color c){
    // An almost-opaque animated stop must not be reused for the final,
    // opaque backdrop. Keep its colour and coverage exact.
    return keyOf({std::bit_cast<uint32_t>(c.r),std::bit_cast<uint32_t>(c.g),
                  std::bit_cast<uint32_t>(c.b),std::bit_cast<uint32_t>(c.a)});
}
}
Canvas::GlassItems::GlassItems(Canvas& c,float amount):target(c),prior(c.itemLight){
    if(!c.solidMaterials&&!c.temporary&&c.optics.ps)
        c.itemLight=std::max(prior,std::clamp(c.glassDim*.01f*amount,0.f,1.f));
}
Color Canvas::itemColor(Color c,bool glyph)const{
    if(itemLight<=0||c.a<=0)return c;
    // Lift midtones smoothly, leaving black and peak white fixed. Protect
    // dark ink on light buttons and retain colour in saturated accents.
    float peak=std::max({c.r,c.g,c.b});
    float amount=itemLight*std::min(1.f,peak*2.4f);
    auto lift=[amount](float x){return x+amount*x*(1-x);};
    if(glyph)c.a+=itemLight*.82f*c.a*(1-c.a);
    return {lift(c.r),lift(c.g),lift(c.b),c.a};
}
ID2D1SolidColorBrush* Canvas::pen(Color c,bool glyph){
    brush->SetColor(rgba(itemColor(c,glyph)));return brush.Get();
}
void Canvas::clip(Rect r){if(framebuffer())return dib->clip(r);dc->PushAxisAlignedClip(r.raw(),D2D1_ANTIALIAS_MODE_ALIASED);}
void Canvas::unclip(){if(framebuffer())return dib->pop();dc->PopAxisAlignedClip();}
ID2D1Geometry* Canvas::rounded(float w,float h,float radius){
    size_t id=keyOf({7,quant(w),quant(h),quant(radius)});
    if(auto p=paths.find(id))return p->Get();
    ComPtr<ID2D1RoundedRectangleGeometry> m;
    check(d2->CreateRoundedRectangleGeometry(RoundedRect(RectF(0,0,w,h),radius,radius),&m));
    return paths.add(id,m).Get();
}
ID2D1Geometry* Canvas::rounded(float w,float h,groups::Corners corners){
    const float limit=.5f*std::min(w,h);
    auto bound=[limit](float r){return std::clamp(r,0.f,limit);};
    const auto tl=bound(corners.top.leading),tr=bound(corners.top.trailing);
    const auto bl=bound(corners.bottom.leading),br=bound(corners.bottom.trailing);
    if(tl==tr&&tl==bl&&tl==br)return rounded(w,h,tl);
    // Share a single outline between the pane mask and its border. Drawing
    // two clipped halves would also run controls and animation updates twice.
    auto key=keyOf({17,quant(w),quant(h),quant(tl),quant(tr),quant(bl),quant(br)});
    if(auto p=paths.find(key))return p->Get();
    ComPtr<ID2D1PathGeometry> g;check(d2->CreatePathGeometry(&g));
    ComPtr<ID2D1GeometrySink> sink;check(g->Open(&sink));
    sink->BeginFigure({tl,0},D2D1_FIGURE_BEGIN_FILLED);
    auto corner=[&](D2D1_POINT_2F start,D2D1_POINT_2F end,float radius){
        sink->AddLine(start);
        if(radius>0)sink->AddArc(ArcSegment(end,SizeF(radius,radius),0,
            D2D1_SWEEP_DIRECTION_CLOCKWISE,D2D1_ARC_SIZE_SMALL));
    };
    corner({w-tr,0},{w,tr},tr);
    corner({w,h-br},{w-br,h},br);
    corner({bl,h},{0,h-bl},bl);
    corner({0,tl},{tl,0},tl);
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);check(sink->Close());
    return paths.add(key,g).Get();
}
void Canvas::mask(Rect r,float radius,float alpha){
    if(framebuffer())return dib->push(radius>0?rounded(r.w,r.h,radius):nullptr,Matrix3x2F::Translation(r.x,r.y),alpha);
    dc->PushLayer(LayerParameters1(InfiniteRect(),radius>0?rounded(r.w,r.h,radius):nullptr,
        D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,Matrix3x2F::Translation(r.x,r.y),alpha),nullptr);
}
void Canvas::mask(Rect r,groups::Corners corners,float alpha){
    if(corners.uniform())return mask(r,corners.top.leading,alpha);
    if(framebuffer())return dib->push(rounded(r.w,r.h,corners),Matrix3x2F::Translation(r.x,r.y),alpha);
    dc->PushLayer(LayerParameters1(InfiniteRect(),rounded(r.w,r.h,corners),
        D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,Matrix3x2F::Translation(r.x,r.y),alpha),nullptr);
}
// Fade the artwork itself. At the transparent end the destination (a
// tinted page or the live scene behind a preview) survives unchanged.
void Canvas::fadeMask(Rect fade,bool horizontal){
    if(framebuffer())return dib->clip(fade);
    auto key=keyOf({0x66616465,size_t(horizontal)});
    auto p=gradients.find(key);
    if(!p){
        D2D1_GRADIENT_STOP stops[9];
        for(unsigned i=0;i<std::size(stops);++i){
            float t=float(i)/(std::size(stops)-1);
            stops[i]={t,ColorF(1.f,1.f,1.f,1-t*t*(3-2*t))};
        }
        ComPtr<ID2D1GradientStopCollection> s;
        check(dc->CreateGradientStopCollection(stops,UINT32(std::size(stops)),&s));
        ComPtr<ID2D1LinearGradientBrush> g;
        check(dc->CreateLinearGradientBrush(LinearGradientBrushProperties({0,0},{1,1}),s.Get(),&g));
        p=std::addressof(gradients.add(key,std::move(g)));
    }
    (*p)->SetStartPoint({fade.x,fade.y});
    (*p)->SetEndPoint(horizontal?Point2F(fade.r(),fade.y):Point2F(fade.x,fade.b()));
    dc->PushLayer(LayerParameters1(InfiniteRect(),nullptr,D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
        Matrix3x2F::Identity(),1,p->Get()),nullptr);
}
void Canvas::unmask(){if(framebuffer())return dib->pop();dc->PopLayer();}
void Canvas::box(Rect r,float rad,Color c,float stroke){
    if(r.w<=0||r.h<=0||c.a<=0)return;
    rad=std::clamp(rad,0.f,.5f*std::min(r.w,r.h));
    if(framebuffer())return dib->path(rounded(r.w,r.h,rad),Matrix3x2F::Translation(r.x,r.y),c,stroke);
    auto rr=RoundedRect(r.raw(),rad,rad);
    if(stroke>0)dc->DrawRoundedRectangle(rr,pen(c),stroke);
    else dc->FillRoundedRectangle(rr,pen(c));
}
void Canvas::box(Rect r,groups::Corners corners,Color c,float stroke){
    if(corners.uniform())return box(r,corners.top.leading,c,stroke);
    if(r.w<=0||r.h<=0||c.a<=0)return;
    auto path=rounded(r.w,r.h,corners);
    if(framebuffer())return dib->path(path,Matrix3x2F::Translation(r.x,r.y),c,stroke);
    D2D1_MATRIX_3X2_F old;dc->GetTransform(&old);
    dc->SetTransform(Matrix3x2F::Translation(r.x,r.y)*old);
    if(stroke>0)dc->DrawGeometry(path,pen(c),stroke);
    else dc->FillGeometry(path,pen(c));
    dc->SetTransform(old);
}
void Canvas::circle(float x,float y,float radius,Color c){
    if(framebuffer())return box({x-radius,y-radius,radius*2,radius*2},radius,c);
    if(radius>0&&c.a>0)dc->FillEllipse(Ellipse({x,y},radius,radius),pen(c));
}
void Canvas::gradient(Rect r,float radius,Color a,Color b,bool vertical){
    gradient(r,radius,a,b,vertical?r.x:r.r(),r.b());
}
void Canvas::gradient(Rect r,float radius,Color a,Color b,float endX,float endY){
    if(framebuffer()){
        D2D1_GRADIENT_STOP stops[]={{0,rgba(a)},{1,rgba(b)}};
        return dib->gradient(rounded(r.w,r.h,radius),Matrix3x2F::Translation(r.x,r.y),{0,0},{endX-r.x,endY-r.y},stops);
    }
    auto key=keyOf({colorKey(a),colorKey(b)});
    auto p=gradients.find(key);
    if(!p){
        D2D1_GRADIENT_STOP stops[]={{0,rgba(a)},{1,rgba(b)}};
        ComPtr<ID2D1GradientStopCollection> s;
        check(dc->CreateGradientStopCollection(stops,2,&s));
        ComPtr<ID2D1LinearGradientBrush> g;
        check(dc->CreateLinearGradientBrush(LinearGradientBrushProperties({0,0},{1,1}),s.Get(),&g));
        p=std::addressof(gradients.add(key,std::move(g)));
    }
    (*p)->SetStartPoint({r.x,r.y});(*p)->SetEndPoint({endX,endY});
    dc->FillRoundedRectangle(RoundedRect(r.raw(),radius,radius),p->Get());
}
void Canvas::glow(Rect r,Color color){
    if(framebuffer())return box(r,std::min(r.w,r.h)*.5f,color.alpha(color.a*.3f));
    if(r.w<=0||r.h<=0||color.a<=0)return;
    // Cache only the pigment. Animation changes the ellipse and opacity.
    float opacity=color.a;color.a=1;
    auto key=colorKey(color);
    auto p=glows.find(key);
    if(!p){
        D2D1_GRADIENT_STOP stops[]={{0,rgba(color.alpha(1))},{.45f,rgba(color.alpha(.57f))},
            {.82f,rgba(color.alpha(.10f))},{1,rgba(color.alpha(0))}};
        ComPtr<ID2D1GradientStopCollection> s;
        check(dc->CreateGradientStopCollection(stops,4,&s));
        ComPtr<ID2D1RadialGradientBrush> g;
        check(dc->CreateRadialGradientBrush(RadialGradientBrushProperties({0,0},{0,0},1,1),s.Get(),&g));
        p=std::addressof(glows.add(key,std::move(g)));
    }
    (*p)->SetCenter({r.cx(),r.cy()});
    (*p)->SetRadiusX(r.w*.5f);(*p)->SetRadiusY(r.h*.5f);
    (*p)->SetOpacity(opacity);
    dc->FillRectangle(r.raw(),p->Get());
}
void Canvas::line(float x1,float y1,float x2,float y2,float thickness,Color c){
    if(framebuffer())return dib->line(x1,y1,x2,y2,thickness,c);
    dc->DrawLine({x1,y1},{x2,y2},pen(c),thickness,round.Get());
}
void Canvas::loadSystemFamilies(){
    if(!systemFamilies.empty()||!dw)return;
    ComPtr<IDWriteFontCollection> collection;
    if(FAILED(dw->GetSystemFontCollection(&collection,TRUE)))return;
    for(UINT32 i=0;i<collection->GetFontFamilyCount();++i){
        ComPtr<IDWriteFontFamily> group;
        ComPtr<IDWriteLocalizedStrings> names;
        if(FAILED(collection->GetFontFamily(i,&group))||FAILED(group->GetFamilyNames(&names)))continue;
        UINT32 index{},length{};
        BOOL found{};
        if(FAILED(names->FindLocaleName(L"en-us",&index,&found))||!found)index=0;
        if(FAILED(names->GetStringLength(index,&length))||!length||length>127)continue;
        Str value(length,L'\0');
        if(FAILED(names->GetString(index,value.data(),length+1))||value.front()==L'@')continue;
        systemFamilies.push_back(std::move(value));
    }
    std::ranges::sort(systemFamilies,[](const Str& a,const Str& b){return _wcsicmp(a.c_str(),b.c_str())<0;});
    systemFamilies.erase(std::unique(systemFamilies.begin(),systemFamilies.end()),systemFamilies.end());
}
int Canvas::installedFace(View name)const{
    auto it=std::ranges::find(systemFamilies,name);
    return it==systemFamilies.end()?0:-2-int(it-systemFamilies.begin());
}
int Canvas::lyricFace(View text,View language,int selection,bool japanese){
    if(!selection&&typography.lyrics)return typography.lyrics;
    int face=selection>=2?FirstLyricFace+selection-2:selection==1||japanese?FuriganaFace:0;
    if(!face&&(typography.ui||typography.heading))face=DefaultFace;
    if(japanese)return face;
    auto vietnameseLetter=[](wchar_t c){
        return (c>=0x1ea0&&c<=0x1ef9)||View(L"ĂăĐđĨĩŨũƠơƯư\u0306\u0309\u031b\u0323").contains(c);
    };
    auto accent=[&](wchar_t c){
        return vietnameseLetter(c)||View(L"ÀÁÂÃÈÉÊÌÍÒÓÔÕÙÚÝàáâãèéêìíòóôõùúý\u0300\u0301\u0302\u0303").contains(c);
    };
    bool vi=language.size()>=2&&(language[0]==L'v'||language[0]==L'V')&&(language[1]==L'i'||language[1]==L'I')
        &&(language.size()==2||language[2]==L'-'||language[2]==L'_');
    if(!vi&&!std::ranges::any_of(text,[&](wchar_t c){return language.empty()?accent(c):vietnameseLetter(c);}))return face;
    // Resolve the whole line before an effect separates it into individual glyphs.
    // Keep an explicit font only if it can draw every accent without substitution.
    if(!hasLyricFont(selection))return VietnameseFace;
    auto& font=lyricCoverage[selection];
    if(!font){
        auto& name=lyricFamilies[selection];
        auto& collection=lyricCollections[selection];
        UINT32 index{};BOOL found{};
        ComPtr<IDWriteFontFamily> group;
        if(FAILED(collection->FindFamilyName(name.c_str(),&index,&found))||!found||
           FAILED(collection->GetFontFamily(index,&group))||FAILED(group->GetFont(0,&font)))return VietnameseFace;
    }
    for(auto c:text)if(accent(c)){
        BOOL supported{};
        if(FAILED(font->HasCharacter(c,&supported))||!supported)return VietnameseFace;
    }
    return face;
}
Canvas::TextRun& Canvas::textRun(View str,float widthDip,float heightDip,float size,int weight,Align align,int symbol,bool wrap,float spacing){
    Rect r{0,0,widthDip,heightDip};
    // A spring can still be positive on its final frame and round to 0.
    // DirectWrite requires a positive em size, even for invisible glyphs.
    size=std::max(.25f,std::round(size*4)*.25f);
    if(!symbol)symbol=size>=20&&typography.heading?typography.heading:typography.ui;
    if(symbol==DefaultFace)symbol=0;
    auto fk=keyOf({quant(size),size_t(weight),size_t(symbol),size_t(wrap)});
    size_t key=keyOf({fk,std::hash<View>{}(str),quant(r.w),quant(r.h),size_t(align),quant(spacing)});
    auto p=layouts.find(key);
    if(!p){
        bool icon=symbol==1||symbol==2;
        auto format=formats.find(fk);
        if(!format){
            ComPtr<IDWriteTextFormat> f;
            bool systemFamily=symbol==SerifFace||symbol==MonoFace;
            auto name=symbol==1?L"YadaSymbols0":symbol==2?L"YadaSymbols1":
                symbol==SerifFace?L"Georgia":symbol==MonoFace?L"Consolas":family.c_str();
            auto collection=systemFamily?nullptr:fonts.Get();
            int selection=symbol==FuriganaFace?1:symbol>=FirstLyricFace?symbol-FirstLyricFace+2:0;
            if(symbol<=-2&&size_t(-2-symbol)<systemFamilies.size()){
                name=systemFamilies[-2-symbol].c_str();
                collection=nullptr;
            }else if(symbol==VietnameseFace)name=googleSansFamily;
            else if(hasLyricFont(selection)){
                name=lyricFamilies[selection].c_str();
                collection=lyricCollections[selection].Get();
            }
            auto locale=symbol==VietnameseFace?L"vi-VN":isReadingFace(symbol)?L"ja-JP":L"en-US";
            check(dw->CreateTextFormat(name,collection,DWRITE_FONT_WEIGHT(weight),DWRITE_FONT_STYLE_NORMAL,DWRITE_FONT_STRETCH_NORMAL,size,locale,&f));
            f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            f->SetWordWrapping(wrap?DWRITE_WORD_WRAPPING_WRAP:DWRITE_WORD_WRAPPING_NO_WRAP);
            if(!wrap&&!icon){
                if(!ellipsis)dw->CreateEllipsisTrimmingSign(f.Get(),&ellipsis);
                DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER,0,0};
                f->SetTrimming(&trim,ellipsis.Get());
            }
            format=std::addressof(formats.add(fk,std::move(f)));
        }
        ComPtr<IDWriteTextLayout> layout;
        check(dw->CreateTextLayout(str.data(),UINT32(str.size()),format->Get(),r.w,r.h,&layout));
        if(!icon&&std::ranges::any_of(str,[](wchar_t c){return c>=0x590&&c<=0x8ff;})){
            // Choose the paragraph direction by its first strong character.
            // Keep UI alignment relative to the same physical edge.
            for(auto ch:str){
                WORD cls{};
                if(!GetStringTypeW(CT_CTYPE2,&ch,1,&cls))continue;
                if(cls==C2_LEFTTORIGHT)break;
                if(cls!=C2_RIGHTTOLEFT)continue;
                layout->SetReadingDirection(DWRITE_READING_DIRECTION_RIGHT_TO_LEFT);
                if(align!=Mid)align=align==Left?Right:Left;
                break;
            }
        }
        layout->SetTextAlignment(align==Left?DWRITE_TEXT_ALIGNMENT_LEADING:align==Mid?DWRITE_TEXT_ALIGNMENT_CENTER:DWRITE_TEXT_ALIGNMENT_TRAILING);
        ComPtr<IDWriteTextLayout4> varied;
        if(!icon&&SUCCEEDED(layout.As(&varied))){
            DWRITE_FONT_AXIS_VALUE axes[]={{DWRITE_FONT_AXIS_TAG_WEIGHT,float(weight)},
                {DWRITE_FONT_AXIS_TAG_OPTICAL_SIZE,size},
                {DWRITE_FONT_AXIS_TAG(DWRITE_MAKE_FONT_AXIS_TAG('R','O','N','D')),size>=20?65.f:32.f}};
            varied->SetFontAxisValues(axes,3,{0,UINT32(str.size())});
            if(spacing!=0)varied->SetCharacterSpacing(0,spacing,0,{0,UINT32(str.size())});
        }
        p=std::addressof(layouts.add(key,TextRun{std::move(layout)}));
    }
    return *p;
}
float Canvas::text(View str,Rect r,float size,Color c,int weight,Align align,int symbol,bool wrap,float spacing){
    if(str.empty()||r.w<=0||r.h<=0||size<=0)return 0;
    startup::once(startup::log.firstText);
    auto& run=textRun(str,r.w,r.h,size,weight,align,symbol,wrap,spacing);
    auto p=run.layout.Get();
    startup::once(startup::log.textReady);
    if(framebuffer()){if(c.a>0)dib->glyphs(p,r.x,r.y,c);}
    else if(c.a>0&&!symbol&&letterTime<.60f){
        D2D1_MATRIX_3X2_F world;dc->GetTransform(&world);
        float x=std::clamp((r.x+world._31)/std::max(1.f,page.source.w),0.f,1.f);
        float y=std::clamp((r.y+world._32)/std::max(1.f,page.source.h),0.f,1.f);
        float age=letterTime-.135f*y-.034f*x;
        float step=std::min(.037f,.245f/str.size());
        if(age>0)LetterWave(dc.Get(),pen(c,true),UINT(str.size()),age,0,step,.178f,std::min(8.f,size*.39f)).paint(p,r);
    }else if(c.a>0)dc->DrawTextLayout({r.x,r.y},p,pen(c,true),D2D1_DRAW_TEXT_OPTIONS_NO_SNAP|D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
    run.measure();
    startup::once(startup::log.firstGlyph);
    return run.width;
}
void Canvas::caption(View line,Rect r,Color ink,float age,float exit){
    if(line.empty()||age<=0||exit>=1)return;
    auto layout=typeset(line,r.w,r.h,13.5f,560,Mid);
    LetterWave(dc.Get(),pen(ink,true),UINT(line.size()),age,exit,.036f,.268f,6.6f).paint(layout,r);
}
void Canvas::sungText(View str,Rect r,float size,int weight,Color base,Color sung,double progress,bool wrap,Align align,int face){
    if(str.empty()||r.w<=0||r.h<=0)return;
    if(progress>=str.size()){text(str,r,size,sung,weight,align,face,wrap);return;}
    text(str,r,size,base,weight,align,face,wrap);
    if(progress<=0)return;
    // A proportional font cannot be swept accurately by multiplying the
    // string width by elapsed time. Ask DirectWrite for the current cluster.
    auto layout=typeset(str,r.w,r.h,size,weight,align,face,wrap);
    sungRegions(layout,r,progress,[&](Rect part){
        clip(part);text(str,r,size,sung,weight,align,face,wrap);unclip();
    });
}
void paintKaraoke(ID2D1DeviceContext* dc,IDWriteTextLayout* layout,Rect area,Color sung,Karaoke timing){
    if(timing.tokens.empty()||sung.a<=0)return;
    ComPtr<ID2D1SolidColorBrush> solid;
    ComPtr<ID2D1LinearGradientBrush> ramp;
    auto draw=[&](Rect r,bool rtl,WordInk ink){
        auto clip=r.intersect(area);
        if(clip.w<=0||clip.h<=0||!ink.visible())return;
        ID2D1Brush* pen{};
        if(ink.complete()){
            if(!solid)check(dc->CreateSolidColorBrush(rgba(sung),&solid));
            solid->SetOpacity(ink.opacity);pen=solid.Get();
        }else{
            auto x=[&](float t){return rtl?r.r()-r.w*t:r.x+r.w*t;};
            if(!ramp){
                D2D1_GRADIENT_STOP stops[]={{0,rgba(sung)},{1,rgba(sung.alpha(0))}};
                ComPtr<ID2D1GradientStopCollection> colors;
                check(dc->CreateGradientStopCollection(stops,2,&colors));
                check(dc->CreateLinearGradientBrush(LinearGradientBrushProperties({0,0},{1,0}),colors.Get(),&ramp));
            }
            ramp->SetStartPoint({x(ink.solid),0});ramp->SetEndPoint({x(ink.edge)+(rtl?-1.f:1.f),0});
            ramp->SetOpacity(ink.opacity);pen=ramp.Get();
        }
        dc->PushAxisAlignedClip(clip.raw(),D2D1_ANTIALIAS_MODE_ALIASED);
        dc->DrawTextLayout({area.x,area.y},layout,pen,D2D1_DRAW_TEXT_OPTIONS_NO_SNAP|D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
        dc->PopAxisAlignedClip();
    };
    for(auto& cue:timing.tokens){
        auto ink=timing.ink(cue);
        if(!ink.visible()||cue.last<=cue.first)continue;
        if(karaokeLetters(layout,area,cue,ink,draw))continue;
        DWRITE_HIT_TEST_METRICS local[12],*hits=local;
        UINT count{};
        auto range=[&](UINT capacity){
            return layout->HitTestTextRange(UINT(cue.first),UINT(cue.last-cue.first),area.x,area.y,hits,capacity,&count);
        };
        auto result=range(UINT(std::size(local)));
        std::vector<DWRITE_HIT_TEST_METRICS> extra;
        if(result==HRESULT_FROM_WIN32(ERROR_INSUFFICIENT_BUFFER)&&count<=4096){
            extra.resize(count);hits=extra.data();result=range(count);
        }
        if(FAILED(result))continue;
        float width=0,offset=0;
        for(unsigned i=0;i<count;++i)width+=hits[i].width;
        if(!width)continue;
        for(unsigned i=0;i<count;++i){
            auto& hit=hits[i];
            draw({hit.left,hit.top,hit.width,hit.height},(hit.bidiLevel&1)!=0,ink.portion(offset/width,hit.width/width));
            offset+=hit.width;
        }
    }
}
void Canvas::sungText(View str,Rect r,float size,int weight,Color base,Color sung,Karaoke timing,bool wrap,Align align,int face){
    if(str.empty()||r.w<=0||r.h<=0)return;
    text(str,r,size,base,weight,align,face,wrap);
    if(!timing.tokens.empty())paintKaraoke(dc.Get(),typeset(str,r.w,r.h,size,weight,align,face,wrap),r,itemColor(sung,true),timing);
}
size_t Canvas::hitText(View str,Rect r,float x,float offset){
    if(str.empty())return 0;
    auto p=typeset(str,90000,r.h,15,500,Left);
    DWRITE_HIT_TEST_METRICS hit{};BOOL trailing{},inside{};
    p->HitTestPoint(x-r.x+offset,r.h*.5f,&trailing,&inside,&hit);
    return std::min(str.size(),size_t(hit.textPosition+(trailing?hit.length:0)));
}
float Canvas::edit(View str,Rect r,Color ink,Color selection,Color accent,size_t lo,size_t hi,size_t caret,bool composition,bool blink,float& offset){
    auto p=typeset(str.empty()?L" ":str,90000,r.h,15,500,Left);
    float cx=0,cy=0;DWRITE_HIT_TEST_METRICS h{};
    p->HitTestTextPosition(UINT32(std::min(caret,str.size())),FALSE,&cx,&cy,&h);
    DWRITE_TEXT_METRICS dm{};p->GetMetrics(&dm);
    offset=std::clamp(offset,0.f,std::max(0.f,dm.widthIncludingTrailingWhitespace-r.w+6));
    if(cx-offset>r.w-5)offset=std::max(0.f,cx-r.w+5);
    if(cx-offset<1)offset=std::max(0.f,cx-1);
    clip(r);
    float start=r.x-offset;
    if(hi>lo){
        std::array<DWRITE_HIT_TEST_METRICS,32> places{};UINT32 count=0;
        p->HitTestTextRange(UINT32(lo),UINT32(hi-lo),start,r.y,places.data(),UINT32(places.size()),&count);
        for(UINT32 i=0;i<std::min<UINT32>(count,UINT32(places.size()));i++){
            auto& q=places[i];box({q.left,q.top,q.width,q.height},2,selection);
        }
    }
    if(framebuffer()){if(!str.empty())dib->glyphs(p,start,r.y,ink);}
    else if(!str.empty())dc->DrawTextLayout({start,r.y},p,pen(ink,true),D2D1_DRAW_TEXT_OPTIONS_NO_SNAP|D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
    if(composition)box({std::max(r.x,start+cx-std::max(6.f,h.width)),r.cy()+10,std::max(6.f,h.width),1.6f},.8f,accent);
    if(blink&&lo==hi)box({start+cx,r.cy()-10.5f,1.65f,21},.85f,accent);
    unclip();return cx-offset;
}
// Material Symbols masters from tools/material_symbols.py. The resource is
// memory-mapped. Only paths actually seen in this window enter the D2D cache.
bool Canvas::materialIcon(wchar_t code,Rect r,float size,Color c,float progress,float fill,float angle){
    if(bigSur||code<0xe000)return false;
    // Transport has dedicated reversible play/pause and skip timelines.
    if(code==ic::play_arrow||code==ic::pause||code==ic::skip_previous||code==ic::skip_next||
       code==ic::repeat||code==ic::shuffle)return false;
    static const auto words=[]()->std::span<const uint16_t>{
        auto res=FindResourceW(nullptr,MAKEINTRESOURCEW(710),RT_RCDATA);
        if(!res)return {};
        auto p=static_cast<const uint16_t*>(LockResource(LoadResource(nullptr,res)));
        return p?std::span<const uint16_t>(p,SizeofResource(nullptr,res)/2):std::span<const uint16_t>{};
    }();
    if(words.size()<16384)return false;
    const size_t offset=2*(code-0xe000);
    size_t pos=words[offset]|(uint32_t(words[offset+1])<<16);
    if(pos<16384||pos+2>words.size())return false;
    if(size<=0||c.a<=0)return true;
    const auto count=words[pos++];
    const unsigned weight=words[pos++]?unsigned(std::clamp(fill,0.f,1.f)*96+.5f):0;
    const symbols::Pose pose(code,progress);
    const auto key=keyOf({0x4d335359,size_t(code),weight,pose.frame});
    auto geometry=paths.find(key);
    if(!geometry){
        ComPtr<ID2D1PathGeometry> g;check(d2->CreatePathGeometry(&g));
        ComPtr<ID2D1GeometrySink> sink;check(g->Open(&sink));
        sink->SetFillMode(D2D1_FILL_MODE_WINDING);
        symbols::Part part(code,0,0);
        const float blend=weight/96.f;
        auto point=[&]{
            float x=std::lerp(float(int16_t(words[pos])),float(int16_t(words[pos+2])),blend)*.5f;
            float y=std::lerp(float(int16_t(words[pos+1])),float(int16_t(words[pos+3])),blend)*.5f;
            pos+=4;
            return Point2F(part.cs*x-part.sn*y+part.x,part.sn*x+part.cs*y*part.sy+part.y);
        };
        unsigned contour=0;
        bool active=false;
        for(unsigned i=0;i<count;i++){
            if(pos>=words.size())return false;
            auto op=words[pos++];
            if(op==1&&!active&&pos+4<=words.size()){
                part=symbols::Part(code,pose.frame,contour++);
                sink->BeginFigure(point(),D2D1_FIGURE_BEGIN_FILLED);
                active=true;
            }else if(op==2&&active&&pos+4<=words.size())sink->AddLine(point());
            else if(op==3&&active&&pos+8<=words.size()){
                const D2D1_QUADRATIC_BEZIER_SEGMENT curve{point(),point()};
                sink->AddQuadraticBezier(curve);
            }else if(op==4&&active){
                sink->EndFigure(D2D1_FIGURE_END_CLOSED);active=false;
            }else return false;
        }
        if(active)return false;
        check(sink->Close());
        geometry=std::addressof(paths.add(key,g));
    }
    const float em=size/960.f,k=em*pose.scale;
    auto map=Matrix3x2F::Scale(k,k)*Matrix3x2F::Rotation(angle+pose.turn)*
        Matrix3x2F::Translation(r.cx()+pose.dx*em,r.cy()+pose.dy*em);
    if(framebuffer())dib->path(geometry->Get(),map,c,0);
    else{
        D2D1_MATRIX_3X2_F old;dc->GetTransform(&old);
        dc->SetTransform(map*old);
        dc->FillGeometry(geometry->Get(),pen(c));
        dc->SetTransform(old);
    }
    return true;
}
void Canvas::icon(wchar_t code,Rect r,float size,Color c,bool filled){
    if(!bigSur){
        if(materialIcon(code,r,size,c,1,filled))return;
        if(code==ic::play_arrow||code==ic::pause||code==ic::skip_previous||code==ic::skip_next||
           code==ic::repeat||code==ic::shuffle){
            mediaIcon(code==ic::pause?ic::play_arrow:code,r,size,c,code==ic::play_arrow?0.f:1.f);
            return;
        }
    }
    if((bigSur||code==ic::skip_tip_left||code==ic::skip_tip_right)&&size>0&&sur::symbol(code,filled,[&](bool fill,auto paint){
        auto key=keyOf({0x535552,size_t(code),size_t(filled)});
        auto geometry=paths.find(key);
        if(!geometry){
            ComPtr<ID2D1PathGeometry> g;check(d2->CreatePathGeometry(&g));
            ComPtr<ID2D1GeometrySink> sink;check(g->Open(&sink));
            sink->SetFillMode(fill?D2D1_FILL_MODE_ALTERNATE:D2D1_FILL_MODE_WINDING);
            paint(sink.Get());check(sink->Close());
            geometry=std::addressof(paths.add(key,g));
        }
        const float k=size/24.f,weight=filled?2.25f:1.85f;
        auto map=Matrix3x2F::Scale(k,k)*Matrix3x2F::Translation(r.cx()-size*.5f,r.cy()-size*.5f);
        if(framebuffer()){dib->path(geometry->Get(),map,c,fill?0.f:weight);return;}
        D2D1_MATRIX_3X2_F old;dc->GetTransform(&old);
        dc->SetTransform(map*old);
        if(fill)dc->FillGeometry(geometry->Get(),pen(c));
        else dc->DrawGeometry(geometry->Get(),pen(c),weight,round.Get());
        dc->SetTransform(old);
    }))return;
    if(code>=ic::people&&code<=ic::mic_add){
        // Compose at the requested size so the shapes inherit colour, DPI,
        // filled state and the caller's rotation without a second font.
        if(code==ic::people){
            icon(ic::person,r.move(-size*.255f,0),size*.69f,c,filled);
            icon(ic::person,r.move( size*.255f,0),size*.69f,c,filled);
        }else{
            auto mark=code==ic::person_next?ic::arrow_forward:code==ic::person_remove?ic::remove:ic::add;
            icon(code==ic::mic_add?ic::mic:ic::person,r.move(-size*.19f,0),size*.84f,c,filled);
            icon(mark,r.move(size*.285f,-size*.078f),size*.61f,c,true);
        }
        return;
    }
    if(code)text(View(&code,1),r.center(size+8,size+8),size,c,400,Mid,filled?2:1);
}
void Canvas::rotatingIcon(wchar_t code,Rect r,float size,Color c,float angle,bool filled){
    if(!bigSur&&materialIcon(code,r,size,c,1,filled,angle))return;
    if(std::abs(angle)<.01f||(bigSur&&framebuffer())){icon(code,r,size,c,filled);return;}
    if(framebuffer()){
        auto b=r.center(size+8,size+8);
        return dib->glyphs(typeset(View(&code,1),b.w,b.h,size,400,Mid,filled?2:1),b.x,b.y,c,angle);
    }
    D2D1_MATRIX_3X2_F old;dc->GetTransform(&old);
    dc->SetTransform(Matrix3x2F::Rotation(angle,{r.cx(),r.cy()})*old);
    icon(code,r,size,c,filled);dc->SetTransform(old);
}
ID2D1Geometry* Canvas::outline(shape::Form form,float amount,shape::Start origin){
    const size_t step=size_t(std::round(std::clamp(amount,0.f,1.f)*96));
    auto key=keyOf({8,size_t(form),step,size_t(origin)});
    if(auto p=paths.find(key))return p->Get();
    shape::Path curves;
    const auto& morph=origin==shape::Start::Circle?shape::fromCircle(form):shape::fromPill(form);
    morph.sample(step/96.f,curves);
    return path(key,curves);
}
static auto formTransform(Rect r,float angle){
    return Matrix3x2F::Scale(r.w,r.h)*Matrix3x2F::Translation(r.x,r.y)*
        Matrix3x2F::Rotation(angle,{r.cx(),r.cy()});
}
void Canvas::sceneTiles(std::span<const SceneTile> tiles,const Theme& theme){
    if(!scene||recording||tiles.empty())return;
    // One bitmap brush for the whole frame, with no per-tile texture copies
    // or intermediate opacity layers. Both rectangles are in logical DIPs.
    ComPtr<ID2D1BitmapBrush> texture;
    check(dc->CreateBitmapBrush(scene.Get(),nullptr,nullptr,texture.GetAddressOf()));
    auto hex=outline(shape::Form::Hexagon,1,shape::Start::Pill);
    D2D1_MATRIX_3X2_F old;dc->GetTransform(&old);
    for(auto& [source,face,angle,opacity,elevation]:tiles){
        const float light=std::min(1.f,elevation*4);
        if(light>0){
            const float cast=face.h*elevation;
            const auto shade=Color::rgb(0).alpha(light*opacity);
            for(float spread:{.095f,.05f,.015f}){
                auto shadow=face.move(.035f*cast,.115f*cast).inset(-spread*cast);
                dc->SetTransform(formTransform(shadow,angle)*old);
                dc->FillGeometry(hex,pen(shade.alpha(.085f)));
            }
            dc->SetTransform(formTransform(face.move(0,.055f*cast),angle)*old);
            dc->FillGeometry(hex,pen(mix(theme.bg,theme.accent,.36f).alpha(opacity*light)));
        }
        dc->SetTransform(formTransform(face,angle)*old);
        texture->SetTransform(Matrix3x2F::Translation(-source.x,-source.y)*
            Matrix3x2F::Scale(1/source.w,1/source.h));
        texture->SetOpacity(opacity);
        dc->FillGeometry(hex,texture.Get());
        if(light>0){
            dc->FillGeometry(hex,pen(theme.accent.alpha(.09f*elevation*opacity)));
            dc->DrawGeometry(hex,pen(theme.accent.alpha(.36f*light*opacity)),.008f);
        }
    }
    dc->SetTransform(old);
}
void Canvas::form(Rect r,Color c,shape::Form form,float amount,float angle,shape::Start origin){
    if(c.a<=0||r.w<=0||r.h<=0)return;
    if(bigSur)return box(r,std::min(9.f,.19f*std::min(r.w,r.h)),c);
    auto geometry=outline(form,amount,origin);
    if(framebuffer())return dib->path(geometry,formTransform(r,angle),c);
    D2D1_MATRIX_3X2_F old;dc->GetTransform(&old);
    dc->SetTransform(formTransform(r,angle)*old);
    dc->FillGeometry(geometry,pen(c));dc->SetTransform(old);
}
void Canvas::maskForm(Rect r,shape::Form form,float amount,float angle,shape::Start origin){
    if(bigSur)return mask(r,std::min(9.f,.19f*std::min(r.w,r.h)));
    if(framebuffer())return dib->push(outline(form,amount,origin),formTransform(r,angle));
    dc->PushLayer(LayerParameters1(InfiniteRect(),outline(form,amount,origin),
        D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,formTransform(r,angle)),nullptr);
}
static ComPtr<ID2D1PathGeometry> buildBlob(ID2D1Factory1* factory,Rect r,std::span<const float> radii){
    const size_t n=radii.size();
    if(n<3||r.w<=0||r.h<=0)return {};
    const float cx=r.cx(),cy=r.cy(),base=std::min(r.w,r.h)*.5f;
    constexpr float pi=std::numbers::pi_v<float>;
    auto pt=[&](size_t idx)->D2D1_POINT_2F{
        idx%=n;
        float ang=-pi*.5f+2.f*pi*float(idx)/float(n);
        float rad=base*std::max(.05f,radii[idx]);
        return {cx+rad*std::cos(ang),cy+rad*std::sin(ang)};
    };
    ComPtr<ID2D1PathGeometry> g;check(factory->CreatePathGeometry(&g));
    ComPtr<ID2D1GeometrySink> s;check(g->Open(&s));
    s->BeginFigure(pt(0),D2D1_FIGURE_BEGIN_FILLED);
    for(size_t i=0;i<n;++i){
        auto p0=pt(i+n-1),p1=pt(i),p2=pt(i+1),p3=pt(i+2);
        D2D1_POINT_2F c1{p1.x+(p2.x-p0.x)/6.f,p1.y+(p2.y-p0.y)/6.f};
        D2D1_POINT_2F c2{p2.x-(p3.x-p1.x)/6.f,p2.y-(p3.y-p1.y)/6.f};
        s->AddBezier({c1,c2,p2});
    }
    s->EndFigure(D2D1_FIGURE_END_CLOSED);
    check(s->Close());
    return g;
}
void Canvas::blob(Rect r,std::span<const float> radii,Color fill,Color stroke,float strokeWidth){
    if((fill.a<=0&&stroke.a<=0)||r.w<=0||r.h<=0)return;
    auto g=buildBlob(d2.Get(),r,radii);
    if(!g)return;
    if(framebuffer()){
        if(fill.a>0)dib->path(g.Get(),Matrix3x2F::Identity(),fill);
        if(strokeWidth>0)dib->path(g.Get(),Matrix3x2F::Identity(),stroke,strokeWidth);
        return;
    }
    if(fill.a>0)dc->FillGeometry(g.Get(),pen(fill));
    if(strokeWidth>0&&stroke.a>0)dc->DrawGeometry(g.Get(),pen(stroke),strokeWidth,round.Get());
}
void Canvas::maskBlob(Rect r,std::span<const float> radii){
    auto g=buildBlob(d2.Get(),r,radii);
    if(framebuffer())return dib->push(g.Get(),Matrix3x2F::Identity());
    if(g)dc->PushLayer(LayerParameters1(InfiniteRect(),g.Get(),D2D1_ANTIALIAS_MODE_PER_PRIMITIVE),nullptr);
    else dc->PushLayer(LayerParameters1(r.raw()),nullptr);
}
void Canvas::maskEdge(Rect r,bool bottom){
    // Two tangent quarters at each end turn the outside edge into a
    // straight wall. Clip the complete control against this one silhouette.
    static const shape::Path curves={
        {{1,0},{1,.047f},{.776f,.085f},{.5f,.085f}},
        {{.5f,.085f},{.224f,.085f},{0,.123f},{0,.17f}},
        {{0,.17f},{0,.39f},{0,.61f},{0,.83f}},
        {{0,.83f},{0,.877f},{.224f,.915f},{.5f,.915f}},
        {{.5f,.915f},{.776f,.915f},{1,.953f},{1,1}}
    };
    auto geometry=path(keyOf({15,1}),curves);
    auto m=bottom?Matrix3x2F(0,r.h,r.w,0,r.x,r.y):Matrix3x2F(r.w,0,0,r.h,r.x,r.y);
    if(framebuffer())return dib->push(geometry,m);
    dc->PushLayer(LayerParameters1(InfiniteRect(),geometry,D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,m),nullptr);
}
void Canvas::arc(float cx,float cy,float radius,float start,float sweep,float stroke,Color ink,float wave,float phase){
    if(radius<=0||std::abs(sweep)<.001f||stroke<=0||ink.a<=0)return;
    if(wave==0&&std::abs(std::abs(sweep)-2*std::numbers::pi_v<float>)<.00001f){
        if(framebuffer())return box({cx-radius,cy-radius,2*radius,2*radius},radius,ink,stroke);
        dc->DrawEllipse(Ellipse({cx,cy},radius,radius),pen(ink),stroke);
        return;
    }
    // Radians, clockwise. Taper the wave at either end so the thumb always
    // lands on the control's real value, including at minimum and maximum.
    auto point=[&](float t){
        float a=start+sweep*t;
        float amp=wave*std::min({t*12,(1-t)*12,1.f});
        float r=radius+amp*std::sin((a-start)*10+phase);
        return Point2F(cx+r*std::cos(a),cy+r*std::sin(a));
    };
    ComPtr<ID2D1PathGeometry> g;check(d2->CreatePathGeometry(&g));
    ComPtr<ID2D1GeometrySink> s;check(g->Open(&s));
    s->BeginFigure(point(0),D2D1_FIGURE_BEGIN_HOLLOW);
    int steps=std::max(2,int(std::ceil(std::abs(sweep)*(wave?32:12))));
    for(int i=1;i<=steps;++i)s->AddLine(point(float(i)/steps));
    s->EndFigure(D2D1_FIGURE_END_OPEN);check(s->Close());
    if(framebuffer())return dib->path(g.Get(),Matrix3x2F::Identity(),ink,stroke);
    dc->DrawGeometry(g.Get(),pen(ink),stroke,round.Get());
}
void Canvas::quadratic(shape::P from,shape::P control,shape::P to,float stroke,Color ink){
    if(stroke<=0||ink.a<=0)return;
    // One path per visible slider, shared by every stroke and frame.
    size_t key=keyOf({16,quant(from.x),quant(from.y),quant(control.x),quant(control.y),quant(to.x),quant(to.y)});
    auto path=paths.find(key);
    if(!path){
        ComPtr<ID2D1PathGeometry> g;check(d2->CreatePathGeometry(&g));
        ComPtr<ID2D1GeometrySink> s;check(g->Open(&s));
        s->BeginFigure({from.x,from.y},D2D1_FIGURE_BEGIN_HOLLOW);
        s->AddQuadraticBezier({{control.x,control.y},{to.x,to.y}});
        s->EndFigure(D2D1_FIGURE_END_OPEN);check(s->Close());
        path=std::addressof(paths.add(key,g));
    }
    if(framebuffer())return dib->path(path->Get(),Matrix3x2F::Identity(),ink,stroke);
    dc->DrawGeometry(path->Get(),pen(ink),stroke,round.Get());
}
void Canvas::curve(std::span<const shape::P> points,float stroke,Color ink){
    if(points.size()<2||ink.a<=0)return;
    ComPtr<ID2D1PathGeometry> g;check(d2->CreatePathGeometry(&g));
    ComPtr<ID2D1GeometrySink> s;check(g->Open(&s));
    s->BeginFigure({points[0].x,points[0].y},D2D1_FIGURE_BEGIN_HOLLOW);
    for(size_t i=1;i<points.size();++i){
        auto a=points[i-1],b=points[i];float x=(a.x+b.x)*.5f;
        s->AddBezier({{x,a.y},{x,b.y},{b.x,b.y}});
    }
    s->EndFigure(D2D1_FIGURE_END_OPEN);check(s->Close());
    if(framebuffer())return dib->path(g.Get(),Matrix3x2F::Identity(),ink,stroke);
    dc->DrawGeometry(g.Get(),pen(ink),stroke,round.Get());
}
ID2D1Geometry* Canvas::path(size_t key,const shape::Path& path,const shape::Path* extra){
    if(auto p=paths.find(key))return p->Get();
    ComPtr<ID2D1PathGeometry> g;check(d2->CreatePathGeometry(&g));ComPtr<ID2D1GeometrySink> s;
    check(g->Open(&s));s->SetFillMode(D2D1_FILL_MODE_WINDING);
    auto draw=[&](const shape::Path& curves){
        auto start=curves.front().p;s->BeginFigure({start.x,start.y},D2D1_FIGURE_BEGIN_FILLED);
        for(auto& v:curves)s->AddBezier({{v.a.x,v.a.y},{v.b.x,v.b.y},{v.q.x,v.q.y}});
        s->EndFigure(D2D1_FIGURE_END_CLOSED);
    };
    draw(path);if(extra)draw(*extra);
    check(s->Close());return paths.add(key,g).Get();
}
// Cache the projected outline in unit coordinates for both solid and
// translucent pockets. The lower corners always stay on the hinge.
void Canvas::maskFolder(Rect r,float taper){
    auto step=size_t(std::round(std::clamp(taper,0.f,.12f)*1024));
    auto id=keyOf({0x666f6c64,step});
    auto p=paths.find(id);
    if(!p){
        float inset=step/1024.f;
        shape::Vertex outline[]={
            {{0,0},.058f},{{.365f,0},.062f},{{.547f,.166f},.064f},
            {{1-.166f*inset,.166f},.058f},{{1-inset,1},.058f},{{inset,1},.058f}};
        path(id,shape::polygon(outline));
        p=paths.find(id);
    }
    auto transform=Matrix3x2F::Scale(r.w,r.h)*Matrix3x2F::Translation(r.x,r.y);
    if(framebuffer())return dib->push(p->Get(),transform,1);
    dc->PushLayer(LayerParameters1(InfiniteRect(),p->Get(),D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,transform),nullptr);
}
void Canvas::mediaIcon(wchar_t code,Rect r,float size,Color c,float progress){
    namespace m=mediaMotion;
    if(size<=0||c.a<=0)return;
    const bool back=code==ic::skip_previous;
    const auto& clipData=m::clip(code);
    const float u=std::clamp(progress,0.f,1.f);
    // Compress the bar-only interval between the two masked skip layers.
    // Keep the authored acceleration and endpoints of each stroke.
    const bool skip=back||code==ic::skip_next;
    const float time=skip?(u<.38f?u*.25f/.38f:u<.56f?std::lerp(.25f,2.f/3,(u-.38f)/.18f):
                          std::lerp(2.f/3,1.f,(u-.56f)/.44f)):u;
    const float frame=(code==ic::play_arrow?1-u:time)*clipData.frames;
    auto k=size/24.f;
    auto base=Matrix3x2F::Scale(back?-k:k,k)*Matrix3x2F::Translation(r.cx(),r.cy());
    for(size_t i=clipData.layers.size();i-->0;){
        const auto& part=clipData.layers[i];
        auto pose=part.at(frame);
        if(pose.opacity<=0||pose.scale<.001f)continue;
        // Only one contour actually deforms. All other layers reuse a single
        // geometry across progress, colours, DPI, and mirrored previous/next.
        size_t step=code==ic::play_arrow&&i==0?size_t(std::round((1-u)*64)):0;
        auto key=keyOf({0x75616e69,size_t(back?ic::skip_next:code),i,step});
        auto geometry=paths.find(key);
        if(!geometry){
            ComPtr<ID2D1PathGeometry> g;check(d2->CreatePathGeometry(&g));
            ComPtr<ID2D1GeometrySink> sink;check(g->Open(&sink));
            part.outline(sink.Get(),float(step)/64);
            check(sink->Close());
            geometry=std::addressof(paths.add(key,g));
        }
        const bool masked=pose.left>-32;
        if(masked){
            auto x=back?-pose.right:pose.left;
            clip({r.cx()+x*k,r.cy()-size*.5f,(pose.right-pose.left)*k,size});
        }
        // Repeat rotates about the layer anchor, not the source origin.
        auto map=Matrix3x2F::Scale(pose.scale,pose.scale)*Matrix3x2F::Translation(pose.x,pose.y)*
                 Matrix3x2F::Rotation(pose.angle)*base;
        auto ink=c.alpha(pose.opacity);
        // Preserve a filled transport silhouette at small sizes. The outline
        // supplies round joins and caps, including the moving skip bar.
        bool fill=part.mode!=m::Stroke&&part.vertices.back().end==2;
        bool stroke=part.mode!=m::Fill;
        if(framebuffer()){
            if(fill)dib->path(geometry->Get(),map,ink);
            if(stroke)dib->path(geometry->Get(),map,ink,2.f);
        }else{
            D2D1_MATRIX_3X2_F old;dc->GetTransform(&old);
            auto pigment=pen(ink);
            dc->SetTransform(map*old);
            if(fill)dc->FillGeometry(geometry->Get(),pigment);
            if(stroke)dc->DrawGeometry(geometry->Get(),pigment,2.f,round.Get());
            dc->SetTransform(old);
        }
        if(masked)unclip();
    }
}
void Canvas::play(Rect r,float t,Color c){
    mediaIcon(ic::play_arrow,r,std::min(r.w,r.h)*(bigSur?.82f:.90f),c,t);
}
void Canvas::organic(Rect r,Color c,float t,float angle){
    static const shape::Morph cookie(shape::star(9,.8f,.5f),shape::star(8,.8f,.15f));
    size_t i=size_t(std::round(std::clamp(t,0.f,1.f)*64)),id=keyOf({3,i});
    auto p=paths.find(id);
    if(!p){
        shape::Path a;cookie.sample(i/64.f,a);path(id,a);p=paths.find(id);
    }
    if(framebuffer())return dib->path(p->Get(),formTransform(r,angle),c);
    D2D1_MATRIX_3X2_F old;dc->GetTransform(&old);
    dc->SetTransform(Matrix3x2F::Scale(r.w,r.h)*Matrix3x2F::Translation(r.x,r.y)*Matrix3x2F::Rotation(angle,{r.cx(),r.cy()})*old);
    dc->FillGeometry(p->Get(),pen(c));dc->SetTransform(old);
}
void Canvas::wave(Rect r,float f,float amp,float phase,Color c,Color rest){
    if(r.w<20)return;
    auto x=std::lerp(r.x+4,r.r()-4,std::clamp(f,0.f,1.f)),y=r.cy();
    if(bigSur){
        box(r.center(r.w-8,4),2,rest);
        box({r.x+4,y-2,x-r.x-4,4},2,c);
        circle(x,y,5,c);
        return;
    }
    if(x+10<r.r()-3)line(x+10,y,r.r()-3,y,5,rest);
    circle(r.r()-3,y,2,c);
    if(x>r.x+12){
        if(amp<.05f||framebuffer())line(r.x+2,y,x-9,y,4,c);
        else{
            // One reusable strip of cubic sine approximations, translated under a clip.
            size_t id=keyOf({4,size_t(std::ceil(r.w/256))});
            auto p=paths.find(id);
            if(!p){
                ComPtr<ID2D1PathGeometry> g;check(d2->CreatePathGeometry(&g));
                ComPtr<ID2D1GeometrySink> s;check(g->Open(&s));s->BeginFigure({0,0},D2D1_FIGURE_BEGIN_HOLLOW);
                for(float u=0;u<r.w+256+32;u+=32){
                    s->AddBezier({{u+5.333f,1.333f},{u+10.667f,1.333f},{u+16,0}});
                    s->AddBezier({{u+21.333f,-1.333f},{u+26.667f,-1.333f},{u+32,0}});
                }
                s->EndFigure(D2D1_FIGURE_END_OPEN);check(s->Close());p=std::addressof(paths.add(id,g));
            }
            if(!fixed)check(d2->CreateStrokeStyle(StrokeStyleProperties1(D2D1_CAP_STYLE_ROUND,D2D1_CAP_STYLE_ROUND,D2D1_CAP_STYLE_ROUND,
                D2D1_LINE_JOIN_ROUND,10,D2D1_DASH_STYLE_SOLID,0,D2D1_STROKE_TRANSFORM_TYPE_FIXED),nullptr,0,&fixed));
            clip({r.x,r.y,x-r.x-8,r.h});
            D2D1_MATRIX_3X2_F old;dc->GetTransform(&old);
            dc->SetTransform(Matrix3x2F::Scale(1,amp)*Matrix3x2F::Translation(r.x-std::fmod(phase,32.f),y)*old);
            dc->DrawGeometry(p->Get(),pen(c),4,fixed.Get());dc->SetTransform(old);unclip();
        }
    }
    const float handle=std::min(24.f,r.h*.85f);
    box({x-2.5f,y-handle*.5f,5,handle},3,c);
}
void Canvas::uploadPixels(size_t key,const Pixels& img,int requested,Pixels* owned){
    if(!img.width||!img.height||img.data.size()!=size_t(img.width)*img.height)return;
    const auto bytes=img.data.size()*sizeof(uint32_t);
    auto save=[&]{
        // Move only the backing vector. Theme and crop metadata are still
        // read by the completion after upload.
        if(owned)transfer.push_back({key,{img.width,img.height,std::move(owned->data),img.seed,img.subjectY},requested});
        else transfer.push_back({key,img,requested});
    };
    if(framebuffer()){
        std::erase_if(transfer,[key](const Upload& item){return item.key==key;});
        if(transfer.size()==8)transfer.erase(transfer.begin());
        size_t total=bytes;
        for(auto& row:transfer)total+=row.pixels.data.size()*sizeof(uint32_t);
        while(total>residency::handoff&&!transfer.empty()){
            total-=transfer.front().pixels.data.size()*sizeof(uint32_t);transfer.erase(transfer.begin());
        }
        if(bytes<=residency::handoff)save();
        return;
    }
    // A failed upgrade can fall back to a thumbnail smaller than the one
    // already visible. Keep the sharper bitmap and remember the attempt.
    if(auto cached=images.find(key);cached&&requested>0){
        auto size=cached->bitmap->GetPixelSize();
        if(requested<cached->requested||std::min(size.width,size.height)>std::min(img.width,img.height)){
            cached->requested=std::max(requested,cached->requested);
            if(temporary)for(auto& item:transfer)if(item.key==key)item.requested=cached->requested;
            return;
        }
    }
    auto prop=BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED));
    ComPtr<ID2D1Bitmap1> b;
    check(dc->CreateBitmap({img.width,img.height},img.data.data(),img.width*4,&prop,&b));
    if(temporary){
        // Reuse the latest decoded thumbnails when the window changes device.
        // Keep at most 4 MiB for the handoff, even during a long gesture.
        std::erase_if(transfer,[key](const Upload& item){return item.key==key;});
        constexpr size_t limit=residency::handoff/sizeof(uint32_t);
        if(img.data.size()<=limit){
            size_t used=img.data.size(),keep=0;
            for(auto it=transfer.rbegin();it!=transfer.rend()&&keep<31;++it){
                used+=it->pixels.data.size();
                if(used>limit)break;
                ++keep;
            }
            transfer.erase(transfer.begin(),transfer.end()-keep);
            save();
        }
    }
    images.add(key,{std::move(b),requested,img.subjectY,imageFrame},bytes);
    // Reserve recent player artwork for transitions, back skips and
    // the second deck. A long queue must not displace the library's
    // small thumbnails with every cover played so far.
    auto player=[](size_t id){return (id>>63)!=0;};
    if(player(key))images.keepRecent(4,player);
}
// The two interlocking strokes share the 1254-unit view box of the icon.
// Cache both the paths and the brushes. Only the glint moves with the pointer.
void Canvas::logo(Rect r,float phase){
    if(r.w<=0||r.h<=0)return;
    using shape::Path;
    static const Path arm{
        {{102,278},{2,146},{202,7},{325,76}},
        {{325,76},{435,115},{519,283},{670,409}},
        {{670,409},{670,409},{741,532},{741,532}},
        {{741,532},{741,532},{501,743},{501,743}},
        {{501,743},{496,590},{242,461},{102,278}}};
    static const Path note{
        {{424,566},{553,624},{670,396},{876,148}},
        {{876,148},{1059,-67},{1271,153},{1150,275}},
        {{1150,275},{1150,275},{815,628},{815,628}},
        {{815,628},{772,670},{768,693},{753,789}},
        {{753,789},{753,789},{719,1000},{719,1000}},
        {{719,1000},{699,1181},{495,1252},{313,1203}},
        {{313,1203},{25,1124},{98,832},{489,841}},
        {{489,841},{489,841},{501,702},{501,702}},
        {{501,702},{503,640},{477,612},{424,566}}};
    static const Path crest{
        {{92,194},{106,26},{322,25},{398,142}},
        {{398,142},{254,51},{149,153},{122,233}}};
    static const Path lowerEdge{
        {{113,256},{204,169},{397,544},{566,555}},
        {{566,555},{467,661},{193,344},{113,256}}};
    static const Path ribbon{
        {{428,570},{573,635},{706,318},{902,133}},
        {{902,133},{1002,10},{1162,89},{1167,191}},
        {{1167,191},{1008,137},{900,389},{603,501}},
        {{603,501},{530,563},{472,586},{428,570}}};
    static const Path fold{
        {{455,580},{630,560},{882,340},{1158,254}},
        {{1158,254},{1158,254},{828,606},{828,606}},
        {{828,606},{719,722},{765,903},{660,1039}},
        {{660,1039},{678,716},{610,563},{455,580}}};
    static const Path gloss{
        {{147,1017},{180,935},{297,852},{493,859}},
        {{493,859},{545,823},{565,757},{554,662}},
        {{554,662},{577,824},{544,906},{456,909}},
        {{456,909},{328,920},{274,987},{147,1017}}};
    if(framebuffer()){
        auto m=Matrix3x2F::Scale(r.w/1254,r.h/1254)*Matrix3x2F::Translation(r.x,r.y);
        D2D1_GRADIENT_STOP a[]={{0,ColorF(0xffbc0c)},{.28f,ColorF(0xff8122)},{.73f,ColorF(0xff3b34)},{1,ColorF(0xb8005e)}};
        D2D1_GRADIENT_STOP b[]={{0,ColorF(0x9421f5)},{.23f,ColorF(0x6806cf)},{.53f,ColorF(0x9c07c5)},
                              {.82f,ColorF(0xf00995)},{1,ColorF(0xb209c3)}};
        dib->gradient(path(keyOf({17,0}),arm),m,{70,90},{600,645},a);
        return dib->gradient(path(keyOf({17,1}),note),m,{218,1130},{1097,116},b);
    }
    auto pigment=[&](size_t id,D2D1_POINT_2F a,D2D1_POINT_2F b,std::initializer_list<D2D1_GRADIENT_STOP> stops){
        auto key=keyOf({0x59616461,id});
        auto cached=gradients.find(key);
        if(!cached){
            ComPtr<ID2D1GradientStopCollection> colors;
            check(dc->CreateGradientStopCollection(stops.begin(),UINT(stops.size()),&colors));
            ComPtr<ID2D1LinearGradientBrush> gradientBrush;
            check(dc->CreateLinearGradientBrush(LinearGradientBrushProperties(a,b),colors.Get(),&gradientBrush));
            cached=std::addressof(gradients.add(key,std::move(gradientBrush)));
        }
        (*cached)->SetStartPoint(a);(*cached)->SetEndPoint(b);
        return cached->Get();
    };
    D2D1_MATRIX_3X2_F old;dc->GetTransform(&old);
    dc->SetTransform(Matrix3x2F::Scale(r.w/1254,r.h/1254)*Matrix3x2F::Translation(r.x,r.y)*old);
    auto left=path(keyOf({17,0}),arm);
    auto right=path(keyOf({17,1}),note);
    dc->FillGeometry(left,pigment(0,{70,90},{600,645},{
        {0,ColorF(0xffbc0c)},{.28f,ColorF(0xff8122)},{.73f,ColorF(0xff3b34)},{1,ColorF(0xb8005e)}}));
    dc->FillGeometry(path(keyOf({17,2}),crest),pigment(1,{98,92},{370,190},{
        {0,ColorF(0xfff8ab)},{1,ColorF(0xffffff,.03f)}}));
    dc->FillGeometry(path(keyOf({17,3}),lowerEdge),pen(Color::rgb(0xffdc74).alpha(.35f)));
    quadratic({108,173},{185,23},{350,115},16,Color::rgb(0xfff4b9).alpha(.9f));
    dc->FillGeometry(right,pigment(2,{218,1130},{1097,116},{
        {0,ColorF(0x9421f5)},{.23f,ColorF(0x6806cf)},{.53f,ColorF(0x9c07c5)},
        {.82f,ColorF(0xf00995)},{1,ColorF(0xb209c3)}}));
    dc->FillGeometry(path(keyOf({17,4}),ribbon),pigment(3,{544,129},{1083,473},{
        {0,ColorF(0xffd6ff,.83f)},{.64f,ColorF(0xff43f3,.16f)},{1,ColorF(0xb89eff,.55f)}}));
    dc->FillGeometry(path(keyOf({17,5}),fold),pigment(4,{470,260},{1158,683},{
        {0,ColorF(0xff2408,0.f)},{.55f,ColorF(0x710178,.65f)},{1,ColorF(0x9101ff,0.f)}}));
    dc->FillGeometry(path(keyOf({17,6}),gloss),pigment(5,{169,847},{566,988},{
        {0,ColorF(0xffd6ff,.78f)},{1,ColorF(0xf245ff,.06f)}}));
    quadratic({201,961},{283,869},{470,869},18,Color::rgb(0xffeeff).alpha(.86f));
    quadratic({181,1118},{399,1300},{626,1123},13,Color::rgb(0xbd7fff).alpha(.76f));
    if(phase>0&&phase<1){
        float x=std::lerp(-540.f,1794.f,phase);
        auto shine=pigment(6,{x-310,768},{x+310,486},{
            {0,ColorF(0xffb966,0.f)},{.36f,ColorF(0xffdc95,.09f)},{.57f,ColorF(0xfff7ea,.39f)},
            {.68f,ColorF(0xffcef0,.15f)},{1,ColorF(0xdb88ff,0.f)}});
        dc->FillGeometry(left,shine);dc->FillGeometry(right,shine);
    }
    dc->SetTransform(old);
}
// During a grid scroll, sample resident thumbnails through a single brush
// instead of allocating an opacity layer and a cubic resample per cell.
bool Canvas::scrollImage(size_t key,Rect r,float radius,ComPtr<ID2D1BitmapBrush>& tileBrush,float opacity){
    if(framebuffer()||r.w<=0||r.h<=0)return false;
    auto entry=images.find(key);
    if(!entry||!entry->bitmap)return false;
    auto bitmap=entry->bitmap.Get();
    if(tileBrush)tileBrush->SetBitmap(bitmap);
    else if(FAILED(dc->CreateBitmapBrush(bitmap,nullptr,nullptr,tileBrush.GetAddressOf())))return false;
    entry->seen=imageFrame;
    auto size=bitmap->GetSize();
    float fit=std::max(r.w/size.width,r.h/size.height);
    tileBrush->SetOpacity(opacity);
    tileBrush->SetTransform(Matrix3x2F::Scale(fit,fit)*Matrix3x2F::Translation(
        r.cx()-.5f*size.width*fit,r.cy()-.5f*size.height*fit));
    dc->FillRoundedRectangle(RoundedRect(r.raw(),radius,radius),tileBrush.Get());
    return true;
}
void Canvas::uploadSprite(size_t key,Pixels pixels){
    if(!pixels.width||!pixels.height||pixels.data.size()!=size_t(pixels.width)*pixels.height)return;
    const auto bytes=pixels.data.size()*sizeof(uint32_t);
    SpriteSheet sheet;
    if(framebuffer())sheet.pixels=std::move(pixels);
    else{
        auto prop=BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED));
        check(dc->CreateBitmap({pixels.width,pixels.height},pixels.data.data(),pixels.width*4,&prop,&sheet.bitmap));
    }
    sprites.add(key,std::move(sheet),bytes);
}
bool Canvas::sprite(size_t key,Rect r,int cols,int rows,int index,float opacity){
    if(cols<1||cols>64||rows<1||rows>64||index<0||index>=cols*rows||r.w<=0||r.h<=0)return false;
    auto source=[&](float width,float height){
        float a=width/cols,b=height/rows;
        return Rect{a*(index%cols)+.5f,b*(index/cols)+.5f,a-1,b-1};
    };
    auto p=sprites.find(key);
    if(!p)return false;
    if(framebuffer()){
        auto& px=p->pixels;
        if(px.width<=UINT(cols)||px.height<=UINT(rows))return false;
        dib->image(px,r,source(float(px.width),float(px.height)),opacity);
        return true;
    }
    if(!p->bitmap)return false;
    auto s=p->bitmap->GetSize();
    if(s.width<=cols||s.height<=rows)return false;
    const auto filter=r.w*dpi/96.f>s.width/cols?D2D1_INTERPOLATION_MODE_CUBIC:
        D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC;
    dc->DrawBitmap(p->bitmap.Get(),r.raw(),opacity,filter,source(s.width,s.height).raw());
    return true;
}
bool Canvas::image(size_t key,Rect r,float radius,float alpha,float focusY){
    if(framebuffer()){
        auto entry=std::ranges::find(transfer,key,&Upload::key);
        if(entry==transfer.end()||r.w<=0||r.h<=0)return false;
        auto& pix=entry->pixels;
        float fit=std::min(pix.width/r.w,pix.height/r.h);
        if(radius>0)mask(r,radius);
        dib->image(pix,r,{(pix.width-r.w*fit)*.5f,(pix.height-r.h*fit)*focusY,r.w*fit,r.h*fit},alpha);
        if(radius>0)unmask();
        return true;
    }
    auto p=images.find(key);
    if(!p||!p->bitmap||r.w<=0||r.h<=0)return false;
    p->seen=imageFrame;
    auto s=p->bitmap->GetSize();float scale=std::min(s.width/r.w,s.height/r.h);
    // A wide crop can otherwise push the eyes under an artist caption.
    float top=(s.height-r.h*scale)*focusY;
    auto src=Rect{(s.width-r.w*scale)*.5f,top,r.w*scale,r.h*scale}.raw();
    if(radius>0)mask(r,radius);
    auto filter=scale*96.f/dpi>2.f?D2D1_INTERPOLATION_MODE_MULTI_SAMPLE_LINEAR:
        D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC;
    dc->DrawBitmap(p->bitmap.Get(),r.raw(),alpha,filter,src);
    if(radius>0)unmask();return true;
}
void Canvas::uploadVideo(UINT w,UINT h,const uint8_t* bgra,UINT stride,uint64_t serial){
    if(!dc||!bgra||!w||!h||!stride)return;
    if(!videoSurface.bitmap||videoSurface.width!=w||videoSurface.height!=h){
        auto prop=BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
            PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_IGNORE));
        ComPtr<ID2D1Bitmap1> bmp;
        if(FAILED(dc->CreateBitmap({w,h},bgra,stride,&prop,&bmp)))return;
        videoSurface={std::move(bmp),w,h,serial};
        return;
    }
    if(SUCCEEDED(videoSurface.bitmap->CopyFromMemory(nullptr,bgra,stride)))
        videoSurface.serial=serial;
}
bool Canvas::drawVideo(Rect r,float radius,float opacity){
    if(!videoSurface.bitmap||r.w<=0||r.h<=0||opacity<=0)return false;
    auto s=videoSurface.bitmap->GetSize();
    float scale=std::min(s.width/r.w,s.height/r.h);
    auto src=Rect{(s.width-r.w*scale)*.5f,(s.height-r.h*scale)*.5f,r.w*scale,r.h*scale}.raw();
    if(radius>0)mask(r,radius);
    auto filter=scale*96.f/dpi>2.f?D2D1_INTERPOLATION_MODE_MULTI_SAMPLE_LINEAR:
        D2D1_INTERPOLATION_MODE_LINEAR;
    dc->DrawBitmap(videoSurface.bitmap.Get(),r.raw(),opacity,filter,src);
    if(radius>0)unmask();
    return true;
}
}
