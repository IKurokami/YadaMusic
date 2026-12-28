// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "platform.h"
namespace pm {
// The official page handles verification. The callback receives its result,
// never a browser profile or a cookie.
bool openPortato(HWND owner,const fs::path& profile,std::function<void(Str)> done);
}
