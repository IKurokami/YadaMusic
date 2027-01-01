#include "art.h"
#include "ui/app.h"
#include "ui/updates.h"
#include "plugins/views.h"

namespace pm::spotifyui {
bool statsSpotify();
void setInlineDispatch(int mode);
}
namespace pm {
namespace {
struct Section {
    View title,description,accessible;
    wchar_t icon;
};
constexpr Section sections[]={
    {L"General",L"Account and Windows",L"General settings",ic::settings},
    {L"Playback",L"Sound and streaming",L"Playback settings",ic::play_circle},
    {L"Library",L"Files and activity",L"Library settings",ic::folder},
    {L"Lyrics",L"Sources and display",L"Lyrics settings",ic::lyrics},
    {L"Themes",L"Appearance and motion",L"Themes",ic::palette},
    {L"Privacy",L"History and storage",L"Privacy settings",ic::lock},
    {L"About",L"Version and licences",L"About YadaMusic and shortcuts",ic::info}
};
static_assert(std::size(sections)==size_t(SettingsTab::About)+1);
constexpr View setupTitle=L"Run setup again";
constexpr View setupDetail=L"Review appearance, sign-in, music folders and audio devices";
constexpr View resetTitle=L"Delete all app data";
constexpr View resetDetail=L"Sign out and reset YadaMusic on this PC";

// The grooves and reflections are static. Only the short page entrance moves the record.
void settingsVinyl(Canvas& c,const Theme& theme,Rect disc,float enter){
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
    float radius=canvas.bigSur?15.f:compact?22.f:28.f;
    if(canvas.bigSur)canvas.box(card,radius,theme.low);
    else canvas.gradient(card,radius,theme.tint.alpha(.86f),mix(theme.tint,theme.alt,.57f).alpha(.72f));
    canvas.mask(card,radius);
    const bool stacked=who&&card.w<640;
    float size=std::min(card.h*1.45f,std::max(96.f,card.w-(who?495.f:402.f)));
    Rect record{card.r()-size*.95f,stacked?avatar.cy()-size*.5f:card.cy()-size*.47f,size,size};
    record.x+=38*(1-enter);
    settingsVinyl(canvas,theme,record,enter);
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
    if(area.h<70||canvas.bigSur){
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
    const bool apple=appleLyrics()||lyricTheme==LyricTheme::AppleMusic;
    connected(area,{
        {{A::LyricTheme,Id(LyricTheme::Classic)},ic::view_list,L"Classic",!apple,Tone::Soft,true},
        {{A::LyricTheme,Id(LyricTheme::AppleMusic)},ic::album,L"Apple Music",apple,Tone::Soft,true}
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
        canvas.mask(hero,canvas.bigSur?11:30);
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
        canvas.box(badge,canvas.bigSur?6:14,theme.accent);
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
        if(canvas.bigSur)canvas.icon(icon,mark,23,theme.accent,true);
        else{
            canvas.form(mark,index?theme.alt:theme.tint,index?shape::Form::Cookie:shape::Form::SoftSquare,1,-9);
            canvas.icon(icon,mark,22,index?theme.onAlt:theme.onTint,true);
        }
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
        animatedIcon(n,icon,{x+13,y,44,b.h},23,theme.accent,canvas.bigSur);
        canvas.text(name,{x+68,b.cy()-23,w-120,25},16,theme.ink,655);
        canvas.text(detail,{x+68,b.cy()+2,w-120,22},w<560?12.5f:13.5f,theme.sub,500);
        animatedIcon(n,ic::open_in_new,{b.r()-51+2*h,y,35,b.h},21,theme.accent);
        y=b.b()+3;
    };
    link(A::Project,0,ic::public_,L"Project on GitHub",L"Source code, releases and issue tracker");
    link(A::Notices,1,ic::library_books,L"Open-source licences",L"GPLv3 and third-party notices · Opens a text file");
}

void App::preferences(){
    const bool shortPage=pageContent().h<553;
    const bool sidebarNav=!canvas.bigSur&&mainRect.w>=1020&&mainRect.h>=554;
    const float margin=mainRect.w<640?18.f:26.f;
    float w=std::min(1240.f,mainRect.w-2*margin),x=mainRect.cx()-w*.5f;
    float y=pageContent().y+(shortPage?11.f:18.f);
    const bool mac=canvas.bigSur;
    Rect searchBox;
    if(mac){
        y=pageContent().y+6;
        heading(L"Settings",ic::chevron_left);
        button(A::Shortcuts,{x,y,34,32},ic::keyboard,L"Keyboard shortcuts",{},theme.sub,20);
        auto tabTitle=settingsQuery.empty()?sections[size_t(dest.settings)].title:View(L"Search");
        canvas.text(tabTitle,{mainRect.cx()-64,y,128,32},15,theme.ink,680,Mid);
        float sw=std::min(196.f,w*.5f-69);
        searchBox={x+w-sw,y,sw,32};
        y+=38;
    }else{
        barBack=true;
        barTools=Tools::Shortcuts;
        const bool inlineSearch=w>=430;
        canvas.text(L"Settings",{x,y-3,w,46},shortPage?25.f:28.f,theme.ink,755,Left,0,false,-.6f);
        if(inlineSearch){
            float sw=std::min(360.f,w-160);
            searchBox={x+w-sw,y,sw,40};
            y+=shortPage?50:57;
        }else{
            y+=shortPage?48:52;
            searchBox={x,y,w,shortPage?38.f:40.f};
            y+=searchBox.h+(shortPage?8:11);
        }
    }
    const bool searchActive=!modal&&!searchFocus&&typing;
    auto& searchField=node({A::Field,99},searchBox,L"Search settings");
    searchField.edit=true;
    canvas.box(searchBox,canvas.bigSur?10:searchBox.h*.5f,theme.low.alpha(.92f));
    if(searchActive||(keyboard&&focus==searchField.key))
        focusLayer(searchBox,canvas.bigSur?10:searchBox.h*.5f,theme.accent,1.5f);
    animatedIcon(searchField,ic::search,{searchBox.x+6,searchBox.y,34,searchBox.h},20,theme.sub);
    Rect searchText{searchBox.x+42,searchBox.y,searchBox.w-42-(settingsQuery.empty()?16.f:38.f),searchBox.h};
    if(settingsQuery.empty())
        canvas.text(mac&&searchBox.w<178?L"Search":L"Search settings…",searchText.move(2,0),14.5f,theme.sub);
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
    const float navHeight=mac?54.f:sidebarNav?std::min(70.f,(mainRect.b()-y-10)/std::size(sections)-4):shortPage?40.f:46.f;
    const float cell=mac?std::min(83.f,w/std::size(sections)):sidebarNav?rail:(w-3*(std::size(sections)-1))/std::size(sections);
    const float tabX=mainRect.cx()-cell*std::size(sections)*.5f;
    for(size_t i=0;i<std::size(sections);i++){
        const auto& s=sections[i];
        Rect box=sidebarNav?Rect{x,y+(navHeight+4)*i,cell,navHeight}:Rect{x+(cell+3)*i,y,cell,navHeight};
        if(mac)box={tabX+i*cell,y,cell,navHeight};
        bool selected=!searching&&i==size_t(dest.settings);
        auto& n=node({A::SettingsSection,i},box,s.accessible,selected);
        n.connected=true;
        float u=n.color.unit(),p=n.press.unit(),over=n.hover.unit();
        auto ink=mix(theme.sub,theme.onTint,u);
        auto bg=mix(theme.low.alpha(.78f),theme.tint.alpha(.92f),u);
        auto ends=groups::ends(int(i),int(std::size(sections)),sidebarNav?24.f:navHeight*.5f,8);
        if(mac){
            n.hideTooltip=true;
            auto face=box.center(box.w-4,box.h-2);
            ink=mix(theme.sub,theme.accent,u);
            canvas.box(face,9,mix(theme.ink.alpha(.05f*over+.09f*p),theme.accent.alpha(.12f+.04f*p),u));
            state(n,face,9,theme.accent,false);
            animatedIcon(n,s.icon,{box.x,y+4,cell,25},23,ink,selected);
            canvas.text(s.title,{box.x,y+29,cell,20},cell<68?11.5f:12.5f,ink,selected?650:530,Mid);
            continue;
        }
        groupCell(box,ends,mix(bg,ink,.065f*over+.065f*p),&n,ink,sidebarNav);
        if(sidebarNav){
            animatedIcon(n,s.icon,{box.x+12,box.y,34,box.h},23,ink,n.selected);
            canvas.text(s.title,{box.x+55,box.cy()-24,cell-66,26},17,ink,690);
            canvas.text(s.description,{box.x+55,box.cy()+2,cell-64,22},13,ink,510);
        }else{
            bool icons=w>=740;
            float font=w<480?11.f:w<595?12.5f:14.f;
            int weight=650;
            float label=canvas.text(s.title,{0,0,180,32},font,{},weight);
            auto line=box.center(label+3,navHeight).move(icons?12.f:0.f,p-over);
            if(icons)animatedIcon(n,s.icon,{line.x-25,line.y,20,line.h},19,ink,n.selected);
            canvas.text(s.title,line,font,ink,weight,Mid);
        }
        if(u>.01f){
            auto indicator=sidebarNav?Rect{box.x+3,box.cy()-13,4,26}:Rect{box.cx()-16,box.b()-5,32,3};
            canvas.box(indicator,2,theme.accent.alpha(u));
        }
    }
    if(mac){
        y+=navHeight+7;
        canvas.box({mainRect.x,y,mainRect.w,1},0,theme.ink.alpha(.095f));
        w=std::min(w,630.f);x=mainRect.cx()-w*.5f;y+=1;
    }else if(sidebarNav){x+=rail+22;w-=rail+22;}
    else y+=navHeight+(shortPage?8:12);
    beginScroll(y);
    if(sidebarNav){
        scroller.x=x-6;scroller.w=w+14;hitClip=scroller.intersect(pageContent());
    }
    const bool compact=scroller.h<435;
    if(mac)y+=14;
    const auto firstSetting=visible.size();
    if(!reduce&&tabArrival.active())translate((1-tabArrival.unit())*tabDirection*12,offsetY);
    groups::Stack rows;
    const auto settingsTop=y;
    auto headingRow=[&](View title,int count,View detail={}){
        rows={count};
        if(mac){
            if(y>settingsTop)canvas.box({x,y-6,w,1},0,theme.ink.alpha(.09f));
            Rect head{x+8,y,w-16,27};
            canvas.text(title,head,13.5f,title==L"Danger zone"?theme.red:theme.ink,680);
            if(!detail.empty())canvas.text(detail,head,12.5f,theme.sub,480,Right);
            y+=30;
            return;
        }
        Rect b{x+4,y,w-8,compact?28.f:33.f};
        auto reveal=motion(b);
        canvas.text(title,b,compact?16.f:18.f,title==L"Danger zone"?theme.red:theme.ink,715);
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
        Rect r{x,y,w,mac?(detail.empty()?32.f:46.f):compact?47.f:detail.empty()?48.f:57.f};
        y=r.b()+(mac?1:3);
        auto ends=outline(r);
        if(screen(r).intersect(scroller).h<=0)return;
        auto reveal=motion(r,entryProgress(3));
        auto& n=node(a,r,name,on);
        n.connected=true;
        n.disabled=(a.type==A::GlassEnabled&&highContrast);
        if(toggleValue)n.status=on?L"On":L"Off";
        else n.status=detail;
        float hover=n.hover.unit(),p=n.press.unit();
        auto bg=mix(theme.low.alpha(.85f),theme.tint.alpha(.55f),n.color.unit()*.46f);
        const bool reset=a.type==A::ResetProfile;
        if(mac){
            auto ink=clear?theme.red:theme.ink;
            auto left=x+38;
            state(n,r,7,ink,false);
            if(toggleValue){
                Rect check{x+10,r.y+6,16,16};
                const float u=n.color.unit();
                auto base=mix(theme.high,theme.accent,u);
                canvas.gradient(check,4,mix(base,theme.surface,.15f),base,true);
                if(u>0)canvas.icon(ic::check,check,15,theme.onAccent.alpha(u),true);
            }else{
                animatedIcon(n,ico,{x+7,r.y+2,22,24},18,clear?theme.red:theme.accent,true);
                animatedIcon(n,ic::chevron_right,{r.r()-29+hover,r.y,20,r.h},16,theme.sub);
            }
            canvas.text(title,{left,r.y+2,w-75,23},14,ink,540);
            if(!detail.empty())canvas.text(detail,{left,r.y+23,w-75,20},12.5f,theme.sub,460);
            return;
        }
        if(reset)bg=mix(theme.surface,theme.red,.09f);
        groupCell(r,ends,mix(bg,reset?theme.red:theme.ink,hover*.06f+p*.08f),&n,theme.ink);
        float indent=compact?49.f:58.f;
        auto iconInk=clear?theme.red:on?theme.accent:theme.sub;
        animatedIcon(n,ico,{x+4,r.y,indent-4,r.h},compact?20.f:23.f,iconInk,on);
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
        else animatedIcon(n,clear?ic::delete_:ic::chevron_right,{r.r()-51+2*hover,r.y,35,r.h},22,clear?theme.red:theme.sub);
    };
    auto level=[&](Action a,wchar_t icon,View label,View name,float value,float maximum,View unit){
        Rect b{x,y,w,mac?61.f:compact?49.f:54.f};
        y=b.b()+3;
        auto ends=outline(b);
        if(screen(b).intersect(scroller).h<=0)return;
        auto reveal=motion(b,entryProgress(3));
        if(mac){
            const auto text=unit==L"%"?std::format(L"{}%",int(value)):value?std::format(L"{} {}",int(value),unit):Str(L"Off");
            const float start=x+std::min(201.f,w*.42f);
            canvas.text(label,{x+38,b.y,start-x-45,b.h},13.5f,theme.ink,540);
            auto count=visible.size();
            bool inThumb=a.type==A::GlassDim;
            slider(a,{start,b.y,b.r()-start-(inThumb?30:92),b.h},name,value,0,maximum,theme.accent,theme.muted);
            if(visible.size()>count)visible.back()->status=text;
            if(!inThumb)canvas.text(text,{b.r()-83,b.y,73,b.h},13.f,theme.sub,510,Right);
            return;
        }
        groupCell(b,ends,theme.low.alpha(.85f));
        float indent=compact?49.f:58.f;

        bool glass=a.type==A::GlassDim;
        float titleWidth=glass?std::clamp(w-indent-154.f,106.f,174.f):131.f;
        canvas.text(label,{x+indent,b.y,titleWidth,b.h},compact?14.5f:15.5f,theme.ink,620);
        Str readout=unit==L"%"?std::format(L"{}%",int(value)):value?std::format(L"{} {}",int(value),unit):Str(L"Off");
        auto chip=Rect{b.r()-84,b.cy()-15,69,30};
        if(!glass){
            canvas.box(chip,canvas.bigSur?7:15,theme.high);
            canvas.text(readout,chip,14,theme.ink,650,Mid);
        }
        auto start=x+indent+titleWidth+(glass?18.f:8.f);
        auto end=glass?b.r()-27:chip.x-18;
        auto before=visible.size();
        slider(a,{start,b.y,end-start,b.h},name,value,0,maximum,theme.accent,theme.muted);
        if(visible.size()>before){
            visible.back()->status=readout;
            animatedIcon(*visible.back(),icon,{x+4,b.y,indent-4,b.h},21,theme.sub);
        }
    };
    float gap=mac?15.f:compact?10.f:18.f;
#if YADA_NEW_YEAR && YADA_FULL && !defined(NDEBUG)
    View trialLabel=welcome.trial?welcome.label():L"Try New Year remix";
    View trialDetail=welcome.trial?(welcome.stamp?L"Mixing Happy New Year with the current song":L"Preparing Deck B…"):
        L"Play a song first. Previewing keeps your 1 January welcome.";
    auto trialIcon=welcome.trial?ic::close:ic::play_arrow;
#endif
    // Search and navigation share the same rows, state and commands.
    // Draw matches as we visit them so no transient text outlives its row.
    View section,groupName;
    bool firstMatch=true;
    auto show=[&](SettingsTab tab){
        section=sections[size_t(tab)].title;
        groupName={};firstMatch=true;
        return searching||dest.settings==tab;
    };
    auto group=[&](View name,int count,View detail={}){
        groupName=name;
        if(searching)return;
        if(y>settingsTop)y+=gap;
        headingRow(name,count,detail);
    };
    auto matches=[&](View title,View detail,View keywords){
        if(!searching)return true;
        Str hay;
        for(auto term:{section,groupName,title,detail,keywords}){hay.append(term);hay.push_back(L' ');}
        auto folded=searchKey(hay);
        for(const auto& token:tokens)if(!folded.contains(token))return false;
        if(firstMatch){
            if(y>settingsTop)y+=gap;
            headingRow(section,0);
            firstMatch=false;
        }
        rows={1};
        return true;
    };
    auto addRow=[&](Action a,wchar_t ico,View title,View detail,View name,View keywords,
                    std::optional<bool> toggleValue={},bool clear=false){
        if(matches(title,detail,keywords))row(a,ico,title,detail,name,toggleValue,clear);
    };
    auto addLevel=[&](Action a,wchar_t ico,View title,View name,View keywords,
                      float value,float maximum,View unit){
        if(matches(title,{},keywords))level(a,ico,title,name,value,maximum,unit);
    };
    auto add=[&](View title,View detail,View keywords,auto draw){
        if(matches(title,detail,keywords))draw();
    };
    if(show(SettingsTab::General)){
        if(searching){
            addRow({A::Nav,Id(Page::Accounts)},ic::person,L"YouTube Music account",
                   account.signedIn()?View(account.channels[account.active].name):View(L"Sign in or manage accounts"),
                   L"Manage YouTube Music accounts",L"account sign in login profile channel");
        }else if(mac){
            group(L"YouTube Music",1);
            auto who=account.signedIn()?&account.channels[account.active]:nullptr;
            auto text=who?View(account.channels[account.active].name):View(L"Guest");
            canvas.text(text,{x+8,y,w-323,36},13.5f,theme.sub);
            Rect actions{x+w-308,y,308,36};
            connected(actions,{
                {A::MusicWebSignIn,0,who?L"Add account":L"Sign in to YouTube Music",false,Tone::Filled,true,1.2f,accountBusy},
                {{A::Nav,Id(Page::Accounts)},0,L"Manage accounts",false,Tone::Surface,true}},false,13.f);
            y+=39;
            if(who){
                row({A::MusicAccount,Id(yt::Action::SignOut)},ic::logout,L"Sign out",who->name,L"Sign out");
            }
        }else{
            Rect card{x,y,w,compact?100.f:136.f};
            if(screen(card).b()>scroller.y)accountCard(card,compact);
            y=card.b();
        }
        group(L"Setup",spotifyActive()?2:1);
        addRow({A::Setup,Guide::Restart},ic::auto_awesome,setupTitle,setupDetail,setupTitle,
               L"onboarding welcome first run tutorial wizard restart intro drawer setup");
        if(spotifyActive())
            addRow({A::Spotify,Id(spotifyui::Op::OpenHub),int(spotifyui::HubTab::Settings)},
                   plugins::views::spotifySymbol,L"Spotify",
                   L"Explicit content, autoplay, listening and profile visibility",
                   L"Spotify settings",
                   L"spotify account explicit autoplay privacy listening activity profile");
        group(L"Startup and closing",3);
        addRow(A::StartInTray,ic::bedtime,L"Start in system tray",L"Open without showing the player",
               L"Start in system tray",L"startup background hidden window",startInTray);
        addRow(A::PlayOnStartup,ic::play_arrow,L"Play on startup",L"Resume your last song automatically",
               L"Play on startup",L"autoplay launch resume music",playOnStartup);
        addRow(A::CloseToTray,ic::close,L"Close to system tray",L"Keep music playing when you close the window",
               L"Close to system tray",L"minimise minimize background exit",closeToTray);
        group(L"Windows taskbar",1);
        addRow(A::TaskbarPlayer,ic::music_note,L"Taskbar Now Playing",taskbarPlayer.status(),
               L"Taskbar Now Playing",L"windhawk shell taskbar mini player",taskbarEnabled);
    }
    if(show(SettingsTab::Playback)){
        group(L"Sound",3);
#if YADA_FULL
        addRow(A::Devices,ic::headphones,L"Audio devices",L"Output, headphones and microphone",
               L"Audio devices",L"output speaker headphone mic microphone input wasapi device");
#else
        addRow(A::Devices,ic::headphones,L"Audio devices",L"Choose audio outputs",
               L"Audio devices",L"output speaker headphones wasapi device");
#endif
        addRow(A::Normalize,ic::graphic_eq,L"ReplayGain",L"Balance volume across tracks with loudness tags",
               L"Normalise volume with ReplayGain",L"normalize loudness volume balance audio",fx.normalize);
#if YADA_FULL
        addRow({A::Nav,Id(Page::Remix),1},ic::graphic_eq,L"Sound Studio",L"EQ, bass and effects",
               L"Open Sound Studio",L"eq equalizer bass treble effect studio remix");
#else
        addRow({A::Nav,Id(Page::Remix)},ic::graphic_eq,L"Equalizer",L"10 bands and 8 presets",
               L"Open equalizer",L"eq equalizer presets bass treble");
#endif
        group(L"Streaming quality",YADA_FULL,L"YouTube Music");
        add(L"Streaming quality",L"Automatic, Data saver or High · YouTube Music",
            L"bitrate quality stream audio youtube music data saver high automatic",[&]{
            connected({x,y,w,44},{
                {{A::MusicQuality,0},ic::auto_awesome,L"Automatic",quality==yt::Quality::Automatic,Tone::Soft,true},
                {{A::MusicQuality,1},ic::cloud,L"Data saver",quality==yt::Quality::Economy,Tone::Soft,true},
                {{A::MusicQuality,2},ic::headphones,L"High",quality==yt::Quality::High,Tone::Soft,true}});
            y+=47;
        });
#if YADA_FULL
        addRow({A::VideoMode,0},ic::slideshow,L"Show music videos",L"Play YouTube Music videos in Now Playing and lyrics",
               L"Show YouTube Music videos",L"video mv clip youtube music image cover now playing lyrics playback",videoEnabled);
#endif
        group(L"Queue and timer",2);
        addRow(A::AutoplayRadio,ic::radio,L"Autoplay related music",L"Start a radio station when the queue ends",
               L"Start song radio and autoplay related music",L"radio autoplay queue related continue",autoplayRadio);
        addRow(A::Timer,ic::bedtime,L"Sleep timer",stopAt?L"Change or cancel":L"Off",
               stopAt?L"Change or cancel sleep timer":L"Sleep timer",L"sleep stop countdown bedtime timer");
#if YADA_NEW_YEAR
        group(L"Seasonal playback",1);
        addRow(A::YearWelcome,ic::instant_mix,L"New Year welcome",L"Play a surprise song once on 1 January",
               L"New Year welcome",L"midnight Happy New Year ABBA January auto remix",welcome.enabled);
#if YADA_FULL && !defined(NDEBUG)
        addRow(A::YearPreview,trialIcon,trialLabel,trialDetail,trialLabel,L"try preview test New Year welcome ABBA remix");
#endif
#endif
    }
    if(show(SettingsTab::Library)){
        group(L"Music files",4);
        addRow(A::ManageFolders,ic::folder_open,L"Music folders",L"Add or remove folders",
               L"Manage music folders",L"manage folders remove local directories");
        addRow(A::Import,ic::library_add,L"Add music",L"Files, folders or links",
               L"Add music from files, folders or links",L"import local files folders songs links");
        addRow({A::MusicWeb,0},ic::download,L"Downloads",L"YouTube Music",
               L"Downloads in YouTube Music",L"offline download youtube music");
        addRow({A::Nav,Id(Page::Duplicates)},ic::library_music,L"Find duplicate songs",
               L"Review matching tracks in your library",L"Find duplicate songs",L"duplicate cleanup matching library");
        group(L"Listening activity",2);
        addRow({A::Nav,Id(Page::Bookmarks)},ic::bookmark,L"Audio bookmarks",L"Saved moments",
               L"Audio bookmarks",L"bookmark saved moment timestamp");
        addRow({A::Nav,Id(Page::Stats)},ic::bar_chart,L"Listening stats",L"Plays, songs and likes",
               L"Listening stats",L"stats statistics plays history likes");
        group(L"Search",1);
        addRow(A::OnlineSuggestions,ic::manage_search,L"Search suggestions",L"Show YouTube Music results as you type",
               L"YouTube Music typing suggestions",L"autocomplete search typing youtube music",onlineSuggestions);
    }
    if(show(SettingsTab::Lyrics)){
        group(L"Synced lyrics",2);
        addRow(A::SyncSources,ic::cloud,L"Sync lyrics",L"Allow additional online lyric services",
               L"Sync lyrics",L"online synced lrc lyrics service",syncSources);
        Str lyricDefaultDetail=L"Default · "+Str(lyricSourceName(lyricDefault));
        addRow(A::LyricSources,ic::lyrics,L"Lyrics sources",lyricDefaultDetail,
               L"Lyrics sources",L"provider default lrclib lyrics");
        group(L"Lyrics display",1);
        add(L"Lyrics list theme",L"Classic or Apple Music",L"classic apple music lyrics theme fullscreen",[&]{
            lyricThemePicker({x,y,w,44});
            y+=47;
        });
        addRow({A::Nav,Id(Page::Lyrics)},ic::open_in_full,L"Open lyrics list",L"View synced lyrics",
               L"Open lyrics list",L"lyrics fullscreen list");
    }
    if(show(SettingsTab::Themes)){
        group(L"Interface style",0);
        if(searching){
            addRow({A::SettingsSection,Id(SettingsTab::Themes)},ic::palette,L"Interface style",
                   L"Material 3 Expressive or Apple Music",L"Themes",L"themes style design macOS big sur appearance giao diện chủ đề");
        }else{
            constexpr View names[]={L"Material 3 Expressive",L"Apple Music"};
            float gutter=compact?10.f:16.f, width=(w-gutter)*.5f;
            float height=width*.625f+40;
            for(int i=0;i<2;++i){
                Rect r{x+i*(width+gutter),y,width,height};
                if(screen(r).intersect(scroller).h<=0)continue;
                auto reveal=motion(r,entryProgress(1+i));
                bool musicStyle=i==1,activeStyle=canvas.bigSur==musicStyle;
                auto& n=node({A::InterfaceStyle,Id(i)},r,names[i],activeStyle);
                n.connected=true;
                n.status=activeStyle?L"Selected":L"Available";
                // These are Home captures, separate from the original setup artwork.
                int index=i*2+int(dark);
                auto key=0x59414441484f4d00ull+index;
                if(!canvas.imageSize(key)){
                    // A partial build can have only the original setup resources.
                    // Keep each layout visible even if a Home PNG fails to decode.
                    for(int base:{215,211}){
                        auto resource=FindResourceW(nullptr,MAKEINTRESOURCEW(base+index),RT_RCDATA);
                        auto data=resource?LoadResource(nullptr,resource):nullptr;
                        auto bytes=data?static_cast<const char*>(LockResource(data)):nullptr;
                        if(!bytes)continue;
                        auto pixels=decodeArtwork({bytes,SizeofResource(nullptr,resource)},800);
                        if(!pixels.width||!pixels.height)continue;
                        canvas.upload(key,std::move(pixels),800);
                        break;
                    }
                }
                float lift=reduce?0.f:n.hover.unit()*3;
                auto shot=Rect{x+i*(width+gutter),y-lift,width,width*.625f}.inset(n.press.unit()*2);
                if(!canvas.image(key,shot,canvas.bigSur?9.f:14.f))
                    canvas.text(L"Preview unavailable",shot,13,theme.sub,500,Mid);
                Rect label{r.x,r.b()-36,r.w,32};
                auto color=activeStyle?theme.accent:theme.ink;
                auto size=width<200?12.f:14.f;
                if(activeStyle){
                    float mark=std::min(18.f,width*.085f);
                    auto check=Rect{shot.r()-mark-7,shot.y+7,mark,mark};
                    canvas.circle(check.cx(),check.cy(),mark*.5f,theme.accent);
                    canvas.icon(ic::check,check,mark*.75f,theme.onAccent,true);
                }
                if(keyboard&&focus==n.key)focusLayer(label,10,theme.accent,1.5f);
                canvas.text(names[i],label,size,color,activeStyle?710:550,Mid);
            }
            y+=height;
        }
        group(L"Appearance",1);
        add(L"Appearance theme",L"System, Light or Dark",L"appearance theme mode color colour dark light system",[&]{
            Rect modes{x,y,w,44.f};
            if(screen(modes).intersect(scroller).h>0)themePicker(modes);
            y=modes.b()+4;
        });
        addRow(A::Dynamic,ic::palette,L"Album colours",L"Match the player to the current cover",
               L"Use colours from album art",L"dynamic palette color colour cover artwork",dynamic);
        group(L"Motion and transparency",4);
        addRow({A::Nav,Id(Page::Plugins),1},ic::graphic_eq,L"Room visualizer",
               fullEdition?L"Choose effects for Listen Together and Karaoke":L"Choose an effect for Listen Together",
               L"Room visualizer",L"music spectrum waveform orbit particles listen together karaoke visualizer hiệu ứng");
        addRow(A::Reduced,ic::speed,L"Reduce motion",motionHint(),
               L"Reduce motion",L"animation accessibility transition speed",reduce);
        addRow(A::GlassEnabled,ic::bubble_chart,L"Liquid Glass",highContrast?L"Managed by Windows":L"Use translucent surfaces",
               L"Use Liquid Glass",L"transparency materials",glassEnabled&&!highContrast);
        addLevel(A::GlassDim,ic::bubble_chart,L"Liquid Glass dimming",L"Liquid Glass dimming in percent",
                 L"glass dimming brightness preview text icons transparency opacity",float(canvas.glassDim),100,L"%");
        group(L"Home",1);
        addRow(A::CompactHome,ic::view_list,L"Compact Home",L"Fit more music in each personalised section",
               L"Compact sections on your personalised Home",L"home layout density compact sections",compactHome);
    }
    if(show(SettingsTab::Privacy)){
        group(L"History",3,L"On this device");
        addRow(A::SaveSearches,ic::manage_search,L"Save searches",L"Keep new searches in your recent list",
               L"Save new searches on this device",L"recent history privacy search",saveSearches);
        addRow(A::ForgetSearch,ic::search,L"Clear recent searches",L"Remove saved queries from this device",
               L"Clear recent searches on this device",L"delete remove erase history query privacy",{},true);
        addRow(A::ClearHistory,ic::history,L"Clear listening history",L"Reset play counts and recent activity",
               L"Clear listening history on this device",L"delete reset play counts activity privacy",{},true);
        group(L"Storage",2);
        addLevel(A::Cache,ic::storage,L"Cache limit",L"Cache limit in MB",
                 L"storage disk size mb limit cache",float(cacheMb),256,L"MB");
        addRow(A::ClearCache,ic::cleaning_services,L"Clear online cache",L"Remove cached lyrics, pages and artwork",
               L"Clear cached lyrics, pages and artwork",L"delete clean remove cache artwork lyrics",{},true);
        group(L"Danger zone",1,L"Cannot be undone");
        addRow(A::ResetProfile,ic::error,resetTitle,resetDetail,resetTitle,
               L"danger zone dangerous erase delete all data factory reset privacy xóa toàn bộ dữ liệu",{},true);
    }
    if(show(SettingsTab::About)){
        if(searching){
            addRow({A::SettingsSection,Id(SettingsTab::About)},ic::info,
                   YADA_LYRIC_EFFECTS?L"YadaMusic Full":L"YadaMusic Lite",L"Version " YADA_APP_VERSION,
                   L"About YadaMusic",L"about version update edition windows");
            addRow(A::Project,ic::public_,L"Project on GitHub",L"Source code, releases and issue tracker",
                   L"Project on GitHub",L"github source code issue release");
            addRow(A::Notices,ic::library_books,L"Open-source licences",L"GPLv3 and third-party notices · Opens a text file",
                   L"Open-source licences",L"license licence gpl credits third party");
        }else aboutPage(x,y,w,compact);
        if(!updates::root().empty()){
            group(L"Updates",2);
            addRow(A::AutoUpdate,ic::sync,L"Automatic updates",L"Check on every launch and every 6 hours. Apply on next start",
                   L"Automatic updates",L"auto update download startup tray",updates::automatic());
            if(updateVersion.empty())
                addRow(A::CheckUpdate,ic::refresh,L"Check for updates",L"Download changed files only",
                       L"Check for updates",L"latest version release");
            else
                addRow({A::UpdateReady,1},ic::arrow_upward,L"Restart to update",L"YadaMusic "+updateVersion+L" is ready",
                       L"Restart to update",L"check for updates latest version release");
        }
    }
    if(searching&&y==settingsTop){
        Rect area{x,y+std::max(16.f,(scroller.h-180.f)*.32f),w,160};
        canvas.icon(ic::search,{area.cx()-24,area.y,48,48},38,theme.sub.alpha(.72f));
        canvas.text(L"No matching settings",{area.x,area.y+58,area.w,30},18,theme.ink,690,Mid);
        canvas.text(L"Try another keyword or clear your search.",{area.x,area.y+88,area.w,24},14,theme.sub,510,Mid);
        pill(A::ClearSearch,{area.cx()-68,area.y+122,136,38},ic::close,L"Clear search",theme.tint,theme.onTint,false,13.5f);
        y=area.b()+16;
    }
    endScroll(y);
    // Scrolled-out controls are absent from the tab order. Reveal a neighbour
    // on each side of newly focused settings, including focus set through UIA.
    int activeKey=keyboard&&!modal?focus:0;
    if(!previewScope&&std::exchange(settingsFocus,activeKey)!=activeKey&&activeKey){
        for(size_t i=firstSetting;i<visible.size();++i)if(visible[i]->key==activeKey){
            auto b=visible[i]->unclipped;
            auto area=scroller.intersect(pageContent());
            float above=b.y-area.y,below=area.b()-b.b();
            float room=std::min(96.f,std::max(0.f,(area.h-b.h)*.5f));
            if(above<room)setScroll(scroll.get()+above-room,false);
            else if(below<room)setScroll(scroll.get()+room-below,false);
            break;
        }
    }
}
void App::stats(){
    heading(L"Listening stats",ic::arrow_back);
    float x=mainRect.x+25,w=mainRect.w-50,y=pageContent().y+(canvas.bigSur?10.f:76.f);
    if(spotifyActive()){
        const bool spStats=spotifyui::statsSpotify();
        connected({x,y,std::min(w,312.f),canvas.bigSur?36.f:40.f},{
            {{A::Spotify,Id(108),0},ic::bar_chart,L"On this device",!spStats,Tone::Surface,true},
            {{A::Spotify,Id(108),1},plugins::views::spotifySymbol,L"Spotify",spStats,Tone::Surface,true}
        },false,w<340?12.5f:13.5f);
        y+=canvas.bigSur?48.f:52.f;
        if(spStats){
            beginScroll(y);
            spotifyui::setInlineDispatch(2);
            spotifyInlineLibrary(x,y,w);
            endScroll(y+10);
            return;
        }
    }
    if(grouping){empty(ic::bar_chart,L"Counting plays…",{});return;}
    constexpr View names[]={L"Plays",L"Songs",L"Liked"};
    constexpr wchar_t icons[]={ic::play_arrow,ic::music_note,ic::favorite};
    constexpr Page links[]={Page::History,Page::Library,Page::Liked};
    unsigned long long data[]={statPlays,statSongs,statLikes};
    for(int i=0;i<3;i++){
        auto& s=statReveal[i];
        s.to(std::clamp((nav.unit()-.14f*i)/(.97f-.14f*i),0.f,1.f));
        tick(s,{156,1},.001);
        float gap=canvas.bigSur?10.f:3.f;
        Rect r{x+(w+gap)*i/3,y+(1-s.unit())*22,(w-2*gap)/3,98};
        auto& n=node({A::Nav,Id(links[i])},r,names[i]);
        float p=n.press.unit(),h=n.hover.unit();
        auto b=r.inset(2*p);
        auto ink=canvas.bigSur?theme.ink:i==0?theme.onTint:i==1?theme.onAlt:theme.onAccent;
        groupCell(b,groups::ends(i,3,27,7),canvas.bigSur?theme.low:i==0?theme.tint:i==1?theme.alt:theme.accent,&n,ink,false);
        canvas.mask(b,canvas.bigSur?sur::controlRadius(b):27.f);
        auto stamp=b.center(86,86).move(b.w*.41f,4-6*h);
        if(canvas.bigSur){
            if(b.w>132)canvas.icon(icons[i],{b.r()-47,b.y+9,38,38},21,theme.accent,true);
        }else{
            canvas.form(stamp,ink.alpha(.13f),i==0?shape::Form::Cookie:i==1?shape::Form::SoftSquare:shape::Form::Sunny,
                    .8f+.2f*h,-17+90*(1-s.unit())+h*30);
            canvas.rotatingIcon(icons[i],stamp.move(-13,0),27,ink.alpha(.64f),h*23-14*p,true);
        }
        float left=b.x+std::min(22.f,b.w*.09f);
        auto value=std::to_wstring(std::llround(data[i]*s.unit()));
        float font=value.size()>5?18.f:b.w<180?24.f:31.f;
        canvas.text(value,{left,b.y+12,b.w-26,44},font,ink,740);
        canvas.text(names[i],{left,b.y+55,b.w-28,27},15,ink,610);
        canvas.unmask();
    }
    canvas.text(L"Most played",{x,y+115,w,34},21,theme.ink,710);
    if(items.empty()){
        canvas.text(L"Play a song to start your history.",{x,y+158,w,30},15,theme.sub);
        dest.previewBottom=std::min(mainRect.h,y+188-mainRect.y+32);
    }else list(y+160,items,false,true);
}
void App::bookmarks(){
    heading(L"Audio bookmarks",ic::arrow_back);
    float x=mainRect.x+26,w=mainRect.w-52,y=pageContent().y+26;
    barTools=Tools::Bookmarks;
    y=pageContent().y+(canvas.bigSur?10.f:60.f);
    beginScroll(y);
    constexpr float stride=67;
    auto& rows=marks.rows();
    int count=int(rows.size());
    int first=std::clamp(int((scroller.y-offsetY-y)/stride),0,count);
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
