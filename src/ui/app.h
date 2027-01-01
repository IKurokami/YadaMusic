#pragma once
#include "ui/ui.h"
#include "plugins/store.h"
#include "plugins/live.h"
#include "ui/plugin_motion.h"
#include "taskbar/client.h"
#include "audio/vocals.h"
#include "audio/devices.h"
#include "audio/sound_check.h"
#include "ui/identity.h"
#include "ui/decks.h"
#include "ui/gesture.h"
#include "ui/display_activity.h"
#include "ui/island_motion.h"
#include "ui/refresh.h"
#include "ui/provider_notice.h"
#include "ui/rail.h"
#include "ui/room_motion.h"
#include "ui/row_motion.h"
#include "ui/record_motion.h"
#include "ui/queue_slice.h"
#include "ui/queue_swipe.h"
#include "ui/shortcut_motion.h"
#include "ui/native_edit.h"
#include "ui/file_picker.h"
#include "ui/search_index.h"
#include "ui/preview_index.h"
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
#if YADA_FULL
#include "osu/library.h"
#include "ui/pulse_motion.h"
#endif
#include "models/playback_queue.h"
#include "models/bookmarks.h"
#include "models/music_references.h"
#include "models/grouping.h"
#include "models/room_queue.h"
#include "models/playback_recovery.h"
#include "innertube/youtube.h"
#include "video/video_player.h"
#include "ui/spotify_bridge.h"
#include <random>

