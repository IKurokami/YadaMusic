#pragma once
#include "platform.h"
#include <wincodec.h>

namespace pm::test {
struct Frame {
    UINT w{},h{};
    std::vector<uint32_t> pixels;
    explicit Frame(const fs::path& file){
        ComPtr<IWICImagingFactory> wic;
        check(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&wic)));
        ComPtr<IWICBitmapDecoder> decoder;
        check(wic->CreateDecoderFromFilename(file.c_str(),nullptr,GENERIC_READ,WICDecodeMetadataCacheOnLoad,&decoder));
        ComPtr<IWICBitmapFrameDecode> frame;check(decoder->GetFrame(0,&frame));check(frame->GetSize(&w,&h));
        ComPtr<IWICFormatConverter> convert;check(wic->CreateFormatConverter(&convert));
        check(convert->Initialize(frame.Get(),GUID_WICPixelFormat32bppBGRA,WICBitmapDitherTypeNone,nullptr,0,WICBitmapPaletteTypeCustom));
        pixels.resize(w*h);check(convert->CopyPixels(nullptr,w*4,w*h*4,reinterpret_cast<BYTE*>(pixels.data())));
    }
};
}
