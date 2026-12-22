#include "audio/speed.h"
#include "audio/dsp.h"
#include <condition_variable>
#include <immintrin.h>
#include <optional>
#include <map>

namespace pm {
namespace {
bool remoteSource(const Source& src){
    return src.resolve||src.path.starts_with(L"https://")||src.path.starts_with(L"http://");
}
// Analysis never resolves a stream. For online songs the only input is the
// onset history collected by PlaybackReader from the existing decode.
struct Analysis {
    BeatGrid result;
    std::atomic<bool> ready{};
    std::jthread worker;
    Analysis(Source src,bool tail,double duration,Onsets history={}){
        worker=std::jthread([this,src=std::move(src),tail,duration,data=std::move(history)](std::stop_token stop)mutable{
            using Key=std::tuple<Id,int64_t,bool,int>;
            static std::map<Key,BeatGrid> cache;
            static std::mutex lock;
            auto key=Key{src.id,src.modified,tail,BeatGrid::algorithm};
            {
                std::scoped_lock guard(lock);
                if(auto it=cache.find(key);it!=cache.end()){result=it->second;ready=true;return;}
            }
            auto com=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
            try{
                if(!remoteSource(src)){
                    data.origin=tail?std::max(0.,duration-30):0;
                    Reader reader(src,data.origin,stop);
                    std::array<float,8192> buffer;
                    while(data.values.size()<6000&&!stop.stop_requested()){
                        auto n=reader.pull(buffer.data(),4096);
                        if(!n)break;
                        data.push(buffer.data(),n);
                    }
                }
                if(!stop.stop_requested())result=data.analyze(stop);
                if(!stop.stop_requested()&&result.reliable()){
                    std::scoped_lock guard(lock);
                    if(cache.size()>=256)cache.erase(cache.begin());
                    cache[key]=result;
                }
            }catch(...){}
            if(SUCCEEDED(com))CoUninitialize();
            ready=true;
        });
    }
};
// Each upcoming track gets a child cancellation source. Its reader, transfer
// window and cancellation hook move together when it becomes the active track.
struct PreparedReader {
    std::stop_source child;
    std::stop_callback<std::function<void()>> cancel;
    std::unique_ptr<PlaybackReader> reader;
    std::unique_ptr<Analysis> ending,opening;
    BeatPlan plan;
    PlaybackSpeed lockedA,lockedB;
    double releaseLeft{};
    bool planned{};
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
        snapshot=requested.remix;requestedAt=start?now():0;firstAudioMs=0;retryAt=0;reason.clear();
        ++nextVersion;++generation;
        transition=0;duration=0;position=from;playbackRate=resolveSpeed(effects.speed,snapshot).ratio();current=requested.id;playing=start;error=S_OK;
    }
    if(!producer.joinable()){
        ring=std::make_unique<Block[]>(capacity);
        producer=std::thread(&Audio::decode,this);consumer=std::thread(&Audio::render,this);
    }
    SetEvent(control);SetEvent(work);SetEvent(space);
}
void Audio::prime(Source first,double from){
    load(std::move(first),{},from,false);
    prepareOutput=true;
    SetEvent(control);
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
void Audio::pause(bool paused){
    // A speculative open or paused seek is not a request to produce sound.
    if(!paused&&!playing&&!firstAudioMs)requestedAt=now();
    playing=!paused;SetEvent(control);
}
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
    // Streams use the existing FFmpeg decoder. Only the local Windows
    // reader and its fallback codecs need Media Foundation.
    bool mf=false;
    auto prepareLocal=[&](const Source& src){
        if(!mf&&!remoteSource(src)){
            mfcheck(MFStartup(MF_VERSION,MFSTARTUP_NOSOCKET));
            mf=true;
        }
    };
    unsigned serial=0;
    while(!quit){
        if(serial==generation){WaitForSingleObject(work,INFINITE);continue;}
        Source first;double from;std::stop_token cancel;
        {std::scoped_lock lock(mutex);serial=generation;first=requested;from=initial;cancel=transfer.get_token();}
        if(!first.id)continue;
        try{
            prepareLocal(first);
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
                    {std::scoped_lock lock(mutex);version=fxVersion;fx=effects;
                        if(snapshot.track==a->source.id&&snapshot.token==a->source.remix.token)
                            a->source.remix=snapshot;}

                }
                if(next!=nextVersion){
                    Source upcoming;
                    {
                        std::scoped_lock lock(mutex);next=nextVersion;
                        if(queuedAfter==a->source.id)upcoming=queued;
                    }
                    if(candidate.id!=upcoming.id&&active->ending&&!active->ending->ready)
                        active->ending.reset();
                    if(candidate.id!=upcoming.id||candidate.path!=upcoming.path||candidate.repeatOne!=upcoming.repeatOne){
                        warm.reset();attempted=false;candidate=std::move(upcoming);
                    }else if(!warm||!warm->fadeFrames){
                        // Keep the already opened decoder (and its network lease).
                        // The opener owns the reader until done is published.
                        if(warm&&candidate.remix.choice!=upcoming.remix.choice)warm->planned=false;
                        candidate.remix.choice=upcoming.remix.choice;
                    }
                }
                // Process a replacement before blocking. Paused playback can
                // leave the ring full even after the user removes the next song.
                auto w=write.load(std::memory_order_relaxed);
                // Cap queued PCM at 107 ms. The stream byte window remains independent.
                if(w-read.load(std::memory_order_acquire)>=prebuffer){WaitForSingleObject(space,INFINITE);continue;}
                auto& out=ring[w%capacity];
                // The prefetch and crossfade settings are in wall seconds.
                // Block timestamps and the seek bar stay in source seconds.
                auto speed=resolveSpeed(fx.speed,a->source.remix);
                out.transition=0;
                if(active->releaseLeft>0){
                    speed.tempo=1+(active->plan.factor-1)*active->releaseLeft/active->plan.release;
                    active->releaseLeft=std::max(0.,active->releaseLeft-blockSize/double(rate));
                }
                out.speed=speed.ratio();
                const double endFrame=a->info.duration*rate;
                auto left=(endFrame-a->frame())/out.speed;
                bool remote=remoteSource(candidate);
                bool beat=fx.beatMix&&fx.fade>0&&!candidate.repeatOne;
                a->observe=beat&&remoteSource(a->source);
                if(a->observe&&!active->opening&&a->head.values.size()>=2400)
                    active->opening=std::make_unique<Analysis>(a->source,false,0,a->head);
                if(beat&&candidate.id&&endFrame>0&&!active->ending&&left<=(fx.fade+35)*rate&&
                   (!a->observe||left<(fx.fade+1)*rate))
                    active->ending=std::make_unique<Analysis>(a->source,true,a->info.duration,a->tailBeats);
                if(candidate.id&&!attempted&&left<=(fx.fade+(remote?12:2))*rate){
                    attempted=true;
                    try{
                        prepareLocal(candidate);
                        warm=std::make_unique<PreparedReader>(candidate,0,cancel,HANDLE(space));
                    }
                    catch(...){warm.reset();}
                }
                auto b=warm&&warm->done.load(std::memory_order_acquire)?warm->reader.get():nullptr;
                if(b&&!warm->fadeFrames)b->source.remix.choice=candidate.remix.choice;
                if(beat&&warm&&!warm->opening)warm->opening=std::make_unique<Analysis>(candidate,false,0);
                out.serial=serial;out.occurrence=occurrence;out.id=a->source.id;out.start=a->frame()/rate;
                out.length=a->info.duration;
                out.count=a->pull(out.samples.data(),blockSize,speed);
                float gain=fx.normalize?std::pow(10.f,a->source.gainDb/20):1.f;
                auto pa=a->source.remix.resolve();
                auto pb=b?b->source.remix.resolve():RemixParams{};
                bool split=pa.overrideBass||pa.wet||pa.water||pa.vintage||pa.karaoke||pa.orbit||
                    (b&&left<=fx.fade*rate+blockSize&&(pb.overrideBass||pb.wet||pb.water||pb.vintage||pb.karaoke||pb.orbit));
                auto common=fx;if(split)common.bass=0;
                eq.configure(common);
                out.processed=eq.active()||out.speed!=1||gain!=1;
                if(gain!=1)for(unsigned i=0;i<2*out.count;++i)out.samples[i]*=gain;
                out.processed|=a->remix.process(out.samples.data(),out.count,pa,split?fx.bass:0,a->info.channels==1);
                out.mono=a->info.channels==1||a->remix.needsStereo();out.pan=a->remix.pan();
                if(b&&fx.fade>0&&endFrame>0&&out.count){
                    // Once the fade starts, keep its position in the music
                    // fixed. A speed change must not jump the mix forward or
                    // momentarily cut the incoming track out.
                    auto second=resolveSpeed(fx.speed,b->source.remix);
                    auto classic=std::min({fx.fade*rate*out.speed,endFrame/2,b->info.duration*rate*out.speed/(2*second.ratio())});
                    if(!warm->planned&&left<classic/out.speed+out.count){
                        warm->planned=true;
                        warm->lockedA=speed;warm->lockedB=second;
                        if(beat&&active->ending&&active->ending->ready&&warm->opening&&warm->opening->ready)
                            warm->plan=planBeats(active->ending->result,warm->opening->result,
                                a->info.duration,b->info.duration,out.speed,second.ratio(),fx.fade);
                    }
                    if(!beat||speed!=warm->lockedA||second!=warm->lockedB)warm->plan={};
                    auto& plan=warm->plan;
                    second.tempo=plan.factor;
                    auto span=warm->fadeFrames>0?warm->fadeFrames:plan.seconds?plan.seconds*rate*out.speed:classic;
                    auto overlap=span/out.speed;
                    if(overlap>0&&left<overlap+out.count){
                        warm->fadeFrames=span;
                        unsigned start=unsigned(std::max(0.,left-overlap));
                        unsigned count=0;
                        try{count=b->pull(extra.data(),out.count-start,second);}
                        catch(...){warm.reset();b=nullptr;}
                        if(b){
                            if(count){out.processed=true;out.transition=plan.seconds?2:1;}
                            float gain2=fx.normalize?std::pow(10.f,b->source.gainDb/20):1.f;
                            if((split||b->source.remix.choice.enabled)&&gain2!=1)for(unsigned i=0;i<2*count;i++)extra[i]*=gain2;
                            b->remix.process(extra.data(),count,pb,split?fx.bass:0,b->info.channels==1);
                            for(unsigned i=0;i<count;i++){
                                float t=std::clamp(float(1-(left-start-i)/overlap),0.f,1.f);
                                float fadeOut=std::cos(1.570796327f*t),fadeIn=(split||b->source.remix.choice.enabled?1.f:gain2)*std::sin(1.570796327f*t);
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
                    if(warm->done.load(std::memory_order_acquire)){
                        b=warm->reader.get();
                        if(b&&!warm->fadeFrames)b->source.remix.choice=candidate.remix.choice;
                    }
                }
                // A queue edit may also land during the final read when
                // the next song was already prepared, or there was none.
                if(!out.count&&(quit||serial!=generation||next!=nextVersion))continue;
                if(!out.count&&b){
                    warm->releaseLeft=warm->plan.release;
                    warm->opening.reset();
                    active=std::move(warm);a=active->reader.get();candidate={};attempted=false;
                    {std::scoped_lock lock(mutex);incoming=a->source.remix;}
                    ++occurrence;++prepared;
                    continue;
                }
                eq.process(out.samples.data(),out.count);
                auto eof=out.count==0;
                write.store(w+1,std::memory_order_release);
                // Once running, the callback consumes the ring directly.
                // Wake the control thread for startup and device recovery only.
                if(rendering!=serial)SetEvent(control);
                if(eof)break;
            }
        }catch(const MediaError& e){report(e.code,serial,e.reason,e.retryAt);}catch(...){report(E_FAIL,serial);}
    }
    if(mf)MFShutdown();
    CoUninitialize();
}
}
