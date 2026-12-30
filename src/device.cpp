#include "canvas.h"
#include "overview.h"
#include "startup.h"
#include "memory_report.h"
#if defined(YADA_GPU_DIAGNOSTICS)
#include <d3d11sdklayers.h>
#endif
#include "dib.h"
#include <condition_variable>
#include <optional>
#include <wincodec.h>
namespace pm {
using namespace D2D1;
void Canvas::Auxiliary::init(Canvas& c,UINT x,UINT y,float density){
    width=x;height=y;dpi=density;
    D3D11_TEXTURE2D_DESC desc{};
    desc.Width=x;desc.Height=y;desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;
    desc.Format=DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.BindFlags=D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_RENDER_TARGET;
    check(c.d3->CreateTexture2D(&desc,nullptr,&texture));
    check(c.d3->CreateRenderTargetView(texture.Get(),nullptr,&view));
    ComPtr<IDXGISurface> surface;check(texture.As(&surface));
    auto props=BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,
        PixelFormat(desc.Format,D2D1_ALPHA_MODE_PREMULTIPLIED),density,density);
    check(c.dc->CreateBitmapFromDxgiSurface(surface.Get(),&props,&bitmap));
}
void Canvas::Auxiliary::exchange(Canvas& c)noexcept{
    std::swap(width,c.width);std::swap(height,c.height);std::swap(dpi,c.dpi);
    bitmap.Swap(c.target);texture.Swap(c.optics.back);view.Swap(c.optics.windowView);
    c.dc->SetTarget(c.target.Get());c.dc->SetDpi(c.dpi,c.dpi);
}
void Canvas::FontJob::prepare(){
    started=startup::ticks();
    check(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory5),
        reinterpret_cast<IUnknown**>(factory.GetAddressOf())));
    ComPtr<IDWriteFontSetBuilder1> builder;check(factory->CreateFontSetBuilder(&builder));
    auto add=[&](const fs::path& path){
        ComPtr<IDWriteFontFile> file;
        return SUCCEEDED(factory->CreateFontFileReference(path.c_str(),nullptr,&file))
            && SUCCEEDED(builder->AddFontFile(file.Get()));
    };
    wchar_t custom[32768]{};
    auto count=GetEnvironmentVariableW(L"YADAMUSIC_FONT",custom,32768);
    bool external=count&&count<32768&&add(custom);
    auto dir=exeDir()/L"assets";
    add(dir/L"GoogleSansFlex.ttf");
    add(dir/L"Symbols0.ttf");add(dir/L"Symbols1.ttf");
    ComPtr<IDWriteFontSet> set;check(builder->CreateFontSet(&set));
    check(factory->CreateFontCollectionFromFontSet(set.Get(),&collection));
    if(external){
        ComPtr<IDWriteFontFamily> f;
        ComPtr<IDWriteLocalizedStrings> names;
        wchar_t name[256]{};
        if(SUCCEEDED(collection->GetFontFamily(0,&f))&&SUCCEEDED(f->GetFamilyNames(&names))&&
           SUCCEEDED(names->GetString(0,name,256)))face=name;
    }
    finished=startup::ticks();
    ready.store(true,std::memory_order_release);
}
bool Canvas::hasLyricFont(int selection){
    if(selection<=0||selection>=lyricFontCount)return false;
#if YADA_LYRIC_EFFECTS
    // Most sessions use only the UI font. Keep the optional font sets out
    // of startup, including when a particular file is absent on disk.
    if(!std::exchange(lyricChecked[selection],true)){
        auto dir=exeDir()/L"assets";
        auto path=selection==1?dir/L"FurifontSansVF.ttf":dir/L"lyrics"/lyricFonts[selection-2].file;
        ComPtr<IDWriteFontFile> file;
        ComPtr<IDWriteFontSetBuilder1> builder;
        ComPtr<IDWriteFontSet> set;
        auto& collection=lyricCollections[selection];
        if(FAILED(dw->CreateFontFileReference(path.c_str(),nullptr,&file))||
           FAILED(dw->CreateFontSetBuilder(&builder))||FAILED(builder->AddFontFile(file.Get()))||
           FAILED(builder->CreateFontSet(&set))||FAILED(dw->CreateFontCollectionFromFontSet(set.Get(),&collection)))return false;
        View name=selection==1?L"Furifont Sans VF":lyricFonts[selection-2].family;
        View alternate=selection==1?L"Furifont Sans VF ExtraLight":
            selection==romajiFont?L"Furifont Sans Romaji VF ExtraLight":lyricFonts[selection-2].label;
        for(auto face:{name,alternate}){
            UINT32 index{};BOOL found{};
            if(SUCCEEDED(collection->FindFamilyName(face.data(),&index,&found))&&found){
                lyricFamilies[selection]=face;break;
            }
        }
    }
#endif
    return !lyricFamilies[selection].empty();
}
namespace {
constexpr UINT64 textureBudget=8*1024*1024;
bool forceWarp(){return GetEnvironmentVariableW(L"YADAMUSIC_WARP",nullptr,0)!=0;}
HRESULT createDevice(D3D_DRIVER_TYPE type,UINT flags,ID3D11Device** out){
#if defined(YADA_GPU_DIAGNOSTICS)
    auto debug=D3D11CreateDevice(nullptr,type,nullptr,D3D11_CREATE_DEVICE_BGRA_SUPPORT|flags|D3D11_CREATE_DEVICE_DEBUG,
        nullptr,0,D3D11_SDK_VERSION,out,nullptr,nullptr);
    if(SUCCEEDED(debug))return debug;
    OutputDebugStringW(L"YadaMusic: D3D11 debug layer unavailable.\n");
    fputs("D3D11 debug layer unavailable\n",stderr);
#endif
    return D3D11CreateDevice(nullptr,type,nullptr,D3D11_CREATE_DEVICE_BGRA_SUPPORT|flags,
        nullptr,0,D3D11_SDK_VERSION,out,nullptr,nullptr);
}
void makeFactory(ComPtr<ID2D1Factory1>& factory,ComPtr<ID2D1StrokeStyle>& round){
    check(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,factory.GetAddressOf()));
    auto spec=StrokeStyleProperties(D2D1_CAP_STYLE_ROUND,D2D1_CAP_STYLE_ROUND,D2D1_CAP_STYLE_ROUND,D2D1_LINE_JOIN_ROUND);
    check(factory->CreateStrokeStyle(spec,nullptr,0,&round));
}
void makeContext(ID3D11Device* gpu,ID2D1Factory1* d2,UINT64 budget,
                 ComPtr<ID2D1Device>& device,ComPtr<ID2D1DeviceContext>& dc,
                 ComPtr<ID2D1SolidColorBrush>& brush,ComPtr<IDXGIFactory2>& factory){
    ComPtr<IDXGIDevice> gi;check(gpu->QueryInterface(IID_PPV_ARGS(&gi)));
    check(d2->CreateDevice(gi.Get(),&device));
    check(device->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE,&dc));
    device->SetMaximumTextureMemory(budget);
    dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    dc->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_SOURCE_OVER);
    check(dc->CreateSolidColorBrush(ColorF(0u),&brush));
    ComPtr<IDXGIAdapter> adapter;check(gi->GetAdapter(&adapter));
    check(adapter->GetParent(IID_PPV_ARGS(&factory)));
}
// Validate interop before retiring a working surface. Only the UI thread
// owns the HWND. No temporary chain is attached to the desktop.
void warmPresent(ID3D11Device* device,IDXGIFactory2* factory,ID2D1DeviceContext* dc){
    DXGI_SWAP_CHAIN_DESC1 desc{};
    desc.Width=desc.Height=desc.SampleDesc.Count=1;
    desc.Format=DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.BufferUsage=DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.BufferCount=2;desc.SwapEffect=DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
    desc.AlphaMode=DXGI_ALPHA_MODE_PREMULTIPLIED;desc.Scaling=DXGI_SCALING_STRETCH;
    ComPtr<IDXGISwapChain1> chain;
    ComPtr<ID2D1Bitmap1> target;
    auto prop=BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET|D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
        PixelFormat(desc.Format,D2D1_ALPHA_MODE_PREMULTIPLIED));
    if(SUCCEEDED(factory->CreateSwapChainForComposition(device,&desc,nullptr,&chain))){
        ComPtr<IDXGISurface> surface;
        check(chain->GetBuffer(0,IID_PPV_ARGS(&surface)));
        check(dc->CreateBitmapFromDxgiSurface(surface.Get(),&prop,&target));
    }else{
        // Remote and older sessions can lack composition swap chains.
        check(dc->CreateBitmap(SizeU(1,1),nullptr,0,&prop,&target));
    }
    dc->SetTarget(target.Get());
    dc->BeginDraw();dc->Clear(ColorF(0u));
    auto hr=dc->EndDraw();
    dc->SetTarget(nullptr);
    check(hr);
    if(chain)chain->Present(0,0);
    check(device->GetDeviceRemovedReason());
}
}
struct Canvas::Prepared {
    ComPtr<ID3D11Device> device;
    GlassPipeline optics;
    ComPtr<IDXGIFactory2> factory;
    ComPtr<ID2D1Factory1> d2;
    ComPtr<ID2D1StrokeStyle> round;
    ComPtr<ID2D1Device> drawing;
    ComPtr<ID2D1DeviceContext> dc;
    ComPtr<ID2D1SolidColorBrush> brush;
};
Canvas::Hardware Canvas::prepareHardware(std::stop_token stop,const std::atomic<double>& idleAt){
    if(stop.stop_requested())return {};
    try{
        auto result=std::make_shared<Prepared>();
        // Ownership moves to the window thread after preparation. Only
        // devices confined to one thread can use SINGLETHREADED.
        if(FAILED(createDevice(D3D_DRIVER_TYPE_HARDWARE,0,&result->device))||stop.stop_requested())return {};
        if(result->device->GetFeatureLevel()>=D3D_FEATURE_LEVEL_10_0)
            result->optics.init(result->device.Get());
        if(stop.stop_requested())return {};
        // A private factory avoids touching the active single-threaded
        // renderer. The completion queue transfers exclusive ownership.
        makeFactory(result->d2,result->round);
        makeContext(result->device.Get(),result->d2.Get(),textureBudget,
                    result->drawing,result->dc,result->brush,result->factory);
        // Even an offscreen Present can serialize window resizing in the
        // driver. Keep device creation parallel, then let input settle before
        // touching the presentation path. Only the worker waits here.
        while(!stop.stop_requested()){
            auto remaining=idleAt.load()-now();
            if(remaining<=0)break;
            std::mutex mutex;
            std::unique_lock lock(mutex);
            std::condition_variable_any delay;
            delay.wait_for(lock,stop,std::chrono::duration<double>(remaining),[]{return false;});
        }
        if(stop.stop_requested())return {};
        warmPresent(result->device.Get(),result->factory.Get(),result->dc.Get());
        return result;
    }catch(const std::exception&){return {};}
}
void Canvas::init(HWND hwnd,bool quick,FontJob* early) {
    window=hwnd;
    makeFactory(d2,round);
    startup::log.factory=startup::ticks();
    initRenderer(quick);
    // Worker and UI own disjoint objects. Never wait on the shell STA
    // (it may itself need the window thread to service COM messages).
    std::optional<FontJob> local;
    if(!early||!early->ready.load(std::memory_order_acquire)){
        early=&local.emplace();
        early->prepare();
    }
    dw=std::move(early->factory);
    fonts=std::move(early->collection);
    family=std::move(early->face);
    startup::log.fontStart=early->started;
    startup::log.fontReady=early->finished;
    startup::log.font=startup::ticks();
}
void Canvas::initRenderer(bool quick){
    if(quick&&!forceWarp()){
        wchar_t mode[32]{};
        auto count=GetEnvironmentVariableW(L"YADAMUSIC_BOOTSTRAP",mode,32);
        View choice=count&&count<32?View(mode,count):View{};
        if(choice==L"hardware"){
            startup::log.path="hardware";
            recover();return;
        }
        temporary=true;
        try{
#if defined(YADA_BOOTSTRAP_EXPERIMENTS)
            if(choice==L"d2d"||choice==L"dib"){
                RECT r{};GetClientRect(window,&r);
                software=true;
                if(choice==L"dib"){
                    startup::log.path="dib";
                    dib=std::make_shared<Dib>();
                }else{
                    startup::log.path="d2d";
                    auto properties=RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_SOFTWARE,
                        PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_IGNORE));
                    auto options=HwndRenderTargetProperties(window,SizeU(r.right,r.bottom),D2D1_PRESENT_OPTIONS_IMMEDIATELY);
                    check(d2->CreateHwndRenderTarget(properties,options,&compatible));
                    // Some D2D software implementations expose only the
                    // legacy interface. Do not give up offscreen panes.
                    check(compatible.As(&dc));
                    dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
                    check(dc->CreateSolidColorBrush(ColorF(0u),&brush));
                }
                startup::once(startup::log.device);
                resize(r.right,r.bottom,float(GetDpiForWindow(window)));
                startup::once(startup::log.surface);
            }else
#endif
            initDevice(true);
            return;
        }catch(const std::runtime_error&){
            releaseDevice();
            startup::log.path="fallback";
            temporary=false;
        }
    }else startup::log.path=forceWarp()?"forced-warp":"hardware";
    recover();
}
void Canvas::recordMemory(const char* phase,Hardware prepared)const{
    if(!footprint::log)return;
    auto bytes=[](const ComPtr<ID2D1Bitmap1>& b)->size_t{
        if(!b)return 0;
        auto s=b->GetPixelSize();return size_t(s.width)*s.height*4;
    };
    footprint::Sample sample;
    sample.art=images.cost();
    for(auto& row:transfer)sample.transfer+=row.pixels.data.capacity()*sizeof(uint32_t);
    sample.swap=swap?size_t(width)*height*8:0;
    sample.pages=bytes(page.bitmap)+bytes(prior.bitmap);
    sample.scene=bytes(scene);sample.video=bytes(videoSurface.bitmap);
    sample.layouts=layouts.size();sample.formats=formats.size();sample.paths=paths.size();
    if(optics.copy){
        D3D11_TEXTURE2D_DESC d{};optics.copy->GetDesc(&d);
        for(UINT i=0;i<d.MipLevels;++i)
            sample.glass+=size_t(std::max(1u,d.Width>>i))*std::max(1u,d.Height>>i)*4;
    }
    ComPtr<IDXGIDevice> dx;
    ComPtr<IDXGIAdapter> adapter;
    ComPtr<IDXGIAdapter3> a;
    auto source=prepared?prepared->device.Get():d3.Get();
    if(source&&SUCCEEDED(source->QueryInterface(IID_PPV_ARGS(&dx)))&&SUCCEEDED(dx->GetAdapter(&adapter))&&
       SUCCEEDED(adapter.As(&a))){
        DXGI_QUERY_VIDEO_MEMORY_INFO v{};
        if(SUCCEEDED(a->QueryVideoMemoryInfo(0,DXGI_MEMORY_SEGMENT_GROUP_LOCAL,&v)))sample.local=v.CurrentUsage;
        if(SUCCEEDED(a->QueryVideoMemoryInfo(0,DXGI_MEMORY_SEGMENT_GROUP_NON_LOCAL,&v)))sample.nonlocal=v.CurrentUsage;
        DXGI_ADAPTER_DESC desc{};
        if(SUCCEEDED(adapter->GetDesc(&desc)))sample.dedicated=desc.DedicatedVideoMemory;
    }
    sample.write(phase);
}
void Canvas::replayTransfers(){
    // Replay once, releasing each CPU allocation immediately. The local
    // queue also self-destructs if a driver fails halfway through upload.
    auto batch=std::exchange(transfer,{});
    for(auto& item:batch){
        upload(item.key,item.pixels,item.requested);
        item.pixels={};
    }
}
void Canvas::freeIdle(bool minimized,bool pressure,bool discardPage,size_t current,UINT retention,bool quiet){
    if((temporary&&!minimized)||recording||!dc)return;
    // Keep current and recently visible covers. Cached scene replays do
    // not advance imageFrame, so a paused list cannot age out on its own.
    const size_t goal=(pressure?2:minimized?3:6)*residency::MiB;
    const bool crowded=images.cost()>goal||layouts.size()>360;
    images.trim(minimized?56:112,goal,[&](size_t key,const Cover& cover){
        return (key&0x7fffffffffffffffull)==current||imageFrame-cover.seen<2;
    });
    auto none=[](size_t,const auto&){return false;};
    if(minimized||pressure){
        layouts.trim(96,SIZE_MAX,none);formats.trim(32,SIZE_MAX,none);
        paths.trim(64,SIZE_MAX,none);
        gradients.clear();glows.clear();
    }
    else if(crowded){
        layouts.trim(240,SIZE_MAX,none);
        paths.trim(128,SIZE_MAX,none);
    }
    const bool oversized=optics.capacityX>width+255||optics.capacityY>height+127;
    if(minimized||pressure||oversized||optics.capture.expire(GetTickCount64(),retention))
        optics.clearCapture();
    if(minimized&&discardPage){page={};clearScene();}
    // After a quiet launch, release scratch allocations left by the first
    // artwork uploads and compositing passes. Keep the live swap chain,
    // page, images and device for the next input.
    const bool releaseScratch=minimized||pressure||quiet;
    if(device&&(releaseScratch||crowded))
        device->ClearResources(releaseScratch?0:retention);
    if(releaseScratch&&d3){
        ComPtr<IDXGIDevice3> dx;
        if(SUCCEEDED(d3.As(&dx)))dx->Trim();
    }
}
void Canvas::keepSoftware(){
    if(framebuffer()||compatible){releaseDevice();temporary=false;initDevice(true);
        replayTransfers();return;
    }
    temporary=false;
    std::vector<Upload>{}.swap(transfer);
    device->SetMaximumTextureMemory(textureBudget);
    // A failed promotion leaves WARP as the permanent renderer. Restore
    // full glass here, without replacing the swap chain or the art cache.
    if(d3->GetFeatureLevel()>=D3D_FEATURE_LEVEL_10_0&&!optics.ps){
        // Commit only a complete pipeline. A resource-starved device
        // can continue drawing the solid material style.
        try{
            GlassPipeline next;
            next.init(d3.Get());
            if(next.ps){
                check(swap->GetBuffer(0,IID_PPV_ARGS(&next.back)));
                check(d3->CreateRenderTargetView(next.back.Get(),nullptr,&next.windowView));
                scene.Reset();
                optics=std::move(next);
            }
        }catch(const std::runtime_error&){return;}
    }
}
void Canvas::initDevice(bool warp,Hardware ready){
    software=warp;
    if(ready&&!warp){
        d3=std::move(ready->device);
        optics=std::move(ready->optics);
        // Geometries and strokes belong to the old factory. DirectWrite
        // layouts, the editor and the UI timeline remain valid.
        paths.clear();fixed.Reset();
        d2=std::move(ready->d2);round=std::move(ready->round);
        device=std::move(ready->drawing);dc=std::move(ready->dc);
        factory=std::move(ready->factory);brush=std::move(ready->brush);
    }else{
        check(createDevice(warp?D3D_DRIVER_TYPE_WARP:D3D_DRIVER_TYPE_HARDWARE,
            D3D11_CREATE_DEVICE_SINGLETHREADED,&d3));
        if(!temporary&&d3->GetFeatureLevel()>=D3D_FEATURE_LEVEL_10_0)optics.init(d3.Get());
    }
    startup::once(startup::log.device);
    if(!dc)makeContext(d3.Get(),d2.Get(),temporary?2*1024*1024:textureBudget,device,dc,brush,factory);
    DXGI_SWAP_CHAIN_DESC1 desc{};
    desc.Format=DXGI_FORMAT_B8G8R8A8_UNORM;desc.BufferUsage=DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.SampleDesc.Count=1;desc.BufferCount=2;desc.SwapEffect=DXGI_SWAP_EFFECT_FLIP_DISCARD;
    desc.Flags=DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT;
    desc.AlphaMode=DXGI_ALPHA_MODE_IGNORE;desc.Scaling=DXGI_SCALING_STRETCH;
    ComPtr<IDXGISwapChain1> chain;
    check(factory->CreateSwapChainForHwnd(d3.Get(),window,&desc,nullptr,nullptr,&chain));
    factory->MakeWindowAssociation(window,DXGI_MWA_NO_ALT_ENTER);
    factory->RegisterOcclusionStatusWindow(window,occlusionMessage,&occlusionCookie);
    check(chain.As(&swap));check(swap->SetMaximumFrameLatency(1));
    latency.reset(swap->GetFrameLatencyWaitableObject());
    RECT r{};GetClientRect(window,&r);resize(r.right,r.bottom,float(GetDpiForWindow(window)));
    startup::once(startup::log.surface);
}
Canvas::~Canvas(){
    if(factory&&occlusionCookie)factory->UnregisterOcclusionStatus(occlusionCookie);
}
void Canvas::releaseDevice(){
    if(dc&&!compatible)dc->SetTarget(nullptr);
    if(occlusionCookie)factory->UnregisterOcclusionStatus(occlusionCookie);
    occlusionCookie=0;occluded=false;
    recycledPreview.Reset();page={};prior={};dust={};liquid={};onboarding={};pageX=pageY=0;
    images.clear();sprites.clear();videoSurface={};scene.Reset();gradients.clear();glows.clear();optics={};brush.Reset();target.Reset();
    dc.Reset();compatible.Reset();
#if defined(YADA_BOOTSTRAP_EXPERIMENTS)
    dib.reset();
#endif
    device.Reset();latency.reset();swap.Reset();factory.Reset();
    if(d3){
        // Retire deferred references before creating a successor on this HWND.
        ComPtr<ID3D11DeviceContext> ctx;d3->GetImmediateContext(&ctx);
        ctx->ClearState();ctx->Flush();
        if(temporary){
            ComPtr<IDXGIDevice3> dx;
            if(SUCCEEDED(d3.As(&dx)))dx->Trim();
        }
    }
#if defined(YADA_GPU_DIAGNOSTICS)
    ComPtr<ID3D11Debug> debug;
    if(d3) d3.As(&debug);
#endif
    d3.Reset();
#if defined(YADA_GPU_DIAGNOSTICS)
    if(debug){
        ComPtr<ID3D11InfoQueue> queue;
        debug.As(&queue);
        auto first=queue?queue->GetNumStoredMessagesAllowedByRetrievalFilter():0;
        auto hr=debug->ReportLiveDeviceObjects(static_cast<D3D11_RLDO_FLAGS>(D3D11_RLDO_DETAIL|D3D11_RLDO_IGNORE_INTERNAL));
        fprintf(stderr,"D3D11 retirement report HRESULT %08lx\n",hr);
        if(queue){
            auto count=queue->GetNumStoredMessagesAllowedByRetrievalFilter();
            for(auto i=first;i<count;++i){
                SIZE_T size=0;
                if(FAILED(queue->GetMessage(i,nullptr,&size))||!size)continue;
                std::vector<BYTE> buf(size);
                auto msg=reinterpret_cast<D3D11_MESSAGE*>(buf.data());
                if(SUCCEEDED(queue->GetMessage(i,msg,&size)))fprintf(stderr,"%s\n",msg->pDescription);
            }
        }
    }
#endif
    width=height=0;
}
void Canvas::recover(Hardware ready){
    if(d3||compatible||framebuffer()){
        releaseDevice();
        if(footprint::log)recordMemory("retired",ready);
    }
    temporary=false;
    try{initDevice(forceWarp(),std::move(ready));}
    catch(const std::runtime_error&){
        // Creating a hardware device can succeed even though that adapter
        // cannot present to this window. Leave a working software player.
        if(software)throw;
        releaseDevice();
        initDevice(true);
    }
    replayTransfers();
}
void Canvas::resize(UINT x,UINT y,float scale){
    if(!x||!y||(width==x&&height==y&&scale==dpi&&(target||framebuffer())))return;
    if(framebuffer()||compatible){
        page={};prior={};scene.Reset();
        if(framebuffer())dib->resize(x,y,scale);
        else{
            target.Reset();
            check(compatible->Resize(SizeU(x,y)));
            ComPtr<ID2D1Image> image;
            dc->GetTarget(&image);
            if(!image)throw std::runtime_error("No software drawing target");
            check(image.As(&target));
            dc->SetDpi(scale,scale);
        }
        width=x;height=y;dpi=scale;
        return;
    }
    if(!swap)return;
    page={};prior={};pageX=pageY=0;
    dc->SetTarget(nullptr);target.Reset();scene.Reset();optics.releaseTargets();
    // Keep the capture through a resize burst. A subsequent glass draw
    // re-arms the normal grace timer even if the old texture still fits.
    if(optics.capacityX>x+255||optics.capacityY>y+127)optics.grown=true;
    if(width&&(width!=x||height!=y))check(swap->ResizeBuffers(0,x,y,DXGI_FORMAT_UNKNOWN,DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT));
    width=x;height=y;dpi=scale;
    ComPtr<IDXGISurface> surface;check(swap->GetBuffer(0,IID_PPV_ARGS(&surface)));
    auto props=BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET|D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
        PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_IGNORE),dpi,dpi);
    check(dc->CreateBitmapFromDxgiSurface(surface.Get(),&props,&target));dc->SetTarget(target.Get());
    dc->SetDpi(dpi,dpi);
    if(optics.ps){
        check(surface.As(&optics.back));
        check(d3->CreateRenderTargetView(optics.back.Get(),nullptr,&optics.windowView));
    }
}
void Canvas::selectScene(){
    if(!scene){
        auto prop=BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
            D2D1_ALPHA_MODE_IGNORE),dpi,dpi);
        if(optics.ps){
            D3D11_TEXTURE2D_DESC desc{};optics.back->GetDesc(&desc);
            desc.BindFlags=D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_RENDER_TARGET;desc.MiscFlags=0;
            check(d3->CreateTexture2D(&desc,nullptr,&optics.cache));
            check(d3->CreateRenderTargetView(optics.cache.Get(),nullptr,&optics.cacheView));
            ComPtr<IDXGISurface> s;check(optics.cache.As(&s));
            check(dc->CreateBitmapFromDxgiSurface(s.Get(),&prop,&scene));
        }else check(dc->CreateBitmap(SizeU(width,height),nullptr,0,&prop,&scene));
    }
    dc->SetTarget(scene.Get());
}
void Canvas::translate(float x,float y,float zoom){
    auto transform=Matrix3x2F(zoom,0,0,zoom,x-pageX,y-pageY);
    if(framebuffer())dib->transform(transform);else dc->SetTransform(transform);
}
void Canvas::begin(Color c,bool record){
    ++imageFrame;
    if(framebuffer()){recording=false;dib->clear(c);return;}
    recording=record;
    if(record)selectScene();
    dc->BeginDraw();dc->Clear(ColorF(c.r,c.g,c.b,1));
}
void Canvas::swapLayer(Layer& layer){
    scene.Swap(layer.bitmap);optics.cache.Swap(layer.texture);optics.cacheView.Swap(layer.view);
}
void Canvas::beginLayer(Layer& layer,Color background){
    // Called on the window target outside all clips and D2D layers.
    swapLayer(layer);recording=true;selectScene();
    dc->Clear(ColorF(background.r,background.g,background.b,1));
}
void Canvas::beginOverlay(Layer& layer,bool clear){
    // Transparent, native DPI text and icons for a travelling surface.
    // This target is D2D only and never sampled by a glass pass.
    if(!layer.bitmap){
        auto prop=BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,PixelFormat(
            DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED),dpi,dpi);
        check(dc->CreateBitmap(SizeU(width,height),nullptr,0,&prop,&layer.bitmap));
        clear=true;
    }
    swapLayer(layer);recording=true;dc->SetTarget(scene.Get());
    if(clear)dc->Clear(ColorF(0,0.f));
}
void Canvas::endLayer(Layer& layer){
    dc->SetTarget(target.Get());recording=false;swapLayer(layer);
}
void Canvas::drawLayer(const Layer& layer,Rect source,Rect dest,float alpha){
    if(!layer.bitmap||alpha<=0||dest.w<1||dest.h<1)return;
    const bool native=source.x==dest.x&&source.y==dest.y&&source.w==dest.w&&source.h==dest.h;
    dc->DrawBitmap(layer.bitmap.Get(),dest.raw(),alpha,
        native?D2D1_INTERPOLATION_MODE_NEAREST_NEIGHBOR:D2D1_INTERPOLATION_MODE_LINEAR,source.raw());
}
void Canvas::finishScene(Color background){
    dc->SetTarget(target.Get());recording=false;
    dc->Clear(ColorF(background.r,background.g,background.b,1));
}
void Canvas::replay(bool start){
    if(recording){dc->SetTarget(target.Get());recording=false;}
    if(start)dc->BeginDraw();
    dc->DrawBitmap(scene.Get(),RectF(0,0,w(),h()),1,D2D1_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
}
void Canvas::blendPrevious(float opacity){
    // After turnPage(), prior is the last live page, and page still holds
    // the fading predecessor. Composite it once before reusing page.
    if(framebuffer()||!page.bitmap||!prior.bitmap||opacity<=0||
       page.source.w!=prior.source.w||page.source.h!=prior.source.h)return;
    ComPtr<ID2D1Image> targetBefore;
    dc->GetTarget(&targetBefore);
    D2D1_MATRIX_3X2_F transform;
    dc->GetTransform(&transform);
    dc->SetTarget(prior.bitmap.Get());
    dc->SetTransform(Matrix3x2F::Identity());
    drawPage(prior.source,false,opacity);
    dc->SetTarget(targetBefore.Get());
    dc->SetTransform(transform);
}
void Canvas::beginPage(Rect r,Color background){
    if(framebuffer()){page.base=background;page.source=r;dib->beginPage(r,background);return;}
    // The live and previous panes persist. A rail drag temporarily lends us
    // two other targets so Back never loses its full-resolution image.
    UINT x=UINT(std::ceil(r.w*dpi/96)),y=UINT(std::ceil(r.h*dpi/96));
    auto size=page.bitmap?page.bitmap->GetPixelSize():SizeU();
    if(!page.bitmap||size.width<x||size.height<y){
        page.sample.Reset();
        const auto prop=BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,
            PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_IGNORE),dpi,dpi);
        // Allow for resizing the player without reallocating on every frame.
        check(dc->CreateBitmap(SizeU(std::min(width,(x+255)&~255u),std::min(height,(y+127)&~127u)),
            nullptr,0,&prop,page.bitmap.ReleaseAndGetAddressOf()));
    }
    page.base=background;pageX=r.x;pageY=r.y;page.source={0,0,r.w,r.h};
    dc->SetTarget(page.bitmap.Get());translate(0,0);
    dc->Clear(ColorF(background.r,background.g,background.b,1));
}
bool Canvas::beginPreviewPane(Pane& pane,Rect frame,Rect destination){
    // Snap the backing store, not the card. Native text and two-DIP seams
    // must land on exactly the same pixels as the normal window draw.
    float px=dpi/96.f;
    float x=std::floor(frame.x*px),y=std::floor(frame.y*px);
    float w=std::ceil(frame.r()*px)-x,h=std::ceil(frame.b()*px)-y;
    if(w<=0||h<=0)return false;
    // Allocate for the largest endpoint once, never for the whole window.
    auto widthPx=UINT(std::ceil(std::max(frame.w,destination.w)*px))+2;
    auto heightPx=UINT(std::ceil(std::max(frame.h,destination.h)*px))+2;
    auto size=pane.bitmap?pane.bitmap->GetPixelSize():SizeU();
    if(size.width<widthPx||size.height<heightPx){
        auto prop=BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,
            PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED),dpi,dpi);
        if(FAILED(dc->CreateBitmap(SizeU(widthPx,heightPx),nullptr,0,&prop,pane.bitmap.ReleaseAndGetAddressOf())))
            return false;
    }
    pane.source={x/px,y/px,w/px,h/px};
    pageX=pane.source.x;pageY=pane.source.y;
    dc->SetTarget(pane.bitmap.Get());translate(0,0);
    dc->Clear(ColorF(0,0.f));
    return true;
}
void Canvas::drawPreviewPane(const Pane& pane,Rect destination,float opacity){
    if(!pane.bitmap||opacity<=0)return;
    auto r=pane.source;
    bool native=r.x==destination.x&&r.y==destination.y&&r.w==destination.w&&r.h==destination.h;
    dc->DrawBitmap(pane.bitmap.Get(),destination.raw(),opacity,native?
        D2D1_INTERPOLATION_MODE_NEAREST_NEIGHBOR:D2D1_INTERPOLATION_MODE_LINEAR,RectF(0,0,r.w,r.h));
}
void Canvas::endPage(){
    if(framebuffer())return dib->endPage();
    pageX=pageY=0;translate(0,0);
    dc->SetTarget(recording?scene.Get():target.Get());
}
void Canvas::drawPage(Rect r,bool previous,float alpha){
    if(framebuffer())return dib->page(r,alpha);
    auto& p=previous?prior:page;
    if(!p.bitmap||alpha<=0||r.w<=0||r.h<=0)return;
    bool native=std::abs(r.w-p.source.w)<.001f&&std::abs(r.h-p.source.h)<.001f&&
        std::abs(r.x*dpi/96-std::round(r.x*dpi/96))<.001f&&std::abs(r.y*dpi/96-std::round(r.y*dpi/96))<.001f;
    dc->DrawBitmap(p.bitmap.Get(),r.raw(),alpha,
        native?D2D1_INTERPOLATION_MODE_NEAREST_NEIGHBOR:
        r.w<p.source.w*.55f?D2D1_INTERPOLATION_MODE_MULTI_SAMPLE_LINEAR:D2D1_INTERPOLATION_MODE_CUBIC,p.source.raw());
}
ComPtr<ID2D1Bitmap1> Canvas::previewPage(){
    if(!prior.bitmap||prior.source.w<1||prior.source.h<1)return {};
    // Size the snapshot against the actual card in physical pixels. Keep
    // some extra detail for zooming, with a fixed ceiling on high-DPI screens.
    const float aspect=prior.source.w/prior.source.h;
    const bool wide=overview::spread(w(),h());
    const float cardWidth=wide?std::min(w()*.53f,(h()-110.f)*aspect):
        std::min({prior.source.w*.92f,w()*.65f,(h()-230.f)*aspect});
    const float wanted=std::max(320.f,cardWidth*1.2f);
    const float scale=std::min({dpi/96.f,wanted*dpi/(96.f*prior.source.w),
        std::sqrt(655360.f/(prior.source.w*prior.source.h))});
    auto size=SizeU(UINT(std::ceil(prior.source.w*scale)),UINT(std::ceil(prior.source.h*scale)));
    auto prop=BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,
        PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_IGNORE),dpi,dpi);
    // A duplicate or evicted history entry can lend its allocation for
    // this frame only. Never resample from the old thumbnail.
    auto bitmap=std::move(recycledPreview);
    if(bitmap){
        const auto old=bitmap->GetPixelSize();
        float dx{},dy{};
        bitmap->GetDpi(&dx,&dy);
        if(old.width!=size.width||old.height!=size.height||dx!=dpi||dy!=dpi)bitmap.Reset();
    }
    if(!bitmap&&FAILED(dc->CreateBitmap(size,nullptr,0,&prop,&bitmap)))return {};
    dc->SetTarget(bitmap.Get());
    auto dest=bitmap->GetSize();
    dc->DrawBitmap(prior.bitmap.Get(),RectF(0,0,dest.width,dest.height),1,
        scale<dpi/96.f?D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC:D2D1_INTERPOLATION_MODE_NEAREST_NEIGHBOR,
        prior.source.raw());
    dc->SetTarget(recording?scene.Get():target.Get());
    return bitmap;
}
void Canvas::drawPreview(Rect r,ID2D1Bitmap1* bitmap){
    if(!bitmap||r.w<=0||r.h<=0)return;
    // Older cards can predate a resize or an expanded player. Crop a
    // matching viewport rather than stretching text and circular artwork.
    auto s=bitmap->GetSize();
    auto ratio=std::min(s.width/r.w,s.height/r.h);
    // Keep the title and left-hand controls visible when a wide page is
    // revisited with the player docked alongside a much narrower viewport.
    Rect source{std::clamp((s.width-r.w*ratio)*.5f,0.f,1.f),0,r.w*ratio,r.h*ratio};
    dc->DrawBitmap(bitmap,r.raw(),1,D2D1_INTERPOLATION_MODE_CUBIC,source.raw());
}
HRESULT Canvas::end(double* presentStart,bool present){
    recycledPreview.Reset();
    if(framebuffer()){
        startup::once(startup::log.raster);
        if(presentStart)*presentStart=now();
        return dib->present(window);
    }
    HRESULT hr=dc->EndDraw();
    startup::once(startup::log.raster);
    if(presentStart)*presentStart=now();
    if(present&&SUCCEEDED(hr)&&swap)hr=swap->Present(1,0);
    occluded=hr==DXGI_STATUS_OCCLUDED;
    return hr;
}
// Offline rendering has its own clock. Never present, read the desktop or
// touch the sound device. Reuse one staging texture for the entire set.
void Canvas::endVideoFrame(HANDLE output,ComPtr<ID3D11Texture2D>& staging){
    check(dc->EndDraw());
    ComPtr<ID3D11Texture2D> buffer;
    check(swap->GetBuffer(0,IID_PPV_ARGS(&buffer)));
    D3D11_TEXTURE2D_DESC desc{};buffer->GetDesc(&desc);
    if(!staging){
        desc.Usage=D3D11_USAGE_STAGING;desc.BindFlags=desc.MiscFlags=0;
        desc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;
        check(d3->CreateTexture2D(&desc,nullptr,&staging));
    }
    ComPtr<ID3D11DeviceContext> ctx;
    d3->GetImmediateContext(&ctx);ctx->CopyResource(staging.Get(),buffer.Get());
    D3D11_MAPPED_SUBRESOURCE map{};check(ctx->Map(staging.Get(),0,D3D11_MAP_READ,0,&map));
    auto pixels=static_cast<const BYTE*>(map.pData);
    bool continuous=desc.Width*4==map.RowPitch;
    DWORD count=desc.Width*4*(continuous?desc.Height:1u);
    bool ok=true;
    for(UINT y=0;y<(continuous?1u:desc.Height);++y){
        DWORD written{};
        if(!WriteFile(output,pixels+y*map.RowPitch,count,&written,nullptr)||written!=count){ok=false;break;}
    }
    ctx->Unmap(staging.Get(),0);
    if(!ok)throw std::runtime_error("Video output closed");
}
// Validation only. Read the completed back buffer before Present discards its contents.
void captureTexture(ID3D11Device* d3,ID3D11Texture2D* buffer,const fs::path& file,bool premultiplied){
    ComPtr<ID3D11Texture2D> staging;
    D3D11_TEXTURE2D_DESC desc{};buffer->GetDesc(&desc);desc.Usage=D3D11_USAGE_STAGING;
    desc.BindFlags=0;desc.MiscFlags=0;desc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;
    check(d3->CreateTexture2D(&desc,nullptr,&staging));
    ComPtr<ID3D11DeviceContext> ctx;d3->GetImmediateContext(&ctx);ctx->CopyResource(staging.Get(),buffer);
    ComPtr<IWICImagingFactory> codec;check(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&codec)));
    ComPtr<IWICStream> stream;check(codec->CreateStream(&stream));check(stream->InitializeFromFilename(file.c_str(),GENERIC_WRITE));
    ComPtr<IWICBitmapEncoder> enc;check(codec->CreateEncoder(GUID_ContainerFormatPng,nullptr,&enc));check(enc->Initialize(stream.Get(),WICBitmapEncoderNoCache));
    ComPtr<IWICBitmapFrameEncode> frame;check(enc->CreateNewFrame(&frame,nullptr));check(frame->Initialize(nullptr));
    check(frame->SetSize(desc.Width,desc.Height));
    WICPixelFormatGUID format=GUID_WICPixelFormat32bppBGRA;check(frame->SetPixelFormat(&format));
    std::vector<BYTE> pixels;
    if(premultiplied)pixels.resize(size_t(desc.Width)*desc.Height*4);
    D3D11_MAPPED_SUBRESOURCE map{};check(ctx->Map(staging.Get(),0,D3D11_MAP_READ,0,&map));
    auto data=static_cast<BYTE*>(map.pData);
    auto stride=map.RowPitch;
    if(premultiplied){
        // Composition stores premultiplied colors. PNG needs straight alpha.
        for(UINT y=0;y<desc.Height;++y)for(UINT x=0;x<desc.Width;++x){
            auto src=data+y*stride+x*4;
            auto dst=pixels.data()+(y*desc.Width+x)*4;
            int alpha=dst[3]=src[3];
            for(int ch=0;ch<3;++ch)dst[ch]=alpha?BYTE(std::min(255,(src[ch]*255+alpha/2)/alpha)):0;
        }
        stride=desc.Width*4;data=pixels.data();
    }
    auto written=frame->WritePixels(desc.Height,stride,stride*desc.Height,data);
    ctx->Unmap(staging.Get(),0);check(written);check(frame->Commit());check(enc->Commit());
}
void Canvas::capture(const fs::path& file){
    check(dc->Flush());
    ComPtr<ID3D11Texture2D> buffer;
    check(swap->GetBuffer(0,IID_PPV_ARGS(&buffer)));
    captureTexture(d3.Get(),buffer.Get(),file,false);
}
}
