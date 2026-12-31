#include "ui/app.h"
#include "ui/record_row.h"

namespace pm {
namespace {
using P=yt::Page;
using K=yt::Kind;
View pageName(P p){
    switch(p){
    case P::Discover:return L"YouTube Music";
    case P::Explore:return L"Explore";
    case P::Trending:return L"Charts";
    case P::Moods:return L"Moods & genres";
    case P::Releases:return L"New releases";
    case P::Library:return L"Your music";
    case P::MyPlaylists:return L"Your playlists";
    case P::Likes:return L"Liked songs";
    case P::Subscriptions:return L"Your artists";
    case P::Albums:return L"Your albums";
    case P::History:return L"Listening history";
    case P::Radio:return L"Song radio";
    case P::Related:return L"Related music";
    default:return L"YouTube Music";
    }
}
}
View catalogKind(K kind){
    switch(kind){
    case K::Song:return L"Song";
    case K::Video:return L"Video";
    case K::Album:return L"Album";
    case K::Playlist:return L"Playlist";
    case K::Channel:return L"Artist";
    case K::Radio:return L"Radio";
    default:return L"Collection";
    }
}
void CatalogPage::index(){
    // Heights are in DIPs. Rebuild only when the response changes, then binary
    // search by the viewport on each frame (including during thumb drags).
    lines.clear();height=0;hasTracks=false;
    if(query.page==P::Search){
        search.build(*result,query.filter);
        return;
    }
    shelves.resize(result->shelves.size());
    auto& groups=result->shelves;
    std::stable_sort(groups.begin(),groups.end(),[](auto& a,auto& b){return a.first<b.first;});
    size_t section=0;
    for(size_t i=0;i<result->rows.size();++i){
        bool cardBandAdded=false;
        hasTracks|=result->rows[i].track();
        while(section<groups.size()&&groups[section].first<=i){
            auto& s=groups[section];
            if(query.page==P::Details&&query.source.kind==K::Channel&&s.first==i&&s.count&&
               s.count<=result->rows.size()-i&&(section+1==groups.size()||groups[section+1].first>=i+s.count)&&
               std::ranges::all_of(std::span{result->rows}.subspan(i,s.count),[](const auto& row){
                   return row.kind==K::Album||row.kind==K::Playlist||row.kind==K::Channel;
               })){
                lines.push_back({height,section,true,true});
                height+=cardBand;cardBandAdded=true;
                i+=s.count-1;
                ++section;
                break;
            }
            if(!s.title.empty()&&s.title!=result->title&&
               (section==0||s.title!=groups[section-1].title)){
                lines.push_back({height,section,true});height+=46;
            }
            ++section;
        }
        if(cardBandAdded)continue;
        lines.push_back({height,i,false});height+=68;
    }
}
void App::musicView(){
    if(!dest.music){heading(L"YouTube Music");return;}
    auto& page=*dest.music;
    auto p=page.query.page;
    auto& result=*page.result;
    float x=mainRect.x+24,w=mainRect.w-48,y=pageContent().y+(canvas.bigSur?23.f:14.f);
    bool search=dest.page==Page::Search,home=dest.page==Page::Home;
    bool guestHome=home&&account.active<0&&!accountBusy;
    bool accountHome=home&&account.signedIn();
    bool detail=p==P::Details||p==P::Related||p==P::Radio;
    bool artistDetail=p==P::Details&&page.query.source.kind==K::Channel;
    bool browse=p==P::Discover||p==P::Explore||p==P::Trending||p==P::Releases||p==P::Moods;
    loadingFrame();
    View caption=pageName(p);
    if(p==P::Details)caption=result.title.empty()?View(page.query.source.title):View(result.title);
    if(caption.empty())caption=catalogKind(page.query.source.kind);
    if(home){
        beginScroll(mainRect.y);
        y=homeTop(x,y-3,w);
        if(guestHome){
            y=localHome(x,y,w);
            canvas.text(L"YouTube Music",{x+1,y,w,40},canvas.bigSur?25.f:21.f,theme.ink,720,Left,0,false,-.36f);
            y+=48;
        }else if(!accountHome&&!accountBusy){
            loading={};
            canvas.text(L"Sign in again to load your YouTube Music recommendations.",{x+2,y,w-4,52},15,theme.sub,550,Left,0,true);
            endScroll(y+57);return;
        }
    }else if(search)y=searchHeading();
    else if(artistDetail)y=mainRect.y;
    else{
        heading(caption,p==P::Discover||accountSection(dest.page)?0:ic::arrow_back);
    }
    if(!home&&!search&&!artistDetail)y=librarySources(x,canvas.bigSur?pageContent().y+10:y+50,w);
    if(browse&&p!=P::Explore&&(!home||guestHome||accountHome)){
        constexpr P sections[]={P::Explore,P::Trending,P::Releases,P::Moods};
        constexpr View titles[]={L"Explore",L"Charts",L"Releases",L"Moods"};
        std::array<Part,6> options{};
        size_t count=0;
        auto first=accountHome?Action{A::LibrarySource,0}:Action{A::Catalog,Id(P::Discover)};
        options[count++]={first,0,account.webSignedIn()?L"For you":L"Discover",p==P::Discover&&!page.local};
        if(accountHome)options[count++]={{A::LibrarySource,1},0,L"On this device",page.local,Tone::Surface,false,1.4f};
        for(size_t i=0;i<std::size(sections);++i)
            options[count++]={{A::Catalog,Id(sections[i])},0,titles[i],p==sections[i]};
        auto tabs=std::span{options}.first(count);
        if(canvas.bigSur){
            for(auto& tab:tabs)tab.caption=true;
            if(accountHome)tabs[1].compactName=L"Device";
            connected({x,y,std::min(w,count*106.f),36},tabs,false,w<510?13.f:14.f);
            y+=48;
        }else{
            connected({x,y,w,36},tabs,false,w<555?12.5f:13.5f);y+=45;
        }
    }
    // Device rankings and mixes have their own tab. The default signed-in
    // Home contains only the ordered shelves returned by YouTube Music.
    if(accountHome&&page.local){
        endScroll(localHome(x,y,w)+5);return;
    }
    if(!home)beginScroll(y);
    scope=7;
    if(artistDetail)y=artistPage(caption);
    if(p==P::Explore)y=discoveryLinks(x,y,w);
    auto visibleLine=[&](float top,float height){
        return top-scroll.get()+height>=scroller.y&&top-scroll.get()<scroller.b();
    };
    if(search&&!result.correctedQuery.empty()){
        auto correctionMotion=motion({x,y,w,41});
        auto prompt=(result.corrected?L"Showing results for ":L"Did you mean ")+result.correctedQuery+(result.corrected?L"":L"?");
        pill(A::MusicCorrection,{x,y,w,41},ic::search,prompt,theme.tint,theme.onTint);
        y+=51;
    }
    if(active()&&active()->music()&&!playbackProblem.empty()){
        if(visibleLine(y,72)){
            canvas.box({x,y,w,71},canvas.bigSur?9:20,theme.alt);
            canvas.text(playbackProblem,{x+17,y+6,w-168,58},14,theme.onAlt,580,Left,0,true);
            pill({A::MusicCopyLink,current},{x+w-140,y+15,126,41},ic::content_copy,L"Copy link",theme.surface,theme.ink,false,14);
        }
        y+=83;
    }
    if(detail&&!artistDetail){
        auto& source=page.query.source;
        auto description=source.title;
        if(p==P::Details)description=!result.subtitle.empty()?result.subtitle:source.artist;
        auto image=result.image.empty()?View(source.image):View(result.image);
        if(!description.empty()||!image.empty()||source.valid())
            y=detailHero(x,y,w,p==P::Details?caption:View(source.title),
                p==P::Details?View(description):View(source.artist),image);
    }
    if(page.addSong&&p==P::MyPlaylists){
        canvas.text(L"Choose a playlist you own",{x,y,w,33},16,theme.accent,650);y+=40;
    }
    if(p==P::Likes&&page.hasTracks){
        auto actionMotion=motion({x,y,w,41});
        connected({x,y,232,41},{{A::MusicPlay,ic::play_arrow,L"Play all",false,Tone::Filled,true},
                                  {A::MusicShuffle,ic::shuffle,L"Shuffle",false,Tone::Accent,true}});
        auto count=result.rows.size();
        auto label=std::format(L"{}{} {}",count,result.more.empty()&&!result.limited?L"":L"+",count==1?L"song":L"songs");
        canvas.text(label,{x+241,y,w-244,41},13.5f,theme.sub,550,Right);
        y+=54;
    }else if(detail&&!artistDetail&&(page.hasTracks||(result.editable&&account.canEdit()))){
        auto actionMotion=motion({x,y,w,41});
        if(page.hasTracks)connected({x,y,219,41},{{A::MusicPlay,ic::play_arrow,L"Play",false,Tone::Filled,true},
                                {A::MusicShuffle,ic::shuffle,L"Shuffle",false,Tone::Accent,true}});
        if(result.editable&&account.canEdit()){
            if(page.addSong)pill(A::MusicAdd,{x+w-166,y,166,41},ic::playlist_add,L"Add this song",theme.tint,theme.onTint);
            else pill(A::MusicRename,{x+w-134,y,134,41},ic::edit,L"Rename",theme.low,theme.ink);
        }
        y+=52;
    }else if(p==P::MyPlaylists&&account.canEdit()){
        auto createMotion=motion({x,y,w,41});
        pill(A::MusicPlaylist,{x,y,197,41},ic::add,L"Private playlist",theme.tint,theme.onTint);y+=54;
    }
    if(!result.notice.empty()){
        bool reconnect=accountHome&&!account.webSignedIn();
        canvas.text(result.notice,{x,y,w-(reconnect?120:0),44},14,theme.sub,540,Left,0,true);
        if(reconnect)pill(A::MusicWebSignIn,{x+w-108,y,108,42},ic::login,L"Sign in",theme.accent,theme.onAccent);
        y+=54;
    }
    if(page.replacing&&!page.error.empty()){
        canvas.text(page.error,{x+2,y,w-145,48},14,theme.sub,540,Left,0,true);
        pill(A::MusicRefresh,{x+w-132,y+3,132,42},ic::refresh,L"Try again",theme.tint,theme.onTint);
        y+=56;
    }
    beginResults();
    if(search){
        y=searchResults(x,y,w);
    }else if(!result.rows.empty()&&((p==P::MyPlaylists&&!page.addSong)||
             (p==P::Details&&page.query.source.kind==K::Category&&
              (page.query.source.id.starts_with(L"MPAD")||page.query.source.id.starts_with(L"FEmusic_new_releases_"))))){
        y=releaseGrid(x,y,w,0,result.rows.size());
    }else if((p==P::Moods||p==P::Releases)&&!result.rows.empty()){
        auto grid=[&](size_t start,size_t count){
            if(start>=result.rows.size()||!count)return;
            count=std::min(count,result.rows.size()-start);
            if(p==P::Moods)y=moodsGrid(x,y,w,start,count);
            else y=releaseGrid(x,y,w,start,count);
        };
        size_t next=0;
        for(size_t section=0;section<result.shelves.size();++section){
            auto& group=result.shelves[section];
            if(group.first>=result.rows.size()||!group.count||group.first<next)continue;
            if(group.first>next)grid(next,group.first-next);
            if(!group.title.empty()&&group.title!=caption){
                if(visibleLine(y,46)){
                    auto headerMotion=motion({x,y,w,41});
                    canvas.text(group.title,{x+2,y,w-(canvas.bigSur?55:96),41},21,theme.ink,715);
                    if(group.more.valid()){
                        if(canvas.bigSur)button({A::MusicShelf,section},
                        {x+w-45,y+2,42,36},ic::arrow_forward,L"Explore "+group.title,theme.low,theme.ink,19);
                        else pill({A::MusicShelf,section},{x+w-84,y+2,84,36},0,L"View all",theme.high,theme.ink,false,13);
                    }
                }
                y+=48;
            }
            grid(group.first,group.count);
            next=group.first+std::min(group.count,result.rows.size()-group.first);
            y+=12;
        }
        if(next<result.rows.size())grid(next,result.rows.size()-next);
    }else if((p==P::Discover||p==P::Explore)&&!result.shelves.empty()){
        for(size_t section=0;section<result.shelves.size();++section){
            const auto& group=result.shelves[section];
            if(group.first>=result.rows.size()||!group.count)continue;
            bool cards=guestHome||(accountHome&&(compactHome||group.trackList));
            y=cards&&!canvas.bigSur?homeSection(x,y,w,section):shelf(x,y,w,group.title,int(section));
        }
    }else{
        float top=y;
        auto begin=std::lower_bound(page.lines.begin(),page.lines.end(),scroll.get()+scroller.y-top-(artistDetail?CatalogPage::cardBand:68.f),
            [](const auto& line,float pos){return line.y<pos;});
        for(auto i=begin;i!=page.lines.end();++i){
            auto offset=top+i->y;
            if(offset-scroll.get()>scroller.b())break;
            if(i->cards){artistReleases(offset,int(i->index));continue;}
            auto rowMotion=motion({x,offset,w,i->header?41.f:63.f});
            if(i->header){
                auto& h=result.shelves[i->index];
                canvas.text(h.title,{x+2,offset,w-(canvas.bigSur?55:96),41},19,theme.ink,700);
                if(h.more.valid()){
                    if(canvas.bigSur)button({A::MusicShelf,i->index},{x+w-45,offset+2,42,36},ic::arrow_forward,L"Explore "+h.title,theme.low,theme.ink,19);
                    else pill({A::MusicShelf,i->index},{x+w-84,offset+2,84,36},0,L"View all",theme.high,theme.ink,false,13);
                }
                continue;
            }
            auto& e=result.rows[i->index];
            auto id=stableId((e.track()?L"ytm:":L"ytart:")+e.id);
            float rank=p==P::Trending?49.f:0.f;
            if(rank){
                auto after=std::upper_bound(result.shelves.begin(),result.shelves.end(),i->index,
                    [](size_t row,const auto& shelf){return row<shelf.first;});
                size_t place=i->index-(after==result.shelves.begin()?0:std::prev(after)->first);
                Rect badge{x,offset+11,41,41};
                if(place<3)canvas.form(badge,place==0?theme.alt:theme.tint,shape::Form::Cookie,1,-12.f+17.f*place);
                canvas.text(std::to_wstring(place+1),badge,15,place==0?theme.onAlt:place<3?theme.onTint:theme.sub,680,Mid);
            }
            Rect box{x+rank,offset,w-rank,65};
            const auto slot=int(i->index);
            bool selected=e.track()&&id==current;
            auto& n=node({A::MusicRow,id,slot},box,e.title+L" · "+Str(catalogKind(e.kind)),selected);
            LiftOrigin origin(*this,n);
            bool first=i==page.lines.begin()||std::prev(i)->header;
            bool last=std::next(i)==page.lines.end()||std::next(i)->header;
            auto sb=screen(box);
            auto outline=groups::clipEnds({first?22.f:6.f,last?22.f:6.f},sb.y,sb.b(),scroller.y,scroller.b(),22.f);
            if(e.kind==K::Channel){
                groups::Corners corners{{outline.leading,outline.leading},{outline.trailing,outline.trailing}};
                artistTile(n,box,e.title,e.subtitle.empty()?catalogKind(e.kind):View(e.subtitle),{id,e.image},false,corners);
                continue;
            }
            groupCell(box,outline,mix(theme.low.alpha(artistDetail?.12f:.65f),theme.tint,n.color.unit()),&n,theme.ink);
            Rect thumb{box.x+9,offset+9,44,44};
            const float reveal=artistDetail&&e.track()&&!reduce&&box.w>380?
                vinyl::revealRecord(canvas,n,thumb,theme.accent):0.f;
            n.artwork=screen(thumb).intersect(hitClip);
            if(!e.image.empty())albumCard(n,id,e.image,thumb,canvas.bigSur?6.f:11.f,0,true);
            else{canvas.box(thumb,canvas.bigSur?6:12,theme.tint);animatedIcon(n,e.track()?ic::music_note:ic::explore,thumb,22,theme.onTint);}
            float right=box.r()-10;
            if(e.track()){
                bool removable=result.editable&&account.canEdit()&&!e.item.empty();
                if(removable){
                    right-=40;button({A::MusicRemove,id,slot},{right,offset+12,40,39},ic::playlist_remove,L"Remove from online playlist",{},theme.red,20);
                }
                right-=84;
                connected({right,offset+12,84,39},{
                    {{A::MusicCopyLink,0,slot},ic::content_copy,L"Copy link",false,Tone::Row},
                    {{A::MusicMore,id,slot},ic::more_vert,L"Song options",false,Tone::Row}
                });
                if(e.seconds&&w>430){
                    right-=61;
                    canvas.text(timeText(e.seconds),{right,offset,51,63},13,theme.sub,550,Right);
                }
            }else{
                right-=42;animatedIcon(n,ic::chevron_right,{right,offset,42,63},22,theme.sub);
            }
            titleLine(n,e.title,{box.x+66+reveal,offset+8,right-box.x-75-reveal,24},15.5f,selected?theme.onTint:theme.ink,660);
            Str sub(catalogKind(e.kind));
            if(!e.artist.empty()&&e.artist!=e.title)sub+=L"  ·  "+e.artist;
            else if(!e.subtitle.empty()&&!e.subtitle.starts_with(sub))sub+=L"  ·  "+e.subtitle;
            if(!e.album.empty()&&e.album!=e.title&&p!=P::Details)sub+=L"  ·  "+e.album;
            canvas.text(sub,{box.x+66+reveal,offset+33,right-box.x-75-reveal,21},13.5f,theme.sub,500);
        }
        y=top+page.height;
    }
    if(page.busy&&!page.replacing){
        y=loadingResults(x,y,w);
    }else if(!page.error.empty()&&!page.replacing){
        canvas.text(page.error,{x+4,y,w-8,55},15,theme.sub,550,Left,0,true);y+=64;
        pill(result.rows.empty()?A::MusicRefresh:A::MusicContinue,{x,y,142,42},ic::refresh,L"Try again",theme.tint,theme.onTint);
        if(accountHome&&lower(page.error).contains(L"sign in"))
            pill(A::MusicWebSignIn,{x+152,y,156,42},ic::login,L"Sign in again",theme.accent,theme.onAccent);
        y+=52;
    }else if(result.rows.empty()){
        auto emptyText=accountHome?L"YouTube Music has no recommendations for this account yet.":
            p==P::Likes?L"No liked songs on YouTube Music yet.":
            p==P::MyPlaylists?L"No playlists on YouTube Music yet.":
            roomSearch()&&page.query.text.empty()?L"Search for a song, paste a YouTube Music link or choose Library.":
            search?L"No music matches. Try another search.":L"No music available on this page.";
        canvas.text(emptyText,{x+2,y,w,48},15,theme.sub,530,Left,0,true);
        y+=54;
    }
    endResults();
    if(!previewScope&&!pullRefresh.active()&&!page.busy&&page.error.empty()&&!result.more.empty()&&!expanded&&!modal&&!shade.active&&!pages.active()&&
       loading.progress>=1&&y-scroll.get()<=scroller.b()+std::min(320.f,scroller.h*.52f))loadMusic(true);
    endScroll(y+5);
}

}
