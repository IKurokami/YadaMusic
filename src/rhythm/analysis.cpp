#include "rhythm/beatmap.h"
#include <algorithm>
#include <cmath>
#include <complex>
#include <numbers>

namespace pm::rhythm {
namespace {
constexpr int fps=200, size=256;
constexpr double rate=48000;
using Complex=std::complex<float>;
struct Spectrum {
    std::array<float,size> window;
    std::array<Complex,size/2> roots;
    std::array<int,size> reversed{};
    Spectrum(){
        for(int i=0;i<size;++i){
            float phase=2*std::numbers::pi_v<float>*i/size;
            window[i]=.5f-.5f*std::cos(phase);
            if(i<size/2)roots[i]=std::polar(1.f,-phase);
            reversed[i]=reversed[i/2]/2+(i%2)*(size/2);
        }
    }
};

// Sparse autocorrelation of the onset train. Integrating over a few frames
// tolerates live drumming. Check multiple repetitions to reject subdivisions
// and use the longer lags to refine fractional periods.
double tempo(const std::vector<Accent>& peaks,double& confidence){
    if(peaks.size()<4)return 0;
    std::array<double,fps*4+12> ac{};
    double power=0;
    for(size_t i=0;i<peaks.size();++i){
        auto& a=peaks[i];
        power+=a.strength*a.strength;
        for(size_t j=i+1;j<peaks.size();++j){
            int lag=int(std::round((peaks[j].time-a.time)*fps));
            if(lag>=int(ac.size()))break;
            ac[lag]+=a.strength*peaks[j].strength;
        }
    }
    double best=0,period=0;
    for(int p=57*4;p<=fps*4;++p){
        double step=p*.25,score=0;
        for(int k=1;k<=4;++k){
            double center=step*k,spread=2.8+k*.6;
            for(int j=int(center)-10;j<=int(center)+10;++j){
                double z=(j-center)/spread;
                score+=ac[j]*std::exp(-.5*z*z)/k;
            }
        }
        // Weak preference only. Strong evidence for a slow pulse should win.
        auto octave=std::log2(step/(fps*.5));
        score*=1-.16*octave*octave;
        if(score>best){best=score;period=step;}
    }
    confidence=std::clamp(best/(2.08*power+1e-9),0.,1.);
    return confidence<.115?0:period;
}

// Maximise total accent strength minus a penalty for abrupt tempo changes
// (Ellis, Beat Tracking by Dynamic Programming). Restarts after a long rest
// keep a new phrase from inheriting the old phase.
void track(std::vector<Accent>& accents,double period,std::stop_token stop){
    size_t first=0;
    while(first<accents.size()&&!stop.stop_requested()){
        size_t last=first+1;
        while(last<accents.size()&&accents[last].time-accents[last-1].time<2.5)++last;
        int n=int(std::round((accents[last-1].time-accents[first].time)*fps))+1;
        auto frame=[&](size_t i){return int(std::round((accents[i].time-accents[first].time)*fps));};
        std::vector<float> strength(n),score(n);
        std::vector<int> parent(n,-1);
        for(auto i=first;i<last;++i){
            int t=frame(i);
            for(int j=std::max(0,t-6);j<=std::min(n-1,t+6);++j)
                strength[j]=std::max(strength[j],accents[i].strength*(1-std::abs(t-j)/7.f));
        }
        int low=int(.78*period),high=int(1.24*period);
        std::vector<float> cost(high+1);
        for(int d=low;d<=high;++d)cost[d]=float(18*std::pow(std::log(d/period),2));
        int end=0;
        for(int i=0;i<n;++i){
            if(i%4096==0&&stop.stop_requested())return;
            for(int d=low;d<=high&&d<=i;++d){
                float candidate=score[i-d]-cost[d];
                if(candidate>score[i]){score[i]=candidate;parent[i]=i-d;}
            }
            score[i]+=strength[i];
            if(score[i]>score[end])end=i;
        }
        std::fill(strength.begin(),strength.end(),0.f);
        for(int t=end;t>=0;t=parent[t]){
            for(int j=std::max(0,t-10);j<=std::min(n-1,t+10);++j)
                strength[j]=1-std::abs(t-j)/11.f;
        }
        for(auto i=first;i<last;++i)accents[i].pulse=strength[frame(i)];
        first=last;
    }
}
}

void Analyzer::measure(){
    static const Spectrum fft;
    std::array<Complex,size> bins;
    float level=0;
    for(int i=0;i<size;++i){
        float s=samples[(count/4+i)%size];
        level+=s*s;
        bins[fft.reversed[i]]=s*fft.window[i];
    }
    for(int stride=1;stride<size;stride*=2){
        for(int i=0;i<size;i+=2*stride)for(int j=0;j<stride;++j){
            auto a=bins[i+j],b=bins[i+j+stride]*fft.roots[j*(size/2/stride)];
            bins[i+j]=a+b;bins[i+j+stride]=a-b;
        }
    }
    float flux=0,high=0;
    for(int i=1;i<size/2;++i){
        float magnitude=std::log1p(2*std::abs(bins[i]));
        float rise=std::max(0.f,magnitude-previous[i]);
        // Give the small number of low bins a voice next to broad cymbals.
        flux+=rise*(i<6?3.f:i<30?1.45f:1.f);
        if(i>=30)high+=rise;
        previous[i]=magnitude;
    }
    frames.push_back({flux,std::sqrt(level/size),high/(flux+1e-6f)});
}

void Analyzer::feed(std::span<const float> stereo){
    for(size_t i=0;i+1<stereo.size();i+=2){
        sum+=(stereo[i]+stereo[i+1])*.125f;
        ++count;
        if(count%4==0){samples[(count/4-1)%size]=sum;sum=0;}
        if(count%int(rate/fps)==0)measure();
    }
}

Analysis Analyzer::finish(std::stop_token stop){
    Analysis result;
    result.duration=count/rate;
    const int n=int(frames.size());
    if(n<fps||stop.stop_requested())return result;
    float loud=0;
    std::vector<double> cumulative(n+1);
    for(int i=0;i<n;++i){
        loud=std::max(loud,frames[i].level);
        cumulative[i+1]=cumulative[i]+frames[i].flux;
    }
    if(loud<.0001f)return result;
    auto mean=[&](int i,int half){
        int a=std::max(0,i-half),b=std::min(n,i+half+1);
        return float((cumulative[b]-cumulative[a])/(b-a));
    };
    auto& peaks=result.accents;
    for(int i=1;i<n-3;++i){
        if(i%4096==0&&stop.stop_requested())return {};
        const auto& f=frames[i];
        if(f.flux<=frames[i-1].flux||f.flux<frames[i+1].flux)continue;
        float floor=std::max({.05f,mean(i,28)*1.45f,mean(i,150)*.8f});
        float level=std::max(f.level,frames[i+2].level);
        if(f.flux<floor*1.12f||level<loud*.009f)continue;
        // A slide must have a continuous audible bed. Allow brief valleys
        // while measuring it, but never carry a trail across silence.
        int tail=i,quiet=0;
        for(int j=i+1;j<std::min(n,i+fps*2);++j){
            if(frames[j].level<std::max(loud*.018f,level*.23f)){
                if(++quiet>6)break;
            }else{quiet=0;tail=j;}
        }
        auto strength=std::clamp(std::log(f.flux/floor)*.55f,.06f,1.f);
        strength*=std::min(1.f,.55f+2*level/loud);
        // Centre the spectrum at the attack, compensating the analysis window.
        Accent a{std::max(0.,(i+1.)/fps-.008),(tail-i)/double(fps),strength,f.brightness};
        if(!peaks.empty()&&a.time-peaks.back().time<.065){
            if(a.strength>peaks.back().strength)peaks.back()=a;
        }else peaks.push_back(a);
    }
    if(stop.stop_requested())return {};
    double period=tempo(peaks,result.confidence);
    if(period>0){
        result.bpm=60.*fps/period;
        track(peaks,period,stop);
    }
    return result;
}
}
