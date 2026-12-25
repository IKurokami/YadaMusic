#include "audio/mic.h"
#include "audio/mic_fx.h"
#include "audio/audio.h"
#include <miniaudio.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <mutex>
#include <thread>

namespace pm {
struct Microphone::Impl {
    Changed changed;
    std::atomic<Status> status{};
    std::thread control;
    std::mutex selection;
    std::wstring deviceId;
    // Only the control thread touches the device. Its generation stays
    // constant until uninit has drained that device's callbacks.
    ma_device device{};
    unsigned deviceGeneration{};
    bool open{};

    // One capture writer and one playback reader. Neither cursor is ever
    // reset by the UI, even when playback continues through a device change.
    static_assert(std::atomic<uint64_t>::is_always_lock_free&&std::atomic<Status>::is_always_lock_free);
    static constexpr unsigned capacity=4096;
    std::array<float,capacity> ring{};
    std::atomic<uint64_t> head{},tail{},discardBefore{};
    float level{}; // playback thread only
    MicFx fx;

    void capture(const float* mono,unsigned frames)noexcept{
        if(!mono||!frames||status.load(std::memory_order_acquire).state!=State::Live)return;
        auto w=head.load(std::memory_order_relaxed);
        if(frames>capacity-(w-tail.load(std::memory_order_acquire))){
            // A paused output can leave the ring full. Invalidate the old
            // audio and let the reader release it before reusing its slots.
            discardBefore.store(w,std::memory_order_release);
            return;
        }
        unsigned at=unsigned(w%capacity),first=std::min(frames,capacity-at);
        std::copy_n(mono,first,ring.data()+at);
        if(frames>first)std::copy_n(mono+first,frames-first,ring.data());
        head.store(w+frames,std::memory_order_release);
    }

