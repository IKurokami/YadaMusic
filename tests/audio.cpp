#include "audio/decoder.h"
#include "audio/dsp.h"
#include "audio/speed.h"
#include "models/playback_queue.h"
#include <cstdio>
#include <psapi.h>
#include <All.h>
#include <MACLib.h>
using namespace pm;
#define VERIFY(cond) do{ if(!(cond)){std::printf("Failed line %d: %s\n",__LINE__,#cond);return 1;} }while(false)
int wmain(int argc,wchar_t** argv) try {
    check(CoInitializeEx(nullptr,COINIT_MULTITHREADED));check(MFStartup(MF_VERSION));
    auto dir=exeDir()/L"test-signals";
    Source a{10,(dir/L"Sweep.m4a").wstring()},b{11,(dir/L"Pulse.m4a").wstring()};
    // Manual endurance run. Output is muted at the player, never globally.
    if(argc>=4&&View(argv[1])==L"--soak"){
        Audio engine(nullptr);engine.volume=0;
        Source song{1,argv[2]};song.remix={1,1};
        auto seconds=_wtoi(argv[3]);
        auto length=probe(song.path).duration;
        VERIFY(length>4);
        Effects effects;effects.fade=1;engine.update(effects);
        auto source=[&](int n){
            auto s=song;s.id=s.remix.track=s.remix.token=n;
            return s;
        };
        int index=1,step=0;
        int presets=argc>4?_wtoi(argv[4]):0;
        VERIFY(presets>=0&&presets<=7);
        std::array<double,151> sent{};
        int heard=100;
        engine.load(source(1),source(2),std::max(0.,length-30));
        std::vector<double> delays;
        double begin=now(),report=begin,next=begin+1;
        while(now()-begin<seconds){
            VERIFY(SUCCEEDED(engine.error));
            if(engine.current!=Id(index)){
                index=int(engine.current.load());sent.fill(0);heard=100;
                engine.setNext(index,source(index+1));
            }
            if(now()>=report){
                PROCESS_MEMORY_COUNTERS mem{};
                K32GetProcessMemoryInfo(GetCurrentProcess(),&mem,sizeof(mem));
                printf("%.1fs track %d frames %lld underruns %u working MB %.1f\n",
                    now()-begin,index,engine.frames.load(),engine.underruns.load(),mem.WorkingSetSize/1048576.);
                fflush(stdout);report+=30;
            }
            // Sample the consumer independently of the producer. Coalesced
            // updates are counted as sent but have no audible block to time.
            int percent=int(std::round(engine.playbackRate*100));
            if(percent!=heard&&percent>=70&&percent<=150){
                if(sent[percent])delays.push_back(1000*(now()-sent[percent]));
                sent[percent]=0;heard=percent;
            }
            if(presets&&now()>=next){
                auto state=source(index).remix;
                auto p=presetParams(1+step/50%presets);
                p.speed=76+step%52;p.wet=step%55;
                state.choice={p,true};
                sent[p.speed]=now();engine.remix(state);
                next=now()+(++step%50==0?2.:.016);
            }
            Sleep(5);
        }
        printf("Sent %d updates\n",step);
        std::sort(delays.begin(),delays.end());
        printf("frames %lld underruns %u changes %zu p95 %.2f ms\n",engine.frames.load(),engine.underruns.load(),
            delays.size(),delays.empty()?0.:delays[size_t(.95*delays.size())]);
        return engine.frames<seconds*47000LL;
    }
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
        // Pulse is a 440 Hz tone. Test the actual decoder, including the
        // buffered tail and source clock, independently of device timing.
        constexpr int rate=Audio::rate;
        auto from=probe(b.path).duration-2.5;
        Reader plain(b,from);
        std::vector<float> reference(6*rate);
        auto sourceFrames=plain.pull(reference.data(),3*rate);
        VERIFY(sourceFrames>2*rate);
        std::array<float,64> tail{};
        VERIFY(!plain.prime()&&!plain.pull(tail.data(),32)&&!plain.pull(tail.data(),1));
        for(auto mode:{SpeedMode::Normal,SpeedMode::Nightcore,SpeedMode::SpeedUp}){
            PlaybackReader reader(b,from);
            PlaybackSpeed speed{mode,125};
            auto start=reader.frame();
            std::vector<float> samples(6*rate);
            unsigned n=0;
            while(n+997<3*rate){
                auto got=reader.pull(samples.data()+2*n,997,speed);
                if(!got)break;
                n+=got;
                VERIFY(std::abs(reader.frame()-start-n*speed.ratio())<1);
            }
            printf("Source frames %u, output %u, ratio %.4f\n",sourceFrames,n,speed.ratio());
            VERIFY(std::abs(sourceFrames-n*speed.ratio())<1);
            if(mode==SpeedMode::Normal)VERIFY(std::equal(samples.begin(),samples.begin()+2*n,reference.begin()));
            int cycles=0;
            for(int i=rate/10;i<rate*6/10;++i)
                if(samples[2*i]<0&&samples[2*i+2]>=0)++cycles;
            printf("Effect %d: %d Hz, %u frames\n",int(mode),cycles*2,n);
            VERIFY(std::abs(cycles*2-(mode==SpeedMode::Nightcore?550:440))<=4);
        }
        for(int percent:{70,80,100,125,150})for(bool keep:{false,true}){
            PlaybackReader reader(b,60);
            PlaybackSpeed speed=resolveSpeed({},RemixSnapshot{11,1,{{0,percent,0,18,keep},true}});
            unsigned frames=0,cycles=0;float last=0;
            std::array<float,2048> pcm;
            while(reader.frame()<70*rate){
                auto n=reader.pull(pcm.data(),1024,speed);VERIFY(n);
                for(unsigned j=0;j<n;j++){
                    cycles+=last<0&&pcm[j*2]>=0;last=pcm[j*2];
                }
                frames+=n;
            }
            double hz=double(cycles)*rate/frames;
            printf("Remix %d keep %d %.2f Hz %.3f s\n",percent,keep,hz,double(frames)/rate);
            VERIFY(std::abs(hz/(keep?440:440*speed.ratio())-1)<.02);
            VERIFY(std::abs(frames*speed.ratio()/rate-10)<.1);
        }
        PlaybackReader changes(b,from);
        std::array<float,2048> buffer;
        double advanced=0,start=changes.frame();
        for(auto speed:{PlaybackSpeed{},PlaybackSpeed{SpeedMode::SpeedUp,105},
                       PlaybackSpeed{SpeedMode::Nightcore,150},PlaybackSpeed{}}){
            for(int block=0;block<12;++block){
                VERIFY(changes.pull(buffer.data(),1024,speed)==1024);
                if(speed.mode==SpeedMode::Normal&&block>0)
                    VERIFY(std::equal(buffer.begin(),buffer.end(),reference.begin()+2*std::llround(advanced)));
                advanced+=1024*speed.ratio();
                VERIFY(std::abs(changes.frame()-start-advanced)<.001);
            }
        }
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
        {
            Audio standby(nullptr);standby.volume=0;
            standby.prime(a,12.25);
            for(int i=0;i<200&&standby.duration==0&&SUCCEEDED(standby.error);++i)Sleep(10);
            Sleep(90);
            VERIFY(standby.duration>12.25&&standby.position==12.25&&standby.frames==0&&!standby.playing);
            VERIFY(!standby.firstSignal&&!standby.firstAudioMs&&!standby.presentation().wall);
            auto before=now();auto serial=standby.generation.load();
            standby.pause(false);
            for(int i=0;i<200&&standby.frames<2400&&SUCCEEDED(standby.error);++i)Sleep(10);
            VERIFY(standby.frames>=2400&&standby.position>12.25&&standby.generation==serial);
            VERIFY(standby.firstSignal>=before&&standby.firstPresentation>standby.firstSignal&&standby.firstAudioMs>0);
            standby.stop();VERIFY(!standby.playing&&!standby.current);
        }
        Audio engine(nullptr);engine.volume=0;
        auto dur=probe(a.path).duration;Effects fx;fx.fade=1;engine.update(fx);
        engine.load(a,b,dur-1.8);
        for(int i=0;i<120&&engine.frames<10000&&SUCCEEDED(engine.error);i++)Sleep(20);
        printf("WASAPI status %08X frames %lld\n",unsigned(engine.error.load()),engine.frames.load());
        VERIFY(SUCCEEDED(engine.error)&&engine.frames>=10000);
        auto output=engine.presentation();
        for(int i=0;i<20&&!output.wall;++i){Sleep(1);output=engine.presentation();}
        VERIFY(std::abs(output.wall-now())<.25&&std::abs(output.sourceEnd-engine.position.load())<.1);
        engine.pause(true);Sleep(120);auto pos=engine.position.load();Sleep(100);VERIFY(pos==engine.position);
        auto paused=engine.presentation();
        VERIFY(paused.wall>=output.wall&&paused.sourceEnd>=pos);
        engine.pause(false);
        for(int i=0;i<160&&engine.current==10;++i)Sleep(20);
        printf("Next id %llu, position %.3f, underruns %u\n",engine.current.load(),engine.position.load(),engine.underruns.load());
        VERIFY(engine.current==11&&engine.position>.8);
        VERIFY(engine.transitions==1&&engine.prepared==1);
        engine.update({});
        engine.load(a,{},0,false);
        VERIFY(!engine.presentation().wall);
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
        fx.speed={SpeedMode::SpeedUp,150};fx.fade=1;engine.update(fx);
        engine.load(a,b,dur-2.4);
        for(int i=0;i<150&&engine.current==a.id&&SUCCEEDED(engine.error);++i)Sleep(20);
        VERIFY(engine.current==b.id&&engine.playbackRate==1.5);
        VERIFY(engine.position>1.35&&engine.position<1.8);
        engine.update({});
        for(int i=0;i<100&&engine.playbackRate!=1.;++i)Sleep(20);
        VERIFY(engine.playbackRate==1.&&engine.position>1.4);
        // Return to normal speed inside a 3 s fade that started at 1.5x.
        // The incoming track should still span 4.5 s of source material.
        fx.fade=3;engine.update(fx);
        engine.load(a,b,dur-5.5);
        for(int i=0;i<150&&engine.position<dur-4.25&&SUCCEEDED(engine.error);++i)Sleep(20);
        VERIFY(engine.current==a.id&&engine.position>=dur-4.25);
        fx.speed={};engine.update(fx);
        for(int i=0;i<300&&engine.current==a.id&&SUCCEEDED(engine.error);++i)Sleep(20);
        printf("Mid-fade speed change: next at %.3f s\n",engine.position.load());
        VERIFY(engine.current==b.id&&engine.playbackRate==1.);
        VERIFY(engine.position>4.35&&engine.position<4.8);
        a.remix={a.id,31,{presetParams(1),true}};a.remix.choice.params.speed=80;
        b.remix={b.id,32,{presetParams(2),true}};
        fx.fade=1;engine.update(fx);
        engine.load(a,b,dur-1.35);
        for(int i=0;i<180&&engine.current==a.id;i++)Sleep(20);
        VERIFY(engine.current==b.id&&engine.playbackRate==1.25&&engine.position>1.15);
        VERIFY(engine.promoted().token==32);
        auto clicks=exeDir()/L"test-signals-beats";
        Source tick{101,(clicks/L"120.wav").wstring()},tock{102,(clicks/L"122.wav").wstring()};
        {
            // Detect four actual transients after SoundTouch, in wall time.
            PlaybackReader stretched(tock);
            std::vector<float> pcm(6*Audio::rate);
            PlaybackSpeed tempo;tempo.tempo=120./122;
            VERIFY(stretched.pull(pcm.data(),3*Audio::rate,tempo)==3*Audio::rate);
            for(int i=0;i<4;i++){
                auto expected=int((.1/tempo.tempo+i*.5)*Audio::rate);
                int distance=Audio::rate;
                for(int j=expected-3000;j<=expected+3000;j++)
                    if(std::abs(pcm[2*j])>.12f){distance=std::abs(j-expected);break;}
                printf("Click %d error %.2f ms\n",i,distance/48.);
                VERIFY(distance<=1920);
            }
        }
        fx.fade=4;fx.beatMix=true;engine.update(fx);
        engine.load(tick,tock,10);
        bool matched=false;
        for(int i=0;i<500&&engine.current==101;i++){
            matched|=engine.transition==2;Sleep(20);
        }
        VERIFY(matched&&engine.current==102&&engine.position>3.3&&engine.playbackRate<1.);
        for(int i=0;i<160&&engine.playbackRate!=1.;i++)Sleep(20);
        VERIFY(engine.playbackRate==1.);
        engine.stop();engine.close();
    }
    MFShutdown();CoUninitialize();return 0;
} catch(MediaError e){printf("Media error %08X\n",unsigned(e.code));return 1;}
