// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "canvas.h"

namespace pm {
// DirectWrite lays out the complete line once. Keep its original advances,
// font fallback, offsets and cluster map, moving only the baselines. In
// particular a combining accent and its base share a single animation.
class LetterWave final:public IDWriteTextRenderer {
    ID2D1DeviceContext* dc;
    ID2D1SolidColorBrush* brush;
    UINT length;
    float age,exit,step,span,travel;
    static float smooth(float t){
        t=std::clamp(t,0.f,1.f);
        return t*t*(3-2*t);
    }
public:
    LetterWave(ID2D1DeviceContext* target,ID2D1SolidColorBrush* ink,UINT count,
               float seconds,float leaving,float interval,float duration,float lift):
        dc(target),brush(ink),length(count),age(seconds),exit(leaving),
        step(interval),span(duration),travel(lift){}

    void paint(IDWriteTextLayout* layout,Rect r){
        if(age<=0||exit>=1)return;
        if(exit<=0&&age>=length*step+span){
            dc->DrawTextLayout({r.x,r.y},layout,brush,
                D2D1_DRAW_TEXT_OPTIONS_NO_SNAP|D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
            return;
        }
        auto result=layout->Draw(nullptr,this,r.x,r.y);
        brush->SetOpacity(1);
        check(result);
    }
    STDMETHOD(QueryInterface)(REFIID id,void** object)override{
        if(!object)return E_POINTER;
        *object=nullptr;
        if(id!=__uuidof(IUnknown)&&id!=__uuidof(IDWritePixelSnapping)&&id!=__uuidof(IDWriteTextRenderer))return E_NOINTERFACE;
        *object=static_cast<IDWriteTextRenderer*>(this);
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef()override{return 1;}
    ULONG STDMETHODCALLTYPE Release()override{return 1;}
    STDMETHOD(IsPixelSnappingDisabled)(void*,BOOL* disabled)override{*disabled=TRUE;return S_OK;}
    STDMETHOD(GetCurrentTransform)(void*,DWRITE_MATRIX* matrix)override{*matrix={1,0,0,1,0,0};return S_OK;}
    STDMETHOD(GetPixelsPerDip)(void*,FLOAT* scale)override{
        float y;dc->GetDpi(scale,&y);return S_OK;
    }
    STDMETHOD(DrawUnderline)(void*,FLOAT,FLOAT,const DWRITE_UNDERLINE*,IUnknown*)override{return S_OK;}
    STDMETHOD(DrawStrikethrough)(void*,FLOAT,FLOAT,const DWRITE_STRIKETHROUGH*,IUnknown*)override{return S_OK;}
    STDMETHOD(DrawInlineObject)(void* client,FLOAT x,FLOAT y,IDWriteInlineObject* obj,BOOL sideways,BOOL rtl,IUnknown* fx)override{
        return obj->Draw(client,this,x,y,sideways,rtl,fx);
    }
    STDMETHOD(DrawGlyphRun)(void*,FLOAT x,FLOAT y,DWRITE_MEASURING_MODE mode,const DWRITE_GLYPH_RUN* run,
                            const DWRITE_GLYPH_RUN_DESCRIPTION* desc,IUnknown*)override{
        if(!run||!run->glyphCount)return S_OK;
        auto base=desc?desc->textPosition:0;
        bool mapped=desc&&desc->clusterMap&&desc->stringLength;
        UINT index=0;
        for(UINT first=0;first<run->glyphCount;){
            UINT pos=base+(mapped?index:first);
            UINT next=first+1;
            if(mapped){
                while(index<desc->stringLength&&desc->clusterMap[index]<=first)++index;
                next=index==desc->stringLength?run->glyphCount:std::min(run->glyphCount,UINT(desc->clusterMap[index]));
            }
            float t=std::clamp((age-pos*step)/span,0.f,1.f);
            float end=smooth((exit-.43f*pos/std::max(1u,length-1))/.57f);
            if(t>0&&end<1){
                // A short lift with a subpixel overshoot, then a softer
                // upward departure. No scaling of the font's outlines.
                float dy=travel*((1-t)*(1-t)*(1-1.91f*t)-.64f*end);
                auto segment=*run;
                segment.glyphCount=next-first;
                segment.glyphIndices+=first;
                if(segment.glyphOffsets)segment.glyphOffsets+=first;
                if(segment.glyphAdvances)segment.glyphAdvances+=first;
                brush->SetOpacity(smooth(t*1.18f)*(1-end));
                dc->DrawGlyphRun({x,y+dy},&segment,brush,mode);
            }
            if(run->glyphAdvances){
                float direction=(run->bidiLevel&1)?-1.f:1.f;
                for(UINT i=first;i<next;++i)x+=direction*run->glyphAdvances[i];
            }
            first=next;
        }
        return S_OK;
    }
};
}
