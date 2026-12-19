#pragma once
#include "models/playback_queue.h"

namespace pm {
// One recovery belongs to the audio load that failed. Skipped tracks survive
// automatic advances until playback makes progress, even with Repeat all.
struct PlaybackRecovery {
    enum class Step { Idle, Retry, Advance, Finish };
    enum class Fault { Unavailable, Temporary, Output, Throttled };
    Step step=Step::Idle;
    unsigned generation{},attempts{};
    double due{},lastPosition{};
    Ids skipped;

    void plan(unsigned serial,Id id,double position,Fault fault,double clock,double retryAt=0){
        generation=serial;step=Step::Idle;
        // Opening a decoder or playing the same few frames over and over
        // is not sufficient progress to reset the retry budget.
        if(position>=lastPosition+8){attempts=0;skipped.clear();}
        lastPosition=position;
        constexpr double delays[]={.45,1.5,3.,6.,12.,20.};
        if(fault!=Fault::Unavailable&&attempts<(fault==Fault::Output?std::size(delays):2)){
            step=Step::Retry;
            due=clock+delays[attempts++];
            if(fault==Fault::Throttled)due=std::max(due,retryAt>clock?retryAt:clock+60);
            return;
        }
        // A silent endpoint or a server-wide cooldown affects the whole
        // queue. Never walk through the listener's songs in either case.
        if(fault==Fault::Output||fault==Fault::Throttled||skipped.size()>=5)return;
        if(!std::ranges::contains(skipped,id))skipped.push_back(id);
        attempts=0;lastPosition=0;
        step=Step::Advance;due=clock+.14;
    }
    bool valid(unsigned serial,bool playing)const{
        return step!=Step::Idle&&generation==serial&&playing;
    }
    std::optional<size_t> next(const PlaybackQueue& playback)const{
        if(playback.cursor>=playback.queue.size())return {};
        const auto n=playback.queue.size();
        auto end=playback.repeat==1?n+playback.cursor:n;
        for(auto i=playback.cursor+1;i<end;++i){
            auto id=playback.queue[i%n];
            if(id&&std::ranges::find(skipped,id)==skipped.end())return i%n;
        }
        return {};
    }
};
}
