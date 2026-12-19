// SPDX-License-Identifier: GPL-3.0-only
#include "kinetic/draw.h"
#include <d2d1effects.h>
#include <d2d1effects_2.h>

namespace pm::kinetic::expr {
V matrixValue(Matrix);
namespace {
Matrix readMatrix(Arguments a){
    if(a.size()==1){
        auto m=a[0];
        return Matrix(value(m,L"a"_k,1),value(m,L"b"_k),value(m,L"c"_k),
            value(m,L"d"_k,1),value(m,L"e"_k),value(m,L"f"_k));
    }
    return Matrix(num(a[0],1),num(a[1]),num(a[2]),num(a[3],1),num(a[4]),num(a[5]));
}
Rect rect(Arguments a,int first=0){
    auto x=num(a[first]),y=num(a[first+1]),w=num(a[first+2]),h=num(a[first+3]);
    if(w<0){x+=w;w=-w;}
    if(h<0){y+=h;h=-h;}
    return {x,y,w,h};
}
V gradient(V kind,Arguments args){
    V stops=list();
    auto add=formula([stops](Arguments a)->V{stops.push(list({a[0],a[1]}));return {};});
    return record({{L"type"_k,kind},{L"points"_k,argsList(args,0)},{L"stops"_k,stops},{L"addColorStop"_k,add}});
}
V invoke(V self,Key k,Arguments a){
    return static_cast<Surface*>(self.data->pointer)->invoke(k,a);
}
D2D1_PRIMITIVE_BLEND blendMode(V ctx){
    auto mode=ctx[L"globalCompositeOperation"_k].label();
    if(mode==L"copy")return D2D1_PRIMITIVE_BLEND_COPY;
    if(mode==L"lighter"||mode==L"plus-lighter")return D2D1_PRIMITIVE_BLEND_ADD;
    return D2D1_PRIMITIVE_BLEND_SOURCE_OVER;
}
D2D1_BLEND_MODE blendFunction(Text mode){
    if(mode==L"screen")return D2D1_BLEND_MODE_SCREEN;
    if(mode==L"multiply")return D2D1_BLEND_MODE_MULTIPLY;
    if(mode==L"lighten")return D2D1_BLEND_MODE_LIGHTEN;
    if(mode==L"darken")return D2D1_BLEND_MODE_DARKEN;
    if(mode==L"difference")return D2D1_BLEND_MODE_DIFFERENCE;
    if(mode==L"color-burn")return D2D1_BLEND_MODE_COLOR_BURN;
    if(mode==L"color-dodge")return D2D1_BLEND_MODE_COLOR_DODGE;
    if(mode==L"saturation")return D2D1_BLEND_MODE_SATURATION;
    if(mode==L"overlay")return D2D1_BLEND_MODE_OVERLAY;
    return D2D1_BLEND_MODE_FORCE_DWORD;
}
D2D1_COMPOSITE_MODE porterDuff(Text mode){
    if(mode==L"destination-in")return D2D1_COMPOSITE_MODE_DESTINATION_IN;
    if(mode==L"destination-out")return D2D1_COMPOSITE_MODE_DESTINATION_OUT;
    if(mode==L"source-in")return D2D1_COMPOSITE_MODE_SOURCE_IN;
    if(mode==L"source-atop")return D2D1_COMPOSITE_MODE_SOURCE_ATOP;
    if(mode==L"destination-over")return D2D1_COMPOSITE_MODE_DESTINATION_OVER;
    if(mode==L"copy")return D2D1_COMPOSITE_MODE_SOURCE_COPY;
    return D2D1_COMPOSITE_MODE_SOURCE_OVER;
}
// BlendImage accepts images and command lists. Record only primitives that
// actually require a blend function, mask or shadow, preserving the common
// fast path of directly filling the glyph geometry on the current target.
template<class Draw> void primitive(Surface& surface,Draw draw){
    auto dc=surface.device();
    auto ctx=surface.ctx;
    auto mode=ctx[L"globalCompositeOperation"_k].label();
    auto blur=value(ctx,L"shadowBlur"_k);
    if((mode==L"source-over"||mode.empty())&&blur<=0){draw(dc);return;}
    auto blend=blendFunction(mode);
    auto composite=porterDuff(mode);
    auto& enhanced=surface.layer->blending;
    bool needsBlend=enhanced&&blend!=D2D1_BLEND_MODE_FORCE_DWORD;
    if(!needsBlend&&blur<=0&&(composite==D2D1_COMPOSITE_MODE_SOURCE_OVER||
       composite==D2D1_COMPOSITE_MODE_SOURCE_COPY)){
        if(mode==L"screen")dc->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_ADD);
        draw(dc);return;
    }
    auto& resources=surface.painter.resources;
    auto& recorder=resources.recorder;
    if(!recorder)check(resources.device->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE,&recorder));
    ComPtr<ID2D1CommandList> commands;
    check(recorder->CreateCommandList(&commands));
    recorder->SetTarget(commands.Get());
    recorder->BeginDraw();
    draw(recorder.Get());
    auto hr=recorder->EndDraw();recorder->SetTarget(nullptr);
    check(hr);check(commands->Close());
    if(blur>0&&ctx[L"shadowColor"_k]){
        auto c=parse(ctx[L"shadowColor"_k]);
        ComPtr<ID2D1Effect> shadow;
        check(dc->CreateEffect(CLSID_D2D1Shadow,&shadow));shadow->SetInput(0,commands.Get());
        auto m=surface.transform;
        float scale=std::max(.01f,std::sqrt(std::abs(m._11*m._22-m._12*m._21)));
        check(shadow->SetValue(D2D1_SHADOW_PROP_BLUR_STANDARD_DEVIATION,std::min(80.f,blur/(2*scale))));
        check(shadow->SetValue(D2D1_SHADOW_PROP_COLOR,D2D1_VECTOR_4F{c.r,c.g,c.b,c.a}));
        dc->DrawImage(shadow.Get());
    }
    if(needsBlend)enhanced->BlendImage(commands.Get(),blend);
    else dc->DrawImage(commands.Get(),nullptr,nullptr,D2D1_INTERPOLATION_MODE_LINEAR,composite);
}
}
void Target::init(ID2D1Device* dev,UINT w,UINT h){
    if(!dc){
        check(dev->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE,&dc));
        dc.As(&blending);
        dc->SetDpi(96,96);
        dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        check(dc->CreateSolidColorBrush(D2D1::ColorF(0u),&pen));
    }
    if(!bitmap||extent.width!=w||extent.height!=h){
        dc->SetTarget(nullptr);bitmap.Reset();
        auto props=D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED));
        check(dc->CreateBitmap({w,h},nullptr,0,&props,&bitmap));
        extent={w,h};dc->SetTarget(bitmap.Get());
    }
    begin();dc->SetTransform(Matrix::Identity());dc->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_SOURCE_OVER);
    dc->Clear({0,0,0,0});
}
void Target::begin(){
    if(!drawing){dc->BeginDraw();drawing=true;}
}
void Target::unwind(UINT depth){
    while(clips>depth){dc->PopLayer();--clips;}
}
HRESULT Target::end(){
    if(!drawing)return S_OK;
    unwind(0);drawing=false;
    return dc->EndDraw();
}
Painter::~Painter(){
    for(auto& s:surfaces)s.end();
}
Target& Painter::acquire(UINT w,UINT h){
    pixels+=size_t(w)*h;
    if(allocated>=48||pixels>20*1024*1024)throw std::length_error("Lyric texture budget");
    if(allocated==resources.targets.size())resources.targets.emplace_back();
    auto& t=resources.targets[allocated++];
    t.init(resources.device.Get(),w,h);
    return t;
}
Surface& Painter::newSurface(UINT w,UINT h){
    if(surfaces.size()>60)throw std::length_error("Lyric surface limit");
    auto& s=surfaces.emplace_back(*this);
    s.bitmap.at(L"width"_k)=w;s.bitmap.at(L"height"_k)=h;
    return s;
}
V makeCanvas(){
    return current?current->newSurface(1,1).bitmap:V{};
}
Surface::Surface(Painter& owner):painter(owner){
    bitmap=record({{L"surface"_k,true}});
    ctx=record({{L"surface"_k,true},{L"canvas"_k,bitmap},{L"globalAlpha"_k,1},{L"lineWidth"_k,1},
        {L"fillStyle"_k,L"#000"_v},{L"strokeStyle"_k,L"#000"_v},{L"globalCompositeOperation"_k,L"source-over"_v},
        {L"imageSmoothingEnabled"_k,true},{L"filter"_k,L"none"_v}});
    bitmap.kind=ctx.kind=V::Native;
    // Recipes can check these optional capabilities before invoking them.
    for(auto m:{L"roundRect"_k,L"createConicGradient"_k,L"measureText"_k})ctx.at(m)=true;
    ctx.data->pointer=bitmap.data->pointer=this;
    ctx.data->method=bitmap.data->method=expr::invoke;
}
void Surface::resize(){
    auto w=UINT(std::clamp(bitmap[L"width"_k].integer(),1,4096));
    auto h=UINT(std::clamp(bitmap[L"height"_k].integer(),1,4096));
    if(!layer)layer=&painter.acquire(w,h);
    else if(layer->extent.width!=w||layer->extent.height!=h){
        check(layer->end());
        layer=&painter.acquire(w,h);
        stack.clear();transform=Matrix::Identity();
    }
}
ID2D1DeviceContext* Surface::device(){
    resize();layer->begin();
    auto dc=layer->dc.Get();dc->SetPrimitiveBlend(blendMode(ctx));return dc;
}
void Surface::set(Matrix m){
    for(float f:{m._11,m._12,m._21,m._22,m._31,m._32})if(!std::isfinite(f)||std::abs(f)>1.e8f)return;
    transform=m;device()->SetTransform(m);
}
void Surface::save(){
    if(stack.size()>=128)throw std::length_error("Lyric drawing depth");
    auto state=record();
    auto& d=*ctx.data;
    if(d.length){
        auto p=static_cast<Entry*>(pool->reserve(d.length*sizeof(Entry)));
        std::copy_n(d.fields,d.length,p);
        state.data->fields=p;state.data->space=state.data->length=d.length;
    }
    stack.push_back({state,transform,layer?layer->clips:0});
}
void Surface::restore(){
    if(stack.empty())return;
    auto& prev=stack.back();
    if(layer)layer->unwind(prev.clips);
    auto& d=*ctx.data;
    d.fields=prev.object.data->fields;
    d.space=d.length=prev.object.data->length;
    set(prev.matrix);
    stack.pop_back();
}
void Surface::clip(ID2D1Geometry* g){
    auto dc=device();
    if(layer->clips>=85)throw std::length_error("Lyric clipping depth");
    dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(),g),nullptr);
    ++layer->clips;
}
void Surface::clip(Rect r){
    ComPtr<ID2D1RectangleGeometry> mask;
    check(painter.resources.factory->CreateRectangleGeometry(r.raw(),&mask));
    clip(mask.Get());
}
void Surface::clear(Rect r){
    auto dc=device();
    dc->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_COPY);
    layer->pen->SetColor({0,0,0,0});
    dc->FillRectangle(r.raw(),layer->pen.Get());
}
void Surface::glyph(ID2D1Geometry* g,V style,float amount){
    if(amount<=.001f)return;
    // Japanese reading marks, soft shadows and extrusion can redraw the
    // same contours many times per glyph. Tessellate each outline only once.
    device();
    auto& enhanced=layer->blending;
    if(!enhanced||ctx[L"globalCompositeOperation"_k]!=L"source-over"_v||value(ctx,L"shadowBlur"_k)>0){
        shape(g,false);
        return;
    }
    auto& cache=painter.resources.fills;
    auto key=reinterpret_cast<size_t>(g);
    auto* entry=cache.find(key);
    if(!entry){
        GlyphFill fill{g};
        if(FAILED(enhanced->CreateFilledGeometryRealization(g,.04f,&fill.realization))){
            shape(g,false);return;
        }
        entry=&cache.add(key,std::move(fill));
    }
    auto pen=brush(style,unit(amount));
    enhanced->DrawGeometryRealization(entry->realization.Get(),pen.Get());
    painter.count();
}
void Surface::shape(ID2D1Geometry* g,bool stroke){
    if(alpha()<=.001f)return;
    float w=std::clamp(value(ctx,L"lineWidth"_k,1),.001f,5000.f);
    auto pen=brush(ctx[stroke?L"strokeStyle"_k:L"fillStyle"_k],alpha());
    auto style=stroke?painter.resources.style(ctx,w):nullptr;
    primitive(*this,[&](auto dc){
        if(stroke)dc->DrawGeometry(g,pen.Get(),w,style);
        else dc->FillGeometry(g,pen.Get());
    });
    painter.count();
}
void Surface::blit(ID2D1Bitmap1* image,Rect src,Rect dst,float a){
    if(dst.w<=0||dst.h<=0||src.w<=0||src.h<=0||a<=0)return;
    auto dc=device();
    auto mode=ctx[L"globalCompositeOperation"_k].label();
    auto filter=ctx[L"filter"_k].label();
    auto interpolation=ctx[L"imageSmoothingEnabled"_k]?D2D1_INTERPOLATION_MODE_LINEAR:D2D1_INTERPOLATION_MODE_NEAREST_NEIGHBOR;
    auto composite=porterDuff(mode);
    auto blend=blendFunction(mode);
    bool needsBlend=layer->blending&&blend!=D2D1_BLEND_MODE_FORCE_DWORD;
    if(!needsBlend&&composite==D2D1_COMPOSITE_MODE_SOURCE_OVER&&(filter.empty()||filter==L"none")){
        if(mode==L"screen")dc->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_ADD);
        auto source=src.raw(),target=dst.raw();
        dc->DrawBitmap(image,&target,unit(a),interpolation,&source,nullptr);
    }else{
        ComPtr<ID2D1Image> input=image;
        auto createFilter=[&](REFCLSID id){
            ComPtr<ID2D1Effect> fx;check(dc->CreateEffect(id,&fx));fx->SetInput(0,input.Get());
            input.Reset();fx->GetOutput(&input);return fx;
        };
        auto param=[filter](Text key){
            auto pos=filter.find(key);
            if(pos==Text::npos)return 0.f;
            auto result=std::wcstof(Str(filter.substr(pos+key.size(),36)).c_str(),nullptr);
            return std::isfinite(result)?result:0.f;
        };
        if(filter.contains(L"blur(")){
            auto blur=param(L"blur(");
            auto fx=createFilter(CLSID_D2D1GaussianBlur);
            fx->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION,std::clamp(blur,0.f,42.f));
        }
        if(filter.contains(L"hue-rotate(")){
            auto fx=createFilter(CLSID_D2D1HueRotation);
            check(fx->SetValue(D2D1_HUEROTATION_PROP_ANGLE,std::fmod(param(L"hue-rotate("),360.f)));
        }
        if(filter.contains(L"contrast(")||filter.contains(L"saturate(")){
            auto c=filter.contains(L"contrast(")?std::max(0.f,param(L"contrast(")):1.f;
            auto s=filter.contains(L"saturate(")?std::max(0.f,param(L"saturate(")):1.f;
            float r=.213f*c*(1-s),g=.715f*c*(1-s),b=.072f*c*(1-s),d=c*s,lift=(1-c)*.5f;
            auto fx=createFilter(CLSID_D2D1ColorMatrix);
            D2D1_MATRIX_5X4_F m{r+d,r,r,0,g,g+d,g,0,b,b,b+d,0,0,0,0,1,lift,lift,lift,0};
            check(fx->SetValue(D2D1_COLORMATRIX_PROP_COLOR_MATRIX,m));
            check(fx->SetValue(D2D1_COLORMATRIX_PROP_CLAMP_OUTPUT,TRUE));
        }
        if(filter.contains(L"invert"))createFilter(CLSID_D2D1Invert);
        if(filter.contains(L"grayscale"))createFilter(CLSID_D2D1Grayscale);
        if(a<.999f){auto fx=createFilter(CLSID_D2D1Opacity);fx->SetValue(D2D1_OPACITY_PROP_OPACITY,unit(a));}
        auto m=transform;
        apply(Matrix::Scale(dst.w/src.w,dst.h/src.h)*Matrix::Translation(dst.x,dst.y));
        auto r=src.raw();Point offset{};
        if(needsBlend)layer->blending->BlendImage(input.Get(),blend,&offset,&r,interpolation);
        else dc->DrawImage(input.Get(),&offset,&r,interpolation,composite);
        set(m);
    }
    painter.count();
}
void Surface::drawImage(Arguments args){
    auto source=surfaceOf(args[0]);
    if(!source||(!source->layer&&!source->plate))return;
    auto target=source->layer;
    auto extent=source->plate?source->plate->GetPixelSize():target->extent;
    Rect src{0,0,float(extent.width),float(extent.height)};
    Rect dst=src.move(num(args[1]),num(args[2]));
    if(args.size()>=9){src=rect(args,1);dst=rect(args,5);}
    else if(args.size()>=5)dst=rect(args,1);
    if(source->plate){
        blit(source->plate.Get(),src,dst,alpha());
    }else if(source==this){
        auto& copy=painter.acquire(extent.width,extent.height);
        check(copy.end());
        check(layer->dc->Flush());
        check(copy.bitmap->CopyFromBitmap(nullptr,layer->bitmap.Get(),nullptr));
        blit(copy.bitmap.Get(),src,dst,alpha());
    }else{
        check(source->end());
        if(matte&&foreground==source){
            matte->set(transform);
            matte->blit(target->bitmap.Get(),src,dst,alpha());
        }
        blit(target->bitmap.Get(),src,dst,alpha());
    }
}
V Surface::invoke(Key key,Arguments a){
    auto op=key.text;
    // Some typography layouts also draw panels, guide lines or illustrations
    // with general canvas operations. On the player surface only the glyph
    // painter can deposit ink. Auxiliary pattern canvases and clipping masks
    // are still available for fills inside the letters.
    V previousMode;
    if(painter.lyricsOnly){
        bool shape=op==L"fill"||op==L"stroke"||op==L"fillRect"||op==L"strokeRect";
        if(op==L"fillText"||op==L"strokeText"){
            if(!painter.line->text.contains(a[0].label()))return {};
            hasLetters=true;
        }else if(op==L"drawImage"){
            // Mosaic and blur render a glyph run at a smaller scale first.
            auto* src=surfaceOf(a[0]);
            if(!src||!src->hasLetters||src->hasShapes){
                if(this==painter.lettering)return {};
                hasShapes=true;
            }else hasLetters=true;
        }else if(op==L"putImageData"||shape){
            if(this==painter.lettering){
                auto treatment=painter.line->arrangement.keys[Treatment];
                if(!shape||(treatment!=L"hrEroded"&&treatment!=L"hrRedact"&&treatment!=L"hzHairlines"))return {};
                // Scratch and redaction patterns may recolour existing
                // letters only. Source-atop cannot change coverage.
                previousMode=ctx[L"globalCompositeOperation"_k];
                ctx.at(L"globalCompositeOperation"_k)=L"source-atop"_v;
            }else hasShapes=true;
        }
    }
    OnExit restoreMode{[&]{if(previousMode)ctx.at(L"globalCompositeOperation"_k)=previousMode;}};
    float x=num(a[0]),y=num(a[1]);
    if(op==L"getContext"){resize();return ctx;}
    if(op==L"save")save();
    else if(op==L"restore")restore();
    else if(op==L"scale")apply(Matrix::Scale(x,y));
    else if(op==L"translate")apply(Matrix::Translation(x,y));
    else if(op==L"rotate")apply(Matrix::Rotation(x*degrees));
    else if(op==L"setTransform")set(readMatrix(a));
    else if(op==L"resetTransform")set(Matrix::Identity());
    else if(op==L"transform")apply(readMatrix(a));
    else if(op==L"getTransform")return matrixValue(transform);
    else if(op==L"setLineDash")ctx.at(L"dashes"_k)=a[0];
    else if(op==L"createImageData"||op==L"getImageData")return pixels(a,op==L"getImageData");
    else if(op==L"putImageData")upload(a[0]);
    else if(op==L"createLinearGradient")return gradient(L"linear"_v,a);
    else if(op==L"createRadialGradient")return gradient(L"radial"_v,a);
    else if(op==L"createConicGradient")return gradient(L"conic"_v,a);
    else if(op==L"createPattern"){
        auto v=record({{L"type"_k,L"pattern"_v},{L"image"_k,a[0]}});
        v.at(L"setTransform"_k)=formula([v](Arguments p)->V{v.at(L"matrix"_k)=p[0];return {};});
        return v;
    }else if(op==L"clearRect")clear(rect(a));
    else if(op==L"fillRect"||op==L"strokeRect"){
        bool stroke=op==L"strokeRect";
        auto r=rect(a);
        if(alpha()<=0||r.w<=0||r.h<=0)return {};
        if(matte&&!stroke&&alpha()>=.999f&&ctx[L"globalCompositeOperation"_k]==L"source-over"_v){
            auto color=ctx[L"fillStyle"_k].label();
            if(color.size()==7&&color.front()==L'#'){
                auto lo=transform.TransformPoint({r.x,r.y}),hi=transform.TransformPoint({r.r(),r.b()});
                if(transform._12==0&&transform._21==0&&lo.x<=1&&lo.y<=1&&
                   hi.x>=painter.width-1.f&&hi.y>=painter.height-1.f){
                    erased=true;
                    matte->set(Matrix::Identity());
                    matte->clear({0,0,float(painter.width),float(painter.height)});
                    clear(r);return {};
                }
                if(color==backdrop.label()){clear(r);return {};}
            }
        }
        auto pen=brush(ctx[stroke?L"strokeStyle"_k:L"fillStyle"_k],alpha());
        auto w=std::max(.001f,value(ctx,L"lineWidth"_k,1));
        auto style=stroke?painter.resources.style(ctx,w):nullptr;
        primitive(*this,[&](auto dc){
            if(stroke)dc->DrawRectangle(r.raw(),pen.Get(),w,style);
            else dc->FillRectangle(r.raw(),pen.Get());
        });
        painter.count();
    }else if(op==L"fill"||op==L"stroke"||op==L"clip"){
        auto& selected=a[0].kind==V::Native&&a[0][L"path"_k]?*static_cast<Path*>(a[0].data->pointer):path;
        auto g=selected.build(painter.resources.factory.Get(),a[0].label()==L"evenodd"||a[1].label()==L"evenodd",
            &selected==&path?transform:Matrix::Identity());
        if(op==L"clip")clip(g.Get());else shape(g.Get(),op==L"stroke");
    }else if(op==L"drawImage")drawImage(a);
    else if(op==L"measureText"){
        auto font=ctx[L"font"_k];
        auto o=painter.outline(a[0].text(),font[L"face"_k]);
        auto size=value(font,L"size"_k,12);
        auto w=o.advance*size,s=size*.01f;
        D2D1_RECT_F b{};
        if(o.geometry)check(o.geometry->GetBounds(nullptr,&b));
        auto align=ctx[L"textAlign"_k].label(),baseline=ctx[L"textBaseline"_k].label();
        float anchorX=align==L"center"?0:(align==L"right"||align==L"end"?-.5f:.5f)*w;
        float anchorY=baseline==L"middle"?0:(baseline==L"top"||baseline==L"hanging"?.51f:-.36f)*size;
        return record({{L"width"_k,w},{L"actualBoundingBoxLeft"_k,-anchorX-s*b.left},
            {L"actualBoundingBoxRight"_k,anchorX+s*b.right},{L"actualBoundingBoxAscent"_k,-anchorY-s*b.top},
            {L"actualBoundingBoxDescent"_k,anchorY+s*b.bottom}});
    }else if(op==L"fillText"||op==L"strokeText"){
        maskKey=maskKey*16777619+std::hash<View>{}(a[0].text());
        maskKey=maskKey*16777619+std::hash<View>{}(ctx[L"font"_k][L"face"_k].label());
        maskKey=maskKey*16777619+std::bit_cast<unsigned>(num(a[1]));
        maskKey=maskKey*16777619+std::bit_cast<unsigned>(num(a[2]));
        maskKey=maskKey*16777619+std::bit_cast<unsigned>(value(ctx[L"font"_k],L"size"_k));
        maskKey=maskKey*16777619+key.hash;
        painter.text(*this,op,a);
    }
    else {path.space=transform;path.apply(op,a);}
    return {};
}
}
