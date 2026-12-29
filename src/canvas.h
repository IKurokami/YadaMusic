#pragma once
#include "platform.h"
#include "residency.h"
#include "lyric_fonts.h"
#include "karaoke.h"
#include "color.h"
#include "groups.h"
#include "shapes.h"
#include "motion.h"
#include "icons.h"
#include <d3d11.h>
#include <dxgi1_6.h>
#include <d2d1_3.h>
#include <dwrite_3.h>
#include <atomic>
#include <list>
#include <stop_token>
namespace pm {
struct Rect {
    float x{},y{},w{},h{};
    float r()const{return x+w;}
    float b()const{return y+h;}
    float cx()const{return x+w*.5f;}
    float cy()const{return y+h*.5f;}
    Rect inset(float d)const{return {x+d,y+d,w-2*d,h-2*d};}
    Rect move(float dx,float dy)const{return {x+dx,y+dy,w,h};}
    Rect center(float width,float height)const{return {cx()-width*.5f,cy()-height*.5f,width,height};}
    Rect intersect(Rect o)const{auto l=std::max(x,o.x),t=std::max(y,o.y);return {l,t,std::min(r(),o.r())-l,std::min(b(),o.b())-t};}
    bool has(float a,float v)const{return a>=x&&a<r()&&v>=y&&v<b();}
    D2D1_RECT_F raw()const{return {x,y,r(),b()};}
};
inline Rect mix(Rect a,Rect b,float t){
    return {std::lerp(a.x,b.x,t),std::lerp(a.y,b.y,t),std::lerp(a.w,b.w,t),std::lerp(a.h,b.h,t)};
}
enum Align {Left,Mid,Right};
inline constexpr int SerifFace=4,MonoFace=5;
struct Pixels { UINT width{},height{};std::vector<uint32_t> data;uint32_t seed{};float subjectY=-1; };
template<class T> class Cache {
    struct Item{size_t key;T value;size_t cost;};
    using Queue=std::list<Item>;
    Queue order;
    std::unordered_map<size_t,typename Queue::iterator> index;
    size_t limit,budget,used=0;
public:
    explicit Cache(size_t n,size_t maxCost=SIZE_MAX):limit(n),budget(maxCost){index.reserve(n);}
    T* find(size_t key) {
        auto i=index.find(key); if(i==index.end())return nullptr;
        order.splice(order.begin(),order,i->second);return std::addressof(i->second->value);
    }
    T& add(size_t key,T value,size_t cost=1) {
        if(auto v=find(key)){
            used-=order.front().cost;*v=std::move(value);order.front().cost=cost;
        }else{
            order.emplace_front(key,std::move(value),cost);index.emplace(key,order.begin());
        }
        used+=cost;
        while(order.size()>1&&(order.size()>limit||used>budget)){
            used-=order.back().cost;index.erase(order.back().key);order.pop_back();
        }
        return order.front().value;
    }
    template<class Match> void keepRecent(size_t count,Match match){
        for(auto it=order.begin();it!=order.end();){
            if(!match(it->key)){++it;continue;}
            if(count){--count;++it;continue;}
            used-=it->cost;
            index.erase(it->key);
            it=order.erase(it);
        }
    }
    size_t cost()const{return used;}
    size_t size()const{return order.size();}
    template<class Keep> void trim(size_t maxCount,size_t maxBytes,Keep keep){
        for(auto i=order.end();i!=order.begin()&&(order.size()>maxCount||used>maxBytes);){
            --i;
            if(keep(i->key,i->value))continue;
            used-=i->cost;index.erase(i->key);i=order.erase(i);
        }
    }
    void clear(){order.clear();index.clear();used=0;}
};
// Geometry only. Every contour uses the same clear panel optics and dimming.
struct GlassContour {
    Rect page{};
    float head{},tail{},weight{},phase{};
    float center{},span{},depth{};
    bool horizon{};
};
struct Lens {
    float radius=24, energy=0, phase=0, audio=0;
    float pointerX=-500, pointerY=-500;
    Rect joined{};
    float softness=0;
    enum class Material { Clear, Cover, Preview, Slider, Folder, Taskbar, Squeeze, FolderBackdrop, MusicDock } material=Material::Clear;
    float rimExtension=0;
    float opacity=1;
    float angle=0;
    // A player grouped beside or below a page softens the shared edge.
    float leftRadius=radius,topRadius=radius;
    GlassContour contour{};
};
struct GlassPipeline {
    ComPtr<ID3D11DeviceContext> gpu;
    ComPtr<ID3D11PixelShader> ps;
    ComPtr<ID3D11VertexShader> vs;
    ComPtr<ID3D11Buffer> constants;
    ComPtr<ID3D11SamplerState> linear;
    ComPtr<ID3D11Texture2D> copy,back,cache;
    ComPtr<ID3D11ShaderResourceView> input;
    ComPtr<ID3D11RenderTargetView> windowView,cacheView;
    UINT capacityX=0,capacityY=0;
    residency::Lifetime capture;
    bool usedThisFrame{},grown{};
    void clearCapture();
    void init(ID3D11Device*);
    void releaseTargets();
    bool filtered=false;
    void reserve(ID3D11Device*,UINT,UINT,bool frost=false);
};
class Starship;
class Dib;
class Canvas {
public:
    struct Prepared;
    using Hardware=std::shared_ptr<Prepared>;
private:
    GlassPipeline optics;
    struct {
        ComPtr<ID3D11VertexShader> vs;
        ComPtr<ID3D11PixelShader> ps;
        ComPtr<ID3D11Buffer> constants;
        ComPtr<ID3D11BlendState> blend;
        std::shared_ptr<Starship> ship;
        bool unavailable{};
    } dust;
    struct {
        ComPtr<ID3D11VertexShader> vs;
        ComPtr<ID3D11PixelShader> ps;
        ComPtr<ID3D11Buffer> uniforms;
        bool unavailable{};
    } onboarding;
    struct {
        ComPtr<ID3D11VertexShader> vs;
        ComPtr<ID3D11PixelShader> ps;
        ComPtr<ID3D11Buffer> constants;
        ComPtr<ID3D11BlendState> blend;
        bool unavailable{};
    } liquid;
    ComPtr<ID2D1StrokeStyle1> fixed;
    HWND window{};
    ComPtr<ID2D1HwndRenderTarget> compatible;
#if defined(YADA_BOOTSTRAP_EXPERIMENTS)
    std::shared_ptr<Dib> dib;
#else
    static constexpr Dib* dib=nullptr;
#endif
    ComPtr<ID3D11Device> d3;
    ComPtr<IDXGISwapChain2> swap;
    ComPtr<IDXGIFactory2> factory;
    ComPtr<ID2D1Factory1> d2;
    ComPtr<ID2D1Device> device;
    ComPtr<ID2D1DeviceContext> dc;
    ComPtr<ID2D1Bitmap1> target,scene;
public:
    struct Pane {
        ComPtr<ID2D1Bitmap1> bitmap;
        Rect source{};
        ComPtr<ID3D11ShaderResourceView> sample;
        Color base;
    };
    void aircraft(float cx,float cy,float scale,float turn,float bank,float time,float open,float phase,float alpha);
    struct Stardust {
        Rect view,orbit;
        float age,time,offset;
        float bodyY,scale,open,motion;
        Rect origin,previousOrigin;
        Color border;
        std::span<const Rect> before,after;
        float peek{},side{};
    };
    Color pageColor()const{return page.base;}
    bool stardust(const Stardust&,Pane& previous,groups::Corners);
    // Map the moving card into the section that terminates at the Island.
    struct PageFlight {
        Rect card,pill;
        Color ink;
        float phase,head,tail,weight,tear=0;
        float tension=0,wave=0,grip=0,pressure=0;
        bool horizon=false;
    };
    bool drawFlight(const PageFlight&);
    // An offscreen scene can be sampled by the glass shader too. Keep
    // its native target separate from the page history and player cache.
    struct Layer {
        ComPtr<ID2D1Bitmap1> bitmap;
        ComPtr<ID3D11Texture2D> texture;
        ComPtr<ID3D11RenderTargetView> view;
        ComPtr<ID3D11ShaderResourceView> sample;
    };
    enum class Reveal {Account,Material,Music};
    bool revealSetup(Layer& before,Layer& after,float progress,Reveal effect,bool toLight);
    void tilt(float angle,float x,float y);
private:
    void selectScene();
    void swapLayer(Layer&);
    Pane page,prior;
    ComPtr<ID2D1Bitmap1> recycledPreview;
    float pageX=0,pageY=0;
    float letterTime=1;
    bool recording=false;
    ComPtr<ID2D1SolidColorBrush> brush;
    ComPtr<ID2D1StrokeStyle> round;
    ComPtr<IDWriteFactory5> dw;
    ComPtr<IDWriteFontCollection1> fonts;
    ComPtr<IDWriteInlineObject> ellipsis;
    Str family=googleSansFamily;
    std::array<Str,lyricFontCount> lyricFamilies;
    std::array<ComPtr<IDWriteFontCollection1>,lyricFontCount> lyricCollections;
    std::array<bool,lyricFontCount> lyricChecked{};
    std::array<ComPtr<IDWriteFont>,lyricFontCount> lyricCoverage;
    // The layout and its metrics have identical keys and eviction lifetime.
    struct TextRun {
        ComPtr<IDWriteTextLayout> layout;
        float width{},height{};
        bool measured{};
        void measure(){
            if(measured)return;
            DWRITE_TEXT_METRICS m{};
            if(SUCCEEDED(layout->GetMetrics(&m))){
                width=m.widthIncludingTrailingWhitespace;height=m.height;measured=true;
            }
        }
    };
    Cache<TextRun> layouts{540};
    TextRun& textRun(View,float,float,float,int,Align,int,bool,float);
    Cache<ComPtr<IDWriteTextFormat>> formats{90};
    Cache<ComPtr<ID2D1Geometry>> paths{190};
    struct Cover {ComPtr<ID2D1Bitmap1> bitmap;int requested=0;float subjectY=-1;uint64_t seen{};};
    uint64_t imageFrame{};
    void uploadPixels(size_t,const Pixels&,int,Pixels* owned);
    void replayTransfers();
    // Allow two full 2048px sleeves during a track change plus thumbnails.
    Cache<Cover> images{168,residency::covers};
    // Separate from album art, including the four-entry player history.
    struct SpriteSheet { ComPtr<ID2D1Bitmap1> bitmap; Pixels pixels; };
    Cache<SpriteSheet> sprites{16,32*residency::MiB};
    struct VideoSurface {
        ComPtr<ID2D1Bitmap1> bitmap;
        UINT width{},height{};
        uint64_t serial{};
    } videoSurface;
    struct Upload {size_t key;Pixels pixels;int requested;};
    std::vector<Upload> transfer;
    bool temporary=false;
    Cache<ComPtr<ID2D1LinearGradientBrush>> gradients{24};
    Cache<ComPtr<ID2D1RadialGradientBrush>> glows{8};
    Handle latency;
    UINT width=0,height=0;
    DWORD occlusionCookie{};
    void initRenderer(bool quick);
    void initDevice(bool warp,Hardware ready={});
    void releaseDevice();
    float itemLight=0;
    Color itemColor(Color,bool glyph)const;
    ID2D1SolidColorBrush* pen(Color c,bool glyph=false);
    ID2D1Geometry* rounded(float w,float h,float radius);
    ID2D1Geometry* rounded(float w,float h,groups::Corners corners);
    ID2D1Geometry* outline(shape::Form,float,shape::Start);
    ID2D1Geometry* path(size_t key,const shape::Path&,const shape::Path* extra=nullptr);
public:
    static constexpr UINT occlusionMessage=WM_APP+50;
    float dpi=96;
    bool software=false,occluded=false;
    ID2D1DeviceContext* context()const{return dc.Get();}
    ID3D11Device* nativeDevice()const{return d3.Get();}
    // Borrow the existing render context and glass pipeline for another surface.
    struct Auxiliary {
        ComPtr<ID2D1Bitmap1> bitmap;
        ComPtr<ID3D11Texture2D> texture;
        ComPtr<ID3D11RenderTargetView> view;
        UINT width{},height{};
        float dpi{};
        void init(Canvas&,UINT,UINT,float);
        void exchange(Canvas&)noexcept;
    };
    bool hasLyricFont(int selection);
    int lyricFace(View text,View language,int selection,bool japanese);
    float w()const{return width*96.f/dpi;}
    float h()const{return height*96.f/dpi;}
    HANDLE waitable()const{return latency.h;}
    struct FontJob {
        ComPtr<IDWriteFactory5> factory;
        ComPtr<IDWriteFontCollection1> collection;
        Str face=googleSansFamily;
        int64_t started{},finished{};
        std::atomic<bool> ready{};
        void prepare();
    };
    void init(HWND,bool quick=false,FontJob* early=nullptr);
    bool starting()const{return temporary;}
    static Hardware prepareHardware(std::stop_token,const std::atomic<double>& idleAt);
    void keepSoftware();
    ~Canvas();
    void resize(UINT w,UINT h,float dpi);
    void begin(Color bg,bool record=false);
    void beginLayer(Layer&,Color background);
    void endLayer(Layer&);
    void drawLayer(const Layer&,Rect source,Rect dest,float alpha=1);
    void beginOverlay(Layer&,bool clear);
    // A piece always samples its original rectangle in the recorded scene.
    // Transform only its destination so image details travel with the face.
    struct SceneTile {
        Rect source,face;
        float angle,opacity,elevation;
    };
    void finishScene(Color background);
    void sceneTiles(std::span<const SceneTile> tiles,const Theme& theme);
    void replay(bool start);
    bool stored()const{return scene!=nullptr;}
    void clearScene(){if(!recording){scene.Reset();optics.cacheView.Reset();optics.cache.Reset();}}
    bool solidMaterials=false;
    bool bigSur=false;
    int glassDim=0;
    // Only the controls painted inside a lens opt in. Nested menus share
    // one exposure. A bitmap, a glass backdrop and a later page do not.
    class GlassItems {
        Canvas& target;
        float prior;
    public:
        explicit GlassItems(Canvas&,float amount=1);
        GlassItems(const GlassItems&)=delete;
        GlassItems& operator=(const GlassItems&)=delete;
        ~GlassItems(){target.itemLight=prior;}
    };
    void glass(Rect,Color tint,const Lens&);
    void squeezeIsland(Rect,float radius,float x,float y,float pressure,float core);
    void panelGlass(Rect,float radius,const Theme&,float x,float y,float opacity=1,Rect anchor={},float join=0,float angle=0,
                    const GlassContour& contour={});
    void previewGlass(Rect,float radius,const Theme&,float x,float y,float opacity=1);
    HRESULT end(double* presentStart=nullptr);
    void recover(Hardware ready={});
    void translate(float x,float y,float zoom=1);
    bool framebuffer()const{return dib!=nullptr;}
    void beginPage(Rect r,Color background);
    // A preview keeps only its transparent foreground between page turns.
    // endPage returns to the window just like a normal page render.
    bool beginPreviewPane(Pane&,Rect frame,Rect destination);
    void drawPreviewPane(const Pane&,Rect destination,float opacity=1);
    void endPage();
    void turnPage(){std::swap(page,prior);}
    void blendPrevious(float opacity);
    void swapPage(Pane& other){std::swap(page,other);}
    bool hasPage(Rect r)const{return page.bitmap&&page.source.w==r.w&&page.source.h==r.h;}
    bool hasPrevious()const{return prior.bitmap!=nullptr;}
    void drawPage(Rect r,bool previous=false,float alpha=1);
    void recyclePreview(ComPtr<ID2D1Bitmap1> bitmap){recycledPreview=std::move(bitmap);}
    ComPtr<ID2D1Bitmap1> previewPage();
    void drawPreview(Rect r,ID2D1Bitmap1* bitmap);
    void clip(Rect r);
    void unclip();
    void mask(Rect r,float radius,float alpha=1);
    void mask(Rect r,groups::Corners corners,float alpha=1);
    void fadeMask(Rect fade,bool horizontal=false);
    void unmask();
    void box(Rect r,float radius,Color color,float stroke=0);
    void box(Rect r,groups::Corners corners,Color color,float stroke=0);
    void circle(float x,float y,float radius,Color color);
    void gradient(Rect r,float radius,Color a,Color b,bool vertical=false);
    void gradient(Rect r,float radius,Color a,Color b,float endX,float endY);
    void glow(Rect r,Color color);
    void line(float x1,float y1,float x2,float y2,float thickness,Color color);
    float text(View text,Rect r,float size,Color color,int weight=500,Align align=Left,int symbol=0,bool wrap=false,float spacing=0);
    void revealPageText(float seconds){letterTime=seconds;}
    void caption(View,Rect,Color,float age,float exit);
    void sungText(View,Rect,float size,int weight,Color base,Color sung,double progress,bool wrap,Align align=Left,int face=0);
    void sungText(View,Rect,float size,int weight,Color base,Color sung,Karaoke timing,bool wrap,Align align=Left,int face=0);
    IDWriteTextLayout* typeset(View text,float wDip,float hDip,float size,int weight,Align align,int symbol=0,bool wrap=false,float spacing=0){
        return textRun(text,wDip,hDip,size,weight,align,symbol,wrap,spacing).layout.Get();
    }
    float wrappedHeight(View text,float wDip,float hDip,float size,int weight,Align align,int symbol,float spacing=0){
        auto& run=textRun(text,wDip,hDip,size,weight,align,symbol,true,spacing);
        run.measure();return run.height;
    }
    float edit(View,Rect,Color ink,Color selection,Color accent,size_t lo,size_t hi,size_t caret,bool composition,bool blink,float& offset);
    size_t hitText(View,Rect,float x,float offset);
    void icon(wchar_t code,Rect r,float size,Color c,bool filled=false);
    void rotatingIcon(wchar_t code,Rect r,float size,Color c,float angle,bool filled=false);
    void form(Rect r,Color c,shape::Form shape,float amount=1,float angle=0,shape::Start origin=shape::Start::Pill);
    void maskForm(Rect r,shape::Form shape,float amount=1,float angle=0,shape::Start origin=shape::Start::Pill);
    void blob(Rect r,std::span<const float> radii,Color fill,Color stroke={},float strokeWidth=0);
    void maskBlob(Rect r,std::span<const float> radii);
    void maskEdge(Rect,bool bottom=false);
    void maskFolder(Rect front,float taper);
    void arc(float cx,float cy,float radius,float start,float sweep,float stroke,Color ink,float wave=0,float phase=0);
    void quadratic(shape::P from,shape::P control,shape::P to,float stroke,Color ink);
    void curve(std::span<const shape::P>,float stroke,Color ink);
    void play(Rect r,float progress,Color c);
    void organic(Rect r,Color c,float progress=0,float angle=0);
    void wave(Rect r,float fraction,float amplitude,float phase,Color c,Color rest);
    void upload(size_t key,const Pixels& pixels,int requested=0){uploadPixels(key,pixels,requested,nullptr);}
    void upload(size_t key,Pixels&& pixels,int requested=0){uploadPixels(key,pixels,requested,&pixels);}
    void freeIdle(bool minimized,bool pressure,bool discardPage,size_t current,UINT retention,bool quiet);
    // The panel shares covers with the main window. When the main scene
    // stops advancing, count panel frames instead, never both surfaces.
    void advancePanelFrame(){++imageFrame;}
    bool crowded()const{return images.cost()>6*residency::MiB||layouts.size()>360;}
    bool needsTrim(){
        if(std::exchange(optics.usedThisFrame,false))return std::exchange(optics.grown,false);
        if(optics.capture.state!=residency::State::Active)return false;
        optics.capture.idle();return true;
    }
    void recordMemory(const char* phase,Hardware prepared={})const;
    int imageSize(size_t key){
        if(framebuffer())for(auto& item:transfer)if(item.key==key)return item.requested;
        auto p=images.find(key);return p?p->requested:0;
    }
    float subjectY(size_t key){auto p=images.find(key);return p?p->subjectY:-1.f;}
    float imageAspect(size_t key){
        auto p=images.find(key);if(!p||!p->bitmap)return 0;
        auto size=p->bitmap->GetPixelSize();return float(size.width)/std::max(1u,size.height);
    }
    bool image(size_t key,Rect r,float radius=0,float opacity=1,float focusY=.5f);
    void clearSprites(){sprites.clear();}
    bool hasSprite(size_t key){return sprites.find(key)!=nullptr;}
    void uploadSprite(size_t key,Pixels pixels);
    bool sprite(size_t key,Rect r,int cols,int rows,int index,float opacity);
    bool scrollImage(size_t key,Rect r,float radius,ComPtr<ID2D1BitmapBrush>& brush);
    void uploadVideo(UINT width,UINT height,const uint8_t* bgra,UINT stride,uint64_t serial);
    bool drawVideo(Rect r,float radius=0,float opacity=1);
    void clearVideo(){videoSurface={};}
    UINT videoWidth()const{return videoSurface.width;}
    UINT videoHeight()const{return videoSurface.height;}
    uint64_t videoSerial()const{return videoSurface.serial;}
    void logo(Rect r,float phase);
    void clearImages(){images.clear();transfer.clear();}
    void capture(const fs::path& file);
    void endVideoFrame(HANDLE output,ComPtr<ID3D11Texture2D>& staging);
};
}
