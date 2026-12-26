#include "ui/app.h"

namespace pm {
namespace {
struct RailLink {Page page;wchar_t glyph;View label;};
constexpr RailLink links[]={
    {Page::Home,ic::home,L"Home"},{Page::Music,ic::explore,L"Explore"},
    {Page::Library,ic::library_music,L"Library"},{Page::Liked,ic::favorite,L"Liked"},
    {Page::Playlists,ic::queue_music,L"Playlists"},{Page::History,ic::history,L"History"},
    {Page::Remix,ic::graphic_eq,L"Remix"}
};
static_assert(std::size(links)==rail::count);
int railIndex(Page page){
    if(page==Page::Tuner)return 1;
    for(int i=0;i<rail::count;i++)if(links[i].page==page)return i;
    return -1;
}
}

void App::beginRail(int slot){
    // A new grab can interrupt the settling spring.
    bool catchUp=sidebar.active&&!sidebar.cancelled&&sidebar.landing==slot;
    float lift=catchUp?sidebar.lift.unit():0;
    drag.initial=catchUp?sidebar.position.get()-slot:0;
    sidebar={};
    sidebar.active=true;
    sidebar.origin=railIndex(dest.page);
    sidebar.blend.jump(slot==sidebar.origin?1:0);
    sidebar.blend.to(1);
    sidebar.position.jump(slot+drag.initial);
    sidebar.lift.jump(lift);sidebar.lift.to(1);
    markerAngle.jump(0);markerMorph.jump(0);
    nav.jump(1);pagePull.jump(0);
    if(canScroll)scroll.jump(scroll.get());
}
void App::moveRail(float y){
    const rail::Track track(canvas.w(),canvas.h());
    float pos=track.position(drag.slot,drag.y,y);
    float residual=drag.initial*std::max(0.f,1-std::abs(y-drag.y)/track.pitch);
    sidebar.position.jump(pos+residual);
    bool inside=track.within(drag.lastX);
    sidebar.lift.to(inside?1:0);sidebar.blend.to(inside?1:0);
}
void App::finishRail(bool accept){
    if(!sidebar.active)return;
    int slot=rail::nearest(sidebar.position.get());
    if(accept&&slot!=sidebar.origin){
        // Open once, on release. The outgoing live pane is now the normal
        // Back pane and the rest of the strip can settle without a push.
        auto held=std::exchange(sidebar,{});
        if(upNext.open)toggleUpNext(false);
        go(links[slot].page);
        sidebar=std::move(held);
        nav.jump(1);pageEntry=1;arrival.jump(1);tabArrival.jump(1);
    }
    sidebar.cancelled=!accept;
    sidebar.landing=accept?slot:sidebar.origin;
    sidebar.lift.to(0);
    if(accept){sidebar.position.to(slot);sidebar.blend.jump(1);}
    else sidebar.blend.to(0);
    request();
}
void App::advanceRail(){
    if(!sidebar.active)return;
    tick(sidebar.lift,{600,.94},.001);
    tick(sidebar.blend,{770,1},.001);
    tick(sidebar.position,{510,.97},.0001);
    if(drag.type!=Drag::Type::Rail&&!sidebar.lift.active()&&!sidebar.blend.active()&&!sidebar.position.active())
        sidebar={};
}

void App::prepareRailPage(int slot){
    // Neighbours alternate between two temporary textures. Drawing them
    // must not replace the live scroll state, fire commands or fetch pages.
    auto& card=sidebar.cards[slot%2];
    if(card.slot==slot&&card.pane.bitmap&&card.pane.source.w==mainRect.w&&card.pane.source.h==mainRect.h)return;
    auto& live=static_cast<PageContent&>(*this);
    auto saved=std::exchange(live,PageContent{});
    int savedScope=scope;
    previewScope=slot+1;
    pageEntry=1;
    dest.page=links[slot].page;
    auto library=accountSection(dest.page);
    if(dest.page==Page::Home||dest.page==Page::Music||(library&&account.signedIn())){
        auto section=library.value_or(dest.page==Page::Home?yt::Page::Discover:yt::Page::Explore);
        auto cached=std::find_if(backstack.rbegin(),backstack.rend(),[&](const auto& d){
            return d.page==dest.page&&d.music&&d.music->query.page==section&&
                   d.music->received&&d.music->error.empty();
        });
        if(cached!=backstack.rend()){
            dest.music=std::make_shared<CatalogPage>(*cached->music);
            dest.music->local=false;
        }
        else{
            dest.music=std::make_shared<CatalogPage>();
            dest.music->query.page=section;
            dest.music->busy=true;
        }
    }
    rebuild();
    canvas.swapPage(card.pane);
    composePage();
    canvas.swapPage(card.pane);
    card.slot=slot;
    retireGroups(groups);
    live=std::move(saved);
    scope=savedScope;previewScope=0;
}

void App::railLayer(){
    auto r=mainRect;
    float progress=sidebar.position.get();
    int live=sidebar.landing>=0?sidebar.landing:sidebar.origin;
    bool changed=sidebar.landing>=0&&sidebar.origin!=sidebar.landing;
    // If the gesture started on an inactive icon, introduce the strip from
    // the actual page. Pulling away from the rail returns to that same page.
    float opacity=sidebar.blend.unit();
    int first=std::max(0,int(std::floor(progress)));
    int last=std::min(rail::count-1,int(std::ceil(progress)));
    if(reduce)first=last=rail::nearest(progress);
    auto usePrior=[&](int i){return changed&&i==sidebar.origin&&canvas.hasPrevious();};
    if(opacity>0)for(int i=first;i<=last;i++)
        if(i!=live&&!usePrior(i))prepareRailPage(i);
    canvas.mask(r,paneCorners(r));
    if(opacity<1)canvas.drawPage(r);
    if(opacity>0){
        if(opacity<1)canvas.mask(r,0,opacity);
        canvas.box(r,0,theme.bg);
        for(int i=first;i<=last;i++){
            auto travel=rail::frame(reduce?float(i):progress,i,r.h);
            auto rect=r.center(r.w*travel.scale,r.h*travel.scale).move(0,travel.shift);
            if(rect.b()<=r.y||rect.y>=r.b())continue;
            if(travel.shift!=0)canvas.mask(rect,paneCorners(rect,0,32));
            if(i==live){
                canvas.drawPage(rect);
                auto& card=sidebar.cards[i%2];
                if(changed&&card.slot==i&&sidebar.lift.unit()>.001f){
                    canvas.swapPage(card.pane);
                    canvas.drawPage(rect,false,sidebar.lift.unit());
                    canvas.swapPage(card.pane);
                }
            }else if(usePrior(i))canvas.drawPage(rect,true);
            else{
                auto& card=sidebar.cards[i%2];
                canvas.swapPage(card.pane);canvas.drawPage(rect);canvas.swapPage(card.pane);
            }
            if(travel.shift!=0)canvas.unmask();
        }
        if(opacity<1)canvas.unmask();
    }
    canvas.unmask();
}

void App::navigation(){
    scope=1;
    const rail::Track track(canvas.w(),canvas.h());
    float w=track.w;
    int selected=railIndex(dest.page);
    bool following=sidebar.active&&!sidebar.cancelled&&
        (drag.type!=Drag::Type::Rail||sidebar.lift.goal>0);
    float lift=following&&!reduce?sidebar.lift.unit():0;
    if(following){
        selected=rail::nearest(sidebar.position.get());
        marker.jump(sidebar.position.get());
    }else if(selected==0&&!sidebar.active){
        marker.jump(0);markerAngle.jump(0);markerMorph.jump(0);
    }else if(selected>=0&&marker.goal!=selected){
        if(!sidebar.active){
            markerAngle.jump(markerAngle.get()+(marker.goal<selected?-35:35));markerAngle.to(0);
            markerMorph.jump(.98);markerMorph.to(0);
        }
        marker.to(selected);
    }
    tick(marker,spatial);
    tick(markerMorph,{205,.72});tick(markerAngle,{220,.64},.05);
    if(selected>=0){
        float d=60-15*markerMorph.unit();
        float cy=rail::top+marker.get()*track.pitch+18;
        Rect mark{w*.5f-d/2,cy-d/2,d,d};
        if(lift>0){
            // Raise the resting icon pill to include the label. The same
            // centre and outline interpolate back when the pointer lifts.
            float stretch=std::abs(marker.get()-selected)*10;
            float width=std::lerp(60.f,std::min(w-6,84.f),lift);
            float height=std::lerp(36.f,std::min(65.f,track.pitch-1)+stretch,lift);
            cy+=std::min(13.f,track.pitch*.5f-19)*lift;
            Rect pill{w*.5f-width/2,cy-height/2,width,height};
            float radius=std::lerp(18.f,std::min(height/2,26.f),lift);
            canvas.box(pill,radius,mix(theme.tint,theme.accent,.18f*lift));
            // The drawer transition uses a Direct2D layer. Glass interop
            // can only run after that layer has completely gone away.
            if(pages.drawer.unit()==0)
                canvas.panelGlass(pill,radius,theme,drag.lastX,drag.lastY,lift*.85f);
        }else canvas.form(mark,theme.tint,shape::Form::Cookie,markerMorph.unit(),markerAngle.get());
    }
    for(int i=0;i<rail::count;i++){
        auto [page,icon,label]=links[i];
        bool highlighted=selected==i;
        Rect r{6,track.row(i),w-12,track.pitch-4};
        auto& n=node({A::Nav,Id(page)},r,label,highlighted);
        n.hideTooltip=sidebar.active;
        float distance=std::abs(marker.get()-i);
        float proximity=overview::smooth(std::clamp(1-distance,0.f,1.f));
        float influence=lift*proximity;
        Rect stateRect{w*.5f-30,r.y,60,36};
        if(!following)state(n,stateRect,20,theme.ink);
        float selection=following?proximity:dest.page==Page::Home?float(highlighted):n.select.get();
        float tone=following?proximity:float(highlighted);
        auto ink=mix(theme.sub,theme.onTint,tone);
        Canvas::GlassItems lit(canvas,pages.drawer.unit()==0?influence*.85f:0);
        float room=std::clamp((track.pitch-54)/12,0.f,1.f);
        canvas.icon(icon,stateRect.move(0,(room*2-1)*influence),24+selection*2+3*influence-n.press.get()*1.4f,ink,highlighted);
        canvas.text(label,{0,r.y+36+(room*5-3)*influence,w,20},12,mix(theme.sub,theme.ink,tone),int(550+180*tone),Mid);
    }
    Rect listen{w*.5f-23,canvas.h()-66,46,46};
    bool live=together.status.live;
    if(launchingFrom(RoomEntry::Rail)){
        // Keep the live anchor for a resize. The expanding layer owns the
        // icon, its background and the notification dot until it lands.
        node(A::Listen,listen,L"Listen together",live).hideTooltip=true;
        return;
    }
    button(A::Listen,listen,ic::headphones,L"Listen together",live?theme.accent:theme.high,
        live?theme.onAccent:theme.ink,23,23,live,live).hideTooltip=live;
    if(live)roomCounter(listen,theme,1);
}
}
