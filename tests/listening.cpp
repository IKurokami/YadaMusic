// SPDX-License-Identifier: GPL-3.0-only
#include "lan/network.h"
#include "audio/audio.h"
#include "slow_room_link.h"
#include <mfapi.h>
#include <cmath>
#include <iostream>
#include <thread>

// The JSON dependency in protocol.h is private to the listening library.
// Exercise the byte-oriented snapshot API without exposing it to this target.
namespace pm::lan::wire {
std::string change(const Edit&);
Edit readChange(std::string_view);
std::string snapshot(const Music&,const std::vector<Member>&,const std::vector<Suggestion>&,unsigned);
unsigned readSnapshot(Status&,std::string_view);
}

using namespace pm;
using namespace pm::lan;
#define REQUIRE(test) do{if(!(test))throw std::runtime_error(std::format("line {}: {}",__LINE__,#test));}while(false)

template<class F> bool eventually(F condition,double seconds=4){
    auto until=now()+seconds;
    do{
        if(condition())return true;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }while(now()<until);
    return false;
}

void networkRules(){
    Winsock ws;
    REQUIRE(ws.ready);
    for(const auto& net:networks())std::cout<<"Detected "<<utf8(net.name)<<" /"<<net.prefix<<"\n";
    Network wifi{Link::Lan,L"Wi-Fi",L"192.168.1.2",1,24};
    REQUIRE(wifi.accepts(L"192.168.1.30"));
    for(auto address:{L"192.168.1.255",L"192.168.1.0",L"192.168.2.6",L"1.1.1.1",L"26.1.2.3",L"100.71.2.3",L"example.org"})
        REQUIRE(!wifi.accepts(address));
    Network tail{Link::Tailscale,L"Tailscale",L"100.74.2.6",2,32};
    REQUIRE(tail.accepts(L"100.127.0.7")&&tail.accepts(L"100.64.2.2"));
    REQUIRE(!tail.accepts(L"100.128.1.2")&&!tail.accepts(L"100.100.100.100"));
    Network radmin{Link::Radmin,L"Radmin VPN",L"26.3.2.6",3,8};
    REQUIRE(radmin.accepts(L"26.235.22.18")&&!radmin.accepts(L"27.4.3.8")&&!radmin.accepts(L"192.168.1.6"));
    Invitation token{L"127.0.0.1",39012},parsed;
    token.key[3]=0xab;
    REQUIRE(parsed.parse(L"  "+token.format()+L"\r\n")&&parsed.format()==token.format());
    REQUIRE(!parsed.parse(token.format()+L"9")&&!parsed.parse(L"not an invite"));
    REQUIRE(!parsed.parse(L"example.org:1234#"+Str(64,L'0')));
    REQUIRE(!parsed.parse(L"127.0.0.1:65536#"+Str(64,L'0')));
    REQUIRE(!parsed.parse(L"127.0.0.1:80#"+Str(64,L'0')));
}

void audioPipe(){
    AudioPipe p;
    float data[1920]{},out[1920]{};
    for(int frame=0;frame<100;++frame){
        data[1919]=float(frame);
        REQUIRE(p.push(data,960));
        REQUIRE(p.available()==960&&p.read(out,960)==960&&out[1919]==frame);
    }
    REQUIRE(!p.push(data,20000));
    REQUIRE(p.push(data,960));
    p.clear();REQUIRE(p.available()==0);
}

