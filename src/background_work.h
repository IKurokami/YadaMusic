// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <windows.h>

namespace pm {
// Scoped to a single job. The same worker can service an interactive
// request next. Leave host policy intact if Windows cannot read it.
class BackgroundWork {
public:
    enum class Kind { BulkRead, Maintenance };
    explicit BackgroundWork(Kind kind) noexcept {
        auto thread=GetCurrentThread();
        if(GetThreadInformation(thread,ThreadMemoryPriority,&memory,sizeof(memory))&&
            memory.MemoryPriority>MEMORY_PRIORITY_BELOW_NORMAL){
            MEMORY_PRIORITY_INFORMATION lower{MEMORY_PRIORITY_BELOW_NORMAL};
            restoreMemory=SetThreadInformation(thread,ThreadMemoryPriority,&lower,sizeof(lower))!=FALSE;
        }
        // Indexing files can be user initiated. Reserve EcoQoS for
        // housekeeping with no foreground latency requirement.
        if(kind==Kind::Maintenance&&
            GetThreadInformation(thread,ThreadPowerThrottling,&power,sizeof(power))&&
            !(power.ControlMask&THREAD_POWER_THROTTLING_EXECUTION_SPEED)){
            auto eco=power;
            eco.ControlMask|=THREAD_POWER_THROTTLING_EXECUTION_SPEED;
            eco.StateMask|=THREAD_POWER_THROTTLING_EXECUTION_SPEED;
            restorePower=SetThreadInformation(thread,ThreadPowerThrottling,&eco,sizeof(eco))!=FALSE;
        }
    }
    ~BackgroundWork(){
        auto thread=GetCurrentThread();
        if(restorePower)SetThreadInformation(thread,ThreadPowerThrottling,&power,sizeof(power));
        if(restoreMemory)SetThreadInformation(thread,ThreadMemoryPriority,&memory,sizeof(memory));
    }
    BackgroundWork(const BackgroundWork&)=delete;
    BackgroundWork& operator=(const BackgroundWork&)=delete;
private:
    MEMORY_PRIORITY_INFORMATION memory{};
    THREAD_POWER_THROTTLING_STATE power{THREAD_POWER_THROTTLING_CURRENT_VERSION,0,0};
    bool restoreMemory{},restorePower{};
};
}
