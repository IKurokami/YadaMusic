#include "audio/console.h"
#include "audio/beat_fx.h"
#include "audio/mic_fx.h"
#include "audio/dsp.h"
#include "audio/beat.h"
#include "audio/deck_trace.h"
#include <cstdio>
#include <cstring>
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
double response(StudioEq fx,double hz,float bass=0){
    auto s=tone(hz);
    double before=power(s);
    Equalizer eq;eq.configure(fx,bass);eq.process(s.data(),Audio::rate);
    return 10*std::log10(power(s)/before);
}
double djResponse(DjStrip strip,double hz){
    auto s=tone(hz);
    double before=power(s);
    DjChannel channel;
    channel.process(s.data(),Audio::rate,strip,1,120);
    return 10*std::log10(power(s)/before);
}
// Compare a song mix against the same effects followed by exactly one
// separate EQ and bass stage. Three blocks include the first reverb taps.
int studioSignalTest(int step){
    constexpr unsigned frames=1024;
    std::array<std::array<float,2*frames>,3> signal{};
    for(unsigned i=0;i<frames*signal.size();++i){
        double t=2*std::numbers::pi*i/Audio::rate;
        auto& block=signal[i/frames];
        block[2*(i%frames)]=float(.08*std::sin(85*t)+.03*std::sin(997*t)+.025*std::sin(7000*t));
        block[2*(i%frames)+1]=float(.06*std::sin(85*t)-.02*std::sin(3031*t)+.035*std::cos(541*t));
    }
    const auto shared=studioPreset(9);
    int cases=0;
    float error=0;
    for(int i=1;i<=studioPresetCount;++i)for(int j=1;j<=studioPresetCount;++j){
        for(int amount=0;amount<=100;amount+=step){
            auto fx=studioPreset(i),eq=studioPreset(j);
            fx.intensity=amount;eq.intensity=(amount+37)%101;
            RemixSnapshot song{42,1,{combineStudio(fx,eq,PresetPart::EqAndBass),true,true}};
            auto mix=song.resolve(shared);
            auto effects=fx.rendered();
            effects.eq={};effects.overrideBass=false;effects.bass=0;
            eq.intensity=amount;
            auto gains=eq.rendered();
            auto studio=std::make_unique<RemixProcessor>(),reference=std::make_unique<RemixProcessor>();
            Equalizer bank;
            bank.configure(gains.eq,gains.overrideBass?float(gains.bass):0.f);
            for(auto& input:signal){
                auto actual=input,expected=input;
                studio->process(actual.data(),frames,mix);
                reference->process(expected.data(),frames,effects);
                bank.process(expected.data(),frames);
                for(size_t k=0;k<actual.size();++k){
                    float diff=std::abs(actual[k]-expected[k]);
                    if(!(diff<=1e-6f)){
                        std::printf("Studio mismatch at FX %d, EQ %d, intensity %d, sample %zu\n",i,j,amount,k);
                        return 1;
                    }
                    error=std::max(error,diff);
                }
                if(!amount)VERIFY(actual==input);
            }
            // Allow the first block to smoothly release all active effects.
            song.compare=true;
            auto fade=signal[0],dry=signal[1];
            studio->process(fade.data(),frames,song.resolve(shared));
            studio->process(dry.data(),frames,song.resolve(shared));
            VERIFY(dry==signal[1]);
            song.compare=false;
            VERIFY(song.resolve(shared)==mix);
            ++cases;
        }
    }
    std::printf("Studio: %d mixes, %zu stereo frames, max error %.9g, Compare returned to dry\n",
        cases,cases*signal.size()*frames,error);
    return 0;
}
int djTest(){
    auto dry=tone(440),s=dry;
    DjChannel channel;
    VERIFY(!channel.process(s.data(),Audio::rate,{},1,0));
    VERIFY(std::memcmp(s.data(),dry.data(),s.size()*sizeof(float))==0);

    // Level and crossfader multiply linearly. Moving either ramps across blocks.
    DjStrip strip{.level=50};
    std::fill(s.begin(),s.end(),1.f);
    for(unsigned i=0;i<1024;i+=37)
        VERIFY(channel.process(s.data()+2*i,std::min(37u,1024-i),strip,.5f,0));
    VERIFY(s[0]>.99f&&s[0]<1&&s[2047]==.25f);
    for(int i=2;i<2048;i+=2)VERIFY(s[i]<=s[i-2]&&s[i]==s[i+1]);
    VERIFY(channel.process(s.data(),1024,strip,0,120)&&s[2047]==0);
    VERIFY(std::abs(djResponse({.trim=-6},1000)+6)<.01);
    VERIFY(std::abs(djResponse({.low=9},50)-9)<.1);
    VERIFY(std::abs(djResponse({.mid=-9},1000)+9)<.01);
    VERIFY(std::abs(djResponse({.high=9},16000)-9)<.1);
    VERIFY(djResponse({.filter=-60},100) > -.1&&djResponse({.filter=-60},8000)<-30);
    VERIFY(djResponse({.filter=60},100)<-30&&djResponse({.filter=60},8000) > -.1);

    // A right-only impulse repeats at half a beat. Cover both ends of the
    // tempo range (including ring wrap) and the 120 BPM fallback.
    for(int bpm:{0,60,200}){
        DjChannel deck;
        unsigned delay=Audio::rate*30/(bpm?bpm:120),n=2*delay+1;
        std::vector<float> impulse(2*n);
        impulse[1]=1;
        for(unsigned i=0;i<n;i+=173)
            VERIFY(deck.process(impulse.data()+2*i,std::min(173u,n-i),{.echo=100},1,bpm));
        VERIFY(impulse[1]==1&&impulse[2*delay+1]>.1f);
        VERIFY(impulse.back()>0&&impulse.back()<impulse[2*delay+1]);
        for(unsigned i=0;i<n;++i){
            VERIFY(impulse[2*i]==0);
            if(i%delay)VERIFY(impulse[2*i+1]==0);
        }
    }
    // At the midpoint of a 120 -> 160 BPM change, both taps must be audible.
    // Place the old tap's impulse on L and the new tap's impulse on R.
    {
        constexpr unsigned oldTap=Audio::rate/4,newTap=Audio::rate*30/160;
        constexpr unsigned change=oldTap-Audio::rate/200;
        DjChannel deck;
        std::vector<float> pair(2*(oldTap+1));
        pair[0]=pair[2*(oldTap-newTap)+1]=1;
        deck.process(pair.data(),change,{.echo=100},1,120);
        deck.process(pair.data()+2*change,oldTap+1-change,{.echo=100},1,160);
        VERIFY(pair[2*oldTap]>.1f&&std::abs(pair[2*oldTap]-pair.back())<.01f);
    }
    strip={.low=12,.filter=-80,.echo=100};
    s=dry;
    for(size_t i=1;i<s.size();i+=2)s[i]=0;
    VERIFY(channel.process(s.data(),Audio::rate,strip,1,120));
    for(size_t i=1;i<s.size();i+=2)VERIFY(s[i]==0);
    s=dry;
    VERIFY(channel.process(s.data(),Audio::rate,{},1,120));
    VERIFY(std::equal(s.begin()+2000,s.end(),dry.begin()+2000));
    VERIFY(!channel.process(s.data(),Audio::rate,{},1,120));
    std::fill(s.begin(),s.end(),0.f);
    VERIFY(channel.process(s.data(),Audio::rate,{.echo=100},1,120));
    VERIFY(std::ranges::all_of(s,[](float x){return x==0;}));
    return 0;
}
}
int main(int argc,char** argv){
    if(argc==2&&!std::strcmp(argv[1],"--studio"))return studioSignalTest(1);
    if(djTest()||studioSignalTest(50))return 1;
    {
        MicFx mic;
        float pair[2]{.5f,-.5f};
        mic.mix(pair,.25f,1,0);
        VERIFY(pair[0]==.75f&&pair[1]==-.25f);
        for(int i=0;i<1024;++i){
            pair[0]=.5f;pair[1]=-.5f;
            mic.mix(pair,.25f,1,Microphone::Talkover);
        }
        VERIFY(std::abs(pair[0]-.375f)<.001f&&std::abs(pair[1]-.125f)<.001f);
        for(int i=0;i<30000;++i){
            pair[0]=.5f;pair[1]=-.5f;
            mic.mix(pair,0,1,Microphone::Talkover);
        }
        VERIFY(pair[0]==.5f&&pair[1]==-.5f);
        mic.reset();
        for(int i=0;i<=7200;++i){
            pair[0]=pair[1]=0;
            mic.mix(pair,i==0?1.f:0.f,1,Microphone::Echo);
            if(i>0&&i<7200)VERIFY(!pair[0]&&!pair[1]);
        }
        VERIFY(pair[0]==.32f&&pair[1]==pair[0]);
        mic.reset();
        for(int i=0;i<8000;++i){
            pair[0]=pair[1]=0;
            mic.mix(pair,0,1,Microphone::Echo);
            VERIFY(!pair[0]&&!pair[1]);
        }
        for(int i=0;i<1600;++i){
            pair[0]=pair[1]=0;
            mic.mix(pair,.5f,1,Microphone::VoiceEq);
        }
        VERIFY(std::abs(pair[0])<.0001f);
    }
    {
        DjMix m;
        for(int k=0;k<=100;k++){
            m.cross=k;
            VERIFY(std::abs(m.gain(0)*m.gain(0)+m.gain(1)*m.gain(1)-1)<.00001f);
        }
        VERIFY(m.gain(0)==0&&m.gain(1)==1);
        m.smart=true;
        VERIFY(m.strip(0).low==-26&&m.strip(1).low==0);
        m.side[0].bpm=100;m.side[1].bpm=120;m.cross=50;
        VERIFY(std::abs(m.tempo(0)-110)<.001&&std::abs(m.tempo(1)-110)<.001);
        VERIFY(m.strip(0).low==-13&&m.strip(1).low==-13);
        m.side[0].strip.level=0;
        VERIFY(m.tempo(0)==120&&m.tempo(1)==120&&m.strip(0).low==-26);
        m.side[1].strip.level=0;
        VERIFY(std::isfinite(m.tempo(0)));
        m.side[0].strip.level=100;
        VERIFY(m.tempo(0)==100&&m.tempo(1)==100&&m.strip(1).low==-26);
        m.side[1].strip.level=100;
        {
            DjChannel channel;
            auto audible=tone(440);
            channel.process(audible.data(),Audio::rate,m.strip(0),1,120);
            std::vector<float> muted(2*Audio::rate);
            channel.process(muted.data(),Audio::rate,m.strip(0),0,120);
            VERIFY(power(muted)>.001);
            std::fill(muted.begin(),muted.end(),1.f);
            channel.process(muted.data(),Audio::rate,m.strip(0),0,120);
            VERIFY(power(muted)==0);
        }
        m.beat(0).depth=65;
        VERIFY(m.beat(1).depth==65);
        m.toggleLink();
        m.beat(1).effect=4;m.beat(1).depth=23;m.beat(1).division=4;m.beat(1).bpm=128;
        VERIFY(m.beat(0).effect==1&&m.beat(0).depth==65&&m.beat(0).beats()==.5&&!m.beat(0).bpm);
        m.route=1;m.toggleLink();
        VERIFY(m.beat(0).effect==4&&m.beat(0).depth==23&&m.beat(0).beats()==2&&m.beat(0).bpm==128);
        m.smart=false;m.sync=1;
        VERIFY(std::abs(m.tempo(1)-100)<.001);
        Platter jog;
        Scratch scratch{std::make_shared<std::vector<float>>(tone(120)),0,.5};
        std::array<float,512> scratchOut{};
        jog.render(scratch,scratchOut.data(),256);
        scratch.position-=256./Audio::rate;
        jog.render(scratch,scratchOut.data(),256);
        VERIFY(std::abs(scratchOut[128]-(*scratch.pcm)[2*(24000-64)])<.0001f);
        DrumBank drums;
        m.samples[15]=scratch.pcm;
        scratchOut.fill(0);
        VERIFY(drums.render(scratchOut.data(),256,1u<<15,m.samples));
        VERIFY(!drums.render(scratchOut.data(),256,1u<<31,m.samples));
        LoopRoll roll;
        auto& p=m.side[0];p.loop=1;p.seconds=.125;
        std::vector<float> out(2*13000);
        unsigned pos=0;
        auto read=[&](float* data,unsigned n){
            for(unsigned i=0;i<n;++i){data[2*i]=float(pos++);data[2*i+1]=-data[2*i];}
            return n;
        };
        double at=1;
        VERIFY(roll.render(p,out.data(),13000,at,1,read)==13000);
        VERIFY(pos==6000&&out[12000]==0&&out[24003]==-1);
        p.loop=0;
        VERIFY(roll.render(p,out.data(),1,at,1,read)==1&&out.front()==6000);
        {
            BeatFx release;
            constexpr unsigned beat=6000;
            std::vector<float> music(2*beat,.2f),decay(2*beat*5);
            release.process(music.data(),beat,1,80,120,.25);
            for(unsigned i=0;i<5*beat;i+=137)
                release.process(decay.data()+2*i,std::min(137u,5*beat-i),0,80,120,.25,true);
            VERIFY(decay[beat]>.09f&&decay[beat*3]==decay[beat]*.5f);
            VERIFY(decay[beat*7]>0&&decay[beat*9]==0);
        }
        for(int id=1;id<=8;++id){
            BeatFx processor;
            auto dry=tone(650),s=dry;
            VERIFY(!processor.process(s.data(),Audio::rate,id,0,128,.5)&&s==dry);
            for(unsigned j=0;j<Audio::rate;j+=257)
                processor.process(s.data()+2*j,std::min(257u,Audio::rate-j),id,78,121,.25);
            VERIFY(s!=dry&&std::ranges::all_of(s,[](float v){return std::isfinite(v);}));
            s=dry;processor.process(s.data(),Audio::rate,0,0,120,.5);
            VERIFY(std::equal(s.begin()+2000,s.end(),dry.begin()+2000));
        }
    }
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
    auto click=[](double bpm,double start,DeckTrace* trace=nullptr){
        std::vector<float> pcm(2*48000*20);
        for(double t=start;t<20;t+=60/bpm)pcm[2*size_t(t*48000)]=.8f;
        if(trace)for(int i=0;i<48000*20;i+=1024)
            trace->push(i,pcm.data()+2*i,unsigned(std::min(1024,48000*20-i)));
        Onsets onset;onset.push(pcm.data(),48000*20);return onset.analyze();
    };
    DeckTrace trace(1);
    auto one=click(120,.1,&trace),two=click(122,.21);
    Onsets live;std::vector<float> peaks;double origin{};
    VERIFY(trace.read(peaks,origin,&live)&&origin==10&&peaks.size()==1000);
    VERIFY(live.analyze().bpm==one.bpm&&std::ranges::max(peaks)==.8f);
    std::array<float,960> quiet{};
    trace.push(Audio::rate*3,quiet.data(),480);
    VERIFY(!trace.read(peaks,origin,&live)&&origin==3&&peaks.size()==1&&peaks[0]==0);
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
        processor->process(input.data(),48000,presetParams(preset));
        return 10*std::log10(power(input)/original);
    };
    VERIFY(responseAt(4,8000)-responseAt(4,200)<-20);
    VERIFY(std::abs(responseAt(7,85)-6)<.2);
    auto center=tone(1000),before=center;
    for(int i=0;i<48000;i++)center[i*2+1]=center[i*2]*.95f;
    before=center;
    auto voice=std::make_unique<RemixProcessor>();
    auto originalMix=RemixSnapshot{1,1,{presetParams(1),true}};
    auto draft=originalMix.choice;
    auto backing=roomBacking(originalMix.resolve(),true);
    VERIFY(backing.karaoke&&backing.strength==75&&backing.wet==25);
    VERIFY(originalMix.choice==draft&&roomBacking(originalMix.resolve(),false)==originalMix.settings(studioPreset(0)));
    backing.strength=100;
    VERIFY(roomBacking(backing,true).strength==100);
    originalMix.compare=true;
    backing=roomBacking(originalMix.resolve(),true);
    VERIFY(backing.karaoke&&!backing.wet&&roomBacking(originalMix.resolve(),false)==RemixParams{});
    voice->process(center.data(),48000,backing);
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
    voice->process(dual.data(),48000,backing);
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
    {
        Effects defaults;defaults.studio=studioPreset(8);
        auto& shared=defaults.studio;
        shared.bass=7;
        RemixSnapshot song{17,5};
        VERIFY(song.resolve(shared)==shared&&resolveSpeed(defaults,song).mode==SpeedMode::SpeedUp);
        VERIFY(song.songSettings(shared)==shared);
        song.choice={presetParams(1),true};
        auto inherited=song.resolve(shared);
        VERIFY(inherited.eq==shared.eq&&inherited.bass==7&&inherited.wet==25&&!inherited.vintage);
        shared.intensity=50;
        inherited=song.resolve(shared);
        VERIFY(inherited.eq==shared.rendered().eq&&inherited.bass==4&&inherited.wet==25&&inherited.speed==85);
        shared.intensity=0;
        inherited=song.resolve(shared);
        VERIFY(!inherited.eq.enabled&&!inherited.bass&&inherited.wet==25);
        song.choice={presetParams(7),true};
        inherited=song.resolve(shared);
        VERIFY(inherited.bass==6&&!inherited.eq.enabled&&inherited.preset==0);
        shared.intensity=100;
        song.choice={studioPreset(1),true};
        auto& target=song.choice.params;
        target.intensity=50;target.bass=8;target.eq.bands[4]=-5;
        auto halfway=song.resolve(shared);
        VERIFY(halfway.speed==92&&halfway.wet==13&&halfway.bass==4&&halfway.eq.bands[4]==-2.5f);
        VERIFY(halfway.eq.enhance[0]==6&&target.eq.bands[4]==-5&&target.wet==25);
        VERIFY(std::abs(resolveSpeed(defaults,song).ratio()-.92)<.0001);
        auto take=song.choice;
        song.compare=true;
        VERIFY(song.resolve(shared)==RemixParams{}&&resolveSpeed(defaults,song).ratio()==1);
        song.compare=false;
        VERIFY(song.choice==take&&song.resolve(shared)==halfway);
        // A disabled local edit is temporarily hidden while auditioning All songs.
        song.choice.enabled=false;song.choice.dirty=true;
        VERIFY(song.settings(shared)==shared&&song.songSettings(shared)==take.params);
        song.choice.dirty=false;song.choice.version=31;
        VERIFY(song.resolve(shared)==shared&&song.songSettings(shared)==take.params);
        song.choice={presetParams(1),false,false,32};
        VERIFY(song.songSettings(shared).eq==shared.eq&&song.songSettings(shared).speed==85);
        for(int i=1;i<=studioPresetCount;++i){
            auto scene=studioPreset(i);
            VERIFY(scene.eq.enabled&&scene.ownTone&&scene.overrideBass);
            auto signal=tone(660),reference=signal;
            auto processor=std::make_unique<RemixProcessor>();
            scene.intensity=0;
            // Changing the strength alone keeps the selected recipe. Editing
            // either side must clear only the affected preset selections.
            auto edited=scene;
            VERIFY(matchingPreset(edited,PresetPart::Full)==i);
            edited.custom=true;
            ++edited.bass;
            VERIFY(!matchingPreset(edited,PresetPart::Full)&&!matchingPreset(edited,PresetPart::EqAndBass));
            VERIFY(matchingPreset(edited,PresetPart::FxAndSpeed)==i);
            --edited.bass;
            ++edited.speed;
            VERIFY(!matchingPreset(edited,PresetPart::Full)&&!matchingPreset(edited,PresetPart::FxAndSpeed));
            VERIFY(matchingPreset(edited,PresetPart::EqAndBass)==i);
            --edited.speed;
            VERIFY(matchingPreset(edited,PresetPart::Full)==i);
            VERIFY(!processor->process(signal.data(),Audio::rate,scene.rendered())&&signal==reference);
            scene.intensity=100;
            VERIFY(processor->process(signal.data(),Audio::rate,scene.rendered())&&signal!=reference);
            VERIFY(std::ranges::all_of(signal,[](float x){return std::isfinite(x);}));
        }
        auto club=studioPreset(7),tape=studioPreset(8);
        club.intensity=60;tape.intensity=47;
        auto hybrid=combineStudio(tape,club,PresetPart::EqAndBass);
        VERIFY(hybrid.vintage&&hybrid.speed==92&&hybrid.keep&&hybrid.wet==12);
        VERIFY(hybrid.bass==club.bass&&hybrid.eq==club.eq&&hybrid.intensity==47);
        VERIFY(hybrid.custom&&hybrid.ownTone&&hybrid.overrideBass&&!hybrid.preset);
        VERIFY(hybrid.rendered().eq.bands[1]==.94f&&hybrid.rendered().speed==96);
        for(int i=1;i<=studioPresetCount;++i)for(int j=1;j<=studioPresetCount;++j){
            auto host=studioPreset(i),source=studioPreset(j);
            host.intensity=i==j?0:37;source.intensity=86;
            auto eq=combineStudio(host,source,PresetPart::EqAndBass);
            auto fx=combineStudio(host,source,PresetPart::FxAndSpeed);
            VERIFY(combineStudio(host,source,PresetPart::Full)==source);
            VERIFY(eq.intensity==host.intensity&&fx.intensity==host.intensity);
            VERIFY(matchingPreset(eq,PresetPart::EqAndBass)==j&&matchingPreset(eq,PresetPart::FxAndSpeed)==i);
            VERIFY(matchingPreset(fx,PresetPart::EqAndBass)==i&&matchingPreset(fx,PresetPart::FxAndSpeed)==j);
            VERIFY(matchingPreset(eq,PresetPart::Full)==(i==j?i:0));
        }
        // Two overlapping readers keep independent, opposite gains on the same frequency.
        auto left=std::make_unique<RemixProcessor>(),right=std::make_unique<RemixProcessor>();
        auto a=tone(1000),b=a;double before=power(a);
        auto p=studioPreset(0);p.eq.enabled=true;p.eq.bands[5]=6;
        left->process(a.data(),Audio::rate,p);
        p.eq.bands[5]=-6;right->process(b.data(),Audio::rate,p);
        VERIFY(std::abs(10*std::log10(power(a)/before)-6)<.02);
        VERIFY(std::abs(10*std::log10(power(b)/before)+6)<.02);
    }
    StudioEq fx;
    auto original=tone(1000),s=original;
    Equalizer eq;
    fx.enabled=true;eq.configure(fx);eq.process(s.data(),Audio::rate);
    VERIFY(s==original);
    fx.bands[1]=6;
    VERIFY(std::abs(response(fx,62.5)-6)<.01);
    VERIFY(std::abs(response(fx,1000))<.1);
    VERIFY(std::abs(response(fx,1000,5))<.15);
    fx.enabled=false;
    VERIFY(std::abs(response(fx,85,5)-5)<.01);
    eq.configure(fx);eq.process(s.data(),Audio::rate);
    VERIFY(s==original);
    fx.enabled=true;fx.bands={5,4,3,1,-1,-1,1,3,4,5};
    for(int i=0;i<10;++i){
        auto db=response(fx,StudioEq::hz[i]);
        std::printf("Rock %g Hz: %+.2f dB\n",StudioEq::hz[i],db);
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
    fx.bands.fill(12);
    eq.configure(fx,12);eq.process(s.data(),Audio::rate);
    VERIFY(*std::max_element(s.begin(),s.end())>8);
    for(unsigned i=0;i<Audio::rate;i+=173)
        limiter.process(s.data()+2*i,std::min(173u,Audio::rate-i));
    for(size_t i=0;i<s.size();i+=2){
        VERIFY(std::isfinite(s[i])&&std::abs(s[i])<=PeakLimiter::ceiling+.00001f);
        VERIFY(std::abs(s[i]+2*s[i+1])<.00001f);
    }
    return 0;
}
