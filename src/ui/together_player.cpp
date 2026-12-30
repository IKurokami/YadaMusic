// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"

namespace pm {
namespace {
lan::Song describe(const Track& t){
    auto clean=[&](const Str& value){
        if(value==t.path||value.contains(L"://")||value.contains(L'\\'))return Str{};
        return value;
    };
    lan::Song s{clean(t.title),clean(t.artist),t.duration};
    if(s.title.empty())s.title=L"Untitled track";
    if(t.music())s.video=t.path.substr(4);
    return s;
}
}

Str App::roomActor()const{
    auto& t=together;
    if(!t.actor.empty())return t.actor;
    if(auto me=t.status.member(t.status.me))return me->name;
    return t.name.empty()?L"Host":t.name;
}
Str App::roomCredit(size_t index,View artistName,bool detail)const{
    auto& t=together;
    Str addedBy,edited;
    if(t.status.live){
        if(t.hosting&&index<t.ledger.rows.size()){
            auto& entry=t.ledger.rows[index];addedBy=entry.addedBy;edited=entry.editedBy;
        }else if(auto& list=t.status.music.order;list&&index<list->size()){
            auto& entry=(*list)[index];addedBy=entry.addedBy;edited=entry.editedBy;
        }
    }
    if(auto& m=t.status.music;fullEdition&&m.karaoke.interactive){
        unsigned key=t.hosting&&index<t.ledger.rows.size()?t.ledger.rows[index].key:
            m.order&&index<m.order->size()?m.order->at(index).key:0;
        auto turn=m.singers(key);
        if(turn.lead){
            auto by=singerNames(turn)+(turn.open?L" · Open duet":turn.partner?L" · Duet":L" · Solo");
            if(!artistName.empty())by+=L"  ·  "+Str(artistName);
            if(detail&&!edited.empty())by+=L"  ·  Moved by "+edited;
            return by;
        }
    }
    if(addedBy.empty())return Str(artistName);
    auto by=L"Added by "+addedBy;
    if(detail&&!edited.empty())by+=L"  ·  Moved by "+edited;
    if(!artistName.empty())by+=L"  ·  "+Str(artistName);
    return by;
}
void App::roomActivity(Str message){
    auto& t=together;
    if(!t.hosting||!t.room)return;
    t.activity.insert(t.activity.begin(),std::move(message));
    if(t.activity.size()>lan::maxActivity)t.activity.pop_back();
}
void App::noteQueueEdit(int from,int to){
    auto& t=together;
    if(!t.hosting||!t.room)return;
    auto actor=roomActor();
    Id id=from>=0&&size_t(from)<t.ledger.rows.size()?t.ledger.rows[from].track:
        size_t(to)<playback.queue.size()?playback.queue[to]:0;
    if(!t.ledger.edit(playback.queue,from,to,actor))t.ledger.sync(playback.queue,actor);
    auto name=song(id)?describe(*song(id)).title:L"a song";
    if(to<0)roomActivity(actor+L" removed "+name);
    else if(from<0)roomActivity(actor+L" added "+name+std::format(L" · #{}",to+1));
    else roomActivity(actor+L" moved "+name+std::format(L" · #{} → #{}",from+1,to+1));
}
lan::Sound App::roomSound()const{
    auto& c=mixState.choice;
    return {fx,c.params,c.enabled,mixState.compare,studioGlobal};
}
lan::Song App::roomRow(size_t index){
    auto& t=together;
    if(!t.hosting&&t.room){
        auto& list=t.status.music.order;
        return list&&index<list->size()?(*list)[index]:lan::Song{};
    }
    auto track=index<playback.queue.size()?song(playback.queue[index]):nullptr;
    auto result=track?describe(*track):lan::Song{L"Unavailable"};
    if(t.hosting&&index<t.ledger.rows.size()){
        auto& row=t.ledger.rows[index];
        result.key=row.key;result.addedBy=row.addedBy;result.editedBy=row.editedBy;
    }
    return result;
}
std::optional<size_t> App::roomIndex(unsigned key)const{
    auto& t=together;
    if(!key)return {};
    if(t.hosting)return t.ledger.find(key);
    if(auto& order=t.status.music.order){
        auto it=std::ranges::find(*order,key,&lan::Song::key);
        if(it!=order->end())return size_t(it-order->begin());
    }
    return {};
}
void App::resetRoomOrder(){
    auto& t=together;
    ++t.queueRevision;t.preparing=false;
    t.window={};
    if(auto rows=std::move(t.published);rows&&rows->size()>=backgroundOrder)
        sortWorker.enqueue([rows=std::move(rows)]{});
}
void App::prepareRoomOrder(){
    auto& t=together;
    auto count=playback.queue.size();
    if(!active()||playback.cursor>=count)return;
    auto first=lan::QueueWindow::start(count,playback.cursor);
    if(first!=t.window.first){
        // Moving across a network boundary doesn't change occurrence IDs.
        auto keys=std::move(t.window.keys);
        resetRoomOrder();
        t.window={std::move(keys),first};
    }
    if(t.preparing||t.published)return;
    auto size=std::min(count,size_t(lan::maxQueue));
    auto rows=std::make_shared<lan::Queue>();
    rows->reserve(size);
    if(size<backgroundOrder){
        while(rows->size()<size)rows->push_back(roomRow(rows->size()));
        t.published=std::move(rows);
        return;
    }
    // The host only shares metadata for a single network window. The rest
    // of the library needs just an occurrence key for karaoke registration.
    std::shared_ptr<lan::QueueKeys> keys;
    if(count>size&&!t.window.keys){
        keys=std::make_shared<lan::QueueKeys>();
        keys->reserve(count);
    }
    collectInSlices([this,revision=t.queueRevision,first,count,size,rows=std::move(rows),keys=std::move(keys)]()mutable{
        auto& t=together;
        if(!t.hosting||revision!=t.queueRevision){
            sortWorker.enqueue([discard=std::move(rows)]{});
            return false;
        }
        if(count!=playback.queue.size()||t.ledger.rows.size()!=count||
           first!=lan::QueueWindow::start(count,playback.cursor)){
            t.preparing=false;
            sortWorker.enqueue([discard=std::move(rows)]{});
            return false;
        }
        try{
            if(keys&&keys->size()<count){
                auto end=std::min(keys->size()+1024,count);
                while(keys->size()<end)keys->push_back(t.ledger.rows[keys->size()].key);
                if(keys->size()<count)return true;
                t.window.keys=std::move(keys);
            }
            auto end=std::min(rows->size()+64,size);
            while(rows->size()<end)rows->push_back(roomRow(first+rows->size()));
            if(rows->size()<size)return true;
        }catch(...){
            t.preparing=false;
            sortWorker.enqueue([discard=std::move(rows)]{});
            roomNotice(L"Couldn’t prepare the shared queue");
            return false;
        }
        t.published=std::move(rows);t.preparing=false;
        roomTick();
        return false;
    });
    t.preparing=true;
}
lan::Music App::roomMusic(){
    auto& t=together;
    lan::Music m;
    m.shared=t.shared;m.activity=t.activity;
    m.karaoke=t.status.music.karaoke;
    m.shuffled=playback.shuffled;m.repeat=playback.repeat;m.sound=roomSound();
    if(t.hosting)for(auto& chip:radioChips){
        if(m.filters.size()==24)break;
        m.filters.push_back({chip.label,chip.selected});
    }
    if(!active()||playback.cursor>=playback.queue.size())return m;
    m.queued=unsigned(std::min<size_t>(playback.pending(),lan::maxQueue));
    // The host and lobby display the local player immediately. The full
    // network order is independent of this one-song player view.
    m.order=std::make_shared<const lan::Queue>(1,roomRow(playback.cursor));
    m.playing=playing;m.duration=length>0?length:active()->duration;
    m.position=playing&&audio->current==current?audio->position.load():position;
    m.rate=playing?audio->playbackRate.load():resolveSpeed(fx,mixState).ratio();
    return m;
}

void App::applyRoomSound(const lan::Sound& s,bool equalizer,bool remix){
    if(equalizer){
#if YADA_FULL
        fx=s.fx;
#else
        fx.normalize=s.fx.normalize;
        fx.studio.eq.enabled=s.fx.studio.eq.enabled;
        fx.studio.eq.bands=s.fx.studio.eq.bands;fx.studio.eq.preset=s.fx.studio.eq.preset;
#endif
        if(!together.guest())applyFx();
    }
    if(fullEdition&&remix){
        auto& c=mixState.choice;
        // Switching scopes keeps the existing version and its Undo intact.
        // A remote Reset must not manufacture a disabled dirty draft.
        if(c.params!=s.remix||(!s.enabled&&!s.global&&c.enabled)){
            mixUndo=c;
            c={s.remix,s.enabled,s.enabled||s.remix!=RemixParams{}};
        }else if(s.enabled&&!c.enabled&&!c.version)c.dirty=true;
        c.enabled=s.enabled;
        studioGlobal=s.global;
        mixState.compare=s.compare;
        if(!s.compare&&together.localCompare){
            together.localCompare=false;
            if(GetCapture()==hwnd)ReleaseCapture();
        }
        if(!together.guest())publishMix();
    }
    request();
}

Id App::roomTrack(const lan::Song& entry){
    auto& t=together;
    Id id{};
    if(!entry.video.empty()){
        id=stableId(L"ytm:"+entry.video);
        if(!song(id)){
            yt::Entry item{yt::Kind::Song,entry.video,entry.title,entry.artist};
            item.seconds=int(entry.duration);
            item.image=L"https://i.ytimg.com/vi/"+entry.video+L"/hqdefault.jpg";
            id=rememberMusic(item);
        }
    }
    if(!id){
        // Never make a local file path from metadata supplied by a host.
        // This identity stays on the listener's device. Saved remixes
        // and imported lyrics follow the recording on a later visit.
        id=stableId(std::format(L"room-track:{}:{}:{}:{}",entry.title.size(),entry.title,entry.artist,
                                 std::llround(entry.duration*1000)));
        while(tracks.contains(id))id=stableId(std::format(L"room-track:{}",id));
        if(!t.temporary.contains(id)){
            Track track{id,{},entry.title,entry.artist};
            track.format=L"Listen together";track.duration=entry.duration;
            track.prepare();t.temporary.emplace(id,std::move(track));
        }
    }
    return id;
}

void App::prepareGuestOrder(lan::Music& m){
    auto& t=together;
    if(t.receiving&&t.receiving->order!=m.order)
        sortWorker.enqueue([retired=std::move(t.receiving)]{});
    if(!m.current()||m.order==t.published||m.order->size()<backgroundOrder)return;
    if(!t.receiving){
        auto job=std::make_shared<Together::Incoming>();
        job->order=m.order;
        job->ids.reserve(m.order->size());
        job->keys.reserve(m.order->size());
        collectInSlices([this,revision=++t.queueRevision]{
            auto& t=together;
            if(!t.guest()||!t.receiving||revision!=t.queueRevision)return false;
            // The UI owns this job up to roomTick(). Do not keep a final
            // reference on this stack when the old map goes to the worker.
            auto& job=t.receiving;
            try{
                auto end=std::min(job->ids.size()+32,job->order->size());
                while(job->ids.size()<end){
                    size_t i=job->ids.size();
                    auto& row=job->order->at(i);
                    // A move patch leaves most occurrences and metadata
                    // unchanged. Reuse their prepared tracks in place.
                    bool reuse=t.published&&i<t.published->size()&&i<playback.queue.size()&&
                        t.published->at(i)==row&&song(playback.queue[i]);
                    auto id=reuse?playback.queue[i]:roomTrack(row);
                    job->ids.push_back(id);job->keys.try_emplace(id,row.key);
                }
            }catch(...){
                sortWorker.enqueue([retired=std::move(t.receiving)]{});
                roomNotice(L"Couldn’t prepare the shared queue");
                return false;
            }
            if(job->ids.size()<job->order->size())return true;
            // Fetch the latest host clock and check the order again. A
            // newer move or Leave can supersede this work at any point.
            roomTick();
            return false;
        });
        t.receiving=std::move(job);
    }
    if(t.receiving->ids.size()==m.order->size())return;
    // Keep the previous complete list usable during an edit. On first
    // admission or a jump to a new song, show that recording immediately.
    auto entry=m.current();
    if(t.published&&playback.cursor<t.published->size()&&t.published->at(playback.cursor)==*entry){
        m.order=t.published;m.cursor=unsigned(playback.cursor);
    }else{
        m.order=std::make_shared<const lan::Queue>(1,*entry);m.cursor=0;
    }
}

void App::followRoom(lan::Status& state){
    auto& t=together;
    auto& m=state.music;
    bool first=!t.saved;
    if(first){
        cancelMusicBatch(true);
        resetShuffle();
        clearDecks();
        releasePrime();cancelRecovery();
        if(playing&&audio->current==current)position=audio->position;
        cancelMixDrag();
        mixState.compare=false;t.localCompare=false;
        t.saved.emplace(Together::Suspended{std::move(playback),current,position,length,playing,mixState,mixUndo,fx,studioGlobal,studioUndo,
                                          std::move(radio),std::move(radioChips),automaticQueue,fetchingChips?0:filterSeed});
        cancelRadio();
        const auto version=t.saved->playback.orderVersion;
        playback={};playback.orderVersion=version;playback.lookup=[this](Id id){return song(id);};
        audio->stop();recordPlay=readyToPlay=playPending=false;
        playing=false;current=0;mixState={};mixUndo.reset();studioGlobal=false;studioUndo.reset();
        playbackProblem.clear();scrub=-1;
        t.published.reset();
    }
    prepareGuestOrder(m);
    bool changedOrder=first||t.published!=m.order;
    if(changedOrder){
        ++playback.orderVersion;
        auto old=std::exchange(t.published,m.order);
        std::shared_ptr<Together::Incoming> retired;
        if(t.receiving&&t.receiving->order==m.order){
            retired=std::move(t.receiving);
            playback.queue.swap(retired->ids);
            t.keys.swap(retired->keys);
        }else{
            if(old&&old->size()>=backgroundOrder){
                retired=std::make_shared<Together::Incoming>();
                retired->keys.swap(t.keys);
                retired->ids.swap(playback.queue);
            }
            t.keys.clear();
            playback.queue.clear();
            if(m.order)for(auto& entry:*m.order){
                auto id=roomTrack(entry);
                playback.queue.push_back(id);
                t.keys.try_emplace(id,entry.key);
            }
        }
        if(old&&m.order&&!reduce){
            auto animate=[&](RowMotion& rows,bool tray){
                auto slice=[&](const lan::Queue& q,size_t cursor){
                    Ids ids;
                    for(int i=std::max(0,rows.first);i<rows.end;++i){
                        size_t index=size_t(i)+(tray&&size_t(i)>=cursor);
                        if(index>=q.size())break;
                        ids.push_back(q[index].key);
                    }
                    return ids;
                };
                rows.reflow(slice(*old,playback.cursor),slice(*m.order,m.cursor));
            };
            if(dest.page==Page::Queue)animate(pageRows,false);
            if(upNext.open)animate(trayRows,true);
        }
        // Reflow only needs the visible old rows. Move its last reference
        // after use, even when a long order contained just one unique ID.
        if(retired){
            retired->order=std::move(old);
            sortWorker.enqueue([retired=std::move(retired)]{});
        }
        if(reorder.from>=0)cancelGesture();
        libraryDirty=true;
    }
    auto songNow=m.current();
    if(!std::ranges::equal(radioChips,m.filters,[](const auto& a,const auto& b){
        return a.label==b.label&&a.selected==b.selected;
    })){
        radioChips.clear();
        for(auto& f:m.filters)radioChips.push_back({f.label,{},f.selected});
        upNext.filters.reset();request();
    }
    bool modesChanged=playback.repeat!=m.repeat||playback.shuffled!=m.shuffled;
    playback.cursor=songNow?m.cursor:0;
    auto manual=songNow&&m.queued?std::min(playback.queue.size(),playback.cursor+1+*m.queued):0;
    if(playback.manualEnd!=manual){playback.manualEnd=manual;request();}
    playback.repeat=m.repeat;playback.shuffled=m.shuffled;
    unsigned key=songNow?songNow->key:0;
    bool switchedTrack=first||key!=t.currentKey||(songNow&&current!=playback.queue[playback.cursor]);
    // Identical titles may occur more than once. Ask the host for artwork
    // using the playing occurrence, not an earlier copy in the same window.
    if(songNow&&(changedOrder||switchedTrack))t.keys[playback.queue[playback.cursor]]=key;
    if(switchedTrack){
        if(pulse.active())leavePulse(false);
        t.currentKey=key;
        previousCover=current;trackDirection=1;
        leaveMix();
        current=songNow?playback.queue[playback.cursor]:0;
        mixState={current,++mixToken};mixUndo.reset();
        lyricClock={};upNext.recenter=true;scrub=-1;
        nowArt.jump(0);nowArt.to(1);island.dirty=true;
        if(!current){
            if(coverLyrics)toggleCoverLyrics();
            expanded=false;upNext.open=false;upNext.lift.jump(0);
        }
        readLines();
        if(current&&seeds.contains(current)&&dynamic)updateTheme();
        t.soundUntil=0;t.sendFx=t.sendRemix=false;
    }
    bool wasPlaying=playing;
    double priorPosition=position,priorLength=length;
    playing=m.playing&&current;
    length=m.duration>0?m.duration:songNow?songNow->duration:0;
    position=m.position;
    if((t.soundUntil<=now()||!state.can(lan::EditSound))&&roomSound()!=m.sound)
        applyRoomSound(m.sound,true,true);
    bool resync=length!=priorLength||(!playing&&position!=priorPosition)||std::abs(position-priorPosition)>.9;
    if(switchedTrack||playing!=wasPlaying||mediaRate!=m.rate||resync)mediaUpdate();
    if(changedOrder||switchedTrack||playing!=wasPlaying||modesChanged||resync||(playing&&reduce))request();
}
void App::removeLocalInRoom(Id id){
    // Removing a personal favourite must not remove a shared occurrence.
    // Only update the queue that will resume after Leave room.
    auto& local=*together.saved;
    auto& order=local.playback;
    order.eraseTrack(id);
    if(local.current==id){
        local.current=order.queue.empty()?0:order.queue[order.cursor];
        local.length=song(local.current)?song(local.current)->duration:0;
        local.position=0;local.playing=false;
        local.mix=initialMix(local.current);local.undo.reset();
    }
}
void App::findRoomRecording(Id id,View prompt){
    auto track=song(id);
    if(!track)return;
    auto term=trim(track->title+L" "+track->artist);
    if(modal)hide();
    if(upNext.open)toggleUpNext(false);
    expanded=false;
    if(coverLyrics)toggleCoverLyrics();
    if(immersive)fullscreen(false);
    auto page=std::make_shared<CatalogPage>();
    page->query={yt::Page::Search,term};page->query.filter=yt::Filter::Songs;
    query=island.submitted=term;island.dirty=true;
    open({Page::Search,Tab::Songs,term,{},false,std::move(page)});
    showToast(Str(prompt));
}
void App::restoreLocalPlayer(){
    auto& t=together;
    if(!t.saved)return;
    auto saved=std::move(*t.saved);
    cancelMixDrag();leaveMix();t.saved.reset();
    auto version=playback.orderVersion;
    playback=std::move(saved.playback);
    playback.orderVersion=version+1;
    radio=std::move(saved.radio);radioChips=std::move(saved.chips);filterSeed=saved.seed;automaticQueue=saved.automatic;
    current=saved.current;position=saved.position;length=saved.length;
    mixState=saved.mix;mixUndo=saved.undo;fx=saved.fx;studioGlobal=saved.studioGlobal;studioUndo=saved.studioUndo;
    if(t.receiving)sortWorker.enqueue([retired=std::move(t.receiving)]{});
    if(t.keys.size()>=backgroundOrder){
        auto keys=std::make_shared<decltype(t.keys)>(std::move(t.keys));
        sortWorker.enqueue([keys]{});
    }
    t.keys.clear();
    // Only visited songs have artwork, drafts or bookmarks. Inspect the
    // smaller side instead of looking up every row in all four caches.
    auto clearRemote=[&](auto& cache){
        if(cache.size()<t.temporary.size())
            std::erase_if(cache,[&](const auto& item){return t.temporary.contains(item.first);});
        else for(auto& [id,track]:t.temporary)cache.erase(id);
    };
    clearRemote(seeds);clearRemote(drafts);marks.forgetTemporary(t.temporary);
    constexpr Id full=0x8000000000000000ull;
    if(noArt.size()<t.temporary.size())
        std::erase_if(noArt,[&](Id id){return t.temporary.contains(id&~full);});
    else for(auto& [id,track]:t.temporary){noArt.erase(id);noArt.erase(id|full);}
    if(!t.temporary.empty())++trackRevision;
    if(t.temporary.size()>=backgroundOrder)
        sortWorker.enqueue([retired=std::move(t.temporary)]{});
    t.temporary.clear();pruneMusic();
    previousCover=0;playing=readyToPlay=recordPlay=false;
    libraryDirty=true;upNext.recenter=true;lyricClock={};scrub=-1;
    if(closing)return;
    audio->update(fx);
    if(saved.playing&&active()){
        playing=readyToPlay=true;
        audio->load(playSource(*active()),nextSong(),position,true);
    }
    if(!current){expanded=false;upNext.open=false;upNext.lift.jump(0);}
    readLines();nowArt.jump(0);nowArt.to(1);updateTheme();mediaUpdate();
    pageRows={};trayRows={};request();
}
bool App::sendRoomEdit(lan::Change kind,size_t index,size_t target,double at){
    auto& t=together;
    if(!t.guest()||!t.room)return false;
    auto& m=t.status.music;
    auto key=[&](size_t i){return m.order&&i<m.order->size()?(*m.order)[i].key:0u;};
    auto item=key(index==SIZE_MAX?playback.cursor:index);
    if(index!=SIZE_MAX&&!item)return false;
    auto sound=roomSound();
    sound.compare=t.localCompare;
    if(!t.room->edit({kind,item,key(target),at,sound})){
        roomNotice(L"Ask the host for permission");return false;
    }
    return true;
}
bool App::changeRoomQueue(size_t from,size_t to){
    if(together.guest())return sendRoomEdit(lan::Change::Move,from,to);
    int cursor=int(playback.cursor);
    if(!playback.move(from,to))return false;
    queueEdit(int(from),int(to),cursor);
    saveQueue(tuning<0,OrderChange::Reorder);request();return true;
}
void App::removeQueued(size_t i){
    if(i>=playback.queue.size())return;
    if(together.guest()){sendRoomEdit(lan::Change::Remove,i);return;}
    int cursor=int(playback.cursor);
    auto removed=playback.erase(i);
    queueEdit(int(i),-1,cursor);
    if(playback.queue.empty()){
        cancelRecovery();leaveMix();audio->stop();current=0;position=length=0;
        playing=readyToPlay=false;setLyrics({});mediaUpdate();
    }else if(removed)moveTo(playback.cursor,0,playing);
    saveQueue();request();
}
void App::clearQueued(){
    if(!current)return;
    if(together.guest()){sendRoomEdit(lan::Change::Clear);return;}
    cancelMusicBatch(true);
    auto& t=together;
    if(t.hosting&&playback.cursor<t.ledger.rows.size()){
        auto keep=t.ledger.rows[playback.cursor];
        t.ledger.rows={keep};
        roomActivity(roomActor()+L" cleared the queue");
    }
    playback.queue={current};playback.cursor=playback.manualEnd=0;playback.edited();
    saveQueue();request();
}
void App::processRoomEdit(const lan::Edit& e){
    using C=lan::Change;
    auto& t=together;
    auto person=t.status.member(e.member);
    if(!person||!(person->access&lan::required(e.kind)))return;
    auto from=t.ledger.find(e.key),to=t.ledger.find(e.target);
    auto activeKey=playback.cursor<t.ledger.rows.size()?t.ledger.rows[playback.cursor].key:0;
    // Edits target occurrence IDs. A late slider or skip must never
    // apply to another track after the host has advanced the queue.
    if(e.kind!=C::Move&&e.kind!=C::Remove&&e.kind!=C::Jump&&activeKey!=e.key)return;
    t.actor=person->name;
    switch(e.kind){
    case C::Move:if(from&&to)changeRoomQueue(*from,*to);break;
    case C::Remove:if(from&&(*from!=playback.cursor||(person->access&lan::SkipSongs)))removeQueued(*from);break;
    case C::Jump:
        if(from)if(auto entry=song(playback.queue[*from])){
            auto startAt=entry->duration>0?std::min(e.position,std::max(0.,entry->duration-.02)):e.position;
            moveTo(*from,startAt);roomActivity(t.actor+L" played "+describe(*entry).title);
        }
        break;
    case C::Clear:clearQueued();break;
    case C::Shuffle:action(A::Shuffle);break;
    case C::Repeat:action(A::Repeat);break;
    case C::Seek:seek(e.position);break;
    case C::Radio:
        if(e.position==0)offerRadio();
        else if(e.position<=double(radioChips.size())&&e.position==std::floor(e.position))
            extendRadio(int(e.position)-1);
        break;
    case C::Equalizer:applyRoomSound(e.sound,true,false);break;
    case C::Remix:{
        auto sound=e.sound;
        if(t.localCompare||(t.compareOwner&&t.compareOwner!=e.member))sound.compare=mixState.compare;
        else t.compareOwner=sound.compare?e.member:0;
        applyRoomSound(sound,false,true);break;
    }
    }
    t.actor.clear();
}

bool App::requestRoomArt(Id id,bool full){
    auto& t=together;
    if(!t.guest()||!t.room)return false;
    auto it=t.keys.find(id);
    if(it==t.keys.end())return false;
    auto key=it->second|(full?lan::fullArt:0);
    auto image=id|(full?0x8000000000000000ull:0);
    // An earlier Now playing render may have cached a smaller rendition.
    // Leave it on screen until the host supplies a higher resolution cover.
    auto need=full?2048:128;
    if(canvas.imageSize(image)<need&&!pending.contains(image)&&!noArt.contains(image)&&
       !t.downloading.contains(key)&&t.downloading.size()<40){
        t.downloading.emplace(key,id);t.room->want(key);
    }
    return true;
}
void App::roomArtwork(){
    auto& t=together;
    if(!t.room)return;
    auto epoch=t.session;
    if(t.hosting){
        // Guests ask only for art currently visible on their screens.
        // Decode, resize and encode off both the network and render threads.
        for(auto key:t.room->takeWanted()){
            auto index=t.ledger.find(key&~lan::fullArt);
            auto src=index?song(t.ledger.rows[*index].track):nullptr;
            if(!src||src->path.empty()){t.room->supply(key,{});continue;}
            bool full=key&lan::fullArt;
            auto token=t.artRequest.get_token();
            artworkWorkers[src->id%artworkWorkers.size()].enqueue([this,track=*src,epoch,key,full,token]{
                if(token.stop_requested())return;
                auto load=[&](int edge){
                    return track.music()?fetchSharedArtwork(track.links().image,edge,token,[&](View url){return provider->sharedArtwork(url,token);}):
                                          artwork(track,edge);
                };
                auto pixels=load(full?2048:192);
                auto bytes=roomJpeg(pixels,full);
                if(full&&(bytes.empty()||bytes.size()>lan::maxCoverBytes)&&pixels.width>1280)
                    bytes=roomJpeg(load(1280),true);
                if(token.stop_requested())return;
                post([this,epoch,key,data=std::make_shared<const std::string>(std::move(bytes))]{
                    if(together.room&&together.hosting&&together.session==epoch)together.room->supply(key,data);
                });
            },full);
        }
        return;
    }
    if(!t.guest())return;
    if(current){
        requestRoomArt(current,true);
        // Once the current image and visible rows are ready, warm only the
        // next sleeve. The room cache holds at most two full-size covers.
        if(t.downloading.empty()&&canvas.imageSize(current|0x8000000000000000ull)&&
           t.status.music.remaining()&&playing){
            auto next=t.status.music.next(0);
            if(next<playback.queue.size()&&playback.queue[next]!=current)
                requestRoomArt(playback.queue[next],true);
        }
    }
    for(auto it=t.downloading.begin();it!=t.downloading.end();){
        auto [key,id]=*it;
        auto found=t.keys.find(id);
        if(found==t.keys.end()||found->second!=(key&~lan::fullArt)){it=t.downloading.erase(it);continue;}
        ++it;
        if(t.decoding.contains(key))continue;
        auto data=t.room->picture(key);
        if(!data){t.room->want(key);continue;}
        t.decoding.insert(key);
        bool full=key&lan::fullArt;
        artworkWorkers[id%artworkWorkers.size()].enqueue([this,id,key,full,epoch,data,token=t.artRequest.get_token()]{
            if(token.stop_requested())return;
            int size=full?2048:192;
            auto pixels=decodeArtwork(*data,size);
            post([this,id,key,epoch,size,full,data,p=std::move(pixels)]()mutable{
                auto& t=together;
                if(t.session!=epoch)return;
                t.decoding.erase(key);t.downloading.erase(key);
                auto found=t.keys.find(id);
                if(!t.guest()||found==t.keys.end()||found->second!=(key&~lan::fullArt))return;
                auto image=id|(full?0x8000000000000000ull:0);
                if(!p.width){
                    if(canvas.imageSize(image))noArt.insert(image);
                    else if(auto track=song(id);track&&track->music())queueMusicCover(id,track->links().image,size,full);
                    else noArt.insert(image);
                    request();
                    return;
                }
                if(id==current&&mediaArtId==id&&!full&&!cfg.hidden){
                    mediaCover=data;mediaUpdate();
                }
                uploadArt(image,p,size);seeds[id]=p.seed;
                if(id==current&&dynamic&&seed!=p.seed)updateTheme();
                request();
            });
        },full);
    }
}
}
