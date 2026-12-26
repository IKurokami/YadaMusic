#pragma once
#include "platform.h"
#include <psapi.h>
#include <cstdio>

namespace pm::footprint {
// Explicit diagnostics only. Never put heap walks in the latency trials.
inline FILE* log{};
inline bool walk{};
inline void open(){
    if(!GetEnvironmentVariableW(L"YADAMUSIC_MEMORY_REPORT",nullptr,0))return;
    wchar_t path[32768];
    auto n=GetEnvironmentVariableW(L"YADAMUSIC_MEMORY_REPORT",path,DWORD(std::size(path)));
    if(!n||n>=std::size(path)||_wfopen_s(&log,path,L"wx")||!log)return;
    walk=GetEnvironmentVariableW(L"YADAMUSIC_MEMORY_HEAP",nullptr,0)!=0;
    fputs("phase,qpc,private,privateWS,localGPU,nonLocalGPU,adapterDedicatedCapacity,swap,pages,scene,glass,art,transfer,video,layouts,formats,paths,tracks,trackBytes,pendingArt,heapBusy,heapBlocks\n",log);
}
inline void close(){if(log)fclose(std::exchange(log,nullptr));}
struct Sample {
    uint64_t local=UINT64_MAX,nonlocal=UINT64_MAX;
    size_t dedicated{};
    size_t swap{},pages{},scene{},glass{},art{},transfer{},video{},layouts{},formats{},paths{};
    void write(const char* phase)const{
        if(!log)return;
        PROCESS_MEMORY_COUNTERS_EX2 m{sizeof(m)};
        LARGE_INTEGER now;QueryPerformanceCounter(&now);
        GetProcessMemoryInfo(GetCurrentProcess(),reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&m),sizeof(m));
        size_t busy=0,blocks=0;
        if(walk&&(!strcmp(phase,"settled")||!strcmp(phase,"minimized")||!strcmp(phase,"beforeClose"))){
            // No allocations, logging or callbacks while the heap is locked.
            auto heap=GetProcessHeap();
            if(HeapLock(heap)){
                PROCESS_HEAP_ENTRY item{};
                while(HeapWalk(heap,&item)){
                    if(item.wFlags&PROCESS_HEAP_ENTRY_BUSY){busy+=item.cbData;++blocks;}
                }
                HeapUnlock(heap);
            }
        }
        fprintf(log,"%s,%lld,%zu,%zu,%lld,%lld,%zu,%zu,%zu,%zu,%zu,%zu,%zu,%zu,%zu,%zu,%zu,%zu,%zu,%zu,%zu,%zu\n",
            phase,now.QuadPart,m.PrivateUsage,m.PrivateWorkingSetSize,static_cast<long long>(local),
            static_cast<long long>(nonlocal),dedicated,swap,pages,scene,glass,art,transfer,video,layouts,formats,paths,
            tracks,trackBytes,pendingArt,busy,blocks);
    }
    static inline size_t tracks{},trackBytes{},pendingArt{};
};
}
