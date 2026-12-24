// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "ui/flow.h"

namespace pm::shortcutMotion {
// The row clock is independent of the camera. The player breaks up ahead
// of the shortcut labels, which stay in their final layout throughout.
constexpr float minSweep=.44f,lead=.20f,trail=.105f,step=1.f/60;
constexpr float travel=1+lead+trail;
constexpr float fade=.043f,neutral=.055f,peak=.115f,rest=.218f,exitTime=.245f;

struct TileGrid {
    float width,height,pitch,rise;
    int rows,columns;
    TileGrid(float w,float h):width(w),height(h){
        const float size=std::clamp(w*.09f,76.f,158.f);
        rows=std::max(8,int(std::round(h/(.8660254f*size))));
        rise=h/rows;
        pitch=rise/.8660254f;
        columns=int(std::ceil(w/pitch));
    }
    float x(int row,int col)const{return width*.5f+(col-.5f*columns+.5f*(row%2))*pitch;}
    float y(int row)const{return height-row*rise;}
    Canvas::SceneTile tile(int row,int col,float progress)const{
        const float cx=x(row,col),cy=y(row),up=float(row)/rows;
        // A slight overlap seals the antialiased corners. Adjacent tiles
        // sample the same pixels there before they separate.
        const float w=1.022f*pitch+1.75f,h=w/.8660254f;
        const Rect source{cx-w*.5f,cy-h*.5f,w,h};
        const float side=std::clamp(2*cx/width-1,-1.f,1.f);
        // Alternate the stride so every row has both close and distant
        // pieces. Neither stride can collapse to zero modulo eleven.
        const float depth=((5*row+(row%2?7:4)*col)%11)*.1f;
        const float drift=((7*row+5*col)%9)*.25f-1;
        const float delay=.032f*std::abs(side)+.020f*(1-depth);
        const float start=.65f*up+delay,finish=.19f+.77f*up;
        const float t=std::clamp((progress-start)/(finish-start),0.f,1.f);
        const float split=flow::smooth(t/.42f),flight=t*t*(1.65f-.65f*t);
        const float opacity=flow::smooth((1-t)/.41f);
        // The connected part of the page drifts as one plane. Near pieces
        // rise faster, fan out and pass in front of the more distant ones.
        const float camera=.052f*flow::smooth(progress/.80f);
        const float z=flight*(.60f+.40f*depth);
        const float dx=(cx-width*.5f)*camera+pitch*z*(.38f*side+.28f*drift);
        const float dy=(cy-height)*camera-std::max(pitch,.10f*height)*flight*(1.19f+1.15f*depth);
        const float scale=1+camera-.135f*split+.46f*z;
        auto face=source.center(w*scale,h*(scale-.19f*z)).move(dx,dy);
        return {source,face,(side*6+drift*9)*z,opacity,z};
    }
};

struct Cue {
    float x{},y{},start{};
};

struct Transition {
    float elapsed{},width{},height{},sweep=minSweep,withdrawn{};
    bool done{},frozen{},closing{};

    void target(bool open){
        closing=!open;
        if(closing)frozen=false;
    }
    void advance(double dt,float w,float h,bool skip){
        const bool resized=width&&(width!=w||height!=h);
        width=w;height=h;
        if(resized||(skip&&!closing&&!done)){
            done=true;withdrawn=closing?1.f:0.f;return;
        }
        // Pause the hover sequence while reassembling the player. An
        // interruption retraces the same poses before the rows resume.
        if(closing||withdrawn>0){
            const float delta=std::clamp(float(dt),0.f,.05f)/exitTime;
            withdrawn=std::clamp(withdrawn+(closing?delta:-delta),0.f,1.f);
            return;
        }
        if(done)return;
        // Never start two rows on the same frame, even after a long stall.
        elapsed+=std::clamp(float(dt),0.f,step);
    }
    float progress()const{
        const float open=done?1.f:std::min(1.f,elapsed/sweep);
        return std::max(0.f,open-flow::smooth(withdrawn));
    }
    bool animating()const{return closing?progress()>0:!done||withdrawn>0;}
    bool sweeping()const{return progress()<1;}
    float crest()const{return 1+lead-travel*progress();}
    float visibility(float y)const{
        if(withdrawn<=0)return 1.f;
        // Hide labels before the player fragments return. A reversal
        // during entry can start with a partially revealed row.
        const float remaining=std::clamp(y,0.f,1.f)-crest();
        if(remaining<=0)return 0;
        const float removed=travel*flow::smooth(withdrawn);
        return flow::smooth(remaining/std::min(trail,remaining+removed));
    }
    float arrival(float y)const{return (1+lead-y)*sweep/travel;}
    void schedule(std::span<Cue*> rows){
        // Let the tiles lead the rows without leaving an empty page on
        // tall or four-column windows. Break ties from left to right.
        sweep=std::max(minSweep,step*rows.size()*1.21f);
        std::ranges::sort(rows,[](auto a,auto b){
            return a->y!=b->y?a->y>b->y:a->x<b->x;
        });
        float next=0;
        for(auto row:rows){
            row->start=std::max(arrival(row->y/height),next);
            next=row->start+step;
        }
        done=!sweeping()&&(rows.empty()||elapsed>=rows.back()->start+rest);
    }
    float opacity(float start,float duration=fade)const{return done?1.f:flow::smooth((elapsed-start)/duration);}
    float hover(float start)const{
        if(done)return 0;
        const float t=elapsed-start;
        return flow::smooth((t-neutral)/(peak-neutral))*flow::smooth((rest-t)/(rest-peak));
    }
};
}
