#pragma once
#include "canvas.h"
#include <optional>
namespace pm {
// Track geometry in absolute DIPs. A new destination only changes the target,
// including when a resize, second search or new track interrupts a transfer.
struct MovingRect {
    Spring x,y,width,height;
    bool placed=false;
    void place(Rect r){x.jump(r.x);y.jump(r.y);width.jump(r.w);height.jump(r.h);placed=true;}
    Rect get()const{return {x.get(),y.get(),std::max(0.f,width.get()),std::max(0.f,height.get())};}
    bool active()const{return x.active()||y.active()||width.active()||height.active();}
    bool follow(Rect r,double dt,Token token,bool reduce,bool snapFirst=true){
        if(!placed&&snapFirst)place(r);
        x.to(r.x);y.to(r.y);width.to(r.w);height.to(r.h);placed=true;
        bool live=x.step(dt,token,reduce,.075);
        live|=y.step(dt,token,reduce,.075);live|=width.step(dt,token,reduce,.075);
        live|=height.step(dt,token,reduce,.075);return live;
    }
};
struct Transfer {
    MovingRect rect;
    Spring size,weight,tracking,ink;
    bool flying=false;
    void launch(Rect origin,float font,float bold){
        if(!flying){
            rect.place(origin);size.jump(font);weight.jump(bold);tracking.jump(0);ink.jump(0);
        }
        flying=true;
    }
    bool advance(Rect destination,float font,float bold,double dt,bool reduce){
        if(!flying)return false;
        bool live=rect.follow(destination,dt,spatial,reduce);
        size.to(font);weight.to(bold);ink.to(1);
        tracking.to(-std::min(.65f,font*.015f));
        live|=size.step(dt,spatial,reduce,.02);live|=weight.step(dt,spatial,reduce,1);
        live|=tracking.step(dt,slow,reduce,.01);live|=ink.step(dt,effect,reduce,.01);
        flying=live;return live;
    }
};
enum class IslandMode { Rest,Playback,Lyric,Upcoming,Track,Loading,Notice,Hover,Editing };
// Use a common set of anchors for the title controls and the live search field.
// Contextual information can borrow the wordmark's space without hiding the
// drawer or the window controls. A focused field owns the search overlay.
struct TitleBar {
    float width;
    static constexpr float left=72;
    bool wordmark()const{return width>=785;}
    bool addLabel()const{return width>=880;}
    float right()const{return width-148;}
    Rect home()const{
        float start=wordmark()?236.f:76.f;
        float end=width-(addLabel()?368.f:310.f);
        return {start,15,std::min(556.f,end-start),46};
    }
    Rect expanded(bool editing)const{
        auto base=home();
        float end=editing?right()-6:width-262;
        float limit=editing?640.f:592.f;
        float x=std::clamp(end-limit,left,base.x);
        return {x,base.y,std::min(limit,end-x),base.h};
    }
};
struct IslandPriority {
    bool editing{},hover{},notice{},loading{},track{},upcoming{},lyric{},playing{};
    IslandMode resolve()const{
        if(editing)return IslandMode::Editing;
        if(hover)return IslandMode::Hover;
        if(notice)return IslandMode::Notice;
        if(track)return IslandMode::Track;
        if(upcoming)return IslandMode::Upcoming;
        if(loading)return IslandMode::Loading;
        if(lyric)return IslandMode::Lyric;
        if(playing)return IslandMode::Playback;
        return IslandMode::Rest;
    }
};
struct Island {
    struct Suggestion {
        enum class Shortcut {None,Charts,Releases,Moods};
        Str label,sub;
        uint64_t track{};
        bool recent=false,online=false;
        int match=-1;
        Shortcut shortcut{};
    };
    IslandMode mode=IslandMode::Rest;
    Rect home{},shell{},bar{},art{},activeLyric{},indicator{},anchor{};
    Spring open,depth,emphasis,lighting,pointerX,pointerY,compact,change{1},yPull;
    std::array<Spring,5> rows{};
    MovingRect geometry;
    Transfer title,lyric;
    std::vector<Suggestion> suggestions;
    std::vector<Str> history;
    Str submitted,lastQuery;
    uint64_t preview{},lastTrack{};
    double hoverAt{},leaveAt{},announceUntil{},holdOff{},energyUntil{},phase{},delayedNotice{};
    float drawnWidth=0,inkFocus=0;
    int index=-1,choice=-1,renderedLine=-1;
    bool hover=false,dirty=true,problem=false,rendered=false,external=false;
    bool presenting()const{return mode==IslandMode::Hover||mode==IslandMode::Editing;}
};
}
