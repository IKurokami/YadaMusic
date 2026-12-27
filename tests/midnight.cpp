// SPDX-License-Identifier: GPL-3.0-only
#include "ui/year_welcome.h"
#include "audio/midnight.h"
#include "audio/speed.h"
#include <fstream>
#include "audio/dsp.h"
#include <cstdio>
using namespace pm;
using namespace pm::midnight;
#define REQUIRE(x) do{if(!(x)){printf("Failed at %d: %s\n",__LINE__,#x);return 1;}}while(false)

// Polarity inversion separates the two contributions before the output
// limiter. The detector must depend on power, not instantaneous polarity.
static double balance(Plan cue,PlaybackReader& incoming,Reader* backing=nullptr){
    auto forward=std::make_unique<Blend>(),reverse=std::make_unique<Blend>();
    forward->start(cue,0,1);reverse->start(cue,0,1);
    PeakLimiter limiter;
    std::array<float,2048> bed{},inverse{},layer{};
    double a=0,b=0,level=0,peak=0;
    unsigned count=0,seed=123;
    PlaybackSpeed stretch;stretch.tempo=forward->tempo;
    while(forward->remaining()){
        unsigned n=incoming.pull(layer.data(),std::min(forward->remaining(),1024u),stretch);
        if(!n)break;
        if(backing){
            unsigned got=backing->pull(bed.data(),n);
            std::fill(bed.begin()+got*2,bed.end(),0.f);
        }else for(unsigned i=0;i<n;i++){
            // Loud stereo test bed with common bass, midrange and wide noise.
            double t=double(forward->frames+i)/Audio::rate;
            float common=float(.22*std::sin(2*3.14159265*87*t)+.16*std::sin(2*3.14159265*870*t));
            for(int c=0;c<2;c++){
                seed=seed*1664525u+1013904223u;
                bed[2*i+c]=common+.21f*(float(seed>>8)/8388608.f-1);
            }
        }
        for(unsigned i=0;i<n*2;i++)inverse[i]=-bed[i];
        auto first=forward->frames;
        forward->render(bed.data(),layer.data(),n,cue.gain);
        reverse->render(inverse.data(),layer.data(),n,cue.gain);
        for(unsigned i=0;i<n*2;i++){
            double beat=(first+i/2)/forward->beatFrames-Plan::lead;
            if(beat<0||beat>=Plan::body)continue;
            double x=(bed[i]-inverse[i])*.5,y=(bed[i]+inverse[i])*.5;
            a+=x*x;b+=y*y;++count;
        }
        limiter.process(bed.data(),n);
        for(unsigned i=0;i<n*2;i++){
            peak=std::max(peak,std::abs(double(bed[i])));
            level+=double(bed[i])*bed[i];
        }
    }
    if(!count||a<=0||b<=0||peak>.892||!std::isfinite(level))return -100;
    double relative=10*std::log10(b/a);
    printf("Core RMS A %.4f B %.4f B/A %+.2f dB, limited peak %.4f\n",std::sqrt(a/count),std::sqrt(b/count),relative,peak);
    return relative;
}

// Optional offline audition using the same decoder, stretch and limiter.
static bool audition(Plan cue,const Source& track,const Source& second,double at,const wchar_t* path){
    double start=std::max(0.,at-4);
    Reader a(track,start);
    PlaybackReader b(second,cue.from);
    auto mix=std::make_unique<Blend>();
    mix->start(cue,at,1);
    PlaybackSpeed stretch;stretch.tempo=mix->tempo;
    PeakLimiter limiter;
    std::ofstream file(std::filesystem::path(path),std::ios::binary);
    std::array<float,2048> samples{},layer{};
    unsigned lead=unsigned(std::round((at-start)*Audio::rate))+mix->skip;
    unsigned tail=Audio::rate*4;
    while(lead||mix->remaining()||tail){
        auto n=std::min(1024u,lead?lead:mix->remaining()?mix->remaining():tail);
        auto got=a.pull(samples.data(),n);
        std::fill(samples.begin()+got*2,samples.end(),0.f);
        if(lead)lead-=n;
        else if(mix->remaining()){
            if(b.pull(layer.data(),n,stretch)!=n)return false;
            mix->render(samples.data(),layer.data(),n,cue.gain);
        }else{
            if(!got)break;
            tail-=n;
        }
        limiter.process(samples.data(),n);
        file.write(reinterpret_cast<const char*>(samples.data()),2*n*sizeof(float));
    }
    return file.flush().good();
}

