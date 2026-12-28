// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "client.h"
#include <algorithm>
#include <cmath>
namespace pm::taskbar {
enum Element : unsigned { Title, Artist, Back, Play, Forward, Parts };
struct Box {
    float x{},y{},w{},h{};
    bool operator==(const Box&)const=default;
    bool contains(float px,float py)const{
        return px>=x&&py>=y&&px<x+w&&py<y+h;
    }
};
struct Lift {
    unsigned slot{};
    float progress{};
    int x{},y{};
    float size{};
    // Physical pixels relative to the reserved slot. Empty when fully lifted.
    std::array<Box,Parts> boxes{};
    Command hit(float px,float py)const{
        if(boxes[Title].contains(px,py)||boxes[Artist].contains(px,py)||
           Box{float(x),float(y),size,size}.contains(px,py))return Open;
        if(boxes[Back].contains(px,py))return Previous;
        if(boxes[Play].contains(px,py))return Toggle;
        if(boxes[Forward].contains(px,py))return Next;
        return Status;
    }
    bool operator==(const Lift&)const=default;
};
// While controls are airborne the entire reserved slot still owns its menu.
inline Command tapCommand(Command hit,bool right){return right?Menu:hit;}

struct Controls {
    float step,first,edge,lead,textLeft{},textRight{};
    bool vertical,labels{};
    int count;
    // All geometry is in DIPs, including hit tests. Preserve a useful label
    // budget before sizing transport keys on narrow horizontal taskbars.
    Controls(float w,float h,bool upright):vertical(h>w){
        float minor=vertical?w:h,major=vertical?h:w;
        edge=std::min({minor*.76f,major*.44f,40.f});
        lead=std::min((minor-edge)*.5f,edge*.18f);
        float pad=std::min(4.f,major*.035f);
        float preferred=std::min({minor*.8f,major*.44f,39.f});
        textLeft=lead+edge+std::min(7.f,minor*.15f);
        float room=major-textLeft-pad-3;
        float minStep=std::min(preferred,26.f);
        labels=!vertical&&!upright&&room>=72+minStep;
        if(labels){
            count=room>=78+3*minStep?3:1;
            step=std::clamp((room-78)/count,minStep,preferred);
            first=major-pad-step*count;
            textRight=first-3;
        }else{
            count=major>=edge+3*minStep+pad*3?3:1;
            step=std::min({minor*.89f,(major-edge-pad*3)/count,48.f});
            float gap=std::min(step*.3f,std::max(pad,(major-edge-step*count)*.33f));
            lead=(major-edge-gap-step*count)*.5f;
            first=lead+edge+gap;
        }
    }
    Box placement(unsigned part,float w,float h,bool two)const{
        if(part<=Artist){
            if(!labels||(part==Artist&&!two))return {};
            if(part==Artist)return {textLeft,h*.5f,textRight-textLeft,h*.41f};
            return {textLeft,two?h*.1f:0.f,textRight-textLeft,two?h*.45f:h};
        }
        if(count==1&&part!=Play)return {};
        float center=first+step*(count==1?.5f:float(part-Back)+.5f);
        float half=std::max(1.f,(step-1.6f)*.5f);
        float depth=std::min(half,std::min(w,h)*.36f);
        return vertical?Box{w*.5f-depth,center-half,depth*2,half*2}:
                        Box{center-half,h*.5f-depth,half*2,depth*2};
    }
    Command hit(float x,float y)const{
        float at=vertical?y:x;
        if(at<first)return Open;
        if(count==1)return Toggle;
        if(at<first+step)return Previous;
        if(at<first+step*2)return Toggle;
        return Next;
    }
};
}
