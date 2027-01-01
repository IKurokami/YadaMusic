#include "ui/app.h"
#include "ui/plugin_tree.h"
#include "plugins/views.h"
#if YADA_NEW_YEAR
#include "ui/new_year.h"
#endif

namespace pm {
namespace {
bool pluginSymbol(Canvas& canvas,wchar_t glyph,Rect face,float size,Color ink){
    const float x=face.cx(),y=face.cy(),s=size/20.f;
    if(glyph==plugins::views::scrobbleSymbol){
        // The journal's progress ring and three level marks at sidebar scale.
        canvas.arc(x,y,8.55f*s,-1.57f,4.83f,1.65f*s,ink);
        for(float a:{3.65f,4.16f})canvas.circle(x+8.55f*s*std::cos(a),y+8.55f*s*std::sin(a),s,ink);
        for(int i=-1;i<=1;++i){
            float h=(i?4.5f:9.f)*s;
            canvas.box({x+(3*i-1)*s,y-h/2,2*s,h},s,ink);
        }
        return true;
    }
    if(glyph==plugins::views::waveSymbol){
        // A continuous waveform, distinct from the Remix vertical sliders.
        canvas.quadratic({x-9*s,y},{x-4.5f*s,y-14*s},{x,y},2*s,ink);
        canvas.quadratic({x,y},{x+4.5f*s,y+14*s},{x+9*s,y},2*s,ink);
        return true;
    }
    if(glyph==plugins::views::spotifySymbol){
        // Crisp three-arc mark drawn as paths (zero font dependency).
        canvas.arc(x,y,8.3f*s,-1.57f,6.2832f,1.45f*s,ink);
        canvas.quadratic({x-4.8f*s,y-2.5f*s},{x+.2f*s,y-4.7f*s},{x+5.1f*s,y-1.7f*s},1.55f*s,ink);
        canvas.quadratic({x-4.0f*s,y+.7f*s},{x+.1f*s,y-1.2f*s},{x+4.1f*s,y+1.4f*s},1.35f*s,ink);
        canvas.quadratic({x-3.1f*s,y+3.6f*s},{x,y+2.2f*s},{x+3.1f*s,y+4.2f*s},1.15f*s,ink);
        return true;
    }
    return false;
}
struct RailLink {
    Page page;
    wchar_t glyph;
    View label;
    uint32_t night,day;
    Color color(bool dark)const{
        if(season::festive()){
            return Color::rgb(dark?0xffd278:0x835300);
        }else{
            return Color::rgb(dark?night:day);
        }
    }
};
constexpr RailLink links[]={
    {Page::Home,ic::home,L"Home",0xb59aff,0x683aca},
    {Page::Music,ic::explore,L"Explore",0x42c5ff,0x006ca3},
    {Page::Library,ic::library_music,L"Library",0x59dfba,0x00745b},
    {Page::Liked,ic::favorite,L"Liked",0xff7189,0xc12650},
    {Page::Playlists,ic::queue_music,L"Playlists",0xffc441,0x916000},
    {Page::History,ic::history,L"History",0xff9972,0xb14417},
    {Page::Remix,ic::graphic_eq,soundTitle,0xf097ff,0x9730a6}
};
static_assert(std::size(links)==rail::count);
int railIndex(Page page){
    if(page==Page::Tuner)return 1;
    for(int i=0;i<rail::count;i++)if(links[i].page==page)return i;
    return -1;
}

void droplets(Canvas& canvas,Rect icon,Color color,float age,float retreat,float room){
    using overview::smooth;
    float x=icon.cx(),y=icon.cy();
    if(age<0||retreat>0){
        // A tapered trail follows the head into the icon and reverses on exit.
        float t=age<0?1+age/rail::Splash::flight:retreat;
        for(int i=8;i>=0;--i){
            float u=t-i*.044f;
            if(u<=0)continue;
            float p=age<0?1-u:u;
            float radius=(4.4f-.46f*i)*smooth(u*4)*smooth((1-t)*4+i*.06f);
            canvas.circle(x+23*p*p,y-(18+12*room)*p,radius,color);
        }
    }else if(age<.28f){
        float t=age/.28f;
        for(int i=-2;i<=2;i++){
            float height=(i&1)?10+12*room:7+9*room;
            canvas.circle(x+i*(3+8*t),y-8-height*4*t*(1-t),1.9f*(1-t),color);
        }
    }
}

void dotField(Canvas& canvas,Rect icon,Color color,float age,float strength){
    using overview::smooth;
    if(strength<=0)return;
    canvas.glow(icon.center(70,43),color.alpha(.18f*strength));
    // Keep the glyph and the caption clear. The wave grows through a fixed
    // grid, so individual dots don't slide or swim as the field expands.
    for(int row=-5;row<=4;row++)for(int col=-8;col<=8;col++){
        float x=col*4.f,y=row*4.f;
        float d=std::sqrt(x*x+y*y);
        if(d<13)continue;
        float edge=smooth((34-d)/16)*smooth((22-std::abs(y))/7);
        float cover=smooth((age*215+14-d)/9);
        float weight=edge*cover*strength;
        if(weight<.025f)continue;
        float crest=1-smooth(std::abs(age*150+10-d)/14);
        canvas.circle(icon.cx()+x,icon.cy()+y,.54f+weight*(.57f+.4f*crest),
                      color.alpha(weight*(.78f+.22f*crest)));
    }
}
}

// The droplet and the glyph share one continuous fill level. Retarget the
// current pose on pointer exit or navigation without drawing a second edge.
void App::railSymbol(Rect face,wchar_t glyph,Color ink,Color accent,float size,float angle,float age,float fill,float selection){
    const float u=reduce||age<0?1.f:std::min(1.f,age/.44f);
    float weight=std::max(fill,selection);
    auto color=mix(ink,accent,fill*(1-selection));
    if(pluginSymbol(canvas,glyph,face,size,color))return;
    if(!canvas.materialIcon(glyph,face,size,color,u,weight,angle))
        canvas.rotatingIcon(glyph,face,size,color,angle,weight>.5f);
}

void App::nativeSidebar(int index,Rect r,bool compact){
    auto item=nativeUI?nativeUI->navigation(index):nullptr;
    if(!item||previewScope)return;
    item->bounds=r;
    auto& n=node({A::NativeAccessory,item->key},r,item->label,item->selected);
    auto highlight=n.color.unit();
    auto ink=mix(theme.accent,theme.onAccent,highlight);
    auto fill=mix(theme.ink.alpha(.055f*n.hover.unit()+.10f*n.press.unit()),theme.accent,highlight);
    if(nativeFace(n,r,item->icon,fill,ink,!compact,compact?20.f:13.5f))return;
    const bool stacked=compact&&r.h>=34;
    auto face=compact?r.center(std::min(48.f,r.w),std::min(30.f,r.h)).move(0,stacked?-7.f:0.f):r;
    if(!canvas.bigSur&&compact&&size_t(index)<pluginDrops.size()){
        using overview::smooth;
        auto& drop=pluginDrops[index];
        if(drop.key!=item->key||reduce||sidebar.active)drop={item->key,{}};
        auto& splash=drop.splash;
        if(!reduce&&!sidebar.active){
            splash.update(clock,(!touching&&hot==n.key)||(keyboard&&focus==n.key),
                          pressed==n.key||n.pulseEnd>clock||n.rippleAge<.06f);
            moving|=splash.animating(clock);
        }
        const float age=splash.age(clock),out=splash.retreat(clock);
        const float amount=reduce?n.hover.unit():smooth(age/.095f)*(1-smooth(out*1.6f));
        const auto accent=item->icon==plugins::views::spotifySymbol?Color::rgb(dark?0x1ed760:0x138a3e):
                          item->icon==ic::subtitles?Color::rgb(dark?0xff8787:0xbf192b):
                          item->icon==ic::album?Color::rgb(dark?0xff91cb:0xaa1863):theme.accent;
        const float room=std::clamp((r.h-42)/12,0.f,1.f);
        const float t=age<0?1.f:std::min(1.f,age/.38f);
        const float bounce=std::sin(t*9)*(1-smooth(t));
        if(highlight>0)canvas.form(face.center(48,48),mix(theme.bg,accent,dark?.20f:.13f).alpha(highlight),
                                   shape::Form::Cookie,0,0);
        state(n,face,14,accent,reduce);
        if(!reduce)dotField(canvas,face,accent,age,amount);
        railSymbol(face.move(0,-2*bounce),item->icon,mix(theme.sub,accent,highlight),accent,
                   21+highlight+2*amount+3*bounce-n.press.unit()*1.4f,std::sin(t*14)*10*(1-t),age,amount,highlight);
        if(out<1&&!reduce)droplets(canvas,face,accent,age,out,room);
        if(stacked){
            const int weight=int(550+180*highlight);
            const float measured=canvas.text(item->label,{0,0,1000,16},10.8f,{},weight);
            float font=std::clamp(10.8f*(r.w+7)/std::max(1.f,measured),9.f,10.8f);
            canvas.text(item->label,{r.x-5,r.cy()+5,r.w+10,16},font,
                        mix(mix(theme.sub,theme.ink,highlight),accent,amount),weight,Mid);
        }
        if(keyboard&&focus==n.key)focusLayer(r,8,theme.accent,1.5f);
        return;
    }
    canvas.box(face.inset(n.press.unit()),canvas.bigSur?8.f:14.f,fill);
    auto iconFace=compact?face:Rect{r.x+8,r.y,24,r.h};
    auto iconSize=compact?20.f:18.f;
    if(!pluginSymbol(canvas,item->icon,iconFace,iconSize,ink))
        animatedIcon(n,item->icon,iconFace,iconSize,ink,item->selected);
    if(!compact)canvas.text(item->label,{r.x+39,r.y,r.w-44,r.h},13.5f,
        mix(theme.ink,theme.onAccent,highlight),item->selected?625:515);
    else if(stacked)canvas.text(item->label,{r.x,r.cy()+5,r.w,16},11,theme.ink,575,Mid);
    if(keyboard&&focus==n.key)focusLayer(r,8,theme.accent,1.5f);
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
    const rail::Track track(canvas.w(),canvas.h(),canvas.bigSur,nativeSidebarCount());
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

// Repaint one stale history entry at a time using the same isolated page
// context as the rail. Neither the active page nor Back's texture is replaced.
void App::refreshRecentPreview(){
    auto entry=std::find_if(backstack.rbegin(),backstack.rend(),[](auto& d){
        return d.redrawPreview&&d.page!=Page::Home;
    });
    if(entry==backstack.rend())return;
    auto& live=static_cast<PageContent&>(*this);
    auto saved=std::exchange(live,PageContent{});
    auto savedScope=scope;
    auto clip=hitClip;
    auto savedTheme=theme;
    // A transition can still be blending the two palettes for several
    // frames. The snapshot outlives it, so use the destination colours.
    theme=desired;
    previewScope=1;
    pageEntry=1;
    dest=*entry;
    if(dest.music)dest.music=std::make_shared<CatalogPage>(*dest.music);
    rebuild();
    if(!grouping){
        scroll.bounds(dest.scrollY+1,mainRect.h,true);
        scroll.jump(dest.scrollY);
        Canvas::Pane temporary;
        canvas.swapPage(temporary);
        composePage();
        canvas.turnPage();
        entry->preview=canvas.previewPage();
        canvas.turnPage();
        canvas.swapPage(temporary);
        entry->previewWidth=dest.previewWidth;entry->previewHeight=dest.previewHeight;
        entry->previewBottom=dest.previewBottom;
        entry->redrawPreview=false;
        request();
    }
    retireGroups(groups);
    live=std::move(saved);
    theme=savedTheme;scope=savedScope;previewScope=0;hitClip=clip;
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
    const rail::Track track(canvas.w(),canvas.h(),canvas.bigSur,nativeSidebarCount());
    const bool showSpotify=spotifyRailOpen();
    const bool showStore=dest.page==Page::Plugins&&extensions.section!=plugins::Panel;
    const bool showAlt=showSpotify||showStore;
    const auto prior=pose;
    const auto clip=hitClip.intersect({0,0,track.w,canvas.h()});
    auto layer=[&](bool altPane){
        float dx=storeRail.offset(altPane,track.w);
        if(std::abs(dx)>=track.w)return;
        auto first=visible.size();
        scope=altPane?93:1;
        // The two panels share one clip. Offset hit rectangles exactly once
        // after drawing, since some controls paint from their own bounds.
        if(dx)canvas.translate(prior.dx+dx,prior.dy,prior.scale);
        if(altPane){if(showSpotify)spotifyRail(track.w);else pluginRail(track.w);}
        else musicRail(track);
        if(dx)canvas.translate(prior.dx,prior.dy,prior.scale);
        if(altPane!=showAlt)visible.resize(first);
        else if(dx){
            for(size_t i=first;i<visible.size();++i){
                auto& control=*visible[i];
                control.unclipped=control.unclipped.move(dx,0);
                control.bounds=control.unclipped.intersect(clip);
            }
            auto last=std::remove_if(visible.begin()+first,visible.end(),[](auto n){
                return n->bounds.w<=0||n->bounds.h<=0;
            });
            visible.erase(last,visible.end());
        }
    };
    if(storeRail.position.active()){
        canvas.clip({0,0,track.w,canvas.h()});
        layer(!showAlt);layer(showAlt);
        canvas.unclip();
    }else layer(showAlt);
    scope=1;
}
void App::pluginRail(float w){
    #include "plugin_sidebar.inl"
}
void App::musicRail(const rail::Track& track){
    float w=track.w;
    if(canvas.bigSur&&w>=150){
        // Direct library destinations share the existing library tab actions.
        // Derive pitch from available height so the account stays pinned.
        const int extra=nativeSidebarCount();
        float pitch=std::clamp((canvas.h()-88)/(18.f+extra),extra?16.f:21.f,36.f);
        float y=64;
        float slide=0;
#if YADA_FULL
        if(dest.page==Page::Osu)slide=-(w+10)*pulse.flight.at(2);
#endif
        auto section=[&](View text){
            canvas.text(text,{slide+20,y+2,w-28,pitch-2},11.5f,theme.sub,600);
            y+=pitch;
        };
        auto item=[&](Action action,wchar_t icon,View name,bool on){
            Rect box{slide+10,y,w-20,pitch-2};
            auto& n=node(action,box,name,on);
            if(nativeUI&&nativeFace(n,box,icon,on?theme.accent:Color{},on?theme.onAccent:theme.ink,true,13.5f)){
                y+=pitch;return;
            }
            n.hideTooltip=true;
            float selected=n.color.unit();
            // Retarget from the live highlight, including rapid reversals.
            // Keep the pointer target fixed while its selection settles.
            auto fill=mix(theme.ink.alpha(.055f*n.hover.unit()+.10f*n.press.unit()),theme.accent,selected);
            float inset=reduce?0.f:3.f*selected*(1-selected);
            canvas.box(box.inset(inset),8,fill);
            if(keyboard&&focus==n.key)focusLayer(box,8,theme.accent,1.6f);
            animatedIcon(n,icon,{box.x+8,box.y,24,box.h},18,mix(theme.accent,theme.onAccent,selected),on);
            canvas.text(name,{box.x+39,box.y,box.w-44,box.h},13.5f,mix(theme.ink,theme.onAccent,selected),on?625:515);
            y+=pitch;
        };
        auto link=[&](Page page,wchar_t icon,View text){item({A::Nav,Id(page)},icon,text,dest.page==page);};
        link(Page::Home,ic::home,L"Home");
        link(Page::Music,ic::explore,L"Explore");
        link(Page::Tuner,ic::radio,L"Radio");
        section(L"Library");
        link(Page::History,ic::history,L"Recently played");
        auto tab=[&](Tab kind,wchar_t icon,View title){
            item({A::Nav,Id(Page::Library),int(kind)+1},icon,title,dest.page==Page::Library&&dest.tab==kind);
        };
        tab(Tab::Artists,ic::artist,L"Artists");
        tab(Tab::Albums,ic::album,L"Albums");
        tab(Tab::Songs,ic::music_note,L"Songs");
        tab(Tab::Folders,ic::folder,L"Folders");
        tab(Tab::Genres,ic::piano,L"Genres");
        for(int j=0;j<extra;++j){
            nativeSidebar(j,{slide+10,y,w-20,pitch-2},false);
            y+=pitch;
        }
        section(L"Playlists");
        link(Page::Playlists,ic::queue_music,L"All playlists");
        link(Page::Liked,ic::star,L"Favourite songs");
        section(L"Tools");
        link(Page::Remix,ic::graphic_eq,soundTitle);
        item(A::Listen,ic::headphones,L"Listen together",together.status.live);
        item({A::Nav,Id(Page::Plugins)},ic::grid_view,L"Plugins",false);
        y=canvas.h()-pitch-11;
        Rect profile{slide+10,y,w-62,pitch};
        auto& user=node({A::Nav,Id(Page::Accounts)},profile,L"Music accounts",dest.page==Page::Accounts);
        canvas.box(profile,9,theme.accent.alpha(user.color.unit()));
        state(user,profile,9,theme.ink);
        auto photo=profile.center(24,24);photo.x=profile.x+7;
        View name=L"Sign in";
        if(account.signedIn()){
            const auto& channel=account.channels[account.active];
            profileAvatar(photo,channel.picture,channel.name);
            name=channel.name;
        }else{
            canvas.circle(photo.cx(),photo.cy(),12,theme.surface);
            canvas.icon(ic::person,photo,17,theme.accent,true);
        }
        canvas.text(name,{profile.x+38,y,profile.w-41,pitch},13,mix(theme.ink,theme.onAccent,user.color.unit()),540);
        controlTrigger(node({A::Nav,Id(Page::Settings)},{slide+w-47,y,36,pitch},L"Settings",dest.page==Page::Settings));
        return;
    }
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
    auto offset=[&]([[maybe_unused]] int index){
#if YADA_FULL
        if(dest.page==Page::Osu)return -(w+10)*pulse.flight.at(index+2);
#endif
        return 0.f;
    };
    std::array<Control*,rail::count> buttons;
    for(int i=0;i<rail::count;i++){
        const auto& link=links[i];
        Rect r{6+offset(i),track.row(i),w-12,track.pitch-4};
        auto& n=node({A::Nav,Id(link.page)},r,link.label,selected==i);
        buttons[i]=&n;
        n.hideTooltip=true; // The caption is always visible below the icon.
        auto& splash=railSplashes[i];
        if(reduce||sidebar.active||canvas.bigSur)splash={};
        else{
            splash.update(clock,(!touching&&hot==n.key)||(keyboard&&focus==n.key),
                          pressed==n.key||n.pulseEnd>clock||n.rippleAge<.06f);
            moving|=splash.animating(clock);
        }
    }
    if(canvas.bigSur){
        if(selected>=0){
            float y=track.center(0)+marker.get()*track.pitch;
            canvas.box({9+offset(selected),y-track.pitch*.5f+4,w-18,track.pitch-8},8,
                       theme.accent);
        }
    }else if(selected>=0){
        auto tint=mix(theme.bg,links[selected].color(dark),dark?.20f:.13f);
        float d=48-10*markerMorph.unit();
        float cy=track.start+marker.get()*track.pitch+14;
        Rect mark{w*.5f-d/2+offset(selected),cy-d/2,d,d};
        if(lift>0){
            // Raise the resting icon pill to include the label. The same
            // centre and outline interpolate back when the pointer lifts.
            float stretch=std::abs(marker.get()-selected)*10;
            float width=std::lerp(48.f,std::min(w-6,66.f),lift);
            float height=std::lerp(28.f,std::min(55.f,track.pitch-1)+stretch,lift);
            cy+=std::min(13.f,track.pitch*.5f-19)*lift;
            Rect pill{w*.5f-width/2,cy-height/2,width,height};
            float radius=std::lerp(18.f,std::min(height/2,26.f),lift);
            canvas.box(pill,radius,mix(tint,theme.tint,lift));
            // The drawer transition uses a Direct2D layer. Glass interop
            // can only run after that layer has completely gone away.
            if(pages.drawer.unit()==0)
                canvas.panelGlass(pill,radius,theme,drag.lastX,drag.lastY,lift*.85f);
        }else canvas.form(mark,tint,shape::Form::Cookie,markerMorph.unit(),markerAngle.get());
    }
    for(int i=0;i<rail::count;i++){
        auto& n=*buttons[i];
        const auto& link=links[i];
        auto accent=link.color(dark);
        bool highlighted=selected==i;
        if(nativeUI&&nativeFace(n,{6+offset(i),track.row(i),w-12,track.pitch-4},link.glyph,
            highlighted?theme.accent:Color{},theme.ink,false,20))continue;
        if(canvas.bigSur){
            auto b=Rect{9+offset(i),track.row(i)+2,w-18,track.pitch-8};
            state(n,b,8,theme.ink,!highlighted);
            auto icon=b.center(30,24).move(0,-9);
            animatedIcon(n,link.glyph,icon,21,highlighted?theme.onAccent:theme.accent,highlighted);
            auto label=Rect{b.x,b.cy()+3,b.w,18};
            canvas.text(link.label,label,11.5f,
                        highlighted?theme.onAccent:theme.ink,highlighted?620:470,Mid);
            continue;
        }
        float distance=std::abs(marker.get()-i);
        float proximity=overview::smooth(std::clamp(1-distance,0.f,1.f));
        float influence=lift*proximity;
        Rect stateRect{w*.5f-24+offset(i),track.row(i),48,28};
        if(!following)state(n,stateRect,14,accent,reduce);
        float selection=following?proximity:dest.page==Page::Home?float(highlighted):n.select.get();
        float tone=following?proximity:float(highlighted);
        auto ink=mix(theme.sub,mix(accent,theme.onTint,influence),tone);
        const auto& splash=railSplashes[i];
        float age=splash.age(clock),out=splash.retreat(clock);
        float fill=overview::smooth(age/.095f)*(1-overview::smooth(out*1.6f));
        if(reduce)fill=n.hover.unit();
        // A short echo travels up and down the rail without changing selection.
        if(!highlighted)for(int j=0;j<rail::count;j++){
            if(i==j)continue;
            float delay=.088f*std::abs(i-j);
            float wave=1-overview::smooth(std::abs(railSplashes[j].age(clock)-delay-.07f)/.12f);
            if(wave>0)ink=mix(ink,links[j].color(dark),wave*.64f);
        }
        Canvas::GlassItems lit(canvas,pages.drawer.unit()==0?influence*.85f:0);
        float room=std::clamp((track.pitch-46)/12,0.f,1.f);
        float bounce=0,angle=0;
        if(age>=0&&age<.38f){
            float t=age/.38f;
            bounce=std::sin(t*9)*(1-overview::smooth(t));
            if(link.page!=Page::Music&&link.page!=Page::History&&link.page!=Page::Liked)
                angle=std::sin(t*14)*6*(1-t);
        }
#if YADA_NEW_YEAR
        if(season::festive()){
            if(!reduce&&out<1)newyear::hover(canvas,stateRect,accent,age,out,room);
        }else
#endif
        {
            if(!reduce)dotField(canvas,stateRect,accent,age,fill);
        }
        auto face=stateRect.move(0,(room*2-1)*influence-2*bounce);
        float size=21+selection+2*influence-n.press.get()*1.4f+2*fill+3*bounce;
        railSymbol(face,link.glyph,ink,accent,size,angle,age,fill,following?proximity:n.select.unit());
        if(!season::festive()){
            if(out<1&&!reduce)droplets(canvas,stateRect,accent,age,out,room);
        }
        auto caption=mix(mix(theme.sub,theme.ink,tone),accent,fill);
        float labelY=std::min(28.f,track.pitch-17);
        auto captionText=link.label;
        canvas.text(captionText,{offset(i),stateRect.y+labelY,w,17},10.8f,caption,int(550+180*tone),Mid);
    }
    const int extra=nativeSidebarCount();
    for(int j=0;j<extra;++j)
        nativeSidebar(j,{6+offset(rail::count),track.row(rail::count+j),w-12,track.pitch-4},true);
    Rect storeBox{6+offset(rail::count),track.row(rail::count+extra),w-12,track.pitch-4};
    auto& pluginsButton=node({A::Nav,Id(Page::Plugins)},storeBox,L"Plugins");
    float cy=storeBox.cy();
    auto icon=storeBox.center(48,30).move(0,-8);
    state(pluginsButton,icon,12,theme.accent);
    animatedIcon(pluginsButton,ic::grid_view,icon,20,theme.accent);
    canvas.text(L"Plugins",{storeBox.x,cy+3,storeBox.w,17},11.5f,theme.ink,560,Mid);
    Rect listen{w*.5f-23+offset(rail::count),canvas.h()-66,46,46};
    if(canvas.bigSur){
        float left=offset(rail::count)+(w-72)*.5f;
        listen={left,canvas.h()-55,34,36};
        controlTrigger(node({A::Nav,Id(Page::Settings)},{left+38,listen.y,34,36},L"Settings",dest.page==Page::Settings));
    }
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
