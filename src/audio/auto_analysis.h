#pragma once
#include "audio/audio.h"
#include <numbers>
#include <cmath>

namespace pm::automix {
struct Map {
    AutoOverview view;
    double phase{};
    std::vector<double> drops;
    double period()const{return 60/view.bpm;}
    double next(double at)const{
        for(double t:drops)if(t+16*period()>at)return t;
        return -1;
    }
};

// 5 ms hops at the native mix rate. Keep features, never an entire decoded song.
struct Features {
    static constexpr int hz=200,hop=Audio::rate/hz;
    struct Bin {float energy,low,attack;};
    std::vector<Bin> bins;
    float last{},sub{},power{},treble{},bass{};
    float history[9][3]{};
    int pending{};
    void add(const float* s,unsigned count){
        for(unsigned i=0;i<count;i++){
            float v=.5f*(s[2*i]+s[2*i+1]);
            sub+=.018f*(v-sub);
            power+=v*v;bass+=sub*sub;treble+=(v-last)*(v-last);last=v;
            if(++pending!=hop)continue;
            // Compare adjacent 20 ms envelopes instead of individual 5 ms
            // hops. A sustained bass note can oscillate faster than a hop.
            auto slot=bins.size();
            auto& band=history[slot%9];
            band[0]=std::sqrt(power/hop);band[1]=std::sqrt(bass/hop);band[2]=std::sqrt(treble/hop);
            float flux=0;
            for(int j=0;j<3;j++){
                float now=0,prior=0;
                for(int k=0;k<4;k++){
                    now+=history[(slot+9-k)%9][j];
                    prior+=history[(slot+5-k)%9][j];
                }
                if(now>prior)flux+=std::log((now+.012f)/(prior+.012f));
            }
            bins.push_back({band[0],band[1],std::min(5.f,flux)});
            pending=0;power=bass=treble=0;
        }
    }
    Map analyze(std::stop_token stop={})const{
        Map map;
        auto& view=map.view;
        int n=int(bins.size());
        view.duration=n/double(hz);
        if(n<hz*7)return map;
        std::vector<float> curve(n);
        float peak=0;
        for(int i=2;i<n-5;i++){
            auto& p=view.peaks[size_t(i)*view.peaks.size()/n];
            peak=std::max(peak,bins[i].energy);p=std::max(p,bins[i].energy);
            for(int k=-2;k<=2;k++)curve[i]+=bins[i+k+3].attack*(3-std::abs(k))/9;
        }
        if(peak<.0005f)return map;
        for(float& p:view.peaks)p=std::sqrt(p/peak);

        // Normalized onset autocorrelation with half/double tempo evidence.
        double corr[360]{};
        for(int lag=30;lag<360;lag++){
            if(stop.stop_requested())return {};
            double dot=0,xx=0,yy=0;
            for(int i=lag;i<n;i++){
                float x=curve[i],y=curve[i-lag];
                dot+=x*y;xx+=x*x;yy+=y*y;
            }
            corr[lag]=dot/std::sqrt(xx*yy+1e-20);
        }
        auto at=[&](double p){int k=int(p);return std::lerp(corr[k],corr[k+1],p-k);};
        double best=0,guess=120,avg=0;
        for(int j=700;j<=1840;j++){
            double bpm=j*.1,p=12000/bpm;
            double score=at(p)+.65*at(2*p)+.25*at(p*.5)+.012*std::cos((bpm-120)/40);
            avg+=score;
            if(score>best){best=score;guess=bpm;}
        }
        if(best<.18||best-avg/1141<.055)return map;
        // Resolve fractional BPM over the whole song. Rotate a unit vector
        // per hop to avoid a transcendental call for every sample of the grid.
        double bpm=guess,strength=0;
        for(int j=-80;j<=80;j++){
            if(stop.stop_requested())return {};
            double test=guess+j*.025,angle=test*std::numbers::pi/6000;
            double dx=std::cos(angle),dy=std::sin(angle),x=1,y=0,u=0,v=0,u2=0,v2=0;
            for(float f:curve){
                u+=f*x;v+=f*y;u2+=f*(x*x-y*y);v2+=f*2*x*y;
                double next=x*dx-y*dy;y=x*dy+y*dx;x=next;
            }
            double score=std::hypot(u,v)+std::hypot(u2,v2);
            if(score>strength){strength=score;bpm=test;}
        }
        // In a short window the phase fit can follow a changing accent.
        // Prefer an integer tempo only when both correlation peaks agree.
        auto support=[&](double v){return at(12000/v)+.65*at(24000/v);};
        if(std::abs(bpm-std::round(bpm))<.056||
           (n<30*hz&&support(std::round(bpm))>support(bpm)+.005))bpm=std::round(bpm);

        // Compare alternating accents before interpreting a subdivision as
        // the fundamental. A weaker offbeat should not double a slow track.
        if(bpm>=140||bpm<=92){
            double fast=bpm>=140?bpm:2*bpm,step=12000/fast;
            double strongest=0,balance=0;
            for(int offset=0;offset<step;offset++){
                double even=0,odd=0;
                for(double j=offset;j+step<n-1;j+=step*2){
                    even+=curve[int(std::round(j))];odd+=curve[int(std::round(j+step))];
                }
                if(even+odd>strongest){
                    strongest=even+odd;balance=std::min(even,odd)/std::max(even,odd);
                }
            }
            if(balance>.86)bpm=fast;
            else if(balance<.80)bpm=fast*.5;
        }
        double step=12000/bpm,anchor=0,weight=0;
        for(int offset=0;offset<step;offset++){
            double sum=0;
            for(double j=offset;j<n-5;j+=step){
                int i=int(std::round(j));
                sum+=curve[i]+.4*(bins[i+4].low-bins[std::max(0,i-3)].low);
            }
            if(sum>weight){weight=sum;anchor=offset;}
        }
        if(weight*step/n<.014)return map;
        view.bpm=bpm;map.phase=anchor/hz;
        // Rank sustained, bass-rich sections against their own preceding
        // two bars. A lone loud hit or a steady click track is not a drop.
        std::vector<double> beats;
        double top=0;
        for(double j=anchor;j+step<=n;j+=step){
            double sum=0;
            for(int k=int(std::round(j));k<int(std::round(j+step));k++)
                sum+=bins[k].energy+.9*bins[k].low;
            beats.push_back(sum/step);top=std::max(top,beats.back());
        }
        auto level=[&](int i,int count){
            double sum=0;
            for(int k=0;k<count;k++)sum+=beats[i+k];
            return sum/count;
        };
        std::vector<std::pair<double,double>> choices;
        for(int i=8;i+8<=int(beats.size());i++){
            double before=level(i-8,8),after=level(i,8),lift=after-before;
            if(after<top*.43||lift<top*.09||level(i+4,4)<.62*after)continue;
            double accent=curve[int(std::round(anchor+i*step))];
            double score=(lift+.35*after+.5*(level(i,2)-level(i-2,2)))/top+.06*accent;
            choices.emplace_back(score,(anchor+i*step)/hz);
        }
        std::sort(choices.rbegin(),choices.rend());
        for(auto [score,t]:choices){
            if(score<choices.front().first*.63||map.drops.size()>=6)break;
            if(std::ranges::none_of(map.drops,[&](double v){return std::abs(t-v)<32*map.period();}))
                map.drops.push_back(t);
        }
        std::ranges::sort(map.drops);
        view.drop=map.next(0);
        return map;
    }
};
}
