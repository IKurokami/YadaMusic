#include "ui/app.h"
#include "ui/record_row.h"
#include "plugins/views.h"

namespace pm::spotifyui {
std::shared_ptr<yt::Result> mergeHomeResult(const std::shared_ptr<yt::Result>& base,
                                            const ::yada::spotify::SpotifyHome& spHome,
                                            std::vector<size_t>& outOrder);
void clearMergedHome();
int searchSource();
void clearMergedSearch();
std::shared_ptr<yt::Result> mergeSearchResults(const std::shared_ptr<yt::Result>& ytmBase,
                                               const ::yada::spotify::SpotifySearchResults& sp,
                                               yt::Filter filter,
                                               View queryText);
int feedFirst(int domain);
int feedInserting(int domain);
float feedInsertProgress(int domain, double dt, bool reduce, bool& outAnimating);
bool feedBannerVisible(int domain, double timeNow, float& outAlpha);
int homeShelfSource(size_t index);
void ensureArtistBlend(std::shared_ptr<Client> cli, const std::string& key,
                       const std::string& artistName,
                       std::function<void(std::function<void()>)> spawnWorker,
                       std::function<void(std::function<void()>)> postUi,
                       std::stop_token token,
                       bool force = false);
void artistBlendStatus(const std::string& key, double dt, bool reduce, bool& outBusy, bool& outLoaded,
                       float& outInsertT, float& outBannerAlpha, bool& outAnim, std::string& outError);
std::shared_ptr<yt::Result> mergeArtistResult(const std::shared_ptr<yt::Result>& ytmBase,
                                              const std::string& key,
                                              size_t& outFirstSpShelf,
                                              Str& outSpotifyMeta);
bool sourceFlag(int idx);
void setActiveSpotifyResult(const std::shared_ptr<yt::Result>& res);
std::shared_ptr<yt::Result> makeChartsResult(const ::yada::spotify::SpotifyTopContent& top, bool artists);
std::shared_ptr<yt::Result> makeReleasesResult(const std::vector<::yada::spotify::SpotifyNewsItem>& news);
std::shared_ptr<yt::Result> makeGenresResult(const std::vector<::yada::spotify::SpotifyCategory>& genres);
}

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
    bool artistDetail=p==P::Details&&page.query.source.kind==K::Channel&&!page.query.source.id.starts_with(L"sp:");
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
    if(spotifyActive()&&((dest.page==Page::Liked&&spotify.likedMode)||(dest.page==Page::Playlists&&spotify.playlistsMode))){
        beginScroll(y);
        if(dest.page==Page::Liked)spotifyInlineLiked(x,y,w);
        else spotifyInlinePlaylists(x,y,w);
        endScroll(y+10);return;
    }
    if(spotifyActive()&&search&&spotify.searchMode){
        beginScroll(y);
        spotifyInlineSearch(x,y,w);
        endScroll(y+10);return;
    }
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
    // For you blends YouTube Music and Spotify recommendations smoothly.
    if(accountHome&&page.local){
        endScroll(localHome(x,y,w)+5);return;
    }
    const bool blendSpotify=(home&&p==P::Discover&&!page.local&&spotifyActive())||
                            (p==P::Explore&&!page.local&&spotifyActive());
    const bool spReady=blendSpotify&&spotifySignedIn();
    if(spReady&&!spotify.homeLoaded&&!spotify.homeBusy&&spotify.homeError.empty())
        spotifyFetchHome();
    // Record status separately from the layout cursor. Keep existing rows,
    // hit targets and the scroll range independent of either network clock.
    if(spReady&&spotify.homeBusy)
        providerNotice.wait(catalog::Source::Spotify,L"Loading Spotify picks…");
    auto drawSpotifyFooter=[&](){
        if(!blendSpotify)return;
        const bool mat=!canvas.bigSur;
        if(!spReady){
            Rect noteBar{x,y+6,w,mat?54.f:48.f};
            canvas.box(noteBar,mat?20.f:sur::tileRadius(noteBar),theme.low);
            canvas.text(L"Connect Spotify to include its picks in For you.",
                        {noteBar.x+16,noteBar.y,std::max(80.f,noteBar.w-146),noteBar.h},13.f,theme.sub,520);
            pill({A::Spotify,Id(spotifyui::Op::OpenHub),int(spotifyui::HubTab::Account)},
                 {noteBar.r()-116,noteBar.cy()-(mat?17.f:15.f),104,mat?34.f:30.f},ic::login,L"Sign in",theme.accent,theme.onAccent,true,12.5f);
            y=noteBar.b()+12;
        }else if(!spotify.homeError.empty()&&spotify.home.shelves.empty()){
            Rect noteBar{x,y+6,w,mat?52.f:46.f};
            canvas.box(noteBar,mat?18.f:sur::tileRadius(noteBar),theme.low);
            canvas.text(wide("Spotify: "+spotify.homeError),{noteBar.x+14,noteBar.y,std::max(80.f,noteBar.w-116),noteBar.h},12.5f,theme.sub,520);
            pill({A::Spotify,Id(spotifyui::Op::RefreshTab)},
                 {noteBar.r()-96,noteBar.cy()-15,84,30},ic::refresh,L"Retry",theme.tint,theme.onTint,false,12.5f);
            y=noteBar.b()+12;
        }
    };
    auto drawUnifiedShelves=[&](bool includeYtm){
        bool insertAnimActive=false;
        const float baseInsertT=blendSpotify?spotifyui::feedInsertProgress(0,dt,reduce,insertAnimActive):1.f;
        const int insertingSrc=blendSpotify?spotifyui::feedInserting(0):0;
        moving|=insertAnimActive;
        if(blendSpotify&&spReady&&!reduce&&!providerNotice.pending&&insertingSrc){
            float alpha=0;
            if(spotifyui::feedBannerVisible(0,clock,alpha)){
                providerNotice.arrival(insertingSrc==2?catalog::Source::Spotify:catalog::Source::YouTube,
                    insertingSrc==2?L"Spotify picks added":L"YouTube Music picks added",baseInsertT,alpha);
                moving=true;
            }
        }
        std::vector<size_t> order;
        auto saved=page.result;
        std::shared_ptr<yt::Result> renderRes=saved;
        if(blendSpotify&&spReady&&!spotify.home.shelves.empty()){
            auto base=includeYtm?saved:std::make_shared<yt::Result>();
            renderRes=spotifyui::mergeHomeResult(base,spotify.home,order);
            if(page.shelves.size()<renderRes->shelves.size())page.shelves.resize(renderRes->shelves.size());
            page.result=renderRes;
        }else{
            if(blendSpotify)spotifyui::clearMergedHome();
            if(includeYtm){
                order.reserve(saved->shelves.size());
                for(size_t s=0;s<saved->shelves.size();++s)order.push_back(s);
            }
        }
        struct Restore {std::shared_ptr<yt::Result>& slot;std::shared_ptr<yt::Result> prev;~Restore(){slot=std::move(prev);}} restore{page.result,saved};
        size_t pos=0;
        size_t insertOrdinal=0;
        for(size_t section:order){
            const auto& group=renderRes->shelves[section];
            if(group.first>=renderRes->rows.size()||!group.count)continue;
            const size_t avail=std::min(group.count,renderRes->rows.size()-group.first);
            int videos=0,lists=0,artists=0,albums=0;
            for(size_t k=0;k<avail;++k){
                auto kind=renderRes->rows[group.first+k].kind;
                videos+=kind==K::Video;artists+=kind==K::Channel;
                lists+=kind==K::Playlist||kind==K::Radio;albums+=kind==K::Album;
            }
            const bool singleRowCards=artists*2>=int(avail)||albums*2>=int(avail)||lists*2>=int(avail);
            const bool editorialBento=pos>0&&avail>=4&&(videos*2>=int(avail)||(!singleRowCards&&(pos%2==1||group.trackList)));
            const bool cards=compactHome||(accountHome&&group.trackList)||editorialBento;
            const int shelfSrc=blendSpotify?spotifyui::homeShelfSource(section):1;
            const bool animateIn=!reduce&&insertingSrc!=0&&baseInsertT<.999f&&(shelfSrc==insertingSrc||shelfSrc==3);
            if(animateIn){
                const float stagger=std::clamp(float(insertOrdinal)*0.075f,0.f,0.38f);
                const float raw=std::clamp((baseInsertT-stagger)/std::max(0.1f,1.f-stagger),0.f,1.f);
                const float e=raw*raw*(3.f-2.f*raw);
                const float dy=(1.f-e)*14.f;
                const float sc=0.97f+0.03f*e;
                const float cx=x+w*.5f;
                const float cy=y+130.f;
                ItemScope shift(*this,pose.then({cx*(1.f-sc),cy*(1.f-sc)+dy,sc}));
                Rect clipBox{x-8,y-8,w+16,420.f};
                canvas.mask(clipBox,0,e);
                y=cards&&!canvas.bigSur?homeSection(x,y,w,section):shelf(x,y,w,group.title,int(section));
                canvas.unmask();
                ++insertOrdinal;
            }else{
                y=cards&&!canvas.bigSur?homeSection(x,y,w,section):shelf(x,y,w,group.title,int(section));
            }
            ++pos;
        }
    };
    if(!home)beginScroll(y);
    // Native Spotify integration inside Explore's existing Charts (Top Tracks / Top Artists),
    // Releases (What's New) and Moods (Browse Genres) pages — reusing YadaMusic's exact grids & rows.
    const bool hasExploreSource=spotifyActive()&&(p==P::Trending||p==P::Releases||p==P::Moods);
    const int exploreSrcIdx=p==P::Trending?0:p==P::Releases?1:2;
    const bool exploreSpotify=hasExploreSource&&spotifyui::sourceFlag(exploreSrcIdx);
    if(page.busy&&!exploreSpotify){
        if(page.query.source.id.starts_with(L"sp:"))
            providerNotice.wait(catalog::Source::Spotify,L"Loading Spotify…");
        else providerNotice.wait(catalog::Source::YouTube,search?L"Searching YouTube Music…":L"Loading YouTube Music…");
    }
    if(hasExploreSource){
        connected({x,y,std::min(w,312.f),canvas.bigSur?36.f:40.f},{
            {{A::Spotify,Id(100+exploreSrcIdx),0},ic::play_circle,L"YouTube Music",!exploreSpotify,Tone::Surface,true},
            {{A::Spotify,Id(100+exploreSrcIdx),1},plugins::views::spotifySymbol,L"Spotify",exploreSpotify,Tone::Surface,true}
        },false,w<360?12.5f:13.5f);
        if(exploreSpotify)button({A::Spotify,Id(spotifyui::Op::RefreshTab)},
            {x+w-36,y+(canvas.bigSur?0.f:2.f),36,36},ic::refresh,L"Refresh",theme.low,theme.ink,18);
        y+=canvas.bigSur?48.f:52.f;
    }
    if(exploreSpotify){
        scope=7;
        beginResults();
        auto spSignPrompt=[&](View reason){
            const bool mat=!canvas.bigSur;
            Rect bar{x,y+4,w,mat?58.f:52.f};
            canvas.box(bar,mat?20.f:sur::tileRadius(bar),theme.low);
            canvas.text(reason,{bar.x+16,bar.y,std::max(80.f,bar.w-146),bar.h},13.5f,theme.sub,520,Left,0,true);
            pill({A::Spotify,Id(spotifyui::Op::OpenHub),int(spotifyui::HubTab::Account)},
                 {bar.r()-118,bar.cy()-16,106,32},ic::login,L"Sign in",theme.accent,theme.onAccent,true,13.f);
            y=bar.b()+12;
        };
        if(!spotifySignedIn()){
            spSignPrompt(p==P::Trending?L"Connect Spotify to view your top tracks and artists.":
                         p==P::Releases?L"Connect Spotify to see new releases from artists you follow.":
                         L"Connect Spotify to browse Spotify genres.");
            endResults();endScroll(y+5);return;
        }
        bool loadingSp=false;
        std::string spErr;
        std::shared_ptr<yt::Result> spRes;
        bool useArtistsGrid=false;
        if(p==P::Trending){
            const bool showArtists=spotifyui::sourceFlag(4);
            const float kindW=std::min(w,236.f);
            const float rangeW=std::min(w,312.f);
            const bool stackBar=w<kindW+rangeW+14.f;
            connected({x,y,kindW,36},{
                {{A::Spotify,Id(104),0},0,L"Top Tracks",!showArtists,Tone::Surface,true},
                {{A::Spotify,Id(104),1},0,L"Top Artists",showArtists,Tone::Surface,true}
            },false,13);
            const float rx=stackBar?x:x+kindW+12;
            const float ry=stackBar?y+44:y;
            connected({rx,ry,rangeW,36},{
                {{A::Spotify,Id(spotifyui::Op::SetTimeRange),0},0,L"4 weeks",spotify.timeRange==::yada::spotify::TimeRange::ShortTerm,Tone::Surface,true},
                {{A::Spotify,Id(spotifyui::Op::SetTimeRange),1},0,L"6 months",spotify.timeRange==::yada::spotify::TimeRange::MediumTerm,Tone::Surface,true},
                {{A::Spotify,Id(spotifyui::Op::SetTimeRange),2},0,L"All time",spotify.timeRange==::yada::spotify::TimeRange::LongTerm,Tone::Surface,true}
            },false,13);
            y=(stackBar?ry:y)+48;
            if(!spotify.topLoaded&&!spotify.topBusy)spotifyFetchTop();
            if(spotify.topBusy)providerNotice.wait(catalog::Source::Spotify,L"Loading Spotify…");
            loadingSp=spotify.topBusy&&spotify.top.tracks.empty()&&spotify.top.artists.empty();
            spErr=spotify.topError;
            useArtistsGrid=showArtists;
            spRes=spotifyui::makeChartsResult(spotify.top,showArtists);
        }else if(p==P::Releases){
            connected({x,y,std::min(w,288.f),36},{
                {{A::Spotify,Id(spotifyui::Op::SetNewsKind),0},0,L"All",spotify.newsKind==::yada::spotify::NewsKind::All,Tone::Surface,true},
                {{A::Spotify,Id(spotifyui::Op::SetNewsKind),1},0,L"Music",spotify.newsKind==::yada::spotify::NewsKind::Music,Tone::Surface,true},
                {{A::Spotify,Id(spotifyui::Op::SetNewsKind),2},0,L"Episodes",spotify.newsKind==::yada::spotify::NewsKind::Episodes,Tone::Surface,true}
            },false,13);
            y+=48;
            if(!spotify.newsLoaded&&!spotify.newsBusy)spotifyFetchNews();
            if(spotify.newsBusy)providerNotice.wait(catalog::Source::Spotify,L"Loading Spotify…");
            loadingSp=spotify.newsBusy&&spotify.news.empty();
            spErr=spotify.newsError;
            spRes=spotifyui::makeReleasesResult(spotify.news);
        }else{
            if(!spotify.genresLoaded&&!spotify.genresBusy)spotifyFetchGenres();
            if(spotify.genresBusy)providerNotice.wait(catalog::Source::Spotify,L"Loading Spotify…");
            loadingSp=spotify.genresBusy&&spotify.genres.empty();
            spErr=spotify.genresError;
            spRes=spotifyui::makeGenresResult(spotify.genres);
        }
        if(loadingSp){
            endResults();endScroll(y+5);return;
        }
        if(!spErr.empty()&&spRes->rows.empty()){
            canvas.text(wide(spErr),{x+2,y,w-145,48},14,theme.sub,540,Left,0,true);
            pill({A::Spotify,Id(spotifyui::Op::RefreshTab)},{x+w-132,y+3,132,42},ic::refresh,L"Try again",theme.tint,theme.onTint);
            endResults();endScroll(y+56);return;
        }
        if(spRes->rows.empty()){
            canvas.text(L"No Spotify items available here yet.",{x+2,y,w-4,40},14.5f,theme.sub,520);
            endResults();endScroll(y+48);return;
        }
        auto spPage=std::make_shared<CatalogPage>();
        spPage->query.page=p;
        spPage->result=spRes;
        spPage->received=true;
        spPage->index();
        struct RestorePage {std::shared_ptr<CatalogPage>& slot;std::shared_ptr<CatalogPage> prev;~RestorePage(){slot=std::move(prev);}} restorePage{dest.music,dest.music};
        dest.music=spPage;
        spotifyui::setActiveSpotifyResult(spRes);
        if(p==P::Moods){
            y=moodsGrid(x,y,w,0,spRes->rows.size());
        }else if(p==P::Releases||useArtistsGrid){
            y=releaseGrid(x,y,w,0,spRes->rows.size());
        }else{
            float top=y;
            auto begin=std::lower_bound(spPage->lines.begin(),spPage->lines.end(),scroll.get()+scroller.y-top-68.f,
                [](const auto& line,float pos){return line.y<pos;});
            for(auto i=begin;i!=spPage->lines.end();++i){
                auto offset=top+i->y;
                if(offset-scroll.get()>scroller.b())break;
                auto rowMotion=motion({x,offset,w,63.f});
                auto& e=spRes->rows[i->index];
                auto id=stableId((e.track()?L"ytm:":L"ytart:")+e.id);
                size_t place=i->index;
                Rect badge{x,offset+11,41,41};
                if(place<3)canvas.form(badge,place==0?theme.alt:theme.tint,shape::Form::Cookie,1,-12.f+17.f*place);
                canvas.text(std::to_wstring(place+1),badge,15,place==0?theme.onAlt:place<3?theme.onTint:theme.sub,680,Mid);
                Rect box{x+49.f,offset,w-49.f,65};
                const auto slot=int(i->index);
                auto& n=node({A::MusicRow,id,slot},box,e.title+L" · "+Str(catalogKind(e.kind)),false);
                LiftOrigin origin(*this,n);
                bool first=i==spPage->lines.begin(),last=std::next(i)==spPage->lines.end();
                auto sb=screen(box);
                auto outline=groups::clipEnds({first?22.f:6.f,last?22.f:6.f},sb.y,sb.b(),scroller.y,scroller.b(),22.f);
                groupCell(box,outline,mix(theme.low.alpha(.65f),theme.tint,n.color.unit()),&n,theme.ink);
                Rect thumb{box.x+9,offset+9,44,44};
                n.artwork=screen(thumb).intersect(hitClip);
                if(!e.image.empty())albumCard(n,id,e.image,thumb,canvas.bigSur?6.f:11.f,0,true);
                else{canvas.box(thumb,canvas.bigSur?6:12,theme.tint);animatedIcon(n,ic::music_note,thumb,22,theme.onTint);}
                float right=box.r()-10;
                right-=84;
                connected({right,offset+12,84,39},{
                    {{A::MusicCopyLink,0,slot},ic::content_copy,L"Copy link",false,Tone::Row},
                    {{A::MusicMore,id,slot},ic::more_vert,L"Song options",false,Tone::Row}
                });
                if(e.seconds&&w>430){
                    right-=61;
                    canvas.text(timeText(e.seconds),{right,offset,51,63},13,theme.sub,550,Right);
                }
                titleLine(n,e.title,{box.x+66,offset+8,right-box.x-75,24},15.5f,theme.ink,660,canvas.typography.song);
                Str sub(catalogKind(e.kind));
                if(!e.artist.empty()&&e.artist!=e.title)sub+=L"  ·  "+e.artist;
                if(!e.album.empty()&&e.album!=e.title)sub+=L"  ·  "+e.album;
                canvas.text(sub,{box.x+66,offset+33,right-box.x-75,21},13.5f,theme.sub,500);
            }
            y=top+spPage->height;
        }
        endResults();
        endScroll(y+5);
        return;
    }
    scope=7;
    if(artistDetail)y=artistPage(caption);
    const bool blendArtist=artistDetail&&spotifyActive()&&spotifySignedIn()&&!caption.empty();
    std::string spArtistKey;
    std::shared_ptr<yt::Result> spArtistMerged;
    size_t spArtistFirstShelf=result.shelves.size();
    float spArtistInsertT=1.f;
    Str spMeta;
    if(blendArtist){
        spArtistKey=utf8(page.query.source.id.starts_with(L"sp:")?page.query.source.id.substr(3):page.query.source.id);
        if(spArtistKey.empty())spArtistKey=utf8(caption);
        spotifyui::ensureArtistBlend(spotify.client,
            spArtistKey,utf8(caption),
            [this](std::function<void()> fn){radioWorker.enqueueInteractive(std::move(fn),true);},
            [this](std::function<void()> fn){post([this,fn=std::move(fn)]()mutable{if(!closing){fn();request();}});},
            operations.get_token());
        bool arBusy=false,arLoaded=false,arAnim=false;
        float arBanner=0.f;
        std::string arErr;
        spotifyui::artistBlendStatus(spArtistKey,dt,reduce,arBusy,arLoaded,spArtistInsertT,arBanner,arAnim,arErr);
        moving|=arAnim;
        if(arLoaded)spArtistMerged=spotifyui::mergeArtistResult(page.result,spArtistKey,spArtistFirstShelf,spMeta);
        if(arBusy)providerNotice.wait(catalog::Source::Spotify,L"Checking Spotify for releases…");
        else if(spArtistMerged&&!reduce)providerNotice.arrival(catalog::Source::Spotify,
            L"Spotify releases added",spArtistInsertT,arBanner);
    }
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
        if(page.query.source.id.starts_with(L"sp:")&&w>430){
            float rx=x+w;
            rx-=102;pill({A::MusicCopyLink,0,-1},{rx,y,102,41},ic::open_in_new,L"Link",theme.low,theme.ink,false,13);
            rx-=110;pill({A::Spotify,Id(111)},{rx,y,102,41},ic::radio,L"Radio",theme.low,theme.ink,false,13);
            rx-=102;pill({A::Spotify,Id(110),1},{rx,y,94,41},ic::favorite,L"Save",theme.tint,theme.onTint,false,13);
        }else if(result.editable&&account.canEdit()){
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
    bool renderedPartial=false;
    if(search){
        const bool combineSpotify=spotifyActive()&&!page.local&&spotifyui::searchSource()==0;
        if(combineSpotify&&spotifySignedIn()&&!page.query.text.empty()){
            auto qUtf=utf8(page.query.text);
            if(!spotify.searchBusy&&(!spotify.searchLoaded||spotify.lastSearchQuery!=qUtf||spotify.search.tab!=::yada::spotify::SearchTab::All)){
                spotifyFetchSearch(qUtf);
            }
        }
        if(combineSpotify){
            bool searchAnim=false;
            const float spInsertT=spotifyui::feedInsertProgress(1,dt,reduce,searchAnim);
            const int spInserting=spotifyui::feedInserting(1);
            moving|=searchAnim;
            const bool hasSp=spotifySignedIn()&&spotify.searchLoaded&&
                spotify.lastSearchQuery==utf8(page.query.text)&&
                (!spotify.search.topResults.empty()||!spotify.search.tracks.empty()||
                 !spotify.search.albums.empty()||!spotify.search.artists.empty()||!spotify.search.playlists.empty());
            const bool hasYtm=!result.rows.empty();
            float banAlpha=0.f;
            if(!spotifySignedIn()){
                const bool mat=!canvas.bigSur;
                Rect noteBar{x,y,w,mat?42.f:38.f};
                canvas.box(noteBar,mat?16.f:sur::tileRadius(noteBar),theme.low);
                canvas.text(L"Sign in to Spotify to blend both catalogs in search.",
                            {noteBar.x+14,noteBar.y,std::max(80.f,noteBar.w-124),noteBar.h},12.5f,theme.sub,520);
                pill({A::Spotify,Id(spotifyui::Op::OpenHub),int(spotifyui::HubTab::Account)},
                     {noteBar.r()-102,noteBar.cy()-14,92,28},ic::login,L"Sign in",theme.accent,theme.onAccent,true,12.f);
                y=noteBar.b()+12;
            }else if(spotify.searchBusy){
                providerNotice.wait(catalog::Source::Spotify,L"Searching Spotify…");
            }else if(!reduce&&!providerNotice.pending&&spInserting&&spotifyui::feedBannerVisible(1,clock,banAlpha)){
                providerNotice.arrival(spInserting==2?catalog::Source::Spotify:catalog::Source::YouTube,
                    spInserting==2?L"Spotify results added":L"YouTube Music results added",spInsertT,banAlpha);
                moving=true;
            }else if(!spotify.searchError.empty()){
                canvas.text(wide("Spotify: "+spotify.searchError),{x+2,y,w-96,26},12.5f,theme.sub,520);
                pill({A::Spotify,Id(spotifyui::Op::RefreshTab)},{x+w-82,y-2,82,28},ic::refresh,L"Retry",theme.tint,theme.onTint,false,12.f);
                y+=34;
            }
            if(hasSp){
                auto merged=spotifyui::mergeSearchResults(page.result,spotify.search,page.query.filter,page.query.text);
                if(!merged->rows.empty()){
                    auto spPage=std::make_shared<CatalogPage>();
                    spPage->query=page.query;
                    spPage->result=merged;
                    spPage->received=true;
                    spPage->disclosures=page.disclosures;
                    spPage->index();
                    struct RestorePage {std::shared_ptr<CatalogPage>& slot;std::shared_ptr<CatalogPage> prev;~RestorePage(){slot=std::move(prev);}} restorePage{dest.music,dest.music};
                    dest.music=spPage;
                    y=searchResults(x,y,w);
                    page.disclosures=spPage->disclosures;
                    renderedPartial=!hasYtm;
                    endResults();
                    if(!hasYtm&&!page.error.empty()){
                        canvas.text(wide("YouTube Music: ")+page.error,{x+2,y+4,w-116,32},12.5f,theme.sub,520);
                        pill(A::MusicRefresh,{x+w-98,y+2,98,30},ic::refresh,L"Retry",theme.tint,theme.onTint,false,12.f);
                        y+=38;
                    }
                    endScroll(y+5);
                    return;
                }
            }else spotifyui::clearMergedSearch();
        }else spotifyui::clearMergedSearch();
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
    }else if((p==P::Discover||p==P::Explore)&&(!result.shelves.empty()||(blendSpotify&&spReady&&!spotify.home.shelves.empty()))){
        const bool hasYtm=!result.shelves.empty();
        renderedPartial=!hasYtm;
        drawUnifiedShelves(hasYtm);
        drawSpotifyFooter();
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
            titleLine(n,e.title,{box.x+66+reveal,offset+8,right-box.x-75-reveal,24},15.5f,selected?theme.onTint:theme.ink,660,canvas.typography.song);
            Str sub(catalogKind(e.kind));
            if(!e.artist.empty()&&e.artist!=e.title)sub+=L"  ·  "+e.artist;
            else if(!e.subtitle.empty()&&!e.subtitle.starts_with(sub))sub+=L"  ·  "+e.subtitle;
            if(!e.album.empty()&&e.album!=e.title&&p!=P::Details)sub+=L"  ·  "+e.album;
            canvas.text(sub,{box.x+66+reveal,offset+33,right-box.x-75-reveal,21},13.5f,theme.sub,500);
        }
        y=top+page.height;
    }
    if(spArtistMerged&&spArtistFirstShelf<spArtistMerged->shelves.size()){
        auto savedRes=page.result;
        auto savedCount=page.shelves.size();
        if(page.shelves.size()<spArtistMerged->shelves.size())page.shelves.resize(spArtistMerged->shelves.size());
        page.result=spArtistMerged;
        struct RestoreArtist {std::shared_ptr<yt::Result>& slot;std::shared_ptr<yt::Result> prev;~RestoreArtist(){slot=std::move(prev);}} restoreArtist{page.result,savedRes};
        const float e=reduce?1.f:(spArtistInsertT*spArtistInsertT*(3.f-2.f*spArtistInsertT));
        const float dy=(1.f-e)*14.f;
        const float sc=0.97f+0.03f*e;
        for(size_t si=spArtistFirstShelf;si<spArtistMerged->shelves.size();++si){
            const auto& group=spArtistMerged->shelves[si];
            if(!group.count||group.first>=spArtistMerged->rows.size())continue;
            y+=10;
            const bool anim=!reduce&&e<.999f;
            float cx=x+w*.5f,cy=y+90.f;
            std::optional<ItemScope> scopeGuard;
            if(anim){
                scopeGuard.emplace(*this,pose.then({cx*(1.f-sc),cy*(1.f-sc)+dy,sc}));
                canvas.mask({x-8,y-8,w+16,group.trackList?group.count*68.f+64.f:280.f},0,e);
            }
            if(!group.trackList){
                y=artistReleases(y,int(si));
            }else{
                canvas.text(group.title,{x+2,y,w-4,41},19,theme.ink,700);
                y+=44;
                for(size_t k=0;k<group.count;++k){
                    const size_t idx=group.first+k;
                    const auto& row=spArtistMerged->rows[idx];
                    Rect box{x,y,w,65};
                    if(screen(box).b()>=scroller.y&&screen(box).y<=scroller.b()){
                        auto id=stableId(L"ytart:"+row.id);
                        auto& n=node({A::MusicRow,id,int(idx)},box,row.title+L" · Spotify",false);
                        LiftOrigin origin(*this,n);
                        auto sb=screen(box);
                        auto outline=groups::clipEnds({k==0?22.f:6.f,k+1==group.count?22.f:6.f},sb.y,sb.b(),scroller.y,scroller.b(),22.f);
                        groupCell(box,outline,mix(theme.low.alpha(.14f),theme.tint,n.color.unit()),&n,theme.ink);
                        Rect thumb{box.x+9,y+9,44,44};
                        n.artwork=screen(thumb).intersect(hitClip);
                        if(!row.image.empty())albumCard(n,id,row.image,thumb,canvas.bigSur?6.f:11.f,0,true);
                        else{canvas.box(thumb,canvas.bigSur?6:12,theme.tint);animatedIcon(n,ic::music_note,thumb,22,theme.onTint);}
                        float right=box.r()-10;
                        right-=84;
                        connected({right,y+12,84,39},{
                            {{A::MusicCopyLink,0,int(idx)},ic::content_copy,L"Copy link",false,Tone::Row},
                            {{A::MusicMore,id,int(idx)},ic::more_vert,L"Song options",false,Tone::Row}
                        });
                        if(row.seconds&&w>430){right-=61;canvas.text(timeText(row.seconds),{right,y,51,63},13,theme.sub,550,Right);}
                        right-=24;
                        canvas.circle(right+9,y+32.5f,9,theme.accent.alpha(.16f));
                        canvas.icon(plugins::views::spotifySymbol,{right,y+23.5f,18,18},12.f,theme.accent,true);
                        right-=4;
                        titleLine(n,row.title,{box.x+66,y+8,std::max(10.f,right-box.x-75),24},15.5f,theme.ink,660,canvas.typography.song);
                        Str sub=L"Song";
                        if(!row.artist.empty()&&row.artist!=row.title)sub+=L"  ·  "+row.artist;
                        if(!row.album.empty()&&row.album!=row.title)sub+=L"  ·  "+row.album;
                        canvas.text(sub,{box.x+66,y+33,std::max(10.f,right-box.x-75),21},13.5f,theme.sub,500);
                    }
                    y+=68;
                }
            }
            if(anim)canvas.unmask();
        }
        (void)savedCount;
    }
    if(!spMeta.empty()){
        // Supplementary artist data belongs below the list, never above live rows.
        canvas.text(spMeta,{x+2,y,w-4,24},13.f,theme.sub,520);
        y+=28;
    }
    if(page.busy&&!page.replacing&&!renderedPartial){
        // Cold placeholders paint only into empty space. Speculative rows
        // must not extend the scrollbar or displace existing results.
        if(result.rows.empty())loadingResults(x,y,w);
    }else if(!page.error.empty()&&!page.replacing){
        if(renderedPartial){
            canvas.text(wide("YouTube Music: ")+page.error,{x+2,y+6,w-116,32},12.5f,theme.sub,520);
            pill(A::MusicRefresh,{x+w-98,y+4,98,30},ic::refresh,L"Retry",theme.tint,theme.onTint,false,12.f);
            y+=40;
        }else{
            canvas.text(page.error,{x+4,y,w-8,55},15,theme.sub,550,Left,0,true);y+=64;
            pill(result.rows.empty()?A::MusicRefresh:A::MusicContinue,{x,y,142,42},ic::refresh,L"Try again",theme.tint,theme.onTint);
            if(accountHome&&lower(page.error).contains(L"sign in"))
                pill(A::MusicWebSignIn,{x+152,y,156,42},ic::login,L"Sign in again",theme.accent,theme.onAccent);
            y+=52;
        }
    }else if(result.rows.empty()&&!renderedPartial&&!providerNotice.pending){
        if(blendSpotify&&!spotify.home.shelves.empty()){
            drawUnifiedShelves(false);
        }else{
            auto emptyText=accountHome?L"YouTube Music has no recommendations for this account yet.":
                p==P::Likes?L"No liked songs on YouTube Music yet.":
                p==P::MyPlaylists?L"No playlists on YouTube Music yet.":
                roomSearch()&&page.query.text.empty()?L"Search for a song, paste a YouTube Music link or choose Library.":
                search?L"No music matches. Try another search.":L"No music available on this page.";
            canvas.text(emptyText,{x+2,y,w,48},15,theme.sub,530,Left,0,true);
            y+=54;
        }
        drawSpotifyFooter();
    }
    endResults();
    if(!previewScope&&!pullRefresh.active()&&!page.busy&&page.error.empty()&&!result.more.empty()&&!expanded&&!modal&&!shade.active&&!pages.active()&&
       loading.progress>=1&&y-scroll.get()<=scroller.b()+std::min(320.f,scroller.h*.52f))loadMusic(true);
    endScroll(y+5);
}

}
