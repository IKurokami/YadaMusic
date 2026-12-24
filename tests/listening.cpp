// SPDX-License-Identifier: GPL-3.0-only
#include "lan/network.h"
#include "audio/audio.h"
#include <mfapi.h>
#include <cmath>
#include <iostream>
#include <thread>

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
    music.sound.remix=presetParams(2);music.sound.enabled=true;music.sound.fx.bands[2]=5;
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
    REQUIRE(initial.order&&*initial.order==*music.order&&initial.sound==music.sound&&initial.activity==music.activity);
    REQUIRE(initial.current()->title==L"Đêm nay"&&initial.remaining()==2);
    REQUIRE(initial.filters==music.filters);
    Queue album;
    for(int i=0;i<83;++i)
        album.push_back({std::format(L"Album track {}",i),L"Test",91,0,L"abc012345_9",L"Incorrect"});
    REQUIRE(!first->enqueue(album,Placement::Now)&&!first->enqueue({{L"Only text"}},Placement::End));
    REQUIRE(first->enqueue(album,Placement::Next));
    std::vector<Collection> collections;
    REQUIRE(eventually([&]{collections=host->takeCollections();return !collections.empty();}));
    REQUIRE(collections.size()==1&&collections.front().member==first->status().me&&
            collections.front().placement==Placement::Next&&collections.front().songs->size()==album.size());
    for(size_t i=0;i<album.size();++i){
        auto& song=collections[0].songs->at(i);
        REQUIRE(song.title==album[i].title&&song.video==album[i].video&&song.addedBy.empty());
    }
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
    Edit fx{Change::Equalizer,1};fx.sound.fx.bands[3]=-6;fx.sound.preset=-1;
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
    REQUIRE(host->takeCollections().empty());
    host.reset();
    REQUIRE(eventually([&]{return scan.poll().empty();}));
    std::cout<<"Nearby discovery, explicit approval, rejection, retirement OK\n";
}

void longPlaylist(){
    AudioPipe input;
    auto host=Room::host(networks(true).front(),L"Long queue",input);
    REQUIRE(eventually([&]{return host->status().live;}));
    auto order=std::make_shared<Queue>();
    for(unsigned i=1;i<=maxQueue*3;++i)order->push_back({L"Song",L"Artist",10,i,{},L"Mai"});
    Music music;music.order=order;
    for(unsigned cursor:{0u,maxQueue-1,maxQueue,maxQueue*2+500,maxQueue*3-1,42u}){
        music.cursor=cursor;host->publish(music);
        auto state=host->status().music;
        REQUIRE(state.order&&state.order->size()==maxQueue&&state.current()&&state.current()->key==cursor+1);
        host->publish(music);
        REQUIRE(host->status().music.order==state.order);
    }
    REQUIRE(music.order->size()==maxQueue*3);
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
    MFShutdown();CoUninitialize();
    std::cout<<"Muted host, real WASAPI playback, Opus stream, pause, resume and guest exit OK\n";
}

int main(int argc,char** argv){
    try{
        if(argc==2&&std::string_view(argv[1])=="--audio")playback();
        else{networkRules();audioPipe();session();capacity();nearby();longPlaylist();std::cout<<"Listening room OK\n";}
    }
    catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
