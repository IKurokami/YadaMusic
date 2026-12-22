// SPDX-License-Identifier: GPL-3.0-only
#include "lan/network.h"
#include <cmath>

namespace pm::lan {
namespace {
// Scoped multicast, one hop. The sender never advertises a private
// invitation, a track, a photo, or even a destination address.
constexpr std::string_view signature="PM-ROOM\2";
constexpr unsigned short discoveryPort=47537;
sockaddr_in group(){
    sockaddr_in dest{};
    dest.sin_family=AF_INET;
    dest.sin_port=htons(discoveryPort);
    InetPtonW(AF_INET,L"239.255.77.85",&dest.sin_addr);
    return dest;
}
template<class T> bool option(SOCKET fd,int level,int key,const T& value){
    return setsockopt(fd,level,key,reinterpret_cast<const char*>(&value),sizeof(value))==0;
}
void closeSocket(SOCKET& fd){
    if(fd!=INVALID_SOCKET)closesocket(std::exchange(fd,INVALID_SOCKET));
}
bool nonblocking(SOCKET fd){
    u_long yes=1;
    return ioctlsocket(fd,FIONBIO,&yes)==0;
}
}
Beacon::Beacon(const Network& net){
    fd=socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);
    sockaddr_in local{};local.sin_family=AF_INET;
    if(fd==INVALID_SOCKET||!nonblocking(fd)||
       InetPtonW(AF_INET,net.address.c_str(),&local.sin_addr)!=1||
       bind(fd,reinterpret_cast<const sockaddr*>(&local),sizeof(local))||
       !option(fd,IPPROTO_IP,IP_MULTICAST_IF,local.sin_addr)||
       !option(fd,IPPROTO_IP,IP_MULTICAST_TTL,DWORD{1}))
        closeSocket(fd);
}
Beacon::~Beacon(){closeSocket(fd);}
void Beacon::announce(const Nearby& room,bool closing){
    if(fd==INVALID_SOCKET)return;
    auto dest=group();
    std::string data(signature);
    data.push_back(char(room.port>>8));data.push_back(char(room.port));
    data.push_back(char(closing?0:room.people));
    data.append(reinterpret_cast<const char*>(room.publicKey.data()),room.publicKey.size());
    data+=utf8(room.name.substr(0,24));
    sendto(fd,data.data(),int(data.size()),0,reinterpret_cast<const sockaddr*>(&dest),sizeof(dest));
}
struct Discovery::Impl {
    Winsock ws;
    SOCKET fd=INVALID_SOCKET;
    Network net;
    struct Entry {Nearby room;double expires;};
    std::vector<Entry> entries;
    explicit Impl(const Network& n):net(n){
        if(!ws.ready)return;
        fd=socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);
        ip_mreq request{};
        request.imr_multiaddr=group().sin_addr;
        sockaddr_in local=group();
        local.sin_addr.s_addr=INADDR_ANY;
        if(fd==INVALID_SOCKET||!nonblocking(fd)||
           InetPtonW(AF_INET,n.address.c_str(),&request.imr_interface)!=1||
           !option(fd,SOL_SOCKET,SO_REUSEADDR,DWORD{1})||
           bind(fd,reinterpret_cast<const sockaddr*>(&local),sizeof(local))||
           !option(fd,IPPROTO_IP,IP_ADD_MEMBERSHIP,request))
            closeSocket(fd);
    }
    ~Impl(){closeSocket(fd);}
    void receive(double time){
        std::erase_if(entries,[&](auto& e){return e.expires<=time;});
        for(int attempt=0;fd!=INVALID_SOCKET&&attempt<16;++attempt){
            char bytes[160];
            sockaddr_in peer{};int len=sizeof(peer);
            int n=recvfrom(fd,bytes,sizeof(bytes),0,reinterpret_cast<sockaddr*>(&peer),&len);
            if(n==SOCKET_ERROR)break;
            std::string_view data(bytes,n);
            if(!data.starts_with(signature))continue;
            data.remove_prefix(signature.size());
            if(data.size()<=35||data.size()>131||!directRoute(net,peer.sin_addr))continue;
            Nearby room{};
            room.name=wide(data.substr(35));
            room.address=ipText(peer.sin_addr);room.network=net.name;
            room.port=static_cast<unsigned short>((uint8_t(data[0])<<8)|uint8_t(data[1]));
            room.people=uint8_t(data[2]);
            if(room.port<1024||room.people>maxPeople||room.name.empty()||room.name.size()>24||
               std::ranges::any_of(room.name,[](wchar_t c){
                   return c<32||(c>=0x202a&&c<=0x202e)||(c>=0x2066&&c<=0x2069);
               }))continue;
            std::memcpy(room.publicKey.data(),data.data()+3,room.publicKey.size());
            auto it=std::ranges::find_if(entries,[&](auto& e){
                return e.room.publicKey==room.publicKey&&e.room.port==room.port&&e.room.address==room.address;
            });
            if(!room.people){if(it!=entries.end())entries.erase(it);continue;}
            if(it==entries.end()){
                if(entries.size()>=32)continue;
                entries.push_back({});it=entries.end()-1;
            }
            *it={std::move(room),time+3.5};
        }
    }
};
Discovery::Discovery(const Network& net):impl(std::make_unique<Impl>(net)){}
Discovery::~Discovery()=default;
bool Discovery::available()const{return impl->fd!=INVALID_SOCKET;}
std::vector<Nearby> Discovery::poll(){
    impl->receive(now());
    std::vector<Nearby> result;
    for(auto& entry:impl->entries)result.push_back(entry.room);
    return result;
}
}
