// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/apple_frame.h"
#include "ui/glass_ink.h"

namespace pm {
bool App::islandAvailable()const{
    // Expanded Now Playing keeps the title bar. Only the cover and
    // immersive layouts replace it with a full-window surface.
    return !modal&&!pages.visible()&&!shade.visible()&&!coverLyrics&&!stage.reveal.active()&&
           !appleLyrics()&&!immersive&&!searchFocus&&!together.notices.shown;
}
bool App::islandHasPlayback()const{
    return current&&(expanded||playing||position>0||readyToPlay||(islandPull.pinned&&!islandPull.shortcuts));
}
bool App::islandContains(float x,float y)const{
    // Use the last painted shape, including its transparent corners.
    auto b=islandPanel;
    if(!b.has(x,y))return false;
    float r=std::min({islandPanelRadius,b.w*.5f,b.h*.5f});
    float dx=std::max(0.f,std::abs(x-b.cx())-b.w*.5f+r);
    float dy=std::max(0.f,std::abs(y-b.cy())-b.h*.5f+r);
    return dx*dx+dy*dy<=r*r;
}
void App::dismissIsland(){
    if(!islandPull.overlay()&&drag.type!=Drag::Type::Island)return;
    if(drag.type==Drag::Type::Island)cancelGesture();
#if YADA_FULL
    if(pulse.launching){leavePulse();return;}
#endif
    islandPull.cancel();
    pressed=hot=0;
    request();
}
bool App::islandStart(Control* n,float x,float y){
    auto& f=islandPull;
    if(!islandAvailable()||peek.shown()||drag.vertical==Drag::Type::PreviewList)return false;
#if YADA_FULL
    if(pulse.preparing())return island.shell.has(x,y);
#endif
    if(f.committing||f.searching)return true;
    if(!f.pinned)f.shortcuts=false;
    auto target=n?n->action:Action{};
    if(f.pinned){
        if(n&&target.type!=A::IslandFull&&!(f.shortcuts&&target.type==A::Search))return false;
    }else{
        if(!island.shell.has(x,y)||island.presenting())return false;
        if(target.type!=A::Search&&target.type!=A::IslandLyrics&&target.type!=A::ShowUpcoming)return false;
    }
    if(pullRefresh.active())pullRefresh={};
    f.begin(now(),x,y,island.shell.b(),f.panel.unit()>.002f?islandPanel.b():0,muted?0:volume);
    drag.active=true;drag.type=Drag::Type::Island;
    drag.previous=target;drag.x=drag.lastX=x;drag.y=drag.lastY=y;
    mx=x;my=y;keyboard=false;hot=pressed=0;
    if(!touching&&!cfg.hidden)SetCapture(hwnd);
    request();return true;
}
bool App::islandContact(UINT message,float x,float y,DWORD time){
    auto& f=islandPull;
    if(message!=WM_MOUSEMOVE&&message!=WM_LBUTTONUP)return true;
    mx=drag.lastX=x;my=drag.lastY=y;
    auto elapsed=(time-drag.started)*.001;
    bool playable=active()!=nullptr;
    bool player=playable&&islandHasPlayback()&&!f.shortcuts;
    f.holdIfReady(f.down+elapsed,player);
#if YADA_FULL
    bool startingPull=!f.pulling()&&canPulse()&&!f.shortcuts;
#endif
    f.move(x,y,canvas.h(),playable&&!f.shortcuts);
#if YADA_FULL
    if(startingPull&&f.pulling()){
        // Preserve capture, the original grab point and the velocity history
        // across the page change. Start the selected chart on the worker.
        openPulse();
        if(dest.page==Page::Osu&&pulse.shown==current&&pulse.expandedIndex>=0&&!pulse.scanning)
            preparePulse(true);
    }
#endif
    if(f.axis==IslandMotion::Axis::Volume){
        if(player)setVolume(f.level);
        else{f.axis=IslandMotion::Axis::Ignore;f.meter.jump(0);}
    }
    if(message==WM_LBUTTONUP){
        bool osu=false;
#if YADA_FULL
        osu=canPulse();
        if(osu&&f.pulling())pulse.flight.release(drag.lift.speed(time,y),canvas.h());
#endif
        auto result=f.release(f.down+elapsed,drag.lift.speed(time,y),canvas.h(),playable&&!f.shortcuts,osu);
        auto command=drag.previous;
        drag={};
        if(!touching&&GetCapture()==hwnd)ReleaseCapture();
#if YADA_FULL
        if(pulse.warming&&result!=IslandMotion::Result::Pulse)leavePulse(false);
        if(result==IslandMotion::Result::Pulse){
            f={};islandPanel={};
            openPulse(true);
        }else
#endif
        if(result==IslandMotion::Result::Tap){
            if(!f.pinned)f={};
            if(command)action(command);
        }else if(result==IslandMotion::Result::Volume)f.meterUntil=now()+.44;
    }else drag.lift.push(time,y);
    request();return true;
}
void App::islandAdvance(){
    auto& f=islandPull;
#if YADA_FULL
    if(pulse.launching&&!f.committing){
        if(!islandAvailable()||!canPulse()){leavePulse(false);return;}
        f.committing=true;f.stage.to(1);f.panel.to(1);
    }
    if(pulse.returning){
        if(!islandAvailable()||!canPulse()){leavePulse(false);return;}
        if(f.stage.unit()<.70f)f.panel.to(0);
        moving|=f.step(clock,dt,reduce,true);
        if(f.panel.unit()<=.001f)leavePulse(false);
        return;
    }
#endif
    if(!f.shown())return;
    if(!islandAvailable()||(!active()&&!f.shortcuts&&(f.committing||f.pinned||f.panel.goal>0))){
        if(drag.type==Drag::Type::Island)cancelGesture();
#if YADA_FULL
        if(pulse.launching)leavePulse(false);
#endif
        f={};islandPanel={};return;
    }
    moving|=f.step(clock,dt,reduce,active()&&islandHasPlayback()&&!f.shortcuts);
#if YADA_FULL
    if(cfg.preview&&pulse.launching&&cfg.osuPreviewStage>=0){
        f.panel.jump(1);f.stage.jump(cfg.osuPreviewStage);
        return;
    }
#endif
    if(f.searching&&!f.queued&&f.panel.unit()<.015f){
        f.queued=true;
        post([this]{
            if(!islandPull.searching||!islandPull.queued)return;
            islandPull={};islandPanel={};
            if(islandAvailable())action(A::Search);
        });
        return;
    }
    if(!f.shown()){f={};islandPanel={};return;}
    if(!reduce&&f.pressure.x>0&&!f.pulling()){
        float force=f.pressure.get()*(1-f.panel.unit());
        auto deform=[&](Rect r){
            float stretch=f.axis==IslandMotion::Axis::Volume?0:std::clamp(f.dy,-12.f,24.f)*force*.35f;
            return r.center(r.w-13*force,r.h+5*force+stretch).move(0,force*2+stretch*.53f);
        };
        island.shell=deform(island.shell);island.bar=deform(island.bar);
    }
    // Finish the current draw before changing the page and its hit targets.
    if(f.committing&&!f.queued&&f.stage.unit()>.985f&&f.panel.unit()>.98f){
        f.queued=true;post([this]{if(islandPull.committing)openIslandLyrics();});
    }
}
void App::openIslandLyrics(){
#if YADA_FULL
    if(pulse.launching){
        islandPull={};islandPanel={};
        pulse.launching=false;pulse.loadUntil=0;
        if(canPulse())pulse.open=true;
        request();return;
    }
    if(canPulse()){islandPull={};openPulse(true);return;}
#endif
    if(!active()||!islandAvailable()){islandPull={};islandPanel={};return;}
    if(upNext.open)toggleUpNext(false);
    islandPull={};islandPanel={};
    expanded=false;coverLyrics=false;
    go(Page::Lyrics);
    // The Island always leads to Apple Lyrics. Leave the stored preference
    // alone so an explicitly selected Classic layout survives the trip.
    islandLyricsSession=true;wasApple=true;
    nav.jump(1);appleReveal.jump(1);flying=0;
    island.title.flying=island.lyric.flying=false;
    scroll.reset();freeScrollUntil=0;
    stage.controls.jump(0);showStageControls();request();
}
void App::islandGlass(Rect r,float radius){
    GlassContour shape{};
    auto& f=islandPull;
    if(pages.landing()&&!reduce){
        const auto& m=pages.landingMotion;
        shape.page=pages.launchCard;
        shape.head=m.head;shape.tail=m.tail;shape.weight=m.weight;shape.phase=m.progress;
    }
#if YADA_FULL
    else if(canPulse()&&pulse.flight.grabbed&&!reduce){
        auto& gesture=pulse.flight;
        float reach=std::max(0.f,.5f*r.w-radius);
        shape.center=std::clamp(mx,r.cx()-reach,r.cx()+reach);
        shape.span=std::min(r.w*.25f,118.f);
        shape.depth=std::clamp(5+gesture.edge*7+gesture.bend.get()*10,1.f,19.f);
    }
#endif
    else if(!reduce&&f.pressure.x>0){
        float force=f.pressure.unit()*(1-IslandMotion::ease(f.panel.unit()/.27f))*(1-f.meter.unit());
        shape.span=std::min({r.w*.21f,82.f,std::max(0.f,r.w*.5f-radius)});
        float reach=std::max(0.f,r.w*.5f-radius-shape.span*.62f);
        shape.center=std::clamp(f.x,r.cx()-reach,r.cx()+reach);
        shape.depth=force*std::min(8.f,r.h*.12f);
    }
    canvas.panelGlass(r,radius,theme,mx,my,1,{},0,0,shape);
}

void App::islandVolume(Rect r,float radius){
    auto& f=islandPull;
    float opacity=f.meter.unit();
    if(opacity<=0||r.w<50)return;
    // Measure progress along the entire lower curve. The outer optical
    // rim and its single highlight are left intact at both end stops.
    constexpr float quarter=1.570796327f;
    float rad=std::max(1.f,radius-4);
    float run=std::max(0.f,r.w-2*radius);
    float x=r.cx()-run*.5f,y=r.b()-radius;
    auto ink=glassInk(canvas,theme);
    auto draw=[&](float value,Color color){
        float length=value*(run+2*quarter*rad);
        float a=std::min(quarter,length/rad);
        canvas.arc(x,y,rad,2*quarter,-a,2.35f,color);
        length-=quarter*rad;
        if(length>0&&run>0)canvas.line(x,y+rad,x+std::min(length,run),y+rad,2.35f,color);
        if(length>run)canvas.arc(x+run,y,rad,quarter,-(length-run)/rad,2.35f,color);
    };
    draw(1,ink.alpha(.15f*opacity));
    draw(muted?0:volume,ink.alpha(.94f*opacity));
}

void App::islandShortcuts(){
    auto& f=islandPull;
    float u=f.panel.unit();
    auto start=island.shell;
    float w=std::min(396.f,canvas.w()-24);
    Rect compact{std::clamp(start.cx()-w*.5f,12.f,canvas.w()-w-12),12,w,119};
    auto r=islandPanel=mix(start,compact,u);
    float radius=islandPanelRadius=std::lerp(start.h*.5f,29.f,u);
    bool interactive=f.pinned&&!f.touching;
    blockBelow();scope=41;island.indicator={};
    islandGlass(r,radius);
    Canvas::GlassItems lit(canvas);
    canvas.mask(r,radius);
    auto row=[&](Action command,wchar_t icon,View name,Rect b,float amount){
        if(amount<=0)return;
        auto ink=glassInk(canvas,theme);
        if(interactive){
            auto& n=node(command,b,name);
            float hot=std::max(n.hover.unit(),keyboard&&focus==n.key?1.f:0.f);
            canvas.box(b,20,ink.alpha(.075f*hot+.095f*n.press.unit()));
        }
        bool search=command.type==A::Search;
        float offset=search?6.f*(1-u):0;
        auto box=Rect{b.x+3+offset,b.y,32,b.h};
        canvas.icon(icon,box,22+offset/6,theme.sub.alpha(amount));
        float x=b.x+43+offset;
        auto text=Rect{x,b.y,b.r()-x-10,b.h};
        if(search){
            float turn=IslandMotion::ease((u-.04f)/.52f);
            View initial=start.w>=319?L"Search songs, artists, albums":start.w>=255?L"Search songs, artists":L"Search";
            if(turn<.5f)canvas.text(query.empty()?initial:View(query),text.move(0,-turn*11),15,theme.sub.alpha(1-turn*2),490);
            else canvas.text(name,text.move(0,(1-turn)*11),15,ink.alpha(2*turn-1),560);
        }else canvas.text(name,text,15,ink.alpha(amount),560);
    };
    auto top=mix(start,Rect{r.x+10,r.y+9,r.w-20,48},u);
    row(A::Search,ic::search,L"Search music",top,1);
    float lower=IslandMotion::ease((u-.24f)/.65f);
    auto bottom=Rect{r.x+10,r.b()-57-(1-lower)*8,r.w-20,48};
    if(lower>0){
        canvas.line(r.x+52,r.cy(),r.r()-21,r.cy(),1,theme.ink.alpha(.12f*lower));
        row({A::Nav,Id(Page::Library)},ic::library_music,L"Open library",bottom,lower);
    }
    canvas.unmask();
}

// Draw the player at its actual pull position. Only the opening and the
// background use a common envelope. Artwork, text and transport move on
// different paths so the cover never stretches into the shape of the pill.
void App::islandPlayer(){
    auto track=active();
    if(!track)return;
    auto& f=islandPull;
    const float w=canvas.w(),h=canvas.h();
    auto start=island.shell;
    auto ease=IslandMotion::ease;
    bool sample=dimming.player.unit()>.001f;
    float open=sample?dimming.player.unit():f.panel.unit(),s=sample?0.f:f.stage.unit();
    float u=ease(s);
    float base=sample?dimming.room:IslandMotion::miniBottom;
    float width=std::min(w-28.f,std::max(290.f,base-12));
    float left=std::clamp(start.cx()-width*.5f+f.sway.get(),12.f,w-width-12);
    float wave=reduce||sample?0.f:std::clamp(f.panel.get()-open,-.07f,.07f);
    Rect compact{left,12,width,base-12};
    Rect target{0,0,w,h};
    auto shell=mix(start,compact,open);
    shell.x+=f.sway.get()*.27f*(1-open);
    shell.w-=wave*32;shell.h+=wave*149;
    // The upper lip remains attached while the bottom edge follows the
    // finger. A second spring settles the stage at the edge of the window.
    auto r=mix(shell,target,u);
    float bottom=f.bottom(shell.b(),h);
    if(f.pulling())bottom=std::clamp(f.y+f.dy+f.grabOffset,f.restBottom,h);
    r.h=bottom-r.y;
    islandPanel=r;
    float corner=std::lerp(std::lerp(start.h*.5f,35.f,open),0.f,u);
    if(!sample)islandPanelRadius=corner;
    bool connected=island.mode==IslandMode::Playback||island.mode==IslandMode::Track;
    float alpha=connected?1.f:ease((open-.21f)/.39f);
    auto foreground=mix(glassInk(canvas,theme),Color::rgb(0xffffff),u);
    auto dye=Color::rgb(seed);
    bool interactive=!sample&&f.pinned&&!f.touching&&s<.05f;
    island.indicator={};
    if(!sample){blockBelow();scope=41;}
    if(interactive)node(A::IslandFull,r,L"Open Apple Lyrics");
#if YADA_FULL
    auto video=track->music()&&videoStatus.trackId==current&&videoStatus.available&&!videoStatus.failed;
#else
    constexpr bool video=false;
#endif
    auto destFrame=appleFrame(w,h,videoAspect.get(),video,true);
    // Track one sleeve from the title bar, through the held square, and
    // into the lyric view. Its aspect is preserved by the cover crop.
    auto header=island.bar;
    Rect thumb{header.x+47,header.cy()-17,34,34};
    float spread=ease(open/.87f);
    Rect photo{r.x,r.y,std::lerp(r.w,destFrame.art.w,u),std::min(r.h,std::lerp(r.h,destFrame.art.h,u))};
    auto art=mix(thumb,photo,spread);
    float sleeve=connected?1.f:ease((open-.185f)/.40f);
    float rounding=10*(1-spread);
    // No lyric background while held. Only the second leg, from the
    // player to the lyric stage, can bring in the album colour.
    if(u<.999f)islandGlass(r,corner);
    float rim=spread*(1-u)*1.15f;
    appleSurface(canvas,r.inset(rim),std::max(0.f,corner-rim),dye,u,u,art,[&]{
        if(videoShowing())drawVideoCover(art,rounding,1);
        else cover(current,art,rounding,true);
    },sleeve,spread);
    Canvas::GlassItems lit(canvas,1-u);
    canvas.mask(r,corner);
    auto rail=mix(Rect{r.x+26,r.b()-103,r.w-52,28},destFrame.rail,u);
    float meta=destFrame.meta;
    if(s>.01f)rail.y=std::min(rail.y,r.b()-14-3.2f*meta-12);
    auto byline=track->artist;
    if(!track->album.empty()&&track->artist!=track->album){
        if(!byline.empty())byline+=L" — ";
        byline+=track->album;
    }
    auto credit=[&](bool artist){
        View text=artist?View(byline):View(track->title);
        if(text.empty())return;
        // Interpolate a single baseline all the way to the centered credit.
        // The title leads the byline slightly on either direction of travel.
        float travel=ease((open-(artist?.041f:0.f))/(artist?.88f:.895f));
        float startX=thumb.r()+8;
        Rect source{startX,header.cy()+(artist?1.f:-19.f)+(1-island.change.unit())*8,
                    std::max(1.f,header.r()-(header.w>335?103.f:10.f)-startX),artist?18.f:21.f};
        Rect name{r.x+27,r.b()-149+(artist?22.f:0),r.w-99,artist?21.f:24.f};
        float travelY=std::lerp(source.y,compact.b()-149+(artist?22.f:0),open)+wave*149;
        name=mix(source,name,travel);
        name.y=travelY;
        float size=std::lerp(artist?12.f:14.f,artist?14.f:18.5f,travel);
        float space=travel*(artist?-.24f:-.32f);
        int weight=int(std::lerp(artist?550.f:700.f,artist?510.f:730.f,travel));
        auto ink=mix(artist?mix(theme.sub,theme.ink,.54f):theme.ink,foreground.alpha(artist?.74f:.96f),travel);
        float reveal=artist&&!connected?ease((open-.265f)/.37f):alpha;
        if(u>0){
            size=std::lerp(size,artist?.97f*meta:meta,u);
            Rect to{rail.x,rail.cy()+meta*(artist?1.54f:.38f),rail.w,meta*1.16f};
            float measured=std::min(to.w,canvas.text(text,to,size,{},weight,Left,0,false,space));
            name=mix(name,to.center(measured,to.h),u);
        }
        canvas.text(text,name,size,ink.alpha(reveal),weight,Left,0,false,space);
    };
    credit(false);credit(true);
    double pos=scrub>=0?scrub:position;
    float fraction=length>0?float(std::clamp(pos/length,0.,1.)):0;
    float appear=ease((open-.60f)/.30f);
    // The title changes sides relative to the timeline during expansion.
    // Let the timeline recede while their projected bounds cross.
    appear*=1-ease((u-.08f)/.15f)*(1-ease((u-.65f)/.21f));
    float railHeight=std::lerp(4.8f,std::clamp(destFrame.d*.0075f,3.f,5.f),u);
    float pad=std::lerp(44.f,4.f,u);
    auto progressTrack=rail.center(rail.w-pad*2,railHeight);
    canvas.box(progressTrack,railHeight*.5f,foreground.alpha(.22f*appear));
    auto fill=progressTrack;fill.w*=fraction;
    if(fill.w>0)canvas.box(fill,railHeight*.5f,foreground.alpha(.88f*appear));
    if(interactive){
        auto& seek=node(A::Seek,rail.center(progressTrack.w,27),L"Seek in Island");
        seek.range=true;seek.value=pos;seek.lo=0;seek.hi=std::max(length,1.);seek.disabled=length<=0;
    }
    auto timeBox=Rect{rail.x,rail.cy()-std::lerp(9.f,meta*1.53f,u),rail.w,std::lerp(18.f,meta,u)};
    float timeSize=std::lerp(11.5f,std::max(11.f,meta*.65f),u);
    canvas.text(timeText(pos),timeBox,timeSize,foreground.alpha(.65f*appear),620);
    if(length>0)canvas.text(L"−"+timeText(std::max(0.,length-pos)),timeBox,timeSize,foreground.alpha(.65f*appear),620,Right);
    float knobs=ease((open-.71f)/.27f)*(1-ease(u/.21f));
    if(knobs>.001f){
        auto control=[&](A a,wchar_t icon,View name,float cx,float cy,float diameter,float size){
            auto buttonBox=Rect{cx-diameter*.5f,cy-diameter*.5f+7*(1-knobs),diameter,diameter};
            float press=0,over=0;
            if(interactive){
                auto& n=node(a,buttonBox,name);
                press=n.press.unit();over=n.hover.unit();
                if(keyboard&&n.key==focus)focusLayer(buttonBox,diameter*.5f,foreground,1.5f);
            }
            canvas.box(buttonBox,diameter*.5f,foreground.alpha((.11f*over+.09f*press)*knobs));
            canvas.rotatingIcon(icon,buttonBox,size*(1-.1f*press),foreground.alpha(knobs),0,true);
        };
        float center=r.cx(),cy=rail.cy()+47;
        float spacing=std::min(86.f,compact.w*.185f);
        control(A::IslandPrevious,ic::skip_previous,L"Previous song in Island",center-spacing,cy,47,33);
        control(A::IslandPlay,playing?ic::pause:ic::play_arrow,playing?L"Pause in Island":L"Play in Island",center,cy,54,40);
        control(A::IslandNext,ic::skip_next,L"Next song in Island",center+spacing,cy,47,33);
        control(A::IslandClose,ic::keyboard_arrow_up,L"Collapse Island",r.r()-38,r.b()-126,40,26);
        auto full=Rect{r.r()-58,cy-19,38,38};
        canvas.rotatingIcon(ic::open_in_full,full,20,foreground.alpha(knobs),0,true);
#if YADA_FULL
        if(canPulse())control(A::Pulse,ic::bolt,L"Choose osu! difficulty",r.x+40,cy,38,23);
#else
        auto mark=Rect{r.x+31,cy-13,20,26};
        for(int j=0;j<5;++j){
            float amp=reduce?6.f:rhythm.unit()*(8.f+5.f*std::sin(float(clock*6+j*1.7)));
            float height=5+amp+(j%2)*4;
            canvas.box({mark.x+j*4.2f,cy-height*.5f,2.7f,height},1.35f,foreground.alpha(.82f*knobs));
        }
#endif
        canvas.box({center-25,cy+39,50,4},2,foreground.alpha(.38f*knobs));
    }
    if(u>.3f){
        float columnX=destFrame.art.r()+destFrame.gap;
        Rect column{columnX,0,destFrame.art.x+destFrame.span-columnX,h};
        if(destFrame.stacked){
            float below=destFrame.rail.cy()+meta*2.7f+(video?44:0);
            float columnTop=below+h*.023f;
            column={w*.10f,columnTop,w*.8f,h-columnTop};
        }
        float font=std::clamp(column.w/12.8f,22.f,std::max(22.f,h*.063f));
        float visibleText=ease((u-.30f)/.66f);
        float shift=(1-visibleText)*25;
        // Borrow the real lyric renderer while keeping the list underneath
        // unchanged if the gesture reverses. Its rows are not hit targets.
        auto oldScroll=std::exchange(scroll,{});
        auto oldView=scroller;
        auto oldMax=maxScroll;
        auto manual=std::exchange(freeScrollUntil,0.);
        auto wasScrollable=canScroll;
        auto oldIndex=lyricIndex;
        auto itemsBefore=visible.size();
        canvas.mask(column,0,visibleText);
        lyricColumn(column.move(0,shift),(destFrame.stacked?column.y+column.h*.35f:destFrame.art.cy())+shift,font,false);
        canvas.unmask();
        visible.resize(itemsBefore);
        scroll=std::move(oldScroll);scroller=oldView;maxScroll=oldMax;
        canScroll=wasScrollable;freeScrollUntil=manual;lyricIndex=oldIndex;
    }
    canvas.unmask();
    islandVolume(r,corner);
}
}
