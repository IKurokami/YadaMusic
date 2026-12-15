#pragma once
#include <windows.h>
#include <wrl/client.h>
#include <string>
#include <string_view>
#include <vector>
#include <span>
#include <filesystem>
#include <stdexcept>
#include <format>
#include <source_location>
#include <algorithm>
#include <array>
#include <memory>
#include <chrono>
#include <utility>
#include <cstdint>
#include <unordered_map>
#include <functional>
namespace pm {
using Microsoft::WRL::ComPtr;
using Str=std::wstring;
using View=std::wstring_view;
namespace fs=std::filesystem;
inline void check(HRESULT hr,std::source_location l=std::source_location::current()) {
    if(FAILED(hr))throw std::runtime_error(std::format("{}({}) Windows error 0x{:08X}",l.file_name(),l.line(),unsigned(hr)));
}
inline fs::path exeDir(){
    static const auto path=[](){
        wchar_t buf[32768];GetModuleFileNameW(nullptr,buf,32768);
        return fs::path(buf).parent_path();
    }();
    return path;
}
inline std::string utf8(View v){
    if(v.empty())return {};
    int n=WideCharToMultiByte(CP_UTF8,0,v.data(),int(v.size()),nullptr,0,nullptr,nullptr);
    std::string s(n,'\0'); WideCharToMultiByte(CP_UTF8,0,v.data(),int(v.size()),s.data(),n,nullptr,nullptr);return s;
}
inline Str wide(std::string_view v){
    if(v.empty())return {};
    int n=MultiByteToWideChar(CP_UTF8,0,v.data(),int(v.size()),nullptr,0);
    Str s(n,L'\0');MultiByteToWideChar(CP_UTF8,0,v.data(),int(v.size()),s.data(),n);return s;
}
inline double now(){
    using namespace std::chrono;
    return duration<double>(steady_clock::now().time_since_epoch()).count();
}
struct Handle {
    HANDLE h{};
    Handle()=default;
    explicit Handle(HANDLE h):h(h){}
    ~Handle(){reset();}
    Handle(const Handle&)=delete;
    Handle& operator=(const Handle&)=delete;
    operator HANDLE() const {return h;}
    void reset(HANDLE val=nullptr){if(h && h!=INVALID_HANDLE_VALUE)CloseHandle(h);h=val;}
};
}
