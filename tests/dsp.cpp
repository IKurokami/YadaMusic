#include "audio/dsp.h"
#include "audio/beat.h"
#include <cstdio>
using namespace pm;
#define VERIFY(cond) do{if(!(cond)){std::printf("Failed line %d: %s\n",__LINE__,#cond);return 1;}}while(false)

namespace {
std::vector<float> tone(double hz,double amplitude=.04){
    std::vector<float> s(2*Audio::rate);
    for(int i=0;i<Audio::rate;++i){
        s[2*i]=float(amplitude*std::sin(2*std::numbers::pi*hz*i/Audio::rate));
        s[2*i+1]=-.5f*s[2*i];
    }
    return s;
}
double power(const std::vector<float>& s){
    double energy=0;
    for(size_t i=s.size()/2;i<s.size();i+=2)energy+=s[i]*s[i];
    return energy;
}
double response(Effects fx,double hz){
    auto s=tone(hz);
    double before=power(s);
    Equalizer eq;eq.configure(fx);eq.process(s.data(),Audio::rate);
    return 10*std::log10(power(s)/before);
}
}
int main(){
    {
        constexpr unsigned n=Audio::rate/20;
        HitSounds hits;
        std::vector<float> z(2*n),x(2*n),pair(2*n),silence(2*n);
        hits.trigger(1);hits.mix(z.data(),n,1);
        hits.trigger(2);hits.mix(x.data(),n,1);
        VERIFY(z!=x&&z!=silence&&x!=silence);
        hits.trigger(3);
        for(unsigned i=0;i<n;i+=137)hits.mix(pair.data()+2*i,std::min(n-i,137u),.5f);
        for(unsigned i=0;i<2*n;i+=2){
            VERIFY(pair[i]==pair[i+1]&&std::abs(pair[i])<.17f);
            VERIFY(std::abs(pair[i]-.5f*(z[i]+x[i]))<1e-6f);
            if(i>=2*Audio::rate/25)VERIFY(pair[i]==0);
        }
        hits.trigger(3);hits.mix(silence.data(),100,0);
        hits.reset();hits.mix(silence.data(),n,1);
        VERIFY(std::all_of(silence.begin(),silence.end(),[](float s){return s==0;}));
    }
    {
    auto click=[](double bpm,double start){
        std::vector<float> pcm(2*48000*20);
        for(double t=start;t<20;t+=60/bpm)pcm[2*size_t(t*48000)]=.8f;
        Onsets onset;onset.push(pcm.data(),48000*20);return onset.analyze();
    };
    auto one=click(120,.1),two=click(122,.21);
    auto plan=planBeats(one,two,20,20,1,1,5);
    printf("BPM %.3f %.3f confidence %.2f %.2f overlap %.3f\n",one.bpm,two.bpm,one.confidence,two.confidence,plan.seconds);
    VERIFY(plan.seconds>=4.5&&plan.seconds<=5);
    for(int i=0;i<4;i++)VERIFY(std::abs(std::remainder(20-plan.seconds+(.21+i*60./122)/plan.factor-.1,.5))<.04);
    VERIFY(!planBeats(one,click(140,.25),20,20,1,1,5).seconds);
    VERIFY(!planBeats(one,{},20,20,1,1,5).seconds);
    VERIFY(!planBeats(one,two,3,20,1,1,5).seconds);
    auto drag=coverChange({},-45,-64,200,200);
    VERIFY(drag.speed==82&&drag.wet==32);
    VERIFY(coverChange({},5,-500,100,100).speed==100);
    RemixProcessor orbit;
    auto orbitParams=presetParams(3);
    std::vector<float> stereo(2*48000*8,.5f);
    orbit.process(stereo.data(),8*48000,orbitParams);
    VERIFY(stereo[240000]<stereo[240001]&&stereo[720000]>stereo[720001]);
    orbitParams.depth=0;
    RemixProcessor zero;
    VERIFY(!zero.process(stereo.data(),48000,orbitParams));
    auto responseAt=[](int preset,double frequency){
        auto processor=std::make_unique<RemixProcessor>();
        auto input=tone(frequency);
        double original=power(input);
        processor->process(input.data(),48000,presetParams(preset),preset==7?6.f:0.f);
        return 10*std::log10(power(input)/original);
    };
    VERIFY(responseAt(4,8000)-responseAt(4,200)<-20);
    VERIFY(std::abs(responseAt(7,85)-6)<.2);
    auto center=tone(1000),before=center;
    for(int i=0;i<48000;i++)center[i*2+1]=center[i*2]*.95f;
    before=center;
    auto voice=std::make_unique<RemixProcessor>();
    voice->process(center.data(),48000,presetParams(6));
    double mid=0,side=0,dryMid=0,drySide=0;
    for(int i=24000;i<96000;i+=2){
        mid+=std::pow(center[i]+center[i+1],2);side+=std::pow(center[i]-center[i+1],2);
        dryMid+=std::pow(before[i]+before[i+1],2);drySide+=std::pow(before[i]-before[i+1],2);
    }
    VERIFY(10*std::log10(mid/dryMid)<-9&&std::abs(10*std::log10(side/drySide))<1);
    auto silent=std::vector<float>(96000);
    voice=std::make_unique<RemixProcessor>();
    voice->process(silent.data(),48000,presetParams(5));
    VERIFY(std::ranges::all_of(silent,[](float sample){return sample==0;}));
    auto dual=tone(500);
    for(int i=0;i<96000;i+=2)dual[i+1]=dual[i];
    before=dual;
    voice=std::make_unique<RemixProcessor>();
    voice->process(dual.data(),48000,presetParams(6));
    VERIFY(dual==before&&voice->needsStereo());
    auto switched=std::make_unique<RemixProcessor>();
    PeakLimiter guard;
    std::array<float,2048> block{};
    for(int i=0;i<200;i++){
        block.fill(i%2?2.f:-2.f);
        auto settings=presetParams(i%8);
        settings.wet=i%2?60:0;
        settings.decay=i%3?3:60;
        switched->process(block.data(),1024,settings);guard.process(block.data(),1024);
        for(auto v:block)VERIFY(std::isfinite(v)&&std::abs(v)<=1);
    }
    RemixProcessor proc;
    auto dry=tone(440),copy=dry;
    VERIFY(!proc.process(dry.data(),48000,{})&&copy==dry);
    std::vector<float> impulse(96000);impulse[0]=1;
    proc.process(impulse.data(),48000,presetParams(1));
    VERIFY(impulse[2846]>0&&power(impulse)>0);
    RemixSnapshot mix{1,1,{presetParams(1),true}};
    VERIFY(std::abs(resolveSpeed({},mix).ratio()-.85)<.001);
    mix.compare=true;
    VERIFY(resolveSpeed({},mix).ratio()==1);
    }
    Effects fx;
    auto original=tone(1000),s=original;
    Equalizer eq;
    fx.enabled=true;eq.configure(fx);eq.process(s.data(),Audio::rate);
    VERIFY(s==original);
    fx.bands[1]=6;
    VERIFY(std::abs(response(fx,62.5)-6)<.01);
    VERIFY(std::abs(response(fx,1000))<.1);
    fx.bass=5;
    VERIFY(std::abs(response(fx,1000))<.15);
    fx.enabled=false;
    VERIFY(std::abs(response(fx,85)-5)<.01);
    fx.bass=0;eq.configure(fx);eq.process(s.data(),Audio::rate);
    VERIFY(s==original);
    fx.enabled=true;fx.bands={5,4,3,1,-1,-1,1,3,4,5};
    for(int i=0;i<10;++i){
        auto db=response(fx,Effects::hz[i]);
        std::printf("Rock %g Hz: %+.2f dB\n",Effects::hz[i],db);
        VERIFY(std::abs(db-fx.bands[i])<.1);
    }

    // Switching off a large boost must fade to an exact dry signal.
    fx.bands={};fx.bands[5]=12;
    eq.configure(fx);eq.process(s.data(),Audio::rate);
    auto dry=tone(1000);
    eq.configure({});eq.process(dry.data(),Audio::rate);
    VERIFY(std::abs(dry[12])>3*std::abs(original[12]));
    VERIFY(std::equal(dry.begin()+2000,dry.end(),original.begin()+2000));

    // Quiet material stays sample-identical across irregular callback sizes.
    PeakLimiter limiter;
    auto quiet=original;
    quiet.resize(quiet.size()+2*PeakLimiter::delay);
    limiter.process(quiet.data(),13);
    limiter.process(quiet.data()+26,unsigned(quiet.size()/2)-13);
    VERIFY(std::equal(original.begin(),original.end(),quiet.begin()+2*PeakLimiter::delay));

    // An isolated hot right channel must leave the stereo image intact,
    // start reducing gain before the peak and release back to unity.
    std::vector<float> impulse(2*Audio::rate,.25f);
    constexpr unsigned at=3*PeakLimiter::delay-1;
    impulse[2*at+1]=-4;
    limiter.process(impulse.data(),at);
    limiter.process(impulse.data()+2*at,Audio::rate-at);
    auto output=2*(at+PeakLimiter::delay);
    VERIFY(impulse[output-20]<.25f);
    VERIFY(std::abs(impulse[output+1]+PeakLimiter::ceiling)<.0001f);
    VERIFY(std::abs(impulse[output]-.0625f*PeakLimiter::ceiling)<.0001f);
    VERIFY(impulse.back()==.25f);

    // Stacked boosts are allowed to exceed full scale before the device
    // volume is applied. No clipping or channel imbalance at the output.
    s=tone(85,.95);
    limiter={};
    fx.bands.fill(12);fx.bass=12;
    eq.configure(fx);eq.process(s.data(),Audio::rate);
    VERIFY(*std::max_element(s.begin(),s.end())>8);
    for(unsigned i=0;i<Audio::rate;i+=173)
        limiter.process(s.data()+2*i,std::min(173u,Audio::rate-i));
    for(size_t i=0;i<s.size();i+=2){
        VERIFY(std::isfinite(s[i])&&std::abs(s[i])<=PeakLimiter::ceiling+.00001f);
        VERIFY(std::abs(s[i]+2*s[i+1])<.00001f);
    }
    return 0;
}
