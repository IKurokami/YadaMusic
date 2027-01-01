#include "ui/app.h"
#include "ui/player_stage.h"
#include "ui/home_motion.h"

namespace pm {
const App::UpNext::Pose* App::UpNext::origin(int slot,Id id)const{
    for(auto& p:previous)if(p.slot==slot&&p.id==id)return &p;
    return nullptr;
}
void App::UpNext::resetStage(){
    cursor=-1;track=0;takeoff={};incoming={};returning={};swipe={};shown.clear();previous.clear();
}
void App::UpNext::beginStage(Id current,int index,bool animate){
    if(!animate||swipe.destination!=current||swipe.slot!=index)swipe={};
    if(!animate){previous.clear();takeoff={};returning={};}
    else if(track!=current||cursor!=index){
        previous.swap(shown);
        auto source=origin(index,current);
        const bool reversing=returning.slot==index&&returning.id==current&&returning.live.w>0;
        takeoff=swipe.step?Rect{}:reversing?returning.live:source?source->art:Rect{};
        returning={};
        if(cursor>index&&track&&swipe.step<=0&&(track!=current||swipe.step<0)){
            returning.id=track;
            returning.slot=cursor;
            if(!swipe.step)returning.from=incoming;
        }
    }
    returning.target={};incoming={};
    track=current;cursor=index;shown.clear();
}

void App::toggleUpNext(bool show){
    if(!show)upNext.choose(UpNext::Upcoming);
    pendingTaskbarQueue=false;
    if(upNext.open&&!show)showStageControls();
    upNext.open=show;
    upNext.lift.to(show?1:0);
    if(show){
        upNext.recenter=true;
        trayRows={};
        flying=0;
    }
    request();
}

float App::queueFilters(float x,float y,float w){
    if(radioChips.empty())return y;
    auto& strip=upNext.filters;
    float total=0;
    std::array<float,24> localWidths;
    std::vector<float> overflowWidths;
    if(radioChips.size()>localWidths.size())overflowWidths.resize(radioChips.size());
    auto widths=overflowWidths.empty()?localWidths.data():overflowWidths.data();
    for(size_t i=0;i<radioChips.size();++i){
        const auto& chip=radioChips[i];
        widths[i]=std::clamp(canvas.text(chip.label,{0,0,500,34},13.5f,{},650)+26,55.f,std::max(55.f,w-88));
        total+=widths[i]+3;
    }
    bool overflow=total-3>w;
    Rect band{x,y,w-(overflow?73:0),38};
    strip.bounds(total-3-band.w,band.w,reduce);
    auto saved=hitClip;
    hitClip=upNext.chips=screen(band).intersect(saved);
    canvas.clip(band);
    float left=x-strip.get();
    for(size_t i=0;i<radioChips.size();++i){
        auto& chip=radioChips[i];
        Rect r{left,y+1,widths[i],36};
        left+=widths[i]+3;
        if(r.r()<=x||r.x>=band.r())continue;
        auto chipMotion=motion(r,upNext.open||upNext.lift.active()?upNext.lift.unit():1.f,
                              float(i),overflow?flow::Axis::X:flow::Axis::None);
        auto& n=node({A::QueueFilter,i},r,chip.label,chip.selected);
        float on=n.color.unit();
        auto ink=mix(theme.ink,theme.onAccent,on);
        auto b=r.inset(n.press.unit()*1.2f);
        auto vis=b.intersect(band);
        auto outline=groups::clipEnds(groups::ends(int(i),int(radioChips.size()),18.f,6.f+2*n.hover.unit()-2*n.press.unit()),
            r.x,r.r(),band.x,band.r(),18.f);
        groupCell(vis,outline,mix(theme.high,theme.accent,on),&n,ink,false);
        canvas.text(chip.label,b.inset(4),13.5f,ink,650,Mid);
        if(tuning==int(i)){
            auto dx=reduce?0.f:float(std::sin(clock*7))*b.w*.24f;
            canvas.box({b.cx()+dx-b.w*.16f,b.b()-5,b.w*.32f,3},2,ink);
            moving|=!reduce;
        }
    }
    canvas.unclip();hitClip=saved;
    if(overflow)connected({band.r()+5,y,68,38},{
        {{A::QueueScroll,0,-1},ic::chevron_left,L"Previous filters",false,Tone::Soft,false,1,strip.goal()<.1},
        {{A::QueueScroll,0,1},ic::chevron_right,L"More filters",false,Tone::Soft,false,1,strip.goal()>=strip.maximum()-.1}
    });
    return y+48;
}

QueueSections App::queueSections(bool tray)const{
    auto start=playback.sourceStart();
    if((together.guest()&&!together.status.music.queued)||start>=playback.queue.size())return {};
    return {int(start)-int(tray)};
}
void App::queueDivider(Rect r){
    if(screen(r).intersect(hitClip).h<=0)return;
    auto count=playback.queue.size()-playback.sourceStart();
    auto label=std::format(L"Autoplay · {}",count);
    auto& n=node({A::Text,0,218},r,label);
    n.status=L"After queued songs";
    canvas.icon(ic::queue_music,{r.x+6,r.y,23,r.h},17,theme.sub);
    canvas.text(label,{r.x+34,r.y,150,r.h},13,theme.sub,670);
    if(r.w>206)canvas.line(r.x+172,r.cy(),r.r()-12,r.cy(),1,theme.sub.alpha(.22f));
}
void App::UpNext::choose(Tab next){
    if(next==tab||next>Find)return;
    positions[tab]=list.get();
    direction=next>tab?1:-1;
    tab=next;tabPosition.to(next);arrival.jump(0);arrival.to(1);
    list.stop();restore=true;chips={};rows={};
    if(tab==Upcoming)recenter=false;
}
void App::updateQueueHistory(){
    if(recentRevision==trackRevision)return;
    // Merge the session order (including plays within the same second)
    // with the 100 most recent library entries. Never infer plays from queue slots.
    std::erase_if(recentQueue,[&](Id id){auto t=song(id);return !t||!t->last;});
    std::vector<std::pair<int64_t,Id>> past;
    for(auto id:all)if(auto t=song(id);t&&t->last)past.emplace_back(t->last,id);
    auto n=std::min<size_t>(100,past.size());
    std::partial_sort(past.begin(),past.begin()+n,past.end(),std::greater<>{});
    for(size_t i=0;i<n&&recentQueue.size()<100;++i)
        if(std::ranges::find(recentQueue,past[i].second)==recentQueue.end())recentQueue.push_back(past[i].second);
    recentRevision=trackRevision;
}
void App::replayQueued(Id id){
    if(!available(id)||together.guest()||shuffling||finishingQueue||!musicBatches.empty())return;
    const auto slot=playback.queue.empty()?0:playback.cursor+1;
    queueCollection({id},true);
    if(slot<playback.queue.size()&&playback.queue[slot]==id)moveTo(slot,0,true);
}
void App::queueResults(Rect view,Rect settingsButton){
    auto& tray=upNext;
    const bool find=tray.tab==UpNext::Find&&tray.input;
    if(find){
        auto& queryField=*tray.input;
        Rect box{view.x,view.y,view.w,37};
        auto& field=node(A::QueueFind,box,L"Search library");
        canvas.box(box,12,theme.high);
        canvas.icon(ic::search,{box.x+4,box.y,32,37},19,theme.sub);
        Rect line{box.x+36,box.y+2,box.w-75,33};
        if(queryField.contents.empty())canvas.text(L"Songs, artists, albums",line,14,theme.sub,500);
        if(queryField.bound()){
            auto caretX=canvas.edit(queryField.contents,line,theme.ink,theme.accent.alpha(.28f),theme.accent,
                queryField.lo,queryField.hi,queryField.active,queryField.composing(),GetFocus()==queryField.handle(),tray.textOffset);
            auto pos=screen(line);
            queryField.place({LONG(pos.x*scale),LONG((pos.cy()-11)*scale),LONG(pos.r()*scale),LONG((pos.cy()+12)*scale)},scale,caretX);
        }
        if(!queryField.contents.empty())button({A::QueueFind,1},{box.r()-37,box.y,37,37},ic::close,L"Clear search",{},theme.sub,17);
        field.hideTooltip=true;
        view.y+=45;view.h=std::max(1.f,view.h-45);
        if(tray.revision!=trackRevision||tray.term!=queryField.contents){
            tray.term=queryField.contents;tray.revision=trackRevision;
            tray.matches.clear();tray.scanned=0;tray.selection=0;tray.list.jump(0);tray.positions[tray.tab]=0;
        }
        if(tray.scanned<all.size()&&tray.matches.size()<100){
            const auto key=searchKey(trim(tray.term));
            auto end=std::min(tray.scanned+2048,all.size());
            while(tray.scanned<end&&tray.matches.size()<100){
                auto id=all[tray.scanned++];auto t=song(id);
                if(t&&(key.empty()||t->folded.contains(key)))tray.matches.push_back(id);
            }
            moving|=tray.scanned<all.size()&&tray.matches.size()<100;
        }
    }else updateQueueHistory();
    const auto& ids=find?tray.matches:recentQueue;
    auto& list=tray.list;
    constexpr float pitch=62;
    const int skip=!find&&!ids.empty()&&ids.front()==current?1:0;
    const auto count=int(ids.size())-skip;
    list.bounds(count*pitch-view.h,view.h,reduce);
    if(tray.restore){list.jump(tray.positions[tray.tab]);tray.restore=false;}
    auto saved=hitClip;
    hitClip=tray.rows=view.intersect(saved);
    canvas.clip(view);
    if(!count){
        auto hint=find?(tray.scanned<all.size()?L"Searching…":L"No songs found"):L"Your listening history will appear here";
        canvas.text(hint,view,14,theme.sub,540,Mid);
    }
    int first=std::max(0,int(list.get()/pitch));
    for(int i=first;i<count&&i<=first+int(view.h/pitch)+1;i++){
        auto id=ids[i+skip];auto t=song(id);if(!t)continue;
        auto row=playerStage::queueRow({view.x,view.y+i*pitch-list.get(),view.w,pitch-3},settingsButton);
        auto& n=node({A::QueueReplay,id,i},row,L"Play "+t->title+L" now");
        bool blocked=together.guest()||shuffling||finishingQueue||!musicBatches.empty();
        n.disabled=blocked;
        auto bg=find&&i==tray.selection?theme.tint:theme.low;
        canvas.box(row,12,mix(bg,theme.high,n.hover.unit()));
        state(n,row,12,theme.ink);
        Rect art{row.x+7,row.y+7,45,45};
        albumCard(n,id,{},art,9,0);
        float tools=row.w>=272?84.f:42.f;
        float width=row.w-71-tools;
        titleLine(n,t->title,{art.r()+10,row.y+7,width,23},14.5f,theme.ink,640,canvas.typography.song);
        canvas.text(t->artist,{art.r()+10,row.y+30,width,21},13,theme.sub,500);
        if(tools>42)button({A::AddNext,id,-1-i},{row.r()-84,row.cy()-20,40,40},ic::playlist_play,
                           L"Play next, "+t->title,{},theme.accent,21).disabled=together.guest();
        button({A::Append,id,-1-i},{row.r()-43,row.cy()-20,40,40},ic::add,
               L"Add to queue, "+t->title,{},theme.accent,22).disabled=together.guest();
    }
    if(auto thumb=scrollThumb(list,view.h,view.h,23.f,14.f);thumb.max>0)
        canvas.box({view.r()-3,view.y+thumb.offset,3,thumb.size},2,theme.sub.alpha(.46f));
    canvas.unclip();hitClip=saved;
}
void App::queueSheet(Rect area,size_t firstControl,bool pinnedPlayer,float minimal){
    auto& tray=upNext;
    float u=tray.lift.unit();
    const bool shared=tray.cursor>=0&&minimal>=.999f&&!renderingTaskbarPanel;
    float quiet=shared?0.f:minimal*(1-flow::smooth(u/.24f));
    float dx=pinnedPlayer?0.f:9*(1-u);
    const float extra=minimal*playerStage::queueSpace(area.h);
    tray.travel=std::max(1.f,area.h-61-extra);
    Rect body{area.x+dx,area.y+tray.travel*(1-u),area.w-2*dx,area.h};
    // The drawer runs to the player's edges, so the existing player mask
    // owns both lower corners. The narrower landscape tray floats on its own.
    const float radius=canvas.bigSur?10.f:26.f;
    auto freeEdge=flow::smooth(std::min(area.x-playerRect.x,playerRect.r()-area.r())/radius);
    Rect sheet=mix(Rect{area.x,body.y,area.w,area.b()-body.y},
                   Rect{body.x,body.y,body.w,std::lerp(56+extra,body.h,u)},freeEdge);
    auto saved=hitClip;
    // Lifting the sheet leaves Settings fixed, but hiding the entire tray
    // for inline lyrics moves both its paint and hit target over the lip.
    const bool pin=!renderingTaskbarPanel&&(!coverLyrics||stage.reveal.unit()<.36f)&&!appleLyrics()&&
                   (!canvas.bigSur||minimal>.5f);
    const Rect settingsButton=pin?Rect{playerRect.r()-53,area.b()-53,40,40}:Rect{};
    auto finish=[&]{
        hitClip=saved;
        if(!pin||settingsButton.y>=playerRect.b())return;
        hitClip=saved.intersect(playerRect);
        button({A::Nav,Id(Page::Settings)},settingsButton,ic::settings,L"Settings",
               theme.high.alpha(1-.62f*minimal),theme.ink,22,20,false,dest.page==Page::Settings);
        hitClip=saved;
    };
    hitClip=sheet.intersect(area).intersect(saved);
    scope=29;
    if(u>.01f){
        // Nothing covered by the tray should take focus or pointer events.
        for(size_t i=firstControl;i<visible.size();++i){
            auto& b=visible[i]->bounds;
            if(b.intersect(hitClip).w>0)b.h=std::clamp(body.y-b.y,0.f,b.h);
        }
    }
    const bool hideShortcut=renderingTaskbarPanel&&canvas.bigSur;
    float helpSlot=(shared||hideShortcut)?0.f:pin?48*(1-flow::smooth(u/.2f))*(1-minimal):48*(1-flow::smooth((quiet-.35f)/.65f));
    auto handle=tray.handle=Rect{sheet.x,sheet.y,body.r()-helpSlot-sheet.x,shared?37+10*u:61-24*quiet}.intersect(hitClip);
    auto& grip=node(A::QueueSheet,handle,tray.open?L"Collapse Up next":L"Expand Up next",tray.open);
    if(shared){
        // The preview heading is also the open list's handle.
        auto ink=mix(theme.sub,theme.ink,std::max(u,grip.hover.unit()));
        const bool hasNext=playback.cursor+1<playback.queue.size();
        auto label=tray.open?L"Play queue":hasNext?L"Up next":extendingRadio?L"Finding songs…":L"Play queue";
        canvas.text(label,{handle.x+6+7*u,handle.y,handle.w-54,handle.h},14+5*u,ink,650+int(60*u));
        canvas.rotatingIcon(ic::keyboard_arrow_up,{handle.r()-43,handle.y,34,handle.h},20,
                            ink.alpha(std::max(u,grip.hover.unit())),180*u);
        if(keyboard&&focus==grip.key)focusLayer(handle,9,theme.accent,2);
    }else{
        // One continuous, opaque surface. A rectangular hover/ripple would
        // separate the lip from the panel, including at fractional DPI.
        grip.hideTooltip=true;
        auto bg=mix(theme.surface,theme.high,.33f*(1-u)*freeEdge).alpha(1-quiet);
        if(renderingTaskbarPanel&&!canvas.solidMaterials)bg=bg.alpha(.28f+.51f*u);
        auto top=std::clamp(sheet.y-playerRect.y,0.f,radius),bottom=radius*freeEdge;
        // Bleed under the parent clip so fractional DPI never antialiases a
        // shared edge twice. The free-standing tray retains its own outline.
        auto bleed=1-freeEdge;
        canvas.box({sheet.x-bleed,sheet.y,sheet.w+2*bleed,sheet.h+bleed},{{top,top},{bottom,bottom}},bg);
        Rect lip{body.cx()-40,body.y-6,80,8};
        canvas.maskEdge(lip,true);canvas.box(lip,0,bg);canvas.unmask();
        canvas.box({body.cx()-16,body.y+1,32,3},2,keyboard&&focus==grip.key?theme.accent:theme.sub.alpha(.64f*(1-quiet)));
        auto next=playback.next();
        auto upcoming=next?song(playback.queue[*next]):nullptr;
        if(quiet>0){
            const auto& songs=playback.queue;
            const auto first=std::min(playback.cursor+1,songs.size());
            const float fade=flow::smooth((quiet-.43f)/.57f);
            const float pitch=std::clamp((extra+10)*.5f,36.f,49.f);
            auto label=first<songs.size()?L"Up next":extendingRadio?L"Finding songs…":L"Play queue";
            Rect head{handle.x+6,handle.y,handle.w-12,handle.h};
            auto ink=mix(theme.sub,theme.ink,grip.hover.unit());
            canvas.text(label,head,14,ink.alpha(fade),650);
            if(keyboard&&focus==grip.key)focusLayer(handle,9,theme.accent,2);
            // Use occurrence IDs, so two copies of the same recording still
            // jump to the correct point. The header retains the drawer gesture.
            for(size_t i=0;i<2&&first+i<songs.size()&&fade>0;++i){
                const auto slot=first+i;
                auto id=songs[slot];
                auto track=song(id);if(!track)continue;
                const float show=flow::smooth((fade-.16f*i)/(1-.16f*i));
                if(show<=.001f)continue;
                Rect row{head.x,head.b()+i*pitch+(reduce?0:8*(1-show)),head.w,pitch};
                row=playerStage::queueRow(row,settingsButton);
                auto& n=node({A::Jump,id,int(slot)},row,track->label());
                n.disabled=tray.open||show<.8f;
                n.hideTooltip=true;
                const float shift=reduce?0.f:n.hover.unit()*3-n.press.unit()*2;
                auto size=pitch-10;
                Rect art{row.x+shift,row.y+5,size,size};
                n.artwork=art;
                if(show<.999f)canvas.mask(row,0,show);
                cover(id,art,canvas.bigSur?6.f:size*.22f);
                const float left=art.r()+11;
                const float bylineWidth=head.w>320?row.w*.32f:0;
                titleLine(n,track->title,{left,row.y,row.r()-left-bylineWidth-14,pitch},15,mix(theme.ink,theme.accent,n.hover.unit()),620,canvas.typography.song);
                if(bylineWidth>0)canvas.text(track->artist,{row.r()-bylineWidth,row.y,bylineWidth,pitch},13.5f,theme.sub,500,Right);
                if(show<.999f)canvas.unmask();
                if(keyboard&&focus==n.key)focusLayer(row,8,theme.accent,2);
            }
            if(quiet>=.999f){finish();return;}
            canvas.mask(sheet,0,1-flow::smooth(quiet/.46f));
        }
        Rect caption{body.x+13,body.y+12,body.w-26-helpSlot,39};
        animatedIcon(grip,ic::queue_music,{caption.x,caption.y,32,39},21,theme.accent,true);
        canvas.text(tray.open?L"Play queue":L"Up next",{caption.x+35,caption.y,103,39},15.5f,theme.ink,710);
        auto subtitle=tray.open?std::format(L"{} / {}",playback.cursor+1,playback.queue.size()):
            upcoming?upcoming->title:extendingRadio?Str(L"Finding songs…"):Str(L"End of queue");
        const auto inset=tray.open?138.f:113.f;
        canvas.text(subtitle,{caption.x+inset,caption.y,caption.w-inset-35,39},13,theme.sub,540,tray.open?Right:Left);
        canvas.rotatingIcon(ic::keyboard_arrow_up,{caption.r()-31,caption.y,31,39},22,theme.accent,180*u);
        if(!pin&&!hideShortcut&&quiet<.46f)cornerButton({body.r()-48,body.y+8,40,40});
        if(quiet>0)canvas.unmask();
    }
    if(shared||(u>.001f&&quiet<.57f)){
        if(quiet>0)canvas.mask(sheet,0,1-flow::smooth(quiet/.57f));
        float x=body.x+13,y=body.y+57,w=body.w-26;
        if(shared)y=handle.b();
        else if(!pinnedPlayer){
            auto t=active();
            Rect nowRow{x,y,w,65};
            {
                auto cardMotion=motion(nowRow,u,0,flow::Axis::None);
                canvas.box(nowRow,canvas.bigSur?7:21,theme.tint);
                cover(current,{x+9,y+9,47,47},14);
                bool wide=w>=358;
                auto controls=wide?129.f:82.f;
                auto captionWidth=w-81-controls;
                canvas.text(t->title,{x+66,y+9,captionWidth,25},15,theme.onTint,690,Left,canvas.typography.song);
                canvas.text(roomCredit(playback.cursor,t->artist),{x+66,y+33,captionWidth,22},13,theme.onTint.alpha(.78f),520);
                Rect buttons{nowRow.r()-controls-9,y+11,controls,43};
                Part playToggle{A::Play,ic::play_arrow,playing?L"Pause":L"Play",playing,Tone::Play};
                Part nextTrack{A::Next,ic::skip_next,L"Next song",false,Tone::Track};
                if(wide)connected(buttons,{{A::Previous,ic::skip_previous,L"Previous song",false,Tone::Track},playToggle,nextTrack});
                else connected(buttons,{playToggle,nextTrack});
            }
            y+=75;
        }
        const float stripReveal=flow::smooth((u-.48f)/.52f);
        const float tabHeight=stripReveal*46;
        tick(tray.arrival,{315,.96});tick(tray.tabPosition,{390,.88});
        if(stripReveal>.001f){
            Rect strip{x,y,w,37};
            const int count=renderingTaskbarPanel?3:2;
            const auto anchor=queueSections(true).top(int(playback.cursor),62);
            const bool away=tray.tab==UpNext::Upcoming&&
                std::abs(tray.list.get()-std::min<double>(anchor,tray.list.maximum()))>61;
            tray.locate.to(away);tick(tray.locate,{380,.93});
            const auto locate=tray.locate.unit();
            const float width=(w-43*locate-6)/count;
            auto old=visible.size();
            {
                home::CellFade fade(canvas,strip,stripReveal);
                canvas.box({x,y,w-43*locate,37},18.5f,theme.low);
                canvas.box({x+3+width*tray.tabPosition.get(),y+3,width,31},16,theme.high);
                constexpr View names[]={L"Up next",L"History",L"Search"};
                for(int i=0;i<count;++i){
                    Rect cell{x+3+width*i,y+1,width,35};
                    auto& tab=node({A::QueueTab,Id(i)},cell,names[i],tray.tab==i);
                    state(tab,cell,17,theme.ink);
                    canvas.text(names[i],cell,width<82?12.5f:14.f,tray.tab==i?theme.ink:theme.sub,tray.tab==i?690:540,Mid);
                }
                if(locate>.05f){
                    auto icon=tray.list.get()>anchor?ic::keyboard_arrow_up:ic::keyboard_arrow_down;
                    button({A::QueueLocate,1},{x+w-37,y+5*(1-locate),37,37},icon,L"Back to now playing",
                        theme.tint.alpha(locate),theme.onTint.alpha(locate),22).disabled=!away;
                }
            }
            if(stripReveal<.86f)visible.resize(old);
            y+=tabHeight;
        }
        if(tray.tab!=UpNext::Upcoming&&stripReveal>.001f){
            auto view=Rect{x,y,w,std::max(1.f,(shared?area.b():body.b())-y)};
            const float reveal=tray.arrival.unit();
            {
                home::CellFade fade(canvas,view,stripReveal*reveal);
                queueResults(view.move((1-reveal)*tray.direction*18,0),settingsButton);
            }
            if(quiet>0)canvas.unmask();
            finish();return;
        }
        if(!shared)y=queueFilters(x,y,w);
        else if(!radioChips.empty()){
            float show=flow::smooth((u-.33f)/.67f);
            if(show>.001f){
                auto start=visible.size();
                canvas.mask({x,y,w,48.f*show},0,show);
                queueFilters(x,y,w);
                canvas.unmask();
                if(show<.9f){visible.resize(start);tray.chips={};}
            }
            y+=48*show;
        }
        constexpr float step=62;
        auto& list=tray.list;
        // The scroll range includes the space beside the gear. Reserving a
        // footer here would hide almost one whole song in the side player.
        const Rect view{x,y,w,std::max(1.f,(shared?area.b():body.b())-y)};
        // The pinned card already represents this occurrence. Leave other
        // copies of the same track in their original positions.
        int count=std::max(0,int(playback.queue.size())-1);
        int cursor=int(playback.cursor);
        auto sections=queueSections(true);
        const auto viewport=shared?std::max(1.f,area.h-47-46-(radioChips.empty()?0:48)):view.h;
        list.bounds(std::max(0.f,sections.top(count,step)+10-viewport),viewport,reduce);
        if(tray.restore){list.jump(tray.positions[UpNext::Upcoming]);tray.restore=false;}
        if((tray.recenter||(shared&&u==0&&!tray.open))&&!list.held()){
            auto target=cursor*step;
            if(shared||u<.85f||std::abs(target-list.get())>2*view.h)list.jump(target);
            else list.to(target);
            tray.recenter=false;
        }
        // At rest the two preview rows and the expanded list use the same
        // nodes. Only an open list can start a scroll, swipe or reorder.
        const auto clip=shared?Rect{body.x,y,body.w,view.h}:view;
        const auto exposed=clip.intersect(hitClip);
        if(!shared||u>.85f)tray.rows=view.intersect(hitClip);
        if(exposed.h>0){
            canvas.clip(clip);hitClip=exposed;
            const float pitch=std::clamp((extra+10)*.5f,36.f,49.f);
            const float anchor=sections.top(cursor,step);
            // A long scroll must not scrub through the entire library on close.
            // Exchange distant windows only when their rows are fully hidden.
            const bool distant=shared&&std::abs(list.get()-anchor)>viewport+step;
            const float windowAlpha=distant?flow::smooth(std::abs(u-.5f)*4):1.f;
            const float offset=!shared?list.get():distant?(u>.5f?list.get():anchor):
                               std::lerp(anchor,list.get(),u);
            int first=std::max(0,int(offset/step)-2);
            int end=std::min(count,first+int(view.h/step)+6);
            if(sections.split>=first&&sections.split<end&&(!shared||u>.01f)){
                float top=view.y+(sections.split+trayRows.divider.get())*step-offset;
                const bool between=shared&&sections.split==cursor+1;
                if(between)top+=(pitch-step)*(1-u);
                auto divider=playerStage::queueRow({x,top,w,QueueSections::gap},settingsButton);
                auto band=divider;
                if(between)band.h*=u;
                if(between)canvas.clip(band);
                {
                    home::CellFade fade(canvas,band,shared?u*windowAlpha:1.f);
                    queueDivider(divider);
                }
                if(between)canvas.unclip();
            }
            if(!count&&(!shared||u>.7f)){
                auto emptyRow=playerStage::queueRow({x,y,w,52},settingsButton);
                canvas.text(extendingRadio?L"Finding songs…":L"End of queue",emptyRow,14,theme.sub,570,Mid);
            }
            trayRows.first=first;trayRows.end=end;
            int held=heldQueueRow(false);
            auto draw=[&](int rowIndex,const UpNext::Pose* leaving=nullptr){
                auto i=leaving?cursor:rowIndex+(rowIndex>=cursor);
                auto id=playback.queue[i];
                auto track=song(id);if(!track)return;
                Rect row=leaving?leaving->row:Rect{x,queueRowTop(false,rowIndex,view,step,step-3),w,step-3};
                const int relative=rowIndex-cursor;
                const bool preview=shared&&relative>=0&&relative<2;
                const bool landing=shared&&i==tray.returning.slot&&id==tray.returning.id;
                float appear=1;
                if(leaving){
                    // A short flick can leave this row partly visible. Finish
                    // its exit from the last painted rect without a hit target.
                    const float phase=nowArt.unit();
                    row.y-=phase*std::lerp(pitch,step,u);
                    appear=(1-flow::smooth(tray.swipe.distance/.65f))*(1-flow::smooth(phase/.52f));
                }else if(shared){
                    // Interpolate the row geometry, not a screenshot of the list.
                    // Small stagger on the following rows, driven by the same
                    // reversible lift coordinate as the handle.
                    if(!preview){
                        float delay=std::min(.54f,.08f+.044f*std::abs(relative));
                        appear=flow::smooth((u-delay)/.38f);
                        if(appear<.001f)return;
                    }
                    row.y+=list.get()-offset;
                    if(preview){
                        const float gap=sections.offset(rowIndex)-sections.offset(cursor);
                        row.y+=((pitch-step)*relative-gap)*(1-u);
                        row.x-=7*(1-u);row.w+=14*(1-u);
                        row.h=std::lerp(pitch,step-3,u);
                    }else if(!reduce)row.y+=18*(1-appear);
                    // During a forward drag only the occurrence being picked up
                    // retreats. The other rows retain their positions on cancel.
                    if(!reduce&&artSwipe.x<0&&i==cursor+1&&held<0){
                        const float exit=flow::smooth(-artSwipe.get()/.65f);
                        appear*=1-exit;
                        row.y-=exit*std::lerp(pitch,step,u)*.55f;
                    }
                    if(!reduce&&(!tray.previous.empty()||tray.swipe.step)&&nowArt.unit()<1&&held<0){
                        const auto phase=nowArt.unit();
                        const auto prior=tray.origin(i,id);
                        if(landing){
                            // Reserve the final cell immediately, even when the
                            // outgoing cover was the last song in the queue.
                            appear*=flow::smooth((phase-.61f)/.36f);
                        }else if(prior){
                            // Make room for the returning sleeve before its
                            // caption appears, keeping adjacent rows together.
                            float progress=tray.returning.id?1-(1-phase)*(1-phase):phase;
                            row=mix(prior->row,row,progress);
                        }
                        else{
                            // History enters from above. Never slide it through
                            // the Autoplay divider or the first upcoming row.
                            row.y+=(relative<0?-1:1)*(1-phase)*(preview?pitch:step);
                            appear*=flow::smooth(phase*1.6f);
                        }
                    }
                }
                if(row.b()<view.y||row.y>view.b()||(!landing&&appear<=.001f))return;
                if(!leaving)row=playerStage::queueRow(row,settingsButton);
                const auto entering=tray.arrival.unit();
                row.x-=(1-entering)*18;
                home::CellFade fade(canvas,clip,appear*windowAlpha*entering);
                auto rowMotion=motion(row,u,float(rowIndex-first+1),flow::Axis::Y,shared||held>=0);
                QueueReveal swipe(*this,row,id,i,true,!leaving);
                bool earlier=i<cursor;
                auto& n=node({A::Jump,id,i},row,L"Queue, "+track->title+L" · "+track->artist);
                LiftOrigin origin(*this,n);
                auto ink=earlier?theme.sub:theme.ink;
                auto fill=earlier?mix(theme.surface,theme.low,.55f):theme.low;
                if(shared){
                    n.hideTooltip=true;
                    n.disabled=leaving||(tray.open&&u<.75f)||(!tray.open&&u>.1f)||appear*windowAlpha<.8f;
                    fill=mix(theme.surface,theme.ink,dark?.065f:.045f).alpha(.75f*u);
                }
                auto lift=rowIndex==held?1.f:rowIndex==trayRows.raised?trayRows.emphasis.unit():0.f;
                if(lift>0){
                    if(!season::festive())canvas.box(row.move(0,4*lift).inset(-2*lift),17,Color::rgb(0x080816).alpha(.18f*lift));
                    fill=mix(fill,theme.tint,lift);
                }
                int base=sections.offset(rowIndex)?sections.split:0;
                int limit=sections.split>=0&&rowIndex<sections.split?sections.split:count;
                auto ends=groups::clipEnds(groups::ends(rowIndex-base,limit-base,18,5,std::max(lift,swipe.lift)),
                    row.y,row.b(),view.y,view.b(),18);
                if(shared&&preview&&u<.001f){
                    if(keyboard&&focus==n.key)focusLayer(row,8,theme.accent,2);
                }else groupCell(row,ends,fill,&n,ink);
                const float unfold=preview?u:1.f;
                const float edge=std::lerp(pitch-10,45.f,unfold);
                const float shift=reduce?0.f:(1-unfold)*(n.hover.unit()*3-n.press.unit()*2);
                Rect art{row.x+7*unfold+shift,row.cy()-edge*.5f,edge,edge};
                if(shared){
                    if(auto from=tray.origin(i,id);from&&nowArt.unit()<1&&!reduce&&held<0){
                        const float size=std::lerp(from->art.w,art.w,nowArt.unit());
                        art=art.center(size,size);
                    }
                    if(!leaving)tray.shown.push_back({i,id,row,art});
                }
                const float corner=canvas.bigSur?6:std::lerp(edge*.22f,12.f,unfold);
                if(landing&&art.y>=exposed.y&&art.b()<=exposed.b()){
                    // A single copy of the cover is drawn above the queue mask.
                    tray.returning.target=art;
                    tray.returning.radius=corner;
                    n.artwork=screen(art).intersect(hitClip);
                }else albumCard(n,id,{},art,corner,0);
                if(earlier){
                    canvas.box(art,canvas.bigSur?6:12,Color::rgb(0x000000).alpha(.46f));
                    animatedIcon(n,ic::history,art,21,Color::rgb(0xffffff));
                }
                const bool tools=renderingTaskbarPanel&&tray.open&&!together.guest()&&u>.95f;
                float timeSpace=tools?0:flow::smooth((row.w-210)/52)*unfold;
                if(tools){
                    bool locked=shuffling||finishingQueue||!musicBatches.empty();
                    connected({row.r()-85,row.cy()-20,82,40},{
                        {{A::QueueRaise,id,i},ic::playlist_play,L"Play next",false,Tone::Row,false,1,locked||i==cursor+1},
                        {{A::QueueDrop,id,i},ic::close,L"Remove from queue",false,Tone::Row,false,1,locked}
                    });
                }
                const float rightCredit=preview&&body.w-12>320?row.w*.32f:0;
                const float left=art.r()+11;
                const float captionWidth=std::max(1.f,row.r()-left-std::lerp(14.f+rightCredit,10.f,unfold)-51*timeSpace-(tools?83:0));
                auto title=Rect{left,std::lerp(row.cy()-12,row.y+7,unfold),captionWidth,24};
                titleLine(n,track->title,title,15-.5f*unfold,
                          mix(ink,theme.accent,n.hover.unit()*(1-unfold)),620+int(30*unfold),canvas.typography.song);
                // The collapsed preview draws the artist directly.
                View by=track->artist;
                if(together.status.live||(unfold>0&&!earlier&&size_t(i)<playback.sourceStart())){
                    n.status=roomCredit(i,track->artist);
                    if(!earlier&&size_t(i)<playback.sourceStart())
                        n.status=n.status.empty()?L"Queued":L"Queued · "+n.status;
                    by=n.status;
                }
                if(rightCredit>0&&unfold<1)
                    canvas.text(track->artist,{row.r()-rightCredit,row.y,rightCredit,row.h},13.5f,
                                theme.sub.alpha(1-flow::smooth(unfold/.48f)),500,Right);
                if(unfold>0)canvas.text(by,{left,row.y+30,captionWidth,21},13,
                                         theme.sub.alpha(flow::smooth((unfold-.18f)/.82f)),510);
                if(track->duration>0&&timeSpace>0)
                    canvas.text(timeText(track->duration),{row.r()-59,row.y,47,row.h},12.5f,theme.sub.alpha(timeSpace),530,Right);
            };
            if(shared&&tray.swipe.step>0&&cursor>0&&nowArt.unit()<.52f&&held<0){
                if(auto prior=tray.origin(cursor,current)){
                    auto controls=visible.size();
                    draw(cursor,prior);
                    visible.resize(controls);
                }
            }
            int raised=held>=0?held:trayRows.raised;
            for(int i=first;i<end;++i)if(i!=raised)draw(i);
            if(raised>=0&&raised<count)draw(raised);
            // Only the narrow scrollbar track ends above Settings.
            float railHeight=view.h;
            if(pin&&view.r()>settingsButton.x-6)
                railHeight=std::clamp(settingsButton.y-6-view.y,0.f,view.h);
            if(auto thumb=scrollThumb(list,railHeight,viewport,23.f,14.f);thumb.max>0&&(!shared||u>.65f))
                canvas.box({view.r()-3,view.y+thumb.offset,3,thumb.size},2,theme.sub.alpha(.43f*(shared?u:1.f)));
            canvas.unclip();
        }
        if(quiet>0)canvas.unmask();
    }
    finish();
}
}
