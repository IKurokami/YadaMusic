// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "plugins/song_search.h"
#include "models/playback_queue.h"
#include <charconv>

namespace pm::plugins {
// Identify occurrences rather than recordings. A cursor change also
// invalidates outstanding edits even when the order itself didn't change.
struct QueueAccess {
    const PlaybackQueue& queue;
    std::string version()const{
        return std::format("{}.{}",queue.orderVersion,queue.cursor);
    }
    static std::optional<size_t> number(std::string_view value){
        size_t index{};
        if(value.empty()||value.size()>20)return {};
        auto end=value.data()+value.size();
        auto r=std::from_chars(value.data(),end,index);
        if(r.ec!=std::errc{}||r.ptr!=end)return {};
        return index;
    }
    std::optional<size_t> resolve(std::string_view token)const{
        auto prefix=version()+".";
        if(!token.starts_with(prefix))return {};
        auto i=number(token.substr(prefix.size()));
        if(!i||*i<=queue.cursor||*i>=queue.queue.size())return {};
        return i;
    }
    std::string page(std::string_view offset,auto lookup)const{
        auto start=number(offset);
        if(!start)return {};
        auto total=queue.cursor<queue.queue.size()?queue.queue.size()-queue.cursor-1:0;
        auto rows=SongSearch::Json::array();
        auto stamp=version();
        for(size_t n=*start;n<total&&n-*start<20;++n){
            auto i=queue.cursor+1+n;
            auto t=lookup(queue.queue[i]);
            auto row=t?SongSearch::describe(t->title,t->artist,t->duration):SongSearch::describe(L"Unavailable",L"",0);
            row["item"]=stamp+"."+std::to_string(i);
            row["playable"]=t!=nullptr;
            rows.push_back(std::move(row));
        }
        SongSearch::Json data={{"version",stamp},{"total",total},{"rows",std::move(rows)}};
        return data.dump(-1,' ',false,SongSearch::Json::error_handler_t::replace);
    }
};

struct QueueArtwork {
    std::map<Id,std::string> images;
    std::stop_source stop;
    ~QueueArtwork(){stop.request_stop();}
};
}
