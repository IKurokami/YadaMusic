// SPDX-License-Identifier: GPL-3.0-only
#include "lan/voice.h"
#include "lan/voice_cadence.h"
#include <miniaudio.h>
#include <opus.h>
#include <mutex>
#include <thread>

namespace pm::lan {
namespace {
constexpr unsigned rate=48000,frames=rate*timing::voiceFrame/1000;
#ifndef YADA_LISTEN_ONLY
// Zero lookahead for live monitoring. Catch peaks immediately, then ease
// back over 80 ms instead of clipping each loud syllable at full scale.
struct VoiceLimiter {
    float level=1;
    float apply(float sample,float ceiling)noexcept{
        float peak=std::abs(sample);
        level+=std::max(1.e-7f,(1-level)/(rate*.080f));
        level=std::min(level,peak>ceiling?ceiling/peak:1.f);
        return sample*level;
    }
};
struct Block {double due{};unsigned session{},count{};float pcm[frames+VoiceCadence::step];};
// A separate single-writer ring per speaker keeps simultaneous voices on
// the same timeline. The audio callback never locks or calls a codec.
struct Stream {
    static constexpr unsigned capacity=timing::maxAudience/timing::voiceFrame+16;
    Block ring[capacity];
    std::atomic<uint64_t> head{},tail{},discard{};
    unsigned offset{}; // output thread
    unsigned member{}; // network thread
    float mixGain=1;
    VoiceCadence cadence;
    unsigned lastSession{};
    std::unique_ptr<OpusDecoder,decltype(&opus_decoder_destroy)> decoder{nullptr,opus_decoder_destroy};

