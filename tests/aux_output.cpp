// SPDX-License-Identifier: GPL-3.0-only
// Drive the real decoder and the two playback callbacks without audio hardware.
#include "audio/aux_output.h"
#include "audio/decoder.h"
#include "audio/read_cancellation.h"
#include "audio/console.h"
#include "audio/dsp.h"
#include <miniaudio.h>
#include <cstdio>
#include <cstdlib>
#include <semaphore>
#include <source_location>

using namespace pm;
using namespace std::chrono_literals;
#define CHECK(expr) do{if(!(expr)){std::fprintf(stderr,"output:%d: %s\n",__LINE__,#expr);std::exit(1);}}while(false)

namespace {
constexpr auto speakers=L"{0.0.0.00000000}.{01234567-89ab-cdef-0123-456789abcdef}";
constexpr auto headphones=L"Headphones";
constexpr unsigned frames=480;
using Pcm=std::array<float,2*frames>;
struct Device {
    ma_device* handle{};
    std::atomic<unsigned> opens{},starts{},closes{};
    std::atomic<bool> running{};
    Pcm render(){
        CHECK(running);
        Pcm data{};
        handle->onData(handle,data.data(),nullptr,frames);
        return data;
    }
    void notifyStopped(){
        ma_device_notification note{};
        note.pDevice=handle;note.type=ma_device_notification_type_stopped;
        handle->onNotification(&note);
    }
} master,aux;
Device& endpoint(const ma_device* device){
    CHECK(device==master.handle||device==aux.handle);
    return device==master.handle?master:aux;
}
std::thread::id ui;
std::binary_semaphore opening{0},resumeOpen{0};
std::atomic<bool> failAux{};
void eventually(auto ready,std::source_location site=std::source_location::current()){
    auto until=now()+6;
    while(!ready()){
        if(now()>=until){
            std::fprintf(stderr,"output:%u: timeout, main starts %u running %d, aux starts %u running %d\n",
                site.line(),master.starts.load(),int(master.running.load()),aux.starts.load(),int(aux.running.load()));
            std::exit(1);
        }
        Sleep(2);
    }
}
void readerCancelChecks(){
    std::stop_source warmup,analysis;
    std::binary_semaphore blocked{0},resume{0},second{0};
    ReadCancellation first(warmup.get_token()),other(analysis.get_token());
    std::stop_callback slow(first.token(),[&]{
        CHECK(std::this_thread::get_id()!=ui);
        blocked.release();
        CHECK(resume.try_acquire_for(6s));
    });
    std::stop_callback fast(other.token(),[&]{
        CHECK(std::this_thread::get_id()!=ui);
        second.release();
    });
    CHECK(warmup.request_stop()&&blocked.try_acquire_for(4s));
    CHECK(analysis.request_stop()&&second.try_acquire_for(4s));
    resume.release();
    // A reader may finish before, after or concurrently with Submit.
    // Destruction must unregister and drain only its own callback.
    for(int i=0;i<300;++i){
        std::stop_source parent;
        std::stop_token child;
        if(i%3==0)parent.request_stop();
        {
            ReadCancellation reader(parent.get_token());
            child=reader.token();
            if(i%3==1)parent.request_stop();
        }
        parent.request_stop();
        CHECK(child.stop_requested()==(i%3!=2));
    }
}
void cancelChecks(const Source& local){
    for(bool replace:{true,false}){
        std::binary_semaphore reading{0},stopping{0},resume{0},finished{0};
        std::atomic<bool> onUi{};
        std::atomic<int> obsolete{};
        Audio player(nullptr);
        Source stalled{81,{},0,[&](std::stop_token stop)->StreamLease{
            std::stop_callback callback(stop,[&]{
                onUi=std::this_thread::get_id()==ui;
                stopping.release();
                if(!onUi)CHECK(resume.try_acquire_for(4s));
                finished.release();
            });
            reading.release();
            CHECK(finished.try_acquire_for(8s));
            throw MediaError{E_ABORT};
        }};
        Source superseded{82,{},0,[&](std::stop_token)->StreamLease{
            ++obsolete;
            throw MediaError{E_ABORT};
        }};
        player.prime(stalled,0);
        CHECK(reading.try_acquire_for(4s));
        auto start=now();
        if(replace)player.prime(local,7);
        else player.stop();
        auto elapsed=now()-start;
        CHECK(stopping.try_acquire_for(4s));
        CHECK(!onUi);
        CHECK(player.current==(replace?local.id:0)&&!player.playing);
        // The old reader cannot unwind yet. UI work, including commands
        // taking the audio mutex, must still complete and coalesce.
        start=now();
        for(int i=0;i<2000;++i)player.prime(superseded,0);
        player.update({});player.setNext(82,local);
        player.stop();player.prime(local,3);
        auto burst=now()-start;
        CHECK(!obsolete&&player.current==local.id&&player.position==3&&!player.playing);
        resume.release();
        eventually([&]{return player.duration>0;});
        CHECK(!obsolete&&SUCCEEDED(player.error)&&!master.opens&&!aux.opens);
        printf("%s %.3f ms, 2000 seeks during blocked cancellation %.3f ms, no obsolete opens\n",
            replace?"Replace":"Stop",elapsed*1000,burst*1000);
    }
    // Reuse one player across generations, then shut it down with both
    // the main reader and a blocked next-track opener still attached.
    std::binary_semaphore opened{0},cancelled{0};
    std::atomic<int> calls{};
    Audio player(nullptr);
    Source waiting{83,{},0,[&](std::stop_token stop)->StreamLease{
        std::stop_callback hook(stop,[&]{
            CHECK(std::this_thread::get_id()!=ui);
            CHECK(player.failureReason().empty()); // re-enters the audio lock
            ++calls;
            cancelled.release();
        });
        opened.release();
        CHECK(cancelled.try_acquire_for(5s));
        throw MediaError{E_ABORT};
    }};
    for(int pass=0;pass<10;++pass){
        player.prime(waiting,0);
        CHECK(opened.try_acquire_for(4s));
    }
    player.prime(local,0);
    eventually([&]{return player.duration>0;});
    CHECK(calls==10);
    player.load(local,waiting,std::max(0.,player.duration.load()-1),false);
    CHECK(opened.try_acquire_for(4s));
    player.close();player.close();
    CHECK(calls==11&&SUCCEEDED(player.error)&&!master.opens&&!aux.opens);
}
void fifoChecks(){
    AuxOutput fifo;
    Pcm source{},out{};
    for(unsigned i=0;i<source.size();++i)source[i]=float(i+1);
    for(int i=0;i<20;++i){
        fifo.push({1,false},source.data(),frames);
        fifo.read(1,out.data(),137);
        fifo.read(1,out.data()+274,frames-137);
        CHECK(out==source);
    }
    // A writer still finishing the old route must not leak into the new one.
    fifo.push({1,false},source.data(),frames);
    fifo.push({2,true},source.data(),100);
    fifo.read(2,out.data(),frames);
    for(unsigned i=0;i<frames;++i){
        CHECK(out[2*i]==out[2*i+1]);
        CHECK(out[2*i]==(i<100?source[i]:0.f));
    }
    for(int i=0;i<9;++i)fifo.push({3,false},source.data(),frames);
    fifo.read(3,out.data(),frames);CHECK(out==Pcm{});
    fifo.push({3,false},source.data(),frames);
    fifo.read(3,out.data(),frames);CHECK(out==source);
}
}

