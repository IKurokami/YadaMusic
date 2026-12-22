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
    t.published.reset();
    auto name=song(id)?describe(*song(id)).title:L"a song";
    if(to<0)roomActivity(actor+L" removed "+name);
    else if(from<0)roomActivity(actor+L" added "+name+std::format(L" · #{}",to+1));
    else roomActivity(actor+L" moved "+name+std::format(L" · #{} → #{}",from+1,to+1));
}
lan::Sound App::roomSound()const{
    auto& c=mixState.choice;
    return {fx,preset,c.params,c.enabled,mixState.compare};
}
lan::Music App::roomMusic(){
    auto& t=together;
    lan::Music m;
    m.shared=t.shared;m.activity=t.activity;
    m.shuffled=playback.shuffled;m.repeat=playback.repeat;m.sound=roomSound();
    if(t.hosting)for(auto& chip:radioChips){
        if(m.filters.size()==24)break;
        m.filters.push_back({chip.label,chip.selected});
    }
    if(t.ledger.sync(playback.queue,roomActor()))t.published.reset();
    if(!active()||playback.cursor>=playback.queue.size())return m;
    // Build immutable metadata once per edit. The playback clock and
    // the mixer can then publish without copying a large playlist.
    if(!t.published){
        auto list=std::make_shared<lan::Queue>();
        list->reserve(playback.queue.size());
        for(auto& row:t.ledger.rows){
            auto track=song(row.track);
            auto s=track?describe(*track):lan::Song{L"Unavailable"};
            s.key=row.key;s.addedBy=row.addedBy;s.editedBy=row.editedBy;
            list->push_back(std::move(s));
        }
        t.published=std::move(list);
    }
    m.order=t.published;m.cursor=unsigned(playback.cursor);
    m.playing=playing;m.duration=length>0?length:active()->duration;
    m.position=playing&&audio->current==current?audio->position.load():position;
    m.rate=playing?audio->playbackRate.load():resolveSpeed(fx.speed,mixState).ratio();
    if(t.hosting&&pulse.active()){
        m.playing=pulse.phase==Phase::Running;
        m.position=std::max(0.,pulse.timeline.position());
        if(m.playing)m.rate=audio->playbackRate.load();
    }
    return m;
}

void App::applyRoomSound(const lan::Sound& s,bool equalizer,bool remix){
    if(equalizer){
        fx=s.fx;preset=s.preset;
        if(!together.guest())applyFx();
    }
    if(remix){
        auto& c=mixState.choice;
        if(c.params!=s.remix||c.enabled!=s.enabled){
            mixUndo=c;c={s.remix,s.enabled,true};
        }
        mixState.compare=s.compare;
        if(!s.compare&&together.localCompare){
            together.localCompare=false;
            if(GetCapture()==hwnd)ReleaseCapture();
        }
        if(!together.guest())publishMix();
    }
    request();
}

void App::followRoom(const lan::Status& state){
    auto& t=together;
    const auto& m=state.music;
    bool first=!t.saved;
    if(first){
        releasePrime();cancelRecovery();
        if(playing&&audio->current==current)position=audio->position;
        cancelMixDrag();
        mixState.compare=false;t.localCompare=false;
        t.saved.emplace(Together::Suspended{std::move(playback),current,position,length,playing,mixState,mixUndo,fx,preset,
                                          std::move(radio),std::move(radioChips),automaticQueue,fetchingChips?0:filterSeed});
        cancelRadio();
        playback={};playback.lookup=[this](Id id){return song(id);};
        audio->stop();recordPlay=readyToPlay=playPending=false;
        playing=false;current=0;mixState={};mixUndo.reset();
        playbackProblem.clear();scrub=-1;
        t.published.reset();
    }
    bool changedOrder=first||t.published!=m.order;
    if(changedOrder){
        auto old=t.published;
        t.published=m.order;
        t.keys.clear();
        playback.queue.clear();
        if(m.order)for(auto& entry:*m.order){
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
                while(song(id)&&!t.temporary.contains(id))id=stableId(std::format(L"room-track:{}",id));
                if(!song(id)){
                    Track track{id,{},entry.title,entry.artist};
                    track.format=L"Listen together";track.duration=entry.duration;
                    track.prepare();tracks.emplace(id,std::move(track));t.temporary.insert(id);
                }
            }
            playback.queue.push_back(id);
            t.keys.try_emplace(id,entry.key);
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
    playback.repeat=m.repeat;playback.shuffled=m.shuffled;
    unsigned key=songNow?songNow->key:0;
    bool switchedTrack=first||key!=t.currentKey||(songNow&&current!=playback.queue[playback.cursor]);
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
    auto index=std::min(order.cursor,order.queue.size());
    index-=std::count(order.queue.begin(),order.queue.begin()+index,id);
    std::erase(order.queue,id);std::erase(order.original,id);
    order.cursor=order.queue.empty()?0:std::min(index,order.queue.size()-1);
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
    playback=std::move(saved.playback);
    radio=std::move(saved.radio);radioChips=std::move(saved.chips);filterSeed=saved.seed;automaticQueue=saved.automatic;
    current=saved.current;position=saved.position;length=saved.length;
    mixState=saved.mix;mixUndo=saved.undo;fx=saved.fx;preset=saved.preset;
    t.keys.clear();
    for(auto id:t.temporary){
        tracks.erase(id);seeds.erase(id);drafts.erase(id);marks.erase(id);
        noArt.erase(id);noArt.erase(id|0x8000000000000000ull);
    }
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
    saveQueue(tuning<0);libraryDirty=true;request();return true;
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
    libraryDirty=true;saveQueue();request();
}
void App::clearQueued(){
    if(!current)return;
    if(together.guest()){sendRoomEdit(lan::Change::Clear);return;}
    auto& t=together;
    if(t.hosting&&playback.cursor<t.ledger.rows.size()){
        auto keep=t.ledger.rows[playback.cursor];
        t.ledger.rows={keep};t.published.reset();
        roomActivity(roomActor()+L" cleared the queue");
    }
    playback.queue={current};playback.cursor=0;playback.edited();
    libraryDirty=true;saveQueue();request();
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
                    return track.music()?fetchArtwork(track.image,edge,token,[&](View url){return provider->artwork(url,token);}):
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
            post([this,id,key,epoch,size,full,p=std::move(pixels)]{
                auto& t=together;
                if(t.session!=epoch)return;
                t.decoding.erase(key);t.downloading.erase(key);
                auto found=t.keys.find(id);
                if(!t.guest()||found==t.keys.end()||found->second!=(key&~lan::fullArt))return;
                auto image=id|(full?0x8000000000000000ull:0);
                if(!p.width){
                    if(canvas.imageSize(image))noArt.insert(image);
                    else if(auto track=song(id);track&&track->music())queueMusicCover(id,track->image,size,full);
                    else noArt.insert(image);
                    request();
                    return;
                }
                uploadArt(image,p,size);seeds[id]=p.seed;
                if(id==current&&dynamic&&seed!=p.seed)updateTheme();
                request();
            });
        },full);
    }
}
}
