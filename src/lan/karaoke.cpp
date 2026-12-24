// SPDX-License-Identifier: GPL-3.0-only
#include "lan/room.h"
#include <unordered_set>

namespace pm::lan {
namespace {
unsigned successor(const Status& room,unsigned id){
    auto it=std::ranges::find(room.people,id,&Member::id);
    if(it==room.people.end()||room.people.size()<2)return id;
    return (++it==room.people.end()?room.people.front():*it).id;
}
void leave(Singers& turn,unsigned id){
    if(turn.lead==id)turn=turn.partner?Singers{turn.partner,0,true}:Singers{};
    else if(turn.partner==id){turn.partner=0;turn.open=true;}
}
}

double KaraokeTimeline::position(unsigned song,Audio::Presentation sample,double time,double rate,bool extrapolate){
    if(!(rate>0))return std::max(0.,sample.sourceEnd);
    if(key!=song||sample.sourceEnd<previous.sourceEnd||sample.wall<previous.wall){
        previous=beforeGap={};
        key=song;
    }
    // A new block after a pause, a stall or a larger buffer starts later
    // than the preceding audio ends. Finish that audio, then hold the line.
    if(previous.wall>0&&sample.wall-previous.wall>(sample.sourceEnd-previous.sourceEnd)/rate+.025)
        beforeGap=previous;
    previous=sample;
    auto at=[&](Audio::Presentation p,double limit){
        return p.sourceEnd+std::min(time-p.wall,limit)*rate;
    };
    // Guests only get a position every 200 ms. The host reads the latest
    // device callback and can stop exactly at the last available sample.
    auto value=at(sample,extrapolate?1.4:0.);
    if(beforeGap.wall>0){
        if(value<beforeGap.sourceEnd)value=std::max(value,at(beforeGap,0));
        else beforeGap={};
    }
    return std::max(0.,value);
}

bool Status::turnAvailable()const{
    if(!live||!music.karaoke.interactive)return false;
    auto pending=std::ranges::count_if(requests,[](const auto& r){return r.singing!=Singing::None;});
    return music.karaoke.turns.size()+stagedTurns+size_t(pending)<maxTurns;
}

// The host authenticates actor from the connection. A guest may only claim
// a free slot for themselves. Assigning someone never starts their mic.
Response Status::changeTurn(unsigned actor,unsigned key,Turn action,unsigned selected,std::span<const unsigned> keys){
    auto& k=music.karaoke;
    auto who=member(actor);
    if(!live||!k.interactive||!k.singer||!who||action>Turn::Pair)return Response::Denied;
    bool owner=actor==people.front().id;
    if(!owner&&(selected||(!(who->access&RequestSongs)&&action!=Turn::Leave)))return Response::Denied;
    if(!key)return Response::Stale;
    if(owner&&!keys.empty()){
        if(std::ranges::find(keys,key)==keys.end())return Response::Stale;
    }else if(!music.order||std::ranges::find(*music.order,key,&Song::key)==music.order->end())return Response::Stale;
    auto turn=music.singers(key);
    bool current=music.current()&&music.current()->key==key;
    switch(action){
    case Turn::Register:
        if(turn.lead)return Response::Stale;
        turn={actor};break;
    case Turn::Open:
        if(turn.partner||turn.open)return Response::Stale;
        if(turn.lead&&turn.lead!=actor&&!owner)return Response::Denied;
        if(!turn.lead)turn.lead=actor;
        turn.open=true;break;
    case Turn::Join:
        if(!turn.open||!turn.lead||turn.includes(actor)||turn.partner)return Response::Stale;
        turn.partner=actor;turn.open=false;break;
    case Turn::Solo:
        if(!turn.lead||(!turn.open&&!turn.partner))return Response::Stale;
        if(turn.lead!=actor&&!owner)return Response::Denied;
        turn={turn.lead};break;
    case Turn::Leave:
        if(!turn.includes(actor))return Response::Denied;
        leave(turn,actor);break;
    case Turn::Clear:
        if(!owner||current)return Response::Denied;
        turn={};break;
    case Turn::Assign:
        if(!owner||!member(selected))return Response::Denied;
        turn={selected};break;
    case Turn::Pair:
        if(!owner||!member(selected)||!turn.lead||selected==turn.lead)return Response::Denied;
        turn={turn.lead,selected};break;
    }
    if(turn.lead){
        if(!k.turns.contains(key)&&!turnAvailable())return Response::Busy;
        k.turns[key]=turn;
    }else k.turns.erase(key);
    if(current)k.singer=turn.lead?turn.lead:successor(*this,k.singer);
    return Response::Added;
}

void Status::removeSinger(unsigned id){
    auto& k=music.karaoke;
    if(!k.singer)return;
    if(k.singer==id)k.singer=successor(*this,id);
    for(auto it=k.turns.begin();it!=k.turns.end();){
        leave(it->second,id);
        if(!it->second.lead)it=k.turns.erase(it);
        else ++it;
    }
    if(auto entry=music.current())k.singer=music.singers(entry->key).lead;
}

void Status::updateTurns(Music& next,std::span<const Registration> added,std::span<const unsigned> keys)const{
    auto& k=next.karaoke;
    if(!k.interactive)return;
    auto prior=music.current(),playing=next.current();
    if(prior&&(!playing||prior->key!=playing->key))k.turns.erase(prior->key);
    if(!next.order){k.turns.clear();return;}
    // Keep turns outside the visible window, removing only deleted keys.
    if((!k.turns.empty()&&music.order!=next.order)||!added.empty()){
        // Memory is bounded by pending turns, even for a six-figure queue.
        std::unordered_set<unsigned> missing;
        for(auto& [key,turn]:k.turns)missing.insert(key);
        for(auto& r:added)missing.insert(r.key);
        if(!keys.empty()){
            for(auto key:keys){
                missing.erase(key);
                if(missing.empty())break;
            }
        }else for(auto& song:*next.order){
            missing.erase(song.key);
            if(missing.empty())break;
        }
        std::erase_if(k.turns,[&](const auto& row){return missing.contains(row.first);});
        for(auto& r:added){
            if(missing.contains(r.key)||!member(r.member)||r.singing==Singing::None||
               k.turns.size()>=maxTurns)continue;
            k.turns.try_emplace(r.key,Singers{r.member,0,r.singing==Singing::Duet});
        }
    }
    if(playing)k.singer=next.singers(playing->key).lead;
}
}
