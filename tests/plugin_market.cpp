// SPDX-License-Identifier: GPL-3.0-only
// Invoke only with a temporary profile and copies of signed test feeds.
#include "plugins/market.h"
#include <iostream>
using namespace pm;
using namespace pm::plugins;
#define EXPECT(x) do{if(!(x)){std::cerr<<"Failed at "<<__LINE__<<"\n";return 1;}}while(false)

int wmain(int argc,wchar_t** argv)try{
    if(argc<4)return 2;
    fs::path profile=argv[1],feed=argv[2];
    std::string id=utf8(argv[3]);
    EXPECT(!fs::exists(profile/"plugins.json")&&!fs::exists(profile/"PluginPackages"));
    fs::create_directories(profile);
    Store s;
    s.load(profile,false);
    if(feed!=L"online"){
        s.market=feed;
        s.refreshMarket();
    }else EXPECT(s.market.empty());
    auto row=s.find(id);
    EXPECT(row&&row->offered&&!row->installed&&!row->module&&!fs::exists(profile/"PluginPackages"));
    auto change=[&](Operation op){
        auto draft=s;
        if(!draft.mutate(op,size_t(s.find(id)-s.entries.data())))return false;
        draft.commit(profile);
        s=std::move(draft);
        return true;
    };
    EXPECT(change(Install)&&s.module(id));
    auto initial=s.module(id)->directory;
    EXPECT(fs::exists(initial/"plugin.dll"));
    auto verifyRestart=[&]{
        Store restarted;restarted.load(profile,false);
        return bool(restarted.module(id));
    };
    EXPECT(verifyRestart());
    Store safe;safe.load(profile,true);
    EXPECT(!safe.module(id)&&!safe.active(id));
    EXPECT(change(Toggle)&&!s.module(id)&&!verifyRestart());
    EXPECT(change(Toggle)&&s.module(id)&&verifyRestart());
    if(argc==4)return 0;
    if(argc>=6){
        s.market=argv[5];s.refreshMarket();
        EXPECT(s.find(id)->update());
        EXPECT(change(Install)&&s.module(id)->directory!=initial&&verifyRestart());
        EXPECT(change(Rollback)&&s.module(id)->directory==initial&&verifyRestart());
    }
    EXPECT(change(Toggle));
    save(initial/"plugin.dll","modified");
    bool rejected=false;
    try{change(Toggle);}catch(...){rejected=true;}
    EXPECT(rejected&&!verifyRestart());
    EXPECT(change(Remove));
    collectPackages(profile,s);
    EXPECT(!fs::exists(initial)&&!verifyRestart());
    std::cout<<"Install, restart, safe mode, toggle, integrity and uninstall OK\n";
    return 0;
}catch(const std::exception& err){std::cerr<<err.what()<<'\n';return 1;}
