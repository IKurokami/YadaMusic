#include "ui/app.h"
#include <ctime>
namespace pm {
Source App::playSource(const Track& track){
    Source source{track.id,track.path,track.gain};
    if(track.music()){
        if(!locations.contains(track.id)){
            if(locations.size()>=4)std::erase_if(locations,[&](auto& row){return row.first!=current;});
            locations[track.id]=provider->resolver(track.path.substr(4),quality);
        }
        source.resolve=locations.at(track.id);
    }
    return source;
}
Source App::nextSong(){
    auto next=playback.next();
    if(next)if(auto t=song(playback.queue[*next]))return playSource(*t);
    return {};
}
void App::syncNext(){if(current)audio->setNext(current,nextSong());}
void App::start(Ids order,size_t index,bool random){
    if(order.empty())return;
    Id selected=order[std::min(index,order.size()-1)];
    std::erase_if(order,[&](Id id){return !available(id);});if(order.empty())return;
    if(index>=order.size()||order[index]!=selected)index=std::min(size_t(std::find(order.begin(),order.end(),selected)-order.begin()),order.size()-1);
    playback.reset(std::move(order),index,random,rng);
    moveTo(playback.cursor);saveQueue();libraryDirty=true;
}
void App::moveTo(size_t index,double from,bool playNow){
    if(index>=playback.queue.size())return;
    auto t=song(playback.queue[index]);if(!t)return;
    bool different=current!=t->id;
    if(different){
        previousCover=current;
        trackDirection=index<playback.cursor?-1:1;
    }
    playback.cursor=index;current=t->id;
    position=from;scrub=-1;length=t->duration;playing=playNow;
    recordPlay=playNow;playbackProblem.clear();
    if(playNow||from>0){audio->load(playSource(*t),nextSong(),from,playNow);readyToPlay=true;}
    else {audio->stop();readyToPlay=false;}
    if(different||playNow)switched(false);else mediaUpdate();
    request();
}
void App::markPlayed(){
    auto t=active();if(!t)return;
    if(island.lastTrack!=current||t->music()){
        if(island.mode==IslandMode::Upcoming&&island.preview==current&&island.art.w>0)setFlight(current,island.art);
        island.announceUntil=now()+2;SetTimer(hwnd,13,2010,nullptr);
    }
    if(t->music()&&std::ranges::find(all,current)==all.end())all.push_back(current);
    ++t->plays;t->last=std::time(nullptr);saveTrack(current);
    extendRadio();
    if(dest.page==Page::History||dest.page==Page::Stats||dest.page==Page::Home||t->music())libraryDirty=true;
    request();
}
void App::switched(bool count){
    upNext.recenter=true;
    if(!radio&&filterSeed&&filterSeed!=current)cancelRadio();
    if(auto t=active()){
        length=t->duration;
        if(count)markPlayed();
        if(seeds.contains(current)&&dynamic)updateTheme();
        readLines();nowArt.jump(0);nowArt.to(1);
        mediaUpdate();
    }
    syncNext();
}
void App::play(){
    if(!current){show(Dialog::Add);return;}
    if(!readyToPlay||audio->current!=current||FAILED(audio->error)){
        moveTo(playback.cursor,position>=length-.05?0:position,true);return;
    }
    playing=!playing;audio->pause(!playing);mediaUpdate();request();
}
void App::skip(int delta,bool natural){
    if(playback.queue.empty())return;
    if(delta<0&&position>3&&!natural){seek(0);return;}
    if(natural){
        if(auto next=playback.next()){moveTo(*next);return;}
        playing=false;readyToPlay=false;position=0;mediaUpdate();request();return;
    }
    size_t i=delta>0?(playback.cursor+1)%playback.queue.size():(playback.cursor+playback.queue.size()-1)%playback.queue.size();
    moveTo(i);trackDirection=delta<0?-1:1;
}
void App::seek(double at){
    if(!active()||length<=0)return;
    position=std::clamp(at,0.,std::max(0.,length-.02));scrub=-1;
    playbackProblem.clear();
    audio->load(playSource(*active()),nextSong(),position,playing);readyToPlay=true;freeScrollUntil=0;
    mediaUpdate();request();
}
void App::readLines(){
    lyricRequest.request_stop();lyricRequest=std::stop_source{};
    lyrics={};lyricIndex=-1;freeScrollUntil=0;textWaiting=false;
    if(auto t=active()){
        textWaiting=true;
        pictures.enqueue([this,t=*t,token=lyricRequest.get_token()]{
            auto text=readLyrics(t,cfg.root);
            post([this,text=std::move(text),id=t.id,token]()mutable{
                if(token.stop_requested()||current!=id)return;
                lyrics=std::move(text);textWaiting=false;lyricIndex=-1;
                if(lyrics.lines.empty()&&active()&&active()->music()&&(playing||dest.page==Page::Lyrics))lookupMusicLyrics(*active());
            });
        },true);
    }
}
void App::onlineLyrics(){
    if(!active()||lookup||textWaiting)return;
    if(active()->music()&&lyrics.lines.empty()&&!textWaiting){lookupMusicLyrics(*active());return;}
    lookup=true;request();
    network.enqueue([this,t=*active(),limit=cacheMb-cacheMb/2,token=lyricRequest.get_token()]{
        auto result=findLyrics(t,token);
        if(!result.empty()&&limit){
            auto path=lyricPath(cfg.root,t.id);fs::create_directories(path.parent_path());
            if(writeText(path,result))trimCache(path.parent_path(),limit);
        }
        auto lines=parseLyrics(result);
        post([this,id=t.id,token,lines=std::move(lines)]()mutable{
            lookup=false;if(current!=id||token.stop_requested())return;
            if(lines.lines.empty())showToast(L"No lyrics found on LRCLIB");
            else{lyrics=std::move(lines);lyrics.source=L"LRCLIB";lyricIndex=-1;freeScrollUntil=0;}
        });
    });
}
void App::applyFx(){audio->update(fx);request();}
void App::setVolume(float v){
    volume=std::clamp(v,0.f,1.f);muted=volume==0;audio->volume=cfg.hidden?0:volume;request();
}
void App::adjust(Action a,double value,bool final){
    switch(a.type){
    case A::Seek:scrub=value;if(final)seek(value);break;
    case A::Volume:setVolume(float(value));break;
    case A::Band:fx.bands[a.arg]=float(std::round(value));fx.enabled=true;preset=-1;applyFx();break;
    case A::Bass:fx.bass=float(std::round(value));applyFx();break;
    case A::Fade:fx.fade=int(std::round(value));applyFx();break;
    case A::Cache:cacheMb=int(std::round(value/8)*8);
        if(final)files.enqueue([this,n=cacheMb]{trimCache(cfg.root/L"cache",n-n/2);provider->cacheLimit(n/2);});break;
    case A::Scroll:setScroll(value,false);break;
    case A::Offset:if(auto t=active()){
        t->offset=int(std::round(value/10)*10);if(final)saveTrack(current);freeScrollUntil=0;
    }break;
    default:break;
    }
    request();
}
}
