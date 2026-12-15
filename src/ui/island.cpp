#include "ui/app.h"
#include <numbers>
namespace pm {
namespace {
constexpr UINT hoverTimer=11, releaseTimer=12, announcementTimer=13;
constexpr double leadTime=8;
constexpr float rowHeight=51;
float saturate(float x){return std::clamp(x,0.f,1.f);}
}
void App::islandPointer(float x,float y,bool leaving){
    auto& i=island;
    if(!initialized||modal||shade.visible()||pages.visible()||drag.active)return;
    bool inside=!leaving&&(i.home.inset(-3).has(x,y)||i.shell.inset(-5).has(x,y));
    bool eligible=i.presenting()||i.mode==IslandMode::Rest||x<i.bar.x+45;
    if(inside&&!reduce)request();
    if(inside&&clock>=i.holdOff&&eligible){
        i.leaveAt=0;KillTimer(hwnd,releaseTimer);
        if(!i.hover&&!i.hoverAt&&!searchFocus&&!touching){
            i.hoverAt=now()+.205;SetTimer(hwnd,hoverTimer,210,nullptr);
        }
    }else if(!inside||!eligible){
        i.hoverAt=0;KillTimer(hwnd,hoverTimer);
        if(i.hover&&!i.leaveAt){
            i.leaveAt=now()+.145;SetTimer(hwnd,releaseTimer,150,nullptr);
        }
        if(i.holdOff)i.holdOff=0;
    }
}
void App::dismissSearch(){
    auto& i=island;
    KillTimer(hwnd,14);suggestionRequest.request_stop();remoteSuggestions={};
    if(searchFocus)lostFocus();
    i.hover=false;i.hoverAt=i.leaveAt=0;i.holdOff=now()+.65;
    i.choice=-1;i.dirty=true;
    KillTimer(hwnd,hoverTimer);KillTimer(hwnd,releaseTimer);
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
        if(!available(id))return;
        auto& t=tracks.at(id);
        if(!key.empty()&&!t.folded.contains(key))return;
        out.push_back({t.title,t.artist,id});
    };
    const auto& candidates=key.empty()&&!quick.empty()?quick:all;
    auto& matches=remoteSuggestions.matches;
    auto limit=remoteSuggestions.terms.empty()&&matches.empty()?5u:2u;
    for(Id id:candidates){take(id);if(out.size()>=limit)break;}
    auto termLimit=5-std::min<size_t>(2,matches.size());
    for(auto& term:remoteSuggestions.terms){
        if(out.size()>=termLimit)break;
        if(!std::ranges::any_of(out,[&](auto& entry){return searchKey(entry.label)==searchKey(term);}))
            out.push_back({term,L"YouTube Music",0,false,true});
    }
    for(size_t j=0;j<matches.size()&&out.size()<5;++j){
        auto& match=matches[j];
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
    if(s.match>=0){
        if(size_t(s.match)>=remoteSuggestions.matches.size()||editor.composing())return;
        auto hit=remoteSuggestions.matches[s.match];
        if(!hit.valid()||s.label!=hit.title)return;
        dismissSearch();
        if(hit.track()){
            if(auto id=rememberMusic(hit)){start({id});extendRadio(-1,true);}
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
    if(auto link=yt::parseLink(value)){
        dismissSearch();query.clear();expanded=false;openMusic({yt::Page::Details,{},*link});
        return;
    }
    if(origin.w<=0)origin=textBox.w>0?textBox:Rect{i.bar.x+48,i.bar.y,i.bar.w-98,i.bar.h};
    if(textOffset>0&&searchFocus){origin.x-=textOffset;origin.w+=textOffset;}
    i.title.launch(origin,15,500);
    dismissSearch();
    i.submitted=query=value;
    auto k=searchKey(value);
    std::erase_if(i.history,[&](const Str& s){return searchKey(s)==k;});
    i.history.insert(i.history.begin(),value);
    if(i.history.size()>10)i.history.resize(10);
    i.dirty=true;expanded=false;
    if(dest.page!=Page::Search)open({Page::Search,Tab::Songs,value,{},false});
    else{dest.title=value;dest.music.reset();loadMusic();scroll.reset();canScroll=false;libraryDirty=true;}
    for(auto& row:arrivals){if(!row.active())row.jump(0);row.to(1);}
    request();
}
void App::islandMotion(){
    auto& i=island;
    float w=canvas.w();
    TitleBar toolbar{w};
    i.home=toolbar.home();
    bool wasOpen=i.presenting();
    if(modal||touching||shade.visible()||pages.visible())i.hover=false;
    if(i.hoverAt&&clock>=i.hoverAt){
        i.hoverAt=0;i.hover=!searchFocus&&!modal&&!touching&&i.bar.inset(-6).has(mx,my)&&
            (i.mode==IslandMode::Rest||mx<i.bar.x+45);
        i.dirty=true;
    }
    if(i.leaveAt&&clock>=i.leaveAt){i.leaveAt=0;i.hover=false;}
    auto before=i.mode;
    auto track=active();
    int line=track?lyrics.index(position+track->offset*.001):-1;
    bool displayLyrics=playing&&line>=0&&line<int(lyrics.lines.size())&&!lyrics.lines[line].text.empty();
    double remaining=length-position-fx.fade;
    Id next=0;
    if(playing&&remaining<=leadTime&&remaining>-.25&&playback.repeat!=2&&!playback.queue.empty()){
        if(auto upcoming=playback.next())next=playback.queue[*upcoming];
    }
    i.mode=IslandPriority{searchFocus,i.hover,clock<toastUntil&&!toast.empty(),importing>0||lookup,
          track&&clock<i.announceUntil,available(next),displayLyrics,playing&&track}.resolve();
    if(modal||(dest.page==Page::Search&&!query.empty()&&!i.presenting()&&i.mode!=IslandMode::Notice))
        i.mode=IslandMode::Rest;
    if(i.presenting())refreshSuggestions();
    if(!wasOpen&&i.presenting())i.energyUntil=clock+2.5;
    bool switched=before!=i.mode||i.preview!=next||i.lastTrack!=current||i.index!=line;
    if(switched){
        if(!i.change.active())i.change.jump(0);
        i.change.to(1);i.preview=next;i.lastTrack=current;i.index=line;
        cachedFrame=false;
    }
    const bool compact=!i.presenting()&&i.mode!=IslandMode::Rest;
    float px=i.home.has(mx,my)?std::clamp((mx-i.home.cx())/i.home.w,-.5f,.5f):0;
    float py=i.home.has(mx,my)?std::clamp((my-i.home.cy())/i.home.h,-.5f,.5f):0;
    i.pointerX.to(!searchFocus&&!reduce?px*6:0);
    i.pointerY.to(!searchFocus&&!reduce?py*4:0);
    i.depth.to(searchFocus);i.compact.to(compact);i.open.to(i.presenting());
    i.emphasis.to(searchFocus?1:i.hover?.66:0);
    i.lighting.to(searchFocus?.98:i.hover?.62:compact?.28:.085);
    tick(i.pointerX,spatial,.025);tick(i.pointerY,spatial,.025);tick(i.open,spatial);
    tick(i.depth,slow);tick(i.emphasis,spatial);tick(i.lighting,slowEffect);
    tick(i.compact,spatial);tick(i.change,spatial);
    tick(i.yPull,spatial,.02);
    float strength=i.emphasis.unit();
    if(!reduce&&i.presenting()&&i.energyUntil>clock){i.phase+=dt*.96;moving=true;}
    rhythm.to(playing&&!reduce?std::min(1.f,audio->rms.load()*4.4f):0);
    rhythm.step(dt,slowEffect,reduce,.003);
    // Move the two edges together as focus or playback supersedes a notice.
    // Retargeting the existing geometry spring avoids two stacked springs
    // stalling on a short hover or snapping when the window changes width.
    auto wanted=i.mode==IslandMode::Rest?i.home:toolbar.expanded(searchFocus);
    wanted=wanted.move(i.pointerX.get(),i.pointerY.get());
    wanted.y-=3*strength+3*i.compact.unit();
    wanted.h+=9*strength+6*i.compact.unit();
    i.bar=wanted;
    auto amount=std::min(i.suggestions.size(),size_t(5));
    const float extra=amount?float(amount)*rowHeight+50:92.f;
    wanted.h+=extra*i.open.unit()+std::clamp(i.yPull.get(),-40.f,65.f);
    wanted.h=std::max(i.bar.h,wanted.h);
    moving|=i.geometry.follow(wanted,dt,{940,.86},reduce);
    i.shell=i.geometry.get();
    i.shell.x=std::clamp(i.shell.x,TitleBar::left,std::max(TitleBar::left,i.home.x+5));
    i.shell.w=std::clamp(i.shell.w,100.f,toolbar.right()-i.shell.x);
    i.bar.x=i.shell.x;i.bar.y=i.shell.y;i.bar.w=i.shell.w;
    i.bar.h=std::min(i.shell.h,i.bar.h);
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
void App::drawIsland(){
    auto& i=island;
    auto r=i.shell,top=i.bar;
    bool open=i.presenting();
    if(r.w<80)return;
    auto tint=mix(theme.surface,theme.low,.10f*i.open.unit());
    float emphasis=i.emphasis.unit();
    float reveal=i.open.unit();
    float shadow=i.depth.unit();
    if(shadow>.001f)canvas.box({0,0,canvas.w(),canvas.h()},0,Color::rgb(0x08131d).alpha((dark?.19f:.12f)*shadow));
    auto detailInk=mix(theme.sub,theme.ink,.54f);
    if(searchFocus){
        blockBelow();node(A::DismissSearch,{0,0,canvas.w(),canvas.h()},L"Dismiss search");
    }
    scope=11;hitClip={0,0,canvas.w(),canvas.h()};
    auto& search=node(A::Search,top,L"Search music",searchFocus);
    search.edit=true;
    float corner=std::min(std::min(r.w,r.h)*.5f,std::lerp(top.h*.5f,32.f,reveal));
    Lens lens{corner,reduce?0:i.lighting.unit(),float(i.phase),rhythm.unit(),mx,my};
    bool submit=!query.empty()&&open&&top.w>265;
    // Share the exact animated contour between optics and content masking.
    canvas.glass(r,tint.alpha(std::lerp(.26f,.57f,reveal)),lens);
    if(keyboard&&focus==search.key)canvas.box(r.inset(-1.5f),corner+1,theme.accent,2);
    canvas.mask(r,corner);
    Rect icon{top.x+9+emphasis*4,top.y,32,top.h};
    canvas.icon(ic::search,icon,23+2*emphasis,open?theme.accent:theme.sub);
    Rect area{top.x+48+emphasis*5,top.y,top.w-100-emphasis*8,top.h};
    bool context=!open&&i.mode!=IslandMode::Rest;
    if(context){
        auto note=i.mode==IslandMode::Notice,busy=i.mode==IslandMode::Loading;
        bool coming=i.mode==IslandMode::Upcoming;
        bool lyric=i.mode==IslandMode::Lyric;
        Id id=coming?i.preview:current;
        auto track=song(id);
        float left=top.x+47,right=top.r()-10;
        float amount=i.change.unit();
        if(note||busy){
            float x=left;
            Rect badge{x,top.cy()-14,28,28};
            canvas.organic(badge,note&&i.problem?theme.red:theme.tint,amount,busy&&!reduce?float(std::fmod(clock*75,360)):24*amount);
            canvas.icon(busy?ic::cloud_download:i.problem?ic::error:ic::check,badge,17,note&&i.problem?theme.surface:theme.onTint,true);
            View label=note?View(toast):lookup?View(L"Finding lyrics…"):View(L"Adding music…");
            canvas.text(label,{x+36,top.y+(1-amount)*9,right-x-66,top.h},13.5f,theme.ink,620,Left,0,true);
            if(note)button({A::DismissSearch,1},{right-29,top.cy()-17,34,34},ic::close,L"Dismiss notification",{},theme.sub,18);
            if(busy&&!reduce)moving=true;
        }else if(track){
            if(top.w>335){
                Rect transport{right-84,top.cy()-19,84,38};
                connected(transport,{
                    {A::IslandPlay,playing?ic::pause:ic::play_arrow,playing?L"Pause playback":L"Resume playback",false,Tone::Glass,false,1,false,true},
                    {A::IslandNext,ic::skip_next,L"Skip song",false,Tone::Glass,false,1,false,true}});
                right=transport.x-9;
            }
            if(lyric&&i.index>=0){
                i.activeLyric={left+21,top.y+(1-amount)*9,right-left-21,top.h};
                auto& line=lyrics.lines[i.index].text;
                auto& n=node(A::IslandLyrics,{left,top.y,right-left,top.h},L"View synced lyrics");
                // The hit area spans the whole middle of the pill. Keep feedback
                // on its ink, never fill this invisible input rectangle.
                i.inkFocus=std::max(n.hover.unit(),keyboard&&focus==n.key?1.f:0.f);
                i.activeLyric.x+=1.4f*n.press.unit();
                i.drawnWidth=canvas.text(line,i.activeLyric,14,{},570);
                if(keyboard&&focus==n.key)canvas.box(r.inset(2),corner-2,theme.accent,1.6f);
                i.indicator={left,top.cy()-11,16,22};
                i.renderedLine=i.index;
            }else{
                i.art={left,top.cy()-17,34,34};cover(id,i.art,10);
                auto& n=node(coming?A::ShowUpcoming:A::IslandLyrics,{left,top.y,right-left,top.h},coming?L"Open upcoming queue":L"Show lyrics");
                if(keyboard&&focus==n.key)canvas.box(r.inset(2),corner-2,theme.accent,1.6f);
                float x=left+42;
                float offset=(1-amount)*8;
                canvas.text(track->title,{x,top.cy()-19+offset,right-x,21},14,mix(theme.ink,theme.accent,n.hover.unit()),700);
                Str description=coming?std::format(L"Up next in {}s  ·  {}",std::max(1,int(std::ceil(length-position-fx.fade))),track->artist):track->artist;
                canvas.text(description,{x,top.cy()+1+offset,right-x,18},12,detailInk,550);
                if(coming)i.indicator={x,top.b()-5,right-x,3};
            }
        }
    }else{
        area.w-=submit?41.f:0;
        if(searchFocus){
            if(query.empty())canvas.text(area.w>285?L"Search YouTube Music or your library":L"Search music",area.move(2,0),15,detailInk,520);
            editField(area,query,A::Search,true);
        }else if(!query.empty())canvas.text(query,area,15,theme.ink,500);
        else canvas.text(top.w>308?L"Search songs, artists, albums":L"Search",area,15,theme.sub,490);
        if(!query.empty()){
            button(A::ClearSearch,{top.r()-(submit?87.f:43.f),top.cy()-18,36,36},ic::close,L"Clear search",{},theme.sub,20);
            if(submit)button(A::SubmitSearch,{top.r()-46,top.cy()-18,36,36},ic::arrow_forward,L"Search now",theme.accent,theme.onAccent,20);
        }else if(top.w>310){
            Rect hint{top.r()-65,top.cy()-13,52,26};
            canvas.box(hint,9,theme.ink.alpha(.06f));
            canvas.text(searchFocus?L"Esc":L"Ctrl K",hint,12,theme.sub,615,Mid);
        }
    }
    if(r.h-top.h>1&&reveal>.001f){
        auto clip=Rect{r.x+5,top.b(),r.w-10,r.h-top.h-5};
        canvas.clip(clip);hitClip=clip;
        canvas.box({r.x+22,top.b(),r.w-44,1},0,theme.ink.alpha(.11f*reveal));
        float y=top.b()+6;
        canvas.text(query.empty()?L"Suggested for you":L"Search suggestions",{r.x+23,y,r.w-90,30},13,detailInk.alpha(reveal),650);
        if(!i.history.empty()&&open)button(A::ForgetSearch,{r.r()-51,y-1,34,32},ic::history,L"Clear recent searches",{},theme.sub,18);
        y+=32;
        if(i.suggestions.empty())canvas.text(query.empty()?L"Add music to get suggestions":L"Press Enter to see all results",
            {r.x+23,y,r.w-45,39},14,detailInk,520);
        for(size_t index=0;index<i.suggestions.size()&&index<i.rows.size();index++){
            auto& item=i.suggestions[index];float u=i.rows[index].unit();
            Rect hit{r.x+11,y+index*rowHeight,r.w-22,rowHeight-3};
            if(hit.y>=clip.b()||u<.01f)continue;
            Rect line=hit.move(0,-14*(1-u));
            bool selected=int(index)==i.choice;
            // Protect the lettering on busy covers without filtering the scene.
            float tx=line.x+56;
            if(!selected){
                auto measure=[&](View text,float size,int weight){
                    return canvas.text(text,{0,0,line.w-99,22},size,{},weight);
                };
                float width=std::min(line.w-99,std::max(measure(item.label,14.5f,630),measure(item.sub,12.5f,550)));
                canvas.glow(line.center(2*width+91,87).move(tx+width*.5f-line.cx(),0),theme.surface.alpha(.52f*u));
            }
            if(open&&u>.38f){
                auto label=item.match>=0?item.label+L" · "+item.sub:item.label;
                auto& n=node({A::Suggestion,item.track,int(index)},hit,label,selected);
                if(selected)canvas.box(hit,17,theme.tint);
                state(n,hit,17,theme.ink);
                if(n.key==focus)i.anchor=hit;
            }
            Rect thumb{line.x+10,line.cy()-17,34,34};
            if(item.track)cover(item.track,thumb.inset(3*(1-u)),11);
            else if(item.match>=0&&size_t(item.match)<remoteSuggestions.matches.size()){
                auto& suggestion=remoteSuggestions.matches[item.match];
                canvas.icon(suggestion.track()?ic::play_circle:suggestion.kind==yt::Kind::Channel?ic::person:ic::album,
                    thumb,21,theme.sub.alpha(u));
            }else canvas.icon(item.recent?ic::history:ic::search,thumb,21,theme.sub.alpha(u));
            canvas.text(item.label,{tx,line.cy()-20,line.w-99,22},14.5f,theme.ink.alpha(u),630);
            canvas.text(item.sub,{tx,line.cy()+1,line.w-99,19},12.5f,detailInk.alpha(u),550);
            canvas.icon(ic::arrow_forward,{line.r()-38,line.y,28,line.h},19,detailInk.alpha(u));
        }
        canvas.unclip();
    }
    canvas.unmask();
    hitClip={0,0,canvas.w(),canvas.h()};
}
void App::islandOverlay(){
    auto& i=island;
    if(i.indicator.w<=0)return;
    auto r=i.indicator;
    if(i.mode==IslandMode::Upcoming){
        float f=1-saturate(float((length-position-fx.fade)/leadTime));
        canvas.box(r,2,theme.high);r.w*=f;canvas.box(r,2,theme.accent);return;
    }
    if(i.mode!=IslandMode::Lyric||i.renderedLine<0||i.renderedLine>=int(lyrics.lines.size())||!active())return;
    auto& line=lyrics.lines[i.renderedLine];
    double end=i.renderedLine+1<int(lyrics.lines.size())?lyrics.lines[i.renderedLine+1].time:length;
    double time=position+(active()->offset+lyrics.offset)*.001;
    canvas.sungText(line.text,i.activeLyric,14,570,mix(theme.sub,theme.ink,i.inkFocus),theme.accent,
        reduce?0:line.progress(time,end),false);
    for(int strip=0;strip<3;strip++){
        float h=reduce?8.f:4+2*i.inkFocus+rhythm.unit()*(10+5*float(std::cos(clock*6+strip*2)));
        canvas.box({r.x+strip*5,r.cy()-h*.5f,2.8f,h},2,theme.accent);
    }
}
void App::searchHeading(){
    auto& i=island;
    auto target=Rect{mainRect.x+26,mainRect.y+22,mainRect.w-110,44};
    float size=mainRect.w>570?31.f:26.f;
    if(i.title.advance(target,size,725,dt,reduce))moving=true;
    if(!i.title.flying)canvas.text(i.submitted.empty()?View(L"Search"):View(i.submitted),target,size,theme.ink,725,Left,0,false,-size*.015f);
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
