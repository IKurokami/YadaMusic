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
