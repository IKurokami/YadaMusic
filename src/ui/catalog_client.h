// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "ui/spotify_bridge.h"
#include "plugins/market.h"
#include "../../plugins/sdk/yada_catalog_json.h"

namespace pm::spotifyui {
struct ResultError {std::string message;};

// One client per activation. A worker owns the module for the duration of
// its call. UI completions only need the cancellation token.
struct Client {
    using Json=nlohmann::json;
    std::shared_ptr<plugins::Module> module;
    std::stop_source lifetime;
    std::stop_callback<std::function<void()>> onExit;
    explicit Client(std::shared_ptr<plugins::Module> m,std::stop_token stop):
        module(std::move(m)),onExit(stop,[this]{lifetime.request_stop();}){}
    std::stop_token token()const{return lifetime.get_token();}
    std::string run(const char* operation,const Json& input,std::stop_token stop)const{
        struct Call {
            std::stop_token lifetime,stop;
            std::string bytes;
            bool stopped()const{return lifetime.stop_requested()||stop.stop_requested();}
        } call{token(),stop};
        if(call.stopped()||!module->request||!module->cancel)return {};
        auto json=input.dump();
        YadaRequestV1 req{&call,
            [](void* ctx)->int{return static_cast<Call*>(ctx)->stopped();},
            [](void* ctx,const char* bytes,uint32_t size)->int{
                auto& call=*static_cast<Call*>(ctx);
                if(!bytes||!size||size>(16u<<20)||call.stopped()||!call.bytes.empty())return 0;
                try{call.bytes.assign(bytes,size);return 1;}catch(...){return 0;}
            },operation,json.c_str()};
        auto cancel=[&]{module->cancel(&req);};
        std::stop_callback onDisable(call.lifetime,cancel);
        std::stop_callback onCancel(stop,cancel);
        if(!module->request(&req)||call.stopped())return {};
        return std::move(call.bytes);
    }
    template<class... T> bool invoke(const char* op,const Json& in,std::stop_token stop,
                                     ResultError& error,T&... outputs)const{
        try{
            auto raw=run(op,in,stop);
            if(!raw.empty()){
                auto reply=Json::parse(raw);
                if(reply.contains("error")){error.message=reply.at("error").get<std::string>();return false;}
                auto& results=reply.at("result");
                if(results.is_array()&&results.size()==sizeof...(T)){
                    [[maybe_unused]] size_t i=0;
                    (results.at(i++).get_to(outputs),...);
                    return true;
                }
            }
        }catch(...){}
        error.message="The catalog plugin did not return a valid response.";
        return false;
    }
    AuthSummary auth(){
        // Called only by the UI. Several views may query the same frame.
        auto now=GetTickCount64();
        if(now>=refreshAt){
            refreshAt=now+32;
            try{cachedAuth=Json::parse(run("auth",Json::array(),{})).get<AuthSummary>();}
            catch(...){cachedAuth={};}
        }
        return cachedAuth;
    }
    std::string artwork(const std::string& url,std::stop_token stop)const{
        return isSafeSpotifyArtworkUrl(url)?run("artwork",Json::array({url}),stop):std::string{};
    }
    bool fetchPlaylist(const std::string& uri,uint64_t offset,uint64_t limit,std::stop_token stop,SpotifyPlaylist& playlist,ResultError& error)const{
        return invoke("fetchPlaylist",Json::array({uri,offset,limit}),stop,error,playlist);
    }
    bool fetchAlbum(const std::string& uri,uint64_t offset,uint64_t limit,std::stop_token stop,SpotifyAlbum& album,ResultError& error)const{
        return invoke("fetchAlbum",Json::array({uri,offset,limit}),stop,error,album);
    }
    bool fetchArtist(const std::string& uri,std::stop_token stop,SpotifyArtist& artist,ResultError& error)const{
        return invoke("fetchArtist",Json::array({uri}),stop,error,artist);
    }
    bool fetchBrowsePage(const std::string& uri,std::stop_token stop,std::vector<SpotifyShelf>& shelves,std::string& title,ResultError& error)const{
        return invoke("fetchBrowsePage",Json::array({uri}),stop,error,shelves,title);
    }
    bool fetchHome(const std::string& facet,const std::string& timezone,std::stop_token stop,SpotifyHome& home,ResultError& error)const{
        return invoke("fetchHome",Json::array({facet,timezone}),stop,error,home);
    }
    bool search(const std::string& term,SearchTab tab,uint64_t offset,uint64_t limit,std::stop_token stop,SpotifySearchResults& results,ResultError& error)const{
        return invoke("search",Json::array({term,tab,offset,limit}),stop,error,results);
    }
    bool fetchLikedSongs(uint64_t offset,uint64_t limit,std::stop_token stop,std::vector<SpotifyItem>& songs,uint64_t& total,ResultError& error)const{
        return invoke("fetchLikedSongs",Json::array({offset,limit}),stop,error,songs,total);
    }
    bool fetchLibrary(uint64_t offset,uint64_t limit,std::stop_token stop,SpotifyLibraryPage& library,ResultError& error)const{
        return invoke("fetchLibrary",Json::array({offset,limit}),stop,error,library);
    }
    bool fetchTopContent(TimeRange range,uint64_t limit,std::stop_token stop,SpotifyTopContent& top,ResultError& error)const{
        return invoke("fetchTopContent",Json::array({range,limit}),stop,error,top);
    }
    bool fetchWhatsNew(NewsKind kind,std::stop_token stop,std::vector<SpotifyNewsItem>& news,ResultError& error)const{
        return invoke("fetchWhatsNew",Json::array({kind}),stop,error,news);
    }
    bool fetchBrowseCategories(std::stop_token stop,std::vector<SpotifyCategory>& categories,ResultError& error)const{
        return invoke("fetchBrowseCategories",Json::array({}),stop,error,categories);
    }
    bool fetchRadio(const std::string& seed,std::stop_token stop,std::string& playlist,ResultError& error)const{
        return invoke("fetchRadio",Json::array({seed}),stop,error,playlist);
    }
    bool setProductSetting(AccountSetting setting,bool value,std::stop_token stop,bool& synced,ResultError& error)const{
        return invoke("setProductSetting",Json::array({setting,value}),stop,error,synced);
    }
    bool setLibrarySaved(const std::vector<std::string>& uris,bool save,std::stop_token stop,ResultError& error)const{
        return invoke("setLibrarySaved",Json::array({uris,save}),stop,error);
    }
    bool fetchRecentlyPlayed(uint64_t limit,std::stop_token stop,std::vector<SpotifyItem>& items,ResultError& error)const{
        return invoke("fetchRecentlyPlayed",Json::array({limit}),stop,error,items);
    }
private:
    ULONGLONG refreshAt{};
    AuthSummary cachedAuth;
};
}
