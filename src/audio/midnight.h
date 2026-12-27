// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "audio/auto_analysis.h"
#include "audio/beat.h"

namespace pm::midnight {
// Times are in source seconds. Only B is stretched, with pitch preserved.
struct Plan {
    unsigned generation{};
    // A zero-period reservation keeps the last few samples available
    // during asynchronous cue detection when playback is about to end.
    bool pending{};
    double from{},period{},phaseA{},periodA{};
    float gain=1;
    bool reliable{};
    double tempo(double speed)const{
        if(!reliable||!periodA)return 1;
        // 4 incoming beats can cover 3 outgoing beats, or the reverse.
        // Keep the vocal close to its recorded tempo even with distant grids.
        double ratio=period*speed/periodA;
        double best=1,delta=.055;
        for(double subdivision:{1.,.5,2.,4./3.,3./4.}){
            double rate=ratio*subdivision;
            if(std::abs(rate-1)<delta){delta=std::abs(rate-1);best=rate;}
        }
        return best;
    }
    double wait(double at,double speed)const{
        if(!periodA||speed<=0)return 0;
        // Align the arrival of the chorus (including its pickup), not the
        // start of the file. Use the next beat rather than waiting a bar.
        double target=at+lead*period*speed/tempo(speed);
        double grid=phaseA+std::ceil((target-phaseA)/periodA)*periodA;
        return std::clamp((grid-target)/speed,0.,.85);
    }
    static constexpr int lead=4,body=28,tail=4,total=lead+body+tail;
};

// The packaged edit starts at the pickup and already has a known grid.
inline Plan excerpt(){
    Plan cue;
    cue.reliable=true;
    cue.period=60./132;
    cue.gain=1.3334563f;
    return cue;
}

// Prefer a sustained lift whose four-bar energy contour returns later.
inline Plan analyze(const automix::Features& f,std::stop_token stop={}){
    Plan plan;
    auto map=f.analyze(stop);
    if(stop.stop_requested())return {};
    double p=map.view.bpm?map.period():.5;
    int n=int((map.view.duration-map.phase)/p);
    if(n<Plan::total+4)return {};
    std::vector<double> energy(n);
    double peak=0;
    for(int i=0;i<n;++i){
        int a=int((map.phase+i*p)*f.hz),b=std::min(int(f.bins.size()),int((map.phase+(i+1)*p)*f.hz));
        for(int j=a;j<b;++j)energy[i]+=f.bins[j].energy;
        energy[i]/=std::max(1,b-a);
        peak=std::max(peak,energy[i]);
    }
    if(peak<.001)return {};
    auto level=[&](int k,int count){
        double sum=0;
        for(int i=0;i<count;++i)sum+=energy[k+i];
        return sum/count;
    };
    double best=-1;
    int cue=0;
    for(int i=8;i+Plan::body+Plan::tail+2<=n;++i){
        if(stop.stop_requested())return {};
        double section=level(i,16),rise=section-level(i-8,8);
        if(section<peak*.33||level(i+8,8)<section*.58)continue;
        double repeat=0;
        for(int j=i+24;j+16<=n;j+=2){
            if(std::abs(energy[i]-energy[j])>.35*peak)continue;
            double delta=0;
            for(int k=0;k<16;k++)delta+=std::abs(energy[i+k]-energy[j+k]);
            repeat=std::max(repeat,1-delta/(16*section));
        }
        double at=map.phase+i*p;
        bool lift=std::ranges::any_of(map.drops,[&](double t){return std::abs(at-t)<p*.5;});
        double score=(rise+.42*section)/peak+.19*repeat+(lift?.15:0);
        if(score>best){best=score;cue=i;}
    }
    if(!cue)return {};
    plan.reliable=map.view.bpm>0;
    plan.period=p;plan.from=map.phase+(cue-Plan::lead)*p;
    plan.gain=float(std::clamp(.135/level(cue,16),.52,1.65));
    return plan;
}

// Keep only a rolling onset envelope for streams. Starting a preview can
// use the audio that has already passed instead of waiting for ten new seconds.
struct PulseWindow {
    Onsets history;
    double until{},speed{};
    void push(double at,double rate,const float* stereo,unsigned frames){
        if(!frames||rate<=0)return;
        if(std::abs(at-until)>.025||std::abs(speed-rate)>.001){
            history={};history.origin=at;history.values.reserve(2500);speed=rate;
        }
        history.push(stereo,frames);
        until=at+rate*frames/Audio::rate;
        if(history.values.size()>2400){
            history.values.erase(history.values.begin(),history.values.begin()+400);
            history.origin+=2*rate;
        }
    }
    void align(Plan& plan)const{
        if(history.values.size()<400)return;
        auto grid=history.analyze();
        if(grid.reliable()){
            plan.periodA=speed*60/grid.bpm;
            plan.phaseA=history.origin+(grid.phase-history.origin)*speed;
        }
    }
};

// A short, damped bounce covers the time between the last frame of A and
// the arrival of B. It cannot keep playback alive indefinitely on an error.
struct EndEcho {
    static constexpr unsigned span=Audio::rate/4,limit=Audio::rate*2;
    std::vector<std::array<float,2>> samples;
    unsigned head{},elapsed{};
    float gain=1;
    void capture(const float* data,unsigned count){
        if(samples.empty())samples.resize(span);
        for(unsigned i=0;i<count;++i){
            samples[head]={data[2*i],data[2*i+1]};
            head=(head+1)%span;
        }
    }
    void drain(float* out,unsigned count){
        for(unsigned i=0;i<count&&elapsed<limit;++i,++elapsed){
            if(samples.empty())continue;
            unsigned t=elapsed%(span*2);
            unsigned index=(head+(t<span?span-1-t:t-span))%span;
            for(int c=0;c<2;++c)out[i*2+c]=gain*samples[index][c];
            gain*=.99992f;
        }
    }
};

// The outgoing track stays on its own clock. Its filtered transients echo
// into the pickup, then B takes the centre and the bass through the chorus.
struct Blend {
    unsigned frames{},skip{},tap{},cursor{};
    double beatFrames{},tempo{};
    std::array<std::array<float,2>,Audio::rate/2> echo{};
    float low[2]{},bLow[2]{},smooth[2]{},power=.0225f,trim=1;
    bool matched{};
    void start(const Plan& plan,double at,double speed){
        tempo=plan.tempo(speed);
        beatFrames=Audio::rate*plan.period/tempo;
        double ratio=plan.period*speed/tempo;
        if(plan.periodA>0)ratio/=plan.periodA;
        matched=plan.reliable&&plan.periodA>0&&
            std::min({std::abs(ratio-.5),std::abs(ratio-1),std::abs(ratio-2)})<.001;
        skip=unsigned(std::round(plan.wait(at,speed)*Audio::rate));
        tap=std::clamp(unsigned(std::round(.5*beatFrames)),1u,unsigned(echo.size()));
    }
    unsigned remaining()const{
        auto total=unsigned(std::round(beatFrames*Plan::total));
        return total>frames?total-frames:0;
    }
    static float ease(double x){
        float v=float(std::clamp(x,0.,1.));
        return v*v*(3-2*v);
    }
    void render(float* a,const float* b,unsigned n,float gain){
        for(unsigned i=0;i<n;i++,frames++,a+=2,b+=2){
            double beat=frames/beatFrames-Plan::lead;
            // Measure before any ducking. Smooth the boost and freeze it
            // through a silent outro so the incoming phrase stays level.
            float energy=.5f*(a[0]*a[0]+a[1]*a[1]);
            power+=(energy-power)*.00012f;
            if((frames&63)==0&&power>.0001f){
                float target=std::clamp(.68f+2.25f*std::sqrt(power),.78f,1.46f);
                trim+=.006f*(target-trim);
            }
            float build=ease((beat+4)/3.);
            float hit=ease((beat+.22)/.31);
            float back=ease((beat-Plan::body)/Plan::tail);
            float wash=build*(1-hit);
            float wet=build*(1-back);
            float width=1.f+.19f*hit*(1-back);
            float exit=ease((beat-Plan::body+3)/4.);
            // Let the last syllable echo across the return instead of
            // exposing the pickup to the next phrase.
            float release=ease((beat-Plan::body)/2.45);
            float mid=.5f*(a[0]+a[1]),voice=.5f*(b[0]+b[1]);
            // Beat subdivision tightens during the lift. Restrict the roll
            // to the fading outgoing layer, keeping the new vocal intact.
            double ticks=beat*(beat<-2?2:4);
            float gate=wash*.42f*ease((ticks-std::floor(ticks)-.25)*2);
            float drum=1-ease((beat-std::floor(beat))/.28);
            float bed=1-wet*(matched?.48f:.58f);
            float incoming=trim*gain*build*(1-release)*(.74f+.26f*hit);
            float impact=hit*(1-ease(beat/2.))*drum;
            auto delayed=echo[cursor];
            for(unsigned c=0;c<2;c++){
                low[c]+=.016f*(a[c]-low[c]);
                bLow[c]+=.014f*(b[c]-bLow[c]);
                smooth[c]+=.30f*(a[c]-smooth[c]);
                float wide=a[c]-mid;
                float filtered=a[c]-.45f*wet*mid-.78f*wash*low[c];
                float outgoing=bed*filtered*(1-gate)+.09f*wet*wide;
                // On distant grids, hand the bass to B. A's wide texture
                // remains audible without a second kick or competing lead.
                float kick=matched?.14f*drum:.025f;
                outgoing+=kick*wet*(1-wash)*low[c];
                float lead=voice+width*(b[c]-voice)-(.71f*wash+.12f-.44f*impact)*bLow[c];
                float send=(smooth[c]-low[c])*wash*.36f
                          +(b[c]-bLow[c])*gain*exit*.46f*(1-release);
                echo[cursor][c]=send+delayed[1-c]*(.41f+.29f*exit);
                float echoLevel=wet*(.86f+.13f*exit);
                a[c]=outgoing+incoming*lead+delayed[c]*echoLevel;
            }
            cursor=(cursor+1)%tap;
        }
    }
};
}
