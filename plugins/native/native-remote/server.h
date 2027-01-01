// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "lan/adapter.h"
#include <map>
#include <algorithm>
#include <bcrypt.h>
#include <charconv>
#include <deque>
#include <mutex>
#include <thread>
#include <atomic>
#include <cctype>

namespace yada::remote {
struct Command {std::string name;double value{};std::string ticket,argument;double deadline{};std::string target;};
inline bool occurrence(std::string_view token){
    if(token.empty()||token.size()>62||token.front()=='.'||token.back()=='.'||token.contains(".."))return false;
    return token.find_first_not_of("0123456789.")==token.npos&&std::count(token.begin(),token.end(),'.')==2;
}
inline bool numericPair(std::string_view id,size_t limit){
    auto dot=id.find('.');
    return id.size()<=limit&&dot!=id.npos&&dot&&dot+1<id.size()&&id.find('.',dot+1)==id.npos&&
        id.find_first_not_of("0123456789.")==id.npos;
}
inline bool decodeTerm(std::string_view encoded,std::string& term){
    if(encoded.empty()||encoded.size()>1440)return false;
    for(size_t i=0;i<encoded.size();++i){
        unsigned char c=encoded[i];
        if(c=='%'){
            if(i+2>=encoded.size())return false;
            auto first=encoded.data()+i+1;
            auto r=std::from_chars(first,first+2,c,16);
            if(r.ec!=std::errc{}||r.ptr!=first+2)return false;
            i+=2;
        }
        if(c<32||c==127)return false;
        term.push_back(char(c));
    }
    int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,term.data(),int(term.size()),nullptr,0);
    return n>0&&n<=120&&term.find_first_not_of(' ')!=term.npos;
}
inline bool parseCommand(std::string_view s,Command& cmd){
    for(auto name:{"play","pause","next","previous","previous-track","shuffle","repeat","mute"})
        if(s==name){cmd={name};return true;}
    auto pos=s.find(':');
    if(pos==s.npos||(s.substr(0,pos)!="volume"&&s.substr(0,pos)!="seek"))return false;
    unsigned n=0;
    auto end=s.data()+s.size();
    auto r=std::from_chars(s.data()+pos+1,end,n);
    if(r.ec!=std::errc{}||r.ptr!=end||n>1000)return false;
    cmd={std::string(s.substr(0,pos)),n/1000.};return true;
}
struct Socket {
    SOCKET fd=INVALID_SOCKET;
    ~Socket(){if(fd!=INVALID_SOCKET)closesocket(fd);}
    Socket()=default;
    Socket(const Socket&)=delete;
};
struct Server {
    pm::lan::Winsock sockets;
    pm::lan::Network net;
    Socket listener;
    std::string host,pin,key,html;
    std::mutex mutex;
    std::string state="{}",artwork,lyricVersion,lyricLines;
    double sampledAt{};
    unsigned artVersion{};
    std::deque<Command> commands;
    struct Reply {double expires;std::string json;};
    std::map<std::string,Reply> replies;
    uint64_t serial{};
    double nextSearch{},nextAdd{},nextEdit{};
    void finish(const std::string& ticket,std::string json){
        std::lock_guard guard(mutex);
        if(auto it=replies.find(ticket);it!=replies.end())it->second.json=std::move(json);
    }
    std::atomic<double> lastSeen{-100};
    unsigned attempts{};
    double resetAt{},nextCommand{};
    std::jthread worker; // joins before socket and shared state are released
    std::string address()const{return "http://"+host;}
    void start(pm::lan::Network adapter,std::string page){
        net=std::move(adapter);html=std::move(page);
        if(!sockets.ready||html.empty()||!net.accepts(net.address)||
           (net.link!=pm::lan::Link::Lan&&net.link!=pm::lan::Link::Loopback))throw std::runtime_error("Network unavailable");
        auto& fd=listener.fd;
        fd=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
        sockaddr_in local{};local.sin_family=AF_INET;
        int size=sizeof(local),one=1;
        if(fd==INVALID_SOCKET||InetPtonW(AF_INET,net.address.c_str(),&local.sin_addr)!=1||
           setsockopt(fd,SOL_SOCKET,SO_EXCLUSIVEADDRUSE,reinterpret_cast<char*>(&one),sizeof(one))||
           bind(fd,reinterpret_cast<sockaddr*>(&local),size)||getsockname(fd,reinterpret_cast<sockaddr*>(&local),&size)||
           listen(fd,8))throw std::runtime_error("Could not start remote");
        u_long nonblocking=1;
        if(ioctlsocket(fd,FIONBIO,&nonblocking))throw std::runtime_error("Cannot configure listener");
        host=pm::utf8(net.address)+":"+std::to_string(ntohs(local.sin_port));
        std::array<unsigned char,20> bytes{};
        if(BCryptGenRandom(nullptr,bytes.data(),ULONG(bytes.size()),BCRYPT_USE_SYSTEM_PREFERRED_RNG)<0)
            throw std::runtime_error("Unable to create pairing code");
        for(int i=0;i<16;++i)key+=std::format("{:02x}",bytes[i]);
        unsigned value{};memcpy(&value,bytes.data()+16,sizeof(value));
        pin=std::format("{:08}",value%100000000);
        worker=std::jthread([this](std::stop_token stop){serve(stop);});
    }
    // Only a fixed page and same-origin, header-only POST routes.
    int route(std::string_view raw,std::string& data){
        auto first=raw.find("\r\n");
        if(first==raw.npos)return 400;
        auto line=raw.substr(0,first);raw.remove_prefix(first+2);
        std::map<std::string,std::string_view> headers;
        while(!raw.empty()){
            auto end=raw.find("\r\n");
            if(end==raw.npos)return 400;
            auto h=raw.substr(0,end);raw.remove_prefix(end+2);
            if(h.empty()){if(!raw.empty())return 400;break;}
            auto sep=h.find(':');if(sep==h.npos||!sep)return 400;
            std::string name(h.substr(0,sep));
            for(char& c:name)c=char(std::tolower((unsigned char)c));
            h.remove_prefix(sep+1);
            while(!h.empty()&&h.front()==' ')h.remove_prefix(1);
            if(!headers.emplace(name,h).second)return 400;
        }
        if(headers["host"]!=host||headers.contains("transfer-encoding")||
           (headers.contains("content-length")&&headers["content-length"]!="0"))return 400;
        if(line=="GET / HTTP/1.1"){data=html;return 200;}
        if(headers["origin"]!=address())return 403;
        auto now=pm::now();
        if(line=="POST /pair HTTP/1.1"){
            if(now>=resetAt){attempts=0;resetAt=now+60;}
            if(attempts>=5)return 429;
            if(headers["x-yada-pin"]!=pin){++attempts;return 403;}
            data=key;return 200;
        }
        if(headers["authorization"]!="Bearer "+key)return 403;
        std::lock_guard guard(mutex);
        if(line=="POST /state HTTP/1.1"){
            lastSeen=now;data=state;
            // Age of the cached position at request time. No shared wall clock is needed.
            if(sampledAt&&data.size()>2)
                data.insert(data.size()-1,std::format(",\"ageMs\":{:.2f}",(now-sampledAt)*1000.));
            return 200;
        }
        if(line=="POST /lyrics HTTP/1.1"){
            if(lyricLines.empty()||headers["x-yada-lyrics"]!=lyricVersion)return 409;
            data=lyricLines;return 200;
        }
        if(line=="POST /artwork HTTP/1.1"){
            if(auto v=headers.find("x-yada-art");v!=headers.end()&&v->second!=std::to_string(artVersion))return 409;
            data=artwork;return 200;
        }
        if(line=="POST /result HTTP/1.1"){
            auto it=replies.find(std::string(headers["x-yada-ticket"]));
            if(it==replies.end()||now>=it->second.expires)return 404;
            data=it->second.json;
            return data.empty()?202:200;
        }
        bool searchArt=line=="POST /song-art HTTP/1.1";
        bool edit=line=="POST /queue-edit HTTP/1.1",thumb=searchArt||line=="POST /queue-art HTTP/1.1";
        const bool replay=line=="POST /replay HTTP/1.1";
        if(edit||thumb||replay||line=="POST /search HTTP/1.1"||line=="POST /enqueue HTTP/1.1"||line=="POST /queue HTTP/1.1"){
            bool add=replay||line=="POST /enqueue HTTP/1.1";
            bool queue=line=="POST /queue HTTP/1.1";
            Command cmd;
            if(queue){
                auto offset=headers["x-yada-offset"];
                if(offset.size()>10||offset.find_first_not_of("0123456789")!=offset.npos)return 400;
                cmd.name="queue";cmd.argument=offset;
            }else if(edit||thumb){
                auto token=headers["x-yada-item"],target=headers["x-yada-target"];
                auto action=headers["x-yada-action"];
                if(!edit&&!searchArt&&(action=="next"||action=="previous")){
                    if(!numericPair(token,41)||!target.empty())return 400;
                    cmd.name="thumb";cmd.argument=std::string(token)+"."+std::string(action);
                }else{
                    if(searchArt?!numericPair(token,20):!occurrence(token))return 400;
                    if(edit&&action!="move"&&action!="remove"&&action!="play")return 400;
                    if(edit&&action=="move"?!occurrence(target)||token==target:!target.empty())return 400;
                    cmd.name=thumb?(searchArt?"songThumb":"thumb"):"queue."+std::string(action);
                    cmd.argument=token;cmd.target=target;
                }
            }
            else if(replay){
                auto id=headers["x-yada-play"];
                if(id.empty()||id.size()>16||id.find_first_not_of("0123456789")!=id.npos)return 400;
                cmd.name="replay";cmd.argument=id;
            }else if(add){
                auto id=headers["x-yada-song"];
                auto placement=headers["x-yada-placement"];
                if(!numericPair(id,20)||(!placement.empty()&&placement!="next"))return 400;
                cmd.name="enqueue";cmd.argument=id;cmd.target=placement;
            }else{
                auto source=headers["x-yada-source"];
                if((source!="music"&&source!="library")||!decodeTerm(headers["x-yada-query"],cmd.argument))return 400;
                cmd.name=source;
            }
            std::erase_if(replies,[&](auto& item){return item.second.expires<=now;});
            auto& ready=edit?nextEdit:add?nextAdd:nextSearch;
            if(commands.size()>=(thumb?5u:8u)||replies.size()>=(thumb?72u:96u)||(!queue&&!thumb&&now<ready))return 429;
            if(!queue&&!thumb)ready=now+(edit?.055:add?.15:.3);
            cmd.ticket=data=std::to_string(++serial);
            cmd.deadline=now+3;
            replies.emplace(data,Reply{now+(thumb?8:25),{}});
            commands.push_back(std::move(cmd));return 202;
        }
        if(line!="POST /control HTTP/1.1")return 404;
        Command cmd;
        auto control=headers["x-yada-command"];
        if(control.starts_with("lyric:")){
            if(lyricLines.empty()||headers["x-yada-lyrics"]!=lyricVersion)return 409;
            auto end=control.data()+control.size();
            unsigned index=0;
            auto r=std::from_chars(control.data()+6,end,index);
            if(r.ec!=std::errc{}||r.ptr!=end||!index||index>30000)return 400;
            cmd.name="lyric";cmd.argument=lyricVersion;cmd.value=index;
        }else if(!parseCommand(control,cmd))return 400;
        if(commands.size()>=8||now<nextCommand)return 429;
        nextCommand=now+.055;lastSeen=now;
        commands.push_back(std::move(cmd));return 202;
    }
    static bool wait(SOCKET fd,bool write){
        fd_set set;FD_ZERO(&set);FD_SET(fd,&set);
        timeval timeout{0,50000};
        return select(0,write?nullptr:&set,write?&set:nullptr,nullptr,&timeout)>0;
    }
    void respond(SOCKET fd,std::stop_token stop){
        u_long mode=1;if(ioctlsocket(fd,FIONBIO,&mode))return;
        std::string raw,body;
        double deadline=pm::now()+1.5;
        while(!raw.contains("\r\n\r\n")){
            if(stop.stop_requested()||pm::now()>=deadline||raw.size()>=8192)return;
            if(!wait(fd,false))continue;
            char b[2048];int n=recv(fd,b,sizeof(b),0);
            if(n<=0)return;
            raw.append(b,n);
        }
        auto code=route(raw,body);
        auto type=raw.starts_with("GET ")?"text/html; charset=utf-8":(raw.starts_with("POST /state ")||raw.starts_with("POST /lyrics "))?"application/json":
            raw.starts_with("POST /artwork ")||body.starts_with("\xff\xd8")?"image/jpeg":"text/plain; charset=utf-8";
        auto response=std::format("HTTP/1.1 {} {}\r\nContent-Length: {}\r\nContent-Type: {}\r\n"
            "Connection: close\r\nCache-Control: no-store\r\nReferrer-Policy: no-referrer\r\nX-Content-Type-Options: nosniff\r\n"
            "Content-Security-Policy: default-src 'none'; script-src 'unsafe-inline'; style-src 'unsafe-inline'; img-src blob:; connect-src 'self'; frame-ancestors 'none'; base-uri 'none'; form-action 'none'\r\n\r\n",
            code,code<300?"OK":"Error",body.size(),type)+body;
        for(size_t offset=0;offset<response.size()&&!stop.stop_requested()&&pm::now()<deadline;){
            if(!wait(fd,true))continue;
            auto n=send(fd,response.data()+offset,int(response.size()-offset),0);
            if(n<=0)return;
            offset+=n;
        }
    }
    void serve(std::stop_token stop){
        while(!stop.stop_requested()){
            if(!wait(listener.fd,false))continue;
            sockaddr_in peer{};int length=sizeof(peer);
            Socket client;client.fd=accept(listener.fd,reinterpret_cast<sockaddr*>(&peer),&length);
            if(client.fd==INVALID_SOCKET)continue;
            try{if(pm::lan::directRoute(net,peer.sin_addr))respond(client.fd,stop);}catch(...){}
        }
    }
};

