// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "models/catalog.h"
#include <nlohmann/json.hpp>
#include <map>
#include <set>
#include <stop_token>

namespace pm::plugins {
// Only the UI thread owns results. The catalog worker gets a cancellation
// token and a weak reference so unloading a plugin cancels unfinished work.
struct SongSearch {
    using Json=nlohmann::json;
    static constexpr size_t limit=24;
    struct Match {Id local{};yt::Entry remote;};
    std::map<std::string,Match> matches;
    std::string ticket,reply;
    double expires=now()+180;
    std::stop_source cancel;
    Json rows=Json::array();
    ~SongSearch(){cancel.request_stop();}
    static Json describe(View title,View artist,double duration){
        return {{"title",utf8(title.substr(0,180))},{"artist",utf8(artist.substr(0,140))},
            {"duration",int(std::clamp(duration,0.,3599999.))}};
    }
    void add(Match match,Json row){
        auto key=ticket+"."+std::to_string(rows.size());
        matches.emplace(key,std::move(match));
        row["id"]=key;rows.push_back(std::move(row));
    }
    void finish(){
        reply=rows.dump(-1,' ',false,Json::error_handler_t::replace);
        rows.clear();
    }
    void library(const Track& track,const std::vector<Str>& words){
        if(track.online()||track.title.empty()||matches.size()>=limit)return;
        for(auto& word:words)if(!track.folded.contains(word))return;
        add({track.id},describe(track.title,track.artist,track.duration));
    }
    void music(std::vector<yt::Entry> songs){
        std::set<Str> seen;
        for(auto& song:songs){
            if(!song.track()||!song.valid()||song.title.empty()||!seen.insert(song.id).second)continue;
            auto row=describe(song.title,song.artist,song.seconds);
            add({0,std::move(song)},std::move(row));
            if(matches.size()>=limit)break;
        }
        finish();
    }
};
}
