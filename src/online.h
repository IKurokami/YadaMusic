#pragma once
#include "library.h"
#include "http.h"
namespace pm {
struct LyricCue {double start,end;size_t first,last;};
struct Lyric {
    double time{};
    Str text;
    double end{};
    std::vector<LyricCue> words;
    double progress(double seconds,double next)const;
};
struct Lyrics {
    std::vector<Lyric> lines;
    bool timed=false;
    int offset{};
    Str source;
    int index(double seconds)const;
};
Lyrics parseLyrics(View text);
Lyrics readLyrics(const Track& track,const fs::path& dir);
Str findLyrics(const Track&,std::stop_token stop={});
Str matchLyrics(std::string_view json,double duration);
Lyrics unisonLyrics(const Track&,std::stop_token);
void trimCache(const fs::path& folder,size_t limitMb);
fs::path lyricPath(const fs::path& root,Id id);
}
