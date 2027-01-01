// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "plugins/store.h"
#define YADA_HOST
#include "../../plugins/sdk/yada_plugin.h"
#undef YADA_HOST
#include "../../plugins/sdk/yada_providers.h"

namespace pm::plugins {
struct SongSearch;
struct QueueArtwork;
struct Module {
    fs::path directory,storage,surface;
    std::vector<std::unique_ptr<Handle>> locks;
    HMODULE image{};
    YadaHandlerV1 handle{};
    YadaFontsFnV1 fonts{};
    YadaMixFnV1 mix{};
    YadaRequestFnV1 request{};
    YadaCancelFnV1 cancel{};
    // Optional choice keys registered by a native module on startup.
    std::array<std::string,2> roomEffects;
    std::map<std::string,std::shared_ptr<SongSearch>> searches;
    std::shared_ptr<QueueArtwork> queueArtwork;
    std::string owner;
    void trackStorage(const std::string& id,bool create);
    ~Module();
};
std::string verifyDocument(std::string_view document);
std::string sha256(std::string_view data);
void authenticate(Package& package);
bool cleanupPending(const fs::path& root);
void collectPackages(const fs::path& root,const Store& store);
}
