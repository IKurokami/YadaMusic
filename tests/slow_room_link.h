// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "lan/network.h"
#include <deque>
#include <stdexcept>
#include <thread>

namespace pm::lan::test {
// An isolated loopback-only room link. Delay the opaque byte stream in
// both directions, including setup, probes, voice, playback and queue edits.
class SlowLink {
    static void checkLink(bool ok){
        if(!ok)throw std::runtime_error("Could not set up the delayed loopback connection");
    }
    struct Socket {
        SOCKET fd=INVALID_SOCKET;
        ~Socket(){if(fd!=INVALID_SOCKET)closesocket(fd);}
    };
    struct Delivery { double due; std::string bytes; };
    Winsock ws;
    Socket server;
    std::jthread worker;
public:
    Str connectRoom(const Str& token,unsigned downMs=140,unsigned upMs=140){
        Invitation room;
        checkLink(ws.ready&&room.parse(token)&&room.host==L"127.0.0.1");
        server.fd=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
        sockaddr_in local{};
        local.sin_family=AF_INET;
        local.sin_addr.s_addr=htonl(INADDR_LOOPBACK);
        int length=sizeof(local);
        checkLink(bind(server.fd,reinterpret_cast<sockaddr*>(&local),length)==0);
        checkLink(listen(server.fd,1)==0);
        checkLink(getsockname(server.fd,reinterpret_cast<sockaddr*>(&local),&length)==0);
        auto port=room.port;
        room.port=ntohs(local.sin_port);
        worker=std::jthread([this,port,local,downMs,upMs](std::stop_token stop)mutable{
            WSAPOLLFD incoming{server.fd,POLLRDNORM};
            while(WSAPoll(&incoming,1,25)==0)if(stop.stop_requested())return;
            if(!(incoming.revents&POLLRDNORM))return;
            Socket guest{accept(server.fd,nullptr,nullptr)},host{socket(AF_INET,SOCK_STREAM,IPPROTO_TCP)};
            local.sin_port=htons(port);
            if(guest.fd==INVALID_SOCKET||connect(host.fd,reinterpret_cast<sockaddr*>(&local),sizeof(local)))return;
            WSAPOLLFD fds[]{{host.fd,POLLRDNORM},{guest.fd,POLLRDNORM}};
            std::deque<Delivery> waiting[2];
            for(auto& fd:fds){
                DWORD value=1;
                setsockopt(fd.fd,IPPROTO_TCP,TCP_NODELAY,reinterpret_cast<char*>(&value),sizeof(value));
                value=1000;
                setsockopt(fd.fd,SOL_SOCKET,SO_SNDTIMEO,reinterpret_cast<char*>(&value),sizeof(value));
            }
            unsigned burst=0;
            while(!stop.stop_requested()&&WSAPoll(fds,2,3)>=0){
                for(unsigned i=0;i<2;++i){
                    auto& pending=waiting[i];
                    if(fds[i].revents&(POLLHUP|POLLERR|POLLNVAL))return;
                    if(fds[i].revents&POLLRDNORM){
                        char bytes[8192];
                        int n=recv(fds[i].fd,bytes,sizeof(bytes),0);
                        if(n<=0||pending.size()>256)return;
                        auto delay=(i==0?downMs:upMs)+2*(++burst%5);
                        pending.push_back({now()+delay*.001,std::string(bytes,n)});
                    }
                    while(!pending.empty()&&pending.front().due<=now()){
                        std::string_view bytes=pending.front().bytes;
                        while(!bytes.empty()){
                            auto n=send(fds[1-i].fd,bytes.data(),int(bytes.size()),0);
                            if(n<=0)return;
                            bytes.remove_prefix(n);
                        }
                        pending.pop_front();
                    }
                }
            }
        });
        return room.format();
    }
};
}
