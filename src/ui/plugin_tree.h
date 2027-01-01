// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "plugins/store.h"
#include "ui/studio_icons.h"
namespace pm {
class Canvas;
struct Rect;
namespace studioIcons {
bool draw(Canvas& canvas,Rect area,Icon index,float size=19);
}
}
namespace pm::plugins {
struct FileRow {std::string name;int group;};
inline std::vector<FileRow> projectTree(const Package& p){
    std::vector<FileRow> entries;
    for(auto& [key,_]:p.bundle->files){
        auto type=studioIcons::file(wide(key));
        bool docs=type==studioIcons::Markdown||type==studioIcons::Readme;
        bool config=type==studioIcons::Json||type==studioIcons::File;
        entries.push_back({key,docs?2:config?3:0});
    }
    for(auto& [key,_]:p.bundle->images)entries.push_back({key,1});
    std::ranges::sort(entries,{},[](const auto& a){return std::tuple{a.group,a.name!="main.lua"&&a.name!="plugin.inl",std::string_view(a.name)};});
    return entries;
}
}