// All SDK calls run on the player's controller thread. The HTTP worker
// stays responsive during network searches and never sees a track path.
struct Requests {
    // Session handles only. Never expose library IDs or the PC's listening history.
    std::deque<std::pair<std::string,std::string>> heard;
    uint64_t playSerial{};
    std::string remember(const std::string& track){
        if(heard.empty()||heard.front().second!=track){
            heard.emplace_front(std::to_string(++playSerial),track);
            if(heard.size()>51)heard.pop_back();
        }
        return heard.front().first;
    }
    std::map<std::string,double> pending;
    std::map<std::string,std::pair<std::string,double>> images;
    void process(Server& server,const Command& cmd,double now,auto& event){
        if(!cmd.ticket.empty()){
            if(now>cmd.deadline)server.finish(cmd.ticket,R"({"error":"timeout"})");
            else if(cmd.name=="queue"){
                auto rows=cmd.argument.empty()?event.get("queue.upcoming"):event.get(("queue.page."+cmd.argument).c_str());
                server.finish(cmd.ticket,rows.empty()?R"({"error":"unavailable"})":std::move(rows));
            }else if(cmd.name=="thumb"||cmd.name=="songThumb"){
                if(images.size()>=12)server.finish(cmd.ticket,"-");
                else images.emplace(cmd.ticket,std::pair{(cmd.name=="thumb"?"queue.thumb.":"songs.thumb.")+cmd.argument,now+5});
            }else if(cmd.name.starts_with("queue.")){
                if(event.get("queue.editable")!="1")server.finish(cmd.ticket,R"({"error":"blocked"})");
                else{
                    bool ok=event.send(cmd.name.c_str(),cmd.argument,cmd.target);
                    server.finish(cmd.ticket,ok?R"({"edited":true})":R"({"error":"stale"})");
                }
            }else if(event.get("queue.available")!="1")server.finish(cmd.ticket,R"({"error":"blocked"})");
            else if(cmd.name=="replay"){
                auto item=std::ranges::find_if(heard,[&](auto& p){return p.first==cmd.argument;});
                bool ok=item!=heard.end()&&event.send("songs.replay",item->second);
                server.finish(cmd.ticket,ok?R"({"played":true})":R"({"error":"stale"})");
            }else if(cmd.name=="enqueue"){
                bool ok=event.send("songs.enqueue",cmd.argument,cmd.target);
                server.finish(cmd.ticket,ok?R"({"added":true})":R"({"error":"changed"})");
            }else{
                auto op=cmd.name=="music"?"songs.search.music":"songs.search.library";
                if(pending.size()>=4||!event.send(op,cmd.ticket,cmd.argument))
                    server.finish(cmd.ticket,R"({"error":"unavailable"})");
                else pending[cmd.ticket]=now+15;
            }
        }
        for(auto it=images.begin();it!=images.end();){
            auto bytes=event.get(it->second.first.c_str());
            if(bytes.empty()&&now<it->second.second){++it;continue;}
            server.finish(it->first,bytes.empty()?"-":std::move(bytes));
            it=images.erase(it);
        }
        for(auto it=pending.begin();it!=pending.end();){
            auto result=event.get(("songs.results."+it->first).c_str());
            if(result.empty()&&now<it->second){++it;continue;}
            server.finish(it->first,result.empty()?R"({"error":"timeout"})":std::move(result));
            it=pending.erase(it);
        }
    }
};
}
