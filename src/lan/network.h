// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "lan/room.h"
#include <winsock2.h>
#include <ws2tcpip.h>

namespace pm::lan {
struct Winsock {
    WSADATA data{};
    bool ready=WSAStartup(MAKEWORD(2,2),&data)==0;
    ~Winsock(){if(ready)WSACleanup();}
};
Str ipText(IN_ADDR);
bool directRoute(const Network&,IN_ADDR);
struct Beacon {
    SOCKET fd=INVALID_SOCKET;
    explicit Beacon(const Network&);
    Beacon(const Beacon&)=delete;
    ~Beacon();
    void announce(const Nearby&,bool closing=false);
};
struct Invitation {
    Str host;
    unsigned short port{};
    std::array<unsigned char,32> key{};
    bool parse(View value);
    Str format()const;
};
}
