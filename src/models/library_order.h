// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "models/track.h"

namespace pm {
// Local files and liked recordings survive a history reset. Keep the
// visibility decision next to the display order, not in a second hash table.
class LibraryOrder {
    Ids order;
    enum class Kind:uint8_t {File,Online,HistoryOnly};
    std::vector<Kind> kinds;
    void eraseAt(size_t at){
        order.erase(order.begin()+at);
        kinds.erase(kinds.begin()+at);
    }
public:
    const Ids& ids()const{return order;}
    size_t size()const{return order.size();}
    void reserve(size_t n){order.reserve(n);kinds.reserve(n);}
    void clear(){order.clear();kinds.clear();}
    // Deck B needs a default on the frame that opens Remix. Search one
    // contiguous byte per row instead of dereferencing every online song.
    Id firstFile(Id except)const{
        auto file=std::ranges::find(kinds,Kind::File);
        if(file!=kinds.end()&&order[file-kinds.begin()]==except)
            file=std::find(file+1,kinds.end(),Kind::File);
        return file==kinds.end()?0:order[file-kinds.begin()];
    }
    void append(const Track& t){
        bool transient=t.music()&&!t.liked;
        if(transient&&!t.plays)return;
        order.push_back(t.id);
        kinds.push_back(transient?Kind::HistoryOnly:
                        t.online()||t.path.empty()?Kind::Online:Kind::File);
    }
    // Refresh one online recording after a play, like or unlike. A change
    // of retention alone must not reorder the library.
    bool updateMusic(const Track& t){
        auto it=std::ranges::find(order,t.id);
        if(it==order.end()){
            if(!t.liked&&!t.plays)return false;
            append(t);return true;
        }
        auto at=size_t(it-order.begin());
        if(!t.liked&&!t.plays){eraseAt(at);return true;}
        kinds[at]=t.liked?Kind::Online:Kind::HistoryOnly;
        return false;
    }
    void remove(Id id){
        auto it=std::ranges::find(order,id);
        if(it!=order.end())eraseAt(size_t(it-order.begin()));
    }
    template<class Predicate> void removeIf(Predicate drop){
        size_t keep=0;
        for(size_t i=0;i<order.size();++i)if(!drop(order[i])){
            order[keep]=order[i];kinds[keep++]=kinds[i];
        }
        order.resize(keep);kinds.resize(keep);
    }
    void clearHistory(){
        auto start=std::ranges::find(kinds,Kind::HistoryOnly);
        if(start==kinds.end())return;
        auto keep=size_t(start-kinds.begin());
        for(auto i=keep+1;i<order.size();++i)if(kinds[i]!=Kind::HistoryOnly){
            order[keep]=order[i];kinds[keep++]=kinds[i];
        }
        order.resize(keep);
        kinds.resize(keep);
    }
};
}
