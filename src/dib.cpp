#include "dib.h"
#include <objidl.h>
#include <gdiplus.h>
#if defined(_M_X64)
#include <emmintrin.h>
#endif

namespace pm {
using D2D1::Matrix3x2F;
namespace gp=Gdiplus;
namespace {
// GDI+ rasterizes vectors into premultiplied system memory. DirectWrite
// still owns shaping, font selection, advances, line breaking and hit testing.
struct Outline final : ID2D1SimplifiedGeometrySink,IDWriteTextRenderer {
    gp::GraphicsPath path{gp::FillModeWinding};
    gp::PointF last{};
    float x{},y{};
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id,void** result) override {
        if(id==__uuidof(IUnknown)||id==__uuidof(ID2D1SimplifiedGeometrySink))
            *result=static_cast<ID2D1SimplifiedGeometrySink*>(this);
        else if(id==__uuidof(IDWriteTextRenderer)||id==__uuidof(IDWritePixelSnapping))
            *result=static_cast<IDWriteTextRenderer*>(this);
        else{*result=nullptr;return E_NOINTERFACE;}
        AddRef();return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override{return 1;}
    ULONG STDMETHODCALLTYPE Release() override{return 1;}
    void STDMETHODCALLTYPE SetFillMode(D2D1_FILL_MODE m) override{
        path.SetFillMode(m==D2D1_FILL_MODE_WINDING?gp::FillModeWinding:gp::FillModeAlternate);
    }
    void STDMETHODCALLTYPE SetSegmentFlags(D2D1_PATH_SEGMENT) override{}
    gp::PointF at(D2D1_POINT_2F a){return {a.x+x,a.y+y};}
    void STDMETHODCALLTYPE BeginFigure(D2D1_POINT_2F a,D2D1_FIGURE_BEGIN) override{path.StartFigure();last=at(a);}
    void STDMETHODCALLTYPE AddLines(const D2D1_POINT_2F* pts,UINT n) override{
        for(UINT i=0;i<n;++i){auto b=at(pts[i]);path.AddLine(last,b);last=b;}
    }
    void STDMETHODCALLTYPE AddBeziers(const D2D1_BEZIER_SEGMENT* b,UINT n) override{
        for(UINT i=0;i<n;++i){
            auto end=at(b[i].point3);
            path.AddBezier(last,at(b[i].point1),at(b[i].point2),end);last=end;
        }
    }
    void STDMETHODCALLTYPE EndFigure(D2D1_FIGURE_END e) override{if(e==D2D1_FIGURE_END_CLOSED)path.CloseFigure();}
    HRESULT STDMETHODCALLTYPE Close() override{return S_OK;}
    HRESULT STDMETHODCALLTYPE IsPixelSnappingDisabled(void*,BOOL* v) override{*v=TRUE;return S_OK;}
    HRESULT STDMETHODCALLTYPE GetCurrentTransform(void*,DWRITE_MATRIX* m) override{*m={1,0,0,1,0,0};return S_OK;}
    HRESULT STDMETHODCALLTYPE GetPixelsPerDip(void*,FLOAT* f) override{*f=1;return S_OK;}
    HRESULT STDMETHODCALLTYPE DrawGlyphRun(void*,FLOAT a,FLOAT b,DWRITE_MEASURING_MODE,const DWRITE_GLYPH_RUN* run,
                                         const DWRITE_GLYPH_RUN_DESCRIPTION*,IUnknown*) override{
        x=a;y=b;
        return run->fontFace->GetGlyphRunOutline(run->fontEmSize,run->glyphIndices,run->glyphAdvances,
            run->glyphOffsets,run->glyphCount,run->isSideways,run->bidiLevel&1,this);
    }
    HRESULT STDMETHODCALLTYPE DrawUnderline(void*,FLOAT,FLOAT,const DWRITE_UNDERLINE*,IUnknown*) override{return S_OK;}
    HRESULT STDMETHODCALLTYPE DrawStrikethrough(void*,FLOAT,FLOAT,const DWRITE_STRIKETHROUGH*,IUnknown*) override{return S_OK;}
    HRESULT STDMETHODCALLTYPE DrawInlineObject(void* ctx,FLOAT a,FLOAT b,IDWriteInlineObject* o,BOOL sideways,
                                              BOOL rtl,IUnknown* fx) override{return o->Draw(ctx,this,a,b,sideways,rtl,fx);}
};
struct GdiSession {
    ULONG_PTR id{};
    GdiSession(){
        gp::GdiplusStartupInput input;
        if(gp::GdiplusStartup(&id,&input,nullptr)!=gp::Ok)throw std::runtime_error("GDI+ unavailable");
    }
    ~GdiSession(){gp::GdiplusShutdown(id);}
};
struct Buffer {
    HDC memory{};
    uint32_t* pixels{};
    size_t count{};
    HBITMAP bitmap{};
    HGDIOBJ old{};
    std::unique_ptr<gp::Bitmap> image;
    std::unique_ptr<gp::Graphics> graphics;
    ~Buffer(){release();}
    void release(){
        graphics.reset();image.reset();
        if(old&&old!=HGDI_ERROR)SelectObject(memory,old);
        if(bitmap)DeleteObject(bitmap);
        if(memory)DeleteDC(memory);
    }
    Buffer(UINT w,UINT h,float scale){
        // A partially constructed buffer has no destructor.
        try{allocate(w,h,scale);}
        catch(...){release();throw;}
    }
    void allocate(UINT w,UINT h,float scale){
        memory=CreateCompatibleDC(nullptr);
        if(!memory)throw std::runtime_error("DIB device context unavailable");
        BITMAPINFO info{};
        info.bmiHeader={sizeof(BITMAPINFOHEADER),LONG(w),-LONG(h),1,32,BI_RGB};
        void* bits{};
        bitmap=CreateDIBSection(memory,&info,DIB_RGB_COLORS,&bits,nullptr,0);
        if(!bitmap||!bits)throw std::runtime_error("DIB allocation failed");
        pixels=static_cast<uint32_t*>(bits);count=size_t(w)*h;
        old=SelectObject(memory,bitmap);
        if(!old||old==HGDI_ERROR)throw std::runtime_error("DIB selection failed");
        image=std::make_unique<gp::Bitmap>(w,h,w*4,PixelFormat32bppPARGB,static_cast<BYTE*>(bits));
        if(image->GetLastStatus()!=gp::Ok)throw std::runtime_error("DIB image unavailable");
        graphics=std::make_unique<gp::Graphics>(image.get());
        if(graphics->GetLastStatus()!=gp::Ok)throw std::runtime_error("DIB drawing unavailable");
        graphics->SetPageUnit(gp::UnitPixel);
        graphics->SetSmoothingMode(gp::SmoothingModeAntiAlias);
        graphics->ScaleTransform(scale,scale);
    }
    // Opaque page and window clears need no alpha conversion or readback.
    // The preceding EndPage/Present already flushed the GDI+ batch.
    void fill(uint32_t argb){
        size_t i=0;
#if defined(_M_X64)
        const auto four=_mm_set1_epi32(int(argb));
        for(;i+4<=count;i+=4)_mm_storeu_si128(reinterpret_cast<__m128i*>(pixels+i),four);
#endif
        std::fill(pixels+i,pixels+count,argb);
    }
};
gp::Color color(Color c,float opacity=1){
    auto byte=[](float f){return BYTE(std::clamp(f,0.f,1.f)*255+.5f);};
    return {byte(c.a*opacity),byte(c.r),byte(c.g),byte(c.b)};
}
gp::Matrix matrix(D2D1_MATRIX_3X2_F m){return {m._11,m._12,m._21,m._22,m._31,m._32};}
}
struct Dib::Data {
    GdiSession token;
    std::unique_ptr<Buffer> frame,pane;
    gp::Graphics* g{};
    Rect source{};
    float scale=1,opacity=1;
    std::vector<std::pair<gp::GraphicsState,float>> stack;
    struct Cached {ComPtr<IUnknown> object;std::unique_ptr<Outline> shape;};
    Cache<Cached> shapes{256};
    template<class T> gp::GraphicsPath* shape(T* o){
        auto key=reinterpret_cast<size_t>(o);
        if(auto item=shapes.find(key))return &item->shape->path;
        auto outline=std::make_unique<Outline>();
        if constexpr(std::is_same_v<T,IDWriteTextLayout>)check(o->Draw(nullptr,outline.get(),0,0));
        else check(o->Simplify(D2D1_GEOMETRY_SIMPLIFICATION_OPTION_CUBICS_AND_LINES,nullptr,.02f,outline.get()));
        return &shapes.add(key,Cached{o,std::move(outline)}).shape->path;
    }
    void paint(gp::GraphicsPath* path,D2D1_MATRIX_3X2_F m,Color c,float stroke){
        auto state=g->Save();
        auto tr=matrix(m);g->MultiplyTransform(&tr);
        if(stroke>0){
            gp::Pen pen(color(c,opacity),stroke);
            pen.SetLineCap(gp::LineCapRound,gp::LineCapRound,gp::DashCapRound);
            g->DrawPath(&pen,path);
        }else{
            gp::SolidBrush ink(color(c,opacity));g->FillPath(&ink,path);
        }
        g->Restore(state);
    }
};
Dib::Dib():p(std::make_unique<Data>()){}
Dib::~Dib()=default;
void Dib::resize(UINT w,UINT h,float dpi){
    p->scale=dpi/96;
    p->frame=std::make_unique<Buffer>(w,h,p->scale);
    p->pane.reset();p->g=p->frame->graphics.get();
}
HRESULT Dib::present(HWND hwnd){
    p->g->Flush(gp::FlushIntentionSync);
    auto dc=GetDC(hwnd);
    if(!dc)return E_FAIL;
    auto& b=*p->frame;
    auto ok=BitBlt(dc,0,0,b.image->GetWidth(),b.image->GetHeight(),b.memory,0,0,SRCCOPY);
    GdiFlush();ReleaseDC(hwnd,dc);
    return ok?S_OK:E_FAIL;
}
void Dib::clear(Color c){
    if(c.a<1){p->g->Clear(color(c));return;}
    auto& buffer=p->g==p->frame->graphics.get()?p->frame:p->pane;
    buffer->fill(color(c).GetValue());
}
void Dib::transform(D2D1_MATRIX_3X2_F m){
    auto tr=matrix(m*Matrix3x2F::Scale(p->scale,p->scale));p->g->SetTransform(&tr);
}
void Dib::push(ID2D1Geometry* geo,D2D1_MATRIX_3X2_F m,float a){
    p->stack.emplace_back(p->g->Save(),p->opacity);
    if(geo){
        auto tr=matrix(m);
        auto path=std::unique_ptr<gp::GraphicsPath>(p->shape(geo)->Clone());
        path->Transform(&tr);
        p->g->SetClip(path.get(),gp::CombineModeIntersect);
    }
    p->opacity*=a;
}
void Dib::clip(Rect r){
    p->stack.emplace_back(p->g->Save(),p->opacity);
    p->g->SetClip(gp::RectF(r.x,r.y,r.w,r.h),gp::CombineModeIntersect);
}
void Dib::pop(){
    auto [state,a]=p->stack.back();p->stack.pop_back();p->g->Restore(state);p->opacity=a;
}
void Dib::path(ID2D1Geometry* geo,D2D1_MATRIX_3X2_F m,Color c,float stroke){p->paint(p->shape(geo),m,c,stroke);}
void Dib::line(float x,float y,float a,float b,float width,Color c){
    gp::Pen pen(color(c,p->opacity),width);pen.SetLineCap(gp::LineCapRound,gp::LineCapRound,gp::DashCapRound);
    p->g->DrawLine(&pen,x,y,a,b);
}
void Dib::gradient(ID2D1Geometry* geo,D2D1_MATRIX_3X2_F m,D2D1_POINT_2F a,D2D1_POINT_2F b,
                   std::span<const D2D1_GRADIENT_STOP> stops){
    std::vector<gp::Color> colors;std::vector<float> times;
    for(auto& s:stops){
        auto c=s.color;colors.push_back(color({c.r,c.g,c.b,c.a},p->opacity));times.push_back(s.position);
    }
    gp::LinearGradientBrush brush(gp::PointF(a.x,a.y),gp::PointF(b.x,b.y),colors.front(),colors.back());
    brush.SetInterpolationColors(colors.data(),times.data(),int(times.size()));
    auto state=p->g->Save();
    auto tr=matrix(m);p->g->MultiplyTransform(&tr);p->g->FillPath(&brush,p->shape(geo));p->g->Restore(state);
}
void Dib::glyphs(IDWriteTextLayout* layout,float x,float y,Color c,float degrees){
    auto offset=Matrix3x2F::Translation(x,y);
    auto rotation=Matrix3x2F::Rotation(degrees,{x+layout->GetMaxWidth()*.5f,y+layout->GetMaxHeight()*.5f});
    p->paint(p->shape(layout),offset*rotation,c,0);
}
void Dib::image(const Pixels& pix,Rect r,Rect src,float a){
    gp::Bitmap img(pix.width,pix.height,pix.width*4,PixelFormat32bppPARGB,(BYTE*)pix.data.data());
    gp::ColorMatrix m={};for(int i=0;i<5;++i)m.m[i][i]=1;m.m[3][3]=a*p->opacity;
    gp::ImageAttributes attr;attr.SetColorMatrix(&m);
    p->g->DrawImage(&img,gp::RectF(r.x,r.y,r.w,r.h),src.x,src.y,src.w,src.h,gp::UnitPixel,&attr);
}
void Dib::beginPage(Rect r,Color c){
    if(!p->pane)p->pane=std::make_unique<Buffer>(p->frame->image->GetWidth(),p->frame->image->GetHeight(),p->scale);
    p->source=r;p->g=p->pane->graphics.get();clear(c);
}
void Dib::endPage(){p->g->Flush(gp::FlushIntentionSync);p->g=p->frame->graphics.get();}
void Dib::page(Rect r,float a){
    if(!p->pane||a<=0)return;
    auto s=p->source;
    gp::ColorMatrix m={};
    for(int i=0;i<5;++i)m.m[i][i]=1;
    m.m[3][3]=a*p->opacity;
    gp::ImageAttributes attr;
    if(m.m[3][3]<1)attr.SetColorMatrix(&m);
    p->g->DrawImage(p->pane->image.get(),gp::RectF(r.x,r.y,r.w,r.h),s.x*p->scale,s.y*p->scale,
        s.w*p->scale,s.h*p->scale,gp::UnitPixel,m.m[3][3]<1?&attr:nullptr);
}
}
