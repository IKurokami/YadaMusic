// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"

namespace pm {
namespace {
bool copyInvite(HWND window,const Str& invite){
    auto bytes=(invite.size()+1)*sizeof(wchar_t);
    auto data=GlobalAlloc(GMEM_MOVEABLE,bytes);
    if(!data)return false;
    auto memory=GlobalLock(data);
    if(!memory){GlobalFree(data);return false;}
    std::memcpy(memory,invite.c_str(),bytes);GlobalUnlock(data);
    if(!OpenClipboard(window)){GlobalFree(data);return false;}
    bool ok=EmptyClipboard()&&SetClipboardData(CF_UNICODETEXT,data);
    CloseClipboard();
    if(!ok)GlobalFree(data);
    return ok;
}

}
void App::scanRooms(bool refresh){
    auto& t=together;
    t.discovery.reset();t.nearby.clear();t.nearbyPage=0;
    if(t.room)return;
    // Adapter enumeration can block on VPN drivers. It must not occupy
    // the UI thread between the click and the first frame of the reveal.
    unsigned epoch=++t.scanEpoch;
    t.scanning=true;
    auto adapters=refresh?std::vector<lan::Network>{}:t.networks;
    auto adapter=t.network;
    pictures.enqueueInteractive([this,epoch,refresh,adapter,localOnly=cfg.hidden,adapters=std::move(adapters)]()mutable{
        if(refresh)adapters=lan::networks(localOnly);
        std::shared_ptr<lan::Discovery> scanner;
        if(size_t(adapter)<adapters.size())scanner=std::make_shared<lan::Discovery>(adapters[adapter]);
        post([this,epoch,adapters=std::move(adapters),scanner=std::move(scanner)]()mutable{
            auto& t=together;
            if(epoch!=t.scanEpoch||t.room||dialog()!=Dialog::Together)return;
            t.networks=std::move(adapters);
            t.discovery=std::move(scanner);
            t.discoveryAvailable=t.discovery&&t.discovery->available();
            t.scanning=false;
            request();
        });
    },true);
}
void App::roomVisuals(){
    auto& t=together;
    auto& m=t.status.music;
    auto track=m.current();
    auto song=track?*track:lan::Song{};
    if(song.key!=t.lastSong.key||song.title!=t.lastSong.title||song.artist!=t.lastSong.artist){
        t.priorSong=std::exchange(t.lastSong,song);t.priorCover=t.rendered;
        t.rendered=current;
        t.arrival.jump(t.priorSong.title.empty()?1:0);t.arrival.to(1);
        t.sleeve.jump(0);t.sleeve.to(1);
        t.queueSlide.jump(0);t.queueSlide.to(1);
        if(t.panel==Together::Panel::Queue)menuScroll().to(0);
    }
    if(current&&!canvas.imageSize(current|0x8000000000000000ull))
        queueCover(current,artworkSize(std::max(canvas.w(),canvas.h())*scale,true),true);
    auto seedHere=seeds.contains(current)?seeds[current]:seed;
    if(!t.paletteReady||t.paletteSeed!=seedHere||t.paletteDark!=dark){
        auto next=Theme::make(seedHere,dark);
        t.before=t.paletteReady?t.before.blend(t.palette,t.color.unit()):next;
        t.palette=next;t.paletteReady=true;t.paletteSeed=seedHere;t.paletteDark=dark;
        t.color.jump(0);t.color.to(1);
    }
    if(t.panel==Together::Panel::Queue){
        Ids keys;
        // Animate only the visible slice, including duplicate songs.
        int first=std::max(0,t.rows.first);
        int end=std::min(int(m.remaining()),std::max(t.rows.end,first+12));
        for(int i=first;i<end;++i)keys.push_back((*m.order)[m.next(i)].key);
        if(!reduce&&t.firstRow==first&&t.visibleKeys!=keys){
            t.rows.reflow(t.visibleKeys,keys);
            // Draw the incoming lead row last, above the songs it passes.
            if(first==0&&!keys.empty()&&!t.visibleKeys.empty()&&keys.front()!=t.visibleKeys.front()){
                t.rows.raised=0;t.rows.emphasis.jump(1);t.rows.emphasis.to(0);
            }
        }
        t.visibleKeys=std::move(keys);t.firstRow=first;
    }
    const bool countChanged=t.status.people.size()!=t.lastPeopleCount;
    if(countChanged&&t.status.live&&t.lastPeopleCount>0){
        t.countPulse.jump(0);t.countPulse.to(1);
    }
    t.lastPeopleCount=t.status.people.size();
    if(t.hosting&&!t.status.knocks.empty()){
        t.lastKnock=t.status.knocks.front();
        t.knockReveal.to(1);
    }else t.knockReveal.to(0);
    t.livePill.to(t.status.live?1:0);
    for(auto& row:t.presence)row.appear.to(0);
    for(size_t i=0;i<t.status.people.size();++i){
        const auto& person=t.status.people[i];
        auto found=std::ranges::find_if(t.presence,[&](auto& row){return row.person.id==person.id;});
        if(found==t.presence.end()){
            bool fromKnock=t.admittedId!=0&&person.id==t.admittedId;
            if(fromKnock)t.admittedId=0;
            t.presence.push_back({person,double(i),0,fromKnock,fromKnock?t.knockOrigin.y:0.f});
            found=t.presence.end()-1;
            t.badge.jump(0);t.badge.to(1);
        }else if(found->person.shape!=person.shape||found->person.photo!=person.photo)found->appear.jump(.42);
        found->person=person;found->appear.to(1);found->slot.to(double(i));
    }
    if(t.selected&&!t.status.member(t.selected))t.selected=0;
    if(t.panel==Together::Panel::Picker&&t.guest()&&!t.status.can(lan::RequestSongs))
        roomPage(Together::Panel::Requests);
}

void App::roomCommand(lan::Command command){
    if(together.guest()){
        auto permission=command==lan::Command::Play||command==lan::Command::Pause?lan::PlayPause:lan::SkipSongs;
        if(together.status.can(permission))together.room->send(command);
        else roomNotice(L"Ask the host for playback controls");
        return;
    }
    if(pulse.active()||!current)return;
    switch(command){
    case lan::Command::Play:if(!playing)play();break;
    case lan::Command::Pause:if(playing)play();break;
    case lan::Command::Previous:skip(-1);break;
    case lan::Command::Next:skip(1);break;
    }
}
void App::leaveRoom(){
    auto& t=together;
    if(t.guest()&&pulse.active())leavePulse(false);
    ++t.session;
    if(t.hosting&&t.compareOwner&&mixState.compare){
        mixState.compare=false;publishMix();
    }
    t.compareOwner=0;t.localCompare=false;t.requestedFilters=0;
    t.lookup.request_stop();t.artRequest.request_stop();t.busy=false;t.term.clear();t.choices.clear();
    if(t.room)t.room->visualizer().active.store(false,std::memory_order_relaxed);
    t.room.reset();restoreLocalPlayer();
    t.spec={};t.specPeak={};t.bassEnv=t.midEnv=t.highEnv=t.energyEnv=0.f;
    t.panel=Together::Panel::Queue;t.requestDetail=t.selected=t.lastReceipt=t.currentKey=0;
    t.presence.clear();t.feedback.clear();t.priorCover=t.rendered=0;t.lastSong=t.priorSong={};
    t.paletteReady=false;
    t.status={};t.invite.clear();t.copied=0;t.hosting=t.upcoming=t.manual=t.avatarOpen=false;
    t.shared=true;t.peoplePage=0;t.published.reset();t.ledger={};t.activity.clear();
    t.decoding.clear();t.downloading.clear();t.sendFx=t.sendRemix=false;
    t.rows={};t.visibleKeys.clear();
    t.actionOrigin=t.lastStopRect.w>0?t.lastStopRect:Rect{};
    t.roomMorph=Together::Morph::Leave;
    t.admittedId=0;t.lastPeopleCount=0;
    t.knockReveal.jump(0);t.livePill.to(0);t.countPulse.jump(1);
    t.connection.jump(0);t.connection.to(1);
    if(dialog()!=Dialog::Together)KillTimer(hwnd,roomTimer);
    else{lostFocus();scanRooms();roomProfile();}
    request();
}
void App::roomTick(){
    auto& t=together;
    bool visibleRoom=dialog()==Dialog::Together;
    if(!t.room&&!visibleRoom){KillTimer(hwnd,roomTimer);return;}
    if(t.room){
        auto state=t.room->status();
        if(!state.error.empty()){
            auto error=std::move(state.error);
            leaveRoom();t.error=error;
            if(!visibleRoom)messageError(error);
        }else{
            bool arrived=state.live&&!t.status.live;
            if(arrived||t.status.people!=state.people||t.status.waiting!=state.waiting||t.status.knocks!=state.knocks){
                if(t.status.knocks.size()<state.knocks.size()&&!visibleRoom)
                    showToast(state.knocks.back().name+L" wants to join · Ctrl + T");
                if(arrived){
                    if(t.roomMorph!=Together::Morph::Create&&t.lastBeaconRect.w>0)
                        t.actionOrigin=t.lastBeaconRect;
                    t.roomMorph=Together::Morph::Live;
                    t.connection.jump(0);t.connection.to(1);
                    t.livePill.jump(0);t.livePill.to(1);
                }
                request();
            }
            if(t.status.requests!=state.requests){
                t.badge.jump(0);t.badge.to(1);
                if(t.hosting&&!visibleRoom&&t.status.requests.size()<state.requests.size()&&!state.requests.back().direct)
                    showToast(L"New song request · Ctrl + T");
                if(t.requestDetail&&std::ranges::find(state.requests,t.requestDetail,&lan::Suggestion::id)==state.requests.end()){
                    t.requestDetail=0;t.tab.jump(0);t.tab.to(1);t.rows={};t.visibleKeys.clear();
                }
                request();
            }
            if(!t.hosting&&state.receipt!=t.lastReceipt){
                t.lastReceipt=state.receipt;
                static constexpr View messages[]{L"Sent to the room",L"Added to queue",L"Request declined",
                    L"Already requested",L"Please try again shortly",L"Permission required",L"The queue has changed"};
                roomNotice(Str(messages[unsigned(state.response)]));
            }
            t.status=std::move(state);
            if(t.hosting){
                if(!pulse.active()){
                    if(t.compareOwner){
                        auto owner=t.status.member(t.compareOwner);
                        if(!owner||!(owner->access&lan::EditSound)){
                            t.compareOwner=0;mixState.compare=false;publishMix();
                        }
                    }
                    if(t.ledger.sync(playback.queue,roomActor()))t.published.reset();
                    for(auto c:t.room->takeCommands())roomCommand(c);
                    for(auto& edit:t.room->takeEdits())processRoomEdit(edit);
                    for(auto& group:t.room->takeCollections())queueCollection(group);
                    for(auto& r:t.status.requests)if(r.direct)queueRequest(r);
                }
                t.status.music=roomMusic();
                t.room->publish(t.status.music);
            }else if(t.status.live){
                followRoom(t.status);
                if(t.sendFx){sendRoomEdit(lan::Change::Equalizer);t.sendFx=false;}
                if(t.sendRemix){sendRoomEdit(lan::Change::Remix);t.sendRemix=false;}
            }
            if(arrived&&(t.photo||t.shape)){
                auto me=t.status.member(t.status.me);
                if(!me||me->shape!=t.shape||bool(me->photo)!=bool(t.photo))t.room->profile(t.photo,t.shape);
            }
            roomArtwork();
        }
    }
    if(visibleRoom){
        if(t.searchAt>0&&now()>=t.searchAt&&!editor.composing()){
            t.searchAt=0;
            if(t.room&&t.panel==Together::Panel::Picker&&typing&&editIndex==2)roomLookup(Together::Search,true);
        }
        if(!t.room){
            if(t.discovery){
                auto nearby=t.discovery->poll();
                if(t.nearby!=nearby){
                    if(t.nearby.size()!=nearby.size()){t.nearbyMotion.jump(0);t.nearbyMotion.to(1);}
                    t.nearby=std::move(nearby);request();
                }
            }
            t.status.music=roomMusic();
        }
        roomVisuals();
        if(!IsIconic(hwnd)&&now()-t.lastFrame>.145){request();t.lastFrame=now();}
    }
}
void App::roomDestination(Page page){
    hide();
    if(immersive)fullscreen(false);
    if(coverLyrics)toggleCoverLyrics();
    if(upNext.open)toggleUpNext(false);
    expanded=false;
    if(page==Page::Library&&all.empty())show(Dialog::Add);
    else{
        go(page);
        if(page==Page::Queue){
            scroll.bounds(double(playback.queue.size())*68,mainRect.h,reduce);
            scroll.jump(std::max(0.,double(playback.cursor)*68-70));
        }
    }
}
void App::roomAction(Action a){
    using T=Together;
    auto& t=together;
    if(a.arg==T::Open){
        if(dialog()==Dialog::Together){back();return;}
        if(modal||pulse.active())return;
        bool opening=!roomInFlight();
        // A quick Ctrl+T during dismissal reverses the clip over the same
        // panel. Changing the tab here would cause a pop on the last frame.
        if(opening){
            if(!t.room){
                t.error.clear();t.invite.clear();t.networkPage=t.network=0;
                roomProfile();
            }
            t.upcoming=t.manual=t.avatarOpen=false;t.avatar.jump(0);
            t.panel=T::Panel::Queue;t.selected=t.requestDetail=0;t.choices.clear();t.term.clear();t.searchAt=0;
            t.presence.clear();t.feedback.clear();t.visibleKeys.clear();t.rows={};t.prepared=0;
        }
        if(!t.room)scanRooms(opening||t.networks.empty());
        show(Dialog::Together);
        SetTimer(hwnd,roomTimer,60,nullptr);roomTick();
        // Reveal the final artwork and people through the clip. Subsequent
        // track changes and arrivals still run their own shape animations.
        if(opening){
            t.sleeve.jump(1);t.arrival.jump(1);t.queueSlide.jump(1);t.connection.jump(1);
            t.tab.jump(1);t.detail.jump(1);t.badge.jump(1);t.color.jump(1);
            t.playShape.jump(t.status.music.playing);
            t.roomMorph=T::Morph::None;t.admittedId=0;
            t.lastPeopleCount=t.status.people.size();
            t.knockReveal.jump(t.hosting&&!t.status.knocks.empty()?1:0);
            t.livePill.jump(t.status.live?1:0);t.countPulse.jump(1);
            for(auto& row:t.presence){row.appear.jump(1);row.slot.jump(row.slot.goal);}
        }
        return;
    }
    if(dialog()!=Dialog::Together)return;
    t.error.clear();
    switch(a.arg){
    case T::Return:hide();return;
    case T::Avatar:
        lostFocus();t.avatarOpen=!t.avatarOpen;t.avatar.to(t.avatarOpen);focus=0;break;
    case T::Photo:pickRoomPhoto();break;
    case T::UseProfile:if(account.signedIn())roomProfile(true);break;
    case T::RemovePhoto:
        t.photo.reset();t.photoMode=2;++t.photoEpoch;t.choosingPhoto=false;saveRoomProfile(true);break;
    case T::Shape:
        if(unsigned(a.slot)<lan::shapeCount){
            t.priorShape=t.shape;t.shape=a.slot;t.shapeMotion.jump(0);t.shapeMotion.to(1);saveRoomProfile();
        }
        break;
    case T::Refresh:
        t.networkPage=t.network=0;scanRooms(true);break;
    case T::NetworksPage:t.networkPage=std::max(0,t.networkPage+a.slot);break;
    case T::NearbyPage:t.nearbyPage=std::max(0,t.nearbyPage+a.slot);break;
    case T::Choose:t.network=a.slot;scanRooms();break;
    case T::Manual:t.manual=!t.manual;lostFocus();break;
    case T::Visible:t.discoverable=!t.discoverable;break;
    case T::Create:case T::Join:case T::JoinNearby:{
        if(t.room||!loaded)return;
        bool host=a.arg==T::Create;
        if(host&&size_t(t.network)>=t.networks.size()){t.error=L"Connect to a LAN or VPN and refresh.";break;}
        if(a.arg==T::Join&&t.invite.empty()){t.error=L"Paste a room invite to join.";break;}
        std::optional<lan::Nearby> nearby;
        if(a.arg==T::JoinNearby){
            if(size_t(a.slot)>=t.nearby.size())return;
            nearby=t.nearby[a.slot];
        }
        t.name=trim(t.name).substr(0,24);
        lostFocus();saveRoomProfile();
        focus=pressed=0;keyboard=false;t.hosting=host;t.peoplePage=0;t.upcoming=false;
        t.roomMorph=host?T::Morph::Create:T::Morph::Join;
        t.actionOrigin=host?t.lastCreateRect:a.arg==T::JoinNearby?Rect{}:t.lastJoinRect;
        t.subtitleOrigin=t.lastSubtitleRect;
        t.lastBeaconRect={};
        t.connection.jump(0);t.connection.to(1);
        ++t.scanEpoch;t.scanning=false;t.discovery.reset();t.nearby.clear();
        ++t.session;t.artRequest=std::stop_source{};t.ledger={};t.published.reset();t.status={};
        menuScroll().jump(0);
        if(host)t.room=lan::Room::host(t.networks[t.network],t.name.empty()?L"Host":t.name,audio->broadcast,t.photo,t.shape,t.discoverable);
        else t.room=lan::Room::join(t.invite,t.name,muted||cfg.hidden?0:volume,cfg.hidden,nullptr,t.photo,t.shape,nearby);
        t.invite.clear();
        break;
    }
    case T::Copy:
        if(t.hosting&&t.status.live){
            if(copyInvite(hwnd,t.status.invite))t.copied=now()+2;
            else t.error=L"Clipboard busy. Try again.";
        }
        break;
    case T::Allow:case T::Decline:
        if(t.hosting){
            if(a.arg==T::Allow){t.admittedId=unsigned(a.slot);t.knockOrigin=t.lastKnockRect;}
            t.room->admit(a.slot,a.arg==T::Allow);
        }
        break;
    case T::Stop:leaveRoom();menuScroll().jump(0);break;
    case T::Share:if(t.hosting)t.shared=!t.shared;break;
    case T::Members:lostFocus();t.upcoming=false;t.detail.jump(0);t.detail.to(1);break;
    case T::Upcoming:roomPage(T::Panel::Queue);break;
    case T::History:roomPage(T::Panel::Activity);break;
    case T::PeoplePage:t.peoplePage=std::max(0,t.peoplePage+a.slot);break;
    case T::Previous:roomCommand(lan::Command::Previous);break;
    case T::Next:roomCommand(lan::Command::Next);break;
    case T::Toggle:roomCommand(t.status.music.playing?lan::Command::Pause:lan::Command::Play);break;
    case T::Jump:case T::PlayNext:case T::MoveDown:case T::Remove:{
        auto& m=t.status.music;
        if(!m.order)break;
        auto at=std::ranges::find(*m.order,unsigned(a.slot),&lan::Song::key);
        if(at==m.order->end())break;
        size_t i=at-m.order->begin();
        if(i>=playback.queue.size())break;
        if(a.arg==T::Jump){moveTo(i,0,true);menuScroll().jump(0);}
        else if(a.arg==T::Remove)removeQueued(i);
        else if(a.arg==T::PlayNext){
            if(auto next=playback.nextPosition(i))changeRoomQueue(i,*next);
        }else if(a.arg==T::MoveDown&&i+1<playback.queue.size())changeRoomQueue(i,i+1);
        break;
    }
    case T::Queue:roomDestination(Page::Queue);return;
    case T::Library:roomDestination(Page::Library);return;
    case T::Remix:roomDestination(Page::Remix);return;
    case T::Equalizer:roomDestination(Page::Equalizer);return;
    case T::Lyrics:
        hide();
        if(current&&!coverLyrics)action(A::Lyrics);
        return;
    case T::Catalog:hide();expanded=false;action(A::Search);return;
    default:requestAction(a);break;
    }
    roomTick();request();
}
}
