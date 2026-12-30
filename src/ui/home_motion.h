#pragma once
#include "ui/app.h"
#include "ui/dock_motion.h"

namespace pm::home {
// The triangle carries more ink on its left. Ease out the optical
// correction as the two symmetrical pause bars appear.
inline void playBadge(Canvas& canvas,Rect badge,float paused,Color ink){
    float d=std::min(badge.w,badge.h);
    float t=std::clamp(paused,0.f,1.f);
    float size=d*.655f;
    canvas.play(badge.center(size,size).move(d*.052f*(1-t),0),t,ink);
}

struct CellFade {
    Canvas& canvas;
    bool fade;
    CellFade(Canvas& c,Rect box,float opacity):canvas(c),fade(opacity<1){
        if(fade)canvas.mask(box,0,opacity);
    }
    ~CellFade(){if(fade)canvas.unmask();}
};

// Lay out both endpoints at the same logical album, never at an
// intermediate column count. Missing cards enter through the nearest edge.
inline void slots(Carousel& row,const dock::Span& span,int count,bool reduce,
                  std::vector<Carousel::Slot>& out,float& size){
    if(span.t==0){
        row.configure(span.wide,count,reduce);
        row.layout(row.offset.get(),out);
        size=row.cardWidth;
        return;
    }
    if(row.count!=count)row.configure(span.t<.5f?span.wide:span.side,count,reduce);
    Carousel wide,side;
    wide.configure(span.wide,count,true);
    side.configure(span.side,count,true);
    size=span.blend(wide.cardWidth,side.cardWidth);
    bool last=row.offset.maximum()>0&&row.offset.get()>=row.offset.maximum()-.1;
    auto position=[&](const Carousel& end){
        return (last?float(end.maxStep):row.offset.get()/row.stride)*end.stride;
    };
    static thread_local std::vector<Carousel::Slot> a,b;
    wide.layout(position(wide),a);
    side.layout(position(side),b);
    out.clear();
    size_t i=0,j=0;
    while(i<a.size()||j<b.size()){
        int index=std::min(i<a.size()?a[i].index:count,j<b.size()?b[j].index:count);
        auto take=[&](const auto& list,size_t& cursor,float width){
            if(cursor<list.size()&&list[cursor].index==index)return list[cursor++];
            return Carousel::Slot{index,cursor==0?0.f:width,0.f};
        };
        auto left=take(a,i,span.wide),right=take(b,j,span.side);
        float w=span.blend(left.w,right.w);
        if(w>=2)out.push_back({index,span.blend(left.x,right.x),w});
    }
}

// At the minimum width that supports a side player, Home still has
// 536 DIPs for both mixes. Keep the same row for the entire journey.
inline constexpr float mixStackWidth=528;
}
