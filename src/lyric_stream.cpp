// SPDX-License-Identifier: GPL-3.0-only
// Better Lyrics event decoding and priority order adapted from ytm-rs
// e7ccea1, src/lyrics.rs. See licenses/ytm-rs.md.
#include "online.h"
#include "innertube/music_json.h"
#include <cmath>
namespace pm {
namespace {
constexpr size_t maxStream=4*1024*1024;
constexpr View endpoint=L"https://ytm-rs-lyrics.grapedjuice.workers.dev/v2/lyrics";
int duration(const Track& track){
    return std::isfinite(track.duration)?int(std::clamp(track.duration,0.,360000.)+.5):0;
}
Str query(const Track& track){
    Str form=L"videoId="+urlEncode(track.path.substr(4));
    auto field=[&](View name,View text){
        if(!text.empty())form+=L"&"+Str(name)+L"="+urlEncode(text.substr(0,1024));
    };
    field(L"song",track.title);
    field(L"artist",track.artist);
    if(auto seconds=duration(track))field(L"duration",std::to_wstring(seconds));
    field(L"album",track.album);
    return form+L"&alwaysFetchMetadata=false";
}
Str unwrap(Str text,std::string_view name){
    if(auto p=text.find_first_not_of(L" \r\n\t");p!=Str::npos&&text[p]=='{'){
        if(auto json=yt::readDocument(utf8(text)))return yt::str(*json,name);
        return {};
    }
    return text;
}
bool fits(const Lyrics& lines,const Track& track){
    if(lines.lines.empty())return false;
    if(!lines.timed||track.duration<=0)return true;
    // A provider sometimes returns a different release. A late final
    // instrumental is fine, a verse starting past EOF is not.
    return lines.lines.back().time<=track.duration+3.;
}
}
int lyricRank(const Lyrics& item){
    if(item.lines.empty())return 100;
    const bool rich=item.wordTimed();
    if(item.source==L"Better Lyrics")return rich?0:6;
    if(item.source==L"Unison")return rich?(item.ttml?1:3):item.timed?7:13;
    if(item.source==L"BiniLyrics")return rich?2:8;
    if(item.source==L"Portato")return 4;
    if(item.source==L"LRCLIB")return item.timed?9:14;
    if(item.source==L"Legato")return 10;
    return rich?5:item.timed?11:16;
}
bool lyricSourceAvailable(LyricSource source,const Track* track,bool sync){
    switch(source){
    case LyricSource::Auto:case LyricSource::Files:return true;
    case LyricSource::Embedded:return !track||!track->online();
    case LyricSource::YouTube:return !track||track->music();
    case LyricSource::Bini:case LyricSource::Legato:case LyricSource::Portato:
        return sync&&(!track||track->music());
    case LyricSource::Count:return false;
    default:return sync;
    }
}
Lyrics parseLyricStream(std::string_view events,const Track& track,LyricSource source){
    if(events.empty()||events.size()>maxStream)return {};
    Lyrics best;
    std::string data;
    unsigned blocks=0;
    auto offer=[&](Lyrics candidate,View name,bool allowPlain=false){
        if(source!=LyricSource::Auto&&lyricSourceName(source)!=name)return;
        if(!candidate.timed&&!allowPlain)return;
        candidate.source=name;
        if(lyricRank(candidate)<lyricRank(best)&&fits(candidate,track))best=std::move(candidate);
    };
    auto consume=[&]{
        if(data.empty()||data=="[DONE]")return;
        auto json=yt::readDocument(data);
        if(!json)return;
        auto provider=yt::str(*json,"provider");
        auto fields=yt::sub(*json,"results");
        if(!fields)return;
        auto body=yt::str(fields,"lyrics");
        if(provider==L"golyrics"){
            offer(parseLyrics(unwrap(std::move(body),"ttml")),L"Better Lyrics");
        }else if(provider==L"binimum"){
            offer(parseLyrics(body),L"BiniLyrics");
        }else if(provider==L"lrclib"){
            offer(parseLyrics(yt::str(fields,"synced")),L"LRCLIB");
            offer(parseLyrics(yt::str(fields,"plain")),L"LRCLIB",true);
        }else if(provider==L"kugou"){
            offer(parseLyrics(unwrap(std::move(body),"lyrics")),L"Legato");
        }else if(provider==L"qq"){
            offer(parseQrc(unwrap(std::move(body),"lyrics"),track),L"Portato");
        }
    };
    // Results can arrive in any order. Ignore malformed or unavailable
    // providers without letting a late line-only response win over TTML.
    while(!events.empty()&&blocks<96){
        auto split=events.find('\n');
        auto line=events.substr(0,split);
        events.remove_prefix(split==events.npos?events.size():split+1);
        if(line.ends_with('\r'))line.remove_suffix(1);
        if(line.starts_with("data:")){
            line.remove_prefix(5);
            if(line.starts_with(' '))line.remove_prefix(1);
            data.append(line);
        }else if(line.empty()&&!data.empty()){
            ++blocks;
            consume();data.clear();
            if(lyricRank(best)==0)break;
        }
    }
    if(!data.empty()&&blocks<96)consume();
    return best;
}
Lyrics betterLyrics(const Track& track,std::stop_token stop,const fs::path& profile,size_t cacheMb,LyricSource source){
    if(!track.music()||stop.stop_requested())return {};
    auto id=track.path.substr(4);
    if(id.find_first_not_of(L"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")!=Str::npos)return {};
    auto file=profile/L"cache"/(L"vocal-"+id+L".sse");
    const bool cache=cacheMb&&!profile.empty();
    std::error_code ec;
    if(cache){
        auto saved=fs::last_write_time(file,ec);
        if(!ec&&fs::file_time_type::clock::now()-saved<std::chrono::hours(24*28)){
            auto data=readText(file,maxStream);
            auto result=parseLyricStream(utf8(data),track,source);
            if(result.wordTimed()||(source!=LyricSource::Auto&&!result.lines.empty()))return result;
        }
    }
    auto reply=request(endpoint,L"POST",L"Content-Type: application/x-www-form-urlencoded\r\nAccept: text/event-stream\r\n",
        utf8(query(track)),maxStream,stop);
    if(reply.status!=200||stop.stop_requested())return {};
    auto result=parseLyricStream(reply.data,track,source);
    if(cache&&result.wordTimed()&&!stop.stop_requested()&&reply.data.find("event: error")==std::string::npos){
        fs::create_directories(file.parent_path(),ec);
        if(!ec&&writeText(file,wide(reply.data)))trimCache(file.parent_path(),cacheMb);
    }
    return result;
}
Lyrics syncedLyrics(const Track& track,std::stop_token stop,const fs::path& profile,size_t cacheMb,
                    LyricSource source,View api){
    Lyrics best;
    if(stop.stop_requested()||!lyricSourceAvailable(source,&track,true))return best;
    // Explicit choices stay on the selected provider, even if another
    // service has a more detailed clock. Automatic keeps the old ranking.
    if(source!=LyricSource::Auto){
        if(source==LyricSource::Lrclib){
            auto text=findLyrics(track,stop);
            best=parseLyrics(text);
            if(!fits(best,track)||stop.stop_requested())return {};
            best.source=L"LRCLIB";
            if(cacheMb&&!profile.empty()){
                auto path=lyricPath(profile,track.id);
                std::error_code ec;fs::create_directories(path.parent_path(),ec);
                if(!ec&&writeText(path,text))trimCache(path.parent_path(),cacheMb);
            }
        }else if(source==LyricSource::Unison)best=unisonLyrics(track,stop);
        else if(source==LyricSource::Custom||source==LyricSource::Ovh||
                (source==LyricSource::Better&&!track.music())){
            Str url;
            if(source==LyricSource::Custom){
                if(!track.music()&&!api.contains(L"{title}"))return {};
                url=lyricApiUrl(api,track);
            }else{
                if(track.title.empty()||track.artist.empty())return {};
                if(source==LyricSource::Ovh)
                    url=L"https://api.lyrics.ovh/v1/"+urlEncode(track.artist)+L"/"+urlEncode(track.title);
                else url=L"https://api.betterlyrics.org/getLyrics?s="+urlEncode(track.title)+
                    L"&a="+urlEncode(track.artist)+L"&al="+urlEncode(track.album)+L"&d="+std::to_wstring(duration(track));
            }
            if(url.empty())return {};
            auto reply=request(url,L"GET",{},{},2*1024*1024,stop);
            if(reply.status==404||reply.status==204||stop.stop_requested())return {};
            if(reply.status!=200)throw std::runtime_error("Lyrics service unavailable");
            best=parseLyricResponse(reply.data,track,source);
        }else if(source==LyricSource::Better||source==LyricSource::Bini||
                 source==LyricSource::Legato||source==LyricSource::Portato){
            best=betterLyrics(track,stop,profile,cacheMb,source);
        }
        if(stop.stop_requested()||!fits(best,track))return {};
        return best;
    }
    if(!track.music())return best;
    try{best=betterLyrics(track,stop,profile,cacheMb);}
    catch(...){/* A provider outage should not hide another provider's lyrics. */}
    if(stop.stop_requested())return {};
    if(lyricRank(best)>0){
        try{
            auto extra=unisonLyrics(track,stop);
            if(fits(extra,track)&&lyricRank(extra)<lyricRank(best))best=std::move(extra);
        }catch(...){/* Keep the usable stream response. */}
    }
    if(!stop.stop_requested()&&lyricRank(best)>9&&track.duration>0){
        try{
            auto extra=parseLyrics(findLyrics(track,stop));
            extra.source=L"LRCLIB";
            if(lyricRank(extra)<lyricRank(best))best=std::move(extra);
        }catch(...){/* Fall through to the YouTube Music response. */}
    }
    return best;
}
}
