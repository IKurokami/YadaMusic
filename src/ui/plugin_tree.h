// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "plugins/store.h"
namespace pm::plugins {
struct FileRow {std::string name;int group;};
inline std::vector<FileRow> projectTree(const Package& p){
    std::vector<FileRow> entries;
    for(auto& [key,_]:p.bundle->files)entries.push_back({key,(key.ends_with(".lua")||key.ends_with(".cpp")||key.ends_with(".inl"))?0:key.ends_with(".md")?2:3});
    for(auto& [key,_]:p.bundle->images)entries.push_back({key,1});
    std::ranges::sort(entries,{},[](const auto& a){return std::tuple{a.group,a.name!="main.lua"&&a.name!="plugin.inl",std::string_view(a.name)};});
    return entries;
}
}
