#pragma once
#include "audio/audio.h"
#include "audio/enhance.h"
#include <numbers>
#include <cmath>
namespace pm {
// Two short, original percussion voices. Construct off the device callback
// and add them just before limiting, bypassing the decoder and effect queue.
class HitSounds {
    static constexpr unsigned frames=Audio::rate/25;
    std::array<std::array<float,frames>,2> sounds{};
    std::array<unsigned,2> cursor{frames,frames};
public:
    HitSounds(){
        for(int key=0;key<2;++key)for(unsigned i=0;i<frames;++i){
            double t=double(i)/Audio::rate;
            double phase=2*std::numbers::pi*(key?988:740)*t;
            double attack=std::min(1.,t*3600);
            sounds[key][i]=float(attack*(.11*std::sin(phase)*std::exp(-165*t)+
                .055*std::sin(phase*2.67)*std::exp(-355*t)));
        }
    }
    void reset(){cursor.fill(frames);}
    void trigger(unsigned keys){
        for(int i=0;i<2;++i)if(keys&(1u<<i))cursor[i]=0;
    }
    void mix(float* stereo,unsigned count,float gain)noexcept{
        for(int key=0;key<2;++key){
            auto n=std::min(count,frames-cursor[key]);
            for(unsigned i=0;i<n;++i){
                float tap=sounds[key][cursor[key]++]*gain;
                stereo[2*i]+=tap;stereo[2*i+1]+=tap;
            }
        }
    }
};

// RBJ peaking filters, transposed direct form II. Runs on the decoder thread.
class Equalizer {
    static constexpr float bandQ=1.6f;
    struct Band {
        double b0=1,b1=0,b2=0,a1=0,a2=0,z1[2]{},z2[2]{};
        bool active=false;
        void configure(float hz,float db,float q) {
            active=std::abs(db)>.001;
            if(!active){z1[0]=z1[1]=z2[0]=z2[1]=0;return;}
            double w=2*std::numbers::pi*hz/Audio::rate;
            double a=std::pow(10.,db/40.),alpha=std::sin(w)/(2*q),scale=1/(1+alpha/a);
            b0=(1+alpha*a)*scale;b1=a1=-2*std::cos(w)*scale;
            b2=(1-alpha*a)*scale;a2=(1-alpha/a)*scale;
        }
        void apply(float* s,unsigned n) {
            if(!active)return;
            for(unsigned i=0;i<n;i++){
                int k=i&1;double x=s[i],y=b0*x+z1[k];
                z1[k]=b1*x-a1*y+z2[k];z2[k]=b2*x-a2*y;s[i]=float(y);
            }
        }
    };
    using Bank=std::array<Band,11>;
    Bank stages{},previous{};
    MasterEnhancements enhancements;
    std::array<float,11> settings{};
    static constexpr unsigned ramp=Audio::rate/100;
    unsigned remaining{};
    bool playing{};

