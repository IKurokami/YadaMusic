// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "osu/library.h"
#include "osu/component.h"
#include "canvas.h"
#include <mutex>
#include <set>
namespace pm::osu {
// The Rust renderer is created, used and normally retired on the Pulse worker.
// Only the UI thread owns the presentation bitmap and queue state.
struct Aria {
    using Create=void* (*)(const char*,const char*,uint32_t,uint32_t);
    using Render=bool (*)(void*,double,uint8_t*,size_t);
    using Destroy=void (*)(void*);
    void* player{};
    Render render{};
    Destroy destroy{};
    Difficulty map;
    UINT width{},height{};
    double presented=-1,resizeTime{};
    bool pending{},fresh{};
    ComPtr<ID2D1Bitmap1> bitmap;
    ComPtr<ID2D1DeviceContext> context;
    Pixels pixels;


    std::shared_ptr<void> lease;
    ~Aria(){if(player)destroy(player);}
    Aria()=default;
    Aria(const Aria&)=delete;
    Aria& operator=(const Aria&)=delete;

    bool init(const Difficulty& choice,UINT w,UINT h,const fs::path& provider){
        if(!w||!h||uint64_t(w)*h>33554432)return false;
        struct Api { Create create; Render frame; Destroy release; };
        const Api api=[&]{
            auto path=provider/L"pulse_aria.dll";
            auto dll=LoadLibraryExW(path.c_str(),nullptr,
                LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR|LOAD_LIBRARY_SEARCH_SYSTEM32);
            if(!dll){
                auto code=GetLastError();
                std::error_code ec;
                if(!fs::exists(path,ec)&&!ec)
                    throw ComponentError("Missing pulse_aria.dll. Reinstall the osu plugin.");
                throw ComponentError(std::format("Cannot load pulse_aria.dll (Windows {}).",code));
            }
            Api a{reinterpret_cast<Create>(GetProcAddress(dll,"pulse_create")),
                  reinterpret_cast<Render>(GetProcAddress(dll,"pulse_frame")),
                  reinterpret_cast<Destroy>(GetProcAddress(dll,"pulse_destroy"))};
            if(!a.create||!a.frame||!a.release){
                FreeLibrary(dll);
                throw ComponentError("Incompatible pulse_aria.dll. Update the osu plugin.");
            }
            // Aria uses process-wide graphics and Rayon worker callbacks.
            // Keep one reference per verified package until process exit.
            static std::mutex mutex;
            static std::set<HMODULE> loaded;
            std::lock_guard guard(mutex);
            if(!loaded.insert(dll).second)FreeLibrary(dll);
            return a;
        }();
        render=api.frame;destroy=api.release;
        map=choice;width=w;height=h;
        player=api.create(utf8(map.chart).c_str(),utf8(map.background).c_str(),w,h);
        return player!=nullptr;
    }
    bool frame(double ms,Pixels& data){
        data.width=width;data.height=height;
        data.data.resize(size_t(width)*height);
        return player&&render(player,ms,reinterpret_cast<uint8_t*>(data.data.data()),4*data.data.size());
    }
    void present(Canvas& canvas,Rect r){
        auto dc=canvas.context();
        if(!dc||canvas.framebuffer())return;
        if(context.Get()!=dc){context=dc;bitmap.Reset();fresh=true;}
        if(fresh&&!pixels.data.empty()){
            if(!bitmap){
                auto props=D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
                    D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_IGNORE),96,96);
                check(dc->CreateBitmap({width,height},nullptr,0,&props,&bitmap));
            }
            check(bitmap->CopyFromMemory(nullptr,pixels.data.data(),width*4));
            fresh=false;
        }
        if(!bitmap)return;
        // Don't resample a completed frame. Only the moving Island and live
        // resizing require interpolation.
        bool exact=r.x==0&&r.y==0&&r.w==canvas.w()&&r.h==canvas.h();
        dc->DrawBitmap(bitmap.Get(),r.raw(),1,exact?D2D1_INTERPOLATION_MODE_NEAREST_NEIGHBOR:
                       D2D1_INTERPOLATION_MODE_LINEAR,nullptr);
    }
};
}
