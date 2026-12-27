#include "canvas.h"
#include "frame.h"
#include <cstdio>
#include <thread>

using namespace pm;

// Inspect pixels, not wall-clock deadlines. The time spent starting a
// driver varies with the adapter, its power state and other applications.
static void draw(Canvas& canvas,const fs::path& file,UINT width,UINT height){
    canvas.begin(Color::rgb(0x162034));
    if(!canvas.image(42,{8,8,80,80})||canvas.imageSize(42)!=128)
        throw std::runtime_error("Lost the current cover");
    // Clear glass preserves the centre of a uniform background. The
    // lightweight startup style fills the same control with its theme tint.
    canvas.glass({110,8,168,136},Color::rgb(0x9f2341).alpha(0),Lens{20});
    canvas.capture(file);
    check(canvas.end());
    test::Frame frame(file);
    if(frame.w!=width||frame.h!=height||
       (frame.pixels.at(40*width+40)&0xffffff)!=0x38c492||
       (frame.pixels.back()&0xffffff)!=0x162034)
        throw std::runtime_error("Stale surface or cover after a graphics change");
    auto x=UINT(194*canvas.dpi/96),y=UINT(76*canvas.dpi/96);
    if((frame.pixels.at(y*width+x)&0xffffff)!=(canvas.starting()?0x9f2341u:0x162034u))
        throw std::runtime_error("Wrong glass style before or after graphics handoff");
}

int main()try{
    check(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED));
    const auto file=fs::temp_directory_path()/std::format(L"yada-startup-{}.png",GetCurrentProcessId());
    auto window=CreateWindowW(L"STATIC",L"",WS_POPUP,0,0,320,180,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    if(!window)return 2;
    Pixels first{64,64,std::vector<uint32_t>(64*64,0xffd13c27)};
    Pixels latest{128,128,std::vector<uint32_t>(128*128,0xff38c492)};
    std::atomic<double> idleAt{};
    SetEnvironmentVariableW(L"YADAMUSIC_WARP",nullptr);
    {
        Canvas canvas;
        canvas.init(window,true);
        if(!canvas.starting()||!canvas.software)throw std::runtime_error("First frame depends on the hardware driver");
        canvas.upload(42,first,64);
        auto decoded=latest;
        decoded.seed=0x38c492;
        canvas.upload(42,std::move(decoded),128);
        if(!decoded.data.empty()||decoded.seed!=0x38c492)
            throw std::runtime_error("Handoff kept two pixel buffers or discarded the theme");
        // An unsuccessful upgrade keeps the sharper pixels and the largest
        // attempted size, so a redraw will not ask for the same file again.
        canvas.upload(43,latest,128);
        canvas.upload(43,first,256);
        draw(canvas,file,320,180);

        Canvas::Hardware ready;
        std::jthread worker([&](std::stop_token stop){ready=Canvas::prepareHardware(stop,idleAt);});
        if(!SetWindowPos(window,nullptr,0,0,448,240,SWP_NOACTIVATE|SWP_NOZORDER))return 2;
        canvas.resize(448,240,144);
        draw(canvas,file,448,240);
        worker.join();
        if(ready)canvas.recover(std::move(ready));
        else canvas.keepSoftware();
        if(canvas.starting()||!canvas.waitable()||canvas.imageSize(43)!=256)
            throw std::runtime_error("Incomplete graphics handoff");
        canvas.resize(448,240,144);
        draw(canvas,file,448,240);
        for(int i=0;i<3;++i){
            canvas.freeIdle(false,false,false,42,500,true);
            draw(canvas,file,448,240);
            canvas.freeIdle(true,true,true,42,500,false);
            draw(canvas,file,448,240);
        }
        printf("First frame WARP, final renderer %s, resized cover intact\n",canvas.software?"WARP":"hardware");

        SetEnvironmentVariableW(L"YADAMUSIC_WARP",L"1");
        canvas.recover();
        if(!canvas.software||canvas.starting()||canvas.imageSize(42))
            throw std::runtime_error("Recovery reused stale startup resources");
        canvas.upload(42,latest,128);
        draw(canvas,file,448,240);
    }
    {
        Canvas forced;
        forced.init(window,true);
        if(!forced.software||forced.starting())throw std::runtime_error("Forced WARP started a GPU worker");
    }
    SetEnvironmentVariableW(L"YADAMUSIC_WARP",nullptr);
    {
        Canvas fallback;
        fallback.init(window,true);
        fallback.upload(42,latest,128);
        std::stop_source cancel;
        cancel.request_stop();
        if(Canvas::prepareHardware(cancel.get_token(),idleAt))throw std::runtime_error("Ignored cancellation");
        fallback.keepSoftware();
        if(fallback.starting()||!fallback.software)throw std::runtime_error("No software fallback");
        draw(fallback,file,448,240);
    }
    DestroyWindow(window);fs::remove(file);CoUninitialize();
    return 0;
}catch(const std::exception& e){puts(e.what());return 2;}
