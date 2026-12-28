// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <atomic>
#include <filesystem>
#include <memory>
#include <vector>
#include <functional>
#include <cstdint>

namespace pm {
class PlaybackReader;
namespace vocals {
enum class Mode : unsigned { Off, All, Lead };
enum class Status { Off, Preparing, Ready, Cpu, DownloadError, EngineError };
inline bool failed(Status s){return s==Status::DownloadError||s==Status::EngineError;}
inline constexpr unsigned frames=284160, overlap=frames/4, step=frames-overlap;
struct Segment {
    int64_t start{};
    unsigned count{};
    std::vector<float> pcm,voice;
    std::atomic<bool> done{},cancel{};
};
// Engine requests originate on the UI thread. The decoder only submits PCM
// and reads completed, immutable windows. No model I/O in the audio callback.
class Engine {
    struct Impl;
    std::unique_ptr<Impl> impl;
public:
    Engine(std::filesystem::path dir,std::function<void()> notify);
    ~Engine();
    void select(Mode mode);
    unsigned session() const;
    Status status() const;
    bool submit(const std::shared_ptr<Segment>& job,unsigned session);
};
class Track {
    unsigned epoch{};
    int64_t next{};
    float wet{};
    bool tail{},pendingEnd{};
    std::vector<std::shared_ptr<Segment>> windows;
    void append(Engine&,const float*,unsigned,int64_t);
public:
    ~Track(){clear();}
    bool audible()const{return wet>0;}
    bool ready()const{return !windows.empty()&&windows.front()->done.load();}
    void clear();
    void prepare(Engine&,PlaybackReader&,bool preview);
    void cue(Engine&,const std::vector<float>&);
    float sample(int64_t frame,int channel) const;
    void apply(float*,unsigned,int64_t,float);
};
}
}