void session(){
    AudioPipe source,a,b;
    auto local=networks(true).front();
    auto photo=std::make_shared<Portrait>();
    photo->fill(0x1337);
    auto host=Room::host(local,L"Hà Nội",source,photo);
    REQUIRE(eventually([&]{return host->status().live;}));
    auto state=host->status();
    REQUIRE(state.people.size()==1&&!source.active);
    REQUIRE(state.music.karaoke==Karaoke{}&&!host->nextSinger()&&!host->setVocalReduction(true));
    auto wrong=state.invite;
    wrong.back()=wrong.back()==L'1'?L'2':L'1';
    auto stranger=Room::join(wrong,L"Unknown",0,true,&a);
    REQUIRE(eventually([&]{return !stranger->status().error.empty();}));
    REQUIRE(host->status().people.size()==1&&!source.active);
    auto publicInvite=L"1.1.1.1"+state.invite.substr(state.invite.find(L':'));
    auto blocked=Room::join(publicInvite,L"Unknown",0,false,&a);
    REQUIRE(eventually([&]{return blocked->status().error.contains(L"LAN");}));
    Music music;
    music.order=std::make_shared<Queue>(Queue{
        {L"Đêm nay",L"YadaMusic",81.5,1,{},L"Hà Nội"},
        {L"Next up",L"YadaMusic",55,2,L"abc012345_9",L"Ngọc",L"Sam"},
        {L"Next up",L"YadaMusic",55,3,L"abc012345_9",L"Sam"}});
    music.playing=true;music.position=7.5;music.duration=81.5;
    music.sound.remix=presetParams(2);music.sound.enabled=true;music.sound.fx.studio.eq.bands[2]=5;
    music.activity={L"Sam moved Next up to #2"};
    music.filters={{L"All",true},{L"Similar",false},{L"Nhạc Việt",false}};
    host->publish(music);
    auto chosen=std::make_shared<Portrait>();chosen->fill(0xe459);
    auto first=Room::join(state.invite,L"  Ngọc  ",0,true,&a,chosen);
    REQUIRE(eventually([&]{return first->status().live;}));
    auto second=Room::join(state.invite,L"Sam",0,true,&b);
    REQUIRE(eventually([&]{return first->status().people.size()==3&&second->status().live&&source.active;}));
    REQUIRE(eventually([&]{
        auto people=second->status().people;
        return people.size()==3&&people[0].photo&&people[1].photo&&
               *people[0].photo==*photo&&*people[1].photo==*chosen&&!people[2].photo;
    }));
    auto initial=first->status().music;
    REQUIRE(initial.karaoke==Karaoke{}); // Ordinary snapshots omit the karaoke field.
    REQUIRE(initial.order&&*initial.order==*music.order&&initial.sound==music.sound&&initial.activity==music.activity);
    REQUIRE(initial.current()->title==L"Đêm nay"&&initial.remaining()==2);
    REQUIRE(initial.filters==music.filters);
    Queue album;
    for(int i=0;i<83;++i)
        album.push_back({std::format(L"Album track {}",i),L"Test",91,0,L"abc012345_9",L"Incorrect"});
    REQUIRE(!first->enqueue(album,Placement::Now)&&!first->enqueue({{L"Only text"}},Placement::End));
    REQUIRE(first->enqueue(album,Placement::Next));
    Collection collection;
    REQUIRE(eventually([&]{collection=host->pendingCollection();return bool(collection.songs);}));
    REQUIRE(collection.member==first->status().me&&collection.placement==Placement::Next&&
            collection.songs->size()==album.size()&&host->pendingCollection().songs==collection.songs);
    for(size_t i=0;i<album.size();++i){
        auto& song=collection.songs->at(i);
        REQUIRE(song.title==album[i].title&&song.video==album[i].video&&song.addedBy.empty()&&song.key==i+1);
    }
    REQUIRE(host->finishCollection(collection,true)==L"Ngọc");
    REQUIRE(!host->pendingCollection().songs&&!host->finishCollection(collection,true));
    CollectionBuilder invalid;
    REQUIRE(invalid.append(L"OK",L"Artist",75,L"abc012345_9"));
    REQUIRE(!invalid.append(L"Bad",L"Artist",75,L"invalid"));
    REQUIRE(!first->enqueuePrepared(std::move(invalid),Placement::Next));
    CollectionBuilder next;
    for(unsigned i=0;i<maxCollection;++i)REQUIRE(next.append(L" Album ",L"Artist",75,L"abc012345_9"));
    REQUIRE(second->enqueuePrepared(std::move(next),Placement::Next));
    REQUIRE(eventually([&]{collection=host->pendingCollection();return bool(collection.songs);}));
    REQUIRE(collection.songs->size()==maxCollection&&collection.songs->back().key==maxCollection&&
            collection.songs->front().title==L"Album");
    REQUIRE(host->setAccess(collection.member,RequestSongs));
    REQUIRE(host->setAccess(collection.member,defaultAccess));
    REQUIRE(!host->finishCollection(collection,true)&&!host->pendingCollection().songs);
    REQUIRE(eventually([&]{return second->status().response==Response::Denied;}));
    REQUIRE(first->edit({Change::Radio,1,0,2}));
    std::vector<Edit> filter;
    REQUIRE(eventually([&]{filter=host->takeEdits();return !filter.empty();}));
    REQUIRE(filter.size()==1&&filter.front().kind==Change::Radio&&filter.front().position==2);
    REQUIRE(second->status().music.order&&*second->status().music.order==*music.order);
    auto art=std::make_shared<std::string>(540813,'x');
    (*art)[445]='c';
    first->want(1|fullArt);first->want(2);
    auto thumbnail=std::make_shared<std::string>(37551,'y');
    REQUIRE(eventually([&]{
        for(auto id:host->takeWanted())host->supply(id,id&fullArt?art:thumbnail);
        auto full=first->picture(1|fullArt),thumbData=first->picture(2);
        return full&&thumbData&&*full==*art&&*thumbData==*thumbnail;
    }));
    music.duration+=.5;
    host->publish(music);
    REQUIRE(eventually([&]{return first->status().music.duration==music.duration;}));
    first->profile(photo,5);
    REQUIRE(eventually([&]{
        auto s=second->status();
        return s.people[1].shape==5&&s.people[1].photo&&*s.people[1].photo==*photo;
    }));
    first->profile({},3);
    REQUIRE(eventually([&]{auto p=second->status().people[1];return !p.photo&&p.shape==3;}));
    REQUIRE(first->status().people[1].name==L"Ngọc"&&second->status().me!=first->status().me);
    auto firstId=first->status().me,secondId=second->status().me;
    REQUIRE(first->status().can(RequestSongs)&&!first->status().can(PlayPause));
    REQUIRE(!second->setAccess(firstId,allAccess)&&!host->setAccess(1,0));
    REQUIRE(first->status().can(EditQueue)&&first->status().can(EditSound)&&first->status().can(AddSongs));
    REQUIRE(!first->edit({Change::Seek,1,0,40}));
    REQUIRE(first->edit({Change::Move,3,2}));
    Edit fx{Change::Equalizer,1};fx.sound.global=true;fx.sound.fx.studio=studioPreset(8);
    fx.sound.fx.studio.eq.bands[3]=-6;fx.sound.fx.studio.intensity=64;
    REQUIRE(first->edit(fx));
    std::vector<Edit> edits;
    REQUIRE(eventually([&]{
        for(auto& e:host->takeEdits())edits.push_back(e);
        return edits.size()==2;
    }));
    REQUIRE(edits[0].member==firstId&&edits[0].key==3&&edits[0].target==2&&edits[1].sound==fx.sound);
    REQUIRE(host->setAccess(firstId,RequestSongs));
    REQUIRE(eventually([&]{return !first->status().can(AddSongs);}));
    REQUIRE(!first->edit({Change::Remove,1})&&!first->edit(fx));
    REQUIRE(!first->enqueue(album,Placement::Next)&&!first->edit({Change::Radio,1}));
    REQUIRE(!first->suggest({L"Free text"},L""));
    REQUIRE(!first->suggest({L"C:\\private.mp3"},L"abc012345_9")&&!first->suggest({L"Test"},L"https://example.org"));
    REQUIRE(first->suggest({L"Đề xuất",L"Music",124},L"abc012345_9"));
    REQUIRE(eventually([&]{return host->status().requests.size()==1&&second->status().requests.size()==1;}));
    auto requested=host->status().requests.front();
    REQUIRE(requested.member==firstId&&!requested.direct&&requested.video==L"abc012345_9");
    REQUIRE(!second->withdraw(requested.id)&&!second->decide(requested.id,true));
    REQUIRE(second->vote(requested.id)&&!first->vote(requested.id));
    REQUIRE(eventually([&]{return first->status().requests.at(0).votes==std::vector<unsigned>{secondId};}));
    REQUIRE(second->vote(requested.id));
    REQUIRE(eventually([&]{return host->status().requests.at(0).votes.empty();}));
    REQUIRE(host->decide(requested.id,true)&&!host->decide(requested.id,true));
    REQUIRE(eventually([&]{return first->status().response==Response::Added&&first->status().requests.empty();}));
    REQUIRE(host->setAccess(firstId,PlayPause)&&host->setAccess(secondId,SkipSongs|RequestSongs|AddSongs));
    REQUIRE(eventually([&]{return first->status().can(PlayPause)&&second->status().can(AddSongs);}));
    REQUIRE(!first->status().can(SkipSongs)&&!second->status().can(PlayPause)&&!first->suggest({L"No"},L"abc012345_9"));
    REQUIRE(second->suggest({L"Approved",L"Album",30},L"abc012345_8"));
    REQUIRE(eventually([&]{
        auto s=host->status();return s.requests.size()==1&&s.requests.front().direct;
    }));
    REQUIRE(host->setAccess(secondId,RequestSongs|SkipSongs));
    REQUIRE(eventually([&]{
        auto s=second->status();return s.requests.size()==1&&!s.requests.front().direct;
    }));
    auto revoked=second->status().requests.front().id;
    REQUIRE(!host->decide(revoked,true,true));
    REQUIRE(second->withdraw(revoked));
    REQUIRE(eventually([&]{return host->status().requests.empty();}));
    first->send(Command::Next);second->send(Command::Play);
    first->send(Command::Play);second->send(Command::Previous);
    std::vector<Command> allowed;
    REQUIRE(eventually([&]{
        for(auto command:host->takeCommands())allowed.push_back(command);
        return allowed.size()>=2;
    }));
    REQUIRE(allowed.size()==2&&std::ranges::count(allowed,Command::Play)==1&&std::ranges::count(allowed,Command::Previous)==1);
    REQUIRE(host->setAccess(firstId,RequestSongs)&&host->setAccess(secondId,RequestSongs));
    REQUIRE(eventually([&]{return !first->status().can(PlayPause)&&!second->status().can(SkipSongs);}));
    Sleep(480);
    REQUIRE(first->suggest({L"Song"},L"abc012345_7",Placement::Next));
    REQUIRE(eventually([&]{return host->status().requests.size()==1;}));
    REQUIRE(host->decide(host->status().requests.front().id,false));
    REQUIRE(eventually([&]{return first->status().response==Response::Declined;}));
    first->send(Command::Next);
    music.shared=true;host->publish(music);
    REQUIRE(eventually([&]{return first->status().music.shared;}));
    REQUIRE(host->takeCommands().empty());
    first->send(Command::Pause);
    std::vector<Command> received;
    REQUIRE(eventually([&]{received=host->takeCommands();return !received.empty();}));
    REQUIRE(received.size()==1&&received.front()==Command::Pause);
    float tone[1920]{};
    for(int i=0;i<960;++i)tone[i*2]=tone[i*2+1]=.42f*std::sin(i*.06544985f);
    auto t=now();
    for(int i=0;i<4;++i)REQUIRE(source.push(tone,960));
    REQUIRE(eventually([&]{return a.available()>=3840&&b.available()>=3840;}));
    std::cout<<"Two clients received four stereo frames in "<<(now()-t)*1000<<" ms (loopback, no audio device)\n";
    float pcm[7680];
    REQUIRE(a.read(pcm,3840)==3840);
    double e=0;int cycles=0;
    bool negative=false;
    for(int i=0;i<3840;++i){
        e+=pcm[i*2]*pcm[i*2];
        if(pcm[2*i]<-.1f)negative=true;
        if(negative&&pcm[2*i]>.1f){++cycles;negative=false;}
    }
    std::cout<<"Decoded tone energy "<<e<<", cycles "<<cycles<<"\n";
    REQUIRE(e>120&&cycles>=34&&cycles<40);
    music.playing=false;music.position=44;music.order.reset();
    host->publish(music);
    REQUIRE(eventually([&]{return second->status().music==music;}));
    first.reset();
    REQUIRE(eventually([&]{return second->status().people.size()==2;}));
    host.reset();
    REQUIRE(!source.active&&eventually([&]{return !second->status().error.empty();}));
    REQUIRE(!second->status().live&&second->status().people.empty());
}

