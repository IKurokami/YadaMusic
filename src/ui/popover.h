#pragma once
#include "canvas.h"
#include "season.h"

namespace pm::popover {
enum class Side { Below, Above, Right, Left, Center };
struct Placement {
    Rect box{};
    Side side=Side::Center;
    float x{},y{},tipX{},tipY{};
};
// At the minimum window width a tall menu can have less than its preferred
// width on either side. Keep its trigger exposed and the menu in bounds.
inline float menuWidth(Rect window,Rect anchor,float preferred,float height){
    auto room=window.inset(12);
    auto a=anchor.intersect(window);
    if(a.w<=0||a.h<=0||std::max(room.b()-a.b(),a.y-room.y)>=height+10)return preferred;
    float space=std::max(room.r()-a.r(),a.x-room.x)-10;
    return space>=248?std::min(space,preferred):preferred;
}
// A menu grows out of the actual button. A preview prefers the side of
// its card, leaving the original click and the path to the menu reachable.
inline Placement place(Rect window,Rect anchor,float width,float height,bool preview=false){
    auto room=window.inset(12);
    width=std::clamp(width,1.f,std::max(1.f,room.w));
    height=std::clamp(height,1.f,std::max(1.f,room.h));
    auto a=anchor.intersect(window);
    if(a.w<=0||a.h<=0)return {room.center(width,height)};
    constexpr float gap=10.f;
    float below=room.b()-a.b()-gap,above=a.y-room.y-gap;
    float right=room.r()-a.r()-gap,left=a.x-room.x-gap;
    auto vertical=below>=height||above>=height;
    auto horizontal=right>=width||left>=width;
    bool side=horizontal&&(preview||!vertical);
    if(!vertical&&!horizontal)side=std::max(left,right)-width>std::max(above,below)-height;
    auto direction=side?(right>=left?Side::Right:Side::Left):(below>=above?Side::Below:Side::Above);
    auto x=a.cx()-width*.5f,y=a.cy()-height*.5f;
    if(side)x=direction==Side::Right?a.r()+gap:a.x-width-gap;
    else y=direction==Side::Below?a.b()+gap:a.y-height-gap;
    Rect box{std::clamp(x,room.x,std::max(room.x,room.r()-width)),
             std::clamp(y,room.y,std::max(room.y,room.b()-height)),width,height};
    // On a narrow window a tall form may overlap its anchor. Never draw
    // a connector through the contents in that case.
    if(box.intersect(a).w>0&&box.intersect(a).h>0)return {box};
    auto insetX=std::min(30.f,box.w*.45f),insetY=std::min(30.f,box.h*.45f);
    if(side){
        auto end=std::clamp(a.cy(),box.y+insetY,box.b()-insetY);
        return {box,direction,direction==Side::Right?a.r():a.x,a.cy(),
                direction==Side::Right?box.x:box.r(),end};
    }
    auto end=std::clamp(a.cx(),box.x+insetX,box.r()-insetX);
    return {box,direction,a.cx(),direction==Side::Below?a.b():a.y,
            end,direction==Side::Below?box.y:box.b()};
}
// A narrow contact shadow, shared with Control center. No backdrop filter.
inline void shadow(Canvas& canvas,Rect box,float radius,float progress){
    if(season::festive())return;
    for(int i=4;i>0;--i){
        float d=2.f*i;
        canvas.box(box.inset(-d).move(0,d),radius+d,Color::rgb(0x080911).alpha(.018f*progress));
    }
}
inline void surface(Canvas& canvas,const Theme& theme,const Placement& target,Rect box,float radius,float progress,
                    float pointerX,float pointerY,bool preview=false){
    if(progress<=.001f)return;
    auto colour=mix(theme.surface,theme.high,.31f);
    if(preview){
        canvas.previewGlass(box,radius,theme,pointerX,pointerY,progress);
        return;
    }
    shadow(canvas,box,radius,progress);
    // A short neck connects the two surfaces. It withdraws before the
    // menu folds back, so the rest of the window is never covered by a veil.
    auto strength=std::clamp((progress-.45f)*2.45f,0.f,1.f);
    if(target.side!=Side::Center&&strength>.001f){
        auto ink=colour.alpha(strength);
        auto tx=std::lerp(target.x,target.tipX,strength),ty=std::lerp(target.y,target.tipY,strength);
        canvas.line(target.x,target.y,tx,ty,12*strength,ink);
        canvas.circle(tx,ty,9*strength,ink);
        canvas.circle(target.x,target.y,3*strength,theme.accent.alpha(strength));
    }
    canvas.panelGlass(box,radius,theme,pointerX,pointerY,progress);
}
}
