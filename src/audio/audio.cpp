#include "audio/speed.h"
#include "audio/dsp.h"
#include <condition_variable>
#include <immintrin.h>
#include <optional>

namespace pm {
namespace {
bool remoteSource(const Source& src){
    return src.resolve||src.path.starts_with(L"https://")||src.path.starts_with(L"http://");
}
// Each upcoming track gets a child cancellation source. Its reader, transfer
// window and cancellation hook move together when it becomes the active track.
struct PreparedReader {
    std::stop_source child;
    std::stop_callback<std::function<void()>> cancel;
    std::unique_ptr<PlaybackReader> reader;
    double fadeFrames{}; // incoming overlap in source frames, owned by the decoder
    std::atomic<bool> done{};
    std::thread thread;
    PreparedReader(Source src,double from,std::stop_token parent,HANDLE readyEvent=nullptr)
        :cancel(parent,[this]{child.request_stop();}){
        auto open=[this,src=std::move(src),from,prefetch=readyEvent!=nullptr]()mutable{
            auto stop=child.get_token();
            for(unsigned attempt=0;;++attempt){
                try{
                    auto next=std::make_unique<PlaybackReader>(src,from,stop);
                    if(!next->prime())throw MediaError{MF_E_INVALID_FILE_FORMAT};
                    reader=std::move(next);return;
                }catch(const MediaError& e){
                    // An intermittent failure while preparing the next song
                    // must not discard the handoff. Leave active playback to
                    // the UI's recovery policy, including server cooldowns.
                    if(!prefetch||attempt||!remoteSource(src)||e.retryAt>0||stop.stop_requested()||
                       (e.code!=HRESULT_FROM_WIN32(ERROR_CONNECTION_ABORTED)&&
                        e.code!=HRESULT_FROM_WIN32(ERROR_TIMEOUT)&&e.code!=E_FAIL))throw;
                    std::mutex mutex;
                    std::unique_lock lock(mutex);
                    std::condition_variable_any delay;
                    delay.wait_for(lock,stop,std::chrono::milliseconds(350),[]{return false;});
                    if(stop.stop_requested())throw MediaError{E_ABORT};
                }
            }
        };
        if(!readyEvent){open();done=true;return;}
        thread=std::thread([this,readyEvent,open=std::move(open)]()mutable{
            auto initialized=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
            try{open();}catch(...){reader.reset();}
            if(SUCCEEDED(initialized))CoUninitialize();
            done.store(true,std::memory_order_release);
            SetEvent(readyEvent);
        });
    }
    ~PreparedReader(){
        child.request_stop();
        if(thread.joinable())thread.join();
    }
};
}
Audio::~Audio(){close();}
void Audio::close(){
    quit=true;transfer.request_stop();SetEvent(work);SetEvent(control);SetEvent(space);
    if(producer.joinable())producer.join();
    if(consumer.joinable())consumer.join();
}
void Audio::load(Source first,Source next,double from,bool start){
    if(quit)return;
    {
        std::scoped_lock guard(mutex);
        transfer.request_stop();transfer=std::stop_source{};
        requested=std::move(first);queued=std::move(next);queuedAfter=requested.id;initial=from;
        requestedAt=now();firstAudioMs=0;retryAt=0;reason.clear();
        ++nextVersion;++generation;
        duration=0;position=from;playbackRate=effects.speed.ratio();current=requested.id;playing=start;error=S_OK;
    }
    if(!producer.joinable()){
        ring=std::make_unique<Block[]>(capacity);
        producer=std::thread(&Audio::decode,this);consumer=std::thread(&Audio::render,this);
    }
    SetEvent(control);SetEvent(work);SetEvent(space);
}
void Audio::stop(){
    {std::scoped_lock guard(mutex);transfer.request_stop();requested={};queued={};++generation;playing=false;current=0;position=0;}
    SetEvent(control);SetEvent(work);SetEvent(space);
}
void Audio::setNext(Id id,Source src){
    std::scoped_lock guard(mutex);queued=std::move(src);queuedAfter=id;++nextVersion;
    SetEvent(space);
}
void Audio::update(Effects value){
    std::scoped_lock guard(mutex);effects=value;++fxVersion;
}
void Audio::pause(bool paused){playing=!paused;SetEvent(control);}
Str Audio::failureReason(){std::scoped_lock guard(mutex);return reason;}
void Audio::report(HRESULT hr,unsigned serial,Str message,double resumeAt){
    {
        std::scoped_lock guard(mutex);
        if(quit||serial!=generation||FAILED(error.load()))return;
        reason=std::move(message);retryAt=resumeAt;error=hr;playing=false;
    }
    SetEvent(control);
    if(window)PostMessageW(window,failed,serial,hr);
}
void Audio::decode(){
    CoInitializeEx(nullptr,COINIT_MULTITHREADED);
    _MM_SET_FLUSH_ZERO_MODE(_MM_FLUSH_ZERO_ON);
    auto mf=MFStartup(MF_VERSION);
    unsigned serial=0;
    while(!quit){
        if(serial==generation){WaitForSingleObject(work,INFINITE);continue;}
        Source first;double from;std::stop_token cancel;
        {std::scoped_lock lock(mutex);serial=generation;first=requested;from=initial;cancel=transfer.get_token();}
        if(!first.id)continue;
        try{
            mfcheck(mf);
            auto active=std::make_unique<PreparedReader>(std::move(first),from,cancel);
            std::unique_ptr<PreparedReader> warm;
            auto a=active->reader.get();
            {
                std::scoped_lock lock(mutex);
                if(serial!=generation)continue;
                duration=a->info.duration;
            }
            if(window)PostMessageW(window,ready,serial,0);
            std::array<float,blockSize*2> extra{};
            Equalizer eq;Effects fx{};unsigned version=~0u,next=~0u;Source candidate;
            bool attempted=false;
            unsigned occurrence=0;
            while(serial==generation&&!quit){
                if(version!=fxVersion){
                    {std::scoped_lock lock(mutex);version=fxVersion;fx=effects;}
                    eq.configure(fx);
                }
                if(next!=nextVersion){
                    Source upcoming;
                    {
                        std::scoped_lock lock(mutex);next=nextVersion;
                        if(queuedAfter==a->source.id)upcoming=queued;
                    }
                    if(candidate.id!=upcoming.id||candidate.path!=upcoming.path){
                        warm.reset();attempted=false;candidate=std::move(upcoming);
                    }
                }
                // Process a replacement before blocking. Paused playback can
                // leave the ring full even after the user removes the next song.
                auto w=write.load(std::memory_order_relaxed);
                if(w-read.load(std::memory_order_acquire)>=capacity){WaitForSingleObject(space,INFINITE);continue;}
                auto& out=ring[w%capacity];
                // The prefetch and crossfade settings are in wall seconds.
                // Block timestamps and the seek bar stay in source seconds.
                out.speed=fx.speed.ratio();
                const double endFrame=a->info.duration*rate;
                auto left=(endFrame-a->frame())/out.speed;
                bool remote=remoteSource(candidate);
                if(candidate.id&&!attempted&&left<=(fx.fade+(remote?12:2))*rate){
                    attempted=true;
                    try{warm=std::make_unique<PreparedReader>(candidate,0,cancel,HANDLE(space));}
                    catch(...){warm.reset();}
                }
                auto b=warm&&warm->done.load(std::memory_order_acquire)?warm->reader.get():nullptr;
                out.serial=serial;out.occurrence=occurrence;out.id=a->source.id;out.start=a->frame()/rate;
                out.length=a->info.duration;
                out.count=a->pull(out.samples.data(),blockSize,fx.speed);
                float gain=fx.normalize?std::pow(10.f,a->source.gainDb/20):1.f;
                out.processed=eq.active()||out.speed!=1||gain!=1;
                if(gain!=1)for(unsigned i=0;i<2*out.count;++i)out.samples[i]*=gain;
                if(b&&fx.fade>0&&endFrame>0&&out.count){
                    // Once the fade starts, keep its position in the music
                    // fixed. A speed change must not jump the mix forward or
                    // momentarily cut the incoming track out.
                    auto span=warm->fadeFrames>0?warm->fadeFrames:
                        std::min({fx.fade*rate*out.speed,endFrame/2,b->info.duration*rate/2});
                    auto overlap=span/out.speed;
                    if(overlap>0&&left<overlap+out.count){
                        warm->fadeFrames=span;
                        unsigned start=unsigned(std::max(0.,left-overlap));
                        unsigned count=0;
                        try{count=b->pull(extra.data(),out.count-start,fx.speed);}
                        catch(...){warm.reset();b=nullptr;}
                        if(b){
                            if(count)out.processed=true;
                            float gain2=fx.normalize?std::pow(10.f,b->source.gainDb/20):1.f;
                            for(unsigned i=0;i<count;i++){
                                float t=std::clamp(float(1-(left-start-i)/overlap),0.f,1.f);
                                float fadeOut=std::cos(1.570796327f*t),fadeIn=gain2*std::sin(1.570796327f*t);
                                for(int ch=0;ch<2;ch++){
                                    auto& x=out.samples[2*(start+i)+ch];x=x*fadeOut+extra[i*2+ch]*fadeIn;
                                }
                            }
                        }
                    }
                }
                if(!out.count&&warm&&!b){
                    // The decoder can hit EOF while WASAPI is still playing
                    // the last buffers. Give the pending reader a bounded
                    // chance to finish instead of cancelling it at EOF.
                    // Only the producer waits. New loads, queue edits, stop
                    // and the opener itself wake it via the same event.
                    auto until=now()+(remote?5.:1.);
                    while(!warm->done.load(std::memory_order_acquire)&&
                          !quit&&serial==generation&&next==nextVersion){
                        auto leftMs=(until-now())*1000;
                        if(leftMs<=0)break;
                        WaitForSingleObject(space,DWORD(std::ceil(leftMs)));
                    }
                    if(warm->done.load(std::memory_order_acquire))b=warm->reader.get();
                }
                // A queue edit may also land during the final read when
                // the next song was already prepared, or there was none.
                if(!out.count&&(quit||serial!=generation||next!=nextVersion))continue;
                if(!out.count&&b){
                    active=std::move(warm);a=active->reader.get();candidate={};attempted=false;
                    ++occurrence;++prepared;
                    continue;
                }
                eq.process(out.samples.data(),out.count);
                auto eof=out.count==0;
                write.store(w+1,std::memory_order_release);
                if(w-read.load()<6||eof)SetEvent(control);
                if(eof)break;
            }
        }catch(const MediaError& e){report(e.code,serial,e.reason,e.retryAt);}catch(...){report(E_FAIL,serial);}
    }
    if(SUCCEEDED(mf))MFShutdown();
    CoUninitialize();
}
}
