#include "ui/app.h"
#include "audio/decoder.h"
#include <mfapi.h>
#include <windowsx.h>

namespace pm {
namespace {
struct MediaFoundation {
    HRESULT status=MFStartup(MF_VERSION);
    ~MediaFoundation(){if(SUCCEEDED(status))MFShutdown();}
};
}

void App::Pulse::cancel(){
    if(!request.stop_possible())return;
    // Detach the session first. A resolver can run blocking stop callbacks,
    // and the analysis worker itself may be waiting for the reader to exit.
    auto old=std::exchange(request,std::stop_source{std::nostopstate});
    if(analyzing)interrupter.enqueueInteractive([old]() mutable {old.request_stop();});
    else old.request_stop(); // The reader is already gone. Only CPU work remains.
}

void App::openPulse(Id recording){
    if(pulse.active())return;
    if(!active()){showToast(L"Choose a song to play Pulse");return;}
    if(!recording&&together.guest()&&active()->path.empty()){
        // A room only supplies playback, never a file path. Analysis can
        // use a matching recording already in the listener's own library.
        matchRecording([](const Track& t,const Track& source){
            return !t.path.empty()&&!t.online()&&t.title==source.title&&
                t.artist==source.artist&&std::abs(t.duration-source.duration)<1.;
        },[this](Id id){
            if(!together.guest()||modal||searchFocus)return;
            if(id)openPulse(id);
            else findRoomRecording(current,L"Choose a playable copy of this track for Pulse");
        });
        return;
    }
    cancelMusicBatch(true);
    resetShuffle();
    clearDecks();
    pulse.recording=recording?recording:current;
    cancelContact();
    lostFocus();
    focus=hot=0;
    pulse.track=current;
    pulse.resumeMusic=playing;
    if(together.guest()){
        // Pulse is local to this listener. Never send Pause to the host or
        // mix the live feed with a second playback of the game track.
        together.room->volume(0);
        audio->update(fx);
    }else if(playing)play();
    // Release the existing decoder and its queue before scanning the song.
    // The regular player's position stays untouched throughout the round.
    audio->stop();
    readyToPlay=recordPlay=false;
    cancelRecovery();
    pulse.phase=Phase::Setup;
    pulse.backdrop=false;
    pulse.reveal.jump(0);
    pulse.page.jump(1);
    pulse.art.jump(0);
    pulse.shade.jump(0);
    pulse.tab=0;
    pulse.coverKey=0;
    pulse.analyzing=true;
    pulse.error.clear();
    pulse.progress=0;
    pulse.request=std::stop_source{};
    pulse.worker.enqueue([this,source=playSource(*song(pulse.recording)),token=pulse.request.get_token()]{
        if(token.stop_requested())return;
        // This dedicated worker gates Start. A background-priority scanner
        // can be starved indefinitely while the other cores are busy.
        SetThreadPriority(GetCurrentThread(),THREAD_PRIORITY_NORMAL);
        pm::rhythm::Analysis result;
        Str error;
        try{
            MediaFoundation mf;
            mfcheck(mf.status);
            Reader reader(source,0,token);
            pm::rhythm::Analyzer analyzer;
            std::array<float,16384> data;
            int progress=0;
            while(!token.stop_requested()){
                auto frames=reader.pull(data.data(),unsigned(data.size()/2));
                if(!frames)break;
                analyzer.feed(std::span(data).first(frames*2));
                double elapsed=double(reader.cursor)/Audio::rate;
                if(reader.info.duration>0){
                    int percent=int(std::clamp(elapsed/reader.info.duration,0.,1.)*97);
                    if(percent>=progress+2){
                        progress=percent;
                        post([this,token,percent]{if(token==pulse.request.get_token())pulse.progress=percent;});
                    }
                }
            }
            if(token.stop_requested())return;
            result=analyzer.finish(token);
            if(result.accents.empty())error=L"No clear attacks found. Try a different song.";
        }catch(...){error=L"Couldn’t read the complete audio. Try again or choose a local track.";}
        if(token.stop_requested())return;
        post([this,token,result=std::move(result),error=std::move(error)]()mutable{
            if(token!=pulse.request.get_token()||!pulse.active()||current!=pulse.track)return;
            pulse.analyzing=false;
            pulse.error=std::move(error);
            pulse.analysis=std::make_shared<pm::rhythm::Analysis>(std::move(result));
            if(pulse.error.empty())updatePulseChart();
        });
    });
    cachedFrame=false;
    request();
}
void App::updatePulseChart(){
    if(pulse.phase!=Phase::Setup||!pulse.analysis||pulse.analysis->accents.empty())return;
    pulse.updating=true;
    // A drag can issue many updates during one calculation. Share the
    // immutable analysis, keep one pending chart and publish only the latest.
    pulse.worker.enqueueLatest([this,analysis=pulse.analysis,options=pulse.options,
                                speed=resolveSpeed(fx,mixState).ratio(),revision=++pulse.chartRevision,
                                token=pulse.request.get_token()]{
        if(token.stop_requested())return;
        pm::rhythm::Chart chart;
        bool failed=false;
        try{chart=pm::rhythm::generate(*analysis,options,speed);}
        catch(...){failed=true;}
        if(token.stop_requested())return;
        post([this,chart=std::move(chart),revision,token,failed]()mutable{
            if(token!=pulse.request.get_token()||revision!=pulse.chartRevision||pulse.phase!=Phase::Setup)return;
            pulse.chart=std::move(chart);
            pulse.updating=false;
            if(failed)pulse.error=L"Couldn’t generate the map. Try again.";
            if(std::exchange(pulse.startPending,false)&&!pulse.chart.notes.empty())pulseAction(A::PulseStart);
        });
    });
}
void App::leavePulse(bool restore){
    if(pulse.live()&&GetForegroundWindow()==hwnd)SetCursor(LoadCursorW(nullptr,IDC_ARROW));
    pulse.cancel();
    pulse.phase=Phase::Off;
    pulse.updating=pulse.startPending=false;
    pulse.analysis={};
    pulse.chart={};
    pulse.session={};
    if(pulse.backdrop)canvas.clearScene();
    pulse.backdrop=false;
    audio->stop();
    readyToPlay=false;
    if(together.guest()){
        if(together.room)together.room->volume(cfg.hidden||muted?0:volume);
    }else if(restore&&current==pulse.track&&active()&&pulse.resumeMusic){
        audio->load(playSource(*active()),nextSong(),position,true);
        playing=readyToPlay=true;
        lyricClock={};
    }
    focus=hot=pressed=0;
    showStageControls();
    mediaUpdate();
    request();
}
void App::pausePulse(){
    if(!pulse.live())return;
    if(GetForegroundWindow()==hwnd)SetCursor(LoadCursorW(nullptr,IDC_ARROW));
    audio->pause(true);
    pulse.session.suspend();
    pulse.traces=0;
    pulse.synced=false;
    pulse.phase=Phase::Paused;
    pulse.reveal.jump(0);
    focus=0;
    request();
}
void App::endPulse(bool failed){
    if(GetForegroundWindow()==hwnd)SetCursor(LoadCursorW(nullptr,IDC_ARROW));
    pulse.reveal.jump(0);
    if(failed){
        pulse.error=L"Playback failed. Check the audio output or try another song.";
        pulse.phase=Phase::Setup;
    }else{
        pulse.session.update(pulse.chart,pulseTime(),pulsePointer());
        pulse.session.finish(pulse.chart);
        pulse.phase=Phase::Results;
    }
    focus=0;
    request();
}
void App::pulseAction(Action a){
    if(a.type==A::Pulse){openPulse();return;}
    if(!pulse.active())return;
    switch(a.type){
    case A::PulseBack:leavePulse();return;
    case A::PulseTab:
        if(pulse.tab!=int(a.arg)){pulse.tab=int(a.arg);pulse.page.jump(0);}
        break;
    case A::PulseDim:
        pulse.dim=std::clamp(int(a.arg),0,100);
        break;
    case A::PulseSounds:
        pulse.sounds=!pulse.sounds;
        break;
    case A::PulseSetup:
        audio->stop();
        pulse.phase=Phase::Setup;
        pulse.reveal.jump(0);
        break;
    case A::PulseReset:
        if(pulse.tab==2){
            pulse.dim=58;
            break;
        }
        pulse.options={};pulse.offset=0;
        updatePulseChart();
        break;
    case A::PulseStart:
        if(pulse.analyzing||!active()||!song(pulse.recording))return;
        if(pulse.updating){pulse.startPending=true;request();return;}
        if(pulse.chart.notes.empty()){
            if(!pulse.error.empty()){leavePulse();openPulse();}
            return;
        }
        pulse.error.clear();
        pulse.session={};
        pulse.timeline={};
        pulse.traces=0;
        pulse.synced=false;
        pulse.prepared=false;
        pulse.countdown=0;
        pulse.phase=Phase::CountIn;
        audio->load(playSource(*song(pulse.recording)),{},0,false);
        break;
    case A::PulsePause:
        if(pulse.live())pausePulse();
        else if(pulse.phase==Phase::Paused){
            pulse.phase=Phase::CountIn;
            pulse.countdown=0;
        }
        break;
    case A::Fullscreen:fullscreen(!immersive);break;
    case A::Mute:
        muted=!muted;
        if(!muted&&volume<.01f)volume=.55f;
        audio->volume=cfg.hidden||muted?0:volume;
        break;
    default:return;
    }
    focus=0;request();
}
double App::pulseEventWall()const{
    // The Win32 tick count wraps. Subtract as unsigned and bound the
    // coarse timestamp by the last time we saw an empty input queue.
    auto age=GetTickCount()-DWORD(GetMessageTime());
    return std::max(pulse.queueEmpty,now()-(age<1000?age*.001:0.));
}
double App::pulseTime(double eventWall){
    double speed=pulse.chart.speed;
    auto& timeline=pulse.timeline;
    if(pulse.phase==Phase::Running){
        auto audioTime=audio->presentation();
        double wall=now();
        if(audioTime.wall>pulse.resumeAfter){
            timeline.sync(wall,audioTime.sourceEnd,audioTime.wall,speed);
            pulse.synced=true;
        }
        if(pulse.synced)timeline.advance(wall,speed);
    }
    double source=eventWall&&pulse.synced?timeline.event(eventWall,speed):timeline.position();
    return source-pulse.offset*.001*speed;
}
Rect App::pulseBounds()const{
    Rect area{12,74,canvas.w()-24,canvas.h()-136};
    auto factor=std::min(area.w/pm::rhythm::width,area.h/pm::rhythm::height);
    return area.center(pm::rhythm::width*factor,pm::rhythm::height*factor);
}
pm::rhythm::Point App::pulsePointer()const{
    auto r=pulseBounds();
    float ratio=pm::rhythm::width/std::max(1.f,r.w);
    return {(mx-r.x)*ratio,(my-r.y)*ratio};
}
void App::pulseKey(UINT vk,bool pressedNow,bool repeat){
    if(repeat)return;
    if(vk=='Z'||vk=='X'){
        if(!pulse.live())return;
        int key=vk=='X';
        auto stamp=pulseEventWall();
        auto time=pulseTime(stamp);
        auto& run=pulse.session;
        if(pulse.synced){
            // WM_MOUSEMOVE can be coalesced while Present is in flight.
            // Use the pointer at the keystroke, including on multi-DPI desktops.
            if(!cfg.hidden){
                auto pos=GetMessagePos();
                POINT p{GET_X_LPARAM(pos),GET_Y_LPARAM(pos)};
                if(ScreenToClient(hwnd,&p)){mx=p.x/scale;my=p.y/scale;}
            }
            auto before=run.events;
            run.key(pulse.chart,key,pressedNow,time,pulsePointer());
            if(pressedNow&&pulse.sounds&&!muted&&before!=run.events&&run.recent().timed())
                audio->hitSound(key);
            if(pressedNow&&!inputStamp)inputStamp=stamp;
        }else if(run.holding>=0){
            run.down[key]=pressedNow;
            if(pressedNow)run.holding=key;
            else if(run.down[1-key])run.holding=1-key;
        }
        // The live field is already scheduled for the next refresh. A
        // dirty redraw on every key edge would reset the frame deadline.
        if(!moving)request();
        return;
    }
    if(!pressedNow)return;
    if(vk==VK_ESCAPE){
        if(pulse.live())pausePulse();
        else leavePulse();
    }else if(vk==VK_F11)pulseAction(A::Fullscreen);
    else if(vk=='M')pulseAction(A::Mute);
    else if(vk=='S')pulseAction(A::PulseSounds);
    else if(vk=='R'&&!pulse.live())pulseAction(A::PulseStart);
    else if(vk==VK_SPACE||vk==VK_MEDIA_PLAY_PAUSE){
        pulseAction(pulse.phase==Phase::Setup||pulse.phase==Phase::Results?A::PulseStart:A::PulsePause);
    }else if(vk==VK_TAB)cycleFocus(GetKeyState(VK_SHIFT)<0);
    else if(auto control=byKey(focus);keyboard&&control){
        if(vk==VK_RETURN)activate(control);
        if(control->range&&(vk==VK_LEFT||vk==VK_RIGHT||vk==VK_UP||vk==VK_DOWN))
            setValue(control->key,control->value+((vk==VK_RIGHT||vk==VK_UP)?1:-1));
    }else if(vk==VK_RETURN&&!pulse.live())pulseAction(pulse.phase==Phase::Paused?A::PulsePause:A::PulseStart);
    request();
}
}