namespace pm {
inline constexpr bool fullEdition=YADA_FULL!=0;
inline constexpr auto soundTitle=fullEdition?L"Remix":L"Equalizer";
enum class Page { Home,Library,Liked,Playlists,History,Settings,Lyrics,Queue,Search,Collection,Daily,Stats,Bookmarks,Tuner,Duplicates,Music,Accounts,Remix,Osu,Plugins };
constexpr bool bottomPlayer(Page page){return page==Page::Remix||page==Page::Osu||page==Page::Plugins;}
constexpr std::optional<yt::Page> accountSection(Page page){
    if(page==Page::Liked)return yt::Page::Likes;
    if(page==Page::Playlists)return yt::Page::MyPlaylists;
    return {};
}
enum class Dialog {None,VersionName,VersionUpdate,VersionsMenu,Add,More,AddTo,Artists,NewList,Remove,DeleteList,Details,Timer,Sort,Theme,Edit,ConfirmClear,Source,OnlineList,OnlineRemove,SignOut,Shortcuts,Together,AudioDevices,Endpoint,VoiceLevels,LyricSettings,DeckLibrary,LyricSources,LyricApi,ResetProfile,RemoveFolder,VocalSettings,UpdateReady,FontPicker,MixChoice};
enum class SettingsTab {General,Playback,Library,Lyrics,Themes,Privacy,About};
enum class LyricTheme {Classic,AppleMusic};
struct Carousel {
    struct Slot {
        int index{};
        float x{},w{};
    };
    ScrollMotion offset;
    Rect bounds{};
    float stride=1,viewWidth=1,cardWidth=1;
    int columns=1,count=0,maxStep=0;
    bool expressive=false;
    double snapAt=0;
    void configure(float width,int count,bool reduce);
    void layout(float scrollPos,std::vector<Slot>& out)const;
    void step(int delta);
    void snap(double delay=0);
    bool advance(double time);
};
View catalogKind(yt::Kind);
struct CatalogPage {
#if YADA_NEW_YEAR
    struct Season {
        Ids local,remote,mix;
        std::stop_token request;
        bool searched{},pending{},scanned{};
        size_t count{};
        uint64_t revision{};
        double arrived{};
    } season;
#endif
    struct Line {float y;size_t index;bool header;bool cards{};};
    static constexpr float cardBand=245.f;
    std::vector<Line> lines;
    std::vector<Carousel> shelves;
    SearchIndex search;
    std::array<Spring,SearchIndex::Count> disclosures{};
    Spring playlistTypes;
    float height{};
    void index();
    yt::Query query;
    std::shared_ptr<yt::Result> result=std::make_shared<yt::Result>();
    std::unordered_set<Str> completed;
    Str error;
    bool busy{},received{},local{},hasTracks{},replacing{};
    double scroll{};
    Id addSong{};
};
struct Destination {
    Page page;Tab tab;Str title;Ids members;bool playlist=false;
    std::shared_ptr<CatalogPage> music;
    double scrollY{},quickX{};
    bool viaPanel=false;
    ComPtr<ID2D1Bitmap1> preview;
    SettingsTab settings=SettingsTab::General;
    std::vector<Rect> items;
    // Logical size before thumbnail downsampling, and the last occupied
    // vertical coordinate relative to the top of this page.
    float previewWidth{},previewHeight{},previewBottom{};
    bool redrawPreview{};
    unsigned smartId{};
};
struct Config {
    bool pluginPage{},safePlugins{};
    Paths paths;
#if YADA_FULL
    bool osuLibrary{};
    int osuSong{},osuDifficulty{};
    float osuPreviewStage=-1;
    fs::path osuFixture;
#endif
    fs::path deckProject;
    bool deckAudio{};
    fs::path root,previousLibrary,snapshot,report;
    int width=1330,height=858,dpi=0;
    bool hidden=false,autoplay=false,muted=false,dark=false,light=false,afterUpdate=false;
    double seconds=0;
    Page page=Page::Home;
    yt::Page section=yt::Page::Explore;
    bool exercise=false,focusSearch=false,controls=false,drawer=false,overview=false;
    bool preview=false,fullPlayer=false,showQueue=false,coverLyrics=false,listen=false,audioDevices=false;
    int motionStyle=-1,motionGroup=-1;
    float previewScroll{};
    bool previewThemes=false;
    int setupStep=-1;
    float setupProgress=-1;
    std::vector<Str> previewItems;
    double previewStepAt{};
    Str searchText;
    int startTrack=-1,hoverX=-1,hoverY=-1;
    double startPosition=0;
};
struct Metrics {
    double hz=0,start=now(),interactive{},first{},meaningful{};
    double playable{},playIntent{},graphics{},accelerated{},resume{},indexed{};
    double hardwarePrepared{},graphicsHandoff{},firstCatalog{};
    struct Message {
        unsigned number{},timer{};
        double ms{};
    } longest;
    struct Wait {
        double buffer{},pacing{},previousFrame{};
        Message handler;
        size_t firstCommand=SIZE_MAX;
    } waiting;
    struct Response {
        double beforeDraw,draw,submit;
        double present;
        size_t commandCount;
        Wait wait;
        double total()const{return beforeDraw+draw+submit;}
    };
    struct Command {
        Act type{};
        unsigned operation{};
        double ms{};
        bool micDisable{};
    };
    std::vector<double> intervals,draws,batches,catalogReady;
    std::vector<Response> inputs;
    std::vector<Command> commands;
    double prepareEditorMs{},firstComposeMs{};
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
    uint64_t itemsRevision{};
    // Per page so painting an adjacent rail destination cannot redirect
    // a transfer on the active page.
    struct RankedCard {int slot=-1;MovingRect position;};
    std::unordered_map<Id,RankedCard> pickCards,dialCards;
    std::vector<Group> groups;
    // A grid already knows its members. Use them until a library change
    // invalidates the selection, then resume filtering the live library.
    std::optional<Ids> groupMembers;
    std::vector<size_t> artistsByName;
    bool grouping{};
    double collectionSeconds=0;
    struct ArtistDeck {
        Id artist{},record{},checked{},mounted{},incoming{};
        Str mountedImage,mountedTitle;
        vinyl::Arm needle;
        Rect platter;
        bool accepts(float x,float y)const{
            return visible&&platter.w>0&&std::hypot(x-platter.cx(),y-platter.cy())<=platter.w*.64f;
        }
        struct Handle {
            Action song;
            Rect origin;
            Str title,photo;
            Spring x,y,lift,magnet;
            bool dropped{},returning{},landed{};
            double released{};
        } hand;
        vinyl::Exchange exchange;
        Spring touch,placement;
        bool cued{};
        size_t count{};
        bool ownsTrack{},visible{};
        double angle{},stamp{};
        size_t trackSlot{};
        Spring motor,arm,lift,sleeve,glide,impact,caption,lightX,lightY;
    } turntable;
    Ids artistAlbums;
    bool artistDetailPage()const{
        return dest.music?dest.music->query.page==yt::Page::Details&&dest.music->query.source.kind==yt::Kind::Channel:
            dest.page==Page::Collection&&dest.tab==Tab::Artists&&!dest.playlist;
    }
    Carousel picks;
    ScrollMotion scroll;
    Rect thumbRect{},scrollTrack{},scroller{};
    float maxScroll=0,contentBottom=0,rowsTop=0;
    // Keep toolbar metadata with its page, including rail previews.
    enum class Tools { None, Home, Library, Radio, Bookmarks, Lyrics, Equalizer, Shortcuts, Sort, Studio, Deck };
    Str barTitle;
    Tools barTools=Tools::None;
    bool barBack=false;
    int settingsFocus=0;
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
        double sample=0,started=0;
        float progress=1,originScroll=0,originWidth=0;
        bool waiting=false,home=false,layer=false;
    } loading;
    catalog::Notice providerNotice;
};
class App final:public UI,private PageContent {
    static constexpr UINT dispatchMessage=WM_APP+1;
    static constexpr UINT mediaMessage=WM_APP+2;
    Config cfg;
    plugins::Store extensions;
    storeMotion::State storeMotionState;
    void beginStoreMotion(Rect);
    void blendStoreMotion(Rect);
    void storeEmblem(const plugins::Package&,Rect,float,bool header=false);
    bool storeLanding(const plugins::Package&,Rect,bool);
    void storeFeedback();
    void storeArtwork(Control&,const plugins::Package&,Rect,float);
    void storeRefresh(Action,Rect,Color,Color);
    [[nodiscard]] ItemScope storeEnter(Rect area,int index=0){
        return {*this,previewScope?pose:pose.then(storeMotionState.scene.enter(area,index))};
    }
    void pluginAction(Action);
    void pluginStore();
    void pluginPage(float x,float& y,float w,View search);
    void pluginsChanged();
    struct SmartMix;
    std::shared_ptr<SmartMix> smart;
    void smartChanged();
    void smartInvalidate();
    void smartTick();
    void smartRender(float,float&,float,plugins::Entry&);
    void smartAction(int);
    void smartGroups();
    void smartCollection();
    void smartActivity(Ids,bool played);
    Str& smartField(int);
    void applyFonts();
    void fontSettings(float x,float& y,float w,plugins::Entry&);
    void fontChoices();
    bool fontKey(int vk);
    struct FontPicker {
        int option{},current{},cursor{};
        Str filter;
        std::vector<int> matches;
        float height{};
        bool reveal{};
    } fontPicker;
    template<class Tag> friend struct plugins::Native;
    friend struct CatalogLayoutTest;
    struct PluginHost;
    std::shared_ptr<PluginHost> pluginHost;
    void pluginEvent(std::string_view event,std::string_view target={},unsigned command=0);
    void pluginStop(plugins::Store* next=nullptr);
    void retireCatalog(plugins::Store* next);
    void pluginTick();
    void overlayFrame();
    void paintPlugins();
    bool pluginImage(const plugins::Package&,const std::string&,Rect,float);
    void pluginStudio(float x,float& y,float w,plugins::Entry&);
    void pluginCode(plugins::Entry&);
    ScrollMotion pluginTreeScroll;
    Rect pluginTreeBounds{};
    unsigned pluginButtons{},pluginClicks{};
    float pluginClickX{},pluginClickY{},pluginX{-1},pluginY{-1};
    bool pluginPointerKnown{};
    int pluginWheel{};
    double pluginMotionAt{};
    bool overlays{};
    Rect pluginStage{};
#if YADA_FULL
    struct CompanionWing {
        struct Pose {float x{},y{},scale{},turn{},bank{};};
        Pose current{},start{},target{};
        double joined{},departed{};
        bool refreshing{},present{};
        void dock(Pose destination,double now);
        Pose fly(Pose desired,double now,float phase,float open);
    } wing;
#endif
    void pluginCommand(size_t);
    void pluginPanel(float x,float& y,float w);
    void nativeEvent(std::string_view);
    void nativeRegion(const std::string& owner,View name,Rect bounds);
    std::vector<plugins::PanelItem> nativePanel(const std::string& owner,int slot=-1);
    void nativePaint();
    void nativePrepare();
    void nativeAccessories(float& left,float right,Rect search,float center);
    bool nativeTitle(Rect bounds,View text,float size);
    void nativeActivate(Id key);
    int nativeSidebarCount()const;
    void nativeSidebar(int index,Rect r,bool compact);
    bool nativeIslandLabel(std::string_view id,Str& text,Rect r,float opacity,int weight);
    bool nativeEnabled{},nativeBusy{};
    spotifyui::HubState spotify;
    bool spotifyActive()const;
    bool spotifyRailOpen()const;
    bool spotifySignedIn()const;
    void openSpotifyHub(spotifyui::HubTab tab=spotifyui::HubTab::Home);
    void spotifyAction(Action);
    void spotifyFetchHome(bool force=false);
    void spotifyFetchSearch(const std::string& query,bool force=false);
    void spotifyFetchLiked(bool force=false);
    void spotifyFetchLibrary(bool force=false);
    void spotifyFetchTop(bool force=false);
    void spotifyFetchNews(bool force=false);
    void spotifyFetchGenres(bool force=false);
    void spotifyFetchRadio(const std::string& seedUri,const std::string& seedTitle);
    void spotifyFetchDetail(spotifyui::DetailKind kind,const std::string& uri,const std::string& title,const std::string& imageUrl,bool push=true);
    void spotifyToggleSetting(::yada::spotify::AccountSetting setting,bool value);
    void spotifyToggleSaved(const std::string& uri,bool save);
    void spotifyPlayItem(const ::yada::spotify::SpotifyItem& item);
    void spotifyOpenExternal(const std::string& uri);
    void spotifyCover(View url,Rect r,float radius,bool round=false);
    void spotifyRail(float w);
    void spotifyAccountCard(float x,float& y,float w);
    void spotifyInlineHome(float x,float& y,float w);
    void spotifyInlineSearch(float x,float& y,float w);
    void spotifyInlineLibrary(float x,float& y,float w);
    void spotifyInlineLiked(float x,float& y,float w);
    void spotifyInlinePlaylists(float x,float& y,float w);
    void spotifyHubView(float x,float& y,float w,bool material,Color brand,Color onBrand);
    void spotifyRenderAuthPrompt(float x,float& y,float w,View reason,bool material,Color brand,Color onBrand);
    void spotifyRenderItemRow(float x,float& y,float w,const ::yada::spotify::SpotifyItem& item,int idx,int total,bool material,Color brand,int rank=-1);
    void spotifyRenderItemGrid(float x,float& y,float w,const std::vector<::yada::spotify::SpotifyItem>& items,bool material,Color brand,bool compact=false);
    void spotifyRenderShelf(float x,float& y,float w,const ::yada::spotify::SpotifyShelf& shelf,bool material,Color brand);
    void spotifyRenderDetail(float x,float& y,float w,bool material,Color brand,Color onBrand);
    plugins::LiveState pluginLive;
    void bindNativePlugins();
    YadaLiveV1 pluginSnapshot(unsigned fields);
    bool pluginControl(std::string_view owner,std::string_view command,std::string_view value);
    void pluginClock();
    void stopPluginLoop();
    bool resetRequested{};
    Str updateVersion;
    bool restartRequested{};
    void refreshUpdate();
    void checkOnOpen();
    bool startInTray{},closeToTray{},playOnStartup{};
    bool trayActive{},trayExit{};
    taskbar::Client taskbarPlayer;
    taskbar::HoverGate taskbarHover;
    struct TaskbarPanel;
    std::unique_ptr<TaskbarPanel> taskbarPanel;
    void updateTaskbarPanel(bool dismiss=false);
    void openMiniPlayer();
    bool taskbarLyricsActive()const;
    bool renderingTaskbarPanel{};
    bool taskbarEnabled{};
    void syncTrayIcon();
    static constexpr UINT trayMessage=WM_APP+53,restoreMessage=WM_APP+54;
    UINT taskbarCreated{};
    Str trayProperty;
    bool setTray(bool enable);
    void showPlayer();
    struct DesktopLaunch;
    std::shared_ptr<DesktopLaunch> desktopLaunch;
    std::array<Rect,6> launchParts{};
    void openFromTaskbar(bool expandPlayer=false);
    void drawDesktopLaunch();
    void trayEvent(LPARAM event);
    Metrics metrics;
    Canvas::Hardware pendingGraphics;
    static constexpr double graphicsQuietPeriod=.2;
    std::atomic<double> graphicsIdleAt{};
    static constexpr UINT_PTR memoryTimer=56,diagnosticTimer=57;
    residency::Artwork artworkBudget;
    UINT retentionMs=3000;
    bool trimPending{},underPressure{},startupHeapReleased{};
    void releaseIdle(bool pressure);
    void scheduleTrim();
    bool canSwitchGraphics();
    void resetGraphics();
    std::unique_ptr<MediaKeys> media;
    Worker mediaWorker;
#if YADA_FULL
    Worker tempoWorker;
#endif
    bool mediaRequested{};
    Id mediaArtId{};
    Str mediaArtSource;
    std::stop_source mediaArtRequest;
    std::shared_ptr<const std::string> mediaCover;
    void mediaArtwork(const Track*);
    void publishTaskbar();
    std::unique_ptr<MusicSite> site;
    MusicSite& musicSite();
    enum class WebState {Closed,Opening,Ready,Failed} webState=WebState::Closed;
    Str websiteError;
    bool confirmSiteClear=false;
    std::unique_ptr<Accessibility> automation;
    Store store;
    // The scanner thread owns the socket from creation through teardown.
    std::unique_ptr<lan::Discovery> roomDiscovery;
    std::vector<lan::Nearby> discoveredRooms;
    Worker files,pictures,network,roomScanner;
    static constexpr UINT devicesMessage=WM_APP+3;
    static constexpr UINT_PTR devicesTimer=49,soundCheckTimer=60;
    Worker deviceWorker;
    std::unique_ptr<devices::Monitor> deviceMonitor;
    devices::Preferences devicePrefs;
    devices::Catalog endpoints;
    devices::Routes routes;
    enum DeviceOp:Id {OpenDevices,ChoosePort,RefreshDevices,AuxMode,SelectDevice,DevicePage,MusicTiming,
                      OpenVoiceLevels,MicBoost,SelfLevel,SingerBoost,ResetVoiceLevels,
                      VoiceTab,SingerPage,RoomSinger,LocalSinger,ResetRoomSinger,ResetLocalSinger};
    bool scanningDevices{},rescanDevices{},deviceError{};
    void scanDevices();
    void restoreDevices();
    void applyDevices();
    void deviceAction(Action);
    void adjustVoice(Action,int value);
    bool missingInput(devices::Port)const;
    Worker shellWorker{COINIT_APARTMENTTHREADED};
    FilePicker filePicker;
    bool preparingExport{};
    std::unique_ptr<yt::YouTubeMusic> provider;
    Worker catalogWorker,suggestionWorker,lyricWorker,accountWorker,radioWorker,previewWorker;
    std::array<Worker,3> artworkWorkers;
    std::array<unsigned,3> artworkLoads{};
    std::stop_source pageRequest,suggestionRequest,lyricRequest,accountRequest;
    std::stop_source radioRequest,primeRequest,previewRequest,previewArtRequest;
    std::optional<yt::Query> radio;
    bool extendingRadio{},autoplayRadio=true,automaticQueue{};
    std::vector<yt::RadioChip> radioChips;
    Id filterSeed{};
    bool fetchingChips{};
    void offerRadio();
    int tuning=-1;
    struct UpNext {
        enum Tab {Upcoming,History,Find};
        Tab tab=Upcoming;
        bool restore{};
        double positions[3]{};
        Spring tabPosition,arrival{1},locate;
        int direction=1;
        NativeEdit* input{};
        float textOffset{};
        Str term;
        Ids matches;
        size_t scanned{};
        uint64_t revision{};
        int selection{};
        Str feedback;
        double feedbackUntil{};
        void choose(Tab);
        Spring lift;
        ScrollMotion list,filters;
        Rect handle{},rows{},chips{};
        float travel=1;
        bool open{},recenter{};
        // Only onscreen queue occurrences are retained between frames.
        struct Pose { int slot; Id id; Rect row,art; };
        std::vector<Pose> shown,previous;
        // Preserve the live rectangles so reversing a skip mid-flight
        // starts at the last drawn pixels, even for repeated recordings.
        Rect takeoff{},incoming{};
        // The signed distance already travelled by the sleeve at release.
        // Queue layout starts its own interpolation at zero on that frame.
        struct Swipe {
            int step=0,slot=-1;
            float distance=0;
            Id source{},destination{};
        } swipe;
        struct ReturnCover {
            Id id{};
            int slot=-1;
            Rect from{},target{},live{};
            float radius{};
        } returning;
        int cursor=-1;
        Id track{};
        void beginStage(Id current,int index,bool animate);
        void resetStage();
        const Pose* origin(int slot,Id id)const;
    } upNext;
    Ids recentQueue;
    uint64_t recentRevision{};
    void updateQueueHistory();
    void queueResults(Rect,Rect);
    void replayQueued(Id);
    Spring locateSong;
    // A collapsed dock has no sheet to draw. Carry the taskbar intent until it can.
    bool pendingTaskbarQueue{};
    Spring volumeWidth,volumeFill;
    void coverGlass(Rect cover,float radius,float open,bool onStage=false,float visibility=1);
    void recessedVolume(Rect bounds,float opacity=1);
    void toggleUpNext(bool show);
    void queueSheet(Rect area,size_t firstControl,bool pinnedPlayer=false,float minimal=0);
    QueueSections queueSections(bool tray)const;
    void queueDivider(Rect r);
    float queueFilters(float x,float y,float w);
    yt::Suggestions remoteSuggestions;
    yt::Status account;
    yt::Quality quality=yt::Quality::Automatic;
    std::unordered_map<Id,ResolveStream> locations;
    Ids musicRecords,retiredMusic;
    MusicUpdates dirtyMusic,stagedMusic; // UI and file worker, respectively.
    std::unordered_set<Id> reusedMusic;
    std::atomic<uint64_t> pruneRevision{};
    bool pruningMusic{},pendingMusicCleanup{};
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
    struct Refresh : RefreshMotion {
        Canvas::Pane before;
        double readyAt{};
#if YADA_FULL
        Rect origin{};
        // References to the static launch prompts. A replacement can arrive
        // before its predecessor has finished entering.
        View prompt;
        double promptAt{},leavingAt{};
        std::vector<Rect> photos,targets;
#endif
    } pullRefresh;
    bool canRefresh()const;
    void refreshMusic();
    void advanceRefresh();
    void drawRefresh();
    float librarySources(float x,float y,float w);
    void musicView();
    void accounts();
    void profileAvatar(Rect,View picture,View name,bool publicProfile=false);
    void accountAction(yt::Command);
    void suggestMusic();
    void musicAction(Action);
    void musicCover(Id,View,Rect,float,bool,bool browse=false);
    void queueMusicCover(Id,View,int size,bool full,bool browse=false,bool portrait=false);
    enum class StartMode { Single, All, Shuffle };
    enum class MusicIntent { Play, Add, Radio };
    using MusicReady=std::function<void(Ids,size_t)>;
    struct MusicBatch {
        std::shared_ptr<const yt::Result> source;
        size_t at,end,target,selected;
        MusicIntent intent;
        unsigned session;
        bool guest;
        MusicReady ready;
        std::stop_token stop;
        Ids ids;
        double submitted{};
    };
    std::deque<MusicBatch> musicBatches;
    unsigned musicBatchRevision{};
    bool publishingMusic{};
    void scheduleMusicBatch();
    void resetShuffle();
    void prepareMusic(std::shared_ptr<const yt::Result>,size_t first,size_t end,size_t target,
                      MusicIntent,MusicReady,std::stop_token={});
    void appendMusic(const std::shared_ptr<yt::Result>&,bool next);
    void retireMusic(std::shared_ptr<const yt::Result>);
    void cancelMusicBatch(bool every=false);
    bool collectMusicBatch(size_t limit=16);
    void playMusic(size_t index,StartMode mode=StartMode::Single,bool toggle=true);
    void cancelRadio();
    void extendRadio(int chip=-1,bool fresh=false);
    Id rememberMusic(const yt::Entry&);

