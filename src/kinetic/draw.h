// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "kinetic/values.h"
#include "kinetic/renderer.h"
#include <deque>
#include <numbers>

namespace pm::kinetic::expr {
using Matrix=D2D1::Matrix3x2F;
using Point=D2D1_POINT_2F;
using Geometry=ComPtr<ID2D1Geometry>;
using Brush=ComPtr<ID2D1Brush>;
constexpr float degrees=180.f/std::numbers::pi_v<float>;
inline float num(V v,float value=0){
    auto n=v.number();
    return std::isfinite(n)?float(std::clamp(n,-1.e6,1.e6)):value;
}
inline float unit(float a){return std::clamp(a,0.f,1.f);}
inline float value(V v,Key k,float d=0){return num(v[k],d);}
inline D2D1_COLOR_F ink(Color c){return {c.r,c.g,c.b,c.a};}
Color parse(V v);
V colorValue(Color);
V randomStream(uint32_t seed);

struct Target {
    ComPtr<ID2D1DeviceContext> dc;
    ComPtr<ID2D1DeviceContext6> blending;
    ComPtr<ID2D1Bitmap1> bitmap;
    ComPtr<ID2D1SolidColorBrush> pen;
    D2D1_SIZE_U extent{};
    bool drawing=false;
    UINT clips=0;
    void init(ID2D1Device*,UINT w,UINT h);
    void begin();
    void unwind(UINT depth);
    HRESULT end();
    ~Target(){end();}
};
struct Outline {
    Geometry geometry;
    float advance{};
    Geometry cluster;
    unsigned first{},length=1;
};
// DirectWrite paths use an em of 100 drawing units. The native recipes
// receive coordinates in ems and animate each connected contour separately.
struct Piece {
    Geometry shape;
    Point center;
    float w,h,area;
    unsigned id;
};
struct PieceSet {
    Geometry source;
    std::vector<Piece> parts,shattered;
    uint32_t seed{};
};
struct GlyphFill {
    Geometry source;
    ComPtr<ID2D1GeometryRealization> realization;
};
struct Resources {
    ComPtr<ID2D1Device> device;
    ComPtr<ID2D1Factory> factory;
    ComPtr<ID2D1DeviceContext> recorder;
    std::deque<Target> targets;
    Cache<Outline> glyphs{720};
    Cache<GlyphFill> fills{480};
    Cache<ComPtr<ID2D1Bitmap1>> plates{6,6*1024*1024};
    Cache<PieceSet> components{208};
    Cache<ComPtr<ID2D1StrokeStyle>> strokes{56};
    Cache<std::vector<uint8_t>> masks{12,4*1024*1024};
    explicit Resources(ID2D1DeviceContext* dc){
        dc->GetDevice(&device);
        dc->GetFactory(&factory);
    }
    ID2D1StrokeStyle* style(V context,float width);
    std::span<const Piece> pieces(const Geometry& path,V root,uint32_t shatterSeed);
};
struct Path {
    enum Kind { Move,Line,Cubic,Quadratic,Close };
    struct Command {Kind kind; Point p{},a{},b{};Matrix space=Matrix::Identity();};
    std::vector<Command> commands;
    Point current{};
    Matrix space=Matrix::Identity();
    void add(Command cmd);
    void arc(Point center,float rx,float ry,float angle,float a0,float a1,bool ccw);
    void arcTo(Point mid,Point end,float r);
    void apply(Text op,Arguments args);
    Geometry build(ID2D1Factory*,bool evenOdd=false,Matrix local=Matrix::Identity())const;
};
struct Painter;
struct Surface {
    Painter& painter;
    V bitmap,ctx;
    ComPtr<ID2D1Bitmap1> plate;
    Target* layer{};
    Matrix transform=Matrix::Identity();
    struct Saved {V object;Matrix matrix;UINT clips;};
    std::vector<Saved> stack;
    Path path;
    float opacity=1;
    size_t maskKey{};
    // For transparent post effects, track copies of the real lyric
    // separately from opaque scratch canvases and full-frame fills.
    Surface *matte{},*foreground{};
    V backdrop;
    bool erased{},hasLetters{},hasShapes{};
    explicit Surface(Painter&);
    void resize();
    ID2D1DeviceContext* device();
    void set(Matrix m);
    void apply(Matrix m){set(m*transform);}
    void save();
    void restore();
    void clip(ID2D1Geometry* g);
    void clip(Rect r);
    void clear(Rect r);
    void drawImage(Arguments);
    V pixels(Arguments,bool read);
    void upload(V source);
    void blit(ID2D1Bitmap1*,Rect source,Rect dest,float alpha);
    void shape(ID2D1Geometry*,bool line);
    void glyph(ID2D1Geometry*,V style,float amount);
    Brush brush(V style,float alpha);
    V invoke(Key,Arguments);
    float alpha()const{return unit(value(ctx,L"globalAlpha"_k,1)*opacity);}
    HRESULT end(){return layer?layer->end():S_OK;}
};
struct Painter {
    Canvas& canvas;
    Resources& resources;
    const Frame* line{};
    int lineFace{};
    void setLine(const Frame& frame){
        line=&frame;
        lineFace=canvas.lyricFace(frame.text,frame.language,frame.font,frame.japanese);
    }
    bool lyricsOnly{};
    Surface* lettering{};
    struct LetterShadow {
        Color color{};
        float softness=0,x=0,y=0;
    } shadow;
    V root;
    Report report{};
    std::deque<Surface> surfaces;
    std::deque<Path> paths;
    unsigned allocated{};
    UINT width{},height{};
    size_t pixels{};
    size_t lyricCursor{};
    Painter(Canvas& c,Resources& r,V rt):canvas(c),resources(r),root(rt){}
    ~Painter();
    Surface& newSurface(UINT w,UINT h);
    Target& acquire(UINT w,UINT h);
    Outline outline(View text,V font,int pos=-1);
    V drawItem(V env,V item);
    void text(Surface&,Text op,Arguments);
    void bind();
    Surface& render(const Frame&);
    Surface& compose(Surface&,const Frame&);
    void count(){
        if(++report.commands>24000)throw std::length_error("Lyric drawing limit");
    }
};
inline thread_local Painter* current{};
inline Surface* surfaceOf(V obj){
    return obj.kind==V::Native&&obj[L"surface"_k]?static_cast<Surface*>(obj.data->pointer):nullptr;
}
inline Key registry(Group g){
    constexpr Key keys[]{L"LAYOUTS"_k,L"ENTER"_k,L"HOLD"_k,L"EXIT"_k,L"DECOR"_k,
        L"TREAT"_k,L"BG"_k,L"CAMERA"_k,L"FXE"_k,L"TRANS"_k};
    return keys[g];
}
}
