// SPDX-License-Identifier: GPL-3.0-only
#include "audio/mic.h"
#include "lan/voice.h"
#include <miniaudio.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <semaphore>
#include <source_location>
#include <thread>

using namespace std::chrono_literals;
using pm::Microphone;
using State=Microphone::State;
using Clock=std::chrono::steady_clock;
#define CHECK(expr) do{if(!(expr)){std::fprintf(stderr,"mic:%d: %s\n",__LINE__,#expr);std::abort();}}while(false)

namespace {
struct Gate {
    std::atomic<bool> block{};
    std::binary_semaphore entered{0},proceed{0};
    void visit(){
        if(!block.exchange(false))return;
        entered.release();
        CHECK(proceed.try_acquire_for(3s));
    }
    void arrived(){CHECK(entered.try_acquire_for(3s));}
};
Gate init,start,releaseDevice;
std::thread::id ui,owner;
ma_device_config config;
ma_device* device{};
std::wstring openedId;
std::atomic<int> opens{},starts{},closes{};
std::atomic<unsigned> delayMs{30};
std::atomic<bool> failOpen{},failStart{},stopDuringStart{},playbackOnly{};
void stopped(){
    ma_device_notification note{};
    note.pDevice=device;note.type=ma_device_notification_type_stopped;
    config.notificationCallback(&note);
}
void feed(float value){
    std::array<float,480> samples;
    samples.fill(value);
    config.dataCallback(device,nullptr,samples.data(),ma_uint32(samples.size()));
}
void eventually(auto ready,std::source_location call=std::source_location::current()){
    auto deadline=Clock::now()+3s;
    while(!ready()){
        if(Clock::now()>=deadline){
            std::fprintf(stderr,"mic:%u: timed out (opens=%d starts=%d closes=%d)\n",
                         call.line(),opens.load(),starts.load(),closes.load());
            std::abort();
        }
        std::this_thread::sleep_for(1ms);
    }
}
}

// Gate the blocking driver calls. Each gate is released by the same
// thread that operates the controls, so a synchronous call fails the test.
ma_device_config ma_device_config_init(ma_device_type type){
    CHECK(type==(playbackOnly?ma_device_type_playback:ma_device_type_capture));
    return {};
}
ma_result ma_device_init_ex(const ma_backend backends[],ma_uint32 count,const ma_context_config*,
                            const ma_device_config* cfg,ma_device* d){
    CHECK(std::this_thread::get_id()!=ui);
    CHECK(!device);
    CHECK(count==1&&backends[0]==ma_backend_wasapi);
    auto id=playbackOnly?cfg->playback.pDeviceID:cfg->capture.pDeviceID;
    CHECK(!(playbackOnly?cfg->capture.pDeviceID:cfg->playback.pDeviceID));
    CHECK(bool(cfg->wasapi.noAutoStreamRouting)==bool(id));
    openedId=id?id->wasapi:L"";
    CHECK(!id||!openedId.empty());
    owner=std::this_thread::get_id();
    ++opens;init.visit();
    if(failOpen.exchange(false))return MA_ERROR;
    config=*cfg;device=d;d->pUserData=cfg->pUserData;
    config.capture.pDeviceID=config.playback.pDeviceID=nullptr;
    if(playbackOnly){
        CHECK(cfg->playback.channels==2&&cfg->sampleRate==48000);
        d->wasapi.actualBufferSizeInFramesPlayback=48*delayMs;
        d->playback.internalSampleRate=48000;
    }
    return MA_SUCCESS;
}
ma_result ma_device_start(ma_device* d){
    CHECK(d==device&&std::this_thread::get_id()==owner);
    ++starts;start.visit();
    if(stopDuringStart.exchange(false))stopped();
    return failStart.exchange(false)?MA_ERROR:MA_SUCCESS;
}
void ma_device_uninit(ma_device* d){
    CHECK(d==device&&std::this_thread::get_id()==owner);
    releaseDevice.visit();
    stopped(); // A normal close also notifies the old device.
    device=nullptr;
    ++closes;
}

