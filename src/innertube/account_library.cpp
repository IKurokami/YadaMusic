// SPDX-License-Identifier: GPL-3.0-only
#include "innertube/innertube.h"
namespace pm::yt {
namespace {
constexpr View savedPlaylistsToken=L"4qmFsgIrEhdGRW11c2ljX2xpa2VkX3BsYXlsaXN0cxoQZ2dNR0tnUUlBQkFCb0FZQg%3D%3D";
constexpr View savedAlbumsToken=L"4qmFsgIoEhRGRW11c2ljX2xpa2VkX2FsYnVtcxoQZ2dNR0tnUUlBQkFCb0FZQg%3D%3D";
Json dataRequest(InnerTubeClient& api,Stop stop,View path,View method=L"GET",Json body={}){
    auto grant=api.session.grant(stop);
    if(grant.header.empty())throw std::runtime_error("Sign in to open your library");
    const bool write=method!=L"GET";
    if(write&&!grant.edits)throw std::runtime_error("Enable changes in Music accounts first");
    Str url=L"https://www.googleapis.com/youtube/v3/"+Str(path);
    auto payload=body.empty()?std::string{}:body.dump();
    for(int attempt=0;attempt<2;++attempt){
        if(stop.stop_requested()||api.session.epoch()!=grant.epoch)throw std::runtime_error("Account request cancelled");
        if(!payload.empty())grant.header+=L"Content-Type: application/json; charset=utf-8\r\n";
        ++api.counters.requests;
        auto reply=request(url,method,grant.header,payload,Compatibility::responseLimit,stop);
        if(stop.stop_requested()||api.session.epoch()!=grant.epoch)throw std::runtime_error("Account changed");
        if(reply.status==204&&write)return Json::object();
        if(reply.status==200||reply.status==201)return parse(reply.data);
        if(reply.status==401&&!write&&!attempt){
            api.session.expire(grant.epoch);
            auto fresh=api.session.grant(stop);
            if(fresh.epoch!=grant.epoch||fresh.header.empty())break;
            grant.header.swap(fresh.header);continue;
        }
        auto doc=readDocument(reply.data);
        auto reason=doc?str(at(sub(*doc,"error"),"errors"),"reason"):Str{};
        if(reason==L"accessNotConfigured")throw std::runtime_error("Enable YouTube Data API v3 in your Google project to sync this library");
        if(reason==L"quotaExceeded"||reason==L"dailyLimitExceeded")throw std::runtime_error("YouTube account quota reached. Try again later");
        if(reason==L"youtubeSignupRequired")throw std::runtime_error("Create a YouTube channel to use your library");
        if(reply.status==403)throw std::runtime_error("YouTube has not granted access to this library operation");
        throw std::runtime_error(std::format("YouTube library returned HTTP {}",reply.status));
    }
    throw std::runtime_error("Sign in again to open your library");
}
Result webLibraryGet(InnerTubeClient& api,const Query& q,Stop stop){
    Request req{Endpoint::Browse,L"",L"",q.token,false,q.refresh};
    if(q.token.empty()){
        switch(q.page){
        case Page::Library:case Page::Likes:req=Request{Endpoint::Browse,L"FEmusic_liked_videos",L"",{},false,q.refresh};break;
        case Page::MyPlaylists:req=Request{Endpoint::Browse,L"",L"",savedPlaylistsToken,false,q.refresh};break;
        case Page::Albums:req=Request{Endpoint::Browse,L"",L"",savedAlbumsToken,false,q.refresh};break;
        case Page::Subscriptions:req=Request{Endpoint::Browse,L"FEmusic_library_corpus_artists",L"",{},false,q.refresh};break;
        case Page::History:req=Request{Endpoint::Browse,L"FEmusic_history",L"oggECgIIAQ%3D%3D",{},false,q.refresh};break;
        case Page::Details:
            if(!q.source.valid()||q.source.kind!=Kind::Playlist)throw std::invalid_argument("Select a playlist");
            req=Request{Endpoint::Browse,L"VL"+q.source.id,q.source.params,{},false,q.refresh};
            break;
        default:throw std::invalid_argument("Unsupported library page");
        }
    }
    auto r=detail::catalog(api.call(req,stop),q);
    if(q.page==Page::MyPlaylists){
        for(auto& row:r.rows){
            if(row.kind==Kind::Playlist&&row.id!=L"LM"&&row.id!=L"SE")row.editable=true;
        }
    }
    if(q.page==Page::Details&&q.source.kind==Kind::Playlist&&q.source.editable)r.editable=true;
    return r;
}
Str webLibraryApply(InnerTubeClient& api,const Command& cmd,Stop stop){
    const auto& target=cmd.target;
    auto value=trim(cmd.value);
    if(cmd.action==Action::RateLike||cmd.action==Action::Unrate){
        if(!target.track()||!target.valid())throw std::invalid_argument("Choose a track");
        bool like=cmd.action==Action::RateLike;
        Json body={{"target",{{"videoId",utf8(target.id)}}}};
        api.callSignedIn(like?L"like/like":L"like/removelike",body,stop);
        return like?L"Liked on YouTube Music":L"Removed from YouTube Music likes";
    }
    if(cmd.action==Action::CreatePlaylist){
        if(value.empty()||value.size()>150)throw std::invalid_argument("Enter a playlist name of up to 150 characters");
        Json body={{"title",utf8(value)},{"privacyStatus","PRIVATE"}};
        auto result=api.callSignedIn(L"playlist/create",body,stop);
        if(str(result,"playlistId").empty())throw std::runtime_error("Playlist creation not confirmed");
        return L"Private playlist created";
    }
    if(target.kind!=Kind::Playlist||!target.editable||!target.valid())
        throw std::invalid_argument("Select one of your editable playlists");
    if(cmd.action==Action::RenamePlaylist){
        if(value.empty()||value.size()>150)throw std::invalid_argument("Enter a playlist name of up to 150 characters");
        Json body={{"playlistId",utf8(target.id)},{"actions",Json::array({{{"action","ACTION_SET_PLAYLIST_NAME"},{"playlistName",utf8(value)}}})}};
        api.callSignedIn(L"browse/edit_playlist",body,stop);
        return L"Playlist renamed";
    }
    if(!Entry{Kind::Song,value}.valid())throw std::invalid_argument("Invalid song");
    if(cmd.action==Action::AddItem){
        Json body={{"playlistId",utf8(target.id)},{"actions",Json::array({{{"action","ACTION_ADD_VIDEO"},{"addedVideoId",utf8(value)}}})}};
        api.callSignedIn(L"browse/edit_playlist",body,stop);
    }else if(cmd.action==Action::RemoveItem&&!target.item.empty()&&target.item.size()<=512){
        Json body={{"playlistId",utf8(target.id)},{"actions",Json::array({{{"action","ACTION_REMOVE_VIDEO"},{"removedVideoId",utf8(value)},{"setVideoId",utf8(target.item)}}})}};
        api.callSignedIn(L"browse/edit_playlist",body,stop);
    }else throw std::invalid_argument("This playlist item cannot be edited");
    return L"Playlist updated on YouTube Music";
}
}
Result detail::accountRows(Node root,const Query& q){
    Result result;
    result.more=str(root,"nextPageToken");
    result.title=q.source.title;
    result.editable=q.page==Page::Details&&q.source.editable;
    auto items=array(root,"items");if(!items)return result;
    for(auto& row:*items){
        auto s=sub(row,"snippet");
        Entry e;
        e.title=str(s,"title");e.artist=str(s,"channelTitle");e.channel=str(s,"channelId");
        if(e.title.empty()||e.title.size()>1024)continue;
        for(auto size:{"high","medium","default"}){
            auto image=str(path(s,{"thumbnails",size}),"url");
            if(artworkUrl(image)){e.image=std::move(image);break;}
        }
        if(q.page==Page::MyPlaylists){
            e.kind=Kind::Playlist;e.id=str(row,"id");e.editable=true;
            e.subtitle=std::format(L"{} tracks",number(sub(row,"contentDetails"),"itemCount"));
        }else if(q.page==Page::Subscriptions){
            e.kind=Kind::Channel;e.channel=e.id=str(sub(s,"resourceId"),"channelId");e.artist.clear();
        }else if(q.page==Page::Details){
            e.kind=Kind::Song;e.id=str(sub(s,"resourceId"),"videoId");e.item=str(row,"id");
            e.artist=str(s,"videoOwnerChannelTitle");e.channel=str(s,"videoOwnerChannelId");
            if(e.title==L"Deleted video"||e.title==L"Private video")continue;
        }else{
            if(q.page==Page::Library&&str(s,"categoryId")!=L"10")continue;
            e.kind=str(s,"categoryId")==L"10"?Kind::Song:Kind::Video;
            e.id=str(row,"id");e.seconds=duration(str(sub(row,"contentDetails"),"duration"));
        }
        if(e.artist.ends_with(L" - Topic"))e.artist.resize(e.artist.size()-8);
        if(e.valid())result.rows.emplace_back(std::move(e));
    }
    return result;
}
Result LibraryService::get(const Query& q,Stop stop){
    if(api.session.hasWebSession())return webLibraryGet(api,q,stop);
    Str resource;
    switch(q.page){
    case Page::MyPlaylists:resource=L"playlists?part=snippet,contentDetails&mine=true";break;
    case Page::Subscriptions:resource=L"subscriptions?part=snippet&mine=true&order=alphabetical";break;
    case Page::Details:
        if(!q.source.valid()||!q.source.editable||q.source.kind!=Kind::Playlist)
            throw std::invalid_argument("Select one of your playlists");
        resource=L"playlistItems?part=snippet&playlistId="+urlEncode(q.source.id);break;
    case Page::Likes:case Page::Library:resource=L"videos?part=snippet,contentDetails&myRating=like";break;
    default:throw std::invalid_argument("This private collection is only available on YouTube Music");
    }
    if(q.token.size()>4096)throw std::invalid_argument("Invalid page token");
    resource+=L"&maxResults=50";
    if(!q.token.empty())resource+=L"&pageToken="+urlEncode(q.token);
    auto rows=detail::accountRows(dataRequest(api,stop,resource),q);
    if(rows.more==q.token)rows.more.clear();
    return rows;
}
Str LibraryService::apply(const Command& cmd,Stop stop){
    if(cmd.action<Action::RateLike){
        auto text=api.session.apply(cmd,stop);
        if(cmd.action!=Action::Restore)api.cache.clear();
        return text;
    }
    if(api.session.hasWebSession())return webLibraryApply(api,cmd,stop);
    const auto& target=cmd.target;
    auto value=trim(cmd.value);
    if(cmd.action==Action::RateLike||cmd.action==Action::Unrate){
        if(!target.track()||!target.valid())throw std::invalid_argument("Choose a track");
        bool like=cmd.action==Action::RateLike;
        dataRequest(api,stop,L"videos/rate?id="+target.id+L"&rating="+(like?L"like":L"none"),L"POST");
        return like?L"Liked on YouTube":L"Removed from YouTube likes";
    }
    bool create=cmd.action==Action::CreatePlaylist;
    if(!create&&(target.kind!=Kind::Playlist||!target.editable||!target.valid()))
        throw std::invalid_argument("Select one of your editable playlists");
    if(create||cmd.action==Action::RenamePlaylist){
        if(value.empty()||value.size()>150)throw std::invalid_argument("Enter a playlist name of up to 150 characters");
        Json body;
        if(create)body["status"]={{"privacyStatus","private"}};
        else{
            auto meta=dataRequest(api,stop,L"playlists?part=snippet&id="+target.id);
            auto old=sub(at(meta,"items"),"snippet");
            if(!old)throw std::runtime_error("Playlist not found");
            put(body,"id",target.id);
            for(auto key:{"description","tags","defaultLanguage"})
                if(auto v=member(old,key))body["snippet"][key]=*v;
        }
        put(body["snippet"],"title",value);
        auto result=dataRequest(api,stop,create?L"playlists?part=snippet,status":L"playlists?part=snippet",
                                create?L"POST":L"PUT",std::move(body));
        if(str(result,"id").empty())throw std::runtime_error("Playlist update not confirmed");
        return create?L"Private playlist created":L"Playlist renamed";
    }
    if(!Entry{Kind::Song,value}.valid())throw std::invalid_argument("Invalid song");
    if(cmd.action==Action::AddItem){
        Json body={{"snippet",{{"playlistId",utf8(target.id)},{"resourceId",{{"kind","youtube#video"},{"videoId",utf8(value)}}}}}};
        dataRequest(api,stop,L"playlistItems?part=snippet",L"POST",std::move(body));
    }else if(cmd.action==Action::RemoveItem&&!target.item.empty()&&target.item.size()<=512)
        dataRequest(api,stop,L"playlistItems?id="+urlEncode(target.item),L"DELETE");
    else throw std::invalid_argument("This playlist item cannot be edited");
    return L"Playlist updated on YouTube";
}
}
