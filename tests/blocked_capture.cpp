// SPDX-License-Identifier: GPL-3.0-only
// This translation unit and the capture implementation in mic_desktop_player
// use renamed device calls. The normal player never links these symbols.
#include "platform.h"
#include <miniaudio.h>
#include <cstdlib>

namespace {
pm::Handle gate(const wchar_t* name){
    auto path=std::format(L"Local\\YadaMusic.Mic.{}.{}",GetCurrentProcessId(),name);
    return pm::Handle(CreateEventW(nullptr,FALSE,FALSE,path.c_str()));
}
auto opening=gate(L"opening"),closing=gate(L"closing"),resume=gate(L"resume");
bool block(HANDLE phase){
    return SetEvent(phase)&&WaitForSingleObject(resume,10000)==WAIT_OBJECT_0;
}
}

ma_result ma_device_init_ex(const ma_backend[],ma_uint32,const ma_context_config*,
                            const ma_device_config* config,ma_device* device){
    device->pUserData=config->pUserData;
    return block(opening)?MA_SUCCESS:MA_ERROR;
}
ma_result ma_device_start(ma_device*){return MA_SUCCESS;}
void ma_device_uninit(ma_device*){
    if(!block(closing))std::abort();
}
