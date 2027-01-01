// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "osu/aria.h"
#include "plugins/market.h"
#include <fstream>
#include <cwctype>

namespace pm {
namespace {
Pixels osuImage(const Str& path,int size){
    if(path.empty())return {};
    std::ifstream f(fs::path(path),std::ios::binary|std::ios::ate);
    if(!f)return {};
    auto n=std::streamoff(f.tellg());
    if(n<1||n>32*1024*1024)return {};
    std::string data(size_t(n),'\0');
    f.seekg(0);
    if(!f.read(data.data(),n))return {};
    return decodeArtwork(data,size);
}
}

void App::disableOsu(){
    auto& p=pulse;
    p.enabled=false;
    p.indexRequest.request_stop();
    leavePulse(false);
    KillTimer(hwnd,osuAmbientTimer);
    p.refreshing=p.scanning=p.indexed=p.restoringQueue=p.revealSong=false;
    p.track=p.resumeSong=p.shown=0;
    p.choice=p.menu=p.menuStart=p.collection=0;
    p.expandedIndex=-1;
    p.motion.reset();p.flight={};p.frame=0;
    p.collections={L"All collections"};p.query.clear();
    p.order.clear();p.maps.clear();p.filtered.clear();p.matches.clear();
    p.tops.clear();p.headings.clear();
    // Keep already queued audio playable without making plugin tracks
    // persistent members of the regular music library.
    if(std::erase_if(backstack,[](const auto& d){return d.page==Page::Osu;})&&!pages.order.empty()){
        // A pending toggle can finish while Recent is already animating.
        // Its cards refer to positions, not stable page ids.
        if(pages.visible())recentOrder();
        else pages.order.clear();
    }
    if(dest.page==Page::Osu)open({Page::Home},true);
    island.dirty=true;
    request();
}
void App::scanOsu(bool force){
    auto& p=pulse;
    if(!p.enabled||!loaded||p.refreshing||p.preparing()||p.warming||p.open)return;
    p.indexRequest=std::stop_source{};
    p.refreshing=true;p.scanning=p.order.empty();p.status.clear();
    constexpr auto name=L"native-osu-library-v1.json";
    auto cache=cfg.osuFixture.empty()?cfg.root/L"cache"/name:fs::path{};
    const bool tryCache=!force&&p.order.empty();
    const bool restoreOnly=tryCache&&dest.page!=Page::Osu;
    const bool compareCache=!force&&!p.indexed&&!p.order.empty();
    const Id expected=p.resumeSong?p.resumeSong:p.track;
    // Indexing and launching a chart have independent cancellation and
    // workers. A cached row can start immediately while the live scan runs.
    p.indexer.enqueue([this,provider=extensions.module("native-osu"),token=p.indexRequest.get_token(),fixture=cfg.osuFixture,
                       cache,tryCache,restoreOnly,compareCache,expected]{
        if(token.stop_requested())return;
        std::string previous;
        if(tryCache){
            auto saved=osu::cachedIndex(token,cache,previous);
            if(token.stop_requested())return;
            if(expected){
                auto it=std::ranges::find_if(saved.songs,[&](auto& s){return s.audio.id==expected;});
                std::error_code ec;
                if(it==saved.songs.end()||!fs::is_regular_file(it->audio.path,ec)){
                    saved={};previous.clear();
                }
            }
            if(!saved.songs.empty()){
                post([this,token,restoreOnly,saved=std::move(saved)]()mutable{
                    if(token.stop_requested())return;
                    installOsu(std::move(saved),false);
                    if(restoreOnly){
                        // A warm player needs no index worker at startup.
                        // Ask for a fresh index on the first visit instead.
                        pulse.refreshing=pulse.indexed=false;
                        if(dest.page==Page::Osu)scanOsu();
                    }
                });
                if(restoreOnly)return;
            }
        }
        // The initial player may have already consumed the cache. Compare
        // against that same snapshot so visiting the page won't reset a
        // live scroll, search or selection when nothing has changed.
        if(compareCache)osu::cachedIndex(token,cache,previous);
        if(token.stop_requested())return;
        std::optional<osu::Library> found;
        Str error;
        try{
            if(!provider)throw osu::ComponentError("Enable the osu plugin first.");
            found=osu::refreshIndex(token,fixture,cache,previous,provider->directory);
        }
        catch(const osu::ComponentError& e){error=wide(e.what());}
        catch(...){error=L"Could not read osu! Library. Refresh to retry.";}
        if(token.stop_requested())return;
        post([this,token,found=std::move(found),error=std::move(error)]()mutable{
            if(token.stop_requested())return;
            auto& p=pulse;
            p.refreshing=p.scanning=false;
            if(!error.empty()){
                if(!p.indexed||dest.page==Page::Osu)p.status=error;
                if(!p.indexed)resumeOsu();
            }else if(!found)p.indexed=true;
            else{
                // Never replace the difficulty list under a captured chart.
                if(p.preparing()||p.warming||p.open){p.indexed=false;}
                else if(!found->failures||p.order.empty())installOsu(std::move(*found),!p.order.empty());
                else p.status=L"Some beatmaps could not be read. Refresh to try again.";
            }
            request();
        });
    });
    request();
}
void App::installOsu(osu::Library found,bool updating){
    auto& state=pulse;
    auto oldScroll=scroll.get();
    auto shown=state.shown;
    state.scanning=false;state.indexed=true;
    state.collections.resize(1);state.collection=state.menu=0;
    state.maps.clear();state.order.clear();state.shown=0;
    state.order.reserve(found.songs.size());state.maps.reserve(found.songs.size());
    std::unordered_set<Str> names;
    for(auto& entry:found.songs){
        auto id=entry.audio.id;
        if(state.maps.contains(id))continue;
        state.order.push_back(id);state.session.insert(id);
        for(auto& map:entry.maps)for(auto& name:map.collections)
            if(names.insert(name).second)state.collections.push_back(name);
        state.maps.emplace(id,std::move(entry.maps));
        auto [it,inserted]=tracks.try_emplace(id,std::move(entry.audio));
        if(!inserted){
            auto& t=it->second;
            if(t.duration<=0)t.duration=entry.audio.duration;
            t.title=std::move(entry.audio.title);t.artist=std::move(entry.audio.artist);
            t.folded=std::move(entry.audio.folded);
            noArt.erase(id);
        }
    }
    if(!state.collectionName.empty()){
        auto it=std::ranges::find(state.collections,state.collectionName);
        if(it!=state.collections.end())state.collection=int(it-state.collections.begin());
    }
    resumeOsu();
    if(found.failures)state.status=L"Some beatmaps could not be read. Refresh to try again.";
    else if(state.order.empty())state.status=L"No playable beatmaps found in osu! or osu!lazer.";
    if(!state.maps.contains(state.track))state.track=0;
    if(!together.guest()&&state.maps.contains(current))state.track=current;
    if(current&&current==state.track&&mediaRequested)mediaUpdate();
    filterOsu();
    if(updating&&dest.page==Page::Osu&&state.matches.contains(shown)&&!state.matches.at(shown).empty()){
        state.showSong(shown,false);
        scroll.bounds(state.songHeight+state.detailsHeight(),std::max(1.f,scroller.h),reduce);
        scroll.jump(oldScroll);
    }
    if(std::exchange(state.restoringQueue,false)&&current&&state.track==current&&
       playback.queue.size()==1&&playback.queue.front()==current){
        const auto& source=state.expandedIndex>=0&&state.shown==current?state.filtered:state.order;
        auto at=std::ranges::find(source,current);
        if(at!=source.end()){
            playback.reset(source,size_t(at-source.begin()),false,rng);
            island.dirty=libraryDirty=true;syncNext();
        }
    }
    if(dest.page==Page::Osu&&cfg.osuSong>0&&size_t(cfg.osuSong)<=state.order.size()){
        auto index=std::exchange(cfg.osuSong,0)-1;
        pulseAction({A::OsuSong,state.order[index]});
        if(cfg.preview&&cfg.startPosition>0)seek(cfg.startPosition);
    }
    request();
}
void App::resumeOsu(){
    auto id=std::exchange(pulse.resumeSong,Id{});
    if(!id||current||together.guest())return;
    if(pulse.maps.contains(id)){
        pulse.track=id;pulse.restoringQueue=true;
        playback.reset(Ids{id},0,false,rng);
        current=id;
        mixState=initialMix(current);
        // Stable folders do not carry a duration. Reuse the last actual
        // decoder length until playback supplies a fresh one.
        double duration=_wtoi(settings[L"osuDuration"].c_str())*.001;
        if(duration>0)active()->duration=duration;
        length=std::max(0.,active()->duration);
        auto saved=cfg.startPosition>0?cfg.startPosition:_wtoi(settings[L"osuPosition"].c_str())*.001;
        position=length>0?std::clamp(saved,0.,length):std::max(0.,saved);
    }else if(!playback.queue.empty()){
        current=playback.queue[playback.cursor];
        restorePosition();
    }
    if(current){
        island.dirty=libraryDirty=true;
        switched(false);
    }
    prepareResume();
}
void App::rememberDifficulty(){
    auto& p=pulse;
    auto id=p.shown;
    auto chart=stableId(p.maps.at(id)[p.matches.at(id)[p.choice]].chart);
    if(p.preferredMaps[id]==chart)return;
    p.preferredMaps[id]=chart;
    if(!cfg.preview)files.enqueue([this,id,chart]{
        store.save({{L"osuMap:"+std::to_wstring(id),std::to_wstring(chart)}});
    });
}
void App::filterOsu(){
    auto& p=pulse;
    const auto queryKey=searchKey(p.query);
    static constexpr View modes[]={L"",L"osu",L"taiko",L"fruits",L"mania"};
    ++p.revision;
    p.filtered.clear();p.matches.clear();p.headings.clear();p.tops.clear();
    for(auto id:p.order)if(auto t=song(id)){
        bool matchSet=queryKey.empty()||searchKey(t->title+L" "+t->artist).contains(queryKey);
        const auto& maps=p.maps.at(id);
        auto& visibleMaps=p.matches[id];
        for(int i=0;i<int(maps.size());++i){
            auto& map=maps[i];
            if(p.mode&&map.mode!=modes[p.mode])continue;
            if(p.collection&&std::ranges::find(map.collections,p.collections[p.collection])==map.collections.end())continue;
            if(map.stars<p.low*.1||(p.high<100&&map.stars>p.high*.1))continue;
            if(!matchSet&&!searchKey(map.name+L" "+map.mapper).contains(queryKey))continue;
            visibleMaps.push_back(i);
        }
        if(!visibleMaps.empty())p.filtered.push_back(id);
    }
    auto hardest=[&](Id id){return p.maps.at(id)[p.matches.at(id).back()].stars;};
    auto groupName=[&](Id id)->Str{
        auto t=song(id);
        switch(p.group){
        case 1:return Str(1,wchar_t(std::towupper(t->title.empty()?L'#':t->title.front())));
        case 2:return t->artist.empty()?L"Unknown artist":t->artist;
        case 3:return std::format(L"{} ★",int(hardest(id)));
        case 4:return std::format(L"{} min",int(t->duration/60));
        default:return {};
        }
    };
    if(p.group||p.sort)std::stable_sort(p.filtered.begin(),p.filtered.end(),[&](Id a,Id b){
        if(p.group==3&&int(hardest(a))!=int(hardest(b)))return int(hardest(a))<int(hardest(b));
        if(p.group&&groupName(a)!=groupName(b))return groupName(a)<groupName(b);
        switch(p.sort){
        case 1:return song(a)->artist<song(b)->artist;
        case 2:return hardest(a)<hardest(b);
        case 3:return song(a)->duration<song(b)->duration;
        case 4:return p.maps.at(a)[p.matches.at(a).front()].mapper<p.maps.at(b)[p.matches.at(b).front()].mapper;
        default:return false;
        }
    });
    p.songHeight=0;
    Str previousLabel;
    for(auto id:p.filtered){
        auto label=groupName(id);
        bool header=label!=previousLabel;
        previousLabel=label;
        if(header)p.songHeight+=31;
        p.headings.push_back(header?label:Str{});
        p.tops.push_back(p.songHeight);
        p.songHeight+=Pulse::songStride;
    }
    auto preferred=p.track?p.track:p.lastSong;
    bool matched=preferred&&p.matches.contains(preferred)&&!p.matches.at(preferred).empty();
    p.showSong(matched?preferred:p.filtered.empty()?0:p.filtered.front(),matched);
    if(dest.page==Page::Osu)scroll.reset();
    request();
}
void App::osuCover(Id id,Rect r,float radius){
    auto& maps=pulse.maps.at(id);
    // Upgrade only the opened sleeve. Reuse its cache entry for the list.
    int size=r.h>210?1024:r.w>210?512:256;
    bool painted=drawArt(id,r,radius);
    if(painted&&canvas.imageSize(id)>=size)return;
    if(!pending.contains(id)&&!noArt.contains(id)&&pending.size()<24){
        auto source=std::ranges::find_if(maps,[](const auto& map){return !map.background.empty();});
        Str bg=source==maps.end()?Str{}:source->background;
        if(bg.empty())noArt.insert(id);
        else{
            pending.insert(id);
            auto lane=size_t(std::ranges::min_element(artworkLoads)-artworkLoads.begin());
            ++artworkLoads[lane];
            artworkWorkers[lane].enqueue([this,id,lane,size,bg=std::move(bg)]{
                auto art=osuImage(bg,size);
                post([this,id,lane,size,art=std::move(art)]()mutable{
                    --artworkLoads[lane];pending.erase(id);
                    if(art.width)uploadArt(id,art,size);else noArt.insert(id);
                    request();
                });
            });
        }
    }
    if(painted)return;
    canvas.box(r,radius,theme.high);
    canvas.icon(ic::music_note,r,23,theme.sub);
}
bool App::canPulse()const{
    return pulse.enabled&&current&&pulse.track==current&&pulse.maps.contains(current)&&!together.guest();
}
void App::openPulse(bool launch){
    if(!canPulse()||pulse.open||pulse.preparing())return;
    pulse.menu=0;
    if(typing)lostFocus();
    if(upNext.open)toggleUpNext(false);
    if(islandPull.overlay()&&!islandPull.pulling()){islandPull={};islandPanel={};}
    if(dest.page!=Page::Osu)go(Page::Osu);
    auto& p=pulse;
    if(p.shown!=current){
        if(!p.matches.contains(current)||p.matches.at(current).empty()){
            p.query.clear();p.mode=p.low=p.collection=0;p.high=100;
            p.collectionName.clear();filterOsu();
        }
        p.showSong(current,true);
    }else p.revealSong=true;
    hot=pressed=focus=0;
    if(launch&&p.expandedIndex>=0&&!p.scanning){
        // Launching the highlighted fallback after filtering isn't a new
        // explicit difficulty selection. Preserve the user's saved map.
        preparePulse(false);
    }else if(cfg.osuDifficulty>0){
        auto index=std::exchange(cfg.osuDifficulty,0)-1;
        if(size_t(index)<p.maps.at(current).size())pulseAction({A::PulseStart,current,index});
    }
    request();
}
void App::leavePulse(bool animate){
    auto& p=pulse;
    // Keep the final frame alive until the glass surface has folded back.
    // On cancellation reverse the existing springs from their current pose.
    if(animate&&!reduce&&canPulse()&&islandAvailable()&&
       (p.open||(p.launching&&islandPull.panel.unit()>.001f))){
        if(p.open){
            islandPull={};
            islandPull.stage.jump(1);islandPull.panel.jump(1);
        }
        islandPull.cancel();
        islandPull.panel.to(1);
        p.open=p.launching=false;p.returning=true;
        p.loadUntil=0;
        hot=pressed=focus=0;
        request();return;
    }
    p.request.request_stop();
    if(p.launching||p.returning){islandPull={};islandPanel={};}
    p.open=p.launching=p.busy=p.returning=p.warming=false;
    p.loadUntil=0;
    p.chart={};p.status.clear();p.background=0;
    if(p.aria){
        p.aria->bitmap.Reset();p.aria->context.Reset();
        p.worker.enqueue([old=std::move(p.aria)]{});
    }
    hot=pressed=focus=0;
    request();
}
void App::startOsu(Id id,Call started){
    auto& source=pulse.filtered;
    auto at=std::ranges::find(source,id);
    if(at==source.end()){start({id},0,false,std::move(started));return;}
    // Capture the user's visible order. Subsequent searches must not edit
    // this queue or discard songs explicitly queued with Play next.
    start(source,size_t(at-source.begin()),false,std::move(started),trackRevision);
}
void App::queueOsuNext(Id id){
    if(!pulse.maps.contains(id)||pulse.scanning||pulse.preparing()||together.guest())return;
    if(!current||playback.queue.empty()){pulseAction({A::OsuSong,id});return;}
    if(playback.cursor>=playback.queue.size())return;
    cancelMusicBatch(true);resetShuffle();
    auto& queue=playback.queue;
    auto next=playback.cursor+1;
    auto it=std::find(queue.begin()+next,queue.end(),id);
    if(it!=queue.end()){
        auto from=size_t(it-queue.begin());
        if(from!=next&&!changeRoomQueue(from,next))return;
        playback.manualEnd=std::max(playback.manualEnd,next+1);
    }else{
        auto to=playback.insert(id,true);
        queueEdit(-1,int(to),int(playback.cursor));
        saveQueue(true);
    }
    syncNext();showToast(L"Playing next");
}
void App::pulseAction(Action a){
    if(!pulse.enabled)return;
    auto& p=pulse;
    switch(a.type){
    case A::OsuLibrary:
        go(Page::Osu);break;
    case A::OsuRefresh:scanOsu(true);break;
    case A::OsuNext:queueOsuNext(a.arg);break;
    case A::PulseClear:lostFocus();p.query.clear();p.menu=0;filterOsu();break;
    case A::OsuFilter:
        if(a.slot<0){
            p.menu=p.menu==int(a.arg)?0:int(a.arg);
            p.menuStart=p.menu==3?std::clamp(p.collection-3,0,std::max(0,int(p.collections.size())-5)):0;
        }else{
            switch(a.arg){
            case 1:p.sort=a.slot;break;
            case 2:p.group=a.slot;break;
            case 3:
                if(size_t(a.slot)>=p.collections.size())break;
                p.collection=a.slot;p.collectionName=a.slot?p.collections[a.slot]:Str{};break;
            case 4:p.mode=a.slot;break;
            default:break;
            }
            p.menu=0;filterOsu();
        }
        break;
    case A::OsuSong:
        if(dest.page!=Page::Osu||p.scanning||p.preparing()||p.warming||!p.maps.contains(a.arg)||together.guest())break;
        if(typing)lostFocus();
        p.lastSong=p.track=a.arg;p.status.clear();
        if(p.shown==a.arg&&current==a.arg&&cfg.osuDifficulty<=0){p.revealSong=true;if(!playing)play();break;}
        p.showSong(a.arg,true);
        // Begin the visual response at input time, before artwork and audio.
        request();
        startOsu(a.arg,[this]{
            if(dest.page!=Page::Osu)return;
            if(!cfg.preview)pulse.loadUntil=now()+.20;
            if(cfg.osuDifficulty>0)openPulse();
        });
        break;
    case A::Pulse:openPulse();break;
    case A::PulseClose:leavePulse();break;
    case A::PulseStart:{
        if(dest.page!=Page::Osu||p.scanning||p.preparing()||p.warming||p.shown!=a.arg||!p.maps.contains(a.arg)||
            together.guest()||size_t(a.slot)>=p.matches.at(a.arg).size())break;
        if(typing)lostFocus();
        if(!canPulse()||current!=a.arg){
            p.track=a.arg;
            startOsu(a.arg,[this,a]{if(canPulse()&&current==a.arg)pulseAction(a);});
            return;
        }
        p.choice=a.slot;
        rememberDifficulty();
        preparePulse(false);
        break;
    }
    default:break;
    }
    request();
}
// A drag can finish on either side of the worker callback. Only a full
// release commits the prepared frame, and a cancelled drag revokes its token.
void App::preparePulse(bool warm){
    auto& p=pulse;
    if(p.warming){
        if(warm)return;
        p.warming=false;
        p.launching=p.aria||!p.chart.notes.empty();
        p.busy=!p.launching;
        request();return;
    }
    p.warming=warm;p.busy=!warm;p.status.clear();
    p.loadUntil=0;
    p.request.request_stop();p.request=std::stop_source{};
    auto map=p.maps.at(current)[p.matches.at(current)[p.choice]];
    auto w=UINT(std::lround(canvas.w()*scale)),h=UINT(std::lround(canvas.h()*scale));
    double ms=(cfg.preview?cfg.startPosition:position)*1000;
    p.worker.enqueue([this,provider=extensions.module("native-osu"),map=std::move(map),id=current,token=p.request.get_token(),w,h,ms]{
        osu::Chart chart;Pixels image;
        Str error;
        std::shared_ptr<osu::Aria> aria;
        if(token.stop_requested())return;
        try{
            if(map.mode==L"osu"){
                auto renderer=std::make_shared<osu::Aria>();
                if(!provider)throw osu::ComponentError("Enable the osu plugin first.");
                renderer->lease=provider;
                if(renderer->init(map,w,h,provider->surface,token)&&!token.stop_requested()&&renderer->frame(ms,renderer->pixels,token)){
                    renderer->presented=ms;
                    renderer->fresh=true;
                    aria=std::move(renderer);
                }
            }else{
                chart=osu::readChart(map,token);
                if(!token.stop_requested())image=osuImage(map.background,std::clamp(int(std::max(w,h)),720,1920));
            }
        }catch(const osu::ComponentError& e){error=wide(e.what());}
        catch(...){}
        if(token.stop_requested())return;
        post([this,token,id,error=std::move(error),aria=std::move(aria),chart=std::move(chart),image=std::move(image)]()mutable{
            if(token.stop_requested())return;
            if(current!=id||pulse.shown!=id||dest.page!=Page::Osu||!islandAvailable()){
                leavePulse();return;
            }
            pulse.busy=false;
            if(!aria&&chart.notes.empty()){pulse.warming=false;pulse.loadUntil=0;pulse.status=error.empty()?L"Could not render this difficulty.":std::move(error);request();return;}
            pulse.aria=std::move(aria);
            pulse.chart=std::move(chart);
            if(image.width){
                pulse.background=stableId(L"osu-stage:"+std::to_wstring(id)+L":"+std::to_wstring(pulse.choice));
                canvas.upload(pulse.background,std::move(image));
            }
            if(!pulse.warming){
                pulse.launching=true;
                islandPull={};
            }
            request();
        });
    });
}
void App::pulseKey(UINT key,bool down,bool repeat){
    if(!down)return;
    if(!pulse.open&&!pulse.launching&&dest.page==Page::Osu){
        if(key==VK_ESCAPE){leavePulse();return;}
        if(pulse.preparing()||pulse.expandedIndex<0||!pulse.maps.contains(pulse.shown))return;
        if(key==VK_UP||key==VK_DOWN){
            focus=0;
            int count=int(pulse.matches.at(pulse.shown).size());
            int index=std::clamp(pulse.choice+(key==VK_UP?-1:1),0,count-1);
            if(index!=pulse.choice){
                pulse.choice=index;rememberDifficulty();
                float center=pulse.tops[pulse.expandedIndex]+Pulse::songStride+(index+.5f)*Pulse::mapStride;
                scroll.to(center-scroll.page()*.5);
                request();
            }
        }else if(key==VK_RETURN&&!repeat)pulseAction({A::PulseStart,pulse.shown,pulse.choice});
        return;
    }
    if(key==VK_ESCAPE)leavePulse();
    else if(key==VK_SPACE&&!repeat)play();
    else if(key==VK_LEFT||key==VK_RIGHT)seek(position+(key==VK_RIGHT?5:-5));
    else if(key==VK_F11&&!repeat)fullscreen(!immersive);
}
}