void studioSound(){
    // A message from before the two sound panels were combined.
    auto legacy=wire::readChange(R"([0,1,0,0,[
        [true,true,4,false,5,[5,4,3,1,-1,-1,1,3,4,5],2,120,1,[10,12,0,4]],
        [1,85,25,24,false,false,false,false,65,10,false,false,false,false,900,20,-48,75,6,true,false]
    ]])").sound;
    REQUIRE(legacy.enabled&&!legacy.global&&!legacy.remix.ownTone);
    REQUIRE(legacy.fx.studio.speed==120&&legacy.fx.studio.keep&&legacy.fx.studio.eq.enhance[1]==12);
    RemixSnapshot mix{1,2,{legacy.remix,true}};
    auto live=mix.resolve(legacy.fx.studio);
    REQUIRE(live.speed==85&&live.bass==5&&live.eq.bands[0]==5&&live.eq.enabled);
    Edit edit{Change::Remix,1};
    edit.sound.fx.studio=studioPreset(8);
    edit.sound.remix=studioPreset(9);
    edit.sound.remix.intensity=62;
    edit.sound.global=true;
    REQUIRE(wire::readChange(wire::change(edit)).sound==edit.sound);
    edit.sound.global=false;edit.sound.enabled=true;
    REQUIRE(wire::readChange(wire::change(edit)).sound==edit.sound);
    for(int i=0;i<3;++i){
        auto invalid=edit;
        if(i==0)invalid.sound.remix.intensity=101;
        if(i==1)invalid.sound.fx.studio.eq.bands[4]=-13;
        if(i==2)invalid.sound.global=true;
        bool rejected=false;
        try{wire::readChange(wire::change(invalid));}catch(const std::invalid_argument&){rejected=true;}
        REQUIRE(rejected);
    }
}

