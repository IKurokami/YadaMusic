// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "canvas.h"
#include "plugins/views.h"

namespace pm::catalog {
enum class Source : unsigned { YouTube=1, Spotify=2, Both=3 };

// Collected during layout, painted after the page and its scrolling transform
// have been composited. All messages are static strings. No row or hit target.
struct Notice {
    Source source=Source::YouTube;
    View label;
    float progress{},alpha=1;
    bool pending=false;

    void wait(Source provider,View message){
        if(pending&&source!=provider){
            provider=Source::Both;
            message=L"Loading YouTube Music & Spotify…";
        }
        *this={provider,message,0,1,true};
    }
    void arrival(Source provider,View message,float fraction,float opacity){
        if(!pending&&opacity>.001f)
            *this={provider,message,std::clamp(fraction,0.f,1.f),std::clamp(opacity,0.f,1.f),false};
    }
    Rect bounds(Rect viewport,bool apple,float textWidth)const{
        // The viewport already excludes the floating player and chrome.
        // Neither a scroll offset nor the cursor used for rows enters here.
        const float height=apple?36.f:40.f;
        if(label.empty()||alpha<=.001f||viewport.w<height+24||viewport.h<height+28)return {};
        const float available=viewport.w-24;
        const float width=available<144?height:std::min(available,std::ceil(textWidth)+62);
        return {std::round(viewport.cx()-width*.5f),std::round(viewport.b()-height-16),width,height};
    }
    bool draw(Canvas& canvas,const Theme& theme,Rect viewport,double time,bool reduced,bool contrast)const{
        if(label.empty()||alpha<=.001f)return false;
        auto box=bounds(viewport,canvas.bigSur,canvas.text(label,{0,0,600,24},13,{},610));
        if(box.w<=0)return false;
        bool compact=box.w==box.h;
        const auto radius=box.h*.5f;
        auto clip=box.inset(-8);
        if(alpha<1)canvas.mask(clip,0,alpha);
        if(!contrast){
            canvas.box(box.inset(-3).move(0,3),radius+3,Color::rgb(0).alpha(.065f));
            canvas.box(box.inset(-1).move(0,2),radius+1,Color::rgb(0).alpha(.12f));
        }
        auto fill=contrast?theme.surface:mix(theme.surface,theme.tint,canvas.bigSur?.18f:.28f);
        fill.a=1;
        canvas.box(box,radius,fill);
        canvas.box(box,radius,theme.ink.alpha(contrast?1.f:.17f),1);
        auto accent=contrast?theme.ink:theme.accent;
        float cx=compact?box.cx():box.x+21,cy=box.cy();
        canvas.circle(cx,cy,11,accent.alpha(.12f));
        if(pending){
            float spin=reduced?-.9f:float(std::fmod(time*4.8,6.283185307));
            canvas.arc(cx,cy,10.5f,spin,3.9f,2.f,accent);
        }
        wchar_t icon=!pending?ic::check:source==Source::Spotify?plugins::views::spotifySymbol:
            source==Source::Both?ic::music_note:ic::play_circle;
        canvas.icon(icon,{cx-10,cy-10,20,20},14.f,accent,true);
        if(!compact){
            canvas.text(label,{box.x+40,box.y,box.w-52,box.h},13,theme.ink,610);
            if(!pending&&progress<1&&!reduced){
                Rect track{box.x+20,box.b()-3,box.w-40,2};
                canvas.box(track,1,accent.alpha(.14f));
                if(track.w*progress>=2)canvas.box({track.x,track.y,track.w*progress,2},1,accent);
            }
        }
        if(alpha<1)canvas.unmask();
        return pending&&!reduced;
    }
};
}