namespace {
constexpr auto micA=L"{0.0.1.00000000}.{01234567-89ab-cdef-0123-456789abcdef}";
constexpr auto micB=L"Mic B";
constexpr auto speakers=L"Music speakers";
constexpr auto phones=L"Voice headphones";

void captureRoutes(){
    playbackOnly=false;
    int initial=opens,started=starts;
    Microphone mic;
    mic.setDevice(micA);
    CHECK(mic.status().state==State::Off&&opens==initial);
    init.block=true;mic.enable(true);init.arrived();
    CHECK(openedId==micA);
    mic.setDevice(micB);
    init.proceed.release();eventually([&]{return mic.active();});
    CHECK(openedId==micB&&opens==initial+2&&starts==started+1);
    auto live=mic.status();
    mic.setDevice(micB);
    CHECK(mic.status()==live);
    feed(.5f);
    releaseDevice.block=true;mic.setDevice(micA);releaseDevice.arrived();
    CHECK(!mic.active()&&!mic.available());
    mic.setDevice({});
    releaseDevice.proceed.release();eventually([&]{return mic.active();});
    CHECK(openedId.empty()&&opens==initial+3&&!mic.available());

    failOpen=true;mic.setDevice(micA);eventually([&]{return mic.failed();});
    CHECK(openedId==micA&&opens==initial+4);
    mic.setDevice(micB);
    CHECK(!mic.status().enabled());
    mic.enable(true);eventually([&]{return mic.active();});
    CHECK(openedId==micB);
    stopped();eventually([&]{return mic.failed();});
    mic.enable(true);eventually([&]{return mic.active();});
    CHECK(openedId==micB&&opens==initial+6);
    // Neither a partial ID nor a default device may reach the driver.
    mic.setDevice(std::wstring(std::size(ma_device_id{}.wasapi),L'x'));
    eventually([&]{return mic.failed();});
    mic.setDevice(std::wstring(L"Mic\0x",5));mic.enable(true);
    eventually([&]{return mic.failed();});
    CHECK(opens==initial+6);
}

void roomRoutes(){
    using namespace pm::lan;
    AudioPipe input,output;
    VoiceIO pipes{&input,&output};
    CHECK(pipes.musicId.empty()&&pipes.voiceId.empty()&&pipes.micId.empty());
    int initial=opens;
    std::array<float,960> pcm;
    pcm.fill(.5f);
    {
        VoiceChat voice(pipes);
        voice.setDevices(phones,micA);
        CHECK(voice.enable(true)&&voice.monitor(true));
        CHECK(input.push(pcm.data(),480)&&!voice.capture(100,0).opus.empty());
        voice.pump();
        CHECK(output.available()==480&&opens==initial);
        output.clear();
    }
    {
        VoiceChat voice({nullptr,&output,speakers,phones,micA});
        voice.setBoost({12,0});
        CHECK(!voice.enabled()&&!voice.monitoring()&&opens==initial);
        CHECK(voice.enable(true));eventually([&]{return voice.enabled();});
        CHECK(openedId==micA&&voice.monitor(true));
        feed(.005f);CHECK(!voice.capture(100,0).opus.empty());
        CHECK(std::abs(voice.micPeak()-.0199f)<.0001f);
        releaseDevice.block=true;voice.setDevices(phones,micB);releaseDevice.arrived();
        CHECK(voice.state()==State::Starting&&voice.capture(110,0).opus.empty());
        releaseDevice.proceed.release();eventually([&]{return voice.enabled();});
        CHECK(openedId==micB&&voice.monitoring()&&voice.micPeak()==0);
        voice.pump();CHECK(output.available()==0);
        CHECK(voice.enable(false));voice.setDevices({},micA);
        CHECK(voice.state()==State::Off);
    }
    CHECK(opens==initial+2);

    playbackOnly=true;
    {
        VoiceChat voice({&input,nullptr,speakers,phones,micA});
        CHECK(voice.enable(true)&&input.push(pcm.data(),480));
        auto packet=voice.capture(120,0);
        CHECK(opens==initial+2&&voice.receive(2,packet.opus,0));
        eventually([&]{return voice.outputMs()==30;});
        CHECK(openedId==phones&&config.periods==2);
        CHECK(voice.monitor(true)&&input.push(pcm.data(),480));
        CHECK(!voice.capture(130,0).opus.empty());
        releaseDevice.block=true;voice.setDevices(L"Headset B",micB);releaseDevice.arrived();
        CHECK(voice.monitoring()&&voice.receive(2,packet.opus,0));
        config.dataCallback(device,pcm.data(),nullptr,480);
        CHECK(std::ranges::all_of(pcm,[](float f){return f==0;}));
        voice.setDevices({},micA);delayMs=40;
        releaseDevice.proceed.release();eventually([&]{return voice.outputMs()==40;});
        CHECK(openedId.empty()&&opens==initial+4);
    }
    {
        RoomOutput music(RoomOutput::Kind::Music,[](float*,unsigned){});
        music.setDevice(speakers);
        init.block=true;CHECK(music.start());init.arrived();
        CHECK(openedId==speakers);
        music.setDevice(L"Speakers B");init.proceed.release();
        eventually([&]{return music.outputMs()==40;});
        CHECK(openedId==L"Speakers B"&&config.periods==3&&config.noFixedSizedCallback);
        start.block=true;delayMs=45;music.setDevice(L"Speakers C");start.arrived();
        failOpen=true;music.setDevice(L"Unavailable");start.proceed.release();
        eventually([&]{return !music.start();});
        CHECK(openedId==L"Unavailable"&&music.outputMs()==40);
        delayMs=50;music.setDevice({});
        eventually([&]{return music.outputMs()==50;});
        CHECK(openedId.empty()&&opens==initial+9);
        // The same WASAPI handle can follow a different default endpoint.
        // Its new buffer and sample rate must reach karaoke's room clock.
        device->wasapi.actualBufferSizeInFramesPlayback=3528;
        device->playback.internalSampleRate=44100;
        ma_device_notification note{};
        note.pDevice=device;note.type=ma_device_notification_type_rerouted;
        config.notificationCallback(&note);
        CHECK(music.outputMs()==80&&opens==initial+9);
    }
}
}