void karaokeSnapshots(){
    const std::vector<Member> people{{1,L"Host"},{2,L"Guest"}};
    Music m;
    auto ordinary=wire::snapshot(m,people,{},0);
    REQUIRE(!ordinary.contains("\"karaoke\""));
    m.karaoke={2,true};
    Status guest;
    wire::readSnapshot(guest,wire::snapshot(m,people,{},0));
    REQUIRE(guest.music.karaoke==m.karaoke);
    // Reading an older host's state must clear any previous singer.
    wire::readSnapshot(guest,ordinary);
    REQUIRE(guest.music.karaoke==Karaoke{});
    m.karaoke.singer=3;
    bool rejected=false;
    try{wire::readSnapshot(guest,wire::snapshot(m,people,{},0));}
    catch(const std::invalid_argument&){rejected=true;}
    REQUIRE(rejected);
}

void karaoke(){
    AudioPipe source,a,b;
    auto host=Room::host(networks(true).front(),L"Host",source,{},0,false,RoomMode::Karaoke);
    REQUIRE(eventually([&]{return host->status().live;}));
    auto start=host->status();
    REQUIRE(start.music.karaoke.singer==start.me&&!start.music.karaoke.reduceVocals);
    REQUIRE(!host->nextSinger());

    auto first=Room::join(start.invite,L"Mai",0,true,&a);
    REQUIRE(eventually([&]{return first->status().live;}));
    auto second=Room::join(start.invite,L"Minh",0,true,&b);
    REQUIRE(eventually([&]{return second->status().live&&first->status().people.size()==3&&source.active;}));
    auto mai=first->status().me,minh=second->status().me;
    auto turn=[&](unsigned singer,bool reduction){
        return eventually([&]{
            for(auto room:{host.get(),first.get(),second.get()})if(room){
                auto s=room->status();
                if(!s.live||!s.member(singer)||s.music.karaoke.singer!=singer||
                   s.music.karaoke.reduceVocals!=reduction)return false;
            }
            return true;
        });
    };
    REQUIRE(turn(start.me,false));
    REQUIRE(host->setVocalReduction(true,true)&&turn(start.me,true));
    REQUIRE(eventually([&]{return first->status().music.karaoke.leadOnly&&second->status().music.karaoke.leadOnly;}));
    REQUIRE(host->setVocalReduction(true,false));
    REQUIRE(eventually([&]{return !first->status().music.karaoke.leadOnly&&!second->status().music.karaoke.leadOnly;}));
    // Even full sound and playback access cannot configure karaoke. A turn
    // can still pass to someone with no control permissions.
    REQUIRE(host->setAccess(mai,0)&&host->setAccess(minh,allAccess));
    REQUIRE(eventually([&]{return !first->status().can(EditSound)&&second->status().can(SkipSongs);}));
    REQUIRE(!second->nextSinger()&&!second->setVocalReduction(false));
    REQUIRE(host->nextSinger()&&turn(mai,true));
    REQUIRE(!first->status().can(PlayPause)&&!first->nextSinger());

    Music music;
    music.order=std::make_shared<Queue>(Queue{{L"First",L"Artist",120,1},{L"Second",L"Artist",90,2}});
    music.sound.enabled=true;music.sound.remix=studioPreset(9);music.sound.remix.intensity=72;
    music.sound.fx.studio.eq.enhance[0]=31;
    music.playing=true;
    host->publish(music);
    REQUIRE(eventually([&]{auto m=second->status().music;return m.current()&&m.current()->key==1&&m.sound==music.sound;}));
    REQUIRE(turn(mai,true));
    float frame[1920]{};
    for(int i=0;i<960;++i)frame[i*2]=frame[i*2+1]=.25f*std::sin(i*.06544985f);
    REQUIRE(source.push(frame,960));
    REQUIRE(eventually([&]{return a.available()==960&&b.available()==960;}));
    auto stale=host->status().music;
    REQUIRE(host->setVocalReduction(false)&&turn(mai,false));
    REQUIRE(host->nextSinger()&&turn(minh,false));
    stale.cursor=1;
    host->publish(stale); // A track change must not overwrite a newer turn or the room setting.
    REQUIRE(eventually([&]{auto m=first->status().music;return m.current()&&m.current()->key==2&&m.sound==music.sound;}));
    REQUIRE(turn(minh,false));
    REQUIRE(host->nextSinger()&&turn(start.me,false));
    REQUIRE(host->setVocalReduction(true)&&host->nextSinger()&&turn(mai,true));
    first.reset();
    REQUIRE(turn(minh,true));
    REQUIRE(second->status().people.size()==2);
    REQUIRE(source.push(frame,960));
    REQUIRE(eventually([&]{return b.available()==1920;}));
    REQUIRE(host->nextSinger()&&turn(start.me,true));
    REQUIRE(host->nextSinger()&&turn(minh,true));
    host.reset();
    REQUIRE(eventually([&]{auto s=second->status();return !s.live&&s.people.empty()&&s.music.karaoke==Karaoke{};}));
    REQUIRE(!source.active);
    std::cout<<"Karaoke turns, host-only controls, song changes and singer disconnect OK\n";
}

