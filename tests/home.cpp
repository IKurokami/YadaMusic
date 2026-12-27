// Exercise the native and Rust request path with two synthetic identities.
// This executable supplies the transport instead of linking curl_transport.cpp.
#include "innertube/innertube.h"
#include "innertube/curl_transport.h"
#include <cstdio>
using namespace pm;
using namespace pm::yt;

namespace {
bool expired{};
int renewals{},guestRequests{};
void require(bool ok,const char* what){if(!ok)throw std::runtime_error(what);}
struct Profile {
    fs::path root=fs::temp_directory_path()/std::format(L"YadaMusic-Home-{}-{}",GetCurrentProcessId(),GetTickCount64());
    Profile(){require(fs::create_directory(root),"Temporary profile failed");}
    ~Profile(){std::error_code ec;fs::remove_all(root,ec);}
};
}

namespace pm::yt {
const char* message(NetworkFailure){return "Unexpected test request";}
std::expected<HttpResult,NetworkFailure> sendRequest(const CurlRequest& req,Counters&,Stop){
    auto ok=[](std::string data){return HttpResult{200,{},0,std::move(data)};};
    bool first=req.headers.contains(L"SAPISID=alpha");
    bool second=req.headers.contains(L"SAPISID=beta");
    if(!first&&!second)++guestRequests;
    if(req.url.ends_with(L"/RotateCookies")){
        ++renewals;return ok("{}");
    }
    if(req.url==Compatibility::origin||req.url==Str(Compatibility::origin)+L"/"){
        if(!first&&!second)return ok(R"({"VISITOR_DATA":"guest","INNERTUBE_CLIENT_VERSION":"1.20261006.10.00"})");
        return ok(first?R"({"USER_SESSION_ID":"one","SESSION_INDEX":0,"VISITOR_DATA":"first","HL":"vi","GL":"VN"})":
            R"({"USER_SESSION_ID":"two","SESSION_INDEX":1,"VISITOR_DATA":"second","HL":"en","GL":"US"})");
    }
    if(req.url.starts_with(L"https://www.youtube.com/"))return ok("{}");
    if(req.url.contains(L"/account/account_menu")){
        return ok(first?R"({"actions":[{"openPopupAction":{"popup":{"multiPageMenuRenderer":{"header":{
            "activeAccountHeaderRenderer":{"accountName":{"simpleText":"Mai"}}}}}}}]})":"{}");
    }
    if(!req.url.contains(L"/browse?"))return std::unexpected(NetworkFailure::Configuration);
    auto body=parse(req.body);
    require(body["browseId"]=="FEmusic_home","Wrong Home endpoint");
    if(first||second){
        auto& client=body["context"]["client"];
        require(req.headers.contains(L"Authorization: SAPISIDHASH "),"Missing sign-in");
        require(req.headers.contains(first?L"X-Goog-AuthUser: 0":L"X-Goog-AuthUser: 1"),"Wrong account index");
        require(client["visitorData"]==(first?"first":"second"),"Visitor leaked between profiles");
        require(client["hl"]==(first?"vi":"en")&&client["gl"]==(first?"VN":"US"),"Locale leaked between profiles");
    }
    if(expired||(!first&&!second))return ok(R"({
        "responseContext":{"serviceTrackingParams":[{"params":[{"key":"logged_in","value":"0"}]}]},
        "contents":{"musicShelfRenderer":{"title":{"simpleText":"Public"},"contents":[
            {"musicTwoRowItemRenderer":{"videoId":"public00001","title":{"simpleText":"Anonymous"}}}]}}})");
    return ok(first?R"({"contents":{"musicShelfRenderer":{"title":{"simpleText":"Nghe lại"},"contents":[
        {"musicTwoRowItemRenderer":{"videoId":"first000001","title":{"simpleText":"First"}}}]}}})":
        R"({"contents":{"musicShelfRenderer":{"title":{"simpleText":"Listen again"},"contents":[
        {"musicTwoRowItemRenderer":{"videoId":"second00001","title":{"simpleText":"Second"}}}]}}})");
}
}

int main()try{
    Profile profile;
    auto music=connect(profile.root);
    auto home=[&]{return music->get({Page::Discover},{}).rows.at(0).title;};
    music->apply({Action::WebSignIn,{},L"SAPISID=alpha",L"ym_first"},{});
    require(home()==L"First"&&music->status().channels.at(0).name==L"Mai","First profile missing");
    music->apply({Action::WebSignIn,{},L"SAPISID=beta",L"ym_second"},{});
    require(home()==L"Second"&&music->status().channels.size()==2,"Add account overwrote a profile");
    music->apply({Action::SelectChannel,{},L"ym_first"},{});
    require(home()==L"First","Wrong profile after switch");
    music->apply({Action::WebSignIn,{},L"SAPISID=alpha",L"ym_reconnected"},{});
    require(music->status().channels.size()==2&&music->status().channels[0].id==L"ym_reconnected","Duplicate sign-in");
    require(!guestRequests,"Anonymous request during signed-in use");
    music->apply({Action::UsePublic},{});
    require(home()==L"Anonymous","Guest mode");
    {
        auto reopened=connect(profile.root);
        int before=guestRequests,previews=0;
        auto show=[&](Result cached){
            if(guestRequests==before&&cached.rows.at(0).title==L"Anonymous"&&cached.more.empty())++previews;
        };
        auto live=reopened->get({Page::Discover},{},show);
        require(previews==1&&guestRequests>before&&live.rows.at(0).title==L"Anonymous",
                "Cold Home did not show disk rows before renewing the visitor");
        reopened->releaseMemory();
        Query reload{Page::Discover};reload.refresh=true;
        before=guestRequests;
        reopened->get(reload,{},show);
        require(previews==1&&guestRequests>before,"Explicit reload displayed a stale page");
    }
    music->apply({Action::SelectChannel,{},L"ym_second"},{});
    expired=true;
    bool rejected=false;
    try{home();}catch(const std::runtime_error& e){rejected=std::string_view(e.what()).contains("sign in");}
    require(rejected&&renewals==1,"An expired account accepted the anonymous catalog");
    expired=false;
    require(home()==L"Second","Retry after signed-out response");
    music->apply({Action::SignOut,{},L"ym_second"},{});
    require(!music->status().signedIn()&&music->status().channels.size()==1,"Sign-out isolation");
    puts("Personalized Home, add, switch, reconnect, guest mode, expiration and sign-out passed");
    return 0;
}catch(const std::exception& e){puts(e.what());return 1;}
