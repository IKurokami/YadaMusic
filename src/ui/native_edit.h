#pragma once
#include "platform.h"
#include <atomic>

namespace pm {
// One native text store for the lifetime of an app window. Only the ink, caret
// and selection are painted by DirectWrite. RichEdit owns the composition.
class NativeEdit {
    HWND owner{}, child{};
    std::atomic<HMODULE> module{};
    HFONT font{};
    int token{},fontSize{};
    RECT box{};
    POINT lastCaret{-1,-1};
    bool installing=false,ime=false,candidate=false;
    unsigned guardEnter=0;
    struct Services;
    std::unique_ptr<Services> services;
    static LRESULT CALLBACK subclass(HWND,UINT,WPARAM,LPARAM,UINT_PTR,DWORD_PTR);
    void create(HWND);
    void notify(bool readText);
public:
    static constexpr UINT command=WM_APP+80;
    std::function<void()> changed;
    bool scrollKeys=false;
    Str contents;
    size_t lo=0,hi=0,active=0;
    NativeEdit();
    ~NativeEdit();
    // The loader may run off-thread. The HWND and text services must be
    // created by their owner, without focusing or binding a field.
    bool preload();
    bool prepare(HWND window);
    void bind(HWND window,int identity,View value,bool selectAll);
    void place(RECT bounds,float scale,float caretX);
    void select(size_t a,size_t b);
    void release();
    void replace(View value);
    void focus();
    void update(bool readText);
    HWND handle()const{return child;}
    bool bound()const{return token!=0;}
    bool composing()const;
    bool poll(MSG&);
    bool keystroke(const MSG&);
};
}
