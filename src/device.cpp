#include "canvas.h"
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
    auto count=GetEnvironmentVariableW(L"PIXELMUSIC_FONT",custom,32768);
    bool external=count&&count<32768&&add(custom);
    auto dir=exeDir()/L"assets";
    add(dir/L"GoogleSansFlex.ttf");
    add(dir/L"Symbols0.ttf");add(dir/L"Symbols1.ttf");
#if PIXEL_LYRIC_EFFECTS
    add(dir/L"FurifontSansVF.ttf");
    for(auto& font:lyricFonts)add(dir/L"lyrics"/font.file);
#endif
    ComPtr<IDWriteFontSet> set;check(builder->CreateFontSet(&set));
    check(dw->CreateFontCollectionFromFontSet(set.Get(),&fonts));
#if PIXEL_LYRIC_EFFECTS
    for(size_t i=0;i<std::size(lyricFonts);++i){
        auto alternate=lyricFonts[i].role==L"romaji"?View(L"Furifont Sans Romaji VF ExtraLight"):lyricFonts[i].label;
        for(auto face:{lyricFonts[i].family,alternate}){
            UINT32 index{};BOOL found{};
            if(SUCCEEDED(fonts->FindFamilyName(face.data(),&index,&found))&&found){
                lyricFamilies[i]=face;break;
            }
        }
    }
    for(auto face:{L"Furifont Sans VF",L"Furifont Sans VF ExtraLight"}){
        UINT32 index{};BOOL found{};
        if(SUCCEEDED(fonts->FindFamilyName(face,&index,&found))&&found){furigana=face;break;}
    }
#endif
    if(external){
        ComPtr<IDWriteFontFamily> f;
        ComPtr<IDWriteLocalizedStrings> names;
        wchar_t name[256]{};
        if(SUCCEEDED(fonts->GetFontFamily(0,&f))&&SUCCEEDED(f->GetFamilyNames(&names))&&
           SUCCEEDED(names->GetString(0,name,256)))family=name;
    }
}
void Canvas::init(HWND hwnd) {
    window=hwnd;
    check(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,d2.GetAddressOf()));
    auto spec=StrokeStyleProperties(D2D1_CAP_STYLE_ROUND,D2D1_CAP_STYLE_ROUND,D2D1_CAP_STYLE_ROUND,D2D1_LINE_JOIN_ROUND);
    check(d2->CreateStrokeStyle(spec,nullptr,0,&round));
    initFonts();initDevice();
}
void Canvas::initDevice(){
    auto create=[&](D3D_DRIVER_TYPE type){return D3D11CreateDevice(nullptr,type,nullptr,
        D3D11_CREATE_DEVICE_BGRA_SUPPORT|D3D11_CREATE_DEVICE_SINGLETHREADED,nullptr,0,
        D3D11_SDK_VERSION,&d3,nullptr,nullptr);};
    software=GetEnvironmentVariableW(L"PIXELMUSIC_WARP",nullptr,0)!=0||FAILED(create(D3D_DRIVER_TYPE_HARDWARE));
    if(software)check(create(D3D_DRIVER_TYPE_WARP));
    if(d3->GetFeatureLevel()>=D3D_FEATURE_LEVEL_10_0)optics.init(d3.Get());
    ComPtr<IDXGIDevice> gi;check(d3.As(&gi));
    check(d2->CreateDevice(gi.Get(),&device));
    check(device->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE,&dc));
    device->SetMaximumTextureMemory(16*1024*1024);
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
void Canvas::recover(){
    if(occlusionCookie)factory->UnregisterOcclusionStatus(occlusionCookie);
    occlusionCookie=0;occluded=false;
    page={};prior={};pageX=pageY=0;
    images.clear();brand={};scene.Reset();gradients.clear();glows.clear();optics={};brush.Reset();target.Reset();
    dc.Reset();device.Reset();latency.reset();swap.Reset();factory.Reset();d3.Reset();
    width=height=0;initDevice();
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
void Canvas::begin(Color c,bool record){
    recording=record;
    if(record){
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
    dc->BeginDraw();dc->Clear(ColorF(c.r,c.g,c.b,1));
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
    // The focused card in Recents can fill most of a laptop screen. Match
    // the monitor scale, capped at just over 4 MiB per history entry.
    if(!prior.bitmap||prior.source.w<1||prior.source.h<1)return {};
    float scale=std::min({dpi/96.f,1280.f/prior.source.w,850.f/prior.source.h});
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
void Canvas::reveal(Rect r,float radius,Color background,float opacity){
    dc->SetTarget(target.Get());recording=false;
    dc->Clear(ColorF(background.r,background.g,background.b,1));
    if(opacity<=0)return;
    mask(r,radius);
    dc->DrawBitmap(scene.Get(),r.raw(),opacity,D2D1_INTERPOLATION_MODE_LINEAR);
    unmask();
}
HRESULT Canvas::end(){
    HRESULT hr=dc->EndDraw();
    if(SUCCEEDED(hr))hr=swap->Present(1,0);
    occluded=hr==DXGI_STATUS_OCCLUDED;
    return hr;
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
