#pragma once
#include "canvas.h"
#include "ui/sur.h"
#include "season.h"
#include "ui/flow.h"
#include "ui/dimming_motion.h"
#include "groups.h"
#include "audio/audio.h"

namespace pm {
namespace taskbar { struct Flight; }
namespace plugins::views { class Document; struct Element; }
enum class Act {
    None,Nav,Back,Minimize,Maximize,Close,Search,ClearSearch,Import,Files,Directory,Play,Previous,Next,Seek,Volume,Mute,
    Select,Like,More,Shuffle,Repeat,CycleTheme,Expand,Lyrics,Queue,PlayAll,Mix,Quick,Rotate,Daily,Collection,Tab,Sort,Order,Scroll,
    ShuffleAll,QueueArtist,Jump,SaveList,CreateList,NewList,Commit,Edit,Cancel,AddTo,AddNext,Append,AddList,Remove,ConfirmRemove,Reveal,
    RemoveFromList,DeleteList,Export,RemoveQueue,Up,Down,ClearQueue,SaveQueue,OpenAlbum,OpenArtist,ChooseArtist,
    ToggleEQ,Band,Normalize,Preset,Offset,FindLyrics,ImportLyrics,SeekLyric,Cache,ClearCache,GlassDim,
    Dynamic,Reduced,Timer,ResetTimer,Details,SettingsSection,Bookmarks,Bookmark,DeleteBookmark,ShowStats,Duplicate,
    StreamPlay,Suggestion,SubmitSearch,DismissSearch,ForgetSearch,IslandLyrics,ShowUpcoming,IslandPrevious,IslandPlay,IslandNext,IslandClose,IslandFull,SearchSource,
    Field,EditTitle,EditArtist,EditAlbum,SaveEdit,Continue,ClearHistory,Rescan,Service,Copy,ClearFilter,
    Controls,CloseControls,PanelSettings,Reorder,GraphEQ,StudioScope,StudioReset,StudioUndo,StudioPreset,
    Drawer,Overview,ChooseRecent,ForgetRecent,RecentStep,GoHome,Peek,
    TunerArtist,TunerMode,BuildStation,SpeedDial,QueueSheet,QueueFilter,QueueScroll,AllPicks,SyncSources,
    CoverTap,Fullscreen,MotionTools,MotionStyle,MotionFont,CaptionLanguage,MotionGroup,MotionPart,MotionPage,MotionReset,PlainLine,LyricCredit,
    VersionAction,MixEdit,MixValue,Enhance,Deck,DeckValue,DeckKeys,MixSection,MixCover,Compare,CompactHome,SaveSearches,Shortcuts,Text,Listen,FindRecording,
    OsuLibrary,OsuRefresh,OsuSong,OsuNext,OsuFilter,OsuRange,Pulse,PulseStart,PulseClose,PulseClear,
    Notices,Project,Devices,
    Catalog,MusicFilter,SearchExpand,MusicRow,MusicMore,MusicContinue,MusicRefresh,MusicRadio,MusicRelated,MusicCopyLink,MusicShelf,MusicScroll,MusicWeb,MusicSiteOpen,MusicSiteClear,MusicWebSignIn,MusicBrowser,MusicClearConfirm,
    MusicPlay,MusicShuffle,MusicQuality,MusicAccount,AccountCancel,MusicRate,MusicPlaylist,MusicRename,MusicCommit,
    MusicAdd,MusicRemove,MusicConfirm,OnlineSuggestions,AutoplayRadio,MusicCorrection,LibrarySource,
    LyricSettings,LyricTheme,PanelLyrics,DeckLibrary,VideoMode,
    LyricSources,LyricScope,PickLyrics,LyricApi,SaveLyricApi,QueueSwipe,
    ResetProfile,AcknowledgeReset,ConfirmReset,AutoUpdate,CheckUpdate,StartInTray,CloseToTray,PlayOnStartup,Setup,GlassEnabled,ManageFolders,ForgetFolderSongs,ConfirmFolder,TaskbarPlayer,Vocal,
#if YADA_NEW_YEAR
    YearPlay,YearList,YearSong,YearFind,YearWelcome,
#if YADA_FULL
    YearPreview,
#endif
#endif
    InterfaceStyle,UpdateReady,RestartUpdate,Plugin,NativeAccessory,AppleLyricSize,LyricSection,
    MiniPlayer,QueueLocate,QueueTab,QueueReplay,QueueFind,QueueRaise,QueueDrop,ArtistRecord,Spotify,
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
enum class Tone { Glass, Surface, Filled, Accent, Track, Danger, Transport, Play, Row, Soft, Negative, Role };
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
    View compactName{}; // Optional narrow caption. Keep name for accessibility and tooltips.
    float offsetY{};
    float emphasis{}; // Fraction of the expanded playback layout.
};
struct Control {
    Action action;
    Rect bounds,unclipped;
    float zoom=1,sliderScale=0;
    Str label,status;
    int key{};
    bool selected{},range{},vertical{},edit{},disabled{},connected{},dial{},hideTooltip{},compactCaption{};
    Rect artwork{},track{},caption{};
    float captionSize{};
    int captionWeight{};
    double value{},lo{},hi{1};
    Spring hover,press,select,color,shape,tiltX,tiltY;
    double pulseEnd{};
    float iconAge=1;
    float rippleAge=2,rippleX{},rippleY{};
    unsigned frame{};
};
class UI {
    friend class App; // The shared player can be rendered into a second UI surface.
    unsigned frame{};
    std::unordered_map<size_t,Control> nodes;
    int serial{};
    bool tracking{};
    Rect pressBounds{},pressTrack{};
    float pressInset{};
    float startX{},startY{};
protected:
    std::shared_ptr<plugins::views::Document> nativeUI;
    void nativeNode(const Control&);
    bool nativeFace(Control&,Rect,wchar_t,Color,Color,bool caption=false,float font=14);
    DimmingMotion dimming;
    std::unordered_map<int,DimmingMotion> sliderMotions;
    bool liquidSliders()const{return canvas.bigSur&&!canvas.solidMaterials;}
    DimmingMotion& sliderMotion(const Control& n){
        return n.action.type==A::GlassDim?dimming:sliderMotions[n.key];
    }
    void glassTrack(Control&,Rect,float);
    void sliderThumb(const Control&,const DimmingMotion&);
    HWND hwnd{};
    Canvas canvas;
    Theme theme{};
    struct ThemeScope {
        Theme& target;
        Theme saved;
        explicit ThemeScope(Theme& palette):target(palette),saved(palette){}
        ThemeScope(const ThemeScope&)=delete;
        ~ThemeScope(){target=saved;}
    };
    Rect recordArea{};
    float mx=-500,my=-500,scale=1;
    bool touching=false,dirty=true,moving=false,reduce=false,keyboard=false,modal=false;
    int focus=0,hot=0,pressed=0,scope=0,invoking=0;
    int previewScope=0;
    // Only interactive items get backing cards. Titles and the gaps
    // between controls remain on clear glass, even in a child menu.
    bool previewControls=false;
    struct PreviewControls {
        UI& ui;
        bool previous;
        explicit PreviewControls(UI& owner,bool enabled=true):ui(owner),previous(owner.previewControls){
            ui.previewControls=enabled;
        }
        PreviewControls(const PreviewControls&)=delete;
        ~PreviewControls(){ui.previewControls=previous;}
    };
    double dt=0,clock=0,lastFrame=0,hoverStart=0,inputStamp=0;
    Rect hitClip;
    float motionTop=-1;
    float offsetX=0,offsetY=0;
    flow::Pose pose;
    Rect screen(Rect r)const{return pose.map(r);}
    void place(flow::Pose p){
        pose=p;canvas.translate(p.dx,p.dy,p.scale);
    }
    void translate(float x=0,float y=0){offsetX=x;offsetY=y;place({x,y});}
    struct ItemScope {
        UI& ui;
        flow::Pose prior;
        ItemScope(UI& owner,flow::Pose next):ui(owner),prior(owner.pose){
            if(next.scale!=prior.scale||next.dx!=prior.dx||next.dy!=prior.dy)ui.place(next);
            else ui.pose=next;
        }
        ItemScope(const ItemScope&)=delete;
        ~ItemScope(){
            if(prior.scale!=ui.pose.scale||prior.dx!=ui.pose.dx||prior.dy!=ui.pose.dy)ui.place(prior);
            else ui.pose=prior;
        }
    };
    [[nodiscard]] ItemScope motion(Rect r,float progress=1,float order=0,
                                   flow::Axis axis=flow::Axis::Y,bool fixed=false){
        auto viewport=hitClip;
        if(axis==flow::Axis::Y&&motionTop>=0&&viewport.y>motionTop){
            viewport.h+=viewport.y-motionTop;
            viewport.y=motionTop;
        }
        auto step=reduce||fixed?flow::Pose{}:flow::item(r,pose.inverse(viewport),axis,progress,order);
        return {*this,pose.then(step)};
    }
    std::vector<Control*> visible;
    std::vector<Control*> accessible;
    // A level change can reuse the last composed frame with just its
    // fader omitted. Any other invalidation requires a new background.
    struct Fader {
        enum Kind { None,Cover,Panel,Recessed } kind{};
        Rect track{};
        float opacity{},emphasis{};
        bool recording{},onlyLevel{},animating{};
        double stamp{};
        int key{};
    } fader;
    void drawFader(const Fader&,float level);
    // Unlike dirty, the revision survives a main-window paint and also
    // advances when the main window is hidden in the tray.
    uint64_t invalidation{};
    void request(){++invalidation;dirty=true;fader.onlyLevel=false;}
    void requestLevel(){++invalidation;if(!dirty)fader.onlyLevel=true;dirty=true;}
    bool tick(Spring& s,Token t=spatial,double eps=.00015){
        bool alive=s.step(dt,t,reduce,eps);moving|=alive;return alive;
    }
    Control& node(Action action,Rect bounds,View name,bool selected=false);
    void followPointer(Control&,Rect);
    void titleLine(Control&,View,Rect,float font,Color,int weight,int face=0);
    void toggle(Rect r,Control& n);
    void groupCell(Rect,groups::Ends,Color,Control* control=nullptr,Color ink={},bool vertical=true);
    void groupTile(Rect,groups::Corners,Color,Control&,Color ink);
    template<class Fn>
    void groupClip(Rect b,groups::Corners corners,Fn&& draw,const Control* control=nullptr){
        if(canvas.bigSur){
            canvas.mask(b,sur::tileRadius(b));
            draw();
            canvas.unmask();
            return;
        }
        if(control&&!control->connected&&!control->disabled)
            corners=groups::morphCorners(corners,b.w,b.h,control->shape.unit());
        auto [top,bottom]=corners;
        auto emit=[&](groups::Ends ends,float clipTop,float clipH){
            if(ends.leading==ends.trailing){
                canvas.mask(b,ends.leading);
                draw();
                canvas.unmask();
                return;
            }
            for(bool leading:{true,false}){
                canvas.clip({leading?b.x-4:b.cx(),clipTop,b.w*.5f+4,clipH});
                canvas.mask(b,leading?ends.leading:ends.trailing);
                draw();
                canvas.unmask();
                canvas.unclip();
            }
        };
        if(top.leading==bottom.leading&&top.trailing==bottom.trailing){
            emit(top,b.y-4,b.h+8);
            return;
        }
        for(bool upper:{true,false}){
            float ct=upper?b.y-4:b.cy(),ch=b.h*.5f+4;
            canvas.clip({b.x-4,ct,b.w+8,ch});
            emit(upper?top:bottom,ct,ch);
            canvas.unclip();
        }
    }
    void connected(Rect r,std::span<const Part> parts,bool vertical=false,float size=14,float opening=1,taskbar::Flight* flight=nullptr);
    void connected(Rect r,std::initializer_list<Part> parts,bool vertical=false,float size=14,float opening=1){
        connected(r,std::span<const Part>{parts.begin(),parts.size()},vertical,size,opening);
    }
    void focusLayer(Rect bounds,float radius,Color ink,float width=2,float inset=0);
    void animatedIcon(const Control&,wchar_t,Rect,float,Color,bool filled=false);
    void state(Control&,Rect,float radius,Color color,bool overlay=true);
    Color previewFill(Color color)const{
        color.a=std::min(color.a,.73f);
        return color;
    }
    Control& button(Action action,Rect rect,wchar_t glyph,View name,Color bg,Color ink,float size=23,float radius=99,bool filled=false,bool selected=false);
    void pill(Action,Rect,wchar_t,View,Color,Color,bool selected=false,float font=14);
    void slider(Action,Rect,View,float value,float low,float high,Color color,Color rest,bool vertical=false);
    void paintStart();
    void exchangeControls(UI& other)noexcept;
    virtual bool acceptsFocus()const{return true;}
    void retain(Control& n){n.frame=frame;visible.push_back(&n);}
    void paintEnd();
    void blockBelow();
    Control* at(float x,float y);
    Control* byKey(int key);
    void pointer(int message,float x,float y);
    void cycleFocus(bool reverse,Act only=A::None);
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
