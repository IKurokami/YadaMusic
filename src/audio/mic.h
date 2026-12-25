#pragma once
#include <atomic>
#include <functional>
#include <memory>
#include <string>

namespace pm {
// Single control owner. An explicit enable request is the only way to open
// capture. The output callback mixes locally after the room broadcast.
class Microphone {
    struct Impl;
    std::unique_ptr<Impl> impl;
public:
    static constexpr float maxMonitorGain=4.f;
    enum class State:unsigned {Off,Starting,Live,Failed,Closed};
    struct Status {
        unsigned generation{};
        State state{};
        bool enabled()const{return state==State::Starting||state==State::Live;}
        bool operator==(const Status&)const=default;
    };
    using Changed=std::function<void(Status)>;
    enum Effect:unsigned { VoiceEq=1,Echo=2,Talkover=4 };
    std::atomic<unsigned> effects{};
    void toggle(Effect option){effects.fetch_xor(option,std::memory_order_relaxed);}
    explicit Microphone(Changed changed={});
    ~Microphone();
    // Empty follows Windows. Changing a live or starting input keeps it enabled.
    void setDevice(std::wstring id);
    // Non-blocking. Off gates the audio immediately, even during startup.
    void enable(bool on);
    void close(); // Join only at owner shutdown.
    Status status()const noexcept;
    bool active()const;
    bool failed()const;
    // Reader thread only, like mix(). Also releases stale capture frames.
    unsigned available()const noexcept;
    void mix(float* stereo,unsigned frames,float gain)noexcept;
};
}
