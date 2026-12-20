#include "ui/app.h"
#include "overview.h"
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
    case Page::Remix:return {ic::graphic_eq,L"Remix"};
    case Page::Equalizer:return {ic::equalizer,L"Equalizer"};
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
    if(!a.music||!b.music)return !a.music&&!b.music;
    auto& x=a.music->query;auto& y=b.music->query;
    return x.page==y.page&&x.source.id==y.source.id&&x.text==y.text&&x.source.params==y.source.params;
}
}
void App::arriveHome(){
    if(dest.page!=Page::Home||modal||shade.active||expanded||pages.active()||searchFocus)return;
    arrival.jump(reduce?1:0);arrival.to(1);
    request();
}
void App::homeIndicator(){
    float w=canvas.w(),h=canvas.h();
    pages.grip={w*.5f-57,h-16,114,16};
    auto& n=node(A::Overview,pages.grip,L"Recent pages",pages.recent);
    n.hideTooltip=true;
    float over=n.hover.unit(),p=n.press.unit();
    float wide=94+6*over,depth=std::min(w<740?10.f:13.f,11+2*over);
    Rect lip{(w-wide)*.5f,h-depth,wide,depth+1};
    canvas.maskEdge(lip,true);
    canvas.box(lip,0,Color::rgb(0x000000));
    float line=42+6*over-4*p;
    canvas.box({(w-line)*.5f,h-depth*.5f-1.5f,line,3},2,
        Color::rgb(0xffffff).alpha(keyboard&&focus==n.key?1.f:.68f+.28f*over));
    canvas.unmask();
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
void App::recentOrder(){
    pages.order.clear();
    pages.order.push_back({-1});
    for(int i=int(backstack.size())-1;i>=0;--i){
        auto& entry=backstack[i];
        if(std::ranges::none_of(pages.order,[&](auto& c){return samePage(entry,c.index<0?dest:backstack[c.index]);}))
            pages.order.push_back({i});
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
        go(Page::Home);return;
    }
    if(backstack.size()>=20){
        std::erase_if(pages.order,[](auto& c){return c.index==0;});
        for(auto& card:pages.order)if(card.index>0)--card.index;
    }
    go(Page::Home);
    nav.jump(1);arrival.jump(1);pageEntry=1;
    if(!canvas.hasPrevious()){pages.overview.jump(0);return;}
    pages.overview.jump(from);pages.home.jump(0);pages.home.to(1);
    pages.home.v=std::clamp(speed/canvas.h(),.5,3.6);
    pressed=focus=hot=0;
    request();
}
void App::stepRecent(int delta){
    if(!pages.recent||pages.order.empty())return;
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
void App::forgetRecent(int i,double speed){
    if(!pages.recent||!pages.canDismiss(i))return;
    auto& card=pages.order[i];
    int k=card.index;
    if(k>=int(backstack.size()))return;
    int selected=int(std::round(pages.offset.goal));
    int next=overview::remainingFocus(selected,pages.rank(i),pages.count());
    card.follow=next<selected;
    if(card.follow){--pages.offset.x;--pages.trail.x;}
    pages.snapAt=0;pages.offset.to(next);

    // Commit before another input can arrive. Only the visual slot survives
    // release, so neither a second flick nor closing Recents can undo it.
    auto closed=std::move(backstack[k]);
    card.closed=true;card.dismiss.to(1);
    if(card.dismiss.x<1){
        auto [icon,titleText]=captionFor(closed);
        card.icon=icon;card.title=titleText;card.preview=std::move(closed.preview);
        card.dismiss.v=std::clamp(speed,0.,12.);
    }
    // k is the most recent occurrence. Remove older duplicates as well.
    for(int j=k;j>=0;--j)if(j==k||samePage(backstack[j],closed)){
        backstack.erase(backstack.begin()+j);
        for(auto& other:pages.order)if(!other.closed&&other.index>j)--other.index;
    }
    previewReady=false;
    request();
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
    float radius=34+6*sine;
    auto pane=[&](bool next,float dx){
        Rect box=r.inset(18*sine).move(dx,6*sine);
        canvas.mask(box,radius);
        if(next&&recent&&!source)canvas.box(box,radius,theme.surface);
        else if(next&&recent)canvas.drawPreview(box,source);
        else canvas.drawPage(box,held?next:!next);
        canvas.unmask();
    };
    canvas.box(r,33,theme.high);
    pane(false,pages.sign*u*(r.w+gap));
    pane(true,-pages.sign*(1-u)*(r.w+gap));
}
void App::navigationMotion(){
    if(loaded&&(opening.unit()>.43f||reduce))tick(arrival,{123,.74},.001);
    using T=Drag::Type;
    auto dragging=drag.active?drag.type:T::None;
    if(dragging!=T::Drawer)tick(pages.drawer,pages.menu?Token{148,.82}:Token{237,.91},.00025);
    if(pages.landing()){
        if(!tick(pages.home,{137,1.},.001)||!canvas.hasPrevious()){
            pages.overview.jump(0);pages.home.jump(1);
        }
    }else if(dragging!=T::Overview)tick(pages.overview,{255,.9},.001);
    if(pages.recent&&pages.snapAt){
        if(clock>=pages.snapAt)stepRecent(0);
        else moving=true;
    }
    if(dragging!=T::PanCards){
        tick(pages.offset,{275,.91},.0004);
        pages.panY.to(0);
    }
    pages.trail.to(pages.offset.x);
    tick(pages.trail,{220,.91},.0005);
    tick(pages.panY,{280,.91},.02);
    if(dragging!=T::Quick&&!tick(pages.quick,{320,.93},.0007)&&pages.swapping){
        pages.swapping=false;pages.quick.jump(1);
    }
    for(auto& card:pages.order){
        if(!card.dismiss.active())continue;
        tick(card.dismiss,spatial,.002);
        if(card.closed&&card.dismiss.x>=1){
            card.dismiss.jump(1);card.preview.Reset();card.title.clear();
        }
    }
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
    // during a drag. The glass unfolds from the badge, then the groups fan
    // out from their shared leading edge as the viewport reaches them.
    auto phase=[&](float index){
        float delay=.055f+index*.047f;
        return overview::smooth((t-delay)/(1-delay));
    };
    float travel=1-(1-t)*(1-t);
    float height=full.h-88;
    float radius=std::lerp(18.f,32.f,t);
    auto brand=brandRect();
    Rect surface=pages.sheet={12,76,std::lerp(brand.w,width,travel),std::lerp(3.f,height,travel)};
    canvas.box({0,71,full.w,full.h-71},0,Color::rgb(0x070812).alpha((dark?.24f:.16f)*t));
    canvas.panelGlass(surface,radius,theme,mx,my,1,brand,42*t);
    drawBrand();
    auto size=visible.size();
    scope=26;
    canvas.mask(surface,radius,std::min(1.f,t*1.8f));
    hitClip=surface;
    bool tiny=height<555;
    float x=surface.x+14,y=surface.y+(tiny?9:14),w=width-28;
    auto drift=[&](float index){return -(1-phase(index))*(29+index*5);};
    Rect bHome{x+drift(0),y,w-54,43};
    auto& home=node(A::GoHome,bHome,L"Go to Home",dest.page==Page::Home);
    canvas.box(bHome,22,mix(theme.low,theme.tint,home.color.unit()));
    state(home,bHome,22,theme.ink);
    canvas.icon(ic::home,{bHome.x+9,y,35,43},22,theme.onTint,true);
    canvas.text(L"Home",bHome.move(50,0),18,theme.ink,720);
    button(A::Drawer,{x+w-44+drift(1),y,44,43},ic::close,L"Close drawer",theme.high,theme.ink,22);
    y+=tiny?52:57;
    using P=yt::Page;
    struct Link {Action action;wchar_t glyph;View title;};
    const Link links[]={
        {{A::Nav,Id(Page::Music)},ic::travel_explore,L"Explore"},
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
            float round=std::min(ch*.5f,12+10*h-5*p+24*(1-a));
            canvas.box(b,round,bg.alpha(a*(col==2?.83f:.94f)));state(n,b,round,ink);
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
    canvas.text(L"Your music",{x+5+drift(6),y,w,31},18,theme.ink.alpha(phase(6)),710);y+=tiny?32:38;
    const Link libraryLinks[]={
        {{A::Nav,Id(Page::Library)},ic::library_music,L"Library"},
        {{A::Nav,Id(Page::Queue)},ic::queue_music,L"Play queue"},
        {{A::Nav,Id(Page::Bookmarks)},ic::bookmark,L"Audio bookmarks"},
        {{A::Nav,Id(Page::Stats)},ic::bar_chart,L"Listening stats"},
        {{A::Nav,Id(Page::Playlists)},ic::playlist_play,L"Playlists"},
        {{A::Nav,Id(Page::History)},ic::history,L"History"},
        {{A::Nav,Id(Page::Liked)},ic::favorite,L"Liked songs"}
    };
    float bottom=surface.y+height-(tiny?56:61);
    int count=std::clamp(int((bottom-y-9)/43),4,7);
    float rh=std::min(60.f,(bottom-y-9)/count);
    for(int j=0;j<count;j++){
        auto [action,icon,label]=libraryLinks[j];
        auto a=phase(6.5f+j);
        Rect r{x+drift(6.5f+j),y+j*rh-19*(1-a),w,rh-3};
        auto linkMotion=motion(r,a,0,flow::Axis::None);
        bool selected=dest.page==Page(action.arg);
        auto& n=node(action,r,label,selected);
        if(a<.5f)n.bounds={};
        if(a<=.001f)continue;
        auto ink=(selected?theme.onAccent:theme.ink).alpha(a);
        float rad=(j==0||j==count-1?19.f:8.f)+n.hover.unit()*6-4*n.press.unit()+11*(1-a);
        canvas.box(r,rad,mix(theme.high,theme.accent,n.color.unit()).alpha(a*(selected?1.f:.66f)));
        state(n,r,rad,ink);
        canvas.rotatingIcon(icon,{r.x+10,r.y,36,r.h},21,selected?ink:theme.accent.alpha(a),-14*n.press.unit()-25*(1-a),selected);
        canvas.text(label,{r.x+55+5*n.hover.unit(),r.y,r.w-107,r.h},15,ink,640);
        canvas.icon(ic::chevron_right,{r.r()-43+3*n.hover.unit(),r.y,35,r.h},20,ink.alpha(.7f));
    }
    auto footer=phase(13.5f);
    if(footer>.001f){
        if(footer<1)canvas.mask(surface,0,footer);
        connected({x+drift(13.5f),bottom,w,47},{
            {{A::Nav,Id(Page::Equalizer)},ic::equalizer,L"Equalizer",dest.page==Page::Equalizer,Tone::Soft,true},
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
    float t=pages.overview.unit()*(1-overview::smooth(progress));
    if(pages.recent||t>.08f)blockBelow();
    auto saved=visible.size();scope=27;
    if(!pages.inOverview())return;
    Rect full{0,0,canvas.w(),canvas.h()};
    auto r=mainRect;
    float scaleFactor=std::min({.92f,full.w*.69f/r.w,(full.h-230)/r.h});
    Rect target=full.center(r.w*scaleFactor,r.h*scaleFactor).move(0,11);
    int count=pages.count();
    float stride=pages.stride=target.w*.91f+13;
    float focusIndex=pages.offset.get(),lag=reduce?0.f:focusIndex-pages.trail.get();
    // Each slot closes its own gap. A committed removal has already shifted
    // the logical offset, so add back only the part still visible on screen.
    float extent=0,shift=0;
    for(auto& card:pages.order){
        extent+=1-card.gap();
        if(card.follow)shift+=float(card.closed)-card.gap();
    }
    focusIndex+=shift;
    if(!pages.recent){
        auto live=std::ranges::find(pages.order,-1,&RecentCard::index);
        if(live!=pages.order.end())focusIndex=std::lerp(float(pages.rank(int(live-pages.order.begin()))),focusIndex,overview::smooth(t));
    }
    // Use a separate, opaque backdrop at rest. The live page is painted
    // exactly once, below, and the distant layer follows a slower spring.
    float background=overview::smooth(t/pages.opaqueAt);
    auto sky=mix(theme.bg,theme.tint,.31f);
    auto floorColor=mix(theme.bg,theme.alt,.23f);
    canvas.gradient(full,0,sky.alpha(background),floorColor.alpha(background),true);
    auto hue=theme.accent;
    float drift=pages.trail.get()+shift,skyX=std::sin(drift*.67f)*full.w*.067f;
    auto light=full.center(full.w*1.26f,full.h*1.49f);
    canvas.glow(light.move(-full.w*.37f+skyX,-full.h*.41f+pages.panY.get()*.21f),hue.alpha((dark?.14f:.11f)*t));
    canvas.glow(light.move(full.w*.39f+skyX*.62f,full.h*.40f+pages.panY.get()*.34f),theme.alt.alpha(.34f*t));
    auto bloom=target.center(full.w*.65f,full.w*.65f);
    canvas.form(bloom.move(-full.w*.43f+skyX,-full.h*.36f+pages.panY.get()*.19f),theme.tint.alpha(.18f*t),
        shape::Form::Sunny,t,-35+19*t+drift*6);
    canvas.form(bloom.move(full.w*.48f+skyX*.57f,full.h*.44f+pages.panY.get()*.31f),theme.alt.alpha(.095f*t),
        shape::Form::Clover,t,34*t-8*drift);
    auto header=overview::smooth((t-.43f)/.57f);
    if(header>0){
        canvas.mask(full,0,header);
        canvas.text(L"Recent pages",{28,17-(1-header)*30,full.w-202,47},27,theme.ink,740);
        pill(A::Overview,{full.r()-134,18-(1-header)*30,108,43},ic::check,L"Done",hue,theme.onAccent);
        canvas.unmask();
    }
    // A stable stack avoids swapping two overlapping cards at the midpoint
    // of a flick. Hit testing follows this same order from front to back.
    auto draw=[&](int i,float position){
        auto& card=pages.order[i];
        auto index=card.index;
        float lift=card.dismiss.unit();
        if(lift>=1||(!card.closed&&index>=int(backstack.size())))return;
        bool leaving=landing&&index<0;
        float distance=focusIndex-position;
        auto pose=overview::pose(distance,lag,t);
        float depth=pose.depth;
        float dx=pose.x*std::lerp(full.w+64,stride,t);
        float dy=pose.y+pages.panY.get()*(1-depth*.75f)-lift*full.h*1.13f;
        auto frame=mix(r,target,leaving?pages.overview.unit():t).move(dx,dy);
        if(leaving){
            float size=1-.77f*progress;
            frame=frame.center(frame.w*size,frame.h*size).move(0,-r.h*.51f*progress);
        }
        float shrink=pose.scale-.11f*lift;
        frame=frame.center(frame.w*shrink,frame.h*shrink);
        if(frame.r()<-30||frame.x>full.w+30||frame.b()<0)return;
        float opacity=(index<0?1:overview::smooth(t))*(1-overview::smooth((lift-.45f)/.55f));
        if(leaving)opacity*=1-overview::smooth((progress-.05f)/.82f);
        if(opacity<=0)return;
        PageLabel label{card.icon,card.title};
        auto preview=card.preview.Get();
        if(!card.closed){
            const auto& page=index>=0?backstack[index]:leaving&&!backstack.empty()?backstack.back():dest;
            label=captionFor(page);preview=page.preview.Get();
        }
        auto [icon,titleText]=label;
        auto before=visible.size();
        auto& n=node({A::ChooseRecent,Id(i)},frame,L"Open "+Str(titleText),index<0);
        n.artwork=frame;
        followPointer(n,frame);
        auto face=frame.inset(t*(4*n.press.unit()-2*n.hover.unit()));
        float radius=std::min(std::lerp(34.f,29.f,t),face.h*.15f);
        auto shadow=Color::rgb(0x050716).alpha(opacity*t);
        canvas.glow({face.x-face.w*.12f,face.b()-75,face.w*1.24f,155},shadow.alpha(.21f));
        for(int k=9;k>0;--k)canvas.box(face.inset(-k*.94f).move(0,1.15f*k),radius+k,
            shadow.alpha(.024f-.0022f*k));
        canvas.mask(face,radius,opacity);
        canvas.box(face,0,theme.surface);
        // Preserve the continuous hover strength on pointer-down. Resetting
        // the overscan here would shift the content at the drag threshold.
        float pointer=reduce?0:t*n.hover.unit();
        float overscan=reduce?0:pose.zoom+.012f*pointer;
        float marginX=face.w*overscan*.5f,marginY=face.h*overscan*.5f;
        auto content=face.center(face.w+2*marginX,face.h+2*marginY).move(
            marginX*std::clamp(pose.drift-.65f*pointer*n.tiltX.get(),-1.f,1.f),
            marginY*std::clamp(.56f*depth-.69f*pointer*n.tiltY.get(),-1.f,1.f));
        if(index<0)canvas.drawPage(content,leaving);
        else if(preview)canvas.drawPreview(content,preview);
        else{
            Rect mark=face.center(85,85);
            canvas.form(mark,theme.tint,shape::Form::Cookie,1,-20+20*t);
            canvas.icon(icon,mark,38,theme.onTint,true);
        }
        canvas.box(face,0,Color::rgb(0x050614).alpha(.18f*depth*t));
        canvas.unmask();
        canvas.box(face,radius,theme.surface.alpha(.34f*t*opacity),1);
        if(keyboard&&focus==n.key)canvas.box(face.inset(-3),radius+3,hue,3);
        if(header>0){
            auto anchor=Rect{face.x+8-11*lag,face.y-48,face.w-17,40};
            canvas.mask(full,0,header*(1-depth*.4f)*opacity);
            Rect stamp{anchor.x,anchor.y,37,37};
            canvas.form(stamp,theme.accent,i%2?shape::Form::SoftSquare:shape::Form::Cookie,1,-12+distance*23);
            canvas.icon(icon,stamp,20,theme.onAccent,true);
            canvas.text(titleText,{anchor.x+46,anchor.y,anchor.w-98,37},18,theme.ink,680);
            if(index>=0)button({A::ForgetRecent,Id(i)},{anchor.r()-37,anchor.y,37,37},ic::close,
                               L"Close "+Str(titleText),theme.surface,theme.sub,19);
            canvas.unmask();
        }
        if(card.closed)visible.resize(before);
    };
    int closest=std::clamp(int(std::round(pages.offset.x)),0,count-1);
    for(int i=int(pages.order.size())-1;i>=0;--i){
        extent-=1-pages.order[i].gap();
        draw(i,extent);
    }
    if(header>0){
        canvas.mask(full,0,header);
        auto strip=full.center(std::min(334.f,full.w-90),54).move(0,full.h*.5f-49+(1-header)*37);
        if(count>1){
            connected(strip,{
                {{A::RecentStep,0,1},ic::chevron_left,L"Older page",false,Tone::Surface,false,1,closest==count-1},
                {{A::ChooseRecent,Id(pages.slot(closest)),1},ic::open_in_full,L"Open page",false,Tone::Filled,true,2.8f},
                {{A::RecentStep,0,-1},ic::chevron_right,L"Newer page",false,Tone::Surface,false,1,closest==0}
            });
            for(int i=0;i<count;i++){
                float d=std::clamp(1-std::abs(pages.offset.get()-i),0.f,1.f);
                float cx=full.cx()+((count-1)*.5f-i)*13;
                canvas.box({cx-2.4f-d*2,strip.y-19,4.8f+d*4,5},3,mix(theme.muted,hue,d));
            }
        }else{
            connected(strip,{
                {{A::Nav,Id(Page::Library)},ic::library_music,L"Library",false,Tone::Surface,true},
                {{A::Nav,Id(Page::Music)},ic::explore,L"Explore",false,Tone::Surface,true},
                {{A::Nav,Id(Page::Equalizer)},ic::equalizer,L"Equalizer",false,Tone::Surface,true}
            });
        }
        canvas.unmask();
    }
    if(!pages.recent)visible.resize(saved);
}
}
