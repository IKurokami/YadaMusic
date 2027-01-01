// SPDX-License-Identifier: GPL-3.0-only
// Generation and idle lifetime follow ytm-rs audio.rs. Only the control worker
// opens, starts, stops and releases the shared-mode Windows audio endpoints.
#include "audio/dsp.h"
#include "audio/decoder.h"
#include "audio/sound_check.h"
#include "lan/audience.h"
#include <miniaudio.h>
#include <cmath>

namespace pm {
Audio::Presentation Audio::presentation()const noexcept{
    auto version=stampVersion.load();
    if(version&1)return {};
    Presentation p{stampEnd.load(),stampWall.load()};
    if(stampGeneration!=generation||version!=stampVersion)return {};
    return p;
}

static bool openPlayback(ma_device& target,View id,void* context,ma_device_data_proc callback,
                         ma_device_notification_proc notify){
    ma_device_id selected{};
    auto config=ma_device_config_init(ma_device_type_playback);
    if(!id.empty()){
        if(id.size()>=std::size(selected.wasapi)||id.contains(L'\0'))return false;
        std::copy(id.begin(),id.end(),selected.wasapi);
        config.playback.pDeviceID=&selected;
        config.wasapi.noAutoStreamRouting=MA_TRUE;
    }
    config.playback.format=ma_format_f32;
    config.playback.channels=2;
    config.playback.shareMode=ma_share_mode_shared;
    config.sampleRate=Audio::rate;
    config.periodSizeInMilliseconds=10;
    config.periods=3;
    config.wasapi.usage=ma_wasapi_usage_pro_audio;
    config.noFixedSizedCallback=MA_TRUE;
    config.noClip=MA_TRUE;
    config.pUserData=context;
    config.dataCallback=callback;
    config.notificationCallback=notify;
    const ma_backend backends[]{ma_backend_wasapi};
    return ma_device_init_ex(backends,1,nullptr,&config,&target)==MA_SUCCESS;
}

// Keep the test out of the queue, the recording path and the listening room.
// Decode once on the device worker. The callback never allocates or waits.
struct SoundCheck::Stream {
    SoundCheck& owner;
    ma_device device{};
    bool opened{};
    std::vector<float> pcm;
    size_t offset{};
    float gain{};
    explicit Stream(SoundCheck& test):owner(test){}
    ~Stream(){if(opened)ma_device_uninit(&device);}
    void mix(float* out,unsigned frames){
        auto count=size_t(frames)*2;
        std::fill_n(out,count,0.f);
        if(owner.state!=Playing)return;
        if(offset==pcm.size()){owner.state=Done;return;}
        float target=owner.volume.load();
        auto n=std::min(count,pcm.size()-offset);
        for(size_t i=0;i<n;i+=2){
            gain+=(target-gain)*.006f;
            out[i]=pcm[offset++]*gain;
            out[i+1]=pcm[offset++]*gain;
        }
    }
    bool load(View id){
        Reader reader({0,(exeDir()/L"assets"/L"SoundCheck.mp3").native()});
        // Bound memory even if a portable install has a damaged sample.
        pcm.resize(13*Audio::rate*2);
        pcm.resize(2*reader.pull(pcm.data(),13*Audio::rate));
        if(pcm.empty()||owner.state!=Loading)return false;
        opened=openPlayback(device,id,this,[](ma_device* d,void* out,const void*,ma_uint32 frames){
            static_cast<Stream*>(d->pUserData)->mix(static_cast<float*>(out),frames);
        },[](const ma_device_notification* note){
            if(note->type!=ma_device_notification_type_stopped)return;
            auto& test=static_cast<Stream*>(note->pDevice->pUserData)->owner;
            State expected=Playing;
            test.state.compare_exchange_strong(expected,Failed);
        });
        State expected=Loading;
        return opened&&owner.state.compare_exchange_strong(expected,Playing)&&ma_device_start(&device)==MA_SUCCESS;
    }
};
void SoundCheck::start(const std::wstring& id){
    if(state!=Loading)return;
    try{
        stream=std::make_shared<Stream>(*this);
        if(stream->load(id))return;
    }catch(const MediaError&){
        // A missing asset or unavailable decoder is local to the preview.
    }catch(const std::exception&){}
    if(state!=Cancelled)state=Failed;
    close();
}

struct Audio::Endpoint {
    Audio& audio;
    ma_device device{},aux{};
    bool open{},running{},auxOpen{},split{};
    std::atomic<bool> drained{},interrupted{},auxInterrupted{},pauseDrained{};
    AuxOutput fifo;
    unsigned auxStream{};
    unsigned stream{},primeFrames{};
    bool firstPeriod{},scheduled{};
    unsigned serial{},offset{},occurrence{},drainFrames{},missingFrames{};
    float level;
    PeakLimiter limiter,phones;
    lan::MusicSendAhead ahead;
    lan::AudienceDelay audience;
    unsigned pauseFrames{};
    lan::timing::FrameClock clock;
    explicit Endpoint(Audio& owner):audio(owner),level(owner.volume){}
    ~Endpoint(){close();}
    void closeAux(bool lost=false){
        if(!auxOpen)return;
        {
            std::scoped_lock lock(audio.mutex);
            auto route=audio.auxRoute.load();
            if(lost&&route.stream)audio.auxFailed=true;
            audio.auxRoute.store({0,route.cue});
        }
        ma_device_uninit(&aux);
        auxOpen=false;
    }
    void stop(){
        if(running){
            audio.rendering=0;
            running=false;
            if(ma_device_stop(&device)!=MA_SUCCESS)close();
        }
        closeAux();
    }
    void close(){
        audio.rendering=0;
        if(open)ma_device_uninit(&device);
        open=running=false;
        closeAux();
    }
    bool init(ma_device& target,View id,ma_device_data_proc callback){
        return openPlayback(target,id,this,callback,[](const ma_device_notification* note){
            if(note->type!=ma_device_notification_type_stopped)return;
            auto* endpoint=static_cast<Endpoint*>(note->pDevice->pUserData);
            if(note->pDevice==&endpoint->aux)endpoint->auxInterrupted=true;
            else endpoint->interrupted=true;
            SetEvent(endpoint->audio.control);
        });
    }
    bool prepare(View id){
        if(!open)open=init(device,id,[](ma_device* d,void* out,const void*,ma_uint32 frames){
            static_cast<Endpoint*>(d->pUserData)->mix(static_cast<float*>(out),frames);
        });
        return open;
    }
    bool startAux(View id,unsigned version){
        auxInterrupted=false;
        auxOpen=init(aux,id,[](ma_device* d,void* out,const void*,ma_uint32 frames){
            auto& self=*static_cast<Endpoint*>(d->pUserData);
            auto route=self.audio.auxRoute.load();
            if(!route.stream||self.audio.quit||self.serial!=self.audio.generation)return;
            auto data=static_cast<float*>(out);
            self.fifo.read(route.stream,data,frames);
            if(route.cue)self.phones.process(data,frames);
        });
        if(!auxOpen)return false;
        phones={};
        bool routeMatches;
        {
            std::scoped_lock lock(audio.mutex);
            routeMatches=!audio.quit&&audio.playing&&serial==audio.generation&&version==audio.outputVersion;
            if(routeMatches){
                if(!++auxStream)++auxStream;
                audio.auxRoute.store({auxStream,audio.auxRoute.load().cue});
            }
        }
        if(routeMatches&&ma_device_start(&aux)==MA_SUCCESS)return true;
        closeAux();
        return false;
    }
    bool start(){
        interrupted=false;
        ahead.reset();firstPeriod=true;scheduled=false;
        audience.reset();audio.broadcast.appliedMs=0;pauseFrames=0;pauseDrained=false;
        if(!++stream)++stream;
        clock={};
        // Shared-mode WASAPI can request several periods back to back
        // while its queue is empty. Fill those slots with silence before
        // timestamping the first shared beat against a full device queue.
        primeFrames=audio.broadcast.targetMs?unsigned(std::lround(
            double(device.wasapi.actualBufferSizeInFramesPlayback)*rate/device.playback.internalSampleRate)):0;
        level=audio.volume.load();
        running=ma_device_start(&device)==MA_SUCCESS;
        if(running)audio.rendering=serial;
        else close();
        return running;
    }
    // This is the sole consumer while the device is running. The output starts
    // pre-silenced. No locks, network calls, allocation or decoder work here.
    void mix(float* data,unsigned count) noexcept {
        auto& a=audio;
        if(a.quit||serial!=a.generation||drained)return;
        const auto route=a.auxRoute.load();
        if(route.cue&&split){
            // Do not play queued split-channel headphones through the master.
            limiter={};split=false;
        }
        auto callback=now();
        double queueSeconds=double(device.wasapi.actualBufferSizeInFramesPlayback)/device.playback.internalSampleRate;
        auto output=unsigned(std::lround(1000.*(queueSeconds+double(PeakLimiter::delay)/rate)));
        a.broadcast.outputMs.store(output,std::memory_order_relaxed);
        auto targetMs=a.broadcast.targetMs.load(std::memory_order_relaxed);
        auto extra=lan::timing::extra(targetMs,output);
        if(primeFrames&&targetMs&&a.playing){
            primeFrames-=std::min(primeFrames,count);
            return;
        }
        primeFrames=0;
        auto local=a.broadcast.audienceMs.load(std::memory_order_relaxed);
        auto listen=[&](float* pcm,unsigned frames){
            audience.process(pcm,frames,local);
            a.broadcast.appliedMs.store(audience.ms(),std::memory_order_relaxed);
            a.visualizer.push(pcm,frames);
        };
        if(!a.playing){
            if(pauseDrained)return;
            if(audience.frames()){
                listen(data,count);
                for(unsigned i=0;i<count*2;++i)data[i]*=level;
                limiter.process(data,count);
                if(route.stream&&!route.cue)fifo.push(route,data,count);
                pauseFrames+=count;
                if(pauseFrames<audience.frames()+output*48)return;
            }
            pauseDrained=true;SetEvent(a.control);return;
        }
        if(pauseDrained||pauseFrames){
            ahead.reset();pauseFrames=0;pauseDrained=false;
            if(!++stream)++stream;
        }
        auto observed=lan::timing::frameAt(callback);
        auto due=clock.advance(observed,count)+output*lan::timing::framesPerMs;
        auto r=a.read.load(std::memory_order_relaxed);
        bool sharing=a.broadcast.active.load(std::memory_order_relaxed);
        bool timed=sharing&&targetMs;
        if(timed!=scheduled){
            // Never combine a partial legacy packet with a timed stream.
            if(!++stream)++stream;
            ahead.reset(firstPeriod?extra*lan::timing::framesPerMs:0);
            scheduled=timed;
        }
        firstPeriod=false;
        unsigned wait=0;
        if(timed){
            unsigned first{};
            wait=ahead.prepare(a.broadcast,due,count,extra*lan::timing::framesPerMs,stream,
                r,offset,a.write.load(std::memory_order_acquire),serial,
                [&](unsigned index)->const Block&{return a.ring[index%capacity];},
                a.firstSignal.load(std::memory_order_relaxed)?nullptr:&first);
            if(first){
                a.firstPresentation=callback+double(int32_t(first-observed))/rate;
                a.firstSignal=callback;
            }
            if(wait==count)return;
        }
        unsigned signal=a.firstSignal.load(std::memory_order_relaxed)?0:count;
        unsigned done=wait;
        double sourceEnd=0;
        float energy=0;
        while(done<count&&serial==a.generation){
            if(r==a.write.load(std::memory_order_acquire)){
                if(serial==a.generation&&a.playing){++a.underruns;missingFrames+=count-done;}
                break;
            }
            const auto& b=a.ring[r%capacity];
            if(b.serial!=serial)break;
            if(!b.count){
                // Give WASAPI time to consume the last partial buffer before
                // resetting the endpoint. Adjacent prepared songs have no EOF block.
                drainFrames+=count-done;
                if(drainFrames>=std::max(rate/20u,output*48u)+audience.frames()){
                    a.read.store(r+1,std::memory_order_release);SetEvent(a.space);
                    drained=true;SetEvent(a.control);
                }
                break;
            }
            if(occurrence!=b.occurrence){
                occurrence=b.occurrence;
                a.transitionGapMs=1000.*missingFrames/rate;
                ++a.transitions;
                // Publish the new clock before the ID. Otherwise a reader that
                // has already switched songs can see the previous song's outro.
                a.position=std::max(0.,b.start-done*b.speed/rate);
                a.duration=b.length;a.current=b.id;
                if(a.window)PostMessageW(a.window,changed,serial,LPARAM(b.id));
            }
            missingFrames=0;
            unsigned n=std::min(count-done,b.count-offset);
            // Only the track, including its effects, before this device's gain
            // and local hit sounds. No loopback capture or microphone input.
            if(sharing&&!timed)
                a.broadcast.push(b.samples.data()+2*offset,n,{due+done,stream});
            if(signal==count){
                for(unsigned i=0;i<n;++i){
                    auto at=2*(offset+i);
                    if(std::abs(b.samples[at])>.0001f||std::abs(b.samples[at+1])>.0001f){
                        signal=done+i;break;
                    }
                }
            }
            float target=a.volume.load(std::memory_order_relaxed);
#if !defined(YADA_AUDIO_ONLY)
            a.capture.submit(b.samples.data()+2*offset,n);
            if(route.stream&&route.cue)fifo.push(route,b.cue.data()+offset,n);
            split=b.splitCue&&!route.cue;
#else
            split=false;
#endif
            for(unsigned i=0;i<n;++i){
                float left=b.samples[2*(offset+i)],right=b.samples[2*(offset+i)+1];
                if(split){
                    right=(left+right)*.5f;
                    left=b.cue[offset+i];
                }
                energy+=left*left+right*right;
                data[2*(done+i)]=left;
                data[2*(done+i)+1]=right;
            }
            listen(data+2*done,n);
            for(unsigned i=0;i<n;++i){
                level+=std::clamp(target-level,-.003f,.003f);
                data[2*(done+i)]*=level;
                data[2*(done+i)+1]*=level;
            }
#if !defined(YADA_AUDIO_ONLY)
            const bool monitor=a.mic.active();
            if(monitor)a.mic.mix(data+2*done,n,target*a.micGain.load(std::memory_order_relaxed));
            limiter.process(data+2*done,n,b.processed||monitor);
#else
            limiter.process(data+2*done,n,b.processed);
#endif
            offset+=n;done+=n;
            if(serial==a.generation){
#if !defined(YADA_AUDIO_ONLY)
                if(b.deckStamp){a.deckTime=b.deckTime;a.deckStamp=b.deckStamp;}
                a.meterA=b.meterA;a.meterB=b.meterB;
#endif
                a.transition=b.transition;a.monoMix=b.mono;a.orbitPan=b.pan;
                a.playbackRate.store(b.speed,std::memory_order_relaxed);
                a.position=std::max(0.,b.start+(double(offset)-done)*b.speed/rate);
                sourceEnd=b.start+double(offset)*b.speed/rate;
            }
            if(offset==b.count){offset=0;a.read.store(++r,std::memory_order_release);SetEvent(a.space);}
        }
        ahead.consumed(done-wait);
        // Flush the local limiter on the pre-silenced EOF/underrun tail.
        if(done<count){
            listen(data+2*done,count-done);
            for(unsigned i=done*2;i<count*2;++i)data[i]*=level;
            limiter.process(data+2*done,count-done);
        }
        // Mirror the final local signal, including the gain ramp and tails.
        if(route.stream&&!route.cue)fifo.push(route,data,count);
        if(done==wait||serial!=a.generation)return;
        // miniaudio prepares a period before waiting for space to write
        // it. Account for the shared endpoint queue and limiter lookahead,
        // not the decoder's much longer ring. Hardware can add more delay.
        // While synchronized, anchor the lyrics to the exact same first
        // frame as the Opus stream, including the smoothed callback time.
        double firstDue=callback+(targetMs?double(int32_t(due-observed))/rate:
                                         queueSeconds+double(PeakLimiter::delay)/rate);
        ++a.stampVersion;
        a.stampGeneration=serial;
        a.stampEnd=sourceEnd;
        a.stampWall=firstDue+double(done)/rate;
        ++a.stampVersion;
        if(signal<done&&!a.firstSignal.load(std::memory_order_relaxed)){
            a.firstSignal=callback;
            a.firstPresentation=firstDue+double(signal)/rate;
        }
        a.frames.fetch_add(done-wait,std::memory_order_relaxed);
        a.rms.store(std::sqrt(energy/(2*(done-wait))),std::memory_order_relaxed);
        if(a.firstAudioMs.load()==0){
            a.firstAudioMs=(now()-a.requestedAt.load())*1000.;
            if(a.window)PostMessageW(a.window,started,serial,LPARAM(a.current.load()));
        }
    }
};

void Audio::render(){
    auto apartment=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
    {
        Endpoint device(*this);
        Outputs routes;
        unsigned version=0,recovery=0;
        double retryMain=0,retryAux=0;
        while(!quit){
            // A device loss can stop the backend without a notification.
            // Check live devices periodically and release idle ones as before.
            auto idle=requestedAt.load()>0?30000u:6000u;
            bool live=device.running||retryMain>0;
            if(WaitForSingleObject(control,live?1000u:device.open?idle:INFINITE)==WAIT_TIMEOUT&&!live){
                device.close();continue;
            }
            if(quit)break;
            if(version!=outputVersion){
                Outputs next;
                {
                    std::scoped_lock lock(mutex);
                    next=outputs;version=outputVersion;
                }
                // Keep the reader, partial block and transport intact. Only a
                // different main device needs to interrupt the main callback.
                if(routes.mainId!=next.mainId){
                    device.close();
                    recovery=0;retryMain=0;
                }else device.closeAux();
                routes=std::move(next);
                retryAux=0;
            }
            if(device.serial!=generation){
                device.stop();
                device.serial=generation;
                device.offset=device.occurrence=device.drainFrames=device.missingFrames=recovery=0;
                retryMain=retryAux=0;
                device.drained=false;
                device.level=volume;
                device.limiter={};
            }
            if(device.drained.exchange(false)){
                device.stop();
                std::scoped_lock lock(mutex);
                if(device.serial==generation){
                    playing=false;
                    if(duration>0)position=duration.load();
                    if(window)PostMessageW(window,finished,device.serial,0);
                }
            }
            if(device.running&&(device.interrupted||ma_device_get_state(&device.device)==ma_device_state_stopped))
                device.close();
            if(!playing){
                if(device.running&&broadcast.appliedMs&&!device.pauseDrained)continue;
                if(device.running&&broadcast.targetMs)visualizer.clear();
                device.stop();
                retryMain=retryAux=0;
            }
            if(!device.running){
                // Only touch the consumer cursor while the callback is stopped.
                auto r=read.load(std::memory_order_relaxed);
                while(r!=write.load(std::memory_order_acquire)&&ring[r%capacity].serial!=device.serial){
                    if(device.serial!=generation)break;
                    read.store(++r,std::memory_order_release);
                    SetEvent(space);
                }
                if(!playing||!current||device.serial!=generation||now()<retryMain)continue;
                // Overlap opening WASAPI with the decoder or network request.
                // Keep the PCM safety margin before starting the callback.
                bool available=device.prepare(routes.mainId);
                if(quit||!playing||device.serial!=generation||version!=outputVersion)continue;
                auto end=write.load(std::memory_order_acquire);
                if(r==end||(end-r<prebuffer&&ring[(end-1)%capacity].count))continue;
                if(!available||!device.start()){
                    if(quit||!playing||device.serial!=generation||version!=outputVersion)continue;
                    if(++recovery<=2)retryMain=now()+.5;
                    else report(outputError,device.serial,L"Windows audio output is unavailable");
                    continue;
                }
                // Avoid reopening in a tight loop if a driver reports a
                // successful start and immediately drops the endpoint.
                retryMain=now()+.5;recovery=0;
            }
            if(routes.auxId.empty()||quit||!playing||device.serial!=generation||version!=outputVersion)continue;
            if(device.auxOpen&&(device.auxInterrupted||ma_device_get_state(&device.aux)==ma_device_state_stopped))
                device.closeAux(true);
            if(!device.auxOpen&&now()>=retryAux){
                bool startedAux=device.startAux(routes.auxId,version);
                retryAux=now()+(startedAux?.5:2.);
                // A previous open must never set a failure on a newer route.
                std::scoped_lock lock(mutex);
                if(version==outputVersion&&device.serial==generation&&playing)auxFailed=!startedAux;
            }
        }
    }
    if(SUCCEEDED(apartment))CoUninitialize();
}
}
