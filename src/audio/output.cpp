// SPDX-License-Identifier: GPL-3.0-only
// Generation and idle lifetime follow ytm-rs audio.rs. Only the control worker
// opens, starts, stops and releases the shared-mode Windows audio endpoint.
#include "audio/dsp.h"
#include <miniaudio.h>
#include <cmath>

namespace pm {
struct Audio::Endpoint {
    Audio& audio;
    ma_device device{};
    bool open{},running{};
    std::atomic<bool> drained{},interrupted{};
    unsigned serial{},offset{},occurrence{},drainFrames{},missingFrames{};
    float level;
    PeakLimiter limiter;
    explicit Endpoint(Audio& owner):audio(owner),level(owner.volume){}
    ~Endpoint(){close();}
    void stop(){
        if(running){
            running=false;
            if(ma_device_stop(&device)!=MA_SUCCESS)close();
        }
    }
    void close(){
        if(open)ma_device_uninit(&device);
        open=running=false;
    }
    bool start(){
        if(!open){
            auto config=ma_device_config_init(ma_device_type_playback);
            config.playback.format=ma_format_f32;
            config.playback.channels=2;
            config.playback.shareMode=ma_share_mode_shared;
            config.sampleRate=rate;
            config.periodSizeInMilliseconds=10;
            config.periods=3;
            config.wasapi.usage=ma_wasapi_usage_pro_audio;
            config.noFixedSizedCallback=MA_TRUE;
            config.noClip=MA_TRUE;
            config.pUserData=this;
            config.dataCallback=[](ma_device* d,void* out,const void*,ma_uint32 frames){
                static_cast<Endpoint*>(d->pUserData)->mix(static_cast<float*>(out),frames);
            };
            config.notificationCallback=[](const ma_device_notification* note){
                if(note->type!=ma_device_notification_type_stopped)return;
                auto* endpoint=static_cast<Endpoint*>(note->pDevice->pUserData);
                endpoint->interrupted=true;
                SetEvent(endpoint->audio.control);
            };
            const ma_backend backends[]{ma_backend_wasapi};
            if(ma_device_init_ex(backends,1,nullptr,&config,&device)!=MA_SUCCESS)return false;
            open=true;
        }
        interrupted=false;
        running=ma_device_start(&device)==MA_SUCCESS;
        if(!running)close();
        return running;
    }
    // This is the sole consumer while the device is running. The output starts
    // pre-silenced. No locks, network calls, allocation or decoder work here.
    void mix(float* data,unsigned count) noexcept {
        auto& a=audio;
        if(a.quit||!a.playing||serial!=a.generation||drained)return;
        unsigned r=a.read.load(std::memory_order_relaxed),done=0;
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
                if(drainFrames>=rate/20){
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
            float target=a.volume.load(std::memory_order_relaxed);
            for(unsigned i=0;i<n;++i){
                float left=b.samples[2*(offset+i)],right=b.samples[2*(offset+i)+1];
                energy+=left*left+right*right;
                level+=std::clamp(target-level,-.003f,.003f);
                data[2*(done+i)]=left*level;
                data[2*(done+i)+1]=right*level;
            }
            limiter.process(data+2*done,n,b.processed);
            offset+=n;done+=n;
            if(serial==a.generation){
                a.transition=b.transition;a.monoMix=b.mono;a.orbitPan=b.pan;
                a.playbackRate.store(b.speed,std::memory_order_relaxed);
                a.position=std::max(0.,b.start+(double(offset)-done)*b.speed/rate);
            }
            if(offset==b.count){offset=0;a.read.store(++r,std::memory_order_release);SetEvent(a.space);}
        }
        // Include the pre-silenced tail so the final delayed frames also
        // reach the device during EOF drain or an underrun.
        if(done<count)limiter.process(data+2*done,count-done);
        if(!done||serial!=a.generation)return;
        a.frames.fetch_add(done,std::memory_order_relaxed);
        a.rms.store(std::sqrt(energy/(2*done)),std::memory_order_relaxed);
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
        unsigned recovery=0;
        while(!quit){
            // Releasing an inactive WASAPI endpoint avoids holding a device open
            // indefinitely after pause, stop or a server refusal.
            if(WaitForSingleObject(control,device.open&&!device.running?30000:INFINITE)==WAIT_TIMEOUT){
                device.close();continue;
            }
            if(quit)break;
            if(device.serial!=generation){
                device.stop();
                device.serial=generation;
                device.offset=device.occurrence=device.drainFrames=device.missingFrames=recovery=0;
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
            if(!playing)device.stop();
            if(device.running&&device.interrupted.exchange(false)){
                device.close();
                if(++recovery>2){report(outputError,device.serial,L"Audio output disconnected");continue;}
            }
            if(device.running)continue;
            // Only touch the consumer cursor while the callback is stopped.
            auto r=read.load(std::memory_order_relaxed);
            while(r!=write.load(std::memory_order_acquire)&&ring[r%capacity].serial!=device.serial){
                if(device.serial!=generation)break;
                read.store(++r,std::memory_order_release);
                SetEvent(space);
            }
            if(!playing||device.serial!=generation)continue;
            auto end=write.load(std::memory_order_acquire);
            if(r==end||(end-r<5&&ring[(end-1)%capacity].count))continue;
            if(!device.start()){
                if(++recovery<=2)SetEvent(control);
                else report(outputError,device.serial,L"Windows audio output is unavailable");
            }
        }
    }
    if(SUCCEEDED(apartment))CoUninitialize();
}
}