    void release(){
        ma_device_uninit(&device);
        open=false;
        // Capture has stopped. A concurrent mix still owns its read range.
        discardBefore.store(head.load(std::memory_order_acquire),std::memory_order_release);
    }
    void stopped()noexcept{
        auto current=status.load();
        while(current.generation==deviceGeneration&&current.enabled()){
            if(status.compare_exchange_strong(current,{deviceGeneration,State::Failed})){
                status.notify_one();
                break;
            }
        }
    }
    bool start(Status);
    void run(){
        auto apartment=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
        for(;;){
            auto request=status.load();
            if(changed&&(request.state==State::Live||request.state==State::Failed))changed(request);
            if(open&&request.state!=State::Live)release();
            if(request.state==State::Closed)break;
            if(request.state==State::Starting){
                // Coalesce clicks during teardown. A late success or
                // error must never undo a more recent request.
                if(status.load()!=request)continue;
                auto result=start(request)?State::Live:State::Failed;
                status.compare_exchange_strong(request,{request.generation,result});
                continue;
            }
            status.wait(request);
        }
        if(SUCCEEDED(apartment))CoUninitialize();
    }
};

Microphone::Microphone(Changed changed):impl(std::make_unique<Impl>()){impl->changed=std::move(changed);}
Microphone::~Microphone(){close();}
Microphone::Status Microphone::status()const noexcept{return impl->status.load(std::memory_order_acquire);}
bool Microphone::active()const{return status().state==State::Live;}
bool Microphone::failed()const{return status().state==State::Failed;}
unsigned Microphone::available()const noexcept{
    if(!active())return 0;
    auto r=impl->tail.load(std::memory_order_relaxed);
    auto first=impl->discardBefore.load(std::memory_order_acquire);
    // The voice reader waits for a complete packet before calling mix().
    // Release invalidated slots here or a full ring could stay full forever.
    if(r<first){r=first;impl->tail.store(r,std::memory_order_release);}
    return unsigned(impl->head.load(std::memory_order_acquire)-r);
}

void Microphone::setDevice(std::wstring id){
    auto& m=*impl;
    std::scoped_lock guard(m.selection);
    if(id==m.deviceId)return;
    m.deviceId=std::move(id);
    auto current=status();
    if(!current.enabled())return;
    m.status.store({current.generation+1,State::Starting});
    m.status.notify_one();
}
void Microphone::enable(bool on){
    auto& m=*impl;
    auto previous=status();
    if(previous.state==State::Closed||(on?previous.enabled():previous.state==State::Off))return;
    Status next{previous.generation+1,on?State::Starting:State::Off};
    m.status.store(next);
    if(on&&!m.control.joinable()){
        try{m.control=std::thread(&Impl::run,&m);}
        catch(const std::system_error&){
            next.state=State::Failed;m.status.store(next);
            if(m.changed)m.changed(next);
        }
    }else m.status.notify_one();
}
void Microphone::close(){
    auto& m=*impl;
    m.status.store({status().generation,State::Closed});
    m.status.notify_one();
    if(m.control.joinable())m.control.join();
}

bool Microphone::Impl::start(Status request){
    deviceGeneration=request.generation;
    auto config=ma_device_config_init(ma_device_type_capture);
    ma_device_id selected{};
    {
        std::scoped_lock guard(selection);
        if(status.load()!=request)return false;
        if(!deviceId.empty()){
            // A truncated or unavailable pin must never select another mic.
            if(deviceId.size()>=std::size(selected.wasapi)||deviceId.contains(L'\0'))return false;
            std::copy(deviceId.begin(),deviceId.end(),selected.wasapi);
            config.capture.pDeviceID=&selected;
            config.wasapi.noAutoStreamRouting=MA_TRUE;
        }
    }
    config.capture.format=ma_format_f32;
    config.capture.channels=1;
    config.capture.shareMode=ma_share_mode_shared;
    config.sampleRate=Audio::rate;
    config.periodSizeInMilliseconds=10;
    config.noFixedSizedCallback=MA_TRUE;
    config.pUserData=this;
    config.dataCallback=[](ma_device* device,void*,const void* input,ma_uint32 frames){
        static_cast<Impl*>(device->pUserData)->capture(static_cast<const float*>(input),frames);
    };
    config.notificationCallback=[](const ma_device_notification* note){
        if(note->type!=ma_device_notification_type_stopped)return;
        static_cast<Impl*>(note->pDevice->pUserData)->stopped();
    };
    const ma_backend backends[]{ma_backend_wasapi};
    open=ma_device_init_ex(backends,1,nullptr,&config,&device)==MA_SUCCESS;
    return open&&status.load()==request&&ma_device_start(&device)==MA_SUCCESS;
}

void Microphone::mix(float* stereo,unsigned frames,float gain)noexcept{
    if(!stereo||!frames)return;
    auto& m=*impl;
    if(!active()){m.level=0;m.fx.reset();return;}
    auto r=m.tail.load(std::memory_order_relaxed);
    auto first=m.discardBefore.load(std::memory_order_acquire);
    auto w=m.head.load(std::memory_order_acquire);
    if(r<=first){r=first;m.level=0;m.fx.reset();}
    if(!std::isfinite(gain)||gain<=0){
        m.tail.store(w,std::memory_order_release);
        m.level=0;m.fx.reset();return;
    }
    // Separate input and output clocks can drift. Bound queued audio to
    // two 10 ms periods beyond this request and resume close to live.
    constexpr unsigned period=Audio::rate/100;
    if(w-r>uint64_t(frames)+2*period){r=w-frames-period;m.level=0;m.fx.reset();}
    unsigned count=std::min(frames,unsigned(w-r));
    // Local monitoring runs before the playback peak limiter. Room capture
    // continues to read unity gain and applies its own boost before Opus.
    float target=std::min(maxMonitorGain,gain);
    constexpr float step=1.f/(Audio::rate/200);
    auto settings=effects.load(std::memory_order_relaxed);
    for(unsigned i=0;i<frames;++i){
        if(i>=count){
            m.fx.mix(stereo+2*i,0,0,settings);
            continue;
        }
        m.level+=std::clamp(target-m.level,-step,step);
        // Ease the final millisecond into silence on an input underrun.
        if(count<frames)m.level=std::min(m.level,target*float(count-i-1)/(Audio::rate/1000));
        float sample=m.ring[(r+i)%Impl::capacity];
        m.fx.mix(stereo+2*i,sample,m.level,settings);
    }
    if(count<frames)m.level=0;
    m.tail.store(r+count,std::memory_order_release);
}
}
