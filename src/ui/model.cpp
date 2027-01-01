#include "ui/app.h"
#include "ui/sur.h"
#include "ui/plugin_tree.h"
#include "ui/control_center.h"
#include "ui/setup_layout.h"
#include "background_work.h"
#include "startup.h"
#if YADA_NEW_YEAR
#include "ui/year_welcome.h"
#endif
#include "audio/decoder.h"
#include <ctime>
#include <numeric>
#include <sstream>
namespace pm {
void App::post(Call work,DuringClose onClose,bool invalidates){
    if(closing)return;
    std::scoped_lock lock(mailbox);
    ready.push_back({std::move(work),onClose,invalidates});
    if(ready.size()==1)PostMessageW(hwnd,dispatchMessage,0,0);
}
void App::drain(bool firstFrame){
    auto until=now()+.001;
    bool changed=false,invalidate=false;
    for(;;){
        Deferred<Call> next;
        {
            std::scoped_lock lock(mailbox);
            if(ready.empty())break;
            // Present the restored player before processing a full library
            // that happened to finish at the same time. A preview needs
            // the complete layout, including any requested page or queue.
            if(changed&&(now()>=until||(firstFrame&&restored&&!cfg.preview)||
               (!firstFrame&&HIWORD(GetQueueStatus(QS_INPUT))))){
                PostMessageW(hwnd,dispatchMessage,0,0);break;
            }
            next=std::move(ready.front());ready.pop_front();
        }
        // One failed completion must not leave the rest of the mailbox
        // waiting forever for an empty-to-nonempty transition.
        if(finishingQueue&&next.onClose==DuringClose::Discard)continue;
        try{next.run();}catch(const std::exception& e){messageError(wide(e.what()));}
        changed=true;invalidate|=next.invalidates;
    }
    if(invalidate){
        // Cover successes and misses also complete while the main window
        // isn't presenting. Prune once per mailbox batch in that case.
        if(taskbarEnabled&&(trayActive||canvas.occluded||IsIconic(hwnd)))pruneArtworkHints();
        request();
    }
}
void App::showToast(Str text,double seconds){
    island.problem=false;
    if(searchFocus)island.delayedNotice=seconds;
    toast=std::move(text);toastUntil=now()+seconds;
    SetTimer(hwnd,2,UINT(seconds*1000)+5,nullptr);request();
}
void App::messageError(Str text){showToast(std::move(text),5);island.problem=true;}
struct App::Hydration {
    Library data;
    VersionIndex versions;
    LibraryIndex index;
    Bookmarks marks;
    Ids original;
    size_t cursor{},manualEnd{};
    void build(Store& store,int startTrack,std::stop_token stop,bool autoplay){
        data=store.read(&index,stop,fullEdition);
        versions=VersionIndex(std::move(data.versions));
        auto& queue=data.queue;
        bool implicitQueue=queue.empty();
        // An empty queue stays empty, including after clearing the last
        // track and restarting. Legacy profiles can still resume by song ID.
        Id remembered{};
        if(implicitQueue){
            if(auto it=data.settings.find(L"resumeTrack");it!=data.settings.end())
                remembered=std::wcstoull(it->second.c_str(),nullptr,10);
            if(startTrack>=0||autoplay||index.tracks.contains(remembered))queue=index.all.ids();
        }
        if(!queue.empty()){
            auto value=std::max(0,_wtoi(data.settings[L"cursor"].c_str()));
            cursor=std::min(queue.size()-1,size_t(value));
            if(startTrack>=0&&size_t(startTrack)<queue.size())cursor=startTrack;
            else if(!index.queueSlots.empty()){
                auto slot=std::ranges::lower_bound(index.queueSlots,value);
                cursor=std::min(queue.size()-1,size_t(slot-index.queueSlots.begin()));
            }
            else if(implicitQueue&&remembered&&queue[cursor]!=remembered){
                auto found=std::ranges::find(queue,remembered);
                if(found!=queue.end())cursor=size_t(found-queue.begin());
            }
        }
        if(!implicitQueue){
            auto end=std::max(0,_wtoi(data.settings[L"queueManualEnd"].c_str()));
            manualEnd=index.queueSlots.empty()?std::min(queue.size(),size_t(end)):
                size_t(std::ranges::lower_bound(index.queueSlots,end)-index.queueSlots.begin());
            if(manualEnd<=cursor+1)manualEnd=0;
        }
        if(_wtoi(data.settings[L"shuffle"].c_str())){
            std::wistringstream saved(std::move(data.settings[L"originalOrder"]));
            Id id;while(saved>>id)if(index.tracks.contains(id))original.push_back(id);
            auto a=original,b=queue;
            std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());
            if(a!=b)original.clear();
        }
        // Work proportional to saved bookmarks, not the number of songs.
        Bookmarks::BySong positions;
        for(auto& [key,value]:data.settings){
            if(!key.starts_with(L"marks")||value.empty())continue;
            auto id=std::wcstoull(key.c_str()+5,nullptr,10);
            if(!index.tracks.contains(id)||key!=L"marks"+std::to_wstring(id))continue;
            std::wistringstream times(value);double at;
            while(times>>at)positions[id].push_back(at);
        }
        marks.load(std::move(positions));
        data.settings.clear();
    }
};
void App::load(){
    pictures.error=network.error=[this](Str s){post([this,s]{lookup=false;importing=0;messageError(s);});};
    files.error=[this](Str s){post([this,s]{
        if(!loaded)loadError=s.empty()?L"Try opening YadaMusic again.":s;
        else{lookup=false;importing=0;messageError(s);}
    });};
    // Install the initial destination once. A late resume callback must
    // never overwrite a query or a page the user has already selected.
    dest.page=cfg.page;pageEntry=1;libraryDirty=true;
    if(cfg.previewThemes)dest.settings=SettingsTab::Themes;
    if(dest.page==Page::Music){
        dest.music=std::make_shared<CatalogPage>();
        dest.music->query.page=cfg.section;
    }
    if(!cfg.pluginPage&&!cfg.searchText.empty())query=cfg.searchText;
    if(dest.page==Page::Search){island.submitted=query;dest.title=query;}
    if(cfg.paths.empty()&&cfg.autoplay&&cfg.page!=Page::Search)playPending=true;
    // Gate remote commands until the restore task has actually completed.
    // Local navigation and the native editor do not need the account.
    accountBusy=true;
    files.enqueueInteractive([this,startTrack=cfg.startTrack,stop=operations.get_token()]{
        store.open(cfg.root,cfg.previousLibrary);
        plugins::Store initial;
        std::error_code pluginError;
        if(cfg.pluginPage||fs::exists(cfg.root/L"plugins.json",pluginError))
            initial.load(cfg.root,cfg.safePlugins);
        if(initial.ready&&!initial.safe)for(auto id:{"native-osu","native-smart-mix"}){
            auto row=initial.find(id);
            try{store.finishPluginErase(id,row&&row->installed);}
            catch(...){initial.status=L"Plugin data cleanup pending · check library permissions";}
        }
        auto state=store.resume(startTrack,fullEdition);
        // A profile can have a preference per song. Parse that unbounded
        // range on the file worker, keeping the small UI preference map.
        decltype(lyricOverrides) overrides;
        constexpr View prefix=L"lyricSource.";
        auto& prefs=state.settings;
        prefs.erase(L"erasePlugin.native-osu");
        prefs.erase(L"erasePlugin.native-smart-mix");
#if YADA_FULL
        // Validate one local file on the file worker. The first frame never
        // waits for Realm or a walk of the stable Songs directory.
        if(initial.active("native-osu")&&startTrack<0&&cfg.paths.empty()&&!cfg.listen&&!cfg.osuSong&&cfg.osuFixture.empty()&&
           prefs[L"osuActive"]==L"1"){
            const auto& path=prefs[L"osuAudio"];
            auto id=std::wcstoull(prefs[L"osuLastSong"].c_str(),nullptr,10);
            std::error_code ec;
            if(path.size()>3&&path[1]==L':'&&fs::path(path).is_absolute()&&
               id==stableId(L"osu-library:"+lower(path))&&fs::is_regular_file(path,ec)){
                auto& t=state.track;
                t={};t.id=id;t.path=path;t.title=prefs[L"osuTitle"];t.artist=prefs[L"osuArtist"];
                t.album=L"osu!";t.format=prefs[L"osuFormat"];
                t.duration=std::max(0,_wtoi(prefs[L"osuDuration"].c_str()))*.001;
                t.prepare();state.pinned.clear();
            }
        }
#endif
        for(auto it=prefs.lower_bound(Str(prefix));it!=prefs.end()&&it->first.starts_with(prefix);){
            if(stop.stop_requested())return;
            auto id=std::wcstoull(it->first.c_str()+prefix.size(),nullptr,10);
            auto source=lyricSourceFromKey(it->second,LyricSource::Count);
            if(id&&source!=LyricSource::Count&&it->first==Str(prefix)+std::to_wstring(id))overrides[id]=source;
            it=prefs.erase(it);
        }
        // Each selection is upserted separately. Keep this unbounded range
        // off the UI thread and out of routine preference snapshots.
        std::unordered_map<Id,Id> osuChoices;
        constexpr View mapPrefix=L"osuMap:";
        for(auto it=prefs.lower_bound(Str(mapPrefix));it!=prefs.end()&&it->first.starts_with(mapPrefix);){
            if(stop.stop_requested())return;
#if YADA_FULL
            auto songId=std::wcstoull(it->first.c_str()+mapPrefix.size(),nullptr,10);
            auto mapId=std::wcstoull(it->second.c_str(),nullptr,10);
            if(songId&&mapId)osuChoices[songId]=mapId;
#endif
            it=prefs.erase(it);
        }
        auto stamp=now();
        post([this,state=std::move(state),overrides=std::move(overrides),osuChoices=std::move(osuChoices),initial=std::move(initial),stamp]()mutable{
            extensions=std::move(initial);
            if(cfg.pluginPage&&!cfg.searchText.empty()){
                auto arg=utf8(cfg.searchText);auto id=arg.substr(0,arg.find(':'));
                if(extensions.find(id)){
                    extensions.selected=id;
                    if(arg.ends_with(":docs"))extensions.section=plugins::Docs;
                    if(arg.ends_with(":code"))extensions.section=plugins::Code;
                    if(arg.starts_with(id+":code:")){
                        auto& p=extensions.find(id)->display();
                        if(p.bundle){
                            auto files=plugins::projectTree(p);
                            auto pos=std::ranges::find(files,arg.substr(id.size()+6),&plugins::FileRow::name);
                            if(pos!=files.end()){
                                extensions.section=plugins::Code;
                                extensions.file=int(pos-files.begin());
                            }
                        }
                    }
                    if(arg.ends_with(":panel")&&extensions.active(id))extensions.section=plugins::Panel;
                    if(arg.ends_with(":settings"))extensions.section=plugins::Preferences;
                }
            }
#if YADA_FULL
            pulse.preferredMaps=std::move(osuChoices);
#endif
            metrics.resume=stamp-metrics.start;
            lyricOverrides=std::move(overrides);
            restore(std::move(state));
        });
        // drain(true) presents the restored player before this second message.
        // Use a normal-priority worker once the controls are available. During
        // heavy CPU load even a tiny list can starve at background priority.
        post([this,startTrack,stop]{
            files.enqueueInteractive([this,startTrack,stop,autoplay=cfg.autoplay]{
                if(stop.stop_requested())return;
                Hydration lib;
                lib.build(store,startTrack,stop,autoplay);
                const bool bulk=lib.index.tracks.size()>=4096;
                post([this,lib=std::move(lib),stamp=now()]()mutable{
                    metrics.indexed=stamp-metrics.start;
                    hydrate(std::move(lib));
                });
                if(bulk&&!stop.stop_requested())store.releaseCache();
            });
        });
    });
}
Track* App::song(Id id){
    if(auto i=tracks.find(id);i!=tracks.end()){
        i->second.syncHistory(historyRevision);
        return &i->second;
    }
    auto& remote=together.temporary;
    if(!remote.empty())if(auto i=remote.find(id);i!=remote.end())return &i->second;
    return nullptr;
}
bool App::available(Id id){return song(id)!=nullptr;}
void App::restore(ResumeState lib){
    versions=VersionIndex(std::move(lib.pinned));
    settings=std::move(lib.settings);
    taskbarEnabled=settings[L"taskbarPlayer"]==L"1";
    if(taskbarEnabled&&!cfg.hidden&&!cfg.preview)taskbarPlayer.enable(hwnd,true);
    restoreDevices();
#if YADA_FULL
    deckKeys.load(settings[L"djKeys1"]);
#endif
    auto num=[&](Str name,int fallback){
        auto it=settings.find(name);return it==settings.end()?fallback:_wtoi(it->second.c_str());
    };
#if YADA_FULL
    pulse.enabled=extensions.active("native-osu");
    settings.erase(L"osuReader");
    pulse.sort=std::clamp(num(L"osuSort",0),0,4);
    pulse.group=std::clamp(num(L"osuGroup",0),0,4);
    pulse.mode=std::clamp(num(L"osuMode",0),0,4);
    pulse.collectionName=settings[L"osuCollection"];
    pulse.lastSong=std::wcstoull(settings[L"osuLastSong"].c_str(),nullptr,10);
    if(pulse.enabled&&cfg.paths.empty()&&cfg.startTrack<0&&!cfg.listen&&!cfg.osuSong&&num(L"osuActive",0))
        pulse.resumeSong=pulse.lastSong;
    if(pulse.resumeSong){
        if(lib.track.id==pulse.resumeSong&&lib.track.path==settings[L"osuAudio"]){
            pulse.track=std::exchange(pulse.resumeSong,Id{});
            pulse.restoringQueue=true;
            osu::Difficulty sleeve;
            sleeve.background=settings[L"osuCover"];
            pulse.session.insert(pulse.track);
            pulse.maps[pulse.track].push_back(std::move(sleeve));
        }else lib.track.id=0;
    }
#endif
    volume=std::clamp(num(L"volume",68)*.01f,0.f,1.f);muted=cfg.muted||num(L"muted",0);
    playback.repeat=std::clamp(num(L"repeat",0),0,2);playback.shuffled=num(L"shuffle",0)!=0;
    // Missing preference (fresh setup or a pre-layout profile). A saved
    // Material selection is an explicit zero and survives every restart.
    canvas.bigSur=num(L"interfaceStyle",1)==1;
    dynamic=num(L"dynamic",1)!=0;themeMode=cfg.dark?2:cfg.light?1:std::clamp(num(L"theme",0),0,2);
    canvas.glassDim=std::clamp(num(L"glassDim",num(L"glassBlur",0)),0,100);
    glassEnabled=num(L"liquidGlass",1)!=0;
    userReduced=num(L"reduced",0)!=0;
    // Older profiles wrote zero even when the user never touched this switch.
    motionExplicit=userReduced||num(L"motionExplicit",0)!=0;
    cacheMb=std::clamp(num(L"cache",64),0,1024);
    quality=yt::Quality(std::clamp(num(L"musicQuality",0),0,2));
    autoplayRadio=num(L"autoplayRadio",1)!=0;
    syncSources=num(L"syncSources",1)!=0;
    lyricDefault=lyricSourceFromKey(settings[L"lyricSource"]);
    lyricApi=settings[L"lyricApi"];
    if(lyricApi.size()>2048||lyricApiUrl(lyricApi,Track{}).empty())lyricApi.clear();
    lyricTheme=num(L"lyricTheme",int(LyricTheme::AppleMusic))==int(LyricTheme::Classic)?
        LyricTheme::Classic:LyricTheme::AppleMusic;
    appleLyricSize=std::clamp(num(L"appleLyricSize",100),80,140);
    panelLyrics.enabled=num(L"panelLyrics",0)==1;
#if YADA_FULL
    videoEnabled=num(L"videoEnabled",1)!=0;
#endif
#if YADA_LYRIC_EFFECTS
    stage.style=kinetic::Style(std::clamp(num(L"lyricMotion",0),0,int(kinetic::styles)-1));
    stage.font=std::clamp(num(L"lyricFont",0),0,lyricFontCount-1);
#endif
    if(auto it=settings.find(L"lyricCaption");it!=settings.end())stage.caption=it->second;
#if YADA_LYRIC_EFFECTS
    // Keep pins stable when a new effect is inserted in a future catalog.
    for(int i:kinetic::textGroups){
        auto saved=settings.find(std::format(L"lyricPart{}",i));
        if(saved==settings.end()||saved->second.empty())continue;
        auto parts=kinetic::lyricParts(i);
        auto found=std::ranges::find(parts,saved->second,&kinetic::Part::key);
        if(found!=parts.end())stage.pins[i]=unsigned(found-parts.begin())+1;
    }
#endif
    onlineSuggestions=num(L"onlineSuggestions",1)!=0;
    closeToTray=num(L"closeToTray",0)!=0;
    playOnStartup=num(L"playOnStartup",0)!=0;
#if YADA_NEW_YEAR
    welcome.enabled=num(L"yearWelcome",1)!=0;
    welcome.heard=num(L"yearHeard",0);
#endif
    if(playOnStartup&&!cfg.hidden&&!cfg.preview&&!cfg.listen&&cfg.paths.empty()&&
       cfg.page==Page::Home&&cfg.startTrack<0&&!cfg.autoplay&&startupTransport.empty()&&
       (lib.track.id||(extensions.active("native-osu")&&num(L"osuActive",0)))){
        cfg.autoplay=true;
        playPending=true;
    }
    compactHome=num(L"compactHome",0)!=0;
    saveSearches=num(L"saveSearches",1)!=0;
    if(startupCacheReady)network.enqueue([this,n=cacheMb]{provider->cacheLimit(n/2);});
    mini=num(L"mini",0)!=0;sort=std::clamp(num(L"sort",0),0,4);descending=num(L"descending",0)!=0;
    // Import the old master once. An existing profile keeps its original
    // speed, independent bass, EQ power, curve and enhancement settings.
    auto& global=fx.studio;
    if(!decodeMix(settings[L"studio"],global)||!global.ownTone){
        global=studioPreset(0);
        global.eq.enabled=num(L"eq",0)!=0;global.bass=std::clamp(num(L"bass",0),0,12);
        global.eq.preset=std::clamp(num(L"preset",0),-1,7);
        for(int i=0;i<4;++i)global.eq.enhance[i]=std::clamp(num(L"enhance"+std::to_wstring(i),0),0,100);
        for(int i=0;i<10;++i)global.eq.bands[i]=float(std::clamp(num(L"band"+std::to_wstring(i),0),-12,12));
        auto mode=SpeedMode(std::clamp(num(L"speedMode",0),0,int(SpeedMode::SpeedUp)));
        if(mode!=SpeedMode::Normal)global.speed=std::clamp(num(L"speedPercent",125),105,150);
        global.keep=mode==SpeedMode::SpeedUp;
        global.custom=global!=studioPreset(0);
#if !YADA_FULL
        // Preserve legacy preferences for Full before reducing the live EQ.
        settings[L"studio"]=encodeMix(global);
#endif
    }
#if YADA_FULL
    auto& remix=fx.automatic;
    remix.mode=AutoRemix::Mode(std::clamp(num(L"autoMix",AutoRemix::Mashup),0,2));
    remix.depth=std::clamp(num(L"autoDepth",80),0,100);
    remix.drops=num(L"autoDrops",1)!=0;
    remix.drums=num(L"autoDrums",1)!=0;
    remix.bass=num(L"autoBass",1)!=0;
#else
    // Read only the EQ from a shared Full profile. Never activate a
    // stored pitch, tempo, mic, vocal removal or other studio effect.
    auto tone=global.eq;
    global=studioPreset(0);
    global.eq.enabled=tone.enabled;global.eq.bands=tone.bands;global.eq.preset=tone.preset;
#endif
    fx.normalize=num(L"normalize",0)!=0;
    eq.curve=num(L"eqCurve",0)!=0;
    audio->volume=cfg.hidden||muted?0:volume;audio->update(fx);
    volumeFill.jump(muted?0:volume);
    restored=true;
    startup::log.resume=startup::ticks();
    if(lib.track.id){
        current=lib.track.id;
        tracks.emplace(current,std::move(lib.track));
        restorePosition();
    }
    for(int j=0;j<10;j++){
        auto key=L"recentSearch"+std::to_wstring(j);
        if(!settings[key].empty())island.history.push_back(settings[key]);
    }
    updateTheme(true);panel.jump(sidePlayer(dest.page));
    island.dirty=true;
    if(searchFocus&&onlineSuggestions&&query.size()>=2)SetTimer(hwnd,14,260,nullptr);
    if(metrics.presents||startupCacheReady)prepareResume();
    // Fetch online shelves while the file worker hydrates the library.
    if(!trayActive&&(dest.page==Page::Home||dest.page==Page::Music)&&
       (!dest.music||(!dest.music->busy&&!dest.music->received)))loadMusic();
    request();
}
void App::restorePosition(){
    mixState=initialMix(current);
    length=std::max(0.,active()->duration);
    auto key=L"position";
#if YADA_FULL
    if(pulse.restoringQueue&&current==pulse.track)key=L"osuPosition";
#endif
    auto saved=cfg.startPosition>0?cfg.startPosition:_wtoi(settings[key].c_str())*.001;
    position=std::clamp(saved,0.,length);
}
void App::hydrate(Hydration lib){
    // Playback may already be running, paused, or seeked. Install the worker's
    // containers in constant time and keep the live clock and decoder intact.
    auto& data=lib.data;
#if YADA_FULL
    if(data.invalidMix)messageError(L"Some remix versions are damaged or need a newer app");
    versions=std::move(lib.versions);
#endif
    marks=std::move(lib.marks);lists=std::move(data.lists);
    ++playback.orderVersion;
    playback.queue=std::move(data.queue);playback.cursor=lib.cursor;playback.manualEnd=lib.manualEnd;
    savedQueueSlots=std::move(lib.index.queueSlots);
    playback.original=std::move(lib.original);playback.shuffled=!playback.original.empty();
    // A play after Clear may already belong to the new history. First
    // filter the loaded snapshot, then merge the live recording.
    if(historyRevision)lib.index.all.clearHistory();
    if(current&&lib.index.tracks.contains(current)){
        auto& t=lib.index.tracks.at(current);
        if(length>0)t.duration=length;
        if(playedEarly){
            t.plays=active()->plays;t.last=active()->last;t.historyRevision=historyRevision;
            if(t.music())lib.index.all.updateMusic(t);
        }
    }
#if YADA_FULL
    if(pulse.restoringQueue&&current&&current==pulse.track){
        lib.index.tracks.insert(tracks.extract(current));
        playback.reset({current},0,false,rng);
    }
#endif
    tracks.swap(lib.index.tracks);musicRecords.swap(lib.index.music);
    libraryOrder=std::move(lib.index.all);
    ++trackRevision;
    auto selected=playback.queue.empty()?Id{}:playback.queue[playback.cursor];
#if YADA_FULL
    if(pulse.resumeSong)selected=0;
#endif
    if(current!=selected){
        // The saved slot itself was unavailable or the selected ID changed.
        if(current){
            playPending|=playing;resumeHandled=false;
            releasePrime();cancelRecovery();audio->stop();playing=readyToPlay=recordPlay=false;
        }
        current=selected;
        if(current)restorePosition();
        panel.jump(sidePlayer(dest.page));
    }
    libraryDirty=loaded=true;
    pluginsChanged();
    if(dest.page==Page::Plugins&&!extensions.ready&&!extensions.busy)
        pluginAction({A::Plugin,plugins::Browse});
    if(taskbarEnabled&&!cfg.hidden&&!cfg.preview)mediaUpdate();
    startup::log.hydrated=startup::ticks();
    if(readyToPlay)syncNext();
    if(playedEarly)extendRadio();
    if(endedEarly)skip(1,true);
#if YADA_FULL
    if(pulse.resumeSong||pulse.restoringQueue||dest.page==Page::Osu)scanOsu();
#endif
    prepareResume();
    if((dest.page==Page::Music||dest.page==Page::Search||accountSection(dest.page))&&
       (!dest.music||(!dest.music->busy&&!dest.music->received)))loadMusic();
    if(cfg.focusSearch&&!searchFocus)action(A::Search);
    if(cfg.hidden&&cfg.hoverX>=0){mx=float(cfg.hoverX);my=float(cfg.hoverY);islandPointer(mx,my);}
#if YADA_FULL
    if(cfg.preview&&cfg.page==Page::Remix&&!cfg.previewItems.empty()){
        constexpr View studioViews[]{L"Stems",L"Pads",L"Export"};
        for(int i=0;i<3;++i)if(cfg.previewItems.front()==studioViews[i]){
            decks.session.open=true;decks.session.target=i;
            fx.automatic.mode=AutoRemix::Off;
            cfg.previewItems.erase(cfg.previewItems.begin());break;
        }
    }
#endif
    if(cfg.preview&&current){
        expanded=cfg.fullPlayer||(cfg.showQueue&&!panel.goal);
        expand.jump(expanded);
        // Match the normal full-window layout without changing window styles.
        coverLyrics=cfg.coverLyrics;stage.reveal.jump(coverLyrics);
        if(coverLyrics)showStageControls();
#if YADA_LYRIC_EFFECTS
        if(cfg.motionStyle>=0)stage.style=kinetic::Style(cfg.motionStyle);
        if(cfg.motionGroup>=0){
            stage.tools=true;stage.group=kinetic::adjacentTextGroup(cfg.motionGroup,0);stage.panel.jump(1);
        }
#endif
        if(cfg.showQueue)toggleUpNext(true);
    }
#if YADA_FULL
    if(cfg.osuLibrary&&pulse.enabled){go(Page::Osu);}else
#endif
    if(cfg.audioDevices)deviceAction(A::Devices);
    else if(cfg.listen)roomAction(A::Listen);
    else if(cfg.controls)toggleControls(true);
    else if(cfg.drawer)toggleDrawer(true);
    else if(cfg.overview)toggleOverview(true);
    if(!trayActive&&!textWaiting&&lyrics.lines.empty())readLines();
    // Never steal focus from file launches, automation or a pending dialog.
    // An older profile keeps its existing preferences and selected channel.
    guide.paused=Guide::resumable(_wtoi(settings[L"setupDraft"].c_str()));
    bool demo=cfg.preview&&cfg.setupStep>=0;
    if(demo||(!cfg.pluginPage&&!cfg.hidden&&!cfg.preview&&!cfg.exercise&&!cfg.seconds&&cfg.paths.empty()&&
       !cfg.listen&&!cfg.focusSearch&&!cfg.controls&&!cfg.overview&&!cfg.drawer&&!cfg.audioDevices&&
       !modal&&!searchFocus&&!expanded&&!pages.active()&&settings[L"setupComplete"]!=L"1")){
        startGuide();
        if(demo){
            guide.open.jump(1);
            guide.step=Guide::available(cfg.setupStep);
            guide.from=std::max(0,Guide::next(guide.step,-1));
            if(cfg.setupProgress>=0){
                if(guide.step==Guide::Welcome)guide.open.jump(cfg.setupProgress);
                else guide.progress=cfg.setupProgress;
            }
            if(guide.step==Guide::Folder&&cfg.hoverX<0)guide.fan.jump(1);
        }
    }
    if(!cfg.paths.empty())scan(std::move(cfg.paths),true);
    if(cfg.hidden&&cfg.startTrack>=0)island.announceUntil=0;
    if(cfg.seconds>0)SetTimer(hwnd,8,UINT(cfg.seconds*1000),nullptr);
    if(cfg.exercise)SetTimer(hwnd,9,460,nullptr);
#if YADA_NEW_YEAR
    syncSeason();
    if(!cfg.preview&&!cfg.hidden&&!cfg.exercise&&!cfg.seconds&&!cfg.listen)
        SetTimer(hwnd,yearTimer,1100,nullptr);
#endif
    request();
}
void App::scan(Paths paths,bool launch){
    if(paths.empty())return;
    if(!loaded){
        if(cfg.paths.empty())cfg.paths=std::move(paths);
        else cfg.paths.insert(cfg.paths.end(),std::make_move_iterator(paths.begin()),std::make_move_iterator(paths.end()));
        return;
    }
    ++importing;request();
    auto scanFiles=[this,paths=std::move(paths),launch]{
        auto status=MFStartup(MF_VERSION);
        std::optional<BackgroundWork> priority;
        if(!launch)priority.emplace(BackgroundWork::Kind::BulkRead);
        auto ids=std::make_shared<Ids>();
        store.scan(paths,[this,launch,ids](Batch batch){
            for(auto& t:batch.tracks)t.prepare();
            post([this,b=std::move(batch),launch,ids]()mutable{
                if(!b.tracks.empty())invalidateOrder();
                Ids newSongs;
                for(auto& t:b.tracks){
                    auto id=t.id;
                    if(auto old=song(id)){
                        t.plays=old->plays;t.liked=old->liked;t.last=old->last;t.offset=old->offset;
                        t.historyRevision=historyRevision;
                    }
                    else{libraryOrder.append(t);++added;marks.available(id,true);if(smart)newSongs.push_back(id);}
                    tracks[id]=std::move(t);
                }
                if(!newSongs.empty())smartActivity(std::move(newSongs),false);
                for(auto& [name,order]:b.lists)lists[name]=std::move(order);
                // Unmodified songs also occur in ids, but not in tracks.
                if(!guide.folders.empty())indexGuideFolders(b.ids);
                ids->insert(ids->end(),b.ids.begin(),b.ids.end());
                skipped+=b.skipped;
                if(b.complete){
                    importing=std::max(0,importing-1);
                    if(!ids->empty()){
                        if(launch){
                            start(*ids);
                        }
                        else if(!current&&!together.guest()){++playback.orderVersion;playback.queue=*ids;moveTo(0,0,false);saveQueue();}
                        if(!launch)go(Page::Library);
                    }
                    if(!importing){
                        Str note=std::format(L"Added {} {}",added,added==1?L"song":L"songs");
                        if(skipped)note+=std::format(L"  ·  {} skipped",skipped);
                        showToast(note);skipped=added=0;
                    }
                }
                libraryDirty=true;
            });
        },[this]{return closing.load();});
        if(SUCCEEDED(status))MFShutdown();
    };
    if(launch)files.enqueueInteractive(std::move(scanFiles));
    else files.enqueue(std::move(scanFiles));
}
void App::saveTrack(Id id){
#if YADA_NEW_YEAR
    if(id==midnight::clipId)return;
#endif
#if YADA_FULL
    if(pulse.session.contains(id))return;
#endif
    if(together.temporary.contains(id))return;
    dirtyMusic.erase(id);
    if(auto t=song(id))files.enqueue([this,value=*t]{
        stagedMusic.erase(value.id);
        store.put({value});
    });
}
void App::saveOrder(const Str& name,const Ids& ids,OrderChange change){
    if(!name.empty()&&(pluginHost||nativeEnabled))pluginEvent("playlists");
    // A single unrelated online edit used to cause a hash lookup per
    // occurrence on every queue change. Match IDs on the file worker.
    // Writes carrying a new snapshot always form a FIFO boundary.
    // A partially completed cleanup may already have retired an ID
    // that was looked up again. Retire its old snapshot before staging
    // any newer metadata, even if this order does not yet reference it.
    flushRetiredMusic();
    bool coalesce=change==OrderChange::Reorder&&dirtyMusic.empty();
    auto write=[this,name,order=ids,updates=dirtyMusic.take(),history=historyRevision]()mutable{
#if YADA_NEW_YEAR
        std::erase(order,midnight::clipId);
#endif
        auto metadata=stagedMusic.select(std::move(updates),order,history);
        try{store.playlist(name,order,false,metadata,Store::Cleanup::Deferred);}
        catch(...){stagedMusic.restore(std::move(metadata));throw;}
    };
    if(coalesce)files.enqueueLatest(std::move(write),L"order:"+name,false);
    else files.enqueue(std::move(write));
    if(change==OrderChange::Contents)pruneMusic(true);
}
void App::saveList(const Str& name,OrderChange change){
    auto& list=lists[name];
    if(together.guest()&&!together.temporary.empty()&&
       std::erase_if(list,[&](auto id){return together.temporary.contains(id);}))change=OrderChange::Contents;
    saveOrder(name,list,change);
}
void App::saveQueue(bool keepRadio,OrderChange change){
    if(pluginHost||nativeEnabled)pluginEvent("queue");
    if(together.guest())return;
    if(shuffling)change=OrderChange::Contents;
    resetShuffle();
    if(together.hosting)resetRoomOrder();
    // The tray and the island use the queue directly. Rebuilding a sorted
    // library or re-ranking Home after a queue-only edit can cost a frame.
    if(dest.page==Page::Queue)libraryDirty=true;
    island.dirty=true;
    if(!keepRadio)cancelRadio();
#if YADA_FULL
    // osu! entries are session-local. Never overwrite the normal playlist
    // with IDs absent from the songs table, even for a mixed queue.
    if(!pulse.session.empty()&&std::ranges::any_of(playback.queue,[this](Id id){return pulse.session.contains(id);})){
        syncNext();return;
    }
#endif
    savedQueueSlots.clear(); // Store::playlist serializes contiguous slots.
    saveOrder(L"",playback.queue,change);syncNext();
}
void App::persist(Id changedBookmark){
    if(cfg.preview)return;
    if(!loaded){
        // Closing during hydration must not replace the real queue or saved
        // shuffle order with an incomplete one.
        Str key=L"position";
#if YADA_FULL
        if(pulse.restoringQueue)key=L"osuPosition";
#endif
        if(restored&&current)files.enqueue([this,key,at=int(position*1000),v=int(std::round(volume*100)),m=muted]{
            store.save({{key,std::to_wstring(at)},{L"volume",std::to_wstring(v)},{L"muted",m?L"1":L"0"}});
        });
        return;
    }
    auto set=[&](Str key,int val){settings[key]=std::to_wstring(val);};
    // A guest may save preferences, including while closing the app.
    // Only the suspended local player belongs in this device's resume data.
    auto local=together.saved?&*together.saved:nullptr;
    const auto& orderToSave=local?local->playback:playback;
    const auto& sound=local?local->fx:fx;
    set(L"volume",int(std::round(volume*100)));set(L"muted",muted);
    set(L"repeat",orderToSave.repeat);set(L"theme",themeMode);set(L"dynamic",dynamic);
    set(L"interfaceStyle",canvas.bigSur);
    set(L"musicQuality",int(quality));set(L"onlineSuggestions",onlineSuggestions);set(L"autoplayRadio",autoplayRadio);
    set(L"syncSources",syncSources);
    set(L"appleLyricSize",appleLyricSize);
    set(L"lyricTheme",int(lyricTheme));set(L"panelLyrics",panelLyrics.enabled);
#if YADA_FULL
    set(L"videoEnabled",videoEnabled);
#endif
#if YADA_NEW_YEAR
    set(L"yearWelcome",welcome.enabled);
#endif
    set(L"closeToTray",closeToTray);set(L"playOnStartup",playOnStartup);
    set(L"taskbarPlayer",taskbarEnabled);
    set(L"compactHome",compactHome);set(L"saveSearches",saveSearches);
#if YADA_LYRIC_EFFECTS
    set(L"lyricMotion",stage.style);
    set(L"lyricFont",stage.font);
#endif
    settings[L"lyricCaption"]=stage.caption;
#if YADA_LYRIC_EFFECTS
    for(int i=0;i<kinetic::groups;++i){
        auto pin=stage.pins[i];
        auto parts=kinetic::lyricParts(i);
        settings[std::format(L"lyricPart{}",i)]=pin&&pin<=parts.size()?parts[pin-1].key:View{};
    }
#endif
    set(L"glassDim",canvas.glassDim);
    set(L"liquidGlass",glassEnabled);
    set(L"reduced",userReduced);set(L"motionExplicit",motionExplicit);set(L"cache",cacheMb);set(L"mini",mini);
    set(L"sort",sort);set(L"descending",descending);
    auto resumeId=local?local->current:current;
    auto resumeMs=int((local?local->position:position)*1000);
    bool saveOrderState=true;
#if YADA_FULL
    auto osuPlugin=extensions.find("native-osu");
    if(osuPlugin&&osuPlugin->installed){
        set(L"osuSort",pulse.sort);set(L"osuGroup",pulse.group);set(L"osuMode",pulse.mode);
        settings[L"osuCollection"]=pulse.collectionName;
        settings[L"osuLastSong"]=std::to_wstring(pulse.lastSong);
        bool localOsu=resumeId&&resumeId==pulse.lastSong&&pulse.maps.contains(resumeId);
        set(L"osuActive",localOsu||pulse.resumeSong);
        if(localOsu){
            set(L"osuPosition",resumeMs);
            if(auto t=song(resumeId)){
                settings[L"osuAudio"]=t->path;settings[L"osuTitle"]=t->title;
                settings[L"osuArtist"]=t->artist;settings[L"osuFormat"]=t->format;
                const auto& maps=pulse.maps.at(resumeId);
                auto bg=std::ranges::find_if(maps,[](auto& map){return !map.background.empty();});
                settings[L"osuCover"]=bg==maps.end()?Str{}:bg->background;
            }
            if(!local)set(L"osuDuration",int(length*1000));
        }
    }else if(!extensions.safe){
        std::erase_if(settings,[](const auto& pair){return pm::Store::osuPreference(pair.first);});
    }
    saveOrderState=!pulse.session.contains(resumeId)&&!pulse.resumeSong;
#else
    if(resumeId&&settings.contains(L"osuActive"))set(L"osuActive",0);
#endif
    // The local osu! queue isn't stored in entries. Leave the normal queue's
    // cursor, clock and shuffle order together for fallback on missing files.
#if YADA_NEW_YEAR
    if(resumeId==midnight::clipId)saveOrderState=false;
#endif
    if(saveOrderState){
        set(L"shuffle",orderToSave.shuffled);
        auto cursor=orderToSave.cursor;
        auto end=orderToSave.pending()?orderToSave.sourceStart():0;
#if YADA_FULL
        if(!pulse.session.empty()&&cursor<orderToSave.queue.size()){
            // Project a mixed queue onto the regular library slots.
            auto regularBefore=[&](size_t n){
                return n-std::count_if(orderToSave.queue.begin(),orderToSave.queue.begin()+n,
                                       [this](Id id){return pulse.session.contains(id);});
            };
            cursor=regularBefore(cursor);
            if(end){end=regularBefore(end);if(end<=cursor+1)end=0;}
        }
#endif
#if YADA_NEW_YEAR
        if(welcome.track==midnight::clipId&&end&&end<=orderToSave.queue.size()&&
           std::find(orderToSave.queue.begin(),orderToSave.queue.begin()+end,midnight::clipId)!=orderToSave.queue.begin()+end)
            --end;
#endif
        set(L"cursor",cursor<savedQueueSlots.size()?savedQueueSlots[cursor]:int(cursor));
        set(L"queueManualEnd",end&&end<=savedQueueSlots.size()?savedQueueSlots[end-1]+1:int(end));
        settings[L"resumeTrack"]=std::to_wstring(resumeId);
        set(L"position",resumeMs);
    }
#if YADA_FULL
    const auto& automatic=sound.automatic;
    set(L"autoMix",int(automatic.mode));set(L"autoDepth",automatic.depth);
    set(L"autoDrops",automatic.drops);set(L"autoDrums",automatic.drums);set(L"autoBass",automatic.bass);
    settings[L"studio"]=encodeMix(sound.studio);
    set(L"normalize",sound.normalize);
#else
    // Keep Full-only settings intact when Lite writes its ten bands.
    RemixParams saved;
    if(!decodeMix(settings[L"studio"],saved)||!saved.ownTone)saved=studioPreset(0);
    saved.eq.enabled=sound.studio.eq.enabled;
    saved.eq.bands=sound.studio.eq.bands;
    saved.eq.preset=sound.studio.eq.preset;
    settings[L"studio"]=encodeMix(saved);
    set(L"normalize",sound.normalize);
#endif
    set(L"eqCurve",eq.curve);
    for(size_t j=0;j<10;j++)settings[L"recentSearch"+std::to_wstring(j)]=j<island.history.size()?island.history[j]:Str{};
    // Store::save upserts individual keys. Leave unrelated bookmarks on
    // disk and serialize potentially long shuffled queues on the file worker.
    if(together.temporary.contains(changedBookmark))changedBookmark=0;
    auto save=[this,s=settings,original=orderToSave.original,saveOrderState,changedBookmark,
               values=changedBookmark?marks.times(changedBookmark):Bookmarks::Times{}]()mutable{
        if(saveOrderState){
            auto& order=s[L"originalOrder"];order.clear();
            order.reserve(original.size()*20);
#if YADA_NEW_YEAR
            std::erase(original,midnight::clipId);
#endif
            for(auto id:original){order+=std::to_wstring(id);order+=L' ';}
        }
        if(changedBookmark){
            auto& value=s[L"marks"+std::to_wstring(changedBookmark)];value.clear();
            for(auto at:values){value+=std::to_wstring(at);value+=L' ';}
        }
        store.save(s);
    };
    // Preference snapshots supersede one another, individual bookmark
    // updates and all other file operations are strict FIFO boundaries.
    if(changedBookmark)files.enqueue(std::move(save));
    else files.enqueueLatest(std::move(save));
}
void App::updateTheme(bool immediate){
    // Once the user chooses, Windows setting changes and artwork updates
    // must preserve both possible overrides, including full motion.
    reduce=userReduced;
    if(!motionExplicit){
        BOOL animations=TRUE;
        SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION,0,&animations,0);
        reduce=!animations;
    }
    HIGHCONTRASTW hc{sizeof(hc)};
    highContrast=SystemParametersInfoW(SPI_GETHIGHCONTRAST,sizeof(hc),&hc,0)&&(hc.dwFlags&HCF_HIGHCONTRASTON);
    canvas.solidMaterials=highContrast||!glassEnabled;
    DWORD light=1,size=sizeof(light);
    RegGetValueW(HKEY_CURRENT_USER,L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",L"AppsUseLightTheme",RRF_RT_REG_DWORD,nullptr,&light,&size);
    SetupLayout::systemDark=light==0;
    dark=themeMode==2||(themeMode==0&&SetupLayout::systemDark);
    previous=theme;
    seed=dynamic&&seeds.contains(current)?seeds[current]:0x5364b7;
    desired=Theme::make(seed,dark);
    if(canvas.bigSur)desired=sur::palette(dark,desired,dynamic&&seeds.contains(current));
    if(!highContrast)extensions.style(desired);
    // Cover decoding and theme changes can finish after the last media event.
    publishTaskbar();
    palette.jump(immediate||reduce?1:0);palette.to(1);if(immediate||reduce)theme=desired;request();
    if(pluginHost||nativeEnabled)pluginEvent("theme");
}
void App::rebuild(){
    if(!previewScope){libraryDirty=false;island.dirty=true;}
    auto visibleRows=[&]{
        auto first=std::min(items.size(),size_t(pageRows.first));
        auto last=std::min(items.size(),size_t(pageRows.end));
        return std::span<const Id>(items).subspan(first,last-first);
    };
    Ids previousRows;
    if(!previewScope&&!reduce&&dest.page!=Page::Queue&&pageRows.first<pageRows.end){
        auto rows=visibleRows();
        previousRows.assign(rows.begin(),rows.end());
    }
    retireGroups(groups);
    items.clear();groups.clear();artistsByName.clear();quick.clear();daily.clear();speedDial.clear();
    artistAlbums.clear();
    turntable.count=0;
    itemsRevision=0;
    if(!previewScope&&dest.page==Page::Tuner){stationRequest.request_stop();stationPreview.clear();}
    grouping=false;
    // Search also shows the top local hit above the online results.
    // Keep its local order available when switching sources.
    if(dest.page==Page::Osu||dest.page==Page::Settings||dest.page==Page::Plugins||dest.page==Page::Accounts||
       dest.page==Page::Remix||dest.page==Page::Lyrics||dest.page==Page::Bookmarks||
       dest.page==Page::Music||((dest.page==Page::Liked||
       (dest.page==Page::Home&&account.signedIn()))&&dest.music&&!dest.music->local)){
        collectionSeconds=0;
        return;
    }
    bool groupBy=dest.page==Page::Library&&dest.tab!=Tab::Songs;
    if(groupBy||dest.page==Page::Tuner||dest.page==Page::Duplicates){
        collectionSeconds=0;
        groupLibrary(dest.tab,dest.page==Page::Duplicates);
        return;
    }
    collectionSeconds=0;
    if(dest.page==Page::Queue)items=playback.queue;
    else if(dest.page==Page::Playlists){
        // A tile needs the name and at most four covers. Look up visible
        // playlists in lists instead of copying every song on navigation.
        groups.reserve(lists.size());
        if(smart)smartGroups();
        for(auto& entry:lists)groups.push_back({entry.first,{}});
    }else if(dest.page==Page::Collection){
        if(dest.smartId)smartCollection();
        else if(groupMembers)selectLibrary(Page::Collection,*groupMembers);
        else{
            auto tab=dest.playlist?Tab::Songs:dest.tab;
            const auto& members=dest.playlist?lists[dest.title]:
                tab!=Tab::Songs&&dest.members.empty()?all:dest.members;
            selectLibrary(Page::Collection,members,nullptr,tab,dest.title);
        }
        if(artistDetailPage()){
            // Reuse the collection order. No scans or string allocation on scroll.
            std::unordered_set<View> seen;
            for(auto id:items)if(auto t=song(id);t&&!t->album.empty()&&seen.insert(t->album).second)
                artistAlbums.push_back(id);
        }
    }else if(dest.page==Page::Daily&&!dest.members.empty()){
        selectLibrary(Page::Collection,dest.members);
    }else if(dest.page==Page::Home||dest.page==Page::Daily){
        if(dest.page==Page::Home&&account.active<0&&all.size()<8&&dest.music){
            // A new library can have suggestions that are not library tracks.
            Ids pool=all;
            std::unordered_set<Id> seen(pool.begin(),pool.end());
            for(const auto& entry:dest.music->result->rows){
                auto id=previewScope?stableId(L"ytm:"+entry.id):rememberMusic(entry);
                if(id&&song(id)&&seen.insert(id).second)pool.push_back(id);
                if(pool.size()==32)break;
            }
            selectLibrary(Page::Home,pool);
        }else selectLibrary(Page::Home,all);
        daily=quick;
        std::mt19937 today(unsigned(std::time(nullptr)/86400));
        std::shuffle(daily.begin(),daily.end(),today);
        if(daily.size()>25)daily.resize(25);
        if(dest.page==Page::Daily){
            items=daily;
            for(auto id:items){
                auto t=song(id);
                if(!t||!(t->duration>0)){collectionSeconds=0;break;}
                collectionSeconds+=t->duration;
            }
        }
    }else if(dest.page==Page::Search){
        selectLibrary(Page::Search,all,nullptr,Tab::Songs,searchKey(island.submitted));
    }else selectLibrary(dest.page,all);
    if(grouping)return;
    if(!previousRows.empty())pageRows.reflow(previousRows,visibleRows());
    if(!previewScope&&dest.page==Page::Home){
        std::erase_if(pickCards,[&](const auto& p){return reduce||std::ranges::find(quick,p.first)==quick.end();});
        std::erase_if(dialCards,[&](const auto& p){return reduce||std::ranges::find(speedDial,p.first)==speedDial.end();});
    }
    // Rankings can change when playing or liking a track. Return the
    // lifted card to the same song even if it is now in a different slot.
    if(!previewScope&&peek.key&&!peek.removed){
        auto& source=peek.root();
        auto type=source.action.type;
        if(type==A::SpeedDial||type==A::Quick||(type==A::Select&&dest.page!=Page::Search)){
            const auto& rows=type==A::SpeedDial?speedDial:type==A::Quick?quick:items;
            if(size_t(source.action.slot)>=rows.size()||rows[source.action.slot]!=source.id){
                auto it=std::ranges::find(rows,source.id);
                if(it==rows.end())peek.removed=true;
                else{source.action.slot=int(it-rows.begin());peek.retarget=true;}
            }
        }
    }
}
void App::open(Destination next,bool returning,bool restore){
    bool keepPull=false;
#if YADA_FULL
    if(next.page==Page::Osu&&!pulse.enabled)return;
    keepPull=next.page==Page::Osu&&drag.type==Drag::Type::Island&&islandPull.pulling()&&canPulse();
    if(next.page==Page::Osu&&appleLyrics())panel.jump(0);
    pulse.menu=0;
    if(!((dest.page==Page::Osu&&next.page==Page::Lyrics)||
         (dest.page==Page::Lyrics&&next.page==Page::Osu)))pulse.motion.reset();
    if(pulse.preparing())leavePulse(false);
    pulse.loadUntil=0;
#endif
    if(!keepPull)islandPull={};
    islandLyricsSession=false;
    pullRefresh={};
    ++matchRevision;
    releaseDeckKeys();deckKeys.open=false;remixJump={};
    endDeckContact(false);
    cancelMixDrag();compareMix(false);
    closePreview(true);
    if(!keepPull)cancelGesture();
    if(pages.landing()){pages.home.jump(1);pages.overview.jump(0);}
    reorder={};pageRows={};pickCards.clear();dialCards.clear();loading={};confirmSiteClear=false;
    if(pages.menu)toggleDrawer(false);
    if(pages.recent)toggleOverview(false);
    pages.quick.jump(1);pages.swapping=false;
    if(shade.active)toggleControls(false);
    shade.entering=shade.returning=false;
    pageMotion(returning,next.page);
    dest.scrollY=scroll.get();dest.quickX=picks.offset.get();
    if(dest.music){
        dest.music->scroll=scroll.get();
        dest.music->busy=false;
        pageRequest.request_stop();
    }
    const bool leavingSettings=(dest.page==Page::Settings||dest.page==Page::Plugins)&&next.page!=dest.page;
    if(!returning){
        rememberDestination(next,restore);
    }else if(dest.music&&dest.music.use_count()==1)retireMusic(std::move(dest.music->result));
    stationRequest.request_stop();pendingSort.reset();groupMembers.reset();
    if(leavingSettings){
        settingsQuery.clear();
        if(!searchFocus&&!modal&&typing){typing=false;editor.release();KillTimer(hwnd,10);}
    }
    startupWheel=0;
    dest=std::move(next);dest.preview.Reset();dest.redrawPreview=false;
#if YADA_FULL
    if(dest.page==Page::Osu){
        if(!pulse.indexed&&!pulse.scanning)scanOsu();
        if(!returning&&!restore)pulse.revealSong=true;
    }
#endif
    if(dest.page==Page::Queue)startup::once(startup::log.navigation);
    if(dest.page!=Page::Search)together.finding=false;
    if(dest.page==Page::Stats)for(auto& reveal:statReveal)reveal.jump(0);
    libraryDirty=true;scroll.reset();picks={};canScroll=false;freeScrollUntil=0;focus=0;
    if(returning||restore){
        scroll.bounds(dest.scrollY+1,mainRect.h,reduce);scroll.jump(dest.scrollY);
        picks.offset.bounds(dest.quickX+1,mainRect.w,reduce);picks.offset.jump(dest.quickX);
    }
    if(searchFocus&&dest.page!=Page::Search)dismissSearch();
    if(dest.page==Page::Search)island.submitted=query=dest.title;
    else island.title.flying=false;
    if(dest.page==Page::Search||dest.page==Page::Music||dest.page==Page::Home||accountSection(dest.page)){
        // Cached Home can already be visible while a fresh guest feed is
        // pending. Re-entering loadMusic here would reset that viewport.
        const bool resumeHome=returning&&leavingSettings&&dest.page==Page::Home&&
                              dest.music&&(dest.music->local||!dest.music->result->rows.empty());
        if(!dest.music||(!dest.music->received&&!resumeHome))loadMusic();
        else{
            pageRequest=std::stop_source{};
            scroll.bounds(dest.music->scroll+1,mainRect.h,reduce);scroll.jump(dest.music->scroll);
        }
    }
    if(dest.page==Page::Lyrics&&active()&&active()->music()&&lyrics.needsLookup()&&!textWaiting)lookupMusicLyrics(*active());
    if(dest.page!=Page::Lyrics)island.lyric.flying=false;
    expanded=false;
    if(dest.page==Page::Home&&!returning&&!restore)arriveHome();
    if(dest.page==Page::Plugins&&!extensions.ready&&!extensions.busy)
        pluginAction({A::Plugin,plugins::Browse});
    if(pluginHost||nativeEnabled)pluginEvent("page");
    request();
}
void App::go(Page page){
    compareMix(false);
    if(page==Page::Tuner&&dest.page!=Page::Tuner){openTuner();return;}
    if(page==Page::Music&&(!dest.music||dest.music->query.page!=yt::Page::Explore)){
        openMusic({yt::Page::Explore});return;
    }
    if(page==dest.page){
        if(page==Page::Home&&dest.music&&dest.music->local)musicAction({A::LibrarySource,0});
        setScroll(0);return;
    }
    if(page==Page::Home){
        if(dest.page==Page::Settings&&!backstack.empty()&&backstack.back().page==Page::Home){
            // A settings round-trip keeps the Home tab and scroll anchor,
            // including local Home without an online response.
            auto resume=std::move(backstack.back());
            backstack.pop_back();
            open(std::move(resume),true);
            return;
        }
        // Returning from another section can use the last good Home
        // response immediately. Refresh still explicitly fetches new data.
        auto home=std::find_if(backstack.rbegin(),backstack.rend(),[](auto& d){
            return d.page==Page::Home&&d.music&&d.music->received&&d.music->error.empty();
        });
        if(home!=backstack.rend()){
            home->music->local=false;
            open({Page::Home,Tab::Songs,{},{},false,home->music});
            scroll.reset();return;
        }
    }
    open({page,Tab::Songs,{},{},false});
}
void App::back(){
    compareMix(false);
    if(drag.type!=Drag::Type::None){cancelGesture();return;}
    if(dialog()==Dialog::Together&&backInRoom())return;
    if(modal){hide(true);return;}
    if(peek.shown()){if(!previewBack())closePreview();return;}
    if(pages.menu){toggleDrawer(false);return;}
    if(pages.recent){toggleOverview(false);return;}
    if(shade.active){toggleControls(false);return;}
    if(upNext.open){toggleUpNext(false);return;}
    if(coverLyrics&&stage.tools){stage.tools=false;request();return;}
    if(coverLyrics){toggleCoverLyrics();return;}
    if(!immersive&&islandLyricsSession&&appleLyrics()&&!backstack.empty()){
        auto priorPage=std::move(backstack.back());backstack.pop_back();
        open(std::move(priorPage),true);
        wasApple=false;nav.jump(1);pageEntry=1;
        islandPull.pinned=true;islandPull.panel.jump(1);
        islandPull.stage.jump(reduce?0:1);islandPull.stage.to(0);
        islandPull.x=island.shell.cx();islandPull.y=island.shell.cy();
        request();return;
    }
    if(dest.page==Page::Plugins&&!extensions.selected.empty()){
        if(extensions.confirm!=plugins::Cancel)extensions.confirm=plugins::Cancel;
        else if(extensions.section==plugins::Code||extensions.section==plugins::Panel){
            extensions.section=plugins::Overview;
            extensions.file=extensions.sheet=0;
            pluginTreeScroll.reset();
        }else{
            extensions.selected.clear();
            extensions.section=plugins::Overview;
        }
        backPreview=false;backDrag.jump(0);
        const bool list=extensions.selected.empty()&&storeMotionState.listSaved;
        if(list)scroll.bounds(storeMotionState.listScroll+1,mainRect.h,true);
        scroll.jump(list?storeMotionState.listScroll:0);
        if(list)storeMotionState.listSaved=false;
        request();return;
    }
    if(immersive){fullscreen(false);return;}
    if(expanded){expanded=false;request();return;}
    if(searchFocus){dismissSearch();return;}
    if(roomSearch()){finishRoomSearch();return;}
#if YADA_FULL
    if(dest.page==Page::Remix&&deckKeys.open){deckKeyAction(A::DeckKeys);return;}
#endif
    // A deep link or an evicted root can leave a non-Home page without a
    // parent. Treat this last step as a pop too, or Back recreates its source.
    if(backstack.empty()){
        if(dest.page!=Page::Home)open({Page::Home},true);
        return;
    }
    bool restoreControls=canvas.bigSur&&dest.viaPanel&&dest.page==Page::Settings;
    const bool reverse=restoreControls&&shade.entering;
    const bool beforeLayout=reverse&&dest.previewWidth<=0;
    auto d=std::move(backstack.back());backstack.pop_back();open(std::move(d),true);
    if(restoreControls){
        toggleControls(true);
        pageEntry=1;
        // Retarget from the last presented frame, including cancellation
        // before the first Settings frame has even been composed.
        if(!reverse){
            shade.origin=controls::settings(controls::destination(canvas.w(),canvas.h()));
            shade.launch.jump(1);
        }
        shade.launch.to(0);
        shade.returning=!reduce&&canvas.hasPrevious()&&shade.launch.active();
        if(shade.returning&&beforeLayout){
            dockOrigin=pageBounds(float(sidePlayer(Page::Settings)));
        }
        if(!shade.returning)nav.jump(1);
    }
}
}
