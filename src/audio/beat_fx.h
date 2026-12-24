#pragma once
#include "audio/audio.h"
#include "audio/echo_tail.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <numbers>

namespace pm {
// One instance per deck on the producer. All modes reuse the same storage.
// Resetting the cursors invalidates history without clearing a long delay.
class BeatFx {
    enum Mode {Bypass,Echo,Delay,Flanger,Phaser,Trans,Roll,Reverb,Spiral};
    using Frame=std::array<float,2>;
    static constexpr unsigned ramp=Audio::rate/100;
    static constexpr unsigned longest=12*Audio::rate; // four beats at 20 BPM
    static constexpr unsigned capacity=longest+256; // fractional Spiral taps
    std::unique_ptr<Frame[]> line=std::make_unique_for_overwrite<Frame[]>(capacity);
    // Retain the last processed beat for Shift + FX. This separate buffer
    // also works for modulation modes that have no echo delay line.
    EchoTail tail;
    struct State {
        int mode{};
        unsigned cursor{},valid{},period{},nextPeriod{},fade{};
        float amount{},gate=1,decay{};
        double phase{};
        Frame allpass[6]{},damp[4]{};
    } s;

    static Frame blend(Frame a,Frame b,float t){
        return {std::lerp(a[0],b[0],t),std::lerp(a[1],b[1],t)};
    }
    Frame tap(unsigned lag)const{
        if(lag>s.valid)return {};
        return line[(s.cursor+capacity-lag)%capacity];
    }
    Frame fractional(double lag)const{
        unsigned n=unsigned(lag);
        return blend(tap(n),tap(n+1),float(lag-n));
    }
    void advance(unsigned size){
        if(++s.cursor==size)s.cursor=0;
        if(s.valid<size)++s.valid;
    }
    void push(Frame x){
        line[s.cursor]=x;
        advance(capacity);
    }