ma_device_config ma_device_config_init(ma_device_type type){
    CHECK(type==ma_device_type_playback);
    return {};
}
ma_result ma_device_init_ex(const ma_backend backends[],ma_uint32 count,const ma_context_config*,
                            const ma_device_config* config,ma_device* device){
    CHECK(std::this_thread::get_id()!=ui&&count==1&&backends[0]==ma_backend_wasapi);
    CHECK(config->playback.channels==2&&config->sampleRate==Audio::rate&&!config->capture.pDeviceID);
    auto id=config->playback.pDeviceID;
    CHECK(bool(id)==bool(config->wasapi.noAutoStreamRouting));
    View name=id?id->wasapi:L"";
    if(name==L"Blocked"){
        opening.release();CHECK(resumeOpen.try_acquire_for(4s));
        return MA_ERROR;
    }
    CHECK(!id||name==speakers||name==headphones);
    auto& target=name==headphones?aux:master;
    CHECK(!target.handle);
    if(name==headphones&&failAux.exchange(false))return MA_ERROR;
    device->onData=config->dataCallback;
    device->onNotification=config->notificationCallback;
    device->pUserData=config->pUserData;
    device->wasapi.actualBufferSizeInFramesPlayback=3*frames;
    device->playback.internalSampleRate=Audio::rate;
    target.handle=device;++target.opens;
    return MA_SUCCESS;
}
ma_result ma_device_start(ma_device* device){
    auto& target=endpoint(device);
    target.running=true;++target.starts;
    return MA_SUCCESS;
}
ma_device_state ma_device_get_state(const ma_device* device){
    return endpoint(device).running?ma_device_state_started:ma_device_state_stopped;
}
ma_result ma_device_stop(ma_device* device){
    auto& target=endpoint(device);
    target.running=false;target.notifyStopped();
    return MA_SUCCESS;
}
void ma_device_uninit(ma_device* device){
    auto& target=endpoint(device);
    ma_device_stop(device);target.handle=nullptr;++target.closes;
}

