#pragma once
#include <cstdint>
#include <algorithm>
#include <atomic>
#include <memory>
#include <unordered_map>

namespace pm::residency {
inline constexpr size_t MiB=1024*1024;
inline constexpr size_t covers=40*MiB, handoff=4*MiB, decoding=16*MiB;
enum class State {Uninitialized,Initializing,Active,Idle,Evictable,Released};

// The owner decides when it is safe to evict. Timestamps are monotonic.
// A new use invalidates any pending expiry without a timer per resource.
struct Lifetime {
    State state=State::Uninitialized;
    uint64_t last{};
    void start(){state=State::Initializing;}
    void touch(uint64_t at){last=at;state=State::Active;}
    void idle(){if(state==State::Active)state=State::Idle;}
    bool expire(uint64_t at,uint64_t delay){
        if(state==State::Idle&&at>=last&&at-last>=delay)state=State::Evictable;
        return state==State::Evictable;
    }
    void release(){state=State::Released;}
};

// The window thread owns admission and completion. Workers only read the
// cancellation flag. Keep the charge until the completion actually runs.
class Artwork {
public:
    struct Job {
        size_t bytes{};
        unsigned seen{};
        std::atomic<bool> obsolete{};
    };
    using Ticket=std::shared_ptr<Job>;
private:
    std::unordered_map<uint64_t,Ticket> jobs;
    size_t used{};
public:
    size_t bytes()const{return used;}
    void seen(uint64_t key,unsigned frame){
        if(auto it=jobs.find(key);it!=jobs.end())it->second->seen=frame;
    }
    Ticket admit(uint64_t key,int edge,unsigned frame,bool current){
        if(edge<1||edge>2048||jobs.contains(key)||jobs.size()>=32)return {};
        size_t amount=size_t(edge)*edge*4;
        // One current player cover may bypass a saturated thumbnail queue.
        if(used+amount>decoding+(current?decoding:0))return {};
        auto job=std::make_shared<Job>();
        job->bytes=amount;job->seen=frame;
        jobs.emplace(key,job);used+=amount;
        return job;
    }
    void finish(uint64_t key){
        if(auto it=jobs.find(key);it!=jobs.end()){
            used-=it->second->bytes;jobs.erase(it);
        }
    }
    void retire(unsigned frame,uint64_t current,bool minimized=false){
        for(auto& [key,j]:jobs){
            if((key&0x7fffffffffffffffull)==current)continue;
            if(minimized||frame-j->seen>3)j->obsolete.store(true,std::memory_order_relaxed);
        }
    }
};
}
