#pragma once
#include "audio/tempo_cache.h"
#include "audio/auto_tempo.h"
#include "audio/speed.h"

namespace pm::automix {
struct Part {
    Map map;
    std::vector<float> cue;
    std::shared_ptr<vocals::Track> separatedCue;
    // Eight source beats for the B layer. Preserve the full B intro for
    // the later handoff, even when a drop fires multiple times on A.
    void intro(const std::vector<float>& pcm,std::stop_token stop){
        Features f;
        f.add(pcm.data(),unsigned(pcm.size()/2));
        map=f.analyze(stop);
        // The preview may be a non-rhythmic intro. Check two independent
        // halves before using it for an incoming transition.
        if(map.view.bpm&&f.bins.size()>=14*Features::hz){
            Features half;
            auto middle=f.bins.begin()+f.bins.size()/2;
            for(int i=0;i<2;i++){
                half.bins.assign(i?middle:f.bins.begin(),i?f.bins.end():middle);
                if(std::abs(half.analyze(stop).view.bpm-map.view.bpm)>1.4){
                    map={};break;
                }
            }
        }else map={};
        map.view.streaming=true;
        if(!map.view.bpm)return;
        auto begin=size_t((map.view.drop>=0?map.view.drop:map.phase)*Audio::rate);
        auto end=begin+size_t(8*map.period()*Audio::rate);
        if(end*2<=pcm.size())cue.assign(pcm.begin()+2*begin,pcm.begin()+2*end);
    }
};

struct LocalScan {
    Part result;
    std::atomic<bool> done{};
    std::jthread worker;
    LocalScan(Source source,bool incoming,Map cached={}):worker([this,source=std::move(source),incoming,cached=std::move(cached)](std::stop_token stop)mutable{
        auto com=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
        SetThreadPriority(GetCurrentThread(),THREAD_PRIORITY_BELOW_NORMAL);
        try{
            if(cached.view.bpm)result.map=std::move(cached);
            else{
                Reader reader(source,0,stop);
                Features f;
                std::array<float,8192> pcm;
                while(!stop.stop_requested()&&f.bins.size()<1200*Features::hz){
                    unsigned n=reader.pull(pcm.data(),4096);
                    if(!n)break;
                    f.add(pcm.data(),n);
                }
                result.map=f.analyze(stop);
            }
            auto& m=result.map;
            if(!stop.stop_requested()&&incoming&&m.view.bpm){
                double from=m.view.drop>=0?m.view.drop:m.phase;
                Reader clip(source,from,stop);
                unsigned n=unsigned(8*m.period()*Audio::rate);
                result.cue.resize(2*n);
                if(clip.pull(result.cue.data(),n)!=n)result.cue.clear();
            }
        }catch(...){result.cue.clear();}
        if(SUCCEEDED(com))CoUninitialize();
        done=true;
    }){}
};

// Keep listening after the intro. Two independent windows must agree
// before a stream takes a new tempo. A lone break cannot retime a song.
struct Live {
    Features f;
    std::array<double,4> history{};
    unsigned cursor{};
    double start{},lastDrop=-100;
    float slow{},fast{};
    bool confirmed{};
    void observe(Map& m,const Map& estimate,double origin){
        double bpm=estimate.view.bpm;
        int votes=0;
        double sum=bpm;
        for(double previous:history)if(previous>0&&std::abs(previous-bpm)<1.1){
            ++votes;sum+=previous;
        }
        history[cursor++%history.size()]=bpm;
        if(!bpm||votes<(m.view.bpm?2:1))return;
        confirmed=true;
        bpm=sum/(votes+1);
        if(std::abs(std::round(bpm)-bpm)<.35)bpm=std::round(bpm);
        if(std::abs(bpm-m.view.bpm)<.65)return;
        m.view.bpm=bpm;m.view.streaming=true;
        m.phase=origin+estimate.phase;
        m.drops.clear();slow=fast=0;
    }
    void feed(Map& m,double at,const float* pcm,unsigned n){
        if(f.bins.empty()&&!f.pending)start=at;
        f.add(pcm,n);
        if(f.bins.size()>=12*Features::hz){
            observe(m,f.analyze(),start);
            f={};
        }
        if(!m.view.bpm)return;
        float level=0;
        for(unsigned i=0;i<2*n;i++)level+=std::abs(pcm[i]);
        level/=2*n;
        float beats=float(n/(Audio::rate*m.period()));
        if(!slow)slow=fast=level;
        slow+=(level-slow)*beats/6;
        fast+=(level-fast)*std::min(1.f,beats*3);
        if(at>m.phase+8*m.period()&&fast>.037f&&fast>slow*1.58f&&at>lastDrop+32*m.period()){
            double t=m.phase+std::ceil((at-m.phase)/m.period())*m.period();
            if(m.drops.empty()||t>m.drops.back()+32*m.period()){
                if(m.drops.size()>=8)m.drops.erase(m.drops.begin());
                m.drops.push_back(t);lastDrop=t;
            }
        }
    }
};

struct Layer {
    Part part;
    std::unique_ptr<LocalScan> scan;
    Live live;
    int side=-1;
    double publishedBpm=-1;
    bool ready{},started{};
    std::shared_ptr<TempoLookup> lookup;
    double savedBpm{};
    void suspend(){
        // A pause in monitoring breaks a live observation window, not the
        // song's beat grid. Keep local scans and their results across tabs.
        live.f={};live.slow=live.fast=0;
        low[0]=low[1]=other[0]=other[1]=wet=previousNoise=envelope=0;
    }
    void update(PlaybackReader& reader,bool online,int index,
                std::atomic<std::shared_ptr<const AutoOverview>>& target,const TempoStorage& storage){
        auto& m=part.map;
        if(!ready){
            if(!started){
                started=true;
                lookup=TempoLookup::start(storage,reader.source,online);
            }
            auto reading=[&]{
                if(side==index)return;
                side=index;
                AutoOverview pending;
                pending.id=reader.source.id;pending.reading=true;pending.streaming=online;
                target.store(std::make_shared<AutoOverview>(pending));
            };
            if(lookup&&!lookup->done){reading();return;}
            if(!scan&&lookup&&lookup->map.view.bpm){
                savedBpm=lookup->map.view.bpm;
                if(online){
                    // A live confirmation supersedes an uncertain intro.
                    if(std::abs(m.view.bpm-savedBpm)>1.4)part.cue.clear();
                    m=std::move(lookup->map);
                }else if(!index)m=std::move(lookup->map);
                else scan=std::make_unique<LocalScan>(reader.source,true,std::move(lookup->map));
            }
            if(!online&&!m.view.bpm){
                if(!scan)scan=std::make_unique<LocalScan>(reader.source,index==1);
                if(!scan->done){reading();return;}
                part=std::move(scan->result);scan.reset();
                if(lookup&&!savedBpm)lookup->save(storage,m);
            }
            if(!online)lookup.reset();
            ready=true;
        }
        if(online){
            m.view.streaming=true;
            if(!reader.monitor)reader.monitor=[this](double at,const float* pcm,unsigned n){live.feed(part.map,at,pcm,n);};
            if(lookup&&live.confirmed&&m.view.bpm!=savedBpm){
                lookup->save(storage,m);savedBpm=m.view.bpm;
            }
        }
        m.view.reading=online&&!index&&!m.view.bpm;
        auto drop=m.next(reader.frame()/Audio::rate);
        if(side!=index||m.view.id!=reader.source.id||m.view.drop!=drop||publishedBpm!=m.view.bpm){
            publishedBpm=m.view.bpm;
            m.view.id=reader.source.id;m.view.drop=drop;side=index;
            target.store(std::make_shared<AutoOverview>(m.view));
            if(!index)std::vector<float>().swap(part.cue);
        }
    }
    PlaybackSpeed speed(const AutoRemix& opt,PlaybackSpeed studio,Id token)const{
        double bpm=part.map.view.bpm;
        if(!bpm)return studio;
        PlaybackSpeed p;
        p.tempo=tempo(opt,bpm,token).rate;
        return p;
    }
    float low[2]{},other[2]{},wet{},previousNoise{},envelope{},cueMix{};
    unsigned seed=137;
    bool render(float* pcm,unsigned n,double at,double rate,const AutoRemix& opt,const Part* next=nullptr){
        auto& m=part.map;
        if(!m.view.bpm||!n)return false;
        const double mult=tempo(opt,m.view.bpm).grid;
        const double period=m.period()/mult,wall=period/rate;
        double drop=opt.drops?m.next(at):-1;
        bool vina=opt.mode==AutoRemix::Vinahouse;
        bool sample=next&&!next->cue.empty()&&next->map.view.bpm;
        if(!vina&&!sample)return false;
        const double first=(at-m.phase)/period;
        for(unsigned i=0;i<n;i++){
            double beat=first+i/(wall*Audio::rate);
            double phase=beat-std::floor(beat);
            double offset=drop>=0?beat-(drop-m.phase)/period:-1000;
            float build=offset>=-4&&offset<0?float(1+offset*.25):0;
            float burst=offset>=0&&offset<16?float(std::min(1.,(16-offset)*.5)):0;
            float& l=pcm[2*i];float& r=pcm[2*i+1];
            low[0]+=.015f*(l-low[0]);low[1]+=.015f*(r-low[1]);
            envelope=std::max(envelope*.9999f,std::max(std::abs(l),std::abs(r)));
            float gate=std::clamp(envelope*18.f,0.f,1.f);
            wet+=.0015f*(opt.depth*.01f*gate-wet);
            if(sample&&burst>0){
                // Beat-slice the B rhythm under A. Keep the stereo sides
                // and lows, attenuate the centre where lead vocals compete.
                double bPeriod=next->map.period();
                double slice=std::min(phase*wall/bPeriod,.999999);
                size_t frames=next->cue.size()/2;
                size_t k=std::min(frames-1,size_t((int(offset)%8+slice)*frames/8));
                float a=next->cue[2*k],b=next->cue[2*k+1];
                auto& ai=next->separatedCue;
                float target=ai&&ai->ready()?1.f:0.f;
                cueMix+=std::clamp(target-cueMix,-1.f/960,1.f/960);
                if(ai&&cueMix>0){
                    a-=cueMix*ai->sample(k,0);b-=cueMix*ai->sample(k,1);
                }
                other[0]+=.019f*(a-other[0]);other[1]+=.019f*(b-other[1]);
                float edge=float(std::min({1.,phase*90,(1-phase)*65,(1-slice)*65}));
                float amount=wet*burst*edge*(vina?.38f:.88f);
                float center=(a+b)*.5f*(1-(ai?cueMix:0));
                l+=amount*(a-.74f*center+.52f*other[0]-.63f*low[0]-.15f*l);
                r+=amount*(b-.74f*center+.52f*other[1]-.63f*low[1]-.15f*r);
            }
            if(!vina)continue;
            float drum=0,duck=0;
            if(opt.drums){
                double t=phase*wall;
                double kick=std::sin(6.283185307*(51*t+2.8*(1-std::exp(-55*t))));
                seed=seed*1664525u+1013904223u;
                float noise=float(seed>>8)/8388608.f-1.f;
                float high=noise-previousNoise;previousNoise=noise;
                float drive=(.69f+.31f*burst)*(1-build);
                drum=float(.56*kick*std::exp(-14*t)*std::min(1.,t*1700))*drive;
                if(phase>=.5)drum+=float(.071*high*std::exp(-42*(t-.5*wall)));
                if(int(std::floor(beat))&1)drum+=float(.145*noise*std::exp(-26*t));
                if(build>0){
                    double roll=offset<-1?2:4;
                    drum+=float(.23*noise*build*std::exp(-39*std::fmod(t,wall/roll)));
                }
                duck=float(.39*drive*std::exp(-16*t));
            }
            // Reinforce the song's own pitched lows on the offbeat.
            float pump=opt.bass?float(.88*std::pow(std::sin(phase*3.141592654),2)-.42):0;
            float sub=.5f*(low[0]+low[1]);
            float bottom=std::tanh(2.2f*sub)*pump*(1-build);
            auto mix=[&](float v,float bass){
                float cut=(opt.drums?.32f:0)+.58f*build;
                return v+wet*(drum+bottom-v*duck-cut*bass);
            };
            l=mix(l,low[0]);r=mix(r,low[1]);
        }
        return true;
    }
};
}
