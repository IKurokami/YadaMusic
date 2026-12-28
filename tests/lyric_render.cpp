// SPDX-License-Identifier: GPL-3.0-only
// Live compatibility test. Keep all rasterized lyrics in memory.
#include "online.h"
#include "lyric_regions.h"
#include "kinetic/renderer.h"

namespace pm::test {
namespace {
struct Window {
    HWND handle=CreateWindowW(L"STATIC",L"",WS_POPUP,0,0,672,512,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    ~Window(){if(handle)DestroyWindow(handle);}
};
struct Probe {
    Window window;
    Canvas canvas;
    kinetic::Renderer renderer;
    ComPtr<ID2D1Bitmap1> target,readback;
    static constexpr UINT width=672,height=512;
    Probe(){
        if(!window.handle)throw std::runtime_error("Cannot create hidden test window");
        canvas.init(window.handle);
        canvas.resize(width,height,96);
        auto dc=canvas.context();
        ComPtr<ID2D1Image> image;
        dc->GetTarget(&image);
        check(image.As(&target));
        auto format=target->GetPixelFormat();
        auto props=D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_CPU_READ|D2D1_BITMAP_OPTIONS_CANNOT_DRAW,format);
        check(dc->CreateBitmap({width,height},nullptr,0,&props,&readback));
    }
    void render(const kinetic::Frame& frame,Rect area,std::vector<uint32_t>& pixels){
        canvas.begin(Color::rgb(0x151520));
        auto report=renderer.drawLyrics(canvas,area,frame);
        // Read back the completed frame without presenting a hidden swap chain.
        check(canvas.context()->EndDraw());
        check(readback->CopyFromBitmap(nullptr,target.Get(),nullptr));
        if(!report.drawn||!report.glyphs)throw std::runtime_error("Missing lyric frame");
        pixels.resize(size_t(area.w)*size_t(area.h));
        D2D1_MAPPED_RECT map{};
        check(readback->Map(D2D1_MAP_OPTIONS_READ,&map));
        for(UINT j=0;j<UINT(area.h);++j)
            std::memcpy(&pixels[j*size_t(area.w)],map.bits+j*map.pitch,size_t(area.w)*4);
        check(readback->Unmap());
    }
};
}
void verifyLitWords(const Track& track,const Lyrics& lyrics){
    Probe probe;
    std::vector<uint32_t> with,without;
    int failures=0;
    for(bool wide:{false,true}){
        auto area=lyricScene(wide?Rect{0,67,672,378}:Rect{80,0,512,512},512);
        area={0,0,std::floor(area.w),std::floor(area.h)};
        int checked=0,passed=0;
        size_t minimum=SIZE_MAX;
        for(int index=0;index<int(lyrics.lines.size());++index){
            auto& line=lyrics.lines[index];
            auto arrangement=kinetic::arrangeLyrics({line.text,line.end-line.time,track.id,false,true,wide},index);
            kinetic::Frame frame{line.text,lyrics.language,track.title,track.artist,arrangement,
                0,line.visibleUntil-line.time,0,index,false,true,Color::rgb(0xf6af5c)};
            auto control=line.tokens;
            for(size_t k=0;k<line.tokens.size();++k){
                auto cue=line.tokens[k];
                auto t=(cue.start+cue.end)*.5;
                frame.time=t-line.time;
                frame.karaoke=line.karaoke(t);
                probe.render(frame,area,with);
                // Subtract an otherwise identical render, hiding the ink of
                // exactly one word. Motion, earlier words and duets cancel.
                control[k].start=cue.end;control[k].end=cue.end+1;
                frame.karaoke={control,t};
                probe.render(frame,area,without);
                control[k]=cue;
                size_t changed=0;
                for(size_t j=0;j<with.size();++j){
                    int a=int(with[j]&255),b=int(without[j]&255);
                    if(b-a>8)++changed;
                }
                ++checked;
                minimum=std::min(minimum,changed);
                if(changed>=4)++passed;
                else if(++failures<=12)printf("Missing ink: %s, row %d, word %zu, time %.3f, layout %s (%zu pixels)\n",
                    wide?"wide":"square",index,k,t,utf8(arrangement.keys[kinetic::Layout]).c_str(),changed);
            }
        }
        printf("Native word highlights on %s cover: %d/%d, smallest change %zu pixels\n",
               wide?"wide":"square",passed,checked,minimum);
    }
    if(failures)throw std::runtime_error("A word did not visibly light at its own midpoint");
}
}
