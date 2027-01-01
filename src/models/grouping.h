// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "models/track.h"
#include <map>
#include <unordered_set>

namespace pm {
enum class Tab {Songs,Albums,Artists,Folders,Genres};
struct Group {Str title;Ids ids;unsigned smartId{};};

// Local library entries normally use absolute Windows drive paths. Return
// a borrowed parent for that case and let filesystem handle roots, UNC,
// relative paths and repeated separators.
inline View parentFolder(View path,Str& storage){
    const auto end=path.find_last_of(L"\\/");
    if(end!=View::npos&&end>2&&path[1]==L':'&&(path[2]==L'\\'||path[2]==L'/')&&
       path[end-1]!=L'\\'&&path[end-1]!=L'/')return path.substr(0,end);
    storage=fs::path(path).parent_path().native();
    return storage;
}

// One snapshot for a library grid, the duplicate finder or the radio
// artist picker. Store only the requested field and no borrowed Track data.
class GroupRows {
public:
    enum class Kind {Albums,Artists,Folders,Genres,Duplicates,Tuner};
    struct Result {
        std::vector<Group> groups;
        Ids items;
        std::vector<size_t> byName;
    };
    const Kind kind;
private:
    struct Row {Id id;size_t start,middle,end;unsigned score;};
    std::vector<Row> rows;
    Str text;
public:
    explicit GroupRows(Kind by,size_t count):kind(by){
        rows.reserve(count);
        text.reserve(kind==Kind::Folders?std::min<size_t>(count,1024)*64:count*24);
    }
    void add(const Track& t){
        auto append=[&](View name,View artist={}){
            auto start=text.size();
            text+=name;
            auto middle=text.size();
            text+=artist;
            rows.push_back({t.id,start,middle,text.size(),t.plays+4u*t.liked});
        };
        switch(kind){
        case Kind::Tuner:
            if(t.artist.empty())return;
            [[fallthrough]];
        case Kind::Artists:
            if(t.credits.empty())append(t.artist);
            else for(auto& credit:t.credits)append(credit.name);
            break;
        case Kind::Albums:append(t.album);break;
        case Kind::Genres:append(t.genre);break;
        case Kind::Folders:{
            Str storage;
            auto parent=t.online()?View(L"Streams"):parentFolder(t.path,storage);
            // Sorted imports often have thousands of identical parents.
            // Duplicate only the row, not the UTF-16 directory prefix.
            if(!rows.empty()){
                const auto last=rows.back();
                if(last.end-last.start==parent.size()&&View(text).substr(last.start,last.end-last.start)==parent){
                    rows.push_back({t.id,last.start,last.middle,last.end,0});
                    break;
                }
            }
            append(parent);
            break;
        }
        case Kind::Duplicates:append(t.title,t.artist);break;
        }
    }
    Result finish(bool preview)const{
        struct Entry {Ids ids;unsigned score{};Str title;size_t slot{};};
        std::map<Str,Entry,std::less<>> index;
        auto previousGroup=index.end();
        std::unordered_set<Id> seen;
        Result out;
        // A credit can occur twice in a track. A tuner pool can also list
        // the same song again, well after its first set of artist credits.
        Id previous{};
        bool skip=false;
        for(const auto& r:rows){
            if(kind==Kind::Tuner&&previous!=r.id){
                previous=r.id;
                skip=!seen.insert(r.id).second;
                if(!skip)out.items.push_back(r.id);
            }
            if(skip)continue;
            auto field=View(text).substr(r.start,r.middle-r.start);
            auto extra=View(text).substr(r.middle,r.end-r.middle);
            Str folded;
            View name=field;
            if(kind==Kind::Duplicates){
                folded=lower(Str(field)+L"\n"+Str(extra));
                name=folded;
            }
            if(previousGroup==index.end()||previousGroup->first!=name){
                auto pos=index.lower_bound(name);
                if(pos==index.end()||pos->first!=name)
                    pos=index.try_emplace(pos,Str(name));
                previousGroup=pos;
            }
            auto& e=previousGroup->second;
            if(e.ids.empty()){
                e.score=r.score;
                if(kind==Kind::Duplicates&&preview)e.title=field;
            }
            if(e.ids.empty()||e.ids.back()!=r.id)e.ids.push_back(r.id);
        }
        if(kind==Kind::Duplicates&&!preview){
            for(auto& [key,e]:index)if(e.ids.size()>1)
                out.items.insert(out.items.end(),e.ids.begin(),e.ids.end());
            return out;
        }
        std::vector<decltype(index)::value_type*> ordered;
        ordered.reserve(index.size());
        for(auto& entry:index)if(kind!=Kind::Duplicates||entry.second.ids.size()>1)ordered.push_back(&entry);
        if(kind==Kind::Tuner)std::stable_sort(ordered.begin(),ordered.end(),[](auto a,auto b){
            return a->second.score>b->second.score;
        });
        out.groups.reserve(ordered.size());
        for(auto entry:ordered){
            auto& [key,e]=*entry;
            auto& title=kind==Kind::Duplicates?e.title:key;
            e.slot=out.groups.size();
            out.groups.push_back({preview&&title.empty()?L"Unknown":title,std::move(e.ids)});
        }
        // The tuner is drawn in score order. Preserve the alphabetical
        // index too, so looking up a chosen artist never scans every tile.
        if(kind==Kind::Tuner){
            out.byName.reserve(index.size());
            for(auto& [key,e]:index)out.byName.push_back(e.slot);
        }
        return out;
    }
};

inline const Group* findArtist(const std::vector<Group>& groups,const std::vector<size_t>& byName,View name){
    auto match=std::ranges::lower_bound(byName,name,{},[&](size_t i)->View{return groups[i].title;});
    return match!=byName.end()&&groups[*match].title==name?&groups[*match]:nullptr;
}
}
