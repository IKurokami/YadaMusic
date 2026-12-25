// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "icons.h"
#include "lan/room.h"

namespace pm::roomIcons {
// Use the same silhouettes in the lobby, player, queue and registration panel.
constexpr wchar_t singers(lan::Singers turn){
    return turn.partner?ic::people:turn.open?ic::person_add:turn.lead?ic::mic:ic::mic_add;
}

struct Placement {
    wchar_t icon;
    View label,compact;
};
constexpr Placement placement(lan::Placement where){
    if(where==lan::Placement::Now)return {ic::play_arrow,L"Play now",L"Now"};
    if(where==lan::Placement::Next)return {ic::queue_play_next,L"Play next",L"Next"};
    return {ic::playlist_add,L"Add to queue",L"Queue"};
}
}
