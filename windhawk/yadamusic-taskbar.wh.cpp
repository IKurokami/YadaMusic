// ==WindhawkMod==
// @id              yadamusic-taskbar
// @name            YadaMusic Taskbar Now Playing
// @description     Reserve a native taskbar slot for the YadaMusic desktop player
// @version         0.2.0
// @author          IKurokami
// @github          https://github.com/IKurokami
// @homepage        https://github.com/IKurokami/YadaMusic
// @license         GPL-3.0-only
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ldcomp -lole32 -lruntimeobject -lwindowsapp -lcomctl32 -luser32 -ladvapi32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
## YadaMusic Taskbar Now Playing

Control music from the Windows 11 taskbar. Hover to open Now Playing,
seek in a song, change the volume or browse the queue.

![Horizontal taskbar](https://raw.githubusercontent.com/IKurokami/YadaMusic/refs/tags/v2.5.1/media/v251-bottom.png)

1. Install [YadaMusic 2.5.1 or later](https://github.com/IKurokami/YadaMusic/releases/latest)
   for Windows x64. Both Full and Lite work, including portable builds.
2. Enable this mod. Allow Windhawk to finish resolving symbols.
3. In YadaMusic, enable **Settings → General → Startup and closing →
   Taskbar Now Playing** and start a song. Reconnection can take 30 seconds.

This mod reserves space next to the system tray while the player is connected.
YadaMusic draws the controls and handles playback. Closing the player completely
or switching off the setting releases the space.

The mod checks for Windows 11 x64 build 22621, 22631, 26100, 26200 or 26300
and a compatible XAML system tray. Custom taskbars may change this layout.
On vertical taskbars, the compact player hides the song title.

[Setup, screenshots and troubleshooting](https://github.com/IKurokami/YadaMusic/tree/v2.5.1/windhawk)
*/
// ==/WindhawkModReadme==

// SPDX-License-Identifier: GPL-3.0-only
#include "slot.h"
#include <windhawk_utils.h>
namespace {
[[clang::no_destroy]] std::thread worker;
using Measure=int(WINAPI*)(void*,foundation::Size,foundation::Size*);
Measure original;
int WINAPI measure(void* self,foundation::Size available,foundation::Size* result){
    auto status=original(self,available,result);
    if(SUCCEEDED(status)&&!stopping)try{
        Frame frame{nullptr};
        if(SUCCEEDED(static_cast<IUnknown*>(self)->QueryInterface(winrt::guid_of<Frame>(),winrt::put_abi(frame)))&&frame)
            observe(frame);
    }catch(...){}
    return status;
}
bool install(HMODULE module){
    // SystemTray.dll, Taskbar.View.dll
    WindhawkUtils::SYMBOL_HOOK symbols[]={{
        {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
        &original,measure
    }};
    return WindhawkUtils::HookSymbols(module,symbols,std::size(symbols));
}
bool compatible(){
    using Version=LONG(WINAPI*)(OSVERSIONINFOW*);
    auto version=reinterpret_cast<Version>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"),"RtlGetVersion"));
    OSVERSIONINFOW v{sizeof(v)};
    if(!version||version(&v)||v.dwMajorVersion!=10)return false;
    switch(v.dwBuildNumber){
        case 22621:case 22631:case 26100:case 26200:case 26300:return true;
        default:return false;
    }
}
HMODULE trayModule(){
    if(auto module=GetModuleHandleW(L"SystemTray.dll"))return module;
    auto view=GetModuleHandleW(L"Taskbar.View.dll");
    if(!view)return nullptr;
    WCHAR path[MAX_PATH];
    auto count=GetModuleFileNameW(view,path,MAX_PATH);
    if(count&&count<MAX_PATH){
        std::wstring sibling(path,count);
        sibling.resize(sibling.find_last_of(L'\\')+1);
        sibling+=L"SystemTray.dll";
        if(GetFileAttributesW(sibling.c_str())!=INVALID_FILE_ATTRIBUTES)return nullptr;
    }
    return view;
}
void run()noexcept{
    try{
        if(!original){
            for(DWORD ms=125;!stopping&&ms<=16000;ms*=2){
                if(auto module=trayModule()){
                    if(!install(module)||stopping||!Wh_ApplyHookOperations())return;
                    break;
                }
                if(WaitForSingleObject(stop.h,ms)!=WAIT_TIMEOUT)return;
            }
            if(!original||stopping)return;
        }
        EnumWindows([](HWND h,LPARAM)->BOOL{
            WCHAR name[64];DWORD pid{};
            GetWindowThreadProcessId(h,&pid);
            if(pid==GetCurrentProcessId()&&GetClassNameW(h,name,64)&&
                (!wcscmp(name,L"Shell_TrayWnd")||!wcscmp(name,L"Shell_SecondaryTrayWnd")))
                PostMessageW(h,WM_THEMECHANGED,0,0);
            return TRUE;
        },0);
        bool announce=true;
        while(!stopping){
            auto pipe=ipc::serverPipe();
            if(!pipe){if(WaitForSingleObject(stop.h,3000)!=WAIT_TIMEOUT)return;continue;}
            if(announce){
                announce=false;
                if(auto ready=RegisterWindowMessageW(L"YadaMusic.NowPlaying.Ready.v1")){
                    HWND app=nullptr;
                    while((app=FindWindowExW(nullptr,app,L"YadaMusic.Desktop",nullptr)))
                        PostMessageW(app,ready,0,0);
                }
            }
            if(!ipc::accept(pipe.h,stop.h)){
                if(WaitForSingleObject(stop.h,500)!=WAIT_TIMEOUT)break;
                continue;
            }
            serve(pipe.h);
            request(0,true);
            DisconnectNamedPipe(pipe.h);
        }
    }catch(...){request(0,true);}
}
}

BOOL Wh_ModInit(){
    if(!compatible())return FALSE;
    stop=ipc::event(true);changed=ipc::event();
    if(!stop||!changed)return FALSE;
    auto module=trayModule();
    return !module||install(module);
}
void Wh_ModAfterInit(){
    try{worker=std::thread(run);}catch(...){Wh_Log(L"Unable to start taskbar bridge");}
}
void Wh_ModBeforeUninit(){
    stopping=true;
    SetEvent(stop.h);
    if(worker.joinable())worker.join();
    std::array<HWND,ipc::maxSlots> windows{};
    {
        std::lock_guard lock(gate);
        for(U i=0;i<entries.size();++i)windows[i]=entries[i].hwnd;
    }
    for(auto hwnd:windows)if(hwnd)SendMessageW(hwnd,retireMsg,0,0);
}
void Wh_ModUninit(){}
