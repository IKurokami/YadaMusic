#pragma once
#include "platform.h"

namespace pm {
// Call only after the player, its workers and both SQLite connections are gone.
enum class ResetResult { Done, Busy, Unsafe, Incomplete };
ResetResult resetProfile(const fs::path& root);
}
