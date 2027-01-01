// SPDX-License-Identifier: GPL-3.0-only
#include "plugins/studio.h"
#include "plugins/market.h"
#include "plugins/runtime.h"
#include "vault.h"
#include <bcrypt.h>
#include <nlohmann/json.hpp>
#include <fstream>

namespace pm::plugins {
std::shared_ptr<const Bundle> nativeSources(std::string_view);
Package studioPackage(std::string_view,bool);
namespace studio {
using Json=nlohmann::json;
namespace {
constexpr auto luaExample=R"lua(-- Edit the card, then press F5 to apply.
emit("title", "My listening companion")
emit("note", yada.playing and "Music is playing" or "Ready to play")
emit("button", "Say hello")
if yada.event == "command" then
    emit("toast", "Hello from my local plugin!")
end
)lua";
constexpr auto cppExample=R"cpp(#include "yada.hpp"

void YadaPluginV1(const YadaEventV1* raw) {
    yada::Event event{raw};
    if (!event.valid()) return;
    if (event.name() == "views") event.send("panel.available");
    if (event.name() == "panel") {
        event.send("header", "My local panel", "Built with YadaMusic SDK");
        event.send("note", "Now playing", event.get("track.title"));
        event.button(1, event.get("playing") == "1" ? "Pause" : "Play", true);
    }
    if (event.name() == "panel.action" && event.target() == "1")
        event.send("playback.transport", event.get("playing") == "1" ? "pause" : "play");
}
)cpp";
bool safeFile(const fs::path& path){
    auto flags=GetFileAttributesW(path.c_str());
    return flags!=INVALID_FILE_ATTRIBUTES&&!(flags&FILE_ATTRIBUTE_REPARSE_POINT);
}
Str compiler(const Str& out,Str& command){
    auto clang=fs::path(L"C:\\Program Files\\LLVM\\bin\\clang++.exe");
    if(fs::is_regular_file(clang)){
        command=L"\""+clang.wstring()+L"\" -std=c++23 -shared -fuse-ld=lld -fms-extensions -DUNICODE -D_UNICODE -DNOMINMAX -DWIN32_LEAN_AND_MEAN -D_WIN32_WINNT=0x0A00 -Isdk plugin.cpp -o "+out+
            L" -luser32 -lshell32 -lwinhttp -lbcrypt -lole32 -lws2_32 -liphlpapi -lcrypt32 -lnormaliz";
        return clang.wstring();
    }
    for(auto base:{L"C:\\Program Files\\Microsoft Visual Studio",L"C:\\Program Files (x86)\\Microsoft Visual Studio"})
    for(auto version:{L"18",L"2022"})for(auto edition:{L"BuildTools",L"Community",L"Professional",L"Enterprise"}){
        auto env=fs::path(base)/version/edition/L"VC\\Auxiliary\\Build\\vcvars64.bat";
        if(!fs::is_regular_file(env))continue;
        wchar_t dir[MAX_PATH]{};GetSystemDirectoryW(dir,MAX_PATH);
        auto cmd=(fs::path(dir)/L"cmd.exe").wstring();
        // All arguments are fixed or generated numbers. The project path is
        // the working directory, never interpolated into the command line.
        command=L"\""+cmd+L"\" /d /s /c \"call \""+env.wstring()+L"\" >nul && cl.exe /nologo /EHsc /std:c++latest /utf-8 /LD /DUNICODE /D_UNICODE /DNOMINMAX /DWIN32_LEAN_AND_MEAN /D_WIN32_WINNT=0x0A00 /Isdk plugin.cpp /Fe:"+out+
            L" /link user32.lib shell32.lib winhttp.lib bcrypt.lib ole32.lib ws2_32.lib iphlpapi.lib crypt32.lib normaliz.lib\"";
        return cmd;
    }
    throw std::runtime_error("Install Visual Studio 2022 Build Tools with Desktop development with C++ and the Windows SDK.");
}
bool compileCpp(const fs::path& folder,Build& result){
    fs::create_directories(folder/"sdk");fs::create_directories(folder/"build");
    if(!safeFile(folder/"sdk")||!safeFile(folder/"build"))throw std::runtime_error("Use regular SDK and build directories.");
    auto sdk=nativeSources("developer-sdk");
    for(auto& [name,data]:sdk->files)save(folder/"sdk"/name,data);
    constexpr const char* support[]={"nlohmann/json.hpp","platform.h","http.h","http.cpp","vault.h","vault.cpp",
        "lan/adapter.h","lan/network.cpp","qrcodegen.hpp","qrcodegen.cpp",
        nullptr,"models/track.h","models/track.cpp"};
    for(unsigned i=0;i<std::size(support);++i){
        if(!support[i])continue; // 541 is the Studio icon atlas
        auto res=FindResourceW(nullptr,MAKEINTRESOURCEW(531+i),RT_RCDATA);
        if(!res)continue;
        auto bytes=LockResource(LoadResource(nullptr,res));
        if(!bytes)throw std::runtime_error("SDK resource unavailable");
        auto path=folder/"sdk"/support[i];
        fs::create_directories(path.parent_path());
        if(!safeFile(path.parent_path()))throw std::runtime_error("Invalid SDK folder.");
        save(path,std::string(static_cast<const char*>(bytes),SizeofResource(nullptr,res)));
    }
    auto out=std::format(L"build\\preview-{}-{}.dll",GetCurrentProcessId(),GetTickCount64());
    result.dll=folder/out;
    Str command;
    auto exe=compiler(out,command);
    auto log=folder/L"build/build.log";
    SECURITY_ATTRIBUTES sa{sizeof(sa),nullptr,TRUE};
    Handle handle(CreateFileW(log.c_str(),GENERIC_WRITE,FILE_SHARE_READ,&sa,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr));
    if(handle.h==INVALID_HANDLE_VALUE)throw std::runtime_error("Unable to write build.log");
    STARTUPINFOW si{sizeof(si)};si.dwFlags=STARTF_USESTDHANDLES;si.hStdError=si.hStdOutput=handle;
    PROCESS_INFORMATION pi{};
    if(!CreateProcessW(exe.c_str(),command.data(),nullptr,nullptr,TRUE,CREATE_NO_WINDOW,nullptr,folder.c_str(),&si,&pi))
        throw std::runtime_error("Unable to launch C++ compiler.");
    Handle process(pi.hProcess),thread(pi.hThread);
    handle.reset();
    if(WaitForSingleObject(process,120000)!=WAIT_OBJECT_0){
        TerminateProcess(process,1);throw std::runtime_error("Build timed out after two minutes.");
    }
    DWORD status=1;GetExitCodeProcess(process,&status);
    std::ifstream stream(log,std::ios::binary);
    std::string bytes(65536,0);stream.read(bytes.data(),std::streamsize(bytes.size()));bytes.resize(size_t(stream.gcount()));
    result.log=wide(bytes);
    return !status&&fs::is_regular_file(result.dll);
}
}
bool editable(std::string_view name){
    if(name.empty()||name.size()>80||name.front()=='.'||name.find_first_not_of(
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-")!=name.npos)return false;
    for(auto ext:{".cpp",".h",".hpp",".inl",".json",".lua",".md",".html",".css",".js"})
        if(name.ends_with(ext))return true;
    return false;
}
fs::path create(const fs::path& root,bool cpp,const Package* source){
    if(source&&!source->object.empty())throw std::runtime_error("Download the plugin before editing a local copy.");
    fs::create_directories(root);
    if(source)cpp=source->allows("native");
    auto base=cpp?"dev-cpp-":"dev-lua-";
    std::string id;
    for(int n=1;;++n){
        id=base+std::to_string(n);
        if(fs::create_directory(root/id))break;
    }
    auto dir=root/id;
    Json manifest={{"id",id},{"name",source?source->name+" (local)":id},{"author","Local"},
        {"version","1.0.0"},{"description","Local development preview"},{"category","Tools"},
        {"license","GPL-3.0-only"},{"changes","Local build"},{"review",-1},{"edition","both"},
        {"settings",Json::array()},{"effects",Json::object()},{"api",cpp?2:3}};
    manifest["permissions"]=cpp?Json::array({"native"}):Json::array({"ui","track.read"});
    if(!source)save(dir/(cpp?"plugin.cpp":"main.lua"),cpp?cppExample:luaExample);
    else{
        auto original=Json::parse(source->manifest);
        for(auto key:{"permissions","settings","events","effects","edition","license","sources","panels"})
            if(original.contains(key))manifest[key]=original[key];
        // Local copies cannot replace the player's registered font provider.
        if(source->id=="native-fonts")for(auto& setting:manifest["settings"])setting["type"]="text";
        if(original.contains("files"))for(auto& [k,v]:original["files"].items())
            if(k.ends_with(".png"))manifest["files"][k]=v;
        if(source->bundle)for(auto& [name,bytes]:source->bundle->files){
            if(!editable(name)||name=="plugin.json")continue;
            auto content=bytes;
            if(cpp){
                if(name=="plugin.cpp"){
                    if(source->id=="native-remote")content+="\n#include \"lan/network.cpp\"\n#include \"qrcodegen.cpp\"\n";
                    if(source->id=="native-scrobbler"||source->id=="native-spotify")
                        content+="\n#include \"http.cpp\"\n#include \"vault.cpp\"\n";
                    if(source->id=="native-spotify")content+="#include \"qrcodegen.cpp\"\n";
                    if(source->id=="native-smart-mix")content+="\n#include \"models/track.cpp\"\n";
                }
                constexpr std::string_view prefix="#include \"../../sdk/";
                for(size_t pos=content.find(prefix);pos!=content.npos;pos=content.find(prefix))
                    content.replace(pos,prefix.size(),"#include \"");
                constexpr std::string_view qr="../../../third_party/qrcodegen/";
                if(auto pos=content.find(qr);pos!=content.npos)content.erase(pos,qr.size());
            }
            save(dir/name,content);
        }
        if(!cpp&&!fs::exists(dir/"main.lua"))save(dir/"main.lua",source->source);
        if(cpp&&!fs::exists(dir/"plugin.cpp")){
            if(editable(source->source)&&source->source.ends_with(".cpp"))
                save(dir/"plugin.cpp","#include \""+source->source+"\"\n");
            else save(dir/"plugin.cpp","// Define your SDK event handler here.\n"+std::string(cppExample));
        }
    }
    save(dir/"plugin.json",manifest.dump(2));
    return dir;
}
Build compile(const fs::path& dir){
    Build result;
    try{
        if(!safeFile(dir)||!safeFile(dir/"plugin.json"))throw std::runtime_error("Missing local plugin.json");
        auto meta=Json::parse(read(dir/"plugin.json",262144));
        if(meta.at("id")!=dir.filename().string())throw std::runtime_error("The project ID must match its folder name.");
        bool cpp=meta.at("api")==2;
        auto bundle=std::make_shared<Bundle>();
        if(!cpp&&!meta.contains("files"))meta["files"]=Json::object();
        for(auto& file:fs::directory_iterator(dir)){
            auto name=utf8(file.path().filename().wstring());
            if(!editable(name)||!file.is_regular_file()||!safeFile(file.path()))continue;
            if(bundle->files.size()>=48)throw std::runtime_error("Maximum 48 project files.");
            auto value=read(file.path(),262144);
            if(!cpp&&(name.ends_with(".lua")||name.ends_with(".md")))meta["files"][name]=value;
            bundle->files.emplace(name,std::move(value));
        }
        auto p=studioPackage(meta.dump(),cpp);
        if(cpp){
            if(!bundle->files.contains("plugin.cpp"))throw std::runtime_error("Missing plugin.cpp");
            if(!compileCpp(dir,result)){result.log=L"Build failed\r\n"+result.log;return result;}
            p.bundle=bundle;
        }
        auto& e=result.entry;
        e.installed=std::move(p);e.development=true;e.enabled=true;
        if(!cpp){
            Context startup;startup.event="startup";startup.full=YADA_FULL;
            auto check=run(e,startup);
            if(!check.error.empty())throw std::runtime_error(check.error);
        }
        result.log+=(cpp?L"C++ DLL built successfully.":L"Lua compiled and startup validated.");
    }catch(const std::exception& ex){result.entry={};result.log=L"Build failed\r\n"+wide(ex.what());}
    return result;
}
void load(Build& build){
    if(!build.entry.installed.allows("native"))return;
    auto module=std::make_shared<Module>();
    module->directory=build.dll.parent_path().parent_path();
    module->image=LoadLibraryExW(build.dll.c_str(),nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
    if(!module->image)throw std::runtime_error("Could not load the compiled DLL.");
    module->handle=reinterpret_cast<YadaHandlerV1>(GetProcAddress(module->image,"YadaPluginV1"));
    if(!module->handle)throw std::runtime_error("Missing export YadaPluginV1. Include yada.hpp before defining it.");
    module->trackStorage(build.entry.installed.id,true);
    build.entry.module=std::move(module);
}
namespace {
Str purpose(const fs::path& path){
    return L"YadaMusic Studio v1 / "+fs::absolute(path).lexically_normal().wstring();
}
std::string digest(const fs::path& file){
    auto bytes=read(file,64*1024*1024);
    unsigned char hash[32]{};
    if(bytes.empty()||BCryptHash(BCRYPT_SHA256_ALG_HANDLE,nullptr,0,
            reinterpret_cast<PUCHAR>(bytes.data()),ULONG(bytes.size()),hash,sizeof(hash))<0)
        throw std::runtime_error("Cannot verify the local build");
    std::string value;
    for(auto byte:hash)value+=std::format("{:02x}",byte);
    return value;
}
}
// A developer must explicitly install a frozen build. Never compile source
// on startup or load a DLL merely because it was dropped in PluginProjects.
void install(Build& build,const fs::path& dir){
    auto& p=build.entry.installed;
    auto tag=build.dll.empty()?std::format("preview-{}-{}",GetCurrentProcessId(),GetTickCount64()):build.dll.stem().string();
    auto file=dir/"build"/(tag+".dat");
    Json data={{"package",p.manifest}};
    if(p.allows("native")){
        data["sha256"]=digest(build.dll);
        data["files"]=p.bundle->files;
    }
    auto bytes=data.dump();
    if(bytes.size()>900*1024)throw std::runtime_error("Local source snapshot exceeds 900 KiB");
    vault::save(file,bytes,purpose(file));
    build.entry.localBuild=tag;
}
Entry restore(const fs::path& root,const std::string& id,const std::string& tag,bool activate){
    if(!id.starts_with("dev-")||id.size()>48||id.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-")!=id.npos||
       !tag.starts_with("preview-")||tag.size()>64||tag.substr(8).find_first_not_of("0123456789-")!=tag.npos)
        throw std::runtime_error("Invalid Studio project");
    auto dir=root/"PluginProjects"/id/"build";
    auto file=dir/(tag+".dat");
    if(!safeFile(dir.parent_path())||!safeFile(dir)||!safeFile(file))throw std::runtime_error("Missing local build");
    auto receipt=Json::parse(vault::load(file,purpose(file)));
    bool cpp=receipt.contains("sha256");
    Build built;
    auto& e=built.entry;
    e.installed=studioPackage(receipt.at("package").get<std::string>(),cpp);
    if(e.installed.id!=id)throw std::runtime_error("Wrong project");
    e.localBuild=tag;e.enabled=activate;e.development=true;
    if(cpp){
        auto files=std::make_shared<Bundle>();
        files->files=receipt.at("files").get<Values>();
        e.installed.bundle=files;
        if(activate){
            built.dll=dir/(tag+".dll");
            auto lock=std::make_unique<Handle>(CreateFileW(built.dll.c_str(),GENERIC_READ,FILE_SHARE_READ,
                nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr));
            if(lock->h==INVALID_HANDLE_VALUE||!safeFile(built.dll)||digest(built.dll)!=receipt.at("sha256").get<std::string>())
                throw std::runtime_error("Local build changed. Rebuild in Studio.");
            load(built);e.module->locks.push_back(std::move(lock));
        }
    }
    return std::move(e);
}
}
}
