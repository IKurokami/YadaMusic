// SPDX-License-Identifier: GPL-3.0-only
// Native Direct3D interpretation of the pull and cover scatter from
// https://github.com/rit3zh/stardust-refresh
#include "ui/app.h"
#if YADA_FULL
#include "wing_flight.h"
#include "starship.h"
#endif

namespace pm {
#if YADA_FULL
namespace {
using flow::smooth;
void photosIn(const std::vector<Control*>& controls,Rect viewport,std::vector<Rect>& out){
    out.clear();
    for(auto n:controls){
        // Explore shortcuts use an artwork rectangle for their hover pose,
        // but have no photo. Only collect the actual content below them.
        if(n->action.type==A::Catalog||n->action.type==A::Nav)continue;
        auto photo=n->artwork.intersect(viewport);
        if(photo.w>=4&&photo.h>=4)out.push_back(photo);
    }
}
}
#endif

bool App::canRefresh()const{
    if(!dest.music||dest.music->local||dest.music->busy||accountBusy||pullRefresh.running())return false;
    if(accountSection(dest.page)&&!account.signedIn())return false;
    auto& q=dest.music->query;
    if(q.page==yt::Page::Search)return !q.text.empty();
    if(q.page==yt::Page::Details)return q.source.valid()||q.source.id.starts_with(L"sp:");
    return true;
}

void App::refreshMusic(){
    if(!canRefresh())return;
    closePreview(true);
#if YADA_FULL
    // A dedicated retry is immediate. Only a real pull or an explicit
    // page refresh starts a new flight.
    bool animate=canScroll&&scroll.get()<=1&&!expanded&&!sidebar.active&&
                 (pullRefresh.active()||dest.music->error.empty());
    if(animate&&!reduce&&canvas.hasPage(mainRect)){
        // Capture the native, unshifted pane. The sky displaces its
        // composite only, so the last visible row is never lost to clipping.
        if(!season::festive()){
            // During a drag, layout deliberately removes the page's hit
            // targets. Keep the last painted covers when the user releases.
            if(pullRefresh.photos.empty())photosIn(accessible,mainRect,pullRefresh.photos);
            pullRefresh.origin=mainRect;
        }
        canvas.swapPage(pullRefresh.before);
    }
    loadMusic(false,true);
    if(animate&&dest.music&&dest.music->busy)pullRefresh.launch(now());
    else pullRefresh={};
#else
    pullRefresh={};
    loadMusic(false,true);
#endif
    request();
}

void App::advanceRefresh(){
    if(peek.key||dwell.key)closePreview(true);
    if(!dest.music||dest.music->local||expanded||sidebar.active||pages.active()||
       modal||shade.active||searchFocus||scroll.get()>1||accountBusy){
        pullRefresh={};return;
    }
    if(pullRefresh.wheelEnd&&clock>=pullRefresh.wheelEnd){
        if(pullRefresh.armed()&&canRefresh())refreshMusic();
        else pullRefresh.cancel();
    }
#if YADA_FULL
    bool waiting=dest.music->busy;
    if(pullRefresh.running()&&!waiting&&!reduce){
        if(!pullRefresh.readyAt)pullRefresh.readyAt=clock;
        // Let fresh covers be scheduled and decoded before the handover.
        // Slow or unavailable artwork must never stall the flight.
        waiting=clock-pullRefresh.readyAt<.08;
    }
    if(!pullRefresh.advance(clock,dt,waiting,reduce)){pullRefresh={};return;}
    if(!reduce||pullRefresh.wheelEnd)moving=true;
#else
    if(pullRefresh.wheelEnd)moving=true;
    else if(!drag.active)pullRefresh={};
#endif
}

#if YADA_FULL
void App::CompanionWing::dock(Pose destination,double now){
    if(!joined){start=current;joined=now;}
    refreshing=true;target=destination;departed=0;
}

App::CompanionWing::Pose App::CompanionWing::fly(Pose desired,double now,float phase,float open){
    auto arc=[](Pose a,Pose b,float t){
        float u=flow::smooth(t);
        float bend=4*u*(1-u);
        return Pose{std::lerp(a.x,b.x,u)+.17f*(b.y-a.y)*bend,
                    std::lerp(a.y,b.y,u)-.17f*(b.x-a.x)*bend,
                    std::lerp(a.scale,b.scale,u),a.turn+std::remainder(b.turn-a.turn,6.2831853f)*u,
                    std::lerp(a.bank,b.bank,u)+.36f*bend};
    };
    if(refreshing){
        float progress=phase<0?std::min(.85f,open)*std::min(1.f,float(now-joined)/.34f):
            std::max(std::min(.85f,open),flow::smooth(phase/.48f))*std::min(1.f,float(now-joined)/.34f);
        current=arc(start,target,progress);
        if(phase>=.48f){
            current=target;
            if(phase>=WingFlight::burst+WingFlight::duration)current.scale=0;
            return {}; // The refresh shader now owns the same mesh.
        }
    }else{
        if(joined){start=current;joined=0;departed=now;}
        if(departed&&now-departed<RefreshMotion::recallSeconds)
            current=arc(start,desired,float((now-departed)/RefreshMotion::recallSeconds));
        else{departed=0;current=desired;}
    }
    return current;
}

void App::drawRefresh(){
#if YADA_NEW_YEAR
    if(season::festive()){drawNewYearRefresh();return;}
#endif
    auto& f=pullRefresh;
    Rect view=mainRect;
    float open=f.drop.unit();
    if(view.w<70||view.h<54||(!f.running()&&open<.003f)){
        if(!reduce)pageLayer();
        return;
    }
    float t=f.phase(clock);
    float age=f.running()?float(std::max(0.,clock-f.started)):float(std::fmod(clock,60.));
    bool failed=f.running()&&!dest.music->error.empty();
    View label=!f.running()?(f.armed()?L"Release to launch":L"Pull to launch"):
               failed?L"Couldn’t refresh":L"Receiving the latest music";
    if(reduce){
        Rect caption{view.cx()-104,pageContent().y+5,208,32};
        canvas.box(caption,16,theme.tint);
        canvas.text(label,caption,14,theme.onTint,650,Mid);
        return;
    }
    float h=RefreshMotion::reach(view.h);
    float offset=h*std::max(0.f,f.drop.get());
    // Keep the same attitude and illumination across release, including
    // when the pull has been held for several seconds.
    float motion=float(std::fmod(clock,628.3185307179586));
    float emerge=smooth((open-.08f)/.82f);
    float lift=smooth((open-.65f)/.33f);
    float wingScale=std::min(h/164.f,view.w/254.f)*emerge*(1+.12f*(1-smooth(t/.78f)));
    float cx=view.cx(),cy=view.y+offset*(.493f-.09f*lift);
    // Let the nose sink into the bulge, rise clear of the meniscus and
    // settle above it. This track is reversible even before release.
    cy+=h*(.054f*smooth((open-.41f)/.26f)-.105f*smooth((open-.665f)/.21f)
           +.051f*smooth((open-.875f)/.125f));
    cy+=1.65f*std::sin(motion*2)*lift*(1-smooth((t-1.4f)/.52f));
    float width=std::min(view.w*.87f,(view.h-h)*1.35f);
    auto field=view.center(width,width*.53f).move(0,h*.48f);
    if(t<0)photosIn(visible,mainRect,f.photos);
    else if(t>=WingFlight::burst)photosIn(visible,mainRect,f.targets);
    float glance=f.exitProgress(clock);
    auto corners=paneCorners(view);
    if(canvas.bigSur)corners.top={0,0};
    if(wing.present&&overlays){
        if(f.companionFlight(clock)){
            auto route=WingFlight::at(t,view.w,offset,glance,f.side);
            wing.dock({cx+route.x,cy+route.y,wingScale*route.zoom,route.turn,0},clock);
        }
        // Only one renderer may own the aircraft. A wheel nudge below
        // the launch threshold stays with the interactive overlay.
        if(!wing.refreshing||t<.48f)wingScale=0;
    }
    bool drawn=canvas.stardust({view,field,age,t,offset,cy,wingScale,open,
                               motion,mainRect,f.origin,theme.bg,
                               f.photos,f.targets,glance,f.side},f.before,corners);
    if(drawn&&offset>1){
        GlassContour sky{};
        sky.horizon=true;
        sky.head=open;
        canvas.panelGlass({view.x,view.y,view.w,offset},0,theme,mx,my,smooth(offset/32),{},0,0,sky);
    }else if(!drawn){
        canvas.mask(view,corners);
        canvas.box(view,0,canvas.pageColor());
        canvas.drawPage(mainRect.move(0,offset));
        canvas.box({view.x,view.y,view.w,offset},0,Color::rgb(0x0b1836));
        auto route=WingFlight::at(t,view.w,offset,glance,f.side);
        canvas.clip({view.x,view.y,view.w,offset});
        Starship::silhouette(canvas.context(),cx+route.x,cy+route.y,wingScale*route.zoom,route.turn);
        canvas.unclip();
        canvas.unmask();
    }
    // The pull, release and refresh messages share one baseline. Retire
    // the current line before starting the latest requested string.
    if(open<.72f||offset<82){f.prompt={};f.leavingAt=0;return;}
    if(t>=WingFlight::fire)return;
    if(f.interrupted()){
        if(f.prompt.empty()||clock-f.interruptedAt>=.135)return;
        if(!f.leavingAt)f.leavingAt=f.interruptedAt;
    }else if(f.prompt!=label&&!f.leavingAt){
        if(clock-f.promptAt<.055)f.prompt={};
        else if(!f.prompt.empty())f.leavingAt=clock;
    }
    if(f.interrupted()&&clock-f.leavingAt>=.156)return;
    if(f.prompt.empty()||(f.leavingAt&&clock-f.leavingAt>=.156)){
        f.prompt=label;f.leavingAt=0;
        f.promptAt=clock+(!f.running()&&!f.armed()?.135:.042);
    }
    float opacity=smooth((offset-83)/31)*smooth((open-.746f)/.13f);
    float exit=f.leavingAt?float((clock-f.leavingAt)/.156):0;
    if(f.interrupted())exit=std::max(exit,float((clock-f.interruptedAt)/.135));
    exit=std::max(exit,(t-1.71f)/.234f);
    if(opacity>0&&clock>f.promptAt){
        canvas.clip(view);
        // An interrupted prompt must not type more letters on its way out.
        float typed=float((f.leavingAt?f.leavingAt:clock)-f.promptAt);
        canvas.caption(f.prompt,{cx-110,view.y+offset*.839f-11,220,22},
                       Color::rgb(0xeaf4ff).alpha(opacity),typed,exit);
        canvas.unclip();
    }
}
#endif
}
