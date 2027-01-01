#include "ui/app.h"
#include "ui/updates.h"
#include <shlobj.h>
#include <shellapi.h>
#include <cstdlib>

namespace pm {
namespace {
bool launch(const Str& target){
    SHELLEXECUTEINFOW info{sizeof(info)};
    info.fMask=SEE_MASK_NOASYNC|SEE_MASK_FLAG_NO_UI;
    info.lpVerb=L"open";info.lpFile=target.c_str();info.nShow=SW_SHOWNORMAL;
    return ShellExecuteExW(&info)!=FALSE;
}
}
void App::openExternal(Str target,Str error){
    openExternal(std::move(target),[this,error=std::move(error)](bool opened){
        if(!opened)messageError(error);
    });
}
void App::openExternal(Str target,std::function<void(bool)> done){
    // Shell extensions can wait for another application to start. Keep
    // their COM apartment separate from playback and the file writer.
    shellWorker.enqueueInteractive([this,target=std::move(target),done=std::move(done)]()mutable{
        // Hidden UI tests capture the destination without opening real browser tabs.
        auto opened=cfg.hidden?writeText(cfg.root/L"test-browser-url.txt",target):launch(target);
        post([done=std::move(done),opened]{done(opened);});
    });
}
void App::show(Dialog d,Control* previewButton){
    releaseDeckKeys();
    if(!modal&&!previewButton)closePreview(true);
    auto source=previewButton?previewButton:invoking?byKey(invoking):keyboard?byKey(focus):at(mx,my);
    DialogLayer layer{d,source?source->bounds:Rect{},source?source->key:0,keyboard};
    layer.fromPreview=previewButton||(dialogDepth&&dialogs[dialogDepth-1].fromPreview);
    if(layer.fromPreview&&dialogDepth){
        auto& parent=dialogs[dialogDepth-1];
        layer.subject=parent.subject;
        layer.sourcePlaylist=parent.sourcePlaylist;layer.sourceIndex=parent.sourceIndex;
    }
    if(layer.fromPreview&&d==Dialog::AddTo&&dialogs.size()>dialogDepth){
        // Reopening the same picker during its return reverses the spring.
        const auto& closingLayer=dialogs[dialogDepth];
        if(closingLayer.fromPreview&&closingLayer.kind==d&&closingLayer.anchor==layer.anchor){
            layer.reveal=closingLayer.reveal;
            layer.scroll=closingLayer.scroll;
        }
    }
    if(d==Dialog::Together&&(!source||source->action.type!=A::Listen||source->action.arg!=Together::Open)){
        // Keyboard invocation uses the same origin as the rail button.
        layer.source={20,canvas.h()-66,46,46};layer.anchor=0;
        for(auto control:visible)if(control->action.type==A::Listen&&control->action.arg==Together::Open){
            source=control;layer.source=control->bounds;layer.anchor=control->key;break;
        }
    }
    if(d==Dialog::Together){
        layer.subject={A::Listen,Together::Open,int(RoomEntry::Rail)};
        if(source&&source->action.type==A::Listen&&source->action.arg==Together::Open)
            layer.subject=source->action;
        if(dialogs.size()>dialogDepth&&dialogs[dialogDepth].kind==d){
            // Reverse from the current zoom and keep the same launcher.
            auto& prior=dialogs[dialogDepth];
            layer.reveal=prior.reveal;layer.anchor=prior.anchor;layer.scroll=prior.scroll;
            layer.background=prior.background;
            layer.source=prior.source;layer.subject=prior.subject;
        }
    }
    if(d==Dialog::More)layer.subject=previewButton?peek.action:source?source->action:Action{};
    // Right-clicks on a wide row are anchored at the pointer. Buttons
    // in a preview or menu always open a child from their live bounds.
    if(d!=Dialog::Together&&!modal&&!previewButton&&!keyboard&&!invoking&&layer.source.has(mx,my)&&
       (layer.source.w>180||layer.source.h>125)){
        layer.source={mx-10,my-10,20,20};layer.anchor=0;
    }
    if(!layer.fromPreview){
        if(shade.active)toggleControls(false);
        if(pages.menu)toggleDrawer(false);
    }
    if(pages.recent)toggleOverview(false);
    cancelGesture();
    if(!layer.fromPreview||peek.root().action.type!=A::Suggestion)dismissSearch();
    lostFocus();
    const bool resumeShortcuts=d==Dialog::Shortcuts&&dialogs.size()>dialogDepth&&dialogs[dialogDepth].kind==d;
    if(resumeShortcuts)layer=std::move(dialogs[dialogDepth]);
    dialogs.resize(dialogDepth);
    layer.setOpen(true);
    dialogs.push_back(std::move(layer));++dialogDepth;
    menuList={};modal=true;typing=false;focus=pressed=0;keyboard=false;
    if(!resumeShortcuts)input.clear();
    caret=input.size();selectText=false;editIndex=0;
    request();
    if(d==Dialog::VersionName||d==Dialog::NewList||d==Dialog::OnlineList||d==Dialog::Shortcuts||d==Dialog::DeckLibrary||d==Dialog::FontPicker)typing=true;
    if(d==Dialog::Edit&&song(chosen)){
        auto& t=*song(chosen);title=t.title;artist=t.artist;album=t.album;
        typing=true;caret=title.size();
    }
}
void App::hide(bool backOneLevel){
    if(dialog()==Dialog::Together){
        if(together.enteredFullscreen)fullscreen(false);
        audio->visualizer.active.store(false,std::memory_order_relaxed);
        if(together.room)together.room->visualizer().active.store(false,std::memory_order_relaxed);
        stopRoomScan();
        if(!together.room)saveRoomProfile();
    }
    if(modal&&drag.type!=Drag::Type::None)cancelGesture();
    lostFocus();focus=pressed=0;
    if(modal){
        auto& top=dialogs[dialogDepth-1];
        if(backOneLevel&&top.keyboard)focusControl(top.anchor);
        size_t remaining=backOneLevel?dialogDepth-1:0;
        while(dialogDepth>remaining)dialogs[--dialogDepth].setOpen(false);
        if(reduce)dialogs.resize(remaining);
        if(!backOneLevel)closePreview();
        modal=dialogDepth>0;
        menuList={};
    }
    request();
}
void App::lostFocus(){
    editor.release();KillTimer(hwnd,10);searchFocus=false;typing=false;selectText=false;
    textDragging=false;textOffset=0;
}
void App::context(Action a){
    if(modal||pages.recent||drag.active)return;
    if((pages.menu||shade.active)&&a.type!=A::Peek){
        if(auto n=keyboard?byKey(focus):at(mx,my);n&&n->action==a)openPreview(*n,true);
        return;
    }
    switch(a.type){
    case A::Peek:
        if(peek.browsing()&&Preview::rowOf(a)>=0){
            auto& page=peek.stack.back();
            auto row=Preview::rowOf(a);
            if(page.kind!=PreviewKind::Lyrics&&size_t(row)<page.size()&&
               (page.kind==PreviewKind::Bookmarks||(!page.online&&page.tracks)||
                (page.online&&page.result->rows[row].track())))
                previewAction(peek.command(A::More,row));
        }
        else if(peek.id&&!peek.browsing())previewAction(peek.command(A::More));
        break;
#if YADA_NEW_YEAR
    case A::YearList:
#endif
    case A::Suggestion:case A::Collection:case A::TunerArtist:case A::Mix:case A::Daily:case A::MusicShelf:
        if(auto n=keyboard?byKey(focus):at(mx,my);n&&n->action==a)openPreview(*n,true);
        break;
    case A::MusicRow:
        if(dest.music&&size_t(a.slot)<dest.music->result->rows.size()&&!dest.music->result->rows[a.slot].track()){
            if(auto n=keyboard?byKey(focus):at(mx,my);n&&n->action==a)openPreview(*n,true);
        }else musicAction({A::MusicMore,a.arg,a.slot});
        break;
#if YADA_NEW_YEAR
    case A::YearSong:
#endif
    case A::Quick:case A::SpeedDial:case A::Select:case A::Jump:case A::More:case A::Like:chosen=a.arg;show(Dialog::More);break;
    case A::Expand:if(current){chosen=current;show(Dialog::More);}break;
    default:break;
    }
}
void App::action(Action a){
    if(dest.page==Page::Plugins&&!reduce&&!previewScope&&!modal){
        if(auto c=byKey(invoking?invoking:focus);c&&c->action==a&&!c->disabled){
            auto& m=storeMotionState;
            m.tap=c->bounds;m.tapKey=c->key;m.tappedAt=now();
            if(extensions.selected.empty())m.tappedArt=c->artwork;
        }
    }
    if(a.type==A::NativeAccessory){if(nativeEnabled)nativeActivate(a.arg);return;}
    if(cfg.report.empty())return performAction(a);
    // Time commands separately from delivery, layout and presentation.
    // Only record enum values, never a track ID, label or search text.
    bool disable=a.type==A::Deck&&a.arg==Decks::Mic&&audio&&audio->mic.active();
    unsigned op=a.type==A::Deck||a.type==A::Listen||a.type==A::Devices||a.type==A::Nav?unsigned(a.arg):0;
    if(a.type==A::Peek)op=unsigned(a.slot); // Preview::command stores the inner action here.
    if(inputStamp&&metrics.waiting.firstCommand==SIZE_MAX)metrics.waiting.firstCommand=metrics.commands.size();
    auto begin=now();
    performAction(a);
    double ms=(now()-begin)*1000;
    metrics.commands.push_back({a.type,op,ms,disable&&!audio->mic.active()});
    if(a.type==A::Listen&&a.arg==Together::Compose&&!metrics.firstComposeMs)metrics.firstComposeMs=ms;
}
void App::applyInterfaceStyle(bool music){
    canvas.bigSur=music;
    if(!music){shade={};dest.viaPanel=false;}
    // A thumbnail is already painted in the old style. Keep its
    // destination, but never replay those pixels after a switch.
    for(auto& entry:backstack){
        entry.preview.Reset();entry.items.clear();entry.redrawPreview=true;
    }
    sidebar={};
    pullRefresh={};
    musicTransition={};
    cachedFrame=false;previewReady=false;
    nav.jump(1);panel.jump(sidePlayer(dest.page));dockOrigin={};
    updateTheme(true);
}
void App::performAction(Action a){
    if(a.type!=A::InterfaceStyle&&styleReveal.active()){
        if(styleReveal.pending)applyInterfaceStyle(styleReveal.toMusic);
        styleReveal={};
    }
    if(a.type==A::Setup){
        if(modal)return;
        if(guide.active&&guide.layoutPeek==Guide::Peek::Holding&&a.arg==Guide::Restart)
            setupKey(VK_ESCAPE,false);
        else if(guide.active)setupAction(a.arg,a.slot);
        else if(a.arg==Guide::Restart&&loaded&&dest.page==Page::Settings){
            lostFocus();
            startGuide();
        }
        return;
    }
    if(islandPull.pinned&&islandPull.shortcuts){
        if(a.type==A::Search){islandPull.cancel();islandPull.searching=true;request();return;}
        if(a.type==A::Nav||a.type==A::IslandPlay)islandPull.cancel();
    }
#if YADA_FULL
    if(a.type==A::Pulse&&modal)hide();
#endif
    if(!modal&&!searchFocus&&(dest.page==Page::Settings||dest.page==Page::Plugins||dest.page==Page::Osu)&&typing&&a.type!=A::Field&&a.type!=A::ClearSearch){
        typing=false;editor.release();KillTimer(hwnd,10);
    }
#if YADA_FULL
    if(pulse.active()||(a.type>=A::OsuLibrary&&a.type<=A::PulseClear)){pulseAction(a);return;}
#endif
    if(a.type==A::Peek){previewAction(a);return;}
    if(pages.menu&&a.type!=A::Drawer&&(!peek.shown()||a.type==A::Nav))toggleDrawer(false);
    if(pages.recent&&a.type==A::Nav)toggleOverview(false);
    if((a.type>=A::Catalog&&a.type<=A::LibrarySource)||a.type==A::SearchSource){
        musicAction(a);request();return;
    }
    if(a.type==A::Spotify){
        spotifyAction(a);request();return;
    }
    auto id=a.arg;
    auto t=song(id);
    auto selected=song(chosen);
    const bool sourcePicker=dialog()==Dialog::LyricSources||(dialog()==Dialog::LyricSettings&&appleLyrics());
    switch(a.type){
    case A::Listen:roomAction(a);return;
    case A::FindRecording:findRoomRecording(id);return;
#if YADA_FULL
    case A::VersionAction:versionAction(a);request();break;
    case A::Vocal:vocalAction(a);break;
    case A::Deck:deckAction(a);break;
    case A::DeckLibrary:
        if(together.guest())break;
        if(!id)show(Dialog::DeckLibrary);
        else if(t&&dialog()==Dialog::DeckLibrary&&(a.slot==0||(a.slot==1&&active()))){
            hide(true);
            if(!active())scroll.jump(0);
            decks.browse=id;decks.loaded=-1;
            deckAction({A::Deck,a.slot?Decks::LoadB:Decks::LoadA,a.slot},false);
            decks.loaded=-1;
        }
        break;
    case A::DeckKeys:deckKeyAction(a);break;
#endif
    case A::Devices:deviceAction(a);return;
    case A::MixSection:
        if(id<decks.sections.size())remixJump={int(id),!cfg.hidden};
        break;
    case A::StudioScope:case A::StudioReset:case A::StudioUndo:case A::StudioPreset:
    case A::ToggleEQ:case A::Preset:case A::MixEdit:remixAction(a);break;
    case A::Minimize:ShowWindow(hwnd,SW_MINIMIZE);break;
    case A::Controls:toggleControls(!shade.active);break;
    case A::CloseControls:toggleControls(false);break;
    case A::PanelSettings:openPanelSettings();break;
    case A::Drawer:toggleDrawer(!pages.menu);break;
    case A::MiniPlayer:openMiniPlayer();break;
    case A::QueueTab:
        if(a.arg==UpNext::History)updateQueueHistory();
        upNext.choose(UpNext::Tab(a.arg));break;
    case A::QueueReplay:replayQueued(id);break;
    case A::QueueLocate:
        if(a.arg)upNext.list.to(queueSections(true).top(int(playback.cursor),62));
        else if(dest.page==Page::Queue)
            setScroll(rowsTop-pageContent().y+queueSections(false).top(int(playback.cursor),songStride())-
                      std::max(0.f,(scroller.intersect(pageContent()).h-songStride())*.4f));
        break;
    case A::QueueSheet:toggleUpNext(!upNext.open);break;
    case A::QueueSwipe:
        if(queueSwipe.motion.open()&&queueSwipe.matches(a,queueSwipe.tray))
            commitQueueSwipe(queueSwipe.motion.offset.goal>0?1:-1);
        break;
    case A::CoverTap:play();break;
    case A::Fullscreen:
        if(dialog()==Dialog::More)hide();
        fullscreen(!immersive);break;
    case A::MotionTools:case A::MotionStyle:case A::MotionFont:case A::MotionGroup:case A::MotionPart:
    case A::MotionPage:case A::MotionReset:case A::CaptionLanguage:case A::PlainLine:stageAction(a);break;
    case A::QueueFilter:extendRadio(int(id));break;
    case A::QueueScroll:upNext.filters.to(upNext.filters.goal()+a.slot*upNext.filters.page()*.75);break;
    case A::Overview:toggleOverview(!pages.recent);break;
    case A::ChooseRecent:chooseRecent(int(id));break;
    case A::ForgetRecent:if(a.slot)clearRecent();else forgetRecent(int(id));break;
    case A::RecentStep:stepRecent(a.slot);break;
    case A::GoHome:
        if(pages.recent)toggleOverview(false);
        expanded=false;go(Page::Home);arriveHome();break;
    case A::TunerArtist:
        if(id<groups.size()){
            stationRequest.request_stop();
            auto& name=groups[id].title;
            if(!std::erase(tunerArtists,name)){
                if(tunerArtists.size()<30)tunerArtists.push_back(name);
                else showToast(L"Choose up to 30 artists");
            }
            buildStation(true);
        }
        break;
    case A::TunerMode:
        if(int(id)!=variety){
            variety=std::clamp(int(id),0,2);
            buildStation(true);
        }
        break;
    case A::BuildStation:buildStation();break;
    case A::Maximize:ShowWindow(hwnd,IsZoomed(hwnd)?SW_RESTORE:SW_MAXIMIZE);break;
    case A::Close:PostMessageW(hwnd,WM_CLOSE,0,0);break;
    case A::Back:back();break;
    case A::Nav:
        if(shade.active)toggleControls(false);
        if(immersive)fullscreen(false);
        if(upNext.open)toggleUpNext(false);
        hide();expanded=false;
        if(Page(id)==Page::Plugins){
            compareMix(false);
            extensions.selected.clear();extensions.section=plugins::Overview;extensions.confirm=plugins::Cancel;
            if(a.slot==1){
                extensions.selected="native-visualizer";
                if(auto e=extensions.find(extensions.selected);e&&e->installed)extensions.section=plugins::Preferences;
            }
            settingsQuery.clear();
        }
        if(Page(id)==Page::Settings&&dest.page==Page::Settings){
            // Toggling the Settings button closes the whole surface, including
            // a Control Center that may have launched it before a style change.
            if(searchFocus)dismissSearch();
            dest.viaPanel=false;
            back();
        }else if(Page(id)==Page::Library&&a.slot>0&&a.slot<=int(Tab::Genres)+1){
            auto tab=Tab(a.slot-1);
            if(dest.page==Page::Library)performAction({A::Tab,Id(tab)});
            else open({Page::Library,tab,{},{},false});
        }else if(Page(id)==Page::Queue&&dest.page==Page::Queue)back();
        else go(Page(id));
        if(Page(id)==Page::Remix&&a.slot==1)remixJump={1,false};
        if(Page(id)==Page::Queue){scroll.bounds(double(playback.queue.size())*songStride(),mainRect.h,reduce);scroll.jump(std::max(0.,double(playback.cursor)*songStride()-songStride()));}
        break;
    case A::ManageFolders:
        if(loaded&&!guide.active){
            if(modal)hide();
            lostFocus();startGuide(true);
        }
        break;
    case A::ForgetFolderSongs:
        if(dialog()==Dialog::RemoveFolder){
            auto& layer=dialogs[dialogDepth-1];
            layer.forgetSongs=!layer.forgetSongs;
            request();
        }
        break;
    case A::ConfirmFolder:
        if(dialog()==Dialog::RemoveFolder)removeFolder(dialogs[dialogDepth-1]);
        break;
    case A::Import:show(Dialog::Add);break;
    case A::Files:case A::Directory:case A::ImportLyrics:hide();importDialog(a.type==A::Directory,a.type==A::ImportLyrics);break;
    case A::Search:
        if(!searchFocus){
            if(modal)hide();searchFocus=true;typing=false;island.dirty=true;
            island.energyUntil=now()+2.5;
            if(onlineSuggestions&&query.size()>=2)SetTimer(hwnd,14,260,nullptr);
        }
        focusField();break;
    case A::Suggestion:
        if(size_t(a.slot)<island.suggestions.size()&&island.suggestions[a.slot].track==a.arg)
            chooseSuggestion(size_t(a.slot));
        break;
    case A::SubmitSearch:submitSearch(query);break;
    case A::DismissSearch:if(id)toastUntil=0;else dismissSearch();break;
    case A::CompactHome:
        compactHome=!compactHome;
        // Density changes only the layout. Keep the live result, scroll
        // positions and preview until the reflowed Home can replace it.
        for(auto& card:sidebar.cards)card.slot=-1;
        cachedFrame=false;
        persist();request();break;
    case A::StartInTray:{
        // This flag is read before the database worker and graphics start.
        auto path=cfg.root/L"start-in-tray";
        bool ok;
        if(startInTray)ok=DeleteFileW(path.c_str())||GetLastError()==ERROR_FILE_NOT_FOUND;
        else{
            HANDLE flag=CreateFileW(path.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
            ok=flag!=INVALID_HANDLE_VALUE||GetLastError()==ERROR_FILE_EXISTS;
            if(flag!=INVALID_HANDLE_VALUE)CloseHandle(flag);
        }
        if(ok){
            startInTray=!startInTray;
            if(!trayProperty.empty()){
                if(startInTray)SetPropW(hwnd,trayProperty.c_str(),HANDLE(1));
                else RemovePropW(hwnd,trayProperty.c_str());
            }
        }
        else showToast(L"Could not save startup preference");
        break;
    }
    case A::CloseToTray:closeToTray=!closeToTray;persist();break;
    case A::TaskbarPlayer:
        taskbarEnabled=!taskbarEnabled;
        if(!taskbarEnabled)updateTaskbarPanel(true);
        settings[L"taskbarPlayer"]=taskbarEnabled?L"1":L"0";
        if(!cfg.hidden&&!cfg.preview){
            taskbarPlayer.enable(hwnd,taskbarEnabled);
            mediaUpdate();
            syncTrayIcon();
        }
        persist();request();break;
    case A::PlayOnStartup:playOnStartup=!playOnStartup;persist();break;
    case A::SaveSearches:saveSearches=!saveSearches;persist();break;
    case A::ForgetSearch:island.history.clear();island.dirty=true;persist();showToast(L"Recent searches cleared");break;
    case A::IslandLyrics:
#if YADA_FULL
        if(canPulse()){openPulse();break;}
#endif
        action(A::Lyrics);break;
    case A::IslandClose:dismissIsland();break;
    case A::IslandFull:
#if YADA_FULL
        if(canPulse()){openPulse(true);break;}
#endif
        if(active()&&islandPull.pinned){
            islandPull.pinned=false;islandPull.committing=true;islandPull.stage.to(1);
        }
        break;
    case A::ShowUpcoming:action({A::Nav,Id(Page::Queue)});break;
    case A::IslandPlay:play();break;
    case A::IslandNext:skip(1);break;
    case A::IslandPrevious:skip(-1);break;
    case A::ClearSearch:
        if(!modal&&(dest.page==Page::Settings||dest.page==Page::Plugins)){
            settingsQuery.clear();scroll.jump(0);
            if(typing){focusField();editor.replace(L"");}
            break;
        }
        if(dialog()==Dialog::Shortcuts||dialog()==Dialog::DeckLibrary||dialog()==Dialog::FontPicker){typing=true;focusField();}
        else if(!searchFocus)action(A::Search);
        editor.replace(L"");break;
    case A::Tab:
        if(dest.tab!=Tab(id)){
            tabDirection=int(id)>int(dest.tab)?1:-1;
            if(canvas.bigSur&&dest.page==Page::Library){
                pageMotion(false,dest.page);
                previewReady=false; // Tabs do not push a destination onto Back.
            }else{tabArrival.jump(0);tabArrival.to(1);}
            pendingSort.reset();dest.tab=Tab(id);pageRows={};libraryDirty=true;
        }
        scroll.jump(0);break;
    case A::ArtistRecord:
        if(artistDetailPage()&&turntable.artist==a.arg){
            if(!reduce)turntable.impact.v=17;
            if(turntable.ownsTrack&&turntable.checked==current&&current)play();
            else performAction(dest.music?A::MusicPlay:A::PlayAll);
        }
        break;
    case A::Play:play();break;
    case A::Previous:skip(-1);break;
    case A::Next:skip(1);break;
    case A::Mute:
        muted=!muted;if(!muted&&volume<.01f)volume=.55f;audio->volume=cfg.hidden||muted?0:volume;
        if(guide.test)guide.test->volume=audio->volume.load();
        if(together.room)together.room->volume(audio->volume);
        break;
    case A::Like:
        if(t){
            if(together.temporary.contains(id)){findRoomRecording(id);break;}
            if(modal&&dialog()==Dialog::More)hide();
            t->liked=!t->liked;
            if(pluginHost||nativeEnabled)pluginEvent("liked");
            bool changed=t->music()&&libraryOrder.updateMusic(*t);
            invalidateOrder(changed?-1:likesChanged);
            saveTrack(id);
            // Heart state is drawn straight from the track. Only rebuild
            // pages whose membership, counts or ranking can have changed.
            if(t->music()||dest.page==Page::Liked||dest.page==Page::Stats||
               dest.page==Page::Home||dest.page==Page::Tuner||
               (dest.page==Page::Daily&&dest.members.empty()))libraryDirty=true;
            island.dirty=true;
        }
        break;
    case A::SpeedDial:case A::Quick:case A::Select:case A::Jump:{
        if(!t)break;
        // A finished sort or a new ranking can move rows between pointer
        // down and activation. A stale slot must never start its replacement.
        if(a.type!=A::Jump){
            auto& source=a.type==A::SpeedDial?speedDial:a.type==A::Quick?quick:items;
            if(size_t(a.slot)>=source.size()||source[a.slot]!=id)break;
        }
        if(a.type==A::Select&&roomSearch()){pickRoomSong(id);break;}
        if(a.type!=A::Jump&&!filter.empty()&&dest.page==Page::Library){
            auto& list=lists[filter];if(std::find(list.begin(),list.end(),id)==list.end())list.push_back(id);
            else std::erase(list,id);
            saveList(filter);showToast(std::format(L"{}  ·  {} songs",filter,list.size()),1.4);break;
        }
        if(auto source=byKey(focus);source&&!turntable.hand.dropped&&id!=current&&source->bounds.w>0&&source->bounds.h>=40){
            auto b=source->bounds;
            flyFrom=source->artwork.w>0?source->artwork:Rect{b.x+9,b.cy()-22,44,44};
            setFlight(id,flyFrom);
        }
        if(a.type==A::Jump){
            if(size_t(a.slot)>=playback.queue.size()||playback.queue[a.slot]!=id)break;
            if(dialog()==Dialog::Together){
                if(!together.room){moveTo(a.slot);menuScroll().jump(0);}
            }else if(size_t(a.slot)==playback.cursor)play();else moveTo(a.slot);
        }
        else if(id==current&&(readyToPlay||playing||together.guest()))play();
        else if(t->music()&&autoplayRadio&&
                (a.type==A::SpeedDial||a.type==A::Quick||dest.page==Page::Search||dest.page==Page::History||
                 dest.page==Page::Liked||dest.page==Page::Library)){
            // A single pick is a station seed. Play all, Shuffle, explicit
            // playlists and jumps in Up next keep their own running order.
            startRadio(id);
        }else if(a.type==A::Select)start(items,size_t(a.slot),false,{},itemsRevision);
        else start(a.type==A::SpeedDial?speedDial:quick,size_t(a.slot));
        break;
    }
    case A::Rotate:{
        picks.step(id?1:-1);break;
    }
    case A::Daily:open({Page::Daily,Tab::Songs,L"Daily mix",daily});break;
#if YADA_NEW_YEAR
#if YADA_FULL
    case A::YearPreview:previewWelcome();break;
#endif
    case A::YearWelcome:
        welcome.enabled=!welcome.enabled;
        if(!welcome.enabled)endWelcome();
        persist();yearTick();break;
    case A::YearPlay:case A::YearList:case A::YearSong:case A::YearFind:yearAction(a);break;
#endif
    case A::AllPicks:open({Page::Collection,Tab::Songs,L"Quick picks",quick});break;
    case A::Mix:case A::ShuffleAll:
        if(!together.guest()||!suggestCollection(items,true))start(items,0,true);
        break;
    case A::PlayAll:
        if(!together.guest()||!suggestCollection(items,false))start(items,0,false,{},itemsRevision);
        break;
    case A::QueueArtist:{
        if(together.guest())break;
        Ids songs;
        if(dest.music){appendMusic(dest.music->result,false);break;}
        if(itemsRevision==trackRevision)songs=items;
        else for(auto songId:items)if(available(songId))songs.push_back(songId);
        queueCollection(std::move(songs),false);
        break;
    }
    case A::Shuffle:{
        if(playback.queue.empty())break;
        if(together.guest()){sendRoomEdit(lan::Change::Shuffle);break;}
        toggleShuffle();
        break;
    }
    case A::Repeat:
        if(together.guest()){sendRoomEdit(lan::Change::Repeat);break;}
        playback.repeat=(playback.repeat+1)%3;
        roomActivity(roomActor()+(playback.repeat==2?L" set repeat one":playback.repeat?L" set repeat all":L" turned off repeat"));
        if(!playback.repeat&&playing)extendRadio();
        syncNext();
        showToast(playback.repeat==2?L"Repeat one":playback.repeat?L"Repeat all":L"Repeat off",1.5);break;
    case A::Expand:
        if(upNext.open)toggleUpNext(false);
        if(coverLyrics){toggleCoverLyrics(true);expanded=false;break;}
        if(expanded)expanded=false;
        else if(id==1&&panel.goal>0)mini=true;
        else if(!canvas.bigSur&&canvas.w()>=1030&&mini&&!bottomPlayer(dest.page))mini=false;
        else expanded=true;
        break;
    case A::Lyrics:
        if(dialog()==Dialog::More)hide();
        if(upNext.open)toggleUpNext(false);
        if(current)toggleCoverLyrics();else go(Page::Lyrics);break;
    case A::LyricSettings:
        show(Dialog::LyricSettings);
        if(appleLyrics())dialogs[dialogDepth-1].subject={A::LyricScope,current};
        break;
    case A::LyricSection:
        if(appleLyrics()&&(dialog()==Dialog::LyricSources||dialog()==Dialog::LyricSettings)){
            auto& panel=dialogs[dialogDepth-1];
            auto& section=id?panel.lyricSourcesOpen:panel.lyricDisplay;
            const bool opening=section.goal==0;
            section.to(opening?1:0);
            if(opening)(id?panel.lyricDisplay:panel.lyricSourcesOpen).to(0);
            request();
        }
        break;
    case A::LyricSources:
        show(Dialog::LyricSources);
        dialogs[dialogDepth-1].subject={A::LyricScope,id?current:0};
        dialogs[dialogDepth-1].lyricDisplay.jump(0);
        dialogs[dialogDepth-1].lyricSourcesOpen.jump(1);
        break;
    case A::LyricScope:
        if(sourcePicker)dialogs[dialogDepth-1].subject={A::LyricScope,id?current:0};
        break;
    case A::PickLyrics:{
        if(!sourcePicker||id>Id(LyricSource::Count))break;
        auto target=dialogs[dialogDepth-1].subject.arg;
        if(target&&target!=current){showToast(L"The song changed. Reopen lyric sources.");hide();break;}
        auto source=LyricSource(id);
        if(source!=LyricSource::Count&&!lyricSourceAvailable(source,target?active():nullptr,syncSources))break;
        if(source==LyricSource::Custom&&lyricApi.empty()){performAction({A::LyricApi,1});break;}
        chooseLyrics(target,source);
        hide();break;
    }
    case A::LyricApi:{
        if(!sourcePicker)break;
        auto target=dialogs[dialogDepth-1].subject.arg;
        show(Dialog::LyricApi);
        dialogs[dialogDepth-1].subject={A::LyricApi,target,id?1:0};
        input=lyricApi;caret=input.size();typing=true;
        break;
    }
    case A::SaveLyricApi:{
        if(dialog()!=Dialog::LyricApi)break;
        auto edit=dialogs[dialogDepth-1].subject;
        auto pattern=trim(input);
        if((pattern.empty()&&edit.slot)||(!pattern.empty()&&lyricApiUrl(pattern,Track{}).empty()))break;
        if(edit.slot&&edit.arg&&edit.arg!=current){hide();showToast(L"The song changed. Reopen lyric sources.");break;}
        settings[L"lyricApi"]=lyricApi=pattern;
        persist();
        if(edit.slot){
            chooseLyrics(edit.arg,LyricSource::Custom);
            hide();
        }else{
            hide(true);
            if(active()&&lyricChoice(current)==LyricSource::Custom)readLines(true);
        }
        break;
    }
    case A::AppleLyricSize:{
        const int size=id==2?100:std::clamp(appleLyricSize+(id?10:-10),80,140);
        if(size!=appleLyricSize){
            appleLyricSize=size;
            persist();
        }
        break;
    }
    case A::LyricTheme:
        if(id>Id(LyricTheme::AppleMusic))break;
        islandLyricsSession=false;
        if(dialog()==Dialog::LyricSettings)hide();
        if(lyricTheme!=LyricTheme(id)){
            if(immersive&&appleLyrics())fullscreen(false);
            lyricTheme=LyricTheme(id);
            if(dest.page==Page::Lyrics){
                scroll.reset();freeScrollUntil=0;lyricIndex=-1;focus=0;
            }
            for(auto& page:backstack)if(page.page==Page::Lyrics){page.preview.Reset();page.scrollY=0;}
            persist();
        }
        break;
    case A::PanelLyrics:
        if(upNext.open)toggleUpNext(false);
        panelLyrics.enabled=!panelLyrics.enabled;
        panelLyrics.manualUntil=0;
        ensurePanelLyrics();
        persist();break;
#if YADA_FULL
    case A::VideoMode:
        if(id==1)videoEnabled=false;
        else if(id==2)videoEnabled=true;
        else if(a.slot)videoEnabled=!(videoEnabled&&videoRequested==current);
        else videoEnabled=!videoEnabled;
        videoRequested=videoEnabled?current:0;
        persist();syncVideo();break;
#endif
    case A::FindLyrics:
        if(dialog()==Dialog::LyricSettings||dialog()==Dialog::LyricSources)hide();
        onlineLyrics();break;
    case A::LyricCredit:{
        auto url=lyrics.creditUrl(id==1);
        if(!url.empty())openExternal(std::move(url),L"Could not open the lyric source");
        break;
    }
    case A::SyncSources:
        syncSources=!syncSources;
        if(active())readLines();
        persist();break;
    case A::Continue:if(id)panelLyrics.manualUntil=0;else freeScrollUntil=0;break;
    case A::SeekLyric:if(id<lyrics.lines.size()&&active())seek(lyrics.lines[id].time-(active()->offset+lyrics.offset)*.001);break;
    case A::Offset:
        if(active())adjust(A::Offset,id==2?0:std::clamp(active()->offset+(id?50:-50),-60000,60000),true);
        break;
    case A::Collection:if(id<groups.size()){
        auto& g=groups[id];
        // Library groups are live views. More members can arrive after the
        // listener opens a group while the scanner is processing a folder.
        if(dest.page==Page::Library){
            auto members=g.ids;
            open({Page::Collection,dest.tab,g.title});
            groupMembers=std::move(members);
        }
        else if(dest.page==Page::Playlists){
            if(g.smartId){Destination next{Page::Collection,Tab::Songs,g.title};next.smartId=g.smartId;open(std::move(next));}
            else if(lists.contains(g.title))open({Page::Collection,Tab::Songs,g.title,{},true});
        }else open({Page::Collection,Tab::Songs,g.title,g.ids});
    }break;
    case A::OpenAlbum:case A::OpenArtist:case A::ChooseArtist:{
        if(!t)t=selected;if(!t)break;
        bool by=a.type!=A::OpenAlbum;
        ArtistCredit credit{t->artist,t->links().artistId};
        if(a.type==A::ChooseArtist){
            if(dialog()!=Dialog::Artists||a.arg!=chosen||a.slot<0||size_t(a.slot)>=artistChoices.size())break;
            credit=artistChoices[a.slot];
        }else if(by&&t->credits.size()>1){
            chosen=t->id;artistChoices=t->credits;show(Dialog::Artists);break;
        }else if(by&&!t->credits.empty())credit=t->credits.front();
        auto name=by?credit.name:t->album;
        if(t->music()){
            yt::Entry link{by?yt::Kind::Channel:yt::Kind::Album,by?credit.channel:t->links().albumId,name};
            if(link.valid())openMusic({yt::Page::Details,{},link});
            else if(by&&!name.empty()){
                // Legacy rows can lack the guest's ID. Search just that artist.
                auto page=std::make_shared<CatalogPage>();
                page->query={yt::Page::Search,name};page->query.filter=yt::Filter::Artists;
                hide();open({Page::Search,Tab::Songs,name,{},false,std::move(page)});
                revealSearch();
            }
            else if(!name.empty()){hide();submitSearch(name);}
            else messageError(L"That information is missing from YouTube Music");
            break;
        }
        hide();open({Page::Collection,by?Tab::Artists:Tab::Albums,std::move(name)});break;
    }
    case A::Sort:show(Dialog::Sort);break;
    case A::Order:if(int(id)==sort)descending=!descending;else{sort=int(id);descending=false;}
        hide();libraryDirty=true;scroll.jump(0);break;
    case A::More:chosen=id;show(Dialog::More);break;
    case A::Cancel:
        if(dialog()==Dialog::Together&&backInRoom())break;
        hide(true);break;
    case A::Details:show(Dialog::Details);break;
    case A::Reveal:
        hide();if(selected&&!selected->online()){
            shellWorker.enqueueInteractive([path=selected->path]{
                auto item=ILCreateFromPathW(path.c_str());if(item){SHOpenFolderAndSelectItems(item,0,nullptr,0);ILFree(item);}
            });
        }break;
    case A::AddNext:case A::Append:
        if(id&&a.slot<0){
            // A direct library action must not close search or restart playback.
            if(t&&!modal&&!roomSearch()&&!together.guest())queueCollection({id},a.type==A::AddNext);
            break;
        }
        hide();
        if(!id&&selected&&roomSearch()){
            together.placement=a.type==A::AddNext?lan::Placement::Next:lan::Placement::End;
            pickRoomSong(chosen);break;
        }
        if(id){
            // Commands from Queue and Up next refer to one occurrence.
            // Moving it must neither duplicate it nor restart playback.
            auto from=size_t(a.slot);
            auto next=playback.nextPosition(from);
            if(!next||playback.queue[from]!=id)break;
            auto to=a.type==A::AddNext?*next:playback.queue.size()-1;
            if(!changeRoomQueue(from,to))break;
            showToast(a.type==A::Append?L"Moved to end":L"Playing next");
        }else if(selected){
            if(together.guest()){
                suggestTrack(chosen,a.type==A::AddNext?lan::Placement::Next:lan::Placement::End);break;
            }
            if(shuffling||!musicBatches.empty()){
                queueCollection({chosen},a.type==A::AddNext);break;
            }
            bool empty=playback.queue.empty();
            int to=int(playback.insert(chosen,a.type==A::AddNext));
            if(!empty||together.hosting)queueEdit(-1,to,int(playback.cursor));
            if(empty)moveTo(0,0,false);
            saveQueue(true);showToast(a.type==A::Append?L"Added to queue":L"Playing next");
        }break;
    case A::Up:case A::Down:orderRows(a.slot,a.slot+(a.type==A::Up?-1:1));break;
    case A::RemoveQueue:{
        if(modal)hide();
        size_t i=size_t(a.slot);
        if(i>=playback.queue.size()||playback.queue[i]!=id)break;
        removeQueued(i);break;
    }
    case A::ClearQueue:clearQueued();break;
    case A::SaveQueue:pendingList=true;chosen=0;show(Dialog::NewList);break;
    case A::CreateList:pendingList=false;chosen=0;show(Dialog::NewList);break;
    case A::NewList:pendingList=false;show(Dialog::NewList);break;
    case A::Commit:{
        auto name=trim(input);
        if(name.empty()||lists.contains(name)){showToast(name.empty()?L"Enter a playlist name":L"Choose a different name");break;}
        if(together.guest()){
            if(!pendingList&&together.temporary.contains(chosen)){findRoomRecording(chosen);break;}
            if(pendingList){
                auto unavailable=std::ranges::count_if(playback.queue,[&](Id item){return together.temporary.contains(item);});
                if(unavailable&&size_t(unavailable)==playback.queue.size()){findRoomRecording(current);break;}
                if(unavailable)showToast(std::format(L"{} host-only tracks left out of this local playlist",unavailable));
            }
        }
        auto& list=lists[name];if(pendingList)list=playback.queue;else if(chosen)list.push_back(chosen);
        saveList(name);hide();libraryDirty=true;
        if(!chosen)open({Page::Collection,Tab::Songs,name,{},true});else showToast(L"Added to "+name);
        break;
    }
    case A::AddTo:
        if(together.temporary.contains(chosen))findRoomRecording(chosen);
        else show(Dialog::AddTo);
        break;
    case A::SaveList:if(id<lists.size()){
        if(together.temporary.contains(chosen)){findRoomRecording(chosen);break;}
        auto it=std::next(lists.begin(),id);auto& v=it->second;
        if(std::find(v.begin(),v.end(),chosen)==v.end())v.push_back(chosen);
        saveList(it->first);libraryDirty=true;hide();showToast(L"Added to "+it->first);
    }break;
    case A::AddList:filter=dest.title;go(Page::Library);showToast(L"Select songs to add or remove");break;
    case A::ClearFilter:filter.clear();back();break;
    case A::RemoveFromList:
        if(dialogDepth&&dialogs[dialogDepth-1].fromPreview){
            const auto& owner=dialogs[dialogDepth-1];
            auto list=lists.find(owner.sourcePlaylist);
            auto index=size_t(owner.sourceIndex);
            if(list!=lists.end()&&index<list->second.size()&&list->second[index]==chosen){
                list->second.erase(list->second.begin()+index);
                saveList(list->first);libraryDirty=true;
                showToast(L"Removed from "+list->first);
            }
        }else if(dest.playlist){std::erase(lists[dest.title],chosen);saveList(dest.title);libraryDirty=true;}
        hide();break;
    case A::DeleteList:
        if(dialog()==Dialog::DeleteList){
            auto name=dest.title;lists.erase(name);
            files.enqueue([this,name]{store.playlist(name,{},true,{},Store::Cleanup::Deferred);});
            pruneMusic(true);
            hide();back();
        }else show(Dialog::DeleteList);
        break;
    case A::Export:exportDialog();break;
    case A::Remove:show(Dialog::Remove);break;
    case A::ConfirmRemove:if(selected&&!together.temporary.contains(chosen)){
        cancelMusicBatch(true);
        resetShuffle();invalidateOrder();
        if(together.hosting)resetRoomOrder();
        libraryOrder.remove(chosen);
        if(together.adding&&std::ranges::contains(together.adding->ids,chosen))
            together.adding->cancelled=true;
        for(auto& [name,v]:lists)std::erase(v,chosen);
        if(together.guest())removeLocalInRoom(chosen);
        else{
            // Preserve the playing occurrence even when the same recording
            // also appears earlier in the queue.
            playback.eraseTrack(chosen);
            if(current==chosen){
                if(playback.queue.empty()){cancelRecovery();leaveMix();playing=readyToPlay=false;current=playback.cursor=0;audio->stop();mediaUpdate();}
                else moveTo(std::min(playback.cursor,playback.queue.size()-1),0,playing);
            }
        }
        if(together.guest()&&together.keys.contains(chosen)){
            selected->liked=false;selected->plays=0;selected->last=0;dirtyMusic.remember(*selected);
        }else{
            bool online=selected->music();
            tracks.erase(chosen);dirtyMusic.erase(chosen);
            if(online){
                std::erase(musicRecords,chosen);
                if(pruningMusic)pruneMusic();
            }
            ++trackRevision;
            marks.available(chosen,false);
        }
        files.enqueue([this,id=chosen]{stagedMusic.erase(id);store.remove(id);});
        locations.erase(chosen);cancelRadio();
        libraryDirty=true;hide();syncNext();showToast(L"Removed from library");
    }break;
    case A::Edit:show(Dialog::Edit);break;
    case A::Field:
        if(smart&&!modal&&dest.page==Page::Plugins&&id>=150&&id<160)editor.release();
        if(!modal&&id==99&&dest.page==Page::Plugins){
            extensions.selected.clear();extensions.section=plugins::Overview;extensions.confirm=plugins::Cancel;scroll.jump(0);
        }
        if(!modal&&id>=200&&dest.page==Page::Plugins){
            auto entry=extensions.find(extensions.selected);
            if(!entry||id-200>=entry->installed.options.size())break;
            editor.release();
            extensions.draft=wide(entry->option(entry->installed.options[id-200]));
        }
        if(dialog()==Dialog::Shortcuts&&(touching||keyboard||!textBox.w))menuScroll().to(0);
        typing=true;editIndex=int(id);focusField();break;
    case A::SaveEdit:if(selected&&!trim(title).empty()){
        selected->title=trim(title);selected->artist=trim(artist);selected->credits.clear();
        selected->album=trim(album);selected->prepare();
        invalidateOrder();
        if(together.hosting)resetRoomOrder();
        saveTrack(chosen);hide();libraryDirty=true;mediaUpdate();
    }break;
    case A::Bookmark:addBookmark();break;
    case A::DeleteBookmark:if(marks.remove(id,size_t(a.slot)))persist(id);break;
    case A::Bookmarks:
        if(auto& times=marks.times(id);size_t(a.slot)<times.size()){
            auto at=times[a.slot];
            if(together.guest()){
                if(id==current)seek(at);
                else if(auto it=std::ranges::find(playback.queue,id);it!=playback.queue.end())
                    moveTo(size_t(it-playback.queue.begin()),at);
                else roomNotice(L"Add this song to the room before jumping to a bookmark");
            }else{start({id});seek(at);}
        }break;
    case A::Timer:
        if(!id)show(Dialog::Timer);
        else{sleepTimer(unsigned(id));hide();showToast(std::format(L"Sleep timer set for {} minutes",id));}
        break;
    case A::ResetTimer:sleepTimer(0);hide();break;
    case A::CycleTheme:themeMode=id?int(id-1):(dark?1:2);updateTheme();break;
    case A::InterfaceStyle:
        if(id>1)break;
        if(styleReveal.pending&&canvas.bigSur==bool(id))styleReveal={};
        if(canvas.bigSur!=bool(id)){
            if(!guide.active&&!reduce&&!cfg.preview&&dest.page==Page::Settings&&
               dest.settings==SettingsTab::Themes&&!modal&&!canvas.framebuffer()){
                if(styleReveal.before.bitmap){
                    // Reverse the exact same wave on a rapid second click.
                    applyInterfaceStyle(bool(id));
                }else{
                    styleReveal.pending=true;
                    styleReveal.toMusic=bool(id);
                    request();
                }
            }else{
                styleReveal={};
                applyInterfaceStyle(bool(id));
            }
        }
        break;
    case A::Dynamic:dynamic=!dynamic;updateTheme();break;
    case A::GlassEnabled:
        if(!highContrast){glassEnabled=!glassEnabled;canvas.solidMaterials=!glassEnabled;}
        break;
    case A::Reduced:
        motionExplicit=true;
        userReduced=reduce=!reduce;
        cachedFrame=false;
        persist();
        if(playing||taskbarEnabled)mediaUpdate();
        break;
    case A::ClearCache:files.enqueue([this]{trimCache(cfg.root/L"cache",0);provider->clearCache();
        post([this]{noArt.clear();showToast(L"Online cache cleared");});});break;
    case A::ResetProfile:
        if(!modal&&dest.page==Page::Settings&&!cfg.preview)show(Dialog::ResetProfile);
        break;
    case A::AcknowledgeReset:
        if(dialog()==Dialog::ResetProfile){
            auto& acknowledged=dialogs[dialogDepth-1].resetAcknowledged;
            acknowledged=!acknowledged;
        }
        break;
    case A::ConfirmReset:
        if(dialog()==Dialog::ResetProfile&&dialogs[dialogDepth-1].resetAcknowledged&&
           !cfg.preview&&!closing&&!resetRequested&&loaded&&loadError.empty()){
            resetRequested=PostMessageW(hwnd,WM_CLOSE,0,0)!=FALSE;
            if(!resetRequested)messageError(L"Could not close YadaMusic. Try again.");
        }
        break;
    case A::ClearHistory:
        if(dialog()!=Dialog::ConfirmClear)show(Dialog::ConfirmClear);
        else{
            invalidateOrder();
            ++historyRevision;recentQueue.clear();recentRevision=0;
            libraryOrder.clearHistory();
            files.enqueue([this]{store.clearHistory();});if(smart)smartActivity({},false);hide();libraryDirty=true;
        }break;
    case A::Service:show(Dialog::Source);typing=true;break;
    case A::StreamPlay:streamLink();break;
    case A::Plugin:pluginAction(a);break;
    case A::SettingsSection:
        if(dest.page==Page::Settings&&id<=Id(SettingsTab::About)){
            settingsQuery.clear();
            if(dest.settings!=SettingsTab(id)){
                tabDirection=id>Id(dest.settings)?1:-1;
                tabArrival.jump(reduce?1:0);tabArrival.to(1);
                dest.settings=SettingsTab(id);
            }
            scroll.jump(0);
        }
        break;
    case A::AutoUpdate:
        if(!updates::toggle())showToast(L"Could not change automatic updates");
        else updates::schedule(hwnd);
        break;
    case A::CheckUpdate:
        if(!updates::root().empty()){
            showToast(L"Checking for updates…");
            openExternal((exeDir()/L"YadaUpdate.exe").native(),L"Could not start the updater");
        }
        break;
    case A::UpdateReady:
        if(!modal&&!updateVersion.empty())show(Dialog::UpdateReady);
        break;
    case A::RestartUpdate:
        if(dialog()==Dialog::UpdateReady&&!closing&&!restartRequested&&!cfg.preview&&loaded){
            refreshUpdate();
            if(updateVersion.empty()){messageError(L"The update is no longer available.");break;}
            restartRequested=PostMessageW(hwnd,WM_CLOSE,0,0)!=FALSE;
            if(!restartRequested)messageError(L"Could not restart YadaMusic. Try again.");
        }
        break;
    case A::Project:
        openExternal(L"https://github.com/IKurokami/YadaMusic",L"Could not open the project page");
        break;
    case A::Notices:
        shellWorker.enqueueInteractive([this]{
            auto resource=FindResourceW(nullptr,MAKEINTRESOURCEW(105),RT_RCDATA);
            auto data=resource?LoadResource(nullptr,resource):nullptr;
            auto bytes=data?static_cast<const char*>(LockResource(data)):nullptr;
            auto size=bytes?SizeofResource(nullptr,resource):0;
            auto path=cfg.root/(YADA_LYRIC_EFFECTS?L"YadaMusic Full licences.txt":L"YadaMusic Lite licences.txt");
            if(!size||!writeText(path,wide(std::string_view(bytes,size)))||!launch(path.native()))
                post([this]{showToast(L"Could not open the licence file");});
        });
        break;
    case A::Shortcuts:
        if(dialog()==Dialog::Shortcuts)menuScroll().to(0);
        else show(Dialog::Shortcuts);
        break;
    case A::GraphEQ:eq.curve=!eq.curve;break;
    case A::Normalize:fx.normalize=!fx.normalize;applyFx();break;
    default:break;
    }
    request();
}
void App::addBookmark(){
    hide();if(!current)return;
    marks.add(current,position);
    // A room recording may never have belonged to the local queue.
    if(auto track=active();track&&track->music())saveTrack(current);
    persist(current);showToast(L"Bookmark saved at "+timeText(position));
}
}
