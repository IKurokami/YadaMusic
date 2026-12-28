#include "ui/app.h"
#include "ui/updates.h"
namespace pm {
namespace {
struct Section {
    View title,description,accessible;
    wchar_t icon;
};
constexpr Section sections[]={
    {L"General",L"Account and appearance",L"General settings",ic::palette},
    {L"Playback",L"Sound and streaming",L"Playback settings",ic::graphic_eq},
    {L"Library",L"Music, search and lyrics",L"Library settings",ic::library_music},
    {L"Privacy",L"History and storage",L"Privacy settings",ic::lock},
    {L"About",L"YadaMusic for Windows",L"About YadaMusic and shortcuts",ic::info}
};
static_assert(std::size(sections)==size_t(SettingsTab::About)+1);
constexpr View setupTitle=L"Run setup again";
constexpr View setupDetail=L"Review appearance, sign-in, music folders and audio devices";
constexpr View resetTitle=L"Delete all app data";
constexpr View resetDetail=L"Sign out and reset YadaMusic on this PC";

// The grooves and reflections are static. Only the short page entrance moves the record.
void vinyl(Canvas& c,const Theme& theme,Rect disc,float enter){
    const auto ink=mix(Color::rgb(0x100e1b),theme.accent,.09f);
    const auto shine=mix(theme.alt,Color::rgb(0xffffff),.48f);
    float x=disc.cx(),y=disc.cy(),r=disc.w*.5f;
    c.circle(x,y,r+3,theme.onTint.alpha(.12f));
    c.circle(x,y,r,ink);
    for(int i=0;i<9;++i){
        float radius=r*(.49f+.056f*i);
        c.arc(x,y,radius,0,6.2831853f,1,shine.alpha(i%3?.11f:.23f));
    }
    for(float angle:{-1.05f,2.09f})for(int i=-14;i<=14;++i){
        float a=angle+.018f*i+.36f*(1-enter);
        float dx=r*std::cos(a),dy=r*std::sin(a);
        c.line(x+.44f*dx,y+.44f*dy,x+.97f*dx,y+.97f*dy,r*.021f,shine.alpha(.14f-.009f*std::abs(i)));
    }
    c.circle(x,y,r*.415f,theme.alt);
    c.circle(x,y,r*.36f,theme.onAlt.alpha(.13f));
}
void spark(Canvas& c,Rect b,Color ink){
    c.icon(ic::auto_awesome,b,b.h,ink,true);
}
}

void App::accountCard(Rect card,bool compact){
    auto who=account.signedIn()?&account.channels[account.active]:nullptr;
    bool expired=!who&&account.active>=0;
    float enter=std::min(entryProgress(0),tabArrival.unit());
    auto reveal=motion(card,enter);
    const float gap=compact?10.f:18.f;
    float d=compact?36.f:50.f;
    Rect avatar{card.x+gap,card.y+(compact?8.f:17.f),d,d};
    float radius=compact?22.f:28.f;
    canvas.gradient(card,radius,theme.tint.alpha(.86f),mix(theme.tint,theme.alt,.57f).alpha(.72f));
    canvas.mask(card,radius);
    const bool stacked=who&&card.w<640;
    float size=std::min(card.h*1.45f,std::max(96.f,card.w-(who?495.f:402.f)));
    Rect record{card.r()-size*.95f,stacked?avatar.cy()-size*.5f:card.cy()-size*.47f,size,size};
    record.x+=38*(1-enter);
    vinyl(canvas,theme,record,enter);
    auto label=record.center(size*.34f,size*.34f);
    if(current)cover(current,label,label.w*.5f);
    else canvas.icon(ic::music_note,label,size*.215f,theme.onAlt,true);
    spark(canvas,{record.x-32,card.y+12,29,29},theme.onTint.alpha(.64f));
    canvas.unmask();
    if(who)profileAvatar(avatar,who->picture,who->name);
    else{
        canvas.form(avatar,theme.accent,shape::Form::Cookie,enter,-12);
        canvas.icon(ic::person,avatar,d*.58f,theme.onAccent,true);
    }
    auto left=avatar.r()+12;
    float width=record.x-left-37;
    View status=accountBusy?L"Updating account…":expired?L"Sign in again to refresh Home":
        who?View(who->name):width<335?L"Guest · Sign in to personalise Home":L"Guest · Sign in for personalised recommendations";
    canvas.text(L"YouTube Music",{left,avatar.cy()-(compact?21.f:27.f),width,compact?23.f:30.f},
        compact?17.f:22.f,theme.onTint,745);
    Rect detail{left,avatar.cy()+2,width,compact?19.f:23.f};
    canvas.text(status,detail,compact?12.5f:14.f,theme.onTint.alpha(.9f),530);
    node({A::Text,0},detail,status);
    float actionHeight=compact?40.f:44.f;
    float widthButtons=stacked?card.w-gap*2:card.w-size*.95f-gap-(card.w<640?12.f:24.f);
    Rect actions{card.x+gap,card.b()-gap-actionHeight,widthButtons,actionHeight};
    Part manage{{A::Nav,Id(Page::Accounts)},ic::account_circle,
        account.channels.size()>(who?1u:0u)?L"Switch account":L"Manage accounts",false,Tone::Surface,true};
    if(who)connected(actions,{
        {A::MusicWebSignIn,ic::add,L"Add account",false,Tone::Filled,true,1,accountBusy},
        manage,
        {{A::MusicAccount,Id(yt::Action::SignOut)},ic::logout,L"Sign out",false,Tone::Danger,true,.8f,accountBusy}
    },false,widthButtons<470?12.5f:14.f);
    else connected(actions,{
        {A::MusicWebSignIn,ic::login,L"Sign in to YouTube Music",false,Tone::Filled,true,1.3f,accountBusy},
        manage
    },false,widthButtons<380?13.f:14.f);
}

void App::themePicker(Rect area){
    constexpr View titles[]={L"System",L"Light",L"Dark"};
    constexpr wchar_t icons[]={ic::brightness_auto,ic::light_mode,ic::dark_mode};
    if(area.h<70){
        connected(area,{
            {{A::CycleTheme,1},icons[0],titles[0],themeMode==0,Tone::Soft,true},
            {{A::CycleTheme,2},icons[1],titles[1],themeMode==1,Tone::Soft,true},
            {{A::CycleTheme,3},icons[2],titles[2],themeMode==2,Tone::Soft,true}
        });
        return;
    }
    float width=(area.w-8)/3;
    auto reveal=motion(area,entryProgress(1));
    for(int i=0;i<3;++i){
        Rect b{area.x+i*(width+4),area.y,width,area.h};
        auto& n=node({A::CycleTheme,Id(i+1)},b,titles[i],themeMode==i);
        n.connected=true;
        float u=n.color.unit(),h=n.hover.unit(),p=n.press.unit();
        auto fill=mix(theme.low,theme.tint,u);
        groupCell(b,groups::ends(i,3,24,8),mix(fill,theme.ink,.06f*h+.07f*p),&n,theme.ink,false);
        // Use the same miniature player for all three themes. Keep the
        // split on the System preview between the artwork and controls.
        float height=b.h-47;
        float span=std::min({b.w-24,height*2.16f,192.f});
        auto pane=b.center(span,height).move(0,-11-2*h).inset(p*2);
        auto sample=[&](bool night){
            auto bg=mix(Color::rgb(night?0x11131b:0xffffff),theme.accent,.08f);
            auto ink=Color::rgb(night?0xf6f7ff:0x20212c);
            canvas.box(pane,12,bg);
            auto art=pane.inset(7);art.w=std::min(art.h,pane.w*.45f-7);
            canvas.gradient(art,8,night?theme.tint:theme.alt,night?theme.alt:theme.tint,true);
            float d=std::min(art.w,art.h)*.73f;
            auto symbol=art.center(d,d);
            canvas.form(symbol,bg,night?shape::Form::Cookie:shape::Form::Sunny,1,-12+12*h);
            canvas.icon(icons[i],symbol,d*.62f,ink,true);
            float left=art.r()+9,space=pane.r()-left-9;
            canvas.box({left,art.y+3,space*.82f,5},2.5f,ink.alpha(.85f));
            canvas.box({left,art.y+12,space*.56f,3},1.5f,ink.alpha(.36f));
            float cy=art.b()-8;
            canvas.icon(ic::play_arrow,{left-4,cy-9,18,18},17,ink,true);
            canvas.box({left+18,cy-1.5f,space-18,3},1.5f,ink.alpha(.21f));
            canvas.box({left+18,cy-1.5f,(space-18)*.53f,3},1.5f,ink.alpha(.87f));
        };
        sample(i!=1);
        if(!i){
            canvas.clip({pane.x-1,pane.y-1,pane.w*.47f+1,pane.h+2});sample(false);canvas.unclip();
        }
        auto caption=b.center(width,26).move(0,b.h*.5f-21);
        canvas.text(titles[i],caption.move(themeMode==i?14.f:0.f,0),15,theme.ink,650,Mid);
        auto icon=caption.center(20,20).move(i?-19.f:-27.f,0);
        if(i==themeMode){
            canvas.circle(icon.cx(),icon.cy(),10,theme.accent);
            canvas.icon(ic::check,icon,15,theme.onAccent,true);
        }
    }
}

void App::lyricThemePicker(Rect area){
    connected(area,{
        {{A::LyricTheme,Id(LyricTheme::Classic)},ic::view_list,L"Classic",lyricTheme==LyricTheme::Classic,Tone::Soft,true},
        {{A::LyricTheme,Id(LyricTheme::AppleMusic)},ic::album,L"Apple Music",lyricTheme==LyricTheme::AppleMusic,Tone::Soft,true}
    });
}

void App::aboutPage(float x,float& y,float w,bool compact){
    constexpr View edition=YADA_LYRIC_EFFECTS?L"Full":L"Lite";
    constexpr View version=L"Version " YADA_APP_VERSION;
    constexpr View product=YADA_LYRIC_EFFECTS?L"YadaMusic Full":L"YadaMusic Lite";
    constexpr View lyricFeatures=YADA_LYRIC_EFFECTS?L"Kinetic lyrics, custom fonts and Furifont readings":
        L"Synced lyrics and word highlighting with system fonts";
    float enter=reduce?1:tabArrival.unit();
    Rect hero{x,y,w,compact?142.f:std::clamp(w*.315f,184.f,272.f)};
    {
        auto reveal=motion(hero,enter);
        const auto paper=Color::rgb(0xfff6fc);
        canvas.mask(hero,30);
        float d=std::min(hero.h*1.22f,w*.42f);
        Rect disc{hero.r()-d*.99f+(1-enter)*d*.22f,hero.cy()-d*.47f,d,d};
        auto area=screen(hero);
        recordArea=area.intersect(hitClip);
        bool over=!modal&&!touching&&recordArea.has(mx,my);
        float signal=playing?audio->rms.load(std::memory_order_relaxed):0.f;
        moving|=recordMotion.update(area,mx,my,over,signal,dt,reduce);
        auto phase=reduce?0.f:yada::recordPhase(position);
        yada::record(canvas,hero,disc,recordMotion,enter,phase);
        float left=x+(w<600?22.f:32.f),width=disc.x-left-12;
        float font=std::clamp(width*.173f,32.f,compact?40.f:62.f);
        Rect productBox{left,hero.cy()-font*.61f,width,font*1.22f};
        Rect top{left,productBox.y-30,width,27},meta{left,productBox.b()+3,width,28};
        canvas.text(L"FOR WINDOWS",top,12.5f,paper,700,Left,0,false,1.8f);
        canvas.text(L"YadaMusic",productBox,font,paper,795,Left,0,false,-1.3f);
        auto badge=Rect{left,meta.y,53,27};
        canvas.box(badge,14,theme.accent);
        canvas.text(edition,badge,14,theme.onAccent,700,Mid);
        canvas.text(version,{badge.r()+12,meta.y,width-65,28},16,paper,620);
        canvas.unmask();
        node({A::Text,1},productBox,product);
        node({A::Text,2},meta,version);
    }
    y=hero.b()+(compact?10:18);
    const bool split=w>=620&&!compact;
    auto info=[&](int index,wchar_t icon,View name,View detail){
        float width=split?(w-4)/2:w;
        Rect box{x+(split?index*(width+4):0),y,width,split?143.f:compact?61.f:75.f};
        auto reveal=motion(box,entryProgress(float(index+1)));
        node({A::Text,Id(3+index)},box,name).status=detail;
        groupCell(box,groups::ends(index,2,24,7),theme.low.alpha(.82f),nullptr,{},!split);
        auto mark=Rect{box.x+16,split?box.y+15:box.cy()-20,40,40};
        canvas.form(mark,index?theme.alt:theme.tint,index?shape::Form::Cookie:shape::Form::SoftSquare,1,-9);
        canvas.icon(icon,mark,22,index?theme.onAlt:theme.onTint,true);
        canvas.text(name,{box.x+68,split?box.y+15:box.cy()-23,width-80,split?40.f:25.f},split?18.f:16.f,theme.ink,690);
        auto caption=split?Rect{box.x+20,box.y+60,width-40,61}:Rect{x+68,box.cy()+2,w-82,22};
        canvas.text(detail,caption,split?15.f:w<560?12.5f:14.f,theme.sub,510,Left,0,split);
        if(!split||index)y=box.b()+4;
    };
    info(0,ic::lyrics,YADA_LYRIC_EFFECTS?L"Full edition":L"Lite edition",lyricFeatures);
    info(1,ic::favorite,L"Open source",L"GNU GPL v3 · See Open-source licences for credits");
    y+=compact?5:12;
    auto link=[&](Action a,int index,wchar_t icon,View name,View detail){
        Rect b{x,y,w,compact?60.f:69.f};
        auto reveal=motion(b,entryProgress(3));
        auto& n=node(a,b,name);n.status=detail;n.connected=true;
        float h=n.hover.unit(),p=n.press.unit();
        groupCell(b,groups::ends(index,2,22,7),mix(theme.low.alpha(.8f),theme.ink,.06f*h+.07f*p),&n,theme.ink);
        canvas.icon(icon,{x+13,y,44,b.h},23,theme.accent);
        canvas.text(name,{x+68,b.cy()-23,w-120,25},16,theme.ink,655);
        canvas.text(detail,{x+68,b.cy()+2,w-120,22},w<560?12.5f:13.5f,theme.sub,500);
        canvas.icon(ic::open_in_new,{b.r()-51+2*h,y,35,b.h},21,theme.accent);
        y=b.b()+3;
    };
    link(A::Project,0,ic::public_,L"Project on GitHub",L"Source code, releases and issue tracker");
    link(A::Notices,1,ic::library_books,L"Open-source licences",L"GPLv3 and third-party notices · Opens a text file");
}

void App::preferences(){
    const bool shortPage=mainRect.h<553;
    const bool sidebarNav=mainRect.w>=1020&&mainRect.h>=554;
    const float margin=mainRect.w<640?18.f:26.f;
    float w=std::min(1240.f,mainRect.w-2*margin),x=mainRect.cx()-w*.5f;
    float y=mainRect.y+(shortPage?11.f:18.f);
    button(A::Back,{x,y,40,40},ic::arrow_back,L"Back",theme.low,theme.ink,22);
    const bool inlineSearch=w>=760;
    const float titleW=inlineSearch?176.f:w-212.f;
    canvas.text(L"Settings",{x+52,y-3,titleW,46},shortPage?27.f:33.f,theme.ink,755,Left,0,false,-.6f);
    Rect keys{x+w-153,y,153,40};
    auto& help=node(A::Shortcuts,keys,L"Keyboard shortcuts");
    canvas.box(keys,20,theme.high.alpha(.73f));
    state(help,keys,20,theme.ink);
    canvas.icon(ic::keyboard,{keys.x+10,y,25,40},20,theme.ink);
    canvas.text(L"Shortcuts",{keys.x+41,y,72,40},14,theme.ink,615);
    auto f1=Rect{keys.r()-37,y+8,28,24};
    canvas.box(f1,8,theme.surface.alpha(.8f));
    canvas.text(L"F1",f1,12,theme.sub,680,Mid);
    Rect searchBox;
    if(inlineSearch){
        float maxW=std::max(180.f,keys.x-(x+52+titleW)-24.f);
        float sw=std::min(360.f,maxW);
        searchBox={keys.x-sw-12.f,y,sw,40};
        y+=shortPage?50:57;
    }else{
        y+=shortPage?48:52;
        searchBox={x,y,w,shortPage?38.f:40.f};
        y+=searchBox.h+(shortPage?8:11);
    }
    const bool searchActive=!modal&&!searchFocus&&typing;
    auto& searchField=node({A::Field,99},searchBox,L"Search settings");
    searchField.edit=true;
    canvas.box(searchBox,searchBox.h*.5f,theme.low.alpha(.92f));
    if(searchActive||(keyboard&&focus==searchField.key))
        focusLayer(searchBox,searchBox.h*.5f,theme.accent,1.5f);
    canvas.icon(ic::search,{searchBox.x+6,searchBox.y,34,searchBox.h},20,theme.sub);
    Rect searchText{searchBox.x+42,searchBox.y,searchBox.w-42-(settingsQuery.empty()?16.f:38.f),searchBox.h};
    if(settingsQuery.empty())
        canvas.text(L"Search settings…",searchText.move(2,0),14.5f,theme.sub);
    if(searchActive){focus=searchField.key;editText(searchText,settingsQuery,theme.ink,theme.accent);}
    else canvas.text(settingsQuery,searchText,14.5f,theme.ink);
    if(!settingsQuery.empty())
        button(A::ClearSearch,{searchBox.r()-36,searchBox.cy()-16,32,32},ic::close,L"Clear settings search",{},theme.sub,18);
    const auto needle=searchKey(trim(settingsQuery));
    const bool searching=!needle.empty();
    std::vector<Str> tokens;
    if(searching){
        size_t pos=0;
        while(pos<needle.size()){
            while(pos<needle.size()&&needle[pos]==L' ')++pos;
            if(pos>=needle.size())break;
            size_t end=needle.find(L' ',pos);
            tokens.push_back(needle.substr(pos,end==Str::npos?needle.size()-pos:end-pos));
            pos=end==Str::npos?needle.size():end;
        }
    }
    const float rail=std::clamp(w*.23f,218.f,258.f);
    const float navHeight=sidebarNav?70.f:shortPage?40.f:46.f;
    const float cell=sidebarNav?rail:(w-12)/5;
    for(size_t i=0;i<std::size(sections);i++){
        const auto& s=sections[i];
        Rect box=sidebarNav?Rect{x,y+(navHeight+4)*i,cell,navHeight}:Rect{x+(cell+3)*i,y,cell,navHeight};
        bool selected=!searching&&i==size_t(dest.settings);
        auto& n=node({A::SettingsSection,i},box,s.accessible,selected);
        n.connected=true;
        float u=n.color.unit(),p=n.press.unit(),over=n.hover.unit();
        auto ink=mix(theme.sub,theme.onTint,u);
        auto bg=mix(theme.low.alpha(.78f),theme.tint.alpha(.92f),u);
        auto ends=groups::ends(int(i),int(std::size(sections)),sidebarNav?24.f:navHeight*.5f,8);
        groupCell(box,ends,mix(bg,ink,.065f*over+.065f*p),&n,ink,sidebarNav);
        if(sidebarNav){
            canvas.icon(s.icon,{box.x+12,box.y,34,box.h},23,ink,n.selected);
            canvas.text(s.title,{box.x+55,box.cy()-24,cell-66,26},17,ink,690);
            canvas.text(s.description,{box.x+55,box.cy()+2,cell-64,22},13,ink,510);
        }else{
            bool icons=w>=590;
            float font=w<535?13.5f:14.5f;
            float label=canvas.text(s.title,{0,0,180,32},font,{},650);
            auto line=box.center(label+3,navHeight).move(icons?12.f:0.f,p-over);
            if(icons)canvas.icon(s.icon,{line.x-25,line.y,20,line.h},19,ink,n.selected);
            canvas.text(s.title,line,font,ink,650,Mid);
        }
        if(u>.01f){
            auto indicator=sidebarNav?Rect{box.x+3,box.cy()-13,4,26}:Rect{box.cx()-16,box.b()-5,32,3};
            canvas.box(indicator,2,theme.accent.alpha(u));
        }
    }
    if(sidebarNav){x+=rail+22;w-=rail+22;}
    else y+=navHeight+(shortPage?10:16);
    beginScroll(y);
    if(sidebarNav){
        scroller.x=x-6;scroller.w=w+14;hitClip=scroller;
    }
    const bool compact=scroller.h<435;
    const auto firstSetting=visible.size();
    if(!reduce&&tabArrival.active())translate((1-tabArrival.unit())*tabDirection*12,offsetY);
    groups::Stack rows;
    auto headingRow=[&](View title,int count,View detail={}){
        rows={count};
        Rect b{x+4,y,w-8,compact?29.f:39.f};
        auto reveal=motion(b);
        canvas.text(title,b,compact?17.f:20.f,title==L"Danger zone"?theme.red:theme.ink,715);
        if(!detail.empty())canvas.text(detail,b,compact?12.5f:14.f,theme.sub,540,Right);
        y=b.b()+(compact?2:5);
    };
    auto outline=[&](Rect r){
        auto sr=screen(r);
        return groups::clipEnds(rows.next(23,7),sr.y,sr.b(),scroller.y,scroller.b(),23);
    };
    auto row=[&](Action a,wchar_t ico,View title,View detail,View name,
                 std::optional<bool> toggleValue={},bool clear=false){
        bool on=toggleValue.value_or(false);
        Rect r{x,y,w,compact?47.f:detail.empty()?56.f:67.f};
        y=r.b()+3;
        auto ends=outline(r);
        if(screen(r).intersect(scroller).h<=0)return;
        auto reveal=motion(r,entryProgress(3));
        auto& n=node(a,r,name,on);
        n.connected=true;
        n.disabled=(a.type==A::Reduced&&systemReduced)||(a.type==A::GlassEnabled&&highContrast);
        if(toggleValue)n.status=on?L"On":L"Off";
        else n.status=detail;
        float hover=n.hover.unit(),p=n.press.unit();
        auto bg=mix(theme.low.alpha(.85f),theme.tint.alpha(.55f),n.color.unit()*.46f);
        const bool reset=a.type==A::ResetProfile;
        if(reset)bg=mix(theme.surface,theme.red,.09f);
        groupCell(r,ends,mix(bg,reset?theme.red:theme.ink,hover*.06f+p*.08f),&n,theme.ink);
        float indent=compact?49.f:58.f;
        auto iconInk=clear?theme.red:on?theme.accent:theme.sub;
        canvas.icon(ico,{x+4,r.y,indent-4,r.h},compact?20.f:23.f,iconInk,on);
        bool swatches=a.type==A::Dynamic&&dynamic;
        float width=w-indent-(toggleValue?84:58)-(swatches?65:0);
        bool single=detail.empty()||(compact&&!searching&&dest.settings==SettingsTab::General&&a.type!=A::TaskbarPlayer);
        canvas.text(title,{x+indent,single?r.y:r.cy()-23,width,single?r.h:25},compact?14.5f:16.f,reset?theme.red:theme.ink,640);
        if(!single)canvas.text(detail,{x+indent,r.cy()+2,width,compact?19.f:22.f},compact||w<550?12.5f:13.5f,theme.sub,500);
        if(swatches){
            int dot=0;
            for(auto color:{theme.tint,theme.alt,theme.accent}){
                float left=r.r()-130+15*dot++;
                canvas.circle(left,r.cy(),11,theme.surface);
                canvas.circle(left,r.cy(),9,color);
            }
        }
        if(toggleValue)toggle({r.r()-66,r.cy()-14,48,28},n);
        else canvas.icon(clear?ic::delete_:ic::chevron_right,{r.r()-51+2*hover,r.y,35,r.h},22,clear?theme.red:theme.sub);
    };
    auto level=[&](Action a,wchar_t icon,View label,View name,float value,float maximum,View unit){
        Rect b{x,y,w,compact?49.f:61.f};
        y=b.b()+3;
        auto ends=outline(b);
        if(screen(b).intersect(scroller).h<=0)return;
        auto reveal=motion(b,entryProgress(3));
        groupCell(b,ends,theme.low.alpha(.85f));
        float indent=compact?49.f:58.f;
        canvas.icon(icon,{x+4,b.y,indent-4,b.h},21,theme.sub);
        bool glass=a.type==A::GlassDim;
        float titleWidth=glass?std::clamp(w-indent-154.f,106.f,174.f):131.f;
        canvas.text(label,{x+indent,b.y,titleWidth,b.h},compact?14.5f:15.5f,theme.ink,620);
        Str readout=unit==L"%"?std::format(L"{}%",int(value)):value?std::format(L"{} {}",int(value),unit):Str(L"Off");
        auto chip=Rect{b.r()-84,b.cy()-15,69,30};
        if(!glass){
            canvas.box(chip,15,theme.high);
            canvas.text(readout,chip,14,theme.ink,650,Mid);
        }
        auto start=x+indent+titleWidth+(glass?18.f:8.f);
        auto end=glass?b.r()-27:chip.x-18;
        auto before=visible.size();
        slider(a,{start,b.y,end-start,b.h},name,value,0,maximum,theme.accent,theme.muted);
        if(visible.size()>before)visible.back()->status=readout;
    };
    auto tiles=[&](int index,int count,Action a,wchar_t icon,View title,View detail,View name){
        float width=(w-4)*.5f;
        Rect b{x+(index%2)*(width+4),y,width,compact?58.f:77.f};
        if(index%2)y=b.b()+4;
        auto reveal=motion(b,entryProgress(float(index+1)));
        auto& n=node(a,b,name);
        n.status=detail;n.connected=true;
        auto ink=index%2?theme.onAlt:theme.onTint;
        auto fill=index%2?theme.alt:theme.tint;
        float h=n.hover.unit(),p=n.press.unit();
        groupTile(b,groups::grid(index/2,index%2,count/2,2,24,8),mix(fill.alpha(.68f),ink,.06f*h+.07f*p),n,ink);
        canvas.icon(icon,{b.x+9,b.y,35,b.h},23,ink,true);
        bool sub=!compact&&!detail.empty();
        canvas.text(title,{b.x+51,sub?b.cy()-23:b.y,width-86,sub?26:b.h},w<610?14.5f:16.f,ink,680);
        if(sub)canvas.text(detail,{b.x+51,b.cy()+2,width-63,21},13,ink.alpha(.88f),510);
        canvas.icon(ic::arrow_forward,{b.r()-35+2*h,b.y,26,b.h},19,ink);
    };
    float gap=compact?10.f:18.f;
#if YADA_NEW_YEAR && YADA_FULL && !defined(NDEBUG)
    View trialLabel=welcome.trial?welcome.label():L"Try New Year remix";
    View trialDetail=welcome.trial?(welcome.stamp?L"Mixing Happy New Year with the current song":L"Preparing Deck B…"):
        L"Play a song first. Previewing keeps your 1 January welcome.";
    auto trialIcon=welcome.trial?ic::close:ic::play_arrow;
#endif
    if(searching){
        struct Match {
            int section;
            View title,detail,keywords;
            std::function<void()> draw;
        };
        auto matches=[&](int section,View title,View detail,View keywords){
            Str hay;
            hay.append(sections[section].title);hay.push_back(L' ');
            hay.append(title);hay.push_back(L' ');
            hay.append(detail);hay.push_back(L' ');
            hay.append(keywords);
            auto folded=searchKey(hay);
            for(const auto& token:tokens)if(!folded.contains(token))return false;
            return true;
        };
        std::vector<Match> hits;
        auto add=[&](int section,View title,View detail,View keywords,std::function<void()> draw){
            if(matches(section,title,detail,keywords))hits.push_back({section,title,detail,keywords,std::move(draw)});
        };
        auto addRow=[&](int section,Action a,wchar_t ico,View title,View detail,View name,View keywords,
                        std::optional<bool> toggleValue={},bool clear=false){
            add(section,title,detail,keywords,[&,a,ico,title,detail,name,toggleValue,clear]{
                row(a,ico,title,detail,name,toggleValue,clear);
            });
        };
        auto addLevel=[&](int section,Action a,wchar_t ico,View title,View name,View keywords,
                          float value,float maximum,View unit){
            add(section,title,{},keywords,[&,a,ico,title,name,value,maximum,unit]{
                level(a,ico,title,name,value,maximum,unit);
            });
        };
        // General
        addRow(0,{A::Nav,Id(Page::Accounts)},ic::person,L"YouTube Music account",
               account.signedIn()?View(account.channels[account.active].name):View(L"Sign in or manage accounts"),
               L"Manage YouTube Music accounts",L"account sign in login profile channel");
        addRow(0,{A::Setup,Guide::Restart},ic::auto_awesome,setupTitle,setupDetail,setupTitle,
               L"onboarding welcome first run tutorial wizard restart intro drawer setup");
        add(0,L"Appearance theme",L"System, Light or Dark",L"appearance theme mode color colour dark light system",[&]{
            Rect modes{x,y,w,44.f};
            if(screen(modes).intersect(scroller).h>0)themePicker(modes);
            y=modes.b()+4;
        });
        addRow(0,A::Dynamic,ic::palette,L"Album colours",L"Match the player to the current cover",
               L"Use colours from album art",L"dynamic palette color colour cover artwork",dynamic);
        addRow(0,A::GlassEnabled,ic::bubble_chart,L"Liquid Glass",highContrast?L"Managed by Windows":L"Use translucent surfaces",
               L"Use Liquid Glass",L"transparency materials",glassEnabled&&!highContrast);
        addRow(0,A::Reduced,ic::speed,L"Reduce motion",systemReduced?L"Managed by Windows":L"Limit movement and transitions",
               systemReduced?L"Reduced motion by Windows":L"Reduce motion",L"animation accessibility transition speed",reduce);
        addLevel(0,A::GlassDim,ic::bubble_chart,L"Liquid Glass dimming",L"Liquid Glass dimming in percent",
                 L"glass dimming brightness preview text icons transparency opacity",float(canvas.glassDim),100,L"%");
        addRow(0,A::CompactHome,ic::view_list,L"Compact Home",L"Fit more music in each personalised section",
               L"Compact sections on your personalised Home",L"home layout density compact sections",compactHome);
        addRow(0,A::StartInTray,ic::bedtime,L"Start in system tray",L"Open without showing the player",
               L"Start in system tray",L"startup background hidden window",startInTray);
        addRow(0,A::TaskbarPlayer,ic::music_note,L"Taskbar Now Playing",taskbarPlayer.status(),
               L"Taskbar Now Playing",L"windhawk shell taskbar mini player",taskbarEnabled);
        addRow(0,A::CloseToTray,ic::close,L"Close to system tray",L"Keep music playing when you close the window",
               L"Close to system tray",L"minimise minimize background exit",closeToTray);
        addRow(0,A::PlayOnStartup,ic::play_arrow,L"Play on startup",L"Resume your last song automatically",
               L"Play on startup",L"autoplay launch resume music",playOnStartup);
#if YADA_NEW_YEAR
        addRow(0,A::YearWelcome,ic::instant_mix,L"New Year welcome",L"Play a surprise song once on 1 January",
               L"New Year welcome",L"midnight Happy New Year ABBA January auto remix",welcome.enabled);
#if YADA_FULL && !defined(NDEBUG)
        addRow(0,A::YearPreview,trialIcon,trialLabel,trialDetail,trialLabel,L"try preview test New Year welcome ABBA remix");
#endif
#endif
        // Playback
#if YADA_FULL
        addRow(1,A::Devices,ic::headphones,L"Audio devices",L"Output, headphones and microphone",
               L"Audio devices",L"output speaker headphone mic microphone input wasapi device");
#else
        addRow(1,A::Devices,ic::headphones,L"Audio devices",L"Choose audio outputs",
               L"Audio devices",L"output speaker headphones wasapi device");
#endif
        addRow(1,A::Normalize,ic::graphic_eq,L"ReplayGain",L"Balance volume across tracks with loudness tags",
               L"Normalise volume with ReplayGain",L"normalize loudness volume balance audio",fx.normalize);
#if YADA_FULL
        addRow(1,{A::Nav,Id(Page::Remix),1},ic::graphic_eq,L"Sound Studio",L"EQ, bass and effects",
               L"Open Sound Studio",L"eq equalizer bass treble effect studio remix");
#else
        addRow(1,{A::Nav,Id(Page::Remix)},ic::graphic_eq,L"Equalizer",L"10 bands and 8 presets",
               L"Open equalizer",L"eq equalizer presets bass treble");
#endif
        addRow(1,A::Timer,ic::bedtime,L"Sleep timer",stopAt?L"Change or cancel":L"Off",
               stopAt?L"Change or cancel sleep timer":L"Sleep timer",L"sleep stop countdown bedtime timer");
        add(1,L"Streaming quality",L"Automatic, Data saver or High · YouTube Music",
            L"bitrate quality stream audio youtube music data saver high automatic",[&]{
            connected({x,y,w,44},{
                {{A::MusicQuality,0},ic::auto_awesome,L"Automatic",quality==yt::Quality::Automatic,Tone::Soft,true},
                {{A::MusicQuality,1},ic::cloud,L"Data saver",quality==yt::Quality::Economy,Tone::Soft,true},
                {{A::MusicQuality,2},ic::headphones,L"High",quality==yt::Quality::High,Tone::Soft,true}});
            y+=47;
        });
#if YADA_FULL
        addRow(1,{A::VideoMode,0},ic::slideshow,L"Show music videos",L"Play YouTube Music videos in Now Playing and lyrics",
               L"Show YouTube Music videos",L"video mv clip youtube music image cover now playing lyrics playback",videoEnabled);
#endif
        addRow(1,A::AutoplayRadio,ic::radio,L"Autoplay related music",L"Start a radio station when the queue ends",
               L"Start song radio and autoplay related music",L"radio autoplay queue related continue",autoplayRadio);
        // Library
        addRow(2,A::ManageFolders,ic::folder_open,L"Music folders",L"Add or remove folders",
               L"Manage music folders",L"manage folders remove local directories");
        addRow(2,A::Import,ic::library_add,L"Add music",L"Files, folders or links",
               L"Add music from files, folders or links",L"import local files folders songs links");
        addRow(2,{A::MusicWeb,0},ic::download,L"Downloads",L"YouTube Music",
               L"Downloads in YouTube Music",L"offline download youtube music");
        addRow(2,{A::Nav,Id(Page::Bookmarks)},ic::bookmark,L"Audio bookmarks",L"Saved moments",
               L"Audio bookmarks",L"bookmark saved moment timestamp");
        addRow(2,{A::Nav,Id(Page::Stats)},ic::bar_chart,L"Listening stats",L"Plays, songs and likes",
               L"Listening stats",L"stats statistics plays history likes");
        addRow(2,{A::Nav,Id(Page::Duplicates)},ic::library_music,L"Find duplicate songs",
               L"Review matching tracks in your library",L"Find duplicate songs",L"duplicate cleanup matching library");
        addRow(2,A::OnlineSuggestions,ic::manage_search,L"Search suggestions",L"Show YouTube Music results as you type",
               L"YouTube Music typing suggestions",L"autocomplete search typing youtube music",onlineSuggestions);
        addRow(2,A::SyncSources,ic::cloud,L"Sync lyrics",L"Allow additional online lyric services",
               L"Sync lyrics",L"online synced lrc lyrics service",syncSources);
        Str lyricDefaultDetail=L"Default · "+Str(lyricSourceName(lyricDefault));
        addRow(2,A::LyricSources,ic::lyrics,L"Lyrics sources",lyricDefaultDetail,
               L"Lyrics sources",L"provider default lrclib lyrics");
        add(2,L"Lyrics list theme",L"Classic or Apple Music",L"classic apple music lyrics theme fullscreen",[&]{
            lyricThemePicker({x,y,w,44});
            y+=47;
        });
        addRow(2,{A::Nav,Id(Page::Lyrics)},ic::open_in_full,L"Open lyrics list",L"View synced lyrics",
               L"Open lyrics list",L"lyrics fullscreen list");
        // Privacy
        addRow(3,A::SaveSearches,ic::manage_search,L"Save searches",L"Keep new searches in your recent list",
               L"Save new searches on this device",L"recent history privacy search",saveSearches);
        addRow(3,A::ForgetSearch,ic::search,L"Clear recent searches",L"Remove saved queries from this device",
               L"Clear recent searches on this device",L"delete remove erase history query privacy",{},true);
        addRow(3,A::ClearHistory,ic::history,L"Clear listening history",L"Reset play counts and recent activity",
               L"Clear listening history on this device",L"delete reset play counts activity privacy",{},true);
        addLevel(3,A::Cache,ic::storage,L"Cache limit",L"Cache limit in MB",
                 L"storage disk size mb limit cache",float(cacheMb),256,L"MB");
        addRow(3,A::ClearCache,ic::cleaning_services,L"Clear online cache",L"Remove cached lyrics, pages and artwork",
               L"Clear cached lyrics, pages and artwork",L"delete clean remove cache artwork lyrics",{},true);
        addRow(3,A::ResetProfile,ic::error,resetTitle,resetDetail,resetTitle,
               L"danger zone dangerous erase delete all data factory reset privacy xóa toàn bộ dữ liệu",{},true);
        // About
        addRow(4,{A::SettingsSection,Id(SettingsTab::About)},ic::info,
               YADA_LYRIC_EFFECTS?L"YadaMusic Full":L"YadaMusic Lite",L"Version " YADA_APP_VERSION,
               L"About YadaMusic",L"about version update edition windows");
        addRow(4,A::Project,ic::public_,L"Project on GitHub",L"Source code, releases and issue tracker",
               L"Project on GitHub",L"github source code issue release");
        addRow(4,A::Notices,ic::library_books,L"Open-source licences",L"GPLv3 and third-party notices · Opens a text file",
               L"Open-source licences",L"license licence gpl credits third party");
        if(!updates::root().empty()){
            addRow(4,A::AutoUpdate,ic::sync,L"Automatic updates",L"Check every 6 hours, even in the tray. Apply on next start",
                   L"Automatic updates",L"auto update download",updates::automatic());
            addRow(4,A::CheckUpdate,ic::refresh,L"Check for updates",L"Download changed files only",
                   L"Check for updates",L"latest version release");
        }
        if(hits.empty()){
            Rect area{x,y+std::max(16.f,(scroller.h-180.f)*.32f),w,160};
            canvas.icon(ic::search,{area.cx()-24,area.y,48,48},38,theme.sub.alpha(.72f));
            canvas.text(L"No matching settings",{area.x,area.y+58,area.w,30},18,theme.ink,690,Mid);
            canvas.text(L"Try another keyword or clear your search.",{area.x,area.y+88,area.w,24},14,theme.sub,510,Mid);
            pill(A::ClearSearch,{area.cx()-68,area.y+122,136,38},ic::close,L"Clear search",theme.tint,theme.onTint,false,13.5f);
            y=area.b()+16;
        }else{
            for(size_t i=0;i<hits.size();){
                int sec=hits[i].section;
                size_t end=i;
                while(end<hits.size()&&hits[end].section==sec)++end;
                headingRow(sections[sec].title,int(end-i));
                for(size_t j=i;j<end;++j)hits[j].draw();
                y+=gap;
                i=end;
            }
        }
    }else switch(dest.settings){
    case SettingsTab::General:{
        Rect card{x,y,w,compact?100.f:136.f};
        if(screen(card).b()>scroller.y)accountCard(card,compact);
        y=card.b()+gap;
        rows={1};
        row({A::Setup,Guide::Restart},ic::auto_awesome,setupTitle,setupDetail,setupTitle);
        y+=gap;
        headingRow(L"Appearance",5);
        Rect modes{x,y,w,compact?40.f:std::clamp(scroller.h*.19f,102.f,134.f)};
        if(screen(modes).intersect(scroller).h>0)themePicker(modes);
        y=modes.b()+(compact?6:12);
        row(A::Dynamic,ic::palette,L"Album colours",L"Match the player to the current cover",L"Use colours from album art",dynamic);
        row(A::GlassEnabled,ic::bubble_chart,L"Liquid Glass",highContrast?L"Managed by Windows":L"Use translucent surfaces",
            L"Use Liquid Glass",glassEnabled&&!highContrast);
        row(A::Reduced,ic::speed,L"Reduce motion",systemReduced?L"Managed by Windows":L"Limit movement and transitions",
            systemReduced?L"Reduced motion by Windows":L"Reduce motion",reduce);
        level(A::GlassDim,ic::bubble_chart,L"Liquid Glass dimming",L"Liquid Glass dimming in percent",float(canvas.glassDim),100,L"%");
        row(A::CompactHome,ic::view_list,L"Compact Home",L"Fit more music in each personalised section",
            L"Compact sections on your personalised Home",compactHome);
        y+=gap;
#if YADA_NEW_YEAR && YADA_FULL && !defined(NDEBUG)
        headingRow(L"Startup and closing",6);
#else
        headingRow(L"Startup and closing",4+YADA_NEW_YEAR);
#endif
        row(A::StartInTray,ic::bedtime,L"Start in system tray",L"Open without showing the player",
            L"Start in system tray",startInTray);
        row(A::TaskbarPlayer,ic::music_note,L"Taskbar Now Playing",taskbarPlayer.status(),
            L"Taskbar Now Playing",taskbarEnabled);
        row(A::CloseToTray,ic::close,L"Close to system tray",L"Keep music playing when you close the window",
            L"Close to system tray",closeToTray);
        row(A::PlayOnStartup,ic::play_arrow,L"Play on startup",L"Resume your last song automatically",
            L"Play on startup",playOnStartup);
#if YADA_NEW_YEAR
        row(A::YearWelcome,ic::instant_mix,L"New Year welcome",L"Play a surprise song once on 1 January",
            L"New Year welcome",welcome.enabled);
#if YADA_FULL && !defined(NDEBUG)
        row(A::YearPreview,trialIcon,trialLabel,trialDetail,trialLabel);
#endif
#endif
    }break;
    case SettingsTab::Playback:{
        pill(A::Devices,{x+w-158,y,156,compact?29.f:36.f},ic::headphones,L"Audio devices",theme.tint,theme.onTint,false,13);
        headingRow(L"Sound",1);
        row(A::Normalize,ic::graphic_eq,L"ReplayGain",L"Balance volume across tracks with loudness tags",
            L"Normalise volume with ReplayGain",fx.normalize);
        y+=gap;
#if YADA_FULL
        tiles(0,2,{A::Nav,Id(Page::Remix),1},ic::graphic_eq,L"Sound Studio",L"EQ, bass and effects",L"Open Sound Studio");
#else
        tiles(0,2,{A::Nav,Id(Page::Remix)},ic::graphic_eq,L"Equalizer",L"10 bands and 8 presets",L"Open equalizer");
#endif
        tiles(1,2,A::Timer,ic::bedtime,L"Sleep timer",stopAt?L"Change or cancel":L"Off",stopAt?L"Change or cancel sleep timer":L"Sleep timer");
        y+=gap;
        headingRow(L"Streaming quality",1,L"YouTube Music");
        connected({x,y,w,44},{
            {{A::MusicQuality,0},ic::auto_awesome,L"Automatic",quality==yt::Quality::Automatic,Tone::Soft,true},
            {{A::MusicQuality,1},ic::cloud,L"Data saver",quality==yt::Quality::Economy,Tone::Soft,true},
            {{A::MusicQuality,2},ic::headphones,L"High",quality==yt::Quality::High,Tone::Soft,true}});
        y+=52;
#if YADA_FULL
        rows={2};
        row({A::VideoMode,0},ic::slideshow,L"Show music videos",L"Play YouTube Music videos in Now Playing and lyrics",
            L"Show YouTube Music videos",videoEnabled);
#else
        rows={1};
#endif
        row(A::AutoplayRadio,ic::radio,L"Autoplay related music",L"Start a radio station when the queue ends",
            L"Start song radio and autoplay related music",autoplayRadio);
    }break;
    case SettingsTab::Library:
        headingRow(L"Music library",2);
        tiles(0,4,A::Import,ic::library_add,L"Add music",L"Files, folders or links",L"Add music from files, folders or links");
        tiles(1,4,{A::MusicWeb,0},ic::download,L"Downloads",L"YouTube Music",L"Downloads in YouTube Music");
        tiles(2,4,{A::Nav,Id(Page::Bookmarks)},ic::bookmark,L"Audio bookmarks",L"Saved moments",L"Audio bookmarks");
        tiles(3,4,{A::Nav,Id(Page::Stats)},ic::bar_chart,L"Listening stats",L"Plays, songs and likes",L"Listening stats");
        y+=5;
        row(A::ManageFolders,ic::folder_open,L"Music folders",L"Add or remove folders",L"Manage music folders");
        row({A::Nav,Id(Page::Duplicates)},ic::library_music,L"Find duplicate songs",L"Review matching tracks in your library",L"Find duplicate songs");
        y+=gap;
        headingRow(L"Search and lyrics",3);
        row(A::OnlineSuggestions,ic::manage_search,L"Search suggestions",L"Show YouTube Music results as you type",
            L"YouTube Music typing suggestions",onlineSuggestions);
        row(A::SyncSources,ic::cloud,L"Sync lyrics",L"Allow additional online lyric services",
            L"Sync lyrics",syncSources);
        row(A::LyricSources,ic::lyrics,L"Lyrics sources",L"Default · "+Str(lyricSourceName(lyricDefault)),L"Lyrics sources");
        y+=gap;
        pill({A::Nav,Id(Page::Lyrics)},{x+w-155,y,155,compact?29.f:36.f},ic::open_in_full,L"Open lyrics list",theme.tint,theme.onTint,false,13);
        headingRow(L"Lyrics list theme",1);
        lyricThemePicker({x,y,w,44});
        y+=47;
        break;
    case SettingsTab::Privacy:
        headingRow(L"History",3,L"On this device");
        row(A::SaveSearches,ic::manage_search,L"Save searches",L"Keep new searches in your recent list",L"Save new searches on this device",saveSearches);
        row(A::ForgetSearch,ic::search,L"Clear recent searches",L"Remove saved queries from this device",L"Clear recent searches on this device",{},true);
        row(A::ClearHistory,ic::history,L"Clear listening history",L"Reset play counts and recent activity",L"Clear listening history on this device",{},true);
        y+=gap;
        headingRow(L"Storage",2);
        level(A::Cache,ic::storage,L"Cache limit",L"Cache limit in MB",float(cacheMb),256,L"MB");
        row(A::ClearCache,ic::cleaning_services,L"Clear online cache",L"Remove cached lyrics, pages and artwork",
            L"Clear cached lyrics, pages and artwork",{},true);
        y+=gap;
        headingRow(L"Danger zone",1,L"Cannot be undone");
        row(A::ResetProfile,ic::error,resetTitle,resetDetail,resetTitle,{},true);
        break;
    case SettingsTab::About:
        aboutPage(x,y,w,compact);
        if(!updates::root().empty()){
            y+=gap;
            headingRow(L"Updates",2,YADA_LYRIC_EFFECTS?L"Full":L"Lite");
            row(A::AutoUpdate,ic::sync,L"Automatic updates",L"Check every 6 hours, even in the tray. Apply on next start",
                L"Automatic updates",updates::automatic());
            row(A::CheckUpdate,ic::refresh,L"Check for updates",L"Download changed files only",L"Check for updates");
        }
        break;
    }
    endScroll(y);
    // Scrolled-out controls are absent from the tab order. Reveal a neighbour
    // on each side of newly focused settings, including focus set through UIA.
    int activeKey=keyboard&&!modal?focus:0;
    if(!previewScope&&std::exchange(settingsFocus,activeKey)!=activeKey&&activeKey){
        for(size_t i=firstSetting;i<visible.size();++i)if(visible[i]->key==activeKey){
            auto b=visible[i]->unclipped;
            float above=b.y-scroller.y,below=scroller.b()-b.b();
            float room=std::min(96.f,(scroller.h-b.h)*.5f);
            if(above<room)setScroll(scroll.get()+above-room,false);
            else if(below<room)setScroll(scroll.get()+room-below,false);
            break;
        }
    }
}
void App::stats(){
    heading(L"Listening stats",ic::arrow_back);
    if(grouping){empty(ic::bar_chart,L"Counting plays…",{});return;}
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
    constexpr float stride=67;
    auto& rows=marks.rows();
    int count=int(rows.size());
    int first=std::clamp(int(-offsetY/stride),0,count);
    for(int index=first;index<count;++index){
        Rect r{x,y+index*stride,w,64};
        auto sr=screen(r);
        if(sr.y>=scroller.b())break;
        if(sr.b()<=scroller.y)continue;
        auto [id,slot,time]=rows[index];
        auto t=song(id);if(!t)continue;
        auto outline=groups::clipEnds(groups::ends(index,count,22,6),sr.y,sr.b(),scroller.y,scroller.b(),22);
        auto bookmarkMotion=motion(r);
        auto& n=node({A::Bookmarks,id,slot},r,t->title);
        LiftOrigin origin(*this,n);
        groupCell(r,outline,theme.low,&n,theme.ink);
        albumCard(n,id,{}, {x+9,r.y+8,46,46},12,0);
        canvas.text(t->title,{x+69,r.y,w-223,62},16,theme.ink,640);
        canvas.text(timeText(time),{r.r()-141,r.y,73,62},14,theme.accent,620,Right);
        button({A::DeleteBookmark,id,slot},{r.r()-50,r.y+10,41,41},ic::close,L"Remove bookmark",{},theme.sub);
    }
    endScroll(y+count*stride);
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
