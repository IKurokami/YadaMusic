// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "models/grouping.h"
#include <sstream>

namespace pm {
// Settings store directory prefixes, whereas Library uses paths without
// a trailing separator. Keep the separator on drive roots (C:\).
inline Str folderPrefix(View path){
    auto key=lower(path);
    if(!key.empty()&&key.back()!=L'\\')key+=L'\\';
    return key;
}
inline std::vector<Group> folderSources(const Str& saved){
    std::vector<Group> roots;
    std::wistringstream lines(saved);
    std::unordered_set<Str> seen;
    for(Str line;std::getline(lines,line);){
        if(line.empty()||!seen.emplace(folderPrefix(line)).second)continue;
        fs::path path(line);
        if(!path.has_filename()&&path!=path.root_path())path=path.parent_path();
        roots.push_back({path.native(),{}});
    }
    return roots;
}
// Merge after grouping on the sort worker. Look up ancestors once per
// distinct directory, never once per track per configured source.
inline void includeFolderSources(std::vector<Group>& groups,const Str& saved){
    auto roots=folderSources(saved);
    if(roots.empty())return;
    std::unordered_map<Str,size_t> index;
    for(size_t i=0;i<roots.size();++i)index.emplace(folderPrefix(roots[i].title),i);
    for(auto& group:groups){
        auto key=folderPrefix(group.title);
        const bool direct=index.contains(key);
        while(!key.empty()){
            if(auto it=index.find(key);it!=index.end()){
                auto& ids=roots[it->second].ids;
                ids.insert(ids.end(),group.ids.begin(),group.ids.end());
            }
            key.pop_back();
            auto slash=key.rfind(L'\\');
            if(slash==Str::npos)break;
            key.resize(slash+1);
        }
        // Keep existing subfolder tiles and individually imported files.
        if(!direct)roots.push_back(std::move(group));
    }
    groups=std::move(roots);
}
}