void capacity(){
    AudioPipe source;
    std::array<AudioPipe,maxPeople> outputs;
    auto photo=std::make_shared<Portrait>();
    auto host=Room::host(networks(true).front(),L"Host",source,photo);
    REQUIRE(eventually([&]{return host->status().live;}));
    auto invite=host->status().invite;
    Music music;
    auto order=std::make_shared<Queue>();
    for(unsigned i=0;i<137;i++)order->push_back({L"Album",L"Artist",300,i+1,{},L"Host"});
    music.order=order;
    host->publish(music);
    std::vector<std::unique_ptr<Room>> guests;
    for(unsigned i=0;i<maxPeople-1;++i){
        guests.push_back(Room::join(invite,std::format(L"Listener {}",i),0,true,&outputs[i],photo));
        REQUIRE(eventually([&]{return guests.back()->status().live;}));
    }
    auto connected=[&]{
        for(auto& guest:guests){
            auto s=guest->status();
            if(s.people.size()!=maxPeople||!s.music.order||*s.music.order!=*order||
               s.music.remaining()!=music.remaining()||!std::ranges::all_of(s.people,[](auto& p){return bool(p.photo);}))
                return false;
        }
        return true;
    };
    REQUIRE(eventually(connected));
    // A single move crosses several order chunks. Every guest must see
    // the same credits and positions before the next edit can be sent.
    order=std::make_shared<Queue>(*order);
    std::rotate(order->begin()+1,order->end()-1,order->end());
    order->at(1).editedBy=L"Listener";
    music.order=order;
    host->publish(music);
    REQUIRE(eventually(connected));
    order=std::make_shared<Queue>(*order);
    order->erase(order->begin()+17);
    order->insert(order->begin()+82,{L"Inserted",L"Artist",177,145,{},L"Listener"});
    music.order=order;
    host->publish(music);
    REQUIRE(eventually(connected));
    order=std::make_shared<Queue>(*order);
    std::reverse(order->begin(),order->end());
    music.order=order;
    host->publish(music);
    REQUIRE(eventually(connected));
    auto extra=Room::join(invite,L"Extra",0,true,&outputs.back());
    REQUIRE(eventually([&]{return !extra->status().error.empty();}));
    REQUIRE(!extra->status().live&&host->status().people.size()==maxPeople);
    auto previousId=guests.back()->status().me;
    guests.pop_back();
    REQUIRE(eventually([&]{return host->status().people.size()==maxPeople-1;}));
    guests.push_back(Room::join(invite,L"New guest",0,true,&outputs.back(),photo));
    REQUIRE(eventually(connected));
    REQUIRE(guests.back()->status().me>previousId);
    guests.clear();
    REQUIRE(eventually([&]{return host->status().people.size()==1&&!source.active;}));
    std::cout<<"Full lobby, multi-packet queue, photos and replacement guest OK\n";
}

void nearby(){
    auto local=networks(true).front();
    AudioPipe input,output;
    Discovery scan(local);
    REQUIRE(scan.available());
    auto host=Room::host(local,L"Lan test",input,{},2,true);
    REQUIRE(eventually([&]{return host->status().live&&host->status().advertising;}));
    std::optional<Nearby> found;
    REQUIRE(eventually([&]{
        for(auto& room:scan.poll())if(room.name==L"Lan test")found=room;
        return found.has_value();
    }));
    REQUIRE(found->people==1&&found->address==local.address);
    auto guest=Room::join({},L"Visitor",0,true,&output,{},4,found);
    REQUIRE(eventually([&]{return guest->status().waiting&&host->status().knocks.size()==1;}));
    REQUIRE(!guest->status().live&&guest->status().people.empty()&&!input.active);
    REQUIRE(host->admit(host->status().knocks[0].id,false));
    REQUIRE(eventually([&]{return !guest->status().error.empty();}));
    REQUIRE(host->requireApproval(true));
    guest=Room::join({},L"Lan test",0,true,&output,{},4,found);
    REQUIRE(eventually([&]{return host->status().knocks.size()==1;}));
    REQUIRE(host->admit(host->status().knocks[0].id,true));
    REQUIRE(eventually([&]{return guest->status().live&&guest->status().people.back().shape==4&&input.active;}));
    REQUIRE(host->status().people.size()==2&&host->status().knocks.empty());
    REQUIRE(guest->status().people.back().name==L"Lan test 2"&&!guest->status().can(AddSongs));
    REQUIRE(!guest->requireApproval(false)&&host->requireApproval(false));
    REQUIRE(eventually([&]{return guest->status().can(AddSongs);}));
    REQUIRE(guest->suggest({L"Selected",L"Artist",90},L"abc012345_9",Placement::Next));
    REQUIRE(eventually([&]{return !host->status().requests.empty();}));
    auto id=host->status().requests.front().id;
    REQUIRE(host->requireApproval(true)&&!host->decide(id,true,true));
    REQUIRE(host->requireApproval(false)&&!host->decide(id,true,true));
    REQUIRE(host->decide(id,true));
    // Ending a connection in the middle of a collection discards partial
    // metadata and leaves the original queue intact.
    Queue large(maxCollection,Song{L"Album",L"Artist",75,0,L"abc012345_9"});
    REQUIRE(guest->enqueue(std::move(large),Placement::Next));
    Sleep(35);guest.reset();
    REQUIRE(eventually([&]{return host->status().people.size()==1;}));
    REQUIRE(!host->pendingCollection().songs);
    host.reset();
    // Other players can advertise on the same loopback adapter. Check the
    // exact entry the guest joined, using Discovery's identity fields.
    REQUIRE(eventually([&]{
        return std::ranges::none_of(scan.poll(),[&](const Nearby& room){
            return room.address==found->address&&room.port==found->port&&room.publicKey==found->publicKey;
        });
    }));
    std::cout<<"Nearby discovery, explicit approval, rejection, retirement OK\n";
}

