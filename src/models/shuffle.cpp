// SPDX-License-Identifier: GPL-3.0-only
// Dithered artist and album spacing adapted from ytm-rs src/ui/shuffle.rs.
#include "models/shuffle.h"
#include <queue>
#include <tuple>

namespace pm {
namespace {
using Groups=std::vector<Ids>;
constexpr auto none=SIZE_MAX;
Str key(ShuffleNames t,bool byAlbum){
    View name=byAlbum?t.album:t.artist;
    if(!byAlbum&&t.music)name=name.substr(0,name.find(L", "));
    return lower(trim(name));
}
struct Partition {
    Groups rows;
    std::unordered_map<Str,size_t> indices;
    void add(Id id,Str name){
        size_t index=rows.size();
        if(!name.empty())index=indices.try_emplace(std::move(name),index).first->second;
        if(index==rows.size())rows.emplace_back();
        rows[index].push_back(id);
    }
};

// Two heaps track the earliest placement and the largest outstanding group.
// When an artist dominates the list, place enough of their songs early to
// prevent a long run of that artist at the end.
Ids merge(const Groups& groups,std::mt19937& rng,size_t last=none,size_t run=0){
    using Front=std::tuple<double,size_t,size_t>;
    std::priority_queue<Front,std::vector<Front>,std::greater<>> fronts;
    std::priority_queue<std::pair<size_t,size_t>> sizes;
    std::vector<size_t> used(groups.size());
    std::vector<double> starts(groups.size());
    std::uniform_real_distribution<double> uniform;
    auto place=[&](size_t g){
        if(used[g]==groups[g].size())return;
        auto position=(used[g]+starts[g]+(uniform(rng)-.5)*.2)/groups[g].size();
        fronts.emplace(position,g,used[g]);
        sizes.emplace(groups[g].size()-used[g],g);
    };
    size_t count=0,maxRun=1;
    for(size_t g=0;g<groups.size();++g){
        count+=groups[g].size();starts[g]=uniform(rng);place(g);
    }
    for(size_t g=0;g<groups.size();++g){
        auto length=groups[g].size()+(last==g?run:0);
        auto gaps=count-groups[g].size()+1;
        maxRun=std::max(maxRun,(length+gaps-1)/gaps);
    }
    auto discardOld=[&]{
        while(!fronts.empty()&&std::get<2>(fronts.top())!=used[std::get<1>(fronts.top())])fronts.pop();
    };
    Ids result;result.reserve(count);
    for(size_t remaining=count;remaining;--remaining){
        while(sizes.top().first!=groups[sizes.top().second].size()-used[sizes.top().second])sizes.pop();
        auto [most,group]=sizes.top();
        if(most<=maxRun*(remaining-most)){
            discardOld();
            auto first=fronts.top();
            if(std::get<1>(first)==last){
                fronts.pop();discardOld();
                group=fronts.empty()?last:std::get<1>(fronts.top());
                fronts.push(first);
            }else group=std::get<1>(first);
        }
        result.push_back(groups[group][used[group]++]);
        last=group;place(group);
    }
    return result;
}
}

void shuffleSongs(Ids& ids,size_t first,std::mt19937& rng,const TrackLookup& track,Id before){
    if(first>=ids.size()||ids.size()-first<2)return;
    if(!track){std::shuffle(ids.begin()+first,ids.end(),rng);return;}
    shuffleByName(ids,first,rng,[&](Id id){
        auto t=track(id);
        return t?ShuffleNames{t->artist,t->album,t->music()}:ShuffleNames{};
    },before);
}
void shuffleByName(Ids& ids,size_t first,std::mt19937& rng,const ShuffleLookup& track,Id before){
    if(first>=ids.size()||ids.size()-first<2)return;
    Partition artists;
    for(size_t i=first;i<ids.size();++i)artists.add(ids[i],key(track(ids[i]),false));
    for(auto& songs:artists.rows){
        if(songs.size()<2)continue;
        Partition albums;
        for(auto id:songs)albums.add(id,key(track(id),true));
        for(auto& group:albums.rows)std::shuffle(group.begin(),group.end(),rng);
        // A single album is already shuffled. There is no interleaving
        // to do, so avoid building and draining two heaps for this artist.
        songs=albums.rows.size()==1?std::move(albums.rows.front()):merge(albums.rows,rng);
    }
    auto previous=first?ids[first-1]:before;
    size_t last=none,run=0;
    if(previous){
        auto name=key(track(previous),false);
        if(auto it=artists.indices.find(name);it!=artists.indices.end()){
            last=it->second;run=1;
            while(run<first&&key(track(ids[first-run-1]),false)==name)++run;
        }
    }
    auto order=merge(artists.rows,rng,last,run);
    if(!first&&before&&order[0]==before){
        auto other=std::find_if(order.begin()+1,order.end(),[&](Id id){return id!=before;});
        if(other!=order.end())std::iter_swap(order.begin(),other);
    }
    std::copy(order.begin(),order.end(),ids.begin()+first);
}
}
