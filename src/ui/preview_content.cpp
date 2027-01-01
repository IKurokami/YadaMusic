// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/folder_motion.h"

namespace pm {
namespace {
yt::Query details(const yt::Entry& entry,bool signedIn){
    if(signedIn&&entry.kind==yt::Kind::Playlist&&entry.id==L"LM")return {yt::Page::Likes};
    return {entry.kind==yt::Kind::Radio?yt::Page::Radio:yt::Page::Details,{},entry};
}
}

bool App::previewCredit(PreviewPage& page,const Track& track,const ArtistCredit& credit){
    if(credit.name.empty())return false;
    page.kind=PreviewKind::Artist;page.title=credit.name;page.tab=Tab::Artists;
    if(track.music()){
        yt::Entry source{yt::Kind::Channel,credit.channel,credit.name};
        page.online=true;
        if(source.valid())page.query=details(source,account.signedIn());
        else{
            page.query={yt::Page::Search,credit.name};
            page.query.filter=yt::Filter::Artists;
        }
    }else selectLibrary(Page::Collection,all,&page,Tab::Artists,credit.name,track.id);
    return true;
}

bool App::previewContent(Preview& p){
    using K=PreviewKind;
    auto a=p.action;
    if(a.type==A::QueueArtist)a.type=dest.music?A::MusicPlay:A::PlayAll;
    PreviewPage page;
    auto library=[&](Page section){selectLibrary(section,all,&page);};
    auto snapshot=[&]{
        auto& source=dest.music->result;
        if(sharePreview(*source))page.result=source;
        else *page.result=*source;
    };
    auto online=[&](yt::Query requestQuery,Str name){
        page.online=true;page.query=std::move(requestQuery);page.title=std::move(name);
        if(dest.music&&dest.music->received&&!dest.music->local&&dest.music->error.empty()&&
           page.query.page==dest.music->query.page&&page.query.text==dest.music->query.text&&
           page.query.filter==dest.music->query.filter&&page.query.source.same(dest.music->query.source))
            snapshot();
    };
    auto lyricsPage=[&](int anchor){
        if(!active())return false;
        p.id=current;p.lyricVersion=lyricRevision;
        page.kind=K::Lyrics;page.title=active()->title;page.subtitle=active()->artist;
        for(int i=0;i<int(lyrics.lines.size());++i)
            page.moments.push_back({current,i,lyrics.lines[i].time-(active()->offset+lyrics.offset)*.001});
        page.anchor=anchor;page.follow=lyrics.timed&&a.type!=A::SeekLyric;
        return true;
    };
    auto queue=[&]{
        page.kind=K::Queue;page.title=L"Play queue";
        page.ids=playback.queue;page.anchor=int(playback.cursor);page.orderVersion=playback.orderVersion;
        if(a.type==A::Previous||a.type==A::IslandPrevious)page.anchor=std::max(0,page.anchor-3);
        else if(a.type!=A::Nav)page.title=L"Up next";
    };
    auto track=[&](Track* t){
        if(!t)return false;
        p.id=t->id;p.name=t->title;p.by=t->artist;
        p.detail=t->album.empty()?t->format:t->album;
        if(t->duration>0)p.detail+=(p.detail.empty()?L"":L"  ·  ")+timeText(t->duration);
        return !p.name.empty();
    };
    auto onlineTrack=[&](const yt::Entry& row){
        p.entry=row;p.id=stableId(L"ytm:"+row.id);
        p.name=row.title;p.detail=catalogKind(row.kind);
        if(row.seconds>0)p.detail+=L"  ·  "+timeText(row.seconds);
        p.by=row.artist.empty()||row.artist==row.title?row.subtitle:row.artist;
        if(p.by.empty())p.by=catalogKind(row.kind);
        return !p.name.empty();
    };
    auto directory=[&](Tab tab,bool duplicates=false){
        page.kind=K::Groups;page.tab=tab;
        groupLibrary(tab,duplicates,&page);
    };
    switch(a.type){
#if YADA_NEW_YEAR
    case A::YearList:
        if(dest.page!=Page::Home||!dest.music)return false;
        page.kind=K::Mix;page.title=L"New Year Mix";page.ids=yearMix();break;
    case A::YearSong:
#endif
    case A::Select:case A::Quick:case A::SpeedDial:case A::Jump:case A::More:case A::Like:
        return track(song(a.arg));
    case A::Play:case A::IslandPlay:case A::Expand:return track(active());
    case A::Tab:{
        if(dest.page!=Page::Library||a.arg>Id(Tab::Genres))return false;
        constexpr View captions[]={L"Songs",L"Albums",L"Artists",L"Folders",L"Genres"};
        page.title=captions[a.arg];
        if(a.arg==Id(Tab::Songs)){page.kind=K::Library;library(Page::Library);}
        else directory(Tab(a.arg));
        break;
    }
    case A::Collection:case A::TunerArtist:{
        if(a.arg>=groups.size())return false;
        auto& group=groups[a.arg];
        page.title=group.title;
        page.localPlaylist=dest.page==Page::Playlists&&!group.smartId;
        if(page.localPlaylist){
            auto it=lists.find(page.title);
            if(it==lists.end())return false;
            page.ids=it->second;
        }else page.ids=group.ids;
        if(a.type==A::TunerArtist||dest.tab==Tab::Artists)page.kind=K::Artist;
        else if(dest.tab==Tab::Albums)page.kind=K::Album;
        else if(dest.tab==Tab::Folders){
            page.kind=K::Folder;page.subtitle=page.title;
            auto name=fs::path(group.title).filename().wstring();
            if(!name.empty())page.title=std::move(name);
        }else if(dest.tab==Tab::Genres)page.kind=K::Genre;
        break;
    }
    case A::OpenAlbum:case A::OpenArtist:{
        auto t=song(a.arg);if(!t)return false;
        if(a.type==A::OpenArtist){
            if(t->credits.size()>1){
                page.kind=K::Groups;page.tab=Tab::Artists;page.title=L"Artists";
                page.credits=t->credits;page.creditTrack=t->id;
                for(const auto& credit:page.credits)page.groups.push_back({credit.name,{t->id}});
            }else if(!previewCredit(page,*t,t->credits.empty()?ArtistCredit{t->artist,t->links().artistId}:t->credits.front()))return false;
            break;
        }
        auto name=t->album;
        if(name.empty())return false;
        page.title=name;page.kind=K::Album;page.tab=Tab::Albums;
        yt::Entry source{yt::Kind::Album,t->links().albumId,name};
        if(t->music()&&source.valid())online(details(source,account.signedIn()),name);
        else if(t->music()){
            yt::Query search{yt::Page::Search,name};
            search.filter=yt::Filter::Albums;
            online(std::move(search),name);
        }
        else selectLibrary(Page::Collection,all,&page,Tab::Albums,name,t->id);
        break;
    }
    case A::Mix:case A::Daily:case A::AllPicks:
        page.kind=K::Mix;
        page.title=a.type==A::Daily?L"Daily mix":a.type==A::Mix?L"Your mix":L"Quick picks";
        page.ids=a.type==A::Daily?daily:a.type==A::Mix?items:quick;
        break;
    case A::PlayAll:case A::ShuffleAll:
        page.title=dest.title;page.ids=items;
        if(dest.page==Page::Liked){page.kind=K::Liked;page.title=L"Liked songs";}
        else if(dest.page==Page::History){page.kind=K::History;page.title=L"Recently played";}
        else if(dest.page==Page::Daily){page.kind=K::Mix;page.title=L"Daily mix";}
        else if(dest.page==Page::Collection){
            page.localPlaylist=dest.playlist;
            if(dest.tab==Tab::Albums)page.kind=K::Album;
            if(dest.tab==Tab::Artists)page.kind=K::Artist;
            if(dest.tab==Tab::Genres)page.kind=K::Genre;
            if(dest.tab==Tab::Folders)page.kind=K::Folder;
        }else if(dest.page==Page::Search){page.kind=K::Search;page.title=island.submitted;}
        else{page.kind=K::Library;if(page.title.empty())page.title=L"Library";}
        break;
    case A::Lyrics:case A::IslandLyrics:case A::SeekLyric:case A::CoverTap:case A::PlainLine:
        if(!lyricsPage(a.type==A::SeekLyric?int(a.arg):lyrics.timed?lyricIndex:plainLine))return false;
        break;
    case A::Bookmark:case A::Bookmarks:{
        auto id=a.type==A::Bookmark?current:a.arg;
        auto& times=marks.times(id);auto t=song(id);
        if(!t||(a.type==A::Bookmarks&&size_t(a.slot)>=times.size()))return false;
        p.id=id;page.kind=K::Bookmarks;page.title=t->title;page.subtitle=t->artist;
        for(int i=0;i<int(times.size());++i)page.moments.push_back({id,i,times[i]});
        page.anchor=a.slot;break;
    }
    case A::QueueSheet:case A::ShowUpcoming:case A::Previous:case A::Next:
    case A::IslandPrevious:case A::IslandNext:queue();break;
    case A::LibrarySource:case A::Nav:{
        auto destPage=a.type==A::LibrarySource?dest.page:Page(a.arg);
        bool local=a.type==A::LibrarySource?a.arg!=0:dest.page==destPage&&dest.music&&dest.music->local;
        auto section=accountSection(destPage);
        if(section&&account.signedIn()&&!local){
            online({*section},destPage==Page::Liked?L"Liked songs":L"Playlists");break;
        }
        switch(destPage){
        case Page::Home:
            if(!local&&(account.signedIn()||all.empty()))online({yt::Page::Discover},L"Home");
            else{
                page.kind=K::Mix;page.title=L"Quick picks";
                library(Page::Home);
            }
            break;
        case Page::Music:online({yt::Page::Explore},L"Explore");break;
        case Page::Tuner:page.title=L"Music tuner";directory(Tab::Artists);break;
        case Page::Duplicates:page.title=L"Duplicates";directory(Tab::Songs,true);break;
        case Page::Library:page.kind=K::Library;page.title=L"Library";library(destPage);break;
        case Page::Liked:page.kind=K::Liked;page.title=L"Liked songs";library(destPage);break;
        case Page::History:page.kind=K::History;page.title=L"Recently played";library(destPage);break;
        case Page::Stats:page.kind=K::Ranking;page.title=L"Most played";library(destPage);break;
        case Page::Queue:queue();break;
        case Page::Playlists:
            page.kind=K::Playlists;page.title=L"Playlists";
            for(auto& [name,ids]:lists)page.playlists.push_back(name);
            break;
        case Page::Bookmarks:
            page.kind=K::Bookmarks;page.title=L"Audio bookmarks";
            page.moments=marks.rows();
            break;
        case Page::Lyrics:if(!lyricsPage(lyricIndex))return false;break;
        default:return false;
        }
        break;
    }
    case A::Suggestion:{
        if(size_t(a.slot)>=island.suggestions.size())return false;
        auto& suggestion=island.suggestions[a.slot];
        if(suggestion.track)return suggestion.track==a.arg&&track(song(a.arg));
        using S=Island::Suggestion::Shortcut;
        if(suggestion.shortcut!=S::None){
            auto section=suggestion.shortcut==S::Charts?yt::Page::Trending:
                suggestion.shortcut==S::Releases?yt::Page::Releases:yt::Page::Moods;
            online({section},suggestion.label);
        }else if(suggestion.match>=0){
            if(size_t(suggestion.match)>=remoteSuggestions.matches.size())return false;
            const auto& hit=remoteSuggestions.matches[suggestion.match];
            if(!hit.valid()||hit.title!=suggestion.label)return false;
            if(hit.track())return onlineTrack(hit);
            online(details(hit,account.signedIn()),hit.title);
        }else if(suggestion.online&&onlineSuggestions&&!(dest.music&&dest.music->local)){
            online({yt::Page::Search,suggestion.label},suggestion.label);
        }else{
            auto key=searchKey(suggestion.label);
            page.kind=K::Search;page.title=suggestion.label;
            selectLibrary(Page::Search,all,&page,Tab::Songs,key);
        }
        break;
    }
    case A::SearchSource:case A::SearchExpand:case A::MusicFilter:{
        if(dest.page!=Page::Search||!dest.music||dest.music->query.text.empty())return false;
        auto q=dest.music->query;
        if(a.type==A::SearchSource&&a.arg){
            page.kind=K::Search;page.title=q.text;
            selectLibrary(Page::Search,all,&page,Tab::Songs,searchKey(q.text));
        }else if(a.type==A::SearchExpand){
            if(a.arg>=SearchIndex::Count)return false;
            constexpr View labels[]={L"Songs",L"Albums",L"Artists",L"Playlists",L"Videos",L"More results"};
            page.online=true;page.query=q;page.title=labels[a.arg];
            for(auto slot:dest.music->search.groups[a.arg])
                if(slot<dest.music->result->rows.size())page.result->rows.push_back(dest.music->result->rows[slot]);
        }else{
            if(a.type==A::MusicFilter)q.filter=yt::Filter(a.arg);
            online(q,q.text);
        }
        break;
    }
    case A::MusicMore:case A::MusicRow:{
        if(!dest.music||size_t(a.slot)>=dest.music->result->rows.size())return false;
        const auto& row=dest.music->result->rows[a.slot];
        if(!row.valid())return false;
        if(row.track())return onlineTrack(row);
        p.entry=row;
        online(details(row,account.signedIn()),row.title);
        break;
    }
    case A::MusicShelf:{
        if(!dest.music||a.arg>=dest.music->result->shelves.size())return false;
        auto& source=*dest.music->result;
        auto& shelf=source.shelves[a.arg];
        if(shelf.more.valid())online(details(shelf.more,account.signedIn()),shelf.title);
        else if(shelf.first<source.rows.size()){
            page.online=true;page.title=shelf.title;page.query.page=yt::Page::Details;
            *page.result=source.section(shelf);
        }else return false;
        break;
    }
    case A::MusicCopyLink:case A::MusicPlay:case A::MusicShuffle:
        if(!dest.music)return false;
        page.online=true;page.query=dest.music->query;snapshot();
        page.title=page.result->title.empty()?page.query.source.title:page.result->title;
        if(page.title.empty())page.title=dest.page==Page::Liked?L"Liked songs":L"YouTube Music";
        break;
    case A::Catalog:{
        auto section=yt::Page(a.arg);
        switch(section){
        case yt::Page::Releases:page.title=L"New releases";break;
        case yt::Page::Trending:page.title=L"Charts";break;
        case yt::Page::Moods:page.title=L"Moods & genres";break;
        case yt::Page::Discover:page.title=L"Home";break;
        case yt::Page::Explore:page.title=L"Explore";break;
        case yt::Page::Library:page.title=L"Songs";break;
        case yt::Page::MyPlaylists:page.title=L"Playlists";break;
        case yt::Page::Likes:page.title=L"Liked songs";break;
        case yt::Page::Albums:page.title=L"Saved albums";break;
        case yt::Page::History:page.title=L"History";break;
        case yt::Page::Subscriptions:page.title=L"Artists";break;
        default:return false;
        }
        online({section},page.title);break;
    }
    default:return false;
    }
    if(page.title.empty())page.title=L"Untitled";
    p.name=page.title;
    previewIndex(page);
    p.stack.push_back(std::move(page));
    return true;
}

void App::previewIndex(PreviewPage& page){
    using K=PreviewKind;
    if(page.ordering){finishPreviewOrder(page);return;}
    page.checkedAt=0;
    // The source already owns the folder order. Never move its IDs out
    // for a second asynchronous sort while the covers are in flight.
    if(page.kind==K::Folder&&!page.online&&dest.page==Page::Library&&dest.tab==Tab::Folders){
        page.tracks=page.ids.size();page.lastCursor=SIZE_MAX;page.currentRow=-1;
        page.artistGrid=false;
        return;
    }
    if(!page.online&&page.kind!=K::Queue&&page.ids.size()>=backgroundOrder&&!cfg.preview){
        auto ids=std::move(page.ids);
        selectLibrary(Page::Collection,ids,&page);
        finishPreviewOrder(page);return;
    }
    page.tracks=0;page.duration=0;page.currentRow=-1;page.lastCursor=SIZE_MAX;
    page.playable.clear();
    if(page.kind==K::Queue&&current&&active()){
        // The live queue header shows the playing title and occurrence
        // count. Its rows stay in lockstep with playback, including repeats.
        // No duration total or library walk is needed on open or reorder.
        page.tracks=page.ids.size();
        page.artistGrid=false;
        return;
    }
    bool timed=true;
    if(page.online){
        auto& source=page.query.source;
        page.kind=K::Shelf;
        if(page.query.page==yt::Page::Search)page.kind=K::Search;
        else if(page.query.page==yt::Page::Likes)page.kind=K::Liked;
        else if(page.query.page==yt::Page::MyPlaylists)page.kind=K::Playlists;
        else if(page.query.page==yt::Page::History)page.kind=K::History;
        else if(source.kind==yt::Kind::Channel)page.kind=K::Artist;
        else if(source.kind==yt::Kind::Album)page.kind=K::Album;
        else if(source.kind==yt::Kind::Playlist)page.kind=K::Playlist;
        else if(source.kind==yt::Kind::Radio)page.kind=K::Radio;
        page.subtitle=page.result->subtitle;
        if(page.kind==K::Artist&&(page.subtitle.empty()||page.subtitle==page.title))
            page.subtitle=source.subtitle;
        if(page.subtitle.empty())page.subtitle=source.artist;
        auto& rows=page.result->rows;
        if(!dest.music||page.result!=dest.music->result)trimPreview(*page.result);
        page.ids.clear();page.ids.reserve(rows.size());
        for(auto& row:rows){
            page.ids.push_back(stableId((row.track()?L"ytm:":L"ytart:")+row.id));
            if(!row.track())continue;
            page.playable.push_back(int(page.ids.size())-1);
            ++page.tracks;page.duration+=row.seconds;timed&=row.seconds>0;
        }
    }else{
        if(page.kind!=K::Queue)page.missing+=std::erase_if(page.ids,[this](Id id){return !available(id);});
        for(auto id:page.ids)if(auto t=song(id)){
            ++page.tracks;page.duration+=t->duration;timed&=t->duration>0;
            if(page.kind==K::Album&&page.subtitle.empty())page.subtitle=t->artist;
        }
    }
    page.artistGrid=page.online?(!page.result->rows.empty()&&
        std::ranges::all_of(page.result->rows,[](auto& e){return e.kind==yt::Kind::Channel;})):
        page.kind==K::Groups&&page.tab==Tab::Artists;
    // A mixed search, Explore or Home feed may contain several shelves.
    // Their titles separate groups without changing song or queue indices.
    if(page.online&&!page.artistGrid&&page.columns()==1&&(page.kind==K::Artist||page.result->shelves.size()>1))
        page.sections.build(*page.result,page.title);
    else page.sections.rows.clear();
    if(!timed)page.duration=0;
}

void App::previewQueueEdit(int from,int to,int inserted){
    if(!peek.key)return;
    auto remap=[&](int i){
        if(i<0)return i;
        if(from<0)return i+(i>=to?inserted:0);
        if(to<0)return i==from?-1:i-(i>from);
        return int(movedIndex(i,from,to));
    };
    for(auto p=&peek;p;p=p->parent.get()){
        if(p->action.type==A::Jump){
            auto next=remap(p->action.slot);
            if(next<0)peek.removed=true;
            else if(p->action.slot!=next){
                p->action.slot=next;
                // The former first upcoming song can now be played next
                // again. Refresh its player when returning from a child.
                if(p->count&&!p->held){p->count=0;previewChoices(*p);}
                if(!p->parent)peek.retarget=true;
            }
        }
        for(auto& page:p->stack)if(page.kind==PreviewKind::Queue){
            page.anchor=remap(page.anchor);page.returnRow=remap(page.returnRow);
            if(p==&peek && &page==&p->stack.back())peek.focusRow=remap(peek.focusRow);
        }
    }
    // A queued song can move underneath an open submenu. Its commands
    // still operate on the original occurrence, never the replacement.
    for(size_t i=0;i<dialogDepth;++i){
        auto& layer=dialogs[i];
        if(layer.fromPreview&&layer.subject.type==A::Jump)
            layer.subject.slot=remap(layer.subject.slot);
    }
    auto& source=peek.root().action;
    if(!peek.retarget||source.type!=A::Jump||peek.removed)return;
    auto& list=peek.tray?upNext.list:scroll;
    float step=peek.tray?62.f:68.f;
    auto sections=queueSections(peek.tray);
    float y=sections.top(source.slot-(peek.tray&&source.slot>int(playback.cursor)),step);
    if(from<0&&inserted>1){
        // A full album may push the live anchor past the old scroll limit.
        // Account for the new rows before virtualization tries to find it.
        auto offset=list.get()+inserted*step;
        auto count=playback.queue.size()-size_t(peek.tray);
        auto margin=peek.tray?10.f:22.f;
        list.bounds(sections.top(int(count),step)+margin-list.page(),list.page(),reduce);
        list.jump(offset);
        return;
    }
    if(y<list.get()||y+step>list.get()+list.page())
        list.to(std::max(0.f,y-step));
}

void App::previewSync(PreviewPage& page){
    if(page.ordering)finishPreviewOrder(page);
    // Folder membership is unique. Its visible tiles compare IDs directly,
    // avoiding a walk over the entire queue and folder on every track change.
    if(page.kind==PreviewKind::Folder&&!peek.parent&&peek.stack.size()==1&&
       peek.action.type==A::Collection&&dest.page==Page::Library&&dest.tab==Tab::Folders)return;
    if(page.kind==PreviewKind::Queue){
        if(page.orderVersion!=playback.orderVersion||page.ids.size()!=playback.queue.size()){
            page.orderVersion=playback.orderVersion;
            page.ids=playback.queue;
            previewIndex(page);
            // An edit can put a different occurrence under a held button.
            if(auto n=byKey(pressed);n&&peek.owns(n->action)&&Preview::rowOf(n->action)>=0)pressed=0;
            if(dwell.inside)cancelPreviewDwell();
        }
        page.currentRow=current?int(playback.cursor):-1;
        return;
    }
    if(!page.tracks||(page.lastId==current&&page.lastCursor==playback.cursor))return;
    page.lastId=current;page.lastCursor=playback.cursor;page.currentRow=-1;
    if(!current||playback.cursor>=playback.queue.size())return;
    // Match the occurrence in the playing order. Do this only when the
    // cursor or page changes, including two consecutive copies of a song.
    auto occurrence=std::count(playback.queue.begin(),playback.queue.begin()+playback.cursor,current);
    for(size_t i=0;i<page.tracks;++i){
        int row=page.online?page.playable[i]:int(i);
        if(page.ids[row]!=current)continue;
        if(page.currentRow<0)page.currentRow=row;
        if(!occurrence--){page.currentRow=row;break;}
    }
}

void App::previewLoad(bool retry){
    if(!peek.shown()||!peek.browsing())return;
    auto& page=peek.stack.back();
    if(!page.online||page.busy)return;
    auto q=page.query;q.refresh=retry;
    q.token=page.result->more;
    q.filter=page.result->appliedFilter.value_or(q.filter);
    page.failed=false;page.busy=true;
    previewRequest.request_stop();previewRequest=std::stop_source{};
    auto stop=previewRequest.get_token();
    auto load=[this,q=std::move(q),stop]{
        if(stop.stop_requested())return;
        yt::Result result;bool failed=false;
        try{result=provider->get(q,stop);}
        catch(...){failed=true;}
        if(stop.stop_requested())return;
        post([this,stop,failed,result=std::move(result)]()mutable{
            // Neither a late reply from the previous card nor a cancelled
            // continuation can change the front page or register a track.
            if(stop.stop_requested()||!peek.shown()||!peek.browsing())return;
            auto& page=peek.stack.back();
            page.busy=false;page.failed=failed;
            if((failed||result.rows.empty())&&page.result->more.empty()&&peek.stack.size()==1&&
               peek.action.type==A::MusicShelf&&dest.music&&peek.action.arg<dest.music->result->shelves.size()){
                auto& parent=*dest.music->result;
                if(page.result->rows.empty()){
                    *page.result=parent.section(parent.shelves[peek.action.arg]);
                    previewIndex(page);
                }
                page.failed=true;return;
            }
            if(failed)return;
            if(page.result->more.empty()){
                auto fresh=std::make_shared<yt::Result>(std::move(result));
                retireMusic(std::exchange(page.result,std::move(fresh)));
            }
            else{
                auto& old=*page.result;
                page.completed.insert(old.more);
                if(result.rows.empty()||page.completed.contains(result.more))result.more.clear();
                for(auto& shelf:result.shelves){
                    if(shelf.first>=result.rows.size())continue;
                    shelf.count=std::min(shelf.count,result.rows.size()-shelf.first);
                    shelf.first+=old.rows.size();
                    old.shelves.push_back(std::move(shelf));
                }
                old.rows.insert(old.rows.end(),std::make_move_iterator(result.rows.begin()),
                                std::make_move_iterator(result.rows.end()));
                old.more=std::move(result.more);old.limited|=result.limited;
            }
            previewIndex(page);
        });
    };
    if(peek.pinned||retry)previewWorker.enqueueInteractive(std::move(load),true);
    else previewWorker.enqueue(std::move(load),true);
    request();
}
void App::previewPush(PreviewPage page){
    previewSlide.start(false);
    previewRequest.request_stop();
    // The player is a separate root surface and has no list page yet.
    if(peek.browsing()){
        auto& parent=peek.stack.back();
        parent.list.stop();
        parent.busy=false;
    }
    previewIndex(page);
    peek.stack.push_back(std::move(page));
    peek.focusRow=-1;peek.viewport={};focus=keyboard?peek.key:0;
    if(peek.stack.back().online&&peek.stack.back().result->rows.empty())previewLoad();
    request();
}
bool App::previewBack(){
    cancelPreviewDwell();
    if(drag.vertical==Drag::Type::PreviewList)cancelGesture();
    if(std::exchange(peek.held,false)&&GetCapture()==hwnd)ReleaseCapture();
    if(peek.parent&&!peek.browsing()){
        previewSlide.start(true);
        previewRequest.request_stop();
        auto parent=std::move(peek.parent);
        parent->key=peek.key;
        parent->retarget=peek.retarget;parent->removed=peek.removed;
        if(keyboard)parent->focusRow=peek.action.slot;
        peek=std::move(*parent);focus=keyboard?peek.key:0;
        request();return true;
    }
    if(peek.stack.size()<2&&(!peek.player||peek.stack.empty()))return false;
    previewSlide.start(true);
    previewRequest.request_stop();
    retireGroups(peek.stack.back().groups);
    retireMusic(std::move(peek.stack.back().result));
    peek.stack.pop_back();peek.focusRow=-1;peek.viewport={};
    if(keyboard&&peek.browsing())peek.focusRow=peek.stack.back().returnRow;
    focus=keyboard?peek.key:0;
    request();return true;
}
void App::previewSong(int row,bool held){
    if(!peek.browsing()||peek.depth()>=8)return;
    auto& page=peek.stack.back();
    if(size_t(row)>=page.ids.size()||page.rowCommand(row)!=A::Play)return;
    auto id=page.ids[row];
    bool queue=page.kind==PreviewKind::Queue;
    if(queue&&(size_t(row)>=playback.queue.size()||playback.queue[row]!=id))return;
    Preview child;
    child.action={page.online?A::MusicRow:queue?A::Jump:A::Select,id,row};
    if(page.online){
        child.entry=page.result->rows[row];
        child.id=id;child.name=child.entry.title;
        child.by=child.entry.artist.empty()?child.entry.subtitle:child.entry.artist;
    }else if(!previewContent(child))return;
    previewSlide.start(false);
    if(held){releaseCandidates(Drag::Type::None);drag={};pressed=0;}
    page.list.stop();
    previewRequest.request_stop();page.busy=false;
    child.held=held;child.x=mx;child.y=my;
    child.player=child.pinned=peek.pinned=true;
    child.key=peek.key;child.tray=peek.tray;
    child.origin=peek.origin;child.source=peek.source;
    child.open.jump(1);
    child.parent=std::make_unique<Preview>(std::move(peek));
    peek=std::move(child);
    previewChoices(peek);
    focus=keyboard?peek.key:0;
    request();
}
void App::previewPlay(PreviewPage& page,int row,bool shuffle){
    bool batch=row<0;
    if(page.kind==PreviewKind::Queue){
        if(batch){play();return;}
        if(size_t(row)<page.ids.size()&&size_t(row)<playback.queue.size()&&playback.queue[row]==page.ids[row])
            action({A::Jump,page.ids[row],row});
        return;
    }
    // Pause and resume the same occurrence in place. Rebuilding the
    // collection here would lose the seek position and any Play next edits.
    if(!batch&&row==page.currentRow&&page.ids[row]==current){play();return;}
    Call started;
    if(page.kind==PreviewKind::Radio){
        started=[this,station=page.query,token=page.result->more,chips=page.result->chips]{
            radio=station;radio->token=token;radioChips=chips;
        };
    }
    auto playOrder=[this,batch,shuffle,started=std::move(started)](Ids order,size_t selected)mutable{
        if(selected>=order.size())return;
        if(!batch&&order==playback.queue){
            if(selected==playback.cursor)play();else moveTo(selected);
            return;
        }
        if(batch&&together.guest()&&suggestCollection(std::move(order),shuffle))return;
        start(std::move(order),selected,shuffle,std::move(started),trackRevision);
    };
    if(page.online){
        prepareMusic(page.result,0,page.result->rows.size(),batch?SIZE_MAX:size_t(row),
                     MusicIntent::Play,std::move(playOrder));
        return;
    }
    size_t selected=batch?0:size_t(row);
    auto order=page.ids;
    if(page.checkedAt!=trackRevision){
        if(!batch&&(selected>=order.size()||!available(order[selected])))return;
        selected=filterPlayable(order,selected,[this](Id id){return available(id);});
    }
    playOrder(std::move(order),selected);
}
void App::queueCollection(Ids entries,bool next){
    if(entries.empty()||together.guest())return;
    if(!publishingMusic&&(shuffling||!musicBatches.empty())){
        // A local album or single song can arrive between two online
        // requests. Resolve its insertion point only after earlier edits.
        musicBatches.push_back({{},0,0,SIZE_MAX,0,MusicIntent::Add,together.session,false,
            [this,next](Ids ids,size_t){queueCollection(std::move(ids),next);},{},std::move(entries)});
        if(pruningMusic)pruneMusic();
        return;
    }
    bool empty=playback.queue.empty();
    next=next&&!empty;
    auto offset=playback.insertRange(entries,next);
    if(together.hosting){
        auto actor=roomActor();
        together.ledger.insert(offset,entries,actor);
        roomActivity(std::format(L"{} added {} songs · #{} – #{}",actor,entries.size(),offset+1,offset+entries.size()));
    }
    // Rebind queued occurrences once, including any nested menu that
    // still refers to the old slot. The visible rows update as a batch.
    if(offset+entries.size()<playback.queue.size()){
        previewQueueEdit(-1,int(offset),int(entries.size()));
        if(dest.page==Page::Queue)pageRows={};
        if(upNext.open)trayRows={};
    }
    if(empty)moveTo(0,0,false);
    saveQueue(true);
    showToast(std::format(L"{} {} {}",entries.size(),entries.size()==1?L"song":L"songs",
                          next?L"playing next":L"added to queue"));
}

void App::previewListAction(A command,int row){
    using K=PreviewKind;
    auto& page=peek.stack.back();
    auto target=peek.action;
    if(row<0){
        switch(command){
        case A::MusicRefresh:case A::MusicContinue:previewLoad(command==A::MusicRefresh);return;
        case A::MusicCopyLink:copyMusicLink(page.query.source);return;
        case A::PlayAll:case A::ShuffleAll:previewPlay(page,-1,command==A::ShuffleAll);return;
        case A::AddNext:case A::Append:{
            if(!page.tracks||page.kind==K::Queue||together.guest())return;
            if(page.online){appendMusic(page.result,command==A::AddNext);return;}
            auto entries=page.ids;
            if(page.checkedAt!=trackRevision)filterPlayable(entries,0,[this](Id id){return available(id);});
            queueCollection(std::move(entries),command==A::AddNext);
            return;
        }
        case A::Play:if(current)play();return;
        case A::Bookmark:
            if(current&&(!peek.id||peek.id==current)){closePreview();addBookmark();}
            return;
        case A::QueueSheet:page.list.to((double(playback.cursor)-1)*peek.stride);request();return;
        case A::Continue:page.follow=true;page.followed=-1;request();return;
        case A::TunerArtist:if(target.type==command){closePreview();action(target);}return;
        case A::None:break;
        default:return;
        }
        // The header opens the corresponding destination. It cannot run
        // the quick-play or shuffle action that supplied the original hit.
        if(page.creditTrack)return;
        bool nested=peek.stack.size()>1||peek.player;
        bool samePage=!nested&&(target.type==A::MusicPlay||target.type==A::MusicShuffle||
                                target.type==A::MusicCopyLink||target.type==A::QueueArtist);
        if(page.kind==K::Artist&&page.online&&!page.failed&&!page.busy&&!page.result->rows.empty()&&
           !samePage&&(!dest.music||!dest.music->addSong)){
            // Transfer the exact rows, artwork and continuation history.
            // open() invalidates the whole preview stack.
            auto catalog=std::make_shared<CatalogPage>();
            catalog->query=std::move(page.query);
            catalog->result=page.result;
            catalog->completed=std::move(page.completed);
            catalog->received=true;catalog->index();
            hide();
            open({Page::Music,Tab::Songs,catalog->query.source.title,{},false,std::move(catalog)});
            return;
        }
        if(nested){
            if(page.online&&page.query.page==yt::Page::Search){
                auto result=std::make_shared<CatalogPage>();result->query=page.query;
                open({Page::Search,Tab::Songs,page.query.text,{},false,std::move(result)});
            }else if(page.online)openMusic(page.query);
            else if(page.kind==K::Queue||page.kind==K::Lyrics||page.kind==K::Bookmarks){
                auto section=page.kind==K::Queue?Page::Queue:page.kind==K::Lyrics?Page::Lyrics:Page::Bookmarks;
                closePreview();action({A::Nav,Id(section)});
            }
            else if(page.localPlaylist&&lists.contains(page.title))
                open({Page::Collection,Tab::Songs,page.title,{},true});
            else if(page.tab!=Tab::Songs&&!page.ids.empty())
                open({Page::Collection,page.tab,page.kind==K::Folder?page.subtitle:page.title});
            else open({Page::Collection,Tab::Songs,page.title,page.ids});
        }else if(target.type==A::SearchExpand){
            closePreview();
            if(dest.music&&target.arg<dest.music->disclosures.size())dest.music->disclosures[target.arg].to(1);
        }else if(target.type==A::Mix){
            open({Page::Collection,Tab::Songs,page.title,page.ids});
        }else if(target.type==A::TunerArtist){
            open({Page::Collection,Tab::Artists,page.title,page.ids});
        }else if(target.type==A::PlayAll||target.type==A::ShuffleAll||target.type==A::QueueArtist||target.type==A::MusicPlay||
                 target.type==A::MusicShuffle||target.type==A::MusicCopyLink||target.type==A::Bookmark||
                 target.type==A::Bookmarks||target.type==A::SeekLyric){
            closePreview();
        }else if(page.kind==K::Lyrics&&coverLyrics){
            closePreview();action({A::Nav,Id(Page::Lyrics)});
        }else if(page.kind==K::Queue){
            closePreview();
            if(dest.page!=Page::Queue)action({A::Nav,Id(Page::Queue)});
        }else{
            closePreview();action(target);
        }
        return;
    }
    if(size_t(row)>=page.size())return;
    if(command==A::MusicShelf){
        auto index=page.sections.shelf(row);
        if(size_t(index)>=page.result->shelves.size())return;
        auto& shelf=page.result->shelves[index];
        if(!shelf.more.valid())return;
        if(peek.depth()>=8){openMusic(details(shelf.more,account.signedIn()));return;}
        page.returnRow=row;
        PreviewPage child;child.online=true;child.title=shelf.title;
        child.query=details(shelf.more,account.signedIn());
        previewPush(std::move(child));return;
    }
    if(page.kind==K::Lyrics||page.kind==K::Bookmarks){
        auto moment=page.moments[row];
        if(page.kind==K::Lyrics){
            if(command==A::Play&&moment.id==current&&peek.lyricVersion==lyricRevision&&lyrics.timed){
                seek(moment.time);
                if(!playing&&!together.guest())play();
            }
        }else if(command==A::More)previewMenu(moment.id,peek.command(A::More,row),{A::Bookmarks,moment.id,moment.slot});
        else{
            auto& times=marks.times(moment.id);
            if(size_t(moment.slot)<times.size()&&times[moment.slot]==moment.time){
                if(moment.id==current){seek(moment.time);if(!playing&&!together.guest())play();}
                else action({A::Bookmarks,moment.id,moment.slot});
            }
        }
        return;
    }
    if(page.rowCommand(row)==A::None){
        if(command!=A::None)return;
        page.returnRow=row;
    }
    if(page.kind==K::Groups){
        auto& group=page.groups[row];
        PreviewPage child;
        if(page.creditTrack){
            if(auto t=song(page.creditTrack);t&&size_t(row)<page.credits.size()&&previewCredit(child,*t,page.credits[row]))
                previewPush(std::move(child));
            return;
        }
        child.title=group.title;child.ids=group.ids;child.tab=page.tab;
        switch(page.tab){
        case Tab::Artists:child.kind=K::Artist;break;
        case Tab::Albums:child.kind=K::Album;break;
        case Tab::Folders:{
            child.kind=K::Folder;child.subtitle=child.title;
            auto name=fs::path(child.title).filename().wstring();
            if(!name.empty())child.title=std::move(name);
            break;
        }
        case Tab::Genres:child.kind=K::Genre;break;
        default:child.kind=K::Library;break;
        }
        previewPush(std::move(child));return;
    }
    if(!page.online&&page.kind==K::Playlists){
        auto it=lists.find(page.playlists[row]);
        if(it!=lists.end()){
            PreviewPage child;child.title=it->first;child.ids=it->second;child.localPlaylist=true;
            previewPush(std::move(child));
        }
        return;
    }
    if(page.online&&!page.result->rows[row].track()){
        auto& entry=page.result->rows[row];
        auto requestQuery=details(entry,account.signedIn());
        if(peek.depth()>=8){openMusic(std::move(requestQuery));return;}
        PreviewPage child;child.title=entry.title;child.online=true;child.query=std::move(requestQuery);
        previewPush(std::move(child));return;
    }
    if(command==A::Play){previewPlay(page,row);return;}
    if(command==A::Details){previewSong(row);return;}
    auto id=page.online?rememberMusic(page.result->rows[row]):page.ids[row];
    if(!available(id))return;
    bool queue=page.kind==K::Queue;
    if(queue&&(size_t(row)>=playback.queue.size()||playback.queue[row]!=id))return;
    if(command==A::More){
        previewMenu(id,peek.command(A::More,row),{queue?A::Jump:A::Select,id,row});
    }else if(command==A::AddNext){
        chosen=id;
        if(queue)action({A::AddNext,id,row});
        else action(A::AddNext);
    }
}
bool App::previewKey(UINT vk,bool ctrl,bool shift){
    if(vk==VK_SHIFT||vk==VK_CONTROL||vk==VK_MENU)return true;
    if(vk==VK_ESCAPE||vk==VK_BACK){
        if(!previewBack()){
            if(keyboard)focusControl(peek.key);
            closePreview();
        }
        return true;
    }
    if(peek.held)return true;
    if(ctrl)return false;
    if(vk==VK_TAB){cycleFocus(shift,A::Peek);return true;}
    auto n=byKey(focus);
    // Consecutive key messages can arrive in one frame. Resolve navigation
    // against the pending row, even if virtualization hasn't drawn it yet.
    if(peek.browsing()&&size_t(peek.focusRow)<peek.stack.back().size()){
        int row=peek.focusRow;
        auto& page=peek.stack.back();
        if(vk==VK_RETURN||vk==VK_SPACE||(vk==VK_F10&&shift)){
            auto command=page.rowCommand(row);
            if(shift&&vk==VK_F10&&command==A::Play&&page.tracks)previewSong(row);
            else previewAction(peek.command(command,row));
            return true;
        }
    }
    if(n&&peek.owns(n->action)&&keyboard){
        if(vk==VK_F10&&shift&&peek.browsing()&&Preview::rowOf(n->action)>=0){
            auto row=Preview::rowOf(n->action);
            auto& page=peek.stack.back();
            if(size_t(row)<page.size()&&page.rowCommand(row)==A::None)previewAction(peek.command(A::None,row));
            else previewSong(row);
            return true;
        }
        if(vk==VK_RETURN||vk==VK_SPACE){activate(n);return true;}
        if(vk==VK_APPS){context(n->action);return true;}
        if(n->range&&(vk==VK_LEFT||vk==VK_RIGHT||vk==VK_HOME||vk==VK_END)){
            setValue(focus,vk==VK_HOME?n->lo:vk==VK_END?n->hi:n->value+(vk==VK_LEFT?-5:5));return true;
        }
    }
    if(vk==VK_SPACE){
        if(!peek.browsing())previewAction(peek.command(A::Play));
        else if(current)play();
        return true;
    }
    if(!peek.browsing())return false;
    auto& page=peek.stack.back();
    int columns=page.kind==PreviewKind::Folder&&peek.action.type==A::Collection&&
        !peek.parent&&peek.stack.size()==1?folder::Grid({0,0,canvas.w(),canvas.h()},int(page.size())).columns:page.columns();
    bool across=columns>1&&(vk==VK_LEFT||vk==VK_RIGHT);
    if(!across&&vk!=VK_UP&&vk!=VK_DOWN&&vk!=VK_HOME&&vk!=VK_END&&vk!=VK_NEXT&&vk!=VK_PRIOR)return false;
    if(!page.size()||peek.stride<=0)return true;
    page.follow=false;
    int index=peek.focusRow>=0?peek.focusRow:n&&peek.owns(n->action)?Preview::rowOf(n->action):-1;
    PreviewGrid grid{int(page.size()),columns,page.artistGrid&&!page.online};
    bool backward=vk==VK_UP||vk==VK_PRIOR||vk==VK_LEFT;
    int step=vk==VK_PRIOR||vk==VK_NEXT?std::max(1,int(page.list.page()/peek.stride)):1;
    if(vk==VK_HOME)index=0;
    else if(vk==VK_END)index=grid.count-1;
    else if(grid.balance&&index>=0&&index<grid.count&&!across)
        index=grid.vertical(index,backward?-step:step);
    else{
        step=across?1:step*columns;
        if(index<0)index=grid.first(page.sections.rowAt(page.list.get(),peek.stride))+
                         (backward?int(page.list.page()/peek.stride)*columns:-step);
        index+=backward?-step:step;
    }
    index=std::clamp(index,0,int(page.size())-1);
    float y=page.sections.top(grid.rowOf(index),peek.stride);
    float heading=page.sections.shelf(index)>=0?PreviewSections::height:0.f;
    if(y-heading<page.list.get())page.list.jump(y-heading);
    else if(y+peek.stride>page.list.get()+page.list.page())
        page.list.jump(y+peek.stride-page.list.page());
    peek.focusRow=index;keyboard=true;request();return true;
}
}
