#include "ui/app.h"
#include "overview.h"
#include "mission_layout.h"
#include "groups.h"

namespace pm {
namespace {
struct PageLabel {wchar_t icon; View title;};
PageLabel captionFor(const Destination& d){
    switch(d.page){
    case Page::Home:return {ic::home,L"Home"};
    case Page::Music:{
        using P=yt::Page;
        if(d.music)switch(d.music->query.page){
        case P::Trending:return {ic::trending_up,L"Charts"};
        case P::Releases:return {ic::album,L"New releases"};
        case P::Moods:return {ic::routine,L"Moods & genres"};
        case P::Radio:return {ic::radio,L"Song radio"};
        case P::Related:return {ic::instant_mix,L"Related music"};
        case P::Likes:return {ic::favorite,L"Liked songs"};
        case P::Subscriptions:return {ic::artist,L"Your artists"};
        case P::MyPlaylists:return {ic::playlist_play,L"Your playlists"};
        default:break;
        }
        if(!d.title.empty())return {ic::album,d.title};
        return {ic::explore,L"Explore"};
    }
    case Page::Tuner:return {ic::radio,L"Music tuner"};
    case Page::Library:return {ic::library_music,L"Library"};
    case Page::History:return {ic::history,L"History"};
    case Page::Liked:return {ic::favorite,L"Liked"};
    case Page::Playlists:return {ic::queue_music,L"Playlists"};
    case Page::Settings:return {ic::settings,L"Settings"};
    case Page::Remix:return {ic::graphic_eq,soundTitle};
    case Page::Plugins:return {ic::grid_view,L"Plugins"};
    case Page::Osu:return {ic::album,L"osu! Library"};
    case Page::Queue:return {ic::queue_music,L"Play queue"};
    case Page::Lyrics:return {ic::lyrics,L"Lyrics"};
    case Page::Stats:return {ic::bar_chart,L"Listening stats"};
    case Page::Search:return {ic::search,d.title.empty()?View(L"Search"):View(d.title)};
    case Page::Bookmarks:return {ic::bookmark,L"Audio bookmarks"};
    case Page::Accounts:return {ic::account_circle,L"YouTube Music"};
    case Page::Duplicates:return {ic::filter_none,L"Duplicates"};
    default:return {ic::playlist_play,d.title};
    }
}
bool samePage(const Destination& a,const Destination& b){
    if(a.page!=b.page||a.title!=b.title||a.playlist!=b.playlist)return false;
    if(a.page==Page::Collection&&a.tab!=b.tab)return false;
    if(!a.music||!b.music)return !a.music&&!b.music;
    auto& x=a.music->query;auto& y=b.music->query;
    return x.page==y.page&&x.source.id==y.source.id&&x.text==y.text&&x.source.params==y.source.params;
}
}
void App::rememberDestination(const Destination& next,bool restoring){
    // History also owns the Recent thumbnails. Keep the newest visit to each
    // destination and remap any live cards during a flick back to Home.
    constexpr size_t limit=8;
    auto remove=[&](int i){
        if(pages.inOverview()&&!restoring){
            std::erase_if(pages.order,[&](const auto& card){return card.index==i;});
            for(auto& card:pages.order)if(card.index>i)--card.index;
        }
        // During overview a retiring card may still be sampling this texture.
        if(previewReady&&pages.order.empty()&&backstack[i].preview)
            canvas.recyclePreview(std::move(backstack[i].preview));
        auto& old=backstack[i].music;
        if(old&&old.use_count()==1)retireMusic(std::move(old->result));
        backstack.erase(backstack.begin()+i);
    };
    if(!restoring){
        for(int i=int(backstack.size())-1;i>=0;--i){
            auto& entry=backstack[i];
            if(samePage(entry,next)||samePage(entry,dest)||
               (entry.page==Page::Home&&(next.page==Page::Home||dest.page==Page::Home)))
                remove(i);
        }
        if(samePage(dest,next))return;
    }
    if(backstack.size()>=limit)remove(0);
    if(!pages.inOverview())captureItems();
    // open() replaces dest immediately. Transfer large collection ID
    // lists and captured item rectangles instead of cloning the page.
    backstack.push_back(std::move(dest));
    scheduleTrim();
}
void App::arriveHome(){
    if(dest.page!=Page::Home||modal||shade.active||expanded||pages.active()||searchFocus)return;
    arrival.jump(reduce||canvas.bigSur?1:0);arrival.to(1);
    request();
}
void App::homeIndicator(Rect area){
    // The gesture target floats over the existing layout, including the
    // bottom resize strip. Only the handle itself paints pixels.
    pages.grip={area.cx()-80,area.b()-16,160,16};
    auto& n=node(A::Overview,pages.grip,guide.paused?L"Swipe up to resume setup, tap for recent pages":L"Recent pages",pages.recent);
    n.hideTooltip=!guide.paused;
    float over=n.hover.unit(),p=n.press.unit();
    recentHandle(area,over,p,keyboard&&focus==n.key?theme.accent:theme.ink.alpha(.76f+.24f*over));
}
void App::recentHandle(Rect area,float over,float p,Color ink){
    canvas.box(area.center(126+18*over-12*p,6),3,ink);
}
void App::toggleDrawer(bool show){
    if(show){
        if(modal)hide();
        if(shade.active)toggleControls(false);
        if(pages.recent)toggleOverview(false);
        dismissSearch();lostFocus();
    }
    pages.menu=show;pages.drawer.to(show?1:0);
    pressed=focus=0;request();
}
// Remember hit regions in page coordinates, without retaining controls,
// artwork or separate bitmaps for every row.
void App::captureItems(){
    dest.items.clear();
    if(mainRect.w<=0||mainRect.h<=0)return;
    for(auto n:visible){
        auto b=n->bounds.intersect(mainRect);
        if(b.w<24||b.h<20||b.h>mainRect.h*.58f||b.w*b.h<1000)continue;
        dest.items.push_back({(b.x-mainRect.x)/mainRect.w,(b.y-mainRect.y)/mainRect.h,
                              b.w/mainRect.w,b.h/mainRect.h});
    }
    // Keep a song and its embedded buttons together. Small standalone
    // chips and grid tiles still have independent mass.
    std::ranges::sort(dest.items,[](Rect a,Rect b){return a.w*a.h>b.w*b.h;});
    size_t count=0;
    for(auto b:dest.items){
        bool covered=false;
        for(size_t j=0;j<count;++j){
            auto overlap=b.intersect(dest.items[j]);
            if(overlap.w>0&&overlap.h>0){covered=true;break;}
        }
        if(!covered)dest.items[count++]=b;
    }
    dest.items.resize(count);
}
void App::recentOrder(){
    pages.order.clear();
    pages.panX.jump(0);pages.arranged=0;pages.selectedFace={};pages.selectedLift=0;
    if(dest.page!=Page::Home){
        captureItems();
        pages.order.push_back({-1});
    }
    for(int i=int(backstack.size())-1;i>=0;--i){
        auto& entry=backstack[i];
        if(entry.page==Page::Home)continue;
        if(std::ranges::none_of(pages.order,[&](auto& c){return samePage(entry,c.index<0?dest:backstack[c.index]);}))
            pages.order.push_back({i});
    }
    for(auto& card:pages.order){
        const auto& entry=card.index<0?dest:backstack[card.index];
        for(auto b:entry.items)card.items.push_back({b});
    }
}
void App::toggleOverview(bool show){
    pages.snapAt=0;
    if(pages.landing()){pages.home.jump(1);pages.overview.jump(0);}
    if(show){
        if(modal)hide();
        if(shade.active)toggleControls(false);
        if(pages.menu)toggleDrawer(false);
        dismissSearch();lostFocus();expanded=false;
        recentOrder();pages.offset.jump(0);pages.trail.jump(0);pages.panY.jump(0);
        if(pages.order.empty()){
            show=false;
            if(!reduce)pages.overview.v=5.5;
        }
    }else{
        pages.offset.to(0);
    }
    pages.recent=show;pages.overview.to(show?1:0);
    pressed=focus=0;request();
}
void App::flickHome(double speed){
    // Pin the pose at lift-off. The previous page stays on the same card
    // while Home is composed independently underneath it.
    auto from=pages.overview.unit();
    pages.recent=false;pages.snapAt=0;
    if(dest.page==Page::Home||reduce||from<=.001f){
        pages.overview.to(0);
        if(dest.page!=Page::Home)go(Page::Home);
        return;
    }
    go(Page::Home);
    nav.jump(1);arrival.jump(1);pageEntry=1;
    if(!canvas.hasPrevious()){pages.overview.jump(0);return;}
    pages.overview.jump(from);
    pages.offset.jump(pages.offset.x);
    pages.trail.jump(pages.trail.x);
    pages.launchCard={};
    pages.landingMotion.launch(now(),speed,canvas.h());
    pages.home.jump(0);pages.home.to(1);nav.jump(1);
    pages.swapping=false;pages.quick.jump(1);
    islandPull={};
    pressed=focus=hot=0;
    request();
}
void App::stepRecent(int delta){
    if(!pages.recent||!pages.count())return;
    pages.snapAt=0;
    pages.offset.to(std::clamp(std::round(pages.offset.goal)+delta,0.,double(pages.count()-1)));
    request();
}
void App::switchDestination(size_t index){
    if(index>=backstack.size())return;
    auto target=std::move(backstack[index]);
    backstack.erase(backstack.begin()+index);
    open(std::move(target),false,true);
    nav.jump(1);pageEntry=1;
}
void App::chooseRecent(int i){
    if(!pages.recent||i<0||i>=int(pages.order.size())||pages.order[i].closed)return;
    int chosenIndex=pages.order[i].index;
    if(chosenIndex>=int(backstack.size())){toggleOverview(false);return;}
    // Freeze the precise pressed or pulled silhouette, including its row,
    // before the destination replaces the old live pane.
    pages.selectedFace=pages.order[i].face;
    pages.selectedLift=pages.overview.unit();
    pages.snapAt=0;pages.recent=false;pages.overview.to(0);pages.offset.to(pages.rank(i));
    if(chosenIndex>=0){
        // Leave the chosen card in place while it grows into the live pane.
        // Only the indices move when the former foreground page goes to the back.
        for(auto& card:pages.order){
            if(card.closed)continue;
            auto& index=card.index;
            if(index<0)index=int(backstack.size())-1;
            else if(index==chosenIndex)index=-1;
            else if(index>chosenIndex)--index;
        }
        switchDestination(size_t(chosenIndex));
    }
    focus=pressed=0;request();
}
void App::forgetRecent(int i,double speed,double delay){
    if(!pages.recent||!pages.canDismiss(i))return;
    auto& card=pages.order[i];
    int k=card.index;
    if(k>=int(backstack.size()))return;
    int selected=int(std::round(pages.offset.goal));
    int next=overview::remainingFocus(selected,pages.rank(i),pages.count());
    card.follow=next<selected;
    if(card.follow&&!pages.wide){
        --pages.offset.x;--pages.trail.x;
        for(auto& sibling:pages.order){
            --sibling.trail.x;--sibling.stack.slide.x;
            for(auto& item:sibling.items)--item.x.x;
        }
    }
    pages.snapAt=0;pages.offset.to(next);

    // Commit synchronously so Escape or a second flick cannot resurrect a
    // page. Its last pose and thumbnail survive only until the tail lands.
    card.closed=true;
    card.flight.launch(now()+delay,speed*canvas.h(),canvas.h());
    card.flight.duration+=.16;
    if(k>=0&&backstack[k].preview)card.preview=backstack[k].preview;
    // The representative is always the newest copy of this destination.
    for(int j=(k<0?int(backstack.size()):k)-1;j>=0;--j){
        if(!samePage(backstack[j],k<0?dest:backstack[k]))continue;
        backstack.erase(backstack.begin()+j);
        for(auto& other:pages.order)if(!other.closed&&other.index>j)--other.index;
        if(k>=0)--k;
    }
    if(k>=0){
        backstack.erase(backstack.begin()+k);
        for(auto& other:pages.order)if(!other.closed&&other.index>k)--other.index;
    }else{
        // A pop, so the dismissed foreground never becomes a Back target.
        Destination home{Page::Home};
        auto old=std::ranges::find(backstack,Page::Home,&Destination::page);
        if(old!=backstack.end())home.music=old->music;
        pages.recent=false;
        open(std::move(home),true);
        pages.recent=true;
        nav.jump(1);arrival.jump(1);pageEntry=1;
    }
    previewReady=false;
    request();
}
void App::clearRecent(){
    double delay=0;
    int center=pages.slot(int(std::round(pages.offset.goal)));
    for(int i=0;i<int(pages.order.size());++i){
        if(!pages.canDismiss(i))continue;
        auto& card=pages.order[i];
        if(!pages.wide&&std::abs(i-center)>3)card.face={};
        forgetRecent(i,1.4,delay);
        if(card.face.w>0)delay+=.065;
    }
    backstack.clear();
}
void App::quickSwitch(int direction,float start){
    if(modal||drag.active)return;
    if(pages.recent){stepRecent(direction);return;}
    if(pages.menu)toggleDrawer(false);
    if(shade.active)toggleControls(false);
    if(searchFocus)dismissSearch();
    int target=int(backstack.size())-1;
    while(target>=0&&samePage(backstack[target],dest))--target;
    if(target<0){
        pages.quick.jump(1);pages.swapping=false;
        toggleOverview(true);return;
    }
    // Reversing a shortcut mid-flight preserves both the position and speed
    // of the outgoing card. Repeated presses alternate the same two pages.
    bool reverse=!pages.swapping&&pages.quick.active()&&pages.quick.goal==1;
    auto travel=reverse?1-pages.quick.unit():start;
    auto speed=reverse?-pages.quick.v:0.;
    int sign=reverse?-pages.sign:direction;
    switchDestination(size_t(target));
    pages.sign=sign;
    pages.quick.jump(reduce||!canvas.hasPrevious()?1:travel);
    pages.quick.to(1);pages.quick.v=speed;request();
}
void App::slidePages(){
    auto r=mainRect;
    bool held=pages.swapping;
    float u=pages.quick.unit();
    float sine=4*u*(1-u);
    auto source=held&&!backstack.empty()?backstack.back().preview.Get():nullptr;
    bool recent=held&&(!previewReady||!canvas.hasPrevious());
    float gap=22*sine;
    auto edges=paneCorners(r);
    auto pane=[&](bool next,float dx){
        Rect box=r.inset(18*sine).move(dx,6*sine);
        auto scale=std::min(box.w/r.w,box.h/r.h);
        canvas.mask(box,overview::cardCorners(edges,sine,scale));
        if(next&&recent&&!source)canvas.box(box,0,theme.surface);
        else if(next&&recent)canvas.drawPreview(box,source);
        else canvas.drawPage(box,held?next:!next);
        canvas.unmask();
    };
    canvas.box(r,0,theme.high);
    pane(false,pages.sign*u*(r.w+gap));
    pane(true,-pages.sign*(1-u)*(r.w+gap));
}
void App::navigationMotion(){
    if(loaded){
        // Reuse Home's staggered tile motion for the empty rubber band.
        bool empty=dest.page==Page::Home&&pages.order.empty()&&!reduce;
        arrival.to(empty?1-.10*pages.overview.unit():1);
        tick(arrival,empty&&pages.overview.active()?Token{465,.81}:Token{123,.74},.001);
    }
    using T=Drag::Type;
    auto dragging=drag.active?drag.type:T::None;
    if(dragging!=T::Drawer)tick(pages.drawer,pages.menu?Token{148,.82}:Token{237,.91},.00025);
    if(pages.landing()){
        pages.home.x=pages.landingMotion.advance(clock);
        if(reduce||pages.home.x>=1||!canvas.hasPrevious()){
            pages.overview.jump(0);pages.home.jump(1);
        }else moving=true;
    }else if(dragging!=T::Overview)tick(pages.overview,pages.recent?Token{335,.88}:Token{365,.91},.0005);
    // Preserve exactly the last drawn background through lift-off. Clearing
    // the pointer must not bring the Recents header back for a single frame.
    if(!pages.landing()){
        bool lifting=dragging==T::Overview&&drag.initial==0;
        float speed=lifting?-drag.lift.speed(drag.timestamp,drag.lastY):0;
        pages.backdrop=pages.overview.unit()*(1-overview::smooth((speed-520)/330));
    }
    if(pages.recent&&pages.snapAt){
        if(clock>=pages.snapAt)stepRecent(0);
        else moving=true;
    }
    if(dragging!=T::PanCards&&!(dragging==T::Overview&&drag.initial>0)){
        tick(pages.offset,{315,.96},.0004);
        pages.panY.to(0);
    }
    if(pages.wide&&dragging!=T::PanCards)tick(pages.panX,{315,.91},.02);
    const double pan=pages.wide?pages.panX.x/std::max(1.f,pages.stride):pages.offset.x;
    if(!pages.landing())pages.trail.to(pan);
    tick(pages.trail,{220,.91},.0005);
    tick(pages.panY,{280,.91},.02);
    if(dragging!=T::Quick&&!tick(pages.quick,{320,.93},.0007)&&pages.swapping){
        pages.swapping=false;pages.quick.jump(1);
    }
    if(!pages.recent&&pages.overview.x==0&&!pages.landing()){
        pages.order.clear();
        pages.horizon.jump(0);
        return;
    }
    // Track adjacent surviving pages. The pulled page leads the wave,
    // and a returning neighbour pushes back on the pages around it.
    RecentCard* ahead=nullptr;
    for(size_t i=0;i<pages.order.size();++i){
        auto& c=pages.order[i];
        if(c.closed)continue;
        auto next=std::find_if(pages.order.begin()+i+1,pages.order.end(),[](auto& v){return !v.closed;});
        auto front=ahead?&ahead->stack:nullptr;
        auto back=next==pages.order.end()?nullptr:&next->stack;
        float impulse=0;
        if(ahead)impulse+=ahead->dismiss.get();
        if(back)impulse+=next->dismiss.get();
        c.stack.target(pages.overview.x+impulse*.42,pan,front,back);
        ahead=&c;
    }
    int rank=0;
    bool flyingOut=false;
    for(auto& card:pages.order){
        if(card.closed){
            auto& m=card.flight;
            if(reduce||!pages.recent||(!card.preview&&!card.fabric.bitmap)||card.face.w<=0||m.advance(clock)>=1){
                m.progress=1;card.preview.Reset();card.fabric={};
            }else{
                card.tether.wave=std::fmod(card.tether.wave+float(dt)*6.f,6.2831853f);
                moving=flyingOut=true;
            }
            continue;
        }
        moving|=card.stack.advance(dt,rank++,reduce);
        moving|=card.tether.step(dt,reduce);
        tick(card.dismiss,{355,1},.00025);
        tick(card.sway,{325,.97},.02);
        card.trail.to(pan);
        tick(card.trail,{260,.84},.0003);
        double vertical=pages.overview.x*.36+card.dismiss.x+pages.panY.x/std::max(1.f,canvas.h());
        card.badge.to(vertical);card.caption.to(vertical);card.close.to(vertical);
        tick(card.badge,{490,.81});tick(card.caption,{340,.82});tick(card.close,{245,.83});
        for(auto& item:card.items){
            auto b=item.bounds;
            auto stiffness=635.-294*b.cy()-128*b.cx();
            item.x.to(pan+card.sway.x/std::max(1.f,pages.stride));
            item.y.to(vertical);
            tick(item.x,{stiffness,.81});tick(item.y,{stiffness,.81});
        }
    }
    // One shared horizon stays on the rim between contacts. Keep it
    // still at rest and spin up only while feeding or throwing a card.
    float pull=0;
    if(dragging==T::RemoveCard&&pages.canDismiss(drag.slot)){
        auto& c=pages.order[drag.slot];
        float progress=c.tether.progress(c.dismiss.get()*canvas.h());
        pull=.18f*overview::smooth(progress)+.82f*c.tether.approach;
    }
    pages.horizon.to(reduce?0.f:flyingOut?1.f:pull);
    tick(pages.horizon,{245,1},.0005);
    if(pages.horizon.unit()>0){
        pages.orbit=std::fmod(pages.orbit+float(dt)*pages.horizon.unit()*4.2f,6.2831853f);
        moving=true;
    }
    if(pages.recent&&!pages.count()&&!flyingOut)toggleOverview(false);
}
void App::navigationLayers(){
    if(pages.overview.unit()>.001f||pages.recent)drawOverview();
    if(pages.drawer.unit()>.001f||pages.menu)drawDrawer();
}
void App::drawDrawer(){
    auto t=pages.drawer.unit();
    if(pages.menu)blockBelow();
    scope=26;
    Rect full{0,0,canvas.w(),canvas.h()};
    float width=std::clamp(full.w*.31f,332.f,388.f);
    if(t<.001f)return;
    // The whole sequence is a function of one reversible spring, including
    // during a drag. The glass unfolds below the badge, then the groups fan
    // out from their shared leading edge as the viewport reaches them.
    auto phase=[&](float index){
        float delay=.055f+index*.047f;
        return overview::smooth((t-delay)/(1-delay));
    };
    float travel=1-(1-t)*(1-t);
    float height=std::min(full.h-88,688.f);
    float radius=std::lerp(18.f,32.f,t);
    auto brand=drawerButtonRect();
    Rect surface=pages.sheet={12,76,std::lerp(brand.w,width,travel),std::lerp(3.f,height,travel)};
    if(peek.key)canvas.previewGlass(surface,radius,theme,mx,my);
    else{
        canvas.box({0,71,full.w,full.h-71},0,Color::rgb(0x070812).alpha((dark?.24f:.16f)*t));
        canvas.panelGlass(surface,radius,theme,mx,my);
    }
    drawerButton();
    auto size=visible.size();
    scope=26;
    Canvas::GlassItems lit(canvas,t);
    canvas.mask(surface,radius,std::min(1.f,t*1.8f));
    hitClip=surface;
    bool tiny=height<555;
    float x=surface.x+14,y=surface.y+(tiny?9:14),w=width-28;
    auto drift=[&](float index){return -(1-phase(index))*(29+index*5);};
    Rect timer{x+drift(0),y,w-54,43};
    Str timerLabel=stopAt?L"Sleep in "+timeText(std::max(0.,stopAt-now())):L"Sleep timer";
    auto& sleep=node(A::Timer,timer,timerLabel,stopAt>0);
    canvas.box(timer,canvas.bigSur?7:22,mix(theme.low,theme.tint,sleep.color.unit()));
    state(sleep,timer,canvas.bigSur?7:22,theme.ink);
    animatedIcon(sleep,stopAt?ic::bedtime:ic::timer,{timer.x+9,y,35,43},22,theme.onTint,true);
    canvas.text(timerLabel,{timer.x+50,y,timer.w-58,43},17,theme.ink,720);
    button(A::Drawer,{x+w-44+drift(1),y,44,43},ic::close,L"Close drawer",theme.high,theme.ink,22);
    y+=tiny?52:57;
    using P=yt::Page;
    struct Link {Action action;wchar_t glyph;View title;};
    const Link links[]={
        {A::CreateList,ic::playlist_add,L"New playlist"},
        {{A::Catalog,Id(P::Trending)},ic::trending_up,L"Charts"},
        {{A::Catalog,Id(P::Releases)},ic::album,L"New releases"},
        {{A::Catalog,Id(P::Moods)},ic::routine,L"Moods"},
        {{A::Nav,Id(Page::Tuner)},ic::radio,L"Music tuner"},
        {A::Overview,ic::filter_none,L"Recent pages"}
    };
    float cw=(w-4)/3,ch=std::clamp((height-332)*.33f,63.f,94.f);
    for(int row=0;row<2;++row){
        std::array<Control*,3> controls{};
        std::array<groups::State,3> springs{};
        std::array<groups::Cell,3> cells{};
        for(int col=0;col<3;++col){
            auto& link=links[row*3+col];
            auto& n=node(link.action,{x,y+row*(ch+3),w,ch},link.title);
            controls[col]=&n;
            n.connected=true;
            springs[col]={n.hover.get(),n.press.get(),0,1,cw<106?93.f:100.f};
        }
        groups::distribute(w,ch,false,springs,cells);
        for(int col=0;col<3;++col){
            int j=row*3+col;
            auto& link=links[j];
            auto& n=*controls[col];
            float a=phase(1+j*.93f);
            Rect r{x+cells[col].start,y+row*(ch+3),cells[col].size,ch};
            auto b=r.center(r.w*(.58f+.42f*a),r.h*(.68f+.32f*a)).move(
                (x-r.x+12)*(1-a)*.46f,-(24+row*21)*(1-a));
            n.unclipped=b;n.bounds=b.intersect(hitClip);
            if(a<.55f)n.bounds={};
            if(a<=.001f)continue;
            float h=n.hover.unit(),p=n.press.unit();
            auto bg=col==0?theme.tint:col==1?theme.alt:theme.high;
            auto ink=(col==0?theme.onTint:col==1?theme.onAlt:theme.ink).alpha(a);
            auto corners=groups::grid(row,col,2,3,24,7+2*h-2*p);
            groupTile(b,corners,bg.alpha(a*(col==2?.83f:.94f)),n,ink);
            float d=std::min(ch-28,48.f)*(.58f+.42f*a);
            Rect badge=b.center(d,d).move(0,-10*a-h*2);
            canvas.form(badge,ink.alpha(.12f),j%2?shape::Form::Sunny:shape::Form::SoftSquare,
                .35f+.65f*h,-22+40*h+69*(1-a));
            canvas.rotatingIcon(link.glyph,badge,(22+h*2)*(.73f+.27f*a),ink,h*10-p*23-38*(1-a),true);
            if(a>.31f)canvas.text(link.title,{b.x,b.b()-(ch-63)*.18f-26,b.w,22},
                cw<106?12.5f:13.5f,ink.alpha(overview::smooth((a-.31f)/.69f)),635,Mid);
        }
    }
    y+=2*ch+(tiny?9:16);
    canvas.text(L"Quick actions",{x+5+drift(6),y,w,31},18,theme.ink.alpha(phase(6)),710);y+=tiny?32:38;
    const Link shortcuts[]={
        {A::Files,ic::file_open,L"Import songs or playlist"},
        {A::Directory,ic::create_new_folder,L"Add a folder"},
        {{A::Nav,Id(Page::Stats)},ic::bar_chart,L"Listening stats"},
        {{A::Nav,Id(Page::Queue)},ic::queue_music,L"Play queue"},
        {{A::Nav,Id(Page::Bookmarks)},ic::bookmark,L"Audio bookmarks"}
    };
    float bottom=surface.y+height-(tiny?56:61);
    int count=std::clamp(int((bottom-y-9)/43),4,int(std::size(shortcuts)));
    float rh=std::min(60.f,(bottom-y-9)/count);
    for(int j=0;j<count;j++){
        auto [action,icon,label]=shortcuts[j];
        auto a=phase(6.5f+j);
        Rect r{x+drift(6.5f+j),y+j*rh-19*(1-a),w,rh-3};
        auto linkMotion=motion(r,a,0,flow::Axis::None);
        bool selected=action.type==A::Nav&&dest.page==Page(action.arg);
        auto& n=node(action,r,label,selected);
        if(a<.5f)n.bounds={};
        if(a<=.001f)continue;
        auto ink=(selected?theme.onAccent:theme.ink).alpha(a);
        auto fill=mix(theme.high,theme.accent,n.color.unit()).alpha(a*(selected?1.f:.66f));
        groupCell(r,groups::ends(j,count,20,6+2*n.hover.unit()-2*n.press.unit()),fill,&n,ink);
        animatedIcon(n,icon,{r.x+10,r.y,36,r.h},21,selected?ink:theme.accent.alpha(a),selected);
        canvas.text(label,{r.x+55+5*n.hover.unit(),r.y,r.w-107,r.h},15,ink,640);
        animatedIcon(n,ic::chevron_right,{r.r()-43,r.y,35,r.h},20,ink.alpha(.7f));
    }
    auto footer=phase(13.5f);
    if(footer>.001f){
        if(footer<1)canvas.mask(surface,0,footer);
        connected({x+drift(13.5f),bottom,w,47},{
            {A::Shortcuts,ic::keyboard,L"Shortcuts",false,Tone::Soft,true},
            {{A::Nav,Id(Page::Settings)},ic::settings,L"Settings",dest.page==Page::Settings,Tone::Soft,true}
        });
        if(footer<1)canvas.unmask();
    }
    canvas.unmask();hitClip=full;
    if(!pages.menu)visible.resize(size);
}
void App::drawOverview(){
    const bool landing=pages.landing();
    const float progress=landing?pages.home.unit():0.f;
    float t=pages.overview.unit();
    float focusExit=overview::smooth(progress/.72f);
    if(pages.order.empty())return;
    if(pages.recent||t>.08f)blockBelow();
    auto saved=visible.size();scope=27;
    if(!pages.inOverview())return;
    Rect full{0,0,canvas.w(),canvas.h()};
    auto r=mainRect;
    float scaleFactor=std::min({.92f,full.w*.65f/r.w,(full.h-230)/r.h});
    Rect target=full.center(r.w*scaleFactor,r.h*scaleFactor).move(0,11);
    pages.wide=overview::spread(full.w,full.h);
    const int count=pages.count();
    if(!pages.wide)pages.arranged=0;
    auto pageSize=[&](const RecentCard& card){
        const auto& entry=card.index>=0&&card.index<int(backstack.size())?backstack[card.index]:dest;
        const float w=entry.previewWidth>0?entry.previewWidth:r.w;
        const float h=entry.previewHeight>0?entry.previewHeight:r.h;
        return Rect{0,0,w,entry.previewBottom>0?std::min(h,entry.previewBottom):h};
    };
    // The live page can finish loading while the switcher is open.
    bool resized=false;
    if(pages.wide&&pages.recent&&!pages.order.front().closed&&pages.order.front().index<0){
        const auto& live=pages.order.front();
        auto size=pageSize(live);
        resized=std::abs(live.windowH.goal-live.windowW.goal*size.h/size.w)>.5;
    }
    if(pages.wide&&count&&(resized||pages.arranged!=count||pages.arrangedW!=full.w||pages.arrangedH!=full.h)){
        std::vector<overview::WindowBox> inputs;
        inputs.reserve(count);
        for(auto& card:pages.order){
            if(card.closed)continue;
            auto size=pageSize(card);
            float x=.5f,y=.5f;
            if(pages.arranged){
                x=float(card.windowX.goal+.5*card.windowW.goal)/pages.arrangedW;
                y=float(card.windowY.goal+.5*card.windowH.goal)/pages.arrangedH;
            }
            inputs.push_back({x,y,std::max(1.f,size.w),std::max(1.f,size.h)});
        }
        auto boxes=overview::arrange(full.w,full.h,inputs);
        size_t rank=0;
        for(auto& card:pages.order){
            if(card.closed)continue;
            auto box=boxes[rank++];
            auto place=[&](Spring& axis,float value){
                if(pages.arranged)axis.to(value);
                else axis.jump(value);
            };
            place(card.windowX,box.x);place(card.windowY,box.y);
            place(card.windowW,box.w);place(card.windowH,box.h);
        }
        pages.arranged=count;pages.arrangedW=full.w;pages.arrangedH=full.h;
    }
    float stride=pages.stride=pages.wide?full.w*.36f:target.w*.91f;
    float settle=reduce?0:std::max(0.f,pages.overview.get()-1.f);

    float focusIndex=pages.offset.get();
    float pan=pages.wide?pages.panX.get()/stride:focusIndex;
    float lag=reduce?0.f:pan-pages.trail.get();
    // Each slot closes its own gap. A committed removal has already shifted
    // the logical offset, so add back only the part still visible on screen.
    float extent=0,shift=0;
    for(auto& card:pages.order){
        extent+=1-card.gap();
        if(card.follow)shift+=float(card.closed)-card.gap();
    }
    if(pages.wide)shift=0;
    focusIndex+=shift;
    if(!pages.wide)target=target.move(full.w*.06f*overview::smooth(extent-focusIndex-1),0);
    if(!pages.recent&&!landing){
        auto live=std::ranges::find_if(pages.order,[](auto& c){return !c.closed&&c.index<0;});
        if(live!=pages.order.end())focusIndex=std::lerp(float(pages.rank(int(live-pages.order.begin()))),focusIndex,overview::smooth(t));
    }
    // Use a separate, opaque backdrop at rest. The live page is painted
    // exactly once, below, and the distant layer follows a slower spring.
    // Keep the Recents header and tint out of a direct flick to Home.
    float backdrop=pages.backdrop*(1-focusExit);
    float background=overview::smooth(backdrop/pages.opaqueAt);
    auto sky=mix(theme.bg,theme.tint,.31f);
    auto floorColor=mix(theme.bg,theme.alt,.23f);
    canvas.gradient(full,0,sky.alpha(background),floorColor.alpha(background),true);
    auto hue=theme.accent;
    float drift=pages.trail.get()+shift,skyX=std::sin(drift*.67f)*full.w*.067f;
    auto light=full.center(full.w*1.26f,full.h*1.49f);
    canvas.glow(light.move(-full.w*.37f+skyX,-full.h*.41f+pages.panY.get()*.21f),hue.alpha((dark?.14f:.11f)*backdrop));
    canvas.glow(light.move(full.w*.39f+skyX*.62f,full.h*.40f+pages.panY.get()*.34f),theme.alt.alpha(.34f*backdrop));
    auto bloom=target.center(full.w*.65f,full.w*.65f);
    canvas.form(bloom.move(-full.w*.43f+skyX,-full.h*.36f+pages.panY.get()*.19f),theme.tint.alpha(.18f*backdrop),
        shape::Form::Sunny,t,-35+19*t+drift*6);
    canvas.form(bloom.move(full.w*.48f+skyX*.57f,full.h*.44f+pages.panY.get()*.31f),theme.alt.alpha(.095f*backdrop),
        shape::Form::Clover,t,34*t-8*drift);
    // Let the window chrome disappear before exposing the Recents header.
    auto header=overview::smooth((backdrop-.70f)/.30f);
    if(landing)header*=1-overview::smooth(progress/.17f);
    const float strength=pages.horizon.unit();
    const float radius=pages.holeRadius(full.w)*(.58f+.42f*strength);
    const Rect hole{full.cx()-radius,-radius,2*radius,2*radius};
    if(header>0){
        canvas.mask(full,0,header);
        bool compact=full.w<760;
        canvas.text(L"Recent pages",{28,17-(1-header)*30,full.cx()-radius-43,47},compact?21:27,theme.ink,740);
        if(pages.count()){
            if(compact)button({A::ForgetRecent,0,1},{full.r()-187,18-(1-header)*36,43,43},
                              ic::delete_,L"Clear all",theme.surface,theme.ink,21);
            else pill({A::ForgetRecent,0,1},{full.r()-278,18-(1-header)*36,134,43},
                      ic::delete_,L"Clear all",theme.surface,theme.ink);
        }
        pill(A::Overview,{full.r()-134,18-(1-header)*30,108,43},ic::check,L"Done",hue,theme.onAccent);
        canvas.unmask();
    }
    // A stable stack avoids swapping two overlapping cards at the midpoint
    // of a flick. Hit testing follows this same order from front to back.
    auto edges=paneCorners(presentedPage());
    int hero=-1;
    if(landing){
        auto slot=pages.slot(int(std::round(pages.offset.x)));
        if(slot>=0){
            int index=pages.order[slot].index;
            if(index>=0&&index<int(backstack.size())&&backstack[index].preview)hero=index;
        }
    }
    auto draw=[&](int i,float position){
        auto& card=pages.order[i];
        auto index=card.index;
        if(card.closed||index>=int(backstack.size()))return;
        card.face={};
        bool leaving=landing&&index==hero;
        float distance=focusIndex-position;
        bool opening=index<0&&!pages.recent&&!landing&&pages.selectedFace.w>0;
        if(!pages.wide&&!opening&&(distance < -4.5f||distance>2.5f))return;
        auto pose=pages.wide||opening?overview::Card{0,1,0,0,0,0}:overview::pose(distance,lag,t);
        float depth=pose.depth;
        float lift=card.dismiss.get();
        float pull=std::abs(lift);
        // Keep the touched face under the pointer. The rest of the
        // stack has independent vertical, lateral and scale responses.
        float flex=reduce||landing?0.f:std::clamp(card.stack.open.get()-pages.overview.get(),-.85f,.32f)*t;
        float slip=reduce||landing?0.f:std::clamp(card.stack.slide.get()-pan,-.72f,.72f)*t;
        float dx=pose.x*std::lerp(full.w+64,stride,t)+card.sway.get();
        float dy=pose.y+pages.panY.get()*(1-depth*.75f)-lift*full.h;
        float delay=std::clamp(pan-card.trail.get(),-.8f,.8f);
        dx+=depth*(slip*stride*.095f-delay*10+flex*36);
        dy+=12*settle-std::abs(delay)*depth*9-flex*(18+56*depth);
        Rect footprint=target;
        if(!pages.wide){
            auto size=pageSize(card);
            // Keep the title strips above all the cards in the stack.
            overview::WindowBox slot{target.x,target.y,target.w,target.h,.5f,0};
            auto box=slot.fit(size.w,size.h,r.w,r.h);
            footprint={box.x,box.y,box.w,box.h};
        }
        auto frame=mix(r,footprint,t).move(dx,dy);
        if(dest.page==Page::Home&&!landing)frame=frame.move(0,(1-t)*full.h*.43f);
        float shrink=pose.scale-.32f*std::min(0.f,lift)-.16f*settle+flex*(.021f+.056f*depth);
        frame=frame.center(frame.w*shrink,frame.h*shrink);
        if(pages.wide){
            for(auto axis:{&card.windowX,&card.windowY,&card.windowW,&card.windowH})
                tick(*axis,{355,.95},.02);
            Rect window{card.windowX.get(),card.windowY.get(),card.windowW.get(),card.windowH.get()};
            footprint=window;
            float wave=std::min(1.f,std::abs(position-focusIndex)*.17f);
            float follow=slip*stride*(.034f+.032f*wave);
            float bounce=flex*(14+12*wave);
            float k=1.f-.32f*std::min(0.f,lift)+flex*.033f;
            auto box=window.center(window.w*k,window.h*k);
            box=box.move(pages.panX.get()+follow+card.sway.get(),
                         pages.panY.get()-lift*full.h-bounce);
            if(index<0){
                // Direct manipulation drives the live surface. Its neighbours
                // approach from their own side of the window.
                frame=mix(r,box,t);
            }else{
                float appear=overview::smooth((t-.06f*wave)/(.97f-.06f*wave));
                float scaleIn=.83f+.17f*appear;
                frame=box.center(box.w*scaleIn,box.h*scaleIn).move(
                    (window.cx()-full.cx())*.48f*(1-appear),
                    (window.cy()-full.cy())*.58f*(1-appear));
            }
        }
        if(opening)frame=mix(r,pages.selectedFace,std::min(1.f,t/std::max(.001f,pages.selectedLift)));
        if(leaving){
            if(pages.launchCard.w<=0)pages.launchCard=frame;
            return;
        }
        // Keep the actual visible face and perspective through release.
        // Each neighbour peels towards its own edge with a small delay.
        float opacity=(index<0?1:overview::smooth(t))*(1-overview::smooth(-distance-3.5f));
        if(pages.wide)opacity=index<0?1.f:overview::smooth((t-.12f)/.81f);
        if(opening)opacity=1;
        if(landing){
            float peelDelay=.038f*std::min(3.f,std::abs(distance));
            float remove=overview::smooth((progress-peelDelay)/.76f);
            float end=frame.cx()<full.cx()?-frame.w*.16f:full.r()+frame.w*.16f;
            float k=1-.76f*remove;
            float travel=(end-frame.cx())*remove;
            frame=frame.center(frame.w*k,frame.h*k).move(travel,-42*std::sin(remove*3.14159265f));
            opacity*=1-overview::smooth((remove-.76f)/.24f);
        }
        if(opacity<=0||frame.r()<-30||frame.x>full.w+30||(frame.b()<0&&card.tether.strength()==0))return;
        const auto& page=index>=0?backstack[index]:landing&&!backstack.empty()?backstack.back():dest;
        auto [icon,titleText]=captionFor(page);
        auto preview=page.preview.Get();
        auto& n=node({A::ChooseRecent,Id(i)},frame,L"Open "+Str(titleText),index<0);
        n.artwork=frame;
        followPointer(n,frame);
        auto face=opening?frame:frame.inset(t*(4*n.press.unit()-2*n.hover.unit()));
        bool touchingRim=card.tether.strength()>0||
            (!reduce&&lift>0&&face.y<hole.b()+20);
        card.face=face;
        if(touchingRim){
            // The capture tracks the finger. Only its projected lower edge
            // lags, so the held strip elongates instead of stopping the drag.
            auto& hand=card.tether;
            float top=std::max(face.y,hole.cy()+2);
            float extension=hand.trailingDistance(lift*full.h);
            card.face.h=std::max(2.f,face.b()-top+extension);
            card.face.y=top;
            if(drag.active&&drag.type==Drag::Type::RemoveCard&&drag.slot==i){
                hand.grip=std::clamp((drag.lastY-top)/card.face.h,.045f,.99f);
                // As the finger crosses the rim the remaining sheet can
                // still narrow and follow it through the top of the client.
                float finish=overview::smooth((hole.b()-drag.lastY)/radius);
                card.face.w*=1-.61f*finish;
                card.face.x=std::lerp(face.cx(),hole.cx(),finish)-card.face.w*.5f;
            }
        }
        // Only the live card transitions to and from the full-size page.
        auto cardProgress=index<0?pages.overview.unit():1.f;
        auto cardScale=std::min(face.w/r.w,face.h/r.h);
        auto corners=[&](float outset=0.f){
            auto result=overview::cardCorners(edges,cardProgress,cardScale,outset);
            if(pages.wide||canvas.bigSur){
                float round=(canvas.bigSur?std::clamp(face.h*.029f,5.f,10.f):
                             std::clamp(face.h*.036f,5.f,12.f))+outset;
                for(auto pair:{&result.top,&result.bottom}){
                    pair->leading=std::lerp(pair->leading,round,cardProgress);
                    pair->trailing=std::lerp(pair->trailing,round,cardProgress);
                }
            }
            return result;
        };
        // Reserve the resting footprint once. Reversing a drag then uses
        // the same bitmap even as the stretched surface grows back.
        Rect visiblePage{face.x,card.face.y,face.w,std::max(2.f,face.b()-card.face.y)};
        bool capture=touchingRim&&pages.recent&&canvas.beginPreviewPane(card.fabric,visiblePage,footprint.inset(-6));
        if(!capture){
            card.fabric={};
            if(!season::festive()){
                auto shadow=Color::rgb(0x050716).alpha(opacity*t);
                canvas.glow({face.x-face.w*.12f,face.b()-75,face.w*1.24f,155},shadow.alpha(.21f));
                for(int k=9;k>0;--k)canvas.box(face.inset(-k*.94f).move(0,1.15f*k),corners(k*.94f),
                    shadow.alpha(.024f-.0022f*k));
            }
            canvas.mask(face,corners(),opacity);
        }
        canvas.box(face,0,theme.surface);
        // Preserve the continuous hover strength on pointer-down. Resetting
        // the overscan here would shift the content at the drag threshold.
        float pointer=reduce||pages.wide||opening?0:t*n.hover.unit();
        float overscan=reduce?0:pose.zoom+.012f*pointer;
        float marginX=face.w*overscan*.5f,marginY=face.h*overscan*.5f;
        auto content=face.center(face.w+2*marginX,face.h+2*marginY).move(
            marginX*std::clamp(pose.drift-.65f*pointer*n.tiltX.get(),-1.f,1.f),
            marginY*std::clamp(.56f*depth-.69f*pointer*n.tiltY.get(),-1.f,1.f));
        const double vertical=pages.overview.x*.36+card.dismiss.x+pages.panY.x/std::max(1.f,canvas.h());
        if(index<0||preview){
            // The mask reveals only the occupied area. Paint the full source
            // at uniform scale so the live page stays undistorted as it opens.
            float aspect=r.w/std::max(r.h,1.f);
            if(index>=0){
                auto size=preview->GetSize();
                aspect=size.width/size.height;
            }
            content.w=std::max(content.w,content.h*aspect);
            content.h=content.w/aspect;
            // The immediately preceding page still has a full-resolution
            // backing surface. Avoid a second resize when that page is visible.
            bool previous=false;
            if(!landing&&index>=0&&previewReady&&canvas.hasPrevious()&&index+1==int(backstack.size())){
                const auto size=preview->GetSize();
                previous=std::abs(size.width/size.height-content.w/content.h)<.003f;
            }
            auto paint=[&](Rect area){
                if(index<0)canvas.drawPage(area,landing);
                else if(previous)canvas.drawPage(area,true);
                else canvas.drawPreview(area,preview);
            };
            paint(content);
            // Reuse one texture. Only composite the individual moving
            // tiles while their springs are displaced from the card.
            if(!reduce&&!landing&&(pages.wide||std::abs(distance)<2.4f)){
                float sx=content.w,sy=content.h;
                if(index>=0){
                    auto size=preview->GetSize();
                    float ratio=std::min(size.width/sx,size.height/sy);
                    sx=size.width/ratio;sy=size.height/ratio;
                }
                // Clear all old footprints before moving the tiles, so
                // adjacent rows can slide past their original bounds.
                for(bool repaint:{false,true})for(auto& item:card.items){
                    auto b=item.bounds;
                    float x=float(item.x.x-pan-card.sway.x/stride)*25;
                    float y=float(vertical-item.y.x)*43;
                    float weight=t*(pages.wide?.45f:1.f);
                    x=std::clamp(x,-14.f,14.f)*weight;
                    y=std::clamp(y,-10.f,10.f)*weight;
                    if(std::abs(x)+std::abs(y)<.22f)continue;
                    Rect tile{content.x+b.x*sx,content.y+b.y*sy,b.w*sx,b.h*sy};
                    if(!repaint){canvas.box(tile,0,theme.surface);continue;}
                    auto clip=tile.move(x,y).intersect(face);
                    if(clip.w<=0||clip.h<=0)continue;
                    canvas.clip(clip);
                    paint(content.move(x,y));
                    canvas.unclip();
                }
            }
        }else{
            Rect mark=face.center(85,85);
            if(canvas.bigSur)canvas.box(mark,12,theme.tint);
            else canvas.form(mark,theme.tint,shape::Form::Cookie,1,-20+20*t);
            canvas.icon(icon,mark,38,theme.onTint,true);
        }
        canvas.box(face,0,Color::rgb(0x050614).alpha(.085f*depth*t));
        if(capture){
            canvas.endPage();
            return;
        }
        canvas.unmask();
        const bool highlight=keyboard&&(focus==n.key||
            (pages.wide&&!focus&&i==pages.slot(int(std::round(pages.offset.goal)))));
        if(season::festive()){
            if(highlight)canvas.box(face,corners(),hue.alpha(.22f));
        }else{
            if(!canvas.bigSur)canvas.box(face,corners(),theme.surface.alpha(.34f*t*opacity),1);
            if(highlight)canvas.box(face.inset(-3),corners(3),hue,3);
        }
        if(header>0&&pages.wide){
            if(face.w<52||face.h<40)return;
            Rect closeBox{face.r()-35,face.y+4,31,31};
            auto& closeNode=node({A::ForgetRecent,Id(i)},closeBox,L"Close "+Str(titleText));
            const float show=std::max({n.hover.unit(),closeNode.hover.unit(),(highlight||(keyboard&&focus==closeNode.key))?1.f:0.f});
            if(show>.001f){
                const auto ink=Color::rgb(0xffffff);
                const auto shadeColor=Color::rgb(0x10131b);
                canvas.mask(face,0,show*header*opacity*(1-overview::smooth(pull*4)));
                if(face.h>104){
                    auto label=face.center(std::min(face.w-20,40.f+8.f*float(titleText.size())),32);
                    label.y=face.b()-label.h-9;
                    canvas.box(label,canvas.bigSur?7:16,shadeColor.alpha(.82f));
                    canvas.text(titleText,label.inset(5),14,ink,620,Mid);
                }
                canvas.box(closeBox,canvas.bigSur?7:16,shadeColor.alpha(.78f+.2f*closeNode.hover.unit()));
                animatedIcon(closeNode,ic::close,closeBox,16,ink);
                canvas.unmask();
            }
        }else if(header>0){
            Rect anchor{face.x+8-11*lag,face.y-48,face.w-17,40};
            auto springY=[&](Spring& part){return std::clamp(float(vertical-part.x)*56,-10.f,10.f);};
            // Clip the label to the exposed strip of the card behind.
            float width=anchor.w;
            if(distance<-.5f&&position>.5f){
                auto front=overview::pose(distance+1,lag,t);
                width=std::clamp((front.x-pose.x)*stride+(pose.scale-front.scale)*face.w*.5f-19,0.f,width);
            }
            if(width>30){
                float fade=card.tether.contact>0&&lift>0?
                    overview::smooth(lift*full.h/std::max(12.f,card.tether.contact*.8f)):overview::smooth(pull*4);
                canvas.mask(full,0,header*(1-depth*.4f)*opacity*(1-fade));
                Rect stamp{anchor.x-6*delay,anchor.y+springY(card.badge),37,37};
                if(canvas.bigSur)canvas.box(stamp,8,theme.accent);
                else canvas.form(stamp,theme.accent,i%2?shape::Form::SoftSquare:shape::Form::Cookie,
                                 1,-12+distance*23);
                canvas.icon(icon,stamp,20,theme.onAccent,true);
                bool showClose=width>=anchor.w-2;
                float inset=46.f;
                float labelWidth=width-inset-(showClose?49.f:0.f);
                if(labelWidth>28)canvas.text(titleText,{anchor.x+inset,anchor.y+springY(card.caption),labelWidth,37},18,theme.ink,680);
                Rect closeBox{anchor.r()-37,anchor.y+springY(card.close),37,37};
                if(showClose)button({A::ForgetRecent,Id(i)},closeBox,ic::close,
                                    L"Close "+Str(titleText),theme.surface,theme.sub,19);
                canvas.unmask();
            }
        }
    };
    int above=-1;
    float topPosition=0;
    for(int i=int(pages.order.size())-1;i>=0;--i){
        extent-=1-pages.order[i].gap();
        if(!pages.order[i].closed&&((!pages.recent&&pages.order[i].index<0)||
           (pages.wide&&drag.type==Drag::Type::RemoveCard&&drag.slot==i))){
            above=i;topPosition=extent;
        }else draw(i,extent);
    }
    if(above>=0)draw(above,topPosition);
    // Screen readers and pointer gestures must agree about the exposed
    // strip. The centre of the *full* rectangle may belong to a newer card.
    float edge=full.r();
    for(auto it=visible.rbegin();it!=visible.rend();++it){
        auto& n=**it;
        if(n.action.type!=A::ChooseRecent)continue;
        if(pages.wide){
            n.bounds=n.bounds.intersect(full);
            continue;
        }
        n.bounds.w=std::min(n.bounds.w,edge-n.bounds.x);
        edge=std::min(edge,n.bounds.x);
    }
    // Borrow the previous-page texture slot for a single shader pass.
    // The live navigation surfaces must survive every throw in a batch.
    auto drawFlight=[&](Rect source,const IslandLanding& m,ID2D1Bitmap1* bitmap,const RecentCard* card){
        auto sink=card?hole:island.shell;
        Canvas::Pane history;
        if(bitmap){
            history.bitmap=bitmap;
            auto size=bitmap->GetSize();
            history.source={0,0,size.width,size.height};
            if(source.w>0&&source.h>0){
                float factor=std::min(size.width/source.w,size.height/source.h);
                history.source.w=source.w*factor;
                history.source.h=source.h*factor;
            }
            if(card&&card->fabric.bitmap){
                history.source.w=card->fabric.source.w;
                history.source.h=card->fabric.source.h;
            }
            canvas.turnPage();canvas.swapPage(history);canvas.turnPage();
        }
        Canvas::PageFlight flightData{source,sink,theme.bg,m.progress,m.head,m.tail,m.weight};
        if(card){
            flightData.tear=1;
            flightData.tension=card->tether.strength();
            flightData.grip=card->tether.grip;
            flightData.wave=card->tether.wave;
            flightData.pressure=card->tether.pressure;
        }
        if(!canvas.drawFlight(flightData)){
            auto box=mix(source,sink,overview::smooth(m.tail));
            canvas.mask(box,std::min(28.f,box.h*.5f),1-overview::smooth(m.tail));
            canvas.drawPage(box,true);canvas.unmask();
        }
        if(bitmap){canvas.turnPage();canvas.swapPage(history);canvas.turnPage();}
    };
    if(landing&&pages.launchCard.w>0)
        drawFlight(pages.launchCard,pages.landingMotion,hero>=0?backstack[hero].preview.Get():nullptr,nullptr);
    if(pages.recent){
        for(auto& card:pages.order){
            if(card.closed||card.preview||card.face.w<=0)continue;
            if(card.index<0){
                canvas.turnPage();card.preview=canvas.previewPage();canvas.turnPage();
            }else if(card.index<int(backstack.size())&&!backstack[card.index].preview){
                // Startup or an invalidated preview can leave just a page
                // glyph. Give it the same dismissal path as a thumbnail.
                Canvas::Pane glyph;
                Rect area{0,0,320,320*card.face.h/card.face.w};
                if(canvas.beginPreviewPane(glyph,area,area)){
                    auto mark=area.center(85*320/card.face.w,85*320/card.face.w);
                    canvas.box(area,0,theme.surface);
                    canvas.form(mark,theme.tint,shape::Form::Cookie,1,0);
                    canvas.icon(captionFor(backstack[card.index]).icon,mark,38*320/card.face.w,theme.onTint,true);
                    canvas.endPage();
                    card.preview=std::move(glyph.bitmap);
                }
            }
        }
        for(int i=int(pages.order.size())-1;i>=0;--i){
            auto& card=pages.order[i];
            auto bitmap=card.fabric.bitmap?card.fabric.bitmap.Get():card.preview.Get();
            if(!bitmap||card.face.w<=0||(!card.closed&&!card.fabric.bitmap)||card.flight.progress>=1)continue;
            auto m=card.shape();
            drawFlight(card.face,m,bitmap,&card);
        }
    }
    if(header>.001f&&!landing){
        // One pass over the flight tails, cropped by the top client edge.
        Canvas::PageFlight rim{{},hole,hue,header,0,0,strength};
        rim.horizon=true;
        rim.wave=pages.orbit;
        if(!canvas.drawFlight(rim)){
            canvas.glow(hole.inset(-radius*.55f),hue.alpha(.42f*header));
            canvas.box(hole,radius,Color::rgb(0x020105).alpha(header));
            canvas.box(hole,radius,Color::rgb(0xffdab4).alpha(header),1.5f);
        }
    }
    if(!pages.recent)visible.resize(saved);
}
}
