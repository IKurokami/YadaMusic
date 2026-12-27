#pragma once
#include "motion.h"

namespace pm::dock {
// One reversible spring drives the frame and every shared control. Fold
// vertically first on the way down, then open out along the bottom edge.
inline constexpr Token settle{304,1};
struct Path {
    float horizontal,vertical;
    // Cubic Bezier with tangents along the bottom and right window edges.
    // The opposite corner stays pinned even when the spring reverses.
    static float turn(float t){return t*t*(.54f+.46f*t);}
    explicit Path(float split):horizontal(1-turn(1-split)),vertical(turn(split)){}
    template<class Box> Box place(Box bottom,Box side)const{
        return {std::lerp(bottom.x,side.x,horizontal),std::lerp(bottom.y,side.y,vertical),
                std::lerp(bottom.w,side.w,horizontal),std::lerp(bottom.h,side.h,vertical)};
    }
};

// Resolve responsive breakpoints only at the two resting widths. Derive t
// from the available space so a reversal follows the exact same layout.
struct Span {
    float wide,side,t;
    Span(float w,float bottomWidth,float sideWidth,bool animate):
        wide(w),side(w),t(0){
        if(animate&&w>sideWidth&&w<bottomWidth){
            wide=bottomWidth;side=sideWidth;
            t=(wide-w)/(wide-side);
        }
    }
    float blend(float a,float b)const{return std::lerp(a,b,t);}
};

// Slide native-size pages past a common seam. The fraction shown of each
// belongs to that page's own width, including during an interactive Back.
struct Slide {
    float seam,parentOffset,frontWidth;
    Slide(float parentWidth,float front,float u):
        seam(parentWidth*u),parentOffset(parentWidth>front?0.f:-.26f*parentWidth*(1-u)),
        frontWidth(std::min(front,std::max(front,parentWidth)-seam)){}
};
}
