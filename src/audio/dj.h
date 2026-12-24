#pragma once
#include "audio/audio.h"
#include "audio/echo_tail.h"
#include <cmath>
#include <numbers>

namespace pm {
struct DjStrip {
    int trim{},high{},mid{},low{},filter{},level=100,echo{};
    bool smart{};
    bool operator==(const DjStrip&)const=default;
};

// One per deck, owned by the producer. The first block starts at the requested
// settings. Later moves take 10 ms, independent of the decoder's block size.
class DjChannel {
    static constexpr unsigned ramp=Audio::rate/100;
    struct Ramp {
        double value{},target{},step{};
        unsigned left{};
        void set(double to,bool first){
            if(to==target)return;
            target=to;
            if(first)value=to;
            step=(target-value)/ramp;
            left=first?0:ramp;
        }
        double next(){
            if(left)value=--left?value+step:target;
            return value;
        }
        bool active(double neutral=0)const{return left||target!=neutral;}
    };

    // A state-variable filter with trapezoidal integrators. Mix the low,
    // band and high outputs back into the dry signal. Only the controls are
    // shared by L/R, so even a moving cutoff cannot leak across channels.
    struct Filter {
        Ramp g,k,low,band,high;
        double z1[2]{},z2[2]{};
        bool active()const{return low.active()||band.active()||high.active();}
        void set(double pole,double damping,double l,double b,double h,bool first){
            if(l||b||h){
                bool tuneNow=first||!active();
                g.set(pole,tuneNow);k.set(damping,tuneNow);
            }
            low.set(l,first);band.set(b,first);high.set(h,first);
        }
        void apply(float* s,unsigned frames){
            if(!active())return;
            for(unsigned i=0;i<frames;++i,s+=2){
                double p=g.next(),d=k.next(),scale=1/(1+p*(p+d));
                double l=low.next(),b=band.next(),h=high.next();
                if(!l&&!b&&!h&&!active()){
                    z1[0]=z1[1]=z2[0]=z2[1]=0;
                    break;
                }
                for(int ch=0;ch<2;++ch){
                    double x=s[ch],hp=(x-(p+d)*z1[ch]-z2[ch])*scale;
                    double bp=z1[ch]+p*hp,lp=z2[ch]+p*bp;
                    z1[ch]=2*bp-z1[ch];z2[ch]=2*lp-z2[ch];
                    s[ch]=float(x+l*lp+b*bp+h*hp);
                }
            }
        }
    } bass,middle,treble,color;
    Ramp trim,fader,wet;
    EchoTail exitEcho;
    DjStrip last;
    bool started{};

    static double pole(double hz){return std::tan(std::numbers::pi*hz/Audio::rate);}
    static double rootGain(int db){return std::pow(10.,std::clamp(db,-60,12)/40.);}
    void configure(const DjStrip& strip){
        constexpr double k=std::numbers::sqrt2;
        double input=strip.trim<=-60?0:rootGain(strip.trim);
        double lo=rootGain(strip.low),mid=rootGain(strip.mid),hi=rootGain(strip.high);
        trim.set(input*input,!started);
        // Shelves at 200 Hz and 5 kHz, with a broad 1 kHz bell (Q = 0.75).
        bass.set(pole(200)/std::sqrt(lo),k,lo*lo-1,k*(lo-1),0,!started);
        double damping=1/(.75*mid);
        middle.set(pole(1000),damping,0,damping*(mid*mid-1),0,!started);
        treble.set(pole(5000)*std::sqrt(hi),k,0,k*(hi-1),hi*hi-1,!started);

        // Sweep logarithmically, blending into dry around the center detent.
        double pos=std::clamp(strip.filter,-100,100)*.01,amount=std::min(1.,std::abs(pos)*12);
        double hz=pos<0?20000*std::pow(300.,pos):20*std::pow(600.,pos);
        color.set(pole(hz),k,pos>0?-amount:0,-k*amount,pos<0?-amount:0,!started);
        wet.set(std::clamp(strip.echo,0,100)*.01,!started);
        last=strip;
    }