int main(){
    ui=std::this_thread::get_id();
    readerCancelChecks();
    fifoChecks();
    Audio audio(nullptr);
    audio.volume=.5f;audio.broadcast.active=true;
    Source song{7,(exeDir()/L"test-signals-beats"/L"karaoke.wav").wstring()};
    song.remix={7,1};
    cancelChecks(song);
#if YADA_FULL
    DjMix desk;desk.token=1;desk.split=true;desk.side[0].cue=true;
    desk.side[0].strip.level=50;desk.blend=50;desk.phones=50;
    audio.perform(std::make_shared<DjMix>(desk));
    audio.setOutputs({},headphones,true);
    audio.prime(song,0);
    eventually([&]{return audio.duration>0;});
    CHECK(!master.opens&&!aux.opens&&!audio.auxFailed);
    audio.pause(false);
    eventually([]{return aux.running.load();});
    auto generation=audio.generation.load();
    auto local=master.render(),cue=aux.render();
    Pcm room{};
    CHECK(audio.broadcast.read(room.data(),frames)==frames&&!audio.broadcast.available());
    float width=0,peak=0;
    for(unsigned i=PeakLimiter::delay;i<frames;++i){
        auto j=2*(i-PeakLimiter::delay);
        CHECK(local[2*i]==room[j]*.5f&&local[2*i+1]==room[j+1]*.5f);
        // Half-open strip, 50% pre-fader / master blend, 50% phones.
        CHECK(cue[2*i]==cue[2*i+1]&&std::abs(cue[2*i]-.375f*(room[j]+room[j+1]))<1.e-6f);
        width+=std::abs(local[2*i]-local[2*i+1]);peak=std::max(peak,std::abs(cue[2*i]));
    }
    CHECK(width>1&&peak>.01f);
    master.render(); // Leave old cue samples queued.
    audio.setOutputs({},headphones,false);
    eventually([]{return aux.starts==2;});
    CHECK(master.starts==1);
    local=master.render();CHECK(aux.render()==local);

    // A blocked driver open cannot hold the UI or the main callback.
    audio.setOutputs({},L"Blocked",true);
    CHECK(opening.try_acquire_for(4s));
    for(int i=0;i<3;++i)master.render();
    auto before=audio.frames.load();
    audio.setOutputs(speakers,{},false);
    resumeOpen.release();
    eventually([]{return master.starts==2;});
    CHECK(audio.generation==generation&&!audio.auxFailed&&!aux.running);
    audio.broadcast.clear();
    local=master.render();
    CHECK(std::abs(audio.position-double(before)/Audio::rate)<1.e-6);
    CHECK(audio.broadcast.read(room.data(),frames)==frames);
    for(unsigned i=PeakLimiter::delay;i<frames;++i){
        auto j=2*(i-PeakLimiter::delay);
        CHECK(std::abs(local[2*i+1]-.25f*(room[j]+room[j+1]))<1.e-6f);
    }
    audio.setOutputs(speakers,headphones,true);
    eventually([]{return aux.starts==3;});
    failAux=true;aux.notifyStopped();
    eventually([&]{return audio.auxFailed.load();});
    master.render();
    eventually([&]{return aux.running&&!audio.auxFailed;});
    CHECK(master.starts==2&&audio.generation==generation&&audio.playing);
    // A missing pin reserves cue, whereas turning the second output off
    // above restores the split. The room always receives the unsplit mix.
    audio.setOutputs(speakers,{},true);
    eventually([]{return !aux.running;});
    audio.broadcast.clear();
    local=master.render();
    CHECK(!audio.auxFailed&&audio.broadcast.read(room.data(),frames)==frames);
    for(unsigned i=PeakLimiter::delay;i<frames;++i){
        auto j=2*(i-PeakLimiter::delay);
        CHECK(local[2*i]==room[j]*.5f&&local[2*i+1]==room[j+1]*.5f);
    }
    master.running=false; // No stop notification from the failed driver.
    eventually([]{return master.starts==3;});
    CHECK(audio.playing&&audio.generation==generation);
    audio.setOutputs(speakers,Str(100,L'x'),true);
    eventually([&]{return audio.auxFailed.load();});
    audio.setOutputs(speakers,{},false);CHECK(!audio.auxFailed);
    audio.pause(true);
    eventually([]{return !master.running;});

    // A closed channel fader and an unchecked split switch still allow
    // headphone preview. Neither the master nor the room may hear it.
    desk.split=false;desk.side[0].strip.level=0;desk.blend=0;
    audio.perform(std::make_shared<DjMix>(desk));
    audio.setOutputs(speakers,headphones,true);
    audio.broadcast.clear();
    audio.load(song);
    eventually([]{return aux.running.load();});
    CHECK(master.render()==Pcm{});
    CHECK(aux.render()!=Pcm{});
    CHECK(audio.broadcast.read(room.data(),frames)==frames&&room==Pcm{});
#else
    audio.setOutputs({},headphones,false);
    audio.prime(song,0);
    eventually([&]{return audio.duration>0;});
    CHECK(!master.opens&&!aux.opens&&!audio.auxFailed);
    audio.pause(false);
    eventually([]{return aux.running.load();});
    auto local=master.render();
    CHECK(local!=Pcm{}&&aux.render()==local);
    Pcm room{};
    CHECK(audio.broadcast.read(room.data(),frames)==frames&&room!=Pcm{});
    audio.setOutputs(speakers,{},false);
    eventually([]{return !aux.running;});
#endif
    audio.close();
    CHECK(master.closes==master.opens&&aux.closes==aux.opens);
}
