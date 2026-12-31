// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "listening.h"
#include "vault.h"
#include <nlohmann/json.hpp>
#include <deque>

namespace yada::scrobbler {
using Json=nlohmann::json;
inline bool validToken(std::string_view value){
    if(value.size()!=36)return false;
    for(size_t i=0;i<36;++i){
        if(i==8||i==13||i==18||i==23){if(value[i]!='-')return false;}
        else if(!std::isxdigit(static_cast<unsigned char>(value[i])))return false;
    }
    return true;
}
inline std::string submission(const Listen& l,bool now){
    Json info={{"artist_name",l.artist},{"track_name",l.title},
               {"additional_info",{{"media_player","YadaMusic"},{"submission_client","Yada Scrobbler"},
                                   {"submission_client_version","1.1.0"}}}};
    if(!l.album.empty()&&l.album!="Unknown album")info["release_name"]=l.album;
    Json item={{"track_metadata",info}};
    if(!now)item["listened_at"]=l.started;
    return Json{{"listen_type",now?"playing_now":"single"},{"payload",Json::array({item})}}.dump();
}
struct LastAccount {
    std::string key,secret,session,user;
    static bool credential(std::string_view v){
        return v.size()==32&&std::ranges::all_of(v,[](unsigned char c){return std::isxdigit(c)!=0;});
    }
    bool configured()const{return credential(key)&&credential(secret);}
    bool active()const{return configured()&&!session.empty()&&!user.empty();}
};
struct Journal {
    static constexpr auto purpose=L"Yada Scrobbler journal v1";
    static constexpr size_t limit=250;
    std::string user,token;
    LastAccount last;
    std::deque<Listen> rows;
    size_t pending()const{
        return std::ranges::count_if(rows,&Listen::pending);
    }
    bool add(Listen l,bool sync){
        if(rows.size()>=limit){
            auto i=std::ranges::find_if_not(rows,&Listen::pending);
            if(i==rows.end())return false;
            rows.erase(i);
        }
        l.state=sync&&!token.empty()?Listen::Queued:Listen::Private;
        l.last=sync&&last.active()&&l.lastEligible()?Listen::Queued:Listen::Private;
        rows.push_back(std::move(l));
        return true;
    }
    void forget(bool localOnly=false){
        if(!localOnly){user.clear();token.clear();}
        for(auto& r:rows){
            if(r.state==Listen::Queued&&(!localOnly||r.local))r.state=Listen::Private;
            if(localOnly&&r.local&&r.last==Listen::Queued)r.last=Listen::Private;
        }
    }
    void forgetLast(){
        last={};
        for(auto& r:rows)if(r.last==Listen::Queued)r.last=Listen::Private;
    }
    void save(const pm::fs::path& path)const{
        Json list=Json::array();
        for(auto& l:rows)list.push_back({l.title,l.artist,l.album,l.started,l.local,int(l.state),int(l.last),l.seconds});
        Json obj={{"user",user},{"token",token},{"rows",list}};
        if(last.active())obj["lastfm"]={{"key",last.key},{"secret",last.secret},{"session",last.session},{"user",last.user}};
        pm::vault::save(path,obj.dump(),purpose);
    }
    static Journal load(const pm::fs::path& path){
        Journal j;
        auto bytes=pm::vault::load(path,purpose);
        if(bytes.empty()){
            if(pm::fs::exists(path))throw std::runtime_error("Cannot read journal");
            return j;
        }
        auto obj=Json::parse(bytes);
        j.user=obj.at("user").get<std::string>();
        j.token=obj.at("token").get<std::string>();
        if(obj.contains("lastfm")){
            auto& account=obj.at("lastfm");
            j.last={account.at("key").get<std::string>(),account.at("secret").get<std::string>(),
                    account.at("session").get<std::string>(),account.at("user").get<std::string>()};
            if(!j.last.active())throw std::runtime_error("Invalid Last.fm account");
        }
        if(j.user.empty()!=j.token.empty()||(!j.token.empty()&&!validToken(j.token))||
           !obj.at("rows").is_array()||obj.at("rows").size()>limit)throw std::runtime_error("Invalid journal");
        for(auto& a:obj.at("rows")){
            int state=a.at(5).get<int>();
            if(state<0||state>Listen::Rejected||(state==Listen::Queued&&j.token.empty()))
                throw std::runtime_error("Invalid listen");
            j.rows.push_back({a.at(0).get<std::string>(),a.at(1).get<std::string>(),a.at(2).get<std::string>(),
                              a.at(3).get<int64_t>(),a.at(4).get<bool>(),Listen::State(state)});
            // v1 rows belong exclusively to ListenBrainz. Never backfill them.
            if(a.size()>6){
                auto& row=j.rows.back();
                row.seconds=a.at(7).get<double>();
                int last=a.at(6).get<int>();
                if(last<0||last>Listen::Rejected||(last==Listen::Queued&&(!j.last.active()||!row.lastEligible())))
                    throw std::runtime_error("Invalid Last.fm listen");
                row.last=Listen::State(last);
            }
        }
        return j;
    }
};
}
