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
    // Keep account actions and the motion switch in reach above the mini-player.
    const bool compact=scroller.h<440;
    {
        auto who=account.signedIn()?&account.channels[account.active]:nullptr;
        bool expired=!who&&account.active>=0;
        Rect card{x,y,w,compact?110.f:133.f};
        if(screen(card).b()>scroller.y){
            auto accountMotion=motion(card,entryProgress(0));
            canvas.gradient(card,26,theme.tint,mix(theme.tint,theme.alt,.18f));
            float d=compact?38.f:48.f;
            Rect avatar{x+16,y+(compact?10.f:14.f),d,d};
            if(who)profileAvatar(avatar,who->picture,who->name);
            else{
                canvas.form(avatar,theme.accent,shape::Form::Cookie,entryProgress(0),-12);
                canvas.icon(ic::person,avatar,d*.59f,theme.onAccent,true);
            }
            auto left=avatar.r()+13;
            canvas.text(L"YouTube Music",{left,avatar.cy()-24,card.r()-left-16,26},
                compact?17.f:19.f,theme.onTint,720);
            View status=accountBusy?L"Updating account…":expired?L"Sign in again to refresh your Home feed":
                who?View(who->name):L"Guest · Sign in for personalised recommendations";
            canvas.text(status,{left,avatar.cy()+1,card.r()-left-16,22},13.5f,theme.onTint.alpha(.88f),540);
            Rect actions{x+12,card.b()-(compact?52.f:59.f),w-24,compact?42.f:46.f};
            Part manage{{A::Nav,Id(Page::Accounts)},ic::account_circle,
                account.channels.size()>(who?1u:0u)?L"Switch account":L"Manage accounts",false,Tone::Surface,true};
            if(who)connected(actions,{
                {A::MusicWebSignIn,ic::add,L"Add account",false,Tone::Filled,true,1,accountBusy},
                manage,
                {{A::MusicAccount,Id(yt::Action::SignOut)},ic::logout,L"Sign out",false,Tone::Danger,true,.8f,accountBusy}
            });
            else connected(actions,{
                {A::MusicWebSignIn,ic::login,L"Sign in to YouTube Music",false,Tone::Filled,true,1.3f,accountBusy},
                manage
            });
        }
        y+=card.h+(compact?8:16);
    }
    groups::Stack rows;
    auto label=[&](View text,int count=1){
        rows={count};
        auto titleMotion=motion({x,y,w,31});
        canvas.text(text,{x+4,y,w,31},19,theme.ink,710);y+=compact?34:40;
    };
    int line=0;
    auto row=[&](Action a,wchar_t ico,View name,bool isSwitch=false,bool value=false){
        int index=line++;
        float u=entryProgress(float(index)+3);
        Rect r{x,y+(1-u)*24,w,compact?50.f:62.f};y+=r.h+3;
        auto outline=rows.next();
        auto sr=screen(r);
        if(sr.b()<scroller.y||sr.y>scroller.b())return;
        outline=groups::clipEnds(outline,sr.y,sr.b(),scroller.y,scroller.b(),22);
        auto settingMotion=motion(r,u);
        auto& n=node(a,r,name,value);
        n.disabled=a.type==A::Reduced&&systemReduced;
        float h=n.hover.unit(),p=n.press.unit();
        groupCell(r,outline,mix(theme.low,theme.tint,.21f*n.color.unit()),&n,theme.ink);
        float d=compact?34.f:41.f;
        auto mark=Rect{r.x+33.5f-d*.5f,r.cy()-d*.5f,d,d};
        bool alt=index%3==1;
        auto form=index%3==0?shape::Form::Cookie:alt?shape::Form::SoftSquare:shape::Form::Fan;
        canvas.form(mark,alt?theme.alt:theme.tint,form,(.98f-.6f*p)*u,-12+25*h+16*n.select.unit()-63*(1-u));
        canvas.rotatingIcon(ico,mark,21,alt?theme.onAlt:theme.onTint,-12*p,value);
        canvas.text(name,{r.x+68,r.y,w-(isSwitch?151.f:125.f),r.h},15.5f,theme.ink,600,Left,0,w<520);
        if(isSwitch)toggle({r.r()-69,r.cy()-15,50,30},n);
        else canvas.icon(ic::chevron_right,{r.r()-56+3*h,r.y,42,r.h},23,theme.sub);
    };
    auto level=[&](Action a,View name,View description,float value,float maximum,View unit){
        Rect r{x,y,w,49};y+=52;
        auto outline=rows.next();
        auto sr=screen(r);
        if(sr.intersect(scroller).h<=0)return;
        outline=groups::clipEnds(outline,sr.y,sr.b(),scroller.y,scroller.b(),22);
        auto levelMotion=motion(r);
        groupCell(r,outline,theme.low);
        bool percent=unit==L"%";
        if(percent){
            canvas.text(name,{x+17,r.y+4,116,22},15,theme.ink,620);
            canvas.text(L"Blur",{x+17,r.y+24,116,19},12,theme.sub,540);
        }else canvas.text(name,{x+17,r.y,116,r.h},15,theme.ink,620);
        slider(a,{x+140,r.y,w-243,r.h},description,value,0,maximum,theme.accent,theme.muted);
        canvas.text(percent?std::format(L"{}%",int(value)):value?std::format(L"{} {}",int(value),unit):Str(L"Off"),
            {r.r()-92,r.y,75,r.h},14,theme.sub,610,Right);
    };
    label(L"Appearance",4);
    constexpr View titles[]={L"System",L"Light",L"Dark"};
    constexpr wchar_t icons[]={ic::brightness_auto,ic::light_mode,ic::dark_mode};
    if(compact)connected({x,y,w,42},{
        {{A::CycleTheme,1},icons[0],titles[0],themeMode==0,Tone::Surface,true},
        {{A::CycleTheme,2},icons[1],titles[1],themeMode==1,Tone::Surface,true},
        {{A::CycleTheme,3},icons[2],titles[2],themeMode==2,Tone::Surface,true}
    });
    else for(int i=0;i<3;i++){
        float width=(w-6)/3;
        Rect b{x+i*(width+3),y+16*(1-entryProgress(float(i))),width,104};
        auto themeMotion=motion(b,entryProgress(float(i)));
        auto& n=node({A::CycleTheme,Id(i+1)},b,titles[i],themeMode==i);
        float u=n.select.unit(),p=n.press.unit(),h=n.hover.unit();
        groupCell(b,groups::ends(i,3,26,7+2*h-2*p),mix(theme.low,theme.tint,u),&n,theme.ink,false);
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
    }
    y+=compact?48:114;
    row(A::Dynamic,ic::palette,L"Use colours from album art",true,dynamic);
    row(A::Reduced,ic::speed,systemReduced?L"Reduced motion by Windows":L"Reduce motion",true,reduce);
    level(A::GlassBlur,L"Liquid Glass",L"Liquid Glass blur in percent",float(canvas.glassBlur),100,L"%");
    row(A::CompactHome,ic::view_list,L"Compact sections on your personalised Home",true,compactHome);
    y+=18;label(L"YouTube Music streaming quality");
    connected({x,y,w,45},{
        {{A::MusicQuality,0},0,L"Automatic",quality==yt::Quality::Automatic},
        {{A::MusicQuality,1},0,L"Data saver",quality==yt::Quality::Economy},
        {{A::MusicQuality,2},0,L"High",quality==yt::Quality::High}
    });y+=53;
    row(A::AutoplayRadio,ic::radio,L"Start song radio and autoplay related music",true,autoplayRadio);
    y+=18;label(L"Sound and playback",3);
    row(A::Normalize,ic::graphic_eq,L"Normalise volume with ReplayGain",true,fx.normalize);
    level(A::Bass,L"Bass boost",L"Bass boost in dB",fx.bass,12,L"dB");
    level(A::Fade,L"Crossfade",L"Crossfade in seconds",float(fx.fade),15,L"s");
    y+=10;label(L"Remix Transition",2);
    connected({x,y,w,44},{
        {{A::MixEdit,20},0,L"Classic",!fx.beatMix,Tone::Soft,true},
        {{A::MixEdit,21},0,L"Beat mix",fx.beatMix,Tone::Soft,true}});
    y+=50;
    if(!fx.fade){canvas.text(L"Increase Crossfade to enable transitions.",{x,y,w,34},14,theme.sub);y+=40;}
    row({A::Nav,Id(Page::Equalizer)},ic::equalizer,L"Equalizer and transitions");
    row(A::Timer,ic::timer,stopAt?L"Change or cancel sleep timer":L"Sleep timer");
    y+=18;label(L"Search and lyrics",2);
    row(A::OnlineSuggestions,ic::manage_search,L"YouTube Music typing suggestions",true,onlineSuggestions);
    row(A::SyncSources,ic::lyrics,L"Sync with Better Lyrics, Unison and LRCLIB",true,syncSources);
    y+=18;label(L"Music library",5);
    row(A::Import,ic::library_add,L"Add music from files, folders or links");
    row({A::MusicWeb,0},ic::download,L"Downloads in YouTube Music");
    row({A::Nav,Id(Page::Bookmarks)},ic::bookmark,L"Audio bookmarks");
    row({A::Nav,Id(Page::Stats)},ic::bar_chart,L"Listening stats");
    row({A::Nav,Id(Page::Duplicates)},ic::library_music,L"Find duplicate songs");
    y+=18;label(L"Privacy and storage",5);
    row(A::SaveSearches,ic::manage_search,L"Save new searches on this device",true,saveSearches);
    row(A::ForgetSearch,ic::manage_search,L"Clear recent searches on this device");
    row(A::ClearHistory,ic::history,L"Clear listening history on this device");
    level(A::Cache,L"Online cache",L"Cache limit in MB",float(cacheMb),256,L"MB");
    row(A::ClearCache,ic::cleaning_services,L"Clear cached lyrics, pages and artwork");
    y+=18;label(L"Help");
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
        Rect r{x+(w+3)*i/3,y+(1-s.unit())*22,(w-6)/3,98};
        auto& n=node({A::Nav,Id(links[i])},r,names[i]);
        float p=n.press.unit(),h=n.hover.unit();
        auto b=r.inset(2*p);
        auto ink=i==0?theme.onTint:i==1?theme.onAlt:theme.onAccent;
        groupCell(b,groups::ends(i,3,27,7),i==0?theme.tint:i==1?theme.alt:theme.accent,&n,ink,false);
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
        canvas.unmask();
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
    int count=0;
    for(auto& [id,times]:marks)if(available(id))count+=int(times.size());
    int index=0;
    for(auto& [id,times]:marks){
        if(!available(id))continue;
        for(int i=0;i<int(times.size());i++){
            Rect r{x,y,w,64};
            auto outline=groups::ends(index++,count,22,6);
            auto sr=screen(r);
            if(sr.y<scroller.b()&&sr.b()>scroller.y){
                outline=groups::clipEnds(outline,sr.y,sr.b(),scroller.y,scroller.b(),22);
                auto bookmarkMotion=motion(r);
                auto& t=tracks[id];auto& n=node({A::Bookmarks,id,i},r,t.title);
                groupCell(r,outline,theme.low,&n,theme.ink);
                albumCard(n,id,{}, {x+9,y+8,46,46},12,0);
                canvas.text(t.title,{x+69,y,w-223,62},16,theme.ink,640);
                canvas.text(timeText(times[i]),{r.r()-141,y,73,62},14,theme.accent,620,Right);
                button({A::DeleteBookmark,id,i},{r.r()-50,y+10,41,41},ic::close,L"Remove bookmark",{},theme.sub);
            }
            y+=67;
        }
    }
    endScroll(y);
    if(!count)empty(ic::bookmark,L"Remember a moment",L"Press Ctrl B while listening to save a position.",current?A::Bookmark:A::None,L"Bookmark");
}
void App::streamLink(){
    if(auto entry=yt::parseLink(trim(input))){
        openMusic({yt::Page::Details,{},*entry});
        return;
    }
    messageError(L"Enter a valid YouTube Music link");
}
}
