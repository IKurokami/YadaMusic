#include "online.h"
#include "innertube/music_json.h"
#include <cmath>

namespace pm {
namespace {
Str recordingTitle(View name){
    auto title=trim(name);
    auto folded=lower(title);
    // Keep Live, Remix, Acoustic, Sped Up etc. They identify recordings
    // with different clocks even when the total duration happens to match.
    for(auto suffix:{L" (feat.",L" (ft.",L" (official",L" [official",L" (lyrics",L" [lyrics",L" (prod."}){
        auto at=folded.find(suffix);
        if(at!=Str::npos&&at>0&&at<title.size())title.resize(at);
    }
    return title;
}
Str recordingKey(View name){
    auto key=searchKey(name);
    std::erase_if(key,[](wchar_t ch){
        return ch<=32||View(L".,;:!?_'’‘“”\"()[]{}【】（）-—–/・。！？、").contains(ch);
    });
    return key;
}
bool sameArtist(View artistKey,View candidate){
    if(artistKey.empty()||recordingKey(candidate)==artistKey)return true;
    auto by=lower(candidate);
    for(auto sep:{L", ",L" & ",L" feat. ",L" ft. ",L" x ",L" and ",L" và ",L"、",L" - topic"}){
        if(auto at=by.find(sep);at!=Str::npos&&recordingKey(View(by).substr(0,at))==artistKey)return true;
    }
    return false;
}
bool sameRecording(yt::Node item,View titleKey,View artistKey){
    if(yt::flag(item,"instrumental"))return false;
    if(!titleKey.empty()&&recordingKey(recordingTitle(yt::str(item,"trackName")))!=titleKey)return false;
    return sameArtist(artistKey,yt::str(item,"artistName"));
}
}
// Like ytm-rs, prefer a timed match within three seconds of this version.
// Similar titles alone often pick a cover or the studio version of a live song.
Str matchLyrics(std::string_view json,double duration,View title,View artist){
    if(!std::isfinite(duration)||duration<=0)return {};
    auto hits=yt::readDocument(json);
    if(!hits||!hits->is_array())return {};
    Str best;
    auto titleKey=recordingKey(recordingTitle(title)),artistKey=recordingKey(artist);
    double distance=4;
    for(auto& hit:*hits){
        auto seconds=yt::member(hit,"duration");
        if(!seconds||!seconds->is_number())continue;
        auto error=std::abs(seconds->get<double>()-duration);
        if(error>3||error>=distance||!sameRecording(hit,titleKey,artistKey))continue;
        auto text=yt::str(hit,"syncedLyrics");
        if(text.empty()||!parseLyrics(text).timed)continue;
        best=std::move(text);distance=error;
    }
    return best;
}
Str findLyrics(const Track& t,std::stop_token stop){
    if(t.title.empty()||t.artist.empty())return {};
    auto get=[&](View url){return request(url,L"GET",{},{},2*1024*1024,stop);};
    Str plain;
    auto title=recordingTitle(t.title);
    auto artist=t.artist.substr(0,t.artist.find(L", "));
    if(!t.album.empty()&&t.duration>0){
        auto reply=get(L"https://lrclib.net/api/get?track_name="+urlEncode(t.title)+L"&artist_name="+urlEncode(t.artist)+
            L"&album_name="+urlEncode(t.album)+L"&duration="+std::to_wstring(int(t.duration+.5)));
        if(reply.status==200){
            auto hit=yt::parse(reply.data);
            auto seconds=yt::member(hit,"duration");
            if(seconds&&seconds->is_number()&&std::abs(seconds->get<double>()-t.duration)<=3&&
               sameRecording(hit,recordingKey(title),recordingKey(artist))){
                auto text=yt::str(hit,"syncedLyrics");
                if(!text.empty()&&parseLyrics(text).timed)return text;
                plain=yt::str(hit,"plainLyrics");
            }
        }
    }
    if(t.duration<=0||stop.stop_requested())return plain;
    auto reply=get(L"https://lrclib.net/api/search?track_name="+urlEncode(title)+L"&artist_name="+urlEncode(artist));
    if(reply.status==200){
        auto text=matchLyrics(reply.data,t.duration,title,artist);
        if(!text.empty())return text;
    }else if(reply.status!=404&&plain.empty())throw std::runtime_error("LRCLIB is unavailable");
    return plain;
}
Str Lyrics::creditUrl(bool author)const{
    auto& key=author?curatorKey:unisonVideo;
    if(key.empty()||key.size()>128||key==L"."||key==L".."||key.find_first_of(L"\\/:?#")!=Str::npos)return {};
    return Str(L"https://unison.betterlyrics.org/")+(author?L"curator/":L"song/")+urlEncode(key);
}
Lyrics unisonLyrics(const Track& track,std::stop_token stop){
    auto id=track.music()?track.path.substr(4):Str{};
    if(id.empty()&&(track.title.empty()||track.artist.empty()))return {};
    auto url=L"https://unison.betterlyrics.org/lyrics?song="+urlEncode(track.title)+L"&artist="+urlEncode(track.artist);
    if(!id.empty())url+=L"&v="+urlEncode(id);
    if(track.duration>0)url+=L"&duration="+std::to_wstring(int(std::min(track.duration,360000.)+.5));
    if(!track.album.empty()&&(!id.empty()||track.duration<=0))url+=L"&album="+urlEncode(track.album);
    auto reply=request(url,L"GET",{},{},2*1024*1024,stop);
    if(reply.status!=200)return {};
    auto root=yt::parse(reply.data);
    auto data=yt::sub(root,"data");
    auto format=yt::str(data,"format"),video=yt::str(data,"videoId");
    if((!id.empty()&&!video.empty()&&video!=id)||(format!=L"ttml"&&format!=L"lrc"&&format!=L"plain"))return {};
    auto result=parseLyrics(yt::str(data,"lyrics"));
    if(result.lines.empty())return {};
    if(result.language.empty())result.language=yt::str(data,"language").substr(0,32);
    result.source=L"Unison";
    result.unisonVideo=id.empty()?video:id;
    auto by=yt::sub(data,"submitter");
    result.curator=trim(yt::str(by,"displayName")).substr(0,60);
    result.curatorKey=yt::str(by,"keyId");
    return result;
}

// Only the user-supplied URL template defines the destination. Metadata is
// percent-encoded after the authority and never expanded a second time.
Str lyricApiUrl(View pattern,const Track& track){
    if(pattern.size()>2048||pattern.find_first_of(L" \r\n\t\\#")!=View::npos)return {};
    bool secure=pattern.starts_with(L"https://");
    if(!secure&&!pattern.starts_with(L"http://127.0.0.1"))return {};
    auto path=pattern.find_first_of(L"/?",secure?8:7);
    if(path==View::npos||pattern.substr(0,path).find_first_of(L"{}@")!=View::npos)return {};
    const auto host=Http::host(pattern);
    if(host.empty()||(!secure&&host!=L"127.0.0.1"))return {};
    Str url;
    bool song=false;
    while(!pattern.empty()){
        auto start=pattern.find_first_of(L"{}");
        url+=pattern.substr(0,start);
        if(start==View::npos)break;
        if(pattern[start]!=L'{')return {};
        pattern.remove_prefix(start+1);
        auto end=pattern.find(L'}');
        if(end==View::npos)return {};
        auto field=pattern.substr(0,end);
        if(field==L"title"){url+=urlEncode(track.title);song=true;}
        else if(field==L"artist")url+=urlEncode(track.artist);
        else if(field==L"album")url+=urlEncode(track.album);
        else if(field==L"duration"){
            if(track.duration>0)url+=std::to_wstring(int(std::min(track.duration,360000.)+.5));
        }else if(field==L"videoId"){
            if(track.music())url+=urlEncode(track.path.substr(4));
            song=true;
        }else return {};
        pattern.remove_prefix(end+1);
        if(url.size()>16384)return {};
    }
    return song&&Http::host(url)==host?url:Str{};
}
Lyrics parseLyricResponse(std::string_view data,const Track& track,LyricSource source){
    if(data.empty()||data.size()>2*1024*1024||data.contains('\0'))return {};
    if(data.starts_with("\xef\xbb\xbf"))data.remove_prefix(3);
    auto first=data.find_first_not_of(" \t\r\n");
    if(first==data.npos)return {};
    data.remove_prefix(first);
    Str payload;
    if(data.starts_with('{')){
        auto root=yt::readDocument(data);
        if(!root||!root->is_object())return {};
        auto fields=yt::sub(*root,"data");
        if(!fields)fields=*root;
        if(yt::flag(fields,"instrumental"))return {};
        for(auto key:{"ttml","syncedLyrics","lyrics","plainLyrics"}){
            payload=yt::str(fields,key);
            if(!payload.empty())break;
        }
    }else if(source==LyricSource::Custom){
        if(data.starts_with('[')){
            auto entry=data.find_first_not_of(" \t\r\n",1);
            if(entry!=data.npos&&(data[entry]=='{'||data[entry]=='"'||data[entry]==']'))return {};
        }
        payload=wide(data);
    }
    auto heading=lower(trim(View(payload).substr(0,80)));
    if(heading.starts_with(L"<html")||heading.starts_with(L"<!doctype")||heading.starts_with(L"<body"))return {};
    auto result=parseLyricFile(payload,track);
    if(result.lines.empty())return {};
    result.source=lyricSourceName(source);
    return result;
}
}
