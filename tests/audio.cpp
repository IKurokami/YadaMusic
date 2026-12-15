#include "audio/decoder.h"
#include "audio/dsp.h"
#include "models/playback_queue.h"
#include <cstdio>
#include <All.h>
#include <MACLib.h>
using namespace pm;
#define VERIFY(cond) do{ if(!(cond)){std::printf("Failed line %d: %s\n",__LINE__,#cond);return 1;} }while(false)
int wmain(int argc,wchar_t** argv) try {
    check(CoInitializeEx(nullptr,COINIT_MULTITHREADED));check(MFStartup(MF_VERSION));
    auto dir=exeDir()/L"test-signals";
    Source a{10,(dir/L"Sweep.m4a").wstring()},b{11,(dir/L"Pulse.m4a").wstring()};
    if(argc>=2)a.path=argv[1];
    if(argc==3){
        VERIFY(CompressFileW(argv[1],argv[2])==0);
        a.path=argv[2];
    }
    {
        Reader reader(a);
        auto info=reader.info;
        printf("Source %u Hz, %u channels, %.3f s\n",info.hz,info.channels,info.duration);
        VERIFY(info.duration>1);
        std::vector<float> samples(Audio::rate*2);
        VERIFY(reader.pull(samples.data(),Audio::rate)==Audio::rate);
        auto peak=*std::max_element(samples.begin(),samples.end());
        printf("peak %.3f\n",peak);VERIFY(peak>.001f&&peak<=1.15f);
        auto original=samples;
        Equalizer eq;eq.configure({});eq.process(samples.data(),Audio::rate);VERIFY(samples==original);
        Effects fx;fx.enabled=true;fx.bands[3]=5;eq.configure(fx);eq.process(samples.data(),Audio::rate);
        VERIFY(samples!=original);for(float f:samples)VERIFY(std::isfinite(f));
    }
    if(argc==1){
        std::mt19937 rng(17);PlaybackQueue order;
        order.reset({10,10,12,14,15},0,false,rng);
        VERIFY(order.advance(10)&&order.cursor==1);
        order.repeat=2;VERIFY(order.advance(10)&&order.cursor==1);
        order.repeat=0;order.toggle(rng);VERIFY(order.shuffled&&order.cursor==1);
        order.toggle(rng);VERIFY(!order.shuffled&&order.cursor==1&&order.next()==2);
        order.insert(22,true);VERIFY(order.queue[2]==22&&order.advance(22));
        VERIFY(order.move(2,4)&&order.cursor==4&&order.erase(4)&&order.queue[4]==15);
        VERIFY(!order.next());order.repeat=1;VERIFY(order.advance(10)&&order.cursor==0);
        order.reset({10,11,12},2,false,rng);
        VERIFY(order.appendRadio({12,13,14,15},rng)==3&&order.cursor==2&&order.advance(13));
        order.toggle(rng);
        VERIFY(order.appendRadio({16,17,18},rng,8)==2&&order.original.size()==8);
        order.toggle(rng);VERIFY(order.cursor==3&&order.queue.back()==17&&!order.shuffled);
        Audio engine(nullptr);engine.volume=0;
        auto dur=probe(a.path).duration;Effects fx;fx.fade=1;engine.update(fx);
        engine.load(a,b,dur-1.8);
        for(int i=0;i<120&&engine.frames<10000&&SUCCEEDED(engine.error);i++)Sleep(20);
        printf("WASAPI status %08X frames %lld\n",unsigned(engine.error.load()),engine.frames.load());
        VERIFY(SUCCEEDED(engine.error)&&engine.frames>=10000);
        engine.pause(true);Sleep(120);auto pos=engine.position.load();Sleep(100);VERIFY(pos==engine.position);
        engine.pause(false);
        for(int i=0;i<160&&engine.current==10;++i)Sleep(20);
        printf("Next id %llu, position %.3f, underruns %u\n",engine.current.load(),engine.position.load(),engine.underruns.load());
        VERIFY(engine.current==11&&engine.position>.8);
        VERIFY(engine.transitions==1&&engine.prepared==1);
        engine.update({});
        engine.load(a,a,dur-1.2);
        for(int i=0;i<140&&engine.transitions<2&&SUCCEEDED(engine.error);++i)Sleep(20);
        VERIFY(engine.transitions==2&&engine.current==10&&engine.position<1);
        std::atomic<bool> slow{},cancelled{};
        Source delayed{99,{},0,[&](std::stop_token token)->StreamLease{
            slow=true;
            for(int i=0;i<250&&!token.stop_requested();++i)Sleep(10);
            cancelled=token.stop_requested();throw MediaError{E_ABORT};
        }};
        engine.load(a,delayed,dur-4);
        for(int i=0;i<140&&(!slow||engine.position<=dur-3.45);++i)Sleep(10);
        VERIFY(slow&&!cancelled&&engine.position>dur-3.45);
        engine.pause(true);Sleep(130);
        engine.setNext(a.id,b);
        for(int i=0;i<100&&!cancelled;++i)Sleep(10);
        VERIFY(cancelled);
        engine.pause(false);
        engine.load(a,{},20);Sleep(500);
        VERIFY(engine.position>20&&engine.position<21);
        engine.load(a,{},dur-.4);
        for(int i=0;i<80&&engine.playing;i++)Sleep(20);
        VERIFY(!engine.playing&&SUCCEEDED(engine.error));
        engine.stop();engine.close();
    }
    MFShutdown();CoUninitialize();return 0;
} catch(MediaError e){printf("Media error %08X\n",unsigned(e.code));return 1;}
