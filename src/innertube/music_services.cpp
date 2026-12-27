// SPDX-License-Identifier: GPL-3.0-only
// Native adaptation of ytm-rs ytm.rs. See licenses/ytm-rs.md.
#include "innertube/innertube.h"
#include "library.h"
#include <ranges>

namespace pm::yt {
namespace {
void requireTrack(const Entry& entry){
    if(!entry.track()||!entry.valid())throw std::invalid_argument("Choose a song or video");
}
bool isPrivate(Page p){
    switch(p){
    case Page::MyPlaylists:case Page::Library:case Page::Likes:case Page::Subscriptions:
    case Page::Albums:case Page::History:return true;
    default:return false;
    }
}
void loadAccountHeader(InnerTubeClient& api,uint64_t epoch,Stop stop){
    // The signed-in channel name and avatar are optional. A missing menu
    // must not invalidate an otherwise successful sign-in or Home response.
    try{
        if(epoch!=api.session.epoch()||stop.stop_requested())return;
        auto header=detail::accountHeader(api.callSignedIn(L"account/account_menu",Json::object(),stop));
        if(!header.name.empty())api.session.setWebIdentity(header.name,header.picture,epoch);
    }catch(const std::exception&){}
}
}
Result SearchService::find(const Query& q,Stop stop){
    auto text=trim(q.text);
    if(q.token.empty()&&(text.empty()||text.size()>512))throw std::invalid_argument("Enter a search of up to 512 characters");
    auto results=detail::catalog(api.call({Endpoint::Search,text,Compatibility::filter(q.filter),q.token,false,q.refresh},stop),q);
    // ytm-rs separates YouTube Music's editorial playlists from community
    // results. A general playlist search opens the first available section.
    if(q.filter==Filter::Playlists&&q.token.empty()){
        if(results.rows.empty()&&results.more.empty()){
            auto community=q;community.filter=Filter::Community;
            return find(community,stop);
        }
        results.appliedFilter=Filter::Featured;
    }else results.appliedFilter=q.filter;
    return results;
}
Suggestions SearchService::suggest(View text,Stop stop){
    if(text.empty()||text.size()>512)return {};
    return detail::suggest(api.call({Endpoint::Suggestions,text},stop));
}
Result BrowseService::get(const Query& q,Stop stop,const YouTubeMusic::FeedPreview& preview){
    Str id;
    if(q.page==Page::Details){
        auto& source=q.source;
        if(!source.valid()||source.track()||source.kind==Kind::Import||source.params.size()>4096)
            throw std::invalid_argument("Invalid destination");
        id=source.id;
        if(source.kind==Kind::Playlist)id=L"VL"+id;
        if(source.kind==Kind::Channel&&id.starts_with(L"MPLA"))id.erase(0,4);
    }else id=Compatibility::page(q.page);
    bool disk=q.token.empty()&&q.source.params.empty()&&!isPrivate(q.page)&&
        (q.page!=Page::Details||q.source.kind==Kind::Album||q.source.kind==Kind::Channel);
    Request request{Endpoint::Browse,id,q.source.params,q.token,disk,q.refresh};
    // Guest home feeds carry continuation tokens scoped to their visitor
    // session. Renew the first page on a cold start, without persisting a
    // visitor identifier or mixing shelves from two different feeds.
    const auto epoch=api.session.epoch();
    if(disk&&(q.page==Page::Discover||q.page==Page::Explore)){
        request.diskUse=MetadataCache::DiskUse::OfflineFallback;
        if(preview&&!q.refresh&&api.session.status().active<0){
            request.preview=[&](std::string_view bytes){
                auto cached=detail::catalog(parse(bytes),q);
                if(stop.stop_requested()||epoch!=api.session.epoch()||cached.rows.empty())return;
                cached.more.clear();
                preview(std::move(cached));
            };
        }
    }
    const bool releases=id==Compatibility::page(Page::Releases);
    const bool discography=id.starts_with(L"MPADUC")&&Entry{Kind::Channel,id.substr(4)}.valid();
    const bool releaseShelf=id.starts_with(L"FEmusic_new_releases_");
    const bool recoverable=q.token.empty()&&(releases||releaseShelf||discography);
    Result result;
    try{
        result=detail::catalog(api.call(request,stop),q);
    }catch(const detail::MissingPage&){
        if(!recoverable)throw;
    }catch(const detail::UnknownCatalog&){
        // A transient response may already be cached even when it contains
        // no usable shelf. Retry the same read once, bypassing that entry.
        // Preserve the current page and never retry a cancelled session.
        if(!recoverable){
            if(request.refresh||q.token.empty()||stop.stop_requested()||epoch!=api.session.epoch()||
               (q.page!=Page::Discover&&q.page!=Page::Explore))throw;
            request.refresh=true;
            result=detail::catalog(api.call(request,stop),q);
        }
    }
    if(recoverable&&result.rows.empty()){
        // A stale shelf link can fail even while the parent still lists the
        // releases. Ask for fresh metadata, keeping the original session.
        auto read=[&](const Entry& entry){
            if(stop.stop_requested()||epoch!=api.session.epoch())throw std::runtime_error("Account request cancelled");
            auto data=api.call({Endpoint::Browse,entry.id,entry.params,{},false,true},stop);
            return detail::catalog(data,{Page::Details,{},entry});
        };
        if(releases){
            result=read({Kind::Category,L"FEmusic_new_releases_videos",L"New music videos"});
        }else{
            auto parent=read(discography?Entry{Kind::Channel,id.substr(4)}:
                                       Entry{Kind::Category,Str(Compatibility::page(Page::Releases))});
            for(auto& shelf:parent.shelves){
                if(shelf.more.id!=id)continue;
                // Albums and Singles & EPs share a browse ID. Never mix
                // their filters when an expired parameter changes.
                if(shelf.more.params!=q.source.params){
                    if(shelf.title!=q.source.title)continue;
                    try{result=read(shelf.more);}
                    catch(const detail::MissingPage&){}
                    catch(const detail::UnknownCatalog&){}
                }
                if(result.rows.empty()){
                    result=parent.section(shelf);
                    result.notice=L"Showing available items from the original collection.";
                }
                break;
            }
        }
        if(result.rows.empty())throw detail::MissingPage{};
    }
    if(q.page==Page::Details&&q.source.kind==Kind::Playlist&&q.source.editable)result.editable=true;
    return result;
}
Result RecommendationService::song(const Query& q,Stop stop){
    requireTrack(q.source);
    auto result=detail::catalog(api.call({Endpoint::Song,q.source.id,{},q.token,false,q.refresh},stop),q);
    // A watch panel can also contain recommendations. Never replace a missing
    // video with the first suggestion when a listener opens a link.
    auto it=std::ranges::find_if(result.rows,[&](const Entry& e){return e.track()&&e.id==q.source.id;});
    if(it==result.rows.end())throw std::runtime_error("YouTube Music could not find the linked track");
    Result selected;
    selected.title=it->title;selected.subtitle=it->artist;selected.image=it->image;
    selected.rows.push_back(std::move(*it));
    return selected;
}
namespace {
Request radioRequest(const Query& q){
    bool mix=q.source.kind==Kind::Radio&&q.source.valid();
    if(!mix)requireTrack(q.source);
    Request req{mix?Endpoint::Mix:Endpoint::Radio,q.source.id,{},q.token,false,q.refresh};
    if(q.tuning&&q.token.empty()){
        auto& cmd=*q.tuning;
        if(!cmd.valid())throw std::invalid_argument("Invalid radio filter");
        Json body={{"isAudioOnly",true},{"enablePersistentPlaylistPanel",true}};
        if(!cmd.video.empty())put(body,"videoId",cmd.video);
        if(!cmd.playlist.empty())put(body,"playlistId",cmd.playlist);
        if(!cmd.params.empty())put(body,"params",cmd.params);
        req.body=body.dump();
    }
    return req;
}
}
std::string detail::radioBody(const Query& q){return radioRequest(q).body;}
Result RecommendationService::next(const Query& q,Stop stop){
    auto response=api.call(radioRequest(q),stop);
    auto result=detail::catalog(response,q);
    if(q.tuning||!q.token.empty()||!q.source.track()||!result.chips.empty())return result;
    // A video can have a separate, linked audio recording with its own
    // station. Only use an explicit association supplied by YouTube Music.
    try{
        auto id=detail::songCounterpart(response,q.source.id);
        if(id.empty())id=detail::songCounterpart(api.call({Endpoint::Song,q.source.id},stop),q.source.id);
        if(!id.empty()){
            auto song=q;song.source.id=id;
            auto alt=detail::catalog(api.call(radioRequest(song),stop),song);
            if(!alt.chips.empty())result.chips=std::move(alt.chips);
        }
    }catch(...){if(stop.stop_requested())throw;}
    return result;
}
Result RecommendationService::related(const Query& q,Stop stop){
    requireTrack(q.source);
    Str id;
    if(q.token.empty()){
        auto tabs=detail::watchTabs(api.call({Endpoint::Next,q.source.id,{},{},false,q.refresh},stop));
        if(tabs.related.empty())return {};
        id=std::move(tabs.related);
    }
    return detail::catalog(api.call({Endpoint::Browse,id,{},q.token,false,q.refresh},stop),q);
}
Str RecommendationService::lyrics(View id,Stop stop){
    requireTrack({Kind::Song,Str(id)});
    auto tabs=detail::watchTabs(api.call({Endpoint::Next,id},stop));
    if(tabs.lyrics.empty())return {};
    return detail::lyricsText(api.call({Endpoint::Browse,tabs.lyrics},stop));
}
VideoInfo RecommendationService::video(View id,Stop stop){
    requireTrack({Kind::Song,Str(id)});
    auto info=detail::videoTarget(api.call({Endpoint::Song,id},stop),id);
    if(!info.hasVideo&&api.session.hasWebSession()){
        try{info=detail::videoTarget(api.call({Endpoint::Radio,id},stop),id);}
        catch(...){if(stop.stop_requested())throw;}
    }
    return info;
}
YouTubeMusic::YouTubeMusic(const fs::path& root):api(std::make_shared<InnerTubeClient>(root)){}
Status YouTubeMusic::status()const {return api->session.status();}
Result YouTubeMusic::get(const Query& q,Stop stop,const FeedPreview& preview){
    if(stop.stop_requested())throw std::runtime_error("Request cancelled");
    if(isPrivate(q.page)||(q.page==Page::Details&&q.source.kind==Kind::Playlist&&q.source.editable))return LibraryService{*api}.get(q,stop);
    if(q.page==Page::Search)return SearchService{*api}.find(q,stop);
    if(q.page==Page::Details&&q.source.track())return RecommendationService{*api}.song(q,stop);
    if(q.page==Page::Radio||(q.page==Page::Details&&q.source.kind==Kind::Radio))return RecommendationService{*api}.next(q,stop);
    if(q.page==Page::Related)return RecommendationService{*api}.related(q,stop);
    if(q.page!=Page::Discover)return BrowseService{*api}.get(q,stop,preview);
    auto epoch=api->session.epoch();
    auto state=api->session.status();
    if(state.active<0||state.webSignedIn()){
        auto home=q;
        if(state.webSignedIn()&&q.token.empty())home.refresh=true;
        auto result=BrowseService{*api}.get(home,stop,preview);
        if(stop.stop_requested()||epoch!=api->session.epoch())throw std::runtime_error("Account request cancelled");
        return result;
    }
    // Legacy Google grants provide a library, but cannot request a signed-in
    // Music Home. Do not append anonymous recommendations to that library.
    if(!state.signedIn())throw std::runtime_error("Please sign in to YouTube Music again");
    if(!q.token.empty())throw std::runtime_error("Account changed. Refresh this page");
    Result personal;
    personal.notice=L"Sign in to YouTube Music for personalized recommendations";
    for(auto [page,title]:{std::pair{Page::Library,L"From your likes"},std::pair{Page::MyPlaylists,L"Your playlists"}}){
        try{
            auto rows=LibraryService{*api}.get({page},stop).rows;
            if(rows.empty())continue;
            if(rows.size()>12)rows.resize(12);
            personal.shelves.push_back({title,personal.rows.size(),rows.size()});
            personal.rows.append_range(std::views::as_rvalue(rows));
        }catch(const std::exception& error){
            if(personal.rows.empty())throw;
            personal.notice=wide(error.what());break;
        }
    }
    if(stop.stop_requested()||api->session.epoch()!=epoch)throw std::runtime_error("Account request cancelled");
    return personal;
}
void YouTubeMusic::refreshIdentity(Stop stop){
    auto epoch=api->session.epoch();
    auto state=api->session.status();
    if(state.webSignedIn()&&state.channels[state.active].picture.empty())
        loadAccountHeader(*api,epoch,stop);
}
Str YouTubeMusic::apply(const Command& cmd,Stop stop){
    auto message=LibraryService{*api}.apply(cmd,stop);
    if(cmd.action==Action::WebSignIn)loadAccountHeader(*api,api->session.epoch(),stop);
    return message;
}
Suggestions YouTubeMusic::suggestions(View q,Stop stop){return SearchService{*api}.suggest(q,stop);}
Str YouTubeMusic::lyrics(View id,Stop stop){return RecommendationService{*api}.lyrics(id,stop);}
VideoInfo YouTubeMusic::videoInfo(View id,Stop stop){return RecommendationService{*api}.video(id,stop);}
ResolveStream YouTubeMusic::resolver(View id,Quality quality){
    requireTrack({Kind::Song,Str(id)});
    auto stream=std::make_shared<StreamResolver>(api,Str(id),quality,false);
    return [stream](Stop stop){return stream->get(stop);};
}
ResolveStream YouTubeMusic::videoResolver(View id,Quality quality){
    requireTrack({Kind::Video,Str(id)});
    auto stream=std::make_shared<StreamResolver>(api,Str(id),quality,true);
    return [stream](Stop stop){return stream->get(stop);};
}
std::string YouTubeMusic::artwork(View url,Stop stop){return api->covers.get(url,stop);}
Statistics YouTubeMusic::stats()const {return api->counters.snapshot();}
std::shared_ptr<const std::string> YouTubeMusic::sharedArtwork(View url,Stop stop){return api->covers.shared(url,stop);}
void YouTubeMusic::releaseMemory(){api->cache.releaseMemory();}
void YouTubeMusic::cacheLimit(size_t mb){api->cache.limit(mb);}
void YouTubeMusic::clearCache(){api->cache.clear();}
std::unique_ptr<YouTubeMusic> connect(const fs::path& profile){return std::make_unique<YouTubeMusic>(profile);}
}
