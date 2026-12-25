// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "audio/beat.h"

namespace pm {
// A stream has no offline overview. Collect peaks and onset strengths
// from the active decoder only, before the tempo and mixer processing.
struct DeckTrace {
    static constexpr int hz=100;
    const Id id;
    explicit DeckTrace(Id track):id(track){onsets.values.reserve(6000);}
    void push(int64_t frame,const float* pcm,unsigned n){
        if(!n||frame<0)return;
        std::lock_guard lock(mutex);
        if(frame!=next){
            first=frame/bucket;last=first-1;
            onsets.values.clear();
            onsets.energy=onsets.previous=0;onsets.pending=0;
        }
        if(onsets.values.empty()&&!onsets.pending)onsets.origin=double(frame)/Audio::rate;
        onsets.push(pcm,n);
        next=frame+n;
        for(unsigned i=0;i<n;++i){
            auto tick=(frame+i)/bucket;
            auto& peak=peaks[tick%capacity];
            if(tick!=last){last=tick;peak=0;}
            peak=std::max({peak,std::abs(pcm[i*2]),std::abs(pcm[i*2+1])});
        }
        first=std::max(first,last+1-capacity);
    }
    // The output callback never touches this buffer. Leave all analysis
    // to a worker after copying only the peak and onset measurements.
    bool read(std::vector<float>& dest,double& origin,Onsets* analyze){
        dest.reserve(capacity);
        std::unique_lock lock(mutex,std::try_to_lock);
        if(!lock||last<first)return false;
        origin=double(first)/hz;
        dest.resize(size_t(last-first+1));
        for(auto i=first;i<=last;++i)dest[i-first]=peaks[i%capacity];
        if(!analyze||onsets.values.size()<2000)return false;
        *analyze=onsets;
        onsets.values.clear();
        onsets.energy=onsets.previous=0;onsets.pending=0;
        return true;
    }
private:
    static constexpr int bucket=Audio::rate/hz;
    static constexpr int64_t capacity=10*hz;
    std::array<float,capacity> peaks{};
    int64_t first{},last=-1,next=-1;
    Onsets onsets;
    std::mutex mutex;
};
}