void longPlaylist(){
    AudioPipe input;
    auto host=Room::host(networks(true).front(),L"Long queue",input);
    REQUIRE(eventually([&]{return host->status().live;}));
    auto order=std::make_shared<Queue>();
    for(unsigned i=1;i<=maxQueue*3;++i)order->push_back({L"Song",L"Artist",10,i,{},L"Mai"});
    Music music;music.order=order;
    auto keys=std::make_shared<QueueKeys>();
    for(auto& song:*order)keys->push_back(song.key);
    for(unsigned cursor:{0u,maxQueue-1,maxQueue,maxQueue*2+500,maxQueue*3-1,42u}){
        // Both full and pre-sliced host data must identify the same song.
        music.cursor=cursor;
        REQUIRE(host->publish(music));
        auto state=host->status().music;
        REQUIRE(state.order&&state.order->size()==maxQueue&&state.current()&&state.current()->key==cursor+1);
        REQUIRE(host->publish(music)&&host->status().music.order==state.order);
        auto start=QueueWindow::start(order->size(),cursor);
        QueueWindow window{keys,start};
        Music bounded;
        bounded.order=std::make_shared<const Queue>(order->begin()+start,order->begin()+start+maxQueue);
        bounded.cursor=cursor-unsigned(start);
        REQUIRE(window.matches(*bounded.order,bounded.cursor));
        REQUIRE(host->publish(bounded,{}, {},window));
        REQUIRE(host->status().music.order==bounded.order&&host->status().music.current()->key==cursor+1);
        // Reject an old window, a cursor from a different range or a
        // replaced occurrence, preserving the last committed snapshot.
        REQUIRE(!host->publish(bounded,{}, {},{keys,start+1}));
        auto stale=std::make_shared<QueueKeys>(*keys);
        ++stale->at(cursor);
        REQUIRE(!host->publish(bounded,{}, {},{stale,start}));
        auto interior=std::make_shared<QueueKeys>(*keys);
        auto middle=start+(bounded.cursor==123||bounded.cursor==124?126:123);
        std::swap(interior->at(middle),interior->at(middle+1));
        REQUIRE(!host->publish(bounded,{}, {},{interior,start}));
        if(start==0){
            auto crossed=bounded;
            crossed.cursor=maxQueue/2;
            REQUIRE(!host->publish(crossed,{}, {},window));
        }
        bounded.cursor=maxQueue;
        REQUIRE(!host->publish(bounded,{}, {},window));
        REQUIRE(host->status().music.order==bounded.order&&host->status().music.current()->key==cursor+1);
    }
    Music transport;
    transport.order=std::make_shared<const Queue>(1,order->at(25));
    transport.playing=true;transport.position=8;
    auto committed=host->status().music.order;
    host->refreshPlayback(transport);
    REQUIRE(host->status().music.order==committed&&host->status().music.current()->key==26);
    REQUIRE(host->status().music.playing&&host->status().music.position==8);
    transport.order=std::make_shared<const Queue>(1,order->back());
    transport.playing=false;host->refreshPlayback(transport);
    REQUIRE(host->status().music.playing&&host->status().music.current()->key==26);
    REQUIRE(music.order->size()==maxQueue*3);
}

