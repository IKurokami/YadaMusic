// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "canvas.h"

namespace pm {
// Reserve a fixed safe area for moving type and its shadows. On a wide
// cover the expanded volume lens occupies the outer 44 DIPs. A square
// cover needs a little more breathing room around oversized short lines.
// Neither hovering the fader nor fading the transport moves the text.
inline Rect lyricScene(Rect photo,float windowHeight){
    const auto side=std::min(72.f,photo.w*.09f);
    const auto bottom=std::clamp(photo.b()-(windowHeight-116.f),0.f,photo.h*.32f);
    const auto top=std::max(bottom*.28f,std::min(80.f,photo.h*.10f));
    return {photo.x+side,photo.y+top,photo.w-2*side,photo.h-top-bottom};
}
// Draw only the active word ranges over an already-shaped line. Tokens can
// overlap in time, run right to left or wrap over several visual rows.
void paintKaraoke(ID2D1DeviceContext* dc,IDWriteTextLayout* layout,Rect area,Color sung,Karaoke timing);
// The default ytm-rs letter wave measures its gradient in glyphs. In
// "Mi", the wide M and the narrow i each take half the time. DirectWrite
// keeps a ligature, surrogate pair, or combining accent in its cluster.
// Joined RTL words instead use a single right-to-left gradient.
template<class Paint>
bool karaokeLetters(IDWriteTextLayout* layout,Rect area,const LyricCue& cue,WordInk ink,Paint&& paint){
    if(ink.complete()||cue.last<=cue.first+1||cue.last-cue.first>128)return false;
    DWRITE_HIT_TEST_METRICS letters[128];
    unsigned count=0;
    for(auto pos=cue.first;pos<cue.last;){
        auto& hit=letters[count];
        float x{},y{};
        if(FAILED(layout->HitTestTextPosition(UINT(pos),false,&x,&y,&hit))||(hit.bidiLevel&1)||
           hit.textPosition!=pos||!hit.length||hit.length>cue.last-pos)return false;
        pos+=hit.length;
        ++count;
    }
    if(count<2)return false;
    for(unsigned j=0;j<count;++j){
        auto part=ink.portion(float(j)/count,1.f/count);
        if(!part.visible())break;
        auto& hit=letters[j];
        paint(Rect{area.x+hit.left,area.y+hit.top,hit.width,hit.height},false,part);
    }
    return true;
}
// The progress coordinate follows logical UTF-16 positions. For a mixed
// right-to-left run the preceding text can occupy several disjoint rectangles
// on the same row. DirectWrite returns these without breaking joined letters.
template<class Paint>
void sungRegions(IDWriteTextLayout* layout,Rect area,double progress,Paint&& paint){
    DWRITE_HIT_TEST_METRICS current{};
    float x{},y{};
    if(progress<=0||FAILED(layout->HitTestTextPosition(UINT32(progress),false,&x,&y,&current)))return;
    auto part=[&](float left,float top,float w,float h){
        auto clip=Rect{area.x+left,area.y+top,w,h}.intersect(area);
        if(clip.w>0&&clip.h>0)paint(clip);
    };
    if(current.textPosition){
        DWRITE_HIT_TEST_METRICS local[16];
        UINT count{};
        auto result=layout->HitTestTextRange(0,current.textPosition,0,0,local,UINT(std::size(local)),&count);
        DWRITE_HIT_TEST_METRICS* ranges=local;
        std::vector<DWRITE_HIT_TEST_METRICS> many;
        if(result==HRESULT_FROM_WIN32(ERROR_INSUFFICIENT_BUFFER)&&count<=4096){
            many.resize(count);ranges=many.data();
            result=layout->HitTestTextRange(0,current.textPosition,0,0,ranges,UINT(many.size()),&count);
        }
        if(SUCCEEDED(result))for(UINT i=0;i<count;++i){
            auto& hit=ranges[i];part(hit.left,hit.top,hit.width,hit.height);
        }
    }
    auto f=std::clamp(float((progress-current.textPosition)/std::max(1u,current.length)),0.f,1.f);
    auto left=current.left+((current.bidiLevel&1)?current.width*(1-f):0.f);
    part(left,current.top,current.width*f,current.height);
}
}
