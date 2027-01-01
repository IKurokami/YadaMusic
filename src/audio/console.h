#pragma once
#include "audio/dj.h"

namespace pm {
using Clip=std::shared_ptr<const std::vector<float>>;
struct Scratch {
    Clip pcm;
    double first{},position{};
};
// A short, separately decoded stereo window keeps reverse jog movement
// independent of both the queue reader and the other playing deck.
class Platter {
    double cursor{};
    Clip pcm;
public:
    unsigned render(const Scratch& s,float* dst,unsigned frames){
        double target=(s.position-s.first)*Audio::rate;
        if(!pcm||pcm!=s.pcm){pcm=s.pcm;cursor=target;}
        double step=std::clamp((target-cursor)/frames,-6.,6.);
        std::fill_n(dst,2*frames,0.f);
        if(!pcm||std::abs(step)<1.e-6)return frames;
        for(unsigned j=0;j<frames;++j,cursor+=step){
            if(cursor<0||cursor+1>=pcm->size()/2)continue;
            auto k=size_t(cursor);
            for(int c=0;c<2;++c)dst[2*j+c]=std::lerp((*pcm)[2*k+c],(*pcm)[2*k+c+2],float(cursor-k));
        }
        return frames;
    }
    void reset(){pcm.reset();}
};
// Transient performance state. A song version and shared room settings never
// carry a local path or cause another listener to open a second decoder.
struct Performance {
    performance::Controls parts;
    DjStrip strip;
    double bpm{};
    unsigned loop{};
    double seconds{};
    bool cue{};
    unsigned pads{};
    int key{};
    double bend=1;
    std::optional<Scratch> scratch;
    RemixParams color(RemixParams p)const{
        if(pads&1){p.wet=42;p.decay=36;}
        if(pads&2){p.water=true;p.cutoff=640;}
        if(pads&4){p.vintage=true;p.drive=75;p.noise=-61;}
        if(pads&8){p.orbit=true;p.hz=29;p.depth=92;}
        if(pads&16){p.karaoke=true;p.strength=100;}
        if(pads&32){p.overrideBass=true;p.bass=9;}
        if(pads&256){p.wet=58;p.decay=52;}
        if(pads&512){p.water=true;p.cutoff=310;}
        if(pads&1024){p.vintage=true;p.drive=100;p.noise=-44;}
        if(pads&2048){p.orbit=true;p.hz=60;p.depth=100;}
        if(pads&4096){p.karaoke=true;p.strength=55;p.wet=24;}
        if(pads&8192){p.overrideBass=true;p.bass=12;}
        return p;
    }
};
#if YADA_NEW_YEAR
namespace midnight {struct Plan;}
#endif
struct DjMix {
#if YADA_NEW_YEAR
    std::shared_ptr<const midnight::Plan> celebration;
#endif
    Id token{};
    Performance side[2];
    Source second;
    unsigned revision{};
    double start{};
    PlaybackSpeed speed;
    int cross{},phones=65,blend=0;
    struct BeatControls {
        int effect=1,depth=38,division=2;
        double bpm{};
        double beats()const{return .125*(1<<division);}
    };
    BeatControls units[2];
    int route{};
    bool linked=true;
    BeatControls& beat(int channel){return units[!linked&&channel==1];}
    const BeatControls& beat(int channel)const{return units[!linked&&channel==1];}
    void toggleLink(){
        if(linked)units[1]=units[0];
        else if(route==1)units[0]=units[1];
        linked=!linked;
    }
    int sync=-1,colorPreset{};
    std::array<Clip,16> samples{};
    double balance()const{
        // Equal channel levels follow the physical crossfader. Closing
        // either channel puts both decks at the remaining deck's tempo.
        double x=std::clamp(cross,0,100)*.01;
        double a=(1-x)*side[0].strip.level,b=x*side[1].strip.level;
        return a+b>0?b/(a+b):x;
    }
    double multiplier(int i)const{
        double a=side[0].bpm,b=side[1].bpm,source=side[i].bpm;
        if(a<=0||b<=0)return side[i].bend;
        double target=smart?std::lerp(a,b,balance()):sync==i?side[1-i].bpm:source;
        return std::clamp(target/source,.5,2.)*side[i].bend;
    }
    double tempo(int i)const{return side[i].bpm*multiplier(i);}
    bool fxOn{},release{};
    bool runB{},holdA{},smart{},colorFx{},split{};
    DjStrip strip(int i)const{
        auto s=side[i].strip;
        if(side[i].pads&64)s.echo=72;
        if(side[i].pads&128)s.filter=75;
        if(side[i].pads&16384)s.echo=100;
        if(side[i].pads&32768)s.filter=96;
        if(colorFx){
            int strength=std::abs(s.filter);
            s.echo=std::max(s.echo,colorPreset?strength:strength/2);
            if(colorPreset==1)s.mid=std::max(-26,s.mid-strength/8);
            if(colorPreset==2)s.low=std::min(6,s.low+strength/16);
        }
        if(smart){
            double away=i?1-balance():balance();
            double cut=std::clamp(3*away-1,0.,1.);
            s.low=int(std::round(std::lerp(double(s.low),-26.,cut)));
            s.smart=true;
        }
        return s;
    }
    float gain(int i)const{
        float angle=std::clamp(cross,0,100)*.01570796327f;
        return i?(cross?std::sin(angle):0.f):(cross==100?0.f:std::cos(angle));
    }
};

// Keep the captured PCM clock separate from the reader's transport. Repeating
// a loop does not reopen a file, seek a network stream or re-run SoundTouch.
class LoopRoll {
    unsigned epoch{},index{},recorded{};
    double origin{},ratio=1;
    std::vector<float> pcm;
public:
    static constexpr double maximum=32;
    double time(double fallback)const{
        return epoch?origin+index*ratio/Audio::rate:fallback;
    }
    template<class Input>
    unsigned render(const Performance& side,float* dst,unsigned n,double& at,double speed,Input pull){
        if(!side.loop){epoch=0;return pull(dst,n);}
        if(side.loop!=epoch){
            epoch=side.loop;index=recorded=0;origin=at;ratio=speed;
            pcm.clear();
        }
        unsigned end=unsigned(std::round(std::clamp(side.seconds,.025,maximum)*Audio::rate));
        index%=end;
        at=time(at);
        unsigned done=0;
        while(done<n){
            unsigned count=std::min(end-index,n-done);
            auto data=dst+2*done;
            if(index<recorded){
                count=std::min(count,recorded-index);
                std::copy_n(pcm.data()+2*index,count*2,data);
            }else{
                count=pull(data,count);
                if(!count){
                    if(!recorded)break;
                    end=recorded;index=0;continue;
                }
                pcm.insert(pcm.end(),data,data+2*count);recorded+=count;
            }
            done+=count;index=(index+count)%end;
        }
        return done;
    }
};

// Two independent banks. Uploaded stereo clips replace the built-in voices.
class DrumBank {
    static constexpr unsigned size=Audio::rate/2;
    std::array<unsigned,16> cursor{};
    unsigned seed=4811;
public:
    DrumBank(){cursor.fill(~0u);}
    bool render(float* data,unsigned frames,unsigned start,const std::array<Clip,16>& clips){
        bool active=false;
        for(int slot=0;slot<16;slot++){
            auto& pos=cursor[slot];
            int k=slot%8;
            if(start&(1u<<(slot+16)))pos=~0u;
            if(start&(1u<<slot))pos=0;
            if(auto& clip=clips[slot]){
                if(pos>=clip->size()/2)continue;
                unsigned n=std::min(frames,unsigned(clip->size()/2)-pos);
                for(unsigned j=0;j<2*n;++j)data[j]+=.6f*(*clip)[2*pos+j];
                pos+=n;active=true;continue;
            }
            if(pos>=size)continue;
            active=true;
            constexpr double hz[]{48,185,6200,1300,96,315,745,395};
            constexpr double decay[]{12,22,60,19,15,11,25,7};
            for(unsigned i=0;i<frames&&pos<size;++i){
                double t=double(pos++)/Audio::rate*(slot<8?1.:1.35);
                seed=seed*1664525u+1013904223u;
                float noise=float(seed>>8)/8388608.f-1.f;
                double p=6.283185307*(hz[k]*t+(k==0?3.2:1.)*(1-std::exp(-52*t)));
                double wave=std::sin(p);
                if(k==1)wave=.35*wave+.65*noise;
                if(k==2||k==3)wave=noise*(k==2?.46:.72+.28*std::cos(405*t));
                if(k==6||k==7)wave=.55*wave+.45*std::sin(1.49*p);
                float v=float(.42*wave*std::exp(-decay[k]*t)*std::min(1.,t*1700));
                data[2*i]+=v;data[2*i+1]+=v;
            }
        }
        return active;
    }
};
}
