#include "ui/app.h"
#include <ctime>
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
    return source;
}
Source App::nextSong(){
    if(pulse.active())return {};
    auto next=playback.next();
    if(next)if(auto t=song(playback.queue[*next])){auto src=playSource(*t);src.remix=initialMix(t->id);src.repeatOne=playback.repeat==2;return src;}
    return {};
}
void App::syncNext(){if(current)audio->setNext(current,nextSong());}
void App::startRadio(Id id){
    if(!available(id))return;
    start({id});
    extendRadio(-1,true);
}
void App::start(Ids order,size_t index,bool random){
    if(order.empty())return;
    Id selected=order[std::min(index,order.size()-1)];
    std::erase_if(order,[&](Id id){return !available(id);});if(order.empty())return;
    if(index>=order.size()||order[index]!=selected)index=std::min(size_t(std::find(order.begin(),order.end(),selected)-order.begin()),order.size()-1);
    playback.reset(std::move(order),index,random,rng);
    moveTo(playback.cursor);saveQueue();libraryDirty=true;
}
void App::moveTo(size_t index,double from,bool playNow){
    if(index>=playback.queue.size())return;
    auto t=song(playback.queue[index]);if(!t)return;
    if(pulse.active())leavePulse(false);
    cancelRecovery();
    bool different=current!=t->id;
    if(different){
        previousCover=current;
        trackDirection=index<playback.cursor?-1:1;
    }
    leaveMix();playback.cursor=index;current=t->id;
    mixState=initialMix(current);mixUndo.reset();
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
    if(t->music()&&std::ranges::find(all,current)==all.end())all.push_back(current);
    ++t->plays;t->last=std::time(nullptr);saveTrack(current);
    extendRadio();
    if(dest.page==Page::History||dest.page==Page::Stats||dest.page==Page::Home||t->music())libraryDirty=true;
    request();
}
void App::switched(bool count){
    lyricClock={};
    upNext.recenter=true;
    if(!radio&&filterSeed&&filterSeed!=current)cancelRadio();
    if(auto t=active()){
        length=t->duration;
        if(count)markPlayed();
        if(seeds.contains(current)&&dynamic)updateTheme();
        readLines();nowArt.jump(0);nowArt.to(1);
        mediaUpdate();
    }
    syncNext();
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
    if(extendingRadio&&SetTimer(hwnd,recoveryTimer,180,nullptr))return;
    if(!finished){reportPlaybackError();return;}
    cancelRecovery();playing=readyToPlay=false;position=0;leaveMix();mixState=initialMix(current);mediaUpdate();request();
}
void App::reportPlaybackError(){
    cancelRecovery();playing=readyToPlay=recordPlay=false;mediaUpdate();
    auto reason=audio->failureReason();
    auto code=audio->error.load();
    if(reason.empty()){
        if(active()&&active()->music())reason=L"Direct audio is unavailable. Open this track in YouTube Music.";
        else if(active()&&active()->online())reason=code==E_ACCESSDENIED?
            L"Stream access expired or was denied. Use a fresh link.":L"Stream unavailable. Check the connection.";
        else reason=std::format(L"Playback failed · Check the file, codec or audio output ({:08X})",unsigned(code));
    }
    if(active()&&active()->music()&&code!=Audio::outputError)playbackProblem=reason;
    messageError(reason);request();
}
void App::play(){
    if(!current){show(Dialog::Add);return;}
    if(playing){
        // Pause always wins, including between a decoder failure and the
        // delivery of its window message, or during the retry delay.
        cancelRecovery();playing=false;audio->pause(true);
        if(audio->current==current)position=audio->position.load();
    }else if(!readyToPlay||audio->current!=current||FAILED(audio->error)){
        if(active()&&mixState.track==current&&(mixState.choice.enabled||mixState.choice.dirty||mixState.choice.version)){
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
    if(playback.queue.empty())return;
    if(delta<0&&position>3&&!natural){seek(0);return;}
    if(natural){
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
    if(!active()||length<=0)return;
    cancelRecovery();
    lyricClock={};
    position=std::clamp(at,0.,std::max(0.,length-.02));scrub=-1;
    playbackProblem.clear();
    audio->load(playSource(*active()),nextSong(),position,playing);readyToPlay=true;freeScrollUntil=0;
    mediaUpdate();request();
}
void App::setLyrics(Lyrics lines){
    lyrics=std::move(lines);++lyricRevision;
    lyricIndex=-1;plainLine=0;freeScrollUntil=0;
    island.dirty=true;request();
}
void App::readLines(){
    lyricRequest.request_stop();lyricRequest=std::stop_source{};
    setLyrics({});textWaiting=lookup=lyricsNeedLength=false;
    if(auto t=active()){
        textWaiting=true;
        pictures.enqueue([this,t=*t,token=lyricRequest.get_token()]{
            auto text=readLyrics(t,cfg.root);
            post([this,text=std::move(text),id=t.id,token]()mutable{
                if(token.stop_requested()||current!=id)return;
                setLyrics(std::move(text));textWaiting=false;
                if(lyrics.needsLookup()&&active()&&active()->music()&&(playing||coverLyrics||dest.page==Page::Lyrics))lookupMusicLyrics(*active());
            });
        },true);
    }
}
void App::onlineLyrics(){
    if(!active()||lookup||textWaiting)return;
    if(active()->music()&&(lyrics.lines.empty()||syncSources)){lookupMusicLyrics(*active());return;}
    lookup=true;request();
    network.enqueue([this,t=*active(),limit=cacheMb-cacheMb/2,token=lyricRequest.get_token()]{
        Str result;
        try{result=findLyrics(t,token);}
        catch(...){
            post([this,id=t.id,token]{
                if(current!=id||token.stop_requested())return;
                lookup=false;showToast(L"LRCLIB is unavailable");
            });
            return;
        }
        if(token.stop_requested())return;
        if(!result.empty()&&limit){
            auto path=lyricPath(cfg.root,t.id);std::error_code error;fs::create_directories(path.parent_path(),error);
            if(writeText(path,result))trimCache(path.parent_path(),limit);
        }
        auto lines=parseLyrics(result);
        post([this,id=t.id,token,lines=std::move(lines)]()mutable{
            if(current!=id||token.stop_requested())return;
            lookup=false;
            if(lines.lines.empty())showToast(L"No lyrics found on LRCLIB");
            else{lines.source=L"LRCLIB";setLyrics(std::move(lines));}
        });
    });
}
void App::applyFx(){audio->update(fx);request();}
void App::setVolume(float v){
    volume=std::clamp(v,0.f,1.f);muted=volume==0;audio->volume=cfg.hidden?0:volume;request();
}
void App::adjust(Action a,double value,bool final){
    switch(a.type){
    case A::MixValue:remixAction({a.type,a.arg,int(std::round(value))});break;
    case A::PulseDim:
        if(pulse.phase==Phase::Setup||pulse.phase==Phase::Paused)
            pulse.dim=std::clamp(int(std::round(value)),0,100);
        break;
    case A::PulseSetting:{
        if(pulse.phase!=Phase::Setup)return;
        auto& opt=pulse.options;
        int* fields[]={&opt.difficulty,&opt.singles,&opt.doubles,&opt.holds,&pulse.offset};
        if(a.arg>=std::size(fields)+opt.weights.size())return;
        auto& field=a.arg<std::size(fields)?*fields[a.arg]:opt.weights[a.arg-std::size(fields)];
        int v=int(std::round(value));
        if(field==v)return;
        field=v;
        if(a.arg!=4)pulse.chart=pm::rhythm::generate(pulse.analysis,opt,resolveSpeed(fx.speed,mixState).ratio());
        break;
    }
    case A::Seek:scrub=value;if(final)seek(value);break;
    case A::Volume:setVolume(float(value));break;
    case A::Band:fx.bands[a.arg]=float(std::round(value));fx.enabled=true;preset=-1;applyFx();break;
    case A::Bass:fx.bass=float(std::round(value));applyFx();break;
    case A::Fade:fx.fade=int(std::round(value));applyFx();break;
    case A::GlassBlur:
        canvas.glassBlur=std::clamp(int(std::round(value)),0,100);
        if(final)persist();
        break;
    case A::Cache:cacheMb=int(std::round(value/8)*8);
        if(final)files.enqueue([this,n=cacheMb]{trimCache(cfg.root/L"cache",n-n/2);provider->cacheLimit(n/2);});break;
    case A::Scroll:setScroll(value,false);break;
    case A::Offset:if(auto t=active()){
        t->offset=int(std::round(value/10)*10);if(final)saveTrack(current);freeScrollUntil=0;
    }break;
    default:break;
    }
    request();
}
}
