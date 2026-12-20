#include "rhythm/session.h"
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
    require(s.next==3&&s.combo==0&&s.counts[0]==1,"early release");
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
    require(generate(input,{40,0,0,100}).holds>20,"sustained bias");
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
    std::puts("Rhythm tests passed");
}
