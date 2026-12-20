#pragma once
#include "audio/audio.h"
#include <numbers>
#include <cmath>
namespace pm {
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
                double w=2*std::numbers::pi*Effects::hz[i]/Audio::rate;
                double center=2*std::numbers::pi*Effects::hz[j]/Audio::rate;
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
    bool active()const{return remaining||settings!=std::array<float,11>{};}
    void configure(const Effects& fx) {
        std::array<float,11> gains{};
        if(fx.enabled)for(int i=0;i<10;++i)gains[i]=std::clamp(fx.bands[i],-12.f,12.f);
        gains[10]=std::clamp(fx.bass,0.f,12.f);
        if(gains==settings)return;
        settings=gains;
        matchBands(gains);
        if(playing){previous=stages;remaining=ramp;}
        for(int i=0;i<10;++i)stages[i].configure(Effects::hz[i],gains[i],bandQ);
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
