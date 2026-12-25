// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <algorithm>
#include <atomic>
#include <cstring>
#include <memory>
#include <mutex>
#include "lan/timing.h"

namespace pm::lan {
// Interleaved 48 kHz stereo. Exactly one writer and one reader per pipe.
// The network thread can never hold the WASAPI callback up.
class AudioPipe {
public:
    // The first sample's intended presentation time on the host's
    // 48 kHz clock. Generation zero denotes a plain, untimed PCM pipe.
    struct Stamp {unsigned due{},generation{};};
private:
    friend class Room;
    // Only host workers take this lock. A replacement host may start while
    // the previous one is still returning from a network or device call.
    std::mutex hostOwner;
    static constexpr unsigned capacity=16384;
    std::unique_ptr<float[]> data=std::make_unique_for_overwrite<float[]>(capacity*2);
    std::unique_ptr<Stamp[]> stamps=std::make_unique<Stamp[]>(capacity);
    std::atomic<unsigned> head{},tail{};
public:
    std::atomic<bool> active{};
    // Only the room writes targetMs. Output reports its device queue.
    std::atomic<unsigned> targetMs{},outputMs{30};
    std::atomic<unsigned> audienceMs{},appliedMs{};
    bool push(const float* src,unsigned frames)noexcept{return push(src,frames,{});}
    bool push(const float* src,unsigned frames,Stamp stamp)noexcept{
        auto start=head.load(std::memory_order_relaxed);
        if(frames>capacity-(start-tail.load(std::memory_order_acquire)))return false;
        unsigned pos=start%capacity,first=std::min(frames,capacity-pos);
        std::memcpy(data.get()+pos*2,src,first*2*sizeof(float));
        if(frames>first)std::memcpy(data.get(),src+first*2,(frames-first)*2*sizeof(float));
        for(unsigned i=0;i<frames;++i)
            stamps[(start+i)%capacity]={stamp.due+i,stamp.generation};
        head.store(start+frames,std::memory_order_release);
        return true;
    }
    unsigned available()const noexcept{
        return head.load(std::memory_order_acquire)-tail.load(std::memory_order_relaxed);
    }
    // Only the reader may discard old audio or reset the latency.
    unsigned read(float* dst,unsigned frames,Stamp* stamp=nullptr)noexcept{
        auto start=tail.load(std::memory_order_relaxed);
        frames=std::min(frames,head.load(std::memory_order_acquire)-start);
        if(stamp&&frames)*stamp=stamps[start%capacity];
        if(dst&&frames){
            unsigned pos=start%capacity,first=std::min(frames,capacity-pos);
            std::memcpy(dst,data.get()+pos*2,first*2*sizeof(float));
            if(frames>first)std::memcpy(dst+first*2,data.get(),(frames-first)*2*sizeof(float));
        }
        tail.store(start+frames,std::memory_order_release);
        return frames;
    }
    // A seek or device restart may leave the end of the old packet in
    // the pipe. Never splice it into the first packet of the new stream.
    bool readMusic(float* dst,unsigned frames,Stamp& stamp)noexcept{
        auto start=tail.load(std::memory_order_relaxed);
        if(!frames||available()<frames)return false;
        auto generation=stamps[(start+frames-1)%capacity].generation;
        unsigned old=0;
        while(old<frames&&stamps[(start+old)%capacity].generation!=generation)++old;
        if(old){read(nullptr,old);return false;}
        auto first=stamps[start%capacity];
        auto last=stamps[(start+frames-1)%capacity];
        if(generation&&std::abs(double(int32_t(last.due-first.due-frames+1)))>96){
            // Changing the delay, pausing or losing data can break the
            // timeline inside a packet. Preserve the old tail and start
            // the following packet at its own timestamp, never in the gap.
            for(unsigned i=1;i<frames;++i){
                auto prior=stamps[(start+i-1)%capacity].due;
                auto next=stamps[(start+i)%capacity].due;
                if(std::abs(double(int32_t(next-prior-1)))<=96)continue;
                read(dst,i,&stamp);
                std::fill_n(dst+2*i,2*(frames-i),0.f);
                return true;
            }
        }
        return read(dst,frames,&stamp)==frames;
    }
    void clear()noexcept{read(nullptr,capacity);}
};

// One read-ahead cursor on the existing decoded stereo ring. The device is
// always the owner of the playhead. Changing a network budget changes only
// how much *future* music to send, never the PCM heard on either endpoint.
class MusicSendAhead {
    unsigned sent{},startup{};
    bool padded{};
public:
    void reset(unsigned lead=0)noexcept{sent=0;startup=lead;padded=false;}
    // Silence is permitted only at device start (or after a seek), while
    // the first packets are travelling. Joining a running track never primes.
    unsigned prepare(AudioPipe& pipe,unsigned time,unsigned count,unsigned lead,
                     unsigned generation,unsigned index,unsigned offset,unsigned end,
                     unsigned serial,auto blockAt,unsigned* firstSignal=nullptr)noexcept{
        unsigned wait=std::min(startup,count);
        unsigned budget=count+lead;
        unsigned goal=budget>startup?budget-startup:0;
        // Bound work on a callback even when a slow peer joins mid-song.
        goal=std::min(goal,sent+count+2*timing::packet);
        unsigned skip=sent+offset;
        while(sent<goal&&index!=end){
            auto& block=blockAt(index++);
            if(block.serial!=serial)break;
            if(!block.count){
                // Flush the last partial Opus packet and encoder lookahead.
                if(!padded){
                    static constexpr float silence[4*timing::packet]{};
                    padded=pipe.push(silence,2*timing::packet,{time+startup+sent,generation});
                }
                break;
            }
            if(skip>=block.count){skip-=block.count;continue;}
            unsigned take=std::min(block.count-skip,goal-sent);
            if(!pipe.push(block.samples.data()+2*skip,take,{time+startup+sent,generation}))break;
            if(firstSignal&&!*firstSignal)for(unsigned i=0;i<take;++i){
                auto p=block.samples.data()+2*(skip+i);
                if(std::abs(p[0])>.0001f||std::abs(p[1])>.0001f){
                    *firstSignal=time+startup+sent+i;break;
                }
            }
            sent+=take;skip=0;
        }
        startup-=wait;
        return wait;
    }
    void consumed(unsigned count)noexcept{sent-=std::min(sent,count);}
};
}
