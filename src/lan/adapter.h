// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "platform.h"
#include <winsock2.h>
#include <ws2tcpip.h>
namespace pm::lan {
enum class Link { Lan, Tailscale, Radmin, Loopback };
struct Network {
    Link link{};
    Str name,address;
    unsigned index{},prefix{};
    bool accepts(View peer)const;
    bool operator==(const Network&)const=default;
};
std::vector<Network> networks(bool localOnly=false);
struct Winsock {
    WSADATA data{};
    bool ready=WSAStartup(MAKEWORD(2,2),&data)==0;
    ~Winsock(){if(ready)WSACleanup();}
};
Str ipText(IN_ADDR);
bool directRoute(const Network&,IN_ADDR);
struct Invitation {
    Str host;
    unsigned short port{};
    std::array<unsigned char,32> key{};
    bool parse(View value);
    Str format()const;
};
}
