// SPDX-License-Identifier: GPL-3.0-only
#include "kinetic/draw.h"

namespace pm::kinetic::expr {
// The three dot/tile layouts sample a small high-resolution type mask.
// The lyrics, album art and desktop swap chain are never read back.
V Surface::pixels(Arguments args,bool read){
    auto w=unsigned(std::clamp(args[read?2:0].integer(),1,4096));
    auto h=unsigned(std::clamp(args[read?3:1].integer(),1,4096));
    if(w*h>262144)throw std::length_error("Lyric sample grid too large");
    V bytes=list();
    bytes.setSize(w*h*4);
    V result=record({{L"data"_k,bytes},{L"width"_k,w},{L"height"_k,h}});
    if(!read||!layer)return result;
    size_t key=maskKey*131+w;
    key=key*131+h;
    if(painter.line)key=key*131+painter.line->font*2+painter.line->japanese;
    auto& masks=painter.resources.masks;
    auto sample=masks.find(key);
    if(!sample||sample->size()!=size_t(w)*h){
        check(end());
        ComPtr<ID2D1Bitmap1> stage;
        auto src=layer->bitmap.Get();
        auto props=D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_CPU_READ|D2D1_BITMAP_OPTIONS_CANNOT_DRAW,src->GetPixelFormat());
        check(layer->dc->CreateBitmap(src->GetPixelSize(),nullptr,0,&props,&stage));
        check(stage->CopyFromBitmap(nullptr,src,nullptr));
        D2D1_MAPPED_RECT data{};
        check(stage->Map(D2D1_MAP_OPTIONS_READ,&data));
        OnExit unmap{[&]{stage->Unmap();}};
        std::vector<uint8_t> alpha(w*h);
        for(unsigned y=0;y<std::min(h,layer->extent.height);++y)
            for(unsigned x=0;x<std::min(w,layer->extent.width);++x)
                alpha[y*w+x]=data.bits[y*data.pitch+4*x+3];
        sample=&masks.add(key,std::move(alpha),w*h);
    }
    auto buffer=bytes.items();
    for(size_t i=0;i<sample->size();++i)buffer[4*i+3]=(*sample)[i];
    return result;
}
void Surface::upload(V source){
    auto w=unsigned(source[L"width"_k].integer()),h=unsigned(source[L"height"_k].integer());
    auto data=source[L"data"_k].items();
    if(!w||!h||w>4096||h>4096||data.size()!=size_t(w)*h*4)return;
    resize();
    check(end());
    std::vector<uint32_t> rgba(w*h);
    for(unsigned i=0;i<w*h;++i){
        auto channel=[&](int k){return unsigned(std::clamp(num(data[4*i+k])+.5f,0.f,255.f));};
        auto a=channel(3);
        auto premultiply=[&](int k){return (channel(k)*a+127)/255;};
        rgba[i]=(a<<24)|(premultiply(0)<<16)|(premultiply(1)<<8)|premultiply(2);
    }
    auto bounds=D2D1::RectU(0,0,std::min(w,layer->extent.width),std::min(h,layer->extent.height));
    check(layer->bitmap->CopyFromMemory(&bounds,rgba.data(),w*4));
}
}
