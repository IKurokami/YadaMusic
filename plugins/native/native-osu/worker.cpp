// SPDX-License-Identifier: GPL-3.0-only
#include <windows.h>
#include <cstring>
#include <iterator>
#include <cstdlib>
#include <cwchar>
#include <string>
#include "../../sdk/yada_surface.h"

// Keep process-wide renderer and Rayon lifetimes out of the player. The host
// has already verified and pinned the executable and DLL in this directory.
int wmain(int argc,wchar_t** argv){
    if(argc!=5)return 2;
    HANDLE handles[4]{};
    for(int i=0;i<4;++i){
        wchar_t* end{};
        auto n=std::wcstoull(argv[i+1],&end,10);
        if(!n||!end||*end)return 2;
        handles[i]=reinterpret_cast<HANDLE>(n);
        if(!SetHandleInformation(handles[i],HANDLE_FLAG_INHERIT,0))return 2;
    }
    auto surface=static_cast<YadaSurfaceV1*>(MapViewOfFile(handles[0],FILE_MAP_READ|FILE_MAP_WRITE,0,0,0));
    MEMORY_BASIC_INFORMATION info{};
    if(!surface||!VirtualQuery(surface,&info,sizeof(info))||info.RegionSize<sizeof(*surface)||
       !surface->valid()||surface->command!=YadaSurfaceV1::Open||
       sizeof(*surface)+surface->bytes()>info.RegionSize||
       !std::memchr(surface->chart,0,sizeof(surface->chart))||
       !std::memchr(surface->background,0,sizeof(surface->background)))return 3;
    auto bytes=surface->bytes();
    wchar_t exe[32768]{};
    DWORD length=GetModuleFileNameW(nullptr,exe,DWORD(std::size(exe)));
    if(!length||length>=std::size(exe))return 4;
    std::wstring path(exe,length);
    path.resize(path.find_last_of(L"\\/")+1);
    path+=L"pulse_aria.dll";
    auto dll=LoadLibraryExW(path.c_str(),nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
    if(!dll)return 4;
    using Create=void* (*)(const char*,const char*,uint32_t,uint32_t);
    using Render=bool (*)(void*,double,uint8_t*,size_t);
    using Destroy=void (*)(void*);
    auto create=reinterpret_cast<Create>(GetProcAddress(dll,"pulse_create"));
    auto frame=reinterpret_cast<Render>(GetProcAddress(dll,"pulse_frame"));
    auto destroy=reinterpret_cast<Destroy>(GetProcAddress(dll,"pulse_destroy"));
    if(!create||!frame||!destroy)return 5;
    auto player=create(surface->chart,surface->background,surface->width,surface->height);
    if(!player)return 6;
    surface->ok=1;
    HANDLE waits[]={handles[3],handles[1]};
    while(SetEvent(handles[2])&&WaitForMultipleObjects(2,waits,FALSE,INFINITE)==WAIT_OBJECT_0+1){
        if(surface->command!=YadaSurfaceV1::Frame)break;
        surface->ok=frame(player,surface->timeMs,reinterpret_cast<uint8_t*>(surface+1),size_t(bytes));
    }
    destroy(player);
    // The renderer owns process-wide workers. Windows releases it on process exit.
    return 0;
}
