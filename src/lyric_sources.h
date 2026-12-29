// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "online.h"

namespace pm {
bool needsLyricVerification(const fs::path& root);
bool verifyLyrics(const fs::path& root,View proof,std::stop_token stop);
bool fitsLyrics(const Lyrics& result,const Track& track);
void cacheLyrics(const fs::path& file,View text,size_t limitMb);
Lyrics readPlayerLyrics(const Track& track,const fs::path& profile,LyricSource source,bool allowCache,std::stop_token stop);
}
