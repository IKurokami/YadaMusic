// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>

namespace pm {
// One main callback writes, one secondary callback reads. A route change
// can leave a write in flight. Tag its frames instead of resetting either
// cursor from the control thread or waiting for a callback to finish.
class AuxOutput {
    struct Frame {float left,right;unsigned stream;};
    static constexpr unsigned capacity=4096,period=480; // 10 ms at 48 kHz
    std::array<Frame,capacity> ring;
    std::atomic<uint64_t> head{},tail{},discardBefore{};
public:
    struct Route {unsigned stream{};bool cue{};};
    static_assert(std::atomic<uint64_t>::is_always_lock_free&&std::atomic<Route>::is_always_lock_free);

    void push(Route route,const float* samples,unsigned frames)noexcept{
        auto w=head.load(std::memory_order_relaxed);
        if(frames>capacity-(w-tail.load(std::memory_order_acquire))){
            // The reader alone can release its slots. Drop this block and
            // ask it to discard the backlog after a stall.
            discardBefore.store(w,std::memory_order_release);
            return;
        }
        for(unsigned i=0;i<frames;++i){
            auto& f=ring[(w+i)%capacity];
            if(route.cue)f={samples[i],samples[i],route.stream};
            else f={samples[2*i],samples[2*i+1],route.stream};
        }
        head.store(w+frames,std::memory_order_release);
    }

    void read(unsigned stream,float* stereo,unsigned frames)noexcept{
        auto r=std::max(tail.load(std::memory_order_relaxed),discardBefore.load(std::memory_order_acquire));
        auto w=head.load(std::memory_order_acquire);
        // Independent clocks can drift. Stay within two periods of live.
        if(w-r>uint64_t(frames)+2*period)r=w-frames-period;
        unsigned done=0;
        while(r<w&&done<frames){
            const auto& f=ring[r++%capacity];
            if(f.stream!=stream)continue;
            stereo[2*done]=f.left;
            stereo[2*done+1]=f.right;
            ++done;
        }
        tail.store(r,std::memory_order_release);
        std::fill_n(stereo+2*done,2*(frames-done),0.f);
    }
};
}
