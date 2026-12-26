// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "canvas.h"
namespace pm {
// The opening always starts on the live Control Center material. Content
// can fade over it only after the user has pulled past the toolbar.
template<class DrawSleeve>
inline void appleSurface(Canvas& canvas,Rect r,float corner,Color dye,float opacity,
                         float stage,Rect art,DrawSleeve draw,float sleeve=1,float spread=1){
    if(opacity<=0&&sleeve<=0)return;
    auto tone=mix(Color::rgb(0x05091d),dye,.22f);
    auto pool=mix(dye,Color::rgb(0x5eb9e8),.23f);
    canvas.mask(r,corner);
    if(opacity>0){
        // Fade the content group together. The controls become legible
        // when the sleeve arrives while the initial lens stays clear.
        canvas.gradient(r,0,tone.alpha(opacity),mix(tone,dye,.11f).alpha(opacity),true);
        canvas.glow({r.x-r.w*.24f,r.y-r.h*.51f,r.w*.8f,r.h*1.1f},dye.alpha(.12f*stage));
        canvas.glow({r.x+r.w*.12f,r.y+r.h*.43f,r.w*.69f,r.h*.66f},pool.alpha(.27f*stage));
        canvas.glow({r.x+r.w*.56f,r.y+r.h*.51f,r.w*.52f,r.h*.94f},pool.alpha(.23f*stage));
    }
    if(art.w>0&&sleeve>0){
        if(sleeve<1)canvas.mask(r,corner,sleeve);
        bool side=stage>0&&art.r()<r.r()-.5f;
        if(side){
            float length=std::min(art.w*.28f,(r.r()-art.r())*.8f);
            canvas.fadeMask({art.r()-length,art.y,length,art.h},true);
        }
        float from=std::lerp(1.f,std::lerp(.37f,.59f,stage),spread);
        float to=std::lerp(1.07f,std::lerp(.76f,1.f,stage),spread);
        canvas.fadeMask({art.x,art.y+art.h*from,art.w,art.h*(to-from)},false);
        draw();
        canvas.unmask();
        if(side)canvas.unmask();
        if(sleeve<1)canvas.unmask();
    }
    canvas.unmask();
}
// A single destination for the floating player and the full lyric view.
struct AppleFrame {
    bool stacked;
    float span,gap,d,meta,space;
    Rect art,rail;
};
inline AppleFrame appleFrame(float w,float h,float aspect,bool canVideo,bool island=false){
    if(island){
        bool stack=w<h*.83f;
        aspect=std::clamp(aspect,1.f,16.f/9.f);
        float span=w*(stack?1.f:.956f);
        float gap=w*.038f;
        float side=std::min(w*.55f,(h-125-(canVideo?44:0))*aspect);
        float width=stack?w:side;
        float height=std::min(width/aspect,h*(stack?.475f:.84f));
        auto art=Rect{0,0,width,height};
        float railWidth=width*.81f;
        float size=std::clamp(width*.035f,14.f,23.f);
        float railY=height+size*1.8f;
        Rect rail{art.cx()-railWidth*.5f,railY-14,railWidth,28};
        return {stack,span,gap,width,size,0,art,rail};
    }
    bool stacked=w<h*1.07f;
    float panoramic=std::clamp((w/h-1.45f)/.55f,0.f,1.f);
    float span=std::min(w*std::lerp(.89f,.763f,panoramic),h*1.53f);
    float gap=span*std::lerp(.074f,.105f,panoramic);
    aspect=std::clamp(aspect,1.f,16.f/9.f);
    float d=stacked?std::min(w*.51f,h*.29f):std::min(span*.408f,h*.62f);
    float artW=d,artH=d/aspect;
    if(stacked&&aspect>1.01f){
        artW=std::min({w*.68f,d*1.32f,h*.29f*aspect});
        artH=artW/aspect;
    }
    float meta=std::clamp(d*.039f,14.f,25.f);
    float space=std::clamp(d*.094f,16.f,h*.066f);
    float extraVideo=canVideo?42.f:0.f;
    float top=stacked?h*.055f:(h-artH-space-meta*4-extraVideo)*.5f+h*.01f;
    Rect art{(w-(stacked?artW:span))*.5f,top,artW,artH};
    float railWidth=stacked?std::min(w*.66f,std::max(artW,d*1.45f)):artW*.92f;
    float railY=art.b()+space+meta*1.56f;
    return {stacked,span,gap,d,meta,space,art,{art.cx()-railWidth*.5f,railY-14,railWidth,28}};
}
}
