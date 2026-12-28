// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <windows.h>
#include <windowsx.h>
#include <hidusage.h>

namespace pm::taskbar {
// Explorer can forward a right tap without transferring foreground permission.
// In that case the native popup cannot capture clicks in other applications.
// Subscribe only for the lifetime of this menu, without replacing an existing
// raw input registration or suppressing normal mouse messages.
class ContextMenu {
    inline static thread_local ContextMenu* active{};
    HWND owner;
    HMENU menu;
    bool listening{};

    // Treat a failed query or a page-wide registration as already in use.
    static bool mouseAvailable(HWND expected=nullptr){
        RAWINPUTDEVICE devices[16]{};
        UINT count=ARRAYSIZE(devices);
        auto n=GetRegisteredRawInputDevices(devices,&count,sizeof(RAWINPUTDEVICE));
        if(n==UINT(-1))return false;
        for(UINT i=0;i<n;++i){
            const auto& d=devices[i];
            if(d.usUsagePage!=HID_USAGE_PAGE_GENERIC)continue;
            if(!d.usUsage)return false;
            if(d.usUsage==HID_USAGE_GENERIC_MOUSE)
                return expected&&d.hwndTarget==expected&&d.dwFlags==RIDEV_INPUTSINK;
        }
        return !expected;
    }
public:
    ContextMenu(HWND window,HMENU popup):owner(window),menu(popup){
        SetForegroundWindow(owner);
        if(GetForegroundWindow()!=owner&&mouseAvailable()){
            RAWINPUTDEVICE mouse{HID_USAGE_PAGE_GENERIC,HID_USAGE_GENERIC_MOUSE,RIDEV_INPUTSINK,owner};
            listening=RegisterRawInputDevices(&mouse,1,sizeof(mouse))!=FALSE;
        }
        active=this;
    }
    ContextMenu(const ContextMenu&)=delete;
    ContextMenu& operator=(const ContextMenu&)=delete;
    ~ContextMenu(){
        active=nullptr;
        if(listening&&mouseAvailable(owner)){
            RAWINPUTDEVICE mouse{HID_USAGE_PAGE_GENERIC,HID_USAGE_GENERIC_MOUSE,RIDEV_REMOVE,nullptr};
            RegisterRawInputDevices(&mouse,1,sizeof(mouse));
        }
    }
    static void cancel(){
        if(active)EndMenu();
    }
    static void mouseEvent(USHORT flags,POINT point){
        constexpr USHORT down=RI_MOUSE_LEFT_BUTTON_DOWN|RI_MOUSE_RIGHT_BUTTON_DOWN|
            RI_MOUSE_MIDDLE_BUTTON_DOWN|RI_MOUSE_BUTTON_4_DOWN|RI_MOUSE_BUTTON_5_DOWN;
        if(active&&(flags&down)&&MenuItemFromPoint(nullptr,active->menu,point)==-1)cancel();
    }
    static void input(LPARAM l){
        if(!active||!active->listening)return;
        RAWINPUT input{};
        UINT size=sizeof(input);
        if(GetRawInputData(reinterpret_cast<HRAWINPUT>(l),RID_INPUT,&input,&size,sizeof(RAWINPUTHEADER))==UINT(-1)
           ||input.header.dwType!=RIM_TYPEMOUSE)return;
        const auto pos=GetMessagePos();
        mouseEvent(input.data.mouse.usButtonFlags,{GET_X_LPARAM(pos),GET_Y_LPARAM(pos)});
    }
};
}
