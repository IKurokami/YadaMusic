// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "osu/library.h"
#include "osu/component.h"
#include "canvas.h"
#include "plugins/surface.h"
namespace pm::osu {
// The Rust renderer is created, used and normally retired on the Pulse worker.
// Only the UI thread owns the presentation bitmap and queue state.
struct Aria {
    Difficulty map;
    UINT width{},height{};
    double presented=-1,resizeTime{};
    bool pending{},fresh{};
    ComPtr<ID2D1Bitmap1> bitmap;
    ComPtr<ID2D1DeviceContext> context;
    Pixels pixels;


    // Destroy the process before releasing the verified package lease.
    std::shared_ptr<void> lease;
    plugins::Surface surface;
    bool init(const Difficulty& choice,UINT w,UINT h,const fs::path& worker,std::stop_token stop={}){
        if(worker.empty())throw ComponentError("Update the osu plugin to use the isolated Pulse renderer.");
        map=choice;width=w;height=h;
        return surface.open(worker,utf8(map.chart),utf8(map.background),w,h,stop);
    }
    bool frame(double ms,Pixels& data,std::stop_token stop={}){
        data.width=width;data.height=height;
        data.data.resize(size_t(width)*height);
        return surface.render(ms,data.data.data(),4*data.data.size(),stop);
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
