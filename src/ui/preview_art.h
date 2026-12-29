// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "ui/lift.h"

namespace pm::lift {
// The clear part of the photograph follows the original subject. Let the
// sides dissolve into the live glass before they reach labels and controls.
// Negative across mirrors the fade for rows with trailing artwork.
struct Backdrop {
    Rect bounds;
    float across{},down{};
};
inline Backdrop sideArt(Rect frame,float subjectWidth,bool right=false){
    float w=std::min(frame.w,subjectWidth*1.33f);
    return {{right?frame.r()-w:frame.x,frame.y,w,frame.h},right?-.19f:.19f,.49f};
}
inline Backdrop pageArt(const Sheet& sheet,bool artist){
    auto frame=sheet.frame;
    // artistImage supplies its own vertical opacity mask.
    if(artist)return {sheet.header};
    if(sheet.split)return {{frame.x,frame.y,sheet.rows.x-frame.x+62,sheet.art.b()-frame.y+54},.45f,.51f};
    // A short header uses the entire width. Continue the image under the
    // first rows and fade it out before the command strip.
    return {{frame.x,frame.y,frame.w,std::min(sheet.menu.y-frame.y,frame.w*.52f)},0,.13f};
}

// A light wash of the cached cover pigment continues behind the controls.
// It also keeps lettering on the page below from showing through the pane.
template<class Palette>
void wash(Canvas& canvas,Rect frame,Color surface,const Palette& seeds,Id id,float progress){
    float u=flow::smooth(progress);
    if(u<=0)return;
    auto seed=seeds.find(id);
    auto color=seed!=seeds.end()?Color::rgb(seed->second):surface;
    canvas.gradient(frame,0,mix(surface,color,.22f).alpha(.98f*u),
                    mix(surface,color,.065f).alpha(.985f*u),frame.r(),frame.b());
}

template<class Paint>
void paintBackdrop(Canvas& canvas,const Backdrop& art,Rect crop,float radius,float alpha,
                   float progress,Color surface,Paint paint){
    if(crop.w<=0||crop.h<=0||alpha<=0)return;
    float u=flow::smooth(progress);
    bool sideways=art.across!=0&&u>.001f,vertical=art.down!=0&&u>.001f;
    float w=crop.w*(1-std::abs(art.across))*u,h=crop.h*(1-art.down)*u;
    bool reverse=art.across<0;
    auto x=reverse?crop.x+w:crop.r()-w;
    Rect across{x,crop.y,reverse?-w:w,crop.h},down{crop.x,crop.b()-h,crop.w,h};
    canvas.mask(crop,radius,alpha);
    if(!canvas.framebuffer()){
        if(sideways)canvas.fadeMask(across,true);
        if(vertical)canvas.fadeMask(down);
        paint();
        if(vertical)canvas.unmask();
        if(sideways)canvas.unmask();
    }else{
        // The software backend only supports rectangular clip masks.
        paint();
        auto clear=surface.alpha(0);
        if(sideways)canvas.gradient({reverse?crop.x:x,crop.y,w,crop.h},0,
            reverse?surface:clear,reverse?clear:surface,reverse?x:crop.r(),crop.y);
        if(vertical)canvas.gradient(down,0,clear,surface,true);
    }
    canvas.unmask();
}
}
