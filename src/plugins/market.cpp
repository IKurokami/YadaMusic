// SPDX-License-Identifier: GPL-3.0-only
#include "plugins/market.h"
#include "plugins/studio.h"
#include <nlohmann/json.hpp>
#include <bcrypt.h>
#include "http.h"
#include <mutex>

namespace pm::plugins {
namespace {
using Json=nlohmann::json;
using Bytes=std::vector<unsigned char>;
void verify(bool ok){if(!ok)throw std::runtime_error("Plugin verification failed");}
Bytes unhex(std::string_view text,size_t count){
    constexpr std::string_view digits="0123456789abcdef";
    verify(text.size()==count*2);
    Bytes result(count);
    for(size_t i=0;i<count;i++){
        auto a=digits.find(text[i*2]),b=digits.find(text[i*2+1]);
        verify(a<16&&b<16);
        result[i]=static_cast<unsigned char>(16*a+b);
    }
    return result;
}
Bytes hash(std::string_view data){
    Bytes digest(32);
    verify(BCryptHash(BCRYPT_SHA256_ALG_HANDLE,nullptr,0,
        reinterpret_cast<PUCHAR>(const_cast<char*>(data.data())),ULONG(data.size()),digest.data(),32)==0);
    return digest;
}
std::string hex(const Bytes& bytes){
    std::string result;
    for(auto byte:bytes)result+=std::format("{:02x}",byte);
    return result;
}
void verifySignature(Bytes digest,Bytes sig){
    auto xy=unhex(YADA_STORE_PUBLIC_KEY,64);
    BCRYPT_ECCKEY_BLOB header{BCRYPT_ECDSA_PUBLIC_P256_MAGIC,32};
    Bytes blob(sizeof(header));
    memcpy(blob.data(),&header,sizeof(header));
    blob.insert(blob.end(),xy.begin(),xy.end());
    BCRYPT_KEY_HANDLE key{};
    verify(BCryptImportKeyPair(BCRYPT_ECDSA_P256_ALG_HANDLE,nullptr,BCRYPT_ECCPUBLIC_BLOB,
                              &key,blob.data(),ULONG(blob.size()),0)==0);
    auto status=BCryptVerifySignature(key,nullptr,digest.data(),32,sig.data(),64,0);
    BCryptDestroyKey(key);
    verify(status==0);
}
Values files(const Package& p){
    return Json::parse(p.manifest).at("artifacts").get<Values>();
}
void checkDirectory(const fs::path& path){
    auto attrs=GetFileAttributesW(path.c_str());
    verify(attrs!=INVALID_FILE_ATTRIBUTES&&(attrs&FILE_ATTRIBUTE_DIRECTORY)&&!(attrs&FILE_ATTRIBUTE_REPARSE_POINT));
}
constexpr size_t limit=64u<<20;
void writeNew(const fs::path& path,const std::string& data){
    Handle file(CreateFileW(path.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr));
    DWORD written{};
    verify(file.h!=INVALID_HANDLE_VALUE&&WriteFile(file,data.data(),DWORD(data.size()),&written,nullptr)&&written==data.size());
}
void stage(const Store& store,const fs::path& dir,const Package& p,std::stop_token stop,
           std::unique_lock<std::recursive_mutex>& lock){
    auto tmp=dir;
    tmp+=std::format(L".stage-{}-{}",GetCurrentProcessId(),GetTickCount64());
    auto artifacts=files(p);
    verify(fs::create_directory(tmp));
    // Only this install can use its staging directory. Let the UI release
    // modules and complete pending removals while the network is busy.
    lock.unlock();
    try{
        for(auto& [name,sha]:artifacts){
            verify(!stop.stop_requested());
            auto bytes=store.object(sha,limit,stop);
            writeNew(tmp/name,bytes);
        }
        verify(!stop.stop_requested());
        writeNew(tmp/"receipt.json",p.manifest);
        lock.lock();
        checkDirectory(dir.parent_path());
        checkDirectory(tmp);
        fs::rename(tmp,dir);
    }catch(...){
        if(!lock.owns_lock())lock.lock();
        std::error_code ec;
        for(auto& [name,_]:artifacts)fs::remove(tmp/name,ec);
        fs::remove(tmp/"receipt.json",ec);fs::remove(tmp,ec);
        throw;
    }
}
// Serialize changes to owned folders and final DLL retirement. A profile
// can still have a copy of the previous Store on the UI or a worker.
std::recursive_mutex lifecycle;
std::map<fs::path,unsigned> live,loadedPackages;
bool plainId(std::string_view id){
    return !id.empty()&&id.size()<=48&&id.front()>='a'&&id.front()<='z'&&
        id.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-")==id.npos;
}
void ensureDirectory(const fs::path& path){
    if(!fs::exists(path))fs::create_directory(path);
    checkDirectory(path);
}
void removeOwned(const fs::path& path,unsigned depth=0){
    verify(depth<64);
    auto attr=GetFileAttributesW(path.c_str());
    if(attr==INVALID_FILE_ATTRIBUTES){
        auto err=GetLastError();
        verify(err==ERROR_FILE_NOT_FOUND||err==ERROR_PATH_NOT_FOUND);return;
    }
    // A link inside app-owned storage is removed as a leaf, never followed.
    if((attr&FILE_ATTRIBUTE_DIRECTORY)&&!(attr&FILE_ATTRIBUTE_REPARSE_POINT)){
        for(auto& item:fs::directory_iterator(path))removeOwned(item.path(),depth+1);
    }
    fs::remove(path);
}
void removeEmpty(const fs::path& path){
    std::error_code ec;
    auto attributes=GetFileAttributesW(path.c_str());
    if(attributes!=INVALID_FILE_ATTRIBUTES&&(attributes&FILE_ATTRIBUTE_DIRECTORY)&&
       !(attributes&FILE_ATTRIBUTE_REPARSE_POINT)&&fs::is_empty(path,ec))fs::remove(path,ec);
}
fs::path marker(const fs::path& root,const std::string& id){
    verify(plainId(id));
    return root/"PluginCleanup"/(id+".json");
}
bool installedOnDisk(const fs::path& root,const std::string& id){
    auto raw=read(root/"plugins.json",10*catalogLimit);
    if(raw.empty())return false;
    auto state=Json::parse(raw);
    verify(state.at("schema")==1);
    for(auto& item:state.at("installed"))if(item.at("package").at("id")==id)return true;
    if(state.contains("studio"))for(auto& item:state.at("studio"))if(item.at("id")==id)return true;
    return false;
}
// Mark before committing the profile. A crash before the atomic save must
// retain the still-installed plugin. Retry a locked file on release/startup.
bool finishRemoval(const fs::path& root,const std::string& id)noexcept{
    try{
        auto queue=root/"PluginCleanup";
        if(!fs::exists(queue))return true;
        checkDirectory(queue);
        auto file=marker(root,id);
        if(!fs::exists(file))return true;
        if(installedOnDisk(root,id)){fs::remove(file);removeEmpty(queue);return true;}
        if(live.contains(root/id))return false;
        auto plan=Json::parse(read(file,4096));
        verify(plan.at("id")==id);
        auto packages=root/"PluginPackages";
        if(fs::exists(packages)){
            checkDirectory(packages);
            for(auto& value:plan.at("packages")){
                auto tag=value.get<std::string>();
                if(tag.empty())continue;
                unhex(tag,32);
                removeOwned(packages/tag);
            }
            removeEmpty(packages);
        }
        auto data=root/"plugin-data";
        if(fs::exists(data)){
            checkDirectory(data);
            removeOwned(data/id);
            removeEmpty(data);
        }
        if(id=="native-osu"&&fs::exists(root/"cache")){
            checkDirectory(root/"cache");
            constexpr std::wstring_view fileName=L"native-osu-library-v1.json";
            fs::remove(root/"cache"/fileName);
            for(auto& entry:fs::directory_iterator(root/"cache")){
                auto name=entry.path().filename().wstring();
                if(!name.starts_with(fileName)||!name.ends_with(L".tmp"))continue;
                auto part=std::wstring_view(name).substr(fileName.size());
                if(part==L".tmp"||(part.size()>5&&part.front()==L'.'&&
                   part.substr(1,part.size()-5).find_first_not_of(L"0123456789")==part.npos))fs::remove(entry.path());
            }
        }
        auto build=plan.value("build",std::string{});
        if(id.starts_with("dev-")&&!build.empty()){
            verify(build.starts_with("preview-")&&build.size()<=64&&build.substr(8).find_first_not_of("0123456789-")==build.npos);
            auto project=root/"PluginProjects"/id;
            if(fs::exists(project/"build")){
                checkDirectory(root/"PluginProjects");checkDirectory(project);checkDirectory(project/"build");
                for(auto ext:{".dat",".dll",".lib",".exp",".pdb",".obj"})fs::remove(project/"build"/(build+ext));
                removeEmpty(project/"build");
            }
        }
        fs::remove(file);removeEmpty(queue);
        return true;
    }catch(...){return false;}
}
void openModule(Module* mod,const fs::path& dir,const Package& p){
    checkDirectory(dir);
    mod->directory=dir;
    // Pin the verified bytes until both the UI and any worker using them retire.
    for(auto& [name,sha]:files(p)){
        auto path=dir/name;
        auto h=CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,
                           FILE_FLAG_OPEN_REPARSE_POINT|FILE_FLAG_SEQUENTIAL_SCAN,nullptr);
        auto lock=std::make_unique<Handle>(h);
        BY_HANDLE_FILE_INFORMATION info{};
        verify(h!=INVALID_HANDLE_VALUE&&GetFileInformationByHandle(h,&info)&&
               !(info.dwFileAttributes&(FILE_ATTRIBUTE_REPARSE_POINT|FILE_ATTRIBUTE_DIRECTORY))&&
               !info.nFileSizeHigh&&info.nFileSizeLow&&info.nFileSizeLow<=limit);
        std::string bytes(info.nFileSizeLow,'\0');
        DWORD count{};
        verify(ReadFile(h,bytes.data(),info.nFileSizeLow,&count,nullptr)&&count==bytes.size()&&hex(hash(bytes))==sha);
        mod->locks.push_back(std::move(lock));
    }
    mod->image=LoadLibraryExW((dir/"plugin.dll").c_str(),nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
    verify(mod->image!=nullptr);
    mod->handle=reinterpret_cast<YadaHandlerV1>(GetProcAddress(mod->image,"YadaPluginV1"));
    verify(mod->handle!=nullptr);
    auto has=[&](std::string_view name){return std::ranges::find(p.services,name)!=p.services.end();};
    if(has("surface-v1")){
        verify(p.id=="native-osu"&&files(p).contains("YadaPulse.exe")&&files(p).contains("pulse_aria.dll"));
        mod->surface=dir/"YadaPulse.exe";
    }
    if(has("catalog-v1")){
        mod->request=reinterpret_cast<YadaRequestFnV1>(GetProcAddress(mod->image,"YadaCatalogV1"));
        mod->cancel=reinterpret_cast<YadaCancelFnV1>(GetProcAddress(mod->image,"YadaCancelV1"));
        verify(mod->request&&mod->cancel);
    }
    if(has("mix-v1")){
        mod->mix=reinterpret_cast<YadaMixFnV1>(GetProcAddress(mod->image,"YadaMixV1"));
        verify(mod->mix!=nullptr);
    }
    if(has("fonts-v1")){
        mod->fonts=reinterpret_cast<YadaFontsFnV1>(GetProcAddress(mod->image,"YadaFontsV1"));
        verify(mod->fonts!=nullptr);
    }
    mod->trackStorage(p.id,has("data-v1"));
}
}
void Module::trackStorage(const std::string& id,bool create){
    std::lock_guard lock(lifecycle);
    verify(plainId(id)&&owner.empty());
    auto root=fs::absolute(directory).parent_path().parent_path();
    storage=root/"plugin-data"/id;
    if(create){
        ensureDirectory(storage.parent_path());ensureDirectory(storage);
    }
    ++live[root/id];
    ++loadedPackages[directory];
    owner=id;
}
Module::~Module(){
    if(image)FreeLibrary(image);
    locks.clear();
    if(owner.empty())return;
    std::lock_guard lock(lifecycle);
    auto root=storage.parent_path().parent_path();
    auto package=loadedPackages.find(directory);
    if(package!=loadedPackages.end()&&!--package->second)loadedPackages.erase(package);
    auto current=live.find(root/owner);
    if(current!=live.end()&&!--current->second){
        live.erase(current);
        finishRemoval(root,owner);
    }
}
std::string verifyDocument(std::string_view document){
    auto j=Json::parse(document);
    auto sig=unhex(j.at("signature").get<std::string>(),64);
    j.erase("signature");
    auto digest=hash(j.dump());
    verifySignature(digest,sig);
    return hex(digest);
}
std::string sha256(std::string_view data){return hex(hash(data));}
std::string Store::fetch(std::string_view path,size_t maxBytes,std::stop_token stop)const{
    if(path!="index.json"){
        verify(path.starts_with("objects/"));
        unhex(path.substr(8),32);
    }
    verify(!stop.stop_requested());
    if(onRequest)onRequest(path);
    std::string bytes;
    if(!market.empty())bytes=read(market/fs::path(path),maxBytes);
    else{
        auto url=L"https://raw.githubusercontent.com/IKurokami/YadaMusic/plugin-store/"+wide(path);
        auto response=pm::request(url,L"GET",{},{},maxBytes,stop);
        verify(response.status==200);
        bytes=std::move(response.data);
    }
    verify(!bytes.empty()&&bytes.size()<=maxBytes&&!stop.stop_requested());
    return bytes;
}
std::string Store::object(std::string_view sha,size_t maxBytes,std::stop_token stop)const{
    unhex(sha,32);
    auto bytes=fetch("objects/"+std::string(sha),maxBytes,stop);
    verify(sha256(bytes)==sha);
    return bytes;
}
void authenticate(Package& p){
    auto j=Json::parse(p.manifest);
    p.digest=verifyDocument(p.manifest);
    verify(j.at("abi")==1&&p.review>=0);
    auto list=files(p);
    verify(list.size()<=16&&list.contains("plugin.dll"));
    if(p.id=="native-osu")verify(list.contains("YadaOsu.exe")&&list.contains("pulse_aria.dll")&&p.edition=="full");
    std::set<std::string> unique;
    for(auto& [name,sha]:list){
        verify(!name.empty()&&name.size()<64&&name.front()!='.'&&name.back()!='.'&&
            name.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789._-")==name.npos);
        auto lower=name;
        for(auto& c:lower)if(c>='A'&&c<='Z')c=char(c+32);
        verify(lower!="receipt.json"&&unique.insert(lower).second);
        unhex(sha,32);
    }
}
void Store::prepareModules(const fs::path& root,bool strict,std::stop_token stop){
    std::lock_guard lock(lifecycle);
    for(auto& e:entries){
        if(safe||!e.active())e.module.reset();
        if(safe||!e.active()||e.module||!e.installed.allows("native"))continue;
        const auto& p=e.installed;
        try{
            verify(!stop.stop_requested());
            if(e.development){
                if(!e.localBuild.empty())e.module=studio::restore(root,p.id,e.localBuild,true).module;
                continue;
            }
            verify(!p.digest.empty());
            auto base=fs::absolute(root)/"PluginPackages";
            checkDirectory(base);
            auto module=std::make_shared<Module>();
            openModule(module.get(),base/p.digest,p);
            e.module=std::move(module);
        }catch(...){
            e.module.reset();
            if(strict)throw;
            e.enabled=false;
            e.error=e.development?"Local build missing or changed. Rebuild in Plugin Studio.":
                "Missing or invalid plugin files. Remove and reinstall.";
            status=L"Plugin disabled · check installed files";
        }
    }
}
void Store::commit(const fs::path& profile,std::stop_token stop){
    auto root=fs::absolute(profile);
    // Installing is the only operation permitted to materialize an offer.
    // Resolve manifests before touching any local directories.
    for(auto& e:entries)if(e.installing)resolve(e,stop);
    std::unique_lock lock(lifecycle);
    std::vector<fs::path> staged;
    try{
        for(auto& e:entries)if(e.installing){
            const auto& p=e.installed;
            verify(finishRemoval(root,p.id));
            if(!p.digest.empty()){
                auto base=root/"PluginPackages";
                ensureDirectory(base);
                auto dir=base/p.digest;
                if(!fs::exists(dir)){
                    stage(*this,dir,p,stop,lock);staged.push_back(dir);
                }else if(!e.enabled){
                    // An update to a disabled module is never loaded for verification.
                    checkDirectory(dir);
                    for(auto& [name,sha]:files(p))verify(sha256(read(dir/name,limit))==sha);
                }
            }
        }
        prepareModules(root,true,stop);
        auto data=snapshot();
        verify(data.size()<=10*catalogLimit&&!stop.stop_requested());
        for(auto& r:removals){
            ensureDirectory(root/"PluginCleanup");
            save(marker(root,r.id),Json{{"id",r.id},{"packages",{r.current,r.prior}},{"build",r.localBuild}}.dump());
        }
        save(root/"plugins.json",data);
    }catch(...){
        for(auto& e:entries)if(e.installing){
            e.module.reset();
            auto data=root/"plugin-data";
            if(fs::exists(data))try{checkDirectory(data);removeEmpty(data/e.installed.id);removeEmpty(data);}catch(...){}
        }
        for(auto& path:staged)try{removeOwned(path);}catch(...){}
        removeEmpty(root/"PluginPackages");
        for(auto& r:removals)finishRemoval(root,r.id);
        throw;
    }
    for(auto& e:entries)e.installing=false;
    for(auto& r:removals)finishRemoval(root,r.id);
    removals.clear();
}
bool cleanupPending(const fs::path& profile){
    std::lock_guard lock(lifecycle);
    auto root=fs::absolute(profile);
    auto queue=root/"PluginCleanup";
    if(!fs::exists(queue))return false;
    try{
        checkDirectory(queue);
        std::vector<std::string> ids;
        for(auto& item:fs::directory_iterator(queue))
            if(item.path().extension()==".json"&&plainId(item.path().stem().string()))ids.push_back(item.path().stem().string());
        bool busy=false;
        for(auto& id:ids)if(!finishRemoval(root,id))busy=true;
        return busy;
    }catch(...){return true;}
}
// Only collect our own authenticated receipts. A loaded DLL or running
// scanner can keep the directory alive until the next cleanup pass.
void collectPackages(const fs::path& root,const Store& store){
    std::lock_guard lock(lifecycle);
    cleanupPending(root);
    try{
        // A queued cleanup may hold a stale Store after a subsequent install.
        std::set<std::string> keep;
        if(auto raw=read(root/"plugins.json",10*catalogLimit);!raw.empty()){
            Store committed;committed.restore(raw);
            for(auto& e:committed.entries){keep.insert(e.installed.digest);keep.insert(e.prior.digest);}
        }
        auto base=root/"PluginPackages";
        checkDirectory(base);
        for(auto& dir:fs::directory_iterator(base))try{
            auto id=dir.path().filename().string();
            if(id.size()!=64||keep.contains(id)||std::ranges::any_of(store.entries,[&](auto& e){
                return e.installed.digest==id||e.prior.digest==id;
            }))continue;
            checkDirectory(dir.path());
            auto receipt=dir.path()/"receipt.json";
            Package p;
            p.manifest=read(receipt,262144);
            if(p.manifest.empty())continue;
            authenticate(p);
            if(p.digest!=id)continue;
            auto owner=Json::parse(p.manifest).at("id").get<std::string>();
            if(!plainId(owner)||loadedPackages.contains(fs::absolute(dir.path())))continue;
            for(auto& [name,_]:files(p))fs::remove(dir.path()/name);
            fs::remove(receipt);
            fs::remove(dir.path());
        }catch(...){}
        removeEmpty(base);
    }catch(...){}
}
}
