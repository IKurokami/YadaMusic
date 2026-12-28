#include "audio/decoder.h"
#include "audio/console.h"
#include "audio/dsp.h"
#include "audio/speed.h"
#if YADA_FULL
#include "audio/auto_remix.h"
#endif
#include "models/playback_queue.h"
#include <cstdio>
#include <cstring>
#include <psapi.h>
#include <All.h>
#include <MACLib.h>
using namespace pm;
#define VERIFY(cond) do{ if(!(cond)){std::printf("Failed line %d: %s\n",__LINE__,#cond);return 1;} }while(false)
static int testMasterEnhancements(){
    constexpr unsigned frames=Audio::rate/4;
    auto tone=[](int hz){
        std::vector<float> pcm(frames*2);
        for(unsigned i=0;i<frames;++i){
            pcm[2*i]=.1f*float(std::sin(2*std::numbers::pi*hz*i/Audio::rate));
            pcm[2*i+1]=-.5f*pcm[2*i];
        }
        return pcm;
    };
    auto render=[](std::array<int,4> amount,std::vector<float> pcm){
        // Each enhancement also works with the ten EQ bands switched off.
        Equalizer eq;StudioEq fx;fx.enhance=amount;
        eq.configure(fx);eq.process(pcm.data(),unsigned(pcm.size()/2));
        return pcm;
    };
    auto dry=tone(3000);
    auto bypass=render({},dry);
    VERIFY(!std::memcmp(dry.data(),bypass.data(),dry.size()*sizeof(float)));
    auto gain=[&](int hz){
        auto source=tone(hz),out=render({100,0,0,0},source);
        double inPower=0,outPower=0;
        for(unsigned i=frames;i<2*frames;i+=2){
            inPower+=source[i]*source[i];outPower+=out[i]*out[i];
        }
        return std::sqrt(outPower/inPower);
    };
    VERIFY(gain(3000)>1.4&&std::abs(gain(80)-1)<.02);

    std::vector<float> pulse(frames*2);pulse[0]=pulse[1]=1;
    auto room=render({0,100,0,0},pulse);
    VERIFY(room[0]==1&&room[1]==1);
    float reflections=0,tail=0;
    for(unsigned i=frames/25;i<frames;++i){
        reflections+=std::abs(room[2*i]-room[2*i+1]);
        if(i>frames*9/10)tail+=std::abs(room[2*i])+std::abs(room[2*i+1]);
    }
    VERIFY(reflections>.1f&&tail<.001f);
    VERIFY(render({0,0,100,0},pulse)==pulse);
    auto wide=render({0,0,100,0},dry);
    for(unsigned i=0;i<2*frames;i+=2)
        VERIFY(std::abs((wide[i]+wide[i+1])-(dry[i]+dry[i+1]))<1.e-6f);
    VERIFY(std::abs(wide[4]-wide[5])>1.5f*std::abs(dry[4]-dry[5]));

    auto boosted=render({0,0,0,100},dry);
    VERIFY(boosted[4]>1.5f*dry[4]&&boosted[5]==-.5f*boosted[4]);
    VERIFY(render({0,0,0,100},pulse)==pulse);
    VERIFY(render({-10,0,0,110},dry)==boosted);

    // Repeated per-block configuration must preserve the delay lines and
    // the progress of a live fade. A completed bypass must discard the tail.
    Equalizer eq;StudioEq fx;fx.enhance.fill(100);
    auto split=dry;
    for(unsigned i=0;i<frames;i+=137){
        eq.configure(fx);VERIFY(eq.active());
        eq.process(split.data()+2*i,std::min(137u,frames-i));
    }
    VERIFY(split==render(fx.enhance,dry));
    for(auto sample:split)VERIFY(std::isfinite(sample));
    split=dry;
    for(unsigned i=0;i<frames;i+=113){
        eq.configure({});
        eq.process(split.data()+2*i,std::min(113u,frames-i));
    }
    constexpr unsigned end=2*(Audio::rate/100);
    VERIFY(!eq.active()&&split[4]!=dry[4]);
    VERIFY(!std::memcmp(dry.data()+end,split.data()+end,(dry.size()-end)*sizeof(float)));
    std::vector<float> silence(2*frames);
    eq.configure(fx);eq.process(silence.data(),frames);
    for(auto sample:silence)VERIFY(sample==0);
    return 0;
}
// Read the player's own pre-volume PCM. No active room or system capture
// is needed to distinguish Deck B, the shared sampler tone and Compare.
static int testStudioCompare(){
    Audio output(nullptr);output.volume=0;output.broadcast.active=true;
    auto path=(exeDir()/L"test-signals-beats"/L"karaoke.wav").wstring();
    Source first{81,path},second{82,path};
    first.remix={first.id,801};
    auto local=studioPreset(0);
    local.eq.enabled=true;local.eq.bands[4]=local.eq.bands[5]=-12;
    second.remix={second.id,802,{local,true}};
    Effects defaults;defaults.studio.eq.enabled=true;defaults.studio.eq.bands[5]=9;
    output.update(defaults);
    DjMix desk;desk.token=801;desk.revision=21;desk.second=second;
    desk.runB=desk.holdA=true;desk.cross=100;
    output.perform(std::make_shared<DjMix>(desk));output.load(first);
    auto level=[&]{
        // Drain the producer's prebuffer and all live DSP ramps first.
        constexpr unsigned skip=Audio::rate/5,window=Audio::rate/10;
        auto& pipe=output.broadcast;
        pipe.clear();unsigned read=0;double power=0;
        std::array<float,2048> pcm{};
        for(auto end=now()+3;read<skip+window&&now()<end;){
            unsigned n=pipe.read(pcm.data(),std::min(1024u,skip+window-read));
            if(!n){Sleep(5);continue;}
            for(unsigned i=0;i<n;i++)if(read+i>=skip)
                power+=pcm[2*i]*pcm[2*i]+pcm[2*i+1]*pcm[2*i+1];
            read+=n;
        }
        return read==skip+window?std::sqrt(power/(2*window)):-1.;
    };
    for(int i=0;i<300&&output.deckTime<.1&&SUCCEEDED(output.error);++i)Sleep(10);
    printf("Studio ready: A %.6f B %.6f stamp %u frames %lld status %08X deck error %u\n",
        output.position.load(),output.deckTime.load(),output.deckStamp.load(),output.frames.load(),
        unsigned(output.error.load()),output.deckError.load());
    VERIFY(output.deckTime>=.1&&output.position==0);
    auto compare=[&](bool on){first.remix.compare=on;output.remix(first.remix);return level();};
    auto filtered=level(),dry=compare(true),restored=compare(false);
    printf("Deck B RMS %.4f, Compare %.4f, restored %.4f\n",filtered,dry,restored);
    VERIFY(dry>.135&&dry<.145&&filtered>.01&&filtered<dry*.65&&std::abs(filtered-restored)<.002);
    VERIFY(output.position==0&&output.deckTime>.9&&output.deckStamp==21);

    // Play a pure 1 kHz pad with B stopped and A held. Its gain comes
    // from the shared mix even if A has a different song EQ.
    desk.runB=false;
    auto clip=std::make_shared<std::vector<float>>(Audio::rate*2*4);
    for(size_t i=0;i<clip->size()/2;i++)
        (*clip)[2*i]=(*clip)[2*i+1]=.1f*float(std::sin(2*std::numbers::pi*1000*i/Audio::rate));
    desk.samples[0]=clip;
    first.remix.choice={local,true};output.remix(first.remix);
    output.perform(std::make_shared<DjMix>(desk));
    for(int i=0;i<250&&output.meterB>0;++i)Sleep(10);
    VERIFY(output.meterB==0);
    output.drums=1;
    auto pad=level(),plain=compare(true),back=compare(false);
    printf("Sampler RMS %.4f, Compare %.4f, restored %.4f\n",pad,plain,back);
    VERIFY(plain>.04&&plain<.045&&pad>0&&std::abs(20*std::log10(pad/plain)-9)<.15&&std::abs(back-pad)<.002);
    output.stop();return 0;
}
#if YADA_FULL
static int testTempoStorage(Source song){
    using namespace automix;
    wchar_t path[MAX_PATH]{};
    VERIFY(GetTempFileNameW(exeDir().c_str(),L"bpm",0,path));
    struct Cleanup {const wchar_t* file;~Cleanup(){DeleteFileW(file);}} cleanup{path};
    TempoStorage storage{path,[](auto work){work();}};
    PlaybackReader reader(song);
    std::atomic<std::shared_ptr<const AutoOverview>> view;
    Layer first;
    auto start=std::chrono::steady_clock::now();
    first.update(reader,false,0,view,storage);
    if(!first.ready)VERIFY(view.load()&&view.load()->reading);
    for(int i=0;!first.ready&&i<2000;i++){
        Sleep(1);
        first.update(reader,false,0,view,storage);
    }
    auto scanned=std::chrono::steady_clock::now();
    VERIFY(first.ready&&std::abs(first.part.map.view.bpm-120)<.1&&!view.load()->reading);
    first.suspend();
    auto original=view.load();
    first.update(reader,false,0,view,storage);
    VERIFY(original==view.load()&&!first.scan);
    Layer restored;
    auto before=std::chrono::steady_clock::now();
    restored.update(reader,false,0,view,storage);
    auto after=std::chrono::steady_clock::now();
    VERIFY(restored.ready&&!restored.scan&&view.load()->bpm==original->bpm);
    VERIFY(view.load()->peaks==original->peaks&&restored.part.map.phase==first.part.map.phase);
    VERIFY(restored.part.map.drops==first.part.map.drops);
    printf("Tempo scan %.2f ms, reopened cache %.2f ms\n",
        std::chrono::duration<double,std::milli>(scanned-start).count(),
        std::chrono::duration<double,std::milli>(after-before).count());
    // A tab change while the profile worker is reading must not queue
    // another scan, lose the pending indication or apply an empty BPM.
    std::function<void()> pending;
    int submitted=0;
    TempoStorage delayed{path,[&](auto work){++submitted;pending=std::move(work);}};
    Layer waiting;
    waiting.update(reader,false,0,view,delayed);
    VERIFY(pending&&view.load()->reading&&!waiting.scan);
    waiting.suspend();
    waiting.update(reader,false,0,view,delayed);
    VERIFY(submitted==1&&view.load()->reading);
    pending();
    waiting.update(reader,false,0,view,delayed);
    VERIFY(waiting.ready&&!view.load()->reading&&view.load()->bpm==original->bpm);
    Layer incoming;
    for(int i=0;!incoming.ready&&i<2000;i++){
        incoming.update(reader,false,1,view,storage);
        if(!incoming.ready)Sleep(1);
    }
    VERIFY(incoming.ready&&!incoming.part.cue.empty()&&reader.frame()==0);
    song.modified++;
    VERIFY(!TempoLookup::start(storage,song,false)->map.view.bpm);
    song.modified--;song.id++;
    VERIFY(!TempoLookup::start(storage,song,false)->map.view.bpm);
    song.id--;
    Source stream{song.id,L"ytm:abcdefghijk"};
    auto remote=TempoLookup::start(storage,stream,true);
    VERIFY(remote&&!remote->map.view.bpm);
    auto live=first.part.map;
    live.phase=32.67;live.drops={12,24};
    remote->save(storage,live);
    auto hit=TempoLookup::start(storage,stream,true);
    VERIFY(hit->map.view.bpm==live.view.bpm&&hit->map.view.streaming&&hit->map.drops.empty());
    VERIFY(std::abs(hit->map.phase-std::fmod(live.phase,2*live.period()))<1e-6);
    VERIFY(!TempoLookup::start(storage,{song.id,L"https://example.invalid/radio"},true));
    // Drive the streaming monitor without any network or output device.
    reader.source=stream;
    Layer resumed;
    resumed.update(reader,true,0,view,storage);
    VERIFY(reader.monitor&&view.load()->streaming&&view.load()->bpm==original->bpm);
    reader.monitor={};resumed.suspend();
    resumed.update(reader,true,0,view,storage);
    VERIFY(reader.monitor&&!view.load()->reading&&view.load()->bpm==original->bpm);
    reader.monitor={};
    // A malformed row must never supply the renderer with invalid timing.
    live.view.bpm=999;
    remote->save(storage,live);
    VERIFY(!TempoLookup::start(storage,stream,true)->map.view.bpm);
    return 0;
}
static int testAutoRemix(){
    auto clicks=exeDir()/L"test-signals-beats";
    Source a{101,(clicks/L"120.wav").wstring()},b{102,(clicks/L"122.wav").wstring()};
    Source c{103,(clicks/L"140.wav").wstring()};
    VERIFY(testTempoStorage(a)==0);
    // A rising phrase at 10 seconds, plus a single loud transient at 4 s.
    automix::Features f;
    std::vector<float> beat(Audio::rate);
    for(int i=0;i<40;i++){
        for(int j=0;j<Audio::rate/2;j++){
            double t=double(j)/Audio::rate;
            auto v=float((i>=20||i==8?.7:.12)*std::sin(345.575*t)*std::exp(-8*t));
            beat[j*2]=beat[j*2+1]=v;
        }
        f.add(beat.data(),Audio::rate/2);
    }
    automix::Layer layer;
    auto& map=layer.part.map;
    map=f.analyze();
    printf("Auto Remix tempo %.2f, drop %.3f s\n",map.view.bpm,map.view.drop);
    VERIFY(std::abs(map.view.bpm-120)<.15&&std::abs(map.view.drop-10)<.06);
    VERIFY(map.drops.size()==1);
    automix::Features silence;
    std::vector<float> zeros(2*Audio::rate);
    for(int i=0;i<18;i++)silence.add(zeros.data(),Audio::rate);
    VERIFY(!silence.analyze().view.bpm);
    AutoRemix opt;opt.mode=AutoRemix::Mashup;
    for(double bpm:{72.,78.,82.,84.,90.,120.,127.,140.,150.,160.,166.,175.,180.}){
        automix::Features ticks;
        ticks.bins.resize(2400);
        for(int k=0;k*6000/bpm<2399;k++){
            float v=k%2?(bpm<90?.63f:0.f):1.f;
            ticks.bins[size_t(std::round(k*6000/bpm))]={v,v,v};
        }
        auto found=ticks.analyze().view.bpm;
        printf("Expected %.0f BPM, measured %.2f\n",bpm,found);
        VERIFY(std::abs(found-bpm)<.3);
        VERIFY(automix::tempo(opt,bpm).rate==1);
        AutoRemix dance;dance.mode=AutoRemix::Vinahouse;
        auto rate=automix::tempo(dance,bpm).rate;
        VERIFY(rate>=1&&rate<=1.25);
    }
    automix::Live live;
    automix::Map online,estimate;
    estimate.view.bpm=154;live.observe(online,estimate,0);
    VERIFY(!online.view.bpm);
    estimate.view.bpm=126.9;live.observe(online,estimate,12);
    estimate.view.bpm=127.2;live.observe(online,estimate,24);
    VERIFY(online.view.bpm==127);
    estimate.view.bpm=80;live.observe(online,estimate,36);
    VERIFY(online.view.bpm==127);
    VERIFY(!automix::canMatch(opt,124./164,1));
    VERIFY(automix::canMatch(opt,120./122,1));
    opt.tempoToken=21;opt.manualBpm=130;
    VERIFY(automix::tempo(opt,120,21).target==130);
    VERIFY(automix::tempo(opt,120,22).target==120);
    opt.mode=AutoRemix::Off;
    VERIFY(opt.manual(21)&&automix::tempo(opt,120,21).rate==1);
    opt.mode=AutoRemix::Vinahouse;
    VERIFY(automix::tempo(opt,120,21).target==130);
    opt.manualBpm=75;
    VERIFY(automix::tempo(opt,72,21).target==150);
    opt.manualMode=AutoRemix::Vinahouse;opt.manualBpm=150;
    opt.mode=AutoRemix::Mashup;
    VERIFY(automix::tempo(opt,72,21).target==75);
    opt.tempoToken=0;opt.manualBpm=0;
    PlaybackReader intro(b),original(b);
    intro.bufferIntro(Audio::rate*16);
    automix::Part next;next.intro(intro.preview,{});
    VERIFY(!next.cue.empty()&&std::abs(next.map.view.bpm-122)<.1&&intro.frame()==0);
    VERIFY(next.map.drops.empty());
    // Decoding an intro for B must not advance the audible source cursor.
    std::vector<float> x(8192),y(8192);
    for(;;){
        auto n=intro.pull(x.data(),4096,{});
        VERIFY(n==original.pull(y.data(),4096,{}));
        VERIFY(!std::memcmp(x.data(),y.data(),2*n*sizeof(float)));
        if(!n)break;
    }
    auto dry=beat;
    layer.render(beat.data(),Audio::rate/2,map.view.drop-2,1,opt,&next);
    VERIFY(beat==dry);
    layer.render(beat.data(),Audio::rate/2,map.view.drop,1,opt,&next);
    VERIFY(beat!=dry);
    opt.drops=false;beat=dry;
    layer.render(beat.data(),Audio::rate/2,map.view.drop,1,opt,&next);
    VERIFY(beat==dry);
    opt.mode=AutoRemix::Vinahouse;
    layer.render(beat.data(),Audio::rate/2,map.view.drop,1,opt);
    VERIFY(beat!=dry&&std::ranges::all_of(beat,[](float v){return std::isfinite(v);}));
    opt.drums=opt.bass=false;beat=dry;
    layer.render(beat.data(),Audio::rate/2,map.view.drop,1,opt);
    VERIFY(beat==dry);
    Audio player(nullptr);player.volume=0;
    Effects fx;fx.automatic.mode=AutoRemix::Vinahouse;
    a.remix={a.id,11};b.remix={b.id,12};c.remix={c.id,13};
    player.update(fx);player.load(a,b,6);
    auto waitFor=[&](auto test,int ms){
        for(int i=0;i<ms/10;i++){
            if(test())return true;
            if(FAILED(player.error))break;
            Sleep(10);
        }
        return test();
    };
    auto has=[&](Id id){auto v=player.overview[1].load();return v&&v->id==id&&v->bpm>0;};
    VERIFY(waitFor([&]{return has(b.id)&&std::abs(player.playbackRate.load()-132./120)<.002;},1800));
    player.setNext(a.id,c);
    VERIFY(waitFor([&]{return has(c.id);},1200));
    player.setNext(a.id,b);
    VERIFY(waitFor([&]{return has(b.id);},1200));
    fx.automatic.mode=AutoRemix::Mashup;player.update(fx);
    VERIFY(waitFor([&]{return player.transition==2&&std::abs(player.playbackRate.load()-1.)<.002;},4000));
    player.update({});
    VERIFY(waitFor([&]{return player.playbackRate==1&&player.transition!=0;},900));
    VERIFY(waitFor([&]{return player.current==b.id;},8800));
    printf("Auto handoff at %.3f s, %u underruns\n",player.position.load(),player.underruns.load());
    VERIFY(player.position>6&&player.prepared==1&&player.transitions==1);
    // A live slider edit survives the remainder of A, including a seek,
    // then expires even when A occurs in the queue again.
    fx.automatic.mode=AutoRemix::Vinahouse;
    fx.automatic.tempoToken=a.remix.token;fx.automatic.manualBpm=144;
    player.update(fx);player.load(a,b,13.5);
    VERIFY(waitFor([&]{return player.current==a.id&&std::abs(player.playbackRate.load()-1.2)<.001;},1500));
    VERIFY(waitFor([&]{return player.current==b.id&&std::abs(player.playbackRate.load()-134./122)<.001;},3300));
    player.stop();player.close();
    return 0;
}
#endif
int wmain(int argc,wchar_t** argv) try {
    VERIFY(!testMasterEnhancements());
    check(CoInitializeEx(nullptr,COINIT_MULTITHREADED));check(MFStartup(MF_VERSION));
#if YADA_FULL
    if(argc==2&&View(argv[1])==L"--auto-remix"){
        auto status=testAutoRemix();MFShutdown();CoUninitialize();return status;
    }
#endif
    if(argc==2&&View(argv[1])==L"--studio"){
        auto status=testStudioCompare();MFShutdown();CoUninitialize();return status;
    }
    auto dir=exeDir()/L"test-signals";
    Source a{10,(dir/L"Sweep.m4a").wstring()},b{11,(dir/L"Pulse.m4a").wstring()};
    // Manual endurance run. Output is muted at the player, never globally.
    if(argc>=4&&View(argv[1])==L"--soak"){
        Audio engine(nullptr);engine.volume=0;
        Source song{1,argv[2]};song.remix={1,1};
        auto seconds=_wtoi(argv[3]);
        auto length=probe(song.path).duration;
        VERIFY(length>4);
        Effects effects;engine.update(effects);
        auto source=[&](int n){
            auto s=song;s.id=s.remix.track=s.remix.token=n;
            return s;
        };
        int index=1,step=0;
        int presets=argc>4?_wtoi(argv[4]):0;
        VERIFY(presets>=0&&presets<=studioPresetCount);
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
                auto p=studioPreset(1+step/50%presets);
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
        StudioEq fx;fx.enabled=true;fx.bands[3]=5;eq.configure(fx);eq.process(samples.data(),Audio::rate);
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
#if YADA_FULL
        {
            Audio decks(nullptr);decks.volume=0;
            Source first=a;first.remix={a.id,101};
            DjMix desk;desk.token=101;desk.revision=12;desk.start=4;
            decks.perform(std::make_shared<DjMix>(desk));
            decks.load(first,{},12.);
            for(int j=0;j<250&&decks.frames<7000;++j)Sleep(10);
            VERIFY(decks.frames>=7000&&!decks.mic.active());
            // A paused seek on B publishes its revision before the decoder is requested.
            desk.second=b;desk.runB=desk.holdA=true;desk.cross=100;
            decks.perform(std::make_shared<DjMix>(desk));
            for(int j=0;j<250&&decks.deckTime<4.2;++j)Sleep(10);
            VERIFY(decks.deckStamp==12&&decks.deckTime>=4.2&&decks.meterB>.001f);
            auto parked=decks.position.load();
            Sleep(145);VERIFY(decks.position==parked&&decks.meterA==0);
            desk.holdA=false;desk.cross=50;
            decks.perform(std::make_shared<DjMix>(desk));
            for(int j=0;j<120&&decks.position<parked+.15;++j)Sleep(10);
            VERIFY(decks.position>=parked+.15&&decks.meterB>.001f&&decks.meterA>.001f);
            auto beforeLoad=decks.deckTime.load();
            // A fresh A token keeps B's revision. The B decoder must resume
            // at its audible position, even when the new A starts paused.
            first.remix.token=desk.token=102;desk.holdA=true;
            decks.perform(std::make_shared<DjMix>(desk));decks.load(first,{},3.);
            for(int j=0;j<250&&decks.deckTime<beforeLoad+.25;++j)Sleep(10);
            VERIFY(decks.deckTime>=beforeLoad+.25&&decks.position==3.&&decks.meterB>.001f);
            decks.stop();
        }
        VERIFY(!testStudioCompare());
#endif
        Audio engine(nullptr);engine.volume=0;
        auto dur=probe(a.path).duration;Effects fx;engine.update(fx);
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
        VERIFY(engine.current==11&&engine.position<.3&&engine.transition==0);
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
#if YADA_FULL
        fx.studio.speed=150;fx.studio.keep=true;engine.update(fx);
        engine.load(a,b,dur-2.4);
        for(int i=0;i<150&&engine.current==a.id&&SUCCEEDED(engine.error);++i)Sleep(20);
        VERIFY(engine.current==b.id&&engine.playbackRate==1.5);
        VERIFY(engine.position<.3&&engine.transition==0);
        engine.update({});
        for(int i=0;i<100&&engine.playbackRate!=1.;++i)Sleep(20);
        VERIFY(engine.playbackRate==1.&&engine.position>0);
        // Changing speed near the end must not skip the next intro.
        engine.update(fx);
        engine.load(a,b,dur-5.5);
        for(int i=0;i<150&&engine.position<dur-4.25&&SUCCEEDED(engine.error);++i)Sleep(20);
        VERIFY(engine.current==a.id&&engine.position>=dur-4.25);
        fx.studio=studioPreset(0);engine.update(fx);
        for(int i=0;i<300&&engine.current==a.id&&SUCCEEDED(engine.error);++i)Sleep(20);
        printf("Late speed change: next at %.3f s\n",engine.position.load());
        VERIFY(engine.current==b.id&&engine.playbackRate==1.);
        VERIFY(engine.position<.3&&engine.transition==0);
        a.remix={a.id,31,{studioPreset(1),true}};a.remix.choice.params.speed=80;
        b.remix={b.id,32,{studioPreset(2),true}};
        engine.update(fx);
        engine.load(a,b,dur-1.35);
        for(int i=0;i<180&&engine.current==a.id;i++)Sleep(20);
        VERIFY(engine.current==b.id&&engine.playbackRate==1.25&&engine.position<.3);
        VERIFY(engine.promoted().token==32&&engine.promoted().choice.params==studioPreset(2));
        // Compare affects only the current reader. Promote B at its own tempo.
        a.remix.compare=true;
        engine.load(a,b,dur-1.55);
        for(int i=0;i<350&&engine.current==a.id;i++)Sleep(10);
        printf("Compare handoff: incoming song at %.3f s\n",engine.position.load());
        VERIFY(engine.current==b.id&&engine.position<.3);
        VERIFY(engine.promoted().choice.params==studioPreset(2)&&!engine.promoted().compare);
        VERIFY(engine.playbackRate==1.25);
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
        engine.update({});
        engine.load(tick,tock,probe(tick.path).duration-2.);
        for(int i=0;i<350&&engine.current==101;i++){
            VERIFY(!engine.transition);Sleep(10);
        }
        VERIFY(engine.current==102&&engine.position<.3&&engine.playbackRate==1.);
#else
        // A Full profile must not change the speed or activate a second deck.
        fx.studio.speed=150;fx.studio.eq.select(1);
        fx.automatic.mode=AutoRemix::Vinahouse;engine.update(fx);
        engine.load(a,b,dur-1.8);
        for(int i=0;i<180&&engine.current==a.id;i++)Sleep(20);
        VERIFY(engine.current==b.id&&engine.playbackRate==1.&&engine.position<.3&&engine.transition==0);
#endif
        engine.stop();engine.close();
    }
    MFShutdown();CoUninitialize();return 0;
} catch(MediaError e){printf("Media error %08X\n",unsigned(e.code));return 1;}
