#include "ui/app.h"
#include "audio/read_cancellation.h"
#include "lyric_sources.h"
#include <ctime>
#if YADA_NEW_YEAR
#include "ui/year_welcome.h"
#endif
namespace pm {
Source App::playSource(const Track& track){
    Source source{track.id,track.path,track.gain};
    source.modified=track.modified;source.remix=mixState;
    if(track.music()){
        if(!locations.contains(track.id)){
            if(locations.size()>=4)std::erase_if(locations,[&](auto& row){return row.first!=current;});
            locations[track.id]=provider->resolver(track.path.substr(4),quality);
        }
        source.resolve=locations.at(track.id);
    }
    if(nativeEnabled)nativeSource(track,source);
    return source;
}
Source App::nextSong(){
    if(together.guest())return {};
    auto next=playback.next();
#if YADA_NEW_YEAR
    if(current==midnight::clipId&&next&&*next==playback.cursor)return {};
#endif
    if(next)if(auto t=song(playback.queue[*next])){auto src=playSource(*t);src.remix=initialMix(t->id);src.repeatOne=playback.repeat==2;return src;}
    return {};
}
void App::syncNext(){if(current&&!finishingQueue&&!together.guest())audio->setNext(current,nextSong());}
void App::prepareResume(){
#if YADA_FULL
    if(pulse.resumeSong)return;
#endif
    if(!restored||resumeHandled||together.guest())return;
    auto t=active();
    if(!t&&!loaded)return;
    if(t&&t->music()&&accountBusy)return;
    // A user request bypasses speculative scheduling. On an ordinary
    // launch admit the decoder only after the startup cache phase.
    if(!playPending&&!startupCacheReady)return;
    resumeHandled=true;
    if(!t||playing||readyToPlay||!cfg.paths.empty()){
        // Pressing Play on an empty library normally opens the import UI.
        const bool offerFiles=!t&&loaded&&playPending&&!cfg.autoplay&&cfg.paths.empty();
        playPending=false;
        publishTaskbar();
        if(offerFiles)show(Dialog::Add);
        return;
    }
    if(std::exchange(playPending,false)){togglePlayback();return;}
    if(!startupTransport.empty())return;
    // Only prime an actual previous listen. Don't open links, launch files,
    // search results, snapshots, or the rest of the queue speculatively.
    if(cfg.preview||cfg.listen||cfg.startTrack>=0||cfg.startPosition>0||cfg.page==Page::Search||
       (!t->plays&&position<=0))return;
    if(t->music()){
        if(cfg.page!=Page::Home||!cacheMb)return;
    }else if(t->path.size()<3||t->path[1]!=L':'||t->path.contains(L"://"))return;
    if(!SetTimer(hwnd,primeTimer,30000,nullptr))return;
    auto from=length>0&&position>=length-.05?0:position;
    auto source=playSource(*t);
    // Share the saved track's expiring lease with the decoder. Home
    // prefetch must follow account restore and stay cancellable even
    // when the transport blocks inside its stop callback.
    if(source.resolve&&!primeRequest.stop_requested()&&dest.page==Page::Home){
        accountWorker.enqueue([resolve=source.resolve,stop=primeRequest.get_token()]{
            if(stop.stop_requested())return;
            try{
                ReadCancellation cancel(stop);
                if(!stop.stop_requested())resolve(cancel.token());
            }catch(const std::exception&){/* The decoder reports errors on Play. */}
        });
    }
    audio->prime(std::move(source),from);
    primedGeneration=audio->generation;
}
void App::releasePrime(){
    primeRequest.request_stop();
    KillTimer(hwnd,primeTimer);
    if(!primedGeneration||std::exchange(primedGeneration,0u)!=audio->generation||readyToPlay||playing)return;
    audio->stop();
    if(audio->retryAt<=now())locations.erase(current);
}
void App::startRadio(Id id){
    if(!available(id))return;
    if(together.guest()){start({id});return;}
    if(current&&playback.cursor<playback.queue.size()&&playback.queue[playback.cursor]==current){
        if(!publishingMusic)cancelMusicBatch(true);
        resetShuffle();cancelRadio();
        auto slot=playback.pickSeed(id);
        if(together.hosting){
            auto& ledger=together.ledger;
            if(ledger.rows.size()>=slot){
                ledger.rows.resize(std::min(ledger.rows.size(),playback.queue.size()-1));
                ledger.insert(slot,Ids{id},roomActor());
            }
            ledger.sync(playback.queue,roomActor());
        }
        moveTo(slot);saveQueue();
    }else start({id});
    extendRadio(-1,true);
}
void App::start(Ids order,size_t index,bool random,Call started,uint64_t checkedAt){
    if(order.empty())return;
    if(!publishingMusic)cancelMusicBatch(true);
    index=std::min(index,order.size()-1);
    if(together.guest()){
        suggestTrack(order[index],together.status.can(lan::SkipSongs)?lan::Placement::Now:lan::Placement::End);return;
    }
    resetShuffle();
    if(random&&order.size()>=backgroundOrder){
        shuffleAsync(std::move(order),0,current,[this,started=std::move(started)](Ids shuffled,Ids original){
            if(together.guest())return;
            replaceQueue(std::move(shuffled),0,std::move(original));
            if(started)started();
        });
        return;
    }
    if(checkedAt!=trackRevision){
        index=filterPlayable(order,index,[&](Id id){return available(id);});
        if(order.empty())return;
    }
    Ids original;
    if(random){original=order;shuffleSongs(order,0,rng,playback.lookup,current);index=0;}
    replaceQueue(std::move(order),index,std::move(original));
    if(started)started();
}
void App::replaceQueue(Ids order,size_t index,Ids original){
    if(together.hosting){
        together.ledger.rows.clear();
        roomActivity(roomActor()+L" started a new queue");
    }
    playback.reset(std::move(order),index,false,rng);
    playback.shuffled=!original.empty();playback.original=std::move(original);
    moveTo(playback.cursor);saveQueue();
}
void App::moveTo(size_t index,double from,bool playNow,bool loadDeckA){
    if(index>=playback.queue.size())return;
    cancelMusicBatch();
    if(together.guest()){sendRoomEdit(lan::Change::Jump,index,SIZE_MAX,from);return;}
    auto t=song(playback.queue[index]);if(!t)return;
    if(finishingQueue){
        playback.select(index);current=t->id;position=from;length=t->duration;
        return;
    }
    resetShuffle();
#if YADA_FULL
    pulse.resumeSong=0;
    if(pulse.track&&pulse.track!=t->id){leavePulse(false);pulse.track=0;}
#endif
    cancelRecovery();
    bool different=current!=t->id;
    if(different)releasePrime();
    else if(primedGeneration){KillTimer(hwnd,primeTimer);primedGeneration=0;}
    if(playNow&&!metrics.playIntent)metrics.playIntent=now();
    if(different){
        previousCover=current;
        trackDirection=index<playback.cursor?-1:1;
    }
    if(drag.type==Drag::Type::Tonearm)cancelGesture();
    leaveMix(loadDeckA);playback.select(index);current=t->id;
    mixState=initialMix(current);mixUndo.reset();
#if YADA_FULL
    if(loadDeckA){
        auto& left=decks.deck[0];left.stop.request_stop();left={};left.id=current;
        auto& m=decks.mix;
        auto strip=m.side[0].strip;
        m.side[0]={};m.side[0].strip=strip;m.sync=-1;
        m.holdA=m.runB&&!playNow;
        playNow=playNow||m.runB;
        scanDeck(0);publishDecks();
    }
#endif
    position=from;scrub=-1;length=t->duration;playing=playNow;
    recordPlay=playNow;playbackProblem.clear();
    if(playNow||from>0){audio->load(playSource(*t),nextSong(),from,playNow);readyToPlay=true;}
    else {audio->stop();readyToPlay=false;}
    if(different||playNow)switched(false);else mediaUpdate();
    request();
}
void App::markPlayed(){
    auto t=active();if(!t)return;
    if(island.lastTrack!=current||t->music()){
        if(island.mode==IslandMode::Upcoming&&island.preview==current&&island.art.w>0)setFlight(current,island.art);
        island.announceUntil=now()+2;SetTimer(hwnd,13,2010,nullptr);
    }
    ++t->plays;t->last=std::time(nullptr);
    std::erase(recentQueue,current);
    recentQueue.insert(recentQueue.begin(),current);
    if(recentQueue.size()>100)recentQueue.resize(100);
#if YADA_NEW_YEAR
    heardWelcome(*t);
#endif
    if(t->music()&&libraryOrder.updateMusic(*t))invalidateOrder();
    saveTrack(current);
    invalidateOrder(4);invalidateOrder(5);
    if(loaded)extendRadio();else playedEarly=true;
    bool ranking=sort==4&&(dest.page==Page::Library||dest.page==Page::Liked||dest.page==Page::Search);
    if(dest.page==Page::History||dest.page==Page::Stats||dest.page==Page::Home||ranking||t->music())libraryDirty=true;
    request();
}
void App::switched(bool count){
    upNext.swipe={};
    // A lyrics-only session can rotate hundreds of layouts without any
    // cover uploads (the usual trigger for deferred cache maintenance).
    if(canvas.crowded())scheduleTrim();
#if YADA_NEW_YEAR
    if(previousCover==midnight::clipId&&current!=midnight::clipId)
        playback.eraseTrack(midnight::clipId);
#endif
#if YADA_FULL
    if(pulse.track&&pulse.track!=current){leavePulse(false);pulse.track=0;}
    if(!together.guest()&&pulse.maps.contains(current)){
        pulse.lastSong=pulse.track=current;
        if(pulse.shown!=current&&pulse.matches.contains(current)&&!pulse.matches.at(current).empty())
            pulse.showSong(current,true);
    }
#endif
    resetShuffle();
    lyricClock={};
    upNext.recenter=true;
    if(filterSeed&&filterSeed!=current){
        // Filter commands belong to one recording. A late reply for the
        // previous track must never rewrite the new track's autoplay.
        if(tuning>=0||fetchingChips){
            radioRequest.request_stop();tuning=-1;extendingRadio=fetchingChips=false;
        }
        filterSeed=0;radioChips.clear();upNext.filters.reset();upNext.chips={};
    }
    if(auto t=active()){
        length=t->duration;
        if(count)markPlayed();
        if(seeds.contains(current)&&dynamic)updateTheme();
        readLines();nowArt.jump(0);nowArt.to(1);
        mediaUpdate();
    }
    syncNext();
    if(pluginHost||nativeEnabled)pluginEvent("track");
}
void App::cancelRecovery(){
    if(recovery.step!=PlaybackRecovery::Step::Idle)KillTimer(hwnd,recoveryTimer);
    recovery={};
}
void App::playbackFailed(HRESULT error){
    auto t=active();if(!t)return;
    readyToPlay=false;
    if(audio->current==current)position=audio->position.load();
    lyricClock={};
    if(!playing||closing){cancelRecovery();return;}
    using Fault=PlaybackRecovery::Fault;
    auto fault=Fault::Unavailable;
    if(error==Audio::outputError)fault=Fault::Output;
    else if(error==HRESULT_FROM_WIN32(ERROR_RETRY))fault=Fault::Throttled;
    else if(error==HRESULT_FROM_WIN32(ERROR_CONNECTION_ABORTED)||
            error==HRESULT_FROM_WIN32(ERROR_SHARING_VIOLATION)||error==HRESULT_FROM_WIN32(ERROR_LOCK_VIOLATION)||
            (t->online()&&error!=E_ACCESSDENIED&&error!=HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND)))
        fault=Fault::Temporary;
    recovery.plan(audio->generation,current,position,fault,now(),audio->retryAt);
    if(recovery.step==PlaybackRecovery::Step::Idle){reportPlaybackError();return;}
    if(recovery.step==PlaybackRecovery::Step::Retry){
        // Discard a broken lease and its byte window. Output changes leave
        // both usable, and a server cooldown stays attached to the lease.
        if(t->music()&&fault==Fault::Temporary)locations.erase(current);
        if(recovery.attempts==1)showToast(fault==Fault::Output?L"Reconnecting audio output…":
            fault==Fault::Throttled?L"Waiting for the audio server…":L"Retrying playback…",1.6);
    }
    recoverPlayback();
}
void App::recoverPlayback(){
    using Step=PlaybackRecovery::Step;
    KillTimer(hwnd,recoveryTimer);
    if(!recovery.valid(audio->generation,playing)||closing||!active())return;
    double wait=recovery.due-now();
    if(wait>0){
        auto millis=UINT(std::clamp(std::ceil(wait*1000),10.,60000.));
        if(SetTimer(hwnd,recoveryTimer,millis,nullptr))return;
        reportPlaybackError();return;
    }
    if(recovery.step==Step::Retry){
        recovery.step=Step::Idle;
        // Keep recordPlay and the lyric document. Only a first audible
        // start counts as a play, even after a failed seek or a reconnect.
        audio->load(playSource(*active()),nextSong(),position,true);
        readyToPlay=true;lyricClock={};mediaUpdate();request();
        return;
    }
    bool finished=recovery.step==Step::Finish;
    auto target=finished?playback.next():recovery.next(playback);
    if(target){
        auto unavailable=std::move(recovery.skipped);
        moveTo(*target);
        recovery.skipped=std::move(unavailable);
        if(!finished)showToast(L"Skipped an unavailable song",1.7);
        return;
    }
    // The first song may fail before its radio response arrives. Resolve
    // the next index from the live queue, including edits during the wait.
    if((extendingRadio||(!loaded&&loadError.empty()))&&SetTimer(hwnd,recoveryTimer,180,nullptr))return;
    if(!finished){reportPlaybackError();return;}
    cancelRecovery();playing=readyToPlay=false;position=0;leaveMix();mixState=initialMix(current);mediaUpdate();request();
}
void App::reportPlaybackError(){
    cancelRecovery();playing=readyToPlay=recordPlay=false;mediaUpdate();
    auto reason=audio->failureReason();
    auto code=audio->error.load();
    if(reason.empty()){
        if(active()&&active()->music())reason=L"Direct audio is unavailable. You can copy the track link.";
        else if(active()&&active()->online())reason=code==E_ACCESSDENIED?
            L"Stream access expired or was denied. Use a fresh link.":L"Stream unavailable. Check the connection.";
        else reason=std::format(L"Playback failed · Check the file, codec or audio output ({:08X})",unsigned(code));
    }
    if(active()&&active()->music()&&code!=Audio::outputError)playbackProblem=reason;
    messageError(reason);request();
}
void App::play(){
    if(finishingQueue)return;
    if(!startupTransport.empty()){
        startupTransport.push_back(0);
        request();return;
    }
    togglePlayback();
}
void App::togglePlayback(){
    cancelMusicBatch();
    if(together.guest()){roomCommand(playing?lan::Command::Pause:lan::Command::Play);return;}
    if(!playing&&!metrics.playIntent)metrics.playIntent=now();
    bool waiting=!loaded;
#if YADA_FULL
    waiting|=pulse.resumeSong!=0;
#endif
    if((!current&&waiting)||(active()&&active()->music()&&!resumeHandled&&accountBusy)){
        playPending=!playPending;
        publishTaskbar();
        if(!playPending)metrics.playIntent=0;
        if(!current)showToast(playPending?L"Loading playback…":L"Playback cancelled");
        request();
        return;
    }
    if(!current){show(Dialog::Add);return;}
    if(playing){
        // Pause always wins, including between a decoder failure and the
        // delivery of its window message, or during the retry delay.
#if YADA_NEW_YEAR
        welcome.paused=true;
#endif
        cancelRecovery();playing=false;audio->pause(true);
        if(audio->current==current)position=audio->position.load();
    }else if(primedGeneration&&primedGeneration==audio->generation&&audio->current==current&&SUCCEEDED(audio->error)){
        KillTimer(hwnd,primeTimer);primedGeneration=0;
        cancelRecovery();playing=readyToPlay=recordPlay=true;playbackProblem.clear();
        position=audio->position.load();
        audio->pause(false);
        // A ready notification for a paused prefetch is deliberately silent.
        // Consume its actual duration now if the decoder already reported it.
        if(auto duration=audio->duration.load();duration>0){
            length=duration;
            updateDuration(*active(),length);
        }
        syncNext();
        if(!loaded&&!textWaiting)readLines();
    }else if(!readyToPlay||audio->current!=current||FAILED(audio->error)){
        if(active()&&mixState.track==current&&(!loaded||mixState.choice.enabled||mixState.choice.dirty||mixState.choice.version||studioGlobal||mixUndo||decks.engaged)){
            cancelRecovery();playing=recordPlay=readyToPlay=true;playbackProblem.clear();
            if(length>0&&position>=length-.05)position=0;
            audio->load(playSource(*active()),nextSong(),position,true);switched(false);request();
        }else moveTo(playback.cursor,length>0&&position>=length-.05?0:position,true);
        return;
    }else{
        playing=true;audio->pause(false);
    }
    lyricClock={};mediaUpdate();request();
    if(playing&&!textWaiting&&active()->music()&&lyrics.needsLookup())lookupMusicLyrics(*active());
}
void App::skip(int delta,bool natural){
    if(together.guest()){
        if(!natural)roomCommand(delta>0?lan::Command::Next:lan::Command::Previous);
        return;
    }
    if(!loaded&&natural){endedEarly=true;return;}
    if(!natural&&(!loaded||!startupTransport.empty()||(accountBusy&&!resumeHandled))){
        startupTransport.push_back(delta);
        if(startupTransport.size()==1)showToast(L"Loading queue…");
        return;
    }
    skipLoaded(delta,natural);
}
void App::applyTransport(){
    // Replay a single request per pump. Input arriving during a backlog
    // joins its tail. Never recursively enqueue the item being replayed.
    auto delta=startupTransport.front();
    startupTransport.pop_front();
    if(delta)skipLoaded(delta,false);
    else togglePlayback();
}
void App::skipLoaded(int delta,bool natural){
    if(playback.queue.empty())return;
    if(delta<0&&position>3&&!natural){seek(0);return;}
    if(natural){
#if YADA_NEW_YEAR
        if(current==midnight::clipId&&playback.next()==playback.cursor){
            if(playback.cursor+1<playback.queue.size()){moveTo(playback.cursor+1);return;}
            playing=false;readyToPlay=false;position=0;mediaUpdate();request();return;
        }
#endif
        if(auto next=playback.next()){moveTo(*next,0,playing);return;}
        cancelRecovery();readyToPlay=false;
        if(playing&&extendingRadio){
            recovery.generation=audio->generation;recovery.step=PlaybackRecovery::Step::Finish;
            recoverPlayback();return;
        }
        playing=false;position=0;leaveMix();mixState=initialMix(current);mediaUpdate();request();return;
    }
    size_t i=delta>0?(playback.cursor+1)%playback.queue.size():(playback.cursor+playback.queue.size()-1)%playback.queue.size();
    moveTo(i);trackDirection=delta<0?-1:1;
}
void App::seek(double at){
    panelLyrics.manualUntil=0;
    if(together.guest()){
        scrub=-1;sendRoomEdit(lan::Change::Seek,playback.cursor,SIZE_MAX,at);return;
    }
    if(!active()||length<=0)return;
    if(primedGeneration){KillTimer(hwnd,primeTimer);primedGeneration=0;recordPlay=true;}
    cancelRecovery();
    lyricClock={};
    position=std::clamp(at,0.,std::max(0.,length-.02));scrub=-1;
    if(pluginHost||nativeEnabled)pluginEvent("seek");
    playbackProblem.clear();
    audio->load(playSource(*active()),nextSong(),position,playing);readyToPlay=true;freeScrollUntil=0;
    mediaUpdate();request();
}
void App::setLyrics(Lyrics lines){
    lyrics=std::move(lines);++lyricRevision;
    if((pluginHost||nativeEnabled)&&!lyrics.lines.empty())pluginEvent("lyrics");
    lyricIndex=-1;plainLine=0;freeScrollUntil=0;
    panelLyrics.scroll.reset();panelLyrics.manualUntil=0;
    if(dest.page==Page::Lyrics)scroll.reset();
    island.dirty=true;request();
}
LyricSource App::lyricChoice(Id id)const{
    if(auto it=lyricOverrides.find(id);it!=lyricOverrides.end())return it->second;
    return lyricDefault;
}
void App::chooseLyrics(Id id,LyricSource source){
    if(!id){
        if(source==LyricSource::Count)return;
        lyricDefault=source;
        settings[L"lyricSource"]=lyricSources[size_t(source)].key;
        persist();
    }else{
        // Keep per-song keys out of the periodic save of general settings.
        if(source==LyricSource::Count)lyricOverrides.erase(id);
        else lyricOverrides[id]=source;
        if(!cfg.preview&&!together.temporary.contains(id)){
            Str value=source==LyricSource::Count?Str{}:Str(lyricSources[size_t(source)].key);
            files.enqueue([this,id,value=std::move(value)]{
                store.save({{L"lyricSource."+std::to_wstring(id),value}});
            });
        }
    }
    if(active()&&(id==current||(!id&&!lyricOverrides.contains(current))))readLines(true);
    request();
}
void App::ensurePanelLyrics(){
    if((!panelLyrics.enabled&&!taskbarLyricsActive())||!active()||textWaiting||lookup)return;
    if(lyrics.lines.empty())readLines();
    else if(active()->music()&&lyrics.needsLookup())lookupMusicLyrics(*active());
}
void App::readLines(bool manual){
    lyricRequest.request_stop();lyricRequest=std::stop_source{};
    setLyrics({});textWaiting=lookup=lyricsNeedLength=false;lyricStatus.clear();
    if(!manual&&trayActive&&!taskbarLyricsActive())return;
#if YADA_FULL
    if(!manual&&canPulse())return;
#endif
    if(auto t=active()){
        auto source=lyricChoice(current);
        // A default specific to YouTube Music never sends a local song to
        // that service. Local files remain usable while sync is disabled.
        if(!lyricSourceAvailable(source,t,syncSources)||
           (source==LyricSource::Custom&&(lyricApi.empty()||(!t->music()&&!lyricApi.contains(L"{title}")))))
            source=LyricSource::Files;
        textWaiting=true;
        lyricWorker.enqueueInteractive([this,t=*t,source,manual,allowCache=syncSources&&cacheMb>0,token=lyricRequest.get_token()]{
            if(token.stop_requested())return;
            Lyrics text;
            try{text=readPlayerLyrics(t,cfg.root,source,allowCache,token);}catch(...){/* Missing or unreadable local metadata. */}
            if(token.stop_requested())return;
            post([this,text=std::move(text),id=t.id,source,manual,token]()mutable{
                if(token.stop_requested()||current!=id)return;
                setLyrics(std::move(text));textWaiting=false;
                auto track=active();
                if(!track)return;
                if(source==LyricSource::Files||source==LyricSource::Embedded){
                    if(lyrics.lines.empty()){
                        if(lyricChoice(id)==LyricSource::Custom&&lyricApi.empty())lyricStatus=L"Set up your custom API in Lyrics sources";
                        else if(source!=lyricChoice(id))lyricStatus=syncSources?L"Source unavailable for this song":L"Turn on Sync lyrics for online sources";
                        else lyricStatus=source==LyricSource::Files?L"No local lyrics found":L"No embedded lyrics found";
                        if(manual)showToast(lyricStatus);
                    }
                    return;
                }
                if(lyrics.needsLookup()&&(source!=LyricSource::Auto||
                   (track->music()&&(manual||playing||coverLyrics||dest.page==Page::Lyrics||showPanelLyrics()||
                    taskbarLyricsActive()))))
                    lookupMusicLyrics(*track,manual);
            });
        },true);
    }
}
void App::onlineLyrics(){
    if(!active()||lookup||textWaiting)return;
    auto source=lyricChoice(current);
    if(source==LyricSource::Files||source==LyricSource::Embedded){readLines(true);return;}
    if(source==LyricSource::Custom&&(lyricApi.empty()||(!active()->music()&&!lyricApi.contains(L"{title}")))){
        performAction({A::LyricSources,1});return;
    }
    if(!lyricSourceAvailable(source,active(),syncSources)||
       (source==LyricSource::Auto&&!active()->music()&&!syncSources)){
        showToast(syncSources?L"Choose a source for this song":L"Turn on Sync lyrics for online sources");
        return;
    }
    lookupMusicLyrics(*active(),true);
}
void App::applyFx(){
    if(together.guest()){
        if(!together.status.can(lan::EditSound)){
            applyRoomSound(together.status.music.sound,true,false);roomNotice(L"Ask the host to enable sound controls");return;
        }
        together.sendFx=true;together.soundUntil=now()+.48;request();return;
    }
    if(primedGeneration)releasePrime(); // Discard pre-rendered PCM with old effects.
    audio->update(fx);request();
    if(pluginHost||nativeEnabled)pluginEvent("audio");
}
void App::setVolume(float v){
    if(nativeEnabled)nativeVolume(v);
    float next=std::clamp(v,0.f,1.f);
    bool muteChanged=muted!=(next==0);
    if(next==volume&&!muteChanged)return;
    volume=next;muted=volume==0;audio->volume=cfg.hidden?0:volume;
    if(pluginHost||nativeEnabled)pluginEvent("volume");
    if(guide.test)guide.test->volume=cfg.hidden?0:volume;
    if(muteChanged||guide.active)request();else requestLevel();
    if(together.room)together.room->volume(cfg.hidden?0:volume);
}
void App::adjust(Action a,double value,bool final){
    switch(a.type){
    case A::Peek:
        if(peek.shown()&&!modal&&a==peek.command(A::Seek)&&peek.id){
            peek.cue=value;
            if(final&&previewCurrent(peek)){
                seek(value);peek.cue=-1;
            }
            request();
        }
        break;
#if YADA_FULL
    case A::OsuRange:{
        int level=int(std::lround(value));
        if(a.slot)pulse.high=std::clamp(level,pulse.low+1,100);
        else pulse.low=std::clamp(level,0,pulse.high-1);
        pulse.menu=0;filterOsu();break;
    }
    case A::DeckValue:deckAdjust(a,value,final);break;
#endif
#if YADA_FULL
    case A::Devices:adjustVoice(a,int(std::round(value)));break;
#endif
    case A::Enhance:case A::Band:case A::MixValue:
        remixAction({a.type,a.arg,int(std::round(value))},final);break;
    case A::Seek:scrub=value;if(final)seek(value);break;
    case A::Volume:setVolume(float(value));return; // setVolume invalidates only the fader when possible.
    case A::GlassDim:
        canvas.glassDim=std::clamp(int(std::round(value)),0,100);
        if(final)persist();
        break;
    case A::Cache:cacheMb=int(std::round(value/8)*8);
        if(!cacheMb&&primedGeneration&&active()&&active()->music())releasePrime();
        if(final)files.enqueue([this,n=cacheMb]{trimCache(cfg.root/L"cache",n-n/2);provider->cacheLimit(n/2);});break;
    case A::Scroll:
        if(dialog()==Dialog::Shortcuts)menuScroll().jump(value);
        else setScroll(value,false);
        break;
    case A::Offset:if(auto t=active()){
        t->offset=int(std::round(value/10)*10);if(final)saveTrack(current);freeScrollUntil=0;
    }break;
    default:break;
    }
    request();
}
}