    // Half a beat at 60 BPM is the longest tap. Invalidate old samples on
    // bypass without clearing or reallocating the line in the audio loop.
    using Frame=std::array<float,2>;
    static constexpr unsigned capacity=Audio::rate/2;
    std::unique_ptr<Frame[]> line=std::make_unique<Frame[]>(capacity);
    unsigned cursor{},valid{},delay{},nextDelay{},fade{};
    Frame tap(unsigned length)const{
        if(valid<length)return {};
        return line[(cursor+capacity-length)%capacity];
    }
    void echo(float* s,unsigned frames,double bpm){
        if(!std::isfinite(bpm)||bpm<=0)bpm=120;
        unsigned desired=unsigned(std::round(Audio::rate*30./std::clamp(bpm,60.,200.)));
        if(!valid)delay=desired;
        for(unsigned i=0;i<frames;++i,s+=2){
            float mix=float(wet.next());
            if(!mix){valid=fade=0;break;}
            auto repeat=tap(delay);
            // Crossfade taps on tempo changes instead of pitching the repeats.
            if(!fade&&delay!=desired){nextDelay=desired;fade=ramp;}
            if(fade){
                auto other=tap(nextDelay);
                float t=1-float(--fade)/ramp;
                for(int ch=0;ch<2;++ch)repeat[ch]=std::lerp(repeat[ch],other[ch],t);
                if(!fade)delay=nextDelay;
            }
            for(int ch=0;ch<2;++ch){
                line[cursor][ch]=s[ch]+.4f*repeat[ch];
                s[ch]+=.65f*mix*repeat[ch];
            }
            if(++cursor==capacity)cursor=0;
            if(valid<capacity)++valid;
        }
    }
    static void gain(float* s,unsigned frames,Ramp& control){
        for(unsigned i=0;i<frames&&control.active(1);++i,s+=2){
            float scale=float(control.next());
            s[0]*=scale;s[1]*=scale;
        }
    }
public:
    bool process(float* stereo,unsigned frames,const DjStrip& strip,float crossGain,double bpm,
                 float* meter=nullptr,float* monitor=nullptr){
        if(!frames)return false;
        if(!started||strip!=last)configure(strip);
        if(!std::isfinite(crossGain))crossGain=0;
        fader.set(std::clamp(strip.level,0,100)*.01*std::clamp(crossGain,0.f,1.f),!started);
        started=true;
        bool changed=trim.active(1)||fader.active(1)||bass.active()||middle.active()||
                     treble.active()||color.active()||wet.active();
        if(!strip.smart)exitEcho.clear();
        if(!changed&&!meter&&!monitor&&!strip.smart)return false;
        gain(stereo,frames,trim);
        bass.apply(stereo,frames);middle.apply(stereo,frames);treble.apply(stereo,frames);
        color.apply(stereo,frames);
        if(wet.active())echo(stereo,frames,bpm);
        for(unsigned j=0;(meter||monitor)&&j<frames;++j){
            if(meter)*meter=std::max({*meter,std::abs(stereo[2*j]),std::abs(stereo[2*j+1])});
            if(monitor)monitor[j]+=(stereo[2*j]+stereo[2*j+1])*.5f;
        }
        gain(stereo,frames,fader);
        // Keep the dry cue pre-fader. Echo from the outgoing deck must
        // survive a cut, without leaking any newly decoded muted audio.
        if(strip.smart){
            double tempo=std::isfinite(bpm)&&bpm>0?bpm:120.;
            unsigned period=unsigned(std::round(Audio::rate*30./std::clamp(tempo,30.,300.)));
            exitEcho.process(stereo,frames,fader.target>0,true,period);
        }
        return changed;
    }
};
}
