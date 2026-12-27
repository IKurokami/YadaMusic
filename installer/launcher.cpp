#include <windows.h>
#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>

namespace fs=std::filesystem;

static bool validVersion(std::string_view version){
    int dots=0;
    bool digit=false;
    for(char c:version){
        if(c>='0' && c<='9')digit=true;
        else if(digit && c=='.'){++dots;digit=false;}
        else return false;
    }
    return digit && dots==2;
}

static bool start(const fs::path& exe,const wchar_t* args,DWORD priority=0){
    std::wstring command=L"\""+exe.native()+L"\" "+args;
    STARTUPINFOW si{};
    si.cb=sizeof(si);
    PROCESS_INFORMATION pi{};
    if(!CreateProcessW(exe.c_str(),command.data(),nullptr,nullptr,FALSE,priority,nullptr,nullptr,&si,&pi))
        return false;
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return true;
}

static bool due(const fs::path& root){
    if(GetFileAttributesW((root/L"updates.off").c_str())!=INVALID_FILE_ATTRIBUTES)return false;
    WIN32_FILE_ATTRIBUTE_DATA data{};
    if(!GetFileAttributesExW((root/L"checked").c_str(),GetFileExInfoStandard,&data))return true;
    FILETIME now;
    GetSystemTimeAsFileTime(&now);
    auto ticks=[](FILETIME t){return (ULONGLONG(t.dwHighDateTime)<<32)|t.dwLowDateTime;};
    return ticks(now)-ticks(data.ftLastWriteTime)>=12ULL*3600*10000000;
}

int WINAPI wWinMain(HINSTANCE,HINSTANCE,PWSTR args,int){
    wchar_t name[32768]{};
    if(!GetModuleFileNameW(nullptr,name,32768))return 1;
    const auto root=fs::path(name).parent_path();
    for(auto marker:{L"active.txt",L"previous.txt"}){
        std::ifstream input(root/marker);
        char version[40]{};
        if(!input.getline(version,sizeof(version))||!validVersion(version))continue;
        input.close();
        const auto dir=root/L"versions"/version;
        if(!start(dir/L"YadaMusic.exe",args))continue;
        if(due(root))start(dir/L"YadaUpdate.exe",L"--auto",BELOW_NORMAL_PRIORITY_CLASS);
        return 0;
    }
    MessageBoxW(nullptr,L"Run the YadaMusic installer again to repair this installation.",
                L"YadaMusic could not start",MB_ICONERROR);
    return 1;
}
