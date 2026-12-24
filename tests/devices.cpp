// SPDX-License-Identifier: GPL-3.0-only
#include "audio/devices.h"
#include "audio/audio.h"
#include <windows.h>
#include <objbase.h>
#include <cstdio>
#include <cstdlib>
#include <set>

#define CHECK(e) do{if(!(e)){std::fprintf(stderr,"devices:%d: %s\n",__LINE__,#e);std::exit(1);}}while(false)
using namespace pm::devices;
// Optional integration pass. No capture and no Windows settings changes.
// Mirror after local volume, never the independently amplified cue channel.
static void renderMuted(const List& outputs){
    if(outputs.items.size()<2){std::puts("Two render endpoints required");std::exit(2);}
    pm::Audio audio(nullptr);
    audio.volume=0;
    unsigned generation{};
    for(size_t i=0;i<outputs.items.size();++i){
        auto next=(i+1)%outputs.items.size();
        audio.setOutputs(outputs.items[i].id,outputs.items[next].id,false);
        if(i==0){
            audio.load({1,(pm::exeDir()/L"test-signals"/L"Pulse.m4a").wstring()});
            generation=audio.generation;
        }
        auto initial=audio.frames.load();
        auto until=GetTickCount64()+8000;
        while(audio.frames<initial+pm::Audio::rate&&GetTickCount64()<until&&!audio.error&&!audio.auxFailed)
            Sleep(15);
        std::printf("Muted %zu -> %zu: %lld frames, main=0x%lx, auxFailed=%d\n",
            i+1,next+1,audio.frames.load()-initial,static_cast<unsigned long>(audio.error.load()),int(audio.auxFailed.load()));
        CHECK(audio.frames>=initial+pm::Audio::rate&&!audio.error&&!audio.auxFailed);
        CHECK(audio.generation==generation&&!audio.mic.active());
    }
    audio.close();
}
int main(int argc,char** argv){
    Endpoint speakers{L"one",L"Speakers"},phones{L"two",L"Speakers"},monitor{L"three",L"Monitor"};
    Endpoint mic{L"four",L"Mic"},usb{L"five",L"USB mic"};
    Catalog c{{speakers.id,{speakers,phones,monitor}},{mic.id,{mic,usb}},true};
    Preferences p;
    auto initial=p.resolve(c);
    CHECK(!initial.cue&&initial.aux.empty()&&initial.voice==initial.main);
    p.pin[Aux]=phones;
    p.pin[Voice]=monitor;
    p.pin[LocalMic]=mic;
    p.pin[RoomMic]=usb;
    auto r=p.resolve(c);
    CHECK(r.main==speakers.id&&r.aux==phones.id&&r.voice==monitor.id&&r.cue);
    CHECK(r.localMic==mic.id&&r.roomMic==usb.id);
    // An incomplete scan can never activate a second, unverified output.
    CHECK(p.resolve({}).aux.empty()&&p.resolve({}).cue);
    c.outputs.current=phones.id;
    CHECK(p.resolve(c).aux.empty()&&p.resolve(c).cue);
    p.pin[Main]=speakers;
    CHECK(p.resolve(c)==r);
    c.outputs.items={speakers};
    c.outputs.current=speakers.id;
    c.inputs.items={mic};
    auto disconnected=p.resolve(c);
    CHECK(disconnected.voice==speakers.id&&disconnected.aux.empty()&&disconnected.cue);
    CHECK(disconnected.roomMic==usb.id&&disconnected.localMic==mic.id);
    c.outputs.items={monitor,phones};c.outputs.current=monitor.id;
    CHECK(p.resolve(c).main==monitor.id&&p.resolve(c).aux==phones.id);
    c.outputs.items.push_back(speakers);
    CHECK(p.resolve(c)==r);
    p.mirror=true;
    CHECK(!p.resolve(c).cue&&p.resolve(c).aux==phones.id);
    p.pin[Aux]={};p.mirror=false;
    CHECK(!p.resolve(c).cue&&p.resolve(c).aux.empty());
    // Read-only enumeration. No device activation or Windows setting changes.
    CHECK(SUCCEEDED(CoInitializeEx(nullptr,COINIT_MULTITHREADED)));
    HWND sink=CreateWindowExW(0,L"STATIC",L"",0,0,0,0,0,HWND_MESSAGE,nullptr,nullptr,nullptr);
    CHECK(sink);
    {
        Monitor devices(sink,WM_APP);
        auto real=devices.scan();
        std::printf("WASAPI scan=%d notifications=%d outputs=%zu inputs=%zu\n",
            real.ready,devices.watching(),real.outputs.items.size(),real.inputs.items.size());
        for(auto list:{&real.inputs,&real.outputs}){
            std::set<std::wstring> ids;
            for(auto& endpoint:list->items)
                CHECK(!endpoint.id.empty()&&!endpoint.name.empty()&&ids.insert(endpoint.id).second);
        }
        if(argc==2&&std::string_view(argv[1])=="--render")renderMuted(real.outputs);
    }
    DestroyWindow(sink);
    CoUninitialize();
    std::puts("Default, collision, disconnect, reconnect, cue, mirror and microphone pinning passed.");
}

