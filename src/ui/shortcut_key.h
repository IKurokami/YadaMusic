#pragma once
#include <windows.h>
#include <imm.h>
#include <string_view>

namespace pm::shortcut {
// A shortcut belongs to the player window. RichEdit and embedded browser
// windows must receive the original message, including its IME state.
constexpr bool vietnamese(LANGID lang){return PRIMARYLANGID(lang)==LANG_VIETNAMESE;}

// Windows set 1 make codes for the printable area of a Vietnamese QWERTY
// keyboard. Do not translate to Unicode here: e.g. 1 can produce ă and
// the accent keys can be dead keys. The same positions identify key-up.
constexpr UINT position(UINT scan){
    if(scan>=0x02&&scan<=0x0b)return L"1234567890"[scan-0x02];
    if(scan>=0x10&&scan<=0x19)return L"QWERTYUIOP"[scan-0x10];
    if(scan>=0x1e&&scan<=0x26)return L"ASDFGHJKL"[scan-0x1e];
    if(scan>=0x2c&&scan<=0x32)return L"ZXCVBNM"[scan-0x2c];
    switch(scan){
    case 0x0c:return VK_OEM_MINUS;
    case 0x0d:return VK_OEM_PLUS;
    case 0x1a:return VK_OEM_4;
    case 0x1b:return VK_OEM_6;
    case 0x27:return VK_OEM_1;
    case 0x28:return VK_OEM_7;
    case 0x29:return VK_OEM_3;
    case 0x2b:return VK_OEM_5;
    case 0x33:return VK_OEM_COMMA;
    case 0x34:return VK_OEM_PERIOD;
    case 0x35:return VK_OEM_2;
    case 0x39:return VK_SPACE;
    default:return 0;
    }
}

constexpr UINT key(UINT vk,LPARAM data,LANGID lang){
    // A processed key can also arrive just as Windows switches back to US.
    // Other input languages keep their own mapping (e.g. AZERTY).
    if(vk==VK_PACKET||(!vietnamese(lang)&&!(lang==0x0409&&vk==VK_PROCESSKEY)))return vk;
    // Never turn an extended key such as numpad Divide into slash.
    auto scan=UINT(data>>16)&0x1ff;
    if(auto fixed=position(scan))return fixed;
    return vk;
}

inline LANGID language(){return LOWORD(reinterpret_cast<ULONG_PTR>(GetKeyboardLayout(0)));}

inline wchar_t keycap(UINT vk,LANGID lang){
    if((vk>='0'&&vk<='9')||(vk>='A'&&vk<='Z'))return wchar_t(vk);
    if(vietnamese(lang)){
        constexpr UINT keys[]{VK_OEM_MINUS,VK_OEM_PLUS,VK_OEM_4,VK_OEM_6,VK_OEM_1,VK_OEM_7,
                              VK_OEM_3,VK_OEM_5,VK_OEM_COMMA,VK_OEM_PERIOD,VK_OEM_2};
        constexpr wchar_t caps[]=L"-=[];'`\\,./";
        static_assert(sizeof(keys)/sizeof(*keys)+1==sizeof(caps)/sizeof(*caps));
        for(unsigned i=0;i<sizeof(keys)/sizeof(*keys);++i)if(keys[i]==vk)return caps[i];
    }
    auto ch=MapVirtualKeyW(vk,MAPVK_VK_TO_CHAR)&0xffff;
    return wchar_t(ch?ch:vk);
}

// Called before TranslateMessage, the last point at which the original
// virtual key for VK_PROCESSKEY can be recovered from IMM.
inline bool translate(MSG& m,HWND player,bool editing,LANGID lang){
    if(editing||m.hwnd!=player||
       (m.message!=WM_KEYDOWN&&m.message!=WM_KEYUP&&m.message!=WM_SYSKEYUP))return true;
    const bool ime=m.wParam==VK_PROCESSKEY;
    if(!ime&&!vietnamese(lang))return true;
    auto vk=key(UINT(m.wParam),m.lParam,lang);
    if(vk==VK_PROCESSKEY){
        if(m.message==WM_KEYDOWN&&m.hwnd)vk=ImmGetVirtualKey(m.hwnd);
        if(!vk||vk==VK_PROCESSKEY){
            auto scan=UINT(m.lParam>>16)&255;
            if(m.lParam&(1u<<24))scan|=0xe000;
            vk=MapVirtualKeyW(scan,MAPVK_VSC_TO_VK_EX);
        }
        if(!vk||vk==VK_PROCESSKEY)return true;
    }
    if(vk==VK_PACKET)return true;
    m.wParam=vk;
    // The only character command on the player is '?'. Convert it once,
    // without leaving a pending accent for the next search field.
    if(vk==VK_OEM_2&&m.message==WM_KEYDOWN&&GetKeyState(VK_SHIFT)<0&&
       GetKeyState(VK_CONTROL)>=0&&GetKeyState(VK_MENU)>=0){
        m.message=WM_CHAR;m.wParam=L'?';
    }
    return false;
}
}