    void clear(){
        discard.store(head.load(std::memory_order_relaxed),std::memory_order_release);
        member=0;cadence={};
        if(decoder)opus_decoder_ctl(decoder.get(),OPUS_RESET_STATE);
    }
    void push(const float* data,unsigned wait,unsigned session=0,bool aligned=false){
        auto h=head.load(std::memory_order_relaxed);
        if(h-tail.load(std::memory_order_acquire)>=capacity)return;
        auto& b=ring[h%capacity];
        if(session!=lastSession){cadence={};lastSession=session;}
        b.session=session;
        b.count=cadence.prepare(data,b.pcm,now()+wait*.001,aligned,b.due);
        head.store(h+1,std::memory_order_release);
    }
    bool add(float* out,unsigned count,double time,unsigned session=0){
        auto r=tail.load(std::memory_order_relaxed);
        auto first=discard.load(std::memory_order_acquire);
        auto w=head.load(std::memory_order_acquire);
        if(r<first){r=first;offset=0;}
        bool heard=false;
        unsigned pos=0;
        while(r<w&&pos<count){
            auto& b=ring[r%capacity];
            if(b.session!=session||b.due<time-.065){++r;offset=0;continue;}
            if(!offset&&b.due>time+double(pos)/rate){
                pos=unsigned(std::lround((b.due-time)*rate));
                if(pos>=count)break;
            }
            auto n=std::min(b.count-offset,count-pos);
            for(unsigned i=0;i<n;++i)out[2*(pos+i)]+=b.pcm[offset+i];
            heard=true;pos+=n;offset+=n;
            if(offset==b.count){offset=0;++r;}
        }
        tail.store(r,std::memory_order_release);
        return heard;
    }
};
#endif
}
// Only the render thread can turn Pending into Opening, after the old
// callbacks have drained. A late start or stop cannot consume a new route.
struct RoomOutput::Impl {
    Kind kind;
    Mix mix;
    ma_device device{};
    enum class Output { Idle,Pending,Opening,Live,Closed };
    std::atomic<Output> outputState{};
    std::atomic<unsigned> outputDelay;
    std::mutex selection;
    std::wstring deviceId;
    std::thread outputThread;
    double retryAt{};
    bool open{};
    Impl(Kind source,Mix callback):kind(source),mix(std::move(callback)),outputDelay(source==Kind::Music?30u:20u){}
    void close(){
        outputState=Output::Closed;
        outputState.notify_one();
        if(outputThread.joinable())outputThread.join();
    }
    void request(){
        outputState=Output::Pending;
        outputState.notify_one();
    }
    // Opening or restoring a WASAPI endpoint can take much longer than
    // an Opus frame. Keep the room clock, capture and relay off that path.
    bool start(){
        if(outputState.load()!=Output::Idle)return true;
        std::scoped_lock guard(selection);
        if(outputState.load()!=Output::Idle)return true;
        if(now()<retryAt)return false;
        if(!outputThread.joinable()){
            try{outputThread=std::thread(&Impl::render,this);}
            catch(const std::system_error&){retryAt=now()+2.;return false;}
        }
        request();
        return true;
    }
    void reportDelay()noexcept{
        auto hz=device.playback.internalSampleRate;
        if(hz)outputDelay=unsigned(std::lround(1000.*device.wasapi.actualBufferSizeInFramesPlayback/hz));
    }
    void stopped()noexcept{
        auto state=outputState.load();
        while(state==Output::Live||state==Output::Opening){
            if(outputState.compare_exchange_strong(state,Output::Idle)){
                outputState.notify_one();
                return;
            }
        }
    }
    void render(){
        auto apartment=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
        for(;;){
            auto state=outputState.load();
            if(open&&state!=Output::Live){
                ma_device_uninit(&device);
                open=false;
            }
            if(state==Output::Closed)break;
            if(state==Output::Pending){
                bool started=startOutput();
                std::scoped_lock guard(selection);
                state=Output::Opening;
                if(outputState.compare_exchange_strong(state,started?Output::Live:Output::Idle)){
                    if(started)reportDelay();
                    else retryAt=now()+2.;
                }
                continue;
            }
            outputState.wait(state);
        }
        if(SUCCEEDED(apartment))CoUninitialize();
    }
    bool startOutput(){
        auto cfg=ma_device_config_init(ma_device_type_playback);
        ma_device_id selected{};
        {
            std::scoped_lock guard(selection);
            auto pending=Output::Pending;
            if(!outputState.compare_exchange_strong(pending,Output::Opening))return false;
            if(!deviceId.empty()){
                if(deviceId.size()>=std::size(selected.wasapi)||deviceId.contains(L'\0'))return false;
                std::copy(deviceId.begin(),deviceId.end(),selected.wasapi);
                cfg.playback.pDeviceID=&selected;
                cfg.wasapi.noAutoStreamRouting=MA_TRUE;
            }
        }
        cfg.playback.format=ma_format_f32;cfg.playback.channels=2;
        cfg.sampleRate=rate;cfg.periodSizeInMilliseconds=10;
        cfg.periods=kind==Kind::Music?3:2;
        if(kind==Kind::Music)cfg.noFixedSizedCallback=MA_TRUE;
        cfg.wasapi.usage=ma_wasapi_usage_pro_audio;cfg.pUserData=this;
        cfg.dataCallback=[](ma_device* d,void* out,const void*,ma_uint32 n){
            auto& p=*static_cast<Impl*>(d->pUserData);
            auto state=p.outputState.load();
            if(state==Output::Live||state==Output::Opening)p.mix(static_cast<float*>(out),n);
            else std::fill_n(static_cast<float*>(out),2*n,0.f);
        };
        cfg.notificationCallback=[](const ma_device_notification* note){
            auto& p=*static_cast<Impl*>(note->pDevice->pUserData);
            if(note->type==ma_device_notification_type_stopped)p.stopped();
            // Windows can migrate the default device without a new start.
            else if(note->type==ma_device_notification_type_rerouted&&p.outputState==Output::Live)
                p.reportDelay();
        };
        const ma_backend backends[]{ma_backend_wasapi};
        open=ma_device_init_ex(backends,1,nullptr,&cfg,&device)==MA_SUCCESS;
        return open&&outputState.load()==Output::Opening&&ma_device_start(&device)==MA_SUCCESS;
    }
};

RoomOutput::RoomOutput(Kind kind,Mix mix):impl(std::make_unique<Impl>(kind,std::move(mix))){}
RoomOutput::~RoomOutput(){impl->close();}
void RoomOutput::setDevice(std::wstring id){
    auto& p=*impl;
    std::scoped_lock guard(p.selection);
    if(id==p.deviceId)return;
    p.deviceId=std::move(id);
    p.retryAt=0;
    if(p.outputThread.joinable())p.request();
}
bool RoomOutput::start(){return impl->start();}
unsigned RoomOutput::outputMs()const{return impl->outputDelay;}

#ifndef YADA_LISTEN_ONLY
struct VoiceChat::Impl {
    VoiceIO io;
    Microphone mic;
    std::atomic<bool> sending{};
    // Odd values enable this monitor session. A rapid mute/unmute must
    // discard old self audio even when no output callback ran in between.
    std::atomic<unsigned> monitorSession{};
    std::atomic<float> level{1},monitorGain{1};
    std::atomic<float> micGain{1},othersGain{1},peak{};
    VoiceLimiter inputLimiter,outputLimiter;
    float lastMic=1; // room worker
    float lastOthers=1,lastMonitor=1; // render thread
    unsigned lastSession{};
    std::mutex inputMutex;
    std::shared_ptr<OpusEncoder> encoder;
    bool freshInput{}; // guarded by inputMutex
    unsigned encoderGeneration{}; // room worker only
    std::unique_ptr<Stream[]> tracks;
    double lastPump{};
    RoomOutput speaker{RoomOutput::Kind::Voice,[this](float* out,unsigned n){mix(out,n,now());}};
    explicit Impl(VoiceIO endpoints):io(std::move(endpoints)){
        if(!io.input)mic.setDevice(std::move(io.micId));
        if(!io.output)speaker.setDevice(std::move(io.voiceId));
    }
    bool output(){
        if(!tracks)tracks=std::make_unique<Stream[]>(maxPeople);
        return io.output||speaker.start();
    }
    bool mix(float* out,unsigned count,double time)noexcept{
        std::fill_n(out,2*count,0.f);
        if(!count)return false;
        // Use the two output channels as scratch for self and remote mono
        // until their independent gains have been applied.
        auto session=monitorSession.load();
        bool any=tracks[0].add(out,count,time,session);
        for(unsigned i=1;i<maxPeople;++i)any|=tracks[i].add(out+1,count,time);
        auto self=monitorGain.load(std::memory_order_relaxed);
        auto others=othersGain.load(std::memory_order_relaxed);
        auto master=level.load(std::memory_order_relaxed);
        if(lastSession!=session||!self)lastMonitor=self;
        lastSession=session;
        if(any)for(unsigned i=0;i<count;++i){
            float f=float(i+1)/count;
            float sample=out[2*i]*std::lerp(lastMonitor,self,f)+out[2*i+1]*std::lerp(lastOthers,others,f);
            out[2*i]=out[2*i+1]=outputLimiter.apply(sample,1.f)*master;
        }
        else outputLimiter={};
        lastMonitor=self;lastOthers=others;
        return any;
    }
};

VoiceChat::VoiceChat(VoiceIO io):impl(std::make_unique<Impl>(std::move(io))){}
VoiceChat::~VoiceChat()=default;
void VoiceChat::setDevices(std::wstring voiceId,std::wstring micId){
    auto& v=*impl;
    if(!v.io.output)v.speaker.setDevice(std::move(voiceId));
    if(!v.io.input){
        std::scoped_lock lock(v.inputMutex);
        auto generation=v.mic.status().generation;
        v.mic.setDevice(std::move(micId));
        if(generation!=v.mic.status().generation){
            v.monitorSession+=2;
            v.freshInput=true;v.peak=0;
        }
    }
}
bool VoiceChat::enable(bool on){
    auto& v=*impl;
    if(!on){
        v.sending=false;monitor(false);
        v.peak=0;
        if(!v.io.input)v.mic.enable(false);
        return true;
    }
    if(enabled()||state()==Microphone::State::Starting)return true;
    auto encoder=std::shared_ptr<OpusEncoder>(
        opus_encoder_create(rate,1,OPUS_APPLICATION_RESTRICTED_LOWDELAY,nullptr),opus_encoder_destroy);
    if(!encoder||opus_encoder_ctl(encoder.get(),OPUS_SET_BITRATE(64000))<0)return false;
    if(!v.io.input){
        v.mic.enable(true);
        if(!v.mic.status().enabled())return false;
    }
    std::scoped_lock lock(v.inputMutex);
    if(v.io.input)v.io.input->clear();
    v.encoder=std::move(encoder);
    v.freshInput=true;v.peak=0;
    v.sending=true;
    return true;
}
Microphone::State VoiceChat::state()const{
    if(!impl->sending)return Microphone::State::Off;
    return impl->io.input?Microphone::State::Live:impl->mic.status().state;
}
bool VoiceChat::enabled()const{return state()==Microphone::State::Live;}
bool VoiceChat::monitor(bool on,float gain){
    if(on&&!enabled())return false;
    if(on)impl->monitorGain=std::isfinite(gain)?std::clamp(gain,0.f,Microphone::maxMonitorGain):0.f;
    if(bool(impl->monitorSession.load()&1)!=on)++impl->monitorSession;
    return true;
}
bool VoiceChat::monitoring()const{return enabled()&&(impl->monitorSession.load()&1);}
void VoiceChat::setBoost(VoiceBoost boost){
    impl->micGain=std::pow(10.f,std::clamp(boost.micDb,0,VoiceBoost::maxMicDb)/20.f);
    impl->othersGain=boost.effectiveOthersGain();
}
float VoiceChat::micPeak()const{return enabled()?impl->peak.load(std::memory_order_relaxed):0.f;}
bool VoiceChat::failed()const{return impl->sending&&impl->mic.failed();}
void VoiceChat::volume(float gain){impl->level=std::clamp(gain,0.f,1.f);}
unsigned VoiceChat::outputMs()const{return impl->io.output?0:impl->speaker.outputMs();}

VoiceChat::Packet VoiceChat::capture(unsigned hostTime,unsigned backing){
    auto& v=*impl;
    if(!enabled())return {};
    std::unique_lock lock(v.inputMutex);
    if(!enabled())return {};
    auto encoder=v.encoder;
    auto generation=v.mic.status().generation;
    auto session=v.monitorSession.load();
    auto available=v.io.input?v.io.input->available():v.mic.available();
    if(available<frames)return {};
    if(v.freshInput){
        v.inputLimiter={};v.lastMic=v.micGain.load(std::memory_order_relaxed);
        v.freshInput=false;
    }
    float stereo[frames*2]{},mono[frames];
    // Never drain a long queue of old speech into a newly healthy link.
    if(v.io.input){
        if(available>4*frames){v.io.input->read(nullptr,available-2*frames);available=2*frames;}
        v.io.input->read(stereo,frames);
    }
    // The UI can mute or replace this session while the monitor endpoint
    // is opening. Never hold the input lock across WASAPI or Opus.
    lock.unlock();
    if(!v.io.input)v.mic.mix(stereo,frames,1.f);
    auto gain=v.micGain.load(std::memory_order_relaxed);
    float peak=0;
    for(unsigned i=0;i<frames;++i){
        float sample=.5f*stereo[2*i]+.5f*stereo[2*i+1];
        sample=std::isfinite(sample)?std::clamp(sample,-1.f,1.f):0.f;
        float scale=std::lerp(v.lastMic,gain,float(i+1)/frames);
        sample*=scale;
        peak=std::max(peak,std::abs(sample));
        mono[i]=v.inputLimiter.apply(sample,scale>1?.89f:1.f);
    }
    v.lastMic=gain;
    bool monitor=(session&1)&&v.output();
    // Drop codec lookahead from the previous microphone as well as its PCM.
    if(generation!=v.encoderGeneration){
        opus_encoder_ctl(encoder.get(),OPUS_RESET_STATE);
        v.encoderGeneration=generation;
    }
    unsigned char bytes[512];
    int length=opus_encode_float(encoder.get(),mono,frames,bytes,sizeof(bytes));
    lock.lock();
    if(length<=0||!enabled()||encoder!=v.encoder||generation!=v.mic.status().generation)return {};
    v.peak.store(std::max(peak,v.peak.load(std::memory_order_relaxed)*.96f),std::memory_order_relaxed);
    if(monitor&&v.monitorSession==session)v.tracks[0].push(mono,0,session);
    lock.unlock();
    unsigned age=std::min(available/48,30u)+(v.io.input?0:10)+3;
    return {hostTime-age,backing,{reinterpret_cast<const char*>(bytes),size_t(length)}};
}
bool VoiceChat::receive(unsigned id,std::string_view opus,unsigned waitMs,int db,bool aligned){
    db=std::clamp(db,-2*Member::maxVoiceDb,2*Member::maxVoiceDb);
    return receiveGain(id,opus,waitMs,db?std::pow(10.f,db/20.f):1.f,aligned);
}
bool VoiceChat::receiveGain(unsigned id,std::string_view opus,unsigned waitMs,float gain,bool aligned){
    if(!id||opus.empty()||opus.size()>512)return false;
    auto data=reinterpret_cast<const unsigned char*>(opus.data());
    if(opus_packet_get_nb_samples(data,int(opus.size()),rate)!=frames)return false;
    auto& v=*impl;
    if(!v.output())return true; // Local device failure must not stop relaying.
    Stream* slot=nullptr;
    for(unsigned i=1;i<maxPeople;++i){
        if(v.tracks[i].member==id){slot=&v.tracks[i];break;}
        if(!slot&&!v.tracks[i].member)slot=&v.tracks[i];
    }
    if(!slot)return true;
    if(!slot->decoder)slot->decoder.reset(opus_decoder_create(rate,1,nullptr));
    float samples[frames];
    if(!slot->decoder||opus_decode_float(slot->decoder.get(),data,int(opus.size()),samples,frames,0)!=frames)return false;
    // Scale only this decoded stream. A host forwards the original Opus
    // packet, so every listener applies the room level exactly once.
    static const float maxGain=std::pow(10.f,(2*Member::maxVoiceDb)/20.f);
    gain=std::isfinite(gain)?std::clamp(gain,0.f,maxGain):0.f;
    float from=slot->member?slot->mixGain:gain;
    if(from!=1.f||gain!=1.f)for(unsigned i=0;i<frames;++i)
        samples[i]*=std::lerp(from,gain,float(i+1)/frames);
    slot->mixGain=gain;slot->member=id;
    slot->push(samples,waitMs,0,aligned);
    return true;
}
void VoiceChat::silence(unsigned id){
    if(!impl->tracks||!id)return;
    for(unsigned i=1;i<maxPeople;++i)if(impl->tracks[i].member==id)impl->tracks[i].clear();
}
void VoiceChat::pump(){
    auto& v=*impl;
    if(!v.tracks||!v.io.output)return;
    auto time=now();
    if(time-v.lastPump>.065)v.lastPump=time;
    while(v.lastPump<=time){
        float out[frames*2];
        if(v.mix(out,frames,v.lastPump))v.io.output->push(out,frames);
        v.lastPump+=double(frames)/rate;
    }
}
#endif
}
