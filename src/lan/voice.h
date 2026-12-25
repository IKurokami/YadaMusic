// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "lan/room.h"
#include <functional>

namespace pm::lan {
// Independent local playback workers for guest music and the voice mix.
// The owner keeps the mix callback's state alive through destruction.
class RoomOutput {
    struct Impl;
    std::unique_ptr<Impl> impl;
public:
    enum class Kind { Music, Voice };
    using Mix=std::function<void(float*,unsigned)>;
    RoomOutput(Kind,Mix);
    ~RoomOutput();
    void setDevice(std::wstring id);
    bool start();
    unsigned outputMs()const;
};

// All encoding/decoding and routing happens on the room worker. Only the
// local UI can open capture. Neither the music stream nor broadcast tap
// contains voice audio, so a sender never receives their own voice back.
class VoiceChat {
    struct Impl;
    std::unique_ptr<Impl> impl;
public:
    explicit VoiceChat(VoiceIO);
    ~VoiceChat();
    void setDevices(std::wstring voiceId,std::wstring micId);
    bool enable(bool);
    Microphone::State state()const;
    bool enabled()const;
    bool monitor(bool,float gain=1.f);
    bool monitoring()const;
    void setBoost(VoiceBoost);
    float micPeak()const;
    bool failed()const;
    void volume(float);
    unsigned outputMs()const;
    static unsigned tick(){return unsigned(uint64_t(now()*1000));}
    struct Packet {unsigned stamp{},backing{};std::string opus;};
    Packet capture(unsigned hostTime,unsigned backing);
    bool receive(unsigned id,std::string_view opus,unsigned waitMs,int db=0,bool aligned=false);
    bool receiveGain(unsigned id,std::string_view opus,unsigned waitMs,float gain,bool aligned=false);
    void silence(unsigned id);
    void pump();
};
}
