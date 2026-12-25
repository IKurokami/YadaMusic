#pragma once
#include "library.h"
#include "http.h"
#include "karaoke.h"
namespace pm {
// Stable keys live in the profile. The order here only affects the picker.
enum class LyricSource {Auto,Files,Embedded,Lrclib,Unison,Better,Ovh,Custom,YouTube,Bini,Legato,Portato,Count};
struct LyricSourceInfo {View key,name;};
inline constexpr LyricSourceInfo lyricSources[]={
    {L"auto",L"Automatic"},{L"files",L"Local files"},{L"embedded",L"Embedded tags"},
    {L"lrclib",L"LRCLIB"},{L"unison",L"Unison"},{L"better",L"Better Lyrics"},
    {L"ovh",L"Lyrics.ovh"},{L"custom",L"Custom API"},{L"ytm",L"YouTube Music"},
    {L"bini",L"BiniLyrics"},{L"legato",L"Legato"},{L"portato",L"Portato"}
};
static_assert(std::size(lyricSources)==size_t(LyricSource::Count));
inline LyricSource lyricSourceFromKey(View key,LyricSource fallback=LyricSource::Auto){
    for(size_t i=0;i<std::size(lyricSources);++i)if(lyricSources[i].key==key)return LyricSource(i);
    return fallback;
}
inline View lyricSourceName(LyricSource source){return lyricSources[size_t(source)].name;}
bool lyricSourceAvailable(LyricSource source,const Track* track,bool sync);
Str lyricApiUrl(View pattern,const Track& track);
struct LyricCaption {Str language,text;};
struct Lyric {
    double time{};
    Str text;
    double end{};
    std::vector<LyricCue> words;
    std::vector<LyricCaption> captions;
    std::vector<LyricCue> tokens;
    double visibleUntil{}; // May hold the completed line during a short breath.
    Karaoke karaoke(double seconds)const{return {tokens,seconds};}
    double progress(double seconds)const;
    View caption(View locale)const;
};
struct LyricTime {
    double seconds{};
    int anchor=-1; // Last line reached, retained during rests for scrolling.
    int active=-1; // Only a singing interval [start, end) has an active line.
    double nextVocal=-1; // May be another word in the same TTML paragraph.
    int overlapping=-1;
    int displayed=-1; // Includes that hold without extending any word.
};
// Interpolate the discrete audio callbacks once per frame. A manual seek,
// track change, or paused device resets the predictor to the media position.
struct LyricClock {
    double shown{},wall{};
    bool running{};
    double tick(double position,bool playing,double now,double speed=1);
};
struct Lyrics {
    std::vector<Lyric> lines;
    bool timed=false;
    int offset{};
    Str source,language;
    Str unisonVideo,curator,curatorKey;
    Str creditUrl(bool author)const;
    std::vector<Str> captionLanguages;
    // A cached LRCLIB result can be displayed immediately while we look
    // for an exact video match. Explicit imports never set this flag.
    bool refreshTiming=false;
    bool rich=false,ttml=false;
    bool needsLookup()const{return lines.empty()||refreshTiming;}
    LyricTime at(double position,int trackOffset=0)const;
    // The raw clock stays available to importers. All player views share
    // the lead in ytm-rs's karaoke view, separately from manual correction.
    double lead()const{return timed?(rich?.150:.115):0.;}
    LyricTime playhead(double position,int trackOffset=0)const{return at(position+lead(),trackOffset);}
    int index(double seconds)const{return at(seconds).active;}
    bool wordTimed()const;
    bool japanese(View line)const;
};
Lyrics parseLyrics(View text);
Lyrics parseQrc(View text,const Track& track);
Lyrics readLyrics(const Track& track,const fs::path& dir,LyricSource source=LyricSource::Auto,std::stop_token stop={});
Lyrics parseLyricFile(View text,const Track& track);
Lyrics parseLyricResponse(std::string_view data,const Track& track,LyricSource source);
Str findLyrics(const Track&,std::stop_token stop={});
Str matchLyrics(std::string_view json,double duration,View title={},View artist={});
Lyrics unisonLyrics(const Track&,std::stop_token);
Lyrics parseLyricStream(std::string_view events,const Track&,LyricSource source=LyricSource::Auto);
Lyrics betterLyrics(const Track&,std::stop_token,const fs::path& profile={},size_t cacheMb=0,LyricSource source=LyricSource::Auto);
Lyrics syncedLyrics(const Track&,std::stop_token,const fs::path& profile={},size_t cacheMb=0,
                    LyricSource source=LyricSource::Auto,View api={});
int lyricRank(const Lyrics&);
void trimCache(const fs::path& folder,size_t limitMb);
fs::path lyricPath(const fs::path& root,Id id);
}