void karaokePlayback(int correction=0){
    Audio audio(nullptr);audio.volume=0;
    AudioPipe received,mic,voices;
    // One guest measures individual packets and simulates a slow output.
    // The host and a second, muted guest both use real WASAPI callbacks.
    received.outputMs=190;
    auto host=Room::host(networks(true).front(),L"Singer",audio.broadcast,{},0,false,RoomMode::Karaoke);
    REQUIRE(eventually([&]{return host->status().live;}));
    auto guest=Room::join(host->status().invite,L"Guest",0,true,&received,{},0,{},{&mic,&voices});
    REQUIRE(eventually([&]{return guest->status().live&&audio.broadcast.active;}));
    REQUIRE(eventually([&]{return guest->status().latency.music>=230&&audio.broadcast.targetMs>=230;}));
    test::SlowLink slow;
    // Keep the round trip constant for the two asymmetric paths. Only
    // the test knows their one-way delays, just as in a real calibration.
    int base=correction?150:140;
    auto invite=slow.connectRoom(host->status().invite,base-correction,base+correction);
    auto listener=Room::join(invite,L"Muted output",0,true);
    REQUIRE(eventually([&]{
        auto state=listener->status();
        return state.live&&state.latency.rtt>=275&&state.latency.music==audio.broadcast.targetMs;
    },10));
    audio.visualizer.active=true;
    auto& output=listener->visualizer();
    output.active=true;
    REQUIRE(!audio.mic.active()&&!listener->microphone());
    double hostBeat=0,guestBeat=0;
    auto observe=[&]{
        // Both spectra see the actual scheduled PCM before local volume.
        auto sample=now(); // One poll for both meters, nominally every 10 ms.
        if(!hostBeat&&audio.visualizer.energy>.1f)hostBeat=sample;
        if(!guestBeat&&output.energy>.1f)guestBeat=sample;
        return hostBeat&&guestBeat;
    };
    // Match the host room tick. Measure the guest's decoded Opus signal,
    // including room transport and the host's real WASAPI render callback.
    auto reduce=[&](bool on){
        REQUIRE(host->setVocalReduction(on));
        REQUIRE(eventually([&]{return guest->status().music.karaoke.reduceVocals==on;}));
        audio.roomVocals=host->status().music.karaoke.reduceVocals;
    };
    AudioPipe::Stamp stamp;
    auto measure=[&]{
        // Discard queued audio and allow the crossfade and codec to settle.
        received.clear();
        auto start=now(),progress=start;
        auto frames=audio.frames.load();
        auto initial=frames;
        unsigned packets=0;
        double mid=0,side=0;
        bool complete=eventually([&]{
            observe();
            auto current=audio.frames.load();
            if(current!=frames){frames=current;progress=now();}
            float pcm[2*960];
            while(received.available()>=960){
                REQUIRE(received.read(pcm,960,&stamp)==960&&stamp.generation);
                if(++packets<=20)continue;
                for(int i=0;i<1920;i+=2){
                    double m=(pcm[i]+pcm[i+1])*.5,s=(pcm[i]-pcm[i+1])*.5;
                    mid+=m*m;side+=s*s;
                }
                if(packets==32)return true;
            }
            return false;
        });
        if(!complete){
            auto state=guest->status();
            auto time=now();
            std::cerr<<"Karaoke playback received "<<packets<<"/32 packets in "<<(time-start)*1000
                     <<" ms, first audio "<<audio.firstAudioMs.load()<<" ms, host frames "<<initial<<" -> "<<audio.frames.load()
                     <<", last progress "<<(time-progress)*1000<<" ms ago, underruns "<<audio.underruns.load()
                     <<", playing "<<audio.playing.load()<<", audio result "<<std::hex<<audio.error.load()<<std::dec
                     <<", stream active "<<audio.broadcast.active.load()<<", buffered "<<audio.broadcast.available()
                     <<", guest live "<<state.live<<", RTT "<<state.latency.rtt<<", target "<<state.latency.music<<" ms\n";
        }
        REQUIRE(complete);
        std::cout<<"Guest center/side RMS "<<std::sqrt(mid/11520)<<" / "<<std::sqrt(side/11520)<<'\n';
        return std::pair{mid,side};
    };
    reduce(false);
    audio.load({34,(exeDir()/L"test-signals-beats"/L"karaoke.wav").wstring()});
    // A guest on an asymmetric path can sound before the host's first
    // audible callback. Sample both meters during priming so a real lead
    // is not reported as zero. Start the packet deadline once ready.
    bool ready=eventually([&]{
        observe();
        return audio.firstAudioMs>0||FAILED(audio.error.load());
    },8);
    std::cout<<"Karaoke WASAPI first audio "<<audio.firstAudioMs.load()<<" ms, frames "<<audio.frames.load()
             <<", underruns "<<audio.underruns.load()<<", result "<<std::hex<<audio.error.load()<<std::dec<<'\n';
    REQUIRE(ready&&SUCCEEDED(audio.error.load())&&audio.frames>0);
    auto [dry,side]=measure();
    REQUIRE(dry>100&&side>20);
    REQUIRE(eventually(observe));
    auto start=audio.firstSignal.load(),scheduled=audio.firstPresentation.load();
    REQUIRE(start>0&&scheduled-start>=.23);
    std::cout<<"WASAPI over delayed loopback, RTT "<<listener->status().latency.rtt
             <<" ms, music scheduled at "<<(scheduled-start)*1000<<" ms, pre-volume meters at "
             <<(hostBeat-start)*1000<<" / "<<(guestBeat-start)*1000<<" ms (host / guest)\n";
    // A raw pre-buffer tap would react hundreds of milliseconds early.
    REQUIRE(hostBeat+audio.broadcast.outputMs*.001+.05>=scheduled);
    REQUIRE(guestBeat>=start+.12);
    auto baseline=(guestBeat-hostBeat)*1000;
    if(correction)REQUIRE(std::abs(baseline+correction)<45);
    else REQUIRE(std::abs(baseline)<100);
    reduce(true);
    auto [backing,wide]=measure();
    REQUIRE(backing<dry*.25&&wide>side*.75&&wide<side*1.25);
    reduce(false);
    auto [restored,after]=measure();
    REQUIRE(restored>dry*.85&&restored<dry*1.15&&after>side*.75&&after<side*1.25);
    // A short pause resumes on the running endpoint. A long one must
    // drain, stop producing packets, then begin a fresh stream on resume.
    audio.pause(true);Sleep(60);audio.pause(false);
    REQUIRE(measure().first>100);
    auto original=stamp.generation;
    audio.pause(true);
    Sleep(audio.broadcast.targetMs+250);
    auto pausedAt=audio.frames.load();
    received.clear();Sleep(180);
    REQUIRE(!received.available()&&audio.frames==pausedAt);
    REQUIRE(eventually([&]{return audio.visualizer.energy<.01f&&output.energy<.01f;}));
    REQUIRE(audio.presentation().wall>0&&audio.presentation().wall<=now());
    Music paused;
    paused.order=std::make_shared<Queue>(Queue{{L"Pause",L"Test",16,34}});
    paused.position=audio.position;
    auto point=audio.presentation();
    host->publish(paused,{},point);
    REQUIRE(eventually([&]{return guest->status().presentation.wall>0;}));
    auto remote=guest->status().presentation;
    REQUIRE(std::abs(remote.wall-point.wall)<.06&&std::abs(remote.sourceEnd-point.sourceEnd)<.001);
#if !defined(YADA_LISTEN_ONLY)
    KaraokeTimeline lyrics;
    REQUIRE(std::abs(lyrics.position(34,remote,now(),1,false)-point.sourceEnd)<.001);
#endif
    if(correction){
        REQUIRE(listener->setMusicOffset(correction));
        REQUIRE(eventually([&]{
            auto lag=listener->status().latency;
            return lag.correction==correction&&int(lag.music)==int(audio.broadcast.targetMs)+correction;
        },8));
    }
    hostBeat=guestBeat=0;
    audio.pause(false);
    REQUIRE(measure().first>100&&stamp.generation!=original);
    REQUIRE(audio.frames>pausedAt&&eventually(observe));
    std::cout<<"Resumed pre-volume WASAPI meter onset difference "<<std::abs(hostBeat-guestBeat)*1000
             <<" ms (10 ms polling)\n";
    if(correction){
        auto adjusted=(guestBeat-hostBeat)*1000;
        std::cout<<"WASAPI path "<<base-correction<<"/"<<base+correction<<" ms, correction "<<correction
                 <<" ms, initial skew "<<baseline<<" ms, calibrated resume skew "<<adjusted<<" ms\n";
        REQUIRE(std::abs(adjusted)<45);
        REQUIRE(!listener->microphone());
    }else REQUIRE(std::abs(hostBeat-guestBeat)<.1);
    if(!correction){
        // Exercise the real muted music endpoints. Test pipes keep the
        // hardware microphone closed and the shared stream independent.
        auto before=audio.underruns.load();
        REQUIRE(guest->setMicrophone(true));
        REQUIRE(eventually([&]{
            return host->status().latency.audience>0&&listener->status().latency.audience>0;
        }));
        REQUIRE(measure().first>100);
        REQUIRE(guest->setMicrophone(false));
        REQUIRE(eventually([&]{return !audio.broadcast.audienceMs&&!audio.broadcast.appliedMs;}));
        REQUIRE(measure().first>100);
        REQUIRE(audio.underruns.load()==before);
        std::cout<<"Muted host and remote listener followed a guest mic on/off without a music underrun\n";
    }
    original=stamp.generation;
    // Seek close to EOF. The endpoint must keep running until the final
    // delayed samples have had time to reach the host's output.
    received.clear();
    audio.load({34,(exeDir()/L"test-signals-beats"/L"karaoke.wav").wstring()},{},15.5);
    REQUIRE(eventually([&]{
        while(received.available()>=960){
            if(received.read(nullptr,960,&stamp)==960&&stamp.generation!=original)return true;
        }
        return false;
    }));
    REQUIRE(eventually([&]{return !audio.playing;}));
    REQUIRE(audio.position>15.9&&audio.presentation().wall>0&&audio.presentation().wall<=now()+.020);
    REQUIRE(!audio.mic.active()&&audio.volume==0&&SUCCEEDED(audio.error));
    std::cout<<"Karaoke WASAPI quick resume, drained pause, seek and EOF with "
             <<audio.broadcast.targetMs<<" ms common music timing OK\n";
}