int wmain(int argc,wchar_t** argv){
    SYSTEMTIME date{};date.wYear=2026;date.wMonth=12;date.wDay=31;
    date.wHour=23;date.wMinute=59;date.wSecond=59;
    REQUIRE(!newYearsDay(date)&&wakeAfter(date)==1025);
    // A timer firing early must never be treated as proof of midnight.
    for(WORD ms=0;ms<1000;++ms){
        date.wMilliseconds=ms;
        REQUIRE(!newYearsDay(date)&&wakeAfter(date)==1025u-ms);
    }
    date.wYear++;date.wMonth=1;date.wDay=1;
    REQUIRE(newYearsDay(date)&&wakeAfter(date)==26);
    date.wHour=date.wMinute=date.wSecond=date.wMilliseconds=0;
    REQUIRE(newYearsDay(date));
    date.wDay=2;REQUIRE(!newYearsDay(date)&&wakeAfter(date)==3600000);
    Track t;t.title=L"Happy New Year";t.artist=L"ABBA";t.prepare();
    REQUIRE(recording(t));
    t.artist=L"Cover band";t.prepare();REQUIRE(!recording(t));
    t.artist=L"ABBA";t.title+=L" remix";t.prepare();REQUIRE(!recording(t));
    Plan p;p.reliable=true;p.period=.5;p.periodA=.48;
    REQUIRE(p.tempo(1)>1&&p.tempo(1)<1.055&&p.wait(1.90,1)<.03);
    p.periodA=.32;REQUIRE(p.tempo(1)==1);
    p.period=60./132;p.periodA=.6;
    REQUIRE(std::abs(4*p.period/p.tempo(1)-3*p.periodA)<.00001);
    REQUIRE(p.wait(3.7,1)<.61);
    // A late click may reach EOF while the incoming file is still opening.
    EndEcho ending;
    std::array<float,1024> last{};
    last.fill(.35f);
    ending.capture(last.data(),512);
    last.fill(0);
    ending.drain(last.data(),512);
    REQUIRE(last.front()==.35f&&last.back()>0&&last.back()<last.front());
    while(ending.elapsed<ending.limit)ending.drain(last.data(),512);
    last.fill(0);
    ending.drain(last.data(),512);
    REQUIRE(ending.elapsed==ending.limit&&std::ranges::all_of(last,[](float v){return v==0;}));
    PulseWindow stream;
    std::array<float,2*Onsets::hop> pulse{};
    for(int i=0;i<3000;++i){
        pulse.fill(i%120==0?.55f:0.f);
        stream.push(i*.005,1,pulse.data(),Onsets::hop);
    }
    Plan detect;
    stream.align(detect);
    REQUIRE(stream.history.values.size()<=2400&&std::abs(detect.periodA-.6)<.001);
    stream.push(90,1,pulse.data(),Onsets::hop);
    REQUIRE(stream.history.values.size()==1&&stream.history.origin==90);
    auto sample=excerpt();
    REQUIRE(sample.from==0&&sample.reliable&&sample.gain>0);
    REQUIRE(std::abs(sample.period*Plan::total-clipSeconds)<1.e-6);
    automix::Features f;
    REQUIRE(!analyze(f).period);
    for(int i=0;i<12000;i++){
        float x=(i>=3600&&i<5500)||(i>=8000&&i<9900)?.22f:.035f;
        f.bins.push_back({x,x*.45f,i%100==0?2.f:0.f});
    }
    auto plan=analyze(f);
    REQUIRE(plan.period>0&&plan.from>=14&&plan.from<41);
    auto blend=std::make_unique<Blend>();
    plan.periodA=plan.period;
    blend->start(plan,0,1);REQUIRE(blend->matched);
    plan.periodA=plan.period*.69;
    blend->start(plan,0,1);REQUIRE(!blend->matched&&blend->tempo==1);
    plan.periodA=0;
    blend->start(plan,0,1);
    unsigned total=blend->remaining();
    REQUIRE(total>200000&&total<Audio::rate*24);
    double peak=0,delta=0;
    std::array<float,2048> a{},b{};
    while(blend->remaining()){
        unsigned n=std::min(1024u,blend->remaining());
        a.fill(.08f);
        for(unsigned j=0;j<n;j++)b[j*2]=b[j*2+1]=j%80<40?.22f:-.22f;
        blend->render(a.data(),b.data(),n,plan.gain);
        for(unsigned i=0;i<n*2;++i){
            REQUIRE(std::isfinite(a[i]));
            peak=std::max(peak,std::abs(double(a[i])));
            delta+=std::abs(a[i]-.08f);
        }
        if(blend->frames==n)REQUIRE(a[0]==.08f);
        if(!blend->remaining())REQUIRE(std::abs(a[n*2-1]-.08f)<.001f);
    }
    REQUIRE(peak<1&&delta>5000);
    printf("Pass: date, metadata, tempo, cue, %u DSP frames, clean release\n",total);
    if(argc<2)return 0;
    auto com=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
    REQUIRE(SUCCEEDED(MFStartup(MF_VERSION)));
    {
        if(std::wstring_view(argv[1])==L"--excerpt"){
            REQUIRE(argc==3);
            auto clip=std::make_unique<PlaybackReader>(Source{clipId,argv[2]});
            REQUIRE(std::abs(clip->info.duration-clipSeconds)<.02);
            sample.periodA=.6;
            auto level=balance(sample,*clip);
            clip.reset();
            REQUIRE(level>1&&level<13);
            MFShutdown();if(SUCCEEDED(com))CoUninitialize();
            return 0;
        }
        Reader input(Source{1,argv[1]});
        automix::Features song;
        while(auto n=input.pull(a.data(),1024))song.add(a.data(),n);
        auto map=song.analyze();
        auto cue=analyze(song);
        REQUIRE(cue.period>0);
        printf("duration %.3f bpm %.3f phase %.3f cue %.3f body %.3f end %.3f gain %.3f lifts",
            map.view.duration,map.view.bpm,map.phase,cue.from,cue.from+4*cue.period,cue.from+Plan::total*cue.period,cue.gain);
        for(auto v:map.drops)printf(" %.2f",v);
        puts("");
        Reader deckB(Source{2,argv[1]},cue.from);
        Blend mix;mix.start(cue,0,1);
        double rms=0,maximum=0;
        while(mix.remaining()){
            auto n=deckB.pull(b.data(),std::min(1024u,mix.remaining()));
            REQUIRE(n>0);
            a.fill(0);mix.render(a.data(),b.data(),n,cue.gain);
            for(unsigned i=0;i<2*n;i++){maximum=std::max(maximum,std::abs(double(a[i])));rms+=a[i]*a[i];}
        }
        printf("B peak %.3f RMS %.4f\n",maximum,std::sqrt(rms/(mix.frames*2)));
        REQUIRE(rms>1&&maximum<1.5);
        PlaybackReader clip(Source{2,argv[1]},cue.from);
        cue.periodA=60./100;
        double relative=balance(cue,clip);
        REQUIRE(relative>1);
        if(argc>=3){
            double at=argc>3?_wtof(argv[3]):0;
            double origin=std::max(0.,at-40);
            Source track{3,argv[2]};
            Reader scan(track,origin);
            automix::Features local;
            while(local.bins.size()<64*local.hz){
                auto n=scan.pull(a.data(),1024);
                if(!n)break;
                local.add(a.data(),n);
            }
            auto grid=local.analyze();
            cue.periodA=grid.view.bpm?grid.period():0;
            cue.phaseA=origin+grid.phase;
            printf("A %.2f s: %.2f bpm, stretch %.5f, wait %.3f s\n",at,grid.view.bpm,cue.tempo(1),cue.wait(at,1));
            Reader real(track,at+cue.wait(at,1));
            PlaybackReader excerpt(Source{2,argv[1]},cue.from);
            REQUIRE(balance(cue,excerpt,&real)>-100);
            if(argc>=5)REQUIRE(audition(cue,track,Source{2,argv[1]},at,argv[4]));
        }
    }
    MFShutdown();if(SUCCEEDED(com))CoUninitialize();
}