    void pruneMusic(bool afterWrite=false);
    void finishMusicCleanup();
    void flushRetiredMusic();
    void updateDuration(Track&,double);
    Source playSource(const Track&);
    void markPlayed();
    void copyMusicLink(const yt::Entry&);
    void lookupMusicLyrics(const Track&,bool manual=false);
    // Only accepted queue edits and their shuffle completions may still
    // run between hiding the window and writing the final resume state.
    enum class DuringClose { Discard, Finish };
    template<class F> struct Deferred {
        F run;
        DuringClose onClose=DuringClose::Discard;
        bool invalidates=true;
    };
    std::mutex mailbox;
    std::deque<Deferred<Call>> ready;
    std::atomic<bool> closing{};
    bool finishingQueue{};
    bool initialized=false,loaded=false,libraryDirty=true;
    // Before hydration queue commands must keep their relative order.
    std::deque<int> startupTransport; // 0 toggles playback, signed values skip
    std::vector<Call> initialArtwork;
    bool collectingArtwork{},startupScanReady{};
    void applyTransport();
    void togglePlayback();
    void skipLoaded(int delta,bool natural);
    int startupWheel{};
    bool startupCacheReady{};
    bool restored{},playPending{},resumeHandled{},playedEarly{},endedEarly{};
    double lastInteraction{};
    unsigned primedGeneration{};
    static constexpr UINT_PTR primeTimer=18;
    void prepareResume();
    void releasePrime();
    bool dark=false,dynamic=true,motionExplicit=false,userReduced=false,muted=false;
    View motionHint()const{
        if(reduce)return L"Turn off to animate even if Windows animations are off";
        return motionExplicit?L"Animations on, independent of Windows":L"Following Windows animation settings";
    }
    int themeMode=0,cacheMb=64;
    float volume=.68f;
    PlaybackQueue playback;
    std::vector<int> savedQueueSlots;
    Settings settings;
    std::unique_ptr<Audio> audio;
    Effects fx;
    VersionIndex versions;
    std::unordered_map<Id,RemixChoice> drafts;
    std::optional<Version> deletedMix;
    Version editingMix;
    VersionOp editingOp{};
    Id editingToken{};
    Str editingSong;
    bool writingMix{};
    RemixSnapshot initialMix(Id);
    void leaveMix(bool keepDecks=false);
    void versionAction(Action);
    void writeVersion(VersionOp,Version);
    RemixSnapshot mixState;
    double mediaRate=1;
    Id mixToken{};
    std::optional<RemixChoice> mixUndo;
    bool studioGlobal{};
    std::optional<RemixParams> studioUndo;
    Carousel presetsRow;
    PresetPart presetPart{};
    int lastStudioPreset{};
    struct {int section=-1;bool animate{};} remixJump;
    float remixLevel{};
    Decks decks;
    DeckKeys deckKeys;
    void deckKeyPanel(float x,float y,float w);
    bool deckKeyEvent(UINT vk,bool down,bool repeat=false);
    void releaseDeckKeys();
    void deckKeyAction(Action);
    void saveDeckKeys();
    Str deckKeyHint(Id command,int side)const;
    static constexpr UINT_PTR deckTimer=19;
    void deckSurface(float x,float& y,float w);
    float performancePanel(float,float,float,bool);
    void performanceAction(Action);
    void tickTake(bool finish=false);
    void runPerformance(int command,int side);
    int renderDeckSet();
    void beatStrip(Rect r);
    void drawDeck(Rect,int);
    void drawMixer(Rect);
    void deckAction(Action,bool readShift=true);
    void chooseAutoMix(AutoRemix::Mode mode);
#if YADA_FULL
    struct {
        vocals::Mode room{},mix{},pick{};
        bool forRoom{};
        unsigned session{};
    } vocal;
    void vocalDialog(bool room);
    void syncVocals();
    void vocalAction(Action a);
    View vocalLabel(bool room) const;
#else
    View vocalLabel(bool)const{return L"Reduce vocals";}
#endif
    void deckAdjust(Action,double,bool);
    bool deckPointer(UINT,float,float);
    void endDeckContact(bool);
    void readClip(int,int,double);
    void deckTick();
    void publishDecks();
    void syncDecks();
    void clearDecks(bool retiring=false);
    void toggleLocalMic(bool room);
    int micLevel()const;
    int maxMicLevel()const;
    void setMicLevel(int);
    void deckSeek(int,double);
    double deckPosition(int)const;
    void scanDeck(int);
    void jogArt(Rect);
    void studioRack(float x,float& y,float w);
    void studioPresets(float x,float& y,float w,const RemixParams& p);
    void studioEq(Rect area,const RemixParams& p);
    void studioFader(Rect cell,Action action,View label,int value,int lo,int hi,Str status,
                     groups::Corners corners,bool emphasis=false);
    void changeStudio(RemixParams p,bool checkpoint=true,bool fromDeck=false);
    bool editingGlobal()const;
    void studioScope(bool global);
    void versionRack(float x,float& y,float w);
    struct Studio {
        enum : Id {Speed,Reverb,Decay,Rate,Depth,Cutoff,Drive,Noise,Reduction,Bass,Intensity,
                   KeepPitch,Orbit,Water,Tape,Vocals,ScrollPresets,ChoosePart};
    };
    size_t studioDragKey{};
    struct CoverDrag {
        bool held{},changed{};
        float x{},y{},w{},h{};
        RemixSnapshot before;
        bool global{};
    } mixDrag;
    void cancelMixDrag();
    bool remixPointer(UINT,float,float);
    void remixPanel();
    void remixAction(Action,bool final=true,bool fromDeck=false);
    void compareMix(bool);
    void publishMix();
    Str mixTitle()const;
    std::unordered_map<Id,Track> tracks;
    // An already filtered list stays playable until a track disappears.
    // Metadata edits, additions and reordering never invalidate its IDs.
    uint64_t trackRevision=1;
    unsigned historyRevision{};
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
    LibraryOrder libraryOrder;
    const Ids& all=libraryOrder.ids();
    unsigned long long statPlays=0;
    size_t statLikes=0,statSongs=0;
    std::array<Spring,3> statReveal;
    Bookmarks marks;
    Lists lists;
    Id current=0,chosen=0;
    ArtistCredits artistChoices;
    struct CreditPhotos;
    Id flying=0;
    std::mt19937 rng{unsigned(GetTickCount64())};
    std::vector<Destination> backstack;
    void rememberDestination(const Destination& next,bool restoring);
    struct DialogLayer {
        Dialog kind;
        Rect source;
        int anchor;
        bool keyboard;
        Action subject;
        Spring reveal;
        roomMotion::Background background;
        ScrollMotion scroll;
        Spring titleHover,searchHover;
        Spring lyricDisplay{1},lyricSourcesOpen;
        shortcutMotion::Transition shortcuts;
        bool fromPreview{};
        bool resetAcknowledged{};
        Str folderPath;
        std::shared_ptr<std::unordered_set<Id>> folderSongs;
        bool forgetSongs{};
        // The playlist behind a preview may be unrelated to the visible
        // destination. Keep the exact source occurrence for a removal.
        Str sourcePlaylist;
        int sourceIndex=-1;
        std::shared_ptr<CreditPhotos> creditPhotos;
        static constexpr int listRows=6;
        int pendingArtist=-1;
        std::vector<devices::Endpoint> deviceChoices;
        int devicePage{};
        bool singerLevels{};
        Str deckFilter;
        Ids deckRows;
        size_t deckScanned{};
        uint64_t deckRevision{};
        void setOpen(bool open){
            if(kind==Dialog::Shortcuts)shortcuts.target(open);
            else reveal.to(open);
            if(kind==Dialog::Together)background.to(open);
        }
        bool animating()const{
            return kind==Dialog::Shortcuts?shortcuts.animating():reveal.active()||background.active();
        }
        bool roomVisible()const{return kind==Dialog::Together&&(reveal.unit()>0||background.visible());}
    };
    // Layers above the active depth are folding back into their triggers.
    std::vector<DialogLayer> dialogs;
    size_t dialogDepth{};
    Rect shortcutDismissBounds{};
    DWORD shortcutDismissTime{};
    Dialog dialog()const{return dialogDepth?dialogs[dialogDepth-1].kind:Dialog::None;}
    bool roomInFlight()const{
        return !dialogs.empty()&&dialogs.front().roomVisible();
    }
    // A control's UI key expires when a covered player stops painting.
    // Keep the actual entry point for the entire life of the room view.
    enum class RoomEntry:int { Rail,Player,Queue,Lyrics };
    bool launchingFrom(RoomEntry entry)const{
        return roomInFlight()&&dialogs.front().subject.slot==int(entry);
    }
    void smartMenu(DialogLayer&,bool active);
    void fontMenu(DialogLayer&,bool active);
    ScrollMotion& menuScroll(){return dialogs[dialogDepth-1].scroll;}
    ScrollMotion& thumbScroll(){return dialog()==Dialog::Shortcuts?menuScroll():scroll;}
    struct Together {
        enum Op:Id { Open,Return,Create,Join,Copy,Stop,Refresh,Choose,Share,Previous,Toggle,Next,Jump,
                      Library,Queue,Members,Upcoming,PeoplePage,NetworksPage,NearbyPage,JoinNearby,Manual,Visible,
                      Avatar,Photo,RemovePhoto,UseProfile,Shape,Manage,Permission,Inbox,Compose,
                      Accept,AcceptNext,Reject,Withdraw,Vote,ReturnSearch,BackToList,Allow,Decline,
                      Place,History,PlayNext,Remove,MoveDown,Remix,Catalog,Approval,SortVotes,Lyrics,
                      RequestDetail,AcceptEnd,AcceptNow,CreateKaraoke,NextSinger,ReduceVocals,VoiceChat,Monitor,
                      ShareMic,SongMode,Singers,TurnAction,Lead,Partner,
                      AlertAccept,AlertReject,AlertClose,AlertRoles,AlertRequest,AlertAdd,AlertDJ,AlertNext,AlertReview };
        struct Alert {
            unsigned id{};
            bool join{};
            bool operator==(const Alert&)const=default;
        };
        struct Notices {
            std::vector<Alert> pending;
            Alert current;
            int serial{};
            bool shown{},roles{},tray{},background{},preview{};
            std::optional<unsigned> access;
            Spring reveal,options,hover;
            double until{},previewUntil{};
            Rect anchor{},card{};
        } notices;
        std::unique_ptr<lan::Room> room;
        lan::Status status;
        std::vector<lan::Network> networks;
        std::atomic<unsigned> scanEpoch{};
        bool scanning{};
        std::vector<lan::Nearby> nearby;
        Str name,invite,error;
        int network{},peoplePage{},networkPage{},nearbyPage{};
        bool hosting{},shared=true,upcoming{},manual{},discoverable=true,sortVotes=true;
        bool enteredFullscreen{},monitorStarted{};
        // Reuse the static pixels only. Playback, artwork, participants
        // and controls remain live and keep their own independent springs.
        Canvas::Pane wallpaper;
        Canvas::Layer glass,foreground;
        int prepared{};
        Id wallId{};
        unsigned wallSeed{};
        int wallQuality{},wallDim{};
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
            bool studioGlobal{};
            std::optional<RemixParams> studioUndo;
            std::optional<yt::Query> radio;
            std::vector<yt::RadioChip> chips;
            bool automatic{};
            Id seed{};
        };
        std::optional<Suspended> saved;
        RoomQueue ledger;
        std::shared_ptr<const lan::Queue> published;
        lan::QueueWindow window;
        unsigned queueRevision{};
        bool preparing{};
        // Host-only recordings never resize the listener's library. Drop
        // this cache as a unit on Leave, even during a window replacement.
        std::unordered_map<Id,Track> temporary;
        struct Incoming {
            std::shared_ptr<const lan::Queue> order;
            Ids ids;
            std::unordered_map<Id,unsigned> keys;
        };
        std::shared_ptr<Incoming> receiving;
        struct Addition {
            lan::Collection source;
            Ids ids;
            bool cancelled{};
        };
        std::optional<Addition> adding;
        unsigned selectionRevision{};
        std::weak_ptr<const Ids> selection;
        std::unordered_map<Id,unsigned> keys;
        std::unordered_map<unsigned,Id> downloading;
        std::unordered_set<unsigned> decoding;
        unsigned session{},currentKey{},compareOwner{};
        Id requestedFilters{};
        Str actor;
        std::vector<Str> activity;
        double soundUntil{},lastFrame{};
        bool sendFx{},sendRemix{},localCompare{};
        lan::Photo photo;
        bool choosingPhoto{},avatarOpen{};
        Rect avatarBox{};
        unsigned shape{},priorShape{},photoMode{};
        bool editedName{};
        Str profileKey,profilePicture,feedback;
        bool finding{},discoveryAvailable{};
        unsigned selected{},photoEpoch{},requestDetail{};
        enum class Panel { Queue,Requests,Activity,Singers } panel{};
        lan::Singing singing{};
        unsigned singerKey{};
        bool sharingMic{},startingMic{},monitorOnStart{};
        lan::VoiceBoost boost;
        int monitorPercent=100;
        std::vector<lan::Registration> registrations;
        struct TurnEdit {unsigned key;lan::Turn action;unsigned member;};
        std::vector<TurnEdit> pendingTurns;
        lan::KaraokeTimeline timeline;
        lan::Placement placement{};
        std::stop_source artRequest;
        double copied{},feedbackUntil{};
        struct Presence { lan::Member person; Spring slot,appear; bool fromKnock{}; float startY{}; };
        std::vector<Presence> presence;
        Rect actionOrigin{},knockOrigin{},lastJoinRect{},lastStopRect{},lastKnockRect{};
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
        float queueStep{};
        Ids visibleKeys;
        unsigned lastReceipt{};
        bool guest()const{return saved.has_value();}
        bool karaoke()const{return room&&status.live&&status.music.karaoke.interactive;}
    } together;
    static constexpr UINT_PTR roomTimer=47;
    static constexpr UINT roomNotification=WM_APP+49;
    void syncRoomNotices(const lan::Status&);
    void selectRoomNotice(Together::Alert);
    void roomNoticeAction(Action);
    void roomBalloon(View title={},View message={});
    void roomBalloonEvent(LPARAM);
    void roomNoticeMotion();
    void drawRoomNotice(Rect);
    void drawRoomPreview();
    void roomAction(Action);
    void roomTick();
    void leaveRoom();
    void roomCommand(lan::Command);
    void roomPanel(DialogLayer&,bool active);
    void roomLobby(Rect,float s,float open,bool active);
    void roomList(DialogLayer&,Rect,float s,float open,bool active,bool narrow);
    void roomSingers(DialogLayer&,Rect,float s,bool active);
    void roomVoice(Rect,float s,View notice,bool error);
    Str singerNames(lan::Singers)const;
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
    bool roomSearch()const{return together.finding&&together.room&&together.status.live&&dest.page==Page::Search;}
    void openRoomSearch(Str term,lan::Placement,lan::Singing);
    void finishRoomSearch(Together::Panel panel=Together::Panel::Queue);
    void pickRoomSong(Id);
    float roomSearchTools(float x,float y,float w);
    bool queueRequest(const lan::Suggestion&,std::optional<lan::Placement> overridePlacement={});
    void roomRequestDetail(const lan::Suggestion&,Rect,float s);
    void requestAction(Action);
    bool backInRoom();
    void pickRoomPhoto();
    void drawRoomPhoto(const lan::Photo&,Rect,unsigned,View,float progress=1);
    void scanRooms(bool refresh=false);
    void pollRooms();
    void stopRoomScan();
    lan::Music roomMusic();
    lan::Song roomRow(size_t);
    std::optional<size_t> roomIndex(unsigned key)const;
    void resetRoomOrder();
    void prepareRoomOrder();
    lan::Sound roomSound()const;
    void applyRoomSound(const lan::Sound&,bool eq,bool remix);
    Id roomTrack(const lan::Song&);
    void prepareGuestOrder(lan::Music&);
    void followRoom(lan::Status&);
    void restoreLocalPlayer();
    void removeLocalInRoom(Id);
    void findRoomRecording(Id,View prompt=L"Choose the recording to save on this device");
    void roomActivity(Str);
    Str roomActor()const;
    Str roomCredit(size_t index,View artist,bool detail=true)const;
    void noteQueueEdit(int from,int to);
    void processRoomEdit(const lan::Edit&);
    bool sendRoomEdit(lan::Change,size_t index=SIZE_MAX,size_t target=SIZE_MAX,double at=0);
    bool suggestTrack(Id,lan::Placement,lan::Singing=lan::Singing::None);
    bool suggestCollection(Ids,bool shuffle);
    void queueRoomCollection();
    void insertRoomCollection(const Ids&,lan::Placement,View actor);
    bool addRoomSong(Id,lan::Placement,View actor,unsigned member,lan::Singing);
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
        bool hold{},inside{};
    } dwell;
    // Only the foreground preview owns this navigation stack. Reading a
    // shelf never replaces the page, changes its sort, or starts a station.
    enum class PreviewKind {Playlist,Album,Artist,Folder,Genre,Mix,Queue,Library,History,
                            Liked,Ranking,Playlists,Bookmarks,Lyrics,Shelf,Radio,Groups,Search};
    struct Ordering;
    struct PreviewPage {
        std::shared_ptr<Ordering> ordering;
        PreviewKind kind=PreviewKind::Playlist;
        Str title,subtitle;
        Ids ids;
        uint64_t checkedAt{},orderVersion{};
        // Map a playable occurrence to a visual row, skipping shelf links.
        std::vector<int> playable;
        PreviewSections sections;
        int currentRow=-1;
        Id lastId{};
        size_t lastCursor=SIZE_MAX;
        std::vector<Str> playlists;
        std::vector<Group> groups;
        ArtistCredits credits;
        Id creditTrack{};
        std::shared_ptr<CreditPhotos> creditPhotos;
        bool localPlaylist{},artistGrid{};
        Tab tab=Tab::Songs;
        std::vector<Bookmarks::Moment> moments;
        yt::Query query;
        std::shared_ptr<yt::Result> result=std::make_shared<yt::Result>();
        std::unordered_set<Str> completed;
        bool online{},busy{},failed{};
        size_t tracks{},missing{};
        double duration{};
        ScrollMotion list;
        int anchor=-1,returnRow=-1;
        bool follow{};
        int followed=-1;
        bool portraits()const{
            return artistGrid||(kind==PreviewKind::Groups&&size()>1&&tab==Tab::Albums);
        }
        int columns()const{
            if(portraits())return std::clamp(int(size()),1,3);
            bool covers=kind==PreviewKind::Groups||kind==PreviewKind::Playlists||
                (online&&!tracks&&(kind==PreviewKind::Search||kind==PreviewKind::Shelf));
            return covers&&size()>1?2:1;
        }
        A rowCommand(int row)const{
            if(online)return result->rows[row].track()?A::Play:A::None;
            return kind==PreviewKind::Playlists||kind==PreviewKind::Groups?A::None:A::Play;
        }
        size_t size()const{
            if(online)return result->rows.size();
            if(kind==PreviewKind::Playlists)return playlists.size();
            if(kind==PreviewKind::Groups)return groups.size();
            if(kind==PreviewKind::Lyrics||kind==PreviewKind::Bookmarks)return moments.size();
            return ids.size();
        }
    };
    struct Preview {
        static constexpr int viewScope=37;
        int key{};
        float x{},y{};
        bool held{},coverStage{},tray{},retarget{},removed{},cached{};
        bool pinned{},player{};
        bool playlistRow{};
        std::shared_ptr<CreditPhotos> creditPhotos;
        double cue=-1;
        std::vector<PreviewPage> stack;
        // A song opened inside a collection keeps its parent list, scroll
        // and playback order alive. The first lift still owns the source.
        std::unique_ptr<Preview> parent;
        Preview& root(){return parent?parent->root():*this;}
        const Preview& root()const{return parent?parent->root():*this;}
        size_t depth()const{return stack.size()+(parent?1+parent->depth():0);}
        Rect viewport{};
        float stride{};
        int focusRow=-1;
        unsigned lyricVersion{};
        bool browsing()const{return !stack.empty();}
        bool catalogRow()const{return action.type==A::MusicRow||action.type==A::MusicMore;}
        bool onlineSong()const{return !entry.id.empty()&&entry.track();}
        std::array<Part,3> choices{};
        int count{};
        View primary{};
        // Row zero and the top-level command must have distinct UIA keys.
        // Queue IDs may repeat, so bind a row to its occurrence.
        Action command(A type,int row=-1)const{return {A::Peek,Id(key)|(Id(row+1)<<32),int(type)};}
        static int rowOf(Action a){return int(a.arg>>32)-1;}
        bool owns(Action a)const{return a.type==A::Peek&&uint32_t(a.arg)==uint32_t(key);}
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
        bool shown()const{return open.goal>0;}
    } peek;
    // Shared by the current stack and its nested players. Retain one
    // composited foreground, independent of the number of parent pages.
    struct PreviewSlide {
        Canvas::Pane face,previous,folderBackdrop;
        bool cacheFolder{};
        Rect frame{},from{};
        float time=1;
        bool back{},recording{};
        bool active()const{return time<1;}
        bool interactive()const{return time>=.48f;}
        void start(bool returning){
            if(!face.bitmap){
                // Push and Back may arrive before the first new frame.
                // The original face is still on screen in that case.
                if(active()&&returning!=back){
                    face=std::move(previous);time=1;
                }
                return;
            }
            previous=std::move(face);
            from=frame;back=returning;time=0;
        }
    } previewSlide;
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
    void cancelPreviewDwell();
    void replacePreview(Preview);
    void previewMotion();
    void previewPointer(float x,float y);
    void previewTimer();
    bool openPreview(Control&,bool deliberate,bool held=false);
    bool previewKey(UINT,bool ctrl,bool shift);
    bool previewContent(Preview&);
    bool previewCredit(PreviewPage&,const Track&,const ArtistCredit&);
    void previewLoad(bool retry=false);
    void previewPush(PreviewPage);
    bool previewBack();
    void previewIndex(PreviewPage&);
    void previewSync(PreviewPage&);
    Worker sortWorker,shuffleWorker;
    std::shared_ptr<Ordering> pendingSort,sorted,shuffling,localSuggestions;
    using Slice=std::function<bool()>;
    std::deque<Deferred<Slice>> collecting;
    double nextOrderSlice{};
    void collectInSlices(Slice,DuringClose=DuringClose::Discard);
    unsigned matchRevision{};
    void matchRecording(bool (*matches)(const Track&,const Track&),std::function<void(Id)> done);
    void continueOrdering();
    static constexpr size_t backgroundOrder=1024;
    static constexpr int likesChanged=6;
    void selectLibrary(Page,const Ids&,PreviewPage* preview=nullptr,Tab tab=Tab::Songs,View term={},Id include=0);
    const Ids& suggestionMatches(View key);
    void groupLibrary(Tab tab,bool duplicates,PreviewPage* preview=nullptr);
    void retireGroups(std::vector<Group>&);
    void finishPreviewOrder(PreviewPage&);
    void submitOrder(const std::shared_ptr<Ordering>&);
    void publishOrder(const std::shared_ptr<Ordering>&,bool success);
    const Ids& shuffleInput()const;
    void invalidateOrder(int column=-1);
    void collectOrder(std::shared_ptr<Ordering>);
    using Shuffled=std::function<void(Ids,Ids)>;
    void shuffleAsync(Ids,size_t first,Id before,Shuffled);
    void toggleShuffle();
    void replaceQueue(Ids,size_t,Ids original={});
    void previewListAction(A,int);
    void previewPlay(PreviewPage&,int,bool shuffle=false);
    void previewSong(int row,bool held=false);
    bool previewCurrent(const Preview&)const;
    void previewMenu(Id,Action,Action);
    void previewQueueEdit(int from,int to,int inserted=1);
    void queueCollection(Ids,bool next);
    void previewPageView(Control&,Rect window,Rect original);
    // Session-only. Store a row anchor, never a copy of a folder or its bitmaps.
    struct FolderPosition {int first; Id song; float offset;};
    std::unordered_map<Str,FolderPosition> folderPositions;
    void folderPreview(Control&,Rect window,Rect original);
    void folderLenses(size_t first);
    void previewPlayerView(Control&,Rect window,Rect original);
    flow::Pose previewSurface(Rect target,Rect destination,float progress,float opacity);
    void previewPageArt(PreviewPage&,Rect);
    void previewRows(PreviewPage&,Rect);
    void previewTimeline(Rect,double duration);
    void previewPlayTrack();
    void closePreview(bool immediate=false);
    void previewAction(Action);
    void previewChoices(Preview&);
    void previewArtwork(Rect,float radius);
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
    Str query,input,settingsQuery,toast,filter,title,artist,album;
    Island island;
    IslandMotion islandPull;
    Rect islandPanel{};
    float islandPanelRadius{};
    bool islandLyricsSession{};
    bool islandAvailable()const;
    bool islandContains(float,float)const;
    void dismissIsland();
    bool islandStart(Control*,float,float);
    bool islandContact(UINT,float,float,DWORD);
    bool islandHasPlayback()const;
    void islandAdvance();
    void islandPlayer();
    void islandGlass(Rect,float);
    void islandVolume(Rect,float);
    void islandShortcuts();
    void openIslandLyrics();
    NativeEdit editor;
    bool prepareText{};
    void refreshSuggestions();
    void islandMotion();
    void drawIsland(float opacity=1);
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
#if YADA_FULL
    struct OsuMotion;
    static constexpr UINT_PTR osuAmbientTimer=58;
    struct Pulse {
        std::shared_ptr<OsuMotion> motion;
        osu::PulseMotion flight;
        unsigned revision{};
        bool open{},busy{},launching{},returning{},scanning{},indexed{},warming{};
        float frame{};
        Id lastSong{},resumeSong{};
        Str collectionName;
        std::unordered_map<Id,Id> preferredMaps;
        double loadUntil{};
        Rect filters{};
        bool preparing()const{return busy||launching||returning;}
        bool active()const{return open;}
        bool live()const{return open;}
        Worker worker,indexer;
        std::stop_source indexRequest;
        bool enabled{};
        std::unordered_set<Id> session;
        std::stop_source request;
        bool refreshing{},restoringQueue{};
        Id track{};
        int choice{};
        Id shown{};
        int expandedIndex=-1;
        bool revealSong{};
        int sort{},group{},mode{},collection{},menu{},menuStart{};
        int low{},high=100;
        std::vector<Str> collections{L"All collections"};
        std::unordered_map<Id,std::vector<int>> matches;
        std::vector<float> tops;
        std::vector<Str> headings;
        float songHeight{};
        float detailsHeight()const{
            return expandedIndex<0?0.f:mapStride*matches.at(shown).size()+4;
        }
        static constexpr float songStride=81, mapStride=52;
        void showSong(Id id,bool reveal){
            shown=id;
            expandedIndex=int(std::ranges::find(filtered,id)-filtered.begin());
            if(expandedIndex==int(filtered.size()))expandedIndex=-1;
            choice=0;revealSong=reveal;
            auto saved=preferredMaps.find(id);
            if(expandedIndex<0||saved==preferredMaps.end())return;
            const auto& visible=matches.at(id);
            const auto& charts=maps.at(id);
            for(int i=0;i<int(visible.size());++i)
                if(stableId(charts[visible[i]].chart)==saved->second){choice=i;break;}
        }
        Spring parallaxX,parallaxY;
        Str query,status;
        std::unordered_map<Id,std::vector<osu::Difficulty>> maps;
        Ids order,filtered;
        osu::Chart chart;
        std::shared_ptr<osu::Aria> aria;
        Id background{};
    } pulse;
    void scanOsu(bool force=false);
    void disableOsu();
    void installOsu(osu::Library found,bool updating);
    void startOsu(Id,Call);
    void queueOsuNext(Id);
    void resumeOsu();
    void rememberDifficulty();
    void preparePulse(bool warm);
    void advanceOsuFrame();
    void osuView();
    void filterOsu();
    bool canPulse()const;
    void openPulse(bool launch=false);
    void pulsePull(float open);
    bool osuGlassReady()const;
    void osuGlassFilters();
    void leavePulse(bool restore=true);
    void pulseAction(Action);
    void pulseKey(UINT,bool,bool);
    void drawPulse();
    void osuDifficulties(Rect,Id,float reveal,bool closing);
    void osuFilters(Rect,bool);
    void drawNotes(Rect);
    void ariaFrame(Rect,double);
    void osuCover(Id,Rect,float);

