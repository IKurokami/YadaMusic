// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "models/track.h"

namespace pm::midnight {
// Local library IDs always have bit 32 set. This session-only entry
// must never point to a file in an obsolete installation directory.
inline constexpr Id clipId=0x4e59000000002401ULL;
inline constexpr double clipSeconds=36.*60/132;
inline bool newYearsDay(const SYSTEMTIME& t){return t.wMonth==1&&t.wDay==1;}
inline UINT wakeAfter(const SYSTEMTIME& t){
    if(!newYearsDay(t)&&(t.wMonth!=12||t.wDay!=31))return 3600000;
    unsigned remaining=86400000-((t.wHour*60u+t.wMinute)*60+t.wSecond)*1000-t.wMilliseconds;
    return std::min(3600000u,remaining+25);
}
inline bool recording(const Track& t){
    if(!t.folded.empty()&&!t.folded.contains(L"happy new year"))return false;
    auto title=searchKey(trim(t.title)),artist=searchKey(trim(t.artist));
    if(title==L"abba - happy new year"&&(artist.empty()||artist==L"unknown artist"||artist==L"abba"))return true;
    if(artist!=L"abba"&&artist!=L"abba - topic")return false;
    return title==L"happy new year"||title==L"happy new year (remastered)"||
        title==L"happy new year (official music video)"||title==L"happy new year - remastered";
}
}
