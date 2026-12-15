#include "scroll.h"
#include "groups.h"
#include "overview.h"
#include <cstdio>
#include <cstdlib>
#include <random>
#include <vector>
using namespace pm;
#define VERIFY(cond) do{if(!(cond)){std::printf("Failure at line %d: %s\n",__LINE__,#cond);std::exit(1);}}while(false)

void run(ScrollMotion& s,int hz,double seconds){
    auto frames=int(seconds*hz);
    for(int i=0;i<frames;i++){
        s.advance(1./hz);
        VERIFY(std::isfinite(s.get())&&std::isfinite(s.velocity()));
        VERIFY(s.get()>-119&&s.get()<s.maximum()+119);
    }
    s.advance(seconds-frames/double(hz));
}
void testHz(int hz){
    ScrollMotion a;a.bounds(1400,520,false);
    a.jump(200);
    a.wheel(96,false);VERIFY(a.velocity()==0);
    run(a,hz,.045);
    VERIFY(a.get()>206&&a.get()<246&&a.velocity()>100);
    double v=a.velocity();a.wheel(96,false);
    VERIFY(a.velocity()==v);
    run(a,hz,2);VERIFY(!a.active()&&std::abs(a.get()-392)<.001);
    a.wheel(96,false);run(a,hz,.065);
    auto before=a.get();v=a.velocity();a.wheel(-96,false);
    VERIFY(v==a.velocity()&&before==a.get());
    run(a,hz,.1);VERIFY(a.velocity()<0&&a.get()<before);
    run(a,hz,2);VERIFY(!a.active());
    for(int sign:{1,-1}){
        double edge=sign==1?1400:0;
        a.jump(edge);
        a.wheel(sign*96,false);run(a,hz,.061);
        VERIFY((a.get()-edge)*sign>3);
        auto outside=a.get();
        a.grab();VERIFY(outside==a.get());
        a.drag(sign*50,.016);auto first=a.get();
        a.drag(sign*50,.016);auto second=a.get();
        VERIFY((first-outside)*sign>(second-first)*sign);
        VERIFY((second-edge)*sign<108);
        a.release(.35);run(a,hz,1);
        VERIFY(!a.active()&&a.get()==edge);
        a.wheel(sign*36,true);run(a,hz,.035);
        VERIFY((a.get()-edge)*sign>0);
        run(a,hz,1.5);VERIFY(!a.active()&&a.get()==edge);
        a.jump(edge-40*sign);
        a.grab();a.drag(38*sign,.016);a.release();
        run(a,hz,.035);VERIFY((a.get()-edge)*sign>0);
        run(a,hz,2);VERIFY(!a.active()&&a.get()==edge);
    }
    a.jump(700);
    for(int i=0;i<80;i++){a.wheel(1.25,true);run(a,hz,.006);}
    run(a,hz,1.2);VERIFY(!a.active()&&std::abs(a.get()-800)<.01);
    a.wheel(300,false);run(a,hz,.04);a.grab(true);a.thumb(50);a.release();
    VERIFY(!a.active()&&a.get()==50&&a.velocity()==0);
    a.bounds(1400,520,true);a.wheel(-250,false);VERIFY(!a.active()&&a.get()==0);
    a.grab();a.drag(3000,.02);a.release();VERIFY(a.get()==1400&&!a.active());
    a.bounds(100,520,false);VERIFY(a.get()==100);
    a.reset();a.bounds(0,600,false);a.wheel(300,false);VERIFY(!a.active());
    printf("Gesture trace and boundary tests passed at %d Hz\n",hz);
}
std::vector<double> trace(int hz){
    ScrollMotion m;m.bounds(1100,540,false);
    std::vector<double> result;
    auto sample=[&](double dt){run(m,hz,dt);result.push_back(m.get());result.push_back(m.velocity());};
    m.jump(817);m.wheel(300,false);sample(.04);m.wheel(200,false);
    sample(.06);sample(.08);sample(.11);m.wheel(-130,false);sample(.033);sample(.13);
    m.grab();m.drag(-450,.1);m.release();sample(.13);sample(.052);sample(.16);sample(.24);
    return result;
}
int main(){
    for(float lag:{-.7f,0.f,.7f}){
        auto prev=overview::pose(-2,lag,1);
        for(int i=-1999;i<=2000;++i){
            auto p=overview::pose(i*.001f,lag,1);
            VERIFY(p.x>prev.x&&p.x-prev.x<.0014f);
            VERIFY(std::abs(p.scale-prev.scale)<.00022f&&std::abs(p.y-prev.y)<.025f);
            VERIFY(p.zoom>=0&&std::abs(p.drift)<=1);
            prev=p;
        }
    }
    for(uint32_t origin:{1000u,0xffffffd0u}){
        overview::Swipe swipe;
        for(unsigned i=0;i<=12;i++)swipe.push(origin+i*10,800.f-i*14);
        VERIFY(std::abs(swipe.speed(origin+120,632.f)+1400)<1);
        VERIFY(swipe.speed(origin+200,632.f)==0);
        swipe.push(origin+212,632);swipe.push(origin+212,629);
        VERIFY(swipe.speed(origin+222,637)>0);
    }
    for(float h:{565.f,848.f,1440.f}){
        float prior=0;
        for(int y=0;y<=int(h);++y){
            const float progress=overview::pull(float(y),h);
            VERIFY(progress>=prior&&progress<=1&&progress-prior<=1/(h*.34f)+1.e-6f);
            prior=progress;
        }
        VERIFY(overview::pull(-8,h)==0&&overview::pull(h*.34f,h)>.8f);
    }
    auto settled=overview::pose(0,0,1);
    VERIFY(settled.scale==1&&settled.x==0&&settled.zoom==0&&settled.y==0);
    VERIFY(overview::remainingFocus(3,1,6)==2&&overview::remainingFocus(5,5,6)==4);
    VERIFY(overview::remainingFocus(1,1,4)==1&&overview::remainingFocus(0,1,2)==0);
    auto ref=trace(240);
    for(int hz:{60,75,90,120,144,165,200,240}){
        testHz(hz);auto values=trace(hz);
        for(size_t i=0;i<ref.size();i++){
            if(std::abs(ref[i]-values[i])>.04)printf("Trace mismatch at %zu, %d Hz: %.6f vs %.6f\n",i,hz,ref[i],values[i]);
            VERIFY(std::abs(ref[i]-values[i])<=.04);
        }
    }
    std::mt19937 random(139);
    for(int trial=0;trial<12000;++trial){
        const size_t n=2+random()%11;
        std::array<groups::State,16> states{};
        std::array<groups::Cell,16> layout{};
        float size=float(n*(42+random()%80));
        for(size_t j=0;j<n;j++){
            auto sample=[&](){return (int(random()%1200)-100)*.001f;};
            states[j]={sample(),sample(),sample(),.6f+(random()%130)*.01f,36.f};
        }
        groups::distribute(size,42,trial%2,{states.data(),n},layout);
        VERIFY(layout[0].start==0);
        for(size_t i=0;i<n;i++){
            auto b=layout[i];VERIFY(b.size>35.99f);
            VERIFY(std::min(b.leading,b.trailing)>=2&&std::max(b.leading,b.trailing)<=21);
            if(i)VERIFY(b.start-(layout[i-1].start+layout[i-1].size)>=1.24f);
        }
        VERIFY(std::abs(layout[n-1].start+layout[n-1].size-size)<.001f);
    }
    puts("12,000 connected-group geometries passed.");
}