#else
    struct {
        static constexpr bool active(){return false;}
        static constexpr bool live(){return false;}
    } pulse;
    void leavePulse(bool=true){}
    void pulseKey(UINT,bool,bool){}
#endif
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
    void sleepTimer(unsigned minutes){
        if(minutes){stopAt=now()+minutes*60;SetTimer(hwnd,4,minutes*60000,nullptr);}
        else{stopAt=0;KillTimer(hwnd,4);}
        request();
    }
    int importing=0,added=0,skipped=0;
    bool playing=false,readyToPlay=false,textWaiting=false,lookup=false,syncSources=true;
    bool coverLyrics=false,lyricsNeedLength=false;
    LyricSource lyricDefault=LyricSource::Auto;
    std::unordered_map<Id,LyricSource> lyricOverrides;
    Str lyricApi,lyricStatus;
    LyricSource lyricChoice(Id id)const;
    void chooseLyrics(Id id,LyricSource source);
    void lyricSourcePicker(DialogLayer&,Rect);
    unsigned lyricRevision{};
    int plainLine{};
    Lyrics lyrics;
    LyricClock lyricClock;
    unsigned lastUnderrun{};
    double lyricPosition()const{return scrub>=0?scrub:lyricClock.shown;}
    double remainingSeconds()const{return (length-position)/(together.guest()?together.status.music.rate:audio->playbackRate.load());}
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
    LyricTheme lyricTheme=LyricTheme::AppleMusic;
    int appleLyricSize=100;
    bool appleLyrics()const;
    void lyricThemePicker(Rect);
    void appleLyricView(float reveal=1.f);
    void lyricColumn(Rect,float center,float font,bool side);
    void lyricQueue(Rect);
    struct {
        Id track{};
        size_t cursor{};
        double opened{};
        bool visible{};
    } lyricQueueState;
    Spring appleReveal{1};
    bool wasApple{};
    Rect lastArtRect{},lastMainRect{};
    struct PanelLyricView {
        Rect bounds{};
        Spring reveal;
        ScrollMotion scroll;
        double manualUntil{};
    };
    struct PanelLyrics:PanelLyricView {bool enabled{};} panelLyrics;
    void ensurePanelLyrics();
    double verifyLyricsAfter{};
    void startLyricVerification();
    void advanceLyricClock();
    bool showPanelLyrics()const;
    void panelLyricView(Rect);
