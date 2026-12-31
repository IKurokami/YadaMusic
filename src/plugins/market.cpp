// SPDX-License-Identifier: GPL-3.0-only
#include "plugins/market.h"
#include "plugins/studio.h"
#include <nlohmann/json.hpp>
#include <bcrypt.h>
#include "http.h"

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
void stage(const fs::path& market,const fs::path& dir,const Package& p,std::stop_token stop){
    auto tmp=dir;
    tmp+=std::format(L".stage-{}-{}",GetCurrentProcessId(),GetTickCount64());
    auto artifacts=files(p);
    verify(fs::create_directory(tmp));
    try{
        for(auto& [name,sha]:artifacts){
            verify(!stop.stop_requested());
            std::string bytes;
            if(!market.empty())bytes=read(market/"objects"/sha,limit);
            else{
                // The signed manifest supplies a checked digest, never a URL.
                auto url=L"https://raw.githubusercontent.com/IKurokami/YadaMusic/plugin-store/objects/"+wide(sha);
                auto response=pm::request(url,L"GET",{},{},limit,stop);
                verify(response.status==200&&!stop.stop_requested());
                bytes=std::move(response.data);
            }
            verify(!bytes.empty()&&hex(hash(bytes))==sha);
            writeNew(tmp/name,bytes);
        }
        writeNew(tmp/"receipt.json",p.manifest);
        fs::rename(tmp,dir);
    }catch(...){
        std::error_code ec;
        for(auto& [name,_]:artifacts)fs::remove(tmp/name,ec);
        fs::remove(tmp/"receipt.json",ec);fs::remove(tmp,ec);
        throw;
    }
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
}
}
void authenticate(Package& p){
    auto j=Json::parse(p.manifest);
    auto sig=unhex(j.at("signature").get<std::string>(),64);
    j.erase("signature");
    auto digest=hash(j.dump());
    verifySignature(digest,sig);
    verify(j.at("abi")==1&&p.review>=0);
    p.digest=hex(digest);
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
void Store::prepareModules(const fs::path& root,bool install,std::stop_token stop){
    for(auto& e:entries){
        const auto& p=e.installed;
        if(e.development){
            if(safe){e.module.reset();continue;}
            if(e.active()&&!e.module&&p.allows("native")&&!e.localBuild.empty())try{
                e.module=studio::restore(root,p.id,e.localBuild,true).module;
            }catch(...){
                e.enabled=false;e.error="Local build missing or changed. Rebuild in Plugin Studio.";
            }
            continue;
        }
        if(safe||!e.active())e.module.reset();
        if(safe||!p||p.digest.empty()||e.blocked||!p.compatible()||e.module||(!e.active()&&(!install||!e.error.empty())))continue;
        try{
            auto base=fs::absolute(root)/"PluginPackages";
            if(install)fs::create_directories(base);
            checkDirectory(base);
            auto dir=base/p.digest;
            if(install&&!fs::exists(dir))stage(market,dir,p,stop);
            if(e.active()){
                e.module=std::make_shared<Module>();
                openModule(e.module.get(),dir,p);
            }
        }catch(...){
            e.module.reset();
            if(install)throw;
            e.enabled=false;
            e.error="Missing or invalid plugin files. Remove and reinstall.";
            status=L"Plugin disabled · check installed files";
        }
    }
}
void Store::commit(const fs::path& root,std::stop_token stop){
    prepareModules(root,true,stop);
    auto data=snapshot();
    verify(data.size()<=10*catalogLimit);
    save(root/L"plugins.json",data);
}
// Only collect our own authenticated receipts. A loaded DLL or running
// scanner can keep the directory alive until the next cleanup pass.
void collectPackages(const fs::path& root,const Store& store){
    try{
        auto base=root/"PluginPackages";
        checkDirectory(base);
        for(auto& dir:fs::directory_iterator(base))try{
            auto id=dir.path().filename().string();
            if(id.size()!=64||std::ranges::any_of(store.entries,[&](auto& e){
                return e.installed.digest==id||e.prior.digest==id;
            }))continue;
            checkDirectory(dir.path());
            auto receipt=dir.path()/"receipt.json";
            Package p;
            p.manifest=read(receipt,262144);
            if(p.manifest.empty())continue;
            authenticate(p);
            if(p.digest!=id)continue;
            if(GetModuleHandleW((fs::absolute(dir.path())/L"pulse_aria.dll").c_str()))continue;
            for(auto& [name,_]:files(p))fs::remove(dir.path()/name);
            fs::remove(receipt);
            fs::remove(dir.path());
        }catch(...){}
    }catch(...){}
}
}
