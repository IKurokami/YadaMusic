#include "ui/app.h"
namespace pm {
void App::preferences(){
    heading(L"Settings",ic::arrow_back);
    auto x=mainRect.x+27,w=mainRect.w-54,y=mainRect.y+81;
    auto paletteGroup=Rect{x+w-106,mainRect.y+21,106,44};
    canvas.box(paletteGroup,22,theme.low);
    canvas.form(paletteGroup.center(32,32).move(-30,0),theme.accent,shape::Form::Sunny,1,palette.get()*42);
    canvas.form(paletteGroup.center(31,31),theme.alt,shape::Form::SoftSquare,1,-19-palette.get()*34);
    canvas.form(paletteGroup.center(32,32).move(30,0),theme.tint,shape::Form::Clover,1,28*palette.get());
    beginScroll(y);
    auto label=[&](View text){
        auto titleMotion=motion({x,y,w,31});
        canvas.text(text,{x+4,y,w,31},19,theme.ink,710);y+=40;
    };
    int line=0;
    auto row=[&](Action a,wchar_t ico,View name,bool isSwitch=false,bool value=false){
        int index=line++;
        float u=entryProgress(float(index)+3);
        Rect r{x,y+(1-u)*24,w,61};y+=65;
        if(screen(r).b()<scroller.y||screen(r).y>scroller.b())return;
        auto settingMotion=motion(r,u);
        auto& n=node(a,r,name,value);
        n.disabled=a.type==A::Reduced&&systemReduced;
        float h=n.hover.unit(),p=n.press.unit();
        auto b=r.inset(p*1.5f);
        float radius=20-6*p+6*h;
        canvas.box(b,radius,mix(theme.low,theme.tint,.21f*n.color.unit()));
        auto mark=Rect{r.x+13,r.y+10,41,41};
        bool alt=index%3==1;
        auto form=index%3==0?shape::Form::Cookie:alt?shape::Form::SoftSquare:shape::Form::Fan;
        canvas.form(mark,alt?theme.alt:theme.tint,form,(.98f-.6f*p)*u,-12+25*h+16*n.select.unit()-63*(1-u));
        canvas.rotatingIcon(ico,mark,21,alt?theme.onAlt:theme.onTint,-12*p,value);
        canvas.text(name,{r.x+68,r.y,w-(isSwitch?151.f:125.f),r.h},15.5f,theme.ink,600,Left,0,w<520);
        if(isSwitch)toggle({r.r()-69,r.cy()-15,50,30},n);
        else canvas.icon(ic::chevron_right,{r.r()-56+3*h,r.y,42,r.h},23,theme.sub);
        state(n,b,radius,theme.ink);
    };
    label(L"Appearance");
    constexpr View titles[]={L"System",L"Light",L"Dark"};
    constexpr wchar_t icons[]={ic::brightness_auto,ic::light_mode,ic::dark_mode};
    for(int i=0;i<3;i++){
        float width=(w-16)/3;
        Rect b{x+i*(width+8),y+16*(1-entryProgress(float(i))),width,104};
        auto themeMotion=motion(b,entryProgress(float(i)));
        auto& n=node({A::CycleTheme,Id(i+1)},b,titles[i],themeMode==i);
        float u=n.select.unit(),p=n.press.unit(),h=n.hover.unit();
        b=b.inset(2*p);float radius=std::lerp(21.f,31.f,u)-7*p;
        canvas.box(b,radius,mix(theme.low,theme.tint,u));
        Rect sample=b.center(95,49).move(0,-14-3*h);
        auto light=mix(Color::rgb(0xffffff),theme.tint,.14f);
        auto night=mix(Color::rgb(0x121119),theme.accent,.13f);
        canvas.box(sample,16,i==1?light:night);
        if(!i){
            canvas.clip({sample.x-1,sample.y-1,sample.w*.5f+1,sample.h+2});
            canvas.box(sample,16,light);canvas.unclip();
        }
        auto mark=sample.center(35,35);
        canvas.form(mark,theme.alt,shape::Form::Cookie,.5f+.5f*u,-26+43*u+h*25);
        canvas.rotatingIcon(icons[i],mark,19,theme.onAlt,15*h,true);
        auto caption=b.center(b.w,24).move(0,26);
        canvas.text(titles[i],caption.move(8*u,0),15,theme.ink,640,Mid);
        if(u>.01f)canvas.icon(ic::check,caption.move(-30,0),17,theme.onTint.alpha(u),true);
        state(n,b,radius,theme.ink);
    }
    y+=114;
    row(A::Dynamic,ic::palette,L"Use colours from album art",true,dynamic);
    row(A::Reduced,ic::speed,systemReduced?L"Reduced motion by Windows":L"Reduce motion",true,reduce);
    y+=18;label(L"Music");
    row({A::Nav,Id(Page::Equalizer)},ic::equalizer,L"Equalizer and transitions");
    row({A::Nav,Id(Page::Bookmarks)},ic::bookmark,L"Audio bookmarks");
    row({A::Nav,Id(Page::Stats)},ic::bar_chart,L"Listening stats");
    row({A::Nav,Id(Page::Duplicates)},ic::library_music,L"Find duplicate songs");
    row({A::Nav,Id(Page::Accounts)},ic::account_circle,L"YouTube Music and accounts");
    row(A::AutoplayRadio,ic::radio,L"Start song radio and autoplay related music",true,autoplayRadio);
    row(A::SyncSources,ic::lyrics,L"Sync with Better Lyrics, Unison and LRCLIB",true,syncSources);
    row(A::OnlineSuggestions,ic::manage_search,L"YouTube Music typing suggestions",true,onlineSuggestions);
    row({A::MusicWeb,0},ic::download,L"Downloads in YouTube Music");
    y+=18;label(L"Storage");
    canvas.text(L"Online cache",{x,y,125,42},15,theme.ink);
    slider(A::Cache,{x+124,y,w-209,42},L"Cache limit in MB",float(cacheMb),0,256,theme.accent,theme.high);
    canvas.text(std::format(L"{} MB",cacheMb),{x+w-80,y,80,42},14,theme.sub,580,Right);y+=53;
    row(A::ClearCache,ic::cleaning_services,L"Clear cached lyrics, pages and artwork");
    row(A::About,ic::info,L"About Pixel Music and shortcuts");
    endScroll(y);
}
void App::stats(){
    heading(L"Listening stats",ic::arrow_back);
    float x=mainRect.x+25,w=mainRect.w-50,y=mainRect.y+90;
    constexpr View names[]={L"Plays",L"Songs",L"Liked"};
    constexpr wchar_t icons[]={ic::play_arrow,ic::music_note,ic::favorite};
    constexpr Page links[]={Page::History,Page::Library,Page::Liked};
    unsigned long long data[]={statPlays,statSongs,statLikes};
    for(int i=0;i<3;i++){
        auto& s=statReveal[i];
        s.to(std::clamp((nav.unit()-.14f*i)/(.97f-.14f*i),0.f,1.f));
        tick(s,{156,1},.001);
        Rect r{x+(w+9)*i/3,y+(1-s.unit())*22,(w-18)/3,98};
        auto& n=node({A::Nav,Id(links[i])},r,names[i]);
        float p=n.press.unit(),h=n.hover.unit();
        auto b=r.inset(2*p);
        auto ink=i==0?theme.onTint:i==1?theme.onAlt:theme.onAccent;
        canvas.box(b,27,i==0?theme.tint:i==1?theme.alt:theme.accent);
        canvas.mask(b,27);
        auto stamp=b.center(86,86).move(b.w*.41f,4-6*h);
        canvas.form(stamp,ink.alpha(.13f),i==0?shape::Form::Cookie:i==1?shape::Form::SoftSquare:shape::Form::Sunny,
                    .8f+.2f*h,-17+90*(1-s.unit())+h*30);
        canvas.rotatingIcon(icons[i],stamp.move(-13,0),27,ink.alpha(.64f),h*23-14*p,true);
        float left=b.x+std::min(22.f,b.w*.09f);
        auto value=std::to_wstring(std::llround(data[i]*s.unit()));
        float font=value.size()>5?18.f:b.w<180?24.f:31.f;
        canvas.text(value,{left,b.y+12,b.w-26,44},font,ink,740);
        canvas.text(names[i],{left,b.y+55,b.w-28,27},15,ink,610);
        canvas.unmask();state(n,b,27,ink);
    }
    canvas.text(L"Most played",{x,y+115,w,34},21,theme.ink,710);
    if(items.empty())canvas.text(L"Play a song to start your history.",{x,y+158,w,30},15,theme.sub);
    else list(y+160,items,false,true);
}
void App::bookmarks(){
    heading(L"Audio bookmarks",ic::arrow_back);
    float x=mainRect.x+26,w=mainRect.w-52,y=mainRect.y+26;
    button(A::Bookmark,{x+w-42,y,42,42},ic::bookmark_add,L"Bookmark current position",theme.tint,theme.onTint);
    y+=57;beginScroll(y);
    bool any=false;
    for(auto& [id,times]:marks){
        if(!available(id))continue;
        for(int i=0;i<int(times.size());i++){
            Rect r{x,y,w,62};any=true;
            if(screen(r).y<scroller.b()&&screen(r).b()>scroller.y){
                auto bookmarkMotion=motion(r);
                auto& t=tracks[id];auto& n=node({A::Bookmarks,id,i},r,t.title);
                canvas.box(r,18,theme.low);state(n,r,18,theme.ink);
                albumCard(n,id,{}, {x+9,y+8,46,46},12,0);
                canvas.text(t.title,{x+69,y,w-223,62},16,theme.ink,640);
                canvas.text(timeText(times[i]),{r.r()-141,y,73,62},14,theme.accent,620,Right);
                button({A::DeleteBookmark,id,i},{r.r()-50,y+10,41,41},ic::close,L"Remove bookmark",{},theme.sub);
            }
            y+=67;
        }
    }
    endScroll(y);
    if(!any)empty(ic::bookmark,L"Remember a moment",L"Press Ctrl B while listening to save a position.",current?A::Bookmark:A::None,L"Bookmark");
}
void App::streamLink(){
    if(auto entry=yt::parseLink(trim(input))){
        openMusic({yt::Page::Details,{},*entry});
        return;
    }
    messageError(L"Enter a valid YouTube Music link");
}
}
