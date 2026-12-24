#pragma once
#include "models/shuffle.h"
#include <numeric>

namespace yada {
// Every occurrence has a positive ID, including repeated tracks in a playlist.
// Zero is the desktop core's sentinel for "no previous song".
inline std::vector<int> order(const std::vector<pm::Track>& songs, int previous, std::mt19937& rng) {
    pm::Ids ids(songs.size());
    std::iota(ids.begin(), ids.end(), pm::Id(1));
    auto lookup = [&](pm::Id id) { return &songs.at(id - 1); };
    pm::shuffleSongs(ids, 0, rng, lookup,
        previous >= 0 && size_t(previous) < songs.size() ? previous + 1 : 0);
    std::vector<int> result;
    result.reserve(ids.size());
    for (auto id : ids) result.push_back(int(id - 1));
    return result;
}
}
