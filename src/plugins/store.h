// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "platform.h"
#include "color.h"
#include <map>
#include <set>
#include <optional>
#include <stop_token>

namespace pm::plugins {
template<class Tag> struct Native;
using Values=std::map<std::string,std::string>;
struct Option {
    std::string key,label;
    std::vector<std::string> choices;
    std::string kind="choice",group,hint,when,initial;
};
struct Block {std::string heading,text,image;};
struct Station {std::string title,url;};
struct Bundle {
    Values files,images;
    std::vector<Station> stations;
    std::vector<Block> panels;
    std::set<std::string> events;
};
struct Module;
struct Package {
    std::string digest; // signed native package identity
    std::shared_ptr<const Bundle> bundle;
    std::string id,name,author,version,description,category,license,changes,edition;
    std::string source,manifest;
    unsigned api{};
    int review{};
    std::vector<std::string> permissions;
    std::vector<Option> options;
    Values effects;
    bool allows(std::string_view name)const;
    bool compatible()const;
    explicit operator bool()const{return !id.empty();}
};
struct Entry {
    Package offered,installed,prior;
    std::shared_ptr<Module> module;
    Values options;
    bool enabled{},blocked{},panelOnly{},development{};
    std::string error,data,localBuild;
    Str title,note,button;
    std::array<Str,8> commands{};
    std::optional<uint32_t> accent;
    const Package& display()const{return offered?offered:installed;}
    bool update()const;
    bool active()const;
    std::string option(const Option& o)const;
};
enum Operation {Browse,Installed,Updates,Details,Refresh,Install,Toggle,Remove,Rollback,
    Configure,Source,Confirm,Cancel,Submit,AllOff,Command,Category,Report,ResetOptions,Overview,Preferences,Docs,Code,File,Choose,StationPlay,Gallery,PreviousFile,NextFile,RunCommand,SaveField,Tree,Categories,Panel,PanelAction,Studio,EditCopy};
struct PanelItem {
    std::string kind;
    Str label,body;
    int slot{};
};
struct Store {
    std::vector<Entry> entries;
    std::set<std::string> blocked;
    unsigned revision{};
    bool ready{},busy{},safe{};
    fs::path market;
    void refreshMarket();
    void mergeMarket(std::string_view raw);
    void commit(const fs::path& root,std::stop_token stop={});
    void prepareModules(const fs::path& root,bool install,std::stop_token stop={});
    std::shared_ptr<Module> module(std::string_view id){
        auto e=find(id);
        return !safe&&e&&e->active()?e->module:nullptr;
    }
    bool active(std::string_view id){
        auto entry=find(id);
        return !safe&&entry&&entry->active();
    }
    Operation filter=Browse,confirm=Cancel,section=Overview;
    int file{},sheet{},gallery{};
    unsigned collapsed{};
    bool dockBottom()const;
    bool hasOverlay()const;
    std::string selected,category;
    Str status,draft;
    void load(const fs::path& root,bool safeMode);
    void merge(std::string_view catalog);
    std::string snapshot()const;
    void restore(std::string_view serialized);
    bool mutate(Operation op,size_t index,int option=0);
    void style(Theme& result)const;
    bool artistFirst()const;
    Entry* find(std::string_view id);
};
constexpr size_t catalogLimit=2*1024*1024;
std::string_view bundled();
std::string_view bundledMarket();
std::string_view nativeManifest();
unsigned apiLevel();
void save(const fs::path& root,const std::string& data);
std::string read(const fs::path& path,size_t limit);
}
