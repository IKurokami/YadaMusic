#pragma once
// The shared shuffle implementation only asks for normalized names and
// per-occurrence IDs. MediaStore, URIs and Android permissions stay on the JVM.
#include <algorithm>
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace pm {
using Id = std::uint64_t;
using Ids = std::vector<Id>;
using Str = std::wstring;
using View = std::wstring_view;
struct Track {
    Str artist, album;
    bool music() const { return false; } // local tracks, no online artist list
};
// The Kotlin boundary already trims and lowercases Unicode using the root locale.
inline View trim(View text) { return text; }
inline Str lower(View text) { return Str(text); }
}
