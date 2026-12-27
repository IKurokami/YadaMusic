// Offline invariants. No Google account or service connection is used here.
// Live delivery and playback have separate opt-in tests in music_live.cpp.
#include "innertube/innertube.h"
#include "innertube/rust_backend.h"
#include "models/profile_photo.h"
#include "ui/search_index.h"
#include "ui/preview_index.h"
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
    fs::path folder=fs::temp_directory_path()/std::format(L"YadaMusic-Offline-{}-{}",GetCurrentProcessId(),GetTickCount64());
    Profile(){REQUIRE(fs::create_directory(folder));}
    ~Profile(){std::error_code ec;fs::remove_all(folder,ec);}
};
void previewShelves(){
    for(int count=2;count<=35;++count){
        PreviewGrid grid{count,std::min(count,3),true};
        REQUIRE(grid.first(0)==0&&grid.first(grid.rows())==count);
        for(int i=0;i<count;++i){
            int row=grid.rowOf(i),col=i-grid.first(row),width=grid.width(row);
            REQUIRE(width>=2&&width<=3&&col>=0&&col<width);
            auto corners=groups::grid(row,col,grid.rows(),width,22,6);
            REQUIRE(corners.top.leading==(i==0?22:6));
            REQUIRE(corners.top.trailing==(i+1==grid.width(0)?22:6));
            REQUIRE(corners.bottom.leading==(i==grid.first(grid.rows()-1)?22:6));
            REQUIRE(corners.bottom.trailing==(i+1==count?22:6));
            for(int jump:{-5,-1,0,1,5}){
                int target=grid.vertical(i,jump);
                REQUIRE(target>=0&&target<count);
                REQUIRE(grid.rowOf(target)==std::clamp(row+jump,0,grid.rows()-1));
                if(!jump)REQUIRE(target==i);
            }
        }
    }
    Result page;
    page.rows={{Kind::Song,L"broken"},{Kind::Song,L"abcdefg0001"},{Kind::Song,L"abcdefg0001"},
               {Kind::Video,L"bad"},{Kind::Video,L"abcdefg0002"},{Kind::Song,L"abcdefg0003"}};
    page.shelves={{L"Top songs",0,3},{L"Empty",3,1},{L"Videos",4,2},{L"Bad range",999,SIZE_MAX}};
    page.more=L"next";
    REQUIRE(!sharePreview(page));
    trimPreview(page,3);
    REQUIRE(sharePreview(page));
    {
        auto old=page;
        old.more=L"next";
        REQUIRE(!sharePreview(old));
        old.more.clear();
        old.shelves.push_back({L"Empty",0,0});
        REQUIRE(!sharePreview(old));
        old.shelves.clear();
        old.rows.push_back({Kind::Song,L"bad"});
        REQUIRE(!sharePreview(old));
        old.rows.pop_back();
        auto row=old.rows.front();
        old.rows.resize(previewLimit,row);
        REQUIRE(sharePreview(old));
        old.rows.push_back(row);
        REQUIRE(!sharePreview(old));
    }
    REQUIRE(page.rows.size()==3&&page.rows[0].same(page.rows[1]));
    REQUIRE(page.rows.back().id==L"abcdefg0002"&&page.more.empty()&&page.limited);
    REQUIRE(page.shelves.size()==2&&page.shelves[0].first==0&&page.shelves[0].count==2);
    REQUIRE(page.shelves[1].first==2&&page.shelves[1].count==1);
    PreviewSections sections;
    sections.build(page,L"Artist");
    REQUIRE(sections.shelf(0)==0&&sections.shelf(1)==-1&&sections.shelf(2)==1);
    // The last song in one shelf and first in the next keep their outer
    // corners even when the viewport starts halfway through a section.
    auto first=sections.outline(0,3,22,6),last=sections.outline(1,3,22,6),single=sections.outline(2,3,22,6);
    REQUIRE(first.leading==22&&first.trailing==6&&last.leading==6&&last.trailing==22);
    REQUIRE(single.leading==22&&single.trailing==22);
    constexpr auto h=PreviewSections::height;
    for(float stride:{51.f,60.f,88.f}){
        REQUIRE(sections.top(0,stride)==h&&sections.top(2,stride)==2*stride+2*h);
        REQUIRE(sections.rowAt(-3,stride)==0&&sections.rowAt(0,stride)==0);
        REQUIRE(sections.rowAt(2*stride+h-1,stride)==1);
        REQUIRE(sections.rowAt(2*stride+h,stride)==2);
        REQUIRE(sections.rowAt(2*stride+2*h,stride)==2);
        REQUIRE(sections.rowAt(sections.top(3,stride),stride)==3);
    }
    sections.build({},L"");
    auto middle=sections.outline(1,3,22,6);
    REQUIRE(middle.leading==6&&middle.trailing==6);
    REQUIRE(sections.shelf(0)<0&&sections.top(2,60)==120&&sections.rowAt(119,60)==1);
}
void searchGroups(){
    Result page;
    page.rows={{Kind::Video,L"bad"},{Kind::Channel,L"MPLAabcd"},{Kind::Album,L"MPREabcd"},
               {Kind::Song,L"abcdefg0001"},{Kind::Video,L"abcdefg0001"},{Kind::Video,L"abcdefg0002"},
               {Kind::Song,L"abcdefg0003"},{Kind::Playlist,L"PLabc"},{Kind::Radio,L"PLabc"},
               {Kind::Song,L"abcdefg0004"},{Kind::Song,L"abcdefg0005"},{Kind::Song,L"abcdefg0006"}};
    SearchIndex index;
    index.build(page,Filter::All);
    REQUIRE(index.featured==std::vector<size_t>({1,3,6,9,10}));
    REQUIRE(index.groups[SearchIndex::Albums]==std::vector<size_t>({2}));
    REQUIRE(index.groups[SearchIndex::Videos]==std::vector<size_t>({5}));
    REQUIRE(index.groups[SearchIndex::Tracks]==std::vector<size_t>({11}));
    REQUIRE(index.groups[SearchIndex::Playlists]==std::vector<size_t>({7,8}));
    REQUIRE(index.groups[SearchIndex::Artists].empty());
    // A continuation keeps service indices usable for radio, menus and playback.
    page.rows.push_back(page.rows[9]);
    page.rows.back().params=L"radio";
    index.build(page,Filter::All);
    REQUIRE(index.groups[SearchIndex::Tracks]==std::vector<size_t>({11,12}));
    index.build(page,Filter::Songs);
    REQUIRE(index.featured.empty()&&index.groups[SearchIndex::Tracks]==std::vector<size_t>({3,6,9,10,11,12}));
    REQUIRE(index.groups[SearchIndex::Artists]==std::vector<size_t>({1}));
    page.rows.resize(7);
    index.build(page,Filter::All);
    REQUIRE(index.featured==std::vector<size_t>({1,3,6,5}));
    index.build({},Filter::All);
    REQUIRE(index.featured.empty()&&std::ranges::all_of(index.groups,[](auto& group){return group.empty();}));
    REQUIRE(SearchIndex::columns(SearchIndex::Videos,1178,6,true)==3);
    REQUIRE(SearchIndex::columns(SearchIndex::Videos,1178,7,true)==4);
    REQUIRE(SearchIndex::columns(SearchIndex::Videos,1178,7,false)==5);
    REQUIRE(SearchIndex::columns(SearchIndex::Albums,1178,7,true)==4);
    for(int width=320;width<2400;width+=3){
        for(int count=1;count<=32;++count){
            int cols=SearchIndex::columns(SearchIndex::Albums,float(width),count,true);
            REQUIRE(cols>=1&&cols<=7);
            REQUIRE(SearchIndex::columns(SearchIndex::Tracks,float(width),count,true)==1);
        }
        for(size_t n=0;n<=4;++n){
            SearchLead lead(float(width),n);
            REQUIRE(lead.width<=width&&lead.diameter()>90&&lead.diameter()<=lead.height-30);
            if(lead.split)REQUIRE(width-lead.width-15>=400&&lead.height==68*n-5);
            else REQUIRE(lead.width==width);
        }
    }
}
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
    constexpr View purpose=L"YadaMusic desktop OAuth v1";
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
void webAccounts(){
    Profile temp;
    constexpr View purpose=L"YadaMusic WebView2 session v1";
    auto file=temp.folder/L"ytm-session.dat";
    vault::save(file,R"({"cookie":"SAPISID=legacy","name":"Legacy","sessionIndex":1,"premium":true})",purpose);
    {
        AuthenticationService auth(temp.folder);
        REQUIRE(auth.status().webSignedIn()&&auth.webSession().premium);
        auth.updateWebContext(parse(R"({"account_id":"first","session_index":1,"language":"vi","region":"VN"})"));
        rejected([&]{auth.updateWebContext(parse(R"({"account_id":"different"})"));});
        auth.apply({Action::UsePublic},{});
        REQUIRE(!auth.webSession().active()&&!auth.updateWebCookies("TEST=no; Domain=.youtube.com"));
    }
    auto saved=parse(vault::load(file,purpose));
    REQUIRE(!saved.contains("active")&&saved["accounts"].size()==1);
    REQUIRE(saved["accounts"][0]["accountId"]=="first");
    saved["accounts"].push_back({{"profile","ym_second"},{"accountId","second"},{"name","Mai"},
        {"visitorData","second-visitor"},{"pageId","second-page"},{"cookie","SAPISID=second"}});
    vault::save(file,saved.dump(),purpose);
    SessionManager manager(temp.folder);
    manager.apply({Action::Restore},{});
    REQUIRE(!manager.hasWebSession()&&manager.status().channels.size()==2);
    manager.apply({Action::SelectChannel,{},L"web_sapisid"},{});
    REQUIRE(manager.webSession().language==L"vi"&&manager.webSession().sessionIndex==1);
    auto old=manager.epoch();
    manager.apply({Action::SelectChannel,{},L"ym_second"},{});
    REQUIRE(manager.status().active==1&&manager.webSession().visitorData==L"second-visitor");
    manager.updateWebCookies("SAPISID=old; Domain=.youtube.com",old);
    manager.setWebIdentity(L"Wrong user",{},old);
    REQUIRE(manager.webSession().cookie=="SAPISID=second"&&manager.webSession().name==L"Mai");
    manager.updateWebCookies("SAPISID=rotated; Domain=.youtube.com",manager.epoch());
    REQUIRE(manager.webSession().cookie=="SAPISID=rotated");
    rejected([&]{manager.apply({Action::SignOut,{},L"web_sapisid"},{});});
    rejected([&]{manager.apply({Action::SelectChannel,{},L"missing"},{});});
    SessionManager restart(temp.folder);
    restart.apply({Action::Restore},{});
    REQUIRE(restart.status().active==1&&restart.webSession().pageId=="second-page");
    REQUIRE(restart.webSession().cookie=="SAPISID=rotated");
    restart.apply({Action::SignOut,{},L"ym_second"},{});
    REQUIRE(!restart.status().signedIn()&&restart.status().channels.size()==1);
    AuthenticationService remaining(temp.folder);
    REQUIRE(!remaining.hasWebSession());
    remaining.apply({Action::SelectChannel,{},L"web_sapisid"},{});
    REQUIRE(remaining.webSession().cookie=="SAPISID=legacy"&&remaining.webSession().region==L"VN");
    remaining.apply({Action::SignOut},{});
    REQUIRE(!fs::exists(file));
}
void personalHome(){
    auto header=yt::detail::accountHeader(parse(R"({"actions":[{"openPopupAction":{"popup":{
        "multiPageMenuRenderer":{"header":{"activeAccountHeaderRenderer":{
            "accountName":{"runs":[{"text":"Mai"}]},
            "accountPhoto":{"thumbnails":[{"url":"https://yt3.ggpht.com/image"},{"url":"https://example.invalid/a"}]}
        }}}}}}]})"));
    REQUIRE(header.name==L"Mai"&&header.picture==L"https://yt3.ggpht.com/image");
    auto session=[](std::string_view config){
        return parse(rust::sessionFromHtml("SAPISID=fixture",config,{}));
    };
    rejected([&]{session(R"({"LOGGED_IN":false,"USER_SESSION_ID":"stale"})");});
    rejected([&]{session(R"({"loggedOut":true,"USER_SESSION_ID":"stale"})");});
    rejected([&]{session(R"({"USER_SESSION_ID":""})");});
    auto personal=session(R"({"USER_SESSION_ID":"owner","DATASYNC_ID":"owner||","SESSION_INDEX":"1"})");
    REQUIRE(personal["account_id"]=="owner"&&personal["page_id"]==""&&personal["session_index"]==1);
    auto channel=session(R"({"USER_SESSION_ID": "owner","datasyncId":"channel||owner","SESSION_INDEX": 2,
        "ACCOUNT_NAME":"Mai \u0026 Lan","INNERTUBE_CONTEXT_HL":"vi","INNERTUBE_CONTEXT_GL":"VN"})");
    REQUIRE(channel["account_id"]=="channel"&&channel["page_id"]=="channel"&&channel["session_index"]==2);
    REQUIRE(channel["name"]=="Mai & Lan"&&channel["language"]=="vi"&&channel["region"]=="VN");
    auto req=rust::prepare(L"browse",L"1.20261006.10.00",L"fixture",str(channel,"region"),
        Request{Endpoint::Browse,Compatibility::page(Page::Discover)}.body,"SAPISID=fixture",2,"channel",str(channel,"language"));
    auto body=parse(req.body);
    REQUIRE(body["browseId"]=="FEmusic_home"&&body["context"]["client"]["hl"]=="vi"&&body["context"]["client"]["gl"]=="VN");
    REQUIRE(req.headers.contains(L"X-Goog-AuthUser: 2")&&req.headers.contains(L"X-Goog-PageId: channel"));

    auto data=parse(R"({
      "responseContext":{"serviceTrackingParams":[{},{"params":[{"key":"logged_in","value":"0"}]}]},
      "contents":{"sectionListRenderer":{"contents":[
        {"musicCarouselShelfRenderer":{
          "header":{"musicCarouselShelfBasicHeaderRenderer":{"title":{"runs":[{"text":"Nghe lại"}]}}},
          "contents":[
            {"musicTwoRowItemRenderer":{"videoId":"abcdefghijk","title":{"simpleText":"Song"},
              "subtitle":{"runs":[{"text":"Bài hát"},{"text":" • "},{"text":"Mai"}]}}},
            {"musicTwoRowItemRenderer":{"videoId":"abcdefghij2","title":{"simpleText":"Disliked"},
              "menu":{"menuRenderer":{"topLevelButtons":[{"likeButtonRenderer":{"likeStatus":"DISLIKE"}}]}}}}
          ]}},
        {"musicShelfRenderer":{"title":{"simpleText":"For you"},"contents":[
          {"musicResponsiveListItemRenderer":{"videoId":"abcdefghijk","title":{"simpleText":"Song"}}},
          {"musicResponsiveListItemRenderer":{"videoId":"abcdefghij3","title":{"simpleText":"Other"}}}
        ]}}
      ]}}
    })");
    REQUIRE(yt::detail::isLoggedOut(data));
    data["responseContext"]["serviceTrackingParams"][1]["params"][0]["value"]="1";
    REQUIRE(!yt::detail::isLoggedOut(data));
    REQUIRE(yt::detail::isLoggedOut(parse(R"({"responseContext":{"mainAppWebResponseContext":{"loggedOut":true}}})")));
    auto home=yt::detail::catalog(data,{Page::Discover});
    REQUIRE(home.rows.size()==3&&home.shelves.size()==2);
    REQUIRE(home.shelves[0].title==L"Nghe lại"&&home.shelves[0].count==1&&home.rows[0].artist==L"Mai");
    REQUIRE(home.shelves[1].first==1&&home.shelves[1].count==2&&home.rows[1].id==home.rows[0].id);
    REQUIRE(!home.shelves[0].trackList&&home.shelves[1].trackList);
    REQUIRE(home.rows[2].id==L"abcdefghij3");
    REQUIRE(yt::detail::catalog(data,{Page::History}).rows.size()==4);
}
void releaseShelves(){
    auto data=parse(R"({"contents":{"sectionListRenderer":{"contents":[
        {"musicCarouselShelfRenderer":{
          "header":{"musicCarouselShelfBasicHeaderRenderer":{
            "title":{"runs":[{"text":"Đĩa đơn","navigationEndpoint":{"browseEndpoint":{"browseId":"UC1234567890123456789012"}}}]},
            "moreContentButton":{"buttonRenderer":{"command":{"browseEndpoint":{
              "browseId":"MPADUC1234567890123456789012","params":"singles%3D"}}}}}},
          "contents":[{"musicTwoRowItemRenderer":{"title":{"simpleText":"Single"},
            "navigationEndpoint":{"browseEndpoint":{"browseId":"MPREtest"}}}}]}},
        {"musicCarouselShelfRenderer":{
          "header":{"musicCarouselShelfBasicHeaderRenderer":{"title":{"simpleText":"Nhạc mới"},
            "moreContentButton":{"buttonViewModel":{"onTap":{"innertubeCommand":{"browseEndpoint":{
              "browseId":"FEmusic_new_releases_albums"}}}}}}},
          "contents":[{"musicTwoRowItemRenderer":{"title":{"simpleText":"New album"},
            "navigationEndpoint":{"browseEndpoint":{"browseId":"MPREtest2"}}}}]}}
    ]}}})");
    auto page=yt::detail::catalog(data,{Page::Explore});
    REQUIRE(page.shelves.size()==2);
    auto& singles=page.shelves[0];
    REQUIRE(singles.more.kind==Kind::Category&&singles.more.id==L"MPADUC1234567890123456789012");
    REQUIRE(singles.more.params==L"singles%3D"&&page.shelves[1].more.id==L"FEmusic_new_releases_albums");
    page.more=L"parent";page.editable=true;
    auto section=page.section(page.shelves[1]);
    REQUIRE(section.title==L"Nhạc mới"&&section.rows.size()==1&&section.rows.front().title==L"New album");
    REQUIRE(!section.editable&&section.more.empty()&&page.section({L"Bad",99,SIZE_MAX}).rows.empty());
    auto grid=parse(R"({"header":{"musicHeaderRenderer":{"title":{"simpleText":"Artist"}}},
        "contents":{"gridRenderer":{"items":[{"musicTwoRowItemRenderer":{"title":{"simpleText":"Single"},
          "navigationEndpoint":{"browseEndpoint":{"browseId":"MPREtest"}}}}]}}})");
    auto full=yt::detail::catalog(grid,{Page::Details,{},singles.more});
    REQUIRE(full.title==singles.title&&full.subtitle==L"Artist"&&full.rows.size()==1);
}
void collaborators(){
    auto data=parse(R"({
      "contents":{"sectionListRenderer":{"contents":[
        {"musicShelfRenderer":{"contents":[
          {"musicResponsiveListItemRenderer":{
            "videoId":"abcdefghijk","title":{"simpleText":"Duet"},
            "flexColumns":[{},{"musicResponsiveListItemFlexColumnRenderer":{"text":{"runs":[
              {"text":"Song"},{"text":" • "},
              {"text":"A, B","navigationEndpoint":{"browseEndpoint":{"browseId":"UC1234567890123456789012"}}},
              {"text":" & "},
              {"text":"Tâm","navigationEndpoint":{"browseEndpoint":{"browseId":"UC2234567890123456789012"}}},
              {"text":"Tâm","navigationEndpoint":{"browseEndpoint":{"browseId":"UC2234567890123456789012"}}},
              {"text":" • "},{"text":"Album","navigationEndpoint":{"browseEndpoint":{"browseId":"MPRE12345"}}}
            ]}}}]}},
          {"playlistPanelVideoRenderer":{
            "videoId":"abcdefghij2","title":{"simpleText":"Radio"},
            "shortBylineText":{"runs":[{"text":"A, B","navigationEndpoint":{"browseEndpoint":{"browseId":"MPLAartist1"}}}]},
            "longBylineText":{"runs":[
              {"text":"A, B","navigationEndpoint":{"browseEndpoint":{"browseId":"MPLAartist1"}}},
              {"text":" and "},{"text":"日本語","navigationEndpoint":{"browseEndpoint":{"browseId":"MPLAartist2"}}},
              {"text":" • "},{"text":"3:45"}
            ]}}},
          {"musicTwoRowItemRenderer":{
            "videoId":"abcdefghij3","title":{"simpleText":"Group"},
            "subtitle":{"runs":[{"text":"C, D & E","navigationEndpoint":{"browseEndpoint":{"browseId":"MPLAartist3"}}}]}}}
        ]}}
      ]}}
    })");
    auto r=yt::detail::catalog(data,{Page::Search,L"Duet"});
    REQUIRE(r.rows.size()==3);
    auto& duet=r.rows[0];auto& radio=r.rows[1];auto& group=r.rows[2];
    REQUIRE(duet.credits.size()==2&&duet.credits[0].name==L"A, B"&&duet.credits[1].name==L"Tâm");
    REQUIRE(duet.artist==L"A, B, Tâm"&&duet.credits.front().channel==duet.channel&&duet.albumId==L"MPRE12345");
    REQUIRE(duet.credits[1].channel==L"UC2234567890123456789012");
    REQUIRE(radio.credits.size()==2&&radio.credits[1].channel==L"MPLAartist2"&&radio.seconds==225);
    REQUIRE(group.credits.size()==1&&group.credits.front().name==L"C, D & E");
    Track t;t.artist=group.artist;t.credits=group.credits;t.path=L"ytm:abcdefghij3";t.prepare();
    REQUIRE(t.credits.size()==1&&t.hasArtist(L"C, D & E")&&!t.hasArtist(L"E"));
    auto legacy=artistNames(L"A, B, C",L"MPLAartist1",true);
    REQUIRE(legacy.size()==3&&legacy[0].channel==L"MPLAartist1"&&legacy[1].channel.empty());
    auto local=artistNames(L"AC/DC; Tyler, The Creator; A & B feat. Nhật; Nhật");
    REQUIRE(local.size()==4&&local[1].name==L"Tyler, The Creator"&&local.back().name==L"Nhật");
}
void metadata(){
    auto data=parse(R"({
      "contents":{"sectionListRenderer":{"contents":[
        {"musicCardShelfRenderer":{
          "title":{"runs":[{"text":"Nghệ sĩ"}]},
          "onTap":{"browseEndpoint":{"browseId":"UC1234567890123456789012"}},
          "thumbnail":{"thumbnails":[{"url":"https://lh3.googleusercontent.com/release","width":1600}]},
          "foregroundThumbnail":{"musicThumbnailRenderer":{"thumbnail":{"thumbnails":[
            {"url":"https://yt3.googleusercontent.com/performer","width":512}]}}},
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
    REQUIRE(artist.image==L"https://yt3.googleusercontent.com/performer");
    auto detail=yt::detail::catalog(parse(R"({
        "header":{"musicImmersiveHeaderRenderer":{
            "thumbnail":{"thumbnails":[{"url":"https://lh3.googleusercontent.com/banner","width":1200}]},
            "avatar":{"thumbnails":[{"url":"https://yt3.googleusercontent.com/portrait","width":768}]},
            "monthlyListenerCount":{"runs":[{"text":"48K monthly audience"}]},
            "subscriptionButton":{"subscribeButtonRenderer":{"subscriberCountText":{"runs":[{"text":"1.2K"}]}}}
        }},"contents":{"musicShelfRenderer":{"contents":[]}}
    })"),{Page::Details,{},artist});
    REQUIRE(detail.subtitle==L"1.2K subscribers  ·  48K monthly audience");
    REQUIRE(detail.image==L"https://yt3.googleusercontent.com/portrait");
    auto fallback=yt::detail::catalog(parse(R"({
        "header":{"musicVisualHeaderRenderer":{
            "foregroundThumbnail":{"thumbnails":[{"url":"https://example.org/ignored","width":500}]},
            "thumbnail":{"thumbnails":[{"url":"https://lh3.googleusercontent.com/banner","width":1024}]}
        }},"contents":{"musicShelfRenderer":{"contents":[]}}
    })"),{Page::Details,{},artist});
    REQUIRE(fallback.image==L"https://lh3.googleusercontent.com/banner");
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
    auto library=parse(R"({"contents":{"gridRenderer":{"items":[
        {"musicTwoRowItemRenderer":{"title":{"simpleText":"Liked Music"},
            "navigationEndpoint":{"browseEndpoint":{"browseId":"VLLM"}}}},
        {"musicTwoRowItemRenderer":{"title":{"simpleText":"My playlist"},
            "navigationEndpoint":{"browseEndpoint":{"browseId":"VLPLmine"}},
            "menu":{"menuRenderer":{"items":[{"menuNavigationItemRenderer":{"navigationEndpoint":{"playlistEditorEndpoint":{}}}}]}}}},
        {"musicTwoRowItemRenderer":{"title":{"simpleText":"Saved playlist"},
            "navigationEndpoint":{"browseEndpoint":{"browseId":"VLPLsaved"}}}},
        {"musicResponsiveListItemRenderer":{"title":{"simpleText":"Liked song"},"playlistItemData":{"videoId":"12345678901"}}},
        {"musicResponsiveListItemRenderer":{"title":{"simpleText":"Liked video"},"playlistItemData":{"videoId":"abcdefghijk"}}},
        {"continuationItemRenderer":{"continuationEndpoint":{"continuationCommand":{"token":"library-more"}}}}
    ]}}})");
    auto favorites=yt::detail::catalog(library,{Page::Likes});
    REQUIRE(favorites.rows.size()==2&&favorites.rows.front().id==L"12345678901"&&favorites.more==L"library-more");
    auto savedLists=yt::detail::catalog(library,{Page::MyPlaylists});
    REQUIRE(savedLists.rows.size()==3&&savedLists.more==L"library-more");
    REQUIRE(savedLists.rows[0].id==L"LM"&&!savedLists.rows[0].editable);
    REQUIRE(savedLists.rows[1].id==L"PLmine"&&savedLists.rows[1].editable&&!savedLists.rows[2].editable);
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
    REQUIRE(request==parse(R"({"videoId":"12345678901","playlistId":"RDAMVM12345678901","params":"wAEB8gECeAE%3D",
        "enablePersistentPlaylistPanel":true,"isAudioOnly":true,"tunerSettingValue":"AUTOMIX_SETTING_NORMAL"})"));
    seed.source={Kind::Video,L"abcdefghijk"};
    auto other=parse(yt::detail::radioBody(seed));
    REQUIRE(other.at("videoId")=="abcdefghijk"&&other.at("playlistId")=="RDAMVMabcdefghijk");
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
    REQUIRE(yt::detail::lyricsText(parse(R"({"contents":{"elementRenderer":{"newElement":{"type":{"componentType":{"model":{
        "timedLyricsModel":{"lyricsData":{"timedLyricsData":[
            {"cueRange":{"startTimeMilliseconds":"0","endTimeMilliseconds":"1820"},"lyricLine":"First"},
            {"cueRange":{"startTimeMilliseconds":9300,"endTimeMilliseconds":10400},"lyricLine":"Later"},
            {"cueRange":{"startTimeMilliseconds":"unknown"},"lyricLine":"invalid"},
            {"cueRange":{},"lyricLine":"missing"}]}}
        }}}}}}})"))==L"[00:00.000]First<00:01.820>\n[00:09.300]Later<00:10.400>\n");
    REQUIRE(yt::detail::lyricsText(parse(R"({"contents":{
        "elementRenderer":{"newElement":{"type":{"componentType":{"model":{"timedLyricsModel":{"lyricsData":{
            "timedLyricsData":[{"cueRange":{"startTimeMilliseconds":"0"},"lyricLine":"♪"}]}}}}}}},
        "sectionListRenderer":{"contents":[{"musicDescriptionShelfRenderer":{"description":{"runs":[{"text":"Plain"}]}}}]}
    }})"))==L"Plain");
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
        // Releasing the RAM cache must not revoke a worker's in-flight
        // immutable response, clear the disk copy or retain RAM-only keys.
        c.obtain("volatile",20,false,{},[]{return "transient";});
        c.releaseMemory();
        REQUIRE(*value=="first");
        REQUIRE(*c.obtain("volatile",20,false,{},[]{return "reloaded";})=="reloaded");
        REQUIRE(*c.obtain("browse",60,true,{},[]{return "fresh";},true)=="fresh");
        c.obtain("query",20,false,{},[]{return "memory only";});
        c.obtain("home",60,true,{},[]{return "old cursor";});
    }
    MetadataCache c(temp.folder,counts);
    REQUIRE(*c.obtain("browse",60,true,{},[]{return "err";})=="fresh"&&counts.diskHits==1);
    REQUIRE(*c.obtain("query",20,false,{},[]{return "new query";})=="new query");
    // Offline use must not pin a visitor-specific cursor across sessions.
    constexpr auto offline=MetadataCache::DiskUse::OfflineFallback;
    auto disconnected=[]()->std::string{throw std::runtime_error("unavailable");};
    REQUIRE(*c.obtain("home",60,true,{},disconnected,false,offline)=="old cursor");
    std::stop_source stopped;
    bool cancelled=false;
    try{
        c.obtain("home",60,true,stopped.get_token(),[&]{stopped.request_stop();return disconnected();},false,offline);
    }catch(const std::runtime_error&){cancelled=true;}
    REQUIRE(cancelled);
    bool failedRefresh=false;
    try{c.obtain("home",60,true,{},disconnected,true,offline);}
    catch(const std::runtime_error&){failedRefresh=true;}
    REQUIRE(failedRefresh);
    bool previewed=false;
    auto preview=[&](std::string_view data){previewed=data=="old cursor";};
    auto renewed=c.obtain("home",60,true,{},[&]{return previewed?"new cursor":"late";},false,offline,preview);
    REQUIRE(previewed&&*renewed=="new cursor");
    REQUIRE(*c.obtain("home",60,true,{},[]{return "unnecessary fetch";},false,offline)=="new cursor");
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
        webAccounts();puts("Protected session migration, switching, stale updates and sign-out passed");
        personalHome();puts("Account identity, signed-out detection and personalized Home shelves passed");
        metadata();puts("Catalog, continuation, lyrics and metadata parsing passed");
        releaseShelves();puts("Discography filters, release links and isolated shelf snapshots passed");
        collaborators();puts("Linked artists, guest IDs, duplicates, punctuation and legacy credits passed");
        previewShelves();puts("Artist preview sections, duplicate tracks and viewport mapping passed");
        searchGroups();puts("Search grouping, original row actions and responsive lead layout passed");
        formats();puts("Direct-format selection and playback restrictions passed");
        caching();puts("Cache bounds, expiry, refresh, reuse and cancellation passed");
        CoUninitialize();
        return 0;
    }catch(const std::exception& e){puts(e.what());}
    catch(...){puts("Unexpected error");}
    return 1;
}
