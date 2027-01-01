#include "ui/windows.h.inl"
#include "ui/lift.h"
#include "ui/dock_motion.h"
#if YADA_FULL
#include "ui/osu_motion.h"
#endif
#include "artwork_metadata.h"
#include "startup.h"
#include "ui/room_motion.h"
#include "ui/playback_motion.h"
#include <numbers>
namespace pm {
namespace {
// Keep the moving light in the clear space above the content. It can be
// composed over a cached scene without rerasterizing the sleeve or text.
void playerLight(Canvas& canvas,Rect surface,Color dye,double seconds,float amount){
    if(amount<=0||surface.w<=0)return;
    float wave=float(std::sin(seconds*.34));
    float width=surface.w*.61f;
    float height=std::min(101.f,surface.h*.17f);
    float x=surface.cx()+surface.w*.175f*wave;
    canvas.glow({x-width*.5f,surface.y+2,width,height},dye.alpha(.145f*amount));
}
}
void App::advanceLyricClock(){
    // Never advance lyrics from wall time during a cold start, stall or
    // seek. Otherwise follow the same smoothed media clock in every view.
    bool buffered=playing&&!cfg.preview&&audio->current==current&&audio->playing&&audio->firstAudioMs>0;
    auto underruns=audio->underruns.load();
    auto rate=together.guest()?together.status.music.rate:audio->playbackRate.load();
    if(playing&&mediaRate!=rate)mediaUpdate();
    double lyricPosition=position;
    bool interpolate=together.guest()?playing:buffered&&lastUnderrun==underruns;
#if YADA_FULL
    if(together.status.music.karaoke.interactive&&!pulse.active()){
        auto& room=together.status;
        bool guest=together.guest();
        auto sample=guest?room.presentation:audio->presentation();
        if(sample.wall>0)sample.wall+=.001*room.latency.audience;
        if(auto entry=room.music.current();entry&&sample.wall>0&&(guest||audio->current==current)){
            bool predict=guest&&playing&&sample.wall>=room.updated-.05;
            lyricPosition=together.timeline.position(entry->key,sample,clock,rate,predict);
            if(length>0)lyricPosition=std::min(length,lyricPosition);
            // The timestamp already interpolates the song. Keep drawing the
            // final queued syllables after the play button changes to paused.
            interpolate=false;
            moving|=!playing&&clock<sample.wall;
        }else{
            together.timeline={};
            if(playing)lyricPosition=std::max(0.,position-.001*((guest?room.latency.music:0)+room.latency.audience)*rate);
        }
    }
#endif
    lyricClock.tick(lyricPosition,interpolate,clock,rate);
    lastUnderrun=underruns;
}
void App::render(){
    if(!initialized||displayActivity.asleep()||IsIconic(hwnd)||canvas.occluded||(!cfg.hidden&&!IsWindowVisible(hwnd)))return;
    auto& trace=startup::log;
    startup::once(trace.render);
    // This experimental target only implements the startup drawing
    // primitives. Retire it before a feature that needs a device context.
    if(canvas.framebuffer()&&(guide.active||modal||expanded||playing||pages.visible()||peek.key||shade.visible()||
       drag.active||fader.kind!=Fader::None||pullRefresh.active()||islandPull.shown()||
       (dest.page!=Page::Home&&dest.page!=Page::Queue&&dest.page!=Page::Library))){
        canvas.keepSoftware();
        request();
    }
    if(immersive&&dialog()!=Dialog::Together&&
       ((!expanded&&!appleLyrics())||!current||searchFocus||shade.active||pages.active()))fullscreen(false);
    if(coverLyrics&&(searchFocus||shade.active||pages.active()))toggleCoverLyrics();
    bool wasMoving=moving,invalidated=dirty||libraryDirty;
    bool levelOnly=std::exchange(fader.onlyLevel,false);
    paintStart();
    // A replay reuses the stage bounds of the recorded settings pane.
#if YADA_FULL
    wing.refreshing=false;
#endif
    if(guide.active)advanceGuide();
    // An input dispatched during Present belongs to the next frame.
    auto firstInput=std::exchange(inputStamp,0.);
    auto waits=std::exchange(metrics.waiting,{});
    auto commandCount=metrics.commands.size();
    recordArea={};
    advanceQueueSwipe();
    if(smart&&loaded)smartTick();
    if(libraryDirty&&loaded)rebuild();
    if(peek.key)previewMotion();
    if(upNext.open||dest.page==Page::Queue)offerRadio();
    if(together.guest()){
        auto& t=together;
        position=t.status.music.position+(playing?std::clamp(clock-t.status.updated,0.,t.status.music.karaoke.interactive?1.4:.6)*t.status.music.rate:0.);
        if(length>0)position=std::min(length,position);
    }else if(playing){
        if(audio->current==current){
            position=audio->position.load();
            if(audio->duration>0)length=audio->duration;
        }

    }
#if YADA_FULL
    if(decks.engaged)deckTick();
#endif
    tick(palette,slowEffect);theme=previous.blend(desired,palette.unit());
    advanceLyricClock();
    morph.to(playing);amplitude.to(playing&&!reduce&&scrub<0);
    tick(morph,fast);tick(amplitude,slowEffect);
    // All volume surfaces follow the same value. Pointer drags are direct,
    // wheel and keyboard steps settle using the player's effects spring.
    auto held=byKey(pressed);
    bool onVolume=held&&held->action.type==A::Volume;
    if(onVolume)volumeFill.jump(muted?0:volume);
    else{volumeFill.to(muted?0:volume);tick(volumeFill,fastEffect);}
    const bool roomCovering=dialogs.size()==1&&dialogs.front().kind==Dialog::Together&&loaded&&
        dialogs.front().background.covered();
    if(!roomCovering)tick(nav,musicTransition.active?Token{510,1}:Token{280,.94},.0006);
    if(!nav.active()&&nav.unit()>=1&&!musicTransition.pending)musicTransition.active=false;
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
    bool followTail=false;
    if(canScroll&&scroll.advanceTo(clock)){
        followTail=dest.page==Page::Lyrics&&playing&&freeScrollUntil<=clock&&playbackMotion::settling(scroll,scale);
        moving|=!followTail;
    }
    if(pullRefresh.active())advanceRefresh();
    if(panelLyrics.bounds.h>0)moving|=panelLyrics.scroll.advanceTo(clock);
    if(dest.page==Page::Home||artistDetailPage())moving|=picks.advance(clock);
    if(dest.music)for(auto& row:dest.music->shelves)moving|=row.advance(clock);
    controlMotion();reorderMotion();
    if(modal)moving|=menuScroll().advanceTo(clock);
#if YADA_FULL
    {
        auto& f=islandPull;
        bool pullingOsu=f.pulling()&&canPulse()&&!pulse.preparing()&&!f.shortcuts;
        float height=canvas.h();
        float stretch=std::clamp(f.dy/std::max(1.f,height-f.y-26),0.f,1.f);
        moving|=pulse.flight.advance(dt,pullingOsu,stretch,mx-f.x,
            IslandMotion::pulseProgress(f.y+f.dy,height)>=1,pulse.busy,pulse.launching,
            pulse.open,pulse.returning,reduce);
    }
#endif
    auto previousUI=nativeUI;
    if(nativeEnabled)nativePrepare();
    islandMotion();
    tick(nowArt,upNext.swipe.step?Token{235,.98}:Token{305,.89});
    tick(artSwipe,expanded?Token{360,1}:spatial);
    for(auto& layer:dialogs){
        if(layer.kind==Dialog::Together){
            moving|=roomMotion::advance(layer.reveal,dt,reduce);
            moving|=layer.background.advance(dt,reduce);
        }else if(layer.kind==Dialog::Shortcuts){
            layer.shortcuts.advance(dt,canvas.w(),canvas.h(),reduce||!input.empty()||
                layer.scroll.held()||layer.scroll.active()||layer.scroll.get()!=0);
            moving|=layer.shortcuts.animating();
        }else if(layer.fromPreview&&layer.kind==Dialog::AddTo){
            moving|=layer.reveal.step(std::min(dt,.05),layer.reveal.goal>0?Token{226,.92}:Token{310,.96},reduce,.001);
        }else tick(layer.reveal);
    }
    while(dialogs.size()>dialogDepth){
        const auto& closingLayer=dialogs.back();
        // A preview opened over Control center still owns its child menus.
        if(closingLayer.animating()&&((closingLayer.fromPreview&&peek.shown())||(!shade.active&&!searchFocus)))break;
        dialogs.pop_back();
    }
    const bool altRail=spotifyRailOpen()||(dest.page==Page::Plugins&&extensions.section!=plugins::Panel);
    moving|=storeRail.advance(altRail,dt,reduce);
    if(dest.page!=Page::Plugins&&storeMotionState.scene.seen)storeMotionState={};
    const bool pageAnimating=storeMotionState.scene.active()||storeRail.position.active()||nav.active()||pageEntry<1||panel.active()||expand.active()||
        upNext.lift.active()||tabArrival.active()||stage.reveal.active();
    const bool roomOverlay=dialogs.size()==1&&roomInFlight()&&loaded;
    const bool coveredByRoom=roomOverlay&&dialogs.front().background.covered();
    if(!roomOverlay||coveredByRoom||pageAnimating)together.frozenPlayer=false;
    if((dialogs.empty()||dialogs[0].kind!=Dialog::Together)&&(together.wallpaper.bitmap||together.foreground.bitmap))
        together.discardSurfaces();
    const bool reusePlayer=roomOverlay&&!pageAnimating&&together.frozenPlayer&&canvas.stored();
    const bool capturePlayer=roomOverlay&&!coveredByRoom&&!pageAnimating&&!reusePlayer;
    // During entry the tiles share one snapshot. On dismissal layout is
    // live again, so use that frame for their return and for a reversal.
    auto shortcuts=dialog()==Dialog::Shortcuts?&dialogs[dialogDepth-1].shortcuts:nullptr;
    const bool sweeping=shortcuts&&shortcuts->sweeping();
    const bool returning=dialogs.size()>dialogDepth&&dialogs.back().kind==Dialog::Shortcuts;
    const bool captureShortcuts=returning||(sweeping&&(!shortcuts->frozen||!canvas.stored()));
    tick(tabArrival,{355,.88});
    if(!nowArt.active())previousCover=0;
    // Replay the scene between events with the live disc, wave and meter.
    // Animation, a new lyric, or a change to the visible controls invalidates it.
    bool lifting=peek.key&&!peek.removed&&!peek.retarget&&peek.open.active()&&lift::separation(peek.open.unit())==1&&
        !loading.waiting&&loading.progress>=1&&(!dest.music||!dest.music->busy);
    if(dest.page==Page::Library&&dest.tab==Tab::Folders&&peek.action.type==A::Collection)
        lifting=false; // The backing and glass lip remain live until the covers land.
    if(lifting){
        // An active hover or tilt changes the live image crop. Replaying
        // it frozen until the first landing frame makes the art jump.
        auto n=byKey(peek.key);
        lifting=n&&(n->hover.goal>0)==(hot==peek.key)&&!n->hover.active()&&
            !n->tiltX.active()&&!n->tiltY.active()&&n->press.unit()==0;
    }
    if(styleReveal.active()&&(reduce||guide.active||modal||dest.page!=Page::Settings||
       dest.settings!=SettingsTab::Themes||expanded||pages.visible()||shade.visible()||peek.key)){
        if(styleReveal.pending)applyInterfaceStyle(styleReveal.toMusic);
        styleReveal={};
    }
    bool stable=!styleReveal.active()&&!guide.active&&!roomOverlay&&(peek.key?lifting:(playing||overlays||providerNotice.pending))&&!reduce&&!moving&&!sidebar.active&&!shade.visible()&&!pages.visible()&&!modal&&!importing&&loaded&&!pressed&&scrub<0
        &&!flying&&!island.presenting()&&!island.title.flying&&!island.lyric.flying&&pending.empty()&&canvas.w()*canvas.h()*scale*scale<4800000;
    if(islandPull.shown()||(dest.page==Page::Remix&&scroll.get()<decks.sections[1]&&!expanded))stable=false;
    if(auto n=byKey(hot);n&&(n->action.type==A::Seek||n->action.type==A::GlassDim||n->action.type==A::Drawer||
        (n->action.type==A::Expand&&n->artwork.w>=160)))stable=false;
    if(dest.page==Page::Settings&&dest.settings==SettingsTab::About&&!expanded)stable=false;
    const bool liveLyrics=(((dest.page==Page::Lyrics&&!expanded)||showPanelLyrics())&&lyrics.timed)||coverLyrics;
    if(overlays&&(peek.key||pullRefresh.active()))stable=false;
    if(liveLyrics||stage.reveal.active()||videoShowing()||videoAspect.active()||
       (artistDetailPage()&&turntable.visible&&playing&&turntable.ownsTrack))stable=false;
    if(together.notices.shown||together.notices.preview||together.notices.hover.active()||
       together.notices.reveal.active())stable=false;
    bool reuse=stable&&!invalidated&&(lifting?peek.cached:cachedFrame)&&canvas.stored()&&cachedSecond==int(position);
    // During a sustained drag the underlying glass, artwork, library rows
    // and Control center are identical. Refresh ambient motion independently
    // of pointer updates. A real scene change always wins over this cache.
    bool faderLive=!liquidSliders()&&!styleReveal.active()&&!guide.active&&onVolume&&!modal&&!returning&&!pulse.active()&&!peek.key&&!pages.visible()&&!sidebar.active&&
        !coverLyrics&&!stage.reveal.active()&&!upNext.open&&!upNext.lift.active()&&!expand.active()&&!panel.active()&&
        (!shade.visible()||(shade.active&&!shade.open.active()&&!shade.entering&&!shade.returning))&&
        canvas.w()*canvas.h()*scale*scale<9000000;
    bool justLevel=faderLive&&fader.key==pressed&&fader.kind!=Fader::None&&canvas.stored()&&
        !libraryDirty&&(!invalidated||levelOnly)&&!moving&&clock-fader.stamp<(fader.animating||playing?1./30.:.5);
    fader.recording=faderLive&&!justLevel;
    if(!justLevel)fader.kind=Fader::None;
    if(!faderLive)fader.key=0;
    // A scroll may still be coasting when Escape arrives. Keep the same
    // backdrop through the return and fade it over the live destination.
    auto& background=previewSlide.folderBackdrop;
    const bool folderOverlay=peek.key&&peek.pinned&&!peek.removed&&!peek.parent&&
        peek.action.type==A::Collection&&peek.stack.size()==1&&
        peek.stack.back().kind==PreviewKind::Folder&&dest.page==Page::Library&&dest.tab==Tab::Folders&&
        peek.origin.key==peek.key&&peek.action.arg<groups.size()&&groups[peek.action.arg].title==peek.origin.label&&
        loaded&&!libraryDirty&&!importing&&!reduce&&!canvas.solidMaterials&&!canvas.framebuffer()&&
        !pageAnimating&&!expanded&&!guide.active&&dialogs.empty()&&!pages.visible()&&!sidebar.active&&!shade.visible()&&
        peek.stack.back().list.maximum()>0;
    // A restored viewport may never receive a wheel event before Back.
    // Capture once when fully open, then only redraw the foreground grid.
    previewSlide.cacheFolder=folderOverlay&&peek.shown()&&peek.open.unit()>=1;
    if(!folderOverlay||background.source.w!=canvas.w()||background.source.h!=canvas.h())
        background={};
    if(background.bitmap){
        float dx,dy;
        background.bitmap->GetDpi(&dx,&dy);
        if(dx!=canvas.dpi||dy!=canvas.dpi)background={};
    }
    // The underlying library must be laid out again before it becomes
    // visible, including its current folder geometry and hit targets.
    const bool coveredFolder=folderOverlay&&!peek.shown()&&peek.open.unit()>=.62f;
    auto folderAnchor=background.bitmap&&(previewSlide.cacheFolder||coveredFolder)?byKey(peek.key):nullptr;
    if(previousUI&&(justLevel||reuse||folderAnchor||reusePlayer))nativeUI=std::move(previousUI);
    if(justLevel){
        canvas.replay(true);
        held->value=muted?0:volume;
        drawFader(fader,float(held->value));
        for(auto control:accessible)retain(*control);
        if(automation)automation->sync(*this,scale);
        moving=fader.animating||playing;
#if YADA_FULL
    }else if(pulse.active()){
        cachedFrame=recordFrame=false;
        drawPulse();
        paintEnd();
        if(automation)automation->sync(*this,scale);
#endif
    }else if(coveredByRoom||reusePlayer||(shortcuts&&!captureShortcuts)){
        cachedFrame=recordFrame=false;
        const size_t level=shortcuts?dialogDepth-1:0;
        if(reusePlayer)canvas.replay(true);
        else{
            if(shortcuts&&!sweeping&&shortcuts->frozen){
                canvas.clearScene();
                shortcuts->frozen=false;
            }
            canvas.begin(theme.bg);
        }
        overlay(dialogs[level],level);
        paintEnd();
        if(automation)automation->sync(*this,scale);
    }else if(folderAnchor){
        cachedFrame=recordFrame=false;
        canvas.begin(theme.bg);
        *folderAnchor=peek.origin;
        retain(*folderAnchor);
        drawPreview();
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
    pluginStage={};
    recordFrame=stable;
    meterBounds=waveBounds=island.indicator=island.activeLyric={};
    canvas.begin(theme.bg,recordFrame||fader.recording||capturePlayer||captureShortcuts);
    auto& revealStyle=styleReveal;
    const bool reverseStyle=!revealStyle.pending&&revealStyle.toMusic!=canvas.bigSur;
    auto& liveStyle=revealStyle.pending||reverseStyle?revealStyle.before:revealStyle.after;
    if(revealStyle.active())canvas.beginLayer(liveStyle,theme.bg);
    bool cursorWasIdle=stage.controls.unit()<.01f;
    shade.trigger={};
    const bool refreshHeader=fullEdition&&canvas.bigSur&&pullRefresh.active()&&!reduce;
    // The complete client (including caption buttons and both rails) travels
    // as one image. Only capture it once per pull, never reflow while dragging.
    const bool showPlayerLayer=guide.playerVisible()&&!guide.player.bitmap;
    if(showPlayerLayer)canvas.beginLayer(guide.player,theme.bg);
    if(!guide.coversPlayer()||showPlayerLayer){
        startup::once(trace.layout);
        layout();
        if(dest.page==Page::Plugins&&!pages.visible()&&!expanded&&!shade.visible())storeFeedback();
        startup::once(trace.laidOut);
        if(!immersive&&!coverLyrics&&!appleLyrics()&&(!stage.reveal.active()||island.presenting())&&!pages.covered()&&!pages.landing()){
            float alpha=refreshHeader?1-flow::smooth(pullRefresh.drop.unit()*2):1;
            // The search surface remains available to an explicit search.
            // Only the duplicate now-playing capsule recedes with the dock.
            if(!island.presenting()&&!searchFocus)alpha*=1-flow::smooth(expand.unit()*2);
            if(alpha>0){
                auto first=visible.size();
                // Glass ends a D2D batch. Apply alpha to its shader and
                // its ink separately, never wrap the lens in a D2D layer.
                drawIsland(alpha);
                if(!recordFrame&&(!refreshHeader||alpha>=1))islandOverlay();
                if(alpha<.5f)visible.resize(first);
            }
#if YADA_FULL
            if((pulse.launching&&islandPull.committing)||pulse.returning){
                blockBelow();
                float alpha=pulse.returning?IslandMotion::ease(islandPull.stage.unit()):
                    osu::BackdropMotion::opacity(islandPull.stage.unit());
                Rect window{0,0,canvas.w(),canvas.h()};
                if(alpha>.001f){
                    canvas.mask(window,0,alpha);
                    drawNotes(window);
                    canvas.unmask();
                }else if(pulse.launching&&pulse.aria&&!cfg.preview){
                    // The worker may have spent several beats building the atlas.
                    // Catch up to the audio clock while the old frame is hidden.
                    ariaFrame({},position*1000);
                }
            }
#endif
        }else if(together.notices.reveal.unit()>.001f)drawRoomNotice(island.shell);
        drawRoomPreview();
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
        if(pages.landing()&&!immersive&&!coverLyrics&&!appleLyrics()){
            drawIsland();islandOverlay();
        }
        if(shade.visible())controlCenter();
        if(!canvas.bigSur&&(shade.entering||shade.returning))settingsLayer();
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
    }
    if(revealStyle.active()){
        canvas.endLayer(liveStyle);
        Rect window{0,0,canvas.w(),canvas.h()};
        if(revealStyle.pending){
            canvas.drawLayer(revealStyle.before,window,window);
            revealStyle.pending=false;
            applyInterfaceStyle(revealStyle.toMusic);
            moving=true;
        }else{
            auto effect=revealStyle.toMusic?Canvas::Reveal::Music:Canvas::Reveal::Material;
            float step=float(std::min(.045,dt))/(revealStyle.toMusic?1.16f:1.04f);
            auto& t=revealStyle.progress;
            t=std::clamp(t+(reverseStyle?-step:step),0.f,1.f);
            if(!revealStyle.after.bitmap){
                canvas.drawLayer(liveStyle,window,window);
            }else if(!canvas.revealSetup(revealStyle.before,revealStyle.after,t,effect,dark)){
                canvas.drawLayer(revealStyle.before,window,window);
                canvas.drawLayer(revealStyle.after,window,window,flow::smooth(t));
            }
            if(reverseStyle?t<=0:t>=1)revealStyle={};
            moving=true;
        }
    }
    if(showPlayerLayer)canvas.endLayer(guide.player);
    if(guide.coversPlayer())drawGuide();
    if(captureShortcuts){
        canvas.finishScene(theme.bg);
        dialogs.back().shortcuts.frozen=true;
    }else if(capturePlayer){
        canvas.replay(false);
        together.frozenPlayer=true;
    }
    for(size_t i=0;i<dialogs.size();++i)overlay(dialogs[i],i);
    if(!loaded){
        // Let the real player, navigation and window chrome work immediately.
        // Keep mutations of lists and queue entries out of the partial model.
        std::erase_if(visible,[this](auto n){
            switch(n->action.type){
            case A::Close:case A::Minimize:case A::Maximize:
            case A::Nav:case A::Back:case A::Search:case A::ClearSearch:
            case A::SubmitSearch:case A::DismissSearch:case A::Suggestion:
            case A::Play:case A::Previous:case A::Next:
            case A::IslandPlay:case A::IslandNext:case A::IslandPrevious:
                return false;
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
    if(nativeEnabled)nativePaint();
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
    }else if((!playing||liveLyrics)&&!peek.key&&!capturePlayer&&!captureShortcuts&&canvas.stored()){
        // The lyric clock invalidates the whole view. Drop the previous
        // player snapshot instead of holding an unused window-size texture.
        canvas.clearScene();
    }
    }
    // The notice has no controls and is never baked into page previews or
    // the cached scene. A spinning indicator can reuse a resting page.
    if(!providerNotice.label.empty()&&!previewScope&&!expanded&&!mini&&!immersive&&!coverLyrics&&
       !guide.active&&!peek.key&&!sidebar.active&&!pages.visible()&&!pullRefresh.active()&&
       !shade.visible()&&!modal&&dialogs.empty()&&!styleReveal.active()&&!backPreview&&
       !nav.active()&&!expand.active()&&!island.presenting()&&!upNext.open&&!importing){
        moving|=providerNotice.draw(canvas,theme,pageContent(),clock,reduce,highContrast);
    }
    if(overlays)paintPlugins();
    moving|=peek.open.active();
    // Distinguish the media clock from a live gesture or layout animation.
    // Timed lyrics need a fresh scene even while the viewport is still.
    const bool advancePlayback=!guide.coversPlayer()&&playing&&!reduce&&dialog()!=Dialog::Together&&dialog()!=Dialog::Shortcuts;
    playbackOnly=advancePlayback&&!moving;
    moving|=advancePlayback||followTail;
    if(!island.presenting()&&island.delayedNotice>0&&!modal){dismissSearch();}
    bool onlinePending=(!expanded&&dest.music&&dest.music->busy)||extendingRadio||fetchingChips||
        ((dest.page==Page::Lyrics||coverLyrics||showPanelLyrics())&&textWaiting);
    // When a snapshot drills into a collection, scroll the final list or
    // artist page only after it has real bounds. Keep its source stationary.
    if(cfg.preview&&cfg.previewScroll>0&&cfg.previewItems.empty()&&!onlinePending&&!grouping&&!importing&&
       loading.progress>=1&&!peek.open.active()&&!previewSlide.active()&&(!cfg.previewStepAt||clock-cfg.previewStepAt>.5)){
        if(peek.browsing()&&!peek.stack.back().busy&&!peek.stack.back().ordering){
            auto& list=peek.stack.back().list;
            list.jump(cfg.previewScroll);
            cfg.previewScroll=0;request();moving=true;
        }else if(!peek.key&&canScroll){
            auto target=std::min(cfg.previewScroll,maxScroll);
            if(std::abs(scroll.get()-target)>1){scroll.jump(target);request();moving=true;}
            if(target>=cfg.previewScroll||!dest.music||dest.music->result->more.empty())cfg.previewScroll=0;
        }
    }
    if(!cfg.snapshot.empty()&&loaded&&metrics.meaningful){
        // First-run shader compilation and library IO can take longer than
        // the capture timeout. Count from the first usable library frame.
        double wait=clock-std::max(metrics.start+metrics.meaningful,cfg.previewStepAt);
        bool browsePending=peek.browsing()&&(peek.stack.back().busy||peek.stack.back().ordering);
        // The snapshot renderer uses the same source identity, layout and
        // animation as a hold, even on a high-DPI hidden test window.
        bool stepped=false;
        if(!cfg.previewItems.empty()&&!peek.open.active()&&!previewSlide.active()&&!modal&&wait>.35&&!importing&&!onlinePending&&
           !grouping&&!browsePending){
            auto n=std::ranges::find(accessible,cfg.previewItems.front(),&Control::label);
            if(n!=accessible.end()&&!(*n)->disabled){
                auto a=(*n)->action;
                if(a.type==A::Plugin&&a.arg==plugins::Smart&&!peek.key&&a.slot>=20&&a.slot<25){
                    // Snapshot navigation may open a template, never save or play it.
                    activate(*n);stepped=true;
                }else if(a.type==A::Plugin&&a.arg==plugins::OpenFont&&!peek.key){
                    // A read-only snapshot can expand a font select, never save a choice.
                    activate(*n);
                    stepped=dialog()==Dialog::FontPicker;
                }else if(!peek.key)stepped=openPreview(**n,true);
                else if(peek.owns(a)&&(peek.depth()<8||a.slot==int(A::Back))){
                    // Snapshots may navigate into an artist page. Never
                    // invoke playback, an external link or a queue edit.
                    auto cmd=A(a.slot);
                    bool viewArtist=cmd==A::None&&peek.browsing()&&peek.stack.back().kind==PreviewKind::Artist&&
                                    (*n)->label==L"View artist";
                    if(viewArtist||(cmd==A::None&&Preview::rowOf(a)>=0)||cmd==A::Back||cmd==A::Details||cmd==A::More||
                       cmd==A::AddTo||cmd==A::OpenArtist||cmd==A::OpenAlbum||cmd==A::Bookmarks||
                       cmd==A::IslandLyrics||cmd==A::QueueSheet||cmd==A::MusicShelf){
                        previewAction(a);stepped=true;
                    }
                }
            }
            if(stepped){
                cfg.previewItems.erase(cfg.previewItems.begin());
                cfg.previewStepAt=clock;
                wait=0;
            }
        }
        onlinePending|=stepped||!cfg.previewItems.empty()||peek.open.active()||previewSlide.active()||browsePending||grouping;
        // A remote cover is decoded off the UI thread after admission.
        // Keep the same finite deadline even if a peer never supplies it.
        bool settlingArt=(together.room||cfg.previewStepAt>0)&&
            std::ranges::any_of(artArrival,[&](auto& a){return clock-a.second<.25;});
        bool waitingRoom=together.room&&(!together.status.live||!together.downloading.empty()||settlingArt||
            (dialog()==Dialog::Together&&(together.connection.active()||together.color.active()||together.arrival.active())));
        bool scanning=(dest.page==Page::Remix&&(decks.deck[0].scanning||decks.deck[1].scanning))||
                      (dialog()==Dialog::AudioDevices&&scanningDevices)||
                      (dialog()==Dialog::Together&&together.scanning);
#if YADA_FULL
        scanning|=pulse.busy||pulse.scanning||(pulse.launching&&cfg.osuPreviewStage<0)||
                  (dest.page==Page::Osu&&!pulse.active()&&!pulse.launching&&
                   (panel.active()||scroll.active()||std::ranges::any_of(artArrival,[&](auto& a){return clock-a.second<.15;})));
#endif
#if YADA_NEW_YEAR
        if(season::festive()&&dest.page==Page::Home&&dest.music&&dest.music->season.pending)onlinePending=true;
#endif
        // Native panels can receive their first async results after the
        // surrounding page settles. Give snapshot captures time to include them.
        if(dest.page==Page::Plugins&&extensions.section==plugins::Panel&&wait<4.)scanning=true;
        bool settled=!scanning&&!importing&&!onlinePending&&pending.empty()&&!waitingRoom&&!settlingArt&&wait>.65&&(!moving||playing);
        // Give each navigation step its own deadline. The first search
        // can use most of the budget before its artist even starts loading.
        bool previewPending=peek.key||!cfg.previewItems.empty()||cfg.previewStepAt>0;
        bool loadingLocal=importing||grouping||!pending.empty()||cfg.previewScroll>0;
        if(settled||wait>(dest.music||scanning||waitingRoom||previewPending?12.:loadingLocal?6.:2.8)){
            if(cfg.hidden&&cfg.preview&&GetEnvironmentVariableW(L"YADAMUSIC_LAUNCH_SNAPSHOT",nullptr,0))
                drawDesktopLaunch();
            if(cfg.hidden&&cfg.overview&&pages.order.size()==1){
                // The single-card visual regression test compares only exposed
                // background. Its content-dependent bounds are in logical units.
                auto face=pages.order.front().face;
                writeText(cfg.root/L"overview-face.txt",std::format(L"{} {} {} {} {}",
                    face.x,face.y,face.w,face.h,scale));
            }
            canvas.capture(cfg.snapshot);cfg.snapshot.clear();PostMessageW(hwnd,WM_CLOSE,0,0);
        }
    }
    // Keep the final composition surface alive through the first real Present.
    auto launchFrame=desktopLaunch;
    if(launchFrame)drawDesktopLaunch();
    auto draw=now()-clock;
    double presentStart{};
    startup::once(trace.submit);
    // The composition window owns the desktop transition. Retain the last
    // presented client until its replacement reaches the window, rather
    // than flashing the final layout behind the first animation frame.
    auto hr=canvas.end(firstInput&&!cfg.report.empty()?&presentStart:nullptr,!desktopLaunch);
    if(FAILED(hr)){
        cancelGesture();sidebar={};
        resetGraphics();return;
    }
    if(desktopLaunch){canvas.occluded=false;moving=true;playbackOnly=false;}
    auto stamp=now();
    if(!cfg.preview){
        artworkBudget.retire(unsigned(metrics.presents),current);
        pruneArtworkHints();
        if(canvas.needsTrim()){
            // The prior timer may predate the final capture. Restart the
            // grace period on this edge, without deferring a pressure event.
            if(trimPending&&!underPressure){
                KillTimer(hwnd,memoryTimer);trimPending=false;
            }
            scheduleTrim();
        }
    }
    if(hr==S_OK&&!cfg.report.empty()){
        if(!metrics.firstCatalog&&dest.music&&!dest.music->local&&!dest.music->result->rows.empty()&&
           loading.progress>=.72f)metrics.firstCatalog=stamp-metrics.start;
        if(!trace.present){
            trace.present=startup::ticks();
            trace.warpModule=GetModuleHandleW(L"d3d10warp.dll")!=nullptr;
            trace.d3dModule=GetModuleHandleW(L"d3d11.dll")!=nullptr;
        }
        if(!canvas.software)startup::once(trace.hardware);
        if(searchFocus&&trace.text&&!query.empty())startup::once(trace.textFrame);
        if(trace.navigation&&dest.page==Page::Queue){
            startup::once(trace.navFrame);
            if(trace.wheel&&scroll.get()>0)startup::once(trace.scrollFrame);
        }
    }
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
        if(firstInput)metrics.inputs.push_back({(clock-firstInput)*1000,draw*1000,
            (stamp-clock-draw)*1000,(stamp-presentStart)*1000,commandCount,waits});
        if(inputStamp)metrics.waiting.previousFrame=(stamp-inputStamp)*1000;
    }
}
void App::animatedLayer(){
    if(!reduce&&!highContrast&&!coverLyrics&&!appleLyrics()&&playing&&expanded&&!island.presenting())
        playerLight(canvas,playerRect,theme.accent,position,expand.unit());
    if(!immersive&&!coverLyrics&&!appleLyrics()&&(expand.unit()<.5f||island.presenting()||searchFocus))islandOverlay();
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
    ThemeScope restore(theme);
    applyArtistPageTheme();
    Rect surface=mainRect;
#if YADA_FULL
    if(dest.page==Page::Osu&&pulse.frame>0)surface=presentedPage();
#endif
    dest.previewWidth=surface.w;
    dest.previewHeight=dest.previewBottom=surface.h;
    if(!previewScope&&musicTransition.pending){
        musicTransition.pending=false;
        if(musicTransition.carry>0){
            // Keep Recents' thumbnail clean before flattening the overlap.
            if(previewReady&&!backstack.empty()&&!backstack.back().preview)
                backstack.back().preview=canvas.previewPage();
            canvas.blendPrevious(musicTransition.carry);
            previewReady=false;
            musicTransition.carry=0;
        }
    }
    if(dest.page==Page::Plugins&&!previewScope)beginStoreMotion(surface);
    canvas.beginPage(surface,theme.surface);
    // The composited page already has a rounded mask. A second inset
    // scissor left flat strips at the top and bottom while scrolling.
    canvas.clip(surface);
    hitClip=mainRect;scope=2;canScroll=false;
    barTitle.clear();barTools=Tools::None;barBack=false;
    // Page introductions and filters share the list transform. The floating
    // toolbar is composed separately and keeps the top hit targets.
    if(continuousPage()){
        hitClip=pageContent();
        if(!canvas.bigSur||artistDetailPage())motionTop=surface.y;
        translate(0,-scroll.get());
    }
    picks.bounds={};
    if(dest.music)for(auto& row:dest.music->shelves)row.bounds={};
    auto refreshPhase=pullRefresh.phase(clock);
    if(!season::festive()&&!reduce&&refreshPhase>=2.16f)canvas.revealPageText(refreshPhase-3.015f);
    body();
    if(artistDetailPage()){
        if(!previewScope&&turntable.hand.song) movingRecord();
        // Fade the complete artist scene up to the physical top edge. The
        // search bar's hit margin is not a second scrolling viewport.
        const auto bodyHeight=lift::artistHeight(mainRect);
        const auto ramp=flow::smooth((float(scroll.get())/bodyHeight-.3f)/.48f);
        const auto depth=pageContent().y-surface.y;
        auto tint=theme.surface.alpha(.12f+.88f*ramp);
        canvas.gradient({surface.x,surface.y,surface.w,depth*.62f},0,tint,tint.alpha(.88f),true);
        canvas.gradient({surface.x,surface.y+depth*.62f,surface.w,depth*.75f},0,tint.alpha(.88f),tint.alpha(0),true);
    }
    if(continuousPage()&&!canScroll){
        translate();
        scroll.jump(0);
    }
    if(!season::festive())canvas.revealPageText(1);
    motionTop=-1;
    canvas.unclip();
    hitClip={0,0,canvas.w(),canvas.h()};
    if(canScroll&&surface.w==mainRect.w){
        auto track=scroller.intersect(pageContent());
        guideScroll(scroll,{mainRect.r()-21,track.y+15,20,track.h-30},L"Scroll",.2f);
    }
    if(dest.page==Page::Plugins&&!previewScope)blendStoreMotion(surface);
    canvas.endPage();
}
Rect App::pageBounds(float split)const{
    const float w=canvas.w(),h=canvas.h(),rail=pm::rail::width(w,canvas.bigSur);
    const float gap=framePad,dock=h<660?80.f:88.f,top=gap;
    const float pw=std::clamp(w*.298f,328.f,440.f);
    // The floating dock overlays a single continuous canvas. Only the
    // scroll range reserves space for it, never the page texture.
    if(canvas.bigSur)return {rail,0,w-rail,h};
    const float bottomSpace=gap+(current?(dock+paneGap)*(1-split):0.f);
    return {rail,top,w-rail-gap-(pw+paneGap)*split,h-top-bottomSpace};
}
void App::layout(){
    providerNotice={};
    upNext.rows=upNext.handle=upNext.chips={};
    const bool hadPanelLyrics=panelLyrics.bounds.h>0;
    panelLyrics.bounds={};
    float w=canvas.w(),h=canvas.h();
    // Apple Lyrics covers the player. Keep the dock where it was until the
    // destination is known, including the direct return through the Island.
    const bool apple=appleLyrics();
    if(!apple)lyricQueueState={};
    if(!apple){
        bool side=sidePlayer(dest.page);
        if(wasApple)panel.jump(side);
        else panel.to(side);
    }
    expand.to(current&&expanded);
    if(!expanded||!current)coverLyrics=false;
    if(!coverLyrics)stage.tools=false;
    stage.reveal.to(coverLyrics);stage.panel.to(stage.tools);
    tick(stage.reveal,{270,.94});tick(stage.panel,{365,.91});
    // Controls fade independently of the fitted photo and the lyric clock.
    auto hoveredControl=byKey(hot);
    bool onFader=hoveredControl&&hoveredControl->action.type==A::Volume;
    const bool enteringApple=apple&&!wasApple;
    const bool leavingApple=!apple&&wasApple;
    if(enteringApple){
        appleReveal.jump(reduce?1:0);
        appleReveal.to(1);
        if(lastArtRect.w>2&&lastArtRect.h>2&&!reduce)setFlight(current,lastArtRect);
        if(hadPanelLyrics&&lyrics.timed&&!lyrics.lines.empty()){
            // Reset Apple Lyrics scroll so lyricColumn anchors immediately to
            // the live playhead line instead of sliding from an old offset.
            scroll.reset();
            freeScrollUntil=0;
        }
        showStageControls();
    }else if(leavingApple){
        appleReveal.jump(0);
        if(!desktopLaunch&&lastArtRect.w>2&&lastArtRect.h>2&&!reduce)setFlight(current,lastArtRect);
        if(showPanelLyrics())panelLyrics.reveal.jump(1);
    }
    wasApple=apple;
    if(apple)tick(appleReveal,{285,.92},.001);
    bool showControls=(!apple&&(!coverLyrics||!playing||stage.tools||upNext.open||onFader||cfg.preview))||
        modal||scrub>=0||pressed||drag.active||touchId||peek.key||(keyboard&&focus)||clock<stage.awakeUntil;
    stage.controls.to(showControls);
    tick(stage.controls,showControls?Token{430,.99}:Token{164,1});
    stage.list=stage.options={};
#if YADA_LYRIC_EFFECTS
    if(!coverLyrics&&!stage.reveal.active())stage.renderer.clear();
#endif
    if(!current)pendingTaskbarQueue=false;
    if(pendingTaskbarQueue&&(panel.goal||expand.goal))toggleUpNext(true);
    if(!panel.goal&&!expand.goal&&upNext.open)toggleUpNext(false);
    tick(panel,dock::settle,.00025);tick(expand,{252,.91});
    if(!current||reduce||apple||(!panel.active()&&!nav.active()&&!shade.entering&&!shade.returning))dockOrigin={};
    panelLyrics.reveal.to(showPanelLyrics());
    tick(panelLyrics.reveal,{305,.96});
    syncVideo();
    if(apple){
        // Keep a real page for Back and Recents, but leave the entire client
        // area to the two columns. Smoothly crossfade from the previous page
        // snapshot while the artwork flies into place.
        mainRect=hitClip={0,0,w,h};playerRect=pages.grip={};
        scope=2;canScroll=false;island.lyric.flying=false;
        float reveal=reduce?1.f:appleReveal.unit();
        canvas.beginPage(mainRect,theme.bg);
        appleLyricView(reveal);
        canvas.endPage();
        float easeR=flow::smooth(reveal);
        if(easeR<.999f&&canvas.hasPrevious()){
            canvas.box(mainRect,0,theme.bg);
            Rect prevRect=lastMainRect.w>2&&lastMainRect.h>2?lastMainRect:mainRect;
            canvas.drawPage(prevRect,true);
            canvas.drawPage(mainRect,false,easeR);
        }else canvas.drawPage(mainRect);
        lastArtRect=artRect;
        return;
    }
    float rail=pm::rail::width(w,canvas.bigSur);
    float gap=canvas.bigSur?(w<740?10.f:16.f):framePad;
    float pw=std::clamp(w*.298f,328.f,440.f);
    float split=panel.unit(),grown=expand.unit();
    float top=canvas.bigSur?76.f:gap;
    float dock=h<660?80.f:88.f;
    Rect side{w-gap-pw,top,pw,h-top-gap};
    Rect bottom{rail,h-dock-gap,w-rail-gap,dock};
    if(canvas.bigSur){
        float width=std::min(828.f,w-rail-30);
        bottom={rail+(w-rail-width)*.5f,h-TitleBar::dockHeight-TitleBar::dockOffset,width,TitleBar::dockHeight};
        // A continuous music canvas underneath the toolbar and shelves.
        if(!immersive&&!pages.covered())canvas.box({rail,0,w-rail,h},0,theme.surface);
    }
    Rect full{gap,gap,w-gap*2,h-2*gap};
    if(immersive||canvas.bigSur)full={0,0,w,h};
    else full=mix(full,Rect{0,0,w,h},stage.reveal.unit());
    // Keep responsive breakpoints and scrolling fixed during navigation.
    // Manual minimize and window resize still lay out the same live page.
    const dock::Path travel(split);
    mainRect=pageBounds(dockOrigin.w>0?float(panel.goal):travel.vertical);
    // The glass shader samples the actual page. Keep it at native scale
    // behind overlays so text and thin rules stay on the same pixel grid.
    playerRect=mix(travel.place(bottom,side),full,grown);
    if(!coverLyrics&&!immersive){
        const float pull=playerPull.get();
        playerRect.y+=pull;
        bottom.y+=pull;side.y+=pull;full.y+=pull;
    }
    // The opaque Recents backdrop covers the window chrome, player and
    // search lens. The card samples the page texture directly while panning.
    bool covered=pages.covered();
    // Keep the outgoing page behind the growing player. Cutting it on the
    // first frame makes the whole client flash the window background.
    bool blending=!immersive&&stage.reveal.active()&&!island.presenting();
#if YADA_FULL
    pulse.frame=0;
    if(dest.page==Page::Osu&&!covered&&!expanded&&!pages.visible()&&!sidebar.active){
        advanceOsuFrame();
        float slide=pulse.flight.at(9)*(dock+gap+12);
        bottom.y+=slide;
        playerRect.y+=slide;
    }
#endif
    const bool showChrome=!covered&&!immersive&&(!coverLyrics||blending);
    // Keep the buttons in front of the full-bleed library during both
    // directions of a slide, including a cancelled Control Center launch.
    const bool overArt=canvas.bigSur;
    startup::once(startup::log.chrome);
    auto topControls=visible.size();
    if(grown<.999f&&!immersive&&(!coverLyrics||blending)){
        if(!covered){
            auto dim=overview::smooth(std::min(1.f,pages.drawer.unit()*1.5f));
            if(dim<1){
                if(dim>0)canvas.mask({0,pm::rail::top,rail,h-pm::rail::top},0,1-dim);
                navigation();
                startup::once(startup::log.rail);
                if(dim>0)canvas.unmask();
            }
        }
        bool pan=drag.type==Drag::Type::PanCards||drag.type==Drag::Type::RemoveCard||pages.offset.active()||
            pages.trail.active()||(covered&&std::ranges::any_of(pages.order,[](auto& card){return card.dismiss.active();}));
        if(covered&&pages.recent&&pan&&canvas.hasPage(mainRect)&&!loading.waiting&&
           loading.progress>=1&&pending.empty()&&!flying&&pageEntry>=1&&!arrival.active())return;
        if(!styleReveal.active()&&!sidebar.active&&!peek.key&&!modal&&!guide.active&&!nav.active()&&!expand.active()&&!pullRefresh.active()&&!canvas.framebuffer()&&!recordFrame)
            refreshRecentPreview();
        auto firstControl=visible.size();
        // Keep the origin still under the finger. Player controls and audio
        // stay live, but a long drag does not lay out a hidden feed each frame.
        if(!sidebar.active||drag.type!=Drag::Type::Rail||!canvas.hasPage(mainRect))composePage();
        startup::once(startup::log.page);
        if(sidebar.active){
            railLayer();
            // Off-screen controls are not interactive during a scrub.
            if(drag.type==Drag::Type::Rail||sidebar.lift.unit()>.12f)visible.resize(firstControl);
        }else if(fullEdition&&pullRefresh.active()&&!reduce){
            drawRefresh();
            // The texture has moved away from its normal hit targets.
            if(pullRefresh.running()||pullRefresh.drop.unit()>.01f)visible.resize(firstControl);
        }else{
            pageLayer();
            if(dest.page==Page::Library&&dest.tab==Tab::Folders)folderLenses(firstControl);
            if(fullEdition&&pullRefresh.active())drawRefresh();
        }
#if YADA_FULL
        if(osuGlassReady())osuGlassFilters();
#endif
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
        if(musicTransition.active&&!reduce&&nav.unit()<.45f&&!shade.entering&&!shade.returning){
            // No click-through into invisible content. The rail stays live.
            visible.resize(firstControl);
        }else if(!musicTransition.active&&!reduce&&nav.unit()<1&&canvas.hasPrevious()&&!shade.entering&&!shade.returning){
            // During the push, controls travel with their pane. Never let a
            // click on an outgoing row activate a hidden destination.
            float priorWidth=dockOrigin.w>0?dockOrigin.w:mainRect.w;
            dock::Slide slide(returningPage?mainRect.w:priorWidth,returningPage?priorWidth:mainRect.w,
                              returningPage?nav.unit():1-nav.unit());
            float dx=returningPage?slide.parentOffset:slide.seam;
            Rect exposed=mainRect;
            if(returningPage)exposed.w=slide.seam;
            else if(dockOrigin.w>0){exposed.x+=dx;exposed.w=slide.frontWidth;}
            for(size_t j=firstControl;j<visible.size();++j)
                visible[j]->bounds=visible[j]->bounds.move(dx,0).intersect(exposed);
        }
    }
    if(showChrome&&!overArt&&grown<.999f)chrome();
    if(overArt&&(shade.entering||shade.returning))settingsLayer();
    if(showChrome&&overArt&&grown<.999f&&(dest.page!=Page::Plugins||extensions.section==plugins::Panel)){
        float alpha=1;
#if YADA_FULL
        if(dest.page==Page::Osu)alpha-=pulse.frame;
        if(pullRefresh.active()&&!reduce)alpha*=1-flow::smooth(pullRefresh.drop.unit()*2);
#endif
        if(alpha>0&&!artistDetailPage()){
            // A single fade let scrolling titles show through the fixed title.
            // Hold a translucent tint through the text baseline, then taper
            // smoothly below the toolbar instead of cutting the list there.
            constexpr float base=TitleBar::musicCenter+13;
            auto tint=theme.surface.alpha(.89f*alpha);
            canvas.gradient({mainRect.x,0,mainRect.w,base},0,theme.surface.alpha(.96f*alpha),tint,true);
            canvas.gradient({mainRect.x,base,mainRect.w,TitleBar::musicTop+15-base},0,
                            tint,theme.surface.alpha(0),true);
        }
        chrome();
    }
    if(covered)return;
    if(blending){
        if(grown<.5f||island.presenting()){
            drawIsland();
            islandOverlay();
        }
        canvas.box({0,0,w,h},0,Color::rgb(0x000000).alpha(stage.reveal.unit()));
        // These controls are visual remnants only while the cover moves.
        if(coverLyrics||stage.reveal.unit()>.5f){visible.clear();topControls=0;}
    }
    if(grown>.01f){
        if(grown>.5f&&visible.size()>topControls){
            if(overArt)std::erase_if(visible,[](const Control* n){
                switch(n->action.type){
                case A::Close:case A::Minimize:case A::Maximize:case A::Import:case A::Controls:case A::Drawer:case A::UpdateReady:return false;
                default:return true;
                }
            });
            else visible.resize(topControls);
        }
    }
    scope=5;
    startup::once(startup::log.pane);
    if(current)player(bottom,side,full);
    else cornerButton({w-gap-44,h-52,40,40});
    if(canvas.bigSur&&showChrome&&grown>0&&!roomInFlight()){
        hitClip={0,0,w,h};
        windowButtons({},0,theme.ink);
    }
    if(!canvas.bigSur&&showChrome&&!roomInFlight()){
        // Draw last so the player mask never hides window commands.
        hitClip={0,0,w,h};
        if(scroll.get()>0&&split<1&&grown<1&&dest.page!=Page::Osu){
            Rect first=roomMotion::windowButton(0,w,{},0);
            Rect last=roomMotion::windowButton(2,w,{},0);
            float opacity=.86f*(1-split)*(1-grown)*std::min(1.f,float(scroll.get())/36);
            canvas.box({first.x,first.cy()-18,last.r()-first.x,36},18,theme.surface.alpha(opacity));
        }
        windowButtons({},0,mix(theme.ink,theme.onTint,std::max(split,grown)));
    }
    if(!recordFrame&&!reduce&&!highContrast&&!coverLyrics&&playing&&grown>0&&!island.presenting())
        playerLight(canvas,playerRect,theme.accent,position,grown*(1-stage.reveal.unit()));
    lastArtRect=artRect;
    lastMainRect=mainRect;
    hitClip={0,0,w,h};
    advanceFlight();
    const float gripHeight=std::max(12.f,gap);
    float gripY=h-gripHeight;
#if YADA_FULL
    if(dest.page==Page::Osu)gripY+=32*pulse.flight.at(11);
#endif
    if((!guide.coversPlayer()||guide.peeking()||guide.step==Guide::Done)&&!expanded&&grown<.01f&&loaded&&!pages.inOverview()&&!pages.recent)homeIndicator({0,gripY,w,gripHeight});
    else pages.grip={};
    if(importing){
        auto r=Rect{mainRect.x+32,mainRect.b()-21,mainRect.w-64,16};
        canvas.wave(r,.9f,reduce?0.f:2.6f,float(std::fmod(clock*60,32.)),theme.accent,theme.high);
        moving|=!reduce;
    }
}
Rect App::drawerButtonRect()const{
    return {rail::width(canvas.w())*.5f-19,14,38,38};
}
void App::drawerButton(){
    if(canvas.bigSur||dest.page==Page::Plugins)return;
    scope=0;
    auto box=drawerButtonRect();
#if YADA_FULL
    if(dest.page==Page::Osu)box.y-=82*pulse.flight.at(2);
#endif
    auto& n=node(A::Drawer,box,pages.menu?L"Close navigation drawer":L"Open navigation drawer",pages.menu);
    state(n,box,19,theme.ink);
    if(canvas.materialIcon(ic::menu,box,23,theme.ink,pages.drawer.unit()))return;
    float u=pages.drawer.unit(),h=reduce?0.f:n.hover.unit();
    for(int j=-1;j<=1;++j){
        float length=8+(j==0?2:-1)*h;
        float dy=j*5*(1-u),angle=j*u*.785398f;
        float dx=length*std::cos(angle),rise=length*std::sin(angle);
        canvas.line(box.cx()-dx,box.cy()+dy-rise,box.cx()+dx,box.cy()+dy+rise,1.9f,
                    theme.ink.alpha(j?1.f:1-u));
    }
}
void App::musicBar(){
    if(expanded||expand.unit()>.01f||pages.visible()||island.presenting())return;
#if YADA_FULL
    if(canvas.bigSur&&dest.page==Page::Osu&&pulse.flight.live())return;
#endif
    const auto slots=rail::MusicBar(canvas.w());
    const auto search=island.shell;
    const bool mac=canvas.bigSur;
    float x=mac?slots.left:mainRect.x+10;
    Color background=mac?Color{}:theme.low.alpha(.88f);
    constexpr float cy=TitleBar::musicCenter;
    if(dest.page!=Page::Plugins&&barBack&&search.x>=x+36){
        Action pop=A::Back;
#if YADA_FULL
        if(dest.page==Page::Remix&&deckKeys.open)pop=A::DeckKeys;
        if(!mac&&dest.page==Page::Osu)x-=85*pulse.flight.at(1);
#endif
        auto& previousPage=button(pop,{x,cy-18,34,36},ic::chevron_left,
                                  pop.type==A::Back?L"Back":L"Back to Remix",background,theme.accent,20,mac?8.f:18.f);
        previousPage.connected=dest.viaPanel;
        previousPage.hideTooltip=true;
        x+=38;
    }
    float right=mac?canvas.w()-16:std::min(mainRect.r()-12,canvas.w()-148)-(updateVersion.empty()?0.f:44.f);
    const float available=right-search.r()-6;
    auto finishBar=[&]{
        if(nativeUI)nativeAccessories(x,right,search,cy);
        const float room=search.x-x-10;
        if((mac||artistDetailPage())&&!barTitle.empty()&&room>34){
            float size=room<100?16.f:room<150?18.f:21.f;
            Rect rect{x+2,cy-20,room-2,40};
            if(!nativeUI||!nativeTitle(rect,barTitle,size))canvas.text(barTitle,rect,size,theme.ink,720,Left,0,false,-.35f);
        }
    };
    if(available<28){finishBar();return;}
    const float slot=mac?std::min(42.f,available/4):38.f;
    auto command=[&](Action act,wchar_t icon,View label,bool warning=false){
        float w=std::min(40.f,slot);
        if(right-w<search.r()+3)return;
        right-=w;
        button(act,{right,cy-18,mac?w:35.f,36},icon,label,background,warning?theme.red:theme.accent,19,mac?8.f:18.f,true);
    };
    auto page=dest.page;
    switch(barTools){
    case Tools::Home:
        command({A::Nav,Id(Page::Stats)},ic::history,L"Listening stats");
        break;
    case Tools::Radio:{
        bool enabled=!tunerArtists.empty();
        auto box=Rect{right-std::min(142.f,available),cy-17,std::min(142.f,available),34};
        right=box.x;
        auto& create=node(A::BuildStation,box,L"Create radio");
        create.disabled=!enabled;
        auto face=box.inset(1.5f*create.press.unit());
        auto ink=enabled?theme.onAccent:theme.sub;
        canvas.box(face,8,enabled?theme.accent:theme.low);state(create,face,8,ink);
        const bool label=face.w>=90;
        animatedIcon(create,ic::radio,label?Rect{face.x+6,face.y,24,face.h}:face,18,ink,true);
        if(label)canvas.text(face.w>=124?L"Create radio":L"Create",
                             {face.x+31,face.y,face.w-37,face.h},13,ink,620,Mid);
        break;
    }
    case Tools::Library:
        if(page==Page::Library&&!filter.empty())command(A::ClearFilter,ic::check,L"Done");
        else if(page==Page::Playlists){
            command(A::CreateList,ic::add,L"New");
            if(smart)command({A::Plugin,plugins::Smart,1},ic::tune,L"Smart Mix");
        }else if(dest.smartId&&smart)command({A::Plugin,plugins::Smart,2},ic::tune,L"Edit Smart Mix");
        else if(page==Page::Queue){
            command(A::ClearQueue,ic::playlist_remove,L"Clear upcoming songs");
            command(A::SaveQueue,ic::playlist_add,L"Save as playlist");
        }else if(dest.playlist){
            command(A::DeleteList,ic::delete_,L"Delete playlist",true);
            command(A::Export,ic::download,L"Export playlist");
            command(A::AddList,ic::add,L"Add songs");
        }else if(page==Page::History)command(A::ClearHistory,ic::delete_,L"Clear history");
        else if(page==Page::Library||page==Page::Liked)command(A::Sort,ic::sort,L"Sort");
        break;
    case Tools::Bookmarks:command(A::Bookmark,ic::bookmark_add,L"Bookmark current position");break;
    case Tools::Lyrics:
        if(current){
            command({A::LyricSources,1},ic::manage_search,L"Lyrics sources");
            command(A::FindLyrics,ic::search,L"Find lyrics for this song");
            command(A::ImportLyrics,ic::upload_file,L"Import lyrics");
        }
        command(A::LyricSettings,ic::settings,L"Lyrics list settings");break;
    case Tools::Shortcuts:command(A::Shortcuts,ic::keyboard,L"Keyboard shortcuts");break;
    case Tools::Sort:command(A::Sort,ic::sort,L"Sort");break;
#if YADA_FULL
    case Tools::Studio:
        command(A::Devices,ic::headphones,L"Audio devices");
        command(A::DeckKeys,ic::keyboard,L"DJ keys");
        command(A::Listen,ic::mic,L"Karaoke room");
        break;
    case Tools::Deck:
        command({A::DeckKeys,2},ic::refresh,L"Defaults");
        command({A::DeckKeys,1},ic::keyboard,deckKeys.enabled?L"Keys on":L"Keys off");
        break;
#endif
    case Tools::Equalizer:command(A::StudioReset,ic::refresh,L"Reset EQ");break;
    default:break;
    }
    finishBar();
}
void App::chrome(){
    float w=canvas.w();
    scope=0;
    if(pages.drawer.unit()<=.001f)drawerButton();
    const bool updateReady=!updateVersion.empty()&&!roomInFlight()&&!pulse.active();
    constexpr auto restartLabel=L"Update ready · Restart YadaMusic";
    if(canvas.bigSur){
        if(updateReady){
            Rect target{TitleBar::lights().r(),TitleBar::lights().y,26,TitleBar::lights().h};
            auto& n=node(A::UpdateReady,target,restartLabel);
            float radius=10.f+n.hover.unit()-.9f*n.press.unit();
            auto badge=target.center(2*radius,2*radius);
            canvas.box(badge,radius,theme.accent);
            state(n,badge,radius,theme.onAccent);
            canvas.icon(ic::arrow_upward,badge,15,theme.onAccent,true);
        }
        shade.grouped=false;
        float fade=0;
#if YADA_FULL
        if(pullRefresh.active()&&!reduce)fade=flow::smooth(pullRefresh.drop.unit()*2);
#endif
        if(fade<1){
            if(fade>0)canvas.mask({0,0,w,TitleBar::musicTop},0,1-fade);
            musicBar();
            if(fade>0)canvas.unmask();
        }
        if(!roomInFlight()&&expand.unit()==0)windowButtons({},0,theme.ink);
        return;
    }
    shade.grouped=false;
    musicBar();
    if(updateReady){
        float right=std::min(pageBounds(panel.unit()).r()-12,w-148);
        button(A::UpdateReady,{right-38,15,38,38},ic::arrow_upward,restartLabel,theme.accent,theme.onAccent,20,19);
    }
}
void App::windowButtons(Rect first,float progress,Color playerInk){
    if(canvas.bigSur&&dest.page==Page::Plugins&&extensions.section!=plugins::Panel&&!progress&&expand.unit()<.5f)return;
    bool zoomed=IsZoomed(hwnd);
    const Part buttons[]{
        {A::Minimize,ic::remove,L"Minimize"},
        {A::Maximize,zoomed?ic::filter_none:ic::crop_square,zoomed?L"Restore":L"Maximize"},
        {A::Close,ic::close,L"Close"}
    };
    auto oldScope=std::exchange(scope,0);
    auto ink=mix(playerInk,theme.onTint,progress);
    const bool cluster=canvas.bigSur&&progress<.01f&&TitleBar::lights().has(mx,my);
    const bool highlight=cluster||(!progress&&keyboard&&std::ranges::any_of(buttons,[&](const Part& b){
        auto target=byKey(focus);return target&&target->action.type==b.action.type;
    }));
    for(int i=0;i<3;i++){
        const auto& part=buttons[i];
        auto r=roomMotion::windowButton(i,canvas.w(),first,progress);
        if(canvas.bigSur){
            r=mix(TitleBar::light(i),roomMotion::windowButton(i,canvas.w(),first,1),progress);
            if(!progress&&storeRail.position.active())
                r.x+=storeRail.offset(false,rail::width(canvas.w(),true));
        }
#if YADA_FULL
        if(dest.page==Page::Osu)r.y-=80*pulse.flight.at(i+4);
#endif
        auto& n=node(part.action,r,part.name);
        float down=n.press.unit(),over=n.hover.unit();
        if(canvas.bigSur){
            n.hideTooltip=true;
            constexpr uint32_t colors[]={0xffbd2e,0x28c840,0xff5f57};
            constexpr uint32_t marks[]={0x885300,0x045b13,0x800804};
            const float x=r.cx(),y=r.cy(),d=8.25f-.85f*down;
            auto colour=mix(Color::rgb(colors[i]),Color::rgb(marks[i]),.27f*down);
            canvas.gradient(r.center(2*d,2*d),d,mix(colour,Color::rgb(0xffffff),.075f),colour,true);
            if(keyboard&&focus==n.key)focusLayer(r.center(20,20),10,theme.accent,1.5f,1);
            auto glyph=Color::rgb(marks[i]).alpha(highlight?1.f:over);
            if(i==0)canvas.line(x-4.2f,y,x+4.2f,y,1.85f,glyph);
            if(i==2)for(float sign:{-1.f,1.f})canvas.line(x-3.1f,y-3.1f*sign,x+3.1f,y+3.1f*sign,1.85f,glyph);
            if(i==1&&glyph.a>0)for(float sign:{-1.f,1.f}){
                float a=sign*(zoomed?1.f:3.6f),b=sign*(zoomed?4.f:-1.1f);
                canvas.line(x+a,y+a,x+a,y+b,1.35f,glyph);
                canvas.line(x+a,y+a,x+b,y+a,1.35f,glyph);
                canvas.line(x+a,y+b,x+b,y+a,1.35f,glyph);
                canvas.line(x+a,y+(a+b)*.5f,x+(a+b)*.5f,y+a,1.8f,glyph);
            }
            continue;
        }
        float seam=std::lerp(20.f,.15f*r.h,progress)+1.6f*over-2*down;
        auto ends=groups::ends(i+1,4,r.h*.5f,seam);
        groupCell(r,ends,theme.surface.alpha(.64f*progress),&n,ink,false);
        auto size=std::lerp(i==1?17.f:19.f,i==1?first.h*.47f:first.h*.54f,progress);
        animatedIcon(n,part.icon,r,size,ink);
    }
    scope=oldScope;
}
void App::pruneArtworkHints(){
    if(noArt.size()>residency::missingCovers||seeds.size()>residency::paletteKeys){
        constexpr Id full=Id(1)<<63;
        auto displayed=[&](Id key){
            Id id=key&~full;
            return id==current||pending.contains(key)||
                std::ranges::any_of(visible,[id](auto control){return control->action.arg==id;});
        };
        residency::pruneHints(noArt,residency::missingCovers,displayed);
        residency::pruneHints(seeds,residency::paletteKeys,[&](const auto& item){
            return displayed(item.first)||canvas.imageSize(item.first)||canvas.imageSize(item.first|full);
        });
    }
}
void App::uploadArt(size_t key,Pixels& pixels,int requested){
    bool upgrade=canvas.imageSize(key)>0;
    canvas.upload(key,std::move(pixels),requested);
    if(!canvas.starting()&&!cfg.preview)scheduleTrim();
    if(reduce||upgrade)return;
    // The main frame clock stands still in the tray while the taskbar
    // keeps requesting covers. Use the arrival clock for both timestamps.
    const auto stamp=now();
    if(artArrival.size()>96)std::erase_if(artArrival,[&](auto& v){return stamp-v.second>.28;});
    artArrival[key]=stamp;
}
bool App::drawArt(size_t key,Rect r,float radius,float focusY){
    auto it=artArrival.find(key);
    if(it==artArrival.end())return canvas.image(key,r,radius,1,focusY);
    float t=std::clamp(float((clock-it->second)/.12),0.f,1.f);
    // The particles already animate the reveal. Sample a newly decoded
    // cover at full opacity while composing their hidden destination, so
    // its normal arrival fade cannot contribute placeholder pixels.
    bool preparing=!season::festive()&&(scope==2||scope==7)&&pullRefresh.running()&&pullRefresh.phase(clock)<3.04f;
    if(t>=1||reduce||preparing){
        artArrival.erase(it);
        return canvas.image(key,r,radius,1,focusY);
    }
    moving=true;
    // Keep the crop fixed while the new pixels settle over the old sleeve.
    if(radius>0)canvas.mask(r,radius);else canvas.clip(r);
    bool hasThumbnail=(key>>63)&&canvas.image(key&0x7fffffffffffffffull,r,0,1,focusY);
    float q=(1-t)*(1-t);
    if(!hasThumbnail)loadingArt(r,0,key,q);
    bool ok=canvas.image(key,r.inset(-r.w*.035f*q),0,1-q,focusY);
    if(radius>0)canvas.unmask();else canvas.unclip();
    return ok;
}
void App::substituteArt(Id id,Rect r,float radius,bool folderTile){
    // Keep a distinct visual identity for songs with no embedded cover,
    // unavailable thumbnails and radio seeds that have only an artist name.
    auto identity=id^(id>>32);
    constexpr shape::Form styles[]={shape::Form::Sunny,shape::Form::Clover,shape::Form::Cookie,
                                    shape::Form::Fan,shape::Form::SoftSquare,shape::Form::Diamond};
    auto d=std::min(r.w,r.h);
    auto fill=mix(theme.tint,theme.alt,float((identity*7)%17)/16);
    auto ink=mix(theme.onTint,theme.onAlt,float((identity*7)%17)/16);
    if(folderTile){
        // The seated sleeve and its projected face share the same artwork.
        // Keep a whole screen of missing covers within the brush cache.
        // The same song keeps its colour in the pocket and the open grid.
        auto shade=uint32_t(identity*0x9e3779b9u)>>29;
        auto tint=Color::rgb((shade*0x9e3779b9u)&0xffffffu);
        auto base=mix(theme.tint,theme.alt,shade/7.f);
        ink=mix(theme.onTint,theme.onAlt,shade/7.f);
        canvas.gradient(r,radius,mix(base,tint,.24f),mix(base,theme.accent,.27f));
        canvas.icon(ic::music_note,r,d*.43f,ink,true);
        return;
    }
    if(canvas.bigSur){
        // One restrained sleeve, including small previews and queue thumbnails.
        auto paper=mix(theme.low,theme.high,.55f);
        auto tint=mix(paper,theme.accent,.08f+.04f*float(identity%4));
        canvas.gradient(r,radius,paper,tint,true);
        canvas.icon(ic::music_note,r,d*.42f,theme.sub.alpha(.79f),true);
        return;
    }
    if(previewControls){
        // Real artwork stays visible. A missing image only needs a glyph.
        canvas.icon(ic::music_note,r,d*.43f,theme.accent,true);
        return;
    }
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
void App::cover(Id id,Rect r,float radius,bool full,bool folderTile){
#if YADA_FULL
    if(pulse.maps.contains(id)){osuCover(id,r,radius);return;}
#endif
    if(r.w<1||r.h<1||!id)return;
    size_t key=full?(id|0x8000000000000000ull):id;
    float edge=std::max(r.w,r.h)*scale;
    int size=artworkSize(edge,full);
    // Avoid a 384px decode for each small folder tile. Keep a little
    // headroom for hover and quantise requests across nearby window sizes.
    if(folderTile&&edge>100&&edge<=224)size=edge<=144?192:288;
    if(canvas.imageSize(key)>=size&&drawArt(key,r,radius))return;
    if(!full&&drawArt(id|0x8000000000000000ull,r,radius))return;
    if(folderTile&&noArt.contains(key)&&!canvas.imageSize(key)&&!together.keys.contains(id)){
        substituteArt(id,r,radius,true);
        return;
    }
    queueCover(id,size,full);
    if(drawArt(key,r,radius)||(full&&drawArt(id,r,radius)))return;
    auto remote=together.keys.find(id);
    if(pending.contains(key)||(remote!=together.keys.end()&&
        together.downloading.contains(remote->second|(full?lan::fullArt:0))))loadingArt(r,radius,key);
    else substituteArt(id,r,radius,folderTile);
}
// Request pixels independently of the normal player's placeholders.
// Pulse shares the same cache and background workers for both sources.
void App::queueCover(Id id,int size,bool full){
    if(requestRoomArt(id,full))return;
    size_t key=full?(id|0x8000000000000000ull):id;
    artworkBudget.seen(key,unsigned(metrics.presents));
    if(!pending.contains(key)&&!noArt.contains(key)&&pending.size()<32){
        if(auto t=song(id)){
            if(t->music()){queueMusicCover(id,t->links().image,size,full);return;}
            auto job=artworkBudget.admit(key,size,unsigned(metrics.presents),id==current);
            if(!job)return;
            pending.insert(key);
            // Local WIC lookup needs only the path. Never copy credits,
            // search strings or playback metadata to the artwork queue.
            auto loadCover=[this,key,id,size,job,path=t->path]()mutable{
                Pixels result;
                if(!job->obsolete.load(std::memory_order_relaxed)){
                    Track source;source.path=std::move(path);
                    result=artwork(source,size);
                }
                post([this,key,id,size,job,p=std::move(result)]()mutable{
                    pending.erase(key);artworkBudget.finish(key);
                    if(job->obsolete.load(std::memory_order_relaxed))return;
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
            auto schedule=[this,id,full,load=std::move(loadCover)]()mutable{
                if(id==current)pictures.enqueueInteractive(std::move(load),true);
                else pictures.enqueue(std::move(load),full);
            };
            // Keep the placeholder and cache key live. Starting the decoder
            // and its I/O can wait until the first frame has been submitted.
            if(collectingArtwork)initialArtwork.emplace_back(std::move(schedule));
            else schedule();
        }
    }
}
void App::beginScroll(float y,float bottomInset){
    rowsTop=y;
    // Push the clip in pane coordinates, independent of the current
    // translation. Keep the input region below the fixed search field.
    translate();
    scroller={mainRect.x,mainRect.y,mainRect.w,mainRect.h-bottomInset};
    canvas.clip(scroller);canScroll=true;
    hitClip=scroller.intersect(pageContent());
    if(canvas.bigSur&&dest.page==Page::Plugins&&extensions.section!=plugins::Panel&&mainRect.x>=150)
        hitClip=scroller;
    if(dest.page==Page::Osu){
        hitClip.h=std::max(0.f,hitClip.b()-rowsTop);
        hitClip.y=rowsTop;
    }
    translate(0,-scroll.get()+12*(1-entryProgress(1)));
}
void App::endScroll(float bottom){
    translate();canvas.unclip();hitClip=mainRect;contentBottom=bottom;
    // A short list has no content below its last row. Preserve the entire
    // pane for layouts with fixed footers, secondary columns or overlays.
    switch(dest.page){
    case Page::Library:case Page::Liked:case Page::Playlists:case Page::History:
    case Page::Queue:case Page::Collection:case Page::Daily:case Page::Stats:
    case Page::Bookmarks:case Page::Duplicates:
        if(!dest.music&&scroll.get()>=0)
            dest.previewBottom=std::min(mainRect.h,bottom-mainRect.y+32);
        break;
    default:break;
    }
    if(canvas.bigSur)contentBottom+=std::max(0.f,scroller.b()-pageContent().b());
    else if(!current)contentBottom+=32;
    maxScroll=std::max(0.f,contentBottom-scroller.b()+22);
    float before=scroll.get();
    const float viewport=std::max(1.f,std::min(scroller.b(),pageContent().b())-
        (dest.page==Page::Osu?rowsTop:pageContent().y));
    scroll.bounds(maxScroll,viewport,reduce);
    moving|=scroll.active()||before!=scroll.get();
}
void App::guideScroll(ScrollMotion& list,Rect track,View name,float opacity){
    auto guide=scrollThumb(list,track.h,float(list.page()));
    if(guide.max<=1||track.h<20){thumbRect=scrollTrack={};return;}
    scrollTrack=track;
    auto& n=node(A::Scroll,track,name);n.range=true;n.vertical=true;n.lo=0;n.hi=guide.max;n.value=guide.pos;
    float width=4+3*n.hover.unit()+n.press.unit();
    thumbRect={scrollTrack.cx()-width/2,scrollTrack.y+guide.offset,width,guide.size};
    canvas.box(thumbRect,width*.5f,theme.sub.alpha(opacity+.34f*n.hover.unit()+.22f*n.press.unit()));
    if(keyboard&&focus==n.key)focusLayer(thumbRect,3,theme.accent,2,-2);
}
void App::setScroll(double value,bool animate){
    if(!canScroll)return;
    scroll.advanceTo(now());breakFollow();
    if(!animate||reduce)scroll.jump(value);else scroll.to(value);
    request();
}
}
