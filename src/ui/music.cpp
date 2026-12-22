#include "ui/app.h"
#include "ui/music_site.h"

namespace pm {
void App::openMusic(yt::Query q,Id addSong){
    hide();
    if(!addSong&&q.page==yt::Page::Details&&q.source.kind==yt::Kind::Playlist&&q.source.id==L"LM"&&account.signedIn())
        q={yt::Page::Likes};
    auto target=q.page==yt::Page::Discover?Page::Home:Page::Music;
    if(!addSong&&q.page==yt::Page::Likes)target=Page::Liked;
    if(!addSong&&q.page==yt::Page::MyPlaylists)target=Page::Playlists;
    auto page=std::make_shared<CatalogPage>();
    page->query=std::move(q);page->addSong=addSong;
    open({target,Tab::Songs,page->query.source.title,{},false,std::move(page)});
}
void App::loadMusic(bool append,bool refresh){
    auto section=accountSection(dest.page);
    if(section&&!account.signedIn()&&!accountBusy){dest.music.reset();return;}
    if(!dest.music){
        dest.music=std::make_shared<CatalogPage>();
        if(section)dest.music->query.page=*section;
        if(dest.page==Page::Music)dest.music->query.page=yt::Page::Explore;
        if(dest.page==Page::Search){
            dest.music->query={yt::Page::Search,dest.title};
            if(cfg.autoplay&&cfg.page==Page::Search)dest.music->query.filter=yt::Filter::Songs;
        }
    }
    auto page=dest.music;
    if(page->local)return;
    if(accountBusy&&!page->received){page->busy=true;return;}
    if(append&&(page->busy||page->result.more.empty()))return;
    if(!append)loading={};
    if(refresh)noArt.clear();
    auto q=page->query;
    // A new visit reflects likes and playlist changes from another device.
    // A source toggle or Back can still reuse the page already on screen.
    q.refresh=refresh||(!append&&(q.page==yt::Page::Likes||q.page==yt::Page::MyPlaylists));
    if(q.page==yt::Page::Search&&q.text.empty())return;
    if(append){q.token=page->result.more;q.filter=page->result.appliedFilter.value_or(q.filter);}
    pageRequest.request_stop();pageRequest=std::stop_source{};
    page->busy=true;page->error.clear();
    if(!append){page->completed.clear();page->shelves.clear();page->received=false;page->result={};page->index();scroll.reset();}
    auto token=pageRequest.get_token();
    auto sent=now();
    catalogWorker.enqueue([this,page,q=std::move(q),token,sent,append]{
        if(token.stop_requested())return;
        yt::Result result;Str failure;
        try{result=provider->get(q,token);}
        catch(const std::exception& e){failure=wide(e.what());}
        catch(...){failure=L"YouTube Music returned an unreadable response";}
        if(token.stop_requested())return;
        auto status=provider->status();
        post([this,page,token,sent,append,status=std::move(status),result=std::move(result),failure=std::move(failure)]()mutable{
            if(token.stop_requested()||dest.music!=page)return;
            if(!accountBusy){
                account=std::move(status);
                if(dialog()==Dialog::Together&&!together.room)roomProfile();
            }
            page->busy=false;page->received=true;page->error=std::move(failure);
            if(page->query.page==yt::Page::Search&&!append)searchMs=1000*(now()-sent);
            if(!page->error.empty())return;
            if(!append){
                page->result=std::move(result);page->index();
                if(dest.page==Page::Home)libraryDirty=true;
                if(cfg.autoplay&&cfg.page==Page::Search&&dest.page==Page::Search){
                    cfg.autoplay=false;
                    auto& rows=page->result.rows;
                    auto first=std::ranges::find_if(rows,[](const auto& item){return item.track();});
                    if(first!=rows.end())playMusic(size_t(first-rows.begin()),StartMode::Single,false);
                }
                return;
            }
            auto& old=page->result;
            constexpr size_t maxEntries=2500;
            auto count=old.rows.size();
            if(page->query.page==yt::Page::Likes||page->query.page==yt::Page::MyPlaylists){
                // Library continuations can overlap when the order changes.
                // Keep actual playlist contents ordered, including repeats.
                std::unordered_set<Str> known;
                for(auto& row:old.rows)known.insert(row.id);
                std::erase_if(result.rows,[&](const auto& row){return !known.insert(row.id).second;});
                result.shelves.clear();
            }
            // Remember only successful continuations. An interrupted read or
            // explicit retry can use the same cursor again.
            page->completed.insert(old.more);
            if(result.rows.empty()||page->completed.contains(result.more))result.more.clear();
            if(count>=maxEntries){old.more.clear();old.limited=true;return;}
            if(count+result.rows.size()>maxEntries){
                result.rows.resize(maxEntries-count);result.more.clear();old.limited=true;
            }
            if(!old.shelves.empty()&&result.shelves.empty()&&!result.rows.empty()&&
               (page->query.page==yt::Page::Discover||page->query.page==yt::Page::Explore))
                result.shelves.push_back({L"Recommended",0,result.rows.size()});
            for(auto& shelf:result.shelves){
                if(shelf.first>=result.rows.size())continue;
                shelf.count=std::min(shelf.count,result.rows.size()-shelf.first);shelf.first+=count;
                old.shelves.push_back(std::move(shelf));
            }
            old.rows.insert(old.rows.end(),std::make_move_iterator(result.rows.begin()),std::make_move_iterator(result.rows.end()));
            old.more=std::move(result.more);old.limited|=result.limited;page->index();
        });
    },true);
    request();
}
void App::suggestMusic(){
    if(!searchFocus||!onlineSuggestions||query.size()<2||query.size()>256)return;
    if(query.contains(L"://")||(dest.music&&dest.music->local))return;
    if(editor.composing()){SetTimer(hwnd,14,240,nullptr);return;}
    suggestionRequest.request_stop();suggestionRequest=std::stop_source{};
    suggestionWorker.enqueue([this,term=query,token=suggestionRequest.get_token()]{
        if(token.stop_requested())return;
        try{
            auto suggestions=provider->suggestions(term,token);
            if(token.stop_requested())return;
            post([this,term,token,value=std::move(suggestions)]()mutable{
                if(token.stop_requested()||!searchFocus||query!=term||editor.composing()||island.choice!=-1)return;
                remoteSuggestions=std::move(value);island.dirty=true;
            });
        }catch(...){/* Suggestions are optional. The user's edit and local matches stay usable. */}
    },true);
}
void App::lookupMusicLyrics(const Track& track){
    lyricRequest.request_stop();lyricRequest=std::stop_source{};
    textWaiting=true;lyricsNeedLength=lookup=false;
    const bool cachedTimed=lyrics.refreshTiming&&lyrics.timed;
    lyrics.refreshTiming=false;
    lyricWorker.enqueue([this,t=track,extra=syncSources,cachedTimed,limit=cacheMb-cacheMb/2,token=lyricRequest.get_token()]()mutable{
        if(token.stop_requested())return;
        Lyrics result;Str error;
        // Do not start singing with a line-only response and change clocks
        // in the middle of a word when another service finishes later.
        if(extra){
            if(t.duration<=0&&audio->current==t.id)t.duration=audio->duration.load();
            result=syncedLyrics(t,token,cfg.root,size_t(std::max(0,limit)));
        }
        if(!result.timed&&!token.stop_requested()){
            try{
                auto original=parseLyrics(provider->lyrics(t.path.substr(4),token));
                original.source=L"YouTube Music";
                if(lyricRank(original)<lyricRank(result))result=std::move(original);
            }catch(const std::exception& e){error=wide(e.what());}
            catch(...){error=L"Unable to read YouTube Music lyrics";}
        }
        if(token.stop_requested())return;
        bool needLength=extra&&!cachedTimed&&!result.timed&&t.duration<=0;
        post([this,id=t.id,token,needLength,cachedTimed,result=std::move(result),error=std::move(error)]()mutable{
            if(token.stop_requested()||current!=id)return;
            textWaiting=false;
            lyricsNeedLength=needLength;
            if(needLength&&active()&&active()->duration>0){lookupMusicLyrics(*active());return;}
            if(lyrics.lines.empty()||(result.timed&&(cachedTimed||!lyrics.timed||result.wordTimed())))setLyrics(std::move(result));
            if(lyrics.lines.empty()&&!error.empty()&&(coverLyrics||dest.page==Page::Lyrics))messageError(std::move(error));
        });
    },true);
}
void App::musicCover(Id id,View url,Rect r,float radius,bool full,bool browse){
    if(r.w<1||r.h<1||!id)return;
    auto key=full?(id|0x8000000000000000ull):id;
    int size=artworkSize(std::max(r.w,r.h)*scale,full);
    if(canvas.imageSize(key)>=size&&drawArt(key,r,radius))return;
    if(!full&&drawArt(id|0x8000000000000000ull,r,radius))return;
    queueMusicCover(id,url,size,full,browse);
    if(drawArt(key,r,radius)||(full&&drawArt(id,r,radius)))return;
    if(pending.contains(key))loadingArt(r,radius,key);
    else substituteArt(id,r,radius);
}
void App::queueMusicCover(Id id,View url,int size,bool full,bool browse){
    auto key=full?(id|0x8000000000000000ull):id;
    if(!previewScope&&!url.empty()&&!pending.contains(key)&&!noArt.contains(key)&&pending.size()<32){
        pending.insert(key);
        auto token=browse?pageRequest.get_token():operations.get_token();
        auto& worker=artworkWorkers[id%artworkWorkers.size()];
        auto loadCover=[this,key,id,url=Str(url),token,size]{
            auto pix=fetchArtwork(url,size,token,[&](View source){return provider->artwork(source,token);});
            post([this,key,id,token,size,pix=std::move(pix)]{
                pending.erase(key);
                if(token.stop_requested())return;
                if(!pix.width){if(noArt.size()>=512)noArt.clear();noArt.insert(key);return;}
                uploadArt(key,pix,size);
                if(seeds.size()>=1024)std::erase_if(seeds,[&](auto& p){return p.first!=current&&!song(p.first);});
                seeds[id]=pix.seed;
                if(current==id&&dynamic&&seed!=pix.seed)updateTheme();
            });
        };
        if(id==current)worker.enqueueInteractive(std::move(loadCover),true);
        else worker.enqueue(std::move(loadCover),full);
    }
}
Id App::rememberMusic(const yt::Entry& entry){
    if(!entry.track()||!entry.valid())return 0;
    auto path=L"ytm:"+entry.id;
    auto id=stableId(path);
    auto [it,fresh]=tracks.try_emplace(id);
    auto& t=it->second;
    if(fresh){t.id=id;t.path=path;t.format=L"YouTube Music";musicRecords.insert(id);}
    if(t.path!=path)return 0;
    bool updated=fresh;
    auto assign=[&](Str& field,const Str& value){
        if(!value.empty()&&field!=value){field=value;updated=true;}
    };
    assign(t.title,entry.title);assign(t.album,entry.album);
    // A compact radio or history row often mentions just the main artist.
    // Keep richer credits already loaded from Search or the album.
    if(!entry.credits.empty()&&(entry.credits.size()>=t.credits.size()||t.artist==entry.artist)){
        if(t.credits!=entry.credits){
            t.credits=entry.credits;t.artistId=entry.credits.front().channel;updated=true;
        }
        assign(t.artist,entry.artist);
    }else if(t.credits.empty()||(!entry.artist.empty()&&t.artistId.empty()&&t.credits.size()<=1)){
        if(!entry.artist.empty()&&t.artist!=entry.artist)t.credits.clear();
        assign(t.artist,entry.artist);
        if(!entry.channel.empty()&&t.artistId!=entry.channel){assign(t.artistId,entry.channel);t.credits.clear();}
    }
    assign(t.albumId,entry.albumId);assign(t.image,entry.image);
    if(!t.duration&&entry.seconds){t.duration=entry.seconds;updated=true;}
    if(updated){t.prepare();dirtyMusic.insert(id);}
    return id;
}
std::vector<Track> App::musicUpdates(const Ids& ids){
    std::vector<Track> metadata;
    if(!dirtyMusic.empty())for(auto id:ids)if(dirtyMusic.erase(id))if(auto t=song(id))metadata.push_back(*t);
    return metadata;
}
void App::pruneMusic(){
    if(musicRecords.empty())return;
    std::unordered_set<Id> retained(playback.queue.begin(),playback.queue.end());
    if(together.saved)retained.insert(together.saved->playback.queue.begin(),together.saved->playback.queue.end());
    retained.insert(quick.begin(),quick.end());
    retained.insert(dest.members.begin(),dest.members.end());
    for(auto& d:backstack)retained.insert(d.members.begin(),d.members.end());
    for(auto& [name,list]:lists)retained.insert(list.begin(),list.end());
    auto referenced=[&](Id id){
        if(id==current||id==chosen||(dest.music&&dest.music->addSong==id))return true;
        return std::ranges::any_of(backstack,[&](auto& prior){return prior.music&&prior.music->addSong==id;});
    };
    std::erase_if(musicRecords,[&](Id id){
        if(retained.contains(id))return false;
        auto t=song(id);
        if(t&&(t->plays||t->liked||(marks.contains(id)&&!marks.at(id).empty())))return false;
        // A menu may still reference an item removed from its last playlist.
        if(referenced(id)){dirtyMusic.insert(id);return false;}
        tracks.erase(id);seeds.erase(id);dirtyMusic.erase(id);locations.erase(id);
        return true;
    });
}
void App::playMusic(size_t index,StartMode mode,bool toggle){
    const bool random=mode==StartMode::Shuffle;
    auto page=dest.music;if(!page)return;
    auto& rows=page->result.rows;
    if(index>=rows.size())return;
    auto selected=rows[index];
    if(!selected.track()||!selected.valid())return;
    if(auto t=active();toggle&&!random&&t&&t->music()&&t->path.substr(4)==selected.id&&(readyToPlay||playing||together.guest())){play();return;}
    size_t first=0,end=rows.size();
    bool station=page->query.page==yt::Page::Radio||page->query.source.kind==yt::Kind::Radio;
    bool collection=(page->query.source.kind==yt::Kind::Playlist&&page->query.source.id!=L"LM")||
                    page->query.source.kind==yt::Kind::Album;
    bool singleStation=!station&&!collection&&mode==StartMode::Single&&autoplayRadio;
    if(singleStation){
        first=index;end=index+1;
    }else if(mode==StartMode::Single&&page->query.page!=yt::Page::Search&&!station&&!collection){
        for(auto& shelf:page->result.shelves)if(index>=shelf.first&&index<shelf.first+shelf.count){
            first=shelf.first;end=std::min(end,first+shelf.count);break;
        }
    }
    Ids ids;size_t at=0;
    for(size_t i=first;i<end;++i){
        if(i==index)at=ids.size();
        if(auto id=rememberMusic(rows[i]))ids.push_back(id);
    }
    if(at>=ids.size())return;
    if(auto node=byKey(focus);node&&node->action.type==A::MusicRow){
        auto b=node->bounds;setFlight(ids[at],node->artwork.w>0?node->artwork:Rect{b.x+9,b.cy()-22,44,44});
    }
    if(singleStation){startRadio(ids[at]);return;}
    if(together.guest()&&mode!=StartMode::Single&&suggestCollection(std::move(ids),random))return;
    start(std::move(ids),at,random);
    if(station&&!together.guest()){
        radio=page->query;radio->token=page->result.more;
        radioChips=page->result.chips;
    }
}
void App::cancelRadio(){
    radioRequest.request_stop();radio.reset();extendingRadio=automaticQueue=false;
    radioChips.clear();filterSeed=0;fetchingChips=false;tuning=-1;upNext.filters.reset();upNext.chips={};
}
void App::offerRadio(){
    if(together.guest()){
        if(current&&active()&&active()->music()&&together.requestedFilters!=current&&radioChips.empty()&&
           together.status.can(lan::EditQueue)&&sendRoomEdit(lan::Change::Radio))together.requestedFilters=current;
        return;
    }
    // A restored or manually built queue has no live station token. Fetch
    // choices only. The listener must select one before we replace any songs.
    if(accountBusy||radio||extendingRadio||!autoplayRadio||!active()||!active()->music()||filterSeed==current)return;
    filterSeed=current;fetchingChips=true;
    yt::Query station{yt::Page::Radio,{},{yt::Kind::Song,active()->path.substr(4),active()->title,active()->artist}};
    radioRequest.request_stop();radioRequest=std::stop_source{};
    radioWorker.enqueue([this,q=std::move(station),id=current,token=radioRequest.get_token()]{
        try{
            auto chips=provider->get(q,token).chips;
            if(token.stop_requested())return;
            for(auto& chip:chips)chip.selected=false;
            post([this,id,token,choices=std::move(chips)]()mutable{
                if(!token.stop_requested())fetchingChips=false;
                if(!token.stop_requested()&&filterSeed==id&&current==id&&!radio)
                    radioChips=std::move(choices);
            });
        }catch(...){
            post([this,token]{if(!token.stop_requested())fetchingChips=false;});
        }
    },true);
}
void App::extendRadio(int chip,bool fresh){
    if(together.guest()){
        if(chip>=0&&size_t(chip)<radioChips.size()&&!radioChips[chip].selected)
            sendRoomEdit(lan::Change::Radio,playback.cursor,SIZE_MAX,chip+1.);
        return;
    }
    if(playback.queue.empty())return;
    if(chip>=0){
        if(size_t(chip)>=radioChips.size()||tuning==chip)return;
        if(!radio){
            if(filterSeed!=current||!active()||!active()->music())return;
            radio=yt::Query{yt::Page::Radio,{},{yt::Kind::Song,active()->path.substr(4),active()->title,active()->artist}};
            automaticQueue=true;
        }
        radioRequest.request_stop();extendingRadio=false;tuning=-1;
        if(radioChips[chip].selected)return;
        tuning=chip;
    }else if(extendingRadio||(!fresh&&playback.repeat==2)||playback.cursor+6<playback.queue.size()||
            playback.queue.size()>=2500)return;
    if(!radio){
        if(!autoplayRadio||(!fresh&&playback.repeat!=0))return;
        auto last=song(playback.queue.back());
        if(!last||!last->music())return;
        yt::Entry sourceTrack{yt::Kind::Song,last->path.substr(4),last->title,last->artist};
        cancelRadio();
        radio=yt::Query{yt::Page::Radio,{},std::move(sourceTrack)};
        automaticQueue=true;
    }
    if(chip<0&&!fresh&&automaticQueue&&playback.repeat!=0)return;
    if(chip<0&&!fresh&&radio->token.empty()&&!radioChips.empty())return;
    auto stationQuery=*radio;
    if(chip>=0){
        if(radioChips[chip].command.valid())stationQuery.tuning=radioChips[chip].command;
        else stationQuery.tuning.reset();
        stationQuery.token.clear();
    }
    extendingRadio=true;radioRequest=std::stop_source{};
    auto actor=together.hosting?roomActor():Str{};
    radioWorker.enqueue([this,q=std::move(stationQuery),chip,token=radioRequest.get_token(),actor,session=together.session]{
        yt::Result next;Str error;
        try{
            next=provider->get(q,token);
            // A filter sometimes returns the seed and a tiny first page.
            // Fetch enough for a useful queue, without following a cyclic
            // continuation or discarding a usable partial result on failure.
            std::unordered_set<Str> visited{q.token};
            for(int i=0;i<3&&next.rows.size()<8&&!next.more.empty()&&!token.stop_requested();++i){
                if(!visited.insert(next.more).second){next.more.clear();break;}
                auto more=q;more.token=next.more;
                yt::Result batch;
                try{batch=provider->get(more,token);}
                catch(...){if(next.rows.size()<=1)throw;break;}
                next.rows.insert(next.rows.end(),std::make_move_iterator(batch.rows.begin()),std::make_move_iterator(batch.rows.end()));
                next.more=std::move(batch.more);
                if(next.chips.empty())next.chips=std::move(batch.chips);
            }
        }
        catch(const std::exception& e){error=wide(e.what());}
        catch(...){error=L"YouTube Music radio is unavailable";}
        if(token.stop_requested())return;
        post([this,token,chip,page=std::move(next),error=std::move(error),actor,session]()mutable{
            if(token.stop_requested()||!radio)return;
            extendingRadio=false;tuning=-1;
            if(!error.empty()){showToast(error);return;}
            Ids ids;
            for(auto& item:page.rows)if(auto id=rememberMusic(item))ids.push_back(id);
            auto seedId=radio->source.track()?stableId(L"ytm:"+radio->source.id):0;
            auto count=chip>=0?playback.tuneRadio(ids,rng,seedId):playback.appendRadio(ids,rng,2500,seedId);
            if(!count){
                pruneMusic();
                if(chip>=0)showToast(L"No new songs for this filter");
                else if(radioChips.empty())radio.reset();
                return;
            }
            if(chip>=0){
                if(radioChips[chip].command.valid())radio->tuning=radioChips[chip].command;
                else radio->tuning.reset();
                for(size_t i=0;i<radioChips.size();++i)radioChips[i].selected=int(i)==chip;
                upNext.recenter=true;
                if(dest.page==Page::Queue)scroll.to(std::max(0.,double(playback.cursor)*68-70));
            }else if(radioChips.empty()&&!page.chips.empty())radioChips=std::move(page.chips);
            radio->token=std::move(page.more);
            if(together.hosting&&session==together.session&&!actor.empty()){
                if(together.ledger.sync(playback.queue,actor))together.published.reset();
                roomActivity(chip>=0?actor+L" switched radio to "+radioChips[chip].label:
                    std::format(L"Radio added {} songs",count));
            }
            if(radio->token.empty()&&radioChips.empty())radio.reset();
            saveQueue(true);libraryDirty=true;request();
        });
    },true);
}
void App::openOfficial(const yt::Entry& entry){
    openMusicSite(entry.link());
}
MusicSite& App::musicSite(){
    if(!site)site=std::make_unique<MusicSite>(hwnd,cfg.root,[this](MusicSite::Event event,View detail){
        using Event=MusicSite::Event;
        switch(event){
        case Event::Opening:webState=WebState::Opening;websiteError.clear();break;
        case Event::Ready:webState=WebState::Ready;websiteError.clear();break;
        case Event::Closed:webState=WebState::Closed;break;
        case Event::Cleared:
            if(site->profile().empty())showToast(L"YouTube Music website data cleared");
            break;
        case Event::SignedIn:
            webState=WebState::Closed;websiteError.clear();
            accountAction({yt::Action::WebSignIn,{},Str(detail),site->profile()});
            break;
        case Event::Error:
            webState=WebState::Failed;websiteError=detail;
            messageError(websiteError);break;
        }
        request();
    });
    site->setDark(dark);
    return *site;
}
void App::openMusicSite(Str url){
    if(!MusicSite::allowed(url,true)){messageError(L"This item has no YouTube Music link");return;}
    if(accountBusy){showToast(L"Please wait for the account update");return;}
    if(playing)play();
    musicSite().show(std::move(url),!cfg.hidden,account.webSignedIn()?account.channels[account.active].id:Str{});
}
}
