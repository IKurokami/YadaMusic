#pragma once
#include "models/track.h"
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
struct Source {Id id{};Str path;float gainDb{};ResolveStream resolve;};
enum class SpeedMode { Normal, Nightcore, SpeedUp };
struct PlaybackSpeed {
    SpeedMode mode=SpeedMode::Normal;
    static constexpr int minimum=105,maximum=150,step=5;
    int percent=125;
    double ratio()const{return mode==SpeedMode::Normal?1.:std::clamp(percent,minimum,maximum)*.01;}
    bool operator==(const PlaybackSpeed&)const=default;
};
struct Effects {
    bool enabled=false,normalize=false;
    int fade=0;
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
    std::atomic<float> volume{.7f},rms{};
    std::atomic<bool> playing{};
    std::atomic<double> duration{},position{},playbackRate{1};
    std::atomic<Id> current{};
    std::atomic<unsigned> underruns{},generation{};
    std::atomic<long long> frames{};
    std::atomic<unsigned> prepared{},transitions{};
    std::atomic<double> firstAudioMs{},transitionGapMs{-1};
    std::atomic<HRESULT> error{};
    static constexpr HRESULT outputError=HRESULT_FROM_WIN32(ERROR_DEVICE_NOT_CONNECTED);
    std::atomic<double> retryAt{};
    explicit Audio(HWND wnd):window(wnd){}
    ~Audio();
    void load(Source first,Source next={},double from=0,bool start=true);
    void pause(bool paused);
    void update(Effects value);
    void setNext(Id after,Source next);
    void stop();
    void close();
    Str failureReason();
private:
    HWND window;
    static constexpr unsigned capacity=20, blockSize=1024;
    struct Block {
        std::array<float,blockSize*2> samples;
        unsigned serial,count,occurrence;
        Id id;
        double start,length,speed;
        bool processed;
    };
    std::unique_ptr<Block[]> ring;
    std::atomic<unsigned> read{},write{};
    std::mutex mutex;
    Str reason;
    std::atomic<double> requestedAt{};
    Source requested,queued;
    std::stop_source transfer;
    Id queuedAfter{};
    double initial{};
    Effects effects;
    std::atomic<unsigned> fxVersion{},nextVersion{};
    std::atomic<bool> quit{};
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
