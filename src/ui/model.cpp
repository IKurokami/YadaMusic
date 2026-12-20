#include "models/home_picks.h"
#include "ui/app.h"
#include "audio/decoder.h"
#include <ctime>
#include <numeric>
#include <sstream>
namespace pm {
void App::post(Call work){
    if(closing)return;
    std::scoped_lock lock(mailbox);
    ready.push_back(std::move(work));
    if(ready.size()==1)PostMessageW(hwnd,dispatchMessage,0,0);
}
void App::drain(){
    auto until=now()+.002;
    for(;;){
        Call next;
        {
            std::scoped_lock lock(mailbox);
            if(ready.empty())break;
            if(now()>=until){PostMessageW(hwnd,dispatchMessage,0,0);break;}
            next=std::move(ready.front());ready.pop_front();
        }
        next();
    }
    request();
}
void App::showToast(Str text,double seconds){
    island.problem=false;
    if(searchFocus||island.hover)island.delayedNotice=seconds;
    toast=std::move(text);toastUntil=now()+seconds;
    SetTimer(hwnd,2,UINT(seconds*1000)+5,nullptr);request();
}
void App::messageError(Str text){showToast(std::move(text),5);island.problem=true;}
void App::loadBrand(){
    pictures.enqueue([this]{
        Track logo;
        auto p=artwork(logo,384);post([this,p=std::move(p)]{canvas.upload(0,p);});
    });
}
void App::load(){
    loadBrand();
    pictures.error=network.error=[this](Str s){post([this,s]{lookup=false;importing=0;messageError(s);});};
    files.error=[this](Str s){post([this,s]{
        if(!loaded)loadError=s.empty()?L"Try opening Pixel Music again.":s;
        else{lookup=false;importing=0;messageError(s);}
    });};
    files.enqueue([this]{
        store.open(cfg.root);
        auto lib=store.read();for(auto& t:lib.tracks)t.prepare();
        post([this,lib=std::move(lib)]()mutable{hydrate(std::move(lib));});
    });
}
Track* App::song(Id id){auto i=tracks.find(id);return i==tracks.end()?nullptr:&i->second;}
bool App::available(Id id){return tracks.contains(id);}
void App::hydrate(Library lib){
    versions=std::move(lib.versions);
    if(lib.invalidMix)messageError(L"Some remix versions are damaged or need a newer app");
    settings=std::move(lib.settings);
    auto num=[&](Str name,int fallback){
        auto it=settings.find(name);return it==settings.end()?fallback:_wtoi(it->second.c_str());
    };
    pulse.options.difficulty=std::clamp(num(L"pulseDifficulty",40),0,100);
    pulse.options.singles=std::clamp(num(L"pulseSingles",65),0,100);
    pulse.options.doubles=std::clamp(num(L"pulseDoubles",30),0,100);
    pulse.options.holds=std::clamp(num(L"pulseHolds",25),0,100);
    pulse.offset=std::clamp(num(L"pulseOffset",0),-200,200);
    pulse.dim=std::clamp(num(L"pulseDim",58),0,100);
    for(int i=0;i<pm::rhythm::SkillCount;++i)
        pulse.options.weights[i]=std::clamp(num(std::format(L"pulseWeight{}",i),50),0,100);
    volume=std::clamp(num(L"volume",68)*.01f,0.f,1.f);muted=cfg.muted||num(L"muted",0);
    playback.repeat=std::clamp(num(L"repeat",0),0,2);playback.shuffled=num(L"shuffle",0)!=0;
    dynamic=num(L"dynamic",1)!=0;themeMode=cfg.dark?2:cfg.light?1:std::clamp(num(L"theme",0),0,2);
    canvas.glassBlur=std::clamp(num(L"glassBlur",0),0,100);
    userReduced=num(L"reduced",0)!=0;cacheMb=std::clamp(num(L"cache",64),0,1024);
    quality=yt::Quality(std::clamp(num(L"musicQuality",0),0,2));
    autoplayRadio=num(L"autoplayRadio",1)!=0;
    syncSources=num(L"syncSources",1)!=0;
#if PIXEL_LYRIC_EFFECTS
    stage.style=kinetic::Style(std::clamp(num(L"lyricMotion",0),0,int(kinetic::styles)-1));
    stage.font=std::clamp(num(L"lyricFont",0),0,lyricFontCount-1);
#endif
    if(auto it=settings.find(L"lyricCaption");it!=settings.end())stage.caption=it->second;
#if PIXEL_LYRIC_EFFECTS
    // Keep pins stable when a new effect is inserted in a future catalog.
    for(int i:kinetic::textGroups){
        auto saved=settings.find(std::format(L"lyricPart{}",i));
        if(saved==settings.end()||saved->second.empty())continue;
        auto parts=kinetic::lyricParts(i);
        auto found=std::ranges::find(parts,saved->second,&kinetic::Part::key);
        if(found!=parts.end())stage.pins[i]=unsigned(found-parts.begin())+1;
    }
#endif
    onlineSuggestions=num(L"onlineSuggestions",1)!=0;
    compactHome=num(L"compactHome",0)!=0;
    saveSearches=num(L"saveSearches",1)!=0;
    files.enqueue([this,n=cacheMb]{provider->cacheLimit(n/2);});
    // The protected account store owns the active selection, including guest mode.
    // An outdated settings snapshot must not start Home as a guest.
    accountAction({yt::Action::Restore});
    mini=num(L"mini",0)!=0;sort=std::clamp(num(L"sort",0),0,4);descending=num(L"descending",0)!=0;
    fx.enabled=num(L"eq",0)!=0;fx.bass=float(std::clamp(num(L"bass",0),0,12));
    fx.beatMix=num(L"beatMix",0)!=0;
    fx.normalize=num(L"normalize",0)!=0;fx.fade=std::clamp(num(L"fade",0),0,15);preset=std::clamp(num(L"preset",0),-1,7);
    fx.speed.mode=SpeedMode(std::clamp(num(L"speedMode",0),0,int(SpeedMode::SpeedUp)));
    fx.speed.percent=std::clamp(num(L"speedPercent",125),PlaybackSpeed::minimum,PlaybackSpeed::maximum);
    eq.curve=num(L"eqCurve",0)!=0;
    eq.lastBass=std::clamp(num(L"lastBass",5),1,12);eq.lastFade=std::clamp(num(L"lastFade",4),1,15);
    for(int i=0;i<10;i++)fx.bands[i]=float(std::clamp(num(L"band"+std::to_wstring(i),0),-12,12));
    audio->volume=cfg.hidden||muted?0:volume;audio->update(fx);
    volumeFill.jump(muted?0:volume);
    tracks.reserve(lib.tracks.size());
    all.reserve(lib.tracks.size());
    const bool hasMarks=std::ranges::any_of(settings,[](const auto& entry){return entry.first.starts_with(L"marks");});
    for(auto& t:lib.tracks){
        if(t.online()&&!t.music())continue;
        auto id=t.id;
        if(t.music())musicRecords.insert(id);
        if(!t.music()||t.liked||t.plays)all.push_back(id);
        tracks.emplace(id,std::move(t));
        if(!hasMarks)continue;
        auto value=settings.find(L"marks"+std::to_wstring(id));
        if(value!=settings.end()){
            std::wistringstream s(value->second);double at;
            while(s>>at)marks[id].push_back(at);
        }
    }
    lists=std::move(lib.lists);playback.queue=std::move(lib.queue);
    std::erase_if(playback.queue,[&](Id id){return !available(id);});
    if(playback.queue.empty())for(auto id:all)if(available(id))playback.queue.push_back(id);
    if(playback.shuffled){
        std::wistringstream saved(settings[L"originalOrder"]);
        Id id;while(saved>>id)if(available(id))playback.original.push_back(id);
        auto a=playback.original,b=playback.queue;
        std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());
        if(a.empty()||a!=b)playback.edited();
    }
    if(!playback.queue.empty()){
        playback.cursor=std::min(playback.queue.size()-1,size_t(std::max(0,num(L"cursor",0))));
        if(cfg.startTrack>=0&&size_t(cfg.startTrack)<playback.queue.size())playback.cursor=cfg.startTrack;
        current=playback.queue[playback.cursor];mixState=initialMix(current);length=active()->duration;
        position=std::clamp(cfg.startPosition>0?cfg.startPosition:num(L"position",0)*.001,0.,length);
    }
    for(int j=0;j<10;j++){
        auto key=L"recentSearch"+std::to_wstring(j);
        if(!settings[key].empty())island.history.push_back(settings[key]);
    }
    dest.page=cfg.page;libraryDirty=true;loaded=true;
    if(dest.page==Page::Music){
        dest.music=std::make_shared<CatalogPage>();
        dest.music->query.page=cfg.section;
    }
    if(!cfg.searchText.empty())query=cfg.searchText;
    if(dest.page==Page::Search){island.submitted=query;dest.title=query;}
    if(dest.page==Page::Home||dest.page==Page::Music||dest.page==Page::Search||accountSection(dest.page))loadMusic();
    if(cfg.focusSearch)action(A::Search);
    if(cfg.hidden&&cfg.hoverX>=0){mx=float(cfg.hoverX);my=float(cfg.hoverY);islandPointer(mx,my);}
    updateTheme(true);panel.jump(current&&!mini&&canvas.w()>=1030);
    if(cfg.preview&&current){
        expanded=cfg.fullPlayer||(cfg.showQueue&&!panel.goal);
        expand.jump(expanded);
        // Match the normal full-window layout without changing window styles.
        coverLyrics=cfg.coverLyrics;stage.reveal.jump(coverLyrics);
        if(coverLyrics)showStageControls();
#if PIXEL_LYRIC_EFFECTS
        if(cfg.motionStyle>=0)stage.style=kinetic::Style(cfg.motionStyle);
        if(cfg.motionGroup>=0){
            stage.tools=true;stage.group=kinetic::adjacentTextGroup(cfg.motionGroup,0);stage.panel.jump(1);
        }
#endif
        if(cfg.showQueue)toggleUpNext(true);
    }
    arriveHome();
    if(cfg.controls)toggleControls(true);
    else if(cfg.drawer)toggleDrawer(true);
    else if(cfg.overview)toggleOverview(true);
    readLines();
    if(!cfg.paths.empty())scan(std::move(cfg.paths),true);
    else if(cfg.autoplay&&current&&dest.page!=Page::Search)play();
    if(cfg.hidden&&cfg.startTrack>=0)island.announceUntil=0;
    if(cfg.seconds>0)SetTimer(hwnd,8,UINT(cfg.seconds*1000),nullptr);
    if(cfg.exercise)SetTimer(hwnd,9,460,nullptr);
    request();
}
void App::scan(Paths paths,bool launch){
    if(paths.empty())return;
    if(!loaded){cfg.paths.insert(cfg.paths.end(),paths.begin(),paths.end());return;}
    ++importing;request();
    files.enqueue([this,paths=std::move(paths),launch]{
        auto status=MFStartup(MF_VERSION);
        auto ids=std::make_shared<Ids>();
        store.scan(paths,[this,launch,ids](Batch batch){
            for(auto& t:batch.tracks)t.prepare();
            post([this,b=std::move(batch),launch,ids]()mutable{
                for(auto& t:b.tracks){
                    auto id=t.id;
                    if(auto old=song(id)){t.plays=old->plays;t.liked=old->liked;t.last=old->last;t.offset=old->offset;}
                    else{all.push_back(id);++added;}
                    tracks[id]=std::move(t);
                }
                for(auto& [name,order]:b.lists)lists[name]=std::move(order);
                ids->insert(ids->end(),b.ids.begin(),b.ids.end());
                skipped+=b.skipped;
                if(b.complete){
                    importing=std::max(0,importing-1);
                    if(!ids->empty()){
                        if(launch)start(*ids);
                        else if(!current){playback.queue=*ids;moveTo(0,0,false);saveQueue();}
                        if(!launch)go(Page::Library);
                    }
                    if(!importing){
                        Str note=std::format(L"Added {} {}",added,added==1?L"song":L"songs");
                        if(skipped)note+=std::format(L"  ·  {} skipped",skipped);
                        showToast(note);skipped=added=0;
                    }
                }
                libraryDirty=true;
            });
        },[this]{return closing.load();});
        if(SUCCEEDED(status))MFShutdown();
    });
}
void App::saveTrack(Id id){
    dirtyMusic.erase(id);
    if(auto t=song(id))files.enqueue([this,value=*t]{store.put({value});});
}
void App::saveList(const Str& name){
    auto& list=lists[name];
    files.enqueue([this,name,v=list,metadata=musicUpdates(list)]{store.playlist(name,v,false,metadata);});
    pruneMusic();
}
void App::saveQueue(bool keepRadio){
    if(!keepRadio)cancelRadio();
    files.enqueue([this,q=playback.queue,metadata=musicUpdates(playback.queue)]{store.playlist(L"",q,false,metadata);});
    pruneMusic();syncNext();
}
void App::persist(){
    if(!loaded||cfg.preview)return;
    auto set=[&](Str key,int val){settings[key]=std::to_wstring(val);};
    set(L"pulseDifficulty",pulse.options.difficulty);
    set(L"pulseSingles",pulse.options.singles);set(L"pulseDoubles",pulse.options.doubles);
    set(L"pulseHolds",pulse.options.holds);set(L"pulseOffset",pulse.offset);
    set(L"pulseDim",pulse.dim);
    for(int i=0;i<pm::rhythm::SkillCount;++i)
        set(std::format(L"pulseWeight{}",i),pulse.options.weights[i]);
    set(L"volume",int(std::round(volume*100)));set(L"muted",muted);
    set(L"repeat",playback.repeat);set(L"shuffle",playback.shuffled);set(L"theme",themeMode);set(L"dynamic",dynamic);
    set(L"musicQuality",int(quality));set(L"onlineSuggestions",onlineSuggestions);set(L"autoplayRadio",autoplayRadio);
    set(L"syncSources",syncSources);
    set(L"compactHome",compactHome);set(L"saveSearches",saveSearches);
#if PIXEL_LYRIC_EFFECTS
    set(L"lyricMotion",stage.style);
    set(L"lyricFont",stage.font);
#endif
    settings[L"lyricCaption"]=stage.caption;
#if PIXEL_LYRIC_EFFECTS
    for(int i=0;i<kinetic::groups;++i){
        auto pin=stage.pins[i];
        auto parts=kinetic::lyricParts(i);
        settings[std::format(L"lyricPart{}",i)]=pin&&pin<=parts.size()?parts[pin-1].key:View{};
    }
#endif
    Str order;for(auto id:playback.original)order+=std::to_wstring(id)+L" ";
    settings[L"originalOrder"]=std::move(order);
    set(L"glassBlur",canvas.glassBlur);
    set(L"reduced",userReduced);set(L"cache",cacheMb);set(L"mini",mini);set(L"cursor",int(playback.cursor));
    set(L"sort",sort);set(L"descending",descending);set(L"position",int(position*1000));
    set(L"eq",fx.enabled);set(L"bass",int(fx.bass));set(L"normalize",fx.normalize);set(L"fade",fx.fade);set(L"preset",preset);
    set(L"beatMix",fx.beatMix);
    set(L"speedMode",int(fx.speed.mode));set(L"speedPercent",fx.speed.percent);
    set(L"eqCurve",eq.curve);set(L"lastBass",eq.lastBass);set(L"lastFade",eq.lastFade);
    for(int i=0;i<10;i++)set(L"band"+std::to_wstring(i),int(fx.bands[i]));
    for(auto& [id,values]:marks){
        Str value;for(auto at:values)value+=std::to_wstring(at)+L" ";
        settings[L"marks"+std::to_wstring(id)]=value;
    }
    for(size_t j=0;j<10;j++)settings[L"recentSearch"+std::to_wstring(j)]=j<island.history.size()?island.history[j]:Str{};
    files.enqueue([this,s=settings]{store.save(s);});
}
void App::updateTheme(bool immediate){
    BOOL animations=TRUE;SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION,0,&animations,0);
    systemReduced=!animations;reduce=systemReduced||userReduced;
    HIGHCONTRASTW hc{sizeof(hc)};
    canvas.solidMaterials=SystemParametersInfoW(SPI_GETHIGHCONTRAST,sizeof(hc),&hc,0)&&(hc.dwFlags&HCF_HIGHCONTRASTON);
    DWORD light=1,size=sizeof(light);
    RegGetValueW(HKEY_CURRENT_USER,L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",L"AppsUseLightTheme",RRF_RT_REG_DWORD,nullptr,&light,&size);
    dark=themeMode==2||(themeMode==0&&light==0);
    previous=theme;
    seed=dynamic&&seeds.contains(current)?seeds[current]:0x5364b7;
    desired=Theme::make(seed,dark);
    palette.jump(immediate||reduce?1:0);palette.to(1);if(immediate||reduce)theme=desired;request();
}
void App::rebuild(){
    if(!previewScope){libraryDirty=false;island.dirty=true;}
    auto visibleRows=[&]{
        auto first=std::min(items.size(),size_t(pageRows.first));
        auto last=std::min(items.size(),size_t(pageRows.end));
        return std::span<const Id>(items).subspan(first,last-first);
    };
    Ids previousRows;
    if(!previewScope&&!reduce&&dest.page!=Page::Queue&&pageRows.first<pageRows.end){
        auto rows=visibleRows();
        previousRows.assign(rows.begin(),rows.end());
    }
    items.clear();groups.clear();quick.clear();daily.clear();speedDial.clear();
    Str search=searchKey(island.submitted);
    bool groupBy=dest.page==Page::Library&&dest.tab!=Tab::Songs;
    bool libraryGroup=dest.page==Page::Collection&&!dest.playlist&&dest.tab!=Tab::Songs;
    auto groupTitle=[&](const Track& t)->Str{
        switch(dest.tab){
        case Tab::Albums:return t.album;
        case Tab::Folders:return t.online()?L"Streams":fs::path(t.path).parent_path().wstring();
        default:return t.genre;
        }
    };
    std::map<Str,Ids> grouped;
    auto groupArtists=[&](const Track& t){
        if(t.credits.empty()){grouped[t.artist].push_back(t.id);return;}
        for(auto& credit:t.credits){
            auto& members=grouped[credit.name];
            if(members.empty()||members.back()!=t.id)members.push_back(t.id);
        }
    };
    auto append=[&](Id id){
        Track* t=song(id);if(!t)return;
        switch(dest.page){
        case Page::Liked:if(!t->liked)return;break;
        case Page::History:if(!t->last)return;break;
        case Page::Search:
            if(!search.empty()&&!t->folded.contains(search))return;
            break;
        case Page::Duplicates:grouped[lower(t->title+L"\n"+t->artist)].push_back(id);return;
        default:break;
        }
        if(groupBy&&dest.tab==Tab::Artists)groupArtists(*t);
        else if(groupBy)grouped[groupTitle(*t)].push_back(id);
        else if(libraryGroup&&!(dest.tab==Tab::Artists?t->hasArtist(dest.title):groupTitle(*t)==dest.title))return;
        items.push_back(id);
    };
    if(dest.page==Page::Tuner){
        auto& pool=dest.members.empty()?all:dest.members;
        std::unordered_set<Id> seen;
        for(auto id:pool)if(auto t=song(id);t&&!t->artist.empty()&&seen.insert(id).second){
            groupArtists(*t);
            items.push_back(id);
        }
        for(auto& [artistName,songs]:grouped)groups.push_back({artistName,std::move(songs)});
        std::stable_sort(groups.begin(),groups.end(),[&](auto& a,auto& b){
            auto rank=[&](auto& g){auto& t=tracks.at(g.ids.front());return t.plays+4u*t.liked;};
            return rank(a)>rank(b);
        });
        std::erase_if(tunerArtists,[&](const auto& name){return !grouped.contains(name);});
        return;
    }else if(dest.page==Page::Daily&&!dest.members.empty()){
        for(auto id:dest.members)append(id);
    }else if(dest.page==Page::Collection&&!libraryGroup){
        const auto& members=dest.playlist?lists[dest.title]:dest.members;
        for(auto id:members)append(id);
    }else if(dest.page==Page::Queue)items=playback.queue;
    else if(dest.page==Page::Playlists){
        for(auto& [name,ids]:lists)groups.push_back({name,ids});
    }else for(Id id:all)append(id);
    if(dest.page==Page::Duplicates){
        for(auto& [name,ids]:grouped)if(ids.size()>1)items.insert(items.end(),ids.begin(),ids.end());
    }else if(groupBy)for(auto& [name,ids]:grouped)groups.push_back({name,std::move(ids)});
    if(dest.page==Page::Stats){
        statPlays=statLikes=0;statSongs=items.size();
        for(auto id:items){
            auto& t=tracks.at(id);statPlays+=t.plays;statLikes+=t.liked;
        }
        std::erase_if(items,[&](Id id){return !tracks.at(id).plays;});
        std::stable_sort(items.begin(),items.end(),[&](Id a,Id b){return tracks.at(a).plays>tracks.at(b).plays;});
    }else if(dest.page==Page::History){
        std::stable_sort(items.begin(),items.end(),[&](auto a,auto b){return tracks.at(a).last>tracks.at(b).last;});
    }else if(dest.page==Page::Library||dest.page==Page::Liked||dest.page==Page::Search){
        std::stable_sort(items.begin(),items.end(),[&](Id a,Id b){
            auto& x=tracks.at(descending?b:a);auto& y=tracks.at(descending?a:b);
            auto less=[](const Str& l,const Str& r){return CompareStringOrdinal(l.data(),int(l.size()),r.data(),int(r.size()),TRUE)==CSTR_LESS_THAN;};
            switch(sort){
            case 1:return less(x.artist,y.artist);
            case 2:return less(x.album,y.album);
            case 3:return x.duration<y.duration;
            case 4:return x.plays>y.plays;
            default:return less(x.title,y.title);
            }
        });
    }
    if(dest.page==Page::Home&&account.active<0&&items.size()<8&&dest.music){
        // A new library still has real, playable suggestions. Do not count
        // recommendations as library tracks until they are played or liked.
        std::unordered_set<Id> seen(items.begin(),items.end());
        for(const auto& entry:dest.music->result.rows){
            auto id=previewScope?stableId(L"ytm:"+entry.id):rememberMusic(entry);
            if(id&&song(id)&&seen.insert(id).second)items.push_back(id);
            if(items.size()==32)break;
        }
    }
    if(dest.page==Page::Home||(dest.page==Page::Daily&&dest.members.empty())){
        HomePicks picksForToday;
        for(auto id:items)if(auto t=song(id))picksForToday.add(*t);
        picksForToday.collect(speedDial,quick);
        daily=quick;
        std::mt19937 today(unsigned(std::time(nullptr)/86400));
        std::shuffle(daily.begin(),daily.end(),today);
        if(daily.size()>25)daily.resize(25);
        if(dest.page==Page::Daily)items=daily;
    }
    if(!previousRows.empty())pageRows.reflow(previousRows,visibleRows());
    if(!previewScope&&dest.page==Page::Home){
        std::erase_if(pickCards,[&](const auto& p){return reduce||std::ranges::find(quick,p.first)==quick.end();});
        std::erase_if(dialCards,[&](const auto& p){return reduce||std::ranges::find(speedDial,p.first)==speedDial.end();});
    }
    // Rankings can change when playing or liking a track. Return the
    // lifted card to the same song even if it is now in a different slot.
    if(!previewScope&&peek.key&&!peek.shown()&&!peek.removed){
        auto type=peek.action.type;
        if(type==A::SpeedDial||type==A::Quick||(type==A::Select&&dest.page!=Page::Search)){
            const auto& rows=type==A::SpeedDial?speedDial:type==A::Quick?quick:items;
            if(size_t(peek.action.slot)>=rows.size()||rows[peek.action.slot]!=peek.id){
                auto it=std::ranges::find(rows,peek.id);
                if(it==rows.end())peek.removed=true;
                else{peek.action.slot=int(it-rows.begin());peek.retarget=true;}
            }
        }
    }
    collectionSeconds=0;
    if(dest.page==Page::Collection||dest.page==Page::History||dest.page==Page::Liked||dest.page==Page::Daily){
        for(auto id:items){
            auto t=song(id);
            if(!t||!(t->duration>0)){collectionSeconds=0;break;}
            collectionSeconds+=t->duration;
        }
    }
}
void App::open(Destination next,bool returning,bool restore){
    cancelMixDrag();compareMix(false);
    closePreview(true);
    cancelGesture();
    if(pages.landing()){pages.home.jump(1);pages.overview.jump(0);}
    reorder={};pageRows={};pickCards.clear();dialCards.clear();loading={};confirmSiteClear=false;
    if(pages.menu)toggleDrawer(false);
    if(pages.recent)toggleOverview(false);
    pages.quick.jump(1);pages.swapping=false;
    if(shade.active)toggleControls(false);
    shade.entering=shade.returning=false;
    pageMotion(returning);
    dest.scrollY=scroll.get();dest.quickX=picks.offset.get();
    if(dest.music){
        dest.music->scroll=scroll.get();
        dest.music->busy=false;
        pageRequest.request_stop();
    }
    if(!returning){
        if(backstack.size()>=20)backstack.erase(backstack.begin());
        backstack.push_back(dest);
    }
    dest=std::move(next);dest.preview.Reset();
    if(dest.page==Page::Stats)for(auto& reveal:statReveal)reveal.jump(0);
    libraryDirty=true;scroll.reset();picks={};canScroll=false;freeScrollUntil=0;focus=0;
    if(returning||restore){
        scroll.bounds(dest.scrollY+1,mainRect.h,reduce);scroll.jump(dest.scrollY);
        picks.offset.bounds(dest.quickX+1,mainRect.w,reduce);picks.offset.jump(dest.quickX);
    }
    if(searchFocus&&dest.page!=Page::Search)dismissSearch();
    if(dest.page==Page::Search)island.submitted=query=dest.title;
    else island.title.flying=false;
    if(dest.page==Page::Search||dest.page==Page::Music||dest.page==Page::Home||accountSection(dest.page)){
        if(!dest.music||!dest.music->received)loadMusic();
        else{
            pageRequest=std::stop_source{};
            scroll.bounds(dest.music->scroll+1,mainRect.h,reduce);scroll.jump(dest.music->scroll);
        }
    }
    if(dest.page==Page::Lyrics&&active()&&active()->music()&&lyrics.needsLookup()&&!textWaiting)lookupMusicLyrics(*active());
    if(dest.page!=Page::Lyrics)island.lyric.flying=false;
    expanded=false;
    if(dest.page==Page::Home&&!returning&&!restore)arriveHome();
    request();
}
void App::go(Page page){
    compareMix(false);
    if(page==Page::Tuner&&dest.page!=Page::Tuner){openTuner();return;}
    if(page==Page::Music&&(!dest.music||dest.music->query.page!=yt::Page::Explore)){
        openMusic({yt::Page::Explore});return;
    }
    if(page==dest.page){
        if(page==Page::Home&&dest.music&&dest.music->local)musicAction({A::LibrarySource,0});
        setScroll(0);return;
    }
    if(page==Page::Home){
        // Returning from another section can use the last good Home
        // response immediately. Refresh still explicitly fetches new data.
        auto home=std::find_if(backstack.rbegin(),backstack.rend(),[](auto& d){
            return d.page==Page::Home&&d.music&&d.music->received&&d.music->error.empty();
        });
        if(home!=backstack.rend()){
            home->music->local=false;
            open({Page::Home,Tab::Songs,{},{},false,home->music});
            scroll.reset();return;
        }
    }
    open({page,Tab::Songs,{},{},false});
}
void App::back(){
    compareMix(false);
    if(drag.type!=Drag::Type::None){cancelGesture();return;}
    if(modal){hide(true);return;}
    if(peek.shown()){closePreview();return;}
    if(pages.menu){toggleDrawer(false);return;}
    if(pages.recent){toggleOverview(false);return;}
    if(shade.active){toggleControls(false);return;}
    if(upNext.open){toggleUpNext(false);return;}
    if(coverLyrics&&stage.tools){stage.tools=false;request();return;}
    if(coverLyrics){toggleCoverLyrics();return;}
    if(immersive){fullscreen(false);return;}
    if(expanded){expanded=false;request();return;}
    if(searchFocus||island.hover){dismissSearch();return;}
    if(backstack.empty()){if(dest.page!=Page::Home)go(Page::Home);return;}
    bool restoreControls=dest.viaPanel&&dest.page==Page::Settings;
    auto d=std::move(backstack.back());backstack.pop_back();open(std::move(d),true);
    if(restoreControls){
        toggleControls(true);shade.returning=!reduce;
        shade.launch.jump(1);shade.launch.to(0);
    }
}
}
