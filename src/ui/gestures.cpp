#include "ui/app.h"
#include "startup.h"
#include "ui/control_center.h"
#include <windowsx.h>
namespace pm {
void App::scrollSettings(){
    SystemParametersInfoW(SPI_GETWHEELSCROLLLINES,0,&wheelLines,0);
    SystemParametersInfoW(SPI_GETWHEELSCROLLCHARS,0,&wheelChars,0);
}
void App::breakFollow(bool side){
    if(side){
        panelLyrics.manualUntil=now()+4;SetTimer(hwnd,panelFollowTimer,4010,nullptr);
    }else if(dest.page==Page::Lyrics){
        freeScrollUntil=now()+4;SetTimer(hwnd,6,4010,nullptr);
    }
}
ScrollMotion* App::gestureSurface(Drag::Type type){
    using T=Drag::Type;
    switch(type){
    case T::PageScroll:
        if(dest.page==Page::Plugins&&extensions.section==plugins::Code&&
           extensions.confirm==plugins::Cancel&&!extensions.selected.empty()&&pluginTreeBounds.has(drag.x,drag.y))
            return &pluginTreeScroll;
        return &scroll;
    case T::PanelLyrics:return &panelLyrics.scroll;
    case T::PreviewList:return peek.browsing()?&peek.stack.back().list:nullptr;
    case T::MenuScroll:return modal?&menuScroll():nullptr;
    case T::QueueList:return &upNext.list;
    case T::QueueChips:return &upNext.filters;
    case T::EffectsList:return &stage.scroll;
    case T::Carousel:if(auto row=carousel(drag.carousel))return &row->offset;break;
    default:break;
    }
    return nullptr;
}
void App::releaseCandidates(Drag::Type keep){
    for(auto t:{drag.horizontal,drag.vertical}){
        if(t==keep)continue;
        if(auto surface=gestureSurface(t);surface&&surface->held()){
            surface->release(1);
            if(t==Drag::Type::Carousel)if(auto row=carousel(drag.carousel))row->snap();
        }
    }
}
App::TabNeighbors App::tabGestures(Action target)const{
    // Read the visible tab order, including wrapped search filters. Never
    // manufacture an adjacent destination that isn't offered on this page.
    A group=A::None;
    if(dest.page==Page::Library)group=A::Tab;
    if(dest.page==Page::Settings)group=A::SettingsSection;
    if(dest.music&&(accountSection(dest.page)||(dest.page==Page::Home&&account.signedIn())))group=A::LibrarySource;
    if(dest.page==Page::Search&&dest.music){
        if(target.type==A::SearchSource)group=A::SearchSource;
        else if(!dest.music->local)group=A::MusicFilter;
    }
    if(dest.page==Page::Music&&dest.music&&dest.music->query.page!=yt::Page::Explore)group=A::Catalog;
    if(group==A::None)return {};
    TabNeighbors adjacent;
    bool found=false;
    for(auto n:accessible){
        auto a=n->action;
        if(a.type!=group||n->disabled||!mainRect.has(n->bounds.cx(),n->bounds.cy()))continue;
        if(group==A::MusicFilter&&a.arg>Id(yt::Filter::Playlists))continue;
        if(group==A::Catalog&&(!n->connected||a.arg>Id(yt::Page::Releases)))continue;
        if(found){adjacent.next=a;break;}
        if(n->selected)found=true;
        else adjacent.previous=a;
    }
    return found?adjacent:TabNeighbors{};
}
bool App::gestureStart(float x,float y){
    using T=Drag::Type;
    wheelTabs={};wheelStream={};
    if(drag.type!=T::None)cancelGesture();
    if(!loaded)return false;
    if(pullRefresh.wheelEnd)pullRefresh.cancel();
    if(pullRefresh.running()&&mainRect.has(x,y)&&!modal&&!shade.active&&!pages.active()&&!expanded){
        // Let the usual direction threshold distinguish a tap to skip from
        // a new scroll contact. Neither may activate a hidden song.
        drag.type=T::Pending;drag.interrupted=true;
        drag.horizontal=drag.vertical=T::Ignore;
        drag.x=drag.lastX=x;drag.y=drag.lastY=y;
        if(!touching)SetCapture(hwnd);
        return true;
    }
    auto n=at(x,y);
    auto target=n?n->action:Action{};
    auto type=target.type;
    // An empty hit on the moving Settings mask must not start a scroll,
    // rail scrub or player gesture in the layout behind it.
    if(!n&&!shade.active&&controls::SettingsFlight::blocksInput(shade.entering,shade.returning,shade.launch.unit()))
        return true;
    if(queueSwipe.motion.phase==QueueSwipeMotion::Phase::Removing)return true;
    bool closingRow=queueSwipe.motion.open();
    if(closingRow){
        if(type==A::QueueSwipe)return false;
        // Let the user grab the exposed row again to reverse or finish it.
        // A tap on its face only closes the action, never jumps playback.
        if(type!=A::Jump||!queueSwipe.matches(target,upNext.rows.has(x,y)))
            queueSwipe.motion.close();
        request();
    }
    if(!modal){
        if(peek.shown()&&peek.contains(x,y)){
            if(peek.browsing()&&peek.viewport.has(x,y)){
                peek.pinned=true;
                drag.vertical=T::PreviewList;
            }else if(type==A::Peek)return false;
            else{
                if(peek.coverStage&&!peek.menu.has(x,y))closePreview();
                return true;
            }
        }else{
            if(peek.shown()&&peek.pinned){closePreview();return true;}
            closePreview(true);
        }
    }
    const float edge=touching?42.f:32.f;
    const rail::Track track(canvas.w(),canvas.h(),canvas.bigSur,nativeSidebarCount());
    const bool inPlayer=current&&playerRect.has(x,y);
    if(islandStart(n,x,y))return true;
    if(islandPull.pinned)return false;
    if(type==A::ArtistRecord&&!modal&&artistDetailPage()&&turntable.ownsTrack&&
       turntable.checked==current&&current&&length>0&&!turntable.exchange.active()&&
       turntable.needle.hit(x,y,touching)){
        drag.type=T::Tonearm;drag.active=true;drag.cueTrack=current;
        drag.x=x;drag.y=y;drag.grip=turntable.needle;
        drag.initial=drag.grip.direction(x,y)-drag.grip.sweep;
        turntable.placement.jump(drag.grip.sweep);
        scroll.jump(scroll.get());
        focus=n->key;keyboard=false;
        if(!touching)SetCapture(hwnd);
        request();
        return true;
    }
    auto& horizontal=drag.horizontal;
    auto& vertical=drag.vertical;
    // Resolve the topmost layer before looking at rectangles belonging to
    // the page. Sliders, text selection and reorder handles are exclusive.
    if(vertical==T::PreviewList){
        // The preview owns both axes, including a list too short to scroll.
        horizontal=T::Ignore;
    }else if(modal){
        if(dialog()==Dialog::Shortcuts&&n)return false;
        if(!menuList.has(x,y))return false;
        if(!armQueueHold(x,y,true)&&menuScroll().maximum()<=0)return false;
        vertical=T::MenuScroll;
    }else if(pages.menu){
        if(!pages.sheet.has(x,y)&&!drawerButtonRect().has(x,y)){toggleDrawer(false);return true;}
        horizontal=T::Drawer;
    }else if(pages.recent){
        if(!pages.count())return true;
        if(y>canvas.h()-(pages.wide?12.f:std::clamp(canvas.h()*.115f,56.f,100.f))){
            // Wide previews can reach the bottom margin.
            // Keep the bottom gesture available with no painted handle.
            // A tap, a reversal or a small movement must leave Recents alone.
            horizontal=T::PanCards;vertical=T::Overview;
            drag.interrupted=true;
        }else if(type==A::ChooseRecent&&target.slot==0){
            pages.snapAt=0;
            horizontal=T::PanCards;vertical=T::RemoveCard;
            drag.slot=int(target.arg);
        }else if(!n&&pages.wide){
            // Start a sideways swipe anywhere between windows. A tap still
            // dismisses the switcher, but only once the pointer is released.
            horizontal=T::PanCards;vertical=T::Ignore;drag.interrupted=true;
        }else if(!n){toggleOverview(false);return true;}
        else return false;
    }else if(shade.active){
        if(type!=A::Controls&&!shade.surface.has(x,y)){toggleControls(false);return true;}
        if(!n||shade.grip.has(x,y)||type==A::Controls)vertical=T::Shade;
    }else if(shade.visible()&&!shade.entering&&shade.surface.has(x,y)&&type!=A::Controls){
        // Catch the panel on the way back without clicking through it.
        vertical=T::Shade;
        drag.interrupted=true;
    }else if(searchFocus||textDragging||(n&&(n->range||n->edit)))return false;
    else if(type==A::Overview){
        horizontal=vertical=T::Indicator;
#if YADA_FULL
    }else if(type==A::VideoMode&&target.slot==1){
        horizontal=T::VideoSwitch;
        vertical=T::Ignore;
        drag.initial=std::max(1.f,n->unclipped.w*.5f);
#endif
    }else if(appleLyrics()){
        if(canScroll&&scroller.has(x,y))vertical=T::PageScroll;
        if(x<edge)horizontal=T::Back;
    }else if(!expanded&&dest.page==Page::Plugins&&extensions.section==plugins::Code&&
             extensions.confirm==plugins::Cancel&&!extensions.selected.empty()&&pluginTreeBounds.has(x,y)){
        vertical=pluginTreeScroll.maximum()>0?T::PageScroll:T::Ignore;
    }else if(!expanded&&(!canvas.bigSur||track.w<150)&&!storeRail.position.active()&&
             !(dest.page==Page::Plugins)&&(type==A::Nav||!n)&&track.hit(x,y)>=0){
        drag.slot=track.hit(x,y);
        vertical=T::Rail;
        if(x<edge)horizontal=T::Drawer;
    }else if(type==A::Drawer||(!expanded&&x<edge&&y>=72)){
        horizontal=T::Drawer;
    }else if(type==A::Controls){
        vertical=T::Shade;
    }else if(type==A::QueueSheet){
        vertical=T::QueueSheet;
    }else if(upNext.chips.has(x,y)){
        if(upNext.filters.maximum()>0)horizontal=T::QueueChips;
        vertical=upNext.open?T::QueueList:T::PageScroll;
    }else if(type==A::Nav&&target.arg==Id(Page::Settings)&&upNext.rows.has(x,y)){
        // The list now extends beside the pinned Settings hit target.
        return false;
    }else if(upNext.rows.has(x,y)){
        armQueueHold(x,y,false);
        vertical=T::QueueList;
    }else if(inPlayer&&upNext.open&&upNext.handle.w>0&&
             x>=upNext.handle.x&&x<upNext.handle.r()&&y>=upNext.handle.y){
        // The pinned current song and list margins are part of the tray.
        vertical=y<upNext.rows.y?T::QueueSheet:T::QueueList;
    }else if(inPlayer&&coverLyrics&&stage.tools&&stage.options.has(x,y)){
        if(stage.list.has(x,y))vertical=T::EffectsList;
    }else if(panelLyrics.bounds.has(x,y)){
        vertical=T::PanelLyrics;
    }else if(inPlayer){
        bool art=(type==A::Expand||type==A::CoverTap)&&artRect.has(x,y);
        if(art&&playback.queue.size()>1)horizontal=T::Artwork;
        if(art||!n||type==A::Expand||type==A::OpenAlbum||type==A::OpenArtist)vertical=T::Player;
        if(expanded&&x<edge)horizontal=T::Back;
    }else if(!expanded&&mainRect.has(x,y)){
        if(type==A::Reorder&&sortable()&&!n->disabled){
            vertical=T::Reorder;drag.slot=target.slot;
            drag.initial=y-n->unclipped.cy();
        }else{
            drag.pull=canScroll&&mainRect.has(x,y)&&canRefresh();
            if(canScroll&&(scroll.maximum()>0||drag.pull))vertical=T::PageScroll;
            drag.carousel=carouselAt(x,y);
            if(drag.carousel!=-1)horizontal=T::Carousel;
            else{
                auto tabs=tabGestures(target);
                drag.previous=tabs.previous;drag.next=tabs.next;
                if(drag.previous||drag.next)horizontal=T::Tabs;
            }
            if((x-mainRect.x<edge||type==A::Back)&&(!backstack.empty()||dest.page!=Page::Home))
                horizontal=T::Back;
        }
    }
    bool tray=upNext.rows.has(x,y);
    if(type==A::Jump&&(tray||horizontal==T::None)&&canSwipeQueue(target,tray)){
        horizontal=T::QueueSwipe;
        drag.swipeRow=target;
        drag.swipeWidth=n->unclipped.w;
        drag.swipeTray=tray;
        if(closingRow)drag.interrupted=true;
    }
    // The cover is a grip on touch screens. Leave the rest of the row
    // available for normal finger scrolling. A mouse can grab the title too.
    if(n&&!n->disabled&&(!touching||n->artwork.inset(-4).has(x,y))&&validRecord(target)){
        drag.record=target;drag.recordFrom=n->artwork;
    }
    if(horizontal==T::None&&vertical==T::None){
        // Sliding across a song on a short, non-scrolling page is still
        // a drag, not a click or a long press on the original song.
        if(type==A::Select||type==A::MusicRow||type==A::Collection||type==A::Quick||type==A::SpeedDial)
            vertical=T::Ignore;
        else{drag={};return false;}
    }
    drag.type=T::Pending;
    drag.x=drag.lastX=x;drag.y=drag.lastY=y;
    // Catch inertia at pointer-down, before the hit row can move away. Both
    // scroll axes stay eligible until the user passes the direction threshold.
    auto time=now();
    for(auto t:{horizontal,vertical}){
        if(auto surface=gestureSurface(t);surface&&surface->maximum()>0){
            surface->advanceTo(time);
            drag.interrupted|=std::abs(surface->velocity())>55;
            if(t==T::Carousel)if(auto row=carousel(drag.carousel))row->snapAt=0;
            surface->grab();
        }
    }
    if(!touching&&(!n||n->disabled||drag.interrupted)&&!cfg.hidden)SetCapture(hwnd);
    if(drag.interrupted){pressed=hot=0;drag.hold={};request();}
    if(drag.hold.from>=0&&!drag.hold.cover)SetTimer(hwnd,queueHoldTimer,queueHoldMs,nullptr);
    return drag.interrupted;
}
void App::cancelGesture(){
    studioDragKey=0;
    using T=Drag::Type;
    if(drag.type==T::None)return;
    if(drag.hold.from>=0)KillTimer(hwnd,queueHoldTimer);
    releaseCandidates(T::None);
    auto last=std::exchange(drag,{});
    if(last.pull&&!pullRefresh.running())pullRefresh.cancel();
    if(last.active){
        switch(last.type){
        case T::Island:
#if YADA_FULL
            if(pulse.warming)leavePulse(false);
#endif
            islandPull.cancel();break;
        case T::Tonearm:scrub=-1;break;
        case T::Record:turntable.hand.returning=true;break;
        case T::Rail:finishRail(false);break;
        case T::Reorder:finishOrder(false);break;
        case T::QueueOrder:finishQueueHold(last,false);break;
        case T::QueueSwipe:queueSwipe.motion.close();break;
        case T::Back:backDrag.to(0);break;
        case T::Shade:toggleControls(last.shadeWasOpen);break;
        case T::Artwork:artSwipe.to(0);break;
        case T::Drawer:toggleDrawer(last.initial>.5f);break;
        case T::QueueSheet:toggleUpNext(upNext.open);break;
        case T::Overview:toggleOverview(last.initial>.5f);break;
        case T::Quick:pages.quick.to(0);break;
        case T::PanCards:
            if(pages.wide)pages.panX.to(0);
            else stepRecent(0);
            break;
        case T::RemoveCard:
            if(pages.canDismiss(last.slot)){
                pages.order[last.slot].tether.pull(0);
                pages.order[last.slot].dismiss.to(0);
                pages.order[last.slot].sway.to(0);
            }
            break;
        default:break;
        }
    }
    pagePull.to(0);playerPull.to(0);
    pressed=0;
    if(!touching&&GetCapture()==hwnd)ReleaseCapture();
    request();
}
bool App::directGesture(UINT msg,float x,float y,DWORD eventTime){
    if(guide.coversPlayer()&&!modal)return setupGesture(msg,x,y);
    using T=Drag::Type;
    // Dismiss before page gestures, previews or toolbar controls can claim
    // the press. Mouse, double-click and touch all enter through this path.
    if((msg==WM_LBUTTONDOWN||msg==WM_RBUTTONUP)&&islandPull.overlay()&&!islandContains(x,y)){
        dismissIsland();
        return true;
    }
    // The docked X can uncover a window button between clicks. Both
    // WM_LBUTTONDBLCLK and a second tap arrive here as a fresh press.
    if(msg==WM_LBUTTONDOWN&&shortcutDismissBounds.w>0){
        auto dismissed=std::exchange(shortcutDismissBounds,{});
        if(dialog()!=Dialog::Shortcuts&&eventTime-shortcutDismissTime<=GetDoubleClickTime()&&
           dismissed.inset(-4).has(x,y))return true;
    }
    if(msg==WM_LBUTTONUP&&dialog()==Dialog::Shortcuts){
        if(auto n=at(x,y);n&&n->key==pressed&&n->action.type==A::Cancel){
            shortcutDismissBounds=n->bounds;
            shortcutDismissTime=eventTime;
        }
    }
    if(msg==WM_LBUTTONDOWN&&mixDrag.held)return true;
#if YADA_FULL
    if(deckPointer(msg,x,y))return true;
    if(remixPointer(msg,x,y))return true;
#endif
    if(msg==WM_LBUTTONDOWN){
        if(auto n=at(x,y);n&&n->action.type==A::Compare){
            focus=n->key;compareMix(true);if(together.localCompare&&!touching)SetCapture(hwnd);return true;
        }
    }
    if(msg==WM_LBUTTONUP&&together.localCompare){compareMix(false);if(GetCapture()==hwnd)ReleaseCapture();return true;}
    if(previewHold(msg,x,y))return true;
    if(msg==WM_LBUTTONUP&&dwell.hold){
        if(dwell.inside)cancelPreviewDwell();
        else closePreview(true);
    }
    if(msg==WM_LBUTTONDOWN){
        auto handled=gestureStart(x,y);
        if(drag.type==T::Pending||drag.type==T::Island){
            drag.started=drag.timestamp=eventTime;
            drag.across.push(eventTime,x);drag.lift.push(eventTime,y);
        }
        return handled;
    }
    if(drag.type==T::Island)return islandContact(msg,x,y,eventTime);
    if(drag.type==T::None)return false;
    bool end=msg==WM_LBUTTONUP;
    if(!end&&msg!=WM_MOUSEMOVE)return drag.active||drag.interrupted;
    float dx=x-drag.x,dy=y-drag.y;
    if(drag.type==T::Tonearm){
        if(!artistDetailPage()||current!=drag.cueTrack||!turntable.visible||
           !turntable.ownsTrack||length<=0||!active()){
            cancelGesture();return true;
        }
        if(std::hypot(dx,dy)>(touching?4.f:2.f))drag.orderMoved=true;
        if(drag.orderMoved){
            const float sweep=drag.grip.pull(x,y,drag.initial);
            turntable.placement.to(sweep);
            scrub=sweep>=vinyl::tracking(0)-2?length*vinyl::groove(sweep):-1;
        }
        if(end){
            const double target=scrub;
            const bool tap=!drag.orderMoved;
            cancelGesture();
            if(tap)performAction({A::ArtistRecord,turntable.artist});
            else if(target>=0){
                turntable.arm.jump(1);
                turntable.glide.jump(target/length);
                turntable.cued=!playing;
                seek(target);
            }
        }
        request();
        return true;
    }
    auto axis=gesture::direction(dx,dy,touching,end);
    if(!drag.active&&drag.record&&axis!=gesture::Axis::Pending&&!drag.interrupted&&validRecord(drag.record)){
        cancelPreviewDwell();
        releaseCandidates(T::None);
        scroll.jump(scroll.get());
        auto& hand=turntable.hand;
        hand={};hand.song=drag.record;hand.origin=drag.recordFrom;
        if(hand.origin.w<=0)hand.origin={drag.x-20,drag.y-20,40,40};
        hand.x.jump(hand.origin.cx());hand.y.jump(hand.origin.cy());
        if(dest.music){
            auto& row=dest.music->result->rows[hand.song.slot];
            hand.title=row.title;hand.photo=row.image;
        }else if(auto t=song(hand.song.arg))hand.title=t->title;
        drag.type=T::Record;drag.active=true;pressed=hot=focus=0;
        if(!touching&&GetCapture()!=hwnd)SetCapture(hwnd);
        if(scroll.get()>1)scroll.to(0);
    }
    if(drag.type==T::Record){
        auto& hand=turntable.hand;
        drag.lastX=x;drag.lastY=y;
        if(end){
            const auto songAction=hand.song;
            const bool accept=turntable.accepts(x,y)&&validRecord(songAction);
            cancelGesture();
            if(accept){
                hand.returning=false;hand.dropped=true;hand.released=now();
                if(songAction.arg!=current||!playing)performAction(songAction);
            }
        }
        request();return true;
    }
    // A stationary hold may already have lifted a tray row. Choose its
    // direction on the first real movement and lock it for this contact.
    if(drag.type==T::QueueOrder&&!drag.orderMoved&&axis!=gesture::Axis::Pending){
        drag.orderMoved=true;
        if(drag.horizontal==T::QueueSwipe&&axis==gesture::Axis::Horizontal){
            finishQueueHold(drag,false);
            drag.hold={};drag.type=T::Pending;drag.active=false;
        }
    }
    // Also handle a busy render thread where input precedes the hold timer.
    if(!drag.active&&drag.hold.from>=0&&eventTime-drag.started>=queueHoldMs&&
       !(drag.horizontal==T::QueueSwipe&&axis==gesture::Axis::Horizontal)&&
       (!drag.hold.cover||end||std::abs(dy)>=5)){
        beginQueueHold();
        drag.orderMoved=axis==gesture::Axis::Vertical;
        if(drag.type==T::None)return true;
    }
    if(!drag.active){
        if(axis==gesture::Axis::Pending){
            bool caught=drag.interrupted;
            if(end){
                if(caught&&pages.recent&&drag.horizontal==T::PanCards&&drag.vertical==T::Ignore)
                    toggleOverview(false);
                if(drag.swipeRow&&queueSwipe.motion.open())queueSwipe.motion.close();
                if(caught&&pullRefresh.running()&&drag.horizontal==T::Ignore&&
                   drag.vertical==T::Ignore&&eventTime-drag.started<420){
#if YADA_FULL
                    if(!reduce&&!season::festive())
                        pullRefresh.interrupt(clock,(x-mainRect.cx())/std::max(1.f,mainRect.w*.5f));
                    else
#endif
                        pullRefresh={};
                }
                if(drag.hold.from>=0)KillTimer(hwnd,queueHoldTimer);
                releaseCandidates(T::None);drag={};
                if(caught&&GetCapture()==hwnd)ReleaseCapture();
                request();
            }
            return caught;
        }
        if(drag.hold.from>=0){KillTimer(hwnd,queueHoldTimer);drag.hold={};}
        bool sideways=axis==gesture::Axis::Horizontal;
        auto kind=sideways?drag.horizontal:drag.vertical;
        if(kind!=T::QueueSwipe&&queueSwipe.motion.open())queueSwipe.motion.close();
        // A tap still opens Recent pages, and horizontal swipes switch pages.
        if(kind==T::Indicator&&!sideways&&dy<0&&guide.paused){
            float gripStart=drag.y;
            releaseCandidates(T::None);drag={};
            resumeGuide(gripStart);
            return setupGesture(msg,x,y);
        }
        if(kind==T::Indicator)kind=sideways?(!backstack.empty()?T::Quick:T::Ignore):T::Overview;
        if(kind==T::RemoveCard&&!pages.canDismiss(drag.slot))kind=T::Ignore;
        if(kind==T::Player&&dy<0&&(expanded||panel.unit()>.86f)&&!upNext.open)kind=T::QueueSheet;
        if(kind==T::Back&&dx<0){
            if(drag.carousel!=-1){kind=T::Carousel;drag.horizontal=kind;}
            else kind=drag.next?T::Tabs:T::Ignore;
        }
        // A drag in an unsupported direction still cancels the original
        // click. Never activate a song, a tab or a menu item on release.
        if(kind==T::None)kind=T::Ignore;
        // Once either axis wins, the list owns the contact. Even a long
        // pause mid-drag must not open a row or dismiss its parent.
        if(dwell.inside)cancelPreviewDwell();
        releaseCandidates(kind);
        drag.type=kind;
        switch(kind){
        case T::QueueSwipe:
            if(!beginQueueSwipe()){cancelGesture();return true;}
            break;
        case T::Rail:beginRail(drag.slot);break;
        case T::Reorder:
            if(drag.slot<0||drag.slot>=int(items.size())){cancelGesture();return true;}
            scroll.jump(scroll.get());
            reorder={};reorder.from=reorder.to=drag.slot;reorder.id=items[drag.slot];
            reorder.grab=drag.initial;reorder.lift.to(1);break;
        case T::Back:
            backPreview=!(dest.page==Page::Plugins&&!extensions.selected.empty())&&
                !expanded&&!upNext.open&&!reduce&&!dest.viaPanel&&!backstack.empty()&&
                ((previewReady&&canvas.hasPrevious())||backstack.back().preview);
            backDrag.jump(0);break;
        case T::Drawer:drag.initial=pages.drawer.unit();toggleDrawer(true);break;
        case T::QueueSheet:drag.initial=upNext.lift.unit();break;
        case T::Overview:
            drag.initial=pages.recent?1.f:0.f;
            if(!pages.recent)toggleOverview(true);
            break;
        case T::Quick:
            pages.swapping=true;pages.sign=dx>0?1:-1;pages.quick.jump(0);break;
        case T::PanCards:
            drag.initial=pages.wide?pages.panX.get():pages.offset.get();
            pages.snapAt=0;
            break;
        case T::RemoveCard:{
            auto& card=pages.order[drag.slot];
            drag.initial=card.dismiss.get();
            // The centre sits on the top border. Its lower rim receives the drag.
            card.tether.grab(card.face.y+drag.initial*canvas.h(),pages.holeRadius(canvas.w()),drag.y,card.face.h);
            break;
        }
        case T::Shade:
            drag.shadeWasOpen=shade.active;
            drag.initial=shade.open.unit();
            toggleControls(true);break;
        case T::Player:drag.initial=expanded||panel.unit()>.5f?1.f:0.f;break;
        case T::PageScroll:
            breakFollow();
            drag.initial=std::max(0.f,scroll.get());
            break;
        case T::PanelLyrics:breakFollow(true);break;
        default:break;
        }
        drag.active=true;pressed=focus=hot=0;
        if(drag.vertical==T::PreviewList&&peek.browsing())peek.stack.back().follow=false;
        if(!modal&&drag.vertical!=T::PreviewList)closePreview(true);
    }
    // WM_POINTER and mouse timestamps describe input, even if several events
    // reach the render thread together. Use the last movement for hold decay.
    float stepX=x-drag.lastX,stepY=y-drag.lastY;
    double elapsed=(eventTime-drag.timestamp)*.001;
    bool horizontal=drag.type==T::Carousel||drag.type==T::QueueChips||drag.type==T::QueueSwipe||drag.type==T::PanCards||
        drag.type==T::Back||drag.type==T::Tabs||drag.type==T::Artwork||drag.type==T::VideoSwitch||drag.type==T::Quick||drag.type==T::Drawer;
    auto delta=horizontal?stepX:stepY;
    if(delta!=0)drag.timestamp=eventTime;
    drag.lastX=x;drag.lastY=y;
    if(end)drag.velocity=horizontal?drag.across.speed(eventTime,x):drag.lift.speed(eventTime,y);
    else{drag.across.push(eventTime,x);drag.lift.push(eventTime,y);}
    mx=end&&!touching?x:-500;my=end&&!touching?y:-500;
    if(drag.type==T::QueueList&&stepY>0&&stepY>upNext.list.get()&&upNext.open){
        // Consume only the travel up to the first row. The remainder pulls
        // the tray down in the same gesture, without a second press or jump.
        auto remainder=stepY-std::max(0.f,upNext.list.get());
        upNext.list.jump(0);
        drag.type=T::QueueSheet;drag.initial=upNext.lift.unit();
        drag.y=y-remainder;dy=remainder;
    }else if(drag.type==T::QueueSheet&&drag.vertical==T::QueueList&&dy<0){
        // Changing direction gives the excess movement back to the list.
        upNext.lift.jump(1);drag.type=T::QueueList;delta=dy;
    }
    if(drag.type==T::PageScroll&&drag.pull&&canRefresh()&&(dy>drag.initial||pullRefresh.distance>0)){
        // Consume the list's remaining offset first. Reversing direction
        // hands any travel past zero back to the list in this same contact.
        scroll.jump(0);
        float excess=dy-drag.initial;
        pullRefresh.pull(excess);
        if(excess<0)scroll.jump(-excess);
    }else if(auto surface=gestureSurface(drag.type)){
        surface->advanceTo(now());
        if(!surface->held())surface->grab();
        if(delta)surface->drag(-delta,elapsed);
        if(end){
            surface->release(delta?0:elapsed);
            if(drag.type==T::Carousel)if(auto row=carousel(drag.carousel))row->snap();
            if(drag.type==T::PageScroll)breakFollow();
            if(drag.type==T::PanelLyrics)breakFollow(true);
        }
    }else switch(drag.type){
    case T::QueueSwipe:
        queueSwipe.motion.pull(dx,size_t(queueSwipe.row.slot)!=queueSwipe.cursor);
        break;
    case T::Rail:moveRail(y);break;
    case T::QueueSheet:upNext.lift.jump(std::clamp(drag.initial-dy/upNext.travel,0.f,1.f));break;
    case T::Drawer:pages.drawer.jump(std::clamp(drag.initial+dx/324.f,0.f,1.f));break;
    case T::Overview:
        if(pages.order.empty()){
            pages.overview.jump(.36f*overview::pull(-dy,canvas.h()));
        }else if(drag.interrupted&&drag.initial>0){
            pages.panY.jump(-std::min(32.f,std::max(0.f,-dy)*.23f));
        }else pages.overview.jump(drag.initial>0?1-overview::pull(dy,canvas.h()):overview::pull(-dy,canvas.h()));
        break;
    case T::Quick:pages.quick.jump(std::clamp(pages.sign*dx/mainRect.w,0.f,1.f));break;
    case T::PanCards:{
        if(pages.wide){
            pages.panX.jump(drag.initial+.38f*dx/(1+std::abs(dx)/175.f));
            pages.panY.to(std::clamp(dy*.14f,-17.f,17.f));
            break;
        }
        float pos=drag.initial+dx/pages.stride;
        float limit=float(pages.count()-1);
        float edge=std::clamp(pos,0.f,std::max(0.f,limit));
        float extra=pos-edge;
        pages.offset.jump(edge+extra/(1+5.8f*std::abs(extra)));
        pages.panY.to(std::clamp(dy*.21f,-30.f,25.f));break;
    }
    case T::RemoveCard:
        if(pages.canDismiss(drag.slot)){
            auto& card=pages.order[drag.slot];
            float travel=drag.initial-dy/canvas.h();
            auto& tether=card.tether;
            float up=travel*canvas.h();
            tether.pull(reduce?0.f:up);
            // Only resist a downward pull. Upward travel keeps feeding
            // the page into the Island one DIP per DIP of pointer motion.
            card.dismiss.jump(travel<0?travel/(1-1.7f*travel):travel);
            card.sway.jump(dx/(1+std::abs(dx)/280.f));
        }
        break;
    case T::Reorder:dragOrder(y);break;
    case T::QueueOrder:updateQueueHold(y,false);break;
    case T::Shade:{
        float travel=controls::travel(shade.trigger,canvas.w(),canvas.h());
        float pull=drag.initial+dy/travel;
        shade.open.jump(std::clamp(pull,0.f,reduce?1.f:1.15f));
        break;
    }
    case T::Back:
        if(backPreview)backDrag.jump(std::clamp(dx/mainRect.w,0.f,1.f));
        else if(!reduce&&!expanded&&!upNext.open)pagePull.jump(gesture::resistance(std::max(0.f,dx)));
        break;
    case T::Tabs:if(!reduce)pagePull.jump(gesture::resistance(dx,(dx<0?drag.next:drag.previous)?42.f:12.f));break;
    case T::Player:
        if(!reduce)playerPull.jump(gesture::resistance(drag.initial?std::max(0.f,dy):std::min(0.f,dy),32.f));
        break;
    case T::Artwork:artSwipe.jump(std::clamp(dx/std::max(70.f,artRect.w),-1.f,1.f));break;
    default:break;
    }
    if(end)finishGesture(dx,dy,eventTime-drag.started);
    request();return true;
}
void App::finishGesture(float dx,float dy,DWORD elapsed){
    using T=Drag::Type;
    auto last=std::exchange(drag,{});
    if(!touching&&GetCapture()==hwnd)ReleaseCapture();
    pagePull.to(0);playerPull.to(0);
    switch(last.type){
    case T::PageScroll:
        if(last.pull&&pullRefresh.release(last.velocity)&&canRefresh())refreshMusic();
        else if(!pullRefresh.running())pullRefresh.cancel();
        break;
    case T::Rail:finishRail(rail::Track(canvas.w(),canvas.h(),canvas.bigSur).within(last.lastX));break;
    case T::QueueSheet:{
        auto velocity=last.vertical==T::QueueList&&dy<28?0.:-last.velocity/upNext.travel;
        auto projected=upNext.lift.x+velocity*.16;
        bool show=projected>(upNext.open?.69:.31);
        if(show==upNext.open)upNext.lift.to(show?1:0);
        else toggleUpNext(show);
        upNext.lift.v=velocity;
        break;
    }
    case T::Drawer:
        toggleDrawer(pages.drawer.x+last.velocity*.00037>.48);
        pages.drawer.v=last.velocity/324;break;
    case T::Overview:
        if(pages.order.empty()){
            pages.recent=false;pages.overview.to(0);
            pages.overview.v=std::clamp(-last.velocity/canvas.h(),-1.,1.);
        }else if(last.initial&&last.interrupted){
            if(dy<-68||(dy<-35&&last.velocity<-670))flickHome(std::max(820.,-last.velocity));
            else{pages.panY.to(0);pages.overview.to(1);}
        }else if(!last.initial&&((last.velocity<-850&&dy<-65)||dy<-canvas.h()*.52f))
            flickHome(std::max(820.,-last.velocity));
        else{
            bool stay=pages.overview.x-last.velocity*.00028>.43;
            if(last.initial&&!stay)toggleOverview(false);
            else{pages.recent=stay;pages.overview.to(stay?1:0);}
            pages.overview.v=std::clamp(-last.velocity/(canvas.h()*.34),-3.5,3.5);
        }
        break;
    case T::Quick:
        if(gesture::commit(pages.sign*dx,pages.sign*last.velocity,mainRect.w))
            quickSwitch(pages.sign,pages.quick.unit());
        else pages.quick.to(0);
        pages.quick.v=pages.sign*last.velocity/mainRect.w;
        break;
    case T::PanCards:{
        if(!pages.count())break;
        if(pages.wide){
            pages.panX.to(0);
            pages.panX.v=std::clamp(last.velocity*.11,-190.,190.);
            break;
        }
        auto projected=pages.offset.x+last.velocity*.14/pages.stride;
        pages.offset.to(std::clamp(std::round(projected),0.,double(pages.count()-1)));
        pages.offset.v=std::clamp(last.velocity/pages.stride,-3.5,3.5);break;
    }
    case T::RemoveCard:
        if(!pages.canDismiss(last.slot))break;
        pages.order[last.slot].sway.to(0);
        pages.order[last.slot].dismiss.to(0);
        if(pages.order[last.slot].tether.commit(-dy,-last.velocity,elapsed))
            forgetRecent(last.slot,std::max(0.,-last.velocity/canvas.h()));
        else{
            pages.order[last.slot].tether.pull(0);
            if(overview::dismiss(dy,last.velocity,canvas.h(),elapsed))chooseRecent(last.slot);
        }
        break;
    case T::Reorder:finishOrder(scroller.inset(-38).has(last.lastX,last.lastY));break;
#if YADA_FULL
    case T::VideoSwitch:{
        bool on=videoEnabled&&videoRequested==current;
        bool video=(on?1.f:0.f)+dx/last.initial>=.5f;
        if(video!=on)action({A::VideoMode,video?2u:1u});
        break;
    }
#endif
    case T::QueueOrder:finishQueueHold(last,true);break;
    case T::QueueSwipe:finishQueueSwipe(last.velocity);break;
    case T::Shade:{
        float travel=controls::travel(shade.trigger,canvas.w(),canvas.h());
        double speed=std::clamp(last.velocity/travel,-5.,5.);
        double projected=shade.open.unit()+speed*.10;
        toggleControls(projected>(last.shadeWasOpen?.58:.42));
        shade.open.v=speed;
        break;
    }
    case T::Back:
        if(gesture::commit(dx,last.velocity,mainRect.w)){
            bool interactive=backPreview;
            back();
            if(interactive)nav.v=std::max(0.,last.velocity/mainRect.w);
        }else{backDrag.to(0);backDrag.v=last.velocity/mainRect.w;}
        break;
    case T::Tabs:{
        auto destAction=dx<0?last.next:last.previous;
        if(destAction&&gesture::commit(std::abs(dx),dx<0?-last.velocity:last.velocity,mainRect.w*.73f))
            action(destAction);
        break;
    }
    case T::Player:
        if(last.initial&&gesture::commit(dy,last.velocity,playerRect.h*.64f)){
            if(expanded||upNext.open)back();
            else action({A::Expand,1});
        }else if(!last.initial&&gesture::commit(-dy,-last.velocity,playerRect.h))action(A::Expand);
        break;
    case T::Artwork:{
        double velocity=last.velocity/std::max(70.f,artRect.w);
        if(playback.queue.size()>1&&gesture::commit(std::abs(dx),dx<0?-last.velocity:last.velocity,artRect.w)){
            auto step=dx<0?1:-1;
            auto next=(playback.cursor+playback.queue.size()+step)%playback.queue.size();
            const auto source=current;
            const auto destination=playback.queue[next];
            const double progress=std::abs(artSwipe.x);
            const bool stageSwipe=expanded&&!coverLyrics&&!reduce&&expand.unit()>=.94f;
            moveTo(next,0,playing);
            if(playback.cursor!=next||current!=destination){
                // A room host can defer or reject the request.
                artSwipe.to(0);break;
            }
            trackDirection=step;
            if(stageSwipe){
                previousCover=source;
                upNext.swipe={step,int(next),float(progress),source,destination};
                // The cover has already travelled part of its width. Match its
                // release speed over the remaining distance, even on a flick.
                nowArt.jump(0);
                nowArt.v=std::clamp(-velocity*step/std::max(.25,1-progress),0.,9.);
                flying=0;
            }else{
                nowArt.jump(progress);nowArt.v=-velocity*step;
            }
            nowArt.to(1);
            artSwipe.jump(0);
        }else{
            artSwipe.to(0);
            // Avoid crossing zero and briefly previewing the opposite song.
            artSwipe.v=std::clamp(velocity,std::min(0.,-16*artSwipe.x),std::max(0.,-16*artSwipe.x));
        }
        break;
    }
    default:break;
    }
}
void App::wheel(int delta,bool fine,bool horizontalAxis){
    if(islandPull.overlay())return;
#if YADA_FULL
    if(dest.page==Page::Osu&&pulse.menu&&!modal){
        if(pulse.menu==3)pulse.menuStart=std::clamp(pulse.menuStart+(delta>0?-1:1),0,std::max(0,int(pulse.collections.size())-5));
        request();return;
    }
#endif
    if(decks.contact.active||mixDrag.held||!delta||touchId||drag.type!=Drag::Type::None||pressed||textDragging)return;
    delta=wheelStream.filter(now(),delta,horizontalAxis,fine);
    if(!delta)return;
    fine=wheelStream.precision;
    horizontalAxis=wheelStream.axis==gesture::Axis::Horizontal||(horizontalAxis&&!fine);
    if(queueSwipe.motion.open()){queueSwipe.motion.close();request();}
    // Precision touchpads keep emitting wheel packets after the fingers
    // lift. Never let that tail move the destination of a closing folder.
    if(!modal&&peek.key&&!peek.shown()&&peek.action.type==A::Collection&&
       peek.browsing()&&peek.stack.back().kind==PreviewKind::Folder)return;
    // Only an explicitly held preview can own the wheel.
    if(peek.held)return;
    if(!modal&&peek.shown()&&(peek.pinned||(peek.browsing()&&peek.contains(mx,my)))){
        if(peek.browsing()&&!horizontalAxis&&wheelLines){
            peek.stack.back().follow=false;
            auto& list=peek.stack.back().list;
            double amount=wheelLines==WHEEL_PAGESCROLL?list.page()*.9:std::min(list.page()*.92,32.*wheelLines);
            list.advanceTo(now());list.wheel(-double(delta)/WHEEL_DELTA*amount,fine);
            request();
        }
        return;
    }
    if(!modal)closePreview();
    if(pages.recent){
        if(!pages.count())return;
        if(pages.wide){focus=0;keyboard=true;}
        if(horizontalAxis)delta=-delta;
        if(!fine)stepRecent(delta<0?1:-1);
        else{
            pages.offset.to(std::clamp(pages.offset.goal-delta/260.,0.,double(pages.count()-1)));
            pages.snapAt=now()+.13;
            request();
        }
        return;
    }
    if(!modal&&(pages.menu||searchFocus||(!coverLyrics&&!immersive&&!appleLyrics()&&((canvas.bigSur&&expand.unit()<.5f)||island.presenting())&&island.shell.has(mx,my))))return;
    if(!modal&&dest.page==Page::Plugins&&extensions.section==plugins::Code&&
       extensions.confirm==plugins::Cancel&&extensions.find(extensions.selected)&&pluginTreeBounds.has(mx,my)){
        if(!horizontalAxis&&wheelLines&&pluginTreeScroll.maximum()>0){
            const auto amount=wheelLines==WHEEL_PAGESCROLL?pluginTreeScroll.page()*.9:28.*wheelLines;
            pluginTreeScroll.advanceTo(now());pluginTreeScroll.wheel(-double(delta)/WHEEL_DELTA*amount,fine);
            request();
        }
        return;
    }
    if(!modal||dialog()==Dialog::Together){
        if(auto n=at(mx,my);n&&n->action.type==A::Volume&&(!horizontalAxis||(fine&&!n->vertical))){
            setVolume((muted?0:volume)+delta/120.f*.04f);return;
        }
        if(auto n=at(mx,my);n&&n->range&&!horizontalAxis&&(n->dial||n->action.type==A::Band)){
            if(!fine&&(!canScroll||maxScroll<=0||(GetKeyState(VK_CONTROL)<0))){
                setValue(n->key,n->value+delta/120.f);return;
            }
        }
    }
    if(shade.active)return;
    auto units=horizontalAxis?wheelChars:wheelLines;
    if(!units)return;
    if(!modal&&!expanded&&mainRect.has(mx,my)&&expand.get()<.5f){
        if(fine&&horizontalAxis&&wheelTabs.latched&&now()-wheelTabs.last<=.195){
            wheelTabs.last=now();return;
        }
        if(!horizontalAxis||carouselAt(mx,my)==-1){
            auto step=wheelTabs.step(now(),double(delta)/WHEEL_DELTA,fine,horizontalAxis);
            if(step){
                auto n=at(mx,my);
                auto tabs=tabGestures(n?n->action:Action{});
                auto tab=step>0?tabs.next:tabs.previous;
                if(tab){action(tab);request();}
                return;
            }
        }
    }
    // Keep wheel deltas while the selected list has no bounds yet.
    // open() clears the accumulator when its destination changes.
    if(!horizontalAxis&&!modal&&mainRect.has(mx,my)&&
       ((!loaded&&(dest.page==Page::Queue||dest.page==Page::Library||dest.page==Page::Liked||
                   dest.page==Page::History||dest.page==Page::Playlists))||
        (!canScroll&&dest.page==Page::Queue&&libraryDirty))){
        startupWheel=std::clamp(startupWheel+delta,-12000,12000);
        request();
        return;
    }
    ScrollMotion* owner=nullptr;
    if(modal){
        if(menuList.has(mx,my)&&!horizontalAxis)owner=&menuScroll();
    }else if(coverLyrics&&stage.tools&&!upNext.open&&stage.list.has(mx,my)){
        if(!horizontalAxis)owner=&stage.scroll;
    }else if(upNext.chips.has(mx,my)&&upNext.filters.maximum()>0&&(horizontalAxis||!fine)){
        owner=&upNext.filters;
    }else if(upNext.rows.has(mx,my)){
        if(!horizontalAxis)owner=&upNext.list;
    }else if(upNext.handle.has(mx,my)){
        if(!horizontalAxis)toggleUpNext(delta<0);
        return;
    }else if(upNext.open&&playerRect.has(mx,my)){
        if(!horizontalAxis)owner=&upNext.list;
    }else if(panelLyrics.bounds.has(mx,my)){
        if(!horizontalAxis){owner=&panelLyrics.scroll;breakFollow(true);}
    }else if(horizontalAxis){
        if(auto row=carousel(carouselAt(mx,my))){
            if(!fine){row->step(delta/WHEEL_DELTA);request();return;}
            owner=&row->offset;row->snap(.135);
        }
    }else if(canScroll&&mainRect.has(mx,my)&&!expanded&&expand.get()<.5f){
        owner=&scroll;breakFollow();
    }
    if(owner==&scroll){
        // Ignore inertial wheel tails during the flight. Before launch, a
        // reversal takes distance off the pull without jumping to the list.
        if(pullRefresh.running())return;
        if((delta>0||pullRefresh.wheelEnd)&&canRefresh()&&scroll.get()<=.01f&&scroll.goal()<=.01){
            scroll.jump(0);
            pullRefresh.wheel(now(),float(delta)/WHEEL_DELTA);
            request();return;
        }
        if(pullRefresh.active()&&delta<0)return;
    }
    if(!owner||owner->maximum()<=0)return;
    double unit=horizontalAxis&&!fine?24.:32.;
    double distance=units==WHEEL_PAGESCROLL?owner->page()*.9:std::min(.92*owner->page(),unit*units);
    owner->advanceTo(now());
    if(owner==&scroll&&dest.page==Page::Queue)startup::once(startup::log.wheel);
    owner->wheel(double(delta)/WHEEL_DELTA*distance*(horizontalAxis?1:-1),fine);
    request();
}
void App::dragThumb(int message,float y){
    auto& list=thumbScroll();
    if(message==WM_LBUTTONDOWN){
        if(&list==&scroll)breakFollow();
        list.advanceTo(now());list.grab(true);
        if(y<thumbRect.y||y>thumbRect.b())thumbOffset=thumbRect.h*.5f;
        else thumbOffset=y-thumbRect.y;
    }
    list.thumb(list.maximum()*(y-scrollTrack.y-thumbOffset)/std::max(1.f,scrollTrack.h-thumbRect.h));
    if(message==WM_LBUTTONUP)list.release();
    request();
}
void App::cancelContact(){
    if(guide.down){guide.grid.release(1);guide.down=guide.dragging=false;guide.open.to(1);}
    dismissIsland();
    endDeckContact(false);
    for(auto& deck:decks.deck)deck.scrub=-1;
    cancelMixDrag();compareMix(false);
    if(!modal)closePreview(true);
    cancelGesture();
    if(scroll.held())scroll.release(1);
    if(modal&&menuScroll().held())menuScroll().release(1);
    touchId=0;touching=false;pressed=0;scrub=-1;textDragging=false;
    if(GetCapture()==hwnd)ReleaseCapture();
    request();
}
void App::touchInput(UINT message,WPARAM w,LPARAM l){
    auto id=GET_POINTERID_WPARAM(w);
    if(touchId!=id&&(touchId||message!=WM_POINTERDOWN))return;
    if(message==WM_POINTERCAPTURECHANGED||IS_POINTER_CANCELED_WPARAM(w)){cancelContact();return;}
    showStageControls();
    POINT p{GET_X_LPARAM(l),GET_Y_LPARAM(l)};ScreenToClient(hwnd,&p);
    float x=p.x/scale,y=p.y/scale;
    POINTER_INFO pi{};
    DWORD timestamp=GetPointerInfo(id,&pi)?pi.dwTime:DWORD(GetMessageTime());
    bool down=message==WM_POINTERDOWN,end=message==WM_POINTERUP;
    if(down){
        if(modal&&!popup.has(x,y)){hide(true);return;}
        if(!inputStamp)inputStamp=now();
        touchId=id;touching=true;
    }
    UINT msg=down?WM_LBUTTONDOWN:end?WM_LBUTTONUP:WM_MOUSEMOVE;
    bool handled=directGesture(msg,x,y,timestamp);
    if(!handled)pointer(msg,x,y);
    if(!guide.coversPlayer()&&down&&!handled&&pressed)previewPointer(x,y);
    if(end||(down&&handled&&!decks.contact.active&&!mixDrag.held&&!mixState.compare&&drag.type==Drag::Type::None)){
        if(dwell.inside)cancelPreviewDwell();
        else if(dwell.key)closePreview(true);
        touchId=0;touching=false;mx=my=-500;hot=pressed=0;request();
    }
}
}
