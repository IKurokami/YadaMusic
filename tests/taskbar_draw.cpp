// SPDX-License-Identifier: GPL-3.0-only
// Offscreen Windows microbenchmark. See docs/benchmarks/v2.6.3/README.md.
#include "taskbar/client.cpp"
#include <cstdio>
#include <fstream>
using namespace pm::taskbar;
int main(){
    if(FAILED(CoInitializeEx(nullptr,COINIT_MULTITHREADED)))return 1;
    try{
        Graphics g;
        auto props=D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED));
        ComPtr<ID2D1Bitmap1> frame;
        require(g.dc->CreateBitmap(D2D1::SizeU(280,48),nullptr,0,&props,&frame));
        g.dc->SetTarget(frame.Get());
        Song song{L"Fixture 000",L"Test Artist",{},true};
        std::ifstream stream("assets/YadaMusic.png",std::ios::binary);
        if(!stream)return 1;
        song.cover=std::make_shared<const std::string>(std::istreambuf_iterator<char>(stream),std::istreambuf_iterator<char>());
        song.bigSur=true;
        Message box(Op::Layout);
        box.width=280;box.height=48;box.dpi=96;box.slot=1;box.flags=ipc::Visible|ipc::Dark;
        Highlight::Levels levels{};
        for(int round=0;round!=6;++round){
            ULONGLONG t0{},t1{};
            if(!QueryThreadCycleTime(GetCurrentThread(),&t0))return 1;
            for(int i=0;i!=1500;++i){
                if(i%60==0)song.title=(i%120?L"Fixture ":L"Long label overflow test • Thư viện nhạc ")+std::to_wstring(i);
                levels[Open]=float(i%20)/19;
                levels[Toggle]=1-levels[Open];
                g.draw(box,song,{},levels,{});
            }
            if(!QueryThreadCycleTime(GetCurrentThread(),&t1))return 1;
            if(round)printf("%llu\n",(t1-t0)/1500);
        }
        g.dc->SetTarget(nullptr);
    }catch(HRESULT hr){printf("Failure %08lx\n",hr);return 1;}
    CoUninitialize();
}
