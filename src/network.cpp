#include "online.h"
#include "innertube/music_json.h"
#include <cmath>

namespace pm {
// Like ytm-rs, prefer a timed match within three seconds of this version.
// Similar titles alone often pick a cover or the studio version of a live song.
Str matchLyrics(std::string_view json,double duration){
    if(duration<=0)return {};
    auto hits=yt::readDocument(json);
    if(!hits||!hits->is_array())return {};
    Str best;
    double distance=3.001;
    for(auto& hit:*hits){
        auto seconds=yt::member(hit,"duration");
        if(!seconds||!seconds->is_number()||yt::flag(hit,"instrumental"))continue;
        auto error=std::abs(seconds->get<double>()-duration);
        if(error>=distance)continue;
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
    if(!t.album.empty()&&t.duration>0){
        auto reply=get(L"https://lrclib.net/api/get?track_name="+urlEncode(t.title)+L"&artist_name="+urlEncode(t.artist)+
            L"&album_name="+urlEncode(t.album)+L"&duration="+std::to_wstring(int(t.duration+.5)));
        if(reply.status==200){
            auto hit=yt::parse(reply.data);
            auto text=yt::str(hit,"syncedLyrics");
            if(!text.empty()&&parseLyrics(text).timed)return text;
            plain=yt::str(hit,"plainLyrics");
        }
    }
    if(t.duration<=0||stop.stop_requested())return plain;
    auto title=t.title;
    auto folded=lower(title);
    for(auto suffix:{L" (feat.",L" (ft.",L" (official",L" [official",L" (lyrics",L" (prod."}){
        auto at=folded.find(suffix);
        if(at!=Str::npos&&at>0&&at<title.size())title.resize(at);
    }
    auto artist=t.artist.substr(0,t.artist.find(L", "));
    auto reply=get(L"https://lrclib.net/api/search?track_name="+urlEncode(title)+L"&artist_name="+urlEncode(artist));
    if(reply.status==200){
        auto text=matchLyrics(reply.data,t.duration);
        if(!text.empty())return text;
    }else if(reply.status!=404&&plain.empty())throw std::runtime_error("LRCLIB is unavailable");
    return plain;
}
Lyrics unisonLyrics(const Track& track,std::stop_token stop){
    if(!track.music())return {};
    auto id=track.path.substr(4);
    auto reply=request(L"https://unison.betterlyrics.org/lyrics?v="+urlEncode(id),L"GET",{},{},2*1024*1024,stop);
    if(reply.status!=200)return {};
    auto root=yt::parse(reply.data);
    auto data=yt::sub(root,"data");
    auto format=yt::str(data,"format"),video=yt::str(data,"videoId");
    if((!video.empty()&&video!=id)||(format!=L"ttml"&&format!=L"lrc"))return {};
    auto result=parseLyrics(yt::str(data,"lyrics"));
    if(!result.timed)return {};
    result.source=L"Unison";
    auto by=yt::str(yt::sub(data,"submitter"),"displayName");
    if(!by.empty())result.source+=L" · "+by.substr(0,60);
    return result;
}
}
