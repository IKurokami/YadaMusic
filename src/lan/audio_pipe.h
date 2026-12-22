// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <algorithm>
#include <atomic>
#include <cstring>
#include <memory>

namespace pm::lan {
// Interleaved 48 kHz stereo. Exactly one writer and one reader per pipe.
// The network thread can never hold the WASAPI callback up.
class AudioPipe {
    static constexpr unsigned capacity=16384;
    std::unique_ptr<float[]> data=std::make_unique_for_overwrite<float[]>(capacity*2);
    std::atomic<unsigned> head{},tail{};
public:
    std::atomic<bool> active{};
    bool push(const float* src,unsigned frames)noexcept{
        auto start=head.load(std::memory_order_relaxed);
        if(frames>capacity-(start-tail.load(std::memory_order_acquire)))return false;
        unsigned pos=start%capacity,first=std::min(frames,capacity-pos);
        std::memcpy(data.get()+pos*2,src,first*2*sizeof(float));
        if(frames>first)std::memcpy(data.get(),src+first*2,(frames-first)*2*sizeof(float));
        head.store(start+frames,std::memory_order_release);
        return true;
    }
    unsigned available()const noexcept{
        return head.load(std::memory_order_acquire)-tail.load(std::memory_order_relaxed);
    }
    // Only the reader may discard old audio or reset the latency.
    unsigned read(float* dst,unsigned frames)noexcept{
        auto start=tail.load(std::memory_order_relaxed);
        frames=std::min(frames,head.load(std::memory_order_acquire)-start);
        if(dst&&frames){
            unsigned pos=start%capacity,first=std::min(frames,capacity-pos);
            std::memcpy(dst,data.get()+pos*2,first*2*sizeof(float));
            if(frames>first)std::memcpy(dst+first*2,data.get(),(frames-first)*2*sizeof(float));
        }
        tail.store(start+frames,std::memory_order_release);
        return frames;
    }
    void clear()noexcept{read(nullptr,capacity);}
};
}
