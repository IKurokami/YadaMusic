// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "platform.h"

namespace pm::kinetic {
enum Group { Layout, Enter, Hold, Exit, Decor, Treatment, Background, Camera, Effect, Transition, groups };
// The player only exposes operations on the letters. Keep the complete
// upstream registry for reference and compatibility tests.
inline constexpr std::array textGroups{Layout,Enter,Hold,Exit,Treatment};
constexpr bool textGroup(int index){
    for(auto group:textGroups)if(group==index)return true;
    return false;
}
constexpr int adjacentTextGroup(int index,int delta){
    if(!delta)return textGroup(index)?index:Layout;
    do{index=(index+(delta<0?-1:1)+groups)%groups;}while(!textGroup(index));
    return index;
}
enum Style { Auto, Gentle, Punchy, Japanese, Experimental, Plain, styles };
enum Feature { Wa=1, Typography=2, Horror=4, Kinetic=8, Busy=16, Strong=32, Subtle=64, Behind=128 };
enum Mood { Calm=1, Emotional=2, Pop=4, Graphic=8, Editorial=16, Glitch=32, Dark=64 };
inline constexpr View names[groups]{L"Layout",L"Entrance",L"Hold",L"Exit",L"Decoration",
    L"Text treatment",L"Background",L"Camera",L"Screen effect",L"Transition"};
inline constexpr View labels[styles]{L"Auto",L"Gentle",L"Kinetic",L"Japanese",L"All packs",L"Plain"};
struct Part {
    View key,label;
    int flags,moods,minimum,maximum,minMs,weight;
};
extern const std::array<std::span<const Part>,groups> catalog;
std::span<const Part> lyricParts(int group);
using Pins=std::array<unsigned,groups>; // zero is automatic, otherwise a one-based index
struct Request {
    View text;
    double duration{};
    uint64_t track{};
    bool japanese{},wordTimed{},wide{},continuation{};
    Style style=Auto;
    Pins pins{};
};
struct Arrangement {
    std::array<View,groups> keys{};
    uint32_t seed{};
    float energy{};
    bool still=false;
};
Arrangement arrange(const Request& request);
Arrangement arrangeLyrics(const Request& request,unsigned lineIndex=0);
}
