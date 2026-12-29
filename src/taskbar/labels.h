// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <d2d1_1helper.h>
#include <dwrite_3.h>
#include <filesystem>
#include <wrl/client.h>
#include <algorithm>
#include <string>

namespace pm::taskbar {
// Reuse one private DirectWrite collection for the collapsed label and its
// popup animation. No system font installation or Explorer-side font work.
inline IDWriteFontCollection* labelCollection(IDWriteFactory* fonts){
    using Microsoft::WRL::ComPtr;
    static const auto collection=[fonts]() -> ComPtr<IDWriteFontCollection1>{
        ComPtr<IDWriteFactory5> factory;
        ComPtr<IDWriteFontSetBuilder1> builder;
        ComPtr<IDWriteFontFile> file;
        ComPtr<IDWriteFontSet> set;
        ComPtr<IDWriteFontCollection1> result;
        std::wstring path(32768,0);
        auto length=GetModuleFileNameW(nullptr,path.data(),DWORD(path.size()));
        if(!length||length>=path.size())return {};
        path.resize(length);
        auto ttf=std::filesystem::path(path).parent_path()/L"assets"/L"GoogleSansFlex.ttf";
        if(FAILED(fonts->QueryInterface(IID_PPV_ARGS(&factory)))||
           FAILED(factory->CreateFontFileReference(ttf.c_str(),nullptr,&file))||
           FAILED(factory->CreateFontSetBuilder(&builder))||FAILED(builder->AddFontFile(file.Get()))||
           FAILED(builder->CreateFontSet(&set))||FAILED(factory->CreateFontCollectionFromFontSet(set.Get(),&result)))
            return {};
        return result;
    }();
    return collection.Get();
}
// The slot and popup draw opposite sides of the same glyph at the seam.
inline void drawLabel(IDWriteFactory* fonts,ID2D1DeviceContext* dc,const std::wstring& value,D2D1_RECT_F rect,float size,bool strong,bool icon,
      ID2D1SolidColorBrush* brush,DWRITE_TEXT_ALIGNMENT align=DWRITE_TEXT_ALIGNMENT_LEADING,
      bool fade=false){
    using Microsoft::WRL::ComPtr;
    auto require=[](HRESULT hr){if(FAILED(hr))throw hr;};
    if(rect.right<=rect.left)return;
    ComPtr<IDWriteTextFormat> format;
    auto collection=icon?nullptr:labelCollection(fonts);
    require(fonts->CreateTextFormat(icon?L"Segoe MDL2 Assets":collection?L"Google Sans Flex":L"Segoe UI",collection,
        strong?DWRITE_FONT_WEIGHT_SEMI_BOLD:DWRITE_FONT_WEIGHT_NORMAL,DWRITE_FONT_STYLE_NORMAL,
        DWRITE_FONT_STRETCH_NORMAL,size,L"",&format));
    format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    format->SetTextAlignment(icon?DWRITE_TEXT_ALIGNMENT_CENTER:align);
    ComPtr<IDWriteInlineObject> ellipsis;
    DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER,0,0};
    if(!icon&&!fade&&SUCCEEDED(fonts->CreateEllipsisTrimmingSign(format.Get(),&ellipsis)))
        format->SetTrimming(&trimming,ellipsis.Get());
    if(fade&&!icon){
        ComPtr<IDWriteTextLayout> layout;
        require(fonts->CreateTextLayout(value.data(),UINT32(std::min<size_t>(value.size(),512)),
            format.Get(),rect.right-rect.left,rect.bottom-rect.top,&layout));
        DWRITE_TEXT_METRICS metrics{};
        require(layout->GetMetrics(&metrics));
        if(metrics.width>rect.right-rect.left){
            using namespace D2D1;
            D2D1_GRADIENT_STOP edge[]={{0,ColorF(0xffffff)},{1,ColorF(0xffffff,0.f)}};
            ComPtr<ID2D1GradientStopCollection> stops;
            ComPtr<ID2D1LinearGradientBrush> mask;
            require(dc->CreateGradientStopCollection(edge,2,&stops));
            require(dc->CreateLinearGradientBrush(LinearGradientBrushProperties(
                Point2F(rect.right-size,0),Point2F(rect.right,0)),stops.Get(),&mask));
            auto layer=LayerParameters1(rect);
            layer.opacityBrush=mask.Get();
            dc->PushLayer(layer,nullptr);
            dc->DrawTextLayout(Point2F(rect.left,rect.top),layout.Get(),brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
            dc->PopLayer();
            return;
        }
    }
    dc->DrawTextW(value.data(),UINT32(std::min<size_t>(value.size(),512)),format.Get(),rect,
                  brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
}
}
