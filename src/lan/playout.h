// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "lan/timing.h"
#include <atomic>
#include <memory>

namespace pm::lan {
// When even the maximum common lead would discard every packet on a
// distant link, preserve audible music on that endpoint. Do not add this
// excess to the host, other singers, or the clock used for live speech.
struct ListenerDelay {
    static constexpr unsigned grace=120;
    timing::RoomDelay overflow;
    unsigned common{},received{},longest{},second{},measured{},outputBudget{};
    // Positive means later than the estimated host beat. Keep this entirely
    // separate from the four-timestamp clock and the live voice path.
    int correction{};
    int localOffset()const noexcept{return int(overflow.target)+correction;}
    unsigned musicTarget()const noexcept{return unsigned(int(common)+localOffset());}
    // Ping probes can miss queued audio or a busy decoder. Measure elapsed
    // time from the host's scheduled source frame to arrival. Only request
    // extra time for repeated shortfalls, never a single stalled read.
    void observe(int ahead)noexcept{
        constexpr int scale=timing::framesPerMs;
        if(!common||ahead< -2000*scale||ahead>=int(common)*scale)return;
        auto elapsed=unsigned(int(common)*scale-ahead+scale-1)/scale;
        ++received;
        second=std::max(second,std::min(longest,elapsed));
        longest=std::max(longest,elapsed);
    }
    // Validate the host stamp before adding our own fallback. A large
    // local buffer must not cause the next valid packet to be rejected.
    bool schedule(unsigned& due,unsigned hostFrame)noexcept{
        constexpr auto scale=timing::framesPerMs;
        int ahead=int32_t(due-hostFrame);
        observe(ahead);
        if(ahead>int((timing::maxDelay+grace)*scale)||ahead< -2000*int(scale))return false;
        // Lateness is relative to the adjusted local playout slot. Preserve
        // modular timestamps even for a negative correction across wrap.
        auto localDue=due+unsigned(localOffset())*scale;
        if(int32_t(localDue-hostFrame)<-100*int(scale))return false;
        due=localDue;
        return true;
    }
    unsigned update(unsigned target,unsigned rtt,unsigned jitter,unsigned device,double time,int offset=0){
        // One callback plus a small decode margin. Report only the amount
        // missing from the existing RTT and jitter estimate. The host then
        // gives all devices the same additional time, including live mics.
        if(received>=8&&target==common)measured=second+16;
        else if(!received)measured=0;
        longest=second=received=0;
        common=target;
        auto estimate=timing::lead(rtt,jitter,0);
        auto reserve=measured>estimate?std::min(160u,measured-estimate):0u;
        // A manual advance must leave the same jitter and decode margin as
        // automatic mode. Ask the host for enough lead before applying it.
        // Never create a sync-limit warning or local overflow just to pay
        // for an advance that the shared schedule cannot accommodate.
        offset=std::clamp(offset,-timing::maxMusicOffset,timing::maxMusicOffset);
        auto required=estimate+device+reserve;
        auto available=required<timing::maxDelay?timing::maxDelay-required:0u;
        auto advance=std::min(unsigned(std::max(0,-offset)),available);
        outputBudget=std::min(timing::maxDelay,device+reserve+advance);
        auto spill=overflow.update(target==timing::maxDelay&&required>target?required-target:0,time);
        if(!target)correction=0;
        else if(offset>=0)correction=offset;
        else if(target>=required+advance)correction=-int(advance);
        else correction=std::clamp(correction,-int(target>required?target-required:0),0);
        return spill;
    }
};

// One producer (the room worker), one consumer (WASAPI). Times are host
// presentation frames, independent of packet arrival order and clock epoch.
class MusicPlayout {
    static constexpr unsigned frames=timing::packet;
    // Cover the maximum host and local leads during a route recovery.
    static constexpr unsigned capacity=(2*timing::maxDelay+ListenerDelay::grace+timing::maxMusicOffset)*timing::framesPerMs/frames+2;
    struct Block {unsigned due;bool replaces;float pcm[frames*2];};
    std::unique_ptr<Block[]> blocks=std::make_unique_for_overwrite<Block[]>(capacity);
    std::atomic<uint64_t> head{},tail{},discard{};
    double offset{},step=1;
    bool continuous{};
    unsigned next{}; // producer only
    bool anchored{};
public:
    void clear()noexcept{
        anchored=false;
        discard.store(head.load(std::memory_order_relaxed),std::memory_order_release);
    }
    bool push(const float* pcm,unsigned due)noexcept{
        auto h=head.load(std::memory_order_relaxed);
        if(h-tail.load(std::memory_order_acquire)>=capacity)return false;
        auto& block=blocks[h%capacity];
        block.due=due;
        block.replaces=anchored&&int32_t(due-next)<-96;
        anchored=true;next=due+frames;
        std::copy_n(pcm,frames*2,block.pcm);
        head.store(h+1,std::memory_order_release);
        return true;
    }
    // 'time' includes the output queue. Silence occupies future space,
    // expired samples are skipped. Never replay a backlog after a VPN stall.
    unsigned mix(float* out,unsigned count,unsigned time)noexcept{
        std::fill_n(out,2*count,0.f);
        auto r=tail.load(std::memory_order_relaxed);
        auto first=discard.load(std::memory_order_acquire);
        auto end=head.load(std::memory_order_acquire);
        if(r<first){r=first;offset=0;continuous=false;}
        unsigned pos=0,audible=0;
        while(pos<count&&r<end){
            // A shorter room delay overwrites future host slots. Stop
            // at the very same sample, including mid-callback overlaps.
            unsigned until=count;
            for(auto j=r+1;j<end;++j){
                auto& newer=blocks[j%capacity];
                if(!newer.replaces)continue;
                auto at=int32_t(newer.due-time);
                if(at<=int(pos)){r=j;offset=0;continuous=false;until=count;}
                else until=std::min(until,unsigned(at));
            }
            auto& block=blocks[r%capacity];
            double late=double(int32_t(time+pos-block.due))-offset;
            if(!continuous||std::abs(late)>384){
                if(late<0){
                    continuous=false;
                    pos+=std::min(until-pos,unsigned(std::ceil(-late)));
                    if(pos>=until)continue;
                }else if(late>=1)offset+=std::floor(late);
                step=1;
            }else{
                // Correct slow clock drift over the next half second.
                // Small sub-millisecond fluctuations do not alter the audio.
                step=1+(std::abs(late)<24?0:std::clamp(late/24000.,-.002,.002));
            }
            if(offset>=frames){++r;offset=0;continuous=false;continue;}
            continuous=true;
            while(pos<until&&offset<frames){
                auto at=unsigned(offset);
                float fraction=float(offset-at);
                for(unsigned ch=0;ch<2;++ch){
                    float a=block.pcm[2*at+ch],b=block.pcm[2*std::min(at+1,frames-1)+ch];
                    out[2*pos+ch]=a+(b-a)*fraction;
                }
                ++pos;++audible;offset+=step;
            }
            if(offset>=frames){++r;offset-=frames;}
        }
        if(pos<count){continuous=false;offset=0;}
        tail.store(r,std::memory_order_release);
        return audible;
    }
};
}
