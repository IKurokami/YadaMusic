#pragma once
#include "models/track.h"
#include "audio/remix.h"
#include "audio/visualizer.h"
#include "lan/audio_pipe.h"
#include <atomic>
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
    double base()const{return mode==SpeedMode::Normal?1.:std::clamp(percent,wide?70:minimum,maximum)*.01;}
    double ratio()const{return base()*tempo;}
    bool operator==(const PlaybackSpeed&)const=default;
};
inline PlaybackSpeed resolveSpeed(PlaybackSpeed general,const RemixSnapshot& mix){
    if(!mix.choice.enabled||mix.compare)return general;
    auto p=mix.resolve();
    if(p.speed==100)return {};
    return {p.keep?SpeedMode::SpeedUp:SpeedMode::Nightcore,p.speed,true};
}
struct Effects {
    bool operator==(const Effects&)const=default;
    bool enabled=false,normalize=false;
    int fade=0;
    bool beatMix{};
    float bass=0;
    std::array<float,10> bands{};
    PlaybackSpeed speed;
    static constexpr std::array<float,10> hz{31.25f,62.5f,125,250,500,1000,2000,4000,8000,16000};
};
struct AudioInfo { double duration{}; unsigned hz{},bits{},channels{}; };
AudioInfo probe(const Str& path);
struct Audio {
    static constexpr UINT changed=WM_APP+10,finished=WM_APP+11,failed=WM_APP+12,ready=WM_APP+13,started=WM_APP+14;
    static constexpr int rate=48000;
    std::atomic<int> transition{};
    std::atomic<bool> monoMix{};
    std::atomic<float> orbitPan{};
    std::atomic<float> volume{.7f},rms{};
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
    explicit Audio(HWND wnd):window(wnd){}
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
    static constexpr unsigned capacity=8, blockSize=1024, prebuffer=5;
    static_assert(prebuffer<capacity);
    struct Block {
        std::array<float,blockSize*2> samples;
        unsigned serial,count,occurrence;
        Id id;
        double start,length,speed;
        bool processed,mono;
        float pan;
        int transition;
    };
    std::unique_ptr<Block[]> ring;
    std::atomic<unsigned> read{},write{};
    std::atomic<unsigned> rendering{};
    std::mutex mutex;
    Str reason;
    std::atomic<double> requestedAt{};
    Source requested,queued;
    std::stop_source transfer;
    Id queuedAfter{};
    double initial{};
    Effects effects;
    RemixSnapshot snapshot,incoming;
    std::atomic<unsigned> fxVersion{},nextVersion{};
    std::atomic<bool> quit{},prepareOutput{};
    Handle work{CreateEventW(nullptr,FALSE,FALSE,nullptr)};
    Handle control{CreateEventW(nullptr,FALSE,FALSE,nullptr)};
    Handle space{CreateEventW(nullptr,FALSE,FALSE,nullptr)};
    std::thread producer,consumer;
    void decode();
    struct Endpoint;
    void render();
    void report(HRESULT hr,unsigned serial,Str message={},double resumeAt=0);
};
}
