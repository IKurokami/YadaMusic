// SPDX-License-Identifier: GPL-3.0-only
// Compare the renderer's own off-screen frames. No desktop capture or input.
#include "ui/provider_notice.h"
#include "frame.h"
#include <cstdio>

using namespace pm;
using catalog::Notice;
using catalog::Source;
using test::Frame;
#define CHECK(expr) do{if(!(expr))throw std::runtime_error(std::string(#expr)+" at "+std::to_string(__LINE__));}while(false)

namespace {
struct Fixture {
    HWND window=CreateWindowW(L"STATIC",L"",WS_POPUP,0,0,920,620,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    fs::path output=fs::temp_directory_path()/std::format(L"yada-provider-{}-{}.png",GetCurrentProcessId(),GetTickCount64());
    ~Fixture(){
        std::error_code ec;fs::remove(output,ec);
        if(window)DestroyWindow(window);
    }
};

unsigned compare(const Frame& a,const Frame& b,Rect allowed,float dpi){
    CHECK(a.w==b.w&&a.h==b.h);
    unsigned changed=0,outside=0;
    for(unsigned y=0;y<a.h;++y)for(unsigned x=0;x<a.w;++x){
        size_t i=size_t(y)*a.w+x;
        if(a.pixels[i]==b.pixels[i])continue;
        ++changed;
        if(!allowed.has((x+.5f)*96.f/dpi,(y+.5f)*96.f/dpi))++outside;
    }
    if(outside)std::fprintf(stderr,"%u unexpected pixels of %u changed\n",outside,changed);
    CHECK(outside==0);
    return changed;
}

void exercise(){
    Fixture test;
    CHECK(test.window);
    Canvas c;c.init(test.window);
    Notice yt,sp,dual,done;
    yt.wait(Source::YouTube,L"Loading YouTube Music…");
    sp.wait(Source::Spotify,L"Loading Spotify picks…");
    dual=sp;
    dual.wait(Source::YouTube,L"Loading YouTube Music…");
    dual.arrival(Source::Spotify,L"Spotify picks added",1,1);
    CHECK(dual.pending&&dual.source==Source::Both);
    done.arrival(Source::Spotify,L"Spotify picks added",.7f,.65f);
    CHECK(!done.pending&&done.alpha<1);
    CHECK(Notice{}.bounds({0,0,540,480},false,200).w==0);
    CHECK(yt.bounds({0,0,42,130},true,200).w==0);
    int cases=0;
    for(bool apple:{false,true})for(float dpi:{96.f,144.f})for(bool narrow:{false,true}){
        c.bigSur=apple;
        c.resize(920,620,dpi);
        bool dark=narrow!=apple;
        auto theme=Theme::make(0x4462df,dark);
        float left=apple?82.f:72.f;
        Rect pane{left,68,narrow?216.f:c.w()-left-16,c.h()-166.f};
        auto draw=[&](const Notice& notice,double time,bool reduce){
            c.begin(theme.bg);
            c.box(pane,12,theme.surface);
            c.clip(pane);
            c.translate(0,narrow?-133.f:0.f);
            for(int i=0;i<12;++i){
                Rect row{pane.x+8,pane.y+4+i*55.f,pane.w-16,52};
                c.box(row,9,i%2?theme.low:theme.high);
                c.box({row.x+7,row.y+6,40,40},5,theme.accent);
                c.text(L"Same song and artist",{row.x+56,row.y,row.w-60,row.h},13,theme.ink,550);
            }
            c.translate(0,0);c.unclip();
            c.box({pane.x,pane.b()+10,pane.w,64},22,theme.panel);
            auto width=c.text(notice.label,{0,0,600,24},13,{},610);
            auto place=notice.bounds(pane,apple,width);
            if(place.w){
                CHECK(place.x>=pane.x&&place.r()<=pane.r()&&place.y>pane.y&&place.b()<pane.b());
                CHECK(std::abs(place.cx()-pane.cx())<=.51f);
            }
            CHECK(notice.draw(c,theme,pane,time,reduce,narrow&&apple)==(notice.pending&&!reduce));
            c.capture(test.output);check(c.end());
            return std::pair{Frame(test.output),place};
        };
        auto baseline=draw({},0,false).first;
        for(auto& notice:{yt,sp,dual,done}){
            auto [first,box]=draw(notice,.2,false);
            auto [later,fixed]=draw(notice,.83,false);
            CHECK(box.x==fixed.x&&box.y==fixed.y&&box.w==fixed.w&&box.h==fixed.h);
            CHECK(compare(baseline,first,box.inset(-9),dpi)>100);
            auto ticks=compare(first,later,box.inset(-9),dpi);
            CHECK(notice.pending?ticks>0:ticks==0);
            ++cases;
        }
        auto still=draw(dual,0,true).first;
        CHECK(compare(still,draw(dual,9,true).first,{},dpi)==0);
        CHECK(compare(baseline,draw({},10,false).first,{},dpi)==0);
    }
    std::printf("%d overlay comparisons, zero pixels changed outside the notice, no residuals or reduced-motion drift\n",cases);
}
}
int main()try{
    check(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED));
    exercise();
    CoUninitialize();
    return 0;
}catch(const std::exception& e){std::fprintf(stderr,"%s\n",e.what());return 1;}