    // Two overlapping 50 ms grains. Each read head advances one semitone
    // faster than the writer and jumps back only when its window is silent.
    Frame shifted(unsigned lag)const{
        constexpr double sweep=(Audio::rate/20)*.05946309436;
        double t=s.phase;
        auto a=fractional(lag-sweep*(t<.5?t:t-1));
        auto b=fractional(lag-sweep*(t-.5));
        return blend(a,b,float(.5-.5*std::cos(2*std::numbers::pi*t)));
    }
    Frame repeat(Frame x,unsigned period){
        // Crossfade between beat taps on tempo or division changes. Keep
        // the previous pair until its fade finishes during a continuous drag.
        if(!s.fade&&period!=s.period){s.nextPeriod=period;s.fade=ramp;}
        auto echo=tap(s.period);
        auto feedback=s.mode==Spiral?shifted(s.period):echo;
        if(s.fade){
            float t=1-float(--s.fade)/ramp;
            echo=blend(echo,tap(s.nextPeriod),t);
            feedback=s.mode==Spiral?blend(feedback,shifted(s.nextPeriod),t):echo;
            if(!s.fade)s.period=s.nextPeriod;
        }
        if(s.mode==Spiral){
            s.phase+=20./Audio::rate;
            if(s.phase>=1)s.phase-=1;
        }
        // Delay has one clean tap. Echo recirculates at the original pitch.
        // Spiral shifts only the feedback so the first return stays on beat.
        float gain=s.mode==Delay?0.f:s.mode==Echo?.48f:.65f;
        push({x[0]+gain*feedback[0],x[1]+gain*feedback[1]});
        if(s.mode==Delay)return blend(x,echo,.55f);
        return {x[0]+.5f*echo[0],x[1]+.5f*echo[1]};
    }
    Frame modulate(Frame x){
        double phase=s.phase;
        s.phase+=1./s.period;
        if(s.phase>=1)s.phase-=1;
        if(s.mode==Trans){
            // Half-duty rhythmic gate with 2 ms edges.
            constexpr float step=1.f/(Audio::rate/500);
            s.gate+=std::clamp((phase<.5?1.f:0.f)-s.gate,-step,step);
            return {x[0]*s.gate,x[1]*s.gate};
        }
        double wave=std::sin(2*std::numbers::pi*phase);
        if(s.mode==Flanger){
            auto delayed=fractional(114+102*wave); // 0.25 to 4.5 ms
            push({x[0]+.4f*delayed[0],x[1]+.4f*delayed[1]});
            return blend(x,delayed,.5f);
        }
        // Six swept first-order allpasses produce three moving notches
        // when added back to the dry signal.
        float a=float(.97-.10*(1+wave)*(1+wave));
        Frame y=x;
        for(auto& stage:s.allpass)for(int ch=0;ch<2;++ch){
            float out=stage[ch]-a*y[ch];
            stage[ch]=y[ch]+a*out;
            y[ch]=out;
        }
        return blend(x,y,.5f);
    }
    Frame roll(Frame x){
        // Capture exactly one division, then hold it while the deck keeps
        // playing. Round the seam without shortening the repeated interval.
        if(s.valid<s.period)line[s.cursor]=x;
        auto y=line[s.cursor];
        constexpr unsigned splice=Audio::rate/1000;
        unsigned left=s.period-s.cursor;
        if(left<=splice){
            float t=1-float(left-1)/splice;
            y=blend(y,line[0],t*t*(3-2*t));
        }
        advance(s.period);
        return y;
    }
    Frame room(Frame x,float decay){
        // Four damped delay lines per channel. The Householder reflection
        // preserves energy before damping and the sub-unity decay factor.
        constexpr unsigned stride=2048,lengths[]{809,1151,1559,1999};
        s.decay+=std::clamp(decay-s.decay,-.0005f,.0005f);
        Frame wet{};
        for(unsigned ch=0;ch<2;++ch){
            float sum=0;
            for(unsigned k=0;k<4;++k){
                unsigned lag=lengths[k]+ch*23;
                float v=s.valid<lag?0.f:line[k*stride+(s.cursor+stride-lag)%stride][ch];
                auto& low=s.damp[k][ch];
                low+=.52f*(v-low);
                sum+=low;
            }
            for(unsigned k=0;k<4;++k)
                line[k*stride+s.cursor][ch]=x[ch]+s.decay*(s.damp[k][ch]-.5f*sum);
            wet[ch]=.8f*x[ch]+.16f*sum;
        }
        advance(stride);
        return wet;
    }
public:
    bool process(float* stereo,unsigned frames,int effect,int depth,double bpm,double beats,bool release=false){
        if(!stereo||!frames)return false;
        if(effect<Echo||effect>Spiral||depth<=0)effect=Bypass;
        if(!effect&&!s.mode&&!tail.active())return false;
        float* block=stereo;
        if(!std::isfinite(bpm)||bpm<=0)bpm=120;
        if(!std::isfinite(beats))beats=1;
        double length=Audio::rate*60.*std::clamp(beats,.125,4.)/bpm;
        unsigned period=unsigned(std::round(std::clamp(length,double(ramp),double(longest))));
        float target=std::clamp(depth,0,100)*.01f;
        float decay=effect==Reverb?std::exp(-.2f/std::min(6.f,.3f+1.8f*period/Audio::rate)):0;
        for(unsigned i=0;i<frames;++i,stereo+=2){
            if(!s.mode){
                if(!effect)break;
                s.mode=effect;s.period=period;s.decay=decay;
            }
            // Fade through dry on mode changes or a new Roll capture. The
            // ramp, oscillator phase and tap fades all span block boundaries.
            bool change=s.mode!=effect||(effect==Roll&&period!=s.period);
            constexpr float step=1.f/ramp;
            s.amount+=std::clamp((change?0.f:target)-s.amount,-step,step);
            if(!s.amount){s={};continue;}
            Frame x{stereo[0],stereo[1]},wet{};
            switch(s.mode){
            case Echo:case Delay:case Spiral:wet=repeat(x,change?s.period:period);break;
            case Flanger:case Phaser:case Trans:
                if(!change)s.period=period;
                wet=modulate(x);break;
            case Roll:wet=roll(x);break;
            case Reverb:wet=room(x,change?s.decay:decay);break;
            }
            auto out=blend(x,wet,s.amount);
            stereo[0]=out[0];stereo[1]=out[1];
        }
        tail.process(block,frames,effect!=Bypass,release,period);
        return true;
    }
};
}
