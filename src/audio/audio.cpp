#include "audio/decoder.h"
#include "audio/dsp.h"
#include <immintrin.h>
#include <optional>

namespace pm {
namespace {
// Each upcoming track gets a child cancellation source. Its reader, transfer
// window and cancellation hook move together when it becomes the active track.
struct PreparedReader {
    std::stop_source child;
    std::stop_callback<std::function<void()>> cancel;
    std::unique_ptr<Reader> reader;
    std::atomic<bool> done{};
    std::thread thread;
    PreparedReader(Source src,double from,std::stop_token parent,bool preload)
        :cancel(parent,[this]{child.request_stop();}){
        auto open=[this,src=std::move(src),from]()mutable{
            reader=std::make_unique<Reader>(std::move(src),from,child.get_token());
            if(!reader->prime())throw MediaError{MF_E_INVALID_FILE_FORMAT};
        };
        if(!preload){open();done=true;return;}
        thread=std::thread([this,open=std::move(open)]()mutable{
            auto initialized=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
            try{open();}catch(...){reader.reset();}
            if(SUCCEEDED(initialized))CoUninitialize();
            done.store(true,std::memory_order_release);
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
        requestedAt=now();firstAudioMs=0;reason.clear();
        ++nextVersion;++generation;
        current=requested.id;duration=0;position=from;playing=start;error=S_OK;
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
void Audio::report(HRESULT hr,unsigned serial,Str message){
    {
        std::scoped_lock guard(mutex);
        if(quit||serial!=generation)return;
        reason=std::move(message);error=hr;playing=false;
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
            auto active=std::make_unique<PreparedReader>(std::move(first),from,cancel,false);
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
            bool fallbackReopened=false;
            while(serial==generation&&!quit){
                if(version!=fxVersion){
                    std::scoped_lock lock(mutex);version=fxVersion;fx=effects;eq.configure(fx);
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
                const auto endFrame=int64_t(a->info.duration*rate);
                auto left=endFrame-a->cursor;
                bool remote=bool(candidate.resolve)||candidate.path.starts_with(L"https://")||candidate.path.starts_with(L"http://");
                if(candidate.id&&!attempted&&left<=(fx.fade+(remote?12:2))*rate){
                    attempted=true;
                    try{warm=std::make_unique<PreparedReader>(candidate,0,cancel,true);}
                    catch(...){warm.reset();}
                }
                auto b=warm&&warm->done.load(std::memory_order_acquire)?warm->reader.get():nullptr;
                out.serial=serial;out.occurrence=occurrence;out.id=a->source.id;out.start=double(a->cursor)/rate;
                out.length=a->info.duration;
                try{
                    out.count=a->pull(out.samples.data(),blockSize);
                }catch(const MediaError& err){
                    if(err.code==E_ACCESSDENIED&&a->source.resolve&&!fallbackReopened&&!cancel.stop_requested()){
                        fallbackReopened=true;
                        double resumeAt=double(a->cursor)/rate;
                        Source src=a->source;
                        active=std::make_unique<PreparedReader>(std::move(src),resumeAt,cancel,false);
                        a=active->reader.get();
                        continue;
                    }
                    throw;
                }
                float gain=fx.normalize?std::pow(10.f,a->source.gainDb/20):1.f;
                if(gain!=1)for(unsigned i=0;i<2*out.count;++i)out.samples[i]*=gain;
                if(b&&fx.fade>0&&endFrame>0&&out.count){
                    auto overlap=std::min({int64_t(fx.fade)*rate,endFrame/2,int64_t(b->info.duration*rate/2)});
                    if(overlap>0&&left<overlap+out.count){
                        unsigned start=unsigned(std::max<int64_t>(0,left-overlap));
                        unsigned count=0;
                        try{count=b->pull(extra.data(),out.count-start);}
                        catch(...){warm.reset();b=nullptr;}
                        if(b){
                            float gain2=fx.normalize?std::pow(10.f,b->source.gainDb/20):1.f;
                            for(unsigned i=0;i<count;i++){
                                float t=std::clamp(1-(left-start-i)/float(overlap),0.f,1.f);
                                float fadeOut=std::cos(1.570796327f*t),fadeIn=gain2*std::sin(1.570796327f*t);
                                for(int ch=0;ch<2;ch++){
                                    auto& x=out.samples[2*(start+i)+ch];x=x*fadeOut+extra[i*2+ch]*fadeIn;
                                }
                            }
                        }
                    }
                }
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
        }catch(const MediaError& e){report(e.code,serial,e.reason);}catch(...){report(E_FAIL,serial);}
    }
    if(SUCCEEDED(mf))MFShutdown();
    CoUninitialize();
}
}
