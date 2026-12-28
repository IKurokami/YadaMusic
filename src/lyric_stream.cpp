// SPDX-License-Identifier: GPL-3.0-only
// Better Lyrics event decoding and priority order adapted from ytm-rs
// e7ccea1, src/lyrics.rs. See licenses/ytm-rs.md.
#include "lyric_sources.h"
#include "vault.h"
#include "innertube/music_json.h"
#include <cmath>
namespace pm {
namespace {
constexpr View direct=L"https://lyrics.api.dacubeking.com/v2/lyrics";
constexpr View purpose=L"YadaMusic Better Lyrics session v1";
std::string session(const fs::path& root){
    if(root.empty())return {};
    try{
        auto token=vault::load(root/L"lyrics-session.dat",purpose);
        if(token.size()<=16384)return token;
    }catch(...){}
    return {};
}
constexpr size_t maxStream=4*1024*1024;
// Optional operator-owned Aeri-compatible SSE endpoint. No dependency on
// another app's proxy credentials. Validate the host before sending metadata.
Str streamEndpoint(const Track& track){
    wchar_t url[2049];
    auto n=GetEnvironmentVariableW(L"YADAMUSIC_LYRICS_SERVER",url,DWORD(std::size(url)));
    if(!n||n>=std::size(url))return {};
    Str base(url,n);
    if(base.find_first_of(L"{}?#")!=Str::npos)return {};
    if(!base.ends_with(L"/"))base+=L"/";
    base+=L"v2/lyrics";
    return lyricApiUrl(base+L"?v={videoId}",track).empty()?Str{}:base;
}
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
}
bool needsLyricVerification(const fs::path& root){
    return !root.empty()&&!GetEnvironmentVariableW(L"YADAMUSIC_LYRICS_SERVER",nullptr,0)&&
        !GetEnvironmentVariableW(L"YADAMUSIC_OFFLINE",nullptr,0)&&session(root).empty();
}
bool verifyLyrics(const fs::path& root,View proof,std::stop_token stop){
    if(root.empty()||proof.empty()||proof.size()>4096||stop.stop_requested())return false;
    yt::Json body;
    yt::put(body,"token",proof);
    auto reply=request(L"https://lyrics.api.dacubeking.com/verify-turnstile",L"POST",
        L"Content-Type: application/json\r\n",body.dump(),32768,stop);
    if(reply.status!=200||stop.stop_requested())return false;
    auto json=yt::readDocument(reply.data);
    if(!json)return false;
    auto jwt=utf8(yt::str(*json,"jwt"));
    if(jwt.empty()||jwt.size()>16384||std::ranges::count(jwt,'.')!=2||
       jwt.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.-")!=jwt.npos)return false;
    vault::save(root/L"lyrics-session.dat",jwt,purpose);
    return true;
}
// Reject broken clocks before comparing providers. Allow long instrumental
// sections, but not dozens of lines compressed into a fraction of a second.
bool fitsLyrics(const Lyrics& item,const Track& track){
    if(item.lines.empty())return false;
    if(!item.timed)return true;
    const auto& lines=item.lines;
    if(track.duration>0&&lines.back().time>track.duration+3.)return false;
    if(lines.size()>=8&&lines.back().time-lines.front().time<.08*(lines.size()-1))return false;
    return true;
}
int lyricRank(const Lyrics& item){
    if(item.lines.empty())return 100;
    if(!item.timed)return item.source==L"Unison"?13:item.source==L"LRCLIB"?14:16;
    // Provider labels alone are insufficient. One stray word tag in a
    // line-synced file must not beat a whole song with real karaoke cues.
    auto sung=std::ranges::count_if(item.lines,[](auto& line){
        return std::ranges::any_of(line.words,[](auto& cue){return cue.end>cue.start;});
    });
    const bool rich=size_t(sung)*2>=item.lines.size();
    if(item.source==L"Better Lyrics")return rich?0:6;
    if(item.source==L"Unison")return rich?(item.ttml?1:3):7;
    if(item.source==L"BiniLyrics")return rich?2:8;
    if(item.source==L"Portato"&&rich)return 4;
    if(rich)return 5;
    if(item.source==L"LRCLIB")return 9;
    if(item.source==L"Legato")return 10;
    return 11;
}
namespace {
bool validVideoKey(View id){
    return !id.empty()&&id.find_first_not_of(L"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")==View::npos;
}
fs::path streamFile(const fs::path& profile,const Track& track){
    if(profile.empty()||!track.music())return {};
    auto id=track.path.substr(4);
    if(!validVideoKey(id))return {};
    return profile/L"cache"/(L"vocal-"+id+L".sse");
}
Lyrics cachedStream(const fs::path& file,const Track& track,LyricSource source){
    if(file.empty())return {};
    std::error_code ec;
    auto saved=fs::last_write_time(file,ec);
    if(ec||fs::file_time_type::clock::now()-saved>=std::chrono::hours(24*28))return {};
    return parseLyricStream(utf8(readText(file,maxStream)),track,source);
}
}
Lyrics readPlayerLyrics(const Track& track,const fs::path& profile,LyricSource source,bool allowCache,std::stop_token stop){
    auto local=readLyrics(track,profile,source,stop);
    if(!allowCache||!track.music()||stop.stop_requested()||(!local.lines.empty()&&!local.refreshTiming))return local;
    // Only reuse the provider response stored by this YadaMusic profile.
    // Resolve word timing before presenting any cached line-only fallback.
    if(source==LyricSource::Auto||source==LyricSource::Better||source==LyricSource::Bini||
       source==LyricSource::Portato||source==LyricSource::Legato){
        auto exact=cachedStream(streamFile(profile,track),track,source);
        if(lyricRank(exact)<6||(source!=LyricSource::Auto&&!exact.lines.empty()))return exact;
    }
    return local;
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
        if(lyricRank(candidate)<lyricRank(best)&&fitsLyrics(candidate,track))best=std::move(candidate);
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
    auto id=View(track.path).substr(4);
    if(!validVideoKey(id))return {};
    auto file=streamFile(profile,track);
    const bool cache=cacheMb&&!file.empty();
    std::error_code ec;
    if(cache){
        auto result=cachedStream(file,track,source);
        if(result.wordTimed()||(source!=LyricSource::Auto&&!result.lines.empty()))return result;
    }
    auto endpoint=streamEndpoint(track);
    auto fields=query(track);
    const bool useDirect=endpoint.empty();
    if(useDirect){
        auto jwt=session(profile);
        if(jwt.empty())return {};
        endpoint=direct;
        fields+=L"&token="+urlEncode(wide(jwt));
    }
    auto reply=request(endpoint,L"POST",L"Content-Type: application/x-www-form-urlencoded\r\nAccept: text/event-stream\r\n",
        utf8(fields),maxStream,stop);
    if(useDirect&&(reply.status==401||reply.status==403)&&!stop.stop_requested())
        fs::remove(profile/L"lyrics-session.dat",ec);
    if(reply.status!=200||stop.stop_requested())return {};
    auto result=parseLyricStream(reply.data,track,source);
    if(cache&&result.wordTimed()&&!stop.stop_requested()&&reply.data.find("event: error")==std::string::npos){
        fs::create_directories(file.parent_path(),ec);
        if(!ec&&writeText(file,wide(reply.data)))trimCache(file.parent_path(),cacheMb);
    }
    return result;
}
namespace {
Lyrics publicBetterLyrics(const Track& track,std::stop_token stop,const fs::path& profile,size_t cacheMb){
    if(stop.stop_requested()||track.title.empty()||track.artist.empty())return {};
    auto file=profile/L"cache"/std::format(L"better-{}.json",track.id);
    const bool cache=track.music()&&track.id&&cacheMb&&!profile.empty();
    std::error_code ec;
    if(cache){
        auto saved=fs::last_write_time(file,ec);
        if(!ec&&fs::file_time_type::clock::now()-saved<std::chrono::hours(24*28)){
            auto savedLyrics=parseLyricResponse(utf8(readText(file,2*1024*1024)),track,LyricSource::Better);
            if(lyricRank(savedLyrics)==0&&fitsLyrics(savedLyrics,track))return savedLyrics;
        }
    }
    const auto url=L"https://api.betterlyrics.org/getLyrics?s="+urlEncode(track.title)+
        L"&a="+urlEncode(track.artist)+L"&al="+urlEncode(track.album)+L"&d="+std::to_wstring(duration(track));
    auto reply=request(url,L"GET",{},{},2*1024*1024,stop);
    if(stop.stop_requested()||reply.status==404||reply.status==204)return {};
    if(reply.status!=200)throw std::runtime_error("Lyrics service unavailable");
    auto result=parseLyricResponse(reply.data,track,LyricSource::Better);
    if(!fitsLyrics(result,track))return {};
    if(cache&&lyricRank(result)==0&&!stop.stop_requested()){
        fs::create_directories(file.parent_path(),ec);
        if(!ec&&writeText(file,wide(reply.data)))trimCache(file.parent_path(),cacheMb);
    }
    return result;
}
}
Lyrics syncedLyrics(const Track& track,std::stop_token stop,const fs::path& profile,size_t cacheMb,
                    LyricSource source,View api){
    Lyrics best;
    if(stop.stop_requested()||!lyricSourceAvailable(source,&track,true))return best;
    // Explicit choices stay on the selected provider, even if another
    // service has a more detailed clock.
    if(source!=LyricSource::Auto){
        if(source==LyricSource::Better){
            if(track.music())best=betterLyrics(track,stop,profile,cacheMb,source);
            if(!best.timed)best=publicBetterLyrics(track,stop,profile,cacheMb);
        }else if(source==LyricSource::Lrclib){
            auto text=findLyrics(track,stop);
            best=parseLyrics(text);
            if(!fitsLyrics(best,track)||stop.stop_requested())return {};
            best.source=L"LRCLIB";
            if(cacheMb&&!profile.empty()){
                auto path=lyricPath(profile,track.id);
                std::error_code ec;fs::create_directories(path.parent_path(),ec);
                if(!ec&&writeText(path,text))trimCache(path.parent_path(),cacheMb);
            }
        }else if(source==LyricSource::Unison)best=unisonLyrics(track,stop);
        else if(source==LyricSource::Custom||source==LyricSource::Ovh){
            Str url;
            if(source==LyricSource::Custom){
                if(!track.music()&&!api.contains(L"{title}"))return {};
                url=lyricApiUrl(api,track);
            }else{
                if(track.title.empty()||track.artist.empty())return {};
                url=L"https://api.lyrics.ovh/v1/"+urlEncode(track.artist)+L"/"+urlEncode(track.title);
            }
            if(url.empty())return {};
            auto reply=request(url,L"GET",{},{},2*1024*1024,stop);
            if(reply.status==404||reply.status==204||stop.stop_requested())return {};
            if(reply.status!=200)throw std::runtime_error("Lyrics service unavailable");
            best=parseLyricResponse(reply.data,track,source);
        }else if(source==LyricSource::Bini||
                 source==LyricSource::Legato||source==LyricSource::Portato){
            best=betterLyrics(track,stop,profile,cacheMb,source);
        }
        if(stop.stop_requested()||!fitsLyrics(best,track))return {};
        return best;
    }
    if(!track.music())return best;
    try{best=betterLyrics(track,stop,profile,cacheMb);}
    catch(...){/* A provider outage should not hide another provider's lyrics. */}
    if(stop.stop_requested())return {};
    if(lyricRank(best)>0&&track.duration>0){
        try{
            auto extra=publicBetterLyrics(track,stop,profile,cacheMb);
            if(lyricRank(extra)<lyricRank(best))best=std::move(extra);
        }catch(...){/* Missing public match, continue to Unison. */}
    }
    if(!stop.stop_requested()&&lyricRank(best)>1){
        try{
            auto extra=unisonLyrics(track,stop);
            if(fitsLyrics(extra,track)&&lyricRank(extra)<lyricRank(best))best=std::move(extra);
        }catch(...){/* Keep the usable stream response. */}
    }
    if(!stop.stop_requested()&&lyricRank(best)>9&&track.duration>0){
        try{
            auto extra=parseLyrics(findLyrics(track,stop));
            extra.source=L"LRCLIB";
            if(fitsLyrics(extra,track)&&lyricRank(extra)<lyricRank(best))best=std::move(extra);
        }catch(...){/* Fall through to the YouTube Music response. */}
    }
    return best;
}
}
