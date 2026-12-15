#pragma once
#include "innertube/youtube.h"
#include "http.h"
#include "innertube/music_json.h"
namespace pm::yt {
namespace oauth {
Json authorize(View client,View secret,bool edit,Stop stop);
Str challenge(std::string_view verifier);
struct Redirect {Str code;bool denied{};};
Redirect redirect(std::string_view request,View authority,View expected);
}
// Only constructed on explicit configuration or restoration. Account changes
// are serialized by the provider. A grant never enters the UI or a media URL.
struct Grant {
    Str header;
    uint64_t epoch{};
    bool edits{};
    ~Grant(){SecureZeroMemory(header.data(),header.size()*sizeof(wchar_t));}
};
struct WebSession {
    std::string cookie,pageId;
    Str name,visitorData;
    unsigned sessionIndex{};
    bool premium{};
    bool active()const{return !cookie.empty();}
    ~WebSession(){
        if(!cookie.empty())SecureZeroMemory(cookie.data(),cookie.size());
        if(!pageId.empty())SecureZeroMemory(pageId.data(),pageId.size());
    }
};
class AuthenticationService {
    struct Session {
        Channel channel;
        Str refresh,access;
        double expires{};
    };
    fs::path file,webFile;
    Str client,secret;
    std::vector<Session> sessions;
    int current=-1;
    WebSession web;
    bool webSelected=false;
    void save()const;
    void saveWeb()const;
    void loadWeb();
    void signIn(bool edit,Stop);
    Str webSignIn(View cookie,Stop);
    void refresh(Stop);
    Str forget(Stop);
public:
    explicit AuthenticationService(const fs::path& root);
    ~AuthenticationService();
    Status status()const;
    Str apply(const Command&,Stop);
    Grant grant(uint64_t epoch,Stop);
    void expire();
    bool hasWebSession()const{return webSelected&&web.active();}
    WebSession webSession()const;
    bool updateWebCookies(std::string_view setCookies);
    void setWebPremium(bool value);
    void setWebIdentity(View name,View pageId);
};
}
