#pragma once
#include "models/track.h"
#include "audio/aux_output.h"
#include "audio/performance.h"
#include "audio/remix.h"
#include "audio/mic.h"
#include "audio/visualizer.h"
#include "lan/audio_pipe.h"
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <thread>
#include <optional>
#include <stop_token>

namespace pm {
// A short-lived media location belongs to the decoder. Never put it into a
// library row, the UI, launch arguments or diagnostics.
struct StreamCache;
struct HlsSegment {
    double start{};
    Str url;
};
struct StreamLease {
    Str url,format;
    uint64_t bytes{};
    double expires{}; // steady clock, zero for an ordinary non-expiring URL
    unsigned bitrate{};
    unsigned width{},height{};
    double seconds{};
    std::optional<float> gainDb;
    std::shared_ptr<StreamCache> buffer;
    Str userAgent;
    std::vector<HlsSegment> segments;
    std::function<void()> onRefused;
    bool isHls()const{return !segments.empty();}
};
using ResolveStream=std::function<StreamLease(std::stop_token)>;
struct Source {Id id{};Str path;float gainDb{};ResolveStream resolve;RemixSnapshot remix;int64_t modified{};bool repeatOne{};};
enum class SpeedMode { Normal, Nightcore, SpeedUp };
struct PlaybackSpeed {
    SpeedMode mode=SpeedMode::Normal;
    static constexpr int minimum=105,maximum=150,step=5;
    int percent=125;
    bool wide{};
    double tempo=1;
    int key{};
    double base()const{return mode==SpeedMode::Normal?1.:std::clamp(percent,wide?70:minimum,maximum)*.01;}
    double ratio()const{return base()*tempo;}
    bool operator==(const PlaybackSpeed&)const=default;
};
struct AutoRemix {
    enum Mode { Off, Mashup, Vinahouse } mode{};
    // A manual tempo belongs to this playback occurrence, never the queue.
    Id tempoToken{};
    Mode manualMode=Mashup;
    int manualBpm{},depth=80;
    bool drops=true,drums=true,bass=true;
    bool manual(Id token)const{return token&&tempoToken==token&&manualBpm>0;}
    bool operator==(const AutoRemix&)const=default;
};
struct AutoOverview {
    Id id{};
    double bpm{},drop=-1,duration{};
    bool streaming{},reading{};
    std::array<float,144> peaks{};
};
struct Effects {
    bool operator==(const Effects&)const=default;
    RemixParams studio=studioPreset(0);
    bool normalize{};
    AutoRemix automatic;
};
inline PlaybackSpeed playbackSpeed(const RemixParams& p){
    if(p.speed==100)return {};
    return {p.keep?SpeedMode::SpeedUp:SpeedMode::Nightcore,p.speed,true};
}
inline PlaybackSpeed resolveSpeed(const Effects& fx,const RemixSnapshot& mix){
    return playbackSpeed(mix.resolve(fx.studio));
}
struct AudioInfo { double duration{}; unsigned hz{},bits{},channels{}; };
AudioInfo probe(const Str& path);
struct DjMix;
struct DeckTrace;
struct TempoStorage {
    fs::path file;
    std::function<void(std::function<void()>)> submit;
};
namespace vocals { class Engine; }
struct Audio {
    std::shared_ptr<vocals::Engine> vocalEngine;
    std::atomic<bool> autoVocals{};
    TempoStorage tempoStorage;
    static constexpr UINT changed=WM_APP+10,finished=WM_APP+11,failed=WM_APP+12,ready=WM_APP+13,started=WM_APP+14;
    static constexpr UINT micChanged=WM_APP+15;
    static constexpr int rate=48000;
    std::atomic<int> transition{};
    std::atomic<std::shared_ptr<const AutoOverview>> overview[2];
    std::atomic<double> deckTime{};
    std::atomic<unsigned> deckStamp{},deckEnded{},deckError{},drums{};
    std::atomic<float> meterA{},meterB{};
    performance::Capture capture;
    std::atomic<std::shared_ptr<DeckTrace>> deckTrace[2];
    void perform(std::shared_ptr<const DjMix> mix){
        std::scoped_lock lock(mutex);console=std::move(mix);++fxVersion;SetEvent(space);
    }
    std::atomic<bool> monoMix{};
    // Transient backing-track processing on the room host only.
    std::atomic<bool> roomVocals{};
    std::atomic<float> orbitPan{};
    std::atomic<float> volume{.7f},rms{};
    // Empty IDs select the Windows default for main and disable the second
    // device. Keep cue true for missing headphones to mute private audio.
    void setOutputs(std::wstring mainId,std::wstring auxId,bool cue);
    std::atomic<bool> auxFailed{};
    Microphone mic;
    std::atomic<float> micGain{.24f};
    AudioScope visualizer;
    lan::AudioPipe broadcast;
    std::atomic<bool> playing{};
    std::atomic<double> duration{},position{},playbackRate{1};
    std::atomic<Id> current{};
    std::atomic<unsigned> underruns{},generation{};
    std::atomic<long long> frames{};
    std::atomic<unsigned> prepared{},transitions{};
    std::atomic<double> firstAudioMs{},transitionGapMs{-1};
    // First non-silent music in this process, before the local volume. The
    // latter timestamp includes the output queue and limiter, not hardware.
    std::atomic<double> firstSignal{},firstPresentation{};
    // Last mixed sample and its estimated presentation time. Reading
    // position alone gives a staircase at the device callback frequency.
    struct Presentation {double sourceEnd{},wall{};};
    Presentation presentation()const noexcept;
    void hitSound(int key){if(key==0||key==1)pendingHits.fetch_or(1u<<key);}
    std::atomic<HRESULT> error{};
    static constexpr HRESULT outputError=HRESULT_FROM_WIN32(ERROR_DEVICE_NOT_CONNECTED);
    std::atomic<double> retryAt{};
    explicit Audio(HWND wnd):mic([wnd](Microphone::Status s){
        if(wnd)PostMessageW(wnd,micChanged,s.generation,LPARAM(s.state));
    }),window(wnd){}
    ~Audio();
    void load(Source first,Source next={},double from=0,bool start=true);
    void prime(Source first,double from);
    void pause(bool paused);
    void update(Effects value);
    void remix(RemixSnapshot value){
        std::scoped_lock lock(mutex);snapshot=value;++fxVersion;SetEvent(space);
    }
    RemixSnapshot promoted(){std::scoped_lock lock(mutex);return incoming;}
    void setNext(Id after,Source next);
    void stop();
    void close();
    Str failureReason();
private:
    HWND window;
    // The output callback is the sole writer. Never wait for the UI.
    std::atomic<unsigned> stampVersion{},stampGeneration{};
    std::atomic<double> stampEnd{},stampWall{};
    std::atomic<unsigned> pendingHits{};
    static constexpr unsigned capacity=64, blockSize=1024, prebuffer=5;
    static_assert(prebuffer<capacity);
    static_assert(prebuffer+lan::timing::maxDelay*lan::timing::framesPerMs/blockSize+1<capacity);
    unsigned decodeAhead()const noexcept{
        auto ms=std::min(lan::timing::maxDelay,broadcast.targetMs.load(std::memory_order_relaxed));
        return prebuffer+(ms*lan::timing::framesPerMs+blockSize-1)/blockSize;
    }
    struct Block {
        std::array<float,blockSize*2> samples;
        unsigned serial,count,occurrence;
        Id id;
        double start,length,speed;
        bool processed,mono;
        float pan;
        int transition;
        unsigned deckStamp;
        double deckTime;
        float meterA,meterB;
        bool splitCue;
        std::array<float,blockSize> cue;
    };
    std::unique_ptr<Block[]> ring;
    std::atomic<unsigned> read{},write{};
    std::atomic<unsigned> rendering{};
    std::mutex mutex;
    struct Outputs {
        std::wstring mainId,auxId;
    } outputs;
    std::atomic<AuxOutput::Route> auxRoute{};
    std::atomic<unsigned> outputVersion{};
    Str reason;
    std::atomic<double> requestedAt{};
    Source requested,queued;
    // Only decode publishes a live reader. Pending seeks need no stop state.
    std::stop_source transfer{std::nostopstate};
    unsigned transferGeneration{};
    std::condition_variable transferChanged;
    Id queuedAfter{};
    double initial{};
    Effects effects;
    std::shared_ptr<const DjMix> console;
    RemixSnapshot snapshot,incoming;
    std::atomic<unsigned> fxVersion{},nextVersion{};
    std::atomic<bool> quit{};
    Handle work{CreateEventW(nullptr,FALSE,FALSE,nullptr)};
    Handle control{CreateEventW(nullptr,FALSE,FALSE,nullptr)};
    Handle space{CreateEventW(nullptr,FALSE,FALSE,nullptr)};
    std::thread producer,consumer,interrupter;
    void interruptReads();
    void decode();
    struct Endpoint;
    void render();
    void report(HRESULT hr,unsigned serial,Str message={},double resumeAt=0);
};
}
