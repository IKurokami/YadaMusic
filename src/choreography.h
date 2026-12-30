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
enum class IslandMode { Rest,Playback,Lyric,Upcoming,Track,Loading,Notice,Editing };
// Use a common set of anchors for the title controls and the live search field.
// Contextual information can borrow the wordmark's space without hiding the
// drawer or the window controls. A focused field owns the search overlay.
struct TitleBar {
    float width;
    bool bigSur=false;
    static constexpr float left=72,materialTop=56;
    float paneRight=0,paneLeft=left;
    float laneEnd()const{return paneRight>0?paneRight:right();}
    Rect materialSearch(float limit)const{
        float size=std::min(limit,laneEnd()-paneLeft);
        return {paneLeft+(laneEnd()-paneLeft-size)*.5f,14,size,40};
    }
    float minimum()const{return bigSur?142.f:left;}
    static constexpr float musicCenter=34.f;
    static constexpr float musicTop=musicCenter+32.f;
    static constexpr float dockHeight=66.f,dockOffset=23.f;
    // Page textures extend under the floating bars. Only fixed controls,
    // focus targets and the resting ends of a list use this safe area.
    static Rect content(Rect pane,float height,bool playing){
        float top=std::max(pane.y,musicTop);
        float bottom=std::min(pane.b(),height-(playing?dockHeight+dockOffset+7.f:12.f));
        return {pane.x,top,pane.w,std::max(0.f,bottom-top)};
    }
    static constexpr Rect lights(){return {11,musicCenter-18,75,36};}
    static constexpr Rect light(int index){
        // Commands are minimise, maximise, close. Keep their visual and
        // pointer geometry together at fractional display scales.
        return {lights().x+25*((index+1)%3),lights().y,25,lights().h};
    }
    bool wordmark()const{return width>=785;}
    bool addLabel()const{return width>=880;}
    float right()const{return width-(bigSur?16:148);}
    Rect home()const{
        if(!bigSur)return materialSearch(464);
        float start=wordmark()?231.f:minimum();
        return {start,musicCenter-19,std::min(526.f,right()-(addLabel()?226.f:124.f)-start),38};
    }
    Rect expanded(bool editing)const{
        if(!bigSur)return materialSearch(editing?640.f:548.f);
        auto base=home();
        float end=editing?right()-6:right()-112;
        float limit=editing?640.f:592.f;
        float x=std::clamp(end-limit,minimum(),base.x);
        return {x,base.y,std::min(limit,end-x),base.h};
    }
};
struct IslandPriority {
    bool editing{},notice{},loading{},track{},upcoming{},lyric{},playing{};
    IslandMode resolve()const{
        if(editing)return IslandMode::Editing;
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
    // Keep the outgoing label independent of the current lyrics vector,
    // which may be replaced asynchronously while the transition is running.
    struct Caption {
        IslandMode mode=IslandMode::Rest;
        uint64_t track{};
        Str text,sub;
    } caption,outgoing;
    float outgoingWeight{};
    double loadingSince{};
    Rect home{},shell{},bar{},art{},activeLyric{},indicator{},anchor{};
    Spring open,depth,emphasis,lighting,pointerX,pointerY,compact,change{1},yPull;
    std::array<Spring,5> rows{};
    MovingRect geometry;
    Transfer title,lyric;
    std::vector<Suggestion> suggestions;
    std::vector<Str> history;
    Str submitted,lastQuery;
    uint64_t preview{},lastTrack{};
    double announceUntil{},energyUntil{},phase{},delayedNotice{};
    float drawnWidth=0,inkFocus=0;
    int index=-1,choice=-1,renderedLine=-1;
    bool dirty=true,problem=false,rendered=false,external=false;
    bool presenting()const{return mode==IslandMode::Editing;}
};
}
