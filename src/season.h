// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <atomic>

namespace pm::season {
// The UI publishes the local calendar state once at startup and at day
// boundaries. Palette workers may read it without querying the system clock.
inline std::atomic_bool active{};
inline bool festive(){return active.load(std::memory_order_relaxed);}
}
