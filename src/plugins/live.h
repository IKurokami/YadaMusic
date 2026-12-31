// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "../../plugins/sdk/yada_live.h"
#include <cmath>
#include <string>
#include <set>
#include <string_view>

namespace pm::plugins {
inline constexpr unsigned loopTimer=0x5943,controllerTimer=0x5944,heartbeatTimer=0x5945;
struct LiveState {
    std::set<std::string> controllers;
    std::set<std::string> heartbeats;
    std::string owner;
    uint64_t track{};
    double start{},end{};
    double statsUntil{};
    uint64_t plays{},songs{},liked{};
    uint32_t paletteSeed{},accent{},background{},foreground{};
    bool dark{},hasPalette{};
    bool loopValid(double a,double b,double duration)const{
        return std::isfinite(a)&&std::isfinite(b)&&a>=0&&b-a>=.25&&b<=duration;
    }
};
}
