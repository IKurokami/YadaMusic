#include "ui/windows.h.inl"
#include "ui/lift.h"
#include "ui/room_motion.h"
#include <numbers>
namespace pm {
void App::render(){
    if(!initialized||IsIconic(hwnd)||canvas.occluded||(!cfg.hidden&&!IsWindowVisible(hwnd)))return;
    if(immersive&&dialog()!=Dialog::Together&&
       (!expanded||!current||searchFocus||shade.active||pages.active()))fullscreen(false);
    if(coverLyrics&&(searchFocus||shade.active||pages.active()))toggleCoverLyrics();
    bool wasMoving=moving,invalidated=dirty||libraryDirty;
    bool levelOnly=std::exchange(fader.onlyLevel,false);
    paintStart();
    recordArea={};
    if(libraryDirty&&loaded)rebuild();
    if(peek.key)previewMotion();
    if(upNext.open||dest.page==Page::Queue)offerRadio();
    if(together.guest()){
        auto& t=together;
        position=t.status.music.position+(playing?std::clamp(clock-t.status.updated,0.,.6)*t.status.music.rate:0.);
        if(length>0)position=std::min(length,position);
    }else if(playing){
        if(audio->current==current){
            position=audio->position.load();
            if(audio->duration>0)length=audio->duration;
        }

    }
    tick(palette,slowEffect);theme=previous.blend(desired,palette.unit());
    // Never advance lyrics from wall time during a cold start, stall or
    // seek. Otherwise follow the same smoothed media clock in every view.
    bool buffered=playing&&!cfg.preview&&audio->current==current&&audio->playing&&audio->firstAudioMs>0;
    auto underruns=audio->underruns.load();
    auto rate=together.guest()?together.status.music.rate:audio->playbackRate.load();
    if(playing&&mediaRate!=rate)mediaUpdate();
    lyricClock.tick(position,together.guest()?playing:buffered&&lastUnderrun==underruns,clock,rate);
    lastUnderrun=underruns;
    morph.to(playing);amplitude.to(playing&&!reduce&&scrub<0);
    tick(morph,fast);tick(amplitude,slowEffect);
    // All volume surfaces follow the same value. Pointer drags are direct,
    // wheel and keyboard steps settle using the player's effects spring.
    auto held=byKey(pressed);
    bool onVolume=held&&held->action.type==A::Volume;
    if(onVolume)volumeFill.jump(muted?0:volume);
    else{volumeFill.to(muted?0:volume);tick(volumeFill,fastEffect);}
    const bool roomCovering=dialogs.size()==1&&dialogs.front().kind==Dialog::Together&&loaded&&
        dialogs.front().reveal.unit()>=roomMotion::coveredAt;
    if(!roomCovering)tick(nav,{280,.94},.0006);
    if(reduce||dest.page==Page::Home)pageEntry=1;
    else if(loaded&&pageEntry<1&&!roomCovering){
        pageEntry=std::min(1.f,pageEntry+float(std::min(.04,dt)/.55));
        moving=true;
    }
    navigationMotion();
    advanceRail();
    tick(pagePull,{480,.91},.02);tick(playerPull,{480,.91},.02);
    if(drag.type!=Drag::Type::QueueSheet||!drag.active)tick(upNext.lift,{345,.89});
    moving|=upNext.list.advanceTo(clock);
    moving|=upNext.filters.advanceTo(clock);
    if(backPreview&&drag.type!=Drag::Type::Back&&!tick(backDrag,{340,.91},.0005))backPreview=false;
    if(canScroll)moving|=scroll.advanceTo(clock);
    if(dest.page==Page::Home)moving|=picks.advance(clock);
    if(dest.music)for(auto& row:dest.music->shelves)moving|=row.advance(clock);
    controlMotion();reorderMotion();
    if(modal)moving|=menuScroll().advanceTo(clock);
    islandMotion();tick(nowArt,{305,.89});tick(artSwipe,spatial);
    for(auto& layer:dialogs){
        if(layer.kind==Dialog::Together)moving|=roomMotion::advance(layer.reveal,dt,reduce);
        else tick(layer.reveal);
    }
    while(dialogs.size()>dialogDepth&&(!dialogs.back().reveal.active()||shade.active||searchFocus))
        dialogs.pop_back();
    const bool pageAnimating=nav.active()||pageEntry<1||panel.active()||expand.active()||
        upNext.lift.active()||tabArrival.active()||stage.reveal.active();
    const bool roomOverlay=dialogs.size()==1&&roomInFlight()&&loaded;
    const bool coveredByRoom=roomOverlay&&dialogs.front().reveal.unit()>=roomMotion::coveredAt;
    if(!roomOverlay||coveredByRoom||pageAnimating)together.frozenPlayer=false;
    if((dialogs.empty()||dialogs[0].kind!=Dialog::Together)&&(together.wallpaper.bitmap||together.foreground.bitmap))
        together.discardSurfaces();
    const bool reusePlayer=roomOverlay&&!pageAnimating&&together.frozenPlayer&&canvas.stored();
    const bool capturePlayer=roomOverlay&&!coveredByRoom&&!pageAnimating&&!reusePlayer;
    tick(tabArrival,{355,.88});
    if(!nowArt.active())previousCover=0;
    // Reuse the composed scene between events, redrawing just the wave and meter.
    // Animation, a new lyric, or a change to the visible controls invalidates it.
    bool lifting=peek.key&&!peek.removed&&!peek.retarget&&peek.open.active()&&lift::separation(peek.open.unit())==1&&
        !loading.waiting&&loading.progress>=1&&(!dest.music||!dest.music->busy);
    if(lifting){
        // An active hover or tilt changes the live image crop. Replaying
        // it frozen until the first landing frame makes the art jump.
        auto n=byKey(peek.key);
        lifting=n&&(n->hover.goal>0)==(hot==peek.key)&&!n->hover.active()&&
            !n->tiltX.active()&&!n->tiltY.active()&&n->press.unit()==0;
    }
    bool stable=!roomOverlay&&(peek.key?lifting:playing)&&!reduce&&!moving&&!sidebar.active&&!shade.visible()&&!pages.visible()&&!modal&&!importing&&loaded&&!pressed&&scrub<0
        &&!flying&&!island.presenting()&&!island.title.flying&&!island.lyric.flying&&pending.empty()&&canvas.w()*canvas.h()*scale*scale<4800000;
    if(dest.page==Page::Remix&&mixState.choice.enabled&&!expanded)stable=false;
    if(auto n=byKey(hot);n&&(n->action.type==A::Seek||n->action.type==A::Drawer||
        (n->action.type==A::Expand&&n->artwork.w>=160)))stable=false;
    if((dest.page==Page::Lyrics&&lyrics.timed&&!expanded)||coverLyrics||stage.reveal.active())stable=false;
    bool reuse=stable&&!invalidated&&(lifting?peek.cached:cachedFrame)&&canvas.stored()&&cachedSecond==int(position);
    // During a sustained drag the underlying glass, artwork, library rows
    // and Control center are identical. Refresh ambient motion independently
    // of pointer updates. A real scene change always wins over this cache.
    bool faderLive=onVolume&&!modal&&!pulse.active()&&!peek.key&&!pages.visible()&&!sidebar.active&&
        !coverLyrics&&!stage.reveal.active()&&!upNext.open&&!upNext.lift.active()&&!expand.active()&&!panel.active()&&
        (!shade.visible()||(shade.active&&!shade.open.active()&&!shade.entering&&!shade.returning))&&
        canvas.w()*canvas.h()*scale*scale<9000000;
    bool justLevel=faderLive&&fader.key==pressed&&fader.kind!=Fader::None&&canvas.stored()&&
        !libraryDirty&&(!invalidated||levelOnly)&&!moving&&clock-fader.stamp<(fader.animating||playing?1./30.:.5);
    fader.recording=faderLive&&!justLevel;
    if(!justLevel)fader.kind=Fader::None;
    if(!faderLive)fader.key=0;
    if(justLevel){
        canvas.replay(true);
        held->value=muted?0:volume;
        drawFader(fader,float(held->value));
        for(auto control:accessible)retain(*control);
        if(automation)automation->sync(*this,scale);
        moving=fader.animating||playing;
    }else if(pulse.active()){
        cachedFrame=recordFrame=false;
        drawPulse();
        paintEnd();
        if(automation)automation->sync(*this,scale);
    }else if(coveredByRoom||reusePlayer){
        // Keep a single copy of the player with the launch control omitted.
        // Once the wallpaper is opaque even that copy is unnecessary.
        cachedFrame=recordFrame=false;
        if(reusePlayer)canvas.replay(true);
        else canvas.begin(theme.bg,false);
        overlay(dialogs[0],0);
        paintEnd();
        if(automation)automation->sync(*this,scale);
    }else if(reuse){
        canvas.replay(true);
        animatedLayer();
        if(lifting){
            // Rebuild the foreground from the original node each time. The
            // previous frame's enlarged bounds must never become its source.
            for(auto n:accessible){
                if(n->key==peek.key){
                    tick(peek.origin.press,fast);
                    *n=peek.origin;
                }else if(n->action.type==A::Peek)continue;
                retain(*n);
            }
            drawPreview();paintEnd();
            if(automation)automation->sync(*this,scale);
        }
    }else{
    // Replaying the unchanged part of the scene must not slow the full
    // controls' springs. Advance those by elapsed time on the next redraw.
    if(fader.recording&&fader.key==pressed&&fader.stamp>0)
        dt=std::max(dt,std::min(.05,clock-fader.stamp));
    recordFrame=stable;
    meterBounds=waveBounds=island.indicator=island.activeLyric={};
    canvas.begin(theme.bg,recordFrame||fader.recording||capturePlayer);
    bool cursorWasIdle=stage.controls.unit()<.01f;
    shade.trigger={};
    layout();
    if(!immersive&&!coverLyrics&&(!stage.reveal.active()||island.presenting())&&!pages.covered()){
        drawIsland();
        if(!recordFrame)islandOverlay();
    }
    if(!immersive&&!coverLyrics&&island.title.flying&&dest.page==Page::Search){
        auto& t=island.title;
        canvas.text(island.submitted,t.rect.get(),t.size.get(),mix(theme.sub,theme.ink,t.ink.unit()),
            int(t.weight.get()),Left,0,false,t.tracking.get());
    }
    if(!immersive&&!coverLyrics&&island.lyric.flying&&dest.page==Page::Lyrics&&lyricIndex>=0&&lyricIndex<int(lyrics.lines.size())){
        auto& t=island.lyric;
        canvas.text(lyrics.lines[lyricIndex].text,t.rect.get(),t.size.get(),theme.ink,int(t.weight.get()),Left,0,true,t.tracking.get());
    }
    if(pages.visible())navigationLayers();
    if(shade.visible())controlCenter();
    if(shade.entering||shade.returning)settingsLayer();
    if(peek.key){
        peek.cached=false;
        if(recordFrame){
            auto found=std::ranges::find(visible,peek.key,&Control::key);
            if(found!=visible.end()){peek.origin=**found;peek.cached=true;}
            canvas.replay(false);animatedLayer();
            recordFrame=false;
        }
        drawPreview();
    }
    if(capturePlayer){
        canvas.replay(false);together.frozenPlayer=true;
    }
    for(size_t i=0;i<dialogs.size();++i)overlay(dialogs[i],i);
    if(!loaded){
        // Let the real player, navigation and window chrome work immediately.
        // Keep mutations of lists and queue entries out of the partial model.
        std::erase_if(visible,[this](auto n){
            switch(n->action.type){
            case A::Close:case A::Minimize:case A::Maximize:return false;
            case A::Nav:case A::Back:case A::Play:case A::IslandPlay:
            case A::Volume:case A::Mute:return !restored;
            case A::Seek:return !restored||(accountBusy&&active()&&active()->music());
            default:return true;
            }
        });
    }
    if(!loaded&&!loadError.empty()){
        blockBelow();
        Rect full{0,0,canvas.w(),canvas.h()};
        canvas.box(full,0,theme.bg);
        Rect card=full.center(480,230);
        canvas.box(card,32,theme.surface);
        canvas.text(L"Couldn’t load your library",{card.x+27,card.y+23,426,38},24,theme.ink,710);
        canvas.text(loadError,{card.x+27,card.y+67,426,72},15,theme.sub,520,Left,0,true);
        pill(A::Close,{card.r()-134,card.b()-68,112,44},ic::close,L"Close",theme.accent,theme.onAccent);
    }
    paintEnd();
    // WM_SETCURSOR normally runs only when the pointer moves. Refresh it
    // when the controls finish fading too, including after a keyboard exit.
    if(!cfg.hidden&&cursorWasIdle!=(stage.controls.unit()<.01f)&&GetForegroundWindow()==hwnd){
        POINT p{};
        if(GetCursorPos(&p)&&WindowFromPoint(p)==hwnd)
            SendMessageW(hwnd,WM_SETCURSOR,WPARAM(hwnd),MAKELPARAM(HTCLIENT,WM_MOUSEMOVE));
    }
    if(automation)automation->sync(*this,scale);
    cachedFrame=recordFrame&&!moving;
    cachedSecond=int(position);
    if(fader.recording){
        fader.recording=false;
        canvas.replay(false);
        if(fader.kind!=Fader::None){
            fader.key=pressed;fader.stamp=clock;fader.animating=moving;
            drawFader(fader,muted?0:volume);
        }
    }else if(recordFrame){
        canvas.replay(false);animatedLayer();
    }else if(!playing&&!peek.key&&!capturePlayer&&canvas.stored())canvas.clearScene();
    }
    moving|=peek.open.active();
    if(playing&&!reduce&&dialog()!=Dialog::Together)moving=true;
    if(!island.presenting()&&island.delayedNotice>0&&!modal){dismissSearch();}
    bool onlinePending=(!expanded&&dest.music&&dest.music->busy)||extendingRadio||fetchingChips||
        ((dest.page==Page::Lyrics||coverLyrics)&&textWaiting);
    if(cfg.preview&&cfg.previewScroll>0&&canScroll&&!onlinePending&&loading.progress>=1){
        auto target=std::min(cfg.previewScroll,maxScroll);
        if(std::abs(scroll.get()-target)>1){scroll.jump(target);request();moving=true;}
        if(target>=cfg.previewScroll||!dest.music||dest.music->result.more.empty())cfg.previewScroll=0;
    }
    if(!cfg.snapshot.empty()&&loaded&&metrics.meaningful){
        // First-run shader compilation and library IO can take longer than
        // the capture timeout. Count from the first usable library frame.
        double wait=clock-metrics.start-metrics.meaningful;
        // A local shell thumbnail can finish after the ordinary animation
        // deadline. Let the cover resolve and fade in before saving a frame,
        // including when playback keeps the rest of the scene in motion.
        bool loadingCover=!pending.empty()||
            std::ranges::any_of(artArrival,[&](auto& a){return clock-a.second<.25;});
        bool waitingRoom=together.room&&(!together.status.live||!together.downloading.empty()||
            (dialog()==Dialog::Together&&(together.connection.active()||together.color.active()||together.arrival.active())));
        bool settled=!importing&&!onlinePending&&!loadingCover&&!waitingRoom&&wait>.65&&(!moving||playing);
        double deadline=dest.music?12.:(loadingCover||importing||cfg.previewScroll>0)?6.:2.8;
        if(settled||wait>deadline){
            canvas.capture(cfg.snapshot);cfg.snapshot.clear();PostMessageW(hwnd,WM_CLOSE,0,0);
        }
    }
    auto draw=now()-clock;
    auto hr=canvas.end();
    if(FAILED(hr)){
        cancelGesture();sidebar={};
        resetGraphics();return;
    }
    auto stamp=now();
    if(!metrics.first)metrics.first=stamp-metrics.start;
    if(restored&&!metrics.interactive)metrics.interactive=stamp-metrics.start;
    if(!metrics.playable&&current&&std::ranges::any_of(accessible,[](auto n){
        return n->action.type==A::Play&&!n->disabled;
    }))metrics.playable=stamp-metrics.start;
    if(loaded&&!metrics.meaningful)metrics.meaningful=stamp-metrics.start;
    ++metrics.presents;
    if(!cfg.report.empty()){
        metrics.draws.push_back(draw*1000);
        if(wasMoving&&metrics.presents>2)metrics.intervals.push_back(dt*1000);
        if(inputStamp){metrics.inputs.push_back((stamp-inputStamp)*1000);inputStamp=0;}
    }
}
void App::animatedLayer(){
    if(!immersive&&!coverLyrics)islandOverlay();
    if(waveBounds.w>0)canvas.wave(waveBounds,length>0?float(position/length):0.f,3.5f*amplitude.unit(),
        float(std::fmod(clock*38,32.)),theme.accent,theme.onTint.alpha(.22f));
    if(meterBounds.w>0){
        canvas.clip(meterClip);
        for(int i=0;i<4;i++){
            auto level=float(11+6*std::sin(clock*10+i*2.2));
            canvas.box({meterBounds.cx()-9+i*5,meterBounds.cy()-level*.5f,3,level},2,Color::rgb(0xffffff));
        }
        canvas.unclip();
    }
}
void App::composePage(){
    canvas.beginPage(mainRect,theme.surface);
    // The composited page already has a rounded mask. A second inset
    // scissor left flat strips at the top and bottom while scrolling.
    canvas.clip(mainRect);
    hitClip=mainRect;scope=2;canScroll=false;
    picks.bounds={};
    if(dest.music)for(auto& row:dest.music->shelves)row.bounds={};
    body();
    canvas.unclip();
    hitClip={0,0,canvas.w(),canvas.h()};
    if(canScroll)guideScroll();
    canvas.endPage();
}
void App::layout(){
    upNext.rows=upNext.handle=upNext.chips={};
    float w=canvas.w(),h=canvas.h();
    bool wide=w>=1030;
    panel.to(current&&wide&&!mini);expand.to(current&&expanded);
    if(!expanded||!current)coverLyrics=false;
    if(!coverLyrics)stage.tools=false;
    stage.reveal.to(coverLyrics);stage.panel.to(stage.tools);
    tick(stage.reveal,{270,.94});tick(stage.panel,{365,.91});
    // Controls fade independently of the fitted photo and the lyric clock.
    auto hoveredControl=byKey(hot);
    bool onFader=hoveredControl&&hoveredControl->action.type==A::Volume;
    bool showControls=!coverLyrics||!playing||stage.tools||upNext.open||modal||onFader||
        scrub>=0||pressed||drag.active||touchId||(keyboard&&focus)||clock<stage.awakeUntil||cfg.preview;
    stage.controls.to(showControls);
    tick(stage.controls,showControls?Token{430,.99}:Token{164,1});
    stage.list=stage.options={};
#if YADA_LYRIC_EFFECTS
    if(!coverLyrics&&!stage.reveal.active())stage.renderer.clear();
#endif
    if(!panel.goal&&!expand.goal&&upNext.open)toggleUpNext(false);
    tick(panel,spatial);tick(expand,spatial);
    float rail=pm::rail::width(w);
    float gap=w<740?10.f:16.f;
    float pw=std::clamp(w*.298f,328.f,440.f);
    float split=panel.unit(),grown=expand.unit();
    float top=76;
    float dock=h<660?80.f:96.f;
    Rect side{w-gap-pw,top,pw,h-top-gap};
    Rect bottom{rail,h-dock-gap,w-rail-gap,dock};
    Rect full{gap,top,w-gap*2,h-top-gap};
    if(immersive)full={0,0,w,h};
    else full=mix(full,Rect{0,0,w,h},stage.reveal.unit());
    // Without a player the shortcut button needs its own space below the page.
    float bottomSpace=current?gap+(dock+gap)*(1-split):56.f;
    mainRect={rail,top,w-rail-gap-(pw+gap)*split,h-top-bottomSpace};
    // The glass shader samples the actual page. Keep it at native scale
    // behind overlays so text and thin rules stay on the same pixel grid.
    playerRect=mix(mix(bottom,side,split),full,grown);
    if(!coverLyrics&&!immersive)playerRect.y+=playerPull.get();
    // The opaque Recents backdrop covers the window chrome, player and
    // search lens. The card samples the page texture directly while panning.
    bool covered=pages.covered();
    // Keep the outgoing page behind the growing player. Cutting it on the
    // first frame makes the whole client flash the window background.
    bool blending=!immersive&&stage.reveal.active()&&!island.presenting();
    if(!covered&&!immersive&&(!coverLyrics||blending))chrome();
    auto topControls=visible.size();
    if(grown<.999f&&!immersive&&(!coverLyrics||blending)){
        if(!covered){
            auto dim=overview::smooth(std::min(1.f,pages.drawer.unit()*1.5f));
            if(dim<1){
                if(dim>0)canvas.mask({0,71,rail,h-71},0,1-dim);
                navigation();
                if(dim>0)canvas.unmask();
            }
        }
        bool pan=drag.type==Drag::Type::PanCards||drag.type==Drag::Type::RemoveCard||pages.offset.active()||
            pages.trail.active()||(covered&&std::ranges::any_of(pages.order,[](auto& card){return card.dismiss.active();}));
        if(covered&&pages.recent&&pan&&canvas.hasPage(mainRect)&&!loading.waiting&&
           loading.progress>=1&&pending.empty()&&!flying&&pageEntry>=1&&!arrival.active())return;
        auto firstControl=visible.size();
        // Keep the origin still under the finger. Player controls and audio
        // stay live, but a long drag does not lay out a hidden feed each frame.
        if(!sidebar.active||drag.type!=Drag::Type::Rail||!canvas.hasPage(mainRect))composePage();
        if(sidebar.active){
            railLayer();
            // Off-screen controls are not interactive during a scrub.
            if(drag.type==Drag::Type::Rail||sidebar.lift.unit()>.12f)visible.resize(firstControl);
        }else pageLayer();
        if(pagePull.x!=0)for(size_t j=firstControl;j<visible.size();++j)
            visible[j]->bounds=visible[j]->bounds.move(pagePull.get(),0).intersect(mainRect);
        if(pages.drawer.unit()>.001f){
            auto presented=presentedPage();
            auto scalePage=presented.w/mainRect.w;
            for(size_t j=firstControl;j<visible.size();++j){
                auto& b=visible[j]->bounds;
                b={presented.x+(b.x-mainRect.x)*scalePage,
                   presented.y+(b.y-mainRect.y)*scalePage,b.w*scalePage,b.h*scalePage};
            }
        }
        if(pages.swapping||pages.quick.unit()<1)visible.resize(firstControl);
        if(!reduce&&nav.unit()<1&&canvas.hasPrevious()&&!shade.entering&&!shade.returning){
            // During the push, controls travel with their pane. Never let a
            // click on an outgoing row activate a hidden destination.
            float dx=(returningPage?-.26f:1.f)*mainRect.w*(1-nav.unit());
            Rect exposed=mainRect;
            if(returningPage)exposed.w*=nav.unit();
            for(size_t j=firstControl;j<visible.size();++j)
                visible[j]->bounds=visible[j]->bounds.move(dx,0).intersect(exposed);
        }
    }
    if(covered)return;
    if(blending){
        drawIsland();
        islandOverlay();
        canvas.box({0,0,w,h},0,Color::rgb(0x000000).alpha(stage.reveal.unit()));
        // These controls are visual remnants only while the cover moves.
        if(coverLyrics||stage.reveal.unit()>.5f){visible.clear();topControls=0;}
    }
    if(grown>.01f){
        if(grown>.5f&&visible.size()>topControls)visible.resize(topControls);
        if(!immersive&&!blending&&!coverLyrics)canvas.box({0,69,w,h-69},0,theme.ink.alpha(.13f*grown));
    }
    scope=5;
    if(current)player(bottom,side,full);
    else shortcutButton({w-gap-40,h-48,40,40});
    hitClip={0,0,w,h};
    advanceFlight();
    if(!expanded&&grown<.01f&&loaded)homeIndicator();
    if(importing){
        auto r=Rect{mainRect.x+32,mainRect.b()-21,mainRect.w-64,16};
        canvas.wave(r,.9f,reduce?0.f:2.6f,float(std::fmod(clock*60,32.)),theme.accent,theme.high);
        moving|=!reduce;
    }
}
Rect App::brandRect()const{
    auto width=TitleBar{canvas.w()}.wordmark()?std::clamp(island.shell.x-27,49.f,200.f):49.f;
    return {16,13,width,49};
}
void App::drawBrand(){
    scope=0;
    Rect brand=brandRect();
    auto& home=node(A::Drawer,brand,pages.menu?L"Close navigation drawer":L"Open navigation drawer",pages.menu);
    auto over=home.hover.unit(),down=home.press.unit(),drawer=pages.drawer.unit();
    auto bounce=reduce?0.f:4*drawer*(1-drawer);
    auto plate=brand.inset(1.6f*down);
    auto bg=mix(theme.high,theme.tint,.36f+over*.19f+drawer*.37f);
    canvas.box(plate,24-7*down-5*drawer,bg.alpha(1-.57f*drawer));
    state(home,plate,24,theme.ink);
    Rect logo{18,15,45,45};
    logo=logo.inset(1.6f*down-over+2*bounce).move(drawer*2,3*bounce);
    followPointer(home,brand);
    yada::badge(canvas,logo,home.tiltX.get(),home.tiltY.get(),reduce?0:over,reduce?0:drawer,down);
    if(brand.w>50){
        canvas.mask(brand,24,std::clamp((brand.w-87)/110,0.f,1.f));
        canvas.text(L"YadaMusic",{67+drawer*4,13+2*bounce,119,49},20.5f,theme.ink,765,Left,0,false,-.26f);
        // Keep the two strokes attached to the logo as they hinge into an X.
        auto cross=overview::smooth(drawer);
        for(int sign:{-1,1}){
            float angle=sign*45*cross+over*6;
            auto cx=195.f+2*bounce,cy=37.5f+sign*2*(1-cross);
            float dx=std::cos(angle*.017453293f)*(6+2*cross),dy=std::sin(angle*.017453293f)*(6+2*cross);
            auto music=reduce?0.f:over*(1-cross);
            canvas.line(cx-dx,cy-dy,cx+dx,cy+dy,2.3f,theme.ink.alpha(1-music));
        }
        float wave=reduce?0.f:over*(1-cross);
        if(wave>.01f){
            float intensity=playing?std::min(1.f,3.6f*audio->rms.load(std::memory_order_relaxed)):0;
            for(int i=-2;i<=2;++i){
                float peak=1-std::min(1.f,std::abs(i*.5f-home.tiltX.get())*.9f);
                float h=wave*(1.4f+peak*(4.3f+2*intensity)+1.1f*std::cos(i*2.f+home.tiltY.get()));
                auto ink=mix(Color::rgb(0xff762b),Color::rgb(0xab26cb),(i+2)*.25f);
                float x=195.f+3.6f*i;
                canvas.line(x,37.5f-h,x,37.5f+h,2.3f,mix(ink,theme.ink,.24f).alpha(wave));
            }
        }
        canvas.unmask();
    }
}
void App::chrome(){
    float w=canvas.w();
    scope=0;
    const TitleBar toolbar{w};
    const auto search=island.shell;
    if(pages.drawer.unit()<=.001f)drawBrand();
    const float space=toolbar.right()-search.r();
    const float extra=std::clamp((space-110)/24,0.f,1.f);
    const float controlsWidth=44+20*extra;
    Rect trigger{toolbar.right()-controlsWidth,16,controlsWidth,44};
    float addEnd=trigger.x-9;
    float addWidth=std::min(toolbar.addLabel()?133.f:44.f,addEnd-search.r()-7);
    if(addWidth>=40){
        Rect add{addEnd-addWidth,16,addWidth,44};
        auto& n=node(A::Import,add,L"Add music");
        auto r=add.inset(n.press.unit()*1.5f);
        auto unfold=std::clamp((r.w-44)/89,0.f,1.f);
        canvas.box(r,22-6*n.press.unit(),theme.tint);
        canvas.icon(ic::add,{r.x+3+unfold*3,r.y,38,r.h},22,theme.onTint);
        if(unfold>.64f)canvas.text(L"Add music",{r.x+42,r.y,r.w-52,r.h},14,theme.onTint.alpha((unfold-.64f)/.36f),640,Mid);
        state(n,r,22,theme.onTint);
    }
    if(space>=48){
        shade.trigger=trigger;
        if(!shade.visible())controlTrigger(node(A::Controls,trigger,L"Control center"));
    }
    // These three controls are drawn on top by the room during the
    // hand-off. They must never be baked into either cached image.
    if(!roomInFlight())windowButtons({},0,theme.ink);
}
void App::windowButtons(Rect first,float progress,Color playerInk){
    bool zoomed=IsZoomed(hwnd);
    const Part buttons[]{
        {A::Minimize,ic::remove,L"Minimize"},
        {A::Maximize,zoomed?ic::filter_none:ic::crop_square,zoomed?L"Restore":L"Maximize"},
        {A::Close,ic::close,L"Close"}
    };
    auto oldScope=std::exchange(scope,0);
    auto ink=mix(playerInk,theme.onTint,progress);
    for(int i=0;i<3;i++){
        const auto& part=buttons[i];
        auto r=roomMotion::windowButton(i,canvas.w(),first,progress);
        auto& n=node(part.action,r,part.name);
        float down=n.press.unit(),over=n.hover.unit();
        float seam=std::lerp(20.f,.15f*r.h,progress)+1.6f*over-2*down;
        auto ends=groups::ends(i+1,4,r.h*.5f,seam);
        groupCell(r,ends,theme.surface.alpha(.64f*progress),&n,ink,false);
        auto size=std::lerp(i==1?17.f:19.f,i==1?first.h*.47f:first.h*.54f,progress);
        canvas.rotatingIcon(part.icon,r.move(0,down-.7f*over),size*(1-.095f*down+.045f*over),
            ink,i==2?down*34:0);
    }
    scope=oldScope;
}
void App::uploadArt(size_t key,const Pixels& pixels,int requested){
    bool upgrade=canvas.imageSize(key)>0;
    canvas.upload(key,pixels,requested);
    if(reduce||upgrade)return;
    if(artArrival.size()>96)std::erase_if(artArrival,[&](auto& v){return clock-v.second>.28;});
    artArrival[key]=now();
}
bool App::drawArt(size_t key,Rect r,float radius){
    auto it=artArrival.find(key);
    if(it==artArrival.end())return canvas.image(key,r,radius);
    float t=std::clamp(float((clock-it->second)/.23),0.f,1.f);
    if(t>=1||reduce){
        artArrival.erase(it);
        return canvas.image(key,r,radius);
    }
    moving=true;
    // Keep the crop fixed while the new pixels settle over the old sleeve.
    if(radius>0)canvas.mask(r,radius);else canvas.clip(r);
    bool hasThumbnail=(key>>63)&&canvas.image(key&0x7fffffffffffffffull,r,0);
    float q=(1-t)*(1-t);
    if(!hasThumbnail)loadingArt(r,0,key,q);
    bool ok=canvas.image(key,r.inset(-r.w*.035f*q),0,1-q);
    if(radius>0)canvas.unmask();else canvas.unclip();
    return ok;
}
void App::substituteArt(Id id,Rect r,float radius){
    // Keep a distinct visual identity for songs with no embedded cover,
    // unavailable thumbnails and radio seeds that have only an artist name.
    auto identity=id^(id>>32);
    constexpr shape::Form styles[]={shape::Form::Sunny,shape::Form::Clover,shape::Form::Cookie,
                                    shape::Form::Fan,shape::Form::SoftSquare,shape::Form::Diamond};
    auto d=std::min(r.w,r.h);
    auto fill=mix(theme.tint,theme.alt,float((identity*7)%17)/16);
    auto ink=mix(theme.onTint,theme.onAlt,float((identity*7)%17)/16);
    if(radius>0)canvas.mask(r,radius);else canvas.clip(r);
    canvas.box(r,0,fill);
    auto tilt=17.f*float(identity%19);
    auto stamp=r.center(d*.83f,d*.83f);
    canvas.form(stamp.move(-.32f*d,.39f*d),ink.alpha(.11f),styles[(identity+1)%6],.52f,tilt+54);
    canvas.form(stamp.move(.37f*d,-.32f*d),ink.alpha(.085f),styles[(identity+3)%6],1,-tilt);
    canvas.form(stamp,fill,styles[identity%6],.92f,tilt);
    canvas.form(stamp,ink.alpha(.18f),styles[identity%6],.92f,tilt);
    if(auto track=song(id);track&&!track->artist.empty()&&d>=36&&track->artist[0]<0xd800){
        canvas.text(View(track->artist).substr(0,1),r.center(d*.7f,d*.58f),d*.34f,ink,790,Mid);
    }else canvas.icon(ic::music_note,r,d*.32f,ink,true);
    if(radius>0)canvas.unmask();else canvas.unclip();
}
void App::cover(Id id,Rect r,float radius,bool full){
    if(r.w<1||r.h<1||!id)return;
    size_t key=full?(id|0x8000000000000000ull):id;
    int size=artworkSize(std::max(r.w,r.h)*scale,full);
    if(canvas.imageSize(key)>=size&&drawArt(key,r,radius))return;
    if(!full&&drawArt(id|0x8000000000000000ull,r,radius))return;
    queueCover(id,size,full);
    if(drawArt(key,r,radius)||(full&&drawArt(id,r,radius)))return;
    auto remote=together.keys.find(id);
    if(pending.contains(key)||(remote!=together.keys.end()&&
        together.downloading.contains(remote->second|(full?lan::fullArt:0))))loadingArt(r,radius,key);
    else substituteArt(id,r,radius);
}
// Request pixels independently of the normal player's placeholders.
// Pulse shares the same cache and background workers for both sources.
void App::queueCover(Id id,int size,bool full){
    if(requestRoomArt(id,full))return;
    size_t key=full?(id|0x8000000000000000ull):id;
    if(!pending.contains(key)&&!noArt.contains(key)&&pending.size()<32){
        if(auto t=song(id)){
            if(t->music()){queueMusicCover(id,t->image,size,full);return;}
            pending.insert(key);
            auto loadCover=[this,key,size,t=*t]{
                auto result=artwork(t,size);
                post([this,key,id=t.id,size,p=std::move(result)]{
                    pending.erase(key);
                    if(!p.width)noArt.insert(key);
                    else{
                        uploadArt(key,p,size);
                        if(!seeds.contains(id)||key!=id){
                            seeds[id]=p.seed;
                            if(id==current&&dynamic&&seed!=p.seed)updateTheme();
                        }
                    }
                });
            };
            if(id==current)pictures.enqueueInteractive(std::move(loadCover),true);
            else pictures.enqueue(std::move(loadCover),full);
        }
    }
}
void App::beginScroll(float y,float bottomInset){
    scroller={mainRect.x+10,y,mainRect.w-20,mainRect.b()-y-bottomInset};
    canvas.clip(scroller);hitClip=scroller;canScroll=true;
    translate(0,-scroll.get()+12*(1-entryProgress(1)));
}
void App::endScroll(float bottom){
    translate();canvas.unclip();hitClip=mainRect;contentBottom=bottom;
    maxScroll=std::max(0.f,contentBottom-scroller.b()+22);
    float before=scroll.get();
    scroll.bounds(maxScroll,scroller.h,reduce);
    moving|=scroll.active()||before!=scroll.get();
}
void App::guideScroll(){
    if(maxScroll<=1||scroller.h<50){thumbRect=scrollTrack={};return;}
    float h=scroller.h-30;
    auto guide=scrollThumb(scroll,h,scroller.h,36.f,24.f);
    if(guide.max<=0){thumbRect=scrollTrack={};return;}
    scrollTrack={mainRect.r()-21,scroller.y+15,20,h};
    auto& n=node(A::Scroll,scrollTrack,L"Scroll");n.range=true;n.vertical=true;n.lo=0;n.hi=guide.max;n.value=guide.pos;
    float width=4+3*n.hover.unit()+n.press.unit();
    thumbRect={scrollTrack.cx()-width/2,scrollTrack.y+guide.offset,width,guide.size};
    canvas.box(thumbRect,width*.5f,theme.sub.alpha(.2f+.34f*n.hover.unit()+.22f*n.press.unit()));
    if(keyboard&&focus==n.key)canvas.box(thumbRect.inset(-2),5,theme.accent,2);
}
void App::setScroll(double value,bool animate){
    if(!canScroll)return;
    scroll.advanceTo(now());breakFollow();
    if(!animate||reduce)scroll.jump(value);else scroll.to(value);
    request();
}
}
