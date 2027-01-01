#include "ui/app.h"
#include "ui/clipboard.h"
#include "ui/music_site.h"
#include "lyric_sources.h"
#include "ui/portato.h"
#include "background_work.h"

namespace pm::spotifyui {
bool fetchCatalog(std::shared_ptr<Client> cli, const yt::Query& q, std::stop_token token, yt::Result& out, Str& failure);
int searchSource();
void beginFeedRace(int domain, bool keepCachedYtm, bool keepCachedSp);
void markFeedArrived(int domain, int source, bool ok);
}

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
    if(!append&&!refresh)pullRefresh={};
    auto section=accountSection(dest.page);
    if(section&&!account.signedIn()&&!accountBusy){dest.music.reset();return;}
    if(!dest.music){
        dest.music=std::make_shared<CatalogPage>();
        if(section)dest.music->query.page=*section;
        if(dest.page==Page::Music)dest.music->query.page=yt::Page::Explore;
        if(dest.page==Page::Search){
            dest.music->query={yt::Page::Search,dest.title};
            if(roomSearch()||(cfg.autoplay&&cfg.page==Page::Search))dest.music->query.filter=yt::Filter::Songs;
        }
    }
    auto page=dest.music;
    if(page->local)return;
    if(accountBusy&&!page->received){page->busy=true;return;}
    const bool spotifyPage=page->query.source.id.starts_with(L"sp:");
    if(append&&(spotifyPage||page->busy||page->result->more.empty()))return;
    if(!append)loading={};
    if(refresh)noArt.clear();
#if YADA_NEW_YEAR
    if(refresh&&dest.page==Page::Home)page->season.searched=false;
