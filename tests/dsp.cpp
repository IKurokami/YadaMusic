#include "audio/dsp.h"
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
