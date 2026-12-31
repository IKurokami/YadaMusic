// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "online.h"

namespace pm {
// Keep real syllable timings (including gaps and overlaps) untouched. For
// line-only LRC, spread the existing UTF-16 ranges over its vocal interval.
// Only the visible singing line needs a temporary set of timings.
inline Karaoke miniKaraoke(const Lyric& line,double seconds,std::vector<LyricCue>& estimated){
    if(!line.words.empty()||line.tokens.empty()||line.end<=line.time)return line.karaoke(seconds);
    estimated=line.tokens;
    double units=0;
    for(auto& word:estimated){
        word.start=units;
        double letters=0;
        for(auto c:View(line.text).substr(word.first,word.last-word.first)){
            if((c>=0x300&&c<=0x36f)||(c>=0xdc00&&c<=0xdfff))continue;
            ++letters;
        }
        // Short words still get an onset, without making long words rush.
        units+=1+std::sqrt(letters);
        word.end=units;
    }
    const double step=(line.end-line.time)/units;
    for(auto& word:estimated){
        word.start=line.time+word.start*step;
        word.end=line.time+word.end*step;
    }
    return {estimated,seconds};
}
}
