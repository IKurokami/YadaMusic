// SPDX-License-Identifier: GPL-3.0-only
// Link this provider only into the catalog test player. The UI, queue,
// database and decoder are real. All media comes from the test origin.
#include "stream_origin.h"
#include "innertube/youtube.h"

namespace pm::yt {
namespace {
Handle gate(const wchar_t* name){
    auto path=std::format(L"Local\\YadaMusic.Reader.{}.{}",GetCurrentProcessId(),name);
    return Handle(CreateEventW(nullptr,FALSE,FALSE,path.c_str()));
}
auto reading=gate(L"reading"),stopping=gate(L"stopping"),resume=gate(L"resume");
auto resumePrime=gate(L"resumePrime");
auto videoOpened=gate(L"videoOpened");
}
YouTubeMusic::YouTubeMusic(const fs::path&){}
std::unique_ptr<YouTubeMusic> connect(const fs::path& profile){return std::make_unique<YouTubeMusic>(profile);}
Status YouTubeMusic::status()const{return {};}
void YouTubeMusic::refreshIdentity(Stop){}
Result YouTubeMusic::get(const Query& q,Stop stop,const FeedPreview&){
    Result result;
    if(q.page==Page::Releases){
        static int generation=0;
        if(q.refresh)++generation;
        result.rows={{Kind::Album,L"MPREfirst",std::format(L"Edition {}",generation)}};
        Entry more{Kind::Category,L"MPADUC0123456789012345678901",L"Singles & EPs"};
        more.params=L"singles";
        result.shelves={{more.title,0,1,more}};
        return result;
    }
    if(q.page==Page::Details&&q.source.params==L"singles"){
        if(!q.refresh)throw std::runtime_error("Missing shelf");
        result.rows={{Kind::Album,L"MPREretry",L"Full discography"}};
        return result;
    }
    if(q.page==Page::Explore){
        result.rows={{Kind::Channel,L"UC0123456789012345678901",L"Fixture artist"},
                     {Kind::Playlist,L"PLtest",L"Fixture playlist"},
                     {Kind::Radio,L"RDtest",L"Fixture station"}};
        return result;
    }
    if(q.page!=Page::Details&&q.page!=Page::Radio)return {};
    result.title=q.source.title;
    if(q.page==Page::Radio&&q.tuning){
        // The selected recording differs from the station that started
        // playback. A command reused from that station must fail this test.
        if(q.source.id!=L"test_020000"||q.tuning->video!=q.source.id)
            throw std::runtime_error("Wrong filter seed");
        for(int n:{20000,20002,20013,20010,22499})
            result.rows.push_back({Kind::Song,std::format(L"test_{:06}",n),std::format(L"Fixture {:05}",n)});
        return result;
    }
    int base=q.source.kind==Kind::Channel?0:q.source.kind==Kind::Playlist?10000:20000;
    for(int i=0;i<2500&&!stop.stop_requested();++i){
        if(i==1){
            result.rows.push_back({Kind::Album,L"MPREtest",L"Album link"});
            continue;
        }
        auto n=base+(i==3?0:i);
        Entry row{Kind::Song,std::format(L"test_{:06}",n),std::format(L"Fixture {:05}",n),
                  L"First artist, Second artist, Third artist"};
        row.seconds=83;
        row.album=std::format(L"Fixture album number {}",n/12);
        row.credits={{L"First artist",L"UC0123456789012345678901"},
                     {L"Second artist",L"UC0123456789012345678902"},
                     {L"Third artist",L"UC0123456789012345678903"}};
        result.rows.push_back(std::move(row));
    }
    if(q.page==Page::Radio)result.chips.push_back({L"Fixture filter",{},true});
    if(q.page==Page::Radio&&q.source.track())
        result.chips.push_back({L"Fixture genre",{q.source.id,{},L"genre"},false});
    return result;
}
Str YouTubeMusic::apply(const Command&,Stop){return {};}
Suggestions YouTubeMusic::suggestions(View,Stop){return {};}
Str YouTubeMusic::lyrics(View,Stop){return {};}
ResolveStream YouTubeMusic::resolver(View video,Quality){
    if(video==L"pulseCancel"||video==L"primeCancel")return [prime=video==L"primeCancel"](Stop stop)->StreamLease{
        // A resolver may need to finish a blocking operation in its
        // cancellation callback before the decoder can release its state.
        Handle done(CreateEventW(nullptr,FALSE,FALSE,nullptr));
        static std::atomic<unsigned> opened{},cancelled{};
        std::stop_callback cancel(stop,[&]{
            if(!prime||++cancelled==2)SetEvent(stopping);
            auto event=prime?HANDLE(resumePrime):HANDLE(resume);
            if(WaitForSingleObject(event,15000)==WAIT_OBJECT_0&&prime)SetEvent(resumePrime);
            SetEvent(done);
        });
        // The Home warmup and the decoder both request the saved track.
        // Hold both before issuing Next, then release both together.
        if(!prime||++opened==2)SetEvent(reading);
        WaitForSingleObject(done,18000);
        throw std::runtime_error("Simulated analysis cancelled");
    };
    return [](Stop){
        static StreamOrigin origin;
        return StreamLease{origin.base+L"/audio.m4a"};
    };
}
std::string YouTubeMusic::artwork(View,Stop){return {};}
std::shared_ptr<const std::string> YouTubeMusic::sharedArtwork(View,Stop){return {};}
VideoInfo YouTubeMusic::videoInfo(View id,Stop){
    return id==L"videoSwitch"?VideoInfo{true,Str(id)}:VideoInfo{};
}
ResolveStream YouTubeMusic::videoResolver(View,Quality){
    SetEvent(videoOpened);
    return [](Stop stop)->StreamLease{
        // Keep the fixture in the available, awaiting-first-frame state.
        while(!stop.stop_requested())Sleep(10);
        throw std::runtime_error("Fixture video closed");
    };
}
Statistics YouTubeMusic::stats()const{return {};}
void YouTubeMusic::cacheLimit(size_t){}
void YouTubeMusic::clearCache(){}
void YouTubeMusic::releaseMemory(){}
}
