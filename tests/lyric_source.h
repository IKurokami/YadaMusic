// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "online.h"

namespace pm::test {
void verifyLitWords(const Track& track,const Lyrics& lyrics);
// The particular album recording used for ytm-rs compatibility checks.
// A search can return a cover, a video with an intro or a different mix.
inline Track lyricRecording(){
    Track t;
    t.path=L"ytm:SDNEti5YyJU";t.title=L"Và Thế Giới Đã Mất Đi Một Người Cô Đơn";
    t.artist=L"marzuz, Changg";t.album=L"Yêu";t.duration=202;
    t.id=stableId(t.path);
    return t;
}
}
