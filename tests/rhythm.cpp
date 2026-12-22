#include "rhythm/session.h"
#include "rhythm/clock.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>
using namespace pm::rhythm;

namespace {
void require(bool ok,const char* what){
    if(!ok){std::fprintf(stderr,"Failed: %s\n",what);std::exit(1);}
}
Analysis clicks(double bpm,bool sustain){
    Analyzer analyzer;
    std::array<float,2*973> block;
    int count=0;
    for(int frame=0;frame<48000*24;++frame){
        double t=frame/48000.,phase=std::fmod(std::max(t-.33,0.),60/std::max(1.,bpm));
        double tone=std::sin(6.2831853*196*phase)*std::exp(-phase*55);
        if(sustain)tone+=.14*std::sin(6.2831853*440*t);
        float sample=t<.33||(t>9&&t<12)||bpm==0?0:float(tone);
        block[count++]=sample;block[count++]=sample;
        if(count==int(block.size())){analyzer.feed(block);count=0;}
    }
    analyzer.feed(std::span(block).first(count));
    return analyzer.finish();
}
void playable(const Chart& map){
    Session run;
    for(size_t i=0;i<map.notes.size();++i){
        auto& n=map.notes[i];
        require(n.end>=n.time&&n.number>=1&&n.number<=8,"valid gesture");
        if(i){
            auto& prev=map.notes[i-1];
            double dt=(n.time-prev.end)/map.speed;
            require(dt>=.1099,"recovery time");
            auto delta=distance(prev.tail,n.head);
            require(delta>=2*map.radius&&delta<=1400*dt+.01,"reachable and distinct targets");
            require((n.kind==Kind::PairEnd)==(prev.kind==Kind::PairStart),"linked pairs");
        }
        int key=int(i%2);
        run.key(map,key,true,n.time,n.head);
        for(double t=n.time;t<=n.end;t+=.01){
            auto p=n.at(t);
            require(p.x>=map.radius&&p.y>=map.radius&&p.x<=width-map.radius&&p.y<=height-map.radius,"field bounds");
            run.update(map,t,p);
        }
        run.key(map,key,false,n.end,n.tail);
        require(run.next==i+1&&run.counts[3]==int(i+1),"full combo possible");
    }
}
void judgments(){
    Chart c;
    c.radius=40;c.window=.14;
    c.notes={{1,1,{120,150}},{1.25,1.25,{240,150}},
        {2,3,{180,180},{210,180},{360,180},Kind::Slide}};
    Session s;
    s.key(c,0,true,1,{120,150});
    s.key(c,0,true,1.25,{240,150});
    require(s.next==1,"no repeated key");
    s.key(c,1,true,1.25,{240,150});
    require(s.combo==2,"alternating keys");
    s.key(c,0,false,1.4,{});
    s.key(c,0,true,2,{180,180});
    s.update(c,2.1,{180,180});
    s.key(c,0,false,2.3,{180,180});
    require(s.next==2&&s.holding==0&&!s.tracking,"early release is recoverable");
    s.update(c,2.44,c.notes[2].at(2.44));
    require(s.next==3&&s.combo==0&&s.counts[0]==1,"abandoned slide");
    s={};
    s.key(c,0,true,1,{0,0});
    require(!s.next,"wrong aim");
    s.update(c,1.6,{});
    s.key(c,1,true,2,{180,180});
    s.update(c,2.3,{0,0});
    require(s.counts[0]==3,"late notes and lost contact");
    s={};s.finish(c);
    require(s.accuracy()==0&&s.counts[0]==3,"end of playback");
}
void timing(){
    constexpr Point a{210,240},b{330,240};
    for(double speed:{.7,1.,1.5}){
        Chart c;
        c.radius=40;c.speed=speed;c.window=.14*speed;c.preview=speed;
        auto at=[&](double ms){return 1+ms*.001*speed;};
        c.notes={{1,1,a},{at(170),at(170),b},{at(340),at(340),a}};
        for(int sign:{-1,1})for(double delta:{0.,46.,47.6,49.,94.,95.2,96.,140.,141.}){
            Session s;
            s.key(c,0,true,at(sign*delta),a);
            if(delta>140){
                require(s.next==(sign>0?1:0)&&s.recent().cue==(sign>0?Cue::Late:Cue::Early),
                    "outside the window reports the right direction");
                if(sign>0)require(s.recent(1).time<0&&s.counts[0]==1,"only one late badge and penalty");
            }else{
                auto grade=delta<=47.6?Grade::Perfect:delta<=95.2?Grade::Great:Grade::Good;
                require(s.next==1&&s.last==grade&&s.recent().timed(),"symmetric grades and inclusive window");
                require(std::abs(s.recent().error/speed-sign*delta*.001)<1e-7,"real timing error");
            }
        }
        Session s;
        s.key(c,0,true,at(-190),a);
        s.key(c,1,true,at(-100),{});
        require(s.next==0&&s.recent().cue==Cue::Aim,"off-target press is recoverable");
        s.key(c,0,false,at(-90),a);
        s.key(c,0,true,at(120),a);
        require(s.next==1&&s.combo==1&&s.last==Grade::Good,"late re-aim after early and stray taps");
        s.key(c,1,false,at(135),b);
        s.key(c,1,true,at(165),b);
        require(s.combo==2&&s.counts[3]==1&&s.recent(1).grade==Grade::Good,
            "two hits have independent feedback");
        s={};
        s.key(c,0,true,at(-130),a);
        require(s.canImprove(c,1.)&&s.score==40,"early hit already credited");
        s.key(c,1,true,at(-72),a);
        require(s.score==75&&s.combo==1&&s.last==Grade::Great,"correction credits only score difference");
        s.key(c,0,false,at(-50),a);
        s.key(c,0,true,at(2),a);
        require(s.score==100&&s.combo==1&&s.best==1&&s.next==1&&s.accuracy()==100&&
            s.counts==std::array{0,0,0,1}&&s.recent().cue==Cue::Improved,"correction replaces grade once");
        s.key(c,0,false,at(9),a);
        s.key(c,0,true,at(10),a);
        require(s.next==1&&s.score==100&&!s.canImprove(c,at(10))&&s.recent().cue==Cue::Improved,
            "extra press cannot farm points or call a perfect hit off target");
        require(s.improvements==2&&std::abs(s.timingSum/speed-.002)<1e-7,"timing average replaces the old grade");
        s={};
        auto edge=a+Point{45,0};
        s.key(c,0,true,at(128),edge);
        s.key(c,0,false,at(143),a);
        require(s.next==0&&s.retryUntil==c.notes[1].time,"late near miss gets a retry only until the next beat");
        s.key(c,1,true,at(160),a);
        require(s.last==Grade::Good&&s.score==40&&s.next==1&&s.retryUntil<0,"late correction is one good tap");
        s.key(c,0,true,at(170),b);
        require(s.next==2&&s.combo==2&&s.last==Grade::Perfect,"late correction does not block next target");
        s={};
        s.key(c,0,true,at(130),edge);
        s.key(c,1,true,at(168),edge);
        s.key(c,0,false,at(169),a);
        s.key(c,0,true,at(175),a);
        require(s.next==1&&s.counts[0]==1&&!s.score,"cannot refresh grace by spamming");
        s={};
        s.key(c,0,true,at(125),{});
        s.key(c,1,true,at(155),a);
        require(s.next==1&&s.counts[0]==1,"distant presses do not extend the timing window");
        s={};
        s.key(c,0,true,at(125),b);
        require(s.next==2&&s.counts[0]==1&&s.counts[3]==1&&s.combo==1,"old window cannot block next target");
        s.key(c,1,true,at(340),a);
        require(s.combo==2&&s.score==201,"resume stream immediately");
        s={};
        c.notes.clear();
        for(int i=0;i<256;++i)c.notes.push_back({at(i*112),at(i*112),i%2?b:a});
        for(int i=0;i<256;++i){
            int key=i%2;
            double ms=i*112+(i%5-2)*12;
            s.key(c,key,true,at(ms),c.notes[i].head);
            s.key(c,key,true,at(ms+1),c.notes[i].head);
            s.key(c,key,false,at(ms+8),c.notes[i].head);
        }
        require(s.next==256&&s.combo==256&&s.events==256&&s.accuracy()==100&&s.recent(23).note==232,
            "alternating stream and bounded feedback history");
    }
}
void holds(){
    for(double speed:{.7,1.,1.5})for(auto kind:{Kind::Hold,Kind::Slide,Kind::Reverse}){
        Chart c;
        c.radius=35;c.window=.14*speed;c.speed=speed;
        auto at=[&](double seconds){return 1+seconds*speed;};
        Point a{240,230},b{440,180};
        c.notes={{1,at(1),a,{330,120},kind==Kind::Slide?b:a,kind,1,b}};
        auto& n=c.notes.front();
        auto point=[&](double t){return n.at(at(t));};
        require(distance(point(0),n.head)<.001&&distance(point(1),n.tail)<.001,"hold endpoints");
        if(kind==Kind::Reverse)require(distance(point(.5),n.turn)<.001,"reverse turn");
        for(int hz:{24,60,144,240}){
            Session s;
            auto edge=[&](int k,bool press,double t){s.key(c,k,press,at(t),point(t));};
            edge(0,true,-.02);
            for(int i=0;i<hz;++i){
                if(i==hz/4){edge(0,false,.25);edge(1,true,.35);}
                if(i==hz/2){s.suspend();s.down[1]=true;}
                if(i==hz*3/4){edge(0,true,.75);edge(1,false,.75);}
                double t=double(i)/hz;
                if(t>=.25&&t<.35)continue;
                s.update(c,at(t),point(t));
            }
            edge(0,false,.999);
            require(s.next==1&&s.score==100&&s.counts[3]==1&&s.recent().cue==Cue::Tail,
                "regrip, suspend, swap keys and complete at different rates");
        }
        Session s;
        s.key(c,0,true,at(-.135),point(0));
        s.key(c,1,true,at(-.01),point(0));
        require(s.recent().cue==Cue::Improved&&s.next==0&&s.score==0,"can repair an early hold head");
        s.key(c,0,false,at(.01),point(.01));
        for(int i=2;i<=100;++i)s.update(c,at(.01*i),point(.01*i));
        require(s.improvements==1&&s.combo==1&&s.score==100&&std::abs(s.timingSum/speed+.01)<1e-7,
            "hold scores its final head once, including after handover");
        s={};
        s.key(c,0,true,at(0),point(0));
        s.key(c,0,false,at(.25),point(.25));
        s.key(c,0,true,at(.39),point(.39));
        require(s.counts[0]==1&&s.next==1&&s.holding<0,"grace has a limit");
        s={};
        s.key(c,0,true,at(0),point(0));
        for(int i=1;i<=100;++i)s.update(c,at(.01*i),i>=30&&i<38?Point{}:point(.01*i));
        require(s.counts[3]==1,"short detour returns to the path");
    }
}
void clocks(){
    for(double speed:{.7,1.,1.5})for(int hz:{60,144,200,360}){
        PlayClock clock;
        double last=0,maxError=0,maxJitter=0;
        int frozen=0;
        for(int i=0;i<hz*30;++i){
            double real=double(i)/hz;
            int block=int(real*100);
            double end=(block+3)*.01;
            double jitter=(block%5-2)*.0006;
            clock.sync(10+real,end*speed,10+end+jitter,speed);
            double source=clock.advance(10+real,speed);
            if(i>hz){
                maxError=std::max(maxError,std::abs(source/speed-real));
                maxJitter=std::max(maxJitter,std::abs((source-last)/speed-1./hz));
                frozen+=source==last;
                require(std::abs(clock.event(10+real-.047,speed)/speed-real+.047)<.002,
                    "queued press preserves original timestamp");
            }
            last=source;
        }
        require(maxError<.002&&maxJitter<.001&&frozen==0,"continuous output between jittery audio blocks");
        auto stopped=clock.advance(41,speed);
        require(clock.advance(42,speed)==stopped&&clock.event(41.8,speed)==stopped&&
            (stopped-last)/speed<=.031,"cannot run ahead of buffered sound");
        clock.sync(43,stopped+.03*speed,43.03,speed);
        require(std::abs(clock.advance(43.01,speed)-stopped-.01*speed)<1e-6,"resume without consuming silence");
    }
}
void skills(const Analysis& song){
    auto compare=[&](Options opt,Skill skill){
        opt.weights[skill]=0;
        auto low=generate(song,opt);
        opt.weights[skill]=100;
        auto high=generate(song,opt);
        playable(low);playable(high);
        std::printf("Skill %d low/high %d/%d\n",int(skill),low.measured[skill],high.measured[skill]);
        require(high.measured[skill]>low.measured[skill],"skill weighting changes measured demand");
    };
    compare({35,100,0,0},Jumps);
    compare({80,100,0,0},Flow);
    compare({55,100,0,0},Bursts);
    compare({75,100,0,0},Stamina);
    compare({60,55,20,30},Sliders);
    Analysis syncopated{25,100};
    for(int i=1;i<40;++i){
        syncopated.accents.push_back({i*.6,0,1,0,1});
        syncopated.accents.push_back({i*.6+.25,0,.28f,0,0});
    }
    Options beatOnly{80,100,0,0},offbeat=beatOnly;
    beatOnly.weights[Fingers]=0;offbeat.weights[Fingers]=100;
    require(generate(syncopated,offbeat).measured[Fingers]>generate(syncopated,beatOnly).measured[Fingers],
        "finger control favours syncopation");
    // A steady four-on-the-floor groove with half beats and held sounds.
    // Check that a mixed map responds even when the beat is too slow for
    // a long stream and faster notes could all be played at equal spacing.
    Analysis groove{61,128};
    for(int i=0;i<250;++i)
        groove.accents.push_back({1+i*60./256,.8,i%2?.66f:.94f,.2f,i%2?0.f:1.f});
    for(auto skill:{Stamina,Fingers}){
        Options low{50},high=low;
        low.weights[skill]=0;high.weights[skill]=100;
        auto steady=generate(groove,low),varied=generate(groove,high);
        playable(steady);playable(varied);
        require(varied.measured[skill]>steady.measured[skill],"mixed groove reacts to weight");
    }
    Chart varied;
    varied.radius=36;varied.preview=.85;
    for(int i=0;i<18;++i)varied.notes.push_back({.25*i,.25*i,{float(100+100*(i%5)),230}});
    evaluate(varied);
    require(varied.measured[Fingers]==0,"constant spacing");
    require(varied.measured[Bursts]==0,"long stream is not a burst");
    for(size_t size:{4,5,9,10}){
        auto shortRun=varied;
        shortRun.notes.resize(size);
        evaluate(shortRun);
        require(shortRun.measured[Bursts]==(size>=5&&size<=9?100:0),"burst group size");
    }
    for(size_t i=1;i<varied.notes.size();i+=2)varied.notes[i].end=varied.notes[i].time+=.075;
    evaluate(varied);
    require(varied.measured[Fingers]>40&&varied.peak>=varied.effort,"irregular rhythm");
}
// Optional local benchmark. Input is raw 48 kHz stereo f32le and an
// independently mapped song. The reference is only read after analysis.
void benchmark(int argc,char** argv){
    Analyzer analyzer;
    std::ifstream audio(argv[1],std::ios::binary);
    require(bool(audio),"open PCM");
    std::array<float,8192> buffer;
    while(audio.read(reinterpret_cast<char*>(buffer.data()),sizeof(buffer))||audio.gcount())
        analyzer.feed(std::span(buffer).first(audio.gcount()/sizeof(float)));
    auto result=analyzer.finish();
    std::printf("%.2fs  %.2f BPM  confidence %.3f  %zu accents\n",result.duration,result.bpm,result.confidence,result.accents.size());
    // Isolate each preference, keeping the music and remaining controls fixed.
    // Individual songs need not have enough accents for every skill.
    constexpr const char* names[]{"Jumps","Flow aim","Bursts","Stamina","Finger control","Slider tech"};
    for(int skill=0;skill<SkillCount;++skill){
        std::printf("%s at level 50:",names[skill]);
        for(int weight:{0,50,100}){
            Options opt{50};
            opt.weights[skill]=weight;
            auto map=generate(result,opt);
            playable(map);
            std::printf(" %d->%d",weight,map.measured[skill]);
        }
        std::puts("");
    }
    for(int i=2;i<argc;++i){
        std::ifstream file(argv[i]);
        std::string line;
        bool objects=false;
        std::vector<double> times;
        while(std::getline(file,line)){
            if(line.starts_with("["))objects=line.starts_with("[HitObjects]");
            if(!objects)continue;
            int x,y,ms,kind;
            char sep;
            std::istringstream row(line);
            if((row>>x>>sep>>y>>sep>>ms>>sep>>kind)&&(kind&3))
                times.push_back(ms*.001);
        }
        require(!times.empty(),"read reference");
        int level=std::min(100,(i-2)*40+10);
        auto map=generate(result,{level});
        playable(map);
        std::vector<double> errors;
        for(auto t:times){
            double nearest=result.duration;
            for(auto& n:map.notes)nearest=std::min(nearest,std::abs(t-n.time));
            errors.push_back(nearest);
        }
        std::sort(errors.begin(),errors.end());
        std::printf("%s  %d/100: %zu taps (%d single, %d pairs, %d holds), %zu/%zu reference heads within 50 ms, median %.1f ms\n",
            argv[i],level,map.notes.size(),map.singles,map.doubles,map.holds,
            size_t(std::upper_bound(errors.begin(),errors.end(),.05)-errors.begin()),times.size(),errors[errors.size()/2]*1000);
        std::printf("effort %d, peak %d at %.2fs; skills",map.effort,map.peak,map.peakAt);
        for(int skill:map.measured)std::printf(" %d",skill);
        std::puts("");
    }
}
}
int main(int argc,char** argv){
    if(argc>1)benchmark(argc,argv);
    for(double bpm:{82.,120.,128.,173.}){
        auto result=clicks(bpm,false);
        std::printf("%.1f BPM detected as %.2f\n",bpm,result.bpm);
        require(std::abs(result.bpm-bpm)<1,"tempo");
        auto chart=generate(result,{40,80,0,20});
        require(chart.notes.size()>15&&chart.holds==0,"percussive taps");
        for(auto& n:chart.notes){
            require(n.time<=9.02||n.time>=11.98,"no notes in silence");
            require(std::abs(std::remainder(n.time-.33,60/bpm))<.025,"onset alignment");
        }
    }
    require(generate(clicks(0,false),{}).notes.empty(),"no fabricated notes");
    require(generate(clicks(120,true),{45,0,0,100}).holds>0,"sustained PCM");
    Analysis input{61,120};
    for(int i=0;i<470;++i)input.accents.push_back({1+i*.125,1.4,i%4?.55f:1.f,i%3?.2f:.5f,i%4?0.f:1.f});
    auto easy=generate(input,{0,100,0,0}),hard=generate(input,{100,100,0,0});
    require(hard.notes.size()>easy.notes.size()*2&&hard.holds==0&&hard.doubles==0,"density control");
    require(generate(input,{40,0,100,0}).doubles>20,"double bias");
    auto sustained=generate(input,{40,0,0,100});
    require(sustained.holds>20&&sustained.stationary&&sustained.reverses&&
        sustained.holds>sustained.stationary+sustained.reverses,"varied sustained gestures");
    skills(input);
    for(int level=0;level<=100;level+=5)for(double speed:{.7,.85,1.,1.5}){
        auto first=generate(input,{level},speed),second=generate(input,{level},speed);
        require(first.speed==speed,"chart must follow remix speed");
        playable(first);
        require(!first.notes.empty()&&first.notes.size()==second.notes.size()&&
                first.notes.back().head.x==second.notes.back().head.x,"repeatability");
        Options extreme{level};
        extreme.weights.fill(100);
        playable(generate(input,extreme,speed));
        extreme.weights.fill(0);
        playable(generate(input,extreme,speed));
    }
    judgments();
    timing();
    holds();
    clocks();
    std::puts("Rhythm tests passed");
}
