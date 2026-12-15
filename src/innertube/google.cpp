#include "innertube/google.h"
#include "innertube/curl_transport.h"
#include "innertube/rust_backend.h"
#include "vault.h"
#include "models/profile_photo.h"
#include "library.h"
namespace pm::yt {
namespace {
constexpr View purpose=L"Pixel Music desktop OAuth v1";
constexpr View webPurpose=L"Pixel Music WebView2 session v1";
constexpr View form=L"Content-Type: application/x-www-form-urlencoded\r\n";
constexpr auto webChannelId=L"web_sapisid";
void wipe(Str& s){SecureZeroMemory(s.data(),s.size()*sizeof(wchar_t));s.clear();}
void wipeNarrow(std::string& s){if(!s.empty())SecureZeroMemory(s.data(),s.size());s.clear();}
bool headerValue(View token){
    return !token.empty()&&token.size()<=8192&&std::ranges::all_of(token,[](wchar_t c){return c>32&&c<127;});
}
Str bearer(View token){
    if(!headerValue(token))throw std::runtime_error("Google did not return a valid access token");
    return L"Authorization: Bearer "+Str(token)+L"\r\n";
}
double lifetime(Node object){
    return now()+std::clamp((member(object,"expires_in")?double(number(object,"expires_in")):3600.)-90.,10.,86400.);
}
bool identity(View value){
    return !value.empty()&&value.size()<=128&&std::ranges::all_of(value,[](wchar_t c){
        return (c>=L'0'&&c<=L'9')||(c>=L'a'&&c<=L'z')||(c>=L'A'&&c<=L'Z')||c==L'_'||c==L'-';
    });
}
}
AuthenticationService::AuthenticationService(const fs::path& root)
    :file(root/L"google.dat"),webFile(root/L"ytm-session.dat"){
    loadWeb();
    auto data=vault::load(file,purpose);
    if(data.empty())return;
    auto stored=parse(data);SecureZeroMemory(data.data(),data.size());
    client=str(stored,"client");secret=str(stored,"secret");
    auto active=str(stored,"active");
    auto channels=array(stored,"channels");
    if(!channels)return;
    for(auto const& raw:*channels){
        auto item=obj(raw);Session session;
        auto& info=session.channel;
        info.id=str(item,"id");info.name=str(item,"name");info.edits=flag(item,"edits");
        info.picture=profilePhoto(str(item,"picture"));
        session.refresh=str(item,"refresh");
        if(!identity(info.id)||sessions.size()>=16)continue;
        info.expired=session.refresh.empty();
        if(info.id==active&&!webSelected)current=int(sessions.size());
        sessions.push_back(std::move(session));
    }
}
AuthenticationService::~AuthenticationService(){
    for(auto& session:sessions){wipe(session.refresh);wipe(session.access);}
    wipe(secret);
    wipeNarrow(web.cookie);wipeNarrow(web.pageId);
}
void AuthenticationService::loadWeb(){
    auto data=vault::load(webFile,webPurpose);
    if(data.empty())return;
    try{
        auto doc=parse(data);SecureZeroMemory(data.data(),data.size());
        auto c=utf8(str(doc,"cookie"));
        if(c.empty())return;
        web.cookie=std::move(c);
        web.pageId=utf8(str(doc,"pageId"));
        web.name=str(doc,"name");
        if(web.name.empty())web.name=L"YouTube Music";
        web.visitorData=str(doc,"visitorData");
        web.sessionIndex=unsigned(number(doc,"sessionIndex"));
        web.premium=flag(doc,"premium");
        webSelected=flag(doc,"selected")||!doc.contains("selected");
    }catch(...){
        SecureZeroMemory(data.data(),data.size());
    }
}
void AuthenticationService::saveWeb()const{
    if(!web.active()){
        std::error_code error;fs::remove(webFile,error);
        return;
    }
    Json doc;
    put(doc,"cookie",wide(web.cookie));
    put(doc,"pageId",wide(web.pageId));
    put(doc,"name",web.name);
    put(doc,"visitorData",web.visitorData);
    doc["sessionIndex"]=web.sessionIndex;
    doc["premium"]=web.premium;
    doc["selected"]=webSelected;
    auto bytes=doc.dump();
    vault::save(webFile,bytes,webPurpose);
    SecureZeroMemory(bytes.data(),bytes.size());
}
void AuthenticationService::save()const{
    if(client.empty()&&sessions.empty()){
        std::error_code error;fs::remove(file,error);
        if(error)throw std::runtime_error("Could not remove protected Google settings");
        return;
    }
    Json stored;put(stored,"client",client);put(stored,"secret",secret);
    if(current>=0)put(stored,"active",sessions.at(current).channel.id);
    auto list=Json::array();
    for(auto& s:sessions){
        Json data;put(data,"id",s.channel.id);put(data,"name",s.channel.name);put(data,"refresh",s.refresh);
        data["edits"]=s.channel.edits;
        if(!s.channel.picture.empty())put(data,"picture",s.channel.picture);
        list.push_back(std::move(data));
    }
    stored["channels"]=std::move(list);
    auto bytes=stored.dump();vault::save(file,bytes,purpose);SecureZeroMemory(bytes.data(),bytes.size());
}
Status AuthenticationService::status()const{
    Status s;s.client=!client.empty();s.webCookie=web.active();
    if(web.active()){
        Channel wc{webChannelId,web.name.empty()?L"YouTube Music":web.name,true,false,true};
        s.channels.push_back(std::move(wc));
        if(webSelected)s.active=0;
    }
    int offset=int(s.channels.size());
    for(size_t i=0;i<sessions.size();++i){
        s.channels.push_back(sessions[i].channel);
        if(!webSelected&&int(i)==current)s.active=offset+int(i);
    }
    return s;
}
void AuthenticationService::signIn(bool edit,Stop stop){
    if(client.empty())throw std::runtime_error("Sign in to YouTube Music from Accounts");
    if(edit&&current<0)throw std::runtime_error("Select an account to enable playlist changes");
    auto token=oauth::authorize(client,secret,edit,stop);
    auto access=str(token,"access_token"),refreshToken=str(token,"refresh_token");
    auto reply=request(L"https://openidconnect.googleapis.com/v1/userinfo",L"GET",bearer(access),{},65536,stop);
    if(reply.status!=200)throw std::runtime_error("Google could not verify the selected account");
    auto profile=parse(reply.data);
    auto id=str(profile,"sub"),name=str(profile,"name");
    if(!identity(id)||name.empty())throw std::runtime_error("Google did not return a usable profile");
    if(edit&&sessions.at(current).channel.id!=id)throw std::runtime_error("Use the same Google account to enable edits");
    auto index=std::ranges::find_if(sessions,[&](auto& s){return s.channel.id==id;});
    if(index==sessions.end()){
        if(sessions.size()>=16)throw std::runtime_error("Sign out an account before adding another");
        if(refreshToken.empty())throw std::runtime_error("Google did not grant offline access");
        sessions.emplace_back();index=sessions.end()-1;
    }
    if(refreshToken.empty()&&(index->refresh.empty()||index->channel.edits!=edit))
        throw std::runtime_error("Google did not renew the offline grant");
    index->channel={id,name.substr(0,160),edit,false,false,profilePhoto(str(profile,"picture"))};
    if(!refreshToken.empty()){wipe(index->refresh);index->refresh=std::move(refreshToken);}
    wipe(index->access);index->access=std::move(access);index->expires=lifetime(token);
    webSelected=false;saveWeb();
    current=int(index-sessions.begin());save();
}
Str AuthenticationService::webSignIn(View rawCookie,Stop stop){
    auto cookieStr=utf8(rawCookie);
    if(cookieStr.empty())throw std::runtime_error("Sign in to YouTube Music to capture cookies");
    Str hdr=L"User-Agent: Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/140.0.0.0 Safari/537.36\r\nCookie: "+Str(rawCookie)+L"\r\n";
    Counters counters;
    auto reply=sendRequest({L"https://music.youtube.com/",hdr,{},4*1024*1024},counters,stop);
    wipe(hdr);
    if(!reply||reply->status!=200){
        wipeNarrow(cookieStr);
        throw std::runtime_error("Could not verify YouTube Music session");
    }
    std::string sessionJson;
    try{
        sessionJson=rust::sessionFromHtml(cookieStr,reply->body,reply->setCookies);
    }catch(...){
        wipeNarrow(cookieStr);
        throw;
    }
    wipeNarrow(cookieStr);
    auto doc=parse(sessionJson);
    wipeNarrow(sessionJson);
    WebSession next;
    next.cookie=utf8(str(doc,"cookie"));
    next.pageId=utf8(str(doc,"page_id"));
    next.visitorData=str(doc,"visitor_data");
    next.sessionIndex=unsigned(number(doc,"session_index"));
    next.name=L"YouTube Music";
    next.premium=rust::checkPremium(next.cookie,next.sessionIndex,next.pageId,stop);
    wipeNarrow(web.cookie);wipeNarrow(web.pageId);
    web=std::move(next);
    webSelected=true;current=-1;
    save();saveWeb();
    return web.premium?L"Signed in to YouTube Music Premium":L"Signed in to YouTube Music";
}
void AuthenticationService::refresh(Stop stop){
    auto& session=sessions.at(current);
    if(session.refresh.empty())throw std::runtime_error("Sign in again to restore this account");
    if(session.expires>now()&&!session.access.empty())return;
    auto body=L"grant_type=refresh_token&refresh_token="+urlEncode(session.refresh)+L"&client_id="+urlEncode(client);
    if(!secret.empty())body+=L"&client_secret="+urlEncode(secret);
    auto response=request(L"https://oauth2.googleapis.com/token",L"POST",form,utf8(body),65536,stop);
    wipe(body);
    if(response.status==400&&response.data.contains("invalid_grant")){
        wipe(session.access);wipe(session.refresh);session.channel.expired=true;
        save();throw std::runtime_error("Session expired. Sign in again");
    }
    if(response.status!=200)throw std::runtime_error("Google could not refresh this session");
    auto token=parse(response.data);SecureZeroMemory(response.data.data(),response.data.size());
    wipe(session.access);session.access=str(token,"access_token");
    session.expires=lifetime(token);
    if(auto updated=str(token,"refresh_token");!updated.empty()){
        wipe(session.refresh);session.refresh=std::move(updated);save();
    }
}
Str AuthenticationService::forget(Stop stop){
    if(webSelected&&web.active()){
        wipeNarrow(web.cookie);wipeNarrow(web.pageId);
        web={};webSelected=false;saveWeb();
        return L"Signed out of YouTube Music";
    }
    if(current<0)throw std::runtime_error("Select an account to sign out");
    auto token=sessions[current].refresh;
    auto channel=sessions[current].channel.id;
    std::erase_if(sessions,[&](Session& s){
        if(s.refresh!=token||(token.empty()&&s.channel.id!=channel))return false;
        wipe(s.access);wipe(s.refresh);return true;
    });
    current=-1;save();
    if(token.empty())return L"Signed out";
    try{
        auto answer=request(L"https://oauth2.googleapis.com/revoke",L"POST",form,utf8(L"token="+urlEncode(token)),65536,stop);
        wipe(token);
        if(answer.status==200)return L"Signed out and access revoked";
    }catch(...){wipe(token);}
    return L"Removed locally. Check access in your Google Account";
}
Str AuthenticationService::apply(const Command& cmd,Stop stop){
    switch(cmd.action){
    case Action::Restore:return {};
    case Action::SignIn:signIn(false,stop);return L"Signed in with Google";
    case Action::EnableEdits:signIn(true,stop);return L"Playlist changes enabled";
    case Action::WebSignIn:return webSignIn(cmd.value,stop);
    case Action::UsePublic:current=-1;webSelected=false;save();saveWeb();return L"Browsing anonymously";
    case Action::SelectChannel:
        if(cmd.value==webChannelId&&web.active()){
            webSelected=true;current=-1;save();saveWeb();
            return web.name.empty()?L"YouTube Music":web.name;
        }
        for(size_t i=0;i<sessions.size();i++)if(sessions[i].channel.id==cmd.value){
            webSelected=false;saveWeb();
            current=int(i);save();return sessions[i].channel.name;
        }
        throw std::runtime_error("Select an available Google account");
    case Action::SignOut:return forget(stop);
    case Action::RemoveConfig:
        if(!sessions.empty())throw std::runtime_error("Sign out all accounts to remove this project");
        wipe(secret);client.clear();save();return L"Google project removed";
    default:throw std::runtime_error("Invalid account action");
    }
}
Grant AuthenticationService::grant(uint64_t epoch,Stop stop){
    if(webSelected||current<0)return {{},epoch};
    refresh(stop);
    auto& s=sessions.at(current);
    return {bearer(s.access),epoch,s.channel.edits};
}
void AuthenticationService::expire(){
    if(current>=0){
        auto& s=sessions.at(current);
        wipe(s.access);s.expires=0;
    }
}
WebSession AuthenticationService::webSession()const{
    WebSession copy;
    if(webSelected&&web.active()){
        copy.cookie=web.cookie;
        copy.pageId=web.pageId;
        copy.name=web.name;
        copy.visitorData=web.visitorData;
        copy.sessionIndex=web.sessionIndex;
        copy.premium=web.premium;
    }
    return copy;
}
bool AuthenticationService::updateWebCookies(std::string_view setCookies){
    if(!web.active()||setCookies.empty())return false;
    auto updated=rust::updateCookies(web.cookie,setCookies);
    if(!updated)return false;
    wipeNarrow(web.cookie);
    web.cookie=std::move(*updated);
    saveWeb();
    return true;
}
void AuthenticationService::setWebPremium(bool value){
    if(web.active()&&web.premium!=value){web.premium=value;saveWeb();}
}
void AuthenticationService::setWebIdentity(View name,View pageId){
    if(!web.active())return;
    bool changed=false;
    if(!name.empty()&&web.name!=name){web.name=Str(name);changed=true;}
    auto p=utf8(pageId);
    if(web.pageId!=p){wipeNarrow(web.pageId);web.pageId=std::move(p);changed=true;}
    if(changed)saveWeb();
}
}
