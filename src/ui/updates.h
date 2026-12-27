#pragma once
#include "platform.h"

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
inline bool tick(HWND hwnd){
    KillTimer(hwnd,timer);
    if(root().empty()||!automatic())return false;
    WIN32_FILE_ATTRIBUTE_DATA data{};
    UINT delay=0;
    if(GetFileAttributesExW((root()/L"checked").c_str(),GetFileExInfoStandard,&data)){
        FILETIME now;
        GetSystemTimeAsFileTime(&now);
        auto ticks=[](FILETIME t){return (ULONGLONG(t.dwHighDateTime)<<32)|t.dwLowDateTime;};
        delay=remainingMs(ticks(now),ticks(data.ftLastWriteTime));
    }
    SetTimer(hwnd,timer,delay?delay:intervalMs,nullptr);
    return !delay;
}
inline void launch(){
    const auto exe=exeDir()/L"YadaUpdate.exe";
    Str command=L"\""+exe.native()+L"\" --auto";
    STARTUPINFOW si{sizeof(si)};
    PROCESS_INFORMATION pi{};
    if(CreateProcessW(exe.c_str(),command.data(),nullptr,nullptr,FALSE,
                      BELOW_NORMAL_PRIORITY_CLASS|CREATE_NO_WINDOW,nullptr,nullptr,&si,&pi)){
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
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
