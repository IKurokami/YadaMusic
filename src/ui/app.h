#pragma once
#include "ui/ui.h"
#include "ui/identity.h"
#include "ui/gesture.h"
#include "ui/rail.h"
#include "ui/row_motion.h"
#include "ui/native_edit.h"
#include "ui/search_index.h"
#include "ui/search_title.h"
#include "choreography.h"
#include "overview.h"
#include "scroll.h"
#include "art.h"
#include "lan/room.h"
#include "online.h"
#if YADA_LYRIC_EFFECTS
#include "kinetic/renderer.h"
#endif
#include "rhythm/session.h"
#include "rhythm/clock.h"
#include "models/playback_queue.h"
#include "models/room_queue.h"
#include "models/playback_recovery.h"
#include "innertube/youtube.h"
#include <random>

namespace pm {
enum class Page { Home,Library,Liked,Playlists,History,Equalizer,Settings,Lyrics,Queue,Search,Collection,Daily,Stats,Bookmarks,Tuner,Duplicates,Music,Accounts,Remix };
constexpr std::optional<yt::Page> accountSection(Page page){
    if(page==Page::Liked)return yt::Page::Likes;
    if(page==Page::Playlists)return yt::Page::MyPlaylists;
    return {};
}
enum class Dialog {None,VersionName,VersionUpdate,VersionsMenu,Add,More,AddTo,Artists,NewList,Remove,DeleteList,Details,Timer,Sort,Theme,About,Edit,ConfirmClear,Source,OnlineList,OnlineRemove,SignOut,Shortcuts,Together};
enum class Tab {Songs,Albums,Artists,Folders,Genres};
struct Group {Str title;Ids ids;};
struct Carousel {
    ScrollMotion offset;
    Rect bounds{};
    float stride=1;
    int columns=1;
    double snapAt=0;
    void configure(float width,int count,bool reduce);
    void step(int delta);
    void snap(double delay=0);
    bool advance(double time);
};
View catalogKind(yt::Kind);
struct CatalogPage {
    struct Line {float y;size_t index;bool header;};
    std::vector<Line> lines;
    std::vector<Carousel> shelves;
    SearchIndex search;
    std::array<Spring,SearchIndex::Count> disclosures{};
    Spring playlistTypes;
    float height{};
    void index();
    yt::Query query;
    yt::Result result;
    std::unordered_set<Str> completed;
    Str error;
    bool busy{},received{},local{},hasTracks{};
    double scroll{};
    Id addSong{};
};
struct Destination {
    Page page;Tab tab;Str title;Ids members;bool playlist=false;
    std::shared_ptr<CatalogPage> music;
    double scrollY{},quickX{};
    bool viaPanel=false;
    ComPtr<ID2D1Bitmap1> preview;
};
struct Config {
    Paths paths;
    fs::path root,previousLibrary,snapshot,report;
    int width=1330,height=858,dpi=0;
    bool hidden=false,autoplay=false,muted=false,dark=false,light=false;
    double seconds=0;
    Page page=Page::Home;
    yt::Page section=yt::Page::Explore;
    bool exercise=false,focusSearch=false,controls=false,drawer=false,overview=false;
    bool preview=false,fullPlayer=false,showQueue=false,coverLyrics=false,listen=false;
    int motionStyle=-1,motionGroup=-1;
    float previewScroll{};
    Str searchText;
    int startTrack=-1,hoverX=-1,hoverY=-1;
    double startPosition=0;
};
struct Metrics {
    double hz=0,start=now(),interactive{},first{},meaningful{};
    double playable{},playIntent{},graphics{},accelerated{},resume{},indexed{};
    std::vector<double> intervals,inputs,draws;
    unsigned presents{};
    void write(const fs::path&,const Audio&,bool,double,const yt::Statistics&);
};
class MusicSite;
struct MediaKeys;
struct Accessibility;
// A page's view state can be exchanged as a unit while painting a neighbour
// on the navigation rail. The player, history and account stay with the app.
struct PageContent {
    Destination dest{Page::Home,Tab::Songs,{},{},false};
    Ids items,quick,daily,speedDial;
    // Per page so painting an adjacent rail destination cannot redirect
    // a transfer on the active page.
    struct RankedCard {int slot=-1;MovingRect position;};
    std::unordered_map<Id,RankedCard> pickCards,dialCards;
    std::vector<Group> groups;
    double collectionSeconds=0;
    Carousel picks;
    ScrollMotion scroll;
    Rect thumbRect{},scrollTrack{},scroller{};
    float maxScroll=0,contentBottom=0;
    bool canScroll=false;
    Spring nav{1},tabArrival{1},arrival{1};
    float pageEntry=0;
    struct Placeholder {
        enum Kind {Card,Row,Promo,Mood,Heading} kind{};
        Rect surface{},photo{},title{},byline{};
    };
    struct Loading {
        std::vector<Placeholder> shapes;
        size_t firstRow=0,firstControl=0;
        double sample=0;
        float progress=1;
        bool waiting=false,home=false,layer=false;
    } loading;
};
class App final:public UI,private PageContent {
    static constexpr UINT dispatchMessage=WM_APP+1;
    static constexpr UINT mediaMessage=WM_APP+2;
    Config cfg;
    Metrics metrics;
    std::jthread graphics;
    void resetGraphics(ComPtr<ID3D11Device> readyDevice={});
    std::unique_ptr<MediaKeys> media;
    std::unique_ptr<MusicSite> site;
    MusicSite& musicSite();
    enum class WebState {Closed,Opening,Ready,Failed} webState=WebState::Closed;
    Str websiteError;
    bool confirmSiteClear=false;
    std::unique_ptr<Accessibility> automation;
    Store store;
    Worker files,pictures,network;
    std::unique_ptr<yt::YouTubeMusic> provider;
    Worker catalogWorker,suggestionWorker,lyricWorker,accountWorker,radioWorker;
    std::array<Worker,3> artworkWorkers;
    std::stop_source pageRequest,suggestionRequest,lyricRequest,accountRequest;
    std::stop_source radioRequest,primeRequest;
    std::optional<yt::Query> radio;
    bool extendingRadio{},autoplayRadio=true,automaticQueue{};
    std::vector<yt::RadioChip> radioChips;
    Id filterSeed{};
    bool fetchingChips{};
    void offerRadio();
    int tuning=-1;
    struct UpNext {
        Spring lift;
        ScrollMotion list,filters;
        Rect handle{},rows{},chips{};
        float travel=1;
        bool open{},recenter{};
    } upNext;
    Spring volumeWidth,volumeFill;
    void coverGlass(Rect cover,float radius,float open,bool onStage=false,float visibility=1);
    void toggleUpNext(bool show);
    void queueSheet(Rect area,size_t firstControl);
    float queueFilters(float x,float y,float w);
    yt::Suggestions remoteSuggestions;
    yt::Status account;
    yt::Quality quality=yt::Quality::Automatic;
    std::unordered_map<Id,ResolveStream> locations;
    std::unordered_set<Id> musicRecords,dirtyMusic;
    bool accountBusy{},recordPlay{},onlineSuggestions=true;
    bool compactHome{},saveSearches=true;
    double searchMs{};
    Str playbackProblem;
    PlaybackRecovery recovery;
    static constexpr UINT_PTR recoveryTimer=16;
    void cancelRecovery();
    void playbackFailed(HRESULT error);
    void recoverPlayback();
    void reportPlaybackError();
    yt::Command pendingCommand{};
    void openMusic(yt::Query,Id addSong=0);
    void loadMusic(bool append=false,bool refresh=false);
    float librarySources(float x,float y,float w);
    void musicView();
    void accounts();
    void profileAvatar(Rect,View picture,View name);
    void musicTools(Rect,Tone,bool busy);
    void accountAction(yt::Command);
    void suggestMusic();
    void musicAction(Action);
    void musicCover(Id,View,Rect,float,bool,bool browse=false);
    void queueMusicCover(Id,View,int size,bool full,bool browse=false);
    enum class StartMode { Single, All, Shuffle };
    void playMusic(size_t index,StartMode mode=StartMode::Single,bool toggle=true);
    void cancelRadio();
    void extendRadio(int chip=-1,bool fresh=false);
    Id rememberMusic(const yt::Entry&);
    std::vector<Track> musicUpdates(const Ids&);
    void pruneMusic();
    Source playSource(const Track&);
    void markPlayed();
    void openOfficial(const yt::Entry&);
    void lookupMusicLyrics(const Track&);
    std::mutex mailbox;
    std::deque<Call> ready;
    std::atomic<bool> closing{};
    bool initialized=false,loaded=false,libraryDirty=true;
    bool restored{},playPending{},resumeHandled{},playedEarly{},endedEarly{};
    double lastInteraction{};
    unsigned primedGeneration{};
    static constexpr UINT_PTR primeTimer=18;
    void prepareResume();
    void releasePrime();
    bool dark=false,dynamic=true,systemReduced=false,userReduced=false,muted=false;
    int themeMode=0,cacheMb=64,preset=0;
    float volume=.68f;
    PlaybackQueue playback;
    std::vector<int> savedQueueSlots;
    Settings settings;
    std::unique_ptr<Audio> audio;
    Effects fx;
    Versions versions;
    std::unordered_map<Id,RemixChoice> drafts;
    std::optional<Version> deletedMix;
    Version editingMix;
    VersionOp editingOp{};
    Id editingToken{};
    Str editingSong;
    bool writingMix{};
    RemixSnapshot initialMix(Id);
    void leaveMix();
    void versionAction(Action);
    void writeVersion(VersionOp,Version);
    RemixSnapshot mixState;
    double mediaRate=1;
    Id mixToken{};
    std::optional<RemixChoice> mixUndo;
    Carousel presetsRow;
    float remixLevel{};
    bool advancedMix{};
    struct CoverDrag {
        bool held{},changed{};
        float x{},y{},w{},h{};
        RemixSnapshot before;
    } mixDrag;
    void cancelMixDrag();
    bool remixPointer(UINT,float,float);
    void remixPanel();
    void remixAction(Action);
    void compareMix(bool);
    void publishMix();
    Str mixTitle()const;
    std::unordered_map<Id,Track> tracks;
    std::unordered_map<Id,uint32_t> seeds;
    std::unordered_set<size_t> pending,noArt;
    std::unordered_map<size_t,double> artArrival;
    void loadingFrame();
    void beginResults();
    void endResults();
    float loadingShelf(float x,float y,float w,bool picks);
    float loadingMixes(float x,float y,float w);
    float loadingResults(float x,float y,float w);
    void placeholder(Placeholder);
    void paintPlaceholder(const Placeholder&,size_t order,float settle=0,Id image=0);
    void loadingArt(Rect,float radius,size_t key,float alpha=1);
    Ids all;
    unsigned long long statPlays=0;
    size_t statLikes=0,statSongs=0;
    std::array<Spring,3> statReveal;
    std::map<Id,std::vector<double>> marks;
    Lists lists;
    Id current=0,chosen=0;
    ArtistCredits artistChoices;
    Id flying=0;
    std::mt19937 rng{unsigned(GetTickCount64())};
    std::vector<Destination> backstack;
    struct DialogLayer {
        Dialog kind;
        Rect source;
        int anchor;
        bool keyboard;
        Action subject;
        Spring reveal;
        ScrollMotion scroll;
    };
    // Layers above the active depth are folding back into their triggers.
    std::vector<DialogLayer> dialogs;
    size_t dialogDepth{};
    Dialog dialog()const{return dialogDepth?dialogs[dialogDepth-1].kind:Dialog::None;}
    bool roomInFlight()const{
        return !dialogs.empty()&&dialogs.front().kind==Dialog::Together&&dialogs.front().reveal.unit()>.001f;
    }
    // A control's UI key expires when a covered player stops painting.
    // Keep the actual entry point for the entire life of the room view.
    enum class RoomEntry:int { Rail,Player,Queue,Lyrics };
    bool launchingFrom(RoomEntry entry)const{
        return roomInFlight()&&dialogs.front().subject.slot==int(entry);
    }
    ScrollMotion& menuScroll(){return dialogs[dialogDepth-1].scroll;}
    struct Together {
        enum Op:Id { Open,Return,Create,Join,Copy,Stop,Refresh,Choose,Share,Previous,Toggle,Next,Jump,
                      Library,Queue,Members,Upcoming,PeoplePage,NetworksPage,NearbyPage,JoinNearby,Manual,Visible,
                      Avatar,Photo,RemovePhoto,UseProfile,Shape,Manage,Permission,Inbox,Compose,Search,Local,
                      Likes,Pick,Accept,AcceptNext,Reject,Withdraw,Vote,ClosePicker,BackToList,Allow,Decline,
                      Place,History,PlayNext,Remove,MoveDown,Remix,Equalizer,Catalog,Approval,SortVotes,Lyrics,
                      RequestDetail,AcceptEnd,AcceptNow };
        std::unique_ptr<lan::Room> room;
        lan::Status status;
        std::vector<lan::Network> networks;
        std::shared_ptr<lan::Discovery> discovery;
        unsigned scanEpoch{};
        bool scanning{};
        std::vector<lan::Nearby> nearby;
        Str name,invite,error;
        int network{},peoplePage{},networkPage{},nearbyPage{};
        bool hosting{},shared=true,upcoming{},manual{},discoverable=true,sortVotes=true;
        bool enteredFullscreen{};
        // Reuse the static pixels only. Playback, artwork, participants
        // and controls remain live and keep their own independent springs.
        Canvas::Pane wallpaper;
        Canvas::Layer glass,foreground;
        int prepared{};
        Id wallId{};
        unsigned wallSeed{};
        int wallQuality{},wallBlur{};
        bool wallDark{},solid{},frozenPlayer{};
        void discardSurfaces(){wallpaper={};glass={};foreground={};prepared=0;frozenPlayer=false;}
        // Suspend local playback only after the host actually accepts us.
        // The ordinary player, queue, lyrics and mix views stay mounted.
        struct Suspended {
            PlaybackQueue playback;
            Id current{};
            double position{},length{};
            bool playing{};
            RemixSnapshot mix;
            std::optional<RemixChoice> undo;
            Effects fx;
            int preset{};
            std::optional<yt::Query> radio;
            std::vector<yt::RadioChip> chips;
            bool automatic{};
            Id seed{};
        };
        std::optional<Suspended> saved;
        RoomQueue ledger;
        std::shared_ptr<const lan::Queue> published;
        std::unordered_set<Id> temporary;
        std::unordered_map<Id,unsigned> keys;
        std::unordered_map<unsigned,Id> downloading;
        std::unordered_set<unsigned> decoding;
        unsigned session{},currentKey{},compareOwner{};
        Id requestedFilters{};
        Str actor;
        std::vector<Str> activity;
        double soundUntil{},lastFrame{},searchAt{};
        bool sendFx{},sendRemix{},localCompare{};
        lan::Photo photo;
        bool choosingPhoto{},avatarOpen{};
        Rect avatarBox{};
        unsigned shape{},priorShape{},photoMode{};
        bool editedName{};
        Str profileKey,profilePicture,term,feedback;
        bool busy{},discoveryAvailable{};
        unsigned selected{},photoEpoch{},requestDetail{};
        enum class Panel { Queue,Requests,Picker,Activity } panel{};
        lan::Placement placement{};
        struct Choice { Id local{};yt::Entry track; };
        std::vector<Choice> choices;
        std::stop_source lookup,artRequest;
        double copied{},feedbackUntil{};
        struct Presence { lan::Member person; Spring slot,appear; bool fromKnock{}; float startY{}; };
        std::vector<Presence> presence;
        enum class Morph { None, Create, Join, Live, Leave } roomMorph{};
        Rect actionOrigin{},subtitleOrigin{},knockOrigin{},lastCreateRect{},lastJoinRect{},lastSubtitleRect{};
        Rect lastStopRect{},lastKnockRect{},lastBeaconRect{};
        lan::Member lastKnock{};
        unsigned admittedId{};
        size_t lastPeopleCount{};
        Spring tab{1},detail{1},arrival{1},queueSlide{1},badge{1},color{1},sleeve{1};
        Spring avatar,shapeMotion{1},playShape,nearbyMotion{1},connection{1};
        Spring knockReveal{0},countPulse{1},livePill{0};
        std::array<float,AudioScope::bandCount> spec{},specPeak{};
        float bassEnv{},midEnv{},highEnv{},energyEnv{},wavePhase{};
        Theme palette{},before{};
        bool paletteReady{},paletteDark{};
        unsigned paletteSeed{};
        int firstRow{};
        lan::Song lastSong,priorSong;
        Id priorCover{},rendered{};
        RowMotion rows;
        Ids visibleKeys;
        unsigned lastReceipt{};
        bool guest()const{return saved.has_value();}
    } together;
    static constexpr UINT_PTR roomTimer=47;
    void roomAction(Action);
    void roomTick();
    void leaveRoom();
    void roomCommand(lan::Command);
    void roomPanel(DialogLayer&,bool active);
    void roomLobby(Rect,float s,float open,bool active);
    void roomList(DialogLayer&,Rect,float s,float open,bool active,bool narrow);
    void roomPlayer(Rect,float s,float open);
    void roomField(Rect,int index,View hint,float s,bool active);
    void avatarPanel(float s);
    void roomArtwork();
    bool requestRoomArt(Id,bool full);
    void roomVisuals();
    void roomProfile(bool restore=false);
    void saveRoomProfile(bool writePhoto=false);
    void roomNotice(Str);
    void roomPage(Together::Panel);
    void roomLookup(Together::Op,bool incremental=false);
    bool queueRequest(const lan::Suggestion&,std::optional<lan::Placement> overridePlacement={});
    void roomRequestDetail(const lan::Suggestion&,Rect,float s);
    void requestAction(Action);
    bool backInRoom();
    void pickRoomPhoto();
    void drawRoomPhoto(const lan::Photo&,Rect,unsigned,View,float progress=1);
    void scanRooms(bool refresh=false);
    lan::Music roomMusic();
    lan::Sound roomSound()const;
    void applyRoomSound(const lan::Sound&,bool eq,bool remix);
    void followRoom(const lan::Status&);
    void restoreLocalPlayer();
    void removeLocalInRoom(Id);
    void findRoomRecording(Id,View prompt=L"Choose the recording to save on this device");
    void roomActivity(Str);
    Str roomActor()const;
    Str roomCredit(size_t index,View artist,bool detail=true)const;
    void noteQueueEdit(int from,int to);
    void processRoomEdit(const lan::Edit&);
    bool sendRoomEdit(lan::Change,size_t index=SIZE_MAX,size_t target=SIZE_MAX,double at=0);
    bool suggestTrack(Id,lan::Placement);
    bool suggestCollection(Ids,bool shuffle);
    void queueCollection(const lan::Collection&);
    bool addRoomSong(Id,lan::Placement,View actor);
    void removeQueued(size_t);
    void clearQueued();
    bool changeRoomQueue(size_t,size_t);
    void roomDestination(Page);
    void roomBadge(Rect,RoomEntry);
    void roomCounter(Rect,const Theme&,float);
    void roomMark(Rect,Color,float);
    void myRoomPhoto(Rect);
    // Pointer dwell may already belong to the next item while the previous
    // preview is animating out. Their lifetimes are independent.
    struct Dwell {
        int key{};
        float x{},y{};
        double due{};
        bool hold{};
    } dwell;
    struct Preview {
        int key{};
        float x{},y{};
        double leave{};
        bool held{},moved{},round{},mosaic{},coverStage{},tray{},retarget{},removed{},cached{};
        std::array<Part,3> choices{};
        int count{};
        View primary{};
        Action command(A type)const{return {A::Peek,Id(key),int(type)};}
        Spring open;
        Rect source{},hero{},menu{},image{};
        float imageRadius{};
        Control origin;
        SearchTitle heading{};
        float headingWidth{},headingRoom{},headingStretch=1;
        bool contains(float a,float b,float pad=0)const{
            return hero.inset(-pad).has(a,b)||(menu.w>0&&menu.inset(-pad).has(a,b));
        }
        Action action;
        Id id{};
        yt::Entry entry;
        Str name,by,detail;
        Ids covers;
        bool shown()const{return open.goal>0;}
    } peek;
    // Keep layout and artwork metrics live, but paint one instance of the
    // lifted item. Nested buttons belong to the compact presentation only.
    struct LiftOrigin {
        App* app{};
        size_t count{};
        bool clipped{},masked{};
        LiftOrigin(App&,Control&);
        LiftOrigin(const LiftOrigin&)=delete;
        ~LiftOrigin();
    };
    bool previewHold(UINT message,float x,float y);
    void previewMotion();
    void previewPointer(float x,float y,bool contact=false);
    void previewTimer();
    void closePreview(bool immediate=false);
    void previewAction(Action);
    void previewChoices(Preview&);
    void previewArtwork(Control&,Rect,float radius);
    void previewActions(Rect,bool vertical,float progress);
    void previewDock(Rect window,float progress);
    void drawPreview();
    Str loadError;
    Page beforeLyrics=Page::Home;
    bool pendingList=false;
    bool searchFocus=false,typing=false,selectText=false,expanded=false,mini=false;
    bool immersive=false;
    WINDOWPLACEMENT beforeFull{sizeof(WINDOWPLACEMENT)};
    LONG_PTR beforeStyle{};
    void fullscreen(bool enable);
    Str query,input,toast,filter,title,artist,album;
    Island island;
    NativeEdit editor;
    void refreshSuggestions();
    void islandMotion();
    void drawIsland();
    void islandOverlay();
    void submitSearch(Str value,Rect origin={});
    void dismissSearch();
    void revealSearch();
    float searchHeading(bool local=false);
    float searchResults(float x,float y,float w);
    float searchGroup(size_t group,float x,float y,float w);
    void searchHero(Rect,size_t index,bool local,groups::Corners corners={{28,28},{28,28}});
    void searchTrack(Rect,size_t index,int rank,groups::Ends outline);
    void searchTile(Rect,size_t index,groups::Corners corners={{22,22},{22,22}});
    void searchLibrary();
    void islandPointer(float,float,bool leaving=false);
    void chooseSuggestion(size_t);
    void setFlight(Id,Rect);
    void advanceFlight();
    MovingRect artTransfer;
    Spring artArc;
    std::array<Spring,10> arrivals{};
    Spring rhythm;
    enum class Phase {Off,Setup,CountIn,Running,Paused,Results};
    struct Pulse {
        Phase phase=Phase::Off;
        bool active()const{return phase!=Phase::Off;}
        bool live()const{return phase==Phase::CountIn||phase==Phase::Running;}
        Worker worker;
        std::stop_source request;
        Id track{},recording{};
        bool resumeMusic{},analyzing{},prepared{};
        int progress{},offset{},tab{},dim=58;
        size_t coverKey{};
        uint32_t paletteSeed{};
        bool night{};
        Theme colors;
        Spring reveal,page,shade,art;
        Str error;
        double countdown{},resumeAfter{},queueEmpty{};
        bool synced{},backdrop{},sounds=true;
        pm::rhythm::PlayClock timeline;
        struct Trace {pm::rhythm::Point p;double time;};
        std::array<Trace,16> trace{};
        size_t traces{};
        pm::rhythm::Analysis analysis;
        pm::rhythm::Options options;
        pm::rhythm::Chart chart;
        pm::rhythm::Session session;
    } pulse;
    void openPulse();
    void leavePulse(bool restore=true);
    void pulseAction(Action);
    void pulseKey(UINT,bool,bool);
    void pausePulse();
    void endPulse(bool failed);
    void drawPulse();
    void pulseBackground(Rect);
    void pulseSlider(Action,Rect,View,int,Color,bool wide=false);
    void pulseDisplay(Rect);
    void pulseSummary(Rect);
    void pulseSetup(Rect);
    void pulseField(Rect,double time);
    double pulseTime(double eventWall=0);
    double pulseEventWall()const;
    Rect pulseBounds()const;
    pm::rhythm::Point pulsePointer()const;
    bool inSearch=false;
    int oldLine=-1;
    
