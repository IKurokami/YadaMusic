#include "ui/app.h"

namespace pm {
void App::toggleUpNext(bool show){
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
    std::vector<float> widths;
    for(auto& chip:radioChips){
        auto width=std::clamp(canvas.text(chip.label,{0,0,500,34},13.5f,{},650)+26,55.f,w-88);
        widths.push_back(width);total+=width+3;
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
void App::queueSheet(Rect area,size_t firstControl,bool pinnedPlayer){
    auto& tray=upNext;
    float u=tray.lift.unit();
    float dx=pinnedPlayer?0.f:9*(1-u);
    tray.travel=std::max(1.f,area.h-61);
    Rect body{area.x+dx,area.y+tray.travel*(1-u),area.w-2*dx,area.h};
    // The drawer runs to the player's edges, so the existing player mask
    // owns both lower corners. The narrower landscape tray floats on its own.
    const float radius=canvas.bigSur?10.f:26.f;
    auto freeEdge=flow::smooth(std::min(area.x-playerRect.x,playerRect.r()-area.r())/radius);
    Rect sheet=mix(Rect{area.x,body.y,area.w,area.b()-body.y},
                   Rect{body.x,body.y,body.w,56+u*(body.h-56)},freeEdge);
    auto saved=hitClip;
    hitClip=sheet.intersect(area).intersect(saved);
    scope=29;
    if(u>.01f){
        // Nothing covered by the tray should take focus or pointer events.
        for(size_t i=firstControl;i<visible.size();++i){
            auto& b=visible[i]->bounds;
            if(b.intersect(hitClip).w>0)b.h=std::clamp(body.y-b.y,0.f,b.h);
        }
    }
    constexpr float helpSlot=48;
    auto handle=tray.handle=Rect{sheet.x,sheet.y,body.r()-helpSlot-sheet.x,61}.intersect(hitClip);
    auto& grip=node(A::QueueSheet,handle,tray.open?L"Collapse Up next":L"Expand Up next",tray.open);
    // One continuous, opaque surface. A rectangular hover/ripple would
    // separate the lip from the panel, including at fractional DPI.
    grip.hideTooltip=true;
    auto bg=mix(theme.surface,theme.high,.33f*(1-u)*freeEdge);
    if(renderingTaskbarPanel&&!canvas.solidMaterials)bg=bg.alpha(.28f+.51f*u);
    auto top=std::clamp(sheet.y-playerRect.y,0.f,radius),bottom=radius*freeEdge;
    // Bleed under the parent clip so fractional DPI never antialiases a
    // shared edge twice. The free-standing tray retains its own outline.
    auto bleed=1-freeEdge;
    canvas.box({sheet.x-bleed,sheet.y,sheet.w+2*bleed,sheet.h+bleed},{{top,top},{bottom,bottom}},bg);
    Rect lip{body.cx()-40,body.y-6,80,8};
    canvas.maskEdge(lip,true);canvas.box(lip,0,bg);canvas.unmask();
    canvas.box({body.cx()-16,body.y+1,32,3},2,keyboard&&focus==grip.key?theme.accent:theme.sub.alpha(.64f));
    Rect caption{body.x+13,body.y+12,body.w-26-helpSlot,39};
    animatedIcon(grip,ic::queue_music,{caption.x,caption.y,32,39},21,theme.accent,true);
    canvas.text(L"Up next",{caption.x+35,caption.y,90,39},15.5f,theme.ink,710);
    auto next=playback.next();
    auto upcoming=next?song(playback.queue[*next]):nullptr;
    auto subtitle=tray.open?(together.guest()?std::format(L"{} / {}",playback.cursor+1,playback.queue.size()):
        std::format(L"{} queued",playback.pending())):
        upcoming?upcoming->title:extendingRadio?Str(L"Finding songs…"):Str(L"End of queue");
    canvas.text(subtitle,{caption.x+113,caption.y,caption.w-148,39},13,theme.sub,540,tray.open?Right:Left);
    canvas.rotatingIcon(ic::keyboard_arrow_up,{caption.r()-31,caption.y,31,39},22,theme.accent,180*u);
    cornerButton({body.r()-helpSlot,body.y+8,40,40});
    if(u>.001f){
        float x=body.x+13,y=body.y+57,w=body.w-26;
        if(!pinnedPlayer){
            auto t=active();
            Rect nowRow{x,y,w,65};
            {
                auto cardMotion=motion(nowRow,u,0,flow::Axis::None);
                canvas.box(nowRow,canvas.bigSur?7:21,theme.tint);
                cover(current,{x+9,y+9,47,47},14);
                bool wide=w>=358;
                auto controls=wide?129.f:82.f;
                auto captionWidth=w-81-controls;
                canvas.text(t->title,{x+66,y+9,captionWidth,25},15,theme.onTint,690);
                canvas.text(roomCredit(playback.cursor,t->artist),{x+66,y+33,captionWidth,22},13,theme.onTint.alpha(.78f),520);
                Rect buttons{nowRow.r()-controls-9,y+11,controls,43};
                Part playToggle{A::Play,ic::play_arrow,playing?L"Pause":L"Play",playing,Tone::Play};
                Part nextTrack{A::Next,ic::skip_next,L"Next song",false,Tone::Track};
                if(wide)connected(buttons,{{A::Previous,ic::skip_previous,L"Previous song",false,Tone::Track},playToggle,nextTrack});
                else connected(buttons,{playToggle,nextTrack});
            }
            y+=75;
        }
        y=queueFilters(x,y,w);
        constexpr float step=62;
        auto& list=tray.list;
        auto view=Rect{x,y,w,std::max(1.f,body.b()-y)};
        // The pinned card already represents this occurrence. Leave other
        // copies of the same track in their original positions.
        int count=std::max(0,int(playback.queue.size())-1);
        int cursor=int(playback.cursor);
        auto sections=queueSections(true);
        list.bounds(std::max(0.f,sections.top(count,step)+10-view.h),view.h,reduce);
        if(tray.recenter&&!list.held()){
            auto target=cursor*step;
            if(u<.85f||std::abs(target-list.get())>2*view.h)list.jump(target);
            else list.to(target);
            tray.recenter=false;
        }
        tray.rows=view.intersect(hitClip);
        if(tray.rows.h>0){
            canvas.clip(view);hitClip=tray.rows;
            int first=std::max(0,int(list.get()/step)-1);
            int end=std::min(count,first+int(view.h/step)+3);
            if(sections.split>=first&&sections.split<end)
                queueDivider({x,view.y+(sections.split+trayRows.divider.get())*step-list.get(),w,QueueSections::gap});
            if(!count){
                Rect emptyRow{x,y,w,52};
                canvas.text(extendingRadio?L"Finding songs…":L"End of queue",emptyRow,14,theme.sub,570,Mid);
            }
            trayRows.first=first;trayRows.end=end;
            int held=heldQueueRow(false);
            auto draw=[&](int rowIndex){
                auto i=rowIndex+(rowIndex>=cursor);
                auto id=playback.queue[i];
                auto track=song(id);if(!track)return;
                Rect row{x,queueRowTop(false,rowIndex,view,step,step-3),w,step-3};
                if(row.b()<view.y||row.y>view.b())return;
                auto rowMotion=motion(row,u,float(rowIndex-first+1),flow::Axis::Y,held>=0);
                QueueReveal swipe(*this,row,id,i,true);
                bool earlier=i<cursor;
                auto& n=node({A::Jump,id,i},row,L"Queue, "+track->title+L" · "+track->artist);
                LiftOrigin origin(*this,n);
                auto ink=earlier?theme.sub:theme.ink;
                auto fill=earlier?mix(theme.surface,theme.low,.55f):theme.low;
                auto lift=rowIndex==held?1.f:rowIndex==trayRows.raised?trayRows.emphasis.unit():0.f;
                if(lift>0){
                    if(!season::festive())canvas.box(row.move(0,4*lift).inset(-2*lift),17,Color::rgb(0x080816).alpha(.18f*lift));
                    fill=mix(fill,theme.tint,lift);
                }
                int base=sections.offset(rowIndex)?sections.split:0;
                int limit=sections.split>=0&&rowIndex<sections.split?sections.split:count;
                auto ends=groups::clipEnds(groups::ends(rowIndex-base,limit-base,18,5,std::max(lift,swipe.lift)),
                    row.y,row.b(),view.y,view.b(),18);
                groupCell(row,ends,fill,&n,ink);
                Rect art{row.x+7,row.y+7,45,45};
                albumCard(n,id,{},art,canvas.bigSur?6:12,0);
                if(earlier){
                    canvas.box(art,canvas.bigSur?6:12,Color::rgb(0x000000).alpha(.46f));
                    animatedIcon(n,ic::history,art,21,Color::rgb(0xffffff));
                }
                float timeSpace=flow::smooth((row.w-210)/52);
                float captionWidth=row.w-73-51*timeSpace;
                titleLine(n,track->title,{row.x+63,row.y+7,captionWidth,24},14.5f,ink,650);
                auto by=roomCredit(i,track->artist);
                if(!earlier&&size_t(i)<playback.sourceStart())
                    by=by.empty()?L"Queued":L"Queued · "+by;
                if(together.status.live)n.status=by;
                canvas.text(by,{row.x+63,row.y+30,captionWidth,21},13,theme.sub,510);
                if(track->duration>0&&timeSpace>0)
                    canvas.text(timeText(track->duration),{row.r()-59,row.y,47,row.h},12.5f,theme.sub.alpha(timeSpace),530,Right);
            };
            int raised=held>=0?held:trayRows.raised;
            for(int i=first;i<end;++i)if(i!=raised)draw(i);
            if(raised>=0&&raised<count)draw(raised);
            if(auto guide=scrollThumb(list,view.h,view.h,23.f,14.f);guide.max>0)
                canvas.box({view.r()-3,view.y+guide.offset,3,guide.size},2,theme.sub.alpha(.43f));
            canvas.unclip();
        }
    }
    hitClip=saved;
}
}