#endif
    auto q=page->query;
    // A new visit reflects likes and playlist changes from another device.
    // A source toggle or Back can still reuse the page already on screen.
    q.refresh=refresh||(!append&&(q.page==yt::Page::Likes||q.page==yt::Page::MyPlaylists));
    if(q.page==yt::Page::Search&&q.text.empty())return;
    if(append){q.token=page->result->more;q.filter=page->result->appliedFilter.value_or(q.filter);}
    // Pagination extends this page. Cancelling its token here also cancels
    // every visible thumbnail still downloading from the previous batch.
    if(!append||pageRequest.stop_requested()){
        pageRequest.request_stop();pageRequest=std::stop_source{};
    }
    page->busy=true;page->error.clear();
    // A manual reload or a drill-down can already have useful rows. Swap
    // the whole result only after the replacement request has succeeded.
    page->replacing=!append&&!page->result->rows.empty()&&(refresh||!page->received);
    if(!append&&!page->replacing){
        page->completed.clear();page->shelves.clear();page->received=false;
        retireMusic(std::exchange(page->result,std::make_shared<yt::Result>()));
        page->index();
        scroll.reset();
    }
    if(spotifyPage){
        if(!spotifyActive()){
            page->busy=false;page->replacing=false;page->error=L"Enable the Spotify plugin to open this item.";return;
        }
        auto token=pageRequest.get_token();
        catalogWorker.enqueueInteractive([this,page,cli=spotify.client,q=std::move(q),token]{
            if(token.stop_requested())return;
            yt::Result result;Str failure;
            bool ok=spotifyui::fetchCatalog(cli,q,token,result,failure);
            if(token.stop_requested())return;
            post([this,page,token,ok,result=std::move(result),failure=std::move(failure)]()mutable{
                if(token.stop_requested()||dest.music!=page)return;
                page->busy=false;page->received=true;
                if(!ok){page->error=std::move(failure);return;}
                page->error.clear();page->replacing=false;
                page->completed.clear();page->shelves.clear();
                retireMusic(std::exchange(page->result,std::make_shared<yt::Result>(std::move(result))));
                page->index();
                request();
            });
        },true);
        request();return;
    }
    auto token=pageRequest.get_token();
    auto sent=now();
    // Launch Spotify simultaneously on its own thread alongside YouTube Music!
    const bool raceHome=!append&&q.page==yt::Page::Discover&&!page->local&&spotifyActive()&&spotifySignedIn();
    const bool raceSearch=!append&&q.page==yt::Page::Search&&!page->local&&spotifyActive()&&spotifySignedIn()&&
                          spotifyui::searchSource()==0&&!q.text.empty();
    if(raceHome){
        const bool keepSp=!refresh&&spotify.homeLoaded&&!spotify.home.shelves.empty();
        spotifyui::beginFeedRace(0,false,keepSp);
        if(!keepSp||refresh)spotifyFetchHome(refresh);
    }else if(raceSearch){
        const std::string qUtf=utf8(q.text);
        const bool keepSp=!refresh&&spotify.searchLoaded&&spotify.lastSearchQuery==qUtf&&
                          spotify.search.tab==::yada::spotify::SearchTab::All&&
                          (!spotify.search.topResults.empty()||!spotify.search.tracks.empty()||
                           !spotify.search.albums.empty()||!spotify.search.artists.empty()||!spotify.search.playlists.empty());
        spotifyui::beginFeedRace(1,false,keepSp);
        if(!keepSp||refresh)spotifyFetchSearch(qUtf,refresh);
    }
    bool preview=!append&&!refresh&&!page->replacing&&cacheMb>0&&account.active<0&&
                 (q.page==yt::Page::Discover||q.page==yt::Page::Explore);
    catalogWorker.enqueueInteractive([this,page,q=std::move(q),token,sent,append,preview]{
        if(token.stop_requested())return;
        yt::Result result;Str failure;
        yt::YouTubeMusic::FeedPreview show;
        if(preview)show=[this,page,token](yt::Result cached){
            post([this,page,token,cached=std::move(cached)]()mutable{
                if(token.stop_requested()||dest.music!=page||accountBusy||account.active>=0||
                   !page->busy||page->local||!page->result->rows.empty())return;
                page->result=std::make_shared<yt::Result>(std::move(cached));
                page->replacing=true;
                page->index();
                loading={};
                if(dest.page==Page::Home)libraryDirty=true;
            });
        };
        try{result=provider->get(q,token,show);}
        catch(const std::exception& e){failure=wide(e.what());}
        catch(...){failure=L"YouTube Music returned an unreadable response";}
        if(token.stop_requested())return;
        auto status=provider->status();
        post([this,page,token,sent,append,preview,status=std::move(status),result=std::move(result),failure=std::move(failure)]()mutable{
            if(token.stop_requested()||dest.music!=page)return;
            if(!accountBusy){
                account=std::move(status);
                if(dialog()==Dialog::Together&&!together.room)roomProfile();
            }
            // Never change the row beneath an active press or menu. The
            // fresh feed is cached for the next visit in this session.
            bool interacting=preview&&page->replacing&&(pressed||drag.active||modal||scroll.active()||peek.shown());
            page->busy=false;page->received=true;page->error=std::move(failure);
            if(interacting&&page->error.empty()){page->replacing=page->received=false;return;}
            if(page->query.page==yt::Page::Search&&!append)searchMs=1000*(now()-sent);
            if(!page->error.empty()){
                if(page->query.page==yt::Page::Discover&&!append)spotifyui::markFeedArrived(0,1,false);
                else if(page->query.page==yt::Page::Search&&!append)spotifyui::markFeedArrived(1,1,false);
                return;
            }
            if(!append){
                if(page->replacing&&result.rows.empty()&&
                   (page->query.page==yt::Page::Releases||page->query.source.kind==yt::Kind::Category)){
                    page->error=L"No results returned. Showing previously loaded items.";
                    return;
                }
                page->completed.clear();page->shelves.clear();page->replacing=false;
                retireMusic(std::exchange(page->result,std::make_shared<yt::Result>(std::move(result))));
                page->index();
                if(page->query.page==yt::Page::Discover)
                    spotifyui::markFeedArrived(0,1,!page->result->shelves.empty());
                else if(page->query.page==yt::Page::Search)
                    spotifyui::markFeedArrived(1,1,!page->result->rows.empty());
                if(dest.page==Page::Home)libraryDirty=true;
                if(!roomSearch()&&cfg.autoplay&&cfg.page==Page::Search&&dest.page==Page::Search){
                    cfg.autoplay=false;
                    auto& rows=page->result->rows;
                    auto first=std::ranges::find_if(rows,[](const auto& item){return item.track();});
                    if(first!=rows.end())playMusic(size_t(first-rows.begin()),StartMode::Single,false);
                }
                return;
            }
            auto& old=*page->result;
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
void App::startLyricVerification(){
    if(closing||cfg.preview||cfg.hidden||!syncSources||now()<verifyLyricsAfter)return;
    verifyLyricsAfter=now()+180;
    openPortato(hwnd,cfg.root,[this](Str proof){
        if(proof.empty()||closing||!syncSources)return;
        auto stop=operations.get_token();
        accountWorker.enqueue([this,stop,proof=std::move(proof)]{
            try{
                if(!verifyLyrics(cfg.root,proof,stop)||stop.stop_requested())return;
                post([this]{
                    if(closing||!syncSources||!active()||!active()->music()||textWaiting||lyrics.rich||
                       lyrics.source==L"Imported file")return;
                    auto src=lyricChoice(current);
                    if(src==LyricSource::Auto||src==LyricSource::Portato||src==LyricSource::Better||
                       src==LyricSource::Bini||src==LyricSource::Legato)lookupMusicLyrics(*active());
                });
            }catch(...){/* Keep the fallback clock. Never log verification data. */}
        });
    });
}
void App::lookupMusicLyrics(const Track& track,bool manual){
    auto source=lyricChoice(track.id);
    if(source==LyricSource::Auto&&!track.music()){
        if(!manual)return;
        source=LyricSource::Lrclib;
    }
    if(source==LyricSource::Files||source==LyricSource::Embedded||
       (source==LyricSource::Custom&&lyricApi.empty())||
       !lyricSourceAvailable(source,&track,syncSources))return;
    lyricRequest.request_stop();lyricRequest=std::stop_source{};
    textWaiting=true;lyricsNeedLength=false;lookup=manual;lyricStatus.clear();request();
    const bool cachedTimed=lyrics.refreshTiming&&lyrics.timed;
    lyrics.refreshTiming=false;
    lyricWorker.enqueue([this,t=track,source,manual,api=lyricApi,extra=syncSources,cachedTimed,
                         limit=cacheMb-cacheMb/2,token=lyricRequest.get_token()]()mutable{
        if(token.stop_requested())return;
        Lyrics result;
        bool unavailable=false;
        // Keep a single timing decision for the whole song. Only Automatic
        // compares results across services. Each request owns its settings.
        if(t.duration<=0&&audio->current==t.id)t.duration=audio->duration.load();
        if(extra&&source!=LyricSource::YouTube){
            try{result=syncedLyrics(t,token,cfg.root,size_t(std::max(0,limit)),source,api);}
            catch(...){unavailable=true;}
        }
        if(t.music()&&(source==LyricSource::YouTube||(source==LyricSource::Auto&&!result.timed))&&!token.stop_requested()){
            try{
                auto original=parseLyrics(provider->lyrics(t.path.substr(4),token));
                original.source=L"YouTube Music";
                if(fitsLyrics(original,t)&&lyricRank(original)<lyricRank(result))result=std::move(original);
            }catch(...){unavailable=true;}
        }
        if(token.stop_requested())return;
        bool needLength=extra&&!cachedTimed&&!result.timed&&t.duration<=0&&
            (source==LyricSource::Auto||source==LyricSource::Lrclib||source==LyricSource::Better||
             (source==LyricSource::Custom&&api.contains(L"{duration}")));
        const bool verify=extra&&t.music()&&!result.rich&&
            (source==LyricSource::Auto||source==LyricSource::Portato||source==LyricSource::Better||
             source==LyricSource::Bini||source==LyricSource::Legato)&&needsLyricVerification(cfg.root);
        post([this,id=t.id,token,needLength,source,manual,verify,result=std::move(result),unavailable]()mutable{
            if(token.stop_requested()||current!=id)return;
            textWaiting=lookup=false;
            lyricsNeedLength=needLength;
            if(verify&&!lyrics.rich)startLyricVerification();
            if(needLength&&active()&&active()->duration>0){lookupMusicLyrics(*active(),manual);return;}
            if(result.lines.empty()&&lyrics.lines.empty()){
                auto name=source==LyricSource::Auto?Str(L"Online lyrics"):Str(lyricSourceName(source));
                lyricStatus=unavailable?name+L" unavailable":source==LyricSource::Auto?Str(L"No lyrics found"):L"No match on "+name;
                if(manual&&!needLength)showToast(lyricStatus);
            }else if(!result.lines.empty()&&(source!=LyricSource::Auto||
                     (lyrics.source!=L"Imported file"&&lyricRank(result)<lyricRank(lyrics)&&
                      (manual||!lyrics.timed||lyricRank(result)<6)))){
                // A second line-only response would restart the scroll
                // without adding any word timing.
                setLyrics(std::move(result));
            }
            request();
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
void App::queueMusicCover(Id id,View url,int size,bool full,bool browse,bool portrait){
    auto key=full?(id|0x8000000000000000ull):id;
    artworkBudget.seen(key,unsigned(metrics.presents));
    if(!previewScope&&!url.empty()&&!pending.contains(key)&&!noArt.contains(key)&&pending.size()<32){
        // A local page can have an already-cancelled catalog request.
        // Keep covers alive across child pages and list continuations.
        auto token=scope==Preview::viewScope?previewArtRequest.get_token():browse?pageRequest.get_token():operations.get_token();
        if(token.stop_requested())return;
        auto job=artworkBudget.admit(key,size,unsigned(metrics.presents),id==current);
        if(!job)return;
        pending.insert(key);
        // Balance both running and queued jobs. Hashing the track ID can
        // put a whole visible shelf behind one slow network request.
        auto lane=size_t(std::ranges::min_element(artworkLoads)-artworkLoads.begin());
        ++artworkLoads[lane];
        auto loadCover=[this,key,id,url=Str(url),token,size,portrait,job,lane]{
            auto pix=fetchSharedArtwork(url,size,token,[&](View source){
                if(job->obsolete.load())return std::shared_ptr<const std::string>{};
                auto result=provider->sharedArtwork(source,token);
                if(job->obsolete.load())result.reset();
                return result;
            });
            if(portrait&&!token.stop_requested()&&!job->obsolete.load())framePortrait(pix);
            post([this,key,id,token,size,job,lane,pix=std::move(pix)]()mutable{
                --artworkLoads[lane];
                pending.erase(key);artworkBudget.finish(key);
                if(token.stop_requested()||job->obsolete.load())return;
                if(!pix.width){noArt.insert(key);return;}
                uploadArt(key,pix,size);
                seeds[id]=pix.seed;
                if(current==id&&dynamic&&seed!=pix.seed)updateTheme();
            });
        };
        bool focused=scope==Preview::viewScope&&peek.pinned&&
                     (!peek.browsing()||peek.stack.back().creditTrack);
        auto submit=[this,id,full,portrait,focused,lane,load=std::move(loadCover)]()mutable{
            artworkWorkers[lane].enqueueInteractive(std::move(load),full||id==current||portrait||focused);
        };
        if(collectingArtwork)initialArtwork.emplace_back(std::move(submit));
        else submit();
    }
}
Id App::rememberMusic(const yt::Entry& entry){
    if(!entry.track()||!entry.valid())return 0;
    auto path=L"ytm:"+entry.id;
    auto id=stableId(path);
    auto [it,fresh]=tracks.try_emplace(id);
    auto& t=it->second;
    if(fresh){t.id=id;t.path=path;t.format=L"YouTube Music";musicRecords.push_back(id);marks.available(id,true);}
    else if(pruningMusic)reusedMusic.insert(id);
    if(t.path!=path)return 0;
    bool updated=fresh;
    auto assign=[&](Str& field,const Str& value){
        if(!value.empty()&&field!=value){field=value;updated=true;}
    };
    assign(t.title,entry.title);assign(t.album,entry.album);
    auto& links=t.links();
    const Str* artistId=&links.artistId;
    // A compact radio or history row often mentions just the main artist.
    // Keep richer credits already loaded from Search or the album.
    if(!entry.credits.empty()&&(entry.credits.size()>=t.credits.size()||t.artist==entry.artist)){
        if(t.credits!=entry.credits){
            t.credits=entry.credits;artistId=&entry.credits.front().channel;updated=true;
        }
        assign(t.artist,entry.artist);
    }else if(t.credits.empty()||(!entry.artist.empty()&&links.artistId.empty()&&t.credits.size()<=1)){
        if(!entry.artist.empty()&&t.artist!=entry.artist)t.credits.clear();
        assign(t.artist,entry.artist);
        if(!entry.channel.empty()&&links.artistId!=entry.channel){artistId=&entry.channel;t.credits.clear();}
    }
    auto& image=entry.image.empty()?links.image:entry.image;
    auto& albumId=entry.albumId.empty()?links.albumId:entry.albumId;
    const bool coverChanged=image!=links.image;
    if(coverChanged||albumId!=links.albumId||*artistId!=links.artistId){
        t.setLinks({image,*artistId,albumId});updated=true;
    }
    if(!t.duration&&entry.seconds){t.duration=entry.seconds;updated=true;}
    if(updated){t.prepare();dirtyMusic.remember(t);if(!fresh)invalidateOrder();}
    if(coverChanged&&id==current&&loaded&&nativeEnabled&&!closing)nativeEvent("artwork");
    return id;
}
void App::updateDuration(Track& track,double duration){
    if(track.duration==duration)return;
    track.duration=duration;
    if(track.music())dirtyMusic.remember(track);
    invalidateOrder(3);
}
void App::flushRetiredMusic(){
    if(retiredMusic.empty())return;
    files.enqueue([this,ids=std::exchange(retiredMusic,{}),cleanup=pendingMusicCleanup]{
        BackgroundWork priority(BackgroundWork::Kind::Maintenance);
        for(auto id:ids)stagedMusic.erase(id);
        if(cleanup)store.pruneMusic(ids);
    });
}
void App::finishMusicCleanup(){
    pruningMusic=false;
    if(!reusedMusic.empty())sortWorker.enqueue([retired=std::move(reusedMusic)]{});
    // Replacing a snapshot must not lose IDs already retired by its first
    // slices. At shutdown the UI no longer consumes borrowed recordings.
    if(closing){
        if(std::exchange(pendingMusicCleanup,false))files.enqueue([this]{store.pruneMusic();});
    }else flushRetiredMusic();
}
void App::pruneMusic(bool afterWrite){
    pendingMusicCleanup|=afterWrite&&!musicRecords.empty();
    auto revision=++pruneRevision;
    if(finishingQueue)return; // Shutdown will do one final database cleanup.
    if(closing||musicRecords.empty()){finishMusicCleanup();return;}
    pruningMusic=true;
    // Only immutable IDs leave this thread. Edits supersede old snapshots,
    // whereas a reorder leaves all references intact.
    auto plan=std::make_shared<MusicReferences>();
    plan->records=musicRecords;
    std::vector<Ids> saved,borrowed;
    saved.reserve(lists.size()+1);
    saved.push_back(together.saved?together.saved->playback.queue:playback.queue);
    for(auto& [name,list]:lists)saved.push_back(list);
    if(together.saved)borrowed.push_back(playback.queue);
    if(together.receiving)borrowed.push_back(together.receiving->ids);
    if(together.adding)borrowed.push_back(together.adding->ids);
    if(auto selection=together.selection.lock())borrowed.push_back(*selection);
    for(auto& batch:musicBatches)if(!batch.ids.empty())borrowed.push_back(batch.ids);
    if(shuffling)borrowed.push_back(shuffleInput());
    if(!quick.empty())borrowed.push_back(quick);
#if YADA_NEW_YEAR
    auto protectMix=[&](const Destination& d){
        if(d.page==Page::Home&&d.music&&!d.music->season.remote.empty())
            borrowed.push_back(d.music->season.remote);
    };
    protectMix(dest);
    for(const auto& d:backstack)protectMix(d);
#endif
    if(!dest.members.empty())borrowed.push_back(dest.members);
    for(auto& d:backstack)if(!d.members.empty())borrowed.push_back(d.members);
    for(auto* p=&peek;p;p=p->parent.get())
        for(auto& page:p->stack)if(!page.online&&!page.ids.empty())borrowed.push_back(page.ids);
    sortWorker.enqueue([this,revision,plan,saved=std::move(saved),borrowed=std::move(borrowed)]{
        if(closing||revision!=pruneRevision)return;
        plan->index(saved,borrowed);
        if(closing||revision!=pruneRevision)return;
        post([this,revision,plan]{
            if(revision!=pruneRevision)return;
            // Traverse backwards. Retiring a record swaps in the last ID,
            // which has already been checked or was added after this snapshot.
            collectInSlices([this,revision,plan,end=plan->records.size()]()mutable{
                if(revision!=pruneRevision)return false;
                auto first=end>32?end-32:0;
                while(end>first){
                    auto i=--end;
                    if(plan->uses[i]==MusicReferences::Stored)continue;
                    auto id=plan->records[i];
                    if(i>=musicRecords.size()||id!=musicRecords[i])continue;
                    auto track=song(id);
                    if(!track||track->plays||track->liked||!marks.times(id).empty())continue;
                    if(plan->uses[i]==MusicReferences::Borrowed||reusedMusic.contains(id)||
                       id==current||id==chosen||id==decks.browse||id==decks.deck[1].id||
                       together.keys.contains(id)||
                       (together.receiving&&together.receiving->keys.contains(id))||
                       (dest.music&&dest.music->addSong==id)||
                       std::ranges::any_of(backstack,[&](auto& d){return d.music&&d.music->addSong==id;}))continue;
                    retiredMusic.push_back(id);
                    tracks.erase(id);seeds.erase(id);dirtyMusic.erase(id);locations.erase(id);
                    musicRecords[i]=musicRecords.back();musicRecords.pop_back();
                    ++trackRevision;
                }
                if(end)return true;
                finishMusicCleanup();
                return false;
            });
        });
    });
}
// Keep the loaded prefix alive even if its preview closes or a refresh
// replaces the page. Continuations may append rows between slices. Never
// retain an iterator, Track pointer or preview reference across messages.
void App::prepareMusic(std::shared_ptr<const yt::Result> source,size_t first,size_t end,size_t target,
                       MusicIntent intent,MusicReady onComplete,std::stop_token stop){
    if(intent==MusicIntent::Play){
        cancelMusicBatch(true);
        ++together.selectionRevision;
        resetShuffle();
    }
    musicBatches.push_back({std::move(source),first,end,target,target==SIZE_MAX?0:SIZE_MAX,
                            intent,together.session,together.guest(),std::move(onComplete),stop});
    if(!cfg.report.empty()&&end-first>64)musicBatches.back().submitted=now();
    // Add next and Append are ordered edits. A later Play supersedes
    // unfinished preparations. Only the head needs a partial ID array.
    if(musicBatches.size()>1)return;
    if(end-first<=64&&!shuffling){
        collectMusicBatch(64);
        return;
    }
    if(intent!=MusicIntent::Radio)showToast(L"Preparing songs…",1.);
    scheduleMusicBatch();
}
void App::scheduleMusicBatch(){
    if(shuffling||musicBatches.empty())return;
    auto revision=++musicBatchRevision;
    collectInSlices([this,revision]{
        return revision==musicBatchRevision&&!shuffling&&collectMusicBatch()&&
               revision==musicBatchRevision&&!shuffling;
    },DuringClose::Finish);
}
void App::resetShuffle(){
    if(!shuffling)return;
    shuffling.reset();
    // A queued Add next must follow the published order. Wake it on
    // completion or cancellation, without polling an outstanding worker.
    scheduleMusicBatch();
}
void App::cancelMusicBatch(bool every){
    if(musicBatches.empty()||(!every&&musicBatches.front().intent!=MusicIntent::Play))return;
    ++musicBatchRevision;
    bool partial=false;
    for(auto& job:musicBatches)partial|=!job.ids.empty();
    for(auto& job:musicBatches)if(job.intent==MusicIntent::Radio&&!job.stop.stop_requested()){
        extendingRadio=false;tuning=-1;
    }
    sortWorker.enqueue([retired=std::exchange(musicBatches,{})]{});
    if(partial)pruneMusic();
}
bool App::collectMusicBatch(size_t limit)try{
    if(musicBatches.empty())return false;
    auto& job=musicBatches.front();
    if(job.session!=together.session||job.guest!=together.guest()||pulse.active()){
        cancelMusicBatch(true);return false;
    }
    if(job.stop.stop_requested()){
        bool partial=!job.ids.empty();
        retireMusic(std::move(job.source));
        musicBatches.pop_front();
        if(partial)pruneMusic();
        return !musicBatches.empty();
    }
    if(job.source){
        const auto& rows=job.source->rows;
        if(job.end>rows.size()||job.at>job.end){cancelMusicBatch(true);return false;}
        if(!job.ids.capacity())job.ids.reserve(job.end-job.at);
        auto until=std::min(job.end,job.at+limit);
        while(job.at<until){
            auto row=job.at++;
            if(auto id=rememberMusic(rows[row])){
                if(row==job.target)job.selected=job.ids.size();
                job.ids.push_back(id);
            }
        }
        if(job.at<job.end)return true;
    }
    auto complete=std::move(job);
    musicBatches.pop_front();
    if(complete.submitted)metrics.catalogReady.push_back((now()-complete.submitted)*1000);
    retireMusic(std::move(complete.source));
    if(complete.intent==MusicIntent::Radio||complete.selected<complete.ids.size()){
        // An in-order Play must keep later edits. A new selection from
        // outside this callback replaces the unfinished queue instead.
        struct Restore {bool& flag;bool old;~Restore(){flag=old;}} restore{publishingMusic,publishingMusic};
        publishingMusic=true;
        complete.ready(std::move(complete.ids),complete.selected);
    }else if(!complete.ids.empty())pruneMusic();
    return !musicBatches.empty();
}catch(...){
    cancelMusicBatch(true);
    throw;
}
void App::retireMusic(std::shared_ptr<const yt::Result> source){
    // A full page can own thousands of credit lists and strings. Only the
    // last reader needs to hand those allocations to the background worker.
    if(source&&source.use_count()==1&&source->rows.size()>=backgroundOrder)
        sortWorker.enqueue([retired=std::move(source)]{});
}
void App::appendMusic(const std::shared_ptr<yt::Result>& source,bool next){
    prepareMusic(source,0,source->rows.size(),SIZE_MAX,MusicIntent::Add,
                 [this,next](Ids ids,size_t){queueCollection(std::move(ids),next);});
}
void App::playMusic(size_t index,StartMode mode,bool toggle){
    const bool random=mode==StartMode::Shuffle;
    auto page=dest.music;if(!page)return;
    auto& rows=page->result->rows;
    if(index>=rows.size())return;
    const auto& selected=rows[index];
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
        for(auto& shelf:page->result->shelves)if(index>=shelf.first&&index<shelf.first+shelf.count){
            first=shelf.first;end=std::min(end,first+shelf.count);break;
        }
    }
    Rect origin{};
    if(auto node=byKey(focus);node&&node->action.type==A::MusicRow){
        auto b=node->bounds;origin=node->artwork.w>0?node->artwork:Rect{b.x+9,b.cy()-22,44,44};
    }
    Call started;
    if(station)started=[this,query=page->query,token=page->result->more,chips=page->result->chips]{
        radio=query;radio->token=token;radioChips=chips;
    };
    prepareMusic(page->result,first,end,index,MusicIntent::Play,
        [this,origin,singleStation,mode,random,started=std::move(started)](Ids ids,size_t at)mutable{
            if(origin.w>0&&!turntable.hand.dropped)setFlight(ids[at],origin);
            if(singleStation){startRadio(ids[at]);return;}
            if(together.guest()&&mode!=StartMode::Single&&suggestCollection(std::move(ids),random))return;
            start(std::move(ids),at,random,std::move(started),trackRevision);
        });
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
    // A station can keep its continuation while the playing track changes.
    // Ask for the current recording's filter commands without editing the queue.
    if(accountBusy||extendingRadio||(!radio&&!autoplayRadio)||!active()||!active()->music()||filterSeed==current)return;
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
                if(!token.stop_requested()&&filterSeed==id&&current==id)
                    radioChips=std::move(choices);
            });
        }catch(...){
            post([this,token]{if(!token.stop_requested())fetchingChips=false;});
        }
    },true);
}
void App::extendRadio(int chip,bool fresh){
    if(finishingQueue)return;
    if(together.guest()){
        if(chip>=0&&size_t(chip)<radioChips.size()&&!radioChips[chip].selected)
            sendRoomEdit(lan::Change::Radio,playback.cursor,SIZE_MAX,chip+1.);
        return;
    }
    if(playback.queue.empty())return;
    if(chip>=0){
        if(size_t(chip)>=radioChips.size()||tuning==chip||fetchingChips||!active()||!active()->music())return;
        if(filterSeed!=current){offerRadio();return;}
        if(!radio){
            if(filterSeed!=current||!active()||!active()->music())return;
            radio=yt::Query{yt::Page::Radio,{},{yt::Kind::Song,active()->path.substr(4),active()->title,active()->artist}};
            automaticQueue=true;
        }
        radioRequest.request_stop();extendingRadio=false;tuning=-1;
        if(radioChips[chip].selected)return;
        tuning=chip;
    }else if(extendingRadio||(!fresh&&(playback.repeat==2||playback.cursor+6<playback.queue.size()||
            playback.queue.size()>=playback.sourceStart()+2500)))return;
    if(!radio){
        if(!autoplayRadio||(!fresh&&playback.repeat!=0))return;
        auto last=fresh?active():song(playback.queue.back());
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
        stationQuery.source={yt::Kind::Song,active()->path.substr(4),active()->title,active()->artist};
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
        post([this,token,chip,page=std::move(next),error=std::move(error),actor,session,query=q]()mutable{
            if(token.stop_requested()||!radio)return;
            if(!error.empty()){extendingRadio=false;tuning=-1;showToast(error);return;}
            auto more=std::move(page.more);
            auto chips=std::move(page.chips);
            auto source=std::make_shared<yt::Result>(std::move(page));
            prepareMusic(source,0,source->rows.size(),SIZE_MAX,MusicIntent::Radio,
                [this,token,chip,actor,session,query=std::move(query),more=std::move(more),chips=std::move(chips)](Ids ids,size_t)mutable{
                    if(token.stop_requested()||!radio)return;
                    extendingRadio=false;tuning=-1;
                    auto seedId=query.source.track()?stableId(L"ytm:"+query.source.id):0;
                    if(chip>=0&&(filterSeed!=current||seedId!=current||size_t(chip)>=radioChips.size()))return;
                    auto count=chip>=0?playback.tuneRadio(ids,rng,seedId):
                        playback.appendRadio(ids,rng,playback.sourceStart()+2500,seedId);
                    if(!count){
                        pruneMusic();
                        if(chip>=0)showToast(L"No new songs for this filter");
                        else if(radioChips.empty())radio.reset();
                        return;
                    }
                    if(chip>=0){
                        *radio=std::move(query);
                        for(size_t i=0;i<radioChips.size();++i)radioChips[i].selected=int(i)==chip;
                        upNext.recenter=true;
                        if(dest.page==Page::Queue)scroll.to(std::max(0.,double(playback.cursor)*songStride()-songStride()));
                    }else if(seedId==current&&radioChips.empty()&&!chips.empty()){
                        filterSeed=current;radioChips=std::move(chips);
                    }
                    radio->token=std::move(more);
                    if(together.hosting&&session==together.session&&!actor.empty()){
                        together.ledger.sync(playback.queue,actor);
                        roomActivity(chip>=0?actor+L" switched radio to "+radioChips[chip].label:
                            std::format(L"Radio added {} songs",count));
                    }
                    if(radio->token.empty()&&radioChips.empty())radio.reset();
                    saveQueue(true);request();
                },token);
        });
    },true);
}
void App::copyMusicLink(const yt::Entry& entry){
    auto url=entry.link();
    if(url.empty()){showToast(L"No link available");return;}
    // Hidden UI tests must leave the desktop clipboard untouched.
    bool copied=cfg.hidden?writeText(cfg.root/L"test-clipboard.txt",url):copyClipboardText(hwnd,url);
    showToast(copied?L"Link copied":L"Clipboard busy. Try again.");
}
MusicSite& App::musicSite(){
    if(!site)site=std::make_unique<MusicSite>(hwnd,cfg.root,[this](MusicSite::Event event,View detail){
        using Event=MusicSite::Event;
        switch(event){
        case Event::Opening:webState=WebState::Opening;websiteError.clear();break;
        case Event::Ready:webState=WebState::Ready;websiteError.clear();break;
        case Event::Closed:webState=WebState::Closed;break;
        case Event::Cleared:break;
        case Event::SignedIn:
            webState=WebState::Closed;websiteError.clear();
            accountAction({yt::Action::WebSignIn,{},Str(detail),site->profile()});
            break;
        case Event::Error:
            webState=WebState::Failed;websiteError=detail;
            messageError(websiteError);break;
        }
        request();
    },[this](Str url,std::function<void(bool)> done){
        openExternal(std::move(url),std::move(done));
    });
    site->setDark(dark);
    return *site;
}
void App::openMusicInBrowser(Str url){
    if(!url.starts_with(L"https://music.youtube.com/")){messageError(L"This item has no YouTube Music link");return;}
    openExternal(std::move(url),L"Set a default browser to open YouTube Music");
}
}
