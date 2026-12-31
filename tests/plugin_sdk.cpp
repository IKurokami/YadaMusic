// SPDX-License-Identifier: GPL-3.0-only
#define YADA_HOST
#include "../plugins/native/native-visualizer/plugin.inl"
#include "audio/visualizer.h"
#include <cstdio>
#include <cstring>

#define CHECK(x) do{if(!(x)){std::printf("SDK check failed at line %d\n",__LINE__);return 1;}}while(false)
struct Host {
    bool reduced{},playing=true,animate{},invalid{};
    unsigned reads{},boxes{},lines{},tabs{},regions{},registrations{},covers{};
    std::string command,value;
    YadaLiveV1 live{};
};
int main(){
    Host h;
    YadaEventV1 raw{sizeof(YadaEventV1),1,"startup","",&h};
    raw.width=720;raw.height=360;
    raw.background=[](void*,YadaJobV1,void*){return 0;};
    raw.query=[](void* p,const char* key,char* dst,uint32_t size)->uint32_t{
        auto& host=*static_cast<Host*>(p);
        std::string_view k=key;
        if(k=="setting.listen"||k=="setting.karaoke"){
            auto name=k=="setting.listen"?"Spectrum":"Waveform";
            if(size>=9)std::memcpy(dst,name,9);
            return 9;
        }
        if(k!="playing"&&k!="reduced")return 0;
        bool on=k=="playing"?host.playing:host.reduced;
        if(size>=2)std::memcpy(dst,on?"1":"0",2);
        return 2;
    };
    raw.send=[](void* p,const char* op,const char*,const char* body,double){
        auto& host=*static_cast<Host*>(p);
        host.command=op;host.value=body;
        host.animate|=host.command=="animate";
        host.registrations+=host.command=="room.visualizer";
        host.tabs+=host.command=="tab";host.regions+=host.command=="paint.region";
        return 1;
    };
    raw.draw=[](void* p,const char*,float x,float y,float w,float height,float size,uint32_t){
        auto& host=*static_cast<Host*>(p);
        host.invalid|=!std::isfinite(x+y+w+height+size)||w<=0||height<=0;
        ++host.boxes;
    };
    raw.snapshot=[](void* p,uint32_t fields,YadaLiveV1* out){
        auto& host=*static_cast<Host*>(p);
        if(fields&YADA_AUDIO)++host.reads;
        *out=host.live;return 1;
    };
    raw.shape=[](void* p,uint32_t kind,float x,float y,float w,float height,float size,uint32_t,uint32_t){
        auto& host=*static_cast<Host*>(p);
        host.invalid|=!std::isfinite(x+y+w+height+size);
        host.lines+=kind==YADA_LINE;
        host.covers+=kind==YADA_COVER;
        return 1;
    };
    yada::Event e{&raw};
    YadaLiveV1 out{};
    raw.size=offsetof(YadaEventV1,snapshot);
    CHECK(e.valid()&&!e.snapshot(YADA_AUDIO,out)&&!e.shape(YADA_LINE,0,0,1,1,1));
    raw.size=sizeof(raw);
    CHECK(e.loop(1,3)&&h.command=="playback.loop"&&h.value=="1.000000,3.000000");
    CHECK(e.stopLoop()&&h.value=="off"&&e.speed(.75)&&h.command=="playback.speed");
    CHECK(e.controller()&&h.command=="controller.subscribe");
    CHECK(e.deck("B.cue")&&h.command=="remix.deck"&&h.value=="B.cue");
    pm::AudioScope analyzer;
    analyzer.requestPanel();
    std::array<float,2048> pcm{};
    for(int i=0;i<1024;++i)pcm[2*i]=pcm[2*i+1]=.4f*std::sin(i*.015f);
    analyzer.push(pcm.data(),1024);
    for(int i=0;i<32;++i)h.live.bands[i]=analyzer.bands[i];
    for(int i=0;i<128;++i)h.live.wave[i]=analyzer.wave[i];
    h.live.beat=analyzer.beat;h.live.energy=analyzer.energy;
    CHECK(e.snapshot(YADA_AUDIO,out)&&out.energy>.1f&&out.beat>0);
    auto fire=[&](const char* name,const char* target=""){
        raw.event=name;raw.target=target;raw.seconds+=.016;
        yada::visualizer::handle(&raw);
    };
    fire("startup");fire("panel");CHECK(h.tabs==4&&h.regions==1&&h.registrations==2);
    raw.width=360;fire("paint","room.listen");CHECK(h.lines==48&&h.covers==1);
    h.lines=0;fire("paint","room.karaoke");CHECK(h.lines==384&&h.covers==2);
    h.reads=0;fire("paint","preview.listen.4");CHECK(h.reads==0&&h.covers==2);
    for(auto mode:{"1","2","3","4"}){
        fire("panel.action",mode);
        for(float width:{220.f,720.f}){
            raw.width=width;h.animate=false;h.boxes=h.lines=0;
            fire("paint","stage");
            CHECK(h.animate&&h.boxes>30&&!h.invalid);
            CHECK((h.lines>100)==(*mode=='1'||*mode=='3'));
        }
    }
    h.animate=false;h.reads=0;h.playing=false;fire("paint","stage");
    CHECK(!h.animate&&!h.reads);
    h.playing=true;h.reduced=true;fire("paint","stage");
    CHECK(!h.animate&&!h.reads);
    puts("ABI 1 fallback, transport, controller and all four live views passed");
}
