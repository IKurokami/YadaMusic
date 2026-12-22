// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"

namespace pm {
void App::roomNotice(Str text){
    if(dialog()!=Dialog::Together){showToast(std::move(text));return;}
    together.feedback=std::move(text);
    together.feedbackUntil=now()+2.7;
    request();
}
void App::roomPage(Together::Panel page){
    auto& t=together;
    lostFocus();t.lookup.request_stop();t.busy=false;
    t.panel=page;t.requestDetail=0;t.upcoming=true;t.tab.jump(0);t.tab.to(1);
    t.choices.clear();t.term.clear();t.searchAt=0;t.rows={};t.visibleKeys.clear();
    menuScroll().jump(0);focus=0;request();
}
bool App::backInRoom(){
    auto& t=together;
    if(t.avatarOpen){t.avatarOpen=false;t.avatar.to(0);focus=0;}
    else if(t.requestDetail)roomPage(Together::Panel::Requests);
    else if(t.selected){t.selected=0;t.detail.jump(0);t.detail.to(1);}
    else if(t.manual){t.manual=false;lostFocus();}
    else if(t.upcoming&&t.panel!=Together::Panel::Queue)roomPage(Together::Panel::Queue);
    else if(immersive)fullscreen(false);
    else return false;
    request();return true;
}

void App::roomLookup(Together::Op source,bool incremental){
    auto& t=together;
    if(!t.room||t.panel!=Together::Panel::Picker)return;
    if(!incremental)lostFocus();
    t.lookup.request_stop();t.choices.clear();t.busy=false;t.searchAt=0;
    menuScroll().jump(0);
    auto term=trim(t.term);
    if(source==Together::Local){
        // Searching local tracks never exports the library to listeners.
        auto key=searchKey(term);
        for(auto id:all){
            auto track=song(id);
            if(!track||(!track->music()&&track->online())||(!key.empty()&&!track->folded.contains(key)&&
                !searchKey(track->title+L" "+track->artist).contains(key)))continue;
            t.choices.push_back({id});
            if(t.choices.size()==80)break;
        }
        if(t.choices.empty())roomNotice(L"No matches in your library");
        t.tab.jump(0);t.tab.to(1);request();return;
    }
    if(source==Together::Likes&&!account.signedIn()){roomNotice(L"Sign in to YouTube Music first");return;}
    if(source==Together::Search){
        if(term.empty()){roomNotice(L"Enter a song or paste a link");return;}
        if(auto link=yt::parseLink(term);link&&link->track()&&link->valid()){
            link->title=L"Video · "+link->id;
            link->image=L"https://i.ytimg.com/vi/"+link->id+L"/hqdefault.jpg";
            t.choices.push_back({0,*link});request();return;
        }
        if(term.contains(L"://")||term.size()>128){roomNotice(L"Use a song title or YouTube Music link");return;}
    }
    // The provider owns the local signed-in session. Credentials, playlists
    // and unselected results never become part of a room message.
    yt::Query q{source==Together::Likes?yt::Page::Likes:yt::Page::Search};
    if(source==Together::Search){q.text=term;q.filter=yt::Filter::Songs;}
    t.lookup=std::stop_source{};t.busy=true;
    catalogWorker.enqueue([this,q=std::move(q),token=t.lookup.get_token(),incremental]{
        if(token.stop_requested())return;
        std::vector<Together::Choice> choices;
        bool failed=false;
        try{
            auto result=provider->get(q,token);
            for(auto& entry:result.rows)if(entry.track()&&entry.valid()&&!entry.title.empty()){
                choices.push_back({0,std::move(entry)});
                if(choices.size()==80)break;
            }
        }catch(...){failed=true;}
        if(token.stop_requested())return;
        post([this,token,choices=std::move(choices),failed,incremental]()mutable{
            auto& t=together;
            if(token.stop_requested()||!t.room||t.panel!=Together::Panel::Picker)return;
            t.busy=false;t.choices=std::move(choices);t.tab.jump(0);t.tab.to(1);
            if(!incremental){
                if(failed)roomNotice(L"YouTube Music unavailable");
                else if(t.choices.empty())roomNotice(L"No songs found");
            }
            request();
        });
    });
    request();
}

bool App::suggestTrack(Id id,lan::Placement where){
    auto& t=together;
    auto track=song(id);
    if(!track||!t.guest()||!t.room)return false;
    if(!t.status.can(lan::RequestSongs)){roomNotice(L"Ask the host to enable song requests");return false;}
    if(!track->music()){
        // A guest's file is private. Search for the matching playable song
        // locally and let them choose which recording to send.
        auto term=track->title+L" "+track->artist;
        if(dialog()!=Dialog::Together)roomAction(A::Listen);
        if(dialog()==Dialog::Together){
            roomPage(Together::Panel::Picker);t.placement=where;t.term=term;roomLookup(Together::Search);
        }
        return false;
    }
    bool sent=t.room->suggest({track->title,track->artist,track->duration},track->path.substr(4),where);
    if(!sent)roomNotice(L"Couldn’t send this track");
    return sent;
}
bool App::suggestCollection(Ids ids,bool random){
    auto& t=together;
    if(!t.guest())return false;
    if(ids.empty())return true;
    if(ids.size()==1){start(std::move(ids));return true;}
    if(!t.status.can(lan::AddSongs)||!t.status.can(lan::EditQueue)){
        roomNotice(L"Ask for direct adds and queue editing to play a collection");
        return true;
    }
    std::erase_if(ids,[&](Id id){return !song(id)||!song(id)->music();});
    if(ids.empty()){
        roomNotice(L"Choose recordings from YouTube Music to share a collection");
        return true;
    }
    if(random)shuffleSongs(ids,0,rng,playback.lookup,current);
    lan::Queue selected;
    selected.reserve(std::min(ids.size(),size_t(lan::maxCollection)));
    for(auto id:ids){
        if(selected.size()==lan::maxCollection)break;
        auto& item=*song(id);
        selected.push_back({item.title,item.artist,item.duration,0,item.path.substr(4)});
    }
    auto count=selected.size();
    auto where=t.status.can(lan::SkipSongs)?lan::Placement::Now:lan::Placement::Next;
    if(t.room&&t.room->enqueue(std::move(selected),where))
        roomNotice(std::format(L"Sending {} songs to the room",count));
    else roomNotice(L"Couldn’t send this collection. Try again shortly.");
    return true;
}
void App::queueCollection(const lan::Collection& collection){
    auto& t=together;
    auto member=t.status.member(collection.member);
    if(!t.hosting||!member||!collection.songs||collection.songs->empty())return;
    Ids ids;
    ids.reserve(collection.songs->size());
    for(auto& track:*collection.songs){
        auto id=stableId(L"ytm:"+track.video);
        if(!song(id)||!song(id)->music()){
            yt::Entry entry{yt::Kind::Song,track.video,track.title,track.artist};
            entry.seconds=int(track.duration);
            entry.image=L"https://i.ytimg.com/vi/"+track.video+L"/hqdefault.jpg";
            id=rememberMusic(entry);
        }
        if(!id)return;
        ids.push_back(id);
    }
    bool empty=playback.queue.empty();
    auto index=empty||collection.placement==lan::Placement::End?playback.queue.size():playback.cursor+1;
    playback.edited();
    playback.queue.insert(playback.queue.begin()+index,ids.begin(),ids.end());
    t.ledger.insert(index,ids,member->name);t.published.reset();
    if(empty||collection.placement==lan::Placement::Now)moveTo(index,0,collection.placement==lan::Placement::Now);
    auto change=std::format(L"{} added {} songs · #{} – #{}",member->name,ids.size(),index+1,index+ids.size());
    roomActivity(change);roomNotice(change);
    saveQueue();libraryDirty=true;upNext.recenter=true;request();
}
bool App::addRoomSong(Id id,lan::Placement where,View actor){
    auto& t=together;
    if(!song(id)||!t.room||!t.hosting)return false;
    bool empty=playback.queue.empty(),next=where!=lan::Placement::End;
    int to=int(!empty&&next?playback.cursor+1:playback.queue.size());
    t.actor=actor;
    playback.insert(id,next);
    queueEdit(-1,to,int(playback.cursor));
    if(where==lan::Placement::Now||empty)moveTo(to,0,where==lan::Placement::Now);
    t.actor.clear();libraryDirty=true;saveQueue();request();
    return true;
}
bool App::queueRequest(const lan::Suggestion& r,std::optional<lan::Placement> overridePlacement){
    auto& t=together;
    if(!t.hosting||!t.room||!t.status.live||pulse.active())return false;
    auto person=t.status.member(r.member);
    if(!person)return false;
    yt::Entry entry{yt::Kind::Song,r.video,r.song.title,r.song.artist};
    entry.seconds=int(r.song.duration);
    if(!entry.valid())return false;
    entry.image=L"https://i.ytimg.com/vi/"+entry.id+L"/hqdefault.jpg";
    Id id=stableId(L"ytm:"+entry.id);
    if(auto known=song(id);!known||!known->music())id=rememberMusic(entry);
    if(!id||!t.room->decide(r.id,true,r.direct))return false;
    auto destination=overridePlacement.value_or(r.placement);
    if(!addRoomSong(id,destination,person->name))return false;
    if(!r.direct)roomActivity(roomActor()+L" approved "+person->name+L"’s request");
    roomNotice(person->name+L" added "+r.song.title);
    return true;
}
void App::requestAction(Action a){
    using T=Together;using Panel=T::Panel;
    auto& t=together;
    if(!t.room||!t.status.live)return;
    auto& room=t.status;
    switch(a.arg){
    case T::Manage:
        if(t.hosting&&a.slot>1&&room.member(a.slot)){
            t.selected=a.slot;t.detail.jump(0);t.detail.to(1);lostFocus();
        }
        break;
    case T::BackToList:t.selected=0;t.detail.jump(0);t.detail.to(1);break;
    case T::Permission:
        if(auto person=room.member(t.selected);t.hosting&&person){
            unsigned access=person->access^unsigned(a.slot);
            if(a.slot==lan::AddSongs&&(access&lan::AddSongs))access|=lan::RequestSongs;
            t.room->setAccess(person->id,access);
        }
        break;
    case T::Inbox:roomPage(Panel::Requests);break;
    case T::RequestDetail:
        if(std::ranges::find(room.requests,unsigned(a.slot),&lan::Suggestion::id)!=room.requests.end()){
            t.requestDetail=a.slot;t.tab.jump(0);t.tab.to(1);focus=0;
        }
        break;
    case T::Approval:
        if(t.hosting&&t.room->requireApproval(!room.approval)){
            roomActivity(room.approval?L"Guests can add songs directly":L"Song approval enabled");
            roomNotice(room.approval?L"Guests can add songs directly":L"You’ll review new song requests");
        }
        break;
    case T::SortVotes:
        t.sortVotes=!t.sortVotes;menuScroll().to(0);break;
    case T::ClosePicker:roomPage(Panel::Queue);break;
    case T::Compose:
        if(room.can(lan::RequestSongs)){
            roomPage(Panel::Picker);t.placement=lan::Placement::End;
            // Offer recently played recordings immediately. Search and
            // likes continue to use this device's own provider session.
            for(auto id:all)if(auto track=song(id);track&&track->music()&&(track->plays||track->liked))
                t.choices.push_back({id});
            auto recent=[&](const T::Choice& a,const T::Choice& b){return song(a.local)->last>song(b.local)->last;};
            auto count=std::min(t.choices.size(),size_t(20));
            std::partial_sort(t.choices.begin(),t.choices.begin()+count,t.choices.end(),recent);
            t.choices.resize(count);
            editIndex=2;typing=true;focusField();
        }
        break;
    case T::Place:
        if(unsigned(a.slot)<=unsigned(lan::Placement::Now))t.placement=lan::Placement(a.slot);
        break;
    case T::Search:case T::Local:case T::Likes:roomLookup(T::Op(a.arg));break;
    case T::Pick:
        if(t.panel==Panel::Picker&&size_t(a.slot)<t.choices.size()){
            auto& choice=t.choices[a.slot];auto& e=choice.track;
            if(t.guest()){
                auto id=choice.local?choice.local:rememberMusic(e);
                if(!id||!suggestTrack(id,t.placement))return;
                roomPage(room.can(lan::AddSongs)&&(t.placement!=lan::Placement::Now||room.can(lan::SkipSongs))?
                         Panel::Queue:Panel::Requests);
            }else{
                auto id=choice.local?choice.local:rememberMusic(e);
                if(addRoomSong(id,t.placement,roomActor())){
                    roomPage(Panel::Queue);roomNotice(L"Added to queue");
                }else roomNotice(L"Couldn’t add this song");
            }
        }
        break;
    case T::Accept:case T::AcceptNext:case T::AcceptEnd:case T::AcceptNow:
        if(auto found=std::ranges::find(room.requests,unsigned(a.slot),&lan::Suggestion::id);
           t.hosting&&found!=room.requests.end()){
            auto placement=a.arg==T::AcceptNext?lan::Placement::Next:a.arg==T::AcceptEnd?lan::Placement::End:
                           a.arg==T::AcceptNow?lan::Placement::Now:found->placement;
            queueRequest(*found,placement);
        }
        break;
    case T::Reject:if(t.hosting)t.room->decide(a.slot,false);break;
    case T::Withdraw:if(t.guest())t.room->withdraw(a.slot);break;
    case T::Vote:if(t.guest())t.room->vote(a.slot);break;
    default:break;
    }
}
}
