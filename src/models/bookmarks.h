// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "models/track.h"
#include <algorithm>
#include <map>

namespace pm {
// The file worker builds the display order once. Edits replace just one
// song's range, so scrolling never walks the library or every saved time.
class Bookmarks {
public:
    struct Moment {Id id;int slot;double time;};
    using Times=std::vector<double>;
    using BySong=std::map<Id,Times>;
private:
    BySong saved;
    std::vector<Moment> visible;
    void replace(Id id,const Times& times){
        auto rows=std::ranges::equal_range(visible,id,{},&Moment::id);
        auto offset=size_t(rows.begin()-visible.begin());
        if(rows.size()<times.size())visible.insert(rows.end(),times.size()-rows.size(),Moment{});
        else if(rows.size()>times.size())visible.erase(rows.begin()+times.size(),rows.end());
        for(size_t i=0;i<times.size();++i)visible[offset+i]={id,int(i),times[i]};
    }
public:
    void load(BySong values){
        saved=std::move(values);
        visible.clear();
        visible.reserve(saved.size());
        for(auto& [id,times]:saved)
            for(size_t i=0;i<times.size();++i)visible.push_back({id,int(i),times[i]});
    }
    const auto& rows()const{return visible;}
    const Times& times(Id id)const{
        static const Times empty;
        auto it=saved.find(id);
        return it==saved.end()?empty:it->second;
    }
    void add(Id id,double at){
        auto& list=saved[id];
        list.insert(std::upper_bound(list.begin(),list.end(),at),at);
        replace(id,list);
    }
    bool remove(Id id,size_t slot){
        auto it=saved.find(id);
        if(it==saved.end()||slot>=it->second.size())return false;
        auto& list=it->second;
        list.erase(list.begin()+slot);
        replace(id,list);
        if(list.empty())saved.erase(it);
        return true;
    }
    // A track removed from the library can be imported again in this
    // session. Its saved positions are hidden until it becomes available.
    void available(Id id,bool show){
        if(auto it=saved.find(id);it!=saved.end()){
            if(show)replace(id,it->second);
            else replace(id,{});
        }
    }
    template<class Tracks> void forgetTemporary(const Tracks& tracks){
        if(tracks.empty()||saved.empty())return;
        auto count=saved.size();
        if(count<tracks.size())std::erase_if(saved,[&](auto& row){return tracks.contains(row.first);});
        else for(auto& [id,track]:tracks)saved.erase(id);
        if(saved.size()!=count)std::erase_if(visible,[&](auto& row){return tracks.contains(row.id);});
    }
};
}
