#include "canvas.h"
#include <condition_variable>
#include <wincodec.h>
namespace pm {
using namespace D2D1;
void Canvas::initFonts(){
    check(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory5),
        reinterpret_cast<IUnknown**>(dw.GetAddressOf())));
    ComPtr<IDWriteFontSetBuilder1> builder;check(dw->CreateFontSetBuilder(&builder));
    auto add=[&](const fs::path& path){
        ComPtr<IDWriteFontFile> file;
        return SUCCEEDED(dw->CreateFontFileReference(path.c_str(),nullptr,&file))
            && SUCCEEDED(builder->AddFontFile(file.Get()));
    };
    wchar_t custom[32768]{};
    auto count=GetEnvironmentVariableW(L"YADAMUSIC_FONT",custom,32768);
    bool external=count&&count<32768&&add(custom);
    auto dir=exeDir()/L"assets";
    add(dir/L"GoogleSansFlex.ttf");
    add(dir/L"Symbols0.ttf");add(dir/L"Symbols1.ttf");
    ComPtr<IDWriteFontSet> set;check(builder->CreateFontSet(&set));
    check(dw->CreateFontCollectionFromFontSet(set.Get(),&fonts));
    if(external){
        ComPtr<IDWriteFontFamily> f;
        ComPtr<IDWriteLocalizedStrings> names;
        wchar_t name[256]{};
        if(SUCCEEDED(fonts->GetFontFamily(0,&f))&&SUCCEEDED(f->GetFamilyNames(&names))&&
           SUCCEEDED(names->GetString(0,name,256)))family=name;
    }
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
    return D3D11CreateDevice(nullptr,type,nullptr,D3D11_CREATE_DEVICE_BGRA_SUPPORT|flags,
        nullptr,0,D3D11_SDK_VERSION,out,nullptr,nullptr);
}
// Some drivers defer expensive work until the first real Present. Submit
// one offscreen pixel while the worker still has exclusive device access.
// Composition is optional. Only the window thread ever binds the HWND.
void warmPresent(ID3D11Device* device){
    ComPtr<IDXGIDevice> gi;
    ComPtr<IDXGIAdapter> adapter;
    ComPtr<IDXGIFactory2> factory;
    if(FAILED(device->QueryInterface(IID_PPV_ARGS(&gi)))||FAILED(gi->GetAdapter(&adapter))||
       FAILED(adapter->GetParent(IID_PPV_ARGS(&factory))))return;
    DXGI_SWAP_CHAIN_DESC1 desc{};
    desc.Width=desc.Height=desc.SampleDesc.Count=1;
    desc.Format=DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.BufferUsage=DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.BufferCount=2;desc.SwapEffect=DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
    desc.AlphaMode=DXGI_ALPHA_MODE_PREMULTIPLIED;desc.Scaling=DXGI_SCALING_STRETCH;
    ComPtr<IDXGISwapChain1> chain;
    if(SUCCEEDED(factory->CreateSwapChainForComposition(device,&desc,nullptr,&chain)))
        chain->Present(0,0);
}
}
struct Canvas::Prepared {
    ComPtr<ID3D11Device> device;
    GlassPipeline optics;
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
        warmPresent(result->device.Get());
        return result;
    }catch(const std::exception&){return {};}
}
void Canvas::init(HWND hwnd,bool quick) {
    window=hwnd;
    check(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,d2.GetAddressOf()));
    auto spec=StrokeStyleProperties(D2D1_CAP_STYLE_ROUND,D2D1_CAP_STYLE_ROUND,D2D1_CAP_STYLE_ROUND,D2D1_LINE_JOIN_ROUND);
    check(d2->CreateStrokeStyle(spec,nullptr,0,&round));
    initFonts();
    if(quick&&!forceWarp()){
        temporary=true;
        try{initDevice(true);return;}
        catch(const std::runtime_error&){
            // An unavailable software flip chain must not prevent startup.
            releaseDevice();
            temporary=false;
        }
    }
    recover();
}
void Canvas::keepSoftware(){
    temporary=false;
    transfer.clear();
    device->SetMaximumTextureMemory(textureBudget);
}
void Canvas::initDevice(bool warp,Hardware ready){
    software=warp;
    if(ready&&!warp){
        d3=std::move(ready->device);
        optics=std::move(ready->optics);
    }else{
        check(createDevice(warp?D3D_DRIVER_TYPE_WARP:D3D_DRIVER_TYPE_HARDWARE,
            D3D11_CREATE_DEVICE_SINGLETHREADED,&d3));
        if(d3->GetFeatureLevel()>=D3D_FEATURE_LEVEL_10_0)optics.init(d3.Get());
    }
    ComPtr<IDXGIDevice> gi;check(d3.As(&gi));
    check(d2->CreateDevice(gi.Get(),&device));
    check(device->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE,&dc));
    device->SetMaximumTextureMemory(temporary?2*1024*1024:textureBudget);
    dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    dc->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_SOURCE_OVER);
    check(dc->CreateSolidColorBrush(ColorF(0u),&brush));
    ComPtr<IDXGIAdapter> adapter;check(gi->GetAdapter(&adapter));
    check(adapter->GetParent(IID_PPV_ARGS(&factory)));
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
}
Canvas::~Canvas(){
    if(factory&&occlusionCookie)factory->UnregisterOcclusionStatus(occlusionCookie);
}
void Canvas::releaseDevice(){
    if(occlusionCookie)factory->UnregisterOcclusionStatus(occlusionCookie);
    occlusionCookie=0;occluded=false;
    page={};prior={};pageX=pageY=0;
    images.clear();videoSurface={};scene.Reset();gradients.clear();glows.clear();optics={};brush.Reset();target.Reset();
    dc.Reset();device.Reset();latency.reset();swap.Reset();factory.Reset();
    if(d3){
        // Retire deferred references before creating a successor on this HWND.
        ComPtr<ID3D11DeviceContext> ctx;d3->GetImmediateContext(&ctx);
        ctx->ClearState();ctx->Flush();
        if(temporary){
            ComPtr<IDXGIDevice3> dx;
            if(SUCCEEDED(d3.As(&dx)))dx->Trim();
        }
    }
    d3.Reset();
    width=height=0;
}
void Canvas::recover(Hardware ready){
    if(d3)releaseDevice();
    temporary=false;
    try{initDevice(forceWarp(),std::move(ready));}
    catch(const std::runtime_error&){
        // Creating a hardware device can succeed even though that adapter
        // cannot present to this window. Leave a working software player.
        if(software)throw;
        releaseDevice();
        initDevice(true);
    }
    for(const auto& item:transfer)upload(item.key,item.pixels,item.requested);
    transfer.clear();
}
void Canvas::resize(UINT x,UINT y,float scale){
    if(!swap||!x||!y||(x==width&&y==height&&scale==dpi&&target))return;
    page={};prior={};pageX=pageY=0;
    dc->SetTarget(nullptr);target.Reset();scene.Reset();optics.releaseTargets();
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
void Canvas::begin(Color c,bool record){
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
void Canvas::beginPage(Rect r,Color background){
    // The live and previous panes persist. A rail drag temporarily lends us
    // two other targets so Back never loses its full-resolution image.
    UINT x=UINT(std::ceil(r.w*dpi/96)),y=UINT(std::ceil(r.h*dpi/96));
    auto size=page.bitmap?page.bitmap->GetPixelSize():SizeU();
    if(!page.bitmap||size.width<x||size.height<y){
        const auto prop=BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,
            PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_IGNORE),dpi,dpi);
        // Allow for resizing the player without reallocating on every frame.
        check(dc->CreateBitmap(SizeU(std::min(width,(x+255)&~255u),std::min(height,(y+127)&~127u)),
            nullptr,0,&prop,page.bitmap.ReleaseAndGetAddressOf()));
    }
    pageX=r.x;pageY=r.y;page.source={0,0,r.w,r.h};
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
    pageX=pageY=0;translate(0,0);
    dc->SetTarget(recording?scene.Get():target.Get());
}
void Canvas::drawPage(Rect r,bool previous,float alpha){
    auto& p=previous?prior:page;
    if(!p.bitmap||alpha<=0||r.w<=0||r.h<=0)return;
    bool native=std::abs(r.w-p.source.w)<.001f&&std::abs(r.h-p.source.h)<.001f&&
        std::abs(r.x*dpi/96-std::round(r.x*dpi/96))<.001f&&std::abs(r.y*dpi/96-std::round(r.y*dpi/96))<.001f;
    dc->DrawBitmap(p.bitmap.Get(),r.raw(),alpha,
        native?D2D1_INTERPOLATION_MODE_NEAREST_NEIGHBOR:D2D1_INTERPOLATION_MODE_CUBIC,p.source.raw());
}
ComPtr<ID2D1Bitmap1> Canvas::previewPage(){
    // Keep the live swipe surface at native resolution. The twenty older
    // history cards together should need at most 20 MiB, even at high DPI.
    if(!prior.bitmap||prior.source.w<1||prior.source.h<1)return {};
    float scale=std::min({dpi/96.f,640.f/prior.source.w,408.f/prior.source.h});
    auto size=SizeU(UINT(std::ceil(prior.source.w*scale)),UINT(std::ceil(prior.source.h*scale)));
    auto prop=BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,
        PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_IGNORE),dpi,dpi);
    ComPtr<ID2D1Bitmap1> bitmap;
    if(FAILED(dc->CreateBitmap(size,nullptr,0,&prop,&bitmap)))return {};
    dc->SetTarget(bitmap.Get());
    auto dest=bitmap->GetSize();
    drawPage({0,0,dest.width,dest.height},true);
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
HRESULT Canvas::end(double* presentStart){
    HRESULT hr=dc->EndDraw();
    if(presentStart)*presentStart=now();
    if(SUCCEEDED(hr))hr=swap->Present(1,0);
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
void Canvas::capture(const fs::path& file){
    check(dc->Flush());
    ComPtr<ID3D11Texture2D> buffer,staging;
    check(swap->GetBuffer(0,IID_PPV_ARGS(&buffer)));
    D3D11_TEXTURE2D_DESC desc{};buffer->GetDesc(&desc);desc.Usage=D3D11_USAGE_STAGING;
    desc.BindFlags=0;desc.MiscFlags=0;desc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;
    check(d3->CreateTexture2D(&desc,nullptr,&staging));
    ComPtr<ID3D11DeviceContext> ctx;d3->GetImmediateContext(&ctx);ctx->CopyResource(staging.Get(),buffer.Get());
    ComPtr<IWICImagingFactory> codec;check(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&codec)));
    ComPtr<IWICStream> stream;check(codec->CreateStream(&stream));check(stream->InitializeFromFilename(file.c_str(),GENERIC_WRITE));
    ComPtr<IWICBitmapEncoder> enc;check(codec->CreateEncoder(GUID_ContainerFormatPng,nullptr,&enc));check(enc->Initialize(stream.Get(),WICBitmapEncoderNoCache));
    ComPtr<IWICBitmapFrameEncode> frame;check(enc->CreateNewFrame(&frame,nullptr));check(frame->Initialize(nullptr));
    check(frame->SetSize(desc.Width,desc.Height));
    WICPixelFormatGUID format=GUID_WICPixelFormat32bppBGRA;check(frame->SetPixelFormat(&format));
    D3D11_MAPPED_SUBRESOURCE map{};check(ctx->Map(staging.Get(),0,D3D11_MAP_READ,0,&map));
    auto written=frame->WritePixels(desc.Height,map.RowPitch,map.RowPitch*desc.Height,static_cast<BYTE*>(map.pData));
    ctx->Unmap(staging.Get(),0);check(written);check(frame->Commit());check(enc->Commit());
}
}
