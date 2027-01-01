#include "ui/app.h"
#include "ui/clipboard.h"
#include "ui/music_site.h"

namespace pm::spotifyui {
yt::Entry mergedRow(int slot);
yt::Shelf mergedShelf(size_t index,std::shared_ptr<yt::Result>& outResult);
yt::Entry activeSpotifyRow(int slot);
bool activeForCatalogPage(int ytPage);
int searchSource();
void setSearchSource(int mode);
}
namespace pm {
namespace {
yt::Entry metadata(const Track* t){
    if(!t||!t->music())return {};
    yt::Entry e{yt::Kind::Song,t->path.substr(4),t->title,t->artist,t->links().image,t->links().artistId};
    e.album=t->album;e.albumId=t->links().albumId;e.seconds=int(t->duration);e.credits=t->credits;
    return e;
}
}
void App::accountAction(yt::Command cmd){
    if(accountBusy)return;
    if(site&&(cmd.action==yt::Action::SelectChannel||cmd.action==yt::Action::SignOut||cmd.action==yt::Action::UsePublic)){
        if(site->clearing()){
            if(cmd.action==yt::Action::SignOut){showToast(L"Please wait for website data to clear");return;}
        }else site->close();
    }
    if(cmd.action==yt::Action::SelectChannel||cmd.action==yt::Action::SignOut||
       cmd.action==yt::Action::UsePublic||cmd.action==yt::Action::WebSignIn)
        releasePrime();
    accountBusy=true;accountRequest=std::stop_source{};
    auto token=accountRequest.get_token();
    accountWorker.enqueueInteractive([this,cmd=std::move(cmd),token]()mutable{
        Str message,error;
        try{message=provider->apply(cmd,token);}
        catch(const std::exception& e){error=wide(e.what());}
        catch(...){error=L"Account operation could not be completed";}
        if(cmd.action==yt::Action::WebSignIn)SecureZeroMemory(cmd.value.data(),cmd.value.size()*sizeof(wchar_t));
        auto status=provider->status();
        post([this,command=cmd.action,profile=std::move(cmd.webProfile),status=std::move(status),message=std::move(message),error=std::move(error)]()mutable{
            using Op=yt::Action;
            accountBusy=false;
            auto uid=[](const yt::Status& a){return a.signedIn()?a.channels[a.active].id:Str{};};
            bool switched=uid(account)!=uid(status);
            if(command==Op::WebSignIn||command==Op::SignOut){
                // A failed new sign-in or a replaced session must not leave a
                // second browser profile signed in. Other accounts stay intact.
                if(command==Op::WebSignIn)websiteError=error;
                auto removed=std::ranges::find_if(account.channels,[&](const auto& old){
                    return old.web&&std::ranges::find(status.channels,old.id,&yt::Channel::id)==status.channels.end();
                });
                if(removed!=account.channels.end())musicSite().clear(removed->id);
                else if(command==Op::WebSignIn&&!error.empty()&&!profile.empty())musicSite().clear(profile);
            }
            account=std::move(status);
            if(dialog()==Dialog::Together&&!together.room)roomProfile();
            if(switched||(error.empty()&&(command==Op::SignOut||command==Op::UsePublic||command==Op::WebSignIn))){
                cancelMusicBatch(true);
                closePreview(true);
                confirmSiteClear=false;
                pageRequest.request_stop();cancelRadio();
                if(command!=Op::Restore){
                    releasePrime();locations.clear();
#if YADA_FULL
                    if(videoPlayer)videoPlayer->setTrack(0,{},quality);
                    canvas.clearVideo();
#endif
                }
                remoteSuggestions={};suggestionRequest.request_stop();lyricRequest.request_stop();
                textWaiting=lookup=lyricsNeedLength=false;island.dirty=true;
                for(auto& d:backstack)d.preview.Reset();
                std::erase_if(backstack,[](const auto& d){return bool(d.music);});
                if(pages.inOverview())recentOrder();
                for(auto& card:sidebar.cards)card.slot=-1;
                if(!together.guest()&&active()&&active()->music()&&command!=Op::Restore){
                    cancelRecovery();leaveMix();audio->stop();playing=readyToPlay=recordPlay=false;mediaUpdate();
                    setLyrics({});playbackProblem.clear();
                }else if(active()&&lyrics.lines.empty())readLines();
                if(accountSection(dest.page)){
                    dest.music.reset();loading={};scroll.reset();libraryDirty=true;
                    loadMusic();
                }else if(dest.music){
                    if(dest.page!=Page::Search)dest.music->local=false;
                    loading={};libraryDirty=true;
                    retireMusic(std::exchange(dest.music->result,std::make_shared<yt::Result>()));
                    dest.music->query.token.clear();
                    dest.music->busy=dest.music->received=false;
                    dest.music->error.clear();dest.music->addSong=0;dest.music->index();
                    if(dest.page==Page::Music&&command!=Op::Restore){dest.page=Page::Home;dest.music->query={yt::Page::Discover};}
                    loadMusic();
                }
            }
            else if(dest.music&&dest.music->busy)loadMusic();
            if(command==Op::Restore){
                prepareResume();
                // A missing avatar must not delay the first music shelves.
                if(account.webSignedIn()&&account.channels[account.active].picture.empty()){
                    accountWorker.enqueue([this,token=accountRequest.get_token()]{
                        provider->refreshIdentity(token);
                        post([this,token,status=provider->status()]{
                            if(!token.stop_requested()&&!accountBusy&&account.webSignedIn()&&status.webSignedIn()&&
                               account.channels[account.active].id==status.channels[status.active].id)
                                account.channels[account.active]=status.channels[status.active];
                        });
                    });
                }
            }
            if(!error.empty()){messageError(error);return;}
            if(!message.empty())showToast(message);
            if(command>=Op::RateLike){
                for(auto& previousPage:backstack)if(accountSection(previousPage.page)&&previousPage.music)
                    previousPage.music->received=false;
                if(accountSection(dest.page)&&dest.music)dest.music->received=false;
            }
            if(command==Op::CreatePlaylist)openMusic({yt::Page::MyPlaylists});
            else if(command>=Op::RateLike&&dest.music){
                dest.music->addSong=0;loadMusic(false,true);
            }
            if(command!=Op::Restore)persist();
        });
    });
    request();
}
void App::musicAction(Action a){
    using P=yt::Page;using Op=yt::Action;
    auto page=dest.music;
    auto selected=song(a.arg);
    auto entry=[&]()->yt::Entry{
        const bool pureSpotify=spotifyRailOpen()||
            (dest.page==Page::Search&&spotify.searchMode)||
            (dest.page==Page::Search&&spotifyActive()&&page&&!page->local&&spotifyui::searchSource()==0)||
            (dest.page==Page::Liked&&spotify.likedMode)||
            (dest.page==Page::Playlists&&spotify.playlistsMode)||
            (dest.page==Page::Library&&spotify.libraryMode)||
            (page&&spotifyui::activeForCatalogPage(int(page->query.page)));
        if(pureSpotify&&a.slot>=0){
            auto sr=spotifyui::activeSpotifyRow(a.slot);
            if(!sr.id.empty())return sr;
        }
        if(page&&a.slot>=0&&size_t(a.slot)<page->result->rows.size())
            return page->result->rows[a.slot];
        if(page&&page->query.page==P::Details&&page->query.source.kind==yt::Kind::Channel&&a.slot>=0){
            auto sr=spotifyui::activeSpotifyRow(a.slot);
            if(!sr.id.empty())return sr;
        }
        if(dest.page==Page::Home&&a.slot>=0){
            auto mr=spotifyui::mergedRow(a.slot);
            if(!mr.id.empty())return mr;
        }
        return {};
    };
    auto handleSpotifyRow=[&](const yt::Entry& row,bool copyLinkOnly)->bool{
        if(!row.id.starts_with(L"sp:"))return false;
        std::string uri=utf8(row.id.substr(3));
        if(copyLinkOnly){
            auto url=::yada::spotify::spotifyOpenUrl(uri);
            if(!url.empty()){
                copyClipboardText(hwnd,wide(url));
                showToast(L"Copied Spotify link");
            }else showToast(L"No Spotify link available");
            return true;
        }
        if(uri.starts_with("spotify:track:")){
            ::yada::spotify::SpotifyItem item;
            item.uri=uri;
            item.id=::yada::spotify::spotifyIdFromUri(uri);
            item.kind=::yada::spotify::SpotifyKind::Track;
            item.title=utf8(row.title);
            item.artists=utf8(row.artist);
            item.album=utf8(row.album);
            item.imageUrl=utf8(row.image);
            item.durationMs=uint64_t(std::max(0,row.seconds))*1000ull;
            spotifyPlayItem(item);
            return true;
        }
        if(uri.starts_with("spotify:collection:")){
            dest.music.reset();
            action({A::Nav,Id(Page::Liked)});
            spotify.likedMode=true;
            spotifyFetchLiked();
            return true;
        }
        auto dk=spotifyui::DetailKind::Playlist;
        if(uri.starts_with("spotify:album:"))dk=spotifyui::DetailKind::Album;
        else if(uri.starts_with("spotify:artist:"))dk=spotifyui::DetailKind::Artist;
        else if(uri.starts_with("spotify:genre:")||uri.starts_with("spotify:section:"))dk=spotifyui::DetailKind::Browse;
        spotifyFetchDetail(dk,uri,utf8(row.title),utf8(row.image));
        return true;
    };
    switch(a.type){
    case A::Catalog:
        spotify.homeMode=false;
        if(page&&page->query.page==P(a.arg)&&!page->addSong){hide();setScroll(0);}
        else if(P(a.arg)==P::Discover){hide();go(Page::Home);}
        else openMusic({P(a.arg)});
        break;
    case A::LibrarySource:case A::SearchSource:{
        bool clearedSpotify=false;
        if(a.type==A::SearchSource){
            if(spotify.searchMode){spotify.searchMode=false;clearedSpotify=true;}
            spotifyui::setSearchSource(a.arg!=0?3:1);
        }
        if(a.type==A::LibrarySource){
            if(dest.page==Page::Home&&spotify.homeMode){spotify.homeMode=false;clearedSpotify=true;}
            if(dest.page==Page::Liked&&spotify.likedMode){spotify.likedMode=false;clearedSpotify=true;}
            if(dest.page==Page::Playlists&&spotify.playlistsMode){spotify.playlistsMode=false;clearedSpotify=true;}
        }
        if(page&&(a.type==A::LibrarySource?
            (accountSection(dest.page)==page->query.page||(dest.page==Page::Home&&account.signedIn()&&page->query.page==P::Discover)):
            page->query.page==P::Search)){
            if(!clearedSpotify&&page->local==(a.arg!=0)){setScroll(0);break;}
            page->local=a.arg!=0;
            if(page->local){pageRequest.request_stop();page->busy=false;loading={};}
            else if(!page->received)loadMusic();
            else pageRequest=std::stop_source{};
            scroll.reset();libraryDirty=true;
            if(a.type==A::SearchSource)revealSearch();
            else{
                tabDirection=page->local?1:-1;
                tabArrival.jump(0);tabArrival.to(1);
            }
        }break;
    }
    case A::MusicFilter:
        if(page&&page->query.page==P::Search&&a.arg<=Id(yt::Filter::Featured)){
            if(page->query.filter==yt::Filter(a.arg)&&page->received){setScroll(0);break;}
            page->query.filter=yt::Filter(a.arg);page->disclosures={};loadMusic();revealSearch();
        }break;
    case A::SearchExpand:
        if(page&&page->query.page==P::Search&&a.arg<page->disclosures.size()){
            auto& group=page->disclosures[a.arg];
            group.to(group.goal<.5?1:0);
        }
        break;
    case A::MusicCorrection:
        if(page&&!page->result->correctedQuery.empty())submitSearch(page->result->correctedQuery);
        break;
    case A::MusicRow:{
        auto row=entry();
        if(handleSpotifyRow(row,false))break;
        if(!row.valid())break;
        if(roomSearch()&&row.track()){
            if(stableId(L"ytm:"+row.id)==a.arg)pickRoomSong(rememberMusic(row));
        }else if(row.track()){
            if(dest.page==Page::Search&&spotifyActive()&&page&&!page->local&&spotifyui::searchSource()==0){
                Id id=rememberMusic(row);
                if(id)start({id},0,false,{},trackRevision);
            }else playMusic(size_t(a.slot));
        }else openMusic({row.kind==yt::Kind::Radio?P::Radio:P::Details,{},row},page->addSong);
        break;
    }
    case A::MusicScroll:
        if(page&&a.arg<page->shelves.size())page->shelves[a.arg].step(a.slot);
        break;
    case A::MusicSiteOpen:
        openMusicInBrowser(L"https://music.youtube.com/");
        break;
    case A::MusicSiteClear:confirmSiteClear=!confirmSiteClear;break;
    case A::MusicClearConfirm:
        confirmSiteClear=false;
        if(account.webSignedIn())accountAction({Op::SignOut,{},account.channels[account.active].id});
        break;
    case A::MusicWebSignIn:
        if(!accountBusy)musicSite().signIn(!cfg.hidden);
        break;
    case A::MusicBrowser:
        openMusicInBrowser(L"https://music.youtube.com/signin?next=%2F");
        break;
    case A::MusicWeb:
        openMusicInBrowser(a.arg==Id(P::Library)?L"https://music.youtube.com/library":
            a.arg==Id(P::MyPlaylists)?L"https://music.youtube.com/library/playlists":
            a.arg==Id(P::Albums)?L"https://music.youtube.com/library/albums":
            a.arg==Id(P::History)?L"https://music.youtube.com/history":L"https://music.youtube.com/downloads");
        break;
    case A::MusicShelf:{
        if(page){
            std::shared_ptr<yt::Result> src=page->result;
            yt::Shelf shelf;
            if(a.arg<page->result->shelves.size()){
                shelf=page->result->shelves[a.arg];
            }else if(dest.page==Page::Home){
                shelf=spotifyui::mergedShelf(a.arg,src);
            }else break;
            if(!src)break;
            if(shelf.more.kind==yt::Kind::Playlist&&shelf.more.id==L"LM"&&account.signedIn()){
                openMusic({P::Likes});break;
            }
            if(!shelf.more.valid()&&shelf.first>=src->rows.size())break;
            auto allRows=std::make_shared<CatalogPage>();
            allRows->query={P::Details,{},shelf.more};
            *allRows->result=src->section(shelf);
            allRows->received=!shelf.more.valid();
            allRows->index();
            hide();
            open({Page::Music,Tab::Songs,shelf.title,{},false,std::move(allRows)});
        }break;
    }
    case A::MusicMore:{
        auto row=entry();
        if(handleSpotifyRow(row,true))break;
        if(row.track()&&row.valid()){
            chosen=rememberMusic(row);
            if(dirtyMusic.size()>64)pruneMusic();
            if(chosen)show(Dialog::More);
        }break;
    }
    case A::MusicRefresh:if(canRefresh())refreshMusic();break;
    case A::MusicContinue:if(page)loadMusic(true,true);break;
    case A::MusicRadio:case A::MusicRelated:{
        auto source=metadata(selected);
        if(source.valid())openMusic({a.type==A::MusicRadio?P::Radio:P::Related,{},source});
        break;
    }
    case A::MusicCopyLink:{
        // Never substitute the surrounding page for an unavailable row.
        auto target=a.arg?metadata(selected):a.slot<0&&page?page->query.source:entry();
        if(handleSpotifyRow(target,true))break;
        hide();
        copyMusicLink(target);
        break;
    }
    case A::MusicPlay:case A::MusicShuffle:
        if(page){
            auto it=std::ranges::find_if(page->result->rows,[](auto& v){return v.track();});
            if(it!=page->result->rows.end()){
                if(handleSpotifyRow(*it,false))break;
                playMusic(size_t(it-page->result->rows.begin()),
                    a.type==A::MusicShuffle?StartMode::Shuffle:StartMode::All,false);
            }
        }break;
    case A::MusicQuality:
        if(primedGeneration)releasePrime();
        quality=yt::Quality(a.arg);locations.clear();syncNext();
#if YADA_FULL
        if(videoPlayer)videoPlayer->setQuality(quality);
#endif
        if(active()&&active()->music()&&readyToPlay)seek(position);
        persist();
        break;
    case A::AutoplayRadio:
        autoplayRadio=!autoplayRadio;
        if(!autoplayRadio&&(automaticQueue||filterSeed))cancelRadio();
        if(autoplayRadio&&playing)extendRadio();
        persist();break;
    case A::OnlineSuggestions:
        onlineSuggestions=!onlineSuggestions;
        if(!onlineSuggestions){KillTimer(hwnd,14);suggestionRequest.request_stop();remoteSuggestions={};island.dirty=true;}
        break;
    case A::AccountCancel:accountRequest.request_stop();break;
    case A::MusicAccount:{
        if(accountBusy)break;
        yt::Command cmd{Op(a.arg)};
        if(cmd.action==Op::SignOut){
            if(account.active<0||size_t(account.active)>=account.channels.size())break;
            auto& channel=account.channels[account.active];
            pendingCommand={Op::SignOut,{},channel.id,channel.web?channel.id:Str{}};
            pendingCommand.target.title=channel.name;
            show(Dialog::SignOut);break;
        }
        if(cmd.action==Op::SelectChannel){
            if(a.slot<0||size_t(a.slot)>=account.channels.size()||a.slot==account.active)break;
            cmd.value=account.channels[a.slot].id;
        }
        accountAction(std::move(cmd));break;
    }
    case A::MusicRate:{
        auto row=metadata(selected);if(!row.valid())break;
        hide();accountAction({a.slot?Op::Unrate:Op::RateLike,row});break;
    }
    case A::MusicPlaylist:case A::MusicRename:{
        pendingCommand={Op::CreatePlaylist};
        if(a.type==A::MusicRename&&page&&page->result->editable){
            pendingCommand={Op::RenamePlaylist,page->query.source};pendingCommand.target.editable=true;
        }
        show(Dialog::OnlineList);
        if(pendingCommand.action==Op::RenamePlaylist)input=page->result->title;
        focusField(true);break;
    }
    case A::MusicCommit:
        if(trim(input).empty()||input.size()>150){messageError(L"Use a playlist name of up to 150 characters");break;}
        pendingCommand.value=input;hide();accountAction(pendingCommand);break;
    case A::MusicAdd:
        if(selected&&selected->music())openMusic({P::MyPlaylists},a.arg);
        else if(page&&page->result->editable&&page->addSong){
            auto target=page->query.source;target.editable=true;
            if(auto t=song(page->addSong);t&&t->music())accountAction({Op::AddItem,target,t->path.substr(4)});
        }
        break;
    case A::MusicRemove:
        if(page&&page->result->editable){
            auto row=entry();if(!row.track()||row.item.empty())break;
            auto target=page->query.source;target.editable=true;target.item=row.item;
            pendingCommand={Op::RemoveItem,target,row.id};show(Dialog::OnlineRemove);
        }break;
    case A::MusicConfirm:hide();accountAction(pendingCommand);break;
    default:break;
    }
}
}
