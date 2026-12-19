// SPDX-License-Identifier: GPL-3.0-only
// Default word timing and colour ramp from ytm-rs e7ccea1, ui/karaoke.rs.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <span>

namespace pm {
struct LyricCue {double start,end;size_t first,last;bool backing{};};
struct WordInk {
    // Across the word, fully sung up to 'solid', transparent at 'edge'.
    float solid{},edge{},opacity{};
    bool complete()const{return solid>=1;}
    bool visible()const{return opacity>.001f&&edge>0;}
    WordInk portion(float from,float length)const{
        if(length<=0||!visible())return {};
        return {(solid-from)/length,(edge-from)/length,opacity};
    }
};
struct Karaoke {
    std::span<const LyricCue> tokens;
    double seconds{};
    static float ease(float x){
        // CSS ease, cubic-bezier(.25, .1, .25, 1).
        if(x<=0||x>=1)return std::clamp(x,0.f,1.f);
        float lo=0,hi=1,t=x;
        for(int j=0;j<22;++j){
            float u=1-t;
            float f=.75f*u*t+t*t*t;
            if(std::abs(f-x)<1.e-6f)break;
            if(f<x)lo=t;else hi=t;
            t=(lo+hi)*.5f;
        }
        return .3f*(1-t)*(1-t)*t+(3-2*t)*t*t;
    }
    WordInk ink(const LyricCue& word)const{
        auto elapsed=seconds-word.start;
        if(elapsed<0)return {};
        auto duration=word.end-word.start;
        if(duration<=0)return {1.4f,1.5f,ease(float(elapsed/.33))};
        auto p=float(std::clamp((elapsed+duration*.1)/(duration*1.6),0.,1.));
        return {std::lerp(-.2f,1.4f,p),std::lerp(-.1f,1.5f,p),1};
    }
    WordInk glyph(size_t first,size_t count)const{
        // Textual order, not chronological order. A second singer can start
        // part-way through the previous singer's sustained note.
        auto it=std::lower_bound(tokens.begin(),tokens.end(),first,
            [](const LyricCue& cue,size_t pos){return cue.last<=pos;});
        if(it==tokens.end()||it->first>=first+count)return {};
        auto length=float(it->last-it->first);
        return ink(*it).portion((float(first)-it->first)/length,float(count)/length);
    }
};
}
