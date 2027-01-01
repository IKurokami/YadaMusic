// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <stdint.h>

// Optional surface-v1 worker. Shared only with a single child over inherited,
// unnamed handles. A request and its reply fence all access to the frame.
struct YadaSurfaceV1 {
    static constexpr uint32_t version=1;
    static constexpr uint32_t maxPath=4*32768;
    enum Command:uint32_t {Open,Frame,Close};
    uint32_t abi,width,height;
    Command command;
    uint32_t ok,reserved;
    double timeMs;
    char chart[maxPath],background[maxPath];
    uint64_t bytes()const{return uint64_t(width)*height*4;}
    bool valid()const{
        return abi==version&&width&&height&&width<=8192&&height<=8192&&bytes()<=(128u<<20);
    }
};
