// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "ui/decks.h"

namespace pm::performance {
inline constexpr Id PageStems=131,PagePads=132,PageExport=133,PreviousTake=134,NextTake=135,ClearTrim=136,
             Section=180,Slip=188,Jump=189,TonePad=190,EchoPad=194,SetCut=198,ClearCut=199;
static_assert(PageStems>Decks::CancelJob&&ClearTrim<Decks::Stem);
}
