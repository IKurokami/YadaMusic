// SPDX-License-Identifier: GPL-3.0-only
// Run with a signed Store directory or --online. Only creates temporary profiles.
#include "plugins/market.h"
#include "plugins/runtime.h"
#include "plugins/surface.h"
#include "ui/catalog_client.h"
#include <iostream>
#include <set>
#include <cstring>

using namespace pm::plugins;
namespace fs=std::filesystem;
using Json=nlohmann::json;
#define CHECK(test) do{if(!(test))throw std::runtime_error(std::string(#test)+" at line "+std::to_string(__LINE__));}while(false)

namespace {
struct Host {
    Entry& entry;
    std::set<std::string> commands;
    unsigned draws{};
    std::string value(std::string_view key){
        if(key=="offline"||key=="panel")return "1";
        if(key=="panel.ui")return "2";
        if(key=="page")return "plugins";
        if(key=="layout")return "apple";
        if(key=="volume")return "0.6";
        if(key=="directory")return pm::utf8(entry.module->directory.wstring());
        if(key=="data.directory")return pm::utf8(entry.module->storage.wstring());
        if(key.starts_with("setting.")){
            for(auto& option:entry.installed.options)if(option.key==key.substr(8))return entry.option(option);
        }
        if(key.starts_with("file.")&&entry.installed.bundle){
            auto& files=entry.installed.bundle->files;
            if(auto it=files.find(std::string(key.substr(5)));it!=files.end())return it->second;
        }
        return {};
    }
    void event(const char* name,const char* target=""){
        YadaEventV1 e{};
        e.size=sizeof(e);e.abi=1;e.event=name;e.target=target;e.context=this;
        e.width=960;e.height=720;
        e.query=[](void* p,const char* key,char* out,uint32_t size)->uint32_t{
            auto text=static_cast<Host*>(p)->value(key);
            if(out&&size>text.size())std::memcpy(out,text.c_str(),text.size()+1);
            return uint32_t(text.size()+1);
        };
        e.send=[](void* p,const char* cmd,const char*,const char*,double)->int{
            static_cast<Host*>(p)->commands.insert(cmd);return 1;
        };
        e.draw=[](void* p,const char*,float,float,float,float,float,uint32_t){++static_cast<Host*>(p)->draws;};
        e.background=[](void*,YadaJobV1 callback,void* data)->int{
            callback(data,[](void*){},nullptr);return 1;
        };
        e.snapshot=[](void*,uint32_t,YadaLiveV1*)->int{return 0;};
        e.shape=[](void* p,uint32_t,float,float,float,float,float,uint32_t,uint32_t)->int{
            ++static_cast<Host*>(p)->draws;return 1;
        };
        entry.module->handle(&e);
    }
    void exercise(){
        const auto& id=entry.installed.id;
        if(!entry.installed.allows("native")){
            CHECK(id=="b2-spirit"&&entry.installed.bundle&&entry.installed.bundle->images.size()==3);
            Context ctx;ctx.full=true;ctx.event="startup";
            CHECK(run(entry,ctx).error.empty());
            ctx.event="frame";ctx.frame={1.,.005,120,300,1100,780,0,0,0,true};
            auto frame=run(entry,ctx);CHECK(frame.error.empty()&&!frame.strokes.empty());
            return;
        }
        auto m=entry.module;
        CHECK(m&&m->image&&m->handle&&entry.installed.bundle->files.contains("plugin.cpp"));
        event("startup");event("views");event("panel");
        if(id=="native-fonts"){
            CHECK(m->fonts&&entry.installed.options.size()==4);
            int roles[4]{};
            m->fonts(nullptr,[](void*,const char* key)->int{
                std::string_view name=key;
                return name=="interface"?-1:name=="headings"?-2:name=="songs"?-3:name=="lyrics"?-4:0;
            },roles);
            CHECK(roles[0]==-1&&roles[1]==-2&&roles[2]==-3&&roles[3]==-4);
        }else if(id=="native-smart-mix"){
            CHECK(m->mix);
            YadaMixRuleV1 rules[]={{0,L""},{2,L"3"}};
            YadaSelectionV1 job{};
            CHECK(m->mix(rules,2,0,0,0,&job));
            for(unsigned i=1;i<=50;++i){
                YadaMixSongV1 track{i,0,0,i,0,0,i%2,L"",L"",L"",L""};
                CHECK(job.consider(job.context,&track,0,i));
            }
            uint64_t ids[10]{};
            CHECK(job.finish(job.context,ids,10)==10&&ids[0]==49&&ids[9]==31);
            job.release(job.context);
            CHECK(!m->mix(rules,2,0,0,999,&job));
        }else if(id=="native-spotify"){
            CHECK(m->request&&m->cancel&&commands.contains("spotify.auth"));
            pm::spotifyui::Client client(m,{});
            auto raw=client.run("auth",Json::array(),{});
            CHECK(!raw.empty()&&!raw.contains("refreshToken")&&!raw.contains("accessToken"));
            auto auth=Json::parse(raw).get<yada::spotify::AuthSummary>();
            CHECK(!auth.signedIn&&auth.offline&&!auth.allFollowers.has_value());
            auth.allFollowers=false;auth.privateSessionSeconds=32;
            auto copy=Json(auth).get<yada::spotify::AuthSummary>();
            CHECK(copy.allFollowers==false&&copy.privateSessionSeconds==32);
            yada::spotify::SpotifyItem item;item.title="Test";
            CHECK(!Json(item).get<yada::spotify::SpotifyItem>().colorRgb.has_value());
            item.colorRgb=0xaabbcc;
            CHECK(Json(item).get<yada::spotify::SpotifyItem>().colorRgb==0xaabbcc);
            CHECK(client.artwork("http://invalid.example/art",{}).empty());
            client.lifetime.request_stop();
            CHECK(client.run("auth",Json::array(),{}).empty());
            CHECK(entry.installed.bundle->files.contains("session.h")&&entry.installed.bundle->files.contains("client.h"));
        }else if(id=="native-titlebar"){
            CHECK(commands.contains("titlebar.right"));
            event("paint","volume");event("activate","volume");CHECK(draws>=2&&commands.contains("mute"));
        }else if(id=="native-remote"){
            CHECK(commands.contains("pairing")&&value("file.remote.html").size()>1000);
        }else if(id=="native-scrobbler"){
            CHECK(commands.contains("heartbeat.subscribe")&&entry.installed.bundle->files.contains("journal.h"));
            CHECK(entry.option(entry.installed.options[0])=="Off");
        }else if(id=="native-visualizer"){
            CHECK(commands.contains("room.visualizer"));
            event("paint","preview.listen.1");CHECK(draws>0);
        }else if(id=="native-discord"){
            CHECK(commands.contains("status")&&commands.contains("panel.available"));
        }else if(id=="native-youtube-comments"){
            CHECK(commands.contains("sidebar.symbol.comments")||commands.contains("sidebar.comments"));
        }else if(id=="native-osu"){
            CHECK(commands.contains("osu.enable")&&commands.contains("sidebar.add"));
            CHECK(fs::is_regular_file(m->surface));
            // The renderer must open, deliver distinct frames and release the
            // child process and all module handles before removal.
            fs::create_directories(m->storage);
            auto chart=m->storage/"test.osu";
            save(chart,"osu file format v14\n\n[General]\nAudioFilename: test.wav\nMode: 0\n\n"
                       "[Metadata]\nTitle:Test\nArtist:Test\nCreator:Test\nVersion:Test\n\n"
                       "[Difficulty]\nHPDrainRate:5\nCircleSize:4\nOverallDifficulty:5\nApproachRate:5\n"
                       "SliderMultiplier:1.4\nSliderTickRate:1\n\n[TimingPoints]\n0,500,4,2,1,80,1,0\n\n"
                       "[HitObjects]\n64,192,1500,1,0,0:0:0:0:\n320,100,2500,1,0,0:0:0:0:\n"
                       "200,240,3500,1,0,0:0:0:0:\n");
            {
                Surface worker;
                CHECK(worker.open(m->surface,pm::utf8(chart.wstring()),"",320,180));
                std::vector<unsigned char> a(320*180*4),b(a.size());
                CHECK(!worker.render(1400,a.data(),a.size()-1));
                CHECK(worker.render(1400,a.data(),a.size()));
                CHECK(worker.render(2400,b.data(),b.size())&&a!=b);
            }
            // A missing chart must return promptly and release the worker and DLL.
            Surface invalid;
            CHECK(!invalid.open(m->surface,pm::utf8((m->storage/"missing.osu").wstring()),"",256,160));
        }else CHECK(false);
        event("shutdown");
    }
};

template<class F> void rejected(F&& fn){
    bool failed=false;try{fn();}catch(...){failed=true;}CHECK(failed);
}

void change(Store& s,const fs::path& root,const std::string& id,Operation op,int choice=0){
    auto next=s;
    auto row=next.find(id);
    CHECK(row&&next.mutate(op,size_t(row-next.entries.data()),choice));
    next.commit(root);
    s=std::move(next);
}

void exercise(const fs::path& root,const fs::path& feed,const std::string& id,bool online){
    CHECK(fs::create_directory(root));
    std::vector<std::string> requests;
    Store s;
    s.onRequest=[&](std::string_view relative){requests.emplace_back(relative);};
    s.load(root,false);
    CHECK(s.ready&&!s.safe&&requests.empty()&&fs::is_empty(root));
    if(!online)s.market=feed;
    s.refresh(root);
    CHECK(requests.size()==1&&requests.front()=="index.json");
    auto row=s.find(id);
    CHECK(row&&!row->module&&!row->installed&&!row->active());
    auto offer=row->offered;
    CHECK(offer.object.size()==64&&!offer.bundle&&offer.source.empty()&&offer.digest.empty());
    CHECK(!fs::exists(root/"PluginPackages")&&!fs::exists(root/"plugin-data"));
    auto total=offer.bytes;
    auto index=size_t(row-s.entries.data());
    if(!offer.compatible()){
        CHECK(offer.edition=="full"&&!s.mutate(Install,index)&&requests.size()==1);
        std::cout<<id<<"  Full-only gate OK\n";return;
    }
    auto draft=s;
    CHECK(draft.mutate(Install,index)&&requests.size()==1&&!draft.active(id));
    std::stop_source stop;stop.request_stop();
    rejected([&]{draft.commit(root,stop.get_token());});
    CHECK(requests.size()==1&&!fs::exists(root/"plugins.json")&&!fs::exists(root/"PluginPackages"));
    change(s,root,id,Install);
    row=s.find(id);
    CHECK(s.active(id)&&row->installed.bundle&&requests.at(1)=="objects/"+offer.object);
    auto manifest=Json::parse(row->installed.manifest);
    bool native=offer.allows("native");
    size_t expected=2+(native?manifest.at("artifacts").size():0);
    CHECK(requests.size()==expected);
    fs::path installed;
    uint64_t bytes=row->installed.manifest.size();
    if(native){
        installed=row->module->directory;
        size_t nextObject=2;
        for(auto& [name,sha]:manifest.at("artifacts").items()){
            CHECK(requests.at(nextObject++)=="objects/"+sha.get<std::string>());
            auto data=read(installed/name,64u<<20);
            CHECK(!data.empty()&&sha256(data)==sha.get<std::string>());
            bytes+=data.size();
        }
        CHECK(read(installed/"receipt.json",262144)==row->installed.manifest);
    }
    CHECK(total==bytes);
    Host{*row}.exercise();
    if(id=="native-fonts"){s.draft=L"Segoe UI";change(s,root,id,SaveField,2);}
    if(id=="native-visualizer"){change(s,root,id,Choose,2);change(s,root,id,Choose,68);}
    if(id=="native-smart-mix"){s.find(id)->data="[[1,\"Mix\",false,0,2,[[0,\"\"]]]]";s.commit(root);}
    {
        Store loaded;loaded.onRequest=s.onRequest;loaded.load(root,false);
        CHECK(loaded.active(id)&&bool(loaded.module(id))==native);
        auto restored=loaded.find(id);
        if(id=="native-fonts")CHECK(restored->option(restored->installed.options.at(2))=="Segoe UI");
        if(id=="native-visualizer"){
            CHECK(restored->option(restored->installed.options.at(0))=="Spectrum");
            CHECK(restored->option(restored->installed.options.at(1))=="Particles");
        }
        if(id=="native-smart-mix")CHECK(restored->data==s.find(id)->data);
        Store safe;safe.onRequest=s.onRequest;safe.load(root,true);
        CHECK(!safe.active(id)&&!safe.module(id));
    }
    auto data=root/"plugin-data"/id;
    fs::create_directories(data/"cache");
    save(data/"cache"/"image.bin","private test bytes");
    if(id=="native-spotify")for(auto file:{"session.dat","session.dat.new","session.dat.prev"})save(data/file,"test");
    if(id=="native-scrobbler")save(data/"journal.dat","test");
    if(id=="native-osu"){
        fs::create_directories(root/"cache");
        save(root/"cache/native-osu-library-v1.json","test");
        save(root/"cache/native-osu-library-v1.json.42.tmp","test");
    }
    fs::create_directories(root/"plugin-data"/"other");
    save(root/"plugin-data"/"other"/"sentinel","keep");
    change(s,root,id,Toggle);
    CHECK(!s.active(id)&&!s.module(id)&&fs::is_regular_file(data/"cache/image.bin"));
    if(native){
        CHECK(fs::exists(installed/"plugin.dll"));
        fs::rename(installed/"plugin.dll",installed/"plugin.missing");
        rejected([&]{change(s,root,id,Toggle);});
        CHECK(!s.active(id)&&requests.size()==expected&&!fs::exists(installed/"plugin.dll"));
        fs::rename(installed/"plugin.missing",installed/"plugin.dll");
    }
    change(s,root,id,Toggle);
    CHECK(s.active(id)&&requests.size()==expected);
    auto pinned=s.module(id);
    change(s,root,id,Remove);
    CHECK(!s.active(id)&&!s.find(id)->installed&&!s.find(id)->module&&!s.find(id)->prior);
    if(native){
        CHECK(cleanupPending(root)&&fs::exists(installed/"plugin.dll"));
        pinned.reset();
    }
    collectPackages(root,s);
    CHECK(!cleanupPending(root)&&!fs::exists(data)&&!fs::exists(root/"PluginCleanup"));
    CHECK(!fs::exists(root/"PluginPackages"));
    CHECK(!fs::exists(root/"cache/native-osu-library-v1.json")&&!fs::exists(root/"cache/native-osu-library-v1.json.42.tmp"));
    CHECK(read(root/"plugin-data"/"other"/"sentinel",16)=="keep");
    CHECK(Json::parse(read(root/"plugins.json",catalogLimit)).at("installed").empty());
    CHECK(!read(root/"plugins.json",catalogLimit).contains(id));
    Store fresh;fresh.onRequest=s.onRequest;fresh.load(root,false);
    CHECK(!fresh.safe&&!fresh.active(id)&&!fresh.find(id)->installed&&requests.size()==expected);
    for(auto& file:fs::recursive_directory_iterator(root))if(file.is_regular_file()){
        auto rel=file.path().lexically_relative(root).generic_string();
        CHECK(rel=="plugins.json"||rel=="plugin-index.json"||rel=="plugin-data/other/sentinel");
    }
    std::cout<<id<<"  index=1  get="<<(expected-1)<<"  bytes="<<bytes
             <<"  restart/toggle/remove downloads=0  leftovers=0  API OK\n"<<std::flush;
}
void combined(const fs::path& root,const fs::path& feed){
    CHECK(fs::create_directory(root));
    Store s;
    s.load(root,false);
    s.market=feed;
    size_t gets=0;
    s.onRequest=[&](std::string_view name){CHECK(name.starts_with("objects/"));++gets;};
    std::vector<std::string> ids;
    for(auto& row:s.entries)if(row.offered.compatible())ids.push_back(row.offered.id);
    for(auto& id:ids)change(s,root,id,Install);
    auto total=gets;
    for(auto& id:ids)CHECK(s.active(id));
    CHECK(s.mutate(AllOff,0));
    s.commit(root);
    for(auto& id:ids)CHECK(!s.active(id)&&!s.module(id)&&s.find(id)->installed);
    Store restored;
    restored.onRequest=s.onRequest;
    restored.load(root,false);
    CHECK(!restored.safe);
    for(auto& id:ids){
        CHECK(!restored.active(id));
        change(restored,root,id,Toggle);
        CHECK(restored.active(id));
    }
    // Uninstall a single provider under a Windows file lock. Other installed
    // packages and their saved settings must remain usable.
    auto cache=root/"plugin-data/native-spotify";
    fs::create_directories(cache);
    save(cache/"locked","in use");
    {
        pm::Handle lock(CreateFileW((cache/"locked").c_str(),GENERIC_READ,0,nullptr,OPEN_EXISTING,0,nullptr));
        CHECK(lock.h!=INVALID_HANDLE_VALUE);
        change(restored,root,"native-spotify",Remove);
        CHECK(cleanupPending(root));
        CHECK(restored.active("native-remote"));
        rejected([&]{change(restored,root,"native-spotify",Install);});
    }
    CHECK(!cleanupPending(root)&&!fs::exists(cache));
    CHECK(gets==total+1); // The explicit retry verified its manifest only.
    for(auto& id:ids)if(id!="native-spotify")change(restored,root,id,Remove);
    collectPackages(root,restored);
    CHECK(gets==total+1&&!fs::exists(root/"PluginPackages")&&!fs::exists(root/"plugin-data"));
    CHECK(!fs::exists(root/"PluginCleanup"));
    CHECK(Json::parse(read(root/"plugins.json",catalogLimit)).at("installed").empty());
    std::cout<<"All "<<ids.size()<<" compatible plugins together, all off, locks and removal OK\n";
}

void interrupted(const fs::path& root,const fs::path& feed){
    CHECK(fs::create_directory(root));
    auto broken=root/"kit";
    fs::create_directories(broken/"objects");
    auto profile=root/"profile";
    CHECK(fs::create_directory(profile));
    Store current;
    current.load(profile,false);
    current.market=broken;
    auto index=Json::parse(bundled());
    index.at("plugins").at(0)["bytes"]=1;
    rejected([&]{current.mergeIndex(index.dump());});
    CHECK(!current.safe&&current.entries.size()==11);
    auto id="native-spotify";
    auto row=current.find(id);
    auto object=fs::path("objects")/row->offered.object;
    save(broken/object,"damaged");
    rejected([&]{change(current,profile,id,Install);});
    CHECK(!current.active(id)&&fs::is_empty(profile));
    fs::copy_file(feed/object,broken/object,fs::copy_options::overwrite_existing);
    auto package=Json::parse(read(feed/object,262144));
    for(auto& [file,h]:package.at("artifacts").items()){
        auto asset=fs::path("objects")/h.get<std::string>();
        if(file=="plugin.dll")save(broken/asset,"wrong binary");
        else fs::copy_file(feed/asset,broken/asset);
    }
    rejected([&]{change(current,profile,id,Install);});
    CHECK(!current.active(id)&&fs::is_empty(profile));
    current.market=feed;
    std::stop_source stop;
    int requests=0;
    current.onRequest=[&](std::string_view){if(++requests==2)stop.request_stop();};
    auto draft=current;
    CHECK(draft.mutate(Install,size_t(row-current.entries.data())));
    rejected([&]{draft.commit(profile,stop.get_token());});
    CHECK(requests==2&&!current.active(id)&&fs::is_empty(profile));
    // A failed atomic profile replacement must remove temporary files,
    // newly staged packages and empty data folders.
    fs::create_directory(profile/"plugins.json");
    rejected([&]{change(current,profile,id,Install);});
    fs::remove(profile/"plugins.json");
    CHECK(fs::is_empty(profile));
    std::cout<<"Modified index, manifest, DLL, interrupted transfer and save failure rejected OK\n";
}

void migrate(const fs::path& root,const fs::path& feed){
    CHECK(fs::create_directory(root));
    for(auto name:{"plugin-market.json","plugin-catalog.json","plugin-market.json.tmp","plugin-catalog.json.tmp"})
        save(root/name,"obsolete payload");
    save(root/"plugins.json",R"({"schema":1,"installed":[{"package":{"id":"native-fonts"},"enabled":true,"options":{"interface":"Arial"}}]})");
    Store s;
    int gets=0;
    s.onRequest=[&](std::string_view){++gets;};
    s.load(root,false);
    s.market=feed;
    auto id="native-fonts";
    CHECK(gets==0&&!s.safe&&!s.active(id)&&s.find(id)->legacy&&s.find(id)->update());
    CHECK(!s.mutate(Toggle,size_t(s.find(id)-s.entries.data())));
    for(auto& file:fs::directory_iterator(root))CHECK(file.path().filename()=="plugins.json");
    s.commit(root);
    Store disabled;
    disabled.load(root,false);
    CHECK(!disabled.active(id)&&disabled.find(id)->legacy);
    change(s,root,id,Install);
    CHECK(s.active(id)&&gets==2&&s.find(id)->options.at("interface")=="Arial");
    change(s,root,id,Remove);
    CHECK(!read(root/"plugins.json",catalogLimit).contains("Arial"));
    CHECK(!fs::exists(root/"PluginPackages"));
    std::cout<<"Legacy registration stayed disabled, old caches removed, chosen settings recovered OK\n";
}

void rollback(const fs::path& root,const fs::path& feed,const fs::path& legacy){
    CHECK(fs::create_directory(root));
    Store s;
    s.market=feed;
    s.mergeMarket(read(legacy,8*catalogLimit));
    auto id="native-osu";
    if(!s.find(id)->offered.compatible())return;
    change(s,root,id,Install);
    auto previous=s.module(id)->directory;
    s.mergeIndex(bundled());
    CHECK(s.find(id)->update());
    change(s,root,id,Install);
    auto current=s.module(id)->directory;
    CHECK(current!=previous&&fs::exists(previous/"plugin.dll"));
    size_t requests=0;
    s.onRequest=[&](std::string_view){++requests;};
    auto pin=s.module(id);
    change(s,root,id,Rollback);
    collectPackages(root,s);
    CHECK(s.module(id)->directory==previous&&fs::exists(current/"plugin.dll"));
    pin.reset();
    collectPackages(root,s);
    CHECK(!fs::exists(current)&&fs::exists(previous/"plugin.dll"));
    change(s,root,id,Remove);
    CHECK(requests==0&&!fs::exists(root/"PluginPackages"));
    std::cout<<"Legacy signed update, offline rollback and retiring the replaced DLL OK\n";
}

void spotifyUpdate(const fs::path& root,const fs::path& feed,const fs::path& previous){
    CHECK(fs::create_directory(root));
    auto id="native-spotify";
    Store old;
    old.market=previous;
    old.load(root,false);
    CHECK(!old.safe&&old.find(id)&&old.find(id)->offered.version=="0.2.0");
    change(old,root,id,Install);
    auto before=old.module(id)->directory;
    auto data=old.module(id)->storage;
    save(data/"session.dat","session sentinel");
    change(old,root,id,Choose,65);
    change(old,root,id,Toggle);
    CHECK(!old.active(id)&&old.find(id)->options.at("language")=="vi");
    Store current;
    size_t reads=0;
    current.onRequest=[&](std::string_view){++reads;};
    current.load(root,false);
    current.market=feed;
    CHECK(!current.safe&&!current.active(id)&&current.find(id)->update()&&!reads);
    change(current,root,id,Install);
    auto row=current.find(id);
    CHECK(row&&!row->enabled&&!row->module&&!row->update());
    CHECK(row->installed.version=="0.5.0"&&row->prior.version=="0.2.0");
    CHECK(row->options.at("language")=="vi"&&read(data/"session.dat",64)=="session sentinel");
    auto count=reads;
    change(current,root,id,Toggle);
    auto after=current.module(id)->directory;
    CHECK(before!=after&&read(before/"plugin.dll",64u<<20)==read(after/"plugin.dll",64u<<20));
    change(current,root,id,Rollback);
    CHECK(current.active(id)&&current.module(id)->directory==before&&current.find(id)->update());
    collectPackages(root,current);
    CHECK(!fs::exists(after)&&read(data/"session.dat",64)=="session sentinel");
    change(current,root,id,Remove);
    CHECK(reads==count&&!fs::exists(data)&&!fs::exists(root/"PluginPackages"));
    std::cout<<"Spotify 0.2.0 to 0.5.0: identical runtime, disabled state, settings, session, rollback and removal OK\n";
}

}

int wmain(int argc,wchar_t** argv)try{
    CHECK(argc>=2&&argc<=4);
    bool online=std::wstring_view(argv[1])==L"--online";
    auto feed=online?fs::path{}:fs::absolute(argv[1]);
    auto root=fs::temp_directory_path()/std::format("YadaStore-{}-{}",GetCurrentProcessId(),GetTickCount64());
    CHECK(fs::create_directory(root));
    std::cout<<"Testing "<<root.string()<<'\n'<<std::flush;
    Store index;
    index.mergeIndex(bundled());
    CHECK(index.entries.size()==11);
    for(auto& e:index.entries)exercise(root/e.offered.id,feed,e.offered.id,online);
    if(!online){
        interrupted(root/"interrupted",feed);
        migrate(root/"migration",feed);
        combined(root/"combined",feed);
        if(argc>=3)rollback(root/"rollback",feed,fs::absolute(argv[2]));
        if(argc==4)spotifyUpdate(root/"upgrade",feed,fs::absolute(argv[3]));
    }
    fs::remove_all(root);
    std::cout<<"All 11 listings checked\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
