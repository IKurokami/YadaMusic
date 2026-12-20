// SPDX-License-Identifier: GPL-3.0-only
// Windows adaptation of ytm-rs src/ytmapi.rs. See licenses/ytm-rs.md.
#include "innertube/curl_transport.h"
#include "innertube/innertube.h"
#include <chrono>
#include "innertube/rust_backend.h"

namespace pm::yt {
namespace {
struct ServiceError:std::runtime_error {using std::runtime_error::runtime_error;};
void checkStop(Stop stop){
    if(stop.stop_requested())throw ServiceError("Request cancelled");
}
void delay(Stop stop,int ms){
    std::condition_variable_any cv;
    std::mutex mutex;std::unique_lock lock(mutex);
    cv.wait_for(lock,stop,std::chrono::milliseconds(ms),[]{return false;});
    checkStop(stop);
}
Str field(std::string_view text,std::string_view marker){
    auto start=text.find(marker);
    if(start==std::string_view::npos)return {};
    auto rest=text.substr(start+marker.size());
    auto end=rest.find('"');
    return end<=2048?wide(rest.substr(0,end)):Str{};
}
}
bool detail::isLoggedOut(Node response){
    auto context=sub(response,"responseContext");
    if(flag(sub(context,"mainAppWebResponseContext"),"loggedOut")||flag(context,"loggedOut"))return true;
    // serviceTrackingParams is an array, not an object.
    auto st=array(context,"serviceTrackingParams");
    if(!st)return false;
    for(const auto& s:*st){
        auto params=array(s,"params");
        if(!params)continue;
        for(const auto& p:*params){
            if(str(p,"key")!=L"logged_in")continue;
            auto value=member(p,"value");
            if(value&&(*value=="0"||*value==0||*value==false||*value=="false"))return true;
        }
    }
    return false;
}
View Compatibility::endpoint(Endpoint endpoint){
    switch(endpoint){
    case Endpoint::Search:return L"search";
    case Endpoint::Browse:return L"browse";
    case Endpoint::Next:case Endpoint::Radio:case Endpoint::Mix:case Endpoint::Song:return L"next";
    case Endpoint::Suggestions:return L"music/get_search_suggestions";
    }
    throw std::invalid_argument("Unknown music operation");
}
Str Compatibility::filter(Filter filter){return rust::param(unsigned(filter));}
View Compatibility::page(Page page){
    switch(page){
    case Page::Discover:return L"FEmusic_home";
    case Page::Explore:return L"FEmusic_explore";
    case Page::Moods:return L"FEmusic_moods_and_genres";
    case Page::Releases:return L"FEmusic_new_releases";
    case Page::Trending:return L"FEmusic_charts";
    default:throw std::invalid_argument("Unknown music page");
    }
}
Str Compatibility::version(){return rust::param(255);}
Str SessionManager::country(){std::scoped_lock lock(visitorMutex);return region;}
Str SessionManager::clientVersion(Stop stop,Counters& counters){
    {
        std::unique_lock lock(visitorMutex);
        versionReady.wait(lock,stop,[&]{return !loadingVersion;});
        checkStop(stop);
        if(now()<deniedUntil)throw ServiceError("The service did not allow this music session. Try again later");
        if(now()<checkVersion)return version;
        if(version.empty())version=Compatibility::version();
        loadingVersion=true;
    }
    struct Finish {
        SessionManager& session;
        ~Finish(){
            {std::scoped_lock lock(session.visitorMutex);session.loadingVersion=false;}
            session.versionReady.notify_all();
        }
    } finish{*this};
    auto allowed=[&](const auto& response){
        checkStop(stop);
        if(!response)return;
        auto code=response->status;
        if(code==401||code==403||code==429||((code==503||code==408)&&response->retrySeconds>0)){
            std::scoped_lock lock(visitorMutex);
            deniedUntil=now()+std::max(60L,response->retrySeconds);
            throw ServiceError("The service did not allow this music session. Try again later");
        }
    };
    const auto previous=epoch();
    auto web=webSession();
    auto headers=web.active()?L"Cookie: "+wide(web.cookie)+L"\r\n":Str(L"Cookie: SOCS=CAISAiAD\r\n");
    auto page=sendRequest({Compatibility::origin,headers,{},4*1024*1024},counters,stop);
    SecureZeroMemory(headers.data(),headers.size()*sizeof(wchar_t));
    if(previous!=epoch())throw ServiceError("Account changed. Refresh this page");
    if(web.active()&&page&&page->status==401)throw ServiceError("Please sign in to YouTube Music again");
    allowed(page);
    Str current,id,gl;
    if(page&&page->status==200){
        auto& body=page->body;
        current=field(body,"\"INNERTUBE_CLIENT_VERSION\":\"");
        if(current.empty())current=field(body,"\"INNERTUBE_CONTEXT_CLIENT_VERSION\":\"");
        gl=field(body,"\"INNERTUBE_CONTEXT_GL\":\"");
        id=field(body,"\"VISITOR_DATA\":\"");
        if(web.active()){
            // Refresh old single-session profiles with the same account and
            // locale metadata that a new sign-in would receive.
            auto raw=rust::sessionFromHtml(web.cookie,body,page->setCookies);
            auto config=readDocument(raw);
            SecureZeroMemory(raw.data(),raw.size());
            if(!config)throw ServiceError("Please sign in to YouTube Music again");
            std::scoped_lock lock(mutex);
            if(previous!=epoch()||!auth)throw ServiceError("Account changed. Refresh this page");
            auth->updateWebContext(*config);
            auth->updateWebCookies(page->setCookies);
        }else if(current.empty()||id.empty()){
            auto config=sendRequest({L"https://music.youtube.com/sw.js_data",L"Cookie: SOCS=CAISAiAD\r\n",{},256*1024},counters,stop);
            allowed(config);
            if(config&&config->status==200){
                auto doc=readDocument(config->body);
                Node data=doc?Node(*doc):Node{};
                for(unsigned index:{0u,2u,0u,0u}){
                    if(!data||!data->is_array()||index>=data->size()){data={};break;}
                    data=(*data)[index];
                }
                if(data&&data->is_array()&&data->size()>16){
                    if((*data)[16].is_string())current=wide((*data)[16].get_ref<const std::string&>());
                    if((*data)[13].is_string())id=wide((*data)[13].get_ref<const std::string&>());
                }
            }
        }
    }
    checkStop(stop);
    if(!web.active())rememberVisitor(id);
    std::scoped_lock lock(visitorMutex);
    if(previous!=epoch())throw ServiceError("Account changed. Refresh this page");
    checkVersion=now()+60;
    if(current.size()>=12&&current.size()<32&&current.starts_with(L"1.")&&
       current.find_first_not_of(L"0123456789.")==Str::npos){
        version=std::move(current);checkVersion=now()+6*3600;
    }
    if(gl.size()==2&&std::ranges::all_of(gl,[](wchar_t c){return c>=L'A'&&c<=L'Z';}))region=gl;
    return version;
}
Status SessionManager::status(){
    std::scoped_lock lock(mutex);
    return auth?auth->status():Status{};
}
Str SessionManager::apply(const Command& cmd,Stop stop){
    std::scoped_lock lock(mutex);
    checkStop(stop);
    if(auth&&cmd.action==Action::Restore)return {};
    if(!auth){
        if(cmd.action==Action::Restore&&!fs::exists(root/L"google.dat")&&!fs::exists(root/L"ytm-session.dat"))return {};
        auth=std::make_unique<AuthenticationService>(root);
    }
    auto result=auth->apply(cmd,stop);
    auto st=auth->status();
    selected=st.signedIn();
    webSignedIn=st.webSignedIn();
    lastRotate=0;
    ++generation;
    {std::scoped_lock guard(visitorMutex);visitor.clear();region.clear();checkVersion=deniedUntil=0;}
    return result;
}
Grant SessionManager::grant(Stop stop){
    if(!selected.load())return {{},epoch()};
    std::scoped_lock lock(mutex);
    return auth->grant(epoch(),stop);
}
void SessionManager::expire(uint64_t previous){
    std::scoped_lock lock(mutex);
    if(auth&&previous==epoch())auth->expire();
}
WebSession SessionManager::webSession()const{
    if(!webSignedIn.load())return {};
    std::scoped_lock lock(mutex);
    return auth?auth->webSession():WebSession{};
}
void SessionManager::setWebIdentity(View name,View picture,uint64_t previous){
    std::scoped_lock lock(mutex);
    if(previous==epoch()&&auth)auth->setWebIdentity(name,picture);
}
void SessionManager::updateWebCookies(std::string_view setCookies,uint64_t previous){
    if(!webSignedIn.load()||setCookies.empty())return;
    std::scoped_lock lock(mutex);
    if(previous==epoch()&&auth)auth->updateWebCookies(setCookies);
}
bool SessionManager::rotateWebCookies(Stop stop,Counters& counters,uint64_t previous){
    std::string cookie;
    {
        std::scoped_lock lock(mutex);
        if(previous!=epoch()||!auth||!auth->hasWebSession())return false;
        double t=now();
        if(lastRotate&&t-lastRotate<60.0)return true;
        lastRotate=t;
        cookie=auth->webSession().cookie;
    }
    if(cookie.empty())return false;
    Str hdr=L"Origin: https://accounts.youtube.com\r\nContent-Type: application/json\r\nCookie: "+wide(cookie)+L"\r\n";
    SecureZeroMemory(cookie.data(),cookie.size());
    auto r=sendRequest({L"https://accounts.youtube.com/RotateCookies",hdr,R"([000,"-0000000000000000000"])",256*1024,true},counters,stop);
    SecureZeroMemory(hdr.data(),hdr.size()*sizeof(wchar_t));
    if(!r||r->status!=200)return false;
    if(!r->setCookies.empty())updateWebCookies(r->setCookies,previous);
    return previous==epoch();
}
void SessionManager::rememberVisitor(View id){
    if(id.empty()||id.size()>2048||!std::ranges::all_of(id,[](wchar_t c){return c>32&&c<127;}))return;
    std::scoped_lock lock(visitorMutex);
    if(visitor.empty()||now()>=validUntil){visitor=id;validUntil=now()+6*3600;}
}
Str SessionManager::visitorId(){
    std::scoped_lock lock(visitorMutex);
    if(now()>=validUntil)visitor.clear();
    return visitor;
}
InnerTubeClient::VerifiedResponse InnerTubeClient::perform(View endpointName,const std::string& rawBody,bool publicDisk,bool signedWeb,uint64_t epoch,Stop stop){
    auto version=session.clientVersion(stop,counters);
    auto web=session.webSession();
    auto visitor=signedWeb?web.visitorData:session.visitorId();
    auto country=web.region.empty()?session.country():web.region;
    bool rotated=false;
    for(int attempt=0;;++attempt){
        checkStop(stop);
        if(retryAt>now())throw ServiceError("YouTube Music is busy. Try again later");
        if(attempt){++counters.retries;delay(stop,350<<(attempt-1));}
        if(session.epoch()!=epoch||web.active()!=signedWeb)throw ServiceError("Account changed. Refresh this page");
        auto prepared=rust::prepare(endpointName,version,visitor,country,rawBody,
            web.cookie,web.sessionIndex,web.pageId,web.language);
        auto response=sendRequest({prepared.url,prepared.headers,prepared.body,Compatibility::responseLimit,true},counters,stop);
        SecureZeroMemory(prepared.headers.data(),prepared.headers.size()*sizeof(wchar_t));
        if(!response){
            if(response.error()==NetworkFailure::Transient&&attempt<2)continue;
            throw ServiceError(message(response.error()));
        }
        checkStop(stop);
        if(session.epoch()!=epoch)throw ServiceError("Account changed. Refresh this page");
        if(signedWeb&&!response->setCookies.empty()){
            session.updateWebCookies(response->setCookies,epoch);
            web=session.webSession();
        }
        const auto status=response->status;
        const auto retry=response->retrySeconds;
        auto bytes=std::move(response->body);
        if(status==429||((status==503||status==408)&&retry>0)){
            retryAt=now()+(retry>0?retry:30);
            throw ServiceError("YouTube Music requested a pause. Try again later");
        }
        if((status==408||status==500||status==502||status==503||status==504)&&attempt<2)continue;
        // ytm-rs: YouTube Music intermittently refuses (403) a request and accepts the retry moments later.
        if(status==403&&attempt<3)continue;
        if(status==403)throw ServiceError("YouTube Music denied access to this operation");
        if(status==404)throw ServiceError("This music page is unavailable");
        if(status!=200&&status!=401)throw ServiceError(std::format("YouTube Music returned HTTP {}",status));
        auto data=status==200?parse(bytes):Json{};
        // Home can return a valid guest catalog with HTTP 200. It must never
        // enter the signed-in cache, even if renewal fails or already ran.
        if(status==401||(signedWeb&&detail::isLoggedOut(data))){
            if(signedWeb&&!rotated&&session.rotateWebCookies(stop,counters,epoch)){
                rotated=true;web=session.webSession();continue;
            }
            throw ServiceError("Please sign in to YouTube Music again");
        }
        if(sub(data,"error"))throw ServiceError("YouTube Music rejected the request");
        if(session.epoch()!=epoch)throw ServiceError("Account changed. Refresh this page");
        if(!signedWeb)session.rememberVisitor(str(sub(data,"responseContext"),"visitorData"));
        if(publicDisk&&!web.active()){
            for(auto key:{"responseContext","trackingParams"})data.erase(key);
            bytes=data.dump();
        }
        return {std::move(data),std::move(bytes)};
    }
}
Json InnerTubeClient::call(const Request& req,Stop stop){
    checkStop(stop);
    auto epoch=session.epoch();
    bool signedWeb=session.hasWebSession();
    auto endpointName=Compatibility::endpoint(req.endpoint);
    auto key=(signedWeb?"web|"+std::to_string(epoch)+"|":"public|")+utf8(endpointName)+"|"+req.body;
    bool disk=req.publicDisk&&!signedWeb;
    int ttl=req.endpoint==Endpoint::Suggestions?25:req.endpoint==Endpoint::Browse?600:req.endpoint==Endpoint::Search?120:60;
    std::optional<Json> fresh;
    auto bytes=cache.obtain(std::move(key),ttl,disk,stop,[&]{
        auto verified=perform(endpointName,req.body,disk,signedWeb,epoch,stop);
        fresh.emplace(std::move(verified.data));
        return std::move(verified.bytes);
    },req.refresh,req.diskUse);
    if(session.epoch()!=epoch)throw ServiceError("Account changed. Refresh this page");
    checkStop(stop);
    return fresh?std::move(*fresh):parse(*bytes);
}
Json InnerTubeClient::callSignedIn(View endpointName,const Json& body,Stop stop){
    checkStop(stop);
    auto epoch=session.epoch();
    if(!session.hasWebSession())throw ServiceError("Sign in to YouTube Music first");
    return perform(endpointName,body.dump(),false,true,epoch,stop).data;
}
}
