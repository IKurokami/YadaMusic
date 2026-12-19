// SPDX-License-Identifier: GPL-3.0-only
#include "kinetic/draw.h"
namespace pm::kinetic::expr {
namespace {
// DirectWrite does the shaping, including language-specific substitutions.
// Collect the selected cluster *after* shaping the full Japanese word so a
// kanji keeps its contextual pronunciation while the letters move apart.
class Outlines final:public IDWriteTextRenderer {
    ID2D1Factory* factory;
    int offset;
    std::vector<Geometry> parts;
public:
    Outlines(ID2D1Factory* f,int position):factory(f),offset(position){}
    STDMETHOD(QueryInterface)(REFIID id,void** p)override{
        if(!p)return E_POINTER;
        *p=nullptr;
        if(id!=__uuidof(IUnknown)&&id!=__uuidof(IDWritePixelSnapping)&&id!=__uuidof(IDWriteTextRenderer))return E_NOINTERFACE;
        *p=static_cast<IDWriteTextRenderer*>(this);
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef()override{return 1;}
    ULONG STDMETHODCALLTYPE Release()override{return 1;}
    STDMETHOD(IsPixelSnappingDisabled)(void*,BOOL* disabled)override{*disabled=TRUE;return S_OK;}
    STDMETHOD(GetCurrentTransform)(void*,DWRITE_MATRIX* matrix)override{*matrix={1,0,0,1,0,0};return S_OK;}
    STDMETHOD(GetPixelsPerDip)(void*,FLOAT* dpi)override{*dpi=1;return S_OK;}
    STDMETHOD(DrawUnderline)(void*,FLOAT,FLOAT,const DWRITE_UNDERLINE*,IUnknown*)override{return S_OK;}
    STDMETHOD(DrawStrikethrough)(void*,FLOAT,FLOAT,const DWRITE_STRIKETHROUGH*,IUnknown*)override{return S_OK;}
    STDMETHOD(DrawInlineObject)(void*,FLOAT,FLOAT,IDWriteInlineObject*,BOOL,BOOL,IUnknown*)override{return S_OK;}
    STDMETHOD(DrawGlyphRun)(void*,FLOAT x,FLOAT y,DWRITE_MEASURING_MODE,const DWRITE_GLYPH_RUN* run,
        const DWRITE_GLYPH_RUN_DESCRIPTION* desc,IUnknown*)override{
        if(!run||!run->glyphCount)return S_OK;
        UINT32 first=0,last=run->glyphCount;
        if(offset>=0&&desc&&desc->clusterMap){
            if(unsigned(offset)<desc->textPosition||unsigned(offset)>=desc->textPosition+desc->stringLength)return S_OK;
            UINT j=unsigned(offset)-desc->textPosition;
            first=desc->clusterMap[j];
            for(UINT i=0;i<desc->stringLength;++i){
                if(desc->clusterMap[i]>first)last=std::min(last,UINT(desc->clusterMap[i]));
            }
            if(first>=last)return S_OK;
            for(UINT i=0;i<first;++i)x+=(run->bidiLevel&1?-1:1)*run->glyphAdvances[i];
        }
        ComPtr<ID2D1PathGeometry> path;
        ComPtr<ID2D1GeometrySink> sink;
        if(FAILED(factory->CreatePathGeometry(&path))||FAILED(path->Open(&sink)))return E_FAIL;
        auto hr=run->fontFace->GetGlyphRunOutline(run->fontEmSize,run->glyphIndices+first,
            run->glyphAdvances?run->glyphAdvances+first:nullptr,run->glyphOffsets?run->glyphOffsets+first:nullptr,
            last-first,run->isSideways,run->bidiLevel&1,sink.Get());
        if(FAILED(hr)||FAILED(sink->Close()))return E_FAIL;
        ComPtr<ID2D1TransformedGeometry> located;
        hr=factory->CreateTransformedGeometry(path.Get(),Matrix::Translation(x,y),&located);
        if(SUCCEEDED(hr))parts.push_back(std::move(located));
        return hr;
    }
    Geometry geometry(){
        if(parts.empty())return {};
        if(parts.size()==1)return parts.front();
        std::vector<ID2D1Geometry*> raw;
        for(auto& g:parts)raw.push_back(g.Get());
        ComPtr<ID2D1GeometryGroup> result;
        check(factory->CreateGeometryGroup(D2D1_FILL_MODE_WINDING,raw.data(),UINT(raw.size()),&result));
        return result;
    }
};
int fontWeight(View name){
    if(name.contains(L"light")||name.contains(L"thin"))return 360;
    if(name.contains(L"black")||name.contains(L"heavy"))return 870;
    if(name.contains(L"medium")||name.contains(L"regular"))return 550;
    return 725;
}
}
Outline Painter::outline(View s,V font,int pos){
    if(s.empty()||s.size()>512)return {};
    auto name=font.label();
    int weight=fontWeight(name);
    int face=line&&line->japanese?FuriganaFace:name.contains(L"mincho")?SerifFace:
        name.contains(L"mono")?MonoFace:0;
    int requested=line?line->font:0;
    if(requested==1)face=FuriganaFace;
    if(!requested&&face!=FuriganaFace){
        for(int i=0;i<int(std::size(lyricFonts));++i)
            if(name==lyricFonts[i].role)requested=i+2;
    }
    if(requested>=2&&canvas.hasLyricFont(requested)){
        face=FirstLyricFace+requested-2;
        weight=lyricFonts[requested-2].weight;
    }
    auto key=std::hash<View>{}(s);
    key=key*131+face;key=key*131+weight;key=key*821+pos+1;
    if(auto hit=resources.glyphs.find(key))return *hit;
    auto layout=canvas.typeset(s,75000,300,100,weight,Left,face);
    DWRITE_TEXT_METRICS info{};check(layout->GetMetrics(&info));
    float center=info.left+info.widthIncludingTrailingWhitespace*.5f;
    float advanceWidth=info.widthIncludingTrailingWhitespace;
    unsigned first=0,count=1;
    if(pos>=0){
        DWRITE_HIT_TEST_METRICS hit{};float x=0,y=0;
        if(SUCCEEDED(layout->HitTestTextPosition(UINT32(pos),false,&x,&y,&hit))){
            advanceWidth=hit.width;center=hit.left+advanceWidth*.5f;
            if(isReadingFace(face)&&hit.length>1&&hit.width>=150&&
                hit.textPosition<=unsigned(pos)&&hit.textPosition+hit.length<=s.size()){
                first=hit.textPosition;count=hit.length;
            }
        }
    }
    Outlines renderer(resources.factory.Get(),pos);
    check(layout->Draw(nullptr,&renderer,-center,-150));
    Outline out{renderer.geometry(),advanceWidth/100};
    if(count>1&&out.geometry){
        // Jukujikun (e.g. 今日) can be a single contour spanning several
        // characters. Keep the complete outline for consecutive glyphs,
        // plus a non-overlapping cell for layouts scattering single letters.
        out.cluster=out.geometry;out.first=first;out.length=count;
        float step=advanceWidth/count;
        float mid=(unsigned(pos)-first+.5f)*step-advanceWidth*.5f;
        out.advance=step/100;
        ComPtr<ID2D1RectangleGeometry> cell;
        ComPtr<ID2D1PathGeometry> clipped;
        ComPtr<ID2D1GeometrySink> sink;
        auto factory=resources.factory.Get();
        check(factory->CreateRectangleGeometry({mid-step*.5f,-200,mid+step*.5f,200},&cell));
        check(factory->CreatePathGeometry(&clipped));check(clipped->Open(&sink));
        check(out.cluster->CombineWithGeometry(cell.Get(),D2D1_COMBINE_MODE_INTERSECT,nullptr,.05f,sink.Get()));
        check(sink->Close());
        ComPtr<ID2D1TransformedGeometry> located;
        check(factory->CreateTransformedGeometry(clipped.Get(),Matrix::Translation(-mid,0),&located));
        out.geometry=located;
    }
    return resources.glyphs.add(key,out);
}
void Painter::text(Surface& surface,Text op,Arguments a){
    V ctx=surface.ctx,font=ctx[L"font"_k];
    auto text=a[0].text();
    auto s=value(font,L"size"_k,20);
    if(auto label=font.label();!label.empty()){
        auto px=label.find(L"px");
        if(px!=Text::npos){
            auto start=label.rfind(L' ',px);
            s=num(V(label.substr(start==Text::npos?0:start+1,px)),s);
        }
    }
    if(text.empty()||s<=0)return;
    auto shape=outline(text,font[L"face"_k]);
    if(!shape.geometry)return;
    bool stroke=op==L"strokeText";
    auto align=ctx[L"textAlign"_k].label(),baseline=ctx[L"textBaseline"_k].label();
    auto x=num(a[1]),y=num(a[2]);
    float advanceWidth=shape.advance*s;
    if(align!=L"center")x+=advanceWidth*(align==L"right"||align==L"end"?-.5f:.5f);
    if(baseline!=L"middle")y+=s*(baseline==L"top"||baseline==L"hanging"?.51f:-.36f);
    auto m=surface.transform;
    float sx=s;
    if(a[3]&&advanceWidth>num(a[3]))sx*=num(a[3])/std::max(.01f,advanceWidth);
    surface.apply(Matrix::Scale(sx*.01f,s*.01f)*Matrix::Translation(x,y));
    auto lineWidth=ctx[L"lineWidth"_k];
    if(stroke)ctx.at(L"lineWidth"_k)=num(lineWidth,1)*100/s;
    surface.shape(shape.geometry.Get(),stroke);
    if(stroke)ctx.at(L"lineWidth"_k)=lineWidth;
    surface.set(m);
    ++report.glyphs;
}
}
