// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "platform.h"
#include <cstring>

namespace pm {
inline bool copyClipboardText(HWND window,const Str& text){
    auto bytes=(text.size()+1)*sizeof(wchar_t);
    auto data=GlobalAlloc(GMEM_MOVEABLE,bytes);
    if(!data)return false;
    auto memory=GlobalLock(data);
    if(!memory){GlobalFree(data);return false;}
    std::memcpy(memory,text.c_str(),bytes);GlobalUnlock(data);
    if(!OpenClipboard(window)){GlobalFree(data);return false;}
    bool ok=EmptyClipboard()&&SetClipboardData(CF_UNICODETEXT,data);
    CloseClipboard();
    if(!ok)GlobalFree(data);
    return ok;
}
}
