// SPDX-License-Identifier: GPL-3.0-only
#include "lan/network.h"
#include "lan/playout.h"
#include "lan/voice.h"
#include "slow_room_link.h"
#include <iostream>
#include <thread>

using namespace pm;
using namespace pm::lan;
namespace {
#define REQUIRE(...) do{if(!(__VA_ARGS__))throw std::runtime_error(std::format("line {}: {}",__LINE__,#__VA_ARGS__));}while(false)

template<class F> bool eventually(F condition,double timeout=5){
    auto deadline=now()+timeout;
    do{
        if(condition())return true;
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }while(now()<deadline);
    return false;
}

void clocks(){
    LinkTiming link;
    constexpr unsigned sent=0xffffffb0u,guest=0x40000000u;
    link.sent(sent);
    REQUIRE(!link.received(0,0,0,0));
    REQUIRE(link.received(sent,sent+guest+150,sent+guest+155,sent+305));
    REQUIRE(link.rtt==300&&link.offset+guest==0);
    REQUIRE(!link.received(sent,0,0,0));
    link.sent(2100);
    REQUIRE(link.received(2100,guest+2470,guest+2472,2622)); // stalled downlink
    REQUIRE(link.offset+guest==0&&link.jitter>0);
    link.sent(3000);
    REQUIRE(!link.received(3000,0,0,6000));
    timing::RoomDelay room;
    REQUIRE(timing::lead(4,0,30)==76); // No extra packet on a LAN.
    REQUIRE(timing::lead(320,0,40)==284);
    REQUIRE(timing::lead(320,10,40)==284); // Do not count jitter twice.
    REQUIRE(timing::lead(320,20,40)==304);
    auto target=room.update(timing::lead(300,20,40),1.);
    REQUIRE(target>=150+40+44+60);
    REQUIRE(room.update(80,2.)==target&&room.update(80,8.5)==80);
    REQUIRE(room.update(timing::lead(1850,75,50),9.)==timing::maxDelay);
    REQUIRE(room.update(0,10.)==0);
    timing::FrameClock clock;
    REQUIRE(clock.advance(0xffffff00,480)==0xffffff00u);
    REQUIRE(clock.advance(226,480)==224);
    REQUIRE(clock.advance(5000,480)==5000);
    REQUIRE(timing::voiceWait(210,340,340,4,30)==18);
    ListenerDelay listener;
    REQUIRE(listener.update(340,360,4,30,1.)==0);
    auto spill=listener.update(timing::maxDelay,1900,10,55,2.);
    REQUIRE(spill==300);
    unsigned origin=0xffffe200u,due=origin+790*48;
    REQUIRE(listener.schedule(due,origin)&&due==origin+(790+spill)*48);
    due=origin-(spill+20)*48;
    REQUIRE(listener.schedule(due,origin)&&due==origin-20*48);
    due=origin-(spill+101)*48;
    REQUIRE(!listener.schedule(due,origin));
    due=origin+930*48;
    REQUIRE(!listener.schedule(due,origin));
    REQUIRE(listener.update(340,360,4,30,3.)==0);
    // A large advance on a short link must wait for enough delivery lead.
    REQUIRE(listener.update(80,8,0,30,4.,-180)==0);
    REQUIRE(listener.outputBudget==150&&listener.musicTarget()==80&&listener.correction==0);
    REQUIRE(listener.update(200,8,0,30,5.,-180)==0);
    REQUIRE(listener.localOffset()==-120&&listener.musicTarget()==80);
    due=origin+200*48;
    REQUIRE(listener.schedule(due,origin)&&due==origin+80*48);
    due=origin+20*48;
    REQUIRE(listener.schedule(due,origin)&&due==origin-100*48);
    due=origin+19*48;
    REQUIRE(!listener.schedule(due,origin));
    REQUIRE(listener.update(200,8,0,30,6.,190)==0);
    REQUIRE(listener.localOffset()==120&&listener.musicTarget()==320&&listener.outputBudget==30);
    REQUIRE(listener.update(200,8,0,30,7.)==0&&listener.musicTarget()==200);
    // Only 16 ms of spare time near the shared cap. A larger request
    // must not deprive a slow listener of its normal jitter reserve.
    REQUIRE(listener.update(800,1300,0,50,8.,-120)==0);
    REQUIRE(listener.outputBudget==66&&listener.correction==-16&&listener.musicTarget()==784);
    REQUIRE(listener.update(800,1900,10,55,9.,-120)==300);
    REQUIRE(listener.outputBudget==55&&listener.correction==0&&listener.musicTarget()==1100);
    REQUIRE(listener.update(800,1900,10,55,10.,120)==300);
    REQUIRE(listener.correction==120&&listener.musicTarget()==1220);
}

// The host, a nearby listener and a remote singer share a backing track.
// No device or wall clock needed. PCM carries the frame number so a shifted
// start, repeated phrase, underrun or accumulating drift is observable.
void simulate(unsigned down,unsigned up,unsigned output,double speed,int clockPpm=0,int offset=0){
    const unsigned epoch=0xfffc0000u,guestStart=0xfabc7654u;
    LinkTiming link;
    link.sent(100);
    REQUIRE(link.received(100,100+guestStart+down,105+guestStart+down,105+down+up));
    timing::RoomDelay room;
    ListenerDelay listener;
    listener.update(0,unsigned(link.rtt),14,output,0.,offset);
    auto target=room.update(std::max(timing::lead(12,2,26),timing::lead(unsigned(link.rtt),14,listener.outputBudget)),1.);
    auto spill=listener.update(target,unsigned(link.rtt),14,output,1.,offset);
    unsigned local=target+spill;
    constexpr unsigned hostOutput=32,block=480,packet=timing::packet,lookahead=312;
    BackingDelay host;
    MusicPlayout guest;
    timing::FrameClock device;
    float pcm[packet*2]{},heard[block*2]{};
    unsigned next=0;
    double worst=0;
    for(unsigned k=0;k<6000;++k){
        unsigned real=unsigned(std::lround(k*block*speed));
        // Device sample rate and the PC's monotonic clock can drift
        // independently. Follow the same one-second probes as the room.
        auto drift=[&](double ticks){return unsigned(std::lround(ticks*clockPpm*1e-6));};
        auto localFrame=epoch+guestStart*48+real+drift(real);
        if(clockPpm&&k&&k%100==0){
            auto elapsed=real/48;
            auto sent=100+elapsed-down-up-5;
            auto arrival=sent+down+guestStart+drift(elapsed-up-5);
            link.sent(sent);
            REQUIRE(link.received(sent,arrival,arrival+5,100+elapsed));
        }
        // Emulate 20 ms encoding, variable arrival, independent audio clock
        // and periodic callback jitter. TCP preserves order even in bursts.
        while(next+packet+(down+3+(next/packet*7)%23)*48<=real){
            for(unsigned i=0;i<packet;++i)pcm[2*i]=pcm[2*i+1]=float(int(next+i)-int(lookahead));
            unsigned due=epoch+next+target*48-lookahead;
            REQUIRE(listener.schedule(due,localFrame+link.offset*48));
            REQUIRE(guest.push(pcm,due));
            next+=packet;
        }
        unsigned observed=localFrame+(k*13%17)*6-48;
        unsigned start=device.advance(observed,block)+(link.offset+output)*48;
        auto count=guest.mix(heard,block,start);
        if(real>(local+50)*48){
            REQUIRE(count==block);
            worst=std::max(worst,std::abs(double(heard[0])-(real+output*48-local*48))/48.);
        }
        for(unsigned i=0;i<block;++i)pcm[2*i]=pcm[2*i+1]=float(k*block+i+1);
        host.process(pcm,block,timing::extra(target,hostOutput));
        int expected=int(k*block)+int(hostOutput*48)-int(target*48)+1;
        REQUIRE(pcm[0]==float(std::max(0,expected)));
    }
    auto asymmetry=std::abs((int(down)-int(up))*.5+offset);
    std::cout<<"Simulated RTT "<<down+up<<" ms, down/up "<<down<<"/"<<up
             <<" ms, target "<<target<<" ms";
    if(clockPpm)std::cout<<", guest clock "<<clockPpm<<" ppm";
    if(offset)std::cout<<", local correction "<<offset<<" ms";
    if(spill)std::cout<<", sync limit, listener additionally delayed by "<<spill<<" ms, max local scheduling error "<<worst<<" ms\n";
    else std::cout<<", max measured music skew "<<worst<<" ms\n";
    REQUIRE(worst<asymmetry+2.5);
    if(clockPpm)REQUIRE(worst<1.5); // Catch loss of fractional probe corrections.
    if(asymmetry>0)REQUIRE(worst>=asymmetry-2.);
}

void arrivalFeedback(){
    ListenerDelay listener;
    timing::RoomDelay room;
    constexpr unsigned rtt=240,device=56; // 120 ms downlink + 44 ms codec/scheduling + 30 ms reserve
    auto target=room.update(timing::lead(rtt,0,device),1.);
    REQUIRE(target==260);
    auto update=[&](double time){
        REQUIRE(listener.update(target,rtt,0,device,time)==0);
        target=room.update(timing::lead(rtt,0,listener.outputBudget),time);
    };
    auto deliver=[&](unsigned elapsed){
        unsigned time=0xfffffe10u;
        auto due=time+(target-elapsed)*48;
        listener.schedule(due,time);
    };
    update(1.);
    for(int i=0;i<12;++i)deliver(i==3?300:175);
    update(2.);
    REQUIRE(listener.outputBudget==device&&target==260);
    // Long music waits invisible to RTT probes. Two late packets leave
    // less than a callback at the endpoint, so grow the common budget.
    for(int i=0;i<12;++i)deliver(i%6==0?215:185);
    update(3.);
    REQUIRE(target==300&&listener.outputBudget==device+37);
    update(4.);
    for(int i=0;i<12;++i)deliver(215);
    update(5.);
    REQUIRE(target==300&&listener.outputBudget==device+37);
    for(int i=0;i<12;++i)deliver(180);
    update(6.);
    REQUIRE(listener.outputBudget==device+2&&target==300);
    update(12.1);
    REQUIRE(target==260&&listener.outputBudget==device);
    // An already budgeted network delay must not be added a second time.
    for(int i=0;i<12;++i)deliver(215);
    REQUIRE(listener.update(target,rtt,24,device,13.)==0&&listener.outputBudget==device);
    std::cout<<"Observed audio arrival, single stalls and room buffer recovery OK\n";
}

void lyricTiming(){
    KaraokeTimeline timeline;
    auto check=[](double actual,double expected){REQUIRE(std::abs(actual-expected)<.0001);};
    check(timeline.position(7,{12,50},49.7,1,false),11.7);
    check(timeline.position(7,{12,50},50.2,1,false),12);
    // A pause has finished draining. The resumed lyric must wait for its
    // sample instead of rewinding by the entire buffer duration.
    check(timeline.position(7,{12.2,51},50.4,1,false),12);
    check(timeline.position(7,{12.2,51},50.9,1,false),12.1);
    check(timeline.position(7,{12.2,51},51.1,1,true),12.3);
    check(timeline.position(7,{2,53},52.8,1.5,false),1.7); // seek, speed change
    check(timeline.position(8,{.01,54},53.4,1,false),0); // new occurrence
    check(timeline.position(8,{.21,54.2},54.4,1,true),.41);
    check(timeline.position(8,{.21,54.2},61,1,true),1.61); // stale network anchor
}

void discontinuity(){
    MusicPlayout queue;
    float pcm[timing::packet*2],out[timing::packet*2];
    for(unsigned i=0;i<timing::packet;++i)pcm[2*i]=pcm[2*i+1]=float(i+1);
    REQUIRE(queue.push(pcm,1000));
    REQUIRE(queue.mix(out,480,500)==0&&out[0]==0);
    REQUIRE(queue.mix(out,480,980)==460&&out[38]==0&&out[40]==1);
    REQUIRE(queue.push(pcm,1960));
    REQUIRE(queue.push(pcm,2920));
    REQUIRE(queue.mix(out,480,3020)==480&&out[0]==101);
    queue.clear();
    REQUIRE(queue.push(pcm,5000));
    REQUIRE(queue.mix(out,480,4000)==0&&out[0]==0);
    REQUIRE(queue.mix(out,480,5000)==480&&out[0]==1);
    REQUIRE(queue.mix(out,480,5480)==480&&out[0]==481);
    REQUIRE(queue.mix(out,480,5960)==0);
    BackingDelay delay;
    delay.process(pcm,960,100);
    REQUIRE(std::ranges::all_of(pcm,[](float v){return v==0;}));
    delay.reset();
    for(unsigned block=0;block<7;++block){
        std::fill_n(pcm,1920,block?0.f:1.f);
        delay.process(pcm,960,100);
        REQUIRE(pcm[0]==(block==5?1.f:0.f));
    }
}

void timingChanges(){
    constexpr unsigned packet=timing::packet;
    float pcm[packet*2]{},out[packet*2]{};
    AudioPipe pipe;
    AudioPipe::Stamp stamp;
    // Cross the pipe's storage boundary with a partial old generation,
    // then move the presentation time inside an Opus packet.
    for(unsigned i=0;i<17;++i){
        REQUIRE(pipe.push(pcm,packet,{i*packet,5}));
        REQUIRE(pipe.readMusic(out,packet,stamp));
    }
    REQUIRE(pipe.push(pcm,300,{17*packet,5}));
    std::fill_n(pcm,2*packet,1.f);
    REQUIRE(pipe.push(pcm,packet,{0xffffff00,6}));
    REQUIRE(!pipe.readMusic(out,packet,stamp)&&pipe.available()==packet);
    REQUIRE(pipe.readMusic(out,packet,stamp)&&stamp.generation==6&&stamp.due==0xffffff00);
    REQUIRE(out[0]==1.f&&out[2*packet-1]==1.f);
    REQUIRE(pipe.push(pcm,240,{1000,6}));
    std::fill_n(pcm,2*packet,2.f);
    REQUIRE(pipe.push(pcm,packet,{3160,6}));
    REQUIRE(pipe.readMusic(out,packet,stamp)&&stamp.due==1000);
    REQUIRE(out[478]==1&&out[480]==0&&out[2*packet-1]==0);
    REQUIRE(pipe.readMusic(out,packet,stamp)&&stamp.due==3160&&out[0]==2);

    // Same PCM and time changes on each side. The host writes into
    // future slots. Guests know only the presentation time of each packet.
    BackingDelay host;
    MusicPlayout guest;
    unsigned epoch=0xffff8000;
    for(unsigned i=0;i<70;++i){
        unsigned delay=i<10?80:i<26?170:i<46?60:120;
        std::fill_n(pcm,packet*2,float(i+1));
        auto due=epoch+i*packet+delay*48;
        REQUIRE(guest.push(pcm,due));
        host.process(pcm,packet,delay);
        guest.mix(out,packet,epoch+i*packet);
        REQUIRE(std::equal(pcm,pcm+packet*2,out));
    }
    // A seek while audio is queued must not leak an old phrase.
    guest.clear();
    std::fill_n(pcm,packet*2,.4f);
    REQUIRE(guest.push(pcm,300000));
    REQUIRE(guest.mix(out,480,299520)==0);
    REQUIRE(guest.mix(out,480,300000)==480&&out[0]==.4f);
    std::cout<<"Pause gaps, seek generations and matching delay changes OK\n";
}

struct Endpoints {
    AudioPipe backing,input,output;
    VoiceIO io(){return {&input,&output};}
    void speak(double frequency=440.){
        float pcm[960];
        for(unsigned i=0;i<480;++i)pcm[2*i]=pcm[2*i+1]=.3f*float(std::sin(frequency*i*.0001308996939));
        REQUIRE(input.push(pcm,480));
    }
    bool heard(){
        float pcm[960];
        while(output.available()>=480){
            output.read(pcm,480);
            if(std::ranges::any_of(pcm,[](float v){return std::abs(v)>.01f;}))return true;
        }
        return false;
    }
};

void monitorSession(){
    Endpoints local;
    VoiceChat voice(local.io());
    REQUIRE(!voice.monitor(true)&&voice.enable(true));
    REQUIRE(voice.monitor(true));
    local.speak();
    REQUIRE(!voice.capture(VoiceChat::tick(),0).opus.empty());
    // No audio callback between these toggles. A block from the prior
    // monitor session must not be played even if we are monitoring again.
    REQUIRE(voice.monitor(false)&&voice.monitor(true));
    voice.pump();
    REQUIRE(!local.heard()&&voice.enabled());
    local.speak();
    REQUIRE(!voice.capture(VoiceChat::tick(),0).opus.empty());
    REQUIRE(eventually([&]{voice.pump();return local.heard();}));
    REQUIRE(voice.enable(false)&&!voice.monitoring());
    local.speak();
    REQUIRE(voice.enable(true)&&!voice.monitoring());
    REQUIRE(voice.capture(VoiceChat::tick(),0).opus.empty());
}

void deliveryBudget(){
    // Delay only the music before it leaves the host. A ping-only estimate
    // on this loopback link cannot see the 100 ms queue ahead of the codec.
    Endpoints h,g;
    h.backing.outputMs=20;g.backing.outputMs=100;
    auto host=Room::host(networks(true).front(),L"Host",h.backing,{},0,false,RoomMode::Karaoke,h.io());
    REQUIRE(eventually([&]{return host->status().live;}));
    auto guest=Room::join(host->status().invite,L"Guest",1,true,&g.backing,{},0,{},g.io());
    REQUIRE(eventually([&]{return guest->status().live&&guest->status().latency.rtt>=0&&h.backing.targetMs>=144;}));
    auto initial=h.backing.targetMs.load();
    float pcm[timing::packet*2]{};
    double next=now();
    unsigned delivered=0;
    REQUIRE(eventually([&]{
        auto time=now();
        if(time>=next){
            unsigned due=timing::frameAt(time)+(h.backing.targetMs-100)*48;
            REQUIRE(h.backing.push(pcm,timing::packet,{due,2}));
            next=time+.020;
        }
        while(g.backing.available()>=timing::packet){
            AudioPipe::Stamp stamp;
            REQUIRE(g.backing.read(nullptr,timing::packet,&stamp)==timing::packet);
            REQUIRE(stamp.generation==2);
            ++delivered;
        }
        auto target=h.backing.targetMs.load();
        return delivered>=12&&target>=220&&guest->status().latency.music==target&&
               host->status().latency.music==target;
    },8));
    std::cout<<"Queued music on loopback, initial "<<initial<<" ms, common budget "
             <<h.backing.targetMs.load()<<" ms after arrival feedback\n";
}

void highPing(){
    Endpoints h,g;
    h.backing.outputMs=22;g.backing.outputMs=57;
    auto host=Room::host(networks(true).front(),L"Local",h.backing,{},0,false,RoomMode::Karaoke,h.io());
    REQUIRE(eventually([&]{return host->status().live;}));
    Music music;
    music.order=std::make_shared<Queue>(Queue{{L"Beat",L"Test",60,77}});
    music.playing=true;
    host->publish(music);
    test::SlowLink slow;
    auto guest=Room::join(slow.connectRoom(host->status().invite),L"Remote",1,true,&g.backing,{},0,{},g.io());
    REQUIRE(eventually([&]{return guest->status().live&&guest->status().latency.rtt>=275;},10));
    REQUIRE(guest->setMicrophone(true)&&host->setMicrophone(true));
    REQUIRE(eventually([&]{
        auto a=host->status(),b=guest->status();
        return a.people.size()==2&&b.people.size()==2&&a.people[1].mic&&b.people[0].mic&&
               a.latency.music==b.latency.music&&a.latency.music>=235&&a.latency.extra+22==a.latency.music;
    },8));
    auto lag=host->status().latency;
    REQUIRE(lag.music==h.backing.targetMs&&lag.extra>200);
    h.speak();g.speak(660);
    unsigned due=timing::frameAt(now())+lag.music*48;
    float pcm[timing::packet*2]{};
    for(unsigned i=0;i<timing::packet;++i)pcm[i*2]=pcm[i*2+1]=.25f*std::sin(.06544985f*i);
    REQUIRE(h.backing.push(pcm,timing::packet,{due,12}));
    REQUIRE(eventually([&]{return g.backing.available()>=timing::packet;}));
    AudioPipe::Stamp stamp;
    REQUIRE(g.backing.read(pcm,timing::packet,&stamp)==timing::packet);
    REQUIRE(stamp.generation==12&&due-stamp.due>0&&due-stamp.due<timing::packet);
    // Feed the decoded audio through the same scheduler used by the
    // guest's device. Both ends of this test share an actual clock.
    // Measure phase at the scheduled beat, including codec lookahead.
    MusicPlayout remote;
    REQUIRE(remote.push(pcm,stamp.due));
    float heard[960];
    REQUIRE(remote.mix(heard,480,stamp.due-480)==0);
    REQUIRE(remote.mix(heard,480,due)==480);
    double dot=0,expected=0,actual=0;
    for(unsigned i=0;i<480;++i){
        double reference=.25*std::sin(.06544985*i);
        dot+=reference*heard[i*2];
        expected+=reference*reference;actual+=heard[i*2]*heard[i*2];
    }
    double correlation=dot/std::sqrt(expected*actual);
    REQUIRE(correlation>.92);
    // The first rendered block may contain only the leading samples of
    // the codec's lookahead. Wait for actual speech at each endpoint.
    REQUIRE(eventually([&]{return h.heard();}));
    REQUIRE(eventually([&]{return g.heard();}));

    // Join a listener with a shorter device queue and no link delay.
    // Measure the real delivery budget before the two scheduled outputs,
    // with the original participants still sharing their microphones.
    Endpoints nearbyPipes;
    nearbyPipes.backing.outputMs=19;
    auto listener=Room::join(host->status().invite,L"Nearby",1,true,&nearbyPipes.backing,{},0,{},nearbyPipes.io());
    REQUIRE(eventually([&]{
        auto state=listener->status();
        return state.live&&state.people.size()==3&&state.latency.rtt>=0&&
               state.latency.music==h.backing.targetMs&&state.latency.music==guest->status().latency.music;
    }));
    constexpr unsigned batch=12;
    unsigned sent=0,matched=0,early=0;
    int minSpare=INT_MAX;
    auto next=now();
    REQUIRE(eventually([&]{
        auto time=now();
        if(sent<batch&&time>=next){
            // The oldest sample was already captured one packet ago.
            auto playAt=timing::frameAt(time)+h.backing.targetMs*48-timing::packet;
            REQUIRE(h.backing.push(pcm,timing::packet,{playAt,12}));
            ++sent;next=time+.020;
        }
        while(g.backing.available()>=timing::packet&&nearbyPipes.backing.available()>=timing::packet){
            AudioPipe::Stamp a,b;
            g.backing.read(nullptr,timing::packet,&a);
            nearbyPipes.backing.read(nullptr,timing::packet,&b);
            REQUIRE(a.due==b.due&&a.generation==12&&b.generation==12);
            auto spare=int32_t(a.due-timing::frameAt(now()))-int(g.backing.outputMs*48);
            minSpare=std::min(minSpare,spare);
            if(spare>=0)++early;
            ++matched;
        }
        return matched==batch;
    }));
    std::cout<<"Nearby and delayed guests shared "<<matched<<" timestamps, "<<early
             <<" packets arrived ahead of the slower device queue, minimum margin "<<minSpare/48.<<" ms.\n";
    REQUIRE(early>=batch/2);
    // A positive correction changes just one guest's PCM and lyric
    // deadlines. A nearby guest still receives the original host stamp.
    REQUIRE(!host->setMusicOffset(40)&&!host->musicOffset()&&!guest->musicOffset());
    REQUIRE(guest->setMusicOffset(40)&&guest->musicOffset()==40);
    REQUIRE(eventually([&]{
        auto target=h.backing.targetMs.load();
        return guest->status().latency.music==target+40&&listener->status().latency.music==target;
    }));
    REQUIRE(host->microphone()&&guest->microphone()&&!listener->microphone());
    due=timing::frameAt(now())+h.backing.targetMs*48;
    REQUIRE(h.backing.push(pcm,timing::packet,{due,13}));
    REQUIRE(eventually([&]{return g.backing.available()&&nearbyPipes.backing.available();}));
    AudioPipe::Stamp nearBeat;
    REQUIRE(g.backing.read(nullptr,timing::packet,&stamp)==timing::packet);
    REQUIRE(nearbyPipes.backing.read(nullptr,timing::packet,&nearBeat)==timing::packet);
    REQUIRE(stamp.generation==13&&nearBeat.generation==13&&stamp.due-nearBeat.due==40*48);
    REQUIRE(host->setMicrophone(false)&&guest->setMicrophone(false));
    REQUIRE(eventually([&]{
        auto a=host->status(),b=guest->status();
        return a.member(b.me)&&!a.member(b.me)->mic&&b.member(a.me)&&!b.member(a.me)->mic;
    }));
    REQUIRE(h.backing.targetMs>=235);
    // The clock includes the actual audio endpoint, not packet arrival.
    music.position=12.335;
    auto audible=now()+h.backing.targetMs*.001;
    host->publish(music,{},Audio::Presentation{12.345,audible});
    REQUIRE(eventually([&]{return guest->status().presentation.wall>0;}));
    auto remoteClock=guest->status();
    REQUIRE(std::abs(remoteClock.presentation.sourceEnd-12.345)<.001);
    REQUIRE(std::abs(remoteClock.presentation.wall-audible-.040)<.1);
    REQUIRE(std::abs(remoteClock.presentation.wall-remoteClock.updated-(audible-host->status().updated)-.040)<.005);
    REQUIRE(guest->setMusicOffset(0));
    REQUIRE(eventually([&]{return guest->status().latency.music==h.backing.targetMs.load();}));
    std::cout<<"Delayed loopback, both mics live, measured RTT "<<lag.rtt<<" ms, music target "
             <<lag.music<<" ms, added host delay "<<lag.extra<<" ms, scheduled PCM correlation "<<correlation<<'\n';
}

void asymmetricLinks(){
    // Both connections report roughly the same RTT. Their opposite
    // directional delays bias the estimated clocks in opposite directions.
    Endpoints h,a,b;
    auto host=Room::host(networks(true).front(),L"Reference",h.backing,{},0,false,RoomMode::Karaoke,h.io());
    REQUIRE(eventually([&]{return host->status().live;}));
    Music music;
    music.order=std::make_shared<Queue>(Queue{{L"Beat",L"Test",60,7}});
    music.playing=true;
    REQUIRE(host->publish(music));
    test::SlowLink down,up;
    auto invite=host->status().invite;
    auto late=Room::join(down.connectRoom(invite,210,90),L"Late",1,true,&a.backing,{},0,{},a.io());
    auto early=Room::join(up.connectRoom(invite,90,210),L"Early",1,true,&b.backing,{},0,{},b.io());
    auto ready=[&](int adjustment){
        auto x=late->status().latency,y=early->status().latency;
        auto target=h.backing.targetMs.load();
        return x.rtt>=290&&y.rtt>=290&&x.correction==-adjustment&&y.correction==adjustment&&
               x.music+adjustment==target&&y.music==target+adjustment;
    };
    REQUIRE(eventually([&]{return ready(0);},10));
    auto compare=[&](unsigned marker,int adjustment){
        auto wall=now()+h.backing.targetMs.load()*.001;
        music.position=double(marker);
        REQUIRE(host->publish(music,{},Audio::Presentation{double(marker),wall}));
        // Both ends share a *real* local clock in this fixture. The guest
        // must translate the same host sample into a local presentation time.
        REQUIRE(eventually([&]{
            return late->status().presentation.sourceEnd==marker&&early->status().presentation.sourceEnd==marker;
        }));
        auto x=(late->status().presentation.wall-wall)*1000;
        auto y=(early->status().presentation.wall-wall)*1000;
        std::cout<<"Asymmetric loopback 210/90 and 90/210 ms, correction +/-"<<adjustment
                 <<" ms, measured guest deadlines relative to host "<<x<<" / "<<y<<" ms\n";
        REQUIRE(std::abs(x-(60-adjustment))<30&&std::abs(y+(60-adjustment))<30);
        float pcm[timing::packet*2]{};
        auto due=timing::frameAt(now())+h.backing.targetMs*48;
        REQUIRE(h.backing.push(pcm,timing::packet,{due,marker}));
        REQUIRE(eventually([&]{return a.backing.available()&&b.backing.available();}));
        AudioPipe::Stamp sa,sb;
        REQUIRE(a.backing.read(nullptr,timing::packet,&sa)==timing::packet);
        REQUIRE(b.backing.read(nullptr,timing::packet,&sb)==timing::packet);
        REQUIRE(sa.generation==marker&&sb.generation==marker&&int32_t(sb.due-sa.due)==2*adjustment*48);
    };
    compare(1,0);
    REQUIRE(late->setMusicOffset(-60)&&early->setMusicOffset(60));
    REQUIRE(eventually([&]{return ready(60);},8));
    compare(2,60);
    REQUIRE(late->setMusicOffset(0)&&early->setMusicOffset(0));
    REQUIRE(eventually([&]{return ready(0);}));
}

void rehost(){
    Endpoints local;
    auto net=networks(true).front();
    auto open=[&]{return Room::host(net,L"Host",local.backing,{},0,false,RoomMode::Karaoke,local.io());};
    auto host=open();
    REQUIRE(eventually([&]{return host->status().live;}));
    REQUIRE(host->setMicrophone(true)&&host->microphone());
    host->requestStop();
    REQUIRE(!host->microphone()&&!host->setMicrophone(true));
    // The previous object can still be queued for destruction when a
    // second host is created on the same playback pipe.
    auto next=open();
    REQUIRE(eventually([&]{return next->status().live;}));
    host.reset();
    REQUIRE(next->status().live&&!next->microphone());
    next.reset();
    REQUIRE(!local.backing.active&&local.backing.targetMs==0);
}
void ordinary(){
    Endpoints local,remote;
    auto host=Room::host(networks(true).front(),L"Host",local.backing,{},0,false,RoomMode::Listen,local.io());
    REQUIRE(eventually([&]{return host->status().live;}));
    auto guest=Room::join(host->status().invite,L"Mai",1,true,&remote.backing,{},0,{},remote.io());
    REQUIRE(eventually([&]{return guest->status().live;}));
    for(auto room:{host.get(),guest.get()}){
        REQUIRE(!room->setMicrophone(true)&&!room->microphone()&&!room->setMonitor(true));
        REQUIRE(!room->sing(1,Turn::Open));
    }
    REQUIRE(!guest->setMusicOffset(-30)&&!guest->musicOffset());
    REQUIRE(!guest->suggest({L"Test",L"Music",120},L"abc012345_9",Placement::End,Singing::Solo));
    REQUIRE(local.backing.targetMs==0);
}

void registrationCapacity(){
    Endpoints h,g;
    auto host=Room::host(networks(true).front(),L"Host",h.backing,{},0,false,RoomMode::Karaoke,h.io());
    REQUIRE(eventually([&]{return host->status().live;}));
    REQUIRE(host->requireApproval(true));
    auto songs=std::make_shared<Queue>();
    std::vector<Registration> turns;
    for(unsigned i=1;i<=maxTurns+1;++i){
        songs->push_back({L"Song",L"Test",120,i});
        if(i>1&&i<=maxTurns)turns.push_back({i,1,Singing::Solo});
    }
    Music m;
    m.order=songs;host->publish(m,turns);
    auto guest=Room::join(host->status().invite,L"Singer",1,true,&g.backing,{},0,{},g.io());
    REQUIRE(eventually([&]{return guest->status().live&&guest->status().music.current();}));
    REQUIRE(!guest->reserveTurn());
    REQUIRE(guest->suggest({L"Break",L"Test",90},L"abc012345_0"));
    REQUIRE(eventually([&]{return host->status().requests.size()==1;}));
    REQUIRE(host->status().turnAvailable());
    REQUIRE(guest->suggest({L"Duet",L"Test",90},L"abc012345_1",Placement::End,Singing::Duet));
    REQUIRE(eventually([&]{return host->status().requests.size()==2;}));
    auto duet=host->status().requests.back();
    REQUIRE(!host->reserveTurn()&&!host->sing(maxTurns+1,Turn::Open));
    REQUIRE(host->decide(duet.id,true));
    REQUIRE(!host->reserveTurn()&&!host->sing(maxTurns+1,Turn::Register));
    auto approved=std::make_shared<Queue>(*songs);
    auto added=duet.song;added.key=maxTurns+2;approved->push_back(added);
    Registration reg{added.key,duet.member,duet.singing};
    m.order=approved;host->publish(m,{&reg,1});
    REQUIRE(eventually([&]{return guest->status().music.singers(added.key)==Singers{duet.member,0,true};}));
    REQUIRE(host->status().music.karaoke.turns.size()==maxTurns&&!host->reserveTurn());
    REQUIRE(host->sing(added.key,Turn::Join)); // A duet partner uses the same slot.
    REQUIRE(host->sing(2,Turn::Clear)&&host->reserveTurn()&&!host->reserveTurn());
    REQUIRE(!host->sing(2,Turn::Register));
    reg={maxTurns+1,1,Singing::Solo};
    host->publish(m,{&reg,1});
    REQUIRE(host->status().music.singers(maxTurns+1).lead==1);
    REQUIRE(host->sing(3,Turn::Clear)&&host->status().turnAvailable());
    guest.reset();
    REQUIRE(eventually([&]{return host->status().people.size()==1;}));

    // Only the host can select an occurrence outside the published window.
    auto library=std::make_shared<Queue>();
    for(unsigned i=0;i<=maxQueue;++i)library->push_back({L"Long",L"Test",60,i+1000});
    m.order=library;host->publish(m);
    auto key=library->back().key;
    REQUIRE(host->status().music.order->back().key!=key);
    REQUIRE(host->sing(key,Turn::Open)&&!host->sing(key+1,Turn::Open));
    m.cursor=maxQueue;host->publish(m);
    REQUIRE(host->status().music.onStage()==Singers{1,0,true});
    std::cout<<"Music-only requests, last-slot reservation, approval and long queue turns OK\n";
}
void room(){
    Endpoints h,a,b;
    h.backing.outputMs=25;a.backing.outputMs=35;b.backing.outputMs=128;
    auto host=Room::host(networks(true).front(),L"Host",h.backing,{},0,false,RoomMode::Karaoke,h.io());
    REQUIRE(eventually([&]{return host->status().live;}));
    auto invite=host->status().invite;
    auto first=Room::join(invite,L"Mai",1,true,&a.backing,{},0,{},a.io());
    REQUIRE(eventually([&]{return first->status().live;}));
    auto second=Room::join(invite,L"Linh",1,true,&b.backing,{},0,{},b.io());
    auto synced=[&]{
        auto lag=host->status().latency;
        return lag.rtt>=0&&lag.music>=172&&lag.extra==lag.music-25&&
               first->status().latency.music==lag.music&&second->status().latency.music==lag.music;
    };
    REQUIRE(eventually(synced));
    // Simulate Windows changing the guest's default output mid-session.
    // The other two endpoints must pick up its longer queue as well.
    b.backing.outputMs=258;
    REQUIRE(eventually([&]{return synced()&&host->status().latency.music>=302;}));
    unsigned mai=first->status().me,linh=second->status().me;
    REQUIRE(mai>1&&linh>mai);
    Music m;
    auto songs=std::make_shared<Queue>(Queue{{L"Now",L"Test",120,11},{L"Same",L"Test",90,12},
                                            {L"Same",L"Test",90,13},{L"Four",L"Test",70,14}});
    m.order=songs;
    host->publish(m);
    REQUIRE(eventually([&]{return first->status().music.current()&&second->status().music.current();}));
    REQUIRE(first->sing(12,Turn::Open));
    REQUIRE(eventually([&]{return second->status().music.singers(12)==Singers{mai,0,true};}));
    REQUIRE(!second->sing(12,Turn::Assign,linh)&&!second->sing(12,Turn::Pair,linh));
    REQUIRE(!second->sing(12,Turn::Solo)&&!second->sing(12,Turn::Leave));
    REQUIRE(second->sing(12,Turn::Join));
    REQUIRE(eventually([&]{return first->status().music.singers(12)==Singers{mai,linh};}));
    REQUIRE(!host->sing(12,Turn::Join));
    REQUIRE(second->sing(13,Turn::Register));
    REQUIRE(eventually([&]{return host->status().music.singers(13)==Singers{linh};}));
    REQUIRE(host->sing(14,Turn::Open));
    REQUIRE(eventually([&]{return first->status().music.singers(14).open&&second->status().music.singers(14).open;}));
    // Each client saw a free spot. Only one can win the race on the host.
    first->sing(14,Turn::Join);second->sing(14,Turn::Join);
    REQUIRE(eventually([&]{
        auto pair=host->status().music.singers(14);
        return (pair.partner==mai||pair.partner==linh)&&!pair.open&&
        first->status().music.singers(14)==pair&&second->status().music.singers(14)==pair;
    }));
    for(auto r:{host.get(),first.get(),second.get()})REQUIRE(!r->microphone()&&!r->monitoring());
    REQUIRE(host->sing(14,Turn::Clear)&&!host->sing(11,Turn::Clear));
    REQUIRE(host->sing(14,Turn::Assign,linh)&&host->sing(14,Turn::Pair,mai));
    REQUIRE(!host->sing(14,Turn::Pair,linh)&&!host->sing(1000,Turn::Open));
    auto reordered=std::make_shared<Queue>(*songs);
    std::swap(reordered->at(1),reordered->at(2));
    m.order=reordered;m.cursor=2;
    host->publish(m);
    REQUIRE(eventually([&]{return first->status().music.onStage()==Singers{mai,linh}&&
                                 second->status().music.onStage()==Singers{mai,linh};}));
    REQUIRE(host->status().music.singers(13)==Singers{linh});
    REQUIRE(host->requireApproval(true));
    REQUIRE(eventually([&]{return !first->status().can(AddSongs);}));
    REQUIRE(first->suggest({L"Requested",L"Test",134},L"abc012345_9",Placement::Next,Singing::Duet));
    REQUIRE(eventually([&]{return host->status().requests.size()==1&&second->status().requests.size()==1;}));
    auto request=host->status().requests.front();
    REQUIRE(request.singing==Singing::Duet&&!request.direct&&request.member==mai);
    REQUIRE(second->status().requests.front().singing==Singing::Duet);
    // A second singer can request their own copy of the same recording.
    // Withdrawing it must leave the first singer's placement and mode intact.
    REQUIRE(first->suggest(request.song,request.video,Placement::End,Singing::Solo));
    REQUIRE(eventually([&]{return first->status().response==Response::Duplicate;}));
    REQUIRE(second->suggest(request.song,request.video,Placement::End,Singing::Solo));
    REQUIRE(eventually([&]{return second->status().requests.size()==2;}));
    auto solo=second->status().requests.back();
    REQUIRE(solo.id!=request.id&&solo.singing==Singing::Solo&&solo.member==linh&&!solo.direct);
    REQUIRE(!second->withdraw(request.id)&&second->withdraw(solo.id));
    REQUIRE(eventually([&]{
        auto pending=host->status().requests;
        return pending.size()==1&&pending.front()==request;
    }));
    REQUIRE(!host->decide(request.id,true,true)&&host->decide(request.id,true));
    auto approved=std::make_shared<Queue>(*reordered);
    auto entry=request.song;entry.key=15;approved->push_back(entry);
    Registration registration{15,request.member,request.singing};
    m.order=approved;host->publish(m,{&registration,1});
    REQUIRE(eventually([&]{return second->status().music.singers(15)==Singers{mai,0,true};}));
    REQUIRE(host->setAccess(linh,0));
    REQUIRE(eventually([&]{return !second->status().can(RequestSongs);}));
    REQUIRE(!second->sing(15,Turn::Join)&&second->sing(12,Turn::Leave));
    REQUIRE(eventually([&]{return host->status().music.onStage()==Singers{mai,0,true};}));
    std::cout<<"Registration, duet contention, moderation and duplicate queue entries OK\n";

    // With no music playing, a member with no queue permissions can speak
    // at any time. Only stereo test pipes are installed, never a device.
    REQUIRE(second->setMicrophone(true));
    REQUIRE(eventually([&]{return first->status().member(linh)&&first->status().member(linh)->mic;}));
    b.speak();
    REQUIRE(eventually([&]{return h.heard();}));
    REQUIRE(eventually([&]{return a.heard();}));
    REQUIRE(!b.heard());
    REQUIRE(!a.backing.available()&&!b.backing.available());
    REQUIRE(second->setMonitor(true));
    b.speak();
    REQUIRE(eventually([&]{return b.heard();}));
    REQUIRE(second->setMonitor(false)&&second->microphone());
    // Consume the last monitored utterance at both peers, then verify
    // that disabling self-monitoring leaves a new utterance on the wire.
    REQUIRE(eventually([&]{return h.heard();}));
    REQUIRE(eventually([&]{return a.heard();}));
    b.output.clear();
    b.speak(740);
    REQUIRE(eventually([&]{return h.heard();}));
    REQUIRE(eventually([&]{return a.heard();}));
    REQUIRE(!b.heard()&&!second->monitoring()&&second->microphone());
    REQUIRE(second->setMicrophone(false)&&!second->monitoring());
    REQUIRE(eventually([&]{return !first->status().member(linh)->mic;}));
    b.speak(); // speech while muted must not be sent on the next unmute
    REQUIRE(second->setMicrophone(true));
    REQUIRE(first->setMicrophone(true)&&host->setMicrophone(true));
    REQUIRE(eventually([&]{return host->status().member(mai)->mic&&host->status().member(linh)->mic&&
                                 first->status().member(1)->mic&&second->status().member(mai)->mic;}));
    REQUIRE(eventually(synced));
    Sleep(100);
    h.output.clear();a.output.clear();b.output.clear();
    Sleep(60);
    REQUIRE(!h.heard()&&!a.heard()&&!b.heard());
    a.speak(580);b.speak(790);h.speak(350);
    for(auto listener:{&h,&a,&b})REQUIRE(eventually([&]{return listener->heard();}));
    REQUIRE(host->setMicrophone(false)&&first->microphone()&&second->microphone());
    m.playing=true;host->publish(m);
    REQUIRE(eventually(synced));
    float beat[timing::packet*2]{};
    beat[0]=beat[1]=.52f;
    auto due=timing::frameAt(now())+h.backing.targetMs*48;
    REQUIRE(h.backing.push(beat,timing::packet,{due,42}));
    REQUIRE(eventually([&]{return a.backing.available()&&b.backing.available();}));
    AudioPipe::Stamp sa,sb;
    a.backing.read(beat,timing::packet,&sa);b.backing.read(beat,timing::packet,&sb);
    REQUIRE(sa.due==sb.due&&sa.generation==42&&sb.generation==42);
    REQUIRE(due-sa.due>0&&due-sa.due<timing::packet);
    REQUIRE(first->setMusicOffset(-200)&&first->musicOffset()==-120);
    REQUIRE(eventually([&]{
        auto target=h.backing.targetMs.load();
        return first->status().latency.music+120==target&&second->status().latency.music==target;
    }));
    due=timing::frameAt(now())+h.backing.targetMs*48;
    REQUIRE(h.backing.push(beat,timing::packet,{due,43}));
    REQUIRE(eventually([&]{return a.backing.available()&&b.backing.available();}));
    a.backing.read(nullptr,timing::packet,&sa);b.backing.read(nullptr,timing::packet,&sb);
    REQUIRE(sb.due-sa.due==120*48&&sa.generation==43&&sb.generation==43);
    REQUIRE(first->microphone()&&second->microphone()&&first->setMusicOffset(0));
    REQUIRE(eventually(synced));
    REQUIRE(host->sing(12,Turn::Pair,linh));
    first.reset();
    REQUIRE(eventually([&]{auto state=second->status();return state.people.size()==2&&
        state.music.onStage()==Singers{linh,0,true}&&!state.music.singers(15).lead;}));
    REQUIRE(second->microphone()&&second->setMusicOffset(20));
    host.reset();
    REQUIRE(eventually([&]{return !second->status().live&&!second->microphone();}));
    REQUIRE(!second->musicOffset()&&!second->setMusicOffset(10));
    REQUIRE(!h.backing.active&&h.backing.targetMs==0);
    std::cout<<"Concurrent Opus microphones, mute, monitor, relay, common music time and disconnect OK\n";
}
}
int main(){
    try{
        clocks();arrivalFeedback();lyricTiming();discontinuity();timingChanges();monitorSession();
        simulate(100,100,19,1.00012);
        simulate(180,180,48,.9998);
        simulate(250,250,80,1.0001);
        simulate(950,950,55,1.0001);
        simulate(165,135,36,1.);
        simulate(190,110,47,1.00012);
        simulate(190,110,47,1.00012,0,-40);
        simulate(110,190,47,1.00012,0,40);
        simulate(150,150,111,1.00024,200);
        simulate(150,150,26,.99976,-200);
        rehost();ordinary();registrationCapacity();room();deliveryBudget();highPing();asymmetricLinks();
    }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
