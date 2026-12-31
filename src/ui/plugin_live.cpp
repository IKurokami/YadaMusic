// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include <charconv>

namespace pm {
namespace {
uint32_t rgb24(Color c){
    auto byte=[](float x){return uint32_t(std::lround(255*std::clamp(x,0.f,1.f)));};
    return byte(c.r)<<16|byte(c.g)<<8|byte(c.b);
}
bool parseValue(std::string_view s,double& value){
    if(s.empty())return false;
    auto r=std::from_chars(s.data(),s.data()+s.size(),value);
    return r.ec==std::errc{}&&r.ptr==s.data()+s.size()&&std::isfinite(value);
}
}
YadaLiveV1 App::pluginSnapshot(unsigned fields){
    YadaLiveV1 out{};
    auto& cache=pluginLive;
    const bool guest=together.guest();
    if(fields&YADA_AUDIO){
        out.available|=YADA_AUDIO;
        if(audio&&(guest?together.status.music.playing:playing)&&!displayActivity.asleep()){
            auto& s=guest&&together.room?together.room->visualizer():audio->visualizer;
            s.requestPanel();
            auto read=[](const auto& v){return v.load(std::memory_order_relaxed);};
            for(size_t i=0;i<s.bands.size();++i)out.bands[i]=read(s.bands[i]);
            for(size_t i=0;i<s.wave.size();++i)out.wave[i]=std::clamp(read(s.wave[i]),-1.f,1.f);
            out.bass=read(s.bass);out.mid=read(s.mid);out.high=read(s.high);
            out.energy=read(s.energy);out.beat=read(s.beat);
        }
    }
    if(fields&YADA_PALETTE){
        out.available|=YADA_PALETTE;
        auto it=seeds.find(current);
        out.seed=it==seeds.end()?0x5364b7:it->second&0xffffff;
        if(!cache.hasPalette||cache.paletteSeed!=out.seed||cache.dark!=dark){
            auto colors=Theme::make(out.seed,dark);
            cache.paletteSeed=out.seed;cache.dark=dark;cache.hasPalette=true;
            cache.accent=rgb24(colors.accent);cache.background=rgb24(colors.bg);cache.foreground=rgb24(colors.ink);
        }
        out.accent=cache.accent;out.background=cache.background;out.foreground=cache.foreground;
    }
    if(fields&YADA_ROOM){
        out.available|=YADA_ROOM;
        out.live=together.status.live;out.guest=guest;
        out.people=uint32_t(together.status.people.size());
        out.requests=uint32_t(together.status.requests.size());
    }
    if(fields&YADA_STATS){
        out.available|=YADA_STATS;
        if(now()>=cache.statsUntil){
            cache.plays=cache.songs=cache.liked=0;
            for(auto id:all)if(auto t=song(id)){
                ++cache.songs;cache.plays+=t->plays;cache.liked+=t->liked;
            }
            cache.statsUntil=now()+5.;
        }
        out.plays=cache.plays;out.songs=cache.songs;out.liked=cache.liked;
    }
    if(fields&YADA_TRANSPORT){
        out.available|=YADA_TRANSPORT;
        out.speed=guest?together.status.music.rate:resolveSpeed(fx,mixState).ratio();
        out.loopStart=cache.start;out.loopEnd=cache.end;
    }
#if YADA_FULL
    if(fields&YADA_DECKS){
        out.available|=YADA_DECKS;
        auto& m=decks.mix;
        out.cross=m.cross;
        for(int i=0;i<2;++i){
            auto& d=out.decks[i];auto& strip=m.side[i].strip;
            d.loaded=i?song(decks.deck[i].id)!=nullptr:active()!=nullptr;
            d.playing=d.loaded&&playing&&(i?m.runB:!m.holdA);
            d.position=deckPosition(i);d.bpm=decks.deck[i].bpm();
            d.loop=m.side[i].loop!=0;d.level=strip.level;
            d.low=strip.low;d.mid=strip.mid;d.high=strip.high;d.filter=strip.filter;
        }
    }
#endif
    return out;
}
void App::stopPluginLoop(){
    if(!pluginLive.owner.empty()&&hwnd)KillTimer(hwnd,plugins::loopTimer);
    pluginLive.owner.clear();pluginLive.track=0;pluginLive.start=pluginLive.end=0;
}
void App::pluginClock(){
    auto& loop=pluginLive;
    if(loop.owner.empty())return;
    if(closing||loop.track!=current||!extensions.active(loop.owner)||together.guest()||
       pulse.active()||decks.engaged||fx.automatic.mode||loop.end>length){
        stopPluginLoop();return;
    }
    if(!playing||!audio||audio->current!=current||scrub>=0||guide.active)return;
    if(audio->position.load()>=loop.end)seek(loop.start);
}
bool App::pluginControl(std::string_view owner,std::string_view command,std::string_view value){
    if(closing||extensions.busy||extensions.safe||modal||guide.active||together.guest()||
       pulse.active()||!active()||!extensions.active(owner))return false;
    if(command=="loop"){
        if(value=="off"){
            if(pluginLive.owner!=owner)return false;
            stopPluginLoop();return true;
        }
        double a{},b{};
        auto split=value.find(',');
        if(decks.engaged||fx.automatic.mode||split==value.npos||!parseValue(value.substr(0,split),a)||
           !parseValue(value.substr(split+1),b)||!pluginLive.loopValid(a,b,length)||
           (!pluginLive.owner.empty()&&pluginLive.owner!=owner))return false;
        if(!SetTimer(hwnd,plugins::loopTimer,20,nullptr))return false;
        pluginLive.owner=owner;pluginLive.track=current;pluginLive.start=a;pluginLive.end=b;
        if(position<a||position>=b)seek(a);
        return true;
    }
#if YADA_FULL
    if(fx.automatic.mode)return false;
    if(command=="speed"){
        double ratio{};
        if(!parseValue(value,ratio)||ratio<.70||ratio>1.50||mixState.compare)return false;
        auto p=mixState.songSettings(fx.studio);
        if(!p.intensity)return false;
        int target=100+int(std::round((ratio*100.-100.)*100./p.intensity));
        if(target<70||target>150)return false;
        remixAction({A::MixValue,Studio::Speed,target},true,true);
        return true;
    }
    if(command=="deck"&&dest.page==Page::Remix&&value.size()>2&&value[1]=='.'&&
       (value[0]=='A'||value[0]=='B')){
        using D=Decks;
        int i=value[0]-'A';
        if(i&&!song(decks.deck[1].id))return false;
        auto op=value.substr(2);
        static constexpr std::pair<std::string_view,Id> buttons[]={
            {"play",D::Start},{"cue",D::Cue},{"sync",D::Sync},{"loop",D::Loop},
            {"in",D::In},{"out",D::Out},{"half",D::Half},{"double",D::Twice}};
        for(auto [name,key]:buttons)if(op==name){
            stopPluginLoop();deckAction({A::Deck,key,i},false);return true;
        }
        struct Fader {std::string_view name;Id key;int lo,hi;};
        static constexpr Fader faders[]={{"level",D::Level,0,100},{"cross",D::Cross,0,100},
            {"tempo",D::Tempo,70,150},{"low",D::Low,-26,6},{"mid",D::Mid,-26,6},
            {"high",D::High,-26,6},{"filter",D::Filter,-100,100},{"trim",D::Trim,-60,9}};
        auto sep=op.find('=');
        double amount{};
        if(sep==op.npos||!parseValue(op.substr(sep+1),amount))return false;
        for(auto f:faders)if(op.substr(0,sep)==f.name&&amount>=f.lo&&amount<=f.hi){
            stopPluginLoop();deckAdjust({A::Deck,f.key,i},amount,true);return true;
        }
    }
#endif
    return false;
}
}
