// SPDX-License-Identifier: GPL-3.0-only
#include "storyboard/storyboard.h"
#include <cmath>
#include <iostream>
using namespace pm;
using namespace pm::sb;
#define EXPECT(test) do{if(!(test)){std::cerr<<#test<<" at line "<<__LINE__<<'\n';return 1;}}while(0)
int wmain(int argc,wchar_t** argv){
    if(argc==2){
        bool listing=View(argv[1])==L"--browse";
        auto rows=listing?browse({}):search(argv[1],{});
        if(listing&&!rows.empty()){
            EXPECT(rows.size()<=12&&rows.front().set>0);
            EXPECT(!thumbnail(rows.front().set,{}).empty());
        }
        for(auto& row:rows)std::cout<<row.set<<' '<<utf8(row.title)<<'\n';
        return rows.empty();
    }
    std::stop_source cancelled;
    cancelled.request_stop();
    EXPECT(browse(cancelled.get_token()).empty());
    EXPECT(thumbnail(1,cancelled.get_token()).empty());
    EXPECT(thumbnail(0,{}).empty());
    for(int i=0;i<36;++i){
        EXPECT(ease(i,0)==0&&ease(i,1)==1);
        for(int t=0;t<100;t++)EXPECT(std::isfinite(ease(i,t*.01f)));
    }
    Scene scene;
    parse(scene,LR"([General]
WidescreenStoryboard:0
[Metadata]
Title:Timing
Artist:Test
[Variables]
$tex="sprite,00.png"
[Events]
Sprite,Foreground,Centre,$tex,320,240
 F,0,0,3000,1
 M,0,100,200,10,20,110,120,210,220
 C,0,0,100,0,0,0,255,255,255
 P,0,100,300,H
 P,0,200,,A
 L,200,3
  S,0,0,100,0,1
  R,0,0,100,0,3
Animation,Background,TopLeft,"A.png",0,0,4,100,LoopForever
 F,0,0,3000,1
)");
    EXPECT(!scene.wideScreen&&scene.info.title==L"Timing"&&scene.sprites.size()==2);
    auto& s=scene.sprites[0];
    EXPECT(s.path==L"sprite,00.png"&&s.origin==1&&s.layer==3);
    EXPECT(s.value(X,50,0)==10&&s.value(Y,150,0)==70&&s.value(X,250,0)==160);
    EXPECT(s.value(Red,50,0)>187&&s.value(Red,50,0)<189);
    EXPECT(s.value(FlipH,101,0)&&!s.value(FlipH,300,0)&&s.value(Add,50,0));
    EXPECT(s.value(Scale,350,0)==.5f&&s.value(Rotation,450,0)==1.5f);
    EXPECT(scene.sprites[1].frame(404)==0&&scene.sprites[1].frame(317)==3);
    EXPECT(s.value(Rotation,250,0)==1.5f);
    Scene loop;
    parse(loop,L"[Events]\nSprite,Foreground,Centre,icon,320,240\n L,100,2\n  F,0,50,100,0,1\n");
    EXPECT(loop.sprites[0].end==250&&loop.sprites[0].value(Alpha,225,0)==.5f);
    auto entries=decode(encode({{L"Thử",L"A",L"B",L"C:\\Samples\\a.osz",UINT64_MAX,42,-150}}));
    EXPECT(entries.size()==1&&entries[0].title==L"Thử"&&entries[0].track==UINT64_MAX&&entries[0].offset==-150);
    EXPECT(searchURL(L"A & B").ends_with(L"A%20%26%20B"));
    EXPECT(decode(L"broken").empty());
    std::cout<<"Timeline, easing, animation, variables, loops and persistence passed\n";
}
