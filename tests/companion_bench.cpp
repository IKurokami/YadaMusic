// SPDX-License-Identifier: GPL-3.0-only
// Full-only offscreen microbenchmark. Link with the same Starship object as graphics.
// A frame ends at GPU completion, not at submission. This excludes DWM and the player.
#include "starship.h"
#include "ui/flow.h"
#include "plugins/runtime.h"
#include <cmath>
#include <cstdio>

namespace pm {
void measureModels(){
    ComPtr<ID3D11Device> d3;
    ComPtr<ID3D11DeviceContext> gpu;
    check(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_HARDWARE,nullptr,D3D11_CREATE_DEVICE_BGRA_SUPPORT,
        nullptr,0,D3D11_SDK_VERSION,&d3,nullptr,&gpu));
    ComPtr<IDXGIDevice> dxgi;
    check(d3.As(&dxgi));
    ComPtr<ID2D1Device> device;
    check(D2D1CreateDevice(dxgi.Get(),nullptr,&device));
    ComPtr<ID2D1DeviceContext> dc;
    check(device->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE,&dc));
    ComPtr<ID2D1Bitmap1> target;
    auto props=D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED));
    check(dc->CreateBitmap({512,512},nullptr,0,props,&target));
    dc->SetTarget(target.Get());
    Starship model;
    if(!model.init(d3.Get(),false))throw std::runtime_error("Could not initialize B-2");
    auto image=model.view(dc.Get());
    if(!image)throw std::runtime_error("Could not share B-2 texture");
    ComPtr<ID3D11Query> done;
    D3D11_QUERY_DESC desc{D3D11_QUERY_EVENT,0};
    check(d3->CreateQuery(&desc,&done));
    using Clock=std::chrono::steady_clock;
    for(float size:{.6f,2.f}){
        std::vector<double> times;
        for(int i=0;i<640;++i){
            float t=i*.005f,angle=t*4;
            auto start=Clock::now();
            dc->BeginDraw();
            dc->Clear(D2D1::ColorF(0,0.f));
            {
                check(dc->EndDraw());
                model.render(gpu.Get(),t,-1.f,1,angle);
                dc->BeginDraw();
                dc->SetTransform(D2D1::Matrix3x2F::Rotation(-angle*57.29578f,{256,256}));
                float w=128*.55f*size,h=w*.5f;
                dc->DrawBitmap(image,D2D1::RectF(256-w,256-h,256+w,256+h),1,D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
                dc->SetTransform(D2D1::Matrix3x2F::Identity());
            }
            check(dc->EndDraw());
            gpu->End(done.Get());
            gpu->Flush();
            while(true){
                auto hr=gpu->GetData(done.Get(),nullptr,0,D3D11_ASYNC_GETDATA_DONOTFLUSH);
                check(hr);
                if(hr==S_OK)break;
                if(Clock::now()-start>std::chrono::seconds(2))throw std::runtime_error("GPU timeout");
                SwitchToThread();
            }
            if(i>=40)times.push_back(std::chrono::duration<double,std::milli>(Clock::now()-start).count());
        }
        std::sort(times.begin(),times.end());
        std::printf("%s %.0f%% GPU fence n=%zu median=%.3fms p95=%.3fms p99=%.3fms above 5ms=%zu\n",
            "B-2",size*100,times.size(),times[299],times[569],times[593],
            size_t(times.end()-std::upper_bound(times.begin(),times.end(),5.)));
    }
}
}
int main()try{pm::measureModels();}catch(const std::exception& e){std::puts(e.what());return 1;}
