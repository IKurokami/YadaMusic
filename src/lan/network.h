// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "lan/room.h"

namespace pm::lan {
struct Beacon {
    SOCKET fd=INVALID_SOCKET;
    explicit Beacon(const Network&);
    Beacon(const Beacon&)=delete;
    ~Beacon();
    void announce(const Nearby&,bool closing=false);
};
}
