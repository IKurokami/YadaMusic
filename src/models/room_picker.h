// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "models/track.h"

namespace pm {
// Selecting a local recording never sends a library index to the room.
// Track::prepare already folds accents and case for title, artist and album.
// The picker also accepts a space between the title and the artist.
inline bool roomMatch(const Track& track,View key){
    if(track.online()&&!track.music())return false;
    View folded=track.folded;
    if(key.empty()||folded.contains(key))return true;
    auto space=key.find(L' ');
    if(space==View::npos)return false;
    auto sep=folded.find(L'\n');
    if(sep==View::npos||track.title.contains(L'\n')||track.artist.contains(L'\n'))
        return searchKey(track.title+L" "+track.artist).contains(key);
    auto title=folded.substr(0,sep),artist=folded.substr(sep+1);
    artist=artist.substr(0,artist.find(L'\n'));
    for(;space!=View::npos;space=key.find(L' ',space+1))
        if(title.ends_with(key.substr(0,space))&&artist.starts_with(key.substr(space+1)))return true;
    return false;
}

// Keep only the best 20 candidates. Each entry is a pair of scalar values,
// never an entire catalog result or a reference into the mutable library.
class RoomRecents {
    struct Row {Id id;int64_t last;};
    static constexpr size_t limit=20;
    static bool newer(const Row& a,const Row& b){return a.last>b.last;}
    std::vector<Row> rows;
public:
    void add(const Track& track){
        if(!track.music()||(!track.plays&&!track.liked))return;
        if(rows.size()==limit){
            if(track.last<=rows.front().last)return;
            std::pop_heap(rows.begin(),rows.end(),newer);
            rows.pop_back();
        }
        rows.push_back({track.id,track.last});
        std::push_heap(rows.begin(),rows.end(),newer);
    }
    Ids finish(){
        std::sort_heap(rows.begin(),rows.end(),newer);
        Ids result;
        for(auto row:rows)result.push_back(row.id);
        return result;
    }
};
}
