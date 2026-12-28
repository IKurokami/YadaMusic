// SPDX-License-Identifier: GPL-3.0-only
#include "lan/network.h"
#include <bcrypt.h>
#include <opus.h>
#include "lan/protocol.h"
#include "lan/voice.h"
#include "lan/playout.h"
#include "lan/audience.h"
#include <deque>
#include <unordered_set>
#include <cmath>
#include <mutex>
#include <thread>

namespace pm::lan {
using namespace wire;
namespace {
extern "C" {
    void* pm_room_create(const unsigned char* key,bool host);
    void* pm_nearby_create(const unsigned char* key,bool host);
    bool pm_nearby_keys(unsigned char* privateKey,unsigned char* publicKey);
    int pm_room_message(void*,bool write,const void* data,size_t size,void* out,size_t capacity);
    void pm_room_free(void*);
}
constexpr unsigned frame=960,sampleRate=48000;
constexpr std::string_view nearbyPrefix="\xffP";
Access required(Command c){return c==Command::Play||c==Command::Pause?PlayPause:SkipSongs;}
std::string number(unsigned id){
    return std::string(reinterpret_cast<const char*>(&id),sizeof(id));
}
unsigned takeNumber(std::string_view& data){
    if(data.size()<sizeof(unsigned))throw std::invalid_argument("room integer");
    unsigned id{};
    std::memcpy(&id,data.data(),sizeof(id));data.remove_prefix(sizeof(id));
    return id;
}
std::string voiceData(const VoiceChat::Packet& packet){
    return number(packet.stamp)+number(packet.backing)+packet.opus;
}
struct VoiceLink {
    bool ready{};
    LinkTiming timing;
    double probeAt{},window{};
    unsigned packets{},lastTarget{},outputMs=30;
    int rtt()const{return int(std::lround(timing.rtt));}
    unsigned jitter()const{return unsigned(std::lround(timing.jitter));}
};
bool present(const Music& m,unsigned id){
    unsigned key=id&~fullArt;
    return key&&m.order&&std::ranges::find(*m.order,key,&Song::key)!=m.order->end();
}
struct Transfer {
    unsigned id{};
    Picture picture;
    size_t offset{};
};
struct Incoming {
    unsigned id{},total{};
    std::string data;
    bool append(std::string_view payload){
        unsigned key=takeNumber(payload),size=takeNumber(payload),pos=takeNumber(payload);
        if(!pos){id=key;total=size;data.clear();}
        if(!id||id!=key||total!=size||size>((id&fullArt)?maxCoverBytes:maxThumbBytes)||
           pos!=data.size()||payload.size()>pictureChunk||data.size()+payload.size()>total)return false;
        data.append(payload);return !payload.empty()||!total;
    }
};
struct Socket {
    SOCKET fd=INVALID_SOCKET;
    explicit Socket(SOCKET value):fd(value){
        u_long nonblocking=1;
        if(fd!=INVALID_SOCKET&&ioctlsocket(fd,FIONBIO,&nonblocking)){
            closesocket(fd);fd=INVALID_SOCKET;
        }
    }
    ~Socket(){if(fd!=INVALID_SOCKET)closesocket(fd);}
    Socket(const Socket&)=delete;
    Socket& operator=(const Socket&)=delete;
    bool option(int level,int name,DWORD value){
        return setsockopt(fd,level,name,reinterpret_cast<const char*>(&value),sizeof(value))==0;
    }
    bool bindTo(const Network& n){
        sockaddr_in local{};
        local.sin_family=AF_INET;
        if(!option(SOL_SOCKET,SO_EXCLUSIVEADDRUSE,TRUE)||
           (n.index&&!option(IPPROTO_IP,IP_UNICAST_IF,htonl(n.index)))||
           InetPtonW(AF_INET,n.address.c_str(),&local.sin_addr)!=1)return false;
        return bind(fd,reinterpret_cast<const sockaddr*>(&local),sizeof(local))==0;
    }
};

struct Peer {
    Socket socket;
    std::unique_ptr<void,decltype(&pm_room_free)> channel{nullptr,pm_room_free};
    std::string input,output;
    double lastReceive=now(),lastSend=now(),lastCommand{},photoWindow{},requestWindow{},deadline=now()+6;
    unsigned photoChanges{},suggestions{};
    bool authenticated{},failed{},nearby{};
    unsigned knock{},revision{};
    size_t nextSong{};
    Member member;
    VoiceLink voice;
    std::unordered_map<unsigned,Photo> portraits;
    std::deque<unsigned> needs;
    Assembly collection{1};
    bool rejected{};
    double lastCollection=-10;
    Placement placement{};
    Transfer sending;
    Peer(SOCKET fd):socket(fd){
        failed=!socket.option(IPPROTO_TCP,TCP_NODELAY,1);
    }
    bool initialize(const unsigned char* key,bool host,bool discovery){
        nearby=discovery;
        channel.reset(nearby?pm_nearby_create(key,host):pm_room_create(key,host));
        if(nearby&&!host)output=nearbyPrefix;
        return bool(channel);
    }
    void art(){
        auto& t=sending;
        if(!t.id)return;
        size_t size=t.picture?t.picture->size():0;
        std::string data=number(t.id)+number(unsigned(size))+number(unsigned(t.offset));
        auto count=std::min(size-t.offset,pictureChunk);
        if(count)data.append(*t.picture,t.offset,count);
        queue(Type::Picture,data);
        if((t.offset+=count)==size)t={};
    }
    void queue(Type type,std::string_view data={}){
        if(failed)return;
        if(data.size()+64>maxPacket||output.size()>3*maxPacket){failed=true;return;}
        std::string plain(1,char(type));
        plain.append(data);
        auto start=output.size();
        output.resize(start+2+plain.size()+64);
        int n=pm_room_message(channel.get(),true,plain.data(),plain.size(),output.data()+start+2,plain.size()+64);
        if(n<1){failed=true;return;}
        output[start]=char(n>>8);output[start+1]=char(n);
        output.resize(start+2+n);
    }
    bool flush(){
        if(failed)return false;
        if(output.empty())return true;
        int n=::send(socket.fd,output.data(),int(output.size()),0);
        if(n>0){output.erase(0,n);lastSend=now();return true;}
        return n==SOCKET_ERROR&&WSAGetLastError()==WSAEWOULDBLOCK&&now()-lastSend<3;
    }
    template<class F> bool receive(F fn,const Invitation* invite=nullptr,const unsigned char* privateKey=nullptr){
        char data[32768];
        int n=recv(socket.fd,data,sizeof(data),0);
        if(n<=0)return n==SOCKET_ERROR&&WSAGetLastError()==WSAEWOULDBLOCK;
        input.append(data,n);
        if(!channel){
            if(input.size()<2)return true;
            if(!invite)return false;
            // The prefix is outside the valid encrypted frame length range.
            if(input.starts_with(nearbyPrefix)){
                input.erase(0,nearbyPrefix.size());
                if(!privateKey||!initialize(privateKey,true,true))return false;
            }else if(!initialize(invite->key.data(),true,false))return false;
        }
        size_t offset=0;
        while(input.size()-offset>=2){
            size_t bytes=(uint8_t(input[offset])<<8)|uint8_t(input[offset+1]);
            if(bytes<17||bytes>(invite?sizeof(Portrait)+256:maxPacket))return false;
            if(input.size()-offset<2+bytes)break;
            std::string decoded(bytes,'\0');
            int len=pm_room_message(channel.get(),false,input.data()+offset+2,bytes,decoded.data(),bytes);
            if(len<1||!fn(Type(uint8_t(decoded[0])),std::string_view(decoded.data()+1,len-1)))return false;
            offset+=2+bytes;
            lastReceive=now();
        }
        input.erase(0,offset);
        return !failed;
    }
};

struct Player {
    std::unique_ptr<OpusDecoder,decltype(&opus_decoder_destroy)> decoder{opus_decoder_create(sampleRate,2,nullptr),opus_decoder_destroy};
    std::atomic<float>& gain;
    AudioPipe samples;
    AudioPipe* external;
    AudioScope* scope;
    unsigned prefill{},generation{};
    std::unique_ptr<MusicPlayout> schedule;
    std::atomic<bool> synchronized{};
    std::atomic<unsigned> clockOffset{};
    AudienceDelay audience;
    AudienceBudget budget;
    std::atomic<unsigned> listenerMs{},appliedMs{};
    std::atomic<bool> newStream{};
    timing::FrameClock clock;
    float level{};
    bool buffering=true;
    RoomOutput speaker{RoomOutput::Kind::Music,[this](float* out,unsigned n){mix(out,n);}};
    Player(std::atomic<float>& volume,AudioPipe* sink,AudioScope* analyzer):gain(volume),external(sink),scope(analyzer){}
    unsigned outputMs()const{return external?external->outputMs.load():speaker.outputMs();}
    bool start(bool vpn){
        if(!decoder)return false;
        prefill=frame*(vpn?4:2);
        return external||speaker.start();
    }
    void synchronize(unsigned offset){
        if(!external&&!schedule)schedule=std::make_unique<MusicPlayout>();
        clockOffset=offset;
        synchronized.store(true,std::memory_order_release);
    }
    void mix(float* out,unsigned count)noexcept{
        if(synchronized.load(std::memory_order_acquire)){
            if(newStream.exchange(false))audience.reset();
            unsigned first=clock.advance(timing::frameAt(now()),count);
            schedule->mix(out,count,first+(clockOffset.load()+outputMs())*48);
            audience.process(out,count,listenerMs.load(std::memory_order_relaxed));
            appliedMs.store(audience.ms(),std::memory_order_relaxed);
        }else{
            unsigned ready=samples.available();
            if(buffering&&ready<prefill)return;
            // Keep the original low-latency path for ordinary rooms.
            if(ready>prefill+frame*3)samples.read(nullptr,ready-prefill);
            auto n=samples.read(out,count);
            buffering=n<count;
        }
        if(scope&&scope->active.load(std::memory_order_relaxed))scope->push(out,count);
        float target=gain.load(std::memory_order_relaxed);
        for(unsigned i=0;i<count;++i){
            level+=std::clamp(target-level,-.003f,.003f);
            out[2*i]*=level;
            out[2*i+1]*=level;
        }
    }
    bool play(std::string_view bytes,AudioPipe::Stamp stamp={}){
        if(stamp.generation&&generation!=stamp.generation){
            if(schedule)schedule->clear();
            newStream=true;
            opus_decoder_ctl(decoder.get(),OPUS_RESET_STATE);
            generation=stamp.generation;
        }
        if(bytes.empty()||bytes.size()>1500)return false;
        float pcm[frame*2];
        if(opus_decode_float(decoder.get(),reinterpret_cast<const unsigned char*>(bytes.data()),int(bytes.size()),pcm,frame,0)!=frame)
            return false;
        if(external){external->push(pcm,frame,stamp);return true;}
        // Retry a lost local output without interrupting the room connection.
        speaker.start();
        if(stamp.generation){
            if(schedule)schedule->push(pcm,stamp.due);
        }else samples.push(pcm,frame);
        return true;
    }
};
}

struct Room::Impl {
    explicit Impl(VoiceIO io):pendingMusicId(std::move(io.musicId)),voices(std::move(io)){}
    std::mutex mutex;
    std::optional<std::wstring> pendingMusicId;
    VoiceChat voices;
    Status model;
    Member local;
    AudioScope scope;
    std::vector<Command> commands;
    std::vector<Edit> edits;
    std::vector<Collection> collections;
    Collection upload;
    size_t sent{};
    std::vector<std::pair<Type,std::string>> outgoing;
    std::vector<std::pair<unsigned,Response>> receipts;
    std::unordered_map<unsigned,Picture> images;
    std::deque<unsigned> ages;
    std::unordered_set<unsigned> wanted;
    std::vector<unsigned> pending;
    std::weak_ptr<const Queue> longOrder;
    QueueWindow window;
    std::vector<std::shared_ptr<const Queue>> retiredOrders;
    void discardDenied(){
        std::erase_if(collections,[&](auto& c){
            if(c.allowed(model.member(c.member)))return false;
            receipts.emplace_back(c.member,Response::Denied);
            retiredOrders.push_back(std::move(c.songs));
            return true;
        });
    }
    void commitMusic(Music,Audio::Presentation);
    bool dirty{};
    unsigned nextRequest=1;
    std::atomic<float> gain{};
    std::atomic<int> musicOffset{};
    std::atomic<bool> voiceChatMode{};

