// Offline invariants. No Google account or service connection is used here.
// Live delivery and playback have separate opt-in tests in music_live.cpp.
#include "innertube/innertube.h"
#include "models/profile_photo.h"
#include "vault.h"
#include <cstdio>
#include <fstream>
#include <future>
#include <latch>
#include <thread>
#include <chrono>
using namespace pm;
using namespace pm::yt;
using namespace std::chrono_literals;
namespace {
#define REQUIRE(...) do { if(!(__VA_ARGS__))throw std::runtime_error(std::format("line {}: {}",__LINE__,#__VA_ARGS__)); } while(false)
template<typename F> void rejected(F f){
    try{f();}catch(const MediaError& e){REQUIRE(FAILED(e.code));return;}catch(const std::exception&){return;}
    throw std::runtime_error("Expected an error");
}
struct Profile {
    fs::path folder=fs::temp_directory_path()/std::format(L"PixelMusic-Offline-{}-{}",GetCurrentProcessId(),GetTickCount64());
    Profile(){REQUIRE(fs::create_directory(folder));}
    ~Profile(){std::error_code ec;fs::remove_all(folder,ec);}
};
void login(){
    for(View uri:{L"https://lh3.googleusercontent.com/a/example=s96-c",L"https://yt3.ggpht.com/a/any=s88",
                  L"https://yt3.googleusercontent.com/example=s88-c-k-c0x00ffffff-no-rj"})
        REQUIRE(profilePhoto(uri)==uri);
    for(View uri:{L"",L"file:///example",L"https://lh3.googleusercontent.com/",L"https://lh3.googleusercontent.com.evil.invalid/a",
                  L"https://yt3.ggpht.com/avatar?param=x",L"https://yt3.ggpht.com/\n",L"https://accounts.google.com/"})
        REQUIRE(profilePhoto(uri).empty());
    // RFC 7636, Appendix B
    REQUIRE(oauth::challenge("dBjftJeZ4CVP-mB92K27uhbUJU1p1r_wW1gFWFOEjXk")==L"E9Melhoa2OwvFrEMTJguCHaoeK1t8URWbuGJSstw-cM");
    auto callback=[](std::string query,std::string host="127.0.0.1:52123"){
        return oauth::redirect("GET /?"+query+" HTTP/1.1\r\nHost: "+host+"\r\n\r\n",L"127.0.0.1:52123",L"example");
    };
    REQUIRE(callback("state=example&code=4%2Fsample").code==L"4/sample");
    REQUIRE(callback("code=abc&state=example").code==L"abc");
    REQUIRE(callback("state=example&error=access_denied").denied);
    for(auto query:{"code=abc","code=abc&state=other","code=abc&code=x&state=example","state=example&state=example&code=x",
                    "state=example&code=a%0A","state=example&code=a%2","state=example&code=x&error=access_denied"}){
        auto r=callback(query);REQUIRE(r.code.empty()&&!r.denied);
    }
    REQUIRE(callback("code=x&state=example","localhost:52123").code.empty());
    REQUIRE(callback("code=x&state=example","127.0.0.1:52123\r\nHost: 127.0.0.1:52123").code.empty());
    Profile temp;
    auto path=temp.folder/L"google.dat";
    auto provider=connect(temp.folder);
    REQUIRE(!provider->status().client&&!provider->status().signedIn()&&fs::is_empty(temp.folder));
    provider->apply({Action::Restore},{});
    REQUIRE(fs::is_empty(temp.folder));
    for(auto p:{Page::Likes,Page::MyPlaylists,Page::History,Page::Library,Page::Subscriptions,Page::Albums})
        rejected([&]{provider->get({p},{});});
    rejected([&]{provider->apply({Action::RateLike,Entry{Kind::Song,L"abcdefghijk"}},{});});
    rejected([&]{provider->apply({Action::CreatePlaylist,{},L"Example"},{});});
    rejected([&]{provider->apply({Action::SignIn},{});});
    rejected([&]{provider->resolver(L"short",Quality::High);});
    rejected([&]{provider->get({Page::Search,L"  "},{});});
    std::stop_source cancel;cancel.request_stop();
    rejected([&]{provider->get({Page::Discover},cancel.get_token());});
    REQUIRE(!fs::exists(path));
    // Existing protected profiles stay readable without a client file picker.
    // No active grant or real account is used for this compatibility fixture.
    constexpr View purpose=L"Pixel Music desktop OAuth v1";
    vault::save(path,R"({"client":"offline-test","channels":[]})",purpose);
    {
        std::ifstream in(path,std::ios::binary);
        std::string blob((std::istreambuf_iterator<char>(in)),{});
        REQUIRE(blob.size()>50&&!blob.contains("offline-test"));
    }
    provider=connect(temp.folder);
    REQUIRE(!provider->status().client);
    provider->apply({Action::Restore},{});
    REQUIRE(provider->status().client&&!provider->status().signedIn());
    provider->apply({Action::RemoveConfig},{});
    REQUIRE(!fs::exists(path)&&!provider->status().client&&provider->stats().requests==0);
    vault::save(path,R"({"channels":[{"id":"one","name":"Sample","picture":"https://lh3.googleusercontent.com/a/test=s96-c"},{"id":"two","name":"Other","picture":"https://example.invalid/any"}]})",purpose);
    provider=connect(temp.folder);
    provider->apply({Action::Restore},{});
    auto state=provider->status();
    REQUIRE(state.channels.size()==2&&!state.signedIn());
    REQUIRE(state.channels[0].picture==L"https://lh3.googleusercontent.com/a/test=s96-c");
    REQUIRE(state.channels[1].picture.empty()&&provider->stats().requests==0);
}
void metadata(){
    auto data=parse(R"({
      "contents":{"sectionListRenderer":{"contents":[
        {"musicCardShelfRenderer":{
          "title":{"runs":[{"text":"Nghệ sĩ"}]},
          "onTap":{"browseEndpoint":{"browseId":"UC1234567890123456789012"}},
          "subtitle":{"runs":[{"text":"48K monthly audience"}]},
          "contents":[
            {"musicResponsiveListItemRenderer":{
              "flexColumns":[{"musicResponsiveListItemFlexColumnRenderer":{"text":{"runs":[{"text":"Bài hát"}]}}},
                             {"musicResponsiveListItemFlexColumnRenderer":{"text":{"runs":[{"text":"Song"},{"text":" • "},{"text":"3:45"}]}}}],
              "playlistItemData":{"videoId":"abcdefghijk"}}},
            {"musicTwoRowItemRenderer":{"videoId":"abcdefghijk","title":{"simpleText":"Duplicate"}}},
            {"musicTwoRowItemRenderer":{"videoId":"01234567890","title":{"simpleText":"Unavailable"},
                  "musicItemRendererDisplayPolicy":"MUSIC_ITEM_RENDERER_DISPLAY_POLICY_GREY_OUT"}},
            {"musicTwoRowItemRenderer":{"videoId":"bad","title":{"simpleText":"Invalid ID"}}}
          ]}},
        {"musicShelfRenderer":{"title":{"simpleText":"Albums"},"contents":[
          {"musicTwoRowItemRenderer":{"title":{"runs":[{"text":"Một album"}]},
           "navigationEndpoint":{"browseEndpoint":{"browseId":"MPREabcdefg"}}}},
          {"continuationItemRenderer":{"continuationEndpoint":{"continuationCommand":{"token":"more-items"}}}}
        ]}}
      ]}}
    })");
    Query q{Page::Search,L"Nghệ sĩ"};
    auto result=yt::detail::catalog(data,q);
    REQUIRE(result.rows.size()==3&&result.shelves.size()==2&&result.more==L"more-items");
    auto& artist=result.rows.front();auto& track=result.rows[1];
    REQUIRE(artist.kind==Kind::Channel&&artist.artist==L"Nghệ sĩ"&&artist.subtitle==L"48K monthly audience");
    REQUIRE(track.title==L"Bài hát"&&track.artist==artist.title&&track.channel==artist.id&&track.seconds==225);
    REQUIRE(result.rows[2].kind==Kind::Album&&result.shelves[1].first==2);
    q.token=result.more;REQUIRE(yt::detail::catalog(data,q).more.empty());
    for(auto doc:{R"({"continuationContents":{"musicShelfContinuation":{"contents":[
        {"musicResponsiveListItemRenderer":{"title":{"simpleText":"Next"},"videoId":"newabcdefgh"}},
        {"continuationItemRenderer":{"continuationEndpoint":{"continuationCommand":{"token":"third"}}}}]}}})",
        R"({"onResponseReceivedActions":[{"appendContinuationItemsAction":{"continuationItems":[
        {"musicResponsiveListItemRenderer":{"title":{"simpleText":"Next"},"videoId":"newabcdefgh"}},
        {"continuationItemRenderer":{"continuationEndpoint":{"continuationCommand":{"token":"third"}}}}]}}]})"}){
        auto page=yt::detail::catalog(parse(doc),q);
        REQUIRE(page.rows.size()==1&&page.rows[0].title==L"Next"&&page.more==L"third");
    }
    auto deep=readDocument(std::string(120,'[')+std::string(120,']'));
    REQUIRE(!deep&&deep.error()==JsonError::TooComplex);
    auto playlist=parse(R"({"header":{"musicEditablePlaylistDetailHeaderRenderer":{"title":{"simpleText":"Playlist"}}},
      "contents":{"musicPlaylistShelfRenderer":{"contents":[
         {"musicResponsiveListItemRenderer":{"title":{"simpleText":"One"},"playlistItemData":{"videoId":"abcdefghijk","playlistSetVideoId":"first"}}},
         {"musicResponsiveListItemRenderer":{"title":{"simpleText":"One"},"playlistItemData":{"videoId":"abcdefghijk","playlistSetVideoId":"second"}}}
      ]}}})");
    auto list=yt::detail::catalog(playlist,{Page::Details,{},Entry{Kind::Playlist,L"PL1234"}});
    REQUIRE(list.editable&&list.rows.size()==2&&list.rows[0].item!=list.rows[1].item);
    auto panel=parse(R"({"contents":{"singleColumnMusicWatchNextResultsRenderer":{"tabbedRenderer":{
       "watchNextTabbedResultsRenderer":{"tabs":[
          {"tabRenderer":{"content":{"musicQueueRenderer":{"content":{"playlistPanelRenderer":{"contents":[
            {"playlistPanelVideoRenderer":{"title":{"simpleText":"Next"},"lengthText":{"simpleText":"1:02:03"},"videoId":"12345678901"}}
          ],"continuations":[{"nextRadioContinuationData":{"continuation":"radio-next"}}]}}}}}},
          {"tabRenderer":{"endpoint":{"browseEndpoint":{"browseId":"MPLYabc"}}}},
          {"tabRenderer":{"endpoint":{"browseEndpoint":{"browseId":"MPTRabc"}}}}
        ]}}}}})");
    Query seed{Page::Radio,{},Entry{Kind::Song,L"12345678901"}};
    auto request=parse(yt::detail::radioBody(seed));
    REQUIRE(request==parse(R"({"playlistId":"RDAMVM12345678901","params":"wAEB8gECeAE%3D",
        "enablePersistentPlaylistPanel":true,"isAudioOnly":true,"tunerSettingValue":"AUTOMIX_SETTING_NORMAL"})"));
    seed.source={Kind::Radio,L"RDAMVM12345678901"};
    REQUIRE(parse(yt::detail::radioBody(seed))==parse(R"({"playlistId":"RDAMVM12345678901","params":"wAEB",
        "enablePersistentPlaylistPanel":true,"isAudioOnly":true})"));
    seed.token=L"radio-next";
    REQUIRE(parse(yt::detail::radioBody(seed))==parse(R"({"continuation":"radio-next",
        "enablePersistentPlaylistPanel":true,"isAudioOnly":true})"));
    auto mix=yt::detail::catalog(panel,{Page::Radio});
    REQUIRE(mix.more==L"radio-next"&&mix.rows.size()==1&&mix.rows.front().seconds==3723);
    REQUIRE(mix.lyricsId==L"MPLYabc"&&mix.relatedId==L"MPTRabc");
    auto& queue=panel["contents"]["singleColumnMusicWatchNextResultsRenderer"]["tabbedRenderer"]
        ["watchNextTabbedResultsRenderer"]["tabs"][0]["tabRenderer"]["content"]["musicQueueRenderer"];
    queue["subHeaderChipCloud"]["chipCloudRenderer"]["chips"]=Json::parse(R"([
        {"chipCloudChipRenderer":{"text":{"simpleText":"All"},"isSelected":true}},
        {"chipCloudChipRenderer":{"text":{"runs":[{"text":"Chill"}]},"navigationEndpoint":{"queueUpdateCommand":{
            "fetchContentsCommand":{"watchPlaylistEndpoint":{"playlistId":"RDAMVM12345678901","params":"a%3D"}}}}}},
        {"chipCloudChipRenderer":{"text":{"simpleText":"Invalid"},"navigationEndpoint":{"watchEndpoint":{"videoId":"!"}}}}
    ])");
    auto chips=yt::detail::catalog(panel,{Page::Radio}).chips;
    REQUIRE(chips.size()==2&&chips[0].selected&&chips[1].label==L"Chill");
    Query tuned{Page::Radio,{},Entry{Kind::Song,L"12345678901"}};
    tuned.tuning=chips[1].command;
    REQUIRE(parse(yt::detail::radioBody(tuned))==parse(R"({"playlistId":"RDAMVM12345678901","params":"a%3D",
        "enablePersistentPlaylistPanel":true,"isAudioOnly":true})"));
    tuned.token=L"radio-next";
    REQUIRE(yt::detail::radioBody(tuned)==yt::detail::radioBody(seed));
    auto& paired=queue["content"]["playlistPanelRenderer"]["contents"][0]["playlistPanelVideoWrapperRenderer"];
    paired["primaryRenderer"]["playlistPanelVideoRenderer"]["videoId"]="12345678901";
    auto& partner=paired["counterpart"][0]["counterpartRenderer"]["playlistPanelVideoRenderer"];
    partner["videoId"]="abcdefghijk";
    auto& type=partner["navigationEndpoint"]["watchEndpoint"]["watchEndpointMusicSupportedConfigs"]
        ["watchEndpointMusicConfig"]["musicVideoType"];
    type="MUSIC_VIDEO_TYPE_OMV";
    REQUIRE(yt::detail::songCounterpart(panel,L"12345678901").empty());
    type="MUSIC_VIDEO_TYPE_ATV";
    REQUIRE(yt::detail::songCounterpart(panel,L"12345678901")==L"abcdefghijk");
    REQUIRE(yt::detail::songCounterpart(panel,L"wrongsource").empty());
    auto links=yt::detail::watchTabs(panel);
    REQUIRE(links.lyrics==mix.lyricsId&&links.related==mix.relatedId);
    auto nextPanel=parse(R"({"continuationContents":{"playlistPanelContinuation":{"contents":[
        {"playlistPanelVideoRenderer":{"title":{"simpleText":"Video"},"videoId":"abcdefghijk",
          "navigationEndpoint":{"watchEndpoint":{"watchEndpointMusicSupportedConfigs":
            {"watchEndpointMusicConfig":{"musicVideoType":"MUSIC_VIDEO_TYPE_OMV"}}}}}},
        {"playlistPanelVideoWrapperRenderer":{"primaryRenderer":{"playlistPanelVideoRenderer":{
          "title":{"simpleText":"Song"},"videoId":"12345678901"}}}}
    ]}}})");
    auto songsOnly=yt::detail::catalog(nextPanel,seed);
    REQUIRE(songsOnly.rows.size()==1&&songsOnly.rows[0].kind==Kind::Song);
    nextPanel["continuationContents"]["playlistPanelContinuation"]["contents"].erase(1);
    auto videosOnly=yt::detail::catalog(nextPanel,seed);
    REQUIRE(videosOnly.rows.size()==1&&videosOnly.rows[0].kind==Kind::Video);
    REQUIRE(yt::detail::lyricsText(parse(R"({"contents":{"sectionListRenderer":{"contents":[{"musicDescriptionShelfRenderer":{
        "description":{"runs":[{"text":"Line one\n"},{"text":"Line two"}]}}}]}}})"))==L"Line one\nLine two");
    REQUIRE(yt::detail::lyricsText(parse(R"({"contents":{"elementRenderer":{"newElement":{"type":{"componentType":{"model":{
        "timedLyricsModel":{"lyricsData":{"timedLyricsData":[{"cueRange":{"startTimeMilliseconds":"61050"},"lyricLine":"Example"}]}}
        }}}}}}})"))==L"[01:01.050]Example\n");
    REQUIRE(yt::detail::suggest(parse(R"({"contents":[{"searchSuggestionsSectionRenderer":{"contents":[
         {"searchSuggestionRenderer":{"suggestion":{"runs":[{"text":"artist"}]}}},
         {"searchSuggestionRenderer":{"suggestion":{"runs":[{"text":"Artist"}]}}}
    ]}}]})")).terms.size()==1);
    rejected([&]{yt::detail::catalog(parse(R"({"contents":{"unknownSchema":{}}})"),q);});
    rejected([]{parse("[broken");});
    REQUIRE(artworkUrl(L"https://i.ytimg.com/vi/example/small.jpg"));
    REQUIRE(!artworkUrl(L"https://i.ytimg.com:8888/cover"));
    REQUIRE(!artworkUrl(L"https://i.ytimg.com.example.org/cover"));
}
void formats(){
    // Only tests format selection. None of these addresses are requested.
    auto player=[]{
        return parse(R"({"playabilityStatus":{"status":"OK"},"videoDetails":{"videoId":"abcdefghijk"},
         "streamingData":{"expiresInSeconds":"30","adaptiveFormats":[
           {"mimeType":"audio/mp4; codecs=\"mp4a.40.2\"","bitrate":64000,"itag":1,"contentLength":"80000","url":"https://unit.googlevideo.com/videoplayback?track=1"},
           {"mimeType":"audio/mp4","averageBitrate":128000,"itag":2,"contentLength":"160000","url":"https://unit.googlevideo.com/videoplayback?track=2"},
           {"mimeType":"audio/mp4","bitrate":256000,"itag":3,"contentLength":"320000","url":"https://unit.googlevideo.com/videoplayback?track=3"},
           {"mimeType":"audio/mp4","bitrate":320000,"itag":4,"contentLength":"400000","url":"https://unit.googlevideo.com/videoplayback?expire=1"},
           {"mimeType":"audio/mp4","bitrate":360000,"itag":5,"contentLength":"480000","url":"https://invalid.example/videoplayback?x=1"}
         ]}})");
    };
    constexpr auto id=L"abcdefghijk";
    auto choose=[&](Node doc,Quality quality=Quality::Automatic){
        auto result=yt::detail::audioFormat(doc,id,quality);
        if(!result)throw result.error();
        return std::move(*result);
    };
    auto automatic=choose(player());
    REQUIRE(automatic.bitrate==128000&&automatic.bytes==160000&&automatic.expires>now()+20&&automatic.expires<=now()+30);
    REQUIRE(choose(player(),Quality::Economy).bitrate==64000);
    REQUIRE(choose(player(),Quality::High).bitrate==256000);
    for(auto key:{"playerAds","adPlacements","adSlots","adBreakHeartbeatParams","paidContentOverlay","requiresAuthentication",
                  "requiresSubscription","drmFamilies","licenseInfos"}){
        auto input=player();yt::boolean(input,key,true);rejected([&]{choose(input);});
    }
    for(auto key:{"signatureCipher","cipher","drmTrackType","requiresSubscription","licenseInfos"}){
        auto input=player();auto& formats=input["streamingData"]["adaptiveFormats"];
        for(auto& value:formats)put(value,key,L"unavailable");
        rejected([&]{choose(input);});
    }
    for(auto state:{L"LOGIN_REQUIRED",L"UNPLAYABLE",L"AGE_CHECK_REQUIRED",L"UNKNOWN"}){
        auto input=player();put(input["playabilityStatus"],"status",state);rejected([&]{choose(input);});
    }
    REQUIRE(!yt::detail::audioFormat(player(),L"wrong-video",Quality::High));
    {
        auto document=player();auto& data=document["streamingData"];
        data["expiresInSeconds"]="0";rejected([&]{choose(document);});
        data["expiresInSeconds"]="invalid";rejected([&]{choose(document);});
        data["expiresInSeconds"]="100";
        data["adaptiveFormats"][1]["loudnessDb"]=3.5;
        data["adaptiveFormats"][1]["approxDurationMs"]="207900";
        auto lease=choose(document);
        REQUIRE(lease.gainDb&&*lease.gainDb==-3.5f&&lease.seconds==207.9);
        Counters stats;
        document["adSlots"]=Json::array({Json::object()});
        REQUIRE(!yt::detail::audioFormat(document,id,Quality::Automatic,&stats));
        REQUIRE(stats.playerReplies==1&&stats.adTimelines==1&&stats.audioFormats==5&&stats.directFormats==4);
    }
    for(auto url:{L"https://.googlevideo.com/videoplayback?x=1",L"https://unit.googlevideo.com:8443/videoplayback?x=1",
                  L"http://unit.googlevideo.com/videoplayback?x=1",L"https://unit.googlevideo.com/wrong",
                  L"https://unit.googlevideo.com.example.net/videoplayback?x=1"})REQUIRE(!Http::mediaOrigin(url));
    REQUIRE(!Http::audioOrigin(automatic.url));
}
void caching(){
    Profile temp;Counters counts;
    auto file=temp.folder/L"catalog-cache.db";
    {
        MetadataCache c(temp.folder,counts);
        auto value=c.obtain("browse",60,true,{},[]{return "first";});
        REQUIRE(*value=="first"&&fs::exists(file));
        REQUIRE(*c.obtain("browse",60,true,{},[]{return "err";})=="first");
        REQUIRE(counts.memoryHits==1);
        REQUIRE(*c.obtain("browse",60,true,{},[]{return "fresh";},true)=="fresh");
        c.obtain("query",20,false,{},[]{return "memory only";});
    }
    MetadataCache c(temp.folder,counts);
    REQUIRE(*c.obtain("browse",60,true,{},[]{return "err";})=="fresh"&&counts.diskHits==1);
    REQUIRE(*c.obtain("query",20,false,{},[]{return "new query";})=="new query");
    c.clear();REQUIRE(*c.obtain("browse",60,true,{},[]{return "cleared";})=="cleared");
    c.limit(1);
    for(int i=0;i<30;++i)c.obtain(std::to_string(i),60,true,{},[]{return std::string(180000,'a');});
    REQUIRE(fs::file_size(file)<=1024*1024);
    c.limit(0);REQUIRE(!fs::exists(file));
    for(auto s:{"a","b"})REQUIRE(*c.obtain("disable",60,true,{},[&]{return s;})==s);
    REQUIRE(!fs::exists(file));
    c.limit(2);
    c.obtain("expire",1,false,{},[]{return "old";});
    std::this_thread::sleep_for(1100ms);
    REQUIRE(*c.obtain("expire",10,false,{},[]{return "new";})=="new");
    for(int i=0;i<110;++i)c.obtain(std::to_string(i),60,false,{},[]{return "kept";});
    REQUIRE(*c.obtain("0",60,false,{},[]{return "evicted";})=="evicted");
    // Cancellation of one subscriber leaves the others live. If the leader
    // leaves, another subscriber can finish the request.
    for(int turn=0;turn<4;++turn){
        std::stop_source a,b;
        std::latch begun{1},release{1};
        auto key=std::format("fetch{}",turn);
        auto count=counts.coalesced.load();
        auto first=std::async(std::launch::async,[&]{
            try{return *c.obtain(key,60,true,a.get_token(),[&]{begun.count_down();release.wait();return "first";});}
            catch(...){return std::string("stopped");}
        });
        begun.wait();
        auto second=std::async(std::launch::async,[&]{
            try{return *c.obtain(key,60,true,b.get_token(),[]{return "second";});}
            catch(...){return std::string("stopped");}
        });
        auto until=now()+2;
        while(count==counts.coalesced&&now()<until)std::this_thread::sleep_for(1ms);
        if(turn==1)a.request_stop();
        if(turn==2)b.request_stop();
        if(turn==3)c.clear();
        const bool responded=turn!=2||second.wait_for(500ms)==std::future_status::ready;
        release.count_down();
        REQUIRE(responded&&counts.coalesced==count+1);
        REQUIRE(first.get()==(turn==1?"stopped":"first"));
        REQUIRE(second.get()==(turn==1?"second":turn==2?"stopped":"first"));
        if(turn==3)REQUIRE(*c.obtain(key,60,true,{},[]{return "cleared";})=="cleared");
    }
}
}
int main(){
    try{
        check(CoInitializeEx(nullptr,COINIT_MULTITHREADED));
        login();puts("Anonymous access, PKCE, consent gates and DPAPI lifecycle passed");
        metadata();puts("Catalog, continuation, lyrics and metadata parsing passed");
        formats();puts("Direct-format selection and playback restrictions passed");
        caching();puts("Cache bounds, expiry, refresh, reuse and cancellation passed");
        CoUninitialize();
        return 0;
    }catch(const std::exception& e){puts(e.what());}
    catch(...){puts("Unexpected error");}
    return 1;
}
