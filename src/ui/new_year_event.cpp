// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/year_welcome.h"
#include <fstream>
#include <mfapi.h>
#if YADA_FULL
#include "audio/decoder.h"
#include "audio/midnight.h"
#endif

namespace pm {
namespace {
Track packagedRecording(){
    Track t;
    auto file=exeDir()/L"assets"/L"NewYear.flac";
    std::error_code ec;
    if(!fs::is_regular_file(file,ec))return {};
    t.id=midnight::clipId;t.path=file.wstring();
    t.title=L"Happy New Year";t.artist=L"ABBA";t.album=L"New Year welcome";
    t.duration=midnight::clipSeconds;t.format=L"FLAC";t.hz=48000;t.bits=16;
    t.prepare();
    return t;
}
Track linkedRecording(){
    Track t;
    try{
        std::ifstream link(exeDir()/L"NewYear.txt",std::ios::binary);
        std::string line;
        if(std::getline(link,line)&&line.size()<4096){
            fs::path file(trim(wide(line)));
            if(file.is_absolute()&&file.root_name().wstring().size()==2&&
               lower(file.extension().wstring())==L".mp3"&&fs::is_regular_file(file)){
                t=inspect(file);t.prepare();
            }
        }
    }catch(...){t={};}
    return t;
}
}
void App::heardWelcome(const Track& song){
    if(welcome.heard||!midnight::recording(song))return;
    SYSTEMTIME local{};GetLocalTime(&local);
    welcome.heard=local.wYear;
    if(!cfg.hidden&&!cfg.preview){
        settings[L"yearHeard"]=std::to_wstring(welcome.heard);
        files.enqueue([this,value=settings[L"yearHeard"]]{store.save({{L"yearHeard",value}});});
    }
}

void App::endWelcome(){
    auto& w=welcome;
    w.cancel.request_stop();
#if YADA_FULL
    if((w.stamp||w.preparing)&&!decks.engaged&&audio)audio->perform({});
    if(std::exchange(w.trial,false)){
        // Resume the calendar check even if the preview replaced its timer.
        if(w.enabled&&!closing)SetTimer(hwnd,yearTimer,1100,nullptr);
        request();
    }
#endif
    w.stamp=0;w.preparing=false;
}

// The theme is independent of listening history and of the welcome switch.
void App::syncSeason(){
    if(closing)return;
    SYSTEMTIME local{};GetLocalTime(&local);
    SetTimer(hwnd,seasonTimer,midnight::wakeAfter(local),nullptr);
    bool enabled=midnight::newYearsDay(local);
    if(season::active.exchange(enabled)==enabled)return;
    if(!enabled&&current!=midnight::clipId&&song(midnight::clipId)){
        playback.eraseTrack(midnight::clipId);
        syncNext();
    }
    pullRefresh={};
    loading={};
    if(dest.page==Page::Home&&dest.music)dest.music->season={};
    updateTheme(true);
    libraryDirty=true;
    request();
}

void App::yearTick(){
    if(!loaded||closing)return;
    KillTimer(hwnd,yearTimer);
    auto& w=welcome;
    SYSTEMTIME local{};GetLocalTime(&local);
    auto later=[this](UINT ms){SetTimer(hwnd,yearTimer,ms,nullptr);};
#if YADA_FULL
    if(w.stamp){
        if(audio->deckStamp==w.stamp&&!w.announced&&playing&&!muted&&volume>0){
            if(!w.trial){
                if(auto t=song(w.track))heardWelcome(*t);
            }
            w.announced=true;
            showToast(L"Happy New Year  ·  ABBA  ×  "+(active()?active()->title:Str{}),4);
        }
        if(audio->deckEnded==w.stamp||audio->deckError==w.stamp||decks.engaged||
           audio->generation!=w.generation||together.room||pulse.active()||
           (current!=w.anchor&&active()&&midnight::recording(*active()))){
            if(w.trial&&audio->deckError==w.stamp)showToast(L"Could not play the Happy New Year file");
            endWelcome();
        }else later(playing?100:1000);
        return;
    }
#endif
    if(cfg.preview||cfg.hidden||cfg.exercise||cfg.seconds||cfg.listen)return;
    if(!w.enabled||w.heard||w.attempted||w.preparing||w.scanning)return;
    if(!midnight::newYearsDay(local)){
        later(midnight::wakeAfter(local));return;
    }
    if(importing||playPending||shuffling||finishingQueue||!startupTransport.empty()||!musicBatches.empty()){
        later(1500);return;
    }
    if(w.count!=all.size()||w.revision!=trackRevision){
        w.track=0;w.count=all.size();w.revision=trackRevision;w.scanning=true;
        collectInSlices([this,index=size_t{}]()mutable{
            auto& state=welcome;
            if(!state.enabled)state.count=SIZE_MAX;
            if(state.enabled&&!state.heard&&state.count==all.size()&&state.revision==trackRevision){
                size_t stop=std::min(all.size(),index+192);
                for(;index<stop;++index){
                    auto t=song(all[index]);
                    if(!t||!midnight::recording(*t))continue;
                    if(t->plays||t->last){heardWelcome(*t);break;}
                    if(!state.track&&!t->online()&&!t->path.empty())state.track=t->id;
                }
                if(!state.heard&&index<all.size())return true;
            }
            state.scanning=false;
            if(!closing)yearTick();
            return false;
        });
        return;
    }
    // Prefer the listener's own library, then their portable override.
    // The packaged edit works offline and is never imported as a full song.
    if(!w.track&&song(midnight::clipId))w.track=midnight::clipId;
    if(!w.track&&w.year!=local.wYear){
        w.year=local.wYear;w.scanning=true;
        files.enqueue([this]{
            auto t=linkedRecording();
            if(!t.id||!midnight::recording(t))t=packagedRecording();
            post([this,t=std::move(t)]()mutable{
                auto& state=welcome;
                state.scanning=false;
                if(state.enabled&&!state.heard&&midnight::recording(t)&&t.id){
                    auto id=t.id;
                    if(id==midnight::clipId){
                        tracks.try_emplace(id,std::move(t));
                        state.track=id;
                    }else if(!song(id)){
                        tracks.emplace(id,std::move(t));libraryOrder.append(tracks.at(id));
                        saveTrack(id);marks.available(id,true);invalidateOrder();libraryDirty=true;
                    }
                    if(id!=midnight::clipId)state.count=SIZE_MAX;
                }
                yearTick();
            });
        });
        return;
    }
    auto target=song(w.track);
    if(!target){later(30000);return;}
    if(target->plays||target->last){heardWelcome(*target);return;}
    if(together.room||together.guest()||together.hosting||muted||volume<=0||stopAt||
       !dialogs.empty()||(playing&&current==w.track)||(!playing&&(w.paused||trayActive||IsIconic(hwnd)||!IsWindowVisible(hwnd)))){
        later(2000);return;
    }
#if YADA_FULL
    if(decks.engaged||pulse.active()||pulse.resumeSong||pulse.maps.contains(current)||mixState.compare){
        later(2500);return;
    }
#endif
    if(playing&&(!audio->playing||audio->current!=current||recordPlay)){
        later(750);return;
    }
    if(!playing){
        w.attempted=true;
        // Insert before the selected occurrence. Keep the untouched queue
        // (including shuffled and manually queued items) after the greeting.
        if(current==w.track){moveTo(playback.cursor);return;}
        auto slot=playback.cursor;
        if(playback.queue.empty())slot=playback.insert(w.track,true);
        else{
            if(playback.shuffled){
                auto at=playback.originalAt(slot);
                playback.original.insert(playback.original.begin()+at,w.track);
            }
            playback.queue.insert(playback.queue.begin()+slot,w.track);
            if(playback.manualEnd>slot)++playback.manualEnd;
            queueEdit(-1,int(slot),int(slot));
        }
        moveTo(slot);saveQueue(true);
        return;
    }
#if !YADA_FULL
    w.attempted=true;
    if(auto next=playback.next();next&&playback.queue[*next]==w.track)return;
    auto slot=playback.insert(w.track,true);
    queueEdit(-1,int(slot),int(playback.cursor));saveQueue(true);
    showToast(L"Happy New Year  ·  ABBA is up next");
#else
    w.anchor=current;w.generation=audio->generation;w.preparing=true;
    w.cancel=std::stop_source{};
    blendWelcome(playSource(*target));
#endif
}

#if YADA_FULL
void App::previewWelcome(){
    auto& w=welcome;
    if(w.trial){endWelcome();showToast(L"Remix preview stopped");return;}
    if(!loaded||!audio||closing||finishingQueue)return;
    if(w.preparing||w.scanning||w.stamp){showToast(L"New Year welcome is already in progress");return;}
    if(!playing||!active()||!audio->playing||audio->current!=current){
        showToast(L"Play a song first, then tap Try remix");return;
    }
    if(muted||volume<=0){showToast(L"Unmute the player to hear the remix");return;}
    if(midnight::recording(*active())){showToast(L"Play a different song for Deck A");return;}
    if(decks.engaged||mixState.compare){showToast(L"Exit the live decks or Compare first");return;}
    if(together.room||together.guest()||together.hosting){showToast(L"Leave the listening room first");return;}
    if(pulse.active()){showToast(L"Exit Pulse to try a remix");return;}

    w.anchor=current;w.generation=audio->generation;w.preparing=w.trial=true;
    w.cancel=std::stop_source{};
    showToast(L"Preparing Happy New Year on Deck B…");
    // Look up a source without importing it, changing the queue, or touching
    // either the play count or the automatic welcome's eligibility.
    collectInSlices([this,index=size_t{},stop=w.cancel.get_token()]()mutable{
        if(stop.stop_requested()||closing)return false;
        if(welcome.generation!=audio->generation||!playing){
            endWelcome();showToast(L"Song changed or paused. Try the remix again.");return false;
        }
        auto finish=std::min(all.size(),index+192);
        for(;index<finish;++index){
            auto t=song(all[index]);
            if(t&&!t->online()&&!t->path.empty()&&midnight::recording(*t)){
                blendWelcome(playSource(*t));return false;
            }
        }
        if(index<all.size())return true;
        blendWelcome({});
        return false;
    });
}

void App::blendWelcome(Source source){
    auto& w=welcome;
    double at=audio->position.load();
    Source first;
    bool ending=length>0&&length-at<2*audio->playbackRate.load();
    if(ending){
        auto reservation=std::make_shared<midnight::Plan>();
        reservation->generation=w.generation;
        reservation->pending=true;
        auto hold=std::make_shared<DjMix>();
        hold->celebration=reservation;
        audio->perform(hold);
    }else if(auto t=active();t&&!t->online())first=playSource(*t);
    decks.worker.enqueue([this,source,first,at,ending,stop=w.cancel.get_token()]()mutable{
        auto init=MFStartup(MF_VERSION,MFSTARTUP_NOSOCKET);
        midnight::Plan plan;
        try{
            mfcheck(init);
            if(!source.id){
                auto t=linkedRecording();
                if(!t.id||!midnight::recording(t))t=packagedRecording();
                if(!t.id||!midnight::recording(t))throw MediaError{E_FAIL};
                source={t.id,t.path,t.gain};
            }
            std::array<float,8192> samples;
            if(source.id==midnight::clipId){
                plan=midnight::excerpt();
            }else{
                Reader reader(source,0,stop);
                automix::Features features;
                while(!stop.stop_requested()&&features.bins.size()<600*features.hz){
                    auto n=reader.pull(samples.data(),4096);
                    if(!n)break;
                    features.add(samples.data(),n);
                }
                plan=midnight::analyze(features,stop);
            }
            if(first.id&&!stop.stop_requested()){
                double origin=std::max(0.,at-40);
                Reader deckA(first,origin,stop);
                automix::Features f;
                while(!stop.stop_requested()&&f.bins.size()<64*f.hz){
                    auto n=deckA.pull(samples.data(),4096);
                    if(!n)break;
                    f.add(samples.data(),n);
                }
                auto map=f.analyze(stop);
                if(map.view.bpm){plan.periodA=map.period();plan.phaseA=origin+map.phase;}
            }
        }catch(...){}
        if(SUCCEEDED(init))MFShutdown();
        if(stop.stop_requested())return;
        post([this,source,plan,ending,stop]{
            if(stop.stop_requested()||closing)return;
            auto& state=welcome;state.preparing=false;
            auto release=[&]{if(ending&&!decks.engaged)audio->perform({});};
            SYSTEMTIME date{};GetLocalTime(&date);
            if(!state.trial&&(!midnight::newYearsDay(date)||!state.enabled||state.heard||stopAt||!available(source.id))){
                release();SetTimer(hwnd,yearTimer,1500,nullptr);return;
            }
            if(!playing||muted||volume<=0||decks.engaged||pulse.active()||together.room||mixState.compare||
               audio->generation!=state.generation||(active()&&midnight::recording(*active()))){
                release();
                if(state.trial){endWelcome();showToast(L"Playback changed. Try the remix again.");}
                else SetTimer(hwnd,yearTimer,1500,nullptr);
                return;
            }
            if(!plan.period){
                release();
                if(state.trial)endWelcome();
                else state.attempted=true;
                showToast(source.id?L"Could not find a usable New Year cue":L"Add ABBA’s Happy New Year to your local library");
                return;
            }
            if(!state.trial)state.attempted=true;
            state.announced=false;
            auto intro=std::make_shared<midnight::Plan>(plan);
            // Automatic queue promotion keeps its playback generation. A
            // manual skip/seek starts a new one and invalidates the cue.
            if(current!=state.anchor)intro->periodA=0;
            state.anchor=current;
            intro->generation=state.generation;
            auto mix=std::make_shared<DjMix>();
            mix->token=mixState.token;mix->celebration=intro;
            mix->revision=state.stamp=++decks.sequence;
            mix->second=source;mix->runB=true;mix->start=plan.from;
            audio->perform(mix);request();
            SetTimer(hwnd,yearTimer,100,nullptr);
        });
    });
}
#endif
}