    Rect textBox{};
    float textOffset=0;
    size_t textAnchor=0;
    bool textDragging=false,blink=true;
    void textChanged();
    void focusField(bool selectAll=false);
    bool fieldPointer(UINT,float,float);
    size_t caret=0;
    int sort=0,editIndex=0;
    bool descending=false;
    double toastUntil=0,stopAt=0,position=0,length=0,scrub=-1,lastSave=0;
    int importing=0,added=0,skipped=0;
    bool playing=false,readyToPlay=false,textWaiting=false,lookup=false,syncSources=true;
    bool coverLyrics=false,lyricsNeedLength=false;
    unsigned lyricRevision{};
    int plainLine{};
    Lyrics lyrics;
    LyricClock lyricClock;
    unsigned lastUnderrun{};
    double lyricPosition()const{return scrub>=0?scrub:lyricClock.shown;}
    double untilCrossfade()const{return (length-position)/(together.guest()?together.status.music.rate:audio->playbackRate.load())-fx.fade;}
    struct LyricStage {
        Spring reveal,ratio{1},panel,controls{1};
        bool wasExpanded{},wasImmersive{};
        double awakeUntil{};
        bool tools{},refocus=true;
        Rect list{},options{};
        ScrollMotion scroll;
#if YADA_LYRIC_EFFECTS
        int group=0;
        kinetic::Style style=kinetic::Auto;
        kinetic::Pins pins{};
        kinetic::Arrangement selected;
        kinetic::Renderer renderer;
#endif
        int font{};
        Str caption=L"auto";
        unsigned version{};
        int index=-1;
        bool wide{};
    } stage;
    void toggleCoverLyrics(bool returnToWindow=false);
    void showStageControls();
    void stageAction(Action);
    Rect stagePlacement(Rect);
    void stagePlayer(Rect r,Rect cover,float radius,size_t firstControl,Control& artwork);
    void stageDock(Rect dock);
    void stageTransport(Rect dock);
    void stageText(Rect cover,Control& artwork);
    void stageOptions(Rect);
    void lyricCredit(Rect,Align);
    int lyricIndex=-1;
    double freeScrollUntil=0;
    Theme previous{},desired{};
    uint32_t seed=0x5268bd;
    yada::Motion recordMotion;
    Spring palette{1},morph,panel{1},expand,flight{1},lyricFocus,amplitude,nowArt{1},marker;
    Spring backDrag,markerMorph,markerAngle;
    bool returningPage=false,backPreview=false,previewReady=false;
    Spring artSwipe;
    Id previousCover{};
    int trackDirection=1,tabDirection=1;
    struct Shade {
        Spring open,gear,launch;
        Rect trigger{},surface{},grip{},settings{},origin{};
        bool active=false,entering=false,returning=false;
        int triggerKey=0;
        bool visible()const{return active||open.get()>.001f;}
    } shade;
    struct RecentCard {
        int index; // -1 is the live page. Closed slots keep only their outgoing artwork.
        Spring dismiss;
        bool closed=false,follow=false;
        wchar_t icon{};
        Str title;
        ComPtr<ID2D1Bitmap1> preview;
        float gap()const{return overview::smooth((dismiss.unit()-.21f)/.79f);}
    };
    struct Navigation {
        Spring drawer,overview,offset,trail,panY,quick{1},home{1};
        Rect sheet{},grip{};
        std::vector<RecentCard> order;
        // Pointer actions keep a stable slot until the overview is rebuilt.
        // Keyboard, wheel and focus use the compact order of surviving cards.
        int rank(int i)const{
            return int(std::count_if(order.begin(),order.begin()+i,[](auto& c){return !c.closed;}));
        }
        int count()const{return rank(int(order.size()));}
        int slot(int position)const{
            for(int i=0;i<int(order.size());++i)if(!order[i].closed&&position--==0)return i;
            return -1;
        }
        bool canDismiss(int i)const{
            return i>=0&&i<int(order.size())&&!order[i].closed&&order[i].index>=0;
        }
        int sign=1;
        float stride=1;
        double snapAt=0;
        bool menu=false,recent=false,swapping=false;
        bool active()const{return menu||recent;}
        bool inOverview()const{return overview.unit()>.001f&&!order.empty();}
        static constexpr float opaqueAt=.76f;
        bool landing()const{return home.active();}
        bool covered()const{return !landing()&&inOverview()&&overview.unit()>=opaqueAt;}
        bool visible()const{return active()||drawer.unit()>.001f||overview.unit()>.001f;}
    } pages;
    bool resumePending=false,watchUnlock=false;
    float entryProgress(float order)const;
    void arriveHome();
    void toggleDrawer(bool);
    void toggleOverview(bool);
    void flickHome(double speed);
    void chooseRecent(int);
    void forgetRecent(int,double speed=0);
    void stepRecent(int);
    void quickSwitch(int direction,float start=0);
    void slidePages();
    void recentOrder();
    void navigationMotion();
    void navigationLayers();
    void drawDrawer();
    void drawOverview();
    void homeIndicator();
    void switchDestination(size_t);
    std::vector<Str> tunerArtists;
    int variety=1;
    void openTuner();
    void buildStation();
    float discoveryLinks(float x,float y,float w);
    flow::Pose rankedCard(Rect,Id,int slot,bool dial);
    float speedDialView(float x,float y,float w);
    float moodsGrid(float x,float y,float w,size_t first,size_t count);
    float releaseGrid(float x,float y,float w,size_t first,size_t count);
    void likedArtwork(Rect,float radius,float hover);
    void moodArt(Control&,Rect,View name,int variant,bool compact,float parallax=0);
    float detailHero(float x,float y,float w,View caption,View subtitle,View image);
    struct Drag {
        enum class Type {
            None,Pending,Ignore,PageScroll,MenuScroll,Carousel,Reorder,Shade,Back,Tabs,Artwork,Player,
            Rail,Drawer,Indicator,Overview,Quick,PanCards,RemoveCard,QueueSheet,QueueList,QueueChips,EffectsList
        } type=Type::None,horizontal=Type::None,vertical=Type::None;
        bool active=false,interrupted=false,shadeWasOpen=false;
        float x{},y{},lastX{},lastY{},initial{};
        DWORD started{},timestamp{};
        double velocity{};
        overview::Swipe across,lift;
        Action previous,next;
        int carousel=-1,slot=-1;
    } drag;
    struct RailMotion {
        struct Card { int slot=-1; Canvas::Pane pane; };
        std::array<Card,2> cards{};
        Spring position,lift,blend;
        int origin=-1,landing=-1;
        bool active=false,cancelled=false;
    } sidebar;
    void beginRail(int slot);
    void moveRail(float y);
    void finishRail(bool accept);
    void advanceRail();
    void composePage();
    void prepareRailPage(int slot);
    void railLayer();
    Spring pagePull,playerPull;
    ScrollMotion* gestureSurface(Drag::Type);
    void releaseCandidates(Drag::Type keep);
    struct TabNeighbors {Action previous,next;};
    TabNeighbors tabGestures(Action target)const;
    gesture::WheelTabs wheelTabs;
    void finishGesture(float dx,float dy,DWORD elapsed);
    struct SortDrag {
        int from=-1,to=-1,settling=-1;
        Id id{};
        float grab{},y{};
        Spring lift;
        std::unordered_map<int,Spring> neighbors;
    } reorder;
    RowMotion pageRows,trayRows;
    void queueEdit(int from,int to,int oldCursor);
    struct EqualizerMotion {
        std::array<Spring,10> bands{};
        Spring power,graph,bass,fade;
        bool curve=false;
        int lastBass=5,lastFade=4;
    } eq;
    UINT wheelLines=3,wheelChars=3;
    float thumbOffset=0;
    UINT touchId{};
    Rect menuList{};
    Rect mainRect{},playerRect{},artRect{},flyFrom{},bar{},popup{};
    float lastWidth=0;
    bool cachedFrame=false,recordFrame=false;
    int cachedSecond=-1;
    Rect waveBounds{},meterBounds{},meterClip{};
    void animatedLayer();
    void post(Call);
    void drain(bool firstFrame=false);
    void load();
    struct Hydration;
    void restore(ResumeState);
    void hydrate(Hydration);
    void restorePosition();
    void shutdown();
    void scan(Paths paths,bool play);
    void saveTrack(Id);
    void saveList(const Str& name);
    void saveQueue(bool keepRadio=false);
    void persist();
    void showToast(Str text,double seconds=3);
    void messageError(Str message);
    void updateTheme(bool immediately=false);
    void rebuild();
    void open(Destination,bool back=false,bool restore=false);
    void go(Page);
    void back();
    void show(Dialog,Control* previewButton=nullptr);
    void hide(bool backOneLevel=false);
    void importDialog(bool folder,bool lyric=false);
    void exportDialog();
    Str& field();
    void key(UINT vk,bool ctrl,bool shift);
    void action(Action)override;
    void context(Action)override;
    void lostFocus()override;
    void adjust(Action,double,bool)override;
    Track* song(Id);
    Track* active(){return song(current);}
    bool available(Id id);
    void start(Ids source,size_t index=0,bool shuffle=false);
    void startRadio(Id id);
    void moveTo(size_t index,double from=0,bool play=true);
    void switched(bool count);
    void play();
    void skip(int delta,bool natural=false);
    Source nextSong();
    void seek(double seconds);
    void syncNext();
    void readLines();
    void setLyrics(Lyrics);
    void onlineLyrics();
    void mediaUpdate();
    void applyFx();
    void setVolume(float value);
    void volumeBar(Rect hit,float s=1);
    void setScroll(double value,bool animate=true);
    void wheel(int delta,bool fine=false,bool horizontalAxis=false);
    void scrollSettings();
    void breakFollow();
    void touchInput(UINT message,WPARAM,LPARAM);
    void cancelContact();
    void cancelGesture();
    bool directGesture(UINT msg,float x,float y,DWORD eventTime=DWORD(GetMessageTime()));
    bool gestureStart(float x,float y);
    void orderRows(int from,int to);
    void dragOrder(float y);
    void reorderMotion();
    void finishOrder(bool commit);
    bool sortable()const{
        return dest.page==Page::Queue?(!together.guest()||together.status.can(lan::EditQueue)):dest.playlist;
    }
    void dragThumb(int message,float y) override;
    Carousel* carousel(int);
    int carouselAt(float x,float y);
    float shelf(float x,float y,float w,View title,int section=-2);
    void albumCard(Control&,Id,View url,Rect,float radius,float drift,bool online=false);
    float homeTop(float x,float y,float w);
    float localHome(float x,float y,float w);
    float homeSection(float x,float y,float w,size_t section);
    float mixTiles(float x,float y,float w);
    Rect presentedPage()const;
    void pageLayer();
    void controlMotion();
    void controlCenter();
    void controlTrigger(Control&);
    void controlContent(Rect panel,float progress);
    void settingsLayer();
    void toggleControls(bool open);
    void openPanelSettings();
    void pageMotion(bool back);
    void render();
    void layout();
    Rect brandRect()const;
    void drawBrand();
    void chrome();
    void windowButtons(Rect first,float progress,Color playerInk);
    void navigation();
    void body();
    void tuner();
    void heading(View title,wchar_t icon=0);
    void empty(wchar_t icon,View title,View subtitle,Action action={},View command={});
    void list(float y,const Ids&,bool isQueue=false,bool history=false);
    void row(Rect,Id,size_t,bool isQueue=false,bool history=false,float progress=1);
    void collections(float y);
    float collectionIntro(float x,float y,float w);
    void library();
    void equalizer();
    void preferences();
    void stats();
    void bookmarks();
    void lyricView();
    void player(Rect bottom,Rect side,Rect full);
    void transport(Rect r);
    void seekBar(Rect r);
    void cover(Id,Rect,float radius,bool full=false);
    void queueCover(Id,int size,bool full);
    bool drawArt(size_t,Rect,float);
    void substituteArt(Id,Rect,float);
    void uploadArt(size_t,const Pixels&,int requested);
    void overlay(DialogLayer&,size_t level);
    void shortcutPanel(DialogLayer&,bool active);
    void shortcutButton(Rect);
    void streamLink();
    void openMusicSite(Str url);
    std::stop_source operations;
    void editField(Rect,View,Action,bool selected);
    void editText(Rect,View,Color ink,Color accent);
    void addBookmark();
    void validateScenario();
    void beginScroll(float y,float bottomInset=0);
    void endScroll(float bottom);
    void guideScroll();
    static LRESULT CALLBACK proc(HWND,UINT,WPARAM,LPARAM);
    LRESULT handle(UINT,WPARAM,LPARAM);
public:
    App(Config,double);
    ~App();
    int run(HINSTANCE,int);
};
}
