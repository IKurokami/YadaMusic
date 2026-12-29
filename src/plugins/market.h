// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "plugins/store.h"
#define YADA_HOST
#include "../../plugins/sdk/yada_plugin.h"
#undef YADA_HOST

namespace pm::plugins {
struct Module {
    fs::path directory;
    std::vector<std::unique_ptr<Handle>> locks;
    HMODULE image{};
    YadaHandlerV1 handle{};
    ~Module(){if(image)FreeLibrary(image);}
};
void authenticate(Package& package);
void collectPackages(const fs::path& root,const Store& store);
}
