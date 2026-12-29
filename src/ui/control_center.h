#pragma once
#include "ui/flow.h"

namespace pm::controls {
inline Rect destination(float width,float height){
    float w=std::min(516.f,width-32);
    return {width-w-18,67,w,std::min(497.f,height-82)};
}
inline float travel(Rect trigger,float width,float height){
    return std::max(1.f,destination(width,height).b()-trigger.b());
}
// The lower edge follows the hand. Clear the neighbouring toolbar buttons
// before widening the lens, then finish the horizontal expansion first.
inline Rect surface(Rect source,Rect target,float progress){
    float t=std::clamp(progress,0.f,1.f),u=1-t;
    float spread=(1-u*u)*flow::smooth((t-.09f)/.23f);
    auto r=mix(source,target,spread);
    r.y=std::lerp(source.y,target.y,flow::smooth(t/.17f));
    float stretch=std::max(0.f,progress-1);
    r.h=std::lerp(source.b(),target.b(),t)-r.y+10*stretch/(stretch+.055f);
    return r;
}
inline float reveal(float progress,float start){
    return flow::smooth((progress-start)/.27f);
}
inline Rect settings(Rect panel){
    return {panel.r()-117,panel.y+17,46,46};
}

// The gear is square but the destination is a responsive page. Grow the
// clip independently and keep the page at a single, uniform scale inside.
struct SettingsFlight {
    Rect frame,content;
    float scale;
    static bool blocksInput(bool entering,bool returning,float t){
        return (entering&&t<.985f)||(returning&&t>.02f);
    }
    SettingsFlight(Rect gear,Rect page,float t):frame(mix(gear,page,t)){
        scale=std::max(frame.w/page.w,frame.h/page.h);
        content={frame.x,frame.y,page.w*scale,page.h*scale};
    }
    Rect hit(Rect button,Rect page)const{
        return Rect{content.x+(button.x-page.x)*scale,content.y+(button.y-page.y)*scale,
                    button.w*scale,button.h*scale}.intersect(frame);
    }
};
inline Rect parentClip(Rect parent,Rect page,float rise){
    parent.w=std::lerp(parent.w,std::min(parent.w,page.w),rise);
    return parent;
}
}
