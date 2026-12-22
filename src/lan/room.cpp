// SPDX-License-Identifier: GPL-3.0-only
#include "lan/network.h"
#include <bcrypt.h>
#include <miniaudio.h>
#include <opus.h>
#include "lan/protocol.h"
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
    ma_device device{};
    unsigned prefill{};
    float level{};
    bool buffering=true,open{};
    Player(std::atomic<float>& volume,AudioPipe* sink,AudioScope* analyzer):gain(volume),external(sink),scope(analyzer){}
    ~Player(){if(open)ma_device_uninit(&device);}
    bool start(bool vpn){
        if(!decoder)return false;
        if(external)return true;
        prefill=frame*(vpn?4:2);
        auto cfg=ma_device_config_init(ma_device_type_playback);
        cfg.playback.format=ma_format_f32;
        cfg.playback.channels=2;
        cfg.sampleRate=sampleRate;
        cfg.periodSizeInMilliseconds=10;
        cfg.periods=3;
        cfg.pUserData=this;
        cfg.dataCallback=[](ma_device* dev,void* out,const void*,ma_uint32 count){
            static_cast<Player*>(dev->pUserData)->mix(static_cast<float*>(out),count);
        };
        const ma_backend backends[]{ma_backend_wasapi};
        open=ma_device_init_ex(backends,1,nullptr,&cfg,&device)==MA_SUCCESS;
        return open&&ma_device_start(&device)==MA_SUCCESS;
    }
    void mix(float* out,unsigned count)noexcept{
        unsigned ready=samples.available();
        if(buffering&&ready<prefill)return;
        // Bound catch-up after a VPN stall instead of playing an old backlog.
        if(ready>prefill+frame*3)samples.read(nullptr,ready-prefill);
        auto n=samples.read(out,count);
        buffering=n<count;
        if(scope&&n>0&&scope->active.load(std::memory_order_relaxed))scope->push(out,n);
        float target=gain.load(std::memory_order_relaxed);
        for(unsigned i=0;i<n;++i){
            level+=std::clamp(target-level,-.003f,.003f);
            out[2*i]*=level;
            out[2*i+1]*=level;
        }
    }
    bool play(std::string_view bytes){
        if(bytes.empty()||bytes.size()>1500)return false;
        float pcm[frame*2];
        if(opus_decode_float(decoder.get(),reinterpret_cast<const unsigned char*>(bytes.data()),int(bytes.size()),pcm,frame,0)!=frame)
            return false;
        (external?*external:samples).push(pcm,frame);
        return true;
    }
};
}