    // Snapshot both trims together. The decoder and audio callback never
    // run under the roster lock.
    float singerGain(unsigned id){
        std::scoped_lock guard(mutex);
        auto person=model.member(id);
        return person?person->effectiveVoiceGain(VoiceMix::Room)*person->effectiveVoiceGain(VoiceMix::Local):1.f;
    }

    // Under mutex, before the worker takes the roster or outgoing batch.
    // Starting capture never advertises a live mic. Send the state before
    // the first guest voice packet, including after a rapid off/on.
    bool announcedMic{};
    std::jthread worker; // Join before destroying any of the state it uses.
    bool syncMicrophone(){
        if(!model.live||!model.music.karaoke.interactive)return false;
        const bool live=voices.enabled();
        if(live!=announcedMic){
            announcedMic=live;
            if(model.host){model.people.front().mic=live;dirty=true;}
            else{
                std::erase_if(outgoing,[](auto& item){return item.first==Type::Microphone;});
                outgoing.emplace_back(Type::Microphone,std::string(1,char(live)));
            }
        }
        return live;
    }

    void discardOldArt(const Music& m){
        // A request may have been travelling in either direction when a
        // song was removed. Release its slot even if a reply never arrives.
        std::erase_if(wanted,[&](auto key){return !present(m,key);});
        std::erase_if(pending,[&](auto key){return !wanted.contains(key);});
    }
    Str uniqueName(View name)const{
        auto base=displayName(name),candidate=base;
        auto used=[&](const Member& other){
            return CompareStringOrdinal(other.name.c_str(),-1,candidate.c_str(),-1,TRUE)==CSTR_EQUAL;
        };
        for(int i=2;std::ranges::any_of(model.people,used)||std::ranges::any_of(model.knocks,used);++i){
            auto suffix=L" "+std::to_wstring(i);
            candidate=label(base,24-suffix.size())+suffix;
        }
        return candidate;
    }

