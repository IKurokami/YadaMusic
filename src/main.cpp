#include "ui/windows.h.inl"
#if YADA_NEW_YEAR
#include "ui/year_welcome.h"
#endif
#include "ui/shortcut_key.h"
#include "ui/updates.h"
#include "plugins/runtime.h"
#include "cadence.h"
#include "background_work.h"
#include "ui/playback_motion.h"
#include "startup.h"
#include "memory_report.h"
#include "ui/music_site.h"
#include <dwmapi.h>
#include <shellapi.h>
#include <shlobj.h>
#include <windowsx.h>
#include <wtsapi32.h>
#include <roapi.h>
#include <fstream>
#include <dcomp.h>
#include "taskbar/edge.h"
#include "taskbar/context_menu.h"
#include "taskbar/labels.h"
#include "ui/taskbar_flight.h"
#include "taskbar/backdrop.h"


#include "ui/cover_frame.h"
namespace pm {
#include "ui/taskbar_panel.inl"
#include "ui/desktop_launch.inl"
App::App(Config c,double start):cfg(std::move(c)){
#if YADA_NEW_YEAR
    SYSTEMTIME local{};GetLocalTime(&local);
    season::active=midnight::newYearsDay(local);
#endif
    metrics.start=start;
    playback.lookup=[this](Id id){return song(id);};
}
App::~App(){shutdown();}
void App::refreshUpdate(){
    auto version=updates::readyVersion();
    if(version==updateVersion)return;
    updateVersion=std::move(version);
    request();
    if(updateVersion.empty()){
        if(dialog()==Dialog::UpdateReady)hide();
        return;
    }
    Str message=L"YadaMusic "+updateVersion+L" is ready. Restart to update.";
    if(!trayActive){showToast(message,6);return;}
    NOTIFYICONDATAW data{};
    data.cbSize=sizeof(data);data.hWnd=hwnd;data.uID=2;
    data.uFlags=NIF_INFO;
    data.dwInfoFlags=NIIF_INFO|NIIF_NOSOUND|NIIF_RESPECT_QUIET_TIME;
    wcscpy_s(data.szInfoTitle,L"Update ready");
    wcscpy_s(data.szInfo,message.c_str());
    Shell_NotifyIconW(NIM_MODIFY,&data);
}
void App::checkOnOpen(){
    if(cfg.hidden||cfg.preview||cfg.exercise||cfg.seconds||updates::root().empty())return;
    refreshUpdate();
    if(updateVersion.empty())updates::checkForUpdates(hwnd,shellWorker,updates::Trigger::Startup);
}
void App::syncTrayIcon(){
    if(!trayActive||closing)return;
    if(!taskbarPlayer.visible()){
        if(!setTray(true))showPlayer();
        return;
    }
    NOTIFYICONDATAW data{};
    data.cbSize=sizeof(data);data.hWnd=hwnd;data.uID=2;
    Shell_NotifyIconW(NIM_DELETE,&data);
}
bool App::setTray(bool enable){
    NOTIFYICONDATAW data{};
    data.cbSize=sizeof(data);data.hWnd=hwnd;data.uID=2;
    if(!enable){
        if(trayActive)Shell_NotifyIconW(NIM_DELETE,&data);
        if(!trayProperty.empty()&&(!startInTray||closing))RemovePropW(hwnd,trayProperty.c_str());
        trayActive=false;
        return true;
    }
    data.uFlags=NIF_ICON|NIF_TIP|NIF_MESSAGE;
    data.uCallbackMessage=trayMessage;
    data.hIcon=reinterpret_cast<HICON>(GetClassLongPtrW(hwnd,GCLP_HICONSM));
    if(!data.hIcon)data.hIcon=LoadIconW(nullptr,IDI_APPLICATION);
    wcscpy_s(data.szTip,YADA_FULL?L"YadaMusic Full":L"YadaMusic Lite");
    if(!taskbarPlayer.visible()&&!Shell_NotifyIconW(NIM_ADD,&data)&&!Shell_NotifyIconW(NIM_MODIFY,&data))return false;
    stopSoundCheck();
    trayActive=true;
    SetPropW(hwnd,trayProperty.c_str(),HANDLE(1));
    return true;
}
void App::showPlayer(){
    const bool fromTray=trayActive;
    if(!initialized){
        canvas.init(hwnd,false);
        scale=canvas.dpi/96;
        initialized=true;
        metrics.accelerated=metrics.graphics=now()-metrics.start;
        updateTheme(true);
    }
    setTray(false);
    canvas.occluded=false;
    ShowWindow(hwnd,IsIconic(hwnd)?SW_RESTORE:SW_SHOW);
    // A hidden startup hint can override the first ShowWindow of a tray session.
    if(fromTray&&!IsWindowVisible(hwnd))ShowWindow(hwnd,SW_SHOW);
    SetForegroundWindow(hwnd);
    if(fromTray)checkOnOpen();
    if(restored&&dest.page==Page::Home&&!dest.music)loadMusic();
    if(current&&!textWaiting&&lyrics.lines.empty())readLines();
    request();
}
void App::trayEvent(LPARAM event){
    if(taskbarHover.menu||(!trayActive&&event!=WM_CONTEXTMENU))return;
    if(event==WM_LBUTTONUP||event==WM_LBUTTONDBLCLK||event==NIN_BALLOONUSERCLICK){showPlayer();return;}
    if(event!=WM_RBUTTONUP&&event!=WM_CONTEXTMENU)return;
    auto menu=CreatePopupMenu();
    if(!menu)return;
    AppendMenuW(menu,MF_STRING,1,L"Open YadaMusic");
    if(!updateVersion.empty())AppendMenuW(menu,MF_STRING,6,L"Restart to update…");
    AppendMenuW(menu,MF_SEPARATOR,0,nullptr);
    auto flags=MF_STRING|(current?0:MF_GRAYED);
    AppendMenuW(menu,flags,2,L"Previous");
    AppendMenuW(menu,flags,3,playing||playPending?L"Pause":L"Play");
    AppendMenuW(menu,flags,4,L"Next");
    AppendMenuW(menu,MF_SEPARATOR,0,nullptr);
    AppendMenuW(menu,MF_STRING,5,L"Exit");
    SetMenuDefaultItem(menu,1,FALSE);
    // TrackPopupMenu pumps messages. Keep both tray and slot hover suppressed
    // until the menu closes and the pointer starts a new visit.
    taskbarHover.menu=true;
    updateTaskbarPanel(true);
    POINT point{};GetCursorPos(&point);
    int choice;
    {
        taskbar::ContextMenu popupGuard(hwnd,menu);
        choice=TrackPopupMenu(menu,TPM_RETURNCMD|TPM_RIGHTBUTTON,point.x,point.y,0,hwnd,nullptr);
    }
    DestroyMenu(menu);PostMessageW(hwnd,WM_NULL,0,0);
    taskbarHover.dismiss(taskbarPlayer.anchor());
    taskbarHover.menu=false;
    switch(choice){
    case 1:showPlayer();break;
    case 2:skip(-1);break;
    case 3:play();break;
    case 4:skip(1);break;
    case 5:trayExit=true;PostMessageW(hwnd,WM_CLOSE,0,0);break;
    case 6:showPlayer();action(A::UpdateReady);break;
    }
}
void App::shutdown(){
    if(closing.exchange(true))return;operations.request_stop();
    pluginStop();
    desktopLaunch.reset();taskbarPanel.reset();
    // Capture actual shell visibility while the bridge still owns its slot.
    // Hidden test windows may have the preference on without a live client.
    if(!cfg.report.empty()){
        auto status=cfg.report;
        status+=L".taskbar.txt";
        writeText(status,!taskbarEnabled?L"off":cfg.hidden||cfg.preview?L"hidden":taskbarPlayer.status());
    }
    taskbarPlayer.enable(hwnd,false);
#if YADA_NEW_YEAR
    welcome.cancel.request_stop();
#endif
    mediaArtRequest.request_stop();
    if(trayActive)setTray(false);
    if(hwnd&&!trayProperty.empty())RemovePropW(hwnd,trayProperty.c_str());
    if(footprint::log&&initialized)canvas.recordMemory("beforeClose");
    KillTimer(hwnd,updates::timer);
    KillTimer(hwnd,memoryTimer);KillTimer(hwnd,diagnosticTimer);
    filePicker.shutdown();
    stopRoomScan();
    stopSoundCheck();
    KillTimer(hwnd,devicesTimer);
    KillTimer(hwnd,Guide::peekTimer);
    if(scanningDevices||endpoints.ready||deviceError)
        deviceWorker.enqueue([this]{deviceMonitor.reset();});
    if(watchUnlock){WTSUnRegisterSessionNotification(hwnd);watchUnlock=false;}
    if(displayNotifications)UnregisterPowerSettingNotification(std::exchange(displayNotifications,nullptr));
    pageRequest.request_stop();suggestionRequest.request_stop();lyricRequest.request_stop();accountRequest.request_stop();
    radioRequest.request_stop();primeRequest.request_stop();previewRequest.request_stop();previewArtRequest.request_stop();
#if YADA_FULL
    pulse.request.request_stop();
#endif
    for(auto& deck:decks.deck)deck.stop.request_stop();
    decks.contact.stop.request_stop();
    together.artRequest.request_stop();
    if(dialog()==Dialog::Together&&!together.room)saveRoomProfile();
#if YADA_FULL
    if(videoPlayer){videoPlayer->stop();videoPlayer.reset();}
#endif
    restoreLocalPlayer();
    together.room.reset();
    if(audio){
        if(playing)position=audio->position;
        persist();audio->close();
    }
    deviceWorker.finish();
    site.reset();editor.release();automation.reset();
    if(mediaRequested)mediaWorker.enqueue([this]{media.reset();});
    mediaWorker.finish();
#if YADA_FULL
    tempoWorker.finish();
#endif
    shellWorker.finish(true);
    pendingSort.reset();shuffling.reset();
    ++pruneRevision;
    finishMusicCleanup();
    sortWorker.finish(true);shuffleWorker.finish(true);
    // Retired rooms own the last readers of audio->broadcast. Drain their
    // cleanup on the scanner thread before the player can be destroyed.
    roomScanner.finish();pictures.finish(true);files.finish();network.finish(true);
#if YADA_FULL
    tickTake(true);
    decks.session.cancel.request_stop();
    decks.session.worker.finish(true);
#endif
    decks.worker.finish(true);
    decks.clips.finish(true);
#if YADA_FULL
    pulse.indexRequest.request_stop();pulse.indexer.finish(true);pulse.worker.finish(true);
#endif
    catalogWorker.finish(true);suggestionWorker.finish(true);lyricWorker.finish(true);accountWorker.finish(true);radioWorker.finish(true);
    previewWorker.finish(true);
    for(auto& worker:artworkWorkers)worker.finish(true);
    if(audio&&provider&&!cfg.report.empty())metrics.write(cfg.report,*audio,canvas.software,searchMs,provider->stats());
}
void App::updateProgressTimer(bool windowVisible){
    if(!hwnd)return;
    if(!closing&&displayActivity.progressTimer(playing,reduce,windowVisible))
        SetCoalescableTimer(hwnd,3,300,nullptr,24);
    else KillTimer(hwnd,3);
}
void App::displayChanged(bool lockEvent,bool suspended){
    if(closing||!displayActivity.change(lockEvent,suspended))return;
    updateProgressTimer(IsWindowVisible(hwnd)&&!IsIconic(hwnd));
    if(displayActivity.asleep()){
        taskbarHover.dismiss(taskbarPlayer.anchor());
        scheduleTrim();
    }else{
        canvas.occluded=false;
        request();
    }
    if(initialized&&loaded)syncVideo();
}
void App::scheduleTrim(){
    if(trimPending||cfg.preview||closing||!hwnd)return;
    trimPending=SetCoalescableTimer(hwnd,memoryTimer,retentionMs,nullptr,150)!=0;
}
void App::releaseIdle(bool pressure){
    if(closing||!initialized||cfg.preview)return;
    const bool minimized=trayActive||IsIconic(hwnd)!=FALSE||displayActivity.asleep();
    if(!pressure&&taskbarPanel&&taskbarPanel->mounted&&!taskbarPanel->dead&&
       (taskbarPanel->reveal.active()||taskbarPanel->wakePending)){
        scheduleTrim();return;
    }
    if(!minimized&&(pressed||touching||drag.active||scroll.active()||nav.active()||
            pages.overview.active()||backPreview||editor.composing()||
            HIWORD(GetQueueStatus(QS_INPUT|QS_SENDMESSAGE)))){
        scheduleTrim();return;
    }
    // Discard only reproducible surfaces. The prior page and transition
    // snapshots can still be the source of a reverse gesture after restore.
    const bool rebuild=minimized&&!sidebar.active&&!pages.visible()&&!shade.visible()&&!peek.key&&
        !nav.active()&&!backPreview&&!pullRefresh.active()&&!modal&&!roomInFlight()&&!drag.active;
    if(rebuild){
        cachedFrame=recordFrame=peek.cached=false;
        together.discardSurfaces();
    }
    if(minimized)artworkBudget.retire(unsigned(metrics.presents),current,true);
    const bool quiet=!minimized&&!moving&&!dirty&&!playing&&!playPending&&!importing&&
        !pulse.live()&&pending.empty()&&now()-std::max(lastInteraction,lastFrame)>.5;
    canvas.freeIdle(minimized,pressure,rebuild,current,retentionMs,quiet);
    const bool listening=playbackOnly&&playing&&!minimized&&!dirty&&!playPending&&!importing&&
        !pulse.active()&&pending.empty()&&now()-lastInteraction>1;
    const bool optimize=loaded&&((!startupHeapReleased&&(quiet||listening||minimized))||pressure);
    if(optimize||((minimized||pressure)&&restored)){
        // Release SQLite pages on their owner thread before asking the
        // heap to return unused blocks. Never page out live audio buffers.
        startupHeapReleased|=optimize;
        files.enqueue([this,optimize,release=restored&&(minimized||pressure)]{
            BackgroundWork priority(BackgroundWork::Kind::Maintenance);
            if(release)store.releaseCache();
            if(!optimize)return;
            HEAP_OPTIMIZE_RESOURCES_INFORMATION info{HEAP_OPTIMIZE_RESOURCES_CURRENT_VERSION,0};
            HeapSetInformation(GetProcessHeap(),HeapOptimizeResources,&info,sizeof(info));
        });
    }
    if((minimized||pressure)&&startupCacheReady){
        network.enqueue([this]{
            BackgroundWork priority(BackgroundWork::Kind::Maintenance);
            provider->releaseMemory();
        });
    }
    if(footprint::log)canvas.recordMemory(minimized?"minimized":pressure?"pressure":"idleTrim");
}
bool App::canSwitchGraphics(){
    return pendingGraphics&&!trayActive&&!displayActivity.asleep()&&!closing&&!finishingQueue&&!IsIconic(hwnd)&&!inputStamp&&!pressed&&!touching&&
        !drag.active&&!sidebar.active&&scrub<0&&!textDragging&&GetCapture()!=hwnd&&!editor.composing()&&
        !pulse.live()&&!peek.key&&!pages.inOverview()&&!nav.active()&&
        (!canScroll||!scroll.active())&&(!dialogDepth||!menuScroll().active());
}
void App::resetGraphics(){
    storeMotionState={};
    desktopLaunch.reset();
    guide.release();
    if(styleReveal.pending)applyInterfaceStyle(styleReveal.toMusic);
    styleReveal={};
    pullRefresh={};
    for(auto& d:backstack)d.preview.Reset();
    for(auto& card:pages.order)card.preview.Reset();
    for(auto& card:sidebar.cards)card={};
    dest.preview.Reset();
#if YADA_LYRIC_EFFECTS
    stage.renderer.clear();
#endif
    cachedFrame=recordFrame=peek.cached=false;
    previewSlide={};
    together.discardSurfaces();
    bool switching=bool(pendingGraphics);
    canvas.recover(std::move(pendingGraphics));
    if(cfg.dpi){
        RECT client{};GetClientRect(hwnd,&client);
        canvas.resize(client.right,client.bottom,96*scale);
    }
    if(!switching)noArt.clear();
    metrics.accelerated=now()-metrics.start;
    request();
}
int App::run(HINSTANCE instance,int show){
    taskbar::DesktopHost taskbarHost;
#if YADA_FULL
    if(!cfg.deckProject.empty()){
        cfg.width=1536;cfg.height=864;cfg.dpi=cfg.dpi==160||cfg.dpi==240?cfg.dpi:120;cfg.hidden=cfg.preview=true;
        cfg.report.clear();
        if(cfg.deckAudio)return renderDeckSet();
    }
#else
    if(!cfg.deckProject.empty())return 1;
#endif
    // This is a real audio session, distinct from muted automation windows.
    startInTray=GetFileAttributesW((cfg.root/L"start-in-tray").c_str())!=INVALID_FILE_ATTRIBUTES;
    bool ordinary=!cfg.hidden&&!cfg.preview&&cfg.paths.empty()&&cfg.page==Page::Home&&
        !cfg.focusSearch&&!cfg.listen&&!cfg.controls&&!cfg.drawer&&!cfg.overview&&!cfg.audioDevices&&
        cfg.startTrack<0&&cfg.seconds==0&&!cfg.exercise;
#if YADA_FULL
    ordinary=ordinary&&!cfg.osuLibrary&&!cfg.osuSong;
#endif
    if(!cfg.hidden){
        taskbarCreated=RegisterWindowMessageW(L"TaskbarCreated");
        trayProperty=std::format(L"YadaMusic.Tray.{}.{}",YADA_FULL,stableId(lower(cfg.root.lexically_normal().native())));
        if(ordinary){
            HWND existingWindow=nullptr;
            while((existingWindow=FindWindowExW(nullptr,existingWindow,L"YadaMusic.Desktop",nullptr))){
                if(!GetPropW(existingWindow,trayProperty.c_str()))continue;
                DWORD pid{};GetWindowThreadProcessId(existingWindow,&pid);AllowSetForegroundWindow(pid);
                if(PostMessageW(existingWindow,restoreMessage,0,0))return 0;
            }
        }
    }
    const bool background=ordinary&&startInTray&&!cfg.afterUpdate;
    // Reuse the shell STA for immutable DirectWrite resources. No window
    // or device-bound object crosses the thread boundary.
    std::shared_ptr<Canvas::FontJob> fonts;
    if(!background&&!cfg.preview&&!GetEnvironmentVariableW(L"YADAMUSIC_SYNC_FONTS",nullptr,0)){
        fonts=std::make_shared<Canvas::FontJob>();
        try{shellWorker.enqueueInteractive([fonts]{fonts->prepare();});}
        catch(const std::system_error&){fonts.reset();}
    }
    constexpr auto cls=L"YadaMusic.Desktop";
    WNDCLASSEXW wc{sizeof(wc)};
    wc.hInstance=instance;wc.lpszClassName=cls;wc.lpfnWndProc=proc;
    wc.hIcon=LoadIconW(instance,MAKEINTRESOURCEW(1));wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);
    wc.hIconSm=static_cast<HICON>(LoadImageW(instance,MAKEINTRESOURCEW(1),IMAGE_ICON,
        GetSystemMetrics(SM_CXSMICON),GetSystemMetrics(SM_CYSMICON),LR_SHARED));
    wc.style=CS_DBLCLKS;
    if(!RegisterClassExW(&wc))throw std::runtime_error("Cannot register YadaMusic window");
    startup::log.windowClass=startup::ticks();
    RECT area{};SystemParametersInfoW(SPI_GETWORKAREA,0,&area,0);
    auto dpi=cfg.dpi?cfg.dpi:GetDpiForSystem();scale=dpi/96.f;
    int w=int(cfg.width*scale),h=int(cfg.height*scale);
    if(!cfg.hidden){w=std::min(w,int(area.right-area.left)-36);h=std::min(h,int(area.bottom-area.top)-36);}
    int x=(area.right+area.left-w)/2,y=(area.bottom+area.top-h)/2;
    auto window=CreateWindowExW(cfg.hidden?WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE:WS_EX_APPWINDOW,
        cls,L"YadaMusic",WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,
        x,y,w,h,nullptr,nullptr,instance,this);
    if(!window)throw std::runtime_error("Cannot create YadaMusic window");
    startup::log.window=startup::ticks();
    if(background)setTray(true); // Fall back to a visible player if Explorer is unavailable.
    // Only the native text editor accepts composition. The player is a
    // command surface, including while Telex or Number Key-based is active.
    ImmAssociateContext(hwnd,nullptr);
    MARGINS edges{0,0,0,1};DwmExtendFrameIntoClientArea(hwnd,&edges);
    DWM_WINDOW_CORNER_PREFERENCE corner=DWMWCP_ROUND;
    DwmSetWindowAttribute(hwnd,DWMWA_WINDOW_CORNER_PREFERENCE,&corner,sizeof(corner));
    COLORREF border=DWMWA_COLOR_NONE;
    DwmSetWindowAttribute(hwnd,DWMWA_BORDER_COLOR,&border,sizeof(border));
    startup::log.input=startup::ticks();
    audio=std::make_unique<Audio>(hwnd);
    startup::log.audio=startup::ticks();
#if YADA_FULL
    audio->vocalEngine=std::make_shared<vocals::Engine>(cfg.root/L"sing",[window=hwnd]{PostMessageW(window,WM_APP+58,0,0);});
    if(!cfg.preview&&!cfg.hidden)
        audio->tempoStorage={cfg.root/L"tempo-cache.db",[this](Call work){tempoWorker.enqueue(std::move(work));}};
    if(!cfg.deckProject.empty()){
        canvas.init(hwnd,false);
        canvas.resize(w,h,float(cfg.dpi));
        return renderDeckSet();
    }
#endif
    provider=yt::connect(cfg.root);
    startup::log.provider=startup::ticks();
    automation=std::make_unique<Accessibility>(hwnd);
    DragAcceptFiles(hwnd,TRUE);
    std::jthread graphics;
    auto startHardware=[&]{
        try{
            graphics=std::jthread([this](std::stop_token stop){
                auto gpuStart=startup::ticks();
                auto ready=Canvas::prepareHardware(stop,graphicsIdleAt);
                if(stop.stop_requested())return;
                post([this,ready=std::move(ready),stamp=now(),gpuStart,prepared=startup::ticks()]()mutable{
                    startup::log.gpuStart=gpuStart;startup::log.gpuPrepared=prepared;
                    if(!canvas.starting())return; // Device loss already replaced it.
                    if(ready){
                        if(footprint::log)canvas.recordMemory("prepared",ready);
                        metrics.hardwarePrepared=stamp-metrics.start;
                        pendingGraphics=std::move(ready);
                    }else{
                        canvas.keepSoftware();
                        metrics.accelerated=metrics.graphics;
                    }
                });
            });
        }catch(const std::system_error&){
            if(!canvas.starting())return;
            canvas.keepSoftware();
            metrics.accelerated=metrics.graphics;
        }
    };
    // Timing variants share one worker and the same sequenced handoff.
    wchar_t timing[16]{};
    auto timingSize=GetEnvironmentVariableW(L"YADAMUSIC_GPU_START",timing,16);
    View gpu=timingSize&&timingSize<16?View(timing,timingSize):View{};
    wchar_t bootstrap[16]{};
    auto bootstrapSize=GetEnvironmentVariableW(L"YADAMUSIC_BOOTSTRAP",bootstrap,16);
    bool direct=bootstrapSize&&bootstrapSize<16&&View(bootstrap,bootstrapSize)==L"hardware";
    if(!trayActive&&gpu==L"before"&&!direct&&!cfg.preview&&!GetEnvironmentVariableW(L"YADAMUSIC_WARP",nullptr,0))
        startHardware();
    load();scrollSettings();
    // Resolve the input module while the window thread starts drawing.
    // RichEdit creation, TSF activation and focus stay on the window thread.
    if(!trayActive&&!cfg.preview){
        try{
            shellWorker.enqueue([this]{
                if(editor.preload())post([this]{prepareText=!editor.handle();});
            });
        }catch(const std::system_error&){/* Bind loads RichEdit on demand. */}
    }
    startup::log.load=startup::ticks();
    themeMode=cfg.dark?2:cfg.light?1:0;panel.jump(0);
    if(!trayActive){
        canvas.init(hwnd,!cfg.preview,fonts.get());
        if(footprint::log)canvas.recordMemory("device");
        fonts.reset();
        metrics.graphics=now()-metrics.start;
        if(!canvas.starting())metrics.accelerated=metrics.graphics;
        if(cfg.dpi)canvas.resize(w,h,float(cfg.dpi));
        else scale=canvas.dpi/96;
        initialized=true;
    }
    // Use any resume state already posted while D3D was starting. Never
    // wait for a worker, a network response, or the complete track list.
    drain(true);
    startup::log.drained=startup::ticks();
    if(!restored)updateTheme(true);
    startup::log.theme=startup::ticks();
    if(!cfg.hidden&&!trayActive){
        // Expose the actual content without a compositor entrance fade.
        BOOL skipFade=TRUE;
        DwmSetWindowAttribute(hwnd,DWMWA_TRANSITIONS_FORCEDISABLED,&skipFade,sizeof(skipFade));
        ShowWindow(hwnd,show==SW_HIDE?SW_SHOWNOACTIVATE:show);
        if(!IsWindowVisible(hwnd)&&!cfg.report.empty())ShowWindow(hwnd,SW_SHOWNOACTIVATE);
    }
    if(cfg.focusSearch&&!cfg.preview){
        action(A::Search);
        cfg.focusSearch=false; // A later library completion must not steal focus.
    }
    if(gpu==L"during"&&canvas.starting()&&!graphics.joinable())startHardware();
    startup::log.shown=startup::ticks();
    collectingArtwork=!cfg.preview;
    render();
    collectingArtwork=false;
    updates::Watch updateWatch;
    if(!cfg.hidden&&!cfg.preview&&!cfg.exercise&&!cfg.seconds&&!updates::root().empty()){
        updateWatch.start();
        checkOnOpen();
    }
    if(initialized&&footprint::log){
        canvas.recordMemory("firstFrame");
        SetTimer(hwnd,diagnosticTimer,1300,nullptr);
    }
    if(!cfg.hidden&&!trayActive){
        BOOL enable=FALSE;
        DwmSetWindowAttribute(hwnd,DWMWA_TRANSITIONS_FORCEDISABLED,&enable,sizeof(enable));
    }
    // Each phase issues at most one worker request. The next wake is
    // folded into the existing input/frame wait, including at rest.
    enum class Job {Account, Graphics, Artwork, Devices, Unlock, Cache, Done};
    auto phase=Job::Account;
    Handle lowMemory,highMemory;
    // Only the synchronous initial render appends to this list.
    size_t nextCover=0;
    double serviceAt=now();
    auto service=[&]{
        auto next=phase;
        switch(phase){
        case Job::Account:
            accountBusy=false;
            accountAction({yt::Action::Restore});
            if(restored)prepareResume();
            next=Job::Graphics;
            break;
        case Job::Graphics:
            if(canvas.starting()&&!graphics.joinable())startHardware();
            next=Job::Artwork;
            break;
        case Job::Artwork:
            if(nextCover<initialArtwork.size()){
                auto submit=std::move(initialArtwork[nextCover++]);
                submit();
            }
            if(nextCover==initialArtwork.size()){
                initialArtwork.clear();
                next=Job::Devices;
            }
            break;
        case Job::Devices:
            startupScanReady=true;
            if(restored&&!scanningDevices&&!endpoints.ready&&!deviceError)scanDevices();
            next=Job::Unlock;
            break;
        case Job::Unlock:
            if(!cfg.hidden){
                watchUnlock=WTSRegisterSessionNotification(hwnd,NOTIFY_FOR_THIS_SESSION)!=FALSE;
                displayNotifications=RegisterPowerSettingNotification(hwnd,&GUID_SESSION_DISPLAY_STATUS,DEVICE_NOTIFY_WINDOW_HANDLE);
            }
            next=Job::Cache;
            break;
        case Job::Cache:{
            wchar_t delay[16]{};
            auto length=GetEnvironmentVariableW(L"YADAMUSIC_CACHE_GRACE_MS",delay,16);
            if(length&&length<16)retentionMs=UINT(std::clamp(_wtoi(delay),500,60000));
            if(!cfg.preview){
                lowMemory.reset(CreateMemoryResourceNotification(LowMemoryResourceNotification));
                highMemory.reset(CreateMemoryResourceNotification(HighMemoryResourceNotification));
            }
            startupCacheReady=true;
            if(restored){
                prepareResume();
                network.enqueue([this,n=cacheMb]{provider->cacheLimit(n/2);});
            }
            next=Job::Done;
            break;
        }
        case Job::Done:return;
        }
        phase=next;
        // Leave the first input response room to rasterize before the
        // driver starts up. The deadline is preemptible by all messages.
        const bool deferDriver=phase==Job::Graphics&&canvas.starting()&&!graphics.joinable()
            &&gpu!=L"after";
        serviceAt=now()+(deferDriver?.035:.002);
    };
    if(!cfg.snapshot.empty())SetTimer(hwnd,5,120,nullptr);
    Cadence cadence;cadence.refresh(hwnd);metrics.hz=cadence.frequency();
    // A local command never depends on account restoration. A remote
    // skip must wait until its target can use the restored credentials.
    auto transportReady=[&]{
        if(!loaded||startupTransport.empty()||finishingQueue)return false;
        if(!accountBusy||playback.queue.empty())return true;
        if(playPending&&active()&&active()->music())return false;
        auto step=startupTransport.front();
        if(!step)return !active()||!active()->music();
        auto count=playback.queue.size();
        auto target=step<0?(position>3?playback.cursor:(playback.cursor+count-1)%count)
                          :(playback.cursor+1)%count;
        auto t=song(playback.queue[target]);
        return !t||!t->music();
    };
    MSG msg{};
    startup::log.pump=startup::ticks();
    while(!closing){
        bool drawable=!finishingQueue&&!displayActivity.asleep()&&!IsIconic(hwnd)&&!canvas.occluded&&
            ((IsWindowVisible(hwnd)||cfg.hidden)&&(moving||dirty));
        // A key ignored by a dialog, or an input while minimized, has no
        // frame to measure. Never charge the next interaction for idle time.
        if(!drawable&&inputStamp){inputStamp=0;metrics.waiting={};}
        // The launch overlay presents on its own swap chain. Waiting for
        // another main-buffer signal here would stall until the rescue timer.
        HANDLE event=cadence.wait(desktopLaunch?nullptr:canvas.waitable(),drawable,moving&&!dirty);
        // A shell dialog has its own STA and modal loop. Wait for its
        // thread alongside the frame clock, including when minimized.
        HANDLE events[5];
        DWORD n=0;
        auto picked=filePicker.completion();
        if(picked)events[n++]=picked;
        // A low-memory event remains signalled until the system recovers.
        // Wait on the other edge next to avoid spinning under pressure.
        auto memoryEvent=underPressure?highMemory.h:lowMemory.h;
        const auto memoryIndex=n;
        if(memoryEvent)events[n++]=memoryEvent;
        auto panelEvent=taskbarPanel&&!displayActivity.asleep()?taskbarPanel->wait():nullptr;
        const auto panelIndex=n;
        if(panelEvent)events[n++]=panelEvent;
        const auto updateIndex=n;
        if(updateWatch.handle())events[n++]=updateWatch.handle();
        if(event)events[n++]=event;
        DWORD timeout=drawable&&!event?0:INFINITE;
        if(taskbarPanel&&!displayActivity.asleep()&&taskbarPanel->scheduled()&&!panelEvent)timeout=0;
        // A completed gesture may leave a completely static window. Wake
        // once the input grace period expires even without another frame.
        if(timeout&&canSwitchGraphics()){
            auto remaining=graphicsIdleAt.load()-now();
            timeout=std::min(timeout,DWORD(std::max(0.,std::ceil(remaining*1000))));
        }
        if(transportReady())timeout=0;
        if(phase!=Job::Done&&timeout&&!finishingQueue)
            timeout=std::min(timeout,DWORD(std::max(0.,std::ceil((serviceAt-now())*1000))));
        if(nextOrderSlice&&timeout)
            timeout=DWORD(std::clamp(std::ceil((nextOrderSlice-now())*1000),0.,2.));
        double waiting=event&&inputStamp&&!cfg.report.empty()?now():0.;
        auto result=MsgWaitForMultipleObjectsEx(n,events,timeout,QS_ALLINPUT,MWMO_INPUTAVAILABLE);
        if(waiting&&inputStamp){
            auto& elapsed=event==canvas.waitable()?metrics.waiting.buffer:metrics.waiting.pacing;
            elapsed+=(now()-std::max(waiting,inputStamp))*1000;
        }
        if(result==WAIT_FAILED)throw std::runtime_error("Frame wait failed");
        if(picked&&result==WAIT_OBJECT_0){
            try{
                if(filePicker.collect()){SendMessageW(hwnd,WM_CLOSE,0,0);continue;}
            }catch(const std::exception& e){messageError(wide(e.what()));}
        }else if(memoryEvent&&result==WAIT_OBJECT_0+memoryIndex){
            underPressure=!underPressure;
            if(underPressure){
                KillTimer(hwnd,memoryTimer);
                trimPending=SetTimer(hwnd,memoryTimer,50,nullptr)!=0;
            }
        }else if(panelEvent&&result==WAIT_OBJECT_0+panelIndex){
            taskbarPanel->pacing.received(panelEvent);
        }else if(updateWatch.handle()&&result==WAIT_OBJECT_0+updateIndex){
            updateWatch.rearm();
            refreshUpdate();
        }else if(event&&result==WAIT_OBJECT_0+n-1)cadence.received(event);
        bool mail=false;
        int processed=0;
        const auto inputStart=now();
        while(processed++<100&&editor.poll(msg)){
            if(msg.message==WM_QUIT){shutdown();return int(msg.wParam);}
            // Retain TSF queue order. Only our own completion wake can
            // move behind input, never reorder key, pointer or IME messages.
            if(msg.hwnd==hwnd&&msg.message==dispatchMessage){mail=true;continue;}
            if(editor.keystroke(msg))continue;
            if((msg.message!=WM_KEYDOWN&&msg.message!=WM_KEYUP&&msg.message!=WM_SYSKEYUP)||
               shortcut::translate(msg,hwnd,editor.bound()||typing||searchFocus,shortcut::language()))
                TranslateMessage(&msg);
            DispatchMessageW(&msg);
            if(msg.message==WM_DISPLAYCHANGE||msg.message==WM_WINDOWPOSCHANGED){
                cadence.refresh(hwnd,msg.message==WM_DISPLAYCHANGE);metrics.hz=cadence.frequency();
            }
            if(processed%8==0&&(moving||dirty)&&now()-inputStart>.0015)break;
        }
        if(!closing&&transportReady())applyTransport();
        double handoff=0;
        if(canSwitchGraphics()&&now()>=graphicsIdleAt.load()&&
           !HIWORD(GetQueueStatus(QS_INPUT|QS_SENDMESSAGE))){
            handoff=now();
            startup::log.switchBegin=startup::ticks();
            resetGraphics();
            cadence.reset(true);
        }
        if(!closing&&!finishingQueue&&!displayActivity.asleep()&&!IsIconic(hwnd)&&!canvas.occluded&&((IsWindowVisible(hwnd)||cfg.hidden)&&(dirty||moving))&&
            (handoff||!cadence.wait(desktopLaunch?nullptr:canvas.waitable(),true,moving&&!dirty))){
            auto stamp=now();render();
            if(handoff){
                metrics.graphicsHandoff=now()-handoff;
                if(footprint::log)canvas.recordMemory("firstHardware");
                scheduleTrim();
            }
            bool handsOff=stamp-lastInteraction>.5&&!pressed&&!touching&&!drag.active&&!scroll.held()&&
                !pulse.active()&&!modal&&!pages.visible()&&!shade.visible()&&
                !peek.key&&!sidebar.active&&!searchFocus&&scrub<0;
            bool idle=handsOff&&!scroll.active();
            const bool playerPage=dest.page==Page::Lyrics||dest.page==Page::Remix;
            bool live=expanded||guide.active||upNext.open||!loaded||
                (playerPage&&videoShowing())||(dest.page==Page::Lyrics&&lyrics.rich);
#if YADA_FULL
            live|=decks.engaged||decks.contact.active||!deckKeys.held.empty();
#endif
            // playbackOnly excludes motion except the subpixel end of
            // lyric follow. Real input pre-empts the deadline in wait().
            const double playerPeriod=playbackMotion::period(cadence.frequency(),handsOff,playbackOnly,live);
            bool ambient=idle&&!expanded&&(!loaded||loading.waiting||importing||!pending.empty()||
                (playing&&dest.page!=Page::Lyrics&&dest.page!=Page::Remix));
            bool listeningIdle=dialog()==Dialog::Together&&!dialogs.front().animating()&&stamp-lastInteraction>.65&&!pressed&&
                !drag.active&&!menuScroll().active()&&!together.arrival.active()&&
                !together.sleeve.active()&&!together.badge.active()&&!together.tab.active()&&
                !together.avatar.active()&&!together.shapeMotion.active()&&!together.connection.active()&&
                together.rows.offsets.empty()&&!together.rows.emphasis.active()&&
                std::ranges::none_of(together.presence,[](const auto& p){return p.slot.active()||p.appear.active();});
            // Cover effects follow the audio clock at up to 60 Hz. The list
            // needs 30 Hz between scrolls and a cached wave only 24 Hz.
            // Active controls and transitions bypass playback pacing.
            // Avoid asking WARP to animate at 144-360 Hz during startup.
            // A new input still pre-empts this animation deadline in wait().
            // The drawer gets display cadence even while Home is still loading.
            // A record exchange outlasts the 500 ms interaction window.
            // Keep it on display cadence until the pickup has settled.
            const bool vinylVisible=!reduce&&artistDetailPage()&&turntable.visible&&!expanded&&!modal;
            const bool handlingVinyl=vinylVisible&&(turntable.exchange.active()||turntable.hand.song||
                turntable.arm.active()||turntable.sleeve.active()||turntable.lift.active()||
                drag.type==Drag::Type::Tonearm);
            double minimum=overlays&&!reduce&&!canvas.starting()&&stamp-pluginMotionAt<.35?0.:
                desktopLaunch?1./120.:
                guide.active&&!reduce&&!canvas.software?0.:
                canvas.starting()&&!pulse.live()?(idle?1./30.:1./60.):
                (pullRefresh.active()||islandPull.shown()||pages.landing())&&!reduce?(canvas.software?1./30.:1./120.):
                roomInFlight()&&dialogs.front().animating()?0.:
                handlingVinyl?(canvas.software?1./60.:0.):
                vinylVisible&&idle&&turntable.motor.unit()>0?1./60.:
                idle&&coverLyrics&&playbackOnly?1./60.:
                playerPage&&!listeningIdle?playerPeriod:
                idle&&playbackOnly&&cachedFrame?1./24.:
                ambient||listeningIdle||(idle&&playbackOnly&&dest.page!=Page::Remix)?1./30.:0.;
            cadence.submitted(stamp,moving,minimum);
        }
        if(taskbarPanel&&!closing&&!displayActivity.asleep())taskbarPanel->drawIfReady();
        if(mail&&!closing)drain();
        if(startupWheel&&loaded&&canScroll&&!libraryDirty&&!closing){
            auto delta=std::exchange(startupWheel,0);
            if(scroll.maximum()>0&&wheelLines){
                if(dest.page==Page::Queue)startup::once(startup::log.wheel);
                double step=wheelLines==WHEEL_PAGESCROLL?scroll.page()*.9:std::min(scroll.page()*.92,32.*wheelLines);
                scroll.advanceTo(now());
                scroll.wheel(-double(delta)/WHEEL_DELTA*step,delta%WHEEL_DELTA!=0);
                request();
            }
        }
        if(phase!=Job::Done&&!finishingQueue&&!closing&&now()>=serviceAt&&
           !HIWORD(GetQueueStatus(QS_INPUT|QS_SENDMESSAGE)))service();
        // Do one bounded pass only after dispatching input and submitting
        // any ready frame. This also works when playback is paused or hidden.
        if(nextOrderSlice&&now()>=nextOrderSlice&&!closing)continueOrdering();
        if(finishingQueue){
            if(!closing&&!shuffling&&musicBatches.empty()){shutdown();DestroyWindow(hwnd);}
            continue;
        }
        // Ambient animation can run indefinitely in the lobby. Use a
        // gap between interactions, even if the scene keeps animating.
        if(prepareText&&!closing&&!dirty&&!pressed&&!drag.active&&!scroll.active()&&!pulse.active()&&
           (!moving||playbackOnly||now()-lastInteraction>.2)&&
           !HIWORD(GetQueueStatus(QS_INPUT|QS_SENDMESSAGE))){
            prepareText=false;
            auto start=now();
            if(!editor.handle()&&editor.prepare(hwnd)&&editor.handle())
                metrics.prepareEditorMs=(now()-start)*1000;
        }
    }
    return 0;
}
LRESULT CALLBACK App::proc(HWND hwnd,UINT m,WPARAM w,LPARAM l){
    auto self=reinterpret_cast<App*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    if(m==WM_NCCREATE){
        self=static_cast<App*>(reinterpret_cast<CREATESTRUCTW*>(l)->lpCreateParams);
        self->hwnd=hwnd;SetWindowLongPtrW(hwnd,GWLP_USERDATA,LONG_PTR(self));
    }
    if(!self)return DefWindowProcW(hwnd,m,w,l);
    // Profile the longest window callback independently of frame pacing.
    // Nested sent messages can overlap, so never sum their durations.
    auto start=!self->cfg.report.empty()&&self->metrics.presents?now():0.;
    LRESULT result=0;
    try{result=self->handle(m,w,l);}
    catch(const std::exception& e){self->messageError(wide(e.what()));}
    if(start&&!self->closing&&m!=WM_CLOSE){
        auto end=now();
        Metrics::Message sample{m,m==WM_TIMER&&w<256?unsigned(w):0,(end-start)*1000};
        auto& metrics=self->metrics;
        if(sample.ms>metrics.longest.ms)metrics.longest=sample;
        if(self->inputStamp){
            sample.ms=(end-std::max(start,self->inputStamp))*1000;
            if(sample.ms>metrics.waiting.handler.ms)metrics.waiting.handler=sample;
        }
    }
    return result;
}
void App::fullscreen(bool enable){
    if(enable==immersive)return;
    constexpr auto flags=SWP_NOACTIVATE|SWP_NOOWNERZORDER|SWP_FRAMECHANGED;
    auto setFrameStyle=[&](bool full){
        MARGINS margins{0,0,0,full?0:1};
        DwmExtendFrameIntoClientArea(hwnd,&margins);
        auto rounding=full?DWMWCP_DONOTROUND:DWMWCP_ROUND;
        DwmSetWindowAttribute(hwnd,DWMWA_WINDOW_CORNER_PREFERENCE,&rounding,sizeof(rounding));
    };
    if(enable){
        MONITORINFO info{sizeof(info)};
        const bool roomView=dialog()==Dialog::Together;
        if((!current&&!roomView)||!GetWindowPlacement(hwnd,&beforeFull)||
            !GetMonitorInfoW(MonitorFromWindow(hwnd,MONITOR_DEFAULTTONEAREST),&info))return;
        beforeStyle=GetWindowLongPtrW(hwnd,GWL_STYLE);
        if(!IsWindowVisible(hwnd))beforeFull.showCmd=SW_HIDE;
        // The room owns the window while it is visible, even in an empty
        // lobby. Leave the underlying player and its dock untouched.
        immersive=true;
        together.enteredFullscreen=roomView;
        if(!roomView&&!appleLyrics())expanded=true;
        island.lyric.flying=false;
        auto style=(beforeStyle&~LONG_PTR(WS_OVERLAPPEDWINDOW|WS_MAXIMIZE))|WS_POPUP;
        SetWindowLongPtrW(hwnd,GWL_STYLE,style);
        setFrameStyle(true);
        auto r=info.rcMonitor;
        if(!SetWindowPos(hwnd,HWND_TOP,r.left,r.top,r.right-r.left,r.bottom-r.top,flags)){
            fullscreen(false);return;
        }
    }else{
        immersive=false;
        together.enteredFullscreen=false;
        if(!coverLyrics){stage.reveal.jump(0);stage.panel.jump(0);}
        SetWindowLongPtrW(hwnd,GWL_STYLE,beforeStyle);
        setFrameStyle(false);
        SetWindowPlacement(hwnd,&beforeFull);
        SetWindowPos(hwnd,nullptr,0,0,0,0,flags|SWP_NOZORDER|SWP_NOMOVE|SWP_NOSIZE);
    }
    cachedFrame=false;
    request();
}
LRESULT App::handle(UINT msg,WPARAM w,LPARAM l){
    if(finishingQueue&&msg!=dispatchMessage&&msg!=WM_CLOSE&&msg!=WM_ENDSESSION&&msg!=WM_DESTROY){
        // Even a hidden window can receive previously posted keys, media
        // commands, drops and device events. Keep the saved cursor stable.
        if(msg==WM_DROPFILES){DragFinish(reinterpret_cast<HDROP>(w));return 0;}
        if(msg==WM_APPCOMMAND)return TRUE;
        if(msg==WM_SYSCOMMAND||msg==WM_TIMER||msg>=WM_APP)return 0;
        return DefWindowProcW(hwnd,msg,w,l);
    }
    if(overlays&&msg==WM_MOUSELEAVE){pluginX=pluginY=-1;pluginPointerKnown=true;}
    if((msg>=WM_MOUSEFIRST&&msg<=WM_MOUSELAST)||(msg>=WM_KEYFIRST&&msg<=WM_KEYLAST)||
       (msg>=WM_POINTERUPDATE&&msg<=WM_POINTERUP)||msg==Accessibility::command){
        if(overlays&&msg>=WM_MOUSEFIRST&&msg<=WM_MOUSELAST){
            unsigned bit=(msg==WM_LBUTTONDOWN||msg==WM_LBUTTONDBLCLK)?1:
                (msg==WM_RBUTTONDOWN||msg==WM_RBUTTONDBLCLK)?2:
                (msg==WM_MBUTTONDOWN||msg==WM_MBUTTONDBLCLK)?4:0;
            if(msg!=WM_MOUSEWHEEL&&msg!=WM_MOUSEHWHEEL){
                pluginX=GET_X_LPARAM(l)/scale;pluginY=GET_Y_LPARAM(l)/scale;pluginPointerKnown=true;
            }
            if(msg==WM_MOUSEMOVE||msg==WM_MOUSEWHEEL||bit){
                if(!reduce&&now()-pluginMotionAt>=1.25)request();
                pluginMotionAt=now();
            }
            if(msg==WM_MOUSEWHEEL){
                POINT pt{GET_X_LPARAM(l),GET_Y_LPARAM(l)};
                if(ScreenToClient(hwnd,&pt)){
                    pluginX=pt.x/scale;pluginY=pt.y/scale;pluginPointerKnown=true;
                }
                pluginWheel=std::clamp(pluginWheel+GET_WHEEL_DELTA_WPARAM(w),-16*WHEEL_DELTA,16*WHEEL_DELTA);
            }
            if(bit){
                // Keep the button-down hotspot even if a move arrives before the next Lua frame.
                pluginClickX=GET_X_LPARAM(l)/scale;
                pluginClickY=GET_Y_LPARAM(l)/scale;
                pluginClicks|=bit;
            }
            pluginButtons=(w&MK_LBUTTON?1:0)|(w&MK_RBUTTON?2:0)|(w&MK_MBUTTON?4:0);
        }
        lastInteraction=now();
        // Passive pointer motion can continue indefinitely. Bound its grace
        // period while still protecting captured gestures and direct input.
        if(canvas.starting()&&(msg!=WM_MOUSEMOVE||pressed||lastInteraction-metrics.start<2.))
            graphicsIdleAt=lastInteraction+graphicsQuietPeriod;
    }
    static const UINT bridgeReady=RegisterWindowMessageW(L"YadaMusic.NowPlaying.Ready.v1");
    if(bridgeReady&&msg==bridgeReady){taskbarPlayer.reconnect();return 0;}
    if(taskbarCreated&&msg==taskbarCreated){
        taskbarPlayer.reconnect();
        if(trayActive&&!setTray(true))showPlayer();
        return 0;
    }
    switch(msg){
    case taskbar::message:
        if(w==taskbar::Status){
            if(!taskbarPlayer.visible()||(taskbarPanel&&taskbarPanel->dead))updateTaskbarPanel(true);
            syncTrayIcon();request();return 0;
        }
        if(!taskbarEnabled||!loaded||closing||!taskbarPlayer.visible())return 0;
        if(w==taskbar::Hover)updateTaskbarPanel();
        else if(w==taskbar::Open)openFromTaskbar();
        else if(w==taskbar::Menu)trayEvent(WM_CONTEXTMENU);
        else if(current){
            if(w==taskbar::Previous)return handle(mediaMessage,4,0);
            if(w==taskbar::Next)return handle(mediaMessage,3,0);
            if(w==taskbar::Toggle)return handle(mediaMessage,(playing||playPending)?2:1,0);
        }
        return 0;
    case trayMessage:if(trayActive&&!taskbarHover.menu)trayEvent(l);return 0;
    case restoreMessage:
        if(trayActive)showPlayer();
        else if(initialized){
            checkOnOpen();
            if(IsIconic(hwnd))ShowWindow(hwnd,SW_RESTORE);
            SetForegroundWindow(hwnd);
        }
        return 0;
    case roomNotification:roomBalloonEvent(l);return 0;
    case WM_SYSCOMMAND:
        // Bare Alt after a wheel gesture would enter the modal menu loop.
        // Keep explicit system commands, including Alt+Space and Alt+F4.
        if((w&0xfff0)==SC_KEYMENU&&l==0)return 0;
        break;
    case WM_NCCALCSIZE:
        if(w){
            if(!immersive&&IsZoomed(hwnd)){
                auto params=reinterpret_cast<NCCALCSIZE_PARAMS*>(l);
                MONITORINFO info{sizeof(info)};GetMonitorInfoW(MonitorFromWindow(hwnd,MONITOR_DEFAULTTONEAREST),&info);
                params->rgrc[0]=info.rcWork;
            }
            return 0;
        }
        return 0;
    case WM_SHOWWINDOW:
        if(initialized)updateProgressTimer(w&&!IsIconic(hwnd));
        if(w&&trayActive&&initialized)setTray(false);
        if(!w){closePreview(true);if(initialized)syncVideo();}request();break;
    case WM_INPUT:taskbar::ContextMenu::input(l);break;
    case WM_ACTIVATE:
        if(pluginHost||nativeEnabled)pluginEvent(LOWORD(w)==WA_INACTIVE?"blur":"focus");
        if(LOWORD(w)==WA_INACTIVE){
            taskbar::ContextMenu::cancel();
            if(initialized)dismissIsland();
        }
        break;
    case WM_NCLBUTTONDOWN:case WM_NCRBUTTONDOWN:
        if(initialized)dismissIsland();
        break;
    case WM_ACTIVATEAPP:
        if(!w){
            taskbar::ContextMenu::cancel();
            if(initialized){releaseDeckKeys();cancelContact();}
        }
        break;
    case WM_KILLFOCUS:releaseDeckKeys();compareMix(false);break;
    case WM_GETMINMAXINFO:{
        if(immersive)return 0;
        auto mm=reinterpret_cast<MINMAXINFO*>(l);mm->ptMinTrackSize={LONG(620*scale),LONG(565*scale)};return 0;
    }
    case WM_NCHITTEST:{
        if(immersive)return HTCLIENT;
        POINT p{GET_X_LPARAM(l),GET_Y_LPARAM(l)};ScreenToClient(hwnd,&p);
        float x=p.x/scale,y=p.y/scale;
        if(initialized&&!IsZoomed(hwnd)){
            bool left=x<6,right=x>canvas.w()-6,top=y<6,bottom=y>canvas.h()-6;
            if(bottom&&pages.recent&&!left&&!right)return HTCLIENT;
            if(bottom&&pages.grip.has(x,y)){
                if(auto target=at(x,y);target&&target->action.type==A::Overview)return HTCLIENT;
            }
            if(top)return left?HTTOPLEFT:right?HTTOPRIGHT:HTTOP;
            if(bottom)return left?HTBOTTOMLEFT:right?HTBOTTOMRIGHT:HTBOTTOM;
            if(left||right)return left?HTLEFT:HTRIGHT;
        }
        // While the Island owns input, a click on bare title-bar space
        // dismisses it. Native resize borders above remain available.
        if(guide.coversPlayer()||islandPull.overlay())return HTCLIENT;
        if(pulse.active())return HTCLIENT;
        if(dialog()==Dialog::Together)return y<55&&!at(x,y)?HTCAPTION:HTCLIENT;
        if(coverLyrics&&!modal&&!shade.active&&!pages.active()){
            // Keep a small draggable top edge for the window. Do not reserve
            // a single layout pixel for it, and never intercept the tray.
            if(y<32&&!upNext.open&&!stage.tools)return HTCAPTION;
            return HTCLIENT;
        }
        if(canvas.bigSur&&pullRefresh.running()&&mainRect.has(x,y))return HTCLIENT;
        if(y<71&&!modal&&!shade.active&&!pages.active()&&!at(x,y))return HTCAPTION;
        return HTCLIENT;
    }
    case WM_NCMOUSEMOVE:
        // The custom drag band belongs to the window but uses screen coordinates.
        if(overlays){
            POINT pt{GET_X_LPARAM(l),GET_Y_LPARAM(l)};
            RECT area{};
            if(ScreenToClient(hwnd,&pt)&&GetClientRect(hwnd,&area)&&PtInRect(&area,pt)){
                pluginX=pt.x/scale;pluginY=pt.y/scale;pluginPointerKnown=true;
                if(!reduce&&now()-pluginMotionAt>=1.25)request();
                pluginMotionAt=now();
            }
        }
        if(w==HTCAPTION)showStageControls();
        break;
    case WM_SETCURSOR:if(LOWORD(l)==HTCLIENT){
        if(!pulse.active()&&(coverLyrics||appleLyrics())&&stage.controls.unit()<.01f){SetCursor(nullptr);return TRUE;}
        auto n=at(mx,my);
        bool grip=drag.active||(n&&n->action.type==A::Reorder);
        SetCursor(LoadCursorW(nullptr,grip?IDC_SIZEALL:!n?IDC_ARROW:n->edit?IDC_IBEAM:IDC_HAND));return TRUE;
    }break;
    case WM_ERASEBKGND:return TRUE;
    case WM_PAINT:{
        PAINTSTRUCT ps{};BeginPaint(hwnd,&ps);EndPaint(hwnd,&ps);canvas.occluded=false;request();return 0;
    }
    case WM_WTSSESSION_CHANGE:
        if(w==WTS_SESSION_LOCK||w==WTS_SESSION_UNLOCK)displayChanged(true,w==WTS_SESSION_LOCK);
        if(w==WTS_SESSION_UNLOCK&&initialized&&loaded){
            if(IsIconic(hwnd))resumePending=true;
            else arriveHome();
        }
        return 0;
    case WM_SIZE:
        if(pluginHost||nativeEnabled)pluginEvent("resize");
        if(initialized)updateProgressTimer(w!=SIZE_MINIMIZED&&IsWindowVisible(hwnd));
        if(desktopLaunch&&(w==SIZE_MINIMIZED||desktopLaunch->window))desktopLaunch.reset();
        if(canvas.starting()&&metrics.presents){
            lastInteraction=now();
            graphicsIdleAt=lastInteraction+graphicsQuietPeriod;
        }
        if(sidebar.active){cancelGesture();sidebar={};}
        if(initialized&&w==SIZE_MINIMIZED){
            releaseDeckKeys();endDeckContact(false);syncVideo();resumePending=true;
            KillTimer(hwnd,memoryTimer);trimPending=false;scheduleTrim();
        }
        if(initialized&&w!=SIZE_MINIMIZED){
            if(resumePending){resumePending=false;arriveHome();}
            canvas.occluded=false;
            previewSlide={};
            together.discardSurfaces();
            guide.release();
            if(styleReveal.pending)applyInterfaceStyle(styleReveal.toMusic);
            styleReveal={};
            try{canvas.resize(LOWORD(l),HIWORD(l),96*scale);}
            catch(...){
                resetGraphics();
            }
            request();
        }return 0;
    case WM_DPICHANGED:case WM_DISPLAYCHANGE:{
        if(msg==WM_DPICHANGED)scale=HIWORD(w)/96.f;
        canvas.occluded=false;
        auto rect=msg==WM_DPICHANGED?reinterpret_cast<RECT*>(l):nullptr;
        MONITORINFO monitor{sizeof(monitor)};
        if(immersive&&GetMonitorInfoW(MonitorFromWindow(hwnd,MONITOR_DEFAULTTONEAREST),&monitor))
            rect=&monitor.rcMonitor;
        if(rect)SetWindowPos(hwnd,nullptr,rect->left,rect->top,rect->right-rect->left,rect->bottom-rect->top,
            SWP_NOZORDER|SWP_NOACTIVATE);
        request();return 0;
    }
    case WM_SETTINGCHANGE:if(initialized){
        scrollSettings();updateTheme();updateProgressTimer(IsWindowVisible(hwnd)&&!IsIconic(hwnd));
    }return 0;
    case Canvas::occlusionMessage:canvas.occluded=false;request();return 0;
    case WM_GETOBJECT:if(automation&&LONG(l)==-25){
        auto result=automation->get(w,l);automation->sync(*this,scale);return result;
    }break;
    case Accessibility::command:
        if(automation){
            // Invoking a button through Narrator does not send a mouse or
            // keyboard message. Give those actions the same idle grace period.
            if((w&3)==1&&!inputStamp)inputStamp=lastInteraction;
            showStageControls();
            automation->apply(*this,w,l);
        }
        return 0;
    case WM_DROPFILES:{
        // The receiver owns the drop, including if shutdown discards the
        // queued job. Never enumerate a multi-file drop in the window proc.
        std::shared_ptr<std::remove_pointer_t<HDROP>> drop(reinterpret_cast<HDROP>(w),DragFinish);
        shellWorker.enqueueInteractive([this,drop=std::move(drop)]{
            auto paths=droppedFiles(drop.get(),closing);
            Paths folders;
            // Check directory attributes on the shell worker, including for
            // network drives. A dropped folder is a managed source too.
            std::erase_if(paths,[&](const fs::path& path){
                std::error_code ec;
                if(!fs::is_directory(path,ec))return false;
                folders.push_back(path);return true;
            });
            if(!paths.empty()||!folders.empty())post([this,paths=std::move(paths),folders=std::move(folders)]()mutable{
                if(!folders.empty())addGuideFolders(std::move(folders));
                if(!paths.empty())scan(std::move(paths),false);
            });
        });
        return 0;
    }
    case WM_CANCELMODE:
        // DefWindowProc must also cancel the native popup and release capture.
        releaseDeckKeys();cancelContact();break;
    case WM_CAPTURECHANGED:
        if(guide.down&&!touching){guide.grid.release(1);guide.down=guide.dragging=false;guide.open.to(1);}
        endDeckContact(false);
        for(auto& deck:decks.deck)deck.scrub=-1;
        cancelMixDrag();compareMix(false);
        if(!touching&&dwell.inside)cancelPreviewDwell();
        else if(!touching&&(peek.held||dwell.hold))closePreview();
        if(!touching){cancelGesture();scrub=-1;}
        textDragging=false;
        if(thumbScroll().phase()==ScrollMotion::Mode::Thumb)thumbScroll().release();
        pressed=0;request();return 0;
    case WM_POINTERDOWN:case WM_POINTERUPDATE:case WM_POINTERUP:case WM_POINTERCAPTURECHANGED:{
        if(pulse.active())break;
        POINTER_INPUT_TYPE type{};
        if(touchId==GET_POINTERID_WPARAM(w)||(GetPointerType(GET_POINTERID_WPARAM(w),&type)&&(type==PT_TOUCH||type==PT_PEN))){
            touchInput(msg,w,l);return 0;
        }
        break;
    }
    case WM_LBUTTONDOWN:case WM_LBUTTONUP:case WM_RBUTTONUP:case WM_MOUSEMOVE:case WM_MOUSELEAVE:case WM_LBUTTONDBLCLK:{
#if YADA_FULL
        if(pulse.active()){
            auto px=GET_X_LPARAM(l)/scale,py=GET_Y_LPARAM(l)/scale;
            if(!fieldPointer(msg,px,py))pointer(msg==WM_LBUTTONDBLCLK?WM_LBUTTONDOWN:msg,px,py);
            return 0;
        }
#endif
        if(touching||(GetMessageExtraInfo()&0xffffff00)==0xff515700)return 0;
        if(msg==WM_MOUSEMOVE&&pressed){
            // A captured slider owns this motion. Avoid starting an artwork
            // preview, hover animation or sheet gesture under the pointer.
            if(auto held=byKey(pressed);held&&held->range){
                pointer(msg,GET_X_LPARAM(l)/scale,GET_Y_LPARAM(l)/scale);return 0;
            }
        }
        if(msg==WM_MOUSELEAVE&&mixDrag.held&&!mixDrag.changed)cancelMixDrag();
        if(msg==WM_LBUTTONDOWN)startup::once(startup::log.mouseDown);
        // Keep the earliest input when several events share a frame.
        // Releasing a button can trigger work after its press was painted.
        if(!inputStamp&&(msg==WM_LBUTTONDOWN||msg==WM_LBUTTONUP||msg==WM_LBUTTONDBLCLK))inputStamp=now();
        if(msg!=WM_MOUSELEAVE)showStageControls();
        if(msg!=WM_MOUSELEAVE&&directGesture(msg==WM_LBUTTONDBLCLK?WM_LBUTTONDOWN:msg,
            GET_X_LPARAM(l)/scale,GET_Y_LPARAM(l)/scale))return 0;
        if(msg==WM_LBUTTONDOWN&&modal&&!popup.has(GET_X_LPARAM(l)/scale,GET_Y_LPARAM(l)/scale)){hide(true);return 0;}
        if(msg==WM_MOUSEMOVE||msg==WM_MOUSELEAVE){
            if(!guide.coversPlayer()&&!immersive&&!coverLyrics&&!appleLyrics())islandPointer(GET_X_LPARAM(l)/scale,GET_Y_LPARAM(l)/scale,msg==WM_MOUSELEAVE);
            if(msg==WM_MOUSEMOVE&&dialog()==Dialog::Shortcuts){
                // Text is transparent to at(). Wake an idle page only on
                // crossing a row's original bounds, even as its face grows.
                float x=GET_X_LPARAM(l)/scale,y=GET_Y_LPARAM(l)/scale;
                for(auto n:accessible)if(n->action.type==A::Text&&n->unclipped.has(mx,my)!=n->unclipped.has(x,y)){
                    request();break;
                }
            }
            if(!reduce&&msg==WM_MOUSEMOVE){
                auto n=at(GET_X_LPARAM(l)/scale,GET_Y_LPARAM(l)/scale);
                if(n&&(n->artwork.w>0||n->action.type==A::Mix||n->action.type==A::Daily))request();
            }
        }
        if(fieldPointer(msg,GET_X_LPARAM(l)/scale,GET_Y_LPARAM(l)/scale))return 0;
        pointer(msg==WM_LBUTTONDBLCLK?WM_LBUTTONDOWN:msg,GET_X_LPARAM(l)/scale,GET_Y_LPARAM(l)/scale);
        if(!guide.coversPlayer()&&msg==WM_LBUTTONDOWN&&pressed)previewPointer(mx,my);
        return 0;
    }
    case WM_POINTERWHEEL:case WM_POINTERHWHEEL:{
        // Handle precision pointer packets without also promoting them
        // to legacy mouse wheel messages via DefWindowProc.
        POINTER_INPUT_TYPE type{};
        if(!GetPointerType(GET_POINTERID_WPARAM(w),&type)||type!=PT_TOUCHPAD||guide.coversPlayer()||pulse.active())break;
        POINT p{GET_X_LPARAM(l),GET_Y_LPARAM(l)};ScreenToClient(hwnd,&p);
        mx=p.x/scale;my=p.y/scale;
        showStageControls();
        wheel(GET_WHEEL_DELTA_WPARAM(w),true,msg==WM_POINTERHWHEEL);
        return 0;
    }
    case WM_MOUSEWHEEL:case WM_MOUSEHWHEEL:{
        if(guide.coversPlayer()&&!modal){
            if(guide.step==Guide::AudioIO&&!guide.busy()&&msg==WM_MOUSEWHEEL){
                POINT point{GET_X_LPARAM(l),GET_Y_LPARAM(l)};
                ScreenToClient(hwnd,&point);
                if(auto n=at(point.x/scale,point.y/scale);n&&n->action.type==A::Volume)
                    setVolume((muted?0:volume)+GET_WHEEL_DELTA_WPARAM(w)/120.f*.04f);
            }
            if(guide.step==Guide::Folder&&!guide.busy()&&guide.grid.maximum()>0&&msg==WM_MOUSEWHEEL){
                int delta=GET_WHEEL_DELTA_WPARAM(w);
                guide.grid.advanceTo(now());
                guide.grid.wheel(-96.*delta/WHEEL_DELTA,delta%WHEEL_DELTA!=0);
                request();
            }
            return 0;
        }
#if YADA_FULL
        if(pulse.active()){
            if(GET_WHEEL_DELTA_WPARAM(w))seek(position+(GET_WHEEL_DELTA_WPARAM(w)>0?5:-5));
            return 0;
        }
#endif
        showStageControls();
        POINT p{GET_X_LPARAM(l),GET_Y_LPARAM(l)};ScreenToClient(hwnd,&p);
        mx=p.x/scale;my=p.y/scale;
        INPUT_MESSAGE_SOURCE origin{};GetCurrentInputMessageSource(&origin);
        int delta=GET_WHEEL_DELTA_WPARAM(w);
        bool fine=origin.deviceType==IMDT_TOUCHPAD||delta%WHEEL_DELTA!=0;
        bool sideways=msg==WM_MOUSEHWHEEL||(GET_KEYSTATE_WPARAM(w)&MK_SHIFT);
        if(sideways&&msg==WM_MOUSEWHEEL)delta=-delta;
        wheel(delta,fine,sideways);return 0;
    }
    case WM_XBUTTONUP:
        if(guide.coversPlayer()&&!modal){setupAction(Guide::Back);return TRUE;}
        if(GET_XBUTTON_WPARAM(w)==XBUTTON1){if(pulse.active())pulseKey(VK_ESCAPE,true,false);else back();}
        return TRUE;
    case NativeEdit::command:
        if(editor.bound()&&!editor.composing()){
            if(!inputStamp)inputStamp=now();
            key(UINT(w),LOWORD(l)!=0,HIWORD(l)!=0);
        }
        return 0;
    case WM_COMMAND:
        if(editor.bound()&&HWND(l)==editor.handle()&&HIWORD(w)==EN_CHANGE)editor.update(true);
        return 0;
    case WM_NOTIFY:
        if(editor.bound()&&l&&reinterpret_cast<NMHDR*>(l)->hwndFrom==editor.handle())editor.update(false);
        return 0;

    case WM_SYSKEYUP: // Alt was pressed after starting a cue or pad.
    case WM_KEYUP:
        if(!editor.bound())w=shortcut::key(UINT(w),l,shortcut::language());
#if YADA_FULL
        if(deckKeyEvent(UINT(w),false))return 0;
#endif
        if(w==VK_SPACE)compareMix(false);
        break;
    case WM_SYSKEYDOWN:
        if(w!=VK_F10||GetKeyState(VK_SHIFT)>=0)break;
        [[fallthrough]];
    case WM_KEYDOWN:
        if(!modal&&(guide.coversPlayer()||(guide.layoutPeek==Guide::Peek::Holding&&w==VK_ESCAPE))){
            if(!(l&(1u<<30)))setupKey(UINT(w),GetKeyState(VK_SHIFT)<0);
            return 0;
        }
        if(!editor.bound()&&!typing&&!searchFocus){
            w=shortcut::key(UINT(w),l,shortcut::language());
            // AltGr presents as Ctrl+Alt, never as an app shortcut.
            if(GetKeyState(VK_MENU)<0&&GetKeyState(VK_CONTROL)<0)break;
        }
        if(w=='M'&&GetKeyState(VK_CONTROL)<0&&GetKeyState(VK_SHIFT)<0&&together.status.music.karaoke.interactive&&
           deckKeys.capture<0&&!editor.bound()&&!typing&&!searchFocus){
            if(!(l&(1u<<30)))roomAction({A::Listen,Together::ShareMic});
            return 0;
        }
        if(pulse.active()){pulseKey(UINT(w),true,(l&(1u<<30))!=0);return 0;}
#if YADA_FULL
        if(deckKeyEvent(UINT(w),true,(l&(1u<<30))!=0)){if(!inputStamp)inputStamp=lastInteraction;return 0;}
#endif
        if(w==VK_SPACE&&!editor.bound())if(auto n=byKey(focus);n&&n->action.type==A::Compare){compareMix(true);return 0;}
        if(w==VK_RETURN&&(l&(1u<<30))&&!editor.bound()&&keyboard){
            if(auto n=byKey(focus);n&&(n->action.type==A::AddNext||n->action.type==A::Append||
               (n->action.type==A::Select&&GetKeyState(VK_CONTROL)<0)))return 0;
        }
        if((w==VK_F11||w=='L'||(w=='T'&&GetKeyState(VK_CONTROL)<0))&&(l&(1u<<30)))return 0;
        showStageControls();
        if(!inputStamp)inputStamp=lastInteraction;
        key(UINT(w),GetKeyState(VK_CONTROL)<0,GetKeyState(VK_SHIFT)<0);return 0;
    case WM_CHAR:
        if(guide.coversPlayer()&&!modal)return 0;
        if(editor.bound()){
            if(!inputStamp&&w>=32)inputStamp=lastInteraction;
            SendMessageW(editor.handle(),msg,w,l);
        }
        else if(w==L'?'&&deckKeys.capture<0&&!pulse.active()&&!(l&(1u<<30)))key(VK_F1,false,false);
        return 0;
    case WM_APPCOMMAND:{
        int command=GET_APPCOMMAND_LPARAM(l);
        if(guide.coversPlayer()&&!modal&&command==APPCOMMAND_BROWSER_BACKWARD){setupAction(Guide::Back);return TRUE;}
        // Some mouse and touchpad drivers send the application command
        // directly, without a VK_BROWSER_BACK or XBUTTON1 event.
        if(command==APPCOMMAND_BROWSER_BACKWARD&&peek.shown()){back();return TRUE;}
        if(together.guest()&&command>=APPCOMMAND_MEDIA_NEXTTRACK&&command<=APPCOMMAND_MEDIA_PLAY_PAUSE){
            if(command==APPCOMMAND_MEDIA_PLAY_PAUSE)play();
            else if(command==APPCOMMAND_MEDIA_PREVIOUSTRACK)roomCommand(lan::Command::Previous);
            else if(command==APPCOMMAND_MEDIA_NEXTTRACK)roomCommand(lan::Command::Next);
            else roomCommand(lan::Command::Pause);
            return TRUE;
        }
        if(command==APPCOMMAND_MEDIA_PLAY_PAUSE)play();
        else if(command==APPCOMMAND_MEDIA_PREVIOUSTRACK)skip(-1);
        else if(command==APPCOMMAND_MEDIA_NEXTTRACK)skip(1);
        else break;
        return TRUE;
    }
    case devicesMessage:
        if(restored&&!closing)SetTimer(hwnd,devicesTimer,180,nullptr);
        return 0;
    case WM_TIMECHANGE:
    case WM_POWERBROADCAST:
        if(msg==WM_POWERBROADCAST&&w==PBT_POWERSETTINGCHANGE&&l){
            const auto& setting=*reinterpret_cast<const POWERBROADCAST_SETTING*>(l);
            if(setting.PowerSetting==GUID_SESSION_DISPLAY_STATUS&&setting.DataLength==sizeof(DWORD)){
                DWORD state{};
                std::memcpy(&state,setting.Data,sizeof(state));
                displayChanged(false,state==PowerMonitorOff);
                return TRUE;
            }
        }
        if(!closing&&(msg==WM_TIMECHANGE||w==PBT_APMRESUMEAUTOMATIC)){
            if(!cfg.hidden&&!cfg.preview&&!cfg.exercise&&!cfg.seconds)updates::schedule(hwnd);
#if YADA_NEW_YEAR
            if(loaded){
                syncSeason();
                if(msg==WM_TIMECHANGE)yearTick();
                else SetTimer(hwnd,yearTimer,1100,nullptr);
            }
#endif
        }
        break;
    case WM_TIMER:
        if(w==DesktopLaunch::timeout){
            auto launch=desktopLaunch;
            if(launch&&!closing)launch->handoff();
            desktopLaunch.reset();request();return 0;
        }
        switch(w){
        case updates::timer:
            if(!closing)updates::checkForUpdates(hwnd,shellWorker,updates::Trigger::Periodic);
            break;
#if YADA_NEW_YEAR
        case seasonTimer:syncSeason();break;
        case yearTimer:yearTick();break;
#endif
        case plugins::tickTimer:pluginTick();break;
        case plugins::heartbeatTimer:
            if(nativeEnabled&&!closing&&!extensions.busy){
                nativeEvent("heartbeat");
                if(dest.page==Page::Plugins&&extensions.section==plugins::Panel&&
                   pluginLive.heartbeats.contains(extensions.selected))request();
            }
            break;
        case plugins::loopTimer:pluginClock();break;
        case plugins::controllerTimer:
            if(nativeEnabled&&!closing&&!extensions.busy)nativeEvent("controller");
            break;
        case plugins::overlayTimer:overlayFrame();break;
        case memoryTimer:
            KillTimer(hwnd,w);trimPending=false;releaseIdle(underPressure);break;
        case diagnosticTimer:
            if(footprint::log){
                footprint::Sample::tracks=tracks.size();
                footprint::Sample::trackBytes=sizeof(Track)*tracks.size();
                footprint::Sample::pendingArt=artworkBudget.bytes();
                canvas.recordMemory("settled");
            }
            break;
        case Guide::peekTimer:
            KillTimer(hwnd,w);
            if(guide.active&&guide.layoutPeek==Guide::Peek::Holding){
                guide.layoutPeek=Guide::Peek::WaitingForRelease;
                request();
            }
            break;
        case soundCheckTimer:pollSoundCheck();break;
        case devicesTimer:KillTimer(hwnd,w);scanDevices();break;
        case lyricControlsTimer:case panelFollowTimer:
        case 2:case 6:case 7:case 13:KillTimer(hwnd,w);request();break;
        case 3:
            if(displayActivity.progressTimer(playing,reduce,!IsIconic(hwnd)&&(cfg.hidden||IsWindowVisible(hwnd))))request();
            else KillTimer(hwnd,3);
            break;
        case 4:
            KillTimer(hwnd,4);
            if(playing)play();stopAt=0;showToast(L"Sleep timer ended");break;
        case 5:request();if(!loaded&&now()-metrics.start>5)PostMessageW(hwnd,WM_CLOSE,0,0);break;
        case 8:PostMessageW(hwnd,WM_CLOSE,0,0);break;
        case 9:validateScenario();break;
        case 14:KillTimer(hwnd,14);suggestMusic();break;
        case 15:KillTimer(hwnd,15);previewTimer();break;
        case queueHoldTimer:KillTimer(hwnd,w);beginQueueHold();break;
        case recoveryTimer:recoverPlayback();break;
        case primeTimer:releasePrime();break;
        case roomTimer:roomTick();break;
#if YADA_FULL
        case osuAmbientTimer:
            KillTimer(hwnd,w);
            if(dest.page==Page::Osu&&!pulse.active()&&!reduce&&!modal&&!expanded&&
               !IsIconic(hwnd)&&GetForegroundWindow()==hwnd)request();
            break;
        case Decks::resetTimer:
            KillTimer(hwnd,w);
            if(decks.contact.active&&Decks::modeTab(decks.contact.button)){
                double remaining=Decks::resetDelay-(now()-decks.contact.down)*1000;
                if(dest.page!=Page::Remix||modal||together.guest())endDeckContact(false);
                else if(remaining>0)SetTimer(hwnd,w,UINT(std::ceil(remaining)),nullptr);
                else endDeckContact(true);
            }
            break;
        case 1828:tickTake();break;
        case deckTimer:
            if(decks.timed&&playing&&!together.guest()&&audio->current==current&&
               (reduce||displayActivity.asleep()||IsIconic(hwnd)||canvas.occluded||!IsWindowVisible(hwnd))){
                position=audio->position.load();
                deckTick();
            }
            break;
#endif
        case 10:if(!editor.bound())KillTimer(hwnd,10);
            else if(!IsIconic(hwnd)&&GetFocus()==editor.handle()&&editor.lo==editor.hi){blink=!blink;request();}
            break;
        }
        return 0;
    case dispatchMessage:drain();return 0;
#if YADA_FULL
    case WM_APP+173:
        if(!closing&&dest.page==Page::Plugins&&extensions.section==plugins::Panel)request();
        return 0;
    case WM_APP+58:if(!closing&&audio){syncVocals();request();}return 0;
    case Audio::micChanged:
        if(audio&&!closing&&audio->mic.status()==Microphone::Status{unsigned(w),Microphone::State(l)}){
            const bool failed=Microphone::State(l)==Microphone::State::Failed;
            const bool room=together.monitorStarted;
            if(failed)together.monitorStarted=false;
            if(failed)roomNotice(L"Microphone unavailable. Check Windows microphone access.");
            else if(room)roomNotice(L"Local microphone on during playback · Use headphones");
            else showToast(L"Local microphone on · Use headphones");
            request();
        }
        return 0;
#endif
    case Audio::started:
        if(audio&&w==audio->generation&&Id(l)==current&&recordPlay){recordPlay=false;markPlayed();}
        return 0;
    case Audio::ready:
        if(audio&&w==audio->generation){
            if(primedGeneration==w)return 0;
            if(audio->duration>0){
                length=audio->duration;
                if(auto t=active())updateDuration(*t,length);
            }
            if(lyricsNeedLength&&active()&&active()->duration>0)lookupMusicLyrics(*active(),!active()->music());
            mediaUpdate();request();
        }return 0;
    case Audio::failed:
        if(audio&&w==audio->generation){
            if(primedGeneration==w){releasePrime();return 0;}
            if(pulse.active())leavePulse(false);
            playbackFailed(HRESULT(l));
        }
        return 0;
    case Audio::changed:
        if(audio&&w==audio->generation&&song(Id(l))){
            if(!playback.advance(Id(l))){skip(1,true);return 0;}
            cancelRecovery();
            previousCover=current;trackDirection=1;
            leaveMix();mixState=audio->promoted();mixUndo.reset();
            current=Id(l);position=audio->position;recordPlay=false;playbackProblem.clear();
            switched(true);request();
        }return 0;
    case Audio::finished:
        if(audio&&w==audio->generation){
            if(pulse.active())leavePulse();
            skip(1,true);
        }
        return 0;
    case mediaMessage:
        if(together.guest()){
            if(w==1)roomCommand(lan::Command::Play);
            else if(w==2||w==5)roomCommand(lan::Command::Pause);
            else if(w==3||w==4)roomCommand(w==3?lan::Command::Next:lan::Command::Previous);
            else if(w==6)seek(l/1000.);
            return 0;
        }
        if((w==1&&!playing&&!playPending)||(w==2&&(playing||playPending)))play();
        if(w==3||w==4)skip(w==3?1:-1);
        if(w==5){if(playing||playPending)play();releasePrime();leaveMix();mixState=initialMix(current);mixUndo.reset();audio->stop();readyToPlay=false;position=0;mediaUpdate();request();}
        if(w==6)seek(l/1000.);
        return 0;
    case WM_ENDSESSION:if(w)shutdown();return 0;
    case WM_CLOSE:
        desktopLaunch.reset();
        if(closing||finishingQueue||filePicker.cancel())return 0;
        if(cfg.hidden&&cfg.preview&&initialized&&loaded&&active()){
            wchar_t folder[MAX_PATH]{};
            auto n=GetEnvironmentVariableW(L"YADAMUSIC_TASKBAR_SNAPSHOT",folder,MAX_PATH);
            if(n&&n<MAX_PATH){
                TaskbarPanel(*this).snapshot(folder,{{880,814,1160,862},96,false},L"bottom");
                TaskbarPanel(*this).snapshot(folder,{{880,-48,1160,0},96,false},L"top");
                TaskbarPanel(*this).snapshot(folder,{{-48,170,0,450},96,true},L"left");
                TaskbarPanel(*this).snapshot(folder,{{1295,170,1343,450},96,true},L"right");
            }
        }
        if(closeToTray&&!trayExit&&!resetRequested&&!restartRequested&&!cfg.hidden&&!cfg.preview&&!cfg.seconds){
            if(trayActive)return 0;
            if(setTray(true)){
                releaseDeckKeys();endDeckContact(false);
                ShowWindow(hwnd,SW_HIDE);
                if(audio&&playing&&audio->current==current)position=audio->position.load();
                persist();scheduleTrim();
                return 0;
            }
        }
        // The click already accepted an edit. Keep the message pump alive
        // for its in-memory slices and shuffle completion, then persist the
        // resulting cursor and order together. Never wait on a radio fetch.
        finishingQueue=!together.guest()&&(shuffling||std::ranges::any_of(musicBatches,[](const MusicBatch& job){
            return job.intent!=MusicIntent::Radio;
        }));
        if(IsWindowVisible(hwnd))ShowWindow(hwnd,SW_HIDE);
        if(finishingQueue){
            if(playing&&audio->current==current)position=audio->position;
            playing=false;cancelRecovery();radioRequest.request_stop();
            audio->mic.enable(false);audio->stop();
            if(together.room)together.room->requestStop();
            PostMessageW(hwnd,WM_NULL,0,0);
            return 0;
        }
        shutdown();DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:if(trayActive)setTray(false);roomBalloon();PostQuitMessage(0);return 0;
    }
    return DefWindowProcW(hwnd,msg,w,l);
}
}
