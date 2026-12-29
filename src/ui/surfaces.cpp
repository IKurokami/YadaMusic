#include "ui/app.h"
#include "ui/dock_motion.h"
#include "ui/control_center.h"
#include "ui/popover.h"

namespace pm {
namespace {
float range(float value,float start,float end){
    float t=std::clamp((value-start)/(end-start),0.f,1.f);
    return t*t*(3-2*t);
}
}
float App::entryProgress(float order)const{
    if(pageEntry>=1||reduce)return 1;
    float delay=std::clamp(order*.038f,0.f,.42f);
    return range(pageEntry,delay,.58f+delay);
}
void App::pageMotion(bool back,Page next){
    // Preserve the outgoing texture's original aspect ratio. Even a second
    // navigation during the spring starts with a fully laid out page.
    const bool reverseDock=back&&!backPreview&&dockOrigin.w>0&&previewReady&&nav.active();
    dockOrigin={};
    if(current&&!reduce&&!wasApple&&canvas.w()>=1030&&
       (panel.active()||sidePlayer(next)!=(panel.goal>0)))dockOrigin=mainRect;
    sidebar={};
    pagePull.jump(0);
    const bool dissolve=canvas.bigSur&&!reduce&&!wasApple&&!backPreview&&
                        !pages.active()&&!dockOrigin.w&&loaded&&mainRect.w>0;
    pageEntry=canvas.bigSur||reduce||backPreview||reverseDock?1.f:0.f;
    if(canvas.bigSur)tabArrival.jump(1);
    returningPage=back;
    // Back during a push swaps the texture roles. Keep the same visible
    // fraction of both pages so the seam never teleports to the left edge.
    auto from=back&&backPreview?backDrag.unit():reverseDock?1-nav.unit():0.f;
    backPreview=false;backDrag.jump(0);
    if(loaded&&mainRect.w>0){
        // If another click arrives before composition the current target
        // is still empty. Keep the original outgoing image in that case.
        if(!musicTransition.pending){
            musicTransition.carry=dissolve&&musicTransition.active&&canvas.hasPrevious()?1-nav.unit():0;
            canvas.turnPage();
        }
        musicTransition.pending=dissolve;
        musicTransition.active=dissolve&&canvas.hasPrevious();
        previewReady=!back&&canvas.hasPrevious();
        nav.jump(!reduce&&canvas.hasPrevious()?from:1);nav.to(1);
    }else{musicTransition={};nav.jump(1);previewReady=false;}
}
Rect App::presentedPage()const{
#if YADA_FULL
    if(dest.page==Page::Osu&&pulse.frame>0)
        return mix(mainRect,Rect{0,0,canvas.w(),canvas.h()},pulse.frame);
#endif
    // Pin the right edge next to the player. Transform the composed page
    // as a unit so opening the drawer never reflows the content.
    auto slide=std::min(mainRect.w*.096f,94.f)*pages.drawer.unit();
    auto scalePage=1-slide/mainRect.w;
    return mainRect.center(mainRect.w-slide,mainRect.h*scalePage).move(slide*.5f,0);
}
groups::Corners App::paneCorners(Rect page,int index,float outer)const{
    if(canvas.bigSur){
        if(page.y<=0&&page.b()>=canvas.h()-1)return {{0,0},{0,0}};
        float radius=std::min(outer,18.f);
        return {{radius,radius},{radius,radius}};
    }
    if(!current)return {{outer,outer},{outer,outer}};
    // Follow the actual edges through resizing, minimizing and drag reversals.
    // Between the two resting layouts both edges are free to round off.
    float side=std::max({std::abs(playerRect.x-page.r()-paneGap),
        std::abs(playerRect.y-page.y),std::abs(playerRect.b()-page.b())});
    float below=std::max({std::abs(playerRect.y-page.b()-paneGap),
        std::abs(playerRect.x-page.x),std::abs(playerRect.r()-page.r())});
    float lift=overview::smooth(std::min(side,below)/paneRadius);
    // Only the player exposes a new outside edge as Recents takes over.
    if(index==1&&pages.inOverview()){
        auto travel=pages.landing()?1-pages.home.unit():pages.overview.unit();
        lift=std::max(lift,overview::smooth(3*travel));
    }
    auto ends=groups::ends(index,2,outer,groups::inner,lift);
    if(below<side)return {{ends.leading,ends.leading},{ends.trailing,ends.trailing}};
    return {ends,ends};
}
void App::pageLayer(){
    auto r=presentedPage();
    if(previewReady&&canvas.hasPrevious()&&!backstack.empty()&&!backstack.back().preview)
        backstack.back().preview=canvas.previewPage();
    // Recents owns the live surface for the entire transition. Rendering it
    // here as well would leave a second full-size page behind the card.
    if(pages.landing()){
        auto u=pages.home.unit();
        float k=.94f+.06f*u;
        auto incoming=r.center(r.w*k,r.h*k).move(0,18*(1-u));
        canvas.mask(incoming,paneCorners(incoming));
        canvas.drawPage(incoming,false,range(u,.03f,.8f));
        canvas.unmask();
        return;
    }
    if(dest.page==Page::Home&&pages.overview.unit()>0&&!reduce){
        // Home stays beneath the stack. An empty pull stretches this
        // surface a little and releases it back to its resting bounds.
        float lift=pages.overview.unit();
        float scale=1-.17f*lift;
        auto home=r.center(r.w*scale,r.h*scale).move(0,-.075f*r.h*lift);
        canvas.mask(home,paneCorners(home));
        canvas.drawPage(home);
        canvas.unmask();
        return;
    }
    if(pages.inOverview())return;
    auto thumbnail=backPreview&&(!previewReady||!canvas.hasPrevious())&&!backstack.empty()
        ?backstack.back().preview.Get():nullptr;
    auto corners=paneCorners(r);
#if YADA_FULL
    if(dest.page==Page::Osu&&pulse.frame>0){
        float scaleCorner=1-pulse.frame;
        for(auto pair:{&corners.top,&corners.bottom}){
            pair->leading*=scaleCorner;pair->trailing*=scaleCorner;
        }
    }
#endif
    // Across a dock change, neither texture should be stretched to the
    // other page's aspect ratio. Clip the two surfaces at a moving seam.
    Rect other=dockOrigin;
    if(shade.entering||shade.returning){
        // turnPage swaps the two textures on Back. Only the clip follows
        // the rising player, never re-fit the parent to Settings' width.
        if(other.w<=0)other=r;
        const auto parent=shade.entering?other:r;
        const auto page=shade.entering?r:other;
        auto clip=controls::parentClip(parent,page,dock::Path(panel.unit()).vertical);
        canvas.mask(clip,paneCorners(clip));
        canvas.drawPage(parent,shade.entering);
        canvas.unmask();
        return;
    }
    // Peer pages share a full-size plane. Retain pixel alignment for the
    // toolbar, scrolling content and dock throughout the dissolve.
    if(musicTransition.active&&!backPreview&&!reduce&&nav.unit()<1&&canvas.hasPrevious()
       &&!pages.swapping&&pages.quick.unit()>=1&&!pagePull.x){
        canvas.drawPage(r);
        canvas.drawPage(r,true,1-nav.unit());
        return;
    }
    if(backPreview){
        other={};
        if(!backstack.empty()&&sidePlayer(backstack.back().page)!=(panel.goal>0))
            other=pageBounds(float(sidePlayer(backstack.back().page)));
    }
    if(other.w>0&&(canvas.hasPrevious()||thumbnail)&&!reduce&&
       (backPreview||nav.unit()<1)&&!pages.swapping&&pages.quick.unit()>=1&&!pagePull.x){
        const bool pop=returningPage&&!backPreview;
        float u=backPreview?backDrag.unit():pop?nav.unit():1-nav.unit();
        auto parent=pop?r:other,front=pop?other:r;
        dock::Slide slide(parent.w,front.w,u);
        if(slide.seam>.01f){
            auto clip=parent;
            // A wider rear page stays behind the player as it rises.
            bool wider=parent.w>front.w;
            clip.w=wider?parent.w:slide.seam;
            canvas.mask(clip,paneCorners(clip),wider?range(u,0,.30f):1.f);
            auto pane=parent.move(slide.parentOffset,0);
            if(thumbnail)canvas.drawPreview(pane,thumbnail);
            else canvas.drawPage(pane,!pop);
            canvas.box(clip,0,Color::rgb(0x090a16).alpha(.18f*(1-u)));
            canvas.unmask();
        }
        if(slide.frontWidth>.01f){
            front.x+=slide.seam;
            auto clip=front;
            clip.w=slide.frontWidth;
            canvas.mask(clip,paneCorners(clip),front.w>parent.w?range(1-u,0,.18f):1.f);
            canvas.drawPage(front,pop);
            canvas.unmask();
        }
        return;
    }
    // A zero-radius opacity layer has no geometric mask. Constrain both
    // moving textures, including the parallax parent, to the content pane.
    const bool square=corners.uniform()&&corners.top.leading==0;
    if(square)canvas.clip(r);else canvas.mask(r,corners);
    if((pages.swapping||pages.quick.unit()<1)&&!reduce)slidePages();
    else if(pagePull.x!=0&&!reduce){
        canvas.box(r,0,theme.high);
        canvas.drawPage(r.move(pagePull.get(),0));
    }
    else if(reduce||(!backPreview&&nav.unit()>=.99999f)||(!canvas.hasPrevious()&&!thumbnail))
        canvas.drawPage(r);
    else{
        // The top pane travels the full width. Its parent moves more slowly
        // and darkens behind the leading edge, in both directions.
        const bool pop=returningPage&&!backPreview;
        float u=backPreview?backDrag.unit():pop?nav.unit():1-nav.unit();
        float boundary=r.x+r.w*u;
        auto parent=r.move(-.26f*r.w*(1-u),0);
        if(thumbnail)canvas.drawPreview(parent,thumbnail);
        else canvas.drawPage(parent,!pop);
        canvas.box(r,0,Color::rgb(0x090a16).alpha(.18f*(1-u)));
        auto front=r.move(r.w*u,0);
        float radius=std::min(32.f,r.w*u*.5f);
        if(!season::festive())for(int i=3;i>0;--i)canvas.box(front.move(-i*3.f,0),radius,Color::rgb(0x07080e).alpha(.045f));
        if(boundary<r.r()){
            canvas.mask(front,radius);canvas.drawPage(front,pop);canvas.unmask();
        }
    }
    if(square)canvas.unclip();else canvas.unmask();
}
void App::toggleControls(bool show){
    if(show&&!canvas.bigSur)return;
    if(show){
        if(shade.entering){back();return;}
        if(pages.menu)toggleDrawer(false);
        if(pages.recent)toggleOverview(false);
        if(modal)hide();
        dismissSearch();lostFocus();
    }
    shade.active=show;shade.open.to(show?1:0);
    focus=!show&&keyboard?shade.triggerKey:0;
    pressed=0;request();
}
void App::openPanelSettings(){
    const bool reverse=shade.returning;
    if(!reverse)shade.origin=shade.settings.w?shade.settings:controls::settings(controls::destination(canvas.w(),canvas.h()));
    toggleControls(false);
    if(dest.page==Page::Settings){performAction({A::Nav,Id(Page::Settings)});return;}
    go(Page::Settings);
    dest.viaPanel=true;
    if(!reduce&&canvas.hasPrevious()){
        // Back and reopen can arrive between two presents. In that case
        // mainRect still describes Settings, not the restored parent.
        if(reverse&&!backstack.empty()){
            const auto& parent=backstack.back();
            if(parent.previewWidth>0&&parent.previewHeight>0)
                dockOrigin={mainRect.x,mainRect.y,parent.previewWidth,parent.previewHeight};
        }
        shade.entering=true;
        pageEntry=1;
        if(!reverse)shade.launch.jump(0);
        shade.launch.to(1);
    }
}
void App::controlMotion(){
    bool held=drag.type==Drag::Type::Shade||
        (drag.type==Drag::Type::Pending&&drag.vertical==Drag::Type::Shade);
    if(!held){
        // Keep the spring's momentum on reversal. Stop at the pill on
        // dismissal so a fast fling cannot bounce the glass back on screen.
        tick(shade.open,shade.active?Token{220,.76}:Token{360,.85},.001);
        if(!shade.active&&shade.open.x<=0)shade.open.jump(0);
    }
    shade.gear.to(shade.entering?1:0);tick(shade.gear,spatial);
    if(shade.entering||shade.returning){
        if(!tick(shade.launch,dock::settle,.00025)){
            shade.entering=shade.returning=false;
            nav.jump(1);
        }
    }
}
void App::settingsLayer(){
    float t=shade.launch.unit();
    const auto page=shade.returning&&dockOrigin.w>0?dockOrigin:mainRect;
    const controls::SettingsFlight transition(shade.origin,page,t);
    auto r=transition.frame;
    float s=range(t,.10f,.51f);
    auto radius=std::lerp(shade.origin.h*.5f,paneRadius,t);
    // A second dismissal can close Control Center before the gear lands.
    float alpha=shade.returning&&!shade.active?range(std::max(t,shade.open.unit()),0,.4f):1.f;
    canvas.mask(r,paneCorners(r,0,radius),alpha);
    canvas.box(r,0,mix(theme.accent,theme.surface,s));
    canvas.drawPage(transition.content,shade.returning,s);canvas.unmask();
    float gear=1-range(t,.04f,.28f);
    if(gear>0)canvas.rotatingIcon(ic::settings,r,24+28*t,theme.onAccent.alpha(gear*alpha),180*shade.gear.unit(),true);
    if(!controls::SettingsFlight::blocksInput(shade.entering,shade.returning,t))return;
    if(shade.entering){
        // Back is usable on the moving page. Other actions wait for the
        // landing so a click can't hit the destination behind the mask.
        std::erase_if(visible,[&](auto n){return s<.5f||n->action.type!=A::Back;});
        for(auto n:visible){
            n->bounds=transition.hit(n->bounds,page);
            n->unclipped=n->bounds;
            n->zoom*=transition.scale;
        }
    }else if(!shade.active)blockBelow();
}
void App::controlTrigger(Control& n){
    bool settingsButton=n.action.type==A::Nav;
    if(!settingsButton)shade.triggerKey=n.key;
    n.hideTooltip=shade.visible();
    float t=settingsButton?n.color.unit():shade.open.unit();
    if(canvas.bigSur){
        auto b=n.unclipped;
        n.connected=true;
        canvas.box(b,12,mix(theme.ink.alpha(.073f),theme.accent,t));
        state(n,b,12,theme.ink);
        auto ink=mix(settingsButton?theme.accent:mix(theme.ink,theme.accent,n.hover.unit()),theme.onAccent,t);
        // The sidebar keeps the switch symbol and opens Settings directly.
        for(float sign:{-1.f,1.f}){
            Rect rail=b.center(18,7).move(0,sign*4.5f);
            canvas.box(rail,3.5f,ink);
            canvas.circle(rail.cx()+sign*4.9f*(1-2*t),rail.cy(),2.2f,mix(theme.surface,theme.accent,t));
        }
        return;
    }
    float extra=(shade.trigger.w-44)/20;
    float press=n.press.unit(),turn=range(t,.04f,.92f);
    auto b=shade.trigger.inset(1.7f*press+3*turn);
    float radius=b.h*.5f-9*press;
    auto ink=mix(theme.onTint,theme.onAccent,range(turn,.36f,.50f));
    auto ends=groups::ends(1,2,radius,groups::inner,shade.grouped?turn:1.f);
    groupCell(b,ends,mix(theme.tint,theme.accent,turn),&n,ink,false);
    canvas.rotatingIcon(ic::tune,b.move(-7*extra,0),22,ink,8*n.hover.get()-16*press+90*turn,true);
    if(extra>0)canvas.rotatingIcon(ic::expand_more,b.move(14,0),17,ink.alpha(extra),180*turn);
}
void App::controlCenter(){
    float t=shade.open.unit();
    if(shade.active)blockBelow();
    // Paint the same toolbar control above the lens, preserving its key,
    // press feedback and hit area while the rest of the page is inert.
    scope=0;
    auto below=visible.size();
    auto trigger=shade.trigger.w?&node(A::Controls,shade.trigger,L"Control center",shade.active):nullptr;
    if(pages.active()||searchFocus)visible.resize(below);
    Rect source=trigger?shade.trigger.inset(canvas.bigSur?0.f:1.7f*trigger->press.unit()):
        Rect{TitleBar{canvas.w(),canvas.bigSur}.right()-44,16,44,44};
    auto target=controls::destination(canvas.w(),canvas.h());
    auto r=shade.surface=controls::surface(source,target,shade.open.get());
    shade.grip=shade.settings={};
    float radius=std::min(r.h*.5f,std::lerp(canvas.bigSur?12.f:source.h*.5f,canvas.bigSur?18.f:36.f,t));
    if(peek.key){
        if(t>0)canvas.previewGlass(r,radius,theme,mx,my);
    }else{
        canvas.box({0,0,canvas.w(),canvas.h()},0,Color::rgb(0x080911).alpha((dark?.22f:.16f)*t));
        popover::shadow(canvas,r,radius,t);
        if(canvas.solidMaterials&&trigger)
            canvas.box({source.cx()-10,source.cy(),20,r.y-source.cy()+10},8,theme.surface);
        // Tuck the upper rim under the trigger as the panel unfolds.
        float join=range(t,0,.18f);
        auto anchor=source.inset(6*join);
        if(t>0)canvas.panelGlass(r,radius,theme,mx,my,1,trigger?anchor:Rect{},36*join);
    }
    if(canvas.bigSur)canvas.box(r,radius,theme.low.alpha(.68f*t));
    if(trigger)controlTrigger(*trigger);
    if(t<=.12f)return;
    Canvas::GlassItems lit(canvas,t);
    auto priorCount=visible.size();
    scope=24;
    canvas.mask(r,radius,range(t,.12f,.32f));
    // Lay out once at full width. Text, artwork and hit targets all use
    // the same transform, even during a resize or a reversed pull.
    hitClip={r.x,r.y,r.w,r.h-32};
    canvas.clip(hitClip);
    {
        float k=r.w/target.w;
        ItemScope zoom(*this,{r.x-target.x*k,r.y-target.y*k,k});
        controlContent(target,t);
    }
    canvas.unclip();
    hitClip=r;
    shade.grip={r.cx()-59,r.b()-39,118,38};
    auto& handle=node(A::CloseControls,shade.grip,L"Collapse control center");
    float gripWidth=std::lerp(23.f,54.f,t)+9*handle.hover.unit();
    canvas.box(shade.grip.center(gripWidth,5),3,theme.sub.alpha(.62f));
    canvas.unmask();hitClip={0,0,canvas.w(),canvas.h()};
    if(!shade.active||shade.returning||t<.90f)visible.resize(priorCount);
}
void App::controlContent(Rect target,float t){
    float x=target.x+20,y=target.y+17,inner=target.w-40;
    canvas.text(L"Control center",{x+6,y,inner-114,44},25,theme.ink,750);
    auto gearButton=controls::settings(target);
    if(!shade.entering&&!shade.returning){
        shade.settings=screen(gearButton);
        auto& n=node(A::PanelSettings,gearButton,L"Settings");
        float u=n.hover.get(),p=n.press.unit();
        canvas.form(gearButton.inset(1.5f*p),theme.accent,shape::Form::Cookie,1-.72f*p,-15+52*u);
        canvas.rotatingIcon(ic::settings,gearButton,24-2*p,theme.onAccent,canvas.bigSur?0:65*u+29*p,true);
        if(keyboard&&focus==n.key)focusLayer(gearButton,23,theme.accent,2,-2);
    }
    button(A::CloseControls,{x+inner-44,y+1,44,44},ic::close,L"Close control center",theme.high,theme.ink);
    y+=61;
    auto tile=[&](int i,Action action,wchar_t icon,View label,View value,bool on,bool disabled=false){
        // The column nearest the trigger leads each pair.
        float stage=controls::reveal(t,.21f+.115f*(i/2)+.045f*(1-i%2));
        if(stage<=0)return;
        float width=(inner-3)*.5f;
        float rowY=y+(i/2)*72;
        Rect b{x+(i%2)*(width+3),rowY,width,69};
        b=b.move((1-stage)*(i%2?-6.f:34.f),-32*(1-stage));
        if(stage<1)canvas.mask({},0,stage);
        auto tileMotion=motion(b,stage,0,flow::Axis::None);
        auto& n=node(action,b,label,on);n.disabled=disabled;
        auto pressedAmount=n.press.unit(),u=n.select.unit();
        auto ink=mix(theme.ink,theme.onTint,n.color.unit());
        auto fill=mix(theme.high,theme.tint,n.color.unit()).alpha(.73f);
        auto corners=groups::grid(i/2,i%2,3,2,25,7+2*n.hover.unit()-2*pressedAmount);
        groupTile(b,corners,fill,n,ink);
        auto mark=Rect{b.x+11,b.cy()-20,40,40};
        canvas.form(mark,mix(theme.surface,theme.accent,n.color.unit()).alpha(disabled?.55f:1.f),
            i%2?shape::Form::Cookie:shape::Form::SoftSquare,.42f+.58f*u,-19+19*u+n.hover.get()*16);
        canvas.rotatingIcon(icon,mark,21,mix(theme.sub,theme.onAccent,n.color.unit()).alpha(disabled?.5f:1.f),-18*pressedAmount,on);
        canvas.text(label,{b.x+60,b.cy()-23,b.w-74,24},15,ink,680);
        canvas.text(value,{b.x+60,b.cy()+1,b.w-74,20},12.5f,ink.alpha(.91f),550);
        if(stage<1)canvas.unmask();
    };
    tile(0,A::CycleTheme,dark?ic::dark_mode:ic::light_mode,L"Dark theme",dark?L"On":L"Off",dark);
    tile(1,A::Dynamic,ic::palette,L"Album colours",dynamic?L"Dynamic":L"Default",dynamic);
    tile(2,{A::Nav,Id(Page::Remix)},ic::equalizer,soundTitle,fullEdition?L"EQ & effects":L"10 bands",dest.page==Page::Remix);
    tile(3,A::Normalize,ic::graphic_eq,L"ReplayGain",fx.normalize?L"On":L"Off",fx.normalize);
    tile(4,A::Shuffle,ic::shuffle,L"Shuffle",playback.shuffled?L"On":L"Off",playback.shuffled,!current);
    tile(5,A::Repeat,playback.repeat==2?ic::repeat_one:ic::repeat,L"Repeat",
        playback.repeat==2?L"One song":playback.repeat?L"All songs":L"Off",playback.repeat!=0,!current);
    float volumeStage=controls::reveal(t,.57f);
    if(volumeStage<=0)return;
    y+=219;
    Rect volumeRow{x,y-29*(1-volumeStage),inner,50};
    if(volumeStage<1)canvas.mask({},0,volumeStage);
    {
        auto volumeMotion=motion(volumeRow,volumeStage,0,flow::Axis::None);
        volumeBar(volumeRow.center(inner-16,volumeRow.h));
    }
    if(volumeStage<1)canvas.unmask();
    float mediaStage=range(t,.78f,.98f);
    if(mediaStage<=0)return;
    y+=62-37*(1-mediaStage);
    Rect mediaRect{x,y,inner,80};
    if(mediaStage<1)canvas.mask({},0,mediaStage);
    {
        auto mediaMotion=motion(mediaRect,mediaStage,0,flow::Axis::None);
        canvas.box(mediaRect,canvas.bigSur?10:26,theme.player.alpha(.80f));
        auto artwork=Rect{x+11,y+11,58,58};
        if(auto track=active()){
            cover(current,artwork,17);
            canvas.text(track->title,{x+81,y+14,inner-244,28},17,theme.onTint,710);
            canvas.text(track->artist,{x+81,y+41,inner-244,22},14,theme.onTint.alpha(.94f),550);
            transport({mediaRect.r()-156,y+17,144,46});
        }else{
            canvas.form(artwork,theme.tint,shape::Form::Cookie,1,-12);
            canvas.icon(ic::headphones,artwork,29,theme.onTint,true);
            canvas.text(L"Ready to listen",{x+82,y,inner-226,80},18,theme.onTint,710);
            pill(A::Import,{mediaRect.r()-146,y+18,133,44},ic::add,L"Add music",theme.accent,theme.onAccent);
        }
    }
    if(mediaStage<1)canvas.unmask();
}
}
