// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "plugins/store.h"
#define YADA_HOST
#include "../../plugins/sdk/yada_plugin.h"
#undef YADA_HOST

namespace pm::plugins {
struct SongSearch;
struct QueueArtwork;
struct Module {
    fs::path directory;
    std::vector<std::unique_ptr<Handle>> locks;
    HMODULE image{};
    YadaHandlerV1 handle{};
    // Optional choice keys registered by a native module on startup.
    std::array<std::string,2> roomEffects;
    std::map<std::string,std::shared_ptr<SongSearch>> searches;
    std::shared_ptr<QueueArtwork> queueArtwork;
    ~Module(){if(image)FreeLibrary(image);}
};
void authenticate(Package& package);
void collectPackages(const fs::path& root,const Store& store);
}
