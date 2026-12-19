#include "ui/app.h"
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
void App::pageMotion(bool back){
    sidebar={};
    pagePull.jump(0);
    pageEntry=reduce||backPreview?1.f:0.f;
    returningPage=back;
    auto from=back&&backPreview?backDrag.unit():0.f;
    backPreview=false;backDrag.jump(0);
    if(loaded&&mainRect.w>0){
        canvas.turnPage();
        previewReady=!back&&canvas.hasPrevious();
        nav.jump(!reduce&&canvas.hasPrevious()?from:1);nav.to(1);
    }else{nav.jump(1);previewReady=false;}
}
Rect App::presentedPage()const{
    // Pin the right edge next to the player. Transform the composed page
    // as a unit so opening the drawer never reflows the content.
    auto slide=std::min(mainRect.w*.096f,94.f)*pages.drawer.unit();
    auto scalePage=1-slide/mainRect.w;
    return mainRect.center(mainRect.w-slide,mainRect.h*scalePage).move(slide*.5f,0);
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
        canvas.mask(incoming,34);
        canvas.drawPage(incoming,false,range(u,.03f,.8f));
        canvas.unmask();
        return;
    }
    if(pages.inOverview())return;
    auto thumbnail=backPreview&&(!previewReady||!canvas.hasPrevious())&&!backstack.empty()
        ?backstack.back().preview.Get():nullptr;
    canvas.mask(r,34);
    if((pages.swapping||pages.quick.unit()<1)&&!reduce)slidePages();
    else if(shade.entering&&canvas.hasPrevious())canvas.drawPage(r,true);
    else if(pagePull.x!=0&&!reduce){
        canvas.box(r,34,theme.high);
        canvas.drawPage(r.move(pagePull.get(),0));
    }
    else if(shade.returning||reduce||(!backPreview&&nav.unit()>=.99999f)||(!canvas.hasPrevious()&&!thumbnail))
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
        for(int i=3;i>0;--i)canvas.box(front.move(-i*3.f,0),radius,Color::rgb(0x07080e).alpha(.045f));
        if(boundary<r.r()){
            canvas.mask(front,radius);canvas.drawPage(front,pop);canvas.unmask();
        }
    }
    canvas.unmask();
}
void App::launchLayer(){
    float t=opening.unit(),unfold=range(t,.05f,1.f),reveal=range(t,.28f,.92f);
    Rect full{0,0,canvas.w(),canvas.h()};
    auto origin=full.center(110,86).move(0,full.h*.16f);
    Rect shell=mix(origin,full,unfold);
    shell.y-=std::sin(t*3.141593f)*full.h*.08f;
    float radius=std::min(shell.h*.5f,54.f*(1-range(t,.76f,1)));
    auto bg=mix(theme.tint,theme.bg,.52f+.48f*t);
    canvas.reveal(shell,radius,bg,reveal);
    float a=1-range(t,.38f,.79f);
    if(a>0){
        canvas.box(shell,radius,theme.bg.alpha(.8f*a));
        float d=95+28*std::sin(t*4.f);
        auto mark=shell.center(d,d);
        canvas.form(mark,theme.tint.alpha(a),shape::Form::Cookie,range(t,.03f,.54f),-33+160*t);
        auto logo=mark.center(d*.86f,d*.86f);
        if(!canvas.logo(logo,reduce?0:range(t,.06f,.61f),a))
            canvas.rotatingIcon(ic::music_note,logo,38,theme.onTint.alpha(a),-22+50*t,true);
    }
}
void App::toggleControls(bool show){
    if(show){
        if(pages.menu)toggleDrawer(false);
        if(pages.recent)toggleOverview(false);
        if(dialog!=Dialog::None)hide();
        dismissSearch();lostFocus();
        shade.entering=shade.returning=false;
    }
    shade.active=show;shade.open.to(show?1:0);
    focus=pressed=0;request();
}
void App::openPanelSettings(){
    shade.origin=shade.settings;
    toggleControls(false);
    if(dest.page==Page::Settings){setScroll(0);return;}
    go(Page::Settings);
    dest.viaPanel=true;
    if(!reduce){
        shade.entering=true;shade.returning=false;
        shade.launch.jump(0);shade.launch.to(1);
    }
}
void App::controlMotion(){
    if(drag.type!=Drag::Type::Shade||!drag.active)tick(shade.open,{285,.72},.001);
    float t=shade.open.unit();
    for(int i=0;i<4;i++){
        auto& row=shade.rows[i];
        row.to(range(t,.055f*i,.67f+.09f*i));
        tick(row,{640,.69},.001);
    }
    shade.gear.to(shade.entering?1:0);tick(shade.gear,spatial);
    if(shade.entering||shade.returning){
        bool live=tick(shade.launch,{252,.87},.001);
        if(!live||shade.launch.unit()==shade.launch.goal){
            shade.entering=shade.returning=false;
            nav.jump(1);
        }
    }
}
void App::settingsLayer(){
    float t=shade.launch.unit();
    auto r=mix(shade.origin,mainRect,t);
    float s=range(t,.12f,.88f);
    auto radius=std::lerp(23.f,34.f,t);
    canvas.box(r,radius,mix(theme.accent,theme.surface,s));
    canvas.mask(r,radius);canvas.drawPage(r,shade.returning,s);canvas.unmask();
    if(s<1)canvas.rotatingIcon(ic::settings,r,25+28*t,theme.onAccent.alpha(1-s),180*shade.gear.unit(),true);
    if(shade.entering&&t<.82f)blockBelow();
}
void App::controlCenter(){
    float t=shade.open.unit();
    float w=std::min(516.f,canvas.w()-32);
    float h=std::min(497.f,canvas.h()-82);
    float top=67.f;
    auto expandedRect=Rect{canvas.w()-w-18,top,w,h};
    // A single surface leaves the trigger, stretches with the pull and
    // rebounds just past its resting height. Rows catch up independently.
    Rect base=mix(shade.trigger,expandedRect,range(t,0,.85f));
    base.y-=(1-t)*std::min(h*.49f,192.f);
    base.y+=std::max(0.f,shade.open.get()-1)*46;
    base.h+=std::max(0.f,shade.open.get()-1)*96;
    auto r=shade.surface=base;
    bool interactive=shade.active&&!shade.entering;
    if(interactive)blockBelow();
    auto priorCount=visible.size();
    scope=24;
    if(t<.003f)return;
    canvas.box({0,0,canvas.w(),canvas.h()},0,Color::rgb(0x080911).alpha((dark?.22f:.16f)*t));
    popover::shadow(canvas,r,32,t);
    float radius=std::lerp(22.f,36.f,t);
    canvas.panelGlass(r,radius,theme,mx,my);
    if(r.w<230||r.h<110)return;
    canvas.mask(r,radius,range(t,.08f,.62f));hitClip=r;
    float x=r.x+20,y=r.b()-h+17,inner=r.w-40;
    float drift=1-shade.rows[0].get();
    auto titleY=y-18*drift;
    auto titleColor=theme.ink;
    canvas.text(L"Control center",{x+6,titleY,inner-114,44},25,titleColor,750);
    auto gearButton=Rect{x+inner-97,titleY,46,46};
    if(!shade.entering&&!shade.returning){
        shade.settings=gearButton;
        auto& n=node(A::PanelSettings,gearButton,L"Settings");
        float u=n.hover.get(),p=n.press.unit();
        canvas.form(gearButton.inset(1.5f*p),theme.accent,shape::Form::Cookie,1-.72f*p,-15+52*u);
        canvas.rotatingIcon(ic::settings,gearButton,24-2*p,theme.onAccent,65*u+29*p,true);
        if(keyboard&&focus==n.key)canvas.box(gearButton.inset(-2),25,theme.accent,2);
    }
    button(A::CloseControls,{x+inner-44,titleY+1,44,44},ic::close,L"Close control center",theme.high,theme.ink);
    y+=61;
    auto tile=[&](int i,Action action,wchar_t icon,View label,View value,bool on,bool disabled=false){
        auto stage=shade.rows[1+i/4].get();
        float width=(inner-8)*.5f;
        float rowY=y+(i/2)*72;
        Rect b{x+(i%2)*(width+8),rowY-(1-stage)*(29+i*2.f),width,65};
        auto tileMotion=motion(b,stage,float(i%4),flow::Axis::None);
        auto& n=node(action,b,label,on);n.disabled=disabled;
        auto pressedAmount=n.press.unit(),u=n.select.unit();
        auto ink=mix(theme.ink,theme.onTint,n.color.unit());
        auto fill=mix(theme.high,theme.tint,n.color.unit()).alpha(.73f);
        auto corner=std::lerp(32.f,17.f,u)-6*pressedAmount;
        b=b.inset(1.4f*pressedAmount);
        canvas.box(b,corner,fill);state(n,b,corner,ink);
        auto mark=Rect{b.x+11,b.cy()-20,40,40};
        canvas.form(mark,mix(theme.surface,theme.accent,n.color.unit()).alpha(disabled?.55f:1.f),
            i%2?shape::Form::Cookie:shape::Form::SoftSquare,.42f+.58f*u,-19+19*u+n.hover.get()*16);
        canvas.rotatingIcon(icon,mark,21,mix(theme.sub,theme.onAccent,n.color.unit()).alpha(disabled?.5f:1.f),-18*pressedAmount,on);
        canvas.text(label,{b.x+60,b.cy()-23,b.w-74,24},15,ink,680);
        canvas.text(value,{b.x+60,b.cy()+1,b.w-74,20},12.5f,ink.alpha(.91f),550);
    };
    tile(0,A::CycleTheme,dark?ic::dark_mode:ic::light_mode,L"Dark theme",dark?L"On":L"Off",dark);
    tile(1,A::Dynamic,ic::palette,L"Album colours",dynamic?L"Dynamic":L"Default",dynamic);
    tile(2,A::ToggleEQ,ic::equalizer,L"Equalizer",fx.enabled?L"On":L"Off",fx.enabled);
    tile(3,A::Normalize,ic::graphic_eq,L"ReplayGain",fx.normalize?L"On":L"Off",fx.normalize);
    tile(4,A::Shuffle,ic::shuffle,L"Shuffle",playback.shuffled?L"On":L"Off",playback.shuffled,!current);
    tile(5,A::Repeat,playback.repeat==2?ic::repeat_one:ic::repeat,L"Repeat",
        playback.repeat==2?L"One song":playback.repeat?L"All songs":L"Off",playback.repeat!=0,!current);
    y+=219;
    y-=(1-shade.rows[3].get())*41;
    Rect volumeRow{x,y,inner,50};
    {
        auto volumeMotion=motion(volumeRow,shade.rows[3].unit(),1,flow::Axis::None);
        auto& control=node(A::Volume,volumeRow,L"Volume");
        control.range=control.hideTooltip=true;control.value=muted?0:volume;
        control.track=screen({x+45,y,inner-58,50});
        float u=keyboard&&focus==control.key?1.f:std::max(control.hover.unit(),control.press.unit());
        float thickness=std::lerp(6.f,18.f,u);
        canvas.box(volumeRow,25,theme.high.alpha(.72f));
        canvas.icon(control.value?ic::volume_up:ic::volume_off,{x+7,y,36,50},21,theme.ink);
        Rect track{x+49,volumeRow.cy()-thickness*.5f,inner-66,thickness};
        canvas.mask(track,thickness*.5f);
        canvas.box(track,0,theme.muted);
        canvas.box({track.x,track.y,track.w*float(control.value),track.h},0,theme.accent);
        canvas.unmask();
    }
    y+=62;
    Rect mediaRect{x,y,inner,80};
    {
        auto mediaMotion=motion(mediaRect,shade.rows[3].unit(),2,flow::Axis::None);
        canvas.box(mediaRect,26,theme.player.alpha(.80f));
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
    shade.grip={r.cx()-59,r.b()-39,118,38};
    auto& handle=node(A::CloseControls,shade.grip,L"Collapse control center");
    canvas.box(shade.grip.center(54+9*handle.hover.unit(),5),3,theme.sub.alpha(.62f));
    canvas.unmask();hitClip={0,0,canvas.w(),canvas.h()};
    if(!interactive)visible.resize(priorCount);
}
}
