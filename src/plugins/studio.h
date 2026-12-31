// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "plugins/store.h"
namespace pm::plugins::studio {
struct Build {
    Entry entry;
    fs::path dll;
    Str log;
};
bool editable(std::string_view name);
fs::path create(const fs::path& root,bool cpp,const Package* source=nullptr);
Build compile(const fs::path& folder);
void load(Build& build);
void install(Build& build,const fs::path& dir);
Entry restore(const fs::path& root,const std::string& id,const std::string& tag,bool activate);
using Apply=std::function<Str(std::string id,Entry preview)>;
void open(HWND owner,const fs::path& root,const Package* source,Apply apply);
}
