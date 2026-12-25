// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <cstddef>
#include <algorithm>

namespace pm {
// The same divider participates in rendering, hit testing and drag targets.
struct QueueSections {
    int split=-1;
    static constexpr float gap=32;
    float offset(int row)const{return split>=0&&row>=split?gap:0.f;}
    float top(int row,float stride)const{return row*stride+offset(row);}
    float contentY(float y,float stride)const{
        return split<0?y:y-std::clamp(y-split*stride,0.f,gap);
    }
};
// The tray skips the pinned song. A room starts after it and may wrap at
// the end of the order. Never include the repeated playing row in a drag.
struct QueueSlice {
    size_t size{},cursor{};
    bool room{};
    int repeat{};
    size_t count()const{
        if(cursor>=size)return 0;
        if(!room||repeat==1)return size-1;
        return repeat==2?0:size-1-cursor;
    }
    // Repeat also displays the pinned occurrence, but it cannot be dragged.
    size_t displayed()const{return count()+(room&&cursor<size&&repeat!=0);}
    size_t index(size_t row)const{
        if(room&&repeat==2)return cursor;
        return room?(cursor+1+row)%size:row+(row>=cursor);
    }
    size_t target(size_t from,size_t to)const{
        auto i=index(from),j=index(to);
        // Across the repeat boundary the apparent direction is reversed.
        // Insert on the requested side of the destination occurrence.
        if(from<to&&i>j)return j+1;
        if(from>to&&i<j)return j-1;
        return j;
    }
    bool operator==(const QueueSlice&)const=default;
};
}