void playback(){
    check(CoInitializeEx(nullptr,COINIT_MULTITHREADED));
    check(MFStartup(MF_VERSION));
    {
        Audio audio(nullptr);audio.volume=0;
        AudioPipe received;
        auto host=Room::host(networks(true).front(),L"Music",audio.broadcast);
        REQUIRE(eventually([&]{return host->status().live;}));
        auto guest=Room::join(host->status().invite,L"Guest",0,true,&received);
        REQUIRE(eventually([&]{return guest->status().live&&audio.broadcast.active;}));
        audio.load({32,(exeDir()/L"test-signals"/L"Sweep.m4a").wstring()});
        float pcm[2*960]{};
        auto audible=[&]{
            while(received.available()>=960){
                received.read(pcm,960);
                if(std::ranges::any_of(pcm,[](float v){return std::abs(v)>.005f;}))return true;
            }
            return false;
        };
        REQUIRE(eventually(audible,8));
        REQUIRE(audio.volume==0&&audio.position>0&&SUCCEEDED(audio.error));
        audio.pause(true);
        Sleep(350);received.clear();Sleep(260);
        REQUIRE(received.available()==0);
        audio.pause(false);
        REQUIRE(eventually(audible,5));
        guest.reset();
        REQUIRE(eventually([&]{return !audio.broadcast.active;}));
        auto frames=audio.frames.load();
        REQUIRE(eventually([&]{return audio.frames>frames;}));
    }
#if !defined(YADA_LISTEN_ONLY)
    karaokePlayback();
#endif
    MFShutdown();CoUninitialize();
    std::cout<<"Muted host, real WASAPI playback, Opus stream, pause, resume and guest exit OK\n";
}

int main(int argc,char** argv){
    try{
        if(argc==2&&std::string_view(argv[1])=="--audio")playback();
        else if(argc==2&&std::string_view(argv[1])=="--calibration"){
            check(CoInitializeEx(nullptr,COINIT_MULTITHREADED));
            check(MFStartup(MF_VERSION));
            karaokePlayback(-60);
            karaokePlayback(60);
            MFShutdown();CoUninitialize();
        }else{
            networkRules();audioPipe();session();studioSound();
#ifndef YADA_LISTEN_ONLY
            karaokeSnapshots();karaoke();
#endif
            capacity();nearby();longPlaylist();
            std::cout<<"Listening room OK\n";
        }
    }
    catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
