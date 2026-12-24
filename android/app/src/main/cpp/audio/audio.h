#pragma once
// Only the mix rate and ID type from the Windows audio facade are needed
// by the shared, header-only Studio DSP. Keep Win32 out of the NDK target.
#include <cstdint>
namespace pm {
using Id = std::uint64_t;
struct Audio { static constexpr int rate = 48000; };
}
#include "audio/remix.h"
