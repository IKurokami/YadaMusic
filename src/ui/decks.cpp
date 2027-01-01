#include "ui/app.h"
#include "audio/decoder.h"
#include "ui/beat_strip.h"
#include <numbers>

namespace pm {
using D=Decks;
void App::readClip(int i,int slot,double first){
    auto t=song(slot<0?decks.deck[i].id:decks.browse);
    if(!t||t->online()||t->path.empty()){showToast(L"Select a local recording first");return;}
    auto token=slot<0?decks.contact.stop.get_token():decks.deck[i].stop.get_token();
    decks.clips.enqueue([this,i,slot,first,token,src=playSource(*t)]{
        if(token.stop_requested())return;
        auto hr=MFStartup(MF_VERSION,MFSTARTUP_NOSOCKET);
        auto pcm=std::make_shared<std::vector<float>>();
        try{
            mfcheck(hr);
            Reader reader(src,first,token);
            std::array<float,8192> data;
            while(!token.stop_requested()&&pcm->size()<2*Audio::rate*8){
                unsigned n=reader.pull(data.data(),4096);
                if(!n)break;
                pcm->insert(pcm->end(),data.begin(),data.begin()+2*n);
            }
        }catch(...){pcm->clear();}
        if(SUCCEEDED(hr))MFShutdown();
        if(!token.stop_requested())post([this,i,slot,token,pcm]{
            if(token.stop_requested())return;
            if(pcm->empty()){showToast(L"Could not read the sample");return;}
            if(slot<0){
                if(auto& s=decks.mix.side[i].scratch)s->pcm=pcm;
            }else{
                decks.mix.samples[slot]=pcm;
                showToast(std::format(L"Sample {} loaded · up to 8 seconds",slot+1));
            }
            publishDecks();
        });
    });
}
bool App::deckPointer(UINT msg,float x,float y){
    auto& c=decks.contact;
    auto& m=decks.mix;
    if(!c.active){
        if(msg!=WM_LBUTTONDOWN||together.guest()||dest.page!=Page::Remix)return false;
        auto hit=at(x,y);
        if(!hit||hit->disabled)return false;
        auto a=hit->action;
        if(a.type!=A::Deck&&!(a.type==A::DeckValue&&a.arg==D::Jog))return false;
        int i=a.slot;
        auto& d=decks.deck[i];auto& p=m.side[i];
        bool running=playing&&(i?m.runB:!m.holdA);
        bool pad=a.arg>=D::Pad&&a.arg<D::Pad+8&&(d.mode==1||d.mode==5);
        bool cue=a.arg==D::Cue&&!running&&!d.shift&&GetKeyState(VK_SHIFT)>=0&&std::abs(deckPosition(i)-d.cue)<.035;
        if(!pad&&!cue&&a.arg!=D::Jog&&a.arg!=D::Sync&&!D::modeTab(a))return false;
        c={};c.active=true;c.button=a;c.rect=hit->unclipped;c.down=c.last=now();
        if(D::modeTab(a)){
            decks.tabs.tab=0;
            SetTimer(hwnd,D::resetTimer,D::resetDelay,nullptr);
        }
        if(a.arg==D::Jog)decks.session.scratchSpeed=(i?m.speed.ratio():resolveSpeed(fx,mixState).ratio())*m.multiplier(i);
        c.origin=deckPosition(i);c.pads=p.pads;c.unit=m.beat(i);c.power=m.fxOn;c.route=m.route;
        focus=hit->key;scroll.jump(scroll.get());
        if(!touching&&!cfg.hidden)SetCapture(hwnd);
        if(pad)deckAction(a);
        if(cue){c.audition=true;deckAction({A::Deck,D::Start,i});}
        if(a.arg==D::Jog){
            double dx=x-c.rect.cx(),dy=y-c.rect.cy();
            c.angle=std::atan2(dy,dx);
            c.search=d.shift||GetKeyState(VK_SHIFT)<0||d.adjustEnd;
            d.shift=false;
            c.bend=!c.search&&running&&(!d.vinyl||std::hypot(dx,dy)>c.rect.w*.435);
            if(d.adjustEnd)c.origin=d.in+(d.adjustEnd==2?p.seconds*(i?m.speed.ratio():resolveSpeed(fx,mixState).ratio())*m.multiplier(i):0);
            if(!c.bend){
                d.scrub=c.origin;
                if(!c.search&&running&&song(d.id)&&!song(d.id)->online()){
                    p.scratch=Scratch{{},std::max(0.,c.origin-4.),c.origin};
                    readClip(i,-1,p.scratch->first);publishDecks();
                }
            }
        }
        request();return true;
    }
    if(D::modeTab(c.button)&&!c.rect.has(x,y)){
        endDeckContact(false);return true;
    }
    if(msg==WM_MOUSEMOVE&&c.button.arg==D::Jog){
        int i=c.button.slot;
        auto& d=decks.deck[i];auto& p=m.side[i];
        double dx=x-c.rect.cx(),dy=y-c.rect.cy(),angle=std::atan2(dy,dx);
        double turn=std::remainder(angle-c.angle,2*std::numbers::pi)/(2*std::numbers::pi);
        c.angle=angle;
        if(std::hypot(dx,dy)<c.rect.w*.1)return true;
        if(c.bend){
            p.bend=1+std::clamp(turn*.08/std::max(.01,now()-c.last),-.25,.25);
            c.last=now();publishDecks();
        }else{
            double duration=i&&song(d.id)?song(d.id)->duration:length;
            double secondsPerTurn=d.adjustEnd?.25:c.search?30.:1.8;
            d.scrub=std::clamp(d.scrub+turn*secondsPerTurn,0.,std::max(0.,duration-.02));
            if(p.scratch){
                d.scrub=std::clamp(d.scrub,p.scratch->first,p.scratch->first+7.99);
                p.scratch->position=d.scrub;publishDecks();
            }
            request();
        }
    }
    if(msg==WM_LBUTTONUP)endDeckContact(true);
    return true;
}
void App::endDeckContact(bool commit){
    if(!decks.contact.active)return;
    auto c=std::exchange(decks.contact,D::Contact{});
    c.stop.request_stop();
    int i=c.button.slot;
    auto& m=decks.mix;auto& p=m.side[i];auto& d=decks.deck[i];
    if(c.button.arg==D::Jog){
        bool scratch=p.scratch.has_value();
        p.bend=1;p.scratch.reset();
        double to=std::exchange(d.scrub,-1.);
        if(commit&&d.adjustEnd&&to>=0){
            double speed=(i?m.speed.ratio():resolveSpeed(fx,mixState).ratio())*m.multiplier(i);
            double start=d.adjustEnd==1?to:d.in,end=d.adjustEnd==2?to:d.in+p.seconds*speed;
            if(end-start>=.025*speed&&end-start<=LoopRoll::maximum*speed){
                d.in=start;p.seconds=(end-start)/speed;deckSeek(i,start);p.loop=++decks.loopSeq;
            }
            d.adjustEnd=0;
        }else if(scratch&&commit&&decks.session.slip[i]&&playing){
            deckSeek(i,c.origin+(now()-c.down)*decks.session.scratchSpeed);
        }else if(!c.bend&&(scratch||(commit&&to>=0&&to!=c.origin)))deckSeek(i,commit?to:c.origin);
        publishDecks();
    }else if(c.audition){
        if(playing&&(i?m.runB:!m.holdA))deckAction({A::Deck,D::Start,i});
        deckSeek(i,d.cue);
    }else if(D::modeTab(c.button)){
        KillTimer(hwnd,D::resetTimer);
        auto& feedback=decks.tabs;
        double elapsed=now()-c.down;
        feedback.tab=c.button.arg;
        feedback.ended=now();
        feedback.progress=float(std::clamp(elapsed*1000/D::resetDelay,0.,1.));
        feedback.completed=commit&&elapsed>=D::resetDelay*.001;
        if(feedback.completed){
            auto mode=AutoRemix::Mode(c.button.arg-D::ManualMix);
            if(mode==AutoRemix::Off){
                fx.automatic.mode=mode;
                deckAction({A::Deck,D::Neutral});
            }else{
                if(!fx.automatic.mode)clearDecks(true);
                auto& opt=fx.automatic;
                opt.mode=mode;opt.tempoToken=0;opt.manualBpm=0;
                opt.depth=AutoRemix{}.depth;opt.drops=true;
                if(mode==AutoRemix::Vinahouse)opt.drums=opt.bass=true;
            }
            syncVocals();syncNext();applyFx();persist();
        }else if(commit&&elapsed<.30){
            feedback.tab=0;
            deckAction(c.button);
        }
    }else if(c.button.arg==D::Sync){
        if(commit&&now()-c.down>=1){
            decks.master=i;m.sync=1-i;publishDecks();
            showToast(i?L"Deck B · Tempo master":L"Deck A · Tempo master");
        }else if(commit)deckAction(c.button);
    }else{
        p.pads=c.pads;m.beat(i)=c.unit;m.route=c.route;m.fxOn=c.power;publishDecks();
    }
    if(GetCapture()==hwnd)ReleaseCapture();
    request();
}
int App::micLevel()const{return together.karaoke()?together.monitorPercent:decks.mic;}
int App::maxMicLevel()const{return together.karaoke()?int(Microphone::maxMonitorGain*100):100;}
void App::setMicLevel(int value){
    auto level=std::clamp(value,0,maxMicLevel());
    auto& t=together;
    if(t.karaoke())t.monitorPercent=level;
    else decks.mic=level;
    audio->micGain=level*.01f;
    if(t.room&&t.room->monitoring())t.room->setMonitor(true,level*.01f);
    request();
}
void App::toggleLocalMic(bool room){
    // Sharing already owns capture. Use that input for local monitoring
    // even if the user changes this setting from the DJ mixer or a hotkey.
    auto& t=together;
    if(t.room&&(t.sharingMic||t.startingMic||t.room->microphone())){
        // During a device switch or disconnect the room flags may lag
        // the endpoint. Never fall back to opening another microphone.
        auto state=t.room->microphoneState();
        if(t.startingMic||state==Microphone::State::Starting)
            roomNotice(L"Room microphone is starting");
        else if(state==Microphone::State::Live&&t.room->setMonitor(!t.room->monitoring(),micLevel()*.01f))
            roomNotice(t.room->monitoring()?L"Listening to your mic · Use headphones":L"Self-monitor off · Mic still live");
        else roomNotice(L"Room microphone unavailable");
        return;
    }
    if(room&&(!t.hosting||!t.room||!t.status.live||!t.status.music.karaoke.singer))return;
    bool on=!audio->mic.status().enabled();
    if(on&&missingInput(devices::LocalMic)){showToast(L"Remix microphone disconnected. Open Audio devices.");return;}
    audio->micGain=micLevel()*.01f;
    together.monitorStarted=room&&on;
    audio->mic.enable(on);
    request();
}
void App::clearDecks(bool retiring){
    tickTake(true);
    ++matchRevision;
    deckKeys.held.clear();
    KillTimer(hwnd,D::resetTimer);
    if(std::exchange(decks.timed,false))KillTimer(hwnd,deckTimer);
    decks.contact.stop.request_stop();
    decks.contact={};
    decks.sampleSlots=0;decks.fxTap=0;decks.master=0;decks.loaded=-1;decks.queueOnly=false;
    // Disconnect audio immediately. Keep only the outgoing face alive
    // until its transition finishes, so the platter and waveforms can exit.
    decks.tabs.retiring=retiring&&!reduce;
    for(auto& d:decks.deck){
        d.stop.request_stop();
        if(!decks.tabs.retiring)d={};
    }
    if(audio)for(auto& trace:audio->deckTrace)trace.store(nullptr);
    if(decks.engaged){audio->perform({});audio->drums=0;}
    // Mic monitoring is mixed after the decks. A mic-only session still
    // ends on reset, without interrupting a monitor started by the room.
    if(audio&&!together.monitorStarted)audio->mic.enable(false);
    decks.mix={};decks.engaged=false;decks.browse=0;
}
void App::scanDeck(int i){
    decks.mix.side[i].parts={};
    auto& d=decks.deck[i];
    auto track=song(d.id);
    audio->deckTrace[i].store(nullptr);
    if(!track||together.guest())return;
    if(track->online()||track->duration>1200){
        d.trace=std::make_shared<DeckTrace>(track->id);
        audio->deckTrace[i].store(d.trace);
        if(track->online())return;
    }
    if(track->path.empty())return;
    d.scanning=true;
    decks.worker.enqueue([this,i,src=playSource(*track),cancel=d.stop.get_token()]{
        if(cancel.stop_requested())return;
        auto hr=MFStartup(MF_VERSION,MFSTARTUP_NOSOCKET);
        BeatGrid grid;
        std::array<float,180> peaks{};
        std::vector<float> envelope;
        double duration=0;
        try{
            mfcheck(hr);
            Reader reader(src,0,cancel);
            duration=reader.info.duration;
            Onsets onsets;
            std::array<float,8192> pcm;
            // Never resolve a stream or scan an unbounded recording to draw a seek bar.
            bool overview=duration>0&&duration<=1200;
            if(overview)envelope.resize(size_t(std::ceil(duration*D::Deck::samplesPerSecond)));
            while(!cancel.stop_requested()){
                auto start=reader.cursor;
                unsigned n=reader.pull(pcm.data(),4096);
                if(!n)break;
                if(onsets.values.size()<6000)onsets.push(pcm.data(),n);
                else if(!overview)break;
                if(overview)for(unsigned j=0;j<n;++j){
                    auto slot=size_t(std::clamp((start+j)*peaks.size()/(duration*Audio::rate),0.,double(peaks.size()-1)));
                    float peak=std::max(std::abs(pcm[2*j]),std::abs(pcm[2*j+1]));
                    peaks[slot]=std::max(peaks[slot],peak);
                    auto tick=size_t((start+j)*D::Deck::samplesPerSecond/Audio::rate);
                    if(tick<envelope.size())envelope[tick]=std::max(envelope[tick],peak);
                }
            }
            if(!cancel.stop_requested())grid=onsets.analyze(cancel);
        }catch(...){}
        if(SUCCEEDED(hr))MFShutdown();
        if(!cancel.stop_requested())post([this,i,cancel,grid,peaks,duration,envelope=std::move(envelope)]()mutable{
            if(cancel.stop_requested())return;
            auto& item=decks.deck[i];item.scanning=false;if(item.beats.empty())item.grid=grid;item.peaks=peaks;
            item.envelope=std::move(envelope);
            if(auto track=song(item.id);track&&duration>0&&track->duration<=0){
                track->duration=duration;invalidateOrder(3);
            }
            if(decks.engaged)publishDecks();
            request();
        });
    });
}
void App::syncDecks(){
    if(decks.tabs.retiring&&(!fx.automatic.mode||decks.tabs.automatic.unit()>=.999f)){
        decks.tabs.retiring=false;
        for(auto& d:decks.deck){
            // A quick reversal can reuse a completed local waveform. Keep
            // transport, pads and the cancelled worker token out of the cache.
            D::Deck fresh;
            if(!fx.automatic.mode&&!d.scanning&&!d.trace&&!d.envelope.empty()&&song(d.id)){
                fresh.id=d.id;fresh.peaks=d.peaks;fresh.grid=d.grid;
                fresh.envelope=std::move(d.envelope);
            }
            d=std::move(fresh);
        }
        if(decks.deck[1].id){
            decks.browse=decks.deck[1].id;
            decks.mix.speed={SpeedMode::Nightcore,100,true};
            decks.mix.revision=++decks.sequence;
        }
    }
    if(fx.automatic.mode)return;
    auto& m=decks.mix;
    auto& left=decks.deck[0];auto& right=decks.deck[1];
    if(left.id!=current){
        clearDecks();left.id=current;
        scanDeck(0);
    }
    if(together.guest())return;
    if(!right.id||!song(right.id)){
        Id id=0;
        auto local=[&](Id k){auto t=song(k);return t&&!t->online()&&!t->path.empty();};
        if(auto next=playback.next();next&&local(playback.queue[*next]))id=playback.queue[*next];
        if(!id)id=libraryOrder.firstFile(current);
        if(!id&&local(current))id=current;
        if(!id&&active())id=current;
        if(id){
            right.stop.request_stop();right={};right.id=decks.browse=id;scanDeck(1);
            m.speed={SpeedMode::Nightcore,100,true};
            m.start=0;m.revision=++decks.sequence;
        }
    }
    for(int i=0;i<2;++i){
        auto& d=decks.deck[i];
        if(!d.trace)continue;
        Onsets window;
        if(!d.trace->read(d.envelope,d.envelopeStart,d.scanning||d.grid.reliable()?nullptr:&window))continue;
        d.scanning=true;
        decks.worker.enqueue([this,i,window=std::move(window),cancel=d.stop.get_token()]{
            auto grid=window.analyze(cancel);
            if(cancel.stop_requested())return;
            post([this,i,cancel,grid]{
                if(cancel.stop_requested())return;
                auto& d=decks.deck[i];d.scanning=false;
                if(grid.reliable()){d.grid=grid;if(decks.engaged)publishDecks();}
                request();
            });
        });
    }
}
void App::deckTick(){
    auto& m=decks.mix;
    auto& contact=decks.contact;
    if(contact.active&&contact.bend&&now()-contact.last>.09&&m.side[contact.button.slot].bend!=1){
        m.side[contact.button.slot].bend=1;publishDecks();
    }
    if(m.runB&&m.revision&&(audio->deckEnded==m.revision||audio->deckError==m.revision)){
        bool error=audio->deckError==m.revision;
        if(m.holdA&&playing)play();
        m.holdA=m.runB=false;m.cross=0;m.start=0;m.revision=++decks.sequence;
        m.second={};m.side[1].loop=0;
        if(error)showToast(L"Could not open Deck B. Choose another recording.");
        publishDecks();
    }
    for(int i=0;i<2;++i){
        auto& d=decks.deck[i];auto& side=m.side[i];
        auto where=deckPosition(i);
        if(d.automatic&&!side.loop&&playing&&(i?m.runB:!m.holdA)&&
           d.previous<d.automatic->time&&where>=d.automatic->time&&where-d.automatic->time<.45){
            d.in=d.automatic->time;
            deckSeek(i,d.in);
            side.seconds=d.automatic->span;side.loop=++decks.loopSeq;
            publishDecks();
        }
        d.previous=where;
    }
}
void App::publishDecks(){
    if(fx.automatic.mode)return;
    if(together.guest()||!current)return;
    if(primedGeneration)releasePrime();
    auto& m=decks.mix;
    // Transport decisions still need a clock when the surface is occluded.
    bool timed=m.runB||decks.deck[0].automatic||decks.deck[1].automatic;
    if(timed!=decks.timed){
        if(timed)decks.timed=SetTimer(hwnd,deckTimer,45,nullptr)!=0;
        else{KillTimer(hwnd,deckTimer);decks.timed=false;}
    }
    decks.engaged=true;
    m.token=mixState.token;
    m.side[0].bpm=decks.deck[0].bpm()*resolveSpeed(fx,mixState).ratio();
    m.side[1].bpm=decks.deck[1].bpm()*m.speed.ratio();
    m.speed.key=m.side[1].key;
    if(decks.session.open)for(auto& side:m.side)if(!side.parts.fx)side.parts.fx=-1;
    for(int i=0;i<2;++i)m.side[i].parts.bpm=std::clamp(decks.deck[i].bpm()>0?decks.deck[i].bpm():120.,40.,240.);
    audio->perform(std::make_shared<DjMix>(m));request();
    if(pluginHost||nativeEnabled)pluginEvent("remix");
}
double App::deckPosition(int i)const{
    const auto& m=decks.mix;
    if(decks.deck[i].scrub>=0)return decks.deck[i].scrub;
    if(!i)return scrub>=0?scrub:position;
    return m.revision&&audio->deckStamp==m.revision?audio->deckTime.load():m.start;
}
void App::deckSeek(int i,double value){
    auto& m=decks.mix;
    auto& d=decks.deck[i];d.scrub=-1;d.marking=false;d.loopPad=-1;d.adjustEnd=0;m.side[i].loop=0;
    if(!i){if(decks.engaged)publishDecks();seek(value);return;}
    auto t=song(d.id);if(!t)return;
    m.start=std::clamp(value,0.,std::max(0.,t->duration-.02));m.revision=++decks.sequence;
    if(!m.runB)m.second={};
    publishDecks();
}
void App::deckAdjust(Action a,double value,bool final){
    if(a.arg==D::InTrim||a.arg==D::OutTrim){
        auto& take=decks.session;
        if(together.guest()||fx.automatic.mode||take.busy||take.tape||take.samples<2400)return;
        auto sample=std::llround(value*48000.);
        if(a.arg==D::InTrim)take.in=std::clamp(sample,0LL,(take.cutEnd?take.cutFirst:take.out)-2400);
        else take.out=std::clamp(sample,(take.cutEnd?take.cutEnd:take.in)+2400,take.samples);
        request();return;
    }
    if(a.arg>=D::StemGain&&a.arg<D::StemGain+4){
        if(!together.guest()&&!fx.automatic.mode&&a.slot>=0&&a.slot<2){
            decks.mix.side[a.slot].parts.gain[a.arg-D::StemGain]=std::clamp(int(std::round(value)),0,125);
            publishDecks();
        }
        return;
    }
    auto& automatic=fx.automatic;
    if(automatic.mode){
        if(together.guest())return;
        int v=int(std::round(value));
        if(a.arg==D::AutoDepth)automatic.depth=std::clamp(v,0,100);
        else if(a.arg==D::AutoTempo){
            automatic.tempoToken=mixState.token;
            automatic.manualMode=automatic.mode;
            automatic.manualBpm=v;
        }else return;
        applyFx();if(final)persist();return;
    }
    if(!active()||a.slot<0||a.slot>1)return;
    int i=a.slot,v=int(std::round(value));
    auto& m=decks.mix;auto& d=decks.deck[i];auto& s=m.side[i].strip;
    if(a.arg==D::Master){setVolume(float(value*.01));return;}
    if(a.arg==D::Seek||a.arg==D::Jog){
        if(final)deckSeek(i,value);
        else d.scrub=value;
        return;
    }
    if(together.guest())return;
    if(a.arg==D::Cross||a.arg==D::Level){
        for(int side=0;side<2;++side){
            auto& channel=decks.deck[side];
            if((a.arg==D::Level&&side!=i)||!channel.id||(!channel.shift&&GetKeyState(VK_SHIFT)>=0))continue;
            int priorLevel=a.arg==D::Level?s.level:side?m.cross:100-m.cross;
            int next=a.arg==D::Level?v:side?v:100-v;
            bool playingNow=playing&&(side?m.runB:!m.holdA);
            if(priorLevel==0&&next>0&&!playingNow){
                deckSeek(side,channel.cue);deckAction({A::Deck,D::Start,side});
            }else if(priorLevel>0&&next==0&&playingNow){
                deckAction({A::Deck,D::Start,side});deckSeek(side,channel.cue);
            }
            if(final)channel.shift=false;
        }
    }
    switch(a.arg){
    case D::Trim:s.trim=v;break;
    case D::High:s.high=v;break;
    case D::Mid:s.mid=v;break;
    case D::Low:s.low=v;break;
    case D::Filter:s.filter=v;break;
    case D::Level:s.level=v;break;
    case D::Echo:s.echo=v;break;
    case D::Cross:m.cross=v;break;
    case D::MicLevel:setMicLevel(v);return;
    case D::Depth:m.beat(m.route).depth=v;break;
    case D::Phones:m.phones=v;break;
    case D::Blend:m.blend=v;break;
    case D::Tempo:
        if(m.sync==i)m.sync=-1;
        if(i)m.speed={d.keep?SpeedMode::SpeedUp:SpeedMode::Nightcore,v,true};
        else remixAction({A::MixValue,Studio::Speed,v},final,true);
        break;
    default:return;
    }
    publishDecks();
}
void App::chooseAutoMix(AutoRemix::Mode mode){
    if(together.guest()||mode==fx.automatic.mode)return;
    if(!fx.automatic.mode)clearDecks(!guide.active);
    fx.automatic.mode=mode;
    syncVocals();syncNext();
    applyFx();persist();
}
void App::deckAction(Action a,bool readShift){
    if(a.arg>=D::ShowLive){performanceAction(a);return;}
    if((!active()&&(readShift||a.arg!=D::LoadA))||a.slot<0||a.slot>1)return;
    if(together.guest()){roomNotice(L"The host controls the decks. Use Studio for shared sound.");return;}
    auto& automatic=fx.automatic;
    if(a.arg>=D::ManualMix&&a.arg<=D::AutoBass){
        if(a.arg<=D::AutoVina){
            chooseAutoMix(AutoRemix::Mode(a.arg-D::ManualMix));
            return;
        }else if(a.arg==D::AutoDrop)automatic.drops=!automatic.drops;
        else if(a.arg==D::AutoDrums)automatic.drums=!automatic.drums;
        else automatic.bass=!automatic.bass;
        applyFx();persist();return;
    }
    if(automatic.mode&&a.arg!=D::LoadA)return;
    if(decks.session.tape&&(a.arg==D::LoadA||a.arg==D::LoadB)){
        showToast(L"Stop the take before replacing a deck");return;
    }
    int i=a.slot;
    auto& m=decks.mix;auto& d=decks.deck[i];auto& other=decks.deck[1-i];auto& p=m.side[i];
    if(i&&!song(d.id)&&a.arg!=D::Division&&a.arg!=D::LoadB){showToast(L"Select a song to load Deck B");return;}
    double at=deckPosition(i),speed=i?m.speed.ratio():resolveSpeed(fx,mixState).ratio();
    bool running=playing&&(i?m.runB:!m.holdA);
    auto& unit=m.beat(m.route);
    bool shared=a.arg==D::SelectFx||a.arg==D::Division||a.arg==D::Color||a.arg==D::FxPower||a.arg==D::Route||
                a.arg==D::Prev||a.arg==D::Next||a.arg==D::Browse||a.arg==D::LoadA||a.arg==D::LoadB;
    int shiftedDeck=other.shift?1-i:i;
    bool shift=readShift&&(d.shift||(shared&&other.shift)||GetKeyState(VK_SHIFT)<0);
    if(readShift&&a.arg!=D::Shift){d.shift=false;if(shared)other.shift=false;}
    if(a.arg==D::Listen&&shift){a.arg=D::Tap;shift=false;}
    speed*=m.multiplier(i);
    auto loop=[&](double beats){
        if(!d.bpm()){showToast(L"Tap the BPM at least twice to set the beat");return;}
        d.in=d.snap(at);
        if(d.quantize)deckSeek(i,d.in);
        p.seconds=std::clamp(beats*60/(speed*d.bpm()),.025,LoopRoll::maximum);
        p.loop=++decks.loopSeq;d.marking=false;
    };
    auto startB=[&]{
        auto b=song(decks.deck[1].id);
        if(!b)return;
        m.second=playSource(*b);m.second.remix=initialMix(b->id);
        m.runB=true;
        if(!playing)m.holdA=true;
        if(!m.cross)m.cross=m.holdA?100:50;
        publishDecks();
        if(!playing)play();
    };
    auto pauseDeck=[&]{
        if(!i){
            if(m.runB)m.holdA=true;
            else if(playing)play();
        }else{
            m.runB=false;
            if(m.holdA&&playing)play();
            m.holdA=false;m.cross=0;
        }
    };
    auto align=[&]{
        if(!d.bpm()||!other.bpm()){showToast(L"Set the BPM on both decks first");return;}
        m.sync=i;decks.master=1-i;
        BeatLane master{deckPosition(1-i),1,other.bpm(),other.phase()};
        BeatLane own{at,1,d.bpm(),d.phase()};
        deckSeek(i,at+own.lag(master));
    };
    switch(a.arg){
    case D::Start:
        if(running)pauseDeck();
        else if(i)startB();
        else{
            m.holdA=false;if(m.runB&&m.cross==100)m.cross=50;
            publishDecks();if(!playing)play();
        }
        break;
    case D::Cue:
        if(shift){d.cue=0;deckSeek(i,0);}
        else if(!running)d.cue=d.snap(at);
        else{pauseDeck();deckSeek(i,d.cue);}
        break;
    case D::In:
        if(p.loop){d.adjustEnd=1;break;}
        d.in=d.cue=d.snap(at);d.marking=true;p.loop=0;break;
    case D::Out:
        if(shift){d.vinyl=!d.vinyl;showToast(d.vinyl?L"Vinyl · Scratch":L"Vinyl off · Pitch bend");break;}
        if(p.loop){d.adjustEnd=2;break;}
        if(!d.marking||d.snap(at)-d.in<.025||d.snap(at)-d.in>LoopRoll::maximum*speed){
            showToast(L"Set IN first, then OUT within 32 seconds");break;
        }
        p.seconds=(d.snap(at)-d.in)/speed;deckSeek(i,d.in);p.loop=++decks.loopSeq;break;
    case D::Loop:
        if(shift){
            if(d.automatic){d.automatic.reset();showToast(L"Active loop off");}
            else{
                for(auto mark:d.memory)if(mark.span&&(!d.automatic||std::abs(mark.time-at)<std::abs(d.automatic->time-at)))d.automatic=mark;
                showToast(d.automatic?L"Active loop armed":L"Save a loop with Shift + right cue first");
            }
        }else if(p.loop){p.loop=0;d.adjustEnd=0;d.loopPad=-1;}
        else loop(4);
        break;
    case D::Half:case D::Twice:
        if(shift&&a.arg==D::Twice){
            D::Deck::Mark mark{p.loop?d.in:d.cue,p.loop?p.seconds:0.};
            std::erase_if(d.memory,[&](auto point){return point.time==mark.time;});
            d.called=mark;d.memory.push_back(mark);showToast(p.loop?L"Loop saved":L"Cue saved");
        }else if(shift){
            if(!d.called){showToast(L"Call a saved cue or loop first");break;}
            std::erase_if(d.memory,[&](auto point){return point.time==d.called->time;});
            if(d.automatic&&d.automatic->time==d.called->time)d.automatic.reset();
            d.called.reset();showToast(L"Memory point removed");
        }else if(p.loop)p.seconds=std::clamp(p.seconds*(a.arg==D::Half?.5:2.),.025,LoopRoll::maximum);
        else{
            std::optional<D::Deck::Mark> next;
            auto consider=[&](auto point){
                if((a.arg==D::Half?point.time<at-.08:point.time>at+.08)&&
                   (!next||std::abs(point.time-at)<std::abs(next->time-at)))next=point;
            };
            for(auto point:d.memory)consider(point);
            for(int j=0;j<8;++j)if(d.hot[j])consider(D::Deck::Mark{*d.hot[j],d.hotSpan[j]});
            if(next){
                d.called=next;d.cue=d.in=next->time;deckSeek(i,d.cue);
                if(next->span){p.loop=++decks.loopSeq;p.seconds=next->span;}
            }else showToast(L"No cue in this direction");
        }
        break;
    case D::Shift:d.shift=!d.shift;break;
    case D::Quantize:d.quantize=!d.quantize;break;
    case D::Tap:{
        double delta=now()-d.tap;d.tap=now();
        if(shift){d.tap=d.tapped=0;d.taps=0;break;}
        if(delta<.25||delta>1.25){d.taps=0;showToast(L"Tap again on the beat",1);break;}
        d.taps=std::min(5,d.taps+1);
        d.tapped+=((60./delta)/speed-d.tapped)/d.taps;d.tapPhase=at;break;
    }
    case D::Sync:
        if(shift){
            d.range=(d.range+1)%4;
            showToast(d.range?std::format(L"Tempo range ±{}%",d.span()):Str(L"Wide tempo range"));
        }else if(m.smart)showToast(L"Turn off Smart fader to change sync");
        else if(m.sync==i)m.sync=-1;
        else align();
        break;
    case D::Pitch:
        if(i){d.keep=!d.keep;m.speed.mode=d.keep?SpeedMode::SpeedUp:SpeedMode::Nightcore;}
        else remixAction({A::MixEdit,Studio::KeepPitch},true,true);
        break;
    case D::LoadA:case D::LoadB:{
        ++matchRevision;
        if(shift){
            if(i){go(Page::Library);return;}
            matchRecording([](const Track& t,const Track& source){
                return t.id!=source.id&&((!t.artist.empty()&&t.artist==source.artist)||
                    (!t.album.empty()&&t.album==source.album));
            },[this](Id id){
                if(!id)showToast(L"No related tracks in your library");
                else{decks.browse=id;request();}
            });
            break;
        }
        bool duplicate=decks.loaded==i&&now()-decks.lastLoad<GetDoubleClickTime()*.001;
        decks.loaded=duplicate?-1:i;decks.lastLoad=now();
        Id selected=duplicate?other.id:decks.browse;
        auto t=song(selected);if(!t)break;
        // A key-up for the old recording must not seek or start its replacement.
        releaseDeckKeys();
        endDeckContact(false);
        double offset=duplicate?deckPosition(1-i):0;
        bool follow=duplicate&&playing&&(i?!m.holdA:m.runB);
        if(!i){
            // Deck A is the main transport. Bring the chosen occurrence to
            // the playhead without skipping the rest of the user's queue.
            if(selected==current){moveTo(playback.cursor,offset,follow,true);return;}
            auto next=std::min(playback.cursor+1,playback.queue.size());
            auto found=std::find(playback.queue.begin()+next,playback.queue.end(),selected);
            if(found==playback.queue.end()){
                next=playback.insert(selected,true);
                queueEdit(-1,int(next),int(playback.cursor));
            }else if(auto from=size_t(found-playback.queue.begin());from!=next){
                if(playback.move(from,next))queueEdit(int(from),int(next),int(playback.cursor));
            }
            moveTo(next,offset,follow,true);saveQueue();
            return;
        }
        if(m.runB)pauseDeck();
        d.stop.request_stop();d={};d.id=t->id;scanDeck(1);
        m.second={};m.start=offset;m.revision=++decks.sequence;m.sync=-1;
        auto strip=p.strip;p={};p.strip=strip;m.speed={SpeedMode::Nightcore,100,true};
        if(follow)startB();
        break;
    }
    case D::Browse:
        ++matchRevision;
        decks.queueOnly=!decks.queueOnly;
        showToast(decks.queueOnly?L"Browse · Play queue":L"Browse · Library");
        break;
    case D::Prev:case D::Next:{
        if(shift){
            auto& zoom=decks.deck[shiftedDeck].zoom;
            zoom=std::clamp(zoom+(a.arg==D::Prev?-1:1),0,4);
            showToast(std::format(L"Waveform · {}×",1<<zoom));break;
        }
        const auto& list=decks.queueOnly?playback.queue:all;
        ++matchRevision;
        auto pos=std::ranges::find(list,decks.browse)-list.begin();
        for(size_t j=0;j<list.size();++j){
            pos=(pos+(a.arg==D::Prev?list.size()-1:1))%list.size();
            auto t=song(list[pos]);
            if(t&&available(t->id)){decks.browse=t->id;break;}
        }
        request();return;
    }
    case D::Neutral:
        if(m.holdA&&playing)play();
        if(std::exchange(together.monitorStarted,false))audio->mic.enable(false);
        audio->mic.effects=0;
        clearDecks();request();return;
    case D::Listen:
        p.cue=!p.cue;
        m.split=!devicePrefs.dedicated()&&(m.side[0].cue||m.side[1].cue);
        if(p.cue)showToast(devicePrefs.dedicated()?
            (routes.aux.empty()||audio->auxFailed?L"DJ headphones unavailable · Cue muted":L"Cue · DJ headphones"):
            L"Split headphones · Cue left, master right");
        break;
    case D::MasterCue:m.blend=m.blend==100?0:100;m.split=!devicePrefs.dedicated();break;
    case D::Split:
        if(devicePrefs.dedicated()){deviceAction(A::Devices);return;}
        m.split=!m.split;break;
    case D::Smart:m.smart=!m.smart;break;
    case D::Color:
        if(shift){
            m.colorPreset=(m.colorPreset+1)%3;
            showToast(m.colorPreset==1?L"Color FX · Hollow echo":m.colorPreset==2?L"Color FX · Bass echo":L"Color FX · Filter echo");
        }else m.colorFx=!m.colorFx;
        break;
    case D::MicEq:audio->mic.toggle(Microphone::VoiceEq);request();return;
    case D::MicEcho:audio->mic.toggle(Microphone::Echo);request();return;
    case D::Talkover:audio->mic.toggle(Microphone::Talkover);request();return;
    case D::Mic:toggleLocalMic(false);return;
    case D::SelectFx:unit.effect=(unit.effect+(shift?6:0))%8+1;break;
    case D::Division:
        if(shift){
            if(!i){unit.bpm=decks.fxTap=0;showToast(L"Beat FX · Auto BPM");}
            else{
                double delta=now()-decks.fxTap;decks.fxTap=now();
                if(delta>=.25&&delta<=1.25){
                    unit.bpm=60./delta;showToast(std::format(L"Beat FX · {:.1f} BPM",unit.bpm));
                }else showToast(L"Tap Shift + beat forward again");
            }
        }else unit.division=std::clamp(unit.division+(i?1:-1),0,5);
        break;
    case D::Route:
        decks.fxTap=0;
        if(shift){
            m.toggleLink();
            showToast(m.linked?L"Multi · Linked Beat FX":L"Single · Set A and B independently");
        }else{
            m.route=(m.route+1)%3;
            if(!m.linked&&m.route==2)showToast(L"Both effects active when FX is on · Editing A");
        }
        break;
    case D::FxPower:
        m.release=shift&&m.fxOn;
        m.fxOn=!shift&&!m.fxOn;
        if(m.release)showToast(L"Release FX · Echo");
        break;
    default:
        if(a.arg>=D::Mode&&a.arg<D::Mode+4){
            d.mode=int(a.arg-D::Mode)+(shift?4:0);
            d.selectKey=d.mode==4;
        }else if(a.arg>=D::Pad&&a.arg<D::Pad+8){
            int k=int(a.arg-D::Pad);
            switch(d.mode){
            case 0:
                if(shift){d.hot[k].reset();d.hotSpan[k]=0;}
                else if(!d.hot[k]){d.hot[k]=p.loop?d.in:d.snap(at);d.hotSpan[k]=p.loop?p.seconds:0;}
                else{
                    deckSeek(i,*d.hot[k]);
                    if(d.hotSpan[k]){d.in=*d.hot[k];p.seconds=d.hotSpan[k];p.loop=++decks.loopSeq;}
                    if(!running)deckAction({A::Deck,D::Start,i});
                }
                break;
            case 1:p.pads^=1u<<(k+(shift?8:0));break;
            case 2:
                if(shift&&k>=6)d.jumpSize=std::clamp(d.jumpSize+(k==6?-1:1),0,5);
                else if(d.bpm())deckSeek(i,d.snap(at+d.jump(k)*60./d.bpm()));
                else showToast(L"Tap the BPM before using Beat Jump");
                break;
            case 3:{
                int slot=i*8+k;
                if(shift){
                    audio->drums.fetch_or(1u<<(slot+16));
                    if(!(decks.sampleSlots&(1u<<slot)))readClip(i,slot,0);
                    decks.sampleSlots&=~(1u<<slot);
                }else if(!playing)showToast(L"Start playback to play samples");
                else{decks.sampleSlots|=1u<<slot;audio->drums.fetch_or(1u<<slot);}
                break;
            }
            case 4:case 7:
                if(shift&&k>=6)d.keyBase=std::clamp(d.keyBase+(k==6?1:-1),-12,5);
                else if(shift&&d.mode==4){d.hot[k].reset();d.hotSpan[k]=0;}
                else if(d.selectKey){d.hotKey=k;d.selectKey=false;}
                else{
                    p.key=shift?0:d.note(k);
                    if(d.mode==4){
                        deckSeek(i,d.hot[d.hotKey].value_or(d.cue));
                        if(!running)deckAction({A::Deck,D::Start,i});
                    }
                }
                break;
            case 5:{
                auto& padUnit=m.beat(i);
                if(shift)padUnit.division=(padUnit.division+3)%6;
                m.fxOn=padUnit.effect!=k+1||!m.fxOn||m.route!=i;
                m.route=i;padUnit.effect=k+1;
                break;
            }
            case 6:
                if(shift||(p.loop&&d.loopPad==k)){p.loop=0;d.loopPad=-1;}
                else{loop(.25*(1<<k));if(p.loop)d.loopPad=k;}
                break;
            }
        }
        break;
    }
    publishDecks();
}
}
