#pragma once
#include "canvas.h"
#include "audio/audio.h"

namespace pm {
enum class Act {
    None,Nav,Back,Minimize,Maximize,Close,Search,ClearSearch,Import,Files,Directory,Play,Previous,Next,Seek,Volume,Mute,
    Select,Like,More,Shuffle,Repeat,CycleTheme,Expand,Lyrics,Queue,PlayAll,Mix,Quick,Rotate,Daily,Collection,Tab,Sort,Order,Scroll,
    ShuffleAll,Jump,SaveList,CreateList,NewList,Commit,Edit,Cancel,AddTo,AddNext,Append,AddList,Remove,ConfirmRemove,Reveal,
    RemoveFromList,DeleteList,Export,RemoveQueue,Up,Down,ClearQueue,SaveQueue,OpenAlbum,OpenArtist,
    ToggleEQ,Band,Bass,Normalize,Fade,Preset,ResetEQ,Offset,FindLyrics,ImportLyrics,SeekLyric,Cache,ClearCache,
    Dynamic,Reduced,Timer,ResetTimer,Details,About,Bookmarks,Bookmark,DeleteBookmark,ShowStats,Duplicate,
    StreamPlay,Suggestion,SubmitSearch,DismissSearch,ForgetSearch,IslandLyrics,ShowUpcoming,IslandPrevious,IslandPlay,IslandNext,SearchSource,
    Field,EditTitle,EditArtist,EditAlbum,SaveEdit,Continue,ClearHistory,Rescan,Service,Copy,ClearFilter,
    Controls,CloseControls,PanelSettings,Reorder,GraphEQ,ToggleBass,ToggleFade,
    Drawer,Overview,ChooseRecent,ForgetRecent,RecentStep,GoHome,
    TunerArtist,TunerMode,BuildStation,SpeedDial,QueueSheet,QueueFilter,QueueScroll,AllPicks,SyncSources,
    Catalog,MusicFilter,MusicRow,MusicMore,MusicContinue,MusicRefresh,MusicRadio,MusicRelated,MusicOfficial,MusicShelf,MusicScroll,MusicWeb,MusicSiteOpen,MusicSiteClear,MusicWebSignIn,MusicBrowser,MusicClearConfirm,
    MusicPlay,MusicShuffle,MusicQuality,MusicAccount,AccountCancel,MusicRate,MusicPlaylist,MusicRename,MusicCommit,
    MusicAdd,MusicRemove,MusicConfirm,OnlineSuggestions,AutoplayRadio,MusicCorrection
};
using A=Act;
struct Action {
    Act type{};
    Id arg{};
    int slot=0;
    Action(Act what=Act::None,Id value=0,int index=0):type(what),arg(value),slot(index){}
    bool operator==(const Action&)const=default;
    explicit operator bool()const{return type!=A::None;}
};
enum class Tone { Glass, Surface, Filled, Accent, Track, Danger, Transport, Play, Row, Soft, Negative };
struct Part {
    Action action;
    wchar_t icon;
    View name;
    bool checked=false;
    Tone tone=Tone::Surface;
    bool caption=false;
    float weight=1;
    bool disabled=false;
    bool filled=false;
};
struct Control {
    Action action;
    Rect bounds;
    Str label;
    int key{};
    bool selected{},range{},vertical{},edit{},disabled{},connected{},dial{},hideTooltip{};
    Rect artwork{},track{};
    double value{},lo{},hi{1};
    Spring hover,press,select,color,tiltX,tiltY;
    double pulseEnd{};
    float rippleAge=2,rippleX{},rippleY{};
    unsigned frame{};
};
class UI {
    unsigned frame{};
    std::unordered_map<size_t,Control> nodes;
    int serial{};
    bool tracking{};
    Rect pressBounds{};
    float startX{},startY{};
protected:
    HWND hwnd{};
    Canvas canvas;
    Theme theme{};
    float mx=-500,my=-500,scale=1;
    bool touching=false,dirty=true,moving=false,reduce=false,keyboard=false,modal=false;
    int focus=0,hot=0,pressed=0,scope=0;
    double dt=0,clock=0,lastFrame=0,hoverStart=0,inputStamp=0;
    Rect hitClip;
    float offsetX=0,offsetY=0;
    Rect screen(Rect r)const{return r.move(offsetX,offsetY);}
    void translate(float x=0,float y=0){offsetX=x;offsetY=y;canvas.translate(x,y);}
    std::vector<Control*> visible;
    std::vector<Control*> accessible;
    void request(){dirty=true;}
    bool tick(Spring& s,Token t=spatial,double eps=.00015){
        bool alive=s.step(dt,t,reduce,eps);moving|=alive;return alive;
    }
    Control& node(Action action,Rect bounds,View name,bool selected=false);
    void followPointer(Control&,Rect);
    void titleLine(Control&,View,Rect,float font,Color,int weight);
    void toggle(Rect r,Control& n);
    void connected(Rect r,std::span<const Part> parts,bool vertical=false,float size=14);
    void connected(Rect r,std::initializer_list<Part> parts,bool vertical=false,float size=14){
        connected(r,std::span<const Part>{parts.begin(),parts.size()},vertical,size);
    }
    void state(Control&,Rect,float radius,Color color,bool overlay=true);
    Control& button(Action action,Rect rect,wchar_t glyph,View name,Color bg,Color ink,float size=23,float radius=99,bool filled=false,bool selected=false);
    void pill(Action,Rect,wchar_t,View,Color,Color,bool selected=false,float font=14);
    void slider(Action,Rect,View,float value,float low,float high,Color color,Color rest,bool vertical=false);
    void paintStart();
    void paintEnd();
    void blockBelow();
    Control* at(float x,float y);
    Control* byKey(int key);
    void pointer(int message,float x,float y);
    void cycleFocus(bool reverse);
    void activate(Control* node);
    virtual void dragThumb(int,float)=0;
    virtual void action(Action)=0;
    virtual void adjust(Action,double,bool)=0;
    virtual void context(Action){}
    virtual void lostFocus(){}
public:
    virtual ~UI()=default;
    HWND window()const{return hwnd;}
    auto& controls() const{return accessible;}
    int focused()const{return focus;}
    Control* find(int key){return byKey(key);}
    void invoke(int key){activate(byKey(key));request();}
    void focusControl(int key){focus=key;keyboard=true;request();}
    void setValue(int key,double value){if(auto n=byKey(key);n&&n->range)adjust(n->action,std::clamp(value,n->lo,n->hi),true);}
};
}