struct Room::Impl {
    std::mutex mutex;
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
    size_t orderStart{};
    bool dirty{};
    unsigned nextRequest=1;
    std::atomic<float> gain{};
    std::jthread worker;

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
        model.live=model.waiting=false;
        model.error=std::move(error);
        model.invite.clear();model.people.clear();model.knocks.clear();model.requests.clear();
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
        if(std::ranges::any_of(model.requests,[&](const auto& pending){return pending.video==r.video;}))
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
    {
        std::scoped_lock guard(mutex);
        model.invite=invite.format();model.address=network.address;model.network=network.name;
        model.me=1;model.people=people;model.live=true;model.advertising=bool(beacon);
    }
    std::vector<std::unique_ptr<Peer>> peers;
    Music previous;
    unsigned nextId=2,revision=0;
    double lastClock=0,checkNetwork=now()+2,announceAt=0;
    bool changed=true;
    while(!stop.stop_requested()){
        WSAPOLLFD poll[maxPeople+6]{{listener.fd,POLLRDNORM}};
        auto count=peers.size();
        for(size_t i=0;i<count;++i)poll[i+1]={peers[i]->socket.fd,POLLRDNORM};
        if(WSAPoll(poll,ULONG(count+1),source.active?5:25)<0||poll[0].revents&(POLLERR|POLLHUP|POLLNVAL))
            return fail(L"Room closed. Check your network.");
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
                try{return readGuest(p,type,payload,nextId,time);}
                catch(const std::exception&){return false;}
            };
            auto events=poll[i].revents;
            if(p.failed||events&(POLLERR|POLLHUP|POLLNVAL)||time-p.lastReceive>(p.member.id||p.knock?10:5)||
               (!p.member.id&&!p.knock&&time>p.deadline)||
               !admitGuest(p,time)||((events&POLLRDNORM)&&!p.receive(read,&invite,beacon?privateKey.data():nullptr))){
                if(auto id=p.member.id?p.member.id:p.knock)disconnect(id);
                peers.erase(peers.begin()+i-1);
            }
        }
        std::vector<std::pair<unsigned,Response>> replies;
        {
            std::scoped_lock guard(mutex);
            if(dirty){people=model.people;inbox=model.requests;dirty=false;changed=true;}
            replies.swap(receipts);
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
        if(!source.active){
            source.clear();source.active=true;
            opus_encoder_ctl(encoder.get(),OPUS_RESET_STATE);
        }
        auto broadcast=[&](Type type,std::string_view payload){
            for(auto& p:peers)if(p->member.id)p->queue(type,payload);
        };
        if(changed||time-lastClock>=.2){
            Music m;
            {std::scoped_lock guard(mutex);m=model.music;}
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
            }else broadcast(Type::Clock,Json{m.position}.dump());
            lastClock=time;changed=false;
        }
        if(source.available()>frame*5)source.read(nullptr,source.available()-frame*2);
        while(source.available()>=frame){
            float samples[frame*2];
            source.read(samples,frame);
            unsigned char encoded[1500];
            int n=opus_encode_float(encoder.get(),samples,frame,encoded,sizeof(encoded));
            if(n<0)return fail(L"Audio sharing stopped. Reopen the room.");
            broadcast(Type::Audio,{reinterpret_cast<const char*>(encoded),size_t(n)});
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
    auto commit=[&]{
        if(status.music.order&&status.music.cursor>=status.music.order->size())return false;
        status.live=true;
        std::scoped_lock guard(mutex);
        if(status.music.order!=model.music.order)discardOldArt(status.music);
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
            unsigned revision=readSnapshot(status,payload);
            if(!status.member(status.me))return false;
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
        if(type==Type::Audio)return player.play(payload);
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
            model.people=status.people;return true;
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
            status.music.position=seconds(Json::parse(payload).at(0));status.updated=now();
            if(!receivingOrder){
                std::scoped_lock guard(mutex);
                model.music.position=status.music.position;model.updated=status.updated;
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
        {
            std::scoped_lock guard(mutex);requests.swap(commands);outgoingPackets.swap(outgoing);
            if(upload.songs&&host.output.size()<pictureChunk){
                part=upload;start=sent;sent+=songsPerChunk;
                if(sent>=upload.songs->size()){upload={};sent=0;}
            }
        }
        for(auto c:requests)host.queue(Type::Command,std::string(1,char(c)));
        for(auto& [type,data]:outgoingPackets)host.queue(type,data);
        if(part.songs)host.queue(Type::Collection,std::string(1,char(part.placement))+order(*part.songs,1,start));
        if((status.me||status.waiting)&&now()-host.lastSend>2)host.queue(Type::Ping);
        if(!host.flush())break;
        WSAPOLLFD poll{fd,POLLRDNORM};
        if(WSAPoll(&poll,1,part.songs?5:25)<0||poll.revents&(POLLERR|POLLHUP|POLLNVAL))break;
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
Room::~Room()=default;
std::unique_ptr<Room> Room::host(const Network& network,Str name,AudioPipe& source,Photo photo,unsigned shape,bool discoverable){
    auto ptr=std::make_unique<Impl>();
    ptr->model.host=true;
    ptr->local={1,displayName(name),std::move(photo),allAccess,shape%shapeCount};
    ptr->worker=std::jthread([s=ptr.get(),network,&source,discoverable](std::stop_token stop){
        try{s->host(stop,network,source,discoverable);}
        catch(const std::exception&){s->fail(L"Couldn’t keep the room open.");}
        source.active=false;
    });
    return std::unique_ptr<Room>(new Room(std::move(ptr)));
}
std::unique_ptr<Room> Room::join(Str invite,Str name,float volume,bool localOnly,AudioPipe* output,Photo photo,unsigned shape,std::optional<Nearby> nearby){
    auto ptr=std::make_unique<Impl>();
    ptr->gain=std::clamp(volume,0.f,1.f);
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
void Room::publish(Music music){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(!s.host)return;
    if(!music.order||music.order->empty()){
        music.order.reset();music.cursor=0;
    }else if(music.cursor>=music.order->size())return;
    else if(music.order->size()>maxQueue){
        // A library can exceed the wire limit. Slide a bounded window
        // without changing occurrence IDs or truncating the host's queue.
        size_t half=maxQueue/2;
        size_t first=(music.cursor/half)*half;
        if(first)first-=half/2;
        first=std::min(first,music.order->size()-maxQueue);
        if(impl->longOrder.lock()==music.order&&impl->orderStart==first&&s.music.order){
            music.order=s.music.order;
        }else{
            impl->longOrder=music.order;impl->orderStart=first;
            auto begin=music.order->begin()+first;
            music.order=std::make_shared<const Queue>(begin,begin+maxQueue);
        }
        music.cursor-=unsigned(first);
    }else impl->longOrder.reset();
    if(s.music.order!=music.order)impl->discardOldArt(music);
    if(music.activity.size()>maxActivity)music.activity.resize(maxActivity);
    if(music.shared!=s.music.shared){
        for(auto& p:s.people)if(p.id!=s.me)
            p.access=music.shared?p.access|playbackAccess:p.access&~playbackAccess;
        for(auto& r:s.requests)if(r.placement==Placement::Now&&!music.shared)r.direct=false;
        impl->commands.clear();impl->dirty=true;
    }
    if(s.music.order!=music.order||s.music.playing!=music.playing||s.music.cursor!=music.cursor||
       s.music.sound!=music.sound||s.music.repeat!=music.repeat||s.music.shuffled!=music.shuffled||
       s.music.filters!=music.filters||s.music.activity!=music.activity)impl->dirty=true;
    s.music=std::move(music);
    s.updated=now();
}
bool Room::admit(unsigned id,bool accept){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    auto it=std::ranges::find(s.knocks,id,&Member::id);
    if(!s.host||!s.live||it==s.knocks.end())return false;
    if(accept&&s.people.size()<maxPeople){
        s.people.push_back(*it);
        if(s.approval)s.people.back().access&=~AddSongs;
        else s.people.back().access|=AddSongs;
        if(s.music.shared)s.people.back().access|=playbackAccess;
        else s.people.back().access&=~playbackAccess;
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
void Room::volume(float value){impl->gain=std::clamp(value,0.f,1.f);}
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
    impl->dirty=true;
    return true;
}
bool Room::suggest(Song song,Str video,Placement placement){
    song.title=label(song.title,128);song.artist=label(song.artist,96);
    std::scoped_lock guard(impl->mutex);
    if(impl->model.host||!impl->model.can(RequestSongs)||impl->outgoing.size()>=64||
       !validSuggestion(song,video)||placement>Placement::Now)return false;
    impl->outgoing.emplace_back(Type::Suggest,wire::suggest(song,video,placement));
    return true;
}
bool Room::enqueue(Queue songs,Placement where){
    if(songs.empty()||songs.size()>maxCollection||where>Placement::Now)return false;
    unsigned key=0;
    for(auto& song:songs){
        song={label(song.title,128),label(song.artist,96),song.duration,++key,std::move(song.video)};
        if(!validSuggestion(song,song.video))return false;
    }
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(s.host||impl->upload.songs||!s.can(AddSongs)||!s.can(EditQueue)||
       (where==Placement::Now&&!s.can(SkipSongs)))return false;
    impl->upload={std::make_shared<const Queue>(std::move(songs)),where};return true;
}
std::vector<Collection> Room::takeCollections(){
    std::scoped_lock guard(impl->mutex);
    if(!impl->model.host)return {};
    auto batches=std::exchange(impl->collections,{});
    std::erase_if(batches,[&](auto& c){
        auto p=impl->model.member(c.member);
        bool denied=!p||!(p->access&AddSongs)||!(p->access&EditQueue)||
             (c.placement==Placement::Now&&!(p->access&SkipSongs));
        impl->receipts.emplace_back(c.member,denied?Response::Denied:Response::Added);
        return denied;
    });
    return batches;
}
bool Room::decide(unsigned id,bool accepted,bool requireDirect){
    std::scoped_lock guard(impl->mutex);
    auto& s=impl->model;
    if(!s.host||!s.live)return false;
    auto it=std::ranges::find(s.requests,id,&Suggestion::id);
    if(it==s.requests.end()||(requireDirect&&!it->direct))return false;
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