    // Adjacent bells overlap. Match their *combined* gain to each active
    // slider so wide boosts don't pile up (especially the Bass preset).
    static void matchBands(std::array<float,11>& gains){
        static const auto coupling=[]{
            std::array<std::array<double,10>,10> ratios{};
            for(int i=0;i<10;++i)for(int j=0;j<10;++j){
                double w=2*std::numbers::pi*StudioEq::hz[i]/Audio::rate;
                double center=2*std::numbers::pi*StudioEq::hz[j]/Audio::rate;
                double x=2*bandQ*(std::cos(w)-std::cos(center))/(std::sin(w)*std::sin(center));
                ratios[i][j]=x*x;
            }
            return ratios;
        }();
        auto target=gains;
        for(int pass=0;pass<4;++pass){
            for(int i=0;i<10;++i){
                if(!target[i])continue;
                double db=target[i];
                for(int j=0;j<10;++j)if(i!=j&&gains[j]){
                    // Squared RBJ magnitude of bell j at frequency i.
                    double a2=std::pow(10.,gains[j]/20.),x=coupling[i][j];
                    db-=10*std::log10((x+a2)/(x+1/a2));
                }
                gains[i]=std::clamp(float(db),target[i]<0?-12.f:0.f,target[i]>0?12.f:0.f);
            }
        }
    }
public:
    bool active()const{return remaining||settings!=std::array<float,11>{}||enhancements.active();}
    void configure(const StudioEq& fx,float bass=0) {
        enhancements.configure(fx.enhance,playing);
        std::array<float,11> gains{};
        if(fx.enabled)for(int i=0;i<10;++i)gains[i]=std::clamp(fx.bands[i],-12.f,12.f);
        gains[10]=std::clamp(bass,0.f,12.f);
        if(gains==settings)return;
        settings=gains;
        matchBands(gains);
        if(playing){previous=stages;remaining=ramp;}
        for(int i=0;i<10;++i)stages[i].configure(StudioEq::hz[i],gains[i],bandQ);
        // The independent bass control focuses on the kick, leaving low mids clear.
        stages[10].configure(85,gains[10],1.8f);
    }
    void process(float* s,unsigned frames) {
        if(!frames)return;
        playing=true;
        unsigned count=std::min(frames,remaining);
        std::array<float,2*ramp> old;
        if(count){
            std::copy_n(s,2*count,old.begin());
            for(auto& band:previous)band.apply(old.data(),2*count);
        }
        for(auto& band:stages)band.apply(s,2*frames);
        for(unsigned i=0;i<count;++i){
            float t=1-float(--remaining)/ramp;
            for(unsigned ch=0;ch<2;++ch){
                auto at=2*i+ch;
                s[at]=std::lerp(old[at],s[at],t);
            }
        }
        enhancements.process(s,frames);
    }
};

// Four damped combs per channel. Feedback falls 60 dB over decay seconds.
class RemixProcessor {
    struct Delay {
        std::array<float,2400> line{};
        int pos{};
        float low{};
    };
    Delay taps[8];
    struct Filter {
        double a1{},a2{},b0{},b1{},z1[2]{},z2[2]{};
        void tune(double hz,bool high=false){
            double w=2*std::numbers::pi*hz/Audio::rate,c=std::cos(w);
            double alpha=std::sin(w)/std::sqrt(2.),scale=1/(1+alpha);
            b0=(1+(high?c:-c))*.5*scale;b1=(high?-2:2)*b0;
            a1=-2*c*scale;a2=(1-alpha)*scale;
        }
        float sample(float x,int k=0){
            double y=b0*x+z1[k];
            z1[k]=b1*x-a1*y+z2[k];z2[k]=b0*x-a2*y;
            return float(y);
        }
    } midHigh,midLow,water,high,low;
    Equalizer tone;
    unsigned seed=173;
    bool stereo{};
    float center{},submerged{},aged{},gate{},drive{},noise{},cutoff=900;
    float randomSample(){
        seed=1664525u*seed+1013904223u;
        return (float(seed>>8)/8388608.f-1)*1.73205f;
    }
    bool color(float* s,unsigned n,const RemixParams& p,bool mono){
        if(!stereo&&!mono)for(unsigned i=0;i<n;i++)
            if(std::abs(s[2*i]-s[2*i+1])>1e-5f){stereo=true;break;}
        float vocal=p.karaoke&&stereo&&!mono?p.strength*.01f:0;
        float damp=p.water?p.intensity*.01f:0,age=p.vintage?p.intensity*.01f:0;
        if(!vocal&&!age&&!damp&&!center&&!aged&&!submerged)return false;
        float gain=p.drive*.04f,hiss=p.noise<-60?0.f:std::pow(10.f,p.noise/20.f);
        if(!started){center=vocal;aged=age;submerged=damp;drive=gain;noise=hiss;cutoff=float(p.cutoff);}
        midHigh.tune(150,true);midLow.tune(8000);high.tune(120,true);low.tune(6000);
        float lastCenter=center,lastAge=aged,lastDamp=submerged,lastDrive=drive,lastNoise=noise,lastHz=cutoff;
        for(unsigned i=0;i<n;i++){
            float t=std::min(1.f,(i+1)/960.f);
            center=std::lerp(lastCenter,vocal,t);aged=std::lerp(lastAge,age,t);
            submerged=std::lerp(lastDamp,damp,t);drive=std::lerp(lastDrive,gain,t);noise=std::lerp(lastNoise,hiss,t);
            if(i%32==0){cutoff=std::lerp(lastHz,float(p.cutoff),t);water.tune(cutoff);}
            auto x=s+2*i;
            float mid=midLow.sample(midHigh.sample((x[0]+x[1])*.5f))*center;
            auto peak=std::max(std::abs(x[0]),std::abs(x[1]));
            gate=std::max(gate*.998f,std::min(1.f,peak*500));
            for(int k=0;k<2;k++){
                float v=x[k]-mid;
                v=std::lerp(v,water.sample(v,k),submerged);
                float narrow=low.sample(high.sample(v,k),k);
                float warm=drive>0?std::tanh(narrow*(1+drive))/(1+.65f*drive):narrow;
                if(noise&&peak>1.e-7f)warm+=randomSample()*noise*gate;
                x[k]=std::lerp(v,warm,aged);
            }
        }
        if(!center)midHigh=midLow={};
        if(!submerged)water={};
        if(!aged){high=low={};gate=0;}
        return true;
    }
    float wet{},depth{},feedback[8]{};
    double phase{};
    bool orbit(float* s,unsigned count,const RemixParams& p){
        float target=p.orbit?p.depth*.01f:0;
        if(!started)depth=target;
        if(!depth&&!target)return false;
        float step=(target-depth)/960;
        double delta=2*std::numbers::pi*p.hz/4800000.;
        for(unsigned i=0;i<count;i++){
            if(i<960)depth+=step;
            float pan=float(std::sin(phase))*std::clamp(depth,0.f,1.f);
            s[2*i]*=std::sqrt(1-pan);s[2*i+1]*=std::sqrt(1+pan);
            phase+=delta;
            if(phase>=2*std::numbers::pi)phase-=2*std::numbers::pi;
        }
        if(count>=960)depth=target;
        return true;
    }
    bool started{};
public:
    float pan()const{return float(std::sin(phase))*depth;}
    bool needsStereo()const{return !stereo;}
    bool process(float* samples,unsigned frames,const RemixParams& p,bool mono=false){
        auto processed=color(samples,frames,p,mono);
        processed|=reverb(samples,frames,p);
        processed|=orbit(samples,frames,p);
        // Each reader owns its filter and delay history, even during overlap.
        tone.configure(p.eq,p.overrideBass?float(p.bass):0.f);
        processed|=tone.active();
        tone.process(samples,frames);
        started=true;return processed;
    }
private:
    bool reverb(float* samples,unsigned frames,const RemixParams& p){
        float target=p.wet*.01f;
        if(!started){wet=target;}
        if(!target&&!wet)return false;
        constexpr int lengths[]{1423,1559,1789,2203,1481,1613,1867,2293};
        float targetFeedback[8],delta[8];
        for(int k=0;k<8;k++){
            targetFeedback[k]=std::pow(.001f,lengths[k]/(4800.f*p.decay));
            if(!wet||!started)feedback[k]=targetFeedback[k];
            delta[k]=(targetFeedback[k]-feedback[k])/960;
        }
        auto step=(target-wet)/960;
        for(unsigned i=0;i<frames;i++){
            if(i<960)wet+=step;
            for(int ch=0;ch<2;ch++){
                auto& x=samples[2*i+ch];
                float sum=0;
                for(int k=ch*4;k<ch*4+4;k++){
                    auto& d=taps[k];auto& sample=d.line[d.pos];
                    sum+=sample;d.low+=.72f*(sample-d.low);
                    if(i<960)feedback[k]+=delta[k];
                    else feedback[k]=targetFeedback[k];
                    sample=x+feedback[k]*d.low;
                    if(++d.pos==lengths[k])d.pos=0;
                }
                x=std::lerp(x,sum*.25f,wet);
            }
        }
        if(frames>=960||std::abs(wet-target)<1e-6f)wet=target;
        if(!wet)for(auto& d:taps)d={};
        return true;
    }
};

// Stereo-linked lookahead after volume, ReplayGain and crossfade. A peak
// in either channel requests the same attenuation for both. Each request
// covers the current and next window, so the moving average reaches the
// required gain by the time that sample leaves the delay line.
class PeakLimiter {
public:
    static constexpr unsigned delay=Audio::rate/500; // 2 ms
    static constexpr float ceiling=.89125094f; // -1 dBFS for reconstructed peaks
private:
    struct Frame {float left{},right{},gain=1;};
    std::array<Frame,delay> buffer{};
    unsigned index{};
    float current=1,previous=1,envelope=1;
    double sum=delay;
public:
    void process(float* samples,unsigned frames,bool processed=true)noexcept{
        constexpr float release=1.f/(Audio::rate*.080f);
        const float limit=processed?ceiling:1.f;
        for(unsigned i=0;i<frames;++i){
            auto& l=samples[2*i];auto& r=samples[2*i+1];
            float peak=std::max(std::abs(l),std::abs(r));
            if(peak>limit)current=std::min(current,limit/peak);
            envelope=std::min({current,previous,envelope+std::max(1.e-7f,(1-envelope)*release)});
            auto& saved=buffer[index];
            sum+=double(envelope)-saved.gain;
            float gain=float(sum/delay);
            float left=saved.left*gain,right=saved.right*gain;
            saved={l,r,envelope};
            l=std::clamp(left,-1.f,1.f);r=std::clamp(right,-1.f,1.f);
            if(++index==delay){index=0;previous=current;current=1;}
        }
    }
};
}
