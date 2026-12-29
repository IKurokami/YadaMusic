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
// One shaped run per label and renderer. Moving across the taskbar seam
// changes the layout bounds and ink, not the text or font. Device brushes
// stay local to the D2D context that created them.
class Label {
    Microsoft::WRL::ComPtr<IDWriteTextLayout> layout;
    Microsoft::WRL::ComPtr<ID2D1LinearGradientBrush> mask;
    std::wstring text;
    float size{},width{},height{};
    bool overflow{};
public:
    // Each instance has a fixed role (title, artist, or fallback icon).
    void draw(IDWriteFactory* fonts,ID2D1DeviceContext* dc,const std::wstring& value,
              D2D1_RECT_F rect,float em,bool strong,bool icon,ID2D1SolidColorBrush* brush){
        using namespace D2D1;
        using Microsoft::WRL::ComPtr;
        auto check=[](HRESULT hr){if(FAILED(hr))throw hr;};
        const float w=rect.right-rect.left,h=rect.bottom-rect.top;
        if(w<=0||h<=0||value.empty())return;
        const auto count=UINT32(std::min<size_t>(value.size(),512));
        if(!layout||em!=size||text.compare(0,text.size(),value,0,count)!=0){
            ComPtr<IDWriteTextFormat> format;
            auto collection=icon?nullptr:labelCollection(fonts);
            check(fonts->CreateTextFormat(icon?L"Segoe MDL2 Assets":collection?L"Google Sans Flex":L"Segoe UI",collection,
                strong?DWRITE_FONT_WEIGHT_SEMI_BOLD:DWRITE_FONT_WEIGHT_NORMAL,DWRITE_FONT_STYLE_NORMAL,
                DWRITE_FONT_STRETCH_NORMAL,em,L"",&format));
            check(format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP));
            check(format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER));
            check(format->SetTextAlignment(icon?DWRITE_TEXT_ALIGNMENT_CENTER:DWRITE_TEXT_ALIGNMENT_LEADING));
            check(fonts->CreateTextLayout(value.data(),count,format.Get(),w,h,layout.ReleaseAndGetAddressOf()));
            text.assign(value.data(),count);
            size=em;width=w;height=h;
            DWRITE_TEXT_METRICS metrics{};
            check(layout->GetMetrics(&metrics));
            overflow=!icon&&metrics.width>w;
        }else{
            if(height!=h){check(layout->SetMaxHeight(h));height=h;}
            if(width!=w){
                check(layout->SetMaxWidth(w));width=w;
                DWRITE_TEXT_METRICS metrics{};
                check(layout->GetMetrics(&metrics));
                overflow=!icon&&metrics.width>w;
            }
        }
        if(overflow){
            if(!mask){
                D2D1_GRADIENT_STOP edge[]={{0,ColorF(0xffffff)},{1,ColorF(0xffffff,0.f)}};
                ComPtr<ID2D1GradientStopCollection> stops;
                check(dc->CreateGradientStopCollection(edge,2,&stops));
                check(dc->CreateLinearGradientBrush(LinearGradientBrushProperties(
                    Point2F(0,0),Point2F(1,0)),stops.Get(),&mask));
            }
            mask->SetStartPoint(Point2F(rect.right-size,0));
            mask->SetEndPoint(Point2F(rect.right,0));
            auto layer=LayerParameters1(rect);
            layer.opacityBrush=mask.Get();
            dc->PushLayer(layer,nullptr);
        }
        dc->DrawTextLayout(Point2F(rect.left,rect.top),layout.Get(),brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
        if(overflow)dc->PopLayer();
    }
};
}
