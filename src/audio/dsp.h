#pragma once
#include "audio/audio.h"
#include <numbers>
#include <cmath>
namespace pm {
// RBJ peaking filters, transposed direct form II. Runs on the decoder thread.
class Equalizer {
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
    Band stages[11];
    float gain=1;
public:
    void configure(const Effects& fx) {
        float maxBoost=0;
        for(int i=0;i<10;i++){
            float db=fx.enabled?std::clamp(fx.bands[i],-12.f,12.f):0;
            maxBoost=std::max(db,maxBoost);stages[i].configure(Effects::hz[i],db,1.414f);
        }
        stages[10].configure(75,fx.bass,.65f);
        gain=std::pow(10.f,-(maxBoost+fx.bass)*.05f);
    }
    void process(float* s,unsigned frames) {
        for(auto& band:stages)band.apply(s,2*frames);
        if(gain!=1)for(unsigned i=0;i<frames*2;i++)s[i]*=gain;
    }
};
}
