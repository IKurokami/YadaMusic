#include "audio/speed.h"
#include "audio/deck_trace.h"
#include "audio/console.h"
#include "audio/beat_fx.h"
#include "audio/dsp.h"
#ifndef YADA_AUDIO_ONLY
#include "audio/auto_remix.h"
#if YADA_NEW_YEAR
#include "audio/midnight.h"
#endif
#endif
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
#ifdef YADA_AUDIO_ONLY
    Equalizer eq;
    bool filter(float* data,unsigned frames,const StudioEq& tone){
        eq.configure(tone);
        eq.process(data,frames);
        return eq.active();
    }
#endif
#ifndef YADA_AUDIO_ONLY
    std::unique_ptr<automix::Layer> layer;
    void analyze(int side,Audio& owner){
        if(!layer)layer=std::make_unique<automix::Layer>();
        layer->update(*reader,remoteSource(reader->source),side,owner.overview[side]);
    }
#endif
    std::unique_ptr<Analysis> ending,opening;
    BeatPlan plan;
    PlaybackSpeed lockedA,lockedB;
    double releaseLeft{};
    bool planned{};
    double fadeFrames{}; // incoming overlap in source frames, owned by the decoder
    std::atomic<bool> done{};
    std::thread thread;
    PreparedReader(Source src,double from,std::stop_token parent,HANDLE readyEvent=nullptr,bool preview=false)
        :cancel(parent,[this]{child.request_stop();}){
        auto open=[this,src=std::move(src),from,preview,prefetch=readyEvent!=nullptr]()mutable{
            auto stop=child.get_token();
            for(unsigned attempt=0;;++attempt){
                try{
                    auto next=std::make_unique<PlaybackReader>(src,from,stop);
                    if(!next->prime())throw MediaError{MF_E_INVALID_FILE_FORMAT};
#ifndef YADA_AUDIO_ONLY
                    if(preview&&remoteSource(src)){
                        next->bufferIntro(16*Audio::rate);
                        layer=std::make_unique<automix::Layer>();
                        layer->part.intro(next->preview,stop);
                    }
#endif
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
    {std::scoped_lock guard(mutex);quit=true;}
    transferChanged.notify_one();
    SetEvent(work);SetEvent(control);SetEvent(space);
    mic.close();
    if(producer.joinable())producer.join();
    if(consumer.joinable())consumer.join();
    if(interrupter.joinable())interrupter.join();
}
void Audio::interruptReads(){
    for(;;){
        std::unique_lock lock(mutex);
        transferChanged.wait(lock,[this]{
            return quit||(transfer.stop_possible()&&transferGeneration!=generation);
        });
        const bool closing=quit;
        auto obsolete=std::move(transfer);
        lock.unlock();
        // Stop callbacks can block in a resolver or stream window. Never
        // run them on the caller, under the audio lock, or on the device
        // thread. One slot suffices: decode cannot publish another reader
        // until the previous reader and its child hooks have unwound.
        obsolete.request_stop();
        if(closing)return;
    }
}
void Audio::load(Source first,Source next,double from,bool start){
    if(quit)return;
    {
        std::scoped_lock guard(mutex);
        requested=std::move(first);queued=std::move(next);queuedAfter=requested.id;initial=from;
        snapshot=requested.remix;requestedAt=start?now():0;firstAudioMs=0;retryAt=0;reason.clear();
        ++nextVersion;++generation;
        transition=0;duration=0;position=from;playbackRate=resolveSpeed(effects,snapshot).ratio();current=requested.id;playing=start;error=S_OK;
    }
    if(!producer.joinable()){
        ring=std::make_unique<Block[]>(capacity);
        interrupter=std::thread(&Audio::interruptReads,this);
        producer=std::thread(&Audio::decode,this);consumer=std::thread(&Audio::render,this);
    }
    transferChanged.notify_one();
    SetEvent(control);SetEvent(work);SetEvent(space);
}
void Audio::prime(Source first,double from){
    load(std::move(first),{},from,false);
}
void Audio::setOutputs(std::wstring mainId,std::wstring auxId,bool cue){
    if(auxId==mainId)auxId.clear();
    {
        std::scoped_lock lock(mutex);
        if(quit||(outputs.mainId==mainId&&outputs.auxId==auxId&&auxRoute.load().cue==cue))return;
        outputs={std::move(mainId),std::move(auxId)};
        // Gate the old device immediately, even during a blocking driver open.
        auxRoute.store({0,cue});
        auxFailed=false;
        ++outputVersion;
    }
    SetEvent(control);
}
void Audio::stop(){
    {std::scoped_lock guard(mutex);requested={};queued={};++generation;playing=false;current=0;position=0;}
    transferChanged.notify_one();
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
        {
            std::scoped_lock lock(mutex);
            if(quit)break;
            serial=generation;first=requested;from=initial;
            if(!first.id)continue;
            transferGeneration=serial;
            transfer=std::stop_source{};
            cancel=transfer.get_token();
        }
        try{
            prepareLocal(first);
            if(quit||serial!=generation)continue;
            auto active=std::make_unique<PreparedReader>(std::move(first),from,cancel);
            std::unique_ptr<PreparedReader> warm;
            auto a=active->reader.get();
            {
                std::scoped_lock lock(mutex);
                if(quit||serial!=generation)continue;
                duration=a->info.duration;
            }
            if(window)PostMessageW(window,ready,serial,0);
            std::array<float,blockSize*2> extra{};
#if !defined(YADA_AUDIO_ONLY)
            Equalizer sampleEq;unsigned sampleTail=0;
#endif
            Effects fx{};unsigned version=~0u,next=~0u;Source candidate;
#if !defined(YADA_AUDIO_ONLY)
            // A live B deck is independent of queue prefetch. Use the same
            // cancellable opener as a transition and keep all DSP off WASAPI.
            std::shared_ptr<const DjMix> desk;
            std::unique_ptr<PreparedReader> auxiliary;
            std::unique_ptr<DjChannel> channels[2];
            LoopRoll roll[2];
            Platter platter[2];
            std::unique_ptr<BeatFx> fxUnit[2];
            DrumBank kit;
            bool wasAuto=false,earlyPreview=false;
            overview[0].store(nullptr);overview[1].store(nullptr);
            unsigned revision=0;
#if YADA_NEW_YEAR
            std::unique_ptr<midnight::Blend> celebration;
            midnight::PulseWindow liveGrid;
            midnight::EndEcho ending;
#endif
#endif
            bool attempted=false;
            unsigned occurrence=0;
            while(serial==generation&&!quit){
                if(version!=fxVersion){
                    {std::scoped_lock lock(mutex);version=fxVersion;fx=effects;
#ifndef YADA_AUDIO_ONLY
                        desk=console;
#endif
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
#ifndef YADA_AUDIO_ONLY
                        earlyPreview=false;overview[1].store(nullptr);
#endif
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
                // Keep the usual 107 ms for the local device in addition to
                // the room's send-ahead window. Ordinary playback is unchanged.
                if(w-read.load(std::memory_order_acquire)>=decodeAhead()){WaitForSingleObject(space,INFINITE);continue;}
                auto& out=ring[w%capacity];
#if !defined(YADA_AUDIO_ONLY)
                const auto* consoleMix=desk&&desk->token==a->source.remix.token?desk.get():nullptr;
#if YADA_NEW_YEAR
                // A queue promotion changes the source token, but the greeting
                // follows the transport until a new load or a seek.
                if(desk&&desk->celebration)
                    consoleMix=desk->celebration->generation==serial?desk.get():nullptr;
                auto planB=consoleMix?consoleMix->celebration.get():nullptr;
                // The one-shot B layer never takes over A's tempo or queue.
                const auto* live=planB?nullptr:consoleMix;
                if(!planB||revision!=consoleMix->revision)celebration.reset();
#else
                const auto* live=consoleMix;
#endif
                // Bypass Studio on every audible source. Deck transport, cues,
                // fader positions and the room backing track remain live.
                const bool compare=a->source.remix.compare;
                if(!consoleMix){
                    if(revision||channels[0]){
                        revision=0;auxiliary.reset();kit={};sampleEq={};sampleTail=0;
                        for(auto& channel:channels)channel.reset();
                        for(auto& buffer:roll)buffer={};
                        for(auto& unit:fxUnit)unit.reset();
                    }
                }else if(consoleMix&&(revision!=consoleMix->revision||(consoleMix->runB&&consoleMix->second.id&&!auxiliary&&deckError!=revision))){
                    revision=consoleMix->revision;auxiliary.reset();channels[1].reset();roll[1]={};fxUnit[1].reset();
                    if(consoleMix->second.id){
                        try{
                            prepareLocal(consoleMix->second);
                            double offset=deckStamp==revision?deckTime.load():consoleMix->start;
                            auxiliary=std::make_unique<PreparedReader>(consoleMix->second,offset,cancel,HANDLE(space));
                        }catch(...){deckError=revision;}
                    }
                }
                auto aux=auxiliary&&auxiliary->done.load(std::memory_order_acquire)?auxiliary->reader.get():nullptr;
                auto attachTrace=[&](PlaybackReader& reader,int side){
                    auto trace=deckTrace[side].load(std::memory_order_acquire);
                    reader.trace=trace&&trace->id==reader.source.id?std::move(trace):nullptr;
                };
                attachTrace(*a,0);
                if(aux)attachTrace(*aux,1);
                if(auxiliary&&auxiliary->done&&!auxiliary->reader)deckError=revision;
                bool runB=live&&live->runB&&deckEnded!=revision&&deckError!=revision;
                bool hold=live&&live->holdA;
                bool manual=live&&(hold||runB||live->side[0].loop||live->side[0].scratch);
#else
                constexpr bool manual=false;
#endif
                out.deckStamp=0;out.meterA=out.meterB=0;out.splitCue=false;
                // The prefetch and crossfade settings are in wall seconds.
                // Block timestamps and the seek bar stay in source seconds.
#if !defined(YADA_AUDIO_ONLY)
                auto pa=a->source.remix.resolve(fx.studio);
                auto speed=playbackSpeed(pa);
                if(live){
                    speed.key=live->side[0].key;
                    speed.tempo*=live->multiplier(0);
                }
#else
                PlaybackSpeed speed;
#endif
                double fade=fx.fade;
                out.transition=0;
#ifndef YADA_AUDIO_ONLY
                const auto& opt=fx.automatic;
                const bool automatic=opt.mode&&!live&&!compare;
                const bool pair=automatic&&!candidate.repeatOne&&candidate.id&&candidate.id!=a->source.id;
                if(automatic){
                    active->analyze(0,*this);
                    speed=active->layer->speed(opt,speed,a->source.remix.token);
                    active->releaseLeft=0;
                    auto bpm=active->layer->part.map.view.bpm;
                    double master=bpm*automix::tempo(opt,bpm).grid*speed.ratio();
                    fade=pair?(master>0?16*60./master:5.):0;
                }
                if(wasAuto&&!automatic){
                    a->monitor={};active->layer.reset();
                    overview[0].store(nullptr);overview[1].store(nullptr);
                    if(warm&&!warm->fadeFrames){warm.reset();attempted=false;}
                    else if(warm&&warm->reader){
                        warm->reader->monitor={};
                        warm->layer.reset();
                    }
                    earlyPreview=false;
                }
                wasAuto=automatic;
                // Let an audible blend finish even when Auto Remix was toggled off.
                if(warm&&warm->fadeFrames)fade=std::max(fade,1.);
#else
                constexpr bool pair=false;
#endif
                if(active->releaseLeft>0){
                    speed.tempo=1+(active->plan.factor-1)*active->releaseLeft/active->plan.release;
                    active->releaseLeft=std::max(0.,active->releaseLeft-blockSize/double(rate));
                }
                out.speed=speed.ratio();
                const double endFrame=a->info.duration*rate;
                auto left=(endFrame-a->frame())/out.speed;
                bool remote=remoteSource(candidate);
#if !defined(YADA_AUDIO_ONLY)
                bool beat=!automatic&&fx.beatMix&&fx.fade>0&&!candidate.repeatOne;
#else
                constexpr bool beat=false;
#endif
                a->observe=beat&&remoteSource(a->source);
                if(a->observe&&!active->opening&&a->head.values.size()>=2400)
                    active->opening=std::make_unique<Analysis>(a->source,false,0,a->head);
                if(beat&&candidate.id&&endFrame>0&&!active->ending&&left<=(fx.fade+35)*rate&&
                   (!a->observe||left<(fx.fade+1)*rate))
                    active->ending=std::make_unique<Analysis>(a->source,true,a->info.duration,a->tailBeats);
                const bool prefetchDue=left<=(fade+(remote?12:2))*rate;
#ifndef YADA_AUDIO_ONLY
                // A speculative remote preview may fail minutes before the
                // transition. Retry once at the ordinary prefetch deadline.
                if(earlyPreview&&prefetchDue&&(!warm||(warm->done&&!warm->reader))){
                    warm.reset();attempted=false;earlyPreview=false;
                }
#endif
                if(candidate.id&&!attempted&&((pair&&playing)||prefetchDue)){
#ifndef YADA_AUDIO_ONLY
                    earlyPreview=pair&&remote&&!prefetchDue;
#endif
                    attempted=true;
                    try{
                        prepareLocal(candidate);
                        warm=std::make_unique<PreparedReader>(candidate,0,cancel,HANDLE(space),pair);
                    }
                    catch(...){warm.reset();}
                }
                auto b=warm&&warm->done.load(std::memory_order_acquire)?warm->reader.get():nullptr;
                if(b&&!warm->fadeFrames)b->source.remix.choice=candidate.remix.choice;
#ifndef YADA_AUDIO_ONLY
                if(pair&&b)warm->analyze(1,*this);
#endif
                if(beat&&warm&&!warm->opening)warm->opening=std::make_unique<Analysis>(candidate,false,0);
                out.serial=serial;out.occurrence=occurrence;out.id=a->source.id;out.start=a->frame()/rate;
                out.length=a->info.duration;
                auto readA=[&](float* data,unsigned n){return a->pull(data,n,speed);};
#if !defined(YADA_AUDIO_ONLY)
                if(!live||!live->side[0].scratch)platter[0].reset();
                if(!live||!live->side[1].scratch)platter[1].reset();
                if(hold){
                    out.speed=0;out.count=blockSize;out.samples.fill(0);
                    out.start=roll[0].time(out.start);
                }else if(live&&live->side[0].scratch){
                    auto& scratch=*live->side[0].scratch;
                    out.start=scratch.position;out.speed=0;
                    out.count=platter[0].render(scratch,out.samples.data(),blockSize);
                }else if(live){
                    out.count=roll[0].render(live->side[0],out.samples.data(),blockSize,out.start,out.speed,readA);
                    if(!out.count&&runB){
                        out.speed=0;out.count=blockSize;out.samples.fill(0);
                    }
                }else out.count=readA(out.samples.data(),blockSize);
#else
                out.count=readA(out.samples.data(),blockSize);
#endif
                float gain=fx.normalize?std::pow(10.f,a->source.gainDb/20):1.f;
#if !defined(YADA_AUDIO_ONLY)
                if(live)pa=live->side[0].color(pa);
                const bool backing=roomVocals.load(std::memory_order_relaxed);
                pa=roomBacking(pa,backing);
#endif
                out.processed=out.speed!=1||gain!=1;
                if(gain!=1)for(unsigned i=0;i<2*out.count;++i)out.samples[i]*=gain;
#if !defined(YADA_AUDIO_ONLY)
                out.processed|=a->remix.process(out.samples.data(),out.count,pa,a->info.channels==1);
                if(automatic){
                    auto layer=pair&&b&&warm->layer->ready?&warm->layer->part:nullptr;
                    out.processed|=active->layer->render(out.samples.data(),out.count,out.start,out.speed,opt,layer);
                }
                out.mono=a->info.channels==1||a->remix.needsStereo();out.pan=a->remix.pan();
#else
                out.processed|=active->filter(out.samples.data(),out.count,fx.studio.eq);
                out.mono=a->info.channels==1;out.pan=0;
#endif
                if(!manual&&b&&fade>0&&endFrame>0&&out.count){
                    // Once the fade starts, keep its position in the music
                    // fixed. A speed change must not jump the mix forward or
                    // momentarily cut the incoming track out.
                    // Compare covers the entire audible overlap, without
                    // modifying the incoming track's saved configuration.
#if !defined(YADA_AUDIO_ONLY)
                    auto pb=roomBacking(compare?RemixParams{}:b->source.remix.resolve(fx.studio),backing);
                    auto second=playbackSpeed(pb);
                    double matchedBpm=0;
                    if(pair){
                        second=warm->layer->speed(opt,second,b->source.remix.token);
                        double ba=active->layer->part.map.view.bpm,bb=warm->layer->part.map.view.bpm;
                        if(ba>0&&bb>0){
                            double master=ba*automix::tempo(opt,ba).grid*out.speed;
                            double follow=master/(bb*automix::tempo(opt,bb).grid);
                            if(automix::canMatch(opt,follow,second.ratio())){
                                matchedBpm=master;
                                second.tempo=follow;
                            }
                        }
                    }
#else
                    PlaybackSpeed second;
#endif
                    auto classic=std::min({fade*rate*out.speed,endFrame/2,b->info.duration*rate*out.speed/(2*second.ratio())});
                    if(!warm->planned&&left<classic/out.speed+out.count){
                        warm->planned=true;
                        warm->lockedA=speed;warm->lockedB=second;
                        if(beat&&active->ending&&active->ending->ready&&warm->opening&&warm->opening->ready)
                            warm->plan=planBeats(active->ending->result,warm->opening->result,
                                a->info.duration,b->info.duration,out.speed,second.ratio(),fx.fade);
                    }
#ifndef YADA_AUDIO_ONLY
                    if(!beat||speed!=warm->lockedA||second!=warm->lockedB)warm->plan={};
                    if(pair&&warm->planned){
                        auto& ma=active->layer->part.map;
                        auto& mb=warm->layer->part.map;
                        if(matchedBpm>0){
                            double spanSeconds=classic/(rate*out.speed),period=60./matchedBpm;
                            double offset=(a->info.duration-ma.phase)/out.speed-spanSeconds+mb.phase/second.ratio();
                            double delay=std::ceil(offset/period-1.e-8)*period-offset;
                            if(spanSeconds-delay>=4*period)warm->plan.seconds=spanSeconds-delay;
                        }
                    }
#endif
                    auto& plan=warm->plan;
                    second.tempo*=plan.factor;
                    auto span=warm->fadeFrames>0?warm->fadeFrames:plan.seconds?plan.seconds*rate*out.speed:classic;
                    auto overlap=span/out.speed;
                    if(overlap>0&&left<overlap+out.count){
                        warm->fadeFrames=span;
                        unsigned start=unsigned(std::max(0.,left-overlap));
                        unsigned count=0;
#ifndef YADA_AUDIO_ONLY
                        double bStart=b->frame()/rate;
#endif
                        try{count=b->pull(extra.data(),out.count-start,second);}
                        catch(...){warm.reset();b=nullptr;}
                        if(b){
                            if(count){out.processed=true;out.transition=plan.seconds?2:1;}
                            float gain2=fx.normalize?std::pow(10.f,b->source.gainDb/20):1.f;
                            if(gain2!=1)for(unsigned i=0;i<2*count;i++)extra[i]*=gain2;
#if !defined(YADA_AUDIO_ONLY)
                            b->remix.process(extra.data(),count,pb,b->info.channels==1);
                            if(pair)warm->layer->render(extra.data(),count,bStart,second.ratio(),opt);
#else
                            warm->filter(extra.data(),count,fx.studio.eq);
#endif
                            for(unsigned i=0;i<count;i++){
                                float t=std::clamp(float(1-(left-start-i)/overlap),0.f,1.f);
                                float fadeOut=std::cos(1.570796327f*t),fadeIn=std::sin(1.570796327f*t);
                                for(int ch=0;ch<2;ch++){
                                    auto& x=out.samples[2*(start+i)+ch];x=x*fadeOut+extra[i*2+ch]*fadeIn;
                                }
                            }
                        }
                    }
                }
#if !defined(YADA_AUDIO_ONLY) && YADA_NEW_YEAR
                if(out.count&&remoteSource(a->source))
                    liveGrid.push(out.start,out.speed,out.samples.data(),out.count);
                bool playingIntro=planB&&!planB->pending&&aux&&deckEnded!=revision&&deckError!=revision;
                if(!planB)ending={};
                else if(out.count&&planB->pending)ending.capture(out.samples.data(),out.count);
                else if(!out.count&&!b&&!playingIntro&&ending.elapsed<midnight::EndEcho::limit&&
                        (planB->pending||(!aux&&auxiliary&&deckError!=revision))){
                    out.count=blockSize;out.samples.fill(0);out.speed=0;
                    ending.drain(out.samples.data(),out.count);
                }
                if(playingIntro&&!celebration){
                    auto alignment=*planB;
                    if(remoteSource(a->source))liveGrid.align(alignment);
                    celebration=std::make_unique<midnight::Blend>();
                    celebration->start(alignment,out.start,out.speed);
                    if(out.length>0&&out.length-out.start<out.speed)celebration->skip=0;
                }
                // No next track ready: finish only the remaining B phrase.
                // Hold the source clock at EOF, and let a pending next track
                // enter underneath the same phrase as soon as it's available.
                if(playingIntro&&!out.count&&!b){
                    celebration->skip=0;
                    out.count=std::min(unsigned(blockSize),celebration->remaining());
                    out.samples.fill(0);out.speed=0;
                    if(!ending.samples.empty())ending.drain(out.samples.data(),out.count);
                }
#endif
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
#ifndef YADA_AUDIO_ONLY
#if YADA_NEW_YEAR
                    liveGrid={};ending={};
#endif
                    earlyPreview=false;overview[1].store(nullptr);
#endif
                    warm->releaseLeft=warm->plan.release;
                    warm->opening.reset();
                    active=std::move(warm);a=active->reader.get();candidate={};attempted=false;
                    {std::scoped_lock lock(mutex);incoming=a->source.remix;}
                    ++occurrence;++prepared;
                    continue;
                }
                // Keep the cue alongside the unsplit master. Already queued
                // blocks can change output routes without a decoder restart.
                std::fill_n(out.cue.data(),out.count,0.f);
#if !defined(YADA_AUDIO_ONLY)
#if YADA_NEW_YEAR
                if(playingIntro&&out.count){
                    try{
                        auto& performance=*celebration;
                        unsigned offset=std::min(out.count,performance.skip);
                        performance.skip-=offset;
                        auto wanted=std::min(out.count-offset,performance.remaining());
                        if(wanted){
                            PlaybackSpeed stretch;
                            stretch.tempo=performance.tempo;
                            unsigned count=aux->pull(extra.data(),wanted,stretch);
                            if(count){
                                performance.render(out.samples.data()+offset*2,extra.data(),count,planB->gain);
                                out.deckTime=aux->frame()/rate;
                                out.deckStamp=revision;
                                out.processed=true;
                            }
                            if(count<wanted||!performance.remaining())deckEnded=revision;
                        }
                    }catch(...){deckError=revision;}
                }
#endif
                if(live&&out.count){
                    const auto& m=*live;
                    out.splitCue=m.split;
                    unsigned nb=0;
                    if(runB&&aux){
                        try{
                            double at=aux->frame()/rate;
                            auto secondSpeed=m.speed;
                            secondSpeed.tempo*=m.multiplier(1);
                            if(auto& scratch=m.side[1].scratch){
                                nb=platter[1].render(*scratch,extra.data(),out.count);
                                out.deckTime=scratch->position;
                            }else{
                                nb=roll[1].render(m.side[1],extra.data(),out.count,at,secondSpeed.ratio(),
                                    [&](float* data,unsigned n){return aux->pull(data,n,secondSpeed);});
                                out.deckTime=roll[1].time(at+nb*secondSpeed.ratio()/rate);
                            }
                            out.deckStamp=revision;
                            if(!nb)deckEnded=revision;
                            if(fx.normalize){
                                float factor=std::pow(10.f,aux->source.gainDb/20);
                                for(unsigned i=0;i<2*nb;++i)extra[i]*=factor;
                            }
                            auto second=roomBacking(m.side[1].color(compare?RemixParams{}:aux->source.remix.resolve(fx.studio)),backing);
                            aux->remix.process(extra.data(),nb,second,aux->info.channels==1);
                        }catch(...){deckError=revision;nb=0;}
                    }
                    for(int i=0;i<2;++i){
                        if(i&&!nb)continue;
                        auto data=i?extra.data():out.samples.data();
                        auto count=i?nb:out.count;
                        auto& ch=channels[i];
                        if(!ch)ch=std::make_unique<DjChannel>();
                        const auto& side=m.side[i];
                        double bpm=m.tempo(i)>0?m.tempo(i):120.;
                        const auto& unit=m.beat(i);
                        int effect=m.fxOn&&(m.route==i||m.route==2)?unit.effect:0;
                        if(effect&&!fxUnit[i])fxUnit[i]=std::make_unique<BeatFx>();
                        if(fxUnit[i])out.processed|=fxUnit[i]->process(data,count,effect,unit.depth,unit.bpm?unit.bpm:bpm,
                            unit.beats(),m.release&&(m.route==i||m.route==2));
                        out.processed|=ch->process(data,count,m.strip(i),m.gain(i),bpm,
                            i?&out.meterB:&out.meterA,side.cue?out.cue.data():nullptr);
                    }
                    for(unsigned j=0;j<2*nb;++j)out.samples[j]+=extra[j];
                    out.processed|=nb>0;
                    // Sampler pads follow the shared tone, never Deck A's version.
                    extra.fill(0);
                    bool sampled=kit.render(extra.data(),out.count,drums.exchange(0),m.samples);
                    if(sampled||sampleTail){
                        auto master=compare?RemixParams{}:fx.studio.rendered();
                        sampleEq.configure(master.eq,master.overrideBass?float(master.bass):0.f);
                        sampleEq.process(extra.data(),out.count);
                        for(unsigned j=0;j<2*out.count;++j)out.samples[j]+=extra[j];
                        // Allow the short reflections to decay. An enabled
                        // shared EQ alone must not keep limiting a dry track.
                        if(sampled)sampleTail=sampleEq.active()?rate/2:0;
                        else if(sampleTail>out.count)sampleTail-=out.count;
                        else{sampleTail=0;sampleEq={};}
                        out.processed=true;
                    }
                    for(unsigned i=0;i<out.count;++i){
                        float master=(out.samples[2*i]+out.samples[2*i+1])*.5f;
                        out.cue[i]=std::lerp(out.cue[i],master,m.blend*.01f)*m.phones*.01f;
                    }
                }
#endif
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
