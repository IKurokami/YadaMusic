// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/room_icons.h"

namespace pm {
void App::roomNotice(Str text){
    if(dialog()!=Dialog::Together){showToast(std::move(text));return;}
    together.feedback=std::move(text);
    together.feedbackUntil=now()+2.7;
    request();
}
void App::roomPage(Together::Panel page){
    auto& t=together;
    lostFocus();
    t.panel=page;t.requestDetail=0;t.upcoming=true;t.tab.jump(0);t.tab.to(1);
    t.singerKey=0;
    t.rows={};t.visibleKeys.clear();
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

void App::openRoomSearch(Str term,lan::Placement where,lan::Singing singing){
    auto& t=together;
    if(!t.room||!t.status.live||!t.status.can(lan::RequestSongs))return;
    bool replace=roomSearch();
    if(modal)hide();
    if(immersive)fullscreen(false);
    if(coverLyrics)toggleCoverLyrics();
    if(upNext.open)toggleUpNext(false);
    expanded=false;
    t.finding=true;t.placement=where;t.singing=singing;
    auto page=std::make_shared<CatalogPage>();
    page->query={yt::Page::Search,term};page->query.filter=yt::Filter::Songs;
    open({Page::Search,Tab::Songs,term,{},false,std::move(page)},replace);
    if(term.empty())action(A::Search);
    else revealSearch();
}
void App::finishRoomSearch(Together::Panel destination){
    if(!roomSearch())return;
    together.finding=false;
    if(modal)hide();
    dismissSearch();
    // The room picker shares the native field with personal search. Drop
    // its live text before back() restores any previous Search page title.
    query.clear();
    island.submitted.clear();
    back();
    roomAction(A::Listen);
    if(dialog()==Dialog::Together)roomPage(destination);
}
void App::pickRoomSong(Id id){
    auto& t=together;
    if(!roomSearch()||!t.status.can(lan::RequestSongs))return;
    if(!id||!song(id)){roomNotice(L"Couldn’t add this song");return;}
    if(t.guest()){
        if(!suggestTrack(id,t.placement,t.singing))return;
        bool direct=t.status.can(lan::AddSongs)&&(t.placement!=lan::Placement::Now||t.status.can(lan::SkipSongs));
        finishRoomSearch(direct?Together::Panel::Queue:Together::Panel::Requests);
        return;
    }
    if(!t.hosting)return;
    if(t.singing!=lan::Singing::None&&!t.room->reserveTurn()){
        roomNotice(L"The singing list is full. Finish a turn first.");return;
    }
    if(!addRoomSong(id,t.placement,roomActor(),t.status.me,t.singing)){
        roomNotice(L"Couldn’t add this song");return;
    }
    finishRoomSearch();
    roomNotice(t.singing==lan::Singing::Duet?L"Registered · Duet open":
               t.singing==lan::Singing::Solo?L"Registered for a solo":L"Added to queue");
}
float App::roomSearchTools(float x,float y,float w){
    using T=Together;using P=lan::Placement;using S=lan::Singing;
    auto& t=together;
    auto placement=[&](P where){
        auto item=roomIcons::placement(where);
        return Part{{A::Listen,T::Place,int(where)},item.icon,item.label,t.placement==where,Tone::Soft,true,
            1,false,false,item.compact};
    };
    bool karaoke=t.karaoke(),stack=karaoke&&w<770;
    button({A::Listen,T::ReturnSearch},{x,y,40,40},ic::arrow_back,L"Back to room",theme.tint,theme.onTint);
    auto width=karaoke&&!stack?(w-55)*.5f:std::min(422.f,w-48);
    connected({x+48,y,width,40},{placement(P::End),placement(P::Next),placement(P::Now)},false,13);
    if(karaoke){
        if(stack)y+=45;
        connected({stack?x:x+55+width,y,stack?w:w-55-width,40},{
            {{A::Listen,T::SongMode,int(S::Solo)},ic::mic,L"Solo",t.singing==S::Solo,Tone::Soft,true,.78f},
            {{A::Listen,T::SongMode,int(S::Duet)},ic::person_add,L"Open duet",t.singing==S::Duet,Tone::Soft,true,1,false,false,L"Duet"},
            {{A::Listen,T::SongMode,int(S::None)},ic::music_note,L"Music only",t.singing==S::None,Tone::Soft,true,1,false,false,L"Music"}
        },false,13);
    }
    return y+51;
}

bool App::suggestTrack(Id id,lan::Placement where,lan::Singing singing){
    auto& t=together;
    auto track=song(id);
    if(!track||!t.guest()||!t.room)return false;
    if(!t.status.can(lan::RequestSongs)){roomNotice(L"Ask the host to enable song requests");return false;}
    if(!track->music()){
        // A guest's file is private. Search for the matching playable song
        // locally and let them choose which recording to send.
        auto term=track->title+L" "+track->artist;
        openRoomSearch(term,where,singing);
        roomNotice(L"Choose a matching recording to send to the room");
        return false;
    }
    bool sent=t.room->suggest({track->title,track->artist,track->duration},track->path.substr(4),where,singing);
    if(!sent)roomNotice(L"Couldn’t send this track");
    return sent;
}
bool App::suggestCollection(Ids ids,bool random){
    auto& t=together;
    if(!t.guest())return false;
    if(ids.empty())return true;
    if(!publishingMusic)cancelMusicBatch(true);
    auto selection=++t.selectionRevision;
    if(ids.size()==1){start(std::move(ids));return true;}
    if(!t.status.can(lan::AddSongs)||!t.status.can(lan::EditQueue)){
        roomNotice(L"Ask for direct adds and queue editing to play a collection");
        return true;
    }
    // A sparse local collection can contain only a handful of shareable
    // recordings. Inspect it in the same slices as library searches. Direct
    // adds stop at the protocol limit. A shuffle considers every occurrence.
    const bool large=ids.size()>128;
    auto source=std::make_shared<Ids>(std::move(ids));
    // Keep an online batch borrowed while permission checks and request
    // construction span several messages. No extra copy on normal clicks.
    t.selection=source;
    if(pruningMusic)pruneMusic();
    auto step=[this,source=std::move(source),random,session=t.session,at=size_t{},kept=size_t{},
               selection,selected=lan::CollectionBuilder{}]()mutable{
        auto& ids=*source;
        auto& t=together;
        if(!t.guest()||session!=t.session||selection!=t.selectionRevision)return false;
        if(!t.status.can(lan::AddSongs)||!t.status.can(lan::EditQueue)){
            roomNotice(L"Ask for direct adds and queue editing to play a collection");
            return false;
        }
        if(!random&&!at)selected.reserve(std::min(ids.size(),size_t(lan::maxCollection)));
        if(musicRecords.empty())at=ids.size();
        auto end=std::min(at+128,ids.size());
        while(at<end&&selected.size()<lan::maxCollection){
            auto id=ids[at++];
            auto item=song(id);
            if(!item||!item->music())continue;
            if(random)ids[kept++]=id;
            else if(!selected.append(item->title,item->artist,item->duration,View(item->path).substr(4))){
                roomNotice(L"Unable to send this collection. Check the song information.");
                return false;
            }
        }
        if(at<ids.size()&&selected.size()<lan::maxCollection)return true;
        if(random&&kept){
            ids.resize(kept);
            if(kept>=backgroundOrder){
                shuffleAsync(std::move(ids),0,current,[this,session,selection](Ids ordered,Ids){
                    if(together.guest()&&session==together.session&&selection==together.selectionRevision)
                        suggestCollection(std::move(ordered),false);
                });
                return false;
            }
            shuffleSongs(ids,0,rng,playback.lookup,current);
            random=false;at=0;
            return true;
        }
        if(selected.empty()){
            roomNotice(L"Choose recordings from YouTube Music to share a collection");
            return false;
        }
        auto count=selected.size();
        auto where=t.status.can(lan::SkipSongs)?lan::Placement::Now:lan::Placement::Next;
        if(t.room&&t.room->enqueuePrepared(std::move(selected),where))
            roomNotice(std::format(L"Sending {} songs to the room",count));
        else roomNotice(L"Couldn’t send this collection. Try again shortly.");
        return false;
    };
    if(large)collectInSlices(std::move(step));
    else while(step()){}
    return true;
}
void App::queueRoomCollection(){
    auto& t=together;
    if(t.adding)return;
    auto group=t.room->pendingCollection();
    if(!group.songs)return;
    // One outstanding batch at a time. The room retains this exact inbox
    // entry until the entire list is ready and the sender is still allowed.
    auto& batch=t.adding.emplace(std::move(group));
    batch.ids.reserve(batch.source.songs->size());
    collectInSlices([this,session=t.session]{
        auto& t=together;
        if(session!=t.session||!t.hosting||!t.room||!t.adding)return false;
        auto& batch=*t.adding;
        auto& ids=batch.ids;
        auto& songs=*batch.source.songs;
        if(t.room->pendingCollection().songs!=batch.source.songs)batch.cancelled=true;
        auto end=std::min(ids.size()+32,songs.size());
        while(!batch.cancelled&&ids.size()<end){
            auto& row=songs[ids.size()];
            auto id=stableId(L"ytm:"+row.video);
            auto known=song(id);
            if(!known){
                yt::Entry entry{yt::Kind::Song,row.video,row.title,row.artist};
                entry.seconds=int(row.duration);
                entry.image=L"https://i.ytimg.com/vi/"+row.video+L"/hqdefault.jpg";
                id=rememberMusic(entry);
            }else if(!known->music()||View(known->path).substr(4)!=row.video)id=0;
            else if(pruningMusic)reusedMusic.insert(id);
            if(!id)batch.cancelled=true;
            else ids.push_back(id);
        }
        if(!batch.cancelled&&ids.size()<songs.size())return true;
        auto ready=std::move(batch);t.adding.reset();
        // Pulse defers room edits. Leave the front entry in the inbox to
        // try again when the host returns to the player.
        auto actor=pulse.active()?std::optional<Str>{}:
            t.room->finishCollection(ready.source,!ready.cancelled&&!ready.ids.empty());
        if(ready.source.songs->size()>=backgroundOrder)
            sortWorker.enqueue([retired=std::move(ready.source.songs)]{});
        if(actor)insertRoomCollection(ready.ids,ready.source.placement,*actor);
        else if(!ready.ids.empty())pruneMusic();
        return false;
    });
}
void App::insertRoomCollection(const Ids& ids,lan::Placement placement,View actor){
    auto& t=together;
    // Other edits and jumps can happen while preparing. Use the live
    // cursor and occurrence keys, and expose the new rows all at once.
    if(!t.published&&!t.preparing)t.ledger.sync(playback.queue,roomActor());
    bool empty=playback.queue.empty();
    playback.edited();
    bool end=placement==lan::Placement::End;
    auto index=playback.insertRange(ids,!end);
    t.ledger.insert(index,ids,actor);
    if(index+ids.size()<playback.queue.size()){
        previewQueueEdit(-1,int(index),int(ids.size()));
        if(dest.page==Page::Queue)pageRows={};
        if(upNext.open)trayRows={};
    }
    if(empty||placement==lan::Placement::Now)moveTo(index,0,placement==lan::Placement::Now);
    auto change=std::format(L"{} added {} songs · #{} – #{}",actor,ids.size(),index+1,index+ids.size());
    roomActivity(change);roomNotice(change);
    saveQueue(true);upNext.recenter=true;request();
}
bool App::addRoomSong(Id id,lan::Placement where,View actor,unsigned member,lan::Singing singing){
    auto& t=together;
    if(!song(id)||!t.room||!t.hosting)return false;
    bool empty=playback.queue.empty(),next=where!=lan::Placement::End;
    t.actor=actor;
    int to=int(playback.insert(id,next));
    queueEdit(-1,to,int(playback.cursor));
    if(t.status.music.karaoke.interactive&&singing!=lan::Singing::None)
        t.registrations.push_back({t.ledger.rows[to].key,member,singing});
    if(where==lan::Placement::Now||empty)moveTo(to,0,where==lan::Placement::Now);
    t.actor.clear();saveQueue(true);request();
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
    if(!id||!song(id)||!t.room->decide(r.id,true,r.direct))return false;
    auto destination=overridePlacement.value_or(r.placement);
    if(!addRoomSong(id,destination,person->name,r.member,r.singing))return false;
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
    case T::Compose:
        openRoomSearch({},lan::Placement::End,room.music.karaoke.interactive?lan::Singing::Solo:lan::Singing::None);
        return;
    case T::Place:
        if(unsigned(a.slot)<=unsigned(lan::Placement::Now))t.placement=lan::Placement(a.slot);
        break;
    case T::SongMode:
        if(room.music.karaoke.interactive&&unsigned(a.slot)<=unsigned(lan::Singing::Duet))
            t.singing=lan::Singing(a.slot);
        break;
    case T::Singers:
        if(room.music.karaoke.interactive&&roomIndex(unsigned(a.slot))){
            roomPage(Panel::Singers);t.singerKey=unsigned(a.slot);
        }
        break;
    case T::TurnAction:case T::Lead:case T::Partner:{
        if(t.panel!=Panel::Singers||!t.singerKey)break;
        auto op=a.arg==T::Lead?lan::Turn::Assign:a.arg==T::Partner?lan::Turn::Pair:lan::Turn(a.slot);
        auto member=a.arg==T::TurnAction?0u:unsigned(a.slot);
        // A freshly added occurrence may not be in the network snapshot
        // yet. Replay in order, after its registration, never by row index.
        if(t.hosting&&!t.published){
            if(t.pendingTurns.size()<lan::maxTurns)t.pendingTurns.push_back({t.singerKey,op,member});
            else roomNotice(L"Wait for the queue to finish updating");
        }else if(!t.room->sing(t.singerKey,op,member))roomNotice(L"This turn is no longer available");
        break;
    }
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
