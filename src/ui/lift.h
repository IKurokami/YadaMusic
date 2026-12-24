// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "ui/flow.h"

namespace pm::lift {
inline bool advance(Spring& open,double dt,bool reduce){
    // Limit the first frame even after a stall. Once the lift is moving,
    // let the spring settle in real time on slower displays as well.
    auto motion=open.goal>0?Token{252,1}:Token{342,1};
    float progress=open.goal>0?open.unit():1-open.unit();
    auto limit=std::lerp(1./30.,1./10.,flow::smooth(progress));
    return open.step(std::min(dt,limit),motion,reduce,.0004);
}
// Scale a fixed DirectWrite layout about the moving line's vertical centre.
inline flow::Pose linePose(Rect line,float height,float zoom){
    return {line.x,line.cy()-height*zoom*.5f,zoom};
}
struct Layout {
    Rect hero,art,text,menu;
    bool landscape{};
};
// A stable viewport keeps the controls under the same finger while an
// online response arrives, a row starts playing, or the title changes.
struct Sheet {
    Rect frame,header,art,rows,menu;
    bool split{};
};
inline Rect anchor(Rect window,Rect source,float w,float h){
    auto room=window.inset(18);
    w=std::min(w,room.w);h=std::min(h,room.h);
    float x=std::lerp(source.cx(),room.cx(),.72f)-w*.5f;
    float y=std::lerp(source.cy(),room.cy(),.76f)-h*.5f;
    return {std::clamp(x,room.x,std::max(room.x,room.r()-w)),
            std::clamp(y,room.y,std::max(room.y,room.b()-h)),w,h};
}
inline Sheet sheet(Rect window,Rect source,bool sleeve,int count,float stride){
    bool split=sleeve&&window.w>=865&&window.h>=598;
    float header=window.h<625?104.f:122.f;
    // Size the list to complete rows whenever they fit. A three-column
    // directory with a single row shouldn't reserve room for three rows.
    float h=std::min(704.f,header+88+std::max(174.f,std::clamp(count,0,8)*stride));
    if(split)h=std::clamp(count*stride+97.f,482.f,578.f);
    auto frame=anchor(window,source,split?844.f:std::clamp(window.w*.52f,532.f,636.f),
                      h);
    auto region=frame.inset(16);
    Rect menu{region.x,region.b()-50,region.w,50};
    Rect head{region.x,region.y,region.w,header-20};
    // Derive height from the available space, independent of the source
    // position. Subtracting fractional screen coordinates loses a pixel
    // at the exact minimum and can clip the last visible row.
    Rect rows{region.x,head.b()+12,region.w,region.h-head.h-26-menu.h};
    if(split){
        head.w=std::min(282.f,region.w*.36f);
        head.h=menu.y-14-head.y;
        rows={head.r()+16,head.y+1,region.r()-head.r()-16,head.h-1};
    }
    float side=split?std::min(head.w-14,head.h-128):head.h;
    float space=split?std::max(0.f,(head.h-side-128)*.5f):0.f;
    Rect art{split?head.cx()-side*.5f:head.x,head.y+(split?6.f+space:0.f),side,side};
    return {frame,head,art,rows,menu,split};
}
// Keep portrait captions above the footer. Reserve full rows even if a
// narrow sheet has to scroll through a long list of credits.
inline float portraitStride(float available,int rows){
    if(rows<=1)return 180.f;
    int visible=std::clamp(int(available/150.f),1,rows);
    return available/visible;
}
inline float artistHeight(Rect viewport){
    // Leave the section title and two songs in view on a wide desktop.
    // A height based only on the window can crop the portrait to a strip.
    float normal=std::clamp(viewport.h*.54f,248.f,428.f);
    float wide=std::min({viewport.w*.31f,viewport.h*.66f,viewport.h-188.f,576.f});
    return std::max(normal,wide);
}
inline Sheet artistSheet(Rect window,Rect source,int count,float stride){
    // Keep the photograph at the top edge. The actions belong to the
    // photograph, leaving the entire remaining height for scrollable songs.
    float available=window.h-36;
    float height=std::clamp(available*.44f,268.f,326.f);
    float width=std::clamp(height*1.88f,492.f,628.f);
    float list=count==1?stride:std::clamp(count,2,7)*stride;
    Rect frame=anchor(window,source,width,height+list+26);
    Rect head{frame.x,frame.y,frame.w,height};
    Rect menu{head.x+14,head.b()-74,head.w-28,62};
    Rect rows{frame.x+14,head.b()+10,frame.w-28,frame.h-height-26};
    return {frame,head,head,rows,menu,false};
}
// Position the subject in the clear part of the photo, above the name.
// A partial profile or abstract cover uses a neutral upper-third crop.
inline float portraitCrop(float subject,float aspect,Rect photo,bool hero){
    if(subject<0)return hero?.35f:.45f;
    auto visible=aspect*photo.h/std::max(1.f,photo.w);
    if(visible>=1)return .5f;
    float target=hero?std::clamp(.5f-65.f/photo.h,.24f,.33f):.36f;
    return std::clamp((subject-target*visible)/(1-visible),0.f,1.f);
}
inline Sheet playerSheet(Rect window,Rect source,bool video){
    float w=std::min(window.w-36,std::max(source.w+38,std::clamp(window.w*.64f,650.f,820.f)));
    // Two separate metadata buttons need a full touch target above the scrubber.
    float h=std::clamp(w*.47f,372.f,420.f);
    auto frame=anchor(window,source,w,h);
    auto region=frame.inset(16);
    Rect menu{region.x,region.b()-50,region.w,50};
    Rect head{region.x,region.y,region.w,menu.y-region.y-15};
    float width=std::min(head.w*(video?.47f:.41f),head.h*(video?16.f/9:1.f));
    float height=video?width*9/16:width;
    Rect art{head.x,head.cy()-height*.5f,width,height};
    return {frame,head,art,{},menu,true};
}
// One live glass outline contains both directions of a navigation turn.
// Move foreground text at native size. The departing page recedes a little
// and travels less than the incoming one on a forward push, reversed on pop.
struct PageTurn {
    Rect frame;
    flow::Pose leaving,entering;
    float outgoing{},incoming=1;
};
inline PageTurn pageTurn(Rect from,Rect to,float time,bool back){
    if(time>=1||from.w<=0||from.h<=0)return {to};
    float t=std::clamp(time,0.f,1.f),r=1-t;
    float travel=1-r*r*r*(1+3*t);
    // Unfold room for the incoming title and footer before they fade in.
    // Keep that room on the return until the outgoing controls have faded.
    // The origin and extent on each axis use the same interpolation so
    // even a sheet clamped to the window edge stays in bounds.
    auto extent=[travel](float delta){
        return travel+std::clamp(delta/144.f,-1.f,1.f)*travel*(1-travel);
    };
    float x=extent(to.w-from.w),y=extent(to.h-from.h);
    Rect frame{std::lerp(from.x,to.x,x),std::lerp(from.y,to.y,y),
               std::lerp(from.w,to.w,x),std::lerp(from.h,to.h,y)};
    float distance=std::clamp(std::min(from.w,to.w)*.24f,96.f,178.f);
    float outX=distance*(back?1.f:-.43f)*travel;
    float inX=distance*(back?-.43f:1.f)*(1-travel);
    float scale=1-(back?.016f:.048f)*travel;
    flow::Pose leaving{frame.cx()-from.cx()*scale+outX,frame.cy()-from.cy()*scale,scale};
    flow::Pose entering{frame.cx()-to.cx()+inX,frame.cy()-to.cy()};
    return {frame,leaving,entering,1-flow::smooth((travel-.04f)/.60f),flow::smooth((travel-.24f)/.60f)};
}
// Fit the whole playlist chooser inside the spring's current outline. Its
// header, scrolled rows and hit targets all share this transform.
inline flow::Pose pickerPose(Rect shell,Rect target){
    auto zoom=std::clamp(std::min(shell.w/target.w,shell.h/target.h),.001f,1.f);
    return {shell.cx()-target.cx()*zoom,shell.cy()-target.cy()*zoom,zoom};
}
inline float turnStep(float time,double dt,bool back,bool reduce){
    if(reduce||time>=1)return 1;
    auto elapsed=std::clamp(dt,0.,time<.1f?1./30.:.085);
    return std::min(1.f,time+float(elapsed/(back?.31:.355)));
}
struct PlayerControls {float pitch,playWidth;};
inline PlayerControls playerControls(float width,int extras){
    float pitch=std::clamp((width-100)/std::max(1,extras),46.f,52.f);
    return {pitch,std::min(163.f,width-extras*pitch)};
}
// Keep the slot at its old position. Expanded rows retain the cover's
// handedness, while a sleeve gets its own vertical layout. The controls
// below stay within reach of the original contact even on a wide display.
inline Layout layout(Rect window,Rect source,Rect image,int rows,bool video){
    Rect room=window.inset(18);
    float menuHeight=rows*46.f+14,gap=1;
    float maxHeight=room.h-menuHeight-gap;
    float portraitCap=24+(maxHeight-108)*(video?16.f/9:1.f);
    bool row=(source.w>=380&&source.w>source.h*1.55f)||source.h>maxHeight*.85f||source.w+12>portraitCap;
    float width,height;
    if(row){
        menuHeight=68;
        maxHeight=room.h-menuHeight-gap;
        width=std::min(room.w,std::max({522.f,source.w+38,std::min(888.f,source.w*1.13f)}));
        height=std::min(maxHeight,std::max(std::clamp(width*.337f,202.f,295.f),source.h*1.16f));
    }else{
        float cap=video?468:394;
        float desired=std::max({std::min(cap,source.w*1.53f),source.w+20,std::clamp(window.w*.29f,296.f,cap)});
        width=std::min({room.w,desired,portraitCap});
        height=(width-24)*(video?9.f/16:1.f)+108;
    }
    auto total=height+gap+menuHeight;
    float cx=std::lerp(source.cx(),window.cx(),row?.58f:.42f);
    float cy=std::lerp(source.cy(),window.cy()-(menuHeight+gap)*.5f,.61f);
    // A centre item still travels visibly, even if close to its destination.
    if(std::hypot(cx-source.cx(),cy-source.cy())<38)cy=source.cy()-46;
    Rect hero{std::clamp(cx-width/2,room.x,std::max(room.x,room.r()-width)),
              std::clamp(cy-height/2,room.y,std::max(room.y,room.b()-total)),width,height};
    Rect menu{hero.x+14,hero.b()+gap,width-28,menuHeight-14};
    Rect art{},text{};
    if(row){
        float d=std::min(height-28,width*(video?.47f:.395f));
        float w=video?std::min(width*.495f,d*16/9):d;
        float h=video?w*9/16:d;
        bool right=image.cx()>source.cx()+source.w*.12f;
        art={right?hero.r()-w-14:hero.x+14,hero.cy()-h*.5f,w,h};
        float pad=width>620?29.f:20.f;
        text={right?hero.x+pad:art.r()+pad,hero.y+18,width-w-14-2*pad,height-36};
    }else{
        art={hero.x+12,hero.y+12,width-24,height-108};
        text={hero.x+21,art.b()+8,width-42,76};
    }
    return {hero,art,text,menu,row};
}
inline constexpr float docked=.003f,atRest=.007f,covered=.022f,detached=.084f;
inline float separation(float t){return flow::smooth((t-covered)/(detached-covered));}
inline float menuReveal(float t){return flow::smooth((t-.35f)/.65f);}
// During the handoff the real control and the preview travel together.
// Only a fully detached card can change its layout. The derivative of
// reflow is zero at detachment, including when reversing the motion.
struct Motion {
    float alpha,artwork,dy,reflow;
    Motion(Rect source,float t):alpha(separation(t)){
        // Keep one of the two matching crops fully opaque throughout.
        // Only fade the glass after the preview covers the original.
        artwork=flow::smooth((t-docked)/(covered-docked));
        // Finish the transform before removing the overlay. Even a tiny
        // fractional translation can rasterize glyphs on a different pixel.
        float u=std::max(0.f,(t-atRest)/(1-atRest));
        float arc=4*u*u*(1-u)/std::lerp(.006f,1.f,u);
        dy=-arc*std::min(13.f,source.y*.45f);
        float v=std::max(0.f,(t-detached)/(1-detached));
        reflow=v*v/std::lerp(.04f,1.f,v);
    }
    Rect move(Rect from,Rect to)const{return mix(from,to,reflow).move(0,dy);}
    float compact()const{return 1-alpha;}
};
// Expand only the bottom of the very same glass silhouette. There is no
// internal edge, second shadow or Fresnel highlight at the action boundary.
inline Rect envelope(Layout target,Rect plate,float t){
    plate.h+=(target.menu.b()+14-target.hero.b())*menuReveal(t);
    return plate;
}
}
