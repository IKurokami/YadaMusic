// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace pm::lan {
// Four monotonic timestamps, in ms. All offsets and elapsed times use
// modular subtraction. The machines need neither wall time nor a shared epoch.
struct LinkTiming {
    double rtt=-1,jitter{},best{},fraction{};
    unsigned probe{},offset{},samples{};
    bool pending{};
    void sent(unsigned tick){probe=tick;pending=true;}
    bool received(unsigned echo,unsigned arrival,unsigned reply,unsigned tick){
        if(!pending||echo!=probe)return false;
        pending=false;
        unsigned elapsed=tick-probe,processing=reply-arrival;
        if(elapsed>2500||processing>elapsed)return false;
        unsigned path=elapsed-processing;
        if(path>2000)return false;
        unsigned candidate=probe+path/2-arrival; // host time minus guest time
        if(!samples){
            offset=candidate;rtt=best=path;
        }else{
            double delta=double(path)-rtt;
            jitter+=.25*(std::abs(delta)-jitter);
            rtt+=.2*delta;
            // Prefer the least queued exchanges. Let the floor rise when
            // the route changes, and never jump on a single stalled TCP read.
            best=std::min(double(path),best+std::max(1.,.06*(path-best)));
            if(path<=best+std::clamp(.5*jitter,4.,20.)){
                auto error=int32_t(candidate-offset);
                if(std::abs(double(error))>100){offset=candidate;fraction=0;}
                else{
                    // Keep the fractional part of the filtered offset. Rounding
                    // every update on its own loses repeated 1 to 2 ms corrections.
                    fraction+=(samples<4?.5:.2)*(error-fraction);
                    auto whole=std::lround(fraction);
                    offset+=unsigned(whole);
                    fraction-=whole;
                }
            }
        }
        ++samples;
        return true;
    }
};
struct Latency {
    int rtt=-1;
    unsigned jitter{},music{},extra{};
    bool limited{};
    int correction{}; // Applied music and lyric adjustment on this endpoint, in ms.
    unsigned audience{}; // Local presentation offset for incoming vocals only.
    bool operator==(const Latency&)const=default;
};

namespace timing {
constexpr unsigned maxDelay=800,voiceFrame=10,packet=960,framesPerMs=48;
constexpr int maxMusicOffset=120; // Personal correction in either direction, in ms.
inline unsigned minimumLead(unsigned rtt,unsigned output){
    // One stereo packet and its encoder lookahead, before any jitter margin.
    return (rtt+1)/2+27+output;
}
inline unsigned tick(double seconds){return unsigned(uint64_t(seconds*1000));}
inline unsigned frameAt(double seconds){return unsigned(uint64_t(seconds*48000));}
inline unsigned jitterBuffer(unsigned jitter){
    return std::clamp(10u+2*jitter,10u,60u);
}
// The backing stream is sent ahead of the beat. A live voice can only be
// sent *after* that beat. Budget a separate presentation offset for listeners
// (one network leg from a host, two when relaying a guest to another guest).
constexpr unsigned maxAudience=600;
inline unsigned audienceLead(unsigned rtt,unsigned jitter,unsigned output,bool relayed){
    unsigned flight=relayed?rtt:(rtt+1)/2;
    unsigned margin=34+jitterBuffer(jitter)+(relayed?10:0);
    return std::min(maxAudience,((flight+output+margin+19)/20)*20);
}
inline unsigned voiceWait(int elapsed,unsigned backing,int localMusic,unsigned jitter,unsigned output){
    // elapsed is relative to the captured beat on the common host clock.
    // Local monitoring bypasses this path. A singer hears a partner live.
    if(!backing||localMusic<=0)return jitterBuffer(jitter);
    return unsigned(std::clamp(localMusic-elapsed-int(output),0,int(maxAudience)));
}
// Reserve one Opus packet, encoder lookahead, a callback and scheduling
// margin, then allow for network travel, measured jitter and the endpoint.
inline unsigned lead(unsigned rtt,unsigned jitter,unsigned output){
    // A new link has no jitter history. Leave up to two more packets
    // on long routes. Measured jitter replaces this allowance as it grows.
    auto reserve=std::min(rtt/8,2*packet/framesPerMs);
    return (rtt+1)/2+std::min(44u+std::max(reserve,3*jitter),240u)+output;
}
inline unsigned extra(unsigned target,unsigned output){
    return target>output?std::min(maxDelay,target-output):0;
}
struct RoomDelay {
    unsigned target{};
    double lowerSince{};
    // Increase immediately when necessary, release a stable excess slowly.
    // Never make the schedule depend on who has a live microphone.
    unsigned update(unsigned required,double time){
        unsigned want=std::min(maxDelay,((required+19)/20)*20);
        if(!want||want>target){target=want;lowerSince=0;}
        else if(want+40<=target){
            if(!lowerSince)lowerSince=time;
            if(time-lowerSince>=6){target=want;lowerSince=0;}
        }else lowerSince=0;
        return target;
    }
};
// Smooth callback wake-up jitter against the actual audio sample count.
// Long gaps (pause, device restart or starvation) establish a new epoch.
struct FrameClock {
    unsigned next{};
    bool valid{};
    unsigned advance(unsigned observed,unsigned count)noexcept{
        int delta=int32_t(observed-next);
        unsigned start=observed;
        if(valid&&std::abs(double(delta))<1200)
            start=next+std::clamp(delta/16,-12,12);
        next=start+count;valid=true;
        return start;
    }
};
}
}