#if YADA_FULL
    bool videoEnabled=true;
    Id videoRequested{};
    std::unique_ptr<VideoPlayer> videoPlayer;
    VideoPlayer::Snapshot videoStatus{};
    std::atomic<bool> videoWakePending{};
    Spring videoAspect{1};
    bool videoSurfaceOpen()const;
    bool videoShowing()const;
    void syncVideo();
    void drawVideoCover(Rect crop,float radius,float opacity=1);
    void videoToggleControls(Rect slot,Color ink,Color sub);
#else
    Spring videoAspect{1};
    static constexpr bool videoShowing(){return false;}
    void syncVideo(){}
    void drawVideoCover(Rect crop,float radius,float=1){cover(current,crop,radius,true);}
#endif
    static constexpr UINT_PTR lyricControlsTimer=50,panelFollowTimer=51;
    int lyricIndex=-1;
    double freeScrollUntil=0;
    Theme previous{},desired{};
    uint32_t seed=0x5268bd;
    yada::Motion recordMotion;
    Spring palette{1},morph,panel{1},expand,flight{1},lyricFocus,amplitude,nowArt{1},marker;
    Spring backDrag,markerMorph,markerAngle;
    rail::StoreSlide storeRail;
    bool returningPage=false,backPreview=false,previewReady=false;
    // An interrupted Apple Music transition starts from the last displayed
    // blend, even when several destinations arrive before the next frame.
    struct MusicTransition {
        bool active{},pending{};
        float carry{};
    } musicTransition;
    Spring artSwipe;
    Id previousCover{};
    int trackDirection=1,tabDirection=1;
    struct Shade {
        Spring open,gear,launch;
        Rect trigger{},surface{},grip{},settings{},origin{};
        bool active=false,entering=false,returning=false,grouped=false;
        int triggerKey=0;
        bool visible()const{return active||open.get()>.001f;}
    } shade;
    struct RecentItem {
        Rect bounds;
        Spring x,y;
    };
    struct RecentCard {
        int index; // -1 is the live page. Closed slots keep only their outgoing artwork.
        Spring dismiss,sway,trail,badge,caption,close;
        std::vector<RecentItem> items;
        Rect face{};
        // Untransformed window pose. A drag only affects the rendered face.
        Spring windowX,windowY,windowW,windowH;
        IslandLanding flight;
        overview::StackMotion stack;
        overview::Tether tether;
        Canvas::Pane fabric;
        bool closed=false,follow=false;
        IslandLanding shape()const{
            auto m=flight;
            auto absorption=overview::Absorption::at(m.progress,tether.strength());
            m.head=absorption.head;
            m.tail=absorption.tail;
            m.weight=m.head*(1-overview::smooth((m.progress-.72f)/.24f));
            m.progress=absorption.phase;
            return m;
        }
        ComPtr<ID2D1Bitmap1> preview;
        float gap()const{return closed?overview::smooth((flight.progress-.08f)/.69f):0.f;}
    };
    struct Navigation {
        Spring drawer,overview,offset,trail,panY,quick{1},home{1};
        bool wide=false;
        Spring panX;
        int arranged=0;
        float arrangedW=0,arrangedH=0;
        Rect selectedFace{};
        float selectedLift{};
        IslandLanding landingMotion;
        Rect launchCard{};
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
            return i>=0&&i<int(order.size())&&!order[i].closed;
        }
        Spring horizon;
        float orbit=0;
        float holeRadius(float width)const{return std::clamp(width*.056f,32.f,51.f);}
        int sign=1;
        float stride=1,backdrop=0;
        double snapAt=0;
        bool menu=false,recent=false,swapping=false;
        bool active()const{return menu||recent;}
        bool inOverview()const{return overview.unit()>.001f&&!order.empty();}
        static constexpr float opaqueAt=.76f;
        bool landing()const{return home.active();}
        bool covered()const{return !landing()&&inOverview()&&backdrop>=opaqueAt;}
        bool visible()const{return active()||drawer.unit()>.001f||overview.unit()>.001f;}
    } pages;
    bool resumePending=false,watchUnlock=false;
    DisplayActivity displayActivity;
    HPOWERNOTIFY displayNotifications{};
    void displayChanged(bool lockEvent,bool suspended);
    void updateProgressTimer(bool visible);
    float entryProgress(float order)const;
    void arriveHome();
    void toggleDrawer(bool);
    void toggleOverview(bool);
    void flickHome(double speed);
    void chooseRecent(int);
    void forgetRecent(int,double speed=0,double delay=0);
    void clearRecent();
    void captureItems();
    void stepRecent(int);
    void quickSwitch(int direction,float start=0);
    void slidePages();
    void recentOrder();
    void navigationMotion();
    void navigationLayers();
    void drawDrawer();
    void drawOverview();
    void homeIndicator(Rect area);
    // The outgoing frame is painted once on the native target before the
    // layout flips. The incoming frame stays live until the wave settles.
    struct StyleReveal {
        Canvas::Layer before,after;
        bool pending{},toMusic{};
        float progress{};
        bool active()const{return pending||before.bitmap;}
    } styleReveal;
    void applyInterfaceStyle(bool music);
    struct Guide {
        // Stable step numbers allow a paused setup to move between editions.
        enum Step:int {Look,Startup,Folder,AudioIO,Remix,Account,Support,Done,Welcome,Layout};
        // Saved drafts and --setup-step use Step IDs, never the display order.
        static constexpr Step order[]{Welcome,Layout,Look,Folder,AudioIO,
#if YADA_FULL
            Remix,
#endif
            Startup,Account,Support,Done};
        static constexpr int available(int step){return !fullEdition&&step==Remix?Startup:step;}
        static constexpr bool resumable(int draft){
            return draft>0&&draft<=Layout+1&&draft-1!=Done;
        }
        static constexpr int page(int step){
            return int(std::ranges::find(order,available(step))-order);
        }
        static constexpr int next(int step,int delta){
            return order[std::clamp(page(step)+delta,0,int(std::size(order))-1)];
        }
        enum Command:Id {Skip,Back,Next,Grip,Glass,Motion,SignIn,Import,Output,Input,Donate,Restart,Pause,
                         LaunchTray,CloseTray,LaunchPlay,Compact,Gain,ManualMix,AutoMashup,AutoVina,PreviewFolder,TestSound,RemoveFolder,LookSystem,LookLight,LookDark,MaterialLayout,MusicLayout};
        bool active{},closing{},down{},dragging{};
        int step=Welcome,from=Welcome;
        Spring open,fan;
        float progress=1,origin{},start{},last{},velocity{};
        double stamp{};
        bool paused{},lifting{};
        enum class Peek {None,Lowering,Holding,WaitingForRelease,Returning};
        Peek layoutPeek=Peek::None;
        static constexpr UINT_PTR peekTimer=61;
        static constexpr UINT peekMs=1500;
        bool peeking()const{return layoutPeek!=Peek::None;}
        bool coversPlayer()const{
            return active&&layoutPeek!=Peek::Holding&&layoutPeek!=Peek::WaitingForRelease;
        }
        struct Sleeve {Id id{};double arrived{};};
        struct MusicFolder {
            Str name,prefix;
            std::unordered_set<Id> tracks;
            Ids samples;
            std::array<Sleeve,3> sleeves{};
            Spring fan{.52};
            Spring center,top,side;
            bool placed{};
        };
        std::vector<MusicFolder> folders;
        ScrollMotion grid;
        Rect viewport{};
        bool revealAdded{},folderOnly{},reflow{};
        int pinnedFolder=-1;
        std::shared_ptr<SoundCheck> test;
        bool testError{};
        Canvas::Layer player,oldPage,newPage;
        void release(){player={};oldPage={};newPage={};}
        bool playerVisible()const{return coversPlayer()&&(open.unit()<1||step==Done);}
        bool busy()const{return peeking()||closing||step==Done||progress<1;}
    } guide;
    bool glassEnabled=true,highContrast=false;
    void startGuide(bool folderOnly=false);
    void loadFolders();
    void saveFolders();
    void removeFolder(DialogLayer& layer);
    void startSoundCheck();
    void stopSoundCheck();
    void pollSoundCheck();
    void addGuideFolders(Paths paths,bool restore=false);
    void indexGuideFolders(const Ids& ids);
    void folderGrid(Rect area,bool night,bool interactive);
    void rememberGuide(bool pause);
    void resumeGuide(float y);
    void advanceGuide();
    void drawGuide();
    void setupPage(int step,float top,bool interactive);
    void setupControls(int step,float top,bool interactive);
    void setupAction(Id command,int slot=0);
    bool setupGesture(UINT msg,float x,float y);
    void setupKey(UINT vk,bool shift);
    void recentHandle(Rect area,float hover,float press,Color ink);
    void switchDestination(size_t);
    std::vector<Str> tunerArtists;
    std::stop_source stationRequest;
    int variety=1;
    void openTuner();
    Ids stationPreview;
    void buildStation(bool preview=false);
    void refreshRecentPreview();
    float discoveryLinks(float x,float y,float w);
    flow::Pose rankedCard(Rect,Id,int slot,bool dial);
    float speedDialView(float x,float y,float w);
    float moodsGrid(float x,float y,float w,size_t first,size_t count);
    float releaseGrid(float x,float y,float w,size_t first,size_t count);
    void likedArtwork(Rect,float radius,float hover);
    void moodArt(Control&,Rect,View name,int variant,bool compact,float parallax=0);
    float detailHero(float x,float y,float w,View caption,View subtitle,View image);
    enum class ArtistLayout {Hero,Tile,Row};
    struct ArtistPhoto {Id id{};View url{};std::span<const Id> members{};bool browse=true;};
    struct ArtistColors {Color shade,accent;};
    struct ArtistPalette {
        Id artist{};
        uint32_t seed{};
        bool dark{};
        Theme previous{},target{};
        double changed{};
    };
    ArtistPalette artistPalettes[2];
    Theme artistTheme(View name,ArtistPhoto photo);
    void applyArtistPageTheme();
    static void framePortrait(Pixels&);
    ArtistPhoto artistPhoto(const yt::Entry&,View image)const;
    ArtistPhoto creditPhoto(const ArtistCredit&,const Track*,std::shared_ptr<CreditPhotos>&,bool onScreen);
    ArtistPhoto channelPhoto(const Str& channelId,View name,std::shared_ptr<CreditPhotos>&,bool onScreen);
    ArtistPhoto artistPhoto(const Ids&)const;
    ArtistColors artistImage(Rect,View,ArtistPhoto,ArtistLayout);
    void artistTile(Control&,Rect,View name,View info,ArtistPhoto,bool topResult=false,
                    std::optional<groups::Corners> outline={});
    void artistCaption(Rect,View name,View info,ArtistColors);
    void artistButtons(Rect,std::span<const Part>,ArtistColors);
    float artistPage(View name);
    float artistReleases(float y,int section=-2);
    void artistRecord(Rect area,View name,ArtistColors colors,Control& control,Id coverId,View url,bool live);
    bool validRecord(Action)const;
    void movingRecord();
    void recordLabel(Rect,Id,View,float);
    struct Drag {
        enum class Type {
            None,Pending,Ignore,PageScroll,PanelLyrics,MenuScroll,PreviewList,Carousel,Reorder,Shade,Back,Tabs,Artwork,Player,VideoSwitch,Island,
            Rail,Drawer,Indicator,Overview,Quick,PanCards,RemoveCard,QueueSheet,QueueList,QueueChips,EffectsList,QueueOrder,QueueSwipe,Tonearm,Record
        } type=Type::None,horizontal=Type::None,vertical=Type::None;
        bool active=false,interrupted=false,shadeWasOpen=false,pull=false;
        Action record;
        Rect recordFrom;
        vinyl::Arm grip;
        Id cueTrack{};
        float x{},y{},lastX{},lastY{},initial{};
        DWORD started{},timestamp{};
        double velocity{};
        overview::Swipe across,lift;
        Action previous,next;
        Action swipeRow;
        float swipeWidth{};
        bool swipeTray{},orderMoved{};
        int carousel=-1,slot=-1;
        struct QueueHold {
            QueueSlice slice;
            std::shared_ptr<const lan::Queue> order;
            Id track{};
            int from=-1,to=-1;
            unsigned session{},revision{};
            bool cover{};
        } hold;
    } drag;
    struct RailMotion {
        struct Card { int slot=-1; Canvas::Pane pane; std::shared_ptr<Ordering> ordering; };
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
    std::array<rail::Splash,rail::count> railSplashes{};
    struct PluginDrop { uint64_t key{}; rail::Splash splash; };
    std::array<PluginDrop,4> pluginDrops{};
    void railSymbol(Rect,wchar_t,Color,Color,float,float,float,float,float);
    gesture::WheelTabs wheelTabs;
    gesture::WheelStream wheelStream;
    void finishGesture(float dx,float dy,DWORD elapsed);
    struct SortDrag {
        int from=-1,to=-1,settling=-1;
        Id id{};
        float grab{},y{};
        Spring lift;
        std::unordered_map<int,Spring> neighbors;
    } reorder;
    RowMotion pageRows,trayRows;
    struct SwipeRow {
        QueueSwipeMotion motion;
        Action row;
        A right=A::None;
        size_t count{},cursor{};
        unsigned session{},revision{};
        bool tray{};
        bool matches(Action a,bool inTray)const{
            return row.arg==a.arg&&row.slot==a.slot&&tray==inTray;
        }
    } queueSwipe;
    bool canSwipeQueue(Action row,bool tray)const;
    bool validQueueSwipe()const;
    bool beginQueueSwipe();
    void finishQueueSwipe(double velocity);
    void commitQueueSwipe(int direction,double velocity=0);
    void advanceQueueSwipe();
    struct QueueReveal {
        App* owner{};
        Rect saved;
        float lift{};
        QueueReveal(App&,Rect&,Id,int,bool,bool enabled=true);
        ~QueueReveal();
    };
    static constexpr UINT_PTR queueHoldTimer=48;
    static constexpr UINT queueHoldMs=320;
    bool armQueueHold(float x,float y,bool room);
    bool validQueueHold(const Drag::QueueHold&)const;
    void beginQueueHold();
    void updateQueueHold(float y,bool scrollEdge);
    void finishQueueHold(const Drag&,bool commit);
    int heldQueueRow(bool room)const;
    float queueRowTop(bool room,int index,Rect view,float step,float height);
    void queueEdit(int from,int to,int oldCursor);
    struct EqualizerMotion {
        std::array<Spring,10> bands{};
        Spring power,graph;
        bool curve=false;
    } eq;
    UINT wheelLines=3,wheelChars=3;
    float thumbOffset=0;
    UINT touchId{};
    Rect menuList{};
    Rect mainRect{},playerRect{},artRect{},flyFrom{},bar{},popup{};
    float lastWidth=0;
    bool cachedFrame=false,recordFrame=false,playbackOnly=false;
    int cachedSecond=-1;
    Rect waveBounds{},meterBounds{},meterClip{};
    void animatedLayer();
    void post(Call,DuringClose=DuringClose::Discard,bool invalidates=true);
    void drain(bool firstFrame=false);
    void load();
    struct Hydration;
    void restore(ResumeState);
    void hydrate(Hydration);
    void restorePosition();
    void shutdown();
    void scan(Paths paths,bool play);
    void saveTrack(Id);
    enum class OrderChange {Contents,Reorder};
    void saveOrder(const Str&,const Ids&,OrderChange);
    void saveList(const Str& name,OrderChange change=OrderChange::Contents);
    void saveQueue(bool keepRadio=false,OrderChange change=OrderChange::Contents);
    void persist(Id changedBookmark=0);
    void openExternal(Str target,Str error);
    void openExternal(Str target,std::function<void(bool)> done);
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
    void performAction(Action);
    void context(Action)override;
    void lostFocus()override;
    void adjust(Action,double,bool)override;
    Track* song(Id);
    Track* active(){return song(current);}
    bool available(Id id);
    void start(Ids source,size_t index=0,bool shuffle=false,Call started={},uint64_t checkedAt=0);
    void startRadio(Id id);
    void moveTo(size_t index,double from=0,bool play=true,bool loadDeckA=false);
    void switched(bool count);
    void play();
    void skip(int delta,bool natural=false);
    Source nextSong();
    void seek(double seconds);
    void syncNext();
    void readLines(bool manual=false);
    void setLyrics(Lyrics);
    void onlineLyrics();
    void mediaUpdate();
    void applyFx();
    void setVolume(float value);
    void volumeBar(Rect hit,float s=1);
    void setScroll(double value,bool animate=true);
    void wheel(int delta,bool fine=false,bool horizontalAxis=false);
    void scrollSettings();
    void breakFollow(bool side=false);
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
    void albumCard(Control&,Id,View url,Rect,float radius,float drift,bool online=false,bool clipped=false);
    float homeTop(float x,float y,float w);
#if YADA_NEW_YEAR
    static constexpr UINT_PTR yearTimer=83,seasonTimer=84;
    void syncSeason();
    float newYearHome(float x,float y,float w);
#if YADA_FULL
    void drawNewYearRefresh();
#endif
    struct YearWelcome {
        bool enabled=true,scanning{},preparing{},attempted{},announced{},paused{};
        int year{},heard{};
        size_t count=SIZE_MAX;
        uint64_t revision{};
        Id track{},anchor{};
        unsigned generation{},stamp{};
        std::stop_source cancel;
#if YADA_FULL
        bool trial{};
        View label()const{return !trial?L"Try remix":stamp?L"Stop remix":L"Cancel";}
#endif
    } welcome;
#if YADA_FULL
    void previewWelcome();
    void blendWelcome(Source);
#endif
    void yearTick();
    void endWelcome();
    void heardWelcome(const Track&);
    void loadYearMix();
    void mergeYearMix();
    const Ids& yearMix()const;
    void yearAction(Action);
#endif
    float localHome(float x,float y,float w);
    float homeSection(float x,float y,float w,size_t section);
    float mixTiles(float x,float y,float w);
    Rect presentedPage()const;
    static constexpr float paneRadius=24.f,paneGap=4.f,framePad=6.f;
    groups::Corners paneCorners(Rect page,int index=0,float outer=paneRadius)const;
    void pageLayer();
    void controlMotion();
    void controlCenter();
    void controlTrigger(Control&);
    void controlContent(Rect panel,float progress);
    void settingsLayer();
    void toggleControls(bool open);
    void openPanelSettings();
    bool sidePlayer(Page page)const{return !canvas.bigSur&&current&&!mini&&canvas.w()>=1030&&!bottomPlayer(page)&&!extensions.dockBottom();}
    Rect pageBounds(float split)const;
    Rect pageContent()const{
        if(canvas.bigSur)return TitleBar::content(mainRect,canvas.h(),current!=0);
        float inset=std::min(mainRect.h,TitleBar::materialTop);
        return {mainRect.x,mainRect.y+inset,mainRect.w,mainRect.h-inset};
    }
    Rect dockOrigin{};
    void pageMotion(bool back,Page next);
    void render();
    void layout();
    Rect drawerButtonRect()const;
    void drawerButton();
    void chrome();
    void musicBar();
    bool continuousPage()const{
        return dest.page!=Page::Osu;
    }
    void windowButtons(Rect first,float progress,Color playerInk);
    void navigation();
    void musicRail(const rail::Track& track);
    void pluginRail(float w);
    void body();
    void tuner();
    void heading(View title,wchar_t icon=0);
    void empty(wchar_t icon,View title,View subtitle,Action action={},View command={});
    void list(float y,const Ids&,bool isQueue=false,bool history=false);
    void row(Rect,Id,size_t,bool isQueue=false,bool history=false,float progress=1);
    void collections(float y);
    float collectionIntro(float x,float y,float w);
    void library();
    void preferences();
    void accountCard(Rect,bool compact);
    void themePicker(Rect);
    void aboutPage(float x,float& y,float w,bool compact);
    void stats();
    void bookmarks();
    void lyricView();
    void player(Rect bottom,Rect side,Rect full,taskbar::Flight* flight=nullptr);
    void transport(Rect r,taskbar::Flight* flight=nullptr,float emphasis=0);
    void seekBar(Rect r);
    void cover(Id,Rect,float radius,bool full=false,bool folderTile=false);
    void queueCover(Id,int size,bool full);
    bool drawArt(size_t,Rect,float,float focusY=.5f);
    void substituteArt(Id,Rect,float,bool folderTile=false);
    void pruneArtworkHints();
    void uploadArt(size_t,Pixels&,int requested);
    void overlay(DialogLayer&,size_t level);
    void devicePanel(DialogLayer&,Rect);
    void deckLibrary(DialogLayer&,Rect,bool);
    void voiceLevelsPanel(DialogLayer&,Rect);
    void singerLevelsPanel(DialogLayer&,Rect);
    View deviceTitle(const DialogLayer&)const;
    void shortcutPanel(DialogLayer&,bool active);
    void shortcutHeader(DialogLayer&,float scale,float margin,float top,bool active);
    void cornerButton(Rect);
    float songStride()const{return canvas.bigSur?68.f:58.f;}
    void streamLink();
    void openMusicInBrowser(Str url);
    std::stop_source operations;
    void editField(Rect,View,Action,bool selected);
    void editText(Rect,View,Color ink,Color accent);
    void addBookmark();
    void validateScenario();
    void beginScroll(float y,float bottomInset=0);
    void endScroll(float bottom);
    void guideScroll(ScrollMotion&,Rect track,View name,float opacity);
    static LRESULT CALLBACK proc(HWND,UINT,WPARAM,LPARAM);
    LRESULT handle(UINT,WPARAM,LPARAM);
public:
    App(Config,double);
    ~App();
    int run(HINSTANCE,int);
    bool resettingProfile()const{return resetRequested;}
    bool restartingForUpdate()const{return restartRequested;}
};
}
