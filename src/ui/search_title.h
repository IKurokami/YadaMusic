// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "canvas.h"

namespace pm {
// Measure the same DirectWrite layout that will be painted. Accents, CJK
// fallback and long unbroken names cannot be sized from a character count.
struct SearchTitle {
    float size,height;
    bool wrap;
    size_t second=View::npos;
    static constexpr int weight=745;
    static float spacing(float size){return -.018f*size;}

    static SearchTitle fit(Canvas& canvas,View label,float width,float room,float size){
        size=std::round(size*4)*.25f;
        for(;;){
            auto layout=canvas.typeset(label,width,room,size,weight,Left,0,true,spacing(size));
            DWRITE_TEXT_METRICS m{};
            check(layout->GetMetrics(&m));
            if(m.lineCount<=2&&m.height<=room)return {size,m.height,m.lineCount==2};
            if(size<=17){
                // The last visible line uses the normal ellipsis. Break at
                // DirectWrite's cluster boundary, including for mixed scripts.
                if(m.lineCount>2){
                    std::vector<DWRITE_LINE_METRICS> lines(m.lineCount);
                    UINT32 count{};
                    check(layout->GetLineMetrics(lines.data(),m.lineCount,&count));
                    auto h=2*std::max(lines[0].height,lines[1].height);
                    if(h<=room)return {size,h,false,lines[0].length};
                }
                return {size,std::min(room,1.32f*size),false};
            }
            float ratio=std::min(.91f,room/std::max(m.height,1.f));
            if(m.lineCount>2)ratio=std::min(.88f,std::sqrt(ratio));
            size=std::max(17.f,std::floor(size*ratio*4)*.25f);
        }
    }
    void draw(Canvas& canvas,View label,Rect box,Color ink)const{
        if(second!=View::npos){
            box.h*=.5f;
            canvas.text(label.substr(0,second),box,size,ink,weight,Left,0,false,spacing(size));
            box.y+=box.h;
            label.remove_prefix(second);
        }
        canvas.text(label,box,size,ink,weight,Left,0,wrap,spacing(size));
    }
};
}
