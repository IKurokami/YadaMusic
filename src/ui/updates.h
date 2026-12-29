#pragma once
#include "platform.h"
#include "library.h"
#include <charconv>

namespace pm::updates {
inline const fs::path& root(){
    static const auto dir=[]()->fs::path{
        auto folder=exeDir(), versions=folder.parent_path();
        std::error_code ec;
        if(versions.filename()==L"versions" && fs::is_regular_file(folder/L"YadaUpdate.exe",ec)
            && fs::is_regular_file(versions.parent_path()/L"YadaLauncher.exe",ec))
            return versions.parent_path();
        return {};
    }();
    return dir;
}
inline bool& automatic(){
    static bool enabled=GetFileAttributesW((root()/L"updates.off").c_str())==INVALID_FILE_ATTRIBUTES;
    return enabled;
}
// The updater replaces active.txt only after verifying the complete build.
// Watch the installation root, never the files being downloaded under versions/.
class Watch {
    HANDLE event=INVALID_HANDLE_VALUE;
public:
    Watch()=default;
    Watch(const Watch&)=delete;
    Watch& operator=(const Watch&)=delete;
    ~Watch(){if(handle())FindCloseChangeNotification(event);}
    HANDLE handle()const{return event==INVALID_HANDLE_VALUE?nullptr:event;}
    void start(){event=FindFirstChangeNotificationW(root().c_str(),FALSE,FILE_NOTIFY_CHANGE_FILE_NAME);}
    void rearm(){
        if(!FindNextChangeNotification(event)){
            FindCloseChangeNotification(event);
            event=INVALID_HANDLE_VALUE;
        }
    }
};
inline Str readyVersion(){
    if(root().empty())return {};
    // A read must never prevent the worker's atomic replacement.
    Handle file(CreateFileW((root()/L"active.txt").c_str(),GENERIC_READ,
        FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,0,nullptr));
    char bytes[33];
    DWORD count{};
    if(file.h==INVALID_HANDLE_VALUE||!ReadFile(file,bytes,sizeof(bytes),&count,nullptr)||count==sizeof(bytes))return {};
    auto parse=[](std::string_view value,std::array<int,3>& parts){
        for(int i=0;i<3;i++){
            if(i&&(!value.starts_with('.')||value.size()<2))return false;
            if(i)value.remove_prefix(1);
            auto [end,error]=std::from_chars(value.data(),value.data()+value.size(),parts[i]);
            if(error!=std::errc{}||parts[i]<0)return false;
            value.remove_prefix(end-value.data());
        }
        return value.empty();
    };
    std::array<int,3> current{},next{};
    std::string_view version(bytes,count);
    if(!parse(utf8(exeDir().filename().native()),current)||!parse(version,next)||next<=current)return {};
    auto name=wide(version);
    std::error_code ec;
    return fs::is_regular_file(root()/L"versions"/name/L"YadaMusic.exe",ec)?name:Str{};
}
// Keep one timer on the player window, including when it lives in the tray.
// The worker owns the timestamp, so manual checks and older launchers count too.
inline constexpr UINT_PTR timer=85;
inline constexpr UINT intervalMs=6u*60*60*1000;
inline UINT remainingMs(ULONGLONG now,ULONGLONG last){
    if(now<last)return 0; // Clock was set back.
    const auto elapsed=(now-last)/10000;
    return elapsed>=intervalMs?0:intervalMs-UINT(elapsed);
}
inline void schedule(HWND hwnd){
    KillTimer(hwnd,timer);
    if(!root().empty()&&automatic())SetTimer(hwnd,timer,3000,nullptr);
}
inline UINT periodicDelay(){
    WIN32_FILE_ATTRIBUTE_DATA data{};
    if(GetFileAttributesExW((root()/L"checked").c_str(),GetFileExInfoStandard,&data)){
        FILETIME now;
        GetSystemTimeAsFileTime(&now);
        auto ticks=[](FILETIME t){return (ULONGLONG(t.dwHighDateTime)<<32)|t.dwLowDateTime;};
        return remainingMs(ticks(now),ticks(data.ftLastWriteTime));
    }
    return 0;
}
enum class Trigger { Startup,Periodic };
inline void launch(Trigger trigger){
    const auto exe=exeDir()/L"YadaUpdate.exe";
    const auto mode=trigger==Trigger::Startup?L"--startup":L"--auto";
    Str command=std::format(L"\"{}\" {}",exe.native(),mode);
    STARTUPINFOW si{sizeof(si)};
    PROCESS_INFORMATION pi{};
    if(CreateProcessW(exe.c_str(),command.data(),nullptr,nullptr,FALSE,
                      BELOW_NORMAL_PRIORITY_CLASS|CREATE_NO_WINDOW,nullptr,nullptr,&si,&pi)){
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
}
inline void checkForUpdates(HWND hwnd,Worker& worker,Trigger trigger){
    KillTimer(hwnd,timer);
    if(root().empty()||!automatic())return;
    const UINT delay=trigger==Trigger::Startup?0:periodicDelay();
    SetTimer(hwnd,timer,delay?delay:intervalMs,nullptr);
    if(!delay)worker.enqueue([trigger]{launch(trigger);});
}
inline bool toggle(){
    if(root().empty())return false;
    auto flag=root()/L"updates.off";
    if(automatic()){
        HANDLE file=CreateFileW(flag.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
        if(file==INVALID_HANDLE_VALUE)return false;
        CloseHandle(file);
    }else if(!DeleteFileW(flag.c_str())&&GetLastError()!=ERROR_FILE_NOT_FOUND)return false;
    automatic()=!automatic();
    return true;
}
}