int main(){
    ui=std::this_thread::get_id();
    std::atomic<Microphone::Status> last{};
    std::atomic<unsigned> activated{};
    Microphone mic([&](auto s){
        CHECK(std::this_thread::get_id()!=ui);
        if(s.state==State::Live)++activated;
        last=s;
    });
    auto settled=[&](State state,std::source_location call=std::source_location::current()){
        eventually([&]{return mic.status().state==state&&last.load()==mic.status();},call);
    };
    mic.enable(false);
    CHECK(opens==0&&!mic.active()&&!mic.failed());
    init.block=true;mic.enable(true);init.arrived();
    CHECK(mic.status().enabled()&&!mic.active());
    mic.enable(false);
    CHECK(!mic.status().enabled());
    init.proceed.release();
    eventually([]{return closes==1;});
    CHECK(starts==0&&activated==0&&!mic.failed());

    start.block=true;mic.enable(true);start.arrived();
    mic.enable(false);mic.enable(true);
    start.proceed.release();
    settled(State::Live);
    CHECK(opens==3&&starts==2&&closes==2&&activated==1);
    feed(.5f);
    CHECK(mic.available()==480);
    std::array<float,960> mix{};
    mic.mix(mix.data(),480,1);
    CHECK(mix.back()>.4f);
    // Karaoke's local-only monitor can also amplify a weak Remix mic.
    feed(.01f);mix.fill(0);mic.mix(mix.data(),480,2);
    CHECK(std::abs(mix.back()-.02f)<.0001f);
    // Output can be paused for much longer than the capture ring holds.
    // A packet reader waiting on available() must be able to resume on
    // fresh audio without first mixing the stale backlog.
    for(int i=0;i<9;++i)feed(.75f);
    CHECK(mic.available()==0);
    feed(-.5f);CHECK(mic.available()==480);
    mix.fill(0);mic.mix(mix.data(),480,1);
    CHECK(mix.back()<-.4f&&std::ranges::all_of(mix,[](float f){return f<=0;}));
    feed(.75f);

    releaseDevice.block=true;
    auto before=Clock::now();
    mic.enable(false);
    auto disable=Clock::now()-before;
    releaseDevice.arrived();
    CHECK(!mic.active()&&!mic.available());
    mix.fill(0);feed(.5f);mic.mix(mix.data(),480,1);
    CHECK(std::ranges::all_of(mix,[](float f){return f==0;}));
    before=Clock::now();
    for(int i=0;i<1000;++i){mic.enable(true);mic.enable(false);}
    mic.enable(true);
    auto burst=Clock::now()-before;
    CHECK(opens==3&&mic.status().state==State::Starting);
    releaseDevice.proceed.release();settled(State::Live);
    CHECK(opens==4&&activated==2&&mic.available()==0);
    mix.fill(0);mic.mix(mix.data(),480,1);
    CHECK(std::ranges::all_of(mix,[](float f){return f==0;}));
    stopped();settled(State::Failed);
    eventually([]{return closes==4;});
    CHECK(!mic.status().enabled());

    failOpen=true;mic.enable(true);settled(State::Failed);
    CHECK(opens==5&&closes==4);
    failStart=true;mic.enable(true);settled(State::Failed);
    eventually([]{return closes==5;});
    stopDuringStart=true;mic.enable(true);settled(State::Failed);
    eventually([]{return closes==6;});
    CHECK(activated==2);
    mic.enable(true);settled(State::Live);
    mic.close();mic.close();mic.enable(true);
    CHECK(!mic.active()&&closes==7&&opens==8&&activated==3);
    // A pending room microphone must not send speech or enable monitoring.
    // Simulate both cancellation and rapid reopen with a stalled driver.
    {
        pm::lan::AudioPipe output;
        pm::lan::VoiceChat voice({nullptr,&output});
        init.block=true;
        CHECK(voice.enable(true));init.arrived();
        CHECK(voice.state()==State::Starting&&!voice.enabled()&&!voice.monitor(true));
        CHECK(voice.capture(100,0).opus.empty());
        CHECK(voice.enable(false)&&voice.state()==State::Off);
        init.proceed.release();
        eventually([]{return closes==8;});
        CHECK(voice.enable(true));eventually([&]{return voice.enabled();});
        feed(.5f);CHECK(!voice.capture(200,0).opus.empty());
        feed(.25f);
        releaseDevice.block=true;
        CHECK(voice.enable(false));releaseDevice.arrived();
        CHECK(!voice.monitoring()&&voice.capture(210,0).opus.empty());
        CHECK(voice.enable(true)&&voice.state()==State::Starting);
        releaseDevice.proceed.release();eventually([&]{return voice.enabled();});
        CHECK(voice.capture(220,0).opus.empty());
        feed(.5f);CHECK(!voice.capture(230,0).opus.empty());
        stopped();eventually([&]{return voice.state()==State::Failed;});
        CHECK(!voice.enabled()&&!voice.monitor(true));
        CHECK(voice.enable(false));
    }
    CHECK(closes==10&&opens==11);

    // Starting the return audio must never block the room worker. Keep
    // encoding and muting through a gated output start and a device loss.
    playbackOnly=true;
    {
        pm::lan::AudioPipe input;
        pm::lan::VoiceChat voice({&input,nullptr});
        CHECK(voice.enable(true)&&voice.monitor(true,.25f));
        auto sendVoice=[&]{
            std::array<float,960> stereo;
            stereo.fill(.5f);
            CHECK(input.push(stereo.data(),480));
            CHECK(!voice.capture(300,0).opus.empty());
        };
        init.block=true;sendVoice();init.arrived();
        CHECK(voice.monitor(false)&&voice.enabled());
        sendVoice();
        init.proceed.release();
        eventually([&]{return voice.outputMs()==30;});
        config.dataCallback(device,mix.data(),nullptr,480);
        CHECK(std::ranges::all_of(mix,[](float f){return f==0;}));
        CHECK(voice.monitor(true,.25f));
        sendVoice();
        config.dataCallback(device,mix.data(),nullptr,480);
        CHECK(std::ranges::any_of(mix,[](float f){return f==.125f;}));
        releaseDevice.block=true;
        stopped();releaseDevice.arrived();
        sendVoice();
        CHECK(voice.enable(false)&&!voice.monitoring());
        releaseDevice.proceed.release();
        eventually([]{return closes==11;});
        CHECK(voice.enable(true)&&voice.monitor(true));
        eventually([&]{sendVoice();return opens==13;});
    }
    CHECK(closes==12&&opens==13);
    captureRoutes();
    roomRoutes();
    std::puts("Voice output remained independent during a blocked open, loss and recovery.");
    std::printf("Disable %.3f ms, 2001 requests during blocked teardown %.3f ms, one reopen\n",
                std::chrono::duration<double,std::milli>(disable).count(),
                std::chrono::duration<double,std::milli>(burst).count());
}
