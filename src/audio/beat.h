#pragma once
#include "audio/audio.h"
#include <cmath>

namespace pm {
struct BeatGrid {
    static constexpr int algorithm=1;
    double bpm{},phase{},confidence{};
    int beats{};
    bool reliable()const{return beats>=8&&confidence>=.75&&bpm>0;}
};

// A hop spans 5 ms of decoded stereo, before SoundTouch and the effects.
struct Onsets {
    static constexpr int hop=Audio::rate/200;
    std::vector<float> values;
    double origin{};
    float energy{},previous{};
    unsigned pending{};
    void push(const float* s,unsigned frames){
        for(unsigned i=0;i<frames&&values.size()<6000;i++){
            energy+=std::abs(s[2*i])+std::abs(s[2*i+1]);
            if(++pending!=hop)continue;
            values.push_back(std::max(0.f,energy-previous));
            previous=energy;energy=0;pending=0;
        }
    }
    BeatGrid analyze(std::stop_token stop={})const{
        int n=int(values.size());
        if(n<400)return {};
        auto peak=*std::max_element(values.begin(),values.end());
        if(peak<.004f)return {};
        std::vector<double> envelope(n);
        for(int i=2;i<n-2;i++)for(int j=-2;j<=2;j++)envelope[i]+=values[i+j]*(3-std::abs(j));
        // Normalized autocorrelation. Favor the first fundamental over multiples.
        double best=0;int period=0;
        for(int lag=60;lag<=200;lag++){
            if(stop.stop_requested())return {};
            double dot=0,xx=0,yy=0;
            for(int i=lag;i<n;i++){
                auto x=envelope[i],y=envelope[i-lag];dot+=x*y;xx+=x*x;yy+=y*y;
            }
            double score=dot/std::sqrt(xx*yy+1e-16);
            if(score>best+.012){best=score;period=lag;}
        }
        if(!period||best<.5)return {};
        // Fit the period to the onset positions at sub-hop resolution.
        std::vector<int> hits;
        for(int i=0;i<n;i++){
            if(values[i]<peak*.23f)continue;
            if(!hits.empty()&&i-hits.back()<period/3){
                if(values[i]>values[hits.back()])hits.back()=i;
            }else hits.push_back(i);
        }
        if(hits.size()<8)return {};
        int anchor=hits.front(),matched=0;
        double refined=period;
        for(int seed:hits){
            if(stop.stop_requested())return {};
            double total=0;int pairs=0;
            for(int h:hits){
                auto beats=std::round((h-seed)/double(period));
                if(!beats||std::abs(h-seed-beats*period)>2+std::abs(beats)*.55)continue;
                total+=(h-seed)/beats;++pairs;
            }
            if(!pairs)continue;
            double step=total/pairs;int aligned=0;
            for(int h:hits)if(std::abs(std::remainder(h-seed,step))<=5)++aligned;
            if(aligned>matched){matched=aligned;refined=step;anchor=seed;}
        }
        if(matched<8)return {};
        double first=anchor,last=anchor;
        for(int h:hits)if(std::abs(std::remainder(h-anchor,refined))<=5){
            first=std::min(first,double(h));last=std::max(last,double(h));
        }
        double coverage=matched/std::max(double(hits.size()),1+std::round((last-first)/refined));
        return {12000/refined,origin+first/200,std::clamp(.5*(best+coverage),0.,1.),matched};
    }
};
struct BeatPlan {
    double seconds{},factor=1,release{};
};
inline BeatPlan planBeats(BeatGrid a,BeatGrid b,double durationA,double durationB,
                          double speedA,double speedB,double fade){
    if(!a.reliable()||!b.reliable()||durationA<=0||durationB<=0||fade<=0)return {};
    double ratio=a.bpm*speedA/(b.bpm*speedB),incoming=speedB*ratio;
    if(std::abs(ratio-1)>.04000001||incoming<.7||incoming>1.5)return {};
    auto period=60/(a.bpm*speedA);
    auto window=std::min({fade,durationA/(2*speedA),durationB/(2*incoming)});
    auto first=b.phase/incoming;
    auto until=durationA/speedA-window+first-a.phase/speedA;
    double delay=std::ceil(until/period-1e-8)*period-until;
    double overlap=window-std::max(0.,delay);
    if(overlap<4*period-1.e-6||overlap<first+3*period||delay>period)return {};
    return {overlap,ratio,4*period};
}
}
