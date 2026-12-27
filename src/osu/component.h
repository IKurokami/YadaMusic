// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "platform.h"

namespace pm::osu {
// Only messages supplied by this host are suitable for the Island.
struct ComponentError : std::runtime_error {
    using std::runtime_error::runtime_error;
};
}
