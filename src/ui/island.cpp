#include "ui/app.h"
#include "plugins/views.h"
#include "ui/glass_ink.h"
#include "models/room_picker.h"
#include <numbers>
namespace pm {
namespace {
constexpr UINT announcementTimer=13;
constexpr double leadTime=8;
constexpr float rowHeight=58;
using Shortcut=Island::Suggestion::Shortcut;
float saturate(float x){return std::clamp(x,0.f,1.f);}
}
void App::islandPointer(float x,float y,bool leaving){
    auto& i=island;
    if(!initialized||modal||shade.visible()||pages.visible()||drag.active||reduce)return;
#if YADA_FULL
    if(dest.page==Page::Osu&&!expanded&&(x!=mx||y!=my))request();
#endif
    if(leaving||i.home.inset(-3).has(x,y)||i.shell.inset(-5).has(x,y)||i.pointerX.x||i.pointerY.x)request();
}
void App::dismissSearch(){
    auto& i=island;
    localSuggestions.reset();
    KillTimer(hwnd,14);suggestionRequest.request_stop();remoteSuggestions={};
    if(searchFocus)lostFocus();
    i.choice=-1;i.dirty=true;
    if(i.delayedNotice>0){
        toastUntil=now()+i.delayedNotice;SetTimer(hwnd,2,UINT(i.delayedNotice*1000)+5,nullptr);i.delayedNotice=0;
    }
    request();
}
void App::refreshSuggestions(){
    auto& i=island;
    if(!i.dirty&&i.lastQuery==query)return;
    i.dirty=false;i.lastQuery=query;i.choice=-1;
    auto& out=i.suggestions;
    out.clear();out.reserve(5);
    auto key=searchKey(trim(query));
    for(auto& recent:i.history){
        if(!key.empty()&&!searchKey(recent).contains(key))continue;
        out.push_back({recent,L"Recent search",0,true});
        if(out.size()==(key.empty()?2u:1u))break;
    }
    auto take=[&](Id id){
        auto t=song(id);
        if(!t||(roomSearch()?!roomMatch(*t,key):!key.empty()&&!t->folded.contains(key)))return;
        out.push_back({t->title,t->artist,id});
    };
    bool sliced=!key.empty()&&!cfg.preview&&all.size()>=backgroundOrder;
    if(!sliced)localSuggestions.reset();
    const auto& candidates=sliced?suggestionMatches(key):key.empty()&&!quick.empty()?quick:all;
    auto& matches=remoteSuggestions.matches;
    auto limit=key.empty()?3u:remoteSuggestions.terms.empty()&&matches.empty()?5u:2u;
    for(Id id:candidates){take(id);if(out.size()>=limit)break;}
    if(key.empty()){
        if(roomSearch())return;
        out.push_back({L"Charts",L"Trending on YouTube Music",0,false,false,-1,Shortcut::Charts});
        out.push_back({L"New releases",L"Explore the latest albums",0,false,false,-1,Shortcut::Releases});
        if(out.size()<5)out.push_back({L"Moods & genres",L"Find a mix for the moment",0,false,false,-1,Shortcut::Moods});
        return;
    }
    auto termLimit=5-std::min<size_t>(2,matches.size());
    for(auto& term:remoteSuggestions.terms){
        if(out.size()>=termLimit)break;
        if(!std::ranges::any_of(out,[&](auto& entry){return searchKey(entry.label)==searchKey(term);}))
            out.push_back({term,L"YouTube Music",0,false,true});
    }
    for(size_t j=0;j<matches.size()&&out.size()<5;++j){
        auto& match=matches[j];
        if(roomSearch()&&!match.track())continue;
        if(!match.valid()||match.title.empty())continue;
        Str description(catalogKind(match.kind));
        description+=L" · "+(match.artist.empty()||match.artist==match.title?Str(L"YouTube Music"):match.artist);
        out.push_back({match.title,std::move(description),0,false,true,int(j)});
    }
}
void App::chooseSuggestion(size_t index){
    auto& i=island;
    if(index>=i.suggestions.size())return;
    auto& s=i.suggestions[index];
    if(roomSearch()&&s.track){
        auto id=s.track;
        dismissSearch();pickRoomSong(id);return;
    }
    if(s.shortcut!=Shortcut::None){
        auto destination=s.shortcut==Shortcut::Charts?yt::Page::Trending:
            s.shortcut==Shortcut::Releases?yt::Page::Releases:yt::Page::Moods;
        dismissSearch();expanded=false;openMusic({destination});return;
    }
    if(s.match>=0){
        if(size_t(s.match)>=remoteSuggestions.matches.size()||editor.composing())return;
        auto hit=remoteSuggestions.matches[s.match];
        if(!hit.valid()||s.label!=hit.title)return;
        dismissSearch();
        if(hit.track()){
            if(auto id=rememberMusic(hit)){
                if(roomSearch())pickRoomSong(id);
                else startRadio(id);
            }
        }else openMusic({hit.kind==yt::Kind::Radio?yt::Page::Radio:yt::Page::Details,{},hit});
        return;
    }
    auto source=i.anchor;
    if(auto n=byKey(focus);n&&n->action.type==A::Suggestion)source=n->bounds;
    source.x+=57;source.y-=9;source.w=std::max(80.f,source.w-101);
    submitSearch(s.label,source);
}
void App::submitSearch(Str value,Rect origin){
    if(editor.composing())return;
    auto& i=island;
    value=trim(value);
    if(value.empty()){dismissSearch();return;}
    // Support pasting Spotify URLs or URIs straight into the search bar.
    if(spotifyActive()&&!roomSearch()){
        std::string spUri;
        auto v8=utf8(value);
        if(v8.starts_with("spotify:"))spUri=v8;
        else if(v8.contains("open.spotify.com/")){
            for(const char* kind:{"track","album","artist","playlist"}){
                std::string marker=std::string("open.spotify.com/")+kind+"/";
                auto p=v8.find(marker);
                if(p==std::string::npos)continue;
                auto start=p+marker.size();
                auto end=v8.find_first_of("?&#/",start);
                auto id=v8.substr(start,end==std::string::npos?v8.size()-start:end-start);
                if(!id.empty())spUri=std::string("spotify:")+kind+":"+id;
                break;
            }
        }
        if(!spUri.empty()){
            dismissSearch();query.clear();expanded=false;
            auto k=::yada::spotify::spotifyKindFromUri(spUri);
            if(k==::yada::spotify::SpotifyKind::Track){
                showToast(L"Open Spotify links via a playlist or search");
            }else if(k!=::yada::spotify::SpotifyKind::Unknown){
                auto dk=k==::yada::spotify::SpotifyKind::Album?spotifyui::DetailKind::Album:
                        k==::yada::spotify::SpotifyKind::Artist?spotifyui::DetailKind::Artist:
                        spotifyui::DetailKind::Playlist;
                spotifyFetchDetail(dk,spUri,"Spotify",{});
            }
            return;
        }
    }
    if(auto link=yt::parseLink(value)){
        if(roomSearch()){
            if(!link->track()){showToast(L"Paste a link to a single song");return;}
            // A watch URL may carry a playlist or radio id. Only the named
            // track belongs to this request. Never start the station here.
            link->kind=yt::Kind::Song;
            if(auto t=song(stableId(L"ytm:"+link->id));t&&t->music()){
                link->title=t->title;link->artist=t->artist;link->image=t->links().image;
                link->seconds=int(t->duration);
            }
            if(link->title.empty())link->title=L"Video · "+link->id;
            dismissSearch();pageRequest.request_stop();
            auto page=std::make_shared<CatalogPage>();
            page->query={yt::Page::Search,link->title};page->query.filter=yt::Filter::Songs;
            page->result->rows.push_back(*link);
            page->received=true;page->index();
            dest.music=std::move(page);dest.title=i.submitted=query=link->title;
            scroll.reset();canScroll=false;libraryDirty=true;revealSearch();return;
        }
        dismissSearch();query.clear();expanded=false;openMusic({yt::Page::Details,{},*link});
        return;
    }
    if(roomSearch()&&value.contains(L"://")){showToast(L"Use a YouTube or YouTube Music song link");return;}
    if(origin.w<=0)origin=textBox.w>0?textBox:Rect{i.bar.x+48,i.bar.y,i.bar.w-98,i.bar.h};
    if(textOffset>0&&searchFocus){origin.x-=textOffset;origin.w+=textOffset;}
    i.title.launch(origin,15,500);
    dismissSearch();
    i.submitted=query=value;
    if(saveSearches){
        auto k=searchKey(value);
        std::erase_if(i.history,[&](const Str& s){return searchKey(s)==k;});
        i.history.insert(i.history.begin(),value);
        if(i.history.size()>10)i.history.resize(10);
    }
    i.dirty=true;expanded=false;
    if(dest.page!=Page::Search)open({Page::Search,Tab::Songs,value,{},false});
    else{
        dest.title=value;
        if(dest.music&&dest.music->local){
            // A second library query should remain local. Do not send it to
            // the provider until the listener explicitly changes sources.
            dest.music=std::make_shared<CatalogPage>();
            dest.music->query={yt::Page::Search,value};
            if(roomSearch())dest.music->query.filter=yt::Filter::Songs;
            dest.music->local=true;
        }else{dest.music.reset();loadMusic();}
        scroll.reset();canScroll=false;libraryDirty=true;
    }
    if(spotifyActive()&&spotifySignedIn()&&(!dest.music||!dest.music->local))
        spotifyFetchSearch(utf8(value),true);
    revealSearch();
}
void App::revealSearch(){
    for(auto& row:arrivals){if(!row.active())row.jump(0);row.to(1);}
    request();
}
void App::islandMotion(){
    auto& i=island;
    float w=canvas.w();
    TitleBar toolbar{w,canvas.bigSur};
    roomNoticeMotion();
    auto& notice=together.notices;
    if(!canvas.bigSur){
        auto pane=pageBounds(panel.unit());
        // Size the centre lane before painting the page and its floating actions.
        float tools=0;
        switch(dest.page){
        case Page::Lyrics:tools=current?4:1;break;
        case Page::Queue:tools=2;break;
        case Page::Remix:tools=fullEdition?3:1;break;
        case Page::Tuner:tools=3;break;
        case Page::Library:case Page::Liked:case Page::Playlists:case Page::History:
        case Page::Settings:case Page::Bookmarks:case Page::Search:tools=1;break;
        default:if(dest.playlist)tools=3;break;
        }
        toolbar.paneLeft=pane.x+(dest.page==Page::Home||dest.page==Page::Plugins?14.f:52.f);
        toolbar.paneRight=std::min(pane.r()-12,toolbar.right())-(updateVersion.empty()?0.f:44.f)-tools*38-6;
    }
    i.home=toolbar.home();
    if(canvas.bigSur){
        rail::MusicBar slots(w);
        i.home.w=slots.width;
        i.home.x=slots.centre-slots.width*.5f;
    }
    if(nativeUI&&!expanded&&!pages.visible()&&!roomInFlight()){
        float left=canvas.bigSur?rail::MusicBar(w).left+108:toolbar.paneLeft;
        float right=canvas.bigSur?w-16-168:toolbar.laneEnd();
        i.home=nativeUI->fitSearch(i.home,left,right,200);
    }
    bool wasOpen=i.presenting();
    auto before=i.mode;
    auto track=active();
    // The settings slider keeps pointer capture and keyboard focus. Borrow
    // the live surface for the duration of the press, without opening an
    // editor, dispatching playback commands or changing the active page.
    auto control=byKey(pressed);
    bool sampling=control&&control->action.type==A::GlassDim&&dest.page==Page::Settings&&
                  !modal&&!searchFocus&&!pages.visible()&&!shade.visible()&&!expanded;
    if(sampling){
        dimming.room=std::min(IslandMotion::miniBottom,control->track.y-10);
        if(!dimming.sample)dimming.music=track&&dimming.room>=245;
        if(!track)dimming.music=false;
    }
    dimming.sample=sampling;
    dimming.player.to(sampling&&dimming.music?1:0);
    tick(dimming.player,{245,.86},.0004);
    bool showSearch=sampling&&!dimming.music;
    int line=track?lyrics.playhead(lyricPosition(),track->offset).displayed:-1;
    bool displayLyrics=playing&&!coverLyrics&&line>=0&&line<int(lyrics.lines.size())&&!lyrics.lines[line].text.empty();
    double remaining=remainingSeconds();
    Id next=0;
    if(playing&&remaining<=leadTime&&remaining>-.25&&playback.repeat!=2&&!playback.queue.empty()){
        if(auto upcoming=playback.next())next=playback.queue[*upcoming];
    }
    bool previewing=peek.key&&peek.root().action.type==A::Suggestion;
    // A cache hit must not briefly replace the song with a progress badge.
    if(!lookup)i.loadingSince=0;
    else if(!i.loadingSince)i.loadingSince=clock;
    const bool showLoading=importing>0||(lookup&&clock-i.loadingSince>=.14);
    if(lookup&&!showLoading)moving=true;
    i.mode=IslandPriority{searchFocus||previewing||showSearch,clock<toastUntil&&!toast.empty(),showLoading,
          track&&clock<i.announceUntil,available(next),displayLyrics,playing&&track}.resolve();
    if((modal&&!previewing)||(dest.page==Page::Search&&!query.empty()&&!i.presenting()&&i.mode!=IslandMode::Notice))
        i.mode=IslandMode::Rest;
    if(i.presenting()&&!previewing&&!dwell.hold)refreshSuggestions();
    if(!wasOpen&&i.presenting())i.energyUntil=clock+2.5;
#if YADA_FULL
    // File playback and chart preparation are independent. The former
    // ends on the first audio buffer, the latter on the first rendered frame.
    bool audioPending=playing&&playbackProblem.empty()&&(audio->current!=current||audio->firstAudioMs<=0);
    bool loadingOsu=dest.page==Page::Osu&&canPulse()&&islandAvailable()&&!i.presenting()&&
        (pulse.busy||(pulse.loadUntil>0&&(clock<pulse.loadUntil||(!pulse.launching&&audioPending))))&&
        !islandPull.shown();
    if(!loadingOsu&&!pulse.preparing()&&i.shell.h<=i.bar.h+1)pulse.loadUntil=0;
    bool pullOsu=canPulse()&&!pulse.preparing()&&!pulse.open&&!islandPull.shortcuts&&
        (islandPull.pulling()||islandPull.held||islandPull.pinned||islandPull.panel.unit()>.001f);
    if(loadingOsu||pullOsu||pulse.flight.grabbed)i.mode=IslandMode::Track;
    moving|=loadingOsu;
#endif
    // Track announcements and ordinary playback share one visual identity.
    // A hidden lyric tick or a queue edit shouldn't move the current caption.
    using Mode=IslandMode;
    auto kind=[](Mode m){return m==Mode::Track?Mode::Playback:m;};
    auto mode=kind(i.mode);
    bool switched=kind(before)!=mode||
        (mode==Mode::Playback&&i.lastTrack!=current)||
        (mode==Mode::Upcoming&&i.preview!=next)||
        (mode==Mode::Lyric&&(i.lastTrack!=current||i.index!=line||i.caption.text!=lyrics.lines[line].text))||
        (mode==Mode::Notice&&i.caption.text!=toast);
    if(switched){
        decltype(i.caption) incoming;
        incoming.mode=mode;
        if(mode==Mode::Playback||mode==Mode::Upcoming){
            incoming.track=mode==Mode::Upcoming?next:current;
            if(auto item=song(incoming.track)){
                incoming.text=item->title;incoming.sub=item->artist;
            }
        }else if(mode==Mode::Lyric)incoming.text=lyrics.lines[line].text;
        else if(mode==Mode::Notice)incoming.text=toast;
        else if(mode==Mode::Loading)incoming.text=lookup?L"Finding lyrics…":L"Adding music…";
        else if(mode==Mode::Rest)incoming.text=query.empty()?L"Search songs, artists, albums":query;
        // Keep the dominant visible label on interruption. A reversal resumes
        // at its current opacity instead of reintroducing it from zero.
        float progress=i.change.unit();
        float prior=i.outgoingWeight*(1-flow::smooth(progress/.72f));
        float live=flow::smooth((progress-.22f)/.78f);
        bool reverse=prior>0&&incoming.mode==i.outgoing.mode&&incoming.track==i.outgoing.track&&incoming.text==i.outgoing.text;
        if(reverse||live>=prior){
            i.outgoing=std::move(i.caption);i.outgoingWeight=live;
        }else i.outgoingWeight=prior;
        i.caption=std::move(incoming);
        i.change.jump(reverse?.22f+.78f*prior:0);
        i.change.to(1);
        if(!i.geometry.placed||wasOpen||i.presenting()||expand.unit()>=.5f)i.change.jump(1);
        cachedFrame=false;
    }
    i.preview=next;i.lastTrack=current;i.index=line;
    const bool compact=!i.presenting()&&i.mode!=IslandMode::Rest;
    float px=i.home.has(mx,my)?std::clamp((mx-i.home.cx())/i.home.w,-.5f,.5f):0;
    float py=i.home.has(mx,my)?std::clamp((my-i.home.cy())/i.home.h,-.5f,.5f):0;
    i.pointerX.to(!searchFocus&&!reduce?px*6:0);
    i.pointerY.to(!searchFocus&&!reduce?py*4:0);
    i.depth.to(searchFocus);i.compact.to(compact);i.open.to(i.presenting());
    i.emphasis.to(searchFocus||showSearch?1:0);
    i.lighting.to(searchFocus?.98:compact?.28:.085);
    tick(i.pointerX,spatial,.025);tick(i.pointerY,spatial,.025);tick(i.open,spatial);
    tick(i.depth,slow);tick(i.emphasis,spatial);tick(i.lighting,slowEffect);
    tick(i.compact,spatial);
    // A hidden Island never draws the line transition. For the visible
    // nine-DIP slide settle within a tenth of a physical pixel.
    if(appleLyrics()||coverLyrics||immersive)i.change.jump(i.change.goal);
    else tick(i.change,{870,1},.005/scale);
    tick(i.yPull,spatial,.02);
    float strength=i.emphasis.unit();
    if(!reduce&&i.presenting()&&i.energyUntil>clock){i.phase+=dt*.96;moving=true;}
    rhythm.to(playing&&!reduce?std::min(1.f,audio->rms.load()*4.4f):0);
    rhythm.step(dt,slowEffect,reduce,.003);
    // Move the two edges together as focus or playback supersedes a notice.
    // Retargeting the existing geometry spring avoids two stacked springs
    // stalling on a short hover or snapping when the window changes width.
    auto wanted=i.mode==IslandMode::Rest?i.home:toolbar.expanded(searchFocus||showSearch);
    if(canvas.bigSur&&i.mode!=IslandMode::Rest){
        if(searchFocus||showSearch)
            wanted.x=std::clamp(i.home.cx()-wanted.w*.5f,toolbar.minimum(),
                                std::max(toolbar.minimum(),toolbar.right()-wanted.w));
        else wanted=i.home;
    }
    wanted=wanted.move(i.pointerX.get(),i.pointerY.get());
    wanted.y-=3*strength+3*i.compact.unit();
    wanted.h+=9*strength+6*i.compact.unit();
    i.bar=wanted;
    auto amount=std::min(i.suggestions.size(),size_t(5));
    const float extra=float(std::max(size_t(1),amount))*rowHeight+52;
    wanted.h+=extra*i.open.unit()+std::clamp(i.yPull.get(),-40.f,65.f);
    wanted.h=std::max(i.bar.h,wanted.h);
#if YADA_FULL
    if(pullOsu){
        float reveal=islandPull.pulling()?IslandMotion::ease(pulse.flight.distance/.16f):islandPull.panel.unit();
        wanted.h+=(reduce?31:31+10*pulse.flight.edge)*reveal;
    }else if(loadingOsu)wanted.h+=36;
#endif
    if(showSearch)wanted.h=std::clamp(dimming.room-wanted.y,i.bar.h,wanted.h);
    if(notice.reveal.goal>0){
        wanted=toolbar.expanded(true);
        wanted.w=std::min(520.f,wanted.w);
        wanted.x=std::clamp(i.home.cx()-wanted.w*.5f,toolbar.minimum(),
                            std::max(toolbar.minimum(),toolbar.right()-wanted.w-6));
        wanted.y=12;
        wanted.h=130.f+51.f*notice.options.unit();
    }
    // Preserve the island's position and velocity across expansion and dismissal.
    moving|=i.geometry.follow(wanted,dt,{940,notice.reveal.goal>0?.9:1.},reduce);
    i.shell=i.geometry.get();
    // Clamp to the actual window controls, never to the new page's target
    // position. Both edges can now finish their spring across a pane change.
    float limit=std::max(toolbar.minimum()+100,toolbar.right());
    i.shell.x=std::clamp(i.shell.x,toolbar.minimum(),limit-100);
    i.shell.w=std::clamp(i.shell.w,100.f,limit-i.shell.x);
    i.bar.x=i.shell.x;i.bar.y=i.shell.y;i.bar.w=i.shell.w;
    i.bar.h=std::min(i.shell.h,i.bar.h);
    if(pages.landing()&&!reduce){
        const auto& landing=pages.landingMotion;
        const float p=landing.progress;
        float wave=std::max(0.f,p-.18f);
        float hit=std::sin(wave*17.f)*std::exp(-wave*4.5f)*(1-flow::smooth((p-.77f)/.23f));
        float stretch=7*hit+2.8f*landing.weight;
        auto rebound=[&](Rect r){
            return r.center(r.w-3.2f*stretch,r.h+stretch).move(0,stretch*.62f);
        };
        i.shell=rebound(i.shell);i.bar=rebound(i.bar);
    }
    islandAdvance();
    for(size_t j=0;j<i.rows.size();j++){
        auto& row=i.rows[j];row.to(saturate((i.open.unit()-.075f*j)*1.6f));
        tick(row,spatial,.0015);
    }
    if(dest.page==Page::Search){
        for(size_t j=0;j<arrivals.size();j++){
            auto& a=arrivals[j];
            a.to(saturate((nav.unit()-.056f*j)*2.2f));tick(a,spatial,.001);
        }
    }
}
void App::drawIsland(float opacity){
    if(canvas.bigSur&&dest.page==Page::Plugins&&extensions.section!=plugins::Panel&&
       !expanded&&!island.presenting()&&!searchFocus&&!guide.active)return;
    auto& i=island;
    auto r=i.shell,top=i.bar;
    // There is one shell throughout the pull. Its search/now-playing ink
    // fades in place while the material and the mask follow the same edge.
    float pull=std::max(islandPull.panel.unit(),dimming.player.unit());
#if YADA_FULL
    if(canPulse()&&!islandPull.shortcuts){
        pull=0;
        auto& physics=pulse.flight;
        if(!reduce&&physics.live()&&!i.presenting()){
            float stretch=physics.edge;
            float force=physics.bend.get();
            float snap=physics.catchPoint.get();
            // The grab point follows the hand while the bottom edge
            // stretches on acceleration and compresses on reversal.
            float lift=std::max(0.f,canvas.h()-r.b()-18);
            float dy=std::max(-9.f,lift*stretch+force*13-6*snap);
            float dx=physics.side.get()*std::min(34.f,r.x-10);
            float pinch=std::clamp(42*stretch+27*force-20*snap,-20.f,74.f);
            float rise=std::clamp(22*force+8*stretch+9*snap,-12.f,37.f);
            float exit=pulse.launching||pulse.returning?islandPull.stage.unit():0;
            // Keep the release hint inside the client even on an overshoot.
            dy=std::min(dy,canvas.h()-r.b()-rise-10);
            dy-=exit*(r.b()+60);
            r=r.center(std::max(160.f,r.w-pinch),r.h+rise).move(dx,dy+.5f*rise);
            top={r.x,r.y,r.w,std::min(r.h,top.h+rise*.4f)};
            islandPanel=r;
        }
    }
#endif
    bool stretching=pull>.001f&&(active()||islandPull.shortcuts);
    const auto& grip=islandPull;
    const float weight=reduce||i.presenting()||pages.landing()?0:grip.squeezeWeight();
    const bool squeezing=weight*(grip.pressure.unit()+grip.core.unit())>.002f;
    auto squeeze=[&](Rect pill,float radius){
        if(squeezing)canvas.squeezeIsland(pill,radius,grip.x,grip.y,
            weight*grip.pressure.unit(),weight*grip.core.unit());
    };
    if(stretching){
        if(islandPull.shortcuts){
            islandShortcuts();
            squeeze(islandPanel,islandPanelRadius);
            return;
        }
        islandPlayer();
        if(pull>=.32f)return;
    }
    auto retained=visible.size();
    bool open=i.presenting();
    if(r.w<80)return;
    if(together.notices.reveal.unit()>.001f&&!open){drawRoomNotice(r);return;}
    float emphasis=i.emphasis.unit();
    float reveal=i.open.unit();
    ThemeScope previousPalette(theme);
    if(!open){
        auto ink=glassInk(canvas,theme);
        if(ink.g!=theme.ink.g){theme.ink=ink;theme.sub=ink.alpha(.80f);}
    }
    bool previewing=peek.key&&peek.root().action.type==A::Suggestion;
    float shadow=peek.key?0.f:i.depth.unit();
    if(shadow>.001f)canvas.box({0,0,canvas.w(),canvas.h()},0,Color::rgb(0x08131d).alpha((dark?.19f:.12f)*shadow));
    auto detailInk=mix(theme.sub,theme.ink,.54f);
    if(searchFocus){
        blockBelow();node(A::DismissSearch,{0,0,canvas.w(),canvas.h()},L"Dismiss search");
    }
    scope=11;hitClip={0,0,canvas.w(),canvas.h()};
    auto& search=node(A::Search,top,L"Search music",searchFocus);
    search.edit=true;
    float corner=std::min(std::min(r.w,r.h)*.5f,std::lerp(top.h*.5f,32.f,reveal));
    if(canvas.bigSur)corner=std::lerp(12.f,18.f,reveal);
    bool submit=!query.empty()&&open&&top.w>265;
    // Share the exact animated contour between optics and content masking.
    auto tint=mix(theme.surface,theme.low,.10f*reveal);
    Lens lens{corner,reduce?0:i.lighting.unit(),float(i.phase),rhythm.unit(),mx,my};
    if(!stretching){
        lens.opacity=opacity;
        if(previewing)canvas.previewGlass(r,corner,theme,mx,my,opacity);
        else if(canvas.bigSur&&!pages.landing()){
            if(reveal>0){
                lens.opacity=opacity*reveal;
                canvas.glass(r,tint.alpha(std::lerp(.26f,.57f,reveal)),lens);
            }
            canvas.box(r,corner,mix(theme.surface,theme.ink,.073f).alpha((1-reveal)*opacity*(canvas.solidMaterials?1.f:.89f)));
        }
        else if(!open){
            if(opacity<1)canvas.panelGlass(r,corner,theme,mx,my,opacity);
            else islandGlass(r,corner);
            if(!canvas.bigSur&&!canvas.solidMaterials&&scroll.get()>0)
                canvas.box(r,corner,theme.surface.alpha(opacity*.58f*std::min(1.f,float(scroll.get())/36.f)));
        }
        else canvas.glass(r,tint.alpha(std::lerp(.26f,.57f,reveal)),lens);
        if(season::festive()){
            // Let the glass contour take over as the user pulls the island.
            if(!previewing&&!pages.landing()){
                float fill=(1-reveal)*(1-islandPull.pressure.unit());
                canvas.box(r,corner,theme.high.alpha(.62f*fill*opacity));
            }
        }
        if(keyboard&&focus==search.key)focusLayer(r,corner-.5f,theme.accent,2,-1.5f);
    }
    Canvas::GlassItems lit(canvas);
    canvas.mask(stretching?islandPanel:r,corner,opacity*(1-IslandMotion::ease(pull/.32f)));
    Rect icon{top.x+9+emphasis*4,top.y,32,top.h};
    float volumeHint=islandPull.meter.unit();
    animatedIcon(search,ic::search,icon,23+2*emphasis,(open?theme.accent:theme.sub).alpha(1-volumeHint));
    if(volumeHint>0)canvas.icon(muted?ic::volume_off:ic::volume_up,icon,22,theme.ink.alpha(volumeHint),true);
    Rect area{top.x+48+emphasis*5,top.y,top.w-100-emphasis*8,top.h};
    bool context=!open&&i.mode!=IslandMode::Rest;
    float captionProgress=i.change.unit();
    float captionOpacity=flow::smooth((captionProgress-.22f)/.78f);
    if(captionProgress<1&&!open&&!stretching){
        auto& old=i.outgoing;
        float opacityOut=i.outgoingWeight*(1-flow::smooth(captionProgress/.72f));
        if(opacityOut>.001f&&!old.text.empty()){
            auto block=area.move(-1,-captionProgress*10);
            if(top.w>335)block.w-=44;
            if(old.track){
                canvas.mask(top,0,opacityOut);
                if(song(old.track))cover(old.track,{block.x,block.cy()-17,34,34},10);
                canvas.text(old.text,{block.x+42,block.cy()-19,block.w-42,21},14,theme.ink,700);
                canvas.text(old.sub,{block.x+42,block.cy()+1,block.w-42,18},12,detailInk,550);
                canvas.unmask();
            }else{
                float dx=old.mode==IslandMode::Rest?0:old.mode==IslandMode::Lyric?21:36;
                canvas.text(old.text,{block.x+dx,block.y,block.w-dx,block.h},14,theme.sub.alpha(opacityOut),570);
            }
        }
    }
    if(context){
        auto note=i.mode==IslandMode::Notice,busy=i.mode==IslandMode::Loading;
        bool coming=i.mode==IslandMode::Upcoming;
        bool lyric=i.mode==IslandMode::Lyric;
        Id id=coming?i.preview:current;
        auto track=song(id);
        float left=top.x+47,right=top.r()-10;
        if(note||busy){
            if(captionOpacity<1)canvas.mask(top,0,captionOpacity);
            float x=left;
            Rect badge{x,top.cy()-14,28,28};
            canvas.organic(badge,note&&i.problem?theme.red:theme.tint,captionProgress,busy&&!reduce?float(std::fmod(clock*75,360)):24*captionProgress);
            canvas.icon(busy?ic::cloud_download:i.problem?ic::error:ic::check,badge,17,note&&i.problem?theme.surface:theme.onTint,true);
            View label=note?View(toast):lookup?View(L"Finding lyrics…"):View(L"Adding music…");
            canvas.text(label,{x+36,top.y+(1-captionProgress)*9,right-x-66,top.h},13.5f,theme.ink,620,Left,0,true);
            if(note)button({A::DismissSearch,1},{right-29,top.cy()-17,34,34},ic::close,L"Dismiss notification",{},theme.sub,18);
            if(captionOpacity<1)canvas.unmask();
            if(busy&&!reduce)moving=true;
        }else if(track){
            if(top.w>335){
                auto playLabel=playing?L"Pause playback":L"Resume playback";
                if(canvas.bigSur){
                    Rect transport{right-84,top.cy()-19,84,38};
                    connected(transport,{
                        {A::IslandPlay,playing?ic::pause:ic::play_arrow,playLabel,false,Tone::Glass,false,1,false,true},
                        {A::IslandNext,ic::skip_next,L"Skip song",false,Tone::Glass,false,1,false,true}});
                    right=transport.x-9;
                }else{
                    // Keep the two circles concentric with the end of the
                    // capsule. Hover and press animate only the glyphs.
                    constexpr float inset=4, gap=3;
                    float d=std::max(1.f,top.h-2*inset);
                    Rect skip{top.r()-inset-d,top.y+inset,d,d};
                    auto playBox=skip.move(-d-gap,0);
                    auto face=[&](Control& control,Rect box){
                        canvas.circle(box.cx(),box.cy(),d*.5f,theme.ink.alpha(.065f));
                        state(control,box,d*.5f,theme.ink);
                    };
                    auto& toggle=node(A::IslandPlay,playBox,playLabel,playing);
                    face(toggle,playBox);
                    float size=d*(.68f+.07f*toggle.hover.unit()-.09f*toggle.press.unit());
                    canvas.play(playBox.center(size,size),toggle.select.unit(),theme.ink);
                    auto& next=node(A::IslandNext,skip,L"Skip song");
                    face(next,skip);
                    animatedIcon(next,ic::skip_next,skip,d*.56f,theme.ink,true);
                    right=playBox.x-9;
                }
            }
            if(lyric&&i.index>=0){
                i.activeLyric={left+21,top.y+(1-captionProgress)*9,right-left-21,top.h};
                auto& line=lyrics.lines[i.index].text;
                auto& n=node(A::IslandLyrics,{left,top.y,right-left,top.h},L"View synced lyrics");
                // The hit area spans the whole middle of the pill. Keep feedback
                // on its ink, never fill this invisible input rectangle.
                i.inkFocus=std::max(n.hover.unit(),keyboard&&focus==n.key?1.f:0.f);
                i.activeLyric.x+=1.4f*n.press.unit();
                i.drawnWidth=canvas.text(line,i.activeLyric,14,{},570);
                if(keyboard&&focus==n.key)focusLayer(r,corner,theme.accent,1.6f,2);
                i.indicator={left,top.cy()-11,16,22};
                i.renderedLine=i.index;
            }else if(!stretching||coming){
                if(captionOpacity<1)canvas.mask(top,0,captionOpacity);
                i.art={left,top.cy()-17,34,34};
#if YADA_FULL
                if(!reduce&&dest.page==Page::Osu&&id==pulse.track){
                    canvas.mask(i.art,10);
                    cover(id,i.art.inset(-4).move(-3*pulse.parallaxX.get(),-3*pulse.parallaxY.get()),0);
                    canvas.unmask();
                }else
#endif
                cover(id,i.art,10);
                View label=coming?L"Open upcoming queue":L"Show lyrics";
#if YADA_FULL
                if(!coming&&canPulse())label=L"Show osu! difficulties";
#endif
                auto& n=node(coming?A::ShowUpcoming:A::IslandLyrics,{left,top.y,right-left,top.h},label);
                if(keyboard&&focus==n.key)focusLayer(r,corner,theme.accent,1.6f,2);
                float x=left+42;
                float offset=(1-captionProgress)*8;
                canvas.text(track->title,{x,top.cy()-19+offset,right-x,21},14,mix(theme.ink,theme.accent,n.hover.unit()),700,Left,canvas.typography.song);
                Str description=coming?std::format(L"Up next in {}s  ·  {}",std::max(1,int(std::ceil(remainingSeconds()))),track->artist):track->artist;
                canvas.text(description,{x,top.cy()+1+offset,right-x,18},12,detailInk,550);
                if(captionOpacity<1)canvas.unmask();
                if(coming)i.indicator={x,top.b()-5,right-x,3};
            }
        }
    }else{
        if(captionOpacity<1)canvas.mask(top,0,captionOpacity);
        area.w-=submit?41.f:query.empty()&&top.w>310?23.f:0.f;
        if(searchFocus){
            if(query.empty())canvas.text(area.w>285?L"Search YouTube Music or your library":L"Search music",area.move(2,0),15,detailInk,520);
            editField(area,query,A::Search,true);
        }else if(!query.empty())canvas.text(query,area,15,theme.ink,500);
        else canvas.text(area.w>=219?L"Search songs, artists, albums":area.w>=155?L"Search songs, artists":L"Search",area,15,theme.sub,490);
        if(!query.empty()){
            button(A::ClearSearch,{top.r()-(submit?87.f:43.f),top.cy()-18,36,36},ic::close,L"Clear search",{},theme.sub,20);
            if(submit)button(A::SubmitSearch,{top.r()-46,top.cy()-18,36,36},ic::arrow_forward,L"Search now",theme.accent,theme.onAccent,20);
        }else if(top.w>310){
            Rect hint{top.r()-65,top.cy()-13,52,26};
            canvas.box(hint,9,theme.ink.alpha(.06f));
            canvas.text(searchFocus?L"Esc":L"Ctrl K",hint,12,theme.sub,615,Mid);
        }
        if(captionOpacity<1)canvas.unmask();
    }
#if YADA_FULL
    if(canPulse()&&!pulse.preparing()&&!islandPull.shortcuts&&
       (islandPull.pulling()||islandPull.held||islandPull.pinned||islandPull.panel.unit()>.001f)){
        islandPanel=r;islandPanelRadius=corner;
        auto saved=i.bar;
        i.bar=top;
        pulsePull(IslandMotion::ease((r.h-top.h)/30));
        i.bar=saved;
    }else if((pulse.loadUntil||pulse.busy)&&dest.page==Page::Osu&&canPulse()&&!open&&!stretching&&r.h>top.h+1&&
       !together.notices.shown&&reveal<.001f){
        float amount=IslandMotion::ease((r.h-top.h-1)/32);
        bool map=pulse.busy||pulse.launching;
        Str message=map?L"Loading beatmap…":L"Loading song…";
        if(map&&pulse.shown==current&&pulse.matches.contains(current)){
            const auto& matches=pulse.matches.at(current);
            if(size_t(pulse.choice)<matches.size())
                message+=L"  ·  "+pulse.maps.at(current)[matches[pulse.choice]].name;
        }
        float y=top.b()+12-(1-amount)*6;
        Rect label{r.x+47,y-12,r.w-67,24};
        canvas.arc(r.x+25,y,7,0,6.2832f,2,theme.ink.alpha(.15f*amount));
        float phase=reduce?0.f:float(std::fmod(clock*6.5,6.2831853));
        canvas.arc(r.x+25,y,7,phase,2.6f,2.4f,theme.accent.alpha(amount));
        if(!nativeUI||!nativeIslandLabel("pulse-load",message,label,amount,605))
            canvas.text(message,label,13,theme.ink.alpha(amount),605,Left,0,true);
        if(amount>.65f)node({A::Text,0,213},label,message);
    }
#endif
    if(r.h-top.h>1&&reveal>.001f){
        auto clip=Rect{r.x+5,top.b(),r.w-10,r.h-top.h-5};
        canvas.clip(clip);hitClip=clip;
        float y=top.b()+5;
        canvas.text(query.empty()?L"Quick picks":L"Suggestions",{r.x+22,y,r.w-83,30},13,theme.accent.alpha(reveal),665);
        if(!i.history.empty()&&query.empty()&&open)
            button(A::ForgetSearch,{r.r()-51,y-1,34,32},ic::history,L"Clear recent searches",{},theme.sub,18);
        y+=34;
        auto count=std::max(size_t(1),i.suggestions.size());
        for(size_t index=0;index<count&&index<i.rows.size();++index){
            Rect hit{r.x+11,y+index*rowHeight,r.w-22,rowHeight-4};
            float u=i.rows[index].unit();
            if(hit.y>=clip.b()||u<.01f)continue;
            auto entering=motion(hit,u,0,flow::Axis::None);
            bool direct=i.suggestions.empty();
            Island::Suggestion fallback;
            if(direct)fallback={query,L"Search all results"};
            auto& item=direct?fallback:i.suggestions[index];
            bool selected=!direct&&int(index)==i.choice;
            bool shortcut=item.shortcut!=Shortcut::None;
            auto remote=item.match>=0&&size_t(item.match)<remoteSuggestions.matches.size()?
                &remoteSuggestions.matches[item.match]:nullptr;
            if(remote&&remote->kind==yt::Kind::Channel){
                Action action=open&&u>.32f?Action(A::Suggestion,item.track,int(index)):Action(A::None);
                auto& n=node(action,hit,item.label+L" · "+item.sub,selected);
                if(n.key==focus||selected)i.anchor=screen(hit);
                LiftOrigin origin(*this,n);
                auto photo=artistPhoto(*remote,{});
                photo.browse=false;
                if(u<1)canvas.mask(hit,0,u);
                artistTile(n,hit,item.label,item.sub,photo);
                if(u<1)canvas.unmask();
                continue;
            }
            Control* suggestion=nullptr;
            float hover=0;
            auto ink=selected?theme.onTint:theme.ink;
            auto secondary=selected?theme.onTint:theme.sub;
            auto base=selected?theme.tint:mix(theme.surface,theme.high,direct?.71f:shortcut?.36f:.48f);
            auto radius=std::lerp(14.f,22.f,selected?1.f:0.f);
            if(!previewing)canvas.box(hit,radius,base.alpha((selected?.97f:.81f)*u));
            if(open&&u>.32f){
                auto label=direct?L"Search for "+item.label:remote?item.label+L" · "+item.sub:item.label;
                auto& n=node(direct?Action(A::SubmitSearch,1):Action(A::Suggestion,item.track,int(index)),hit,label,selected);
                suggestion=&n;
                hover=n.hover.unit();
                state(n,hit,radius,ink);
                if(n.key==focus||selected)i.anchor=screen(hit);
            }
            Rect thumb{hit.x+9,hit.cy()-19,38,38};
            if(item.track)cover(item.track,thumb,11);
            else if(remote&&!remote->image.empty()){
                auto key=stableId((remote->track()?L"ytm:":L"ytart:")+remote->id);
                musicCover(key,remote->image,thumb,11.f,false);
            }else{
                bool releases=item.shortcut==Shortcut::Releases;
                bool moods=item.shortcut==Shortcut::Moods;
                auto mark=shortcut?(releases?ic::album:moods?ic::graphic_eq:ic::trending_up):
                    remote?(remote->track()?ic::play_circle:ic::album):
                    item.recent?ic::history:ic::search;
                auto form=shortcut?(releases?shape::Form::SoftSquare:moods?shape::Form::Clover:shape::Form::Cookie):
                    shape::Form::SoftSquare;
                canvas.form(thumb,(releases?theme.alt:theme.tint).alpha(u),form,shortcut?1.f:.18f,
                    (shortcut?-18.f:0.f)*(1-hover)+30*(1-u));
                auto markColor=(releases?theme.onAlt:theme.onTint).alpha(u);
                if(suggestion)animatedIcon(*suggestion,mark,thumb,20,markColor,true);
                else canvas.icon(mark,thumb,20,markColor,true);
            }
            float tx=thumb.r()+12+2*hover;
            float tw=hit.r()-tx-42;
            canvas.text(item.label,{tx,hit.cy()-21,tw,23},15,ink.alpha(u),650);
            canvas.text(item.sub,{tx,hit.cy()+2,tw,18},12.5f,secondary.alpha(u),525);
            auto symbol=remote&&remote->track()?ic::play_arrow:ic::arrow_forward;
            canvas.rotatingIcon(symbol,{hit.r()-40+hover*3,hit.y,28,hit.h},19,
                (selected?ink:theme.accent).alpha(u),symbol==ic::arrow_forward&&!shortcut?-35*(1-hover):0.f,true);
        }
        canvas.unclip();
    }
    if(stretching||squeezing){
        // The sync line is normally painted by the cached overlay. During
        // transfer it must leave under the very same mask as the old text.
        islandOverlay();i.indicator={};
        if(stretching)visible.resize(retained);
    }
    if(dimming.sample)visible.resize(retained);
    canvas.unmask();
    hitClip={0,0,canvas.w(),canvas.h()};
    if(!stretching)islandVolume(r,corner);
    if(stretching)squeeze(islandPanel,islandPanelRadius);
    else squeeze(r,corner);
}
void App::islandOverlay(){
    auto& i=island;
    if(i.indicator.w<=0)return;
    Canvas::GlassItems lit(canvas);
    auto r=i.indicator;
    float ink=flow::smooth((i.change.unit()-.22f)/.78f);
    if(!i.presenting()&&!searchFocus)ink*=1-flow::smooth(expand.unit()*2);
    if(i.mode==IslandMode::Upcoming){
        float f=1-saturate(float(remainingSeconds()/leadTime));
        canvas.box(r,2,theme.high.alpha(ink));r.w*=f;canvas.box(r,2,theme.accent.alpha(ink));return;
    }
    if(i.mode!=IslandMode::Lyric||i.renderedLine<0||i.renderedLine>=int(lyrics.lines.size())||!active())return;
    auto& line=lyrics.lines[i.renderedLine];
    auto cursor=lyrics.playhead(lyricPosition(),active()->offset);
    if(cursor.displayed!=i.renderedLine)return;
    canvas.sungText(line.text,i.activeLyric,14,570,mix(theme.sub,theme.ink,i.inkFocus).alpha(ink),theme.accent.alpha(ink),
        reduce?Karaoke{}:line.karaoke(cursor.seconds),false,Left,lyrics.japanese(line.text)?FuriganaFace:0);
    for(int strip=0;strip<3;strip++){
        float h=reduce?8.f:4+2*i.inkFocus+rhythm.unit()*(10+5*float(std::cos(clock*6+strip*2)));
        canvas.box({r.x+strip*5,r.cy()-h*.5f,2.8f,h},2,theme.accent.alpha(ink));
    }
}
void App::setFlight(Id id,Rect from){
    if(upNext.open||upNext.lift.unit()>.001f)return;
    if(!artTransfer.active())artTransfer.place(from);
    flying=id;
    if(!artArc.active())artArc.jump(0);
    artArc.to(1);
    flight.to(1);request();
}
void App::advanceFlight(){
    if(upNext.open||upNext.lift.unit()>.001f){flying=0;return;}
    if(!flying||artRect.w<=0)return;
    if(flying!=current){flying=0;return;}
    bool running=artTransfer.follow(artRect,dt,spatial,reduce);
    tick(artArc,spatial);
    auto r=artTransfer.get();r.y-=std::min(42.f,r.h*.25f)*std::sin(artArc.unit()*std::numbers::pi_v<float>);
    cover(flying,r,std::min(r.w*.23f,26.f),true);
    moving|=running;
    if(!running&&!artArc.active())flying=0;
}
}