    void cache(unsigned id,Picture data){
        wanted.erase(id);
        std::erase(ages,id);
        ages.push_back(id);images[id]=std::move(data);
        // Two high-resolution covers and a bounded set of queue thumbnails.
        auto limit=(id&fullArt)?2:96;
        int count=0;
        for(auto key:ages)if(!((key^id)&fullArt))++count;
        if(count>limit){
            auto oldest=std::ranges::find_if(ages,[&](auto key){return !((key^id)&fullArt);});
            images.erase(*oldest);ages.erase(oldest);
        }
    }
    void fail(Str error){
        std::scoped_lock guard(mutex);
        voices.enable(false);
        voices.volume(0);
        musicOffset=0;
        voiceChatMode=false;
        model.latency={};
        model.live=model.waiting=false;
        model.error=std::move(error);
        model.invite.clear();model.people.clear();model.knocks.clear();model.requests.clear();
        model.music.karaoke={};
    }
    bool rotateSinger(){
        auto& singer=model.music.karaoke.singer;
        auto it=std::ranges::find(model.people,singer,&Member::id);
        if(it==model.people.end()||model.people.size()<2)return false;
        if(++it==model.people.end())it=model.people.begin();
        singer=it->id;
        if(auto song=model.music.current())model.music.karaoke.turns.erase(song->key);
        dirty=true;
        return true;
    }
    void host(std::stop_token,Network,AudioPipe&,bool);
    void join(std::stop_token,Str,bool,AudioPipe*,std::optional<Nearby>);
    bool readGuest(Peer&,Type,std::string_view,unsigned& nextId,double time);
    bool admitGuest(Peer&,double time);
    void disconnect(unsigned id);
    void sendExtra(Peer&,const Music&,unsigned,const std::vector<Member>&);
};

bool Room::Impl::admitGuest(Peer& p,double time){
    if(!p.knock)return true;
    std::scoped_lock guard(mutex);
    if(auto person=model.member(p.knock)){
        p.member=*person;p.knock=0;dirty=true;
        p.queue(Type::Name,std::to_string(p.member.id));
        return true;
    }
    if(time>p.deadline||std::ranges::find(model.knocks,p.knock,&Member::id)==model.knocks.end()){
        p.queue(Type::Denied);p.flush();return false;
    }
    if(time-p.lastSend>2)p.queue(Type::Waiting);
    return true;
}
void Room::Impl::disconnect(unsigned id){
    std::scoped_lock guard(mutex);
    std::erase_if(model.knocks,[&](auto& m){return m.id==id;});
    model.removeSinger(id);
    std::erase_if(model.people,[&](auto& m){return m.id==id;});
    std::erase_if(model.requests,[&](auto& r){return r.member==id;});
    for(auto& r:model.requests)std::erase(r.votes,id);
    std::erase_if(edits,[&](auto& e){return e.member==id;});
    std::erase_if(collections,[&](auto& c){return c.member==id;});
    dirty=true;
}

bool Room::Impl::readGuest(Peer& p,Type type,std::string_view payload,unsigned& nextId,double time){
    if(!p.authenticated){
        if(type!=Type::Hello||!payload.empty())return false;
        p.queue(Type::Welcome);p.authenticated=true;return true;
    }
    if(type==Type::Ping&&payload.empty())return true;
    std::scoped_lock guard(mutex);
    if(!p.member.id){
        if(p.knock||type!=Type::Name||payload.empty())return false;
        size_t nameSize=uint8_t(payload.front());payload.remove_prefix(1);
        if(nameSize>96||payload.size()<nameSize)return false;
        if(model.people.size()>=maxPeople||model.knocks.size()>=4){p.queue(Type::Full);p.flush();return false;}
        Member person{nextId++,uniqueName(wide(payload.substr(0,nameSize)))};
        if(!readProfile(person,payload.substr(nameSize)))return false;
        if(model.approval)person.access&=~AddSongs;
        if(model.music.shared)person.access|=playbackAccess;
        if(p.nearby){
            p.knock=person.id;p.deadline=time+50;
            model.knocks.push_back(person);p.queue(Type::Waiting);return true;
        }
        p.member=person;
        p.queue(Type::Name,std::to_string(person.id));
        model.people.push_back(person);dirty=true;return true;
    }
    auto person=std::ranges::find(model.people,p.member.id,&Member::id);
    if(person==model.people.end())return false;
    auto reply=[&](Response result){p.queue(Type::Receipt,std::string(1,char(result)));return true;};
    if(type==Type::Microphone){
        if(!model.music.karaoke.interactive||payload.size()!=1||uint8_t(payload[0])>1)return false;
        p.voice.ready=true;
        bool sending=payload.front()!=0;
        if(!sending)voices.silence(person->id);
        if(sending!=person->mic){person->mic=p.member.mic=sending;dirty=true;}
        return true;
    }
    if(type==Type::Turn){
        auto key=takeNumber(payload);
        if(payload.size()!=1||uint8_t(payload.front())>unsigned(Turn::Leave))return false;
        auto result=model.changeTurn(person->id,key,Turn(payload.front()));
        if(result!=Response::Added)return reply(result);
        dirty=true;return true;
    }
    if(type==Type::Photo){
        if(time-p.photoWindow>=1){p.photoWindow=time;p.photoChanges=0;}
        if(++p.photoChanges>12)return reply(Response::Busy);
        if(!readProfile(*person,payload))return false;
        dirty=true;return true;
    }
    if(type==Type::Want&&payload.size()==sizeof(unsigned)){
        auto key=takeNumber(payload);
        if(!present(model.music,key)||p.needs.size()>=64||key==p.sending.id||std::ranges::find(p.needs,key)!=p.needs.end())return true;
        if(key&fullArt)p.needs.push_front(key);else p.needs.push_back(key);
        return true;
    }
    if((type==Type::Withdraw||type==Type::Vote)&&payload.size()==sizeof(unsigned)){
        auto id=takeNumber(payload);
        auto it=std::ranges::find(model.requests,id,&Suggestion::id);
        if(it==model.requests.end())return reply(Response::Stale);
        if(type==Type::Withdraw){
            if(it->member!=person->id)return reply(Response::Denied);
            model.requests.erase(it);
        }else{
            if(!(person->access&RequestSongs)||it->member==person->id)return reply(Response::Denied);
            if(!std::erase(it->votes,person->id))it->votes.push_back(person->id);
        }
        dirty=true;return true;
    }
    if(type==Type::Suggest){
        if(!(person->access&RequestSongs))return reply(Response::Denied);
        if(payload.empty()||payload.size()>1600)return false;
        if(time-p.requestWindow>=3){p.requestWindow=time;p.suggestions=0;}
        if(++p.suggestions>12||model.requests.size()>=maxRequests||std::ranges::count(model.requests,person->id,&Suggestion::member)>=5)
            return reply(Response::Busy);
        auto r=readSuggestion(payload);
        if(r.singing!=Singing::None){
            if(!model.music.karaoke.interactive)return reply(Response::Denied);
            if(!model.turnAvailable())return reply(Response::Busy);
        }
        if(std::ranges::any_of(model.requests,[&](const auto& pending){
            return pending.video==r.video&&(r.singing==Singing::None||pending.member==person->id);
        }))
            return reply(Response::Duplicate);
        r.id=nextRequest++;r.member=person->id;
        r.direct=(person->access&AddSongs)&&(r.placement!=Placement::Now||(person->access&SkipSongs));
        model.requests.push_back(std::move(r));dirty=true;
        return reply(Response::Pending);
    }
    if(type==Type::Collection){
        // Commit the selection atomically. Interrupted transfers never
        // leave a partial album in the queue, even if rights change.
        if(payload.empty()||uint8_t(payload.front())>unsigned(Placement::Now))return false;
        auto where=Placement(uint8_t(payload.front()));payload.remove_prefix(1);
        if(p.collection.queue.empty()){
            p.placement=where;p.rejected=time-p.lastCollection<1;
            p.lastCollection=time;
        }
        if(where!=p.placement)return false;
        if(!(person->access&AddSongs)||!(person->access&EditQueue)||
            (where==Placement::Now&&!(person->access&SkipSongs)))p.rejected=true;
        auto songs=p.collection.append(payload,maxCollection);
        if(!songs)return true;
        p.collection=Assembly{1};
        if(p.rejected)return reply(Response::Denied);
        if(collections.size()>=4)return reply(Response::Busy);
        if(!std::ranges::all_of(*songs,[](const Song& song){
            return validSuggestion(song,song.video)&&song.addedBy.empty()&&song.editedBy.empty();
        }))return false;
        collections.push_back({std::move(songs),where,person->id});
        return true;
    }
    if(type==Type::Edit){
        if(payload.size()>1024)return false;
        auto edit=readChange(payload);edit.member=person->id;
        if(!(person->access&required(edit.kind)))return reply(Response::Denied);
        if(edit.kind==Change::Remix||edit.kind==Change::Equalizer||edit.kind==Change::Seek)
            std::erase_if(edits,[&](auto& prior){return prior.member==person->id&&prior.kind==edit.kind;});
        if(edits.size()>=32)return reply(Response::Busy);
        edits.push_back(edit);return true;
    }
    if(type!=Type::Command||payload.size()!=1||uint8_t(payload[0])>uint8_t(Command::Next))return false;
    auto cmd=Command(payload.front());
    if(!(person->access&required(cmd)))return reply(Response::Denied);
    if(time-p.lastCommand>.10&&commands.size()<8){commands.push_back(cmd);p.lastCommand=time;}
    return true;
}

// Pace bulky data behind audio. Each peer may have at most one partially
// written image, and a queue change cancels any superseded order in flight.
void Room::Impl::sendExtra(Peer& p,const Music& music,unsigned revision,const std::vector<Member>& people){
    if(p.output.size()>pictureChunk||p.failed||!p.member.id)return;
    if(p.revision!=revision){p.revision=revision;p.nextSong=0;}
    if(music.order&&p.nextSong<music.order->size()){
        p.queue(Type::Order,order(*music.order,revision,p.nextSong));p.nextSong+=songsPerChunk;
        return;
    }
    for(auto& member:people)if(member.photo&&p.portraits[member.id]!=member.photo){
        p.queue(Type::Photo,number(member.id)+wire::profile(member));p.portraits[member.id]=member.photo;
        return;
    }
    if(!p.sending.id&&!p.needs.empty()){
        std::scoped_lock guard(mutex);
        for(auto it=p.needs.begin();it!=p.needs.end();){
            unsigned key=*it;
            if(auto entry=images.find(key);entry!=images.end()){
                p.sending={key,entry->second};
                p.needs.erase(it);break;
            }
            if(!present(model.music,key)){it=p.needs.erase(it);continue;}
            if(wanted.size()<96&&wanted.insert(key).second)pending.push_back(key);
            ++it;
        }
    }
    p.art();
}

void Room::Impl::host(std::stop_token stop,Network network,AudioPipe& source,bool discoverable){
    Winsock ws;
    if(!ws.ready)return fail(L"Windows networking is unavailable.");
    auto adapters=networks(network.link==Link::Loopback);
    if(std::ranges::find(adapters,network)==adapters.end())return fail(L"Network changed. Pick an active network.");
    Socket listener(socket(AF_INET,SOCK_STREAM,IPPROTO_TCP));
    sockaddr_in address{};
    int len=sizeof(address);
    if(!listener.bindTo(network)||listen(listener.fd,maxPeople)!=0||
       getsockname(listener.fd,reinterpret_cast<sockaddr*>(&address),&len)!=0)
        return fail(L"Couldn’t open a room on this network.");
    Invitation invite{network.address,ntohs(address.sin_port)};
    if(BCryptGenRandom(nullptr,invite.key.data(),ULONG(invite.key.size()),BCRYPT_USE_SYSTEM_PREFERRED_RNG)!=0)
        return fail(L"Couldn’t create a private invite.");
    Nearby listing{local.name,network.address,network.name,invite.port,1};
    std::array<unsigned char,32> privateKey{};
    std::unique_ptr<Beacon> beacon;
    if(discoverable&&pm_nearby_keys(privateKey.data(),listing.publicKey.data())){
        beacon=std::make_unique<Beacon>(network);
        if(beacon->fd==INVALID_SOCKET)beacon.reset();
    }
    std::unique_ptr<OpusEncoder,decltype(&opus_encoder_destroy)> encoder(
        opus_encoder_create(sampleRate,2,OPUS_APPLICATION_AUDIO,nullptr),opus_encoder_destroy);
    if(!encoder||opus_encoder_ctl(encoder.get(),OPUS_SET_BITRATE(160000))<0)
        return fail(L"Couldn’t start audio sharing.");
    std::vector<Member> people{local};
    std::vector<Suggestion> inbox;
    bool karaoke{};
    {
        std::scoped_lock guard(mutex);
        karaoke=model.music.karaoke.interactive;
        model.invite=invite.format();model.address=network.address;model.network=network.name;
        model.me=1;model.people=people;model.live=true;model.advertising=bool(beacon);
    }
    std::vector<std::unique_ptr<Peer>> peers;
    Music previous;
    unsigned nextId=2,revision=0;
    double lastClock=0,checkNetwork=now()+2,announceAt=0;
    bool changed=true;
    Latency latency;
    timing::RoomDelay roomDelay;
    AudienceBudget audience;
    unsigned generation=0;
    int lookahead=0;
    if(opus_encoder_ctl(encoder.get(),OPUS_GET_LOOKAHEAD(&lookahead))!=OPUS_OK)
        return fail(L"Couldn’t read the audio encoder delay.");
    // Send a new mic's roster change before its first frame, even when
    // the announcement and the voice arrived in a single socket read.
    std::vector<std::pair<unsigned,std::string>> speaking;
    auto relay=[&](unsigned sender,std::string_view packet){
        // Sender IDs come from admitted connections, never from the wire.
        speaking.emplace_back(sender,number(sender).append(packet));
    };
    auto voiceFrame=[&](Peer& p,std::string_view packet,double time){
        auto& link=p.voice;
        if(!link.ready||!p.member.mic||packet.size()<9||packet.size()>520)return false;
        if(time-link.window>=1){link.window=time;link.packets=0;}
        if(++link.packets>125)return true;
        auto opus=packet;
        auto stamp=takeNumber(opus),backing=takeNumber(opus);
        int elapsed=int(VoiceChat::tick()-stamp);
        if(elapsed>1200||elapsed< -100-timing::maxMusicOffset||backing>timing::maxDelay)return true;
        const bool vc=voiceChatMode.load(std::memory_order_relaxed);
        auto delay=vc?0u:source.appliedMs.load();
        auto wait=timing::voiceWait(elapsed,vc?0u:backing,int(delay),link.jitter(),voices.outputMs());
        if(!voices.receiveGain(p.member.id,opus,wait,singerGain(p.member.id),!vc&&backing&&delay))return false;
        relay(p.member.id,packet);
        return true;
    };
    while(!stop.stop_requested()){
        speaking.clear();
        WSAPOLLFD poll[maxPeople+6]{{listener.fd,POLLRDNORM}};
        auto count=peers.size();
        for(size_t i=0;i<count;++i)poll[i+1]={peers[i]->socket.fd,POLLRDNORM};
        if(WSAPoll(poll,ULONG(count+1),voices.enabled()?3:source.active?5:25)<0||poll[0].revents&(POLLERR|POLLHUP|POLLNVAL))
            return fail(L"Room closed. Check your network.");
        if(stop.stop_requested())return;
        double time=now();
        if(time>=checkNetwork){
            checkNetwork=time+2;
            auto current=networks(network.link==Link::Loopback);
            if(std::ranges::find(current,network)==current.end())return fail(L"Room closed. The selected network disconnected.");
        }
        if(poll[0].revents&POLLRDNORM){
            sockaddr_in remote{};
            int size=sizeof(remote);
            auto fd=accept(listener.fd,reinterpret_cast<sockaddr*>(&remote),&size);
            if(fd!=INVALID_SOCKET){
                if(count>=std::size(poll)-1||!directRoute(network,remote.sin_addr))closesocket(fd);
                else peers.push_back(std::make_unique<Peer>(fd));
            }
        }
        for(size_t i=count;i>0;--i){
            auto& p=*peers[i-1];
            auto read=[&](Type type,std::string_view payload){
                try{
                    if(type==Type::Voice)return voiceFrame(p,payload,time);
                    if(type==Type::Timing&&p.voice.ready&&payload.size()==16){
                        auto& link=p.voice;
                        auto echo=takeNumber(payload),arrival=takeNumber(payload),reply=takeNumber(payload);
                        auto output=takeNumber(payload);
                        if(output>timing::maxDelay)return false;
                        if(link.timing.received(echo,arrival,reply,VoiceChat::tick())){
                            link.outputMs=output;
                            if(link.timing.samples==1)link.probeAt=time;
                        }
                        return true;
                    }
                    return readGuest(p,type,payload,nextId,time);
                }
                catch(const std::exception&){return false;}
            };
            auto events=poll[i].revents;
            if(p.failed||events&(POLLERR|POLLHUP|POLLNVAL)||time-p.lastReceive>(p.member.id||p.knock?10:5)||
               (!p.member.id&&!p.knock&&time>p.deadline)||
               !admitGuest(p,time)||((events&POLLRDNORM)&&!p.receive(read,&invite,beacon?privateKey.data():nullptr))){
                if(auto id=p.member.id?p.member.id:p.knock){voices.silence(id);disconnect(id);}
                peers.erase(peers.begin()+i-1);
            }
        }
        std::vector<std::pair<unsigned,Response>> replies;
        std::vector<std::shared_ptr<const Queue>> retired;
        Music m;
        bool transmitting;
        unsigned published{};
        Audio::Presentation presentation;
        {
            std::scoped_lock guard(mutex);
            transmitting=syncMicrophone();
            published=timing::tick(model.updated);
            presentation=model.presentation;
            if(dirty){people=model.people;inbox=model.requests;dirty=false;changed=true;}
            // Copy the singer and the roster under the same lock, including
            // when the host advances to a newly admitted guest.
            if(people.size()>1&&(changed||time-lastClock>=.2))m=model.music;
            replies.swap(receipts);
            retired.swap(retiredOrders);
        }
        if(karaoke){
            const bool playing=(changed||time-lastClock>=.2)?m.playing:previous.playing;
            unsigned base=source.outputMs,required=0,jitter=0,voiceLead=0;
            int worst=-1;
            for(auto& peer:peers)if(peer->voice.ready){
                auto& link=peer->voice;
                worst=std::max(worst,link.rtt());
                jitter=std::max(jitter,link.jitter());
                if(link.timing.samples){
                    auto lead=timing::lead(unsigned(link.rtt()),link.jitter(),link.outputMs);
                    required=std::max({required,lead,base});
                    if(peer->member.mic)
                        voiceLead=std::max(voiceLead,timing::audienceLead(unsigned(link.rtt()),link.jitter(),voices.outputMs(),false));
                }
            }
            const bool vc=voiceChatMode.load(std::memory_order_relaxed);
            auto target=roomDelay.update(required,time);
            source.targetMs=target;
            source.audienceMs=audience.update(!vc&&voiceLead&&!transmitting,voiceLead);
            latency={worst,jitter,std::max(base,target),timing::extra(target,base),required>timing::maxDelay};
            latency.audience=source.appliedMs;
            {
                std::scoped_lock guard(mutex);
                model.latency=latency;
            }
            for(auto& peer:peers)if(peer->voice.ready){
                auto& link=peer->voice;
                auto tick=VoiceChat::tick();
                if(link.timing.pending&&tick-link.timing.probe<2500)continue;
                if(time<link.probeAt&&link.lastTarget==target)continue;
                link.probeAt=time+(link.timing.samples<4?.25:1.);
                link.lastTarget=target;
                link.timing.sent(tick);
                peer->queue(Type::Timing,number(tick)+number(unsigned(link.rtt()+1))+
                            number(link.jitter())+number(target)+number(link.timing.offset));
            }
            for(int i=0;i<3&&transmitting;++i){
                const bool alignVoice=playing&&!vc;
                auto packet=voices.capture(VoiceChat::tick()-(alignVoice?latency.audience:0),alignVoice?latency.music:0);
                if(packet.opus.empty())break;
                relay(local.id,voiceData(packet));
            }
            voices.pump();
        }
        if(beacon&&(time>=announceAt||people.size()!=listing.people)){
            listing.people=unsigned(people.size());beacon->announce(listing);announceAt=time+.85;
        }
        for(auto [id,response]:replies)for(auto& p:peers)
            if(p->member.id==id)p->queue(Type::Receipt,std::string(1,char(response)));
        if(people.size()<2){
            source.active=false;changed=false;
            for(auto& p:peers)if(!p->flush())p->failed=true;
            continue;
        }
        if(stop.stop_requested())return;
        if(!source.active){
            source.clear();source.active=true;
            opus_encoder_ctl(encoder.get(),OPUS_RESET_STATE);
        }
        auto broadcast=[&](Type type,std::string_view payload){
            for(auto& p:peers)if(p->member.id)p->queue(type,payload);
        };
        if(changed||time-lastClock>=.2){
            bool seek=std::abs(m.position-previous.position)>.8;
            previous.position=m.position;
            if(changed||seek||m!=previous){
                bool newOrder=previous.order!=m.order;
                if(newOrder)++revision;
                broadcast(Type::State,snapshot(m,people,inbox,m.order&&!m.order->empty()?revision:0));
                if(newOrder&&m.order&&previous.order){
                    auto patch=queuePatch(*previous.order,*m.order,revision);
                    if(!patch.empty())for(auto& p:peers){
                        if(!p->member.id||p->revision+1!=revision||p->nextSong<previous.order->size())continue;
                        p->queue(Type::QueuePatch,patch);
                        p->revision=revision;p->nextSong=m.order->size();
                    }
                }
                if(changed)for(auto& p:peers)std::erase_if(p->portraits,[&](auto& entry){
                    auto found=std::ranges::find(people,entry.first,&Member::id);
                    return found==people.end()||!found->photo;
                });
                previous=std::move(m);
            }else if(!karaoke)broadcast(Type::Clock,Json{m.position}.dump());
            // Anchor lyrics to the host's original position sample, including
            // time spent waiting for the next room tick and network transport.
            if(karaoke){
                Json clockData{previous.position,published};
                // Keep the two original fields and the small clock envelope.
                // Source time and the actual scheduled endpoint are in ms.
                if(presentation.wall>0&&previous.current()){
                    clockData.push_back(unsigned(std::lround(std::clamp(presentation.sourceEnd,0.,604800.)*1000)));
                    clockData.push_back(timing::tick(presentation.wall));
                }
                broadcast(Type::Clock,clockData.dump());
            }
            lastClock=time;changed=false;
        }
        for(auto& [sender,packet]:speaking){
            auto who=std::ranges::find(people,sender,&Member::id);
            if(who==people.end()||!who->mic)continue;
            for(auto& dest:peers)if(dest->voice.ready&&dest->member.id!=sender&&dest->output.size()<pictureChunk)
                dest->queue(Type::Voice,packet);
        }
        // Karaoke may still have time to deliver a burst after a CPU stall.
        // Keep the original short queue for rooms without scheduled audio.
        if(!karaoke&&source.available()>frame*5)source.read(nullptr,source.available()-frame*2);
        while(!stop.stop_requested()&&source.available()>=frame){
            float samples[frame*2];
            AudioPipe::Stamp stamp;
            if(!source.readMusic(samples,frame,stamp))continue;
            if(karaoke&&stamp.generation&&int32_t(stamp.due-timing::frameAt(now()))< -int(frame))continue;
            if(karaoke&&stamp.generation&&generation!=stamp.generation){
                generation=stamp.generation;
                opus_encoder_ctl(encoder.get(),OPUS_RESET_STATE);
            }
            unsigned char encoded[1500];
            int n=opus_encode_float(encoder.get(),samples,frame,encoded,sizeof(encoded));
            if(n<0)return fail(L"Audio sharing stopped. Reopen the room.");
            std::string_view bytes{reinterpret_cast<const char*>(encoded),size_t(n)};
            if(!karaoke)broadcast(Type::Audio,bytes);
            else{
                // Compensate Opus lookahead: the first decoded sample belongs
                // this many frames before the encoder input. A headless source
                // can provide raw PCM without a WASAPI presentation stamp.
                if(!stamp.generation){
                    stamp.due=timing::frameAt(now())+latency.music*48-source.available()-frame;
                    stamp.generation=1;
                }
                auto timed=number(stamp.due-unsigned(lookahead))+number(stamp.generation);
                timed.append(bytes);
                for(auto& p:peers)if(p->member.id){
                    if(p->voice.ready)p->queue(Type::TimedAudio,timed);
                    else p->queue(Type::Audio,bytes);
                }
            }
        }
        for(auto& p:peers){
            sendExtra(*p,previous,revision,people);
            if(!p->flush())p->failed=true;
        }
    }
    if(beacon)beacon->announce(listing,true);
}

void Room::Impl::join(std::stop_token stop,Str token,bool localOnly,AudioPipe* output,std::optional<Nearby> nearby){
    Winsock ws;
    if(!ws.ready)return fail(L"Windows networking is unavailable.");
    Invitation invite;
    if(nearby){
        if(nearby->port<1024)return fail(L"Invalid room.");
        invite={nearby->address,nearby->port,nearby->publicKey};
    }else if(!invite.parse(token))return fail(L"Paste the full invite from the host.");
    sockaddr_in destination{};
    destination.sin_family=AF_INET;destination.sin_port=htons(invite.port);
    InetPtonW(AF_INET,invite.host.c_str(),&destination.sin_addr);
    auto adapters=networks(localOnly);
    auto net=std::ranges::find_if(adapters,[&](const Network& n){return directRoute(n,destination.sin_addr);});
    if(net==adapters.end())return fail(L"Join the host’s LAN or VPN first.");
    Peer host(socket(AF_INET,SOCK_STREAM,IPPROTO_TCP));
    if(!host.initialize(invite.key.data(),false,bool(nearby)))return fail(L"Couldn’t open a room connection.");
    auto fd=host.socket.fd;
    if(host.failed||!host.socket.bindTo(*net))return fail(L"Couldn’t use this network.");
    if(connect(fd,reinterpret_cast<sockaddr*>(&destination),sizeof(destination))){
        if(WSAGetLastError()!=WSAEWOULDBLOCK)return fail(L"Room unavailable. Check your network.");
        auto deadline=now()+6.;
        while(!stop.stop_requested()){
            fd_set writable{},errors{};
            FD_SET(fd,&writable);FD_SET(fd,&errors);
            timeval timeout{0,50000};
            int rc=select(0,nullptr,&writable,&errors,&timeout);
            if(rc<0||FD_ISSET(fd,&errors)||now()>deadline)
                return fail(L"Can’t reach this room. Check the invite and firewall.");
            if(FD_ISSET(fd,&writable))break;
        }
    }
    if(stop.stop_requested())return;
    Player player(gain,output,&scope);
    Status status;
    status.address=invite.host;status.network=net->name;
    host.queue(Type::Hello);host.lastReceive=now();
    double checkRoute=now()+2;
    Str issue;
    Assembly assembly;
    Incoming incoming;
    bool receivingOrder=false;
    bool voiceReady=false,clockReady=false;
    ListenerDelay listener;
    unsigned clockOffset{};
    auto hostTime=[&]{return VoiceChat::tick()+clockOffset;};
    auto commit=[&]{
        if(status.music.order&&status.music.cursor>=status.music.order->size())return false;
        if(status.music.karaoke.singer!=status.music.onStage().lead)return false;
        status.live=true;
        std::scoped_lock guard(mutex);
        if(status.music.order!=model.music.order)discardOldArt(status.music);
        // Local adjustments survive new host snapshots for this membership.
        for(auto& person:status.people)if(auto old=model.member(person.id)){
            person.localDb=old->localDb;
            person.localPercent=old->localPercent;
        }
        model=status;
        return true;
    };
    auto read=[&](Type type,std::string_view payload){
        if(!host.authenticated){
            if(type!=Type::Welcome||!payload.empty())return false;
            host.authenticated=true;
            auto handle=utf8(local.name);
            std::string identity(1,char(handle.size()));
            identity+=handle;
            // A nearby host sees the display name only until it approves.
            identity+=wire::profile(nearby?Member{}:local);
            host.queue(Type::Name,identity);
            return true;
        }
        if(type==Type::Full){issue=L"This room is full.";return false;}
        if(type==Type::Denied){issue=L"The host declined or the join request expired.";return false;}
        if(!status.me){
            if(type==Type::Waiting&&nearby){
                std::scoped_lock guard(mutex);
                model.waiting=status.waiting=true;return true;
            }
            if(type!=Type::Name||payload.empty()||payload.size()>10)return false;
            status.me=Json::parse(payload).get<unsigned>();
            status.waiting=false;
            if(nearby&&(local.photo||local.shape))host.queue(Type::Photo,wire::profile(local));
            if(!player.start(net->link==Link::Tailscale||net->link==Link::Radmin)){
                issue=L"Choose a working audio output and rejoin.";return false;
            }
            return status.me>1;
        }
        if(type==Type::State){
            auto old=status.people;
            bool wasPlaying=status.music.playing;
            unsigned revision=readSnapshot(status,payload);
#ifdef YADA_LISTEN_ONLY
            if(status.music.karaoke.interactive||status.music.karaoke.singer){
                issue=L"Open YadaMusic Full to join a karaoke room.";
                return false;
            }
#endif
            voiceChatMode=status.music.karaoke.voiceChat;
            if(wasPlaying&&!status.music.playing&&player.schedule)player.schedule->clear();
            status.presentation={};
            if(!status.member(status.me))return false;
            if(!voiceReady&&status.music.karaoke.interactive){
                // This acknowledges the optional protocol extension. Older
                // clients continue receiving ordinary stereo packets only.
                host.queue(Type::Microphone,std::string(1,0));voiceReady=true;
            }
            if(voiceReady&&!status.music.karaoke.interactive)return false;
            for(auto& prior:old)if(prior.mic){
                auto person=status.member(prior.id);
                if(!person||!person->mic)voices.silence(prior.id);
            }
            if(revision!=assembly.revision){
                assembly={revision};receivingOrder=revision!=0;
                if(!receivingOrder)status.music.order.reset();
            }
            return receivingOrder||commit();
        }
        if(type==Type::QueuePatch&&receivingOrder&&status.music.order&&assembly.queue.empty()){
            status.music.order=wire::applyPatch(*status.music.order,assembly.revision,payload);
            receivingOrder=false;return commit();
        }
        if(type==Type::Order&&receivingOrder){
            if(auto order=assembly.append(payload)){
                status.music.order=std::move(order);receivingOrder=false;
                return commit();
            }
            return true;
        }
        if(type==Type::Timing&&voiceReady&&payload.size()==20){
            auto arrival=VoiceChat::tick();
            auto sent=takeNumber(payload),sample=takeNumber(payload),variation=takeNumber(payload);
            auto target=takeNumber(payload),offset=takeNumber(payload);
            if(sample>2001||variation>2000||target>timing::maxDelay)return false;
            auto delay=player.outputMs();
            auto rtt=sample?sample-1:0;
            listener.update(target,rtt,variation,delay,now(),musicOffset.load());
            host.queue(Type::Timing,number(sent)+number(arrival)+number(VoiceChat::tick())+number(listener.outputBudget));
            if(!sample)return true;
            clockOffset=offset;
            clockReady=true;
            player.synchronize(clockOffset);
            auto base=timing::minimumLead(rtt,delay);
            auto localTarget=listener.musicTarget();
            status.latency={int(rtt),variation,localTarget,timing::extra(localTarget,base),
                            listener.overflow.target!=0,listener.correction};
            std::scoped_lock guard(mutex);model.latency=status.latency;
            return true;
        }
        if(type==Type::TimedAudio&&voiceReady){
            auto due=takeNumber(payload),generation=takeNumber(payload);
            if(!generation)return false;
            if(clockReady&&!listener.schedule(due,timing::frameAt(now())+clockOffset*48))return true;
            return player.play(payload,{due,generation});
        }
        if(type==Type::Voice&&voiceReady){
            auto sender=takeNumber(payload),stamp=takeNumber(payload),backing=takeNumber(payload);
            int elapsed=int(hostTime()-stamp);
            auto person=status.member(sender);
            if(!person||!person->mic||sender==status.me||!clockReady||elapsed>1200||
               elapsed< -100-timing::maxMusicOffset||backing>timing::maxDelay)
                return true;
            const bool vc=voiceChatMode.load(std::memory_order_relaxed);
            auto delay=vc?0u:player.appliedMs.load();
            auto wait=timing::voiceWait(elapsed,vc?0u:backing,delay?int(delay)+listener.localOffset():0,
                                        status.latency.jitter,voices.outputMs());
            return voices.receiveGain(sender,payload,wait,singerGain(sender),!vc&&backing&&delay);
        }
        if(type==Type::Audio)return (voiceReady&&!output)||player.play(payload);
        if(type==Type::Receipt&&payload.size()==1&&uint8_t(payload[0])<=uint8_t(Response::Stale)){
            std::scoped_lock guard(mutex);
            status.response=model.response=Response(payload[0]);model.receipt=++status.receipt;
            return true;
        }
        if(type==Type::Photo){
            unsigned id=takeNumber(payload);
            auto member=std::ranges::find(status.people,id,&Member::id);
            if(member==status.people.end()||!readProfile(*member,payload))return false;
            std::scoped_lock guard(mutex);
            if(auto it=std::ranges::find(model.people,id,&Member::id);it!=model.people.end()){
                it->shape=member->shape;it->photo=member->photo;
            }
            return true;
        }
        if(type==Type::Picture){
            if(!incoming.append(payload))return false;
            if(incoming.data.size()==incoming.total){
                std::scoped_lock guard(mutex);
                if(wanted.contains(incoming.id))cache(incoming.id,std::make_shared<const std::string>(std::move(incoming.data)));
                incoming={};
            }
            return true;
        }
        if(type==Type::Clock&&payload.size()<64){
            auto message=Json::parse(payload);
            status.music.position=seconds(message.at(0));status.updated=now();
            status.presentation={};
            if(clockReady&&message.size()>1){
                auto tick=timing::tick(status.updated)+clockOffset;
                if(message.size()==4){
                    auto source=message.at(2).get<unsigned>();
                    auto due=message.at(3).get<unsigned>()+unsigned(listener.localOffset());
                    auto ahead=int32_t(due-tick);
                    if(source<=604800000&&ahead<=1800)
                        status.presentation={source*.001,status.updated+std::max(-2000,ahead)*.001};
                }
                auto age=int32_t(tick-message.at(1).get<unsigned>());
                status.updated-=std::clamp(age,0,1200)*.001;
            }
            if(!receivingOrder){
                std::scoped_lock guard(mutex);
                model.music.position=status.music.position;model.updated=status.updated;
                model.presentation=status.presentation;
            }
            return true;
        }
        return false;
    };
    while(!stop.stop_requested()){
        std::vector<Command> requests;
        std::vector<std::pair<Type,std::string>> outgoingPackets;
        Collection part;
        size_t start{};
        bool transmitting;
        {
            std::scoped_lock guard(mutex);
            if(pendingMusicId){
                if(!output)player.speaker.setDevice(std::move(*pendingMusicId));
                pendingMusicId.reset();
            }
            transmitting=syncMicrophone();
            requests.swap(commands);outgoingPackets.swap(outgoing);
            if(upload.songs&&host.output.size()<pictureChunk){
                part=upload;start=sent;sent+=songsPerChunk;
                if(sent>=upload.songs->size()){upload={};sent=0;}
            }
        }
        for(auto c:requests)host.queue(Type::Command,std::string(1,char(c)));
        for(auto& [type,data]:outgoingPackets)host.queue(type,data);
        if(voiceReady){
            bool hearing=false,relayed=false;
            for(auto& person:status.people)if(person.id!=status.me&&person.mic){
                hearing=true;relayed|=person.id!=1;
            }
            auto rtt=unsigned(std::max(0,status.latency.rtt));
            // A relayed voice travelled from the other guest to the host
            // first. The shared lead covers that leg even on asymmetric routes.
            auto desired=timing::audienceLead(rtt,status.latency.jitter,voices.outputMs(),relayed);
            const bool vc=voiceChatMode.load(std::memory_order_relaxed);
            if(relayed)desired=std::max(desired,std::min(timing::maxAudience,listener.common+rtt/2+voices.outputMs()));
            player.listenerMs=player.budget.update(!vc&&hearing&&!transmitting,desired);
            unsigned actual=player.appliedMs.load();
            if(actual!=status.latency.audience){
                status.latency.audience=actual;
                std::scoped_lock guard(mutex);model.latency.audience=actual;
            }
            for(int i=0;i<3&&transmitting&&clockReady;++i){
                const bool alignVoice=status.music.playing&&!vc;
                auto heard=alignVoice?int(actual)+listener.localOffset():0;
                auto packet=voices.capture(hostTime()-unsigned(heard),alignVoice?listener.common:0);
                if(packet.opus.empty())break;
                if(host.output.size()<pictureChunk)host.queue(Type::Voice,voiceData(packet));
            }
            voices.pump();
        }
        if(part.songs)host.queue(Type::Collection,std::string(1,char(part.placement))+order(*part.songs,1,start));
        if((status.me||status.waiting)&&now()-host.lastSend>2)host.queue(Type::Ping);
        if(!host.flush())break;
        WSAPOLLFD poll{fd,POLLRDNORM};
        if(WSAPoll(&poll,1,voices.enabled()?3:(part.songs||voiceReady)?5:25)<0||poll.revents&(POLLERR|POLLHUP|POLLNVAL))break;
        if((poll.revents&POLLRDNORM)&&!host.receive(read))break;
        if(now()-host.lastReceive>8)break;
        if(now()>=checkRoute){
            if(!directRoute(*net,destination.sin_addr))return fail(L"Your network disconnected.");
            checkRoute=now()+2;
        }
    }
    if(!stop.stop_requested())fail(!issue.empty()?issue:status.live?
        L"The host ended the room or disconnected.":L"Room unavailable. Try again or ask for an invite.");
}

Room::Room(std::unique_ptr<Impl> ptr):impl(std::move(ptr)){}
Room::~Room(){requestStop();}
void Room::requestStop(){
    impl->worker.request_stop();
    std::scoped_lock guard(impl->mutex);
    impl->voices.enable(false);
    impl->musicOffset=0;
    volume(0);
    impl->scope.active=false;
}
std::unique_ptr<Room> Room::host(const Network& network,Str name,AudioPipe& source,Photo photo,unsigned shape,
                                 bool discoverable,RoomMode mode,VoiceIO voice){
    auto ptr=std::make_unique<Impl>(std::move(voice));
    ptr->model.host=true;
    ptr->local={1,displayName(name),std::move(photo),allAccess,shape%shapeCount};
#ifndef YADA_LISTEN_ONLY
    if(mode==RoomMode::Karaoke)ptr->model.music.karaoke={ptr->local.id,false,true};
#else
    if(mode!=RoomMode::Listen)throw std::invalid_argument("Only listening rooms are available in Lite");
#endif
    ptr->worker=std::jthread([s=ptr.get(),network,&source,discoverable](std::stop_token stop){
        std::scoped_lock owner(source.hostOwner);
        if(stop.stop_requested())return;
        try{s->host(stop,network,source,discoverable);}
        catch(const std::exception&){s->fail(L"Couldn’t keep the room open.");}
        source.active=false;source.targetMs=0;source.audienceMs=0;
    });
    return std::unique_ptr<Room>(new Room(std::move(ptr)));
}
std::unique_ptr<Room> Room::join(Str invite,Str name,float volume,bool localOnly,AudioPipe* output,Photo photo,unsigned shape,std::optional<Nearby> nearby,VoiceIO voice){
    auto ptr=std::make_unique<Impl>(std::move(voice));
    ptr->gain=std::clamp(volume,0.f,1.f);
    ptr->voices.volume(volume);
    ptr->local={0,displayName(name),std::move(photo),0,shape%shapeCount};
    ptr->worker=std::jthread([s=ptr.get(),invite=std::move(invite),localOnly,output,nearby](std::stop_token stop){
        try{s->join(stop,invite,localOnly,output,nearby);}
        catch(const std::exception&){s->fail(L"Invalid room data. Ask for a new invite.");}
    });
    return std::unique_ptr<Room>(new Room(std::move(ptr)));
}
Status Room::status()const{
    std::scoped_lock guard(impl->mutex);
    return impl->model;
}
size_t QueueWindow::start(size_t count,size_t cursor){
    if(count<=maxQueue)return 0;
    constexpr size_t half=maxQueue/2;
    auto first=(cursor/half)*half;
    if(first)first-=half/2;
    return std::min(first,count-maxQueue);
}
bool QueueWindow::matches(const Queue& rows,size_t cursor)const{
    if(cursor>=rows.size())return false;
    if(!keys)return first==0&&rows.size()<=maxQueue;
    return rows.size()==maxQueue&&keys->size()>maxQueue&&first<=keys->size()-maxQueue&&
           first==start(keys->size(),first+cursor)&&
           std::ranges::equal(rows,std::span(*keys).subspan(first,maxQueue),{},&Song::key);
}
bool Room::publish(Music music,std::span<const Registration> added,Audio::Presentation presentation,
                   QueueWindow window){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(!s.host)return false;
    music.karaoke=s.music.karaoke;
    if(!music.order||music.order->empty()){
        music.order.reset();music.cursor=0;window={};
        impl->longOrder.reset();
    }else if(music.order->size()>maxQueue){
        // Non-UI callers may supply a complete order. Reuse the same
        // window across transport updates and only rebuild on a boundary.
        if(music.cursor>=music.order->size()||window.keys)return false;
        auto first=QueueWindow::start(music.order->size(),music.cursor);
        bool same=impl->longOrder.lock()==music.order;
        if(same)window=impl->window;
        else{
            auto keys=std::make_shared<QueueKeys>();
            keys->reserve(music.order->size());
            for(auto& row:*music.order)keys->push_back(row.key);
            window.keys=std::move(keys);
        }
        if(same&&window.first==first)music.order=s.music.order;
        else{
            impl->longOrder=music.order;
            auto begin=music.order->begin()+first;
            music.order=std::make_shared<const Queue>(begin,begin+maxQueue);
            window.first=first;
        }
        music.cursor-=unsigned(first);
    }else{
        // Validate every occurrence on replacement, including interior
        // edits. Transport ticks reuse the same two immutable snapshots.
        if(music.order==s.music.order&&window.keys==impl->window.keys&&window.first==impl->window.first){
            if(!music.current()||(window.keys&&window.first!=QueueWindow::start(
                    window.keys->size(),window.first+music.cursor)))return false;
        }else if(!window.matches(*music.order,music.cursor))return false;
        impl->longOrder.reset();
    }
    s.updateTurns(music,added,window.keys?std::span(*window.keys):std::span<const unsigned>{});
    s.stagedTurns=0;
    impl->window=std::move(window);
    impl->commitMusic(std::move(music),presentation);
    return true;
}
void Room::refreshPlayback(Music music,Audio::Presentation presentation){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    auto song=music.current();
    if(!s.host||!song||!s.music.order)return;
    auto& order=*s.music.order;
    if(auto playing=s.music.current();playing&&playing->key==song->key)music.cursor=s.music.cursor;
    else{
        auto it=std::ranges::find(order,song->key,&Song::key);
        if(it==order.end())return;
        music.cursor=unsigned(it-order.begin());
    }
    music.order=s.music.order;
    music.karaoke=s.music.karaoke;
    // Pending additions and their reserved slots belong to the next order.
    s.updateTurns(music,{});
    impl->commitMusic(std::move(music),presentation);
}
void Room::Impl::commitMusic(Music music,Audio::Presentation presentation){
    auto& s=model;
    if(s.music.order!=music.order){
        discardOldArt(music);
        // Keep the final reference off the UI thread, including while
        // hosting alone. The network loop drops it outside the model lock.
        if(s.music.order&&s.music.order->size()>=1024)retiredOrders.push_back(s.music.order);
    }
    if(music.activity.size()>maxActivity)music.activity.resize(maxActivity);
    if(music.shared!=s.music.shared){
        for(auto& p:s.people)if(p.id!=s.me)
            p.access=music.shared?p.access|playbackAccess:p.access&~playbackAccess;
        for(auto& r:s.requests)if(r.placement==Placement::Now&&!music.shared)r.direct=false;
        commands.clear();dirty=true;
    }
    if(s.music.karaoke!=music.karaoke||s.music.order!=music.order||s.music.playing!=music.playing||s.music.cursor!=music.cursor||
       s.music.sound!=music.sound||s.music.repeat!=music.repeat||s.music.shuffled!=music.shuffled||
       s.music.filters!=music.filters||s.music.activity!=music.activity||s.music.queued!=music.queued)dirty=true;
    s.music=std::move(music);
    s.presentation=presentation;
    s.updated=now();
}
bool Room::reserveTurn(){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(!s.host||!s.turnAvailable())return false;
    ++s.stagedTurns;
    return true;
}
bool Room::sing(unsigned key,Turn action,unsigned selected){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(s.host){
        // Only the host sees the unsliced order of a very large library.
        auto& keys=impl->window.keys;
        if(s.changeTurn(s.me,key,action,selected,keys?std::span(*keys):std::span<const unsigned>{})!=Response::Added)return false;
        impl->dirty=true;
    }else{
        if(action>Turn::Leave||selected||impl->outgoing.size()>=64||
           Status(s).changeTurn(s.me,key,action)!=Response::Added)return false;
        impl->outgoing.emplace_back(Type::Turn,number(key)+char(action));
    }
    return true;
}
bool Room::nextSinger(){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    return s.host&&s.live&&s.music.karaoke.singer&&impl->rotateSinger();
}
bool Room::setVocalReduction(bool enabled,bool leadOnly){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(!s.host||!s.live||!s.music.karaoke.singer)return false;
    s.music.karaoke.reduceVocals=enabled;
    s.music.karaoke.leadOnly=enabled&&leadOnly;
    impl->dirty=true;
    return true;
}
bool Room::setVoiceChat(bool enabled){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(!s.host||!s.live||!s.music.karaoke.interactive)return false;
    if(s.music.karaoke.voiceChat!=enabled){
        s.music.karaoke.voiceChat=enabled;
        impl->voiceChatMode=enabled;
        impl->dirty=true;
    }
    return true;
}
bool Room::admit(unsigned id,bool accept,std::optional<unsigned> access){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    auto it=std::ranges::find(s.knocks,id,&Member::id);
    if(!s.host||!s.live||it==s.knocks.end()||(access&&(*access&~allAccess)))return false;
    if(accept&&s.people.size()>=maxPeople)return false;
    if(accept){
        s.people.push_back(*it);
        if(s.approval)s.people.back().access&=~AddSongs;
        else s.people.back().access|=AddSongs;
        if(s.music.shared)s.people.back().access|=playbackAccess;
        else s.people.back().access&=~playbackAccess;
        // Apply a host's explicit role before publishing the admission.
        // No first round trip with the room defaults.
        if(access)s.people.back().access=(*access&RequestSongs)?*access:*access&~AddSongs;
    }
    s.knocks.erase(it);
    return true;
}
void Room::profile(Photo photo,unsigned shape){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(!s.live||shape>=shapeCount)return;
    if(s.host){
        auto& me=s.people.front();
        me.photo=std::move(photo);me.shape=shape;impl->dirty=true;
    }else{
        std::erase_if(impl->outgoing,[](auto& item){return item.first==Type::Photo;});
        impl->outgoing.emplace_back(Type::Photo,wire::profile({0,{},std::move(photo),0,shape}));
    }
}
void Room::volume(float value){
    impl->gain=std::clamp(value,0.f,1.f);
    impl->voices.volume(value);
}
Microphone::State Room::microphoneState()const{return impl->voices.state();}
bool Room::microphone()const{return impl->voices.enabled();}
bool Room::monitoring()const{return impl->voices.monitoring();}
void Room::setVoiceBoost(VoiceBoost boost){impl->voices.setBoost(boost);}
bool Room::setSingerLevel(unsigned id,VoiceMix mix,int db){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(!s.live||!s.music.karaoke.interactive||id==s.me||impl->worker.get_stop_token().stop_requested())return false;
    if(mix==VoiceMix::Room&&!s.host)return false;
    auto person=std::ranges::find(s.people,id,&Member::id);
    if(person==s.people.end())return false;
    auto& value=mix==VoiceMix::Room?person->voiceDb:person->localDb;
    auto& percent=mix==VoiceMix::Room?person->voicePercent:person->localPercent;
    db=std::clamp(db,-Member::maxVoiceDb,Member::maxVoiceDb);
    if(value!=db||percent!=-1){
        value=db;percent=-1;
        if(mix==VoiceMix::Room)impl->dirty=true;
    }
    return true;
}
bool Room::setSingerPercent(unsigned id,VoiceMix mix,int percent){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(!s.live||!s.music.karaoke.interactive||id==s.me||impl->worker.get_stop_token().stop_requested())return false;
    if(mix==VoiceMix::Room&&!s.host)return false;
    auto person=std::ranges::find(s.people,id,&Member::id);
    if(person==s.people.end())return false;
    auto& dbValue=mix==VoiceMix::Room?person->voiceDb:person->localDb;
    auto& pctValue=mix==VoiceMix::Room?person->voicePercent:person->localPercent;
    percent=std::clamp(percent,0,Member::maxVoicePercent);
    int db=percent<=0?-Member::maxVoiceDb:std::clamp(int(std::lround(20.f*std::log10(percent*.01f))),-Member::maxVoiceDb,Member::maxVoiceDb);
    int storedPct=percent==100?-1:percent;
    if(storedPct!=pctValue||db!=dbValue){
        pctValue=storedPct;dbValue=db;
        if(mix==VoiceMix::Room)impl->dirty=true;
    }
    return true;
}
float Room::micPeak()const{return impl->voices.micPeak();}
int Room::musicOffset()const{return impl->musicOffset.load();}
bool Room::setMusicOffset(int ms){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(s.host||!s.live||!s.music.karaoke.interactive||impl->worker.get_stop_token().stop_requested())return false;
    impl->musicOffset=std::clamp(ms,-timing::maxMusicOffset,timing::maxMusicOffset);
    return true;
}
bool Room::setMonitor(bool on,float gain){
    std::scoped_lock guard(impl->mutex);
    return impl->voices.monitor(on,gain);
}
void Room::setDevices(std::wstring musicId,std::wstring voiceId,std::wstring micId){
    std::scoped_lock guard(impl->mutex);
    if(impl->worker.get_stop_token().stop_requested())return;
    if(!impl->model.host)impl->pendingMusicId=std::move(musicId);
    impl->voices.setDevices(std::move(voiceId),std::move(micId));
    impl->syncMicrophone();
}
bool Room::setMicrophone(bool on){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(on&&(!s.live||!s.music.karaoke.interactive||impl->worker.get_stop_token().stop_requested()))return false;
    if(!impl->voices.enable(on))return false;
    impl->syncMicrophone();
    return true;
}
AudioScope& Room::visualizer()noexcept{return impl->scope;}
void Room::send(Command c){
    std::scoped_lock guard(impl->mutex);
    if(!impl->model.host&&impl->model.can(required(c))&&impl->commands.size()<8)
        impl->commands.push_back(c);
}
std::vector<Command> Room::takeCommands(){
    std::scoped_lock guard(impl->mutex);
    if(!impl->model.host)return {};
    return std::exchange(impl->commands,{});
}
bool Room::edit(Edit edit){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(s.host||!s.can(required(edit.kind))||impl->outgoing.size()>=64)return false;
    impl->outgoing.emplace_back(Type::Edit,change(edit));
    return true;
}
std::vector<Edit> Room::takeEdits(){
    std::scoped_lock guard(impl->mutex);
    if(!impl->model.host)return {};
    return std::exchange(impl->edits,{});
}
bool Room::setAccess(unsigned member,unsigned access){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(!s.host||!s.live||member==s.me||(access&~allAccess))return false;
    auto person=std::ranges::find(s.people,member,&Member::id);
    if(person==s.people.end())return false;
    if(!(access&RequestSongs))access&=~AddSongs;
    person->access=access;
    impl->discardDenied();
    for(auto& r:s.requests)if(r.member==member&&(!(access&AddSongs)||(!(access&SkipSongs)&&r.placement==Placement::Now)))r.direct=false;
    std::erase_if(impl->edits,[&](auto& edit){return edit.member==member;});
    impl->commands.clear();impl->dirty=true;
    return true;
}
bool Room::requireApproval(bool approval){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(!s.live||!s.host)return false;
    s.approval=approval;
    for(auto& p:s.people)if(p.id!=s.me){
        if(approval)p.access&=~AddSongs;
        else if(p.access&RequestSongs)p.access|=AddSongs;
    }
    // Switching to direct additions is not consent to play older requests.
    if(approval)for(auto& r:s.requests)r.direct=false;
    if(approval)impl->discardDenied();
    impl->dirty=true;
    return true;
}
bool Room::suggest(Song song,Str video,Placement placement,Singing singing){
    song.title=label(song.title,128);song.artist=label(song.artist,96);
    std::scoped_lock guard(impl->mutex);
    if(impl->model.host||!impl->model.can(RequestSongs)||impl->outgoing.size()>=64||
       !validSuggestion(song,video)||placement>Placement::Now||singing>Singing::Duet||
       (singing!=Singing::None&&!impl->model.music.karaoke.interactive))return false;
    impl->outgoing.emplace_back(Type::Suggest,wire::suggest(song,video,placement,singing));
    return true;
}
bool CollectionBuilder::append(View title,View artist,double duration,View video){
    if(!valid||songs.size()>=maxCollection)return valid=false;
    Song row{label(title,128),label(artist,96),duration,unsigned(songs.size()+1),Str(video)};
    if(!validSuggestion(row,row.video))return valid=false;
    songs.push_back(std::move(row));
    return true;
}
bool Room::enqueue(Queue songs,Placement where){
    if(songs.empty()||songs.size()>maxCollection||where>Placement::Now)return false;
    CollectionBuilder selection;
    selection.reserve(songs.size());
    for(auto& song:songs)
        if(!selection.append(song.title,song.artist,song.duration,song.video))return false;
    return enqueuePrepared(std::move(selection),where);
}
bool Room::enqueuePrepared(CollectionBuilder&& selection,Placement where){
    if(!selection.valid||selection.empty()||where>Placement::Now)return false;
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(s.host||impl->upload.songs||!s.can(AddSongs)||!s.can(EditQueue)||
       (where==Placement::Now&&!s.can(SkipSongs)))return false;
    impl->upload={std::make_shared<const Queue>(std::move(selection.songs)),where};return true;
}
Collection Room::pendingCollection()const{
    std::scoped_lock guard(impl->mutex);
    if(!impl->model.host||!impl->model.live||impl->collections.empty())return {};
    return impl->collections.front();
}
std::optional<Str> Room::finishCollection(const Collection& batch,bool accept){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    auto& inbox=impl->collections;
    if(!s.host||!s.live||inbox.empty()||inbox.front().songs!=batch.songs)return {};
    auto c=std::move(inbox.front());
    inbox.erase(inbox.begin());
    auto p=s.member(c.member);
    bool allowed=c.allowed(p);
    impl->receipts.emplace_back(c.member,!allowed?Response::Denied:accept?Response::Added:Response::Declined);
    if(!allowed||!accept)return {};
    return p->name;
}
bool Room::decide(unsigned id,bool accepted,bool requireDirect){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(!s.host||!s.live)return false;
    auto it=std::ranges::find(s.requests,id,&Suggestion::id);
    if(it==s.requests.end()||(requireDirect&&!it->direct))return false;
    // Move the reservation from the inbox to the next publish under
    // one lock. An incoming claim cannot take the just-approved slot.
    if(accepted&&it->singing!=Singing::None)++s.stagedTurns;
    impl->receipts.emplace_back(it->member,accepted?Response::Added:Response::Declined);
    s.requests.erase(it);impl->dirty=true;
    return true;
}
bool Room::withdraw(unsigned id){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(s.host||!s.live||impl->outgoing.size()>=64)return false;
    auto it=std::ranges::find(s.requests,id,&Suggestion::id);
    if(it==s.requests.end()||it->member!=s.me)return false;
    impl->outgoing.emplace_back(Type::Withdraw,number(id));return true;
}
bool Room::vote(unsigned id){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(s.host||!s.can(RequestSongs)||impl->outgoing.size()>=64)return false;
    auto it=std::ranges::find(s.requests,id,&Suggestion::id);
    if(it==s.requests.end()||it->member==s.me)return false;
    impl->outgoing.emplace_back(Type::Vote,number(id));return true;
}
void Room::want(unsigned id){
    std::scoped_lock guard(impl->mutex);
    if(impl->model.host||!impl->model.live||!present(impl->model.music,id)||
       impl->images.contains(id)||impl->wanted.size()>=48||!impl->wanted.insert(id).second)return;
    impl->outgoing.emplace_back(Type::Want,number(id));
}
std::vector<unsigned> Room::takeWanted(){
    std::scoped_lock guard(impl->mutex);
    return std::exchange(impl->pending,{});
}
void Room::supply(unsigned id,Picture data){
    std::scoped_lock guard(impl->mutex);
    if(!impl->model.host||!impl->wanted.contains(id))return;
    if(!data||data->size()>((id&fullArt)?maxCoverBytes:maxThumbBytes))data=std::make_shared<const std::string>();
    impl->cache(id,std::move(data));
}
Picture Room::picture(unsigned id)const{
    std::scoped_lock guard(impl->mutex);
    auto found=impl->images.find(id);
    return found!=impl->images.end()?found->second:nullptr;
}
}
