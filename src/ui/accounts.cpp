#include "ui/app.h"
#include "ui/sur.h"
#include "models/profile_photo.h"
#include "http.h"

namespace pm {
void App::profileAvatar(Rect b,View picture,View name,bool publicProfile){
    float d=std::min(b.w,b.h);
    canvas.box(b,d*.5f,theme.surface);
    if(!name.empty()&&name.front()>32&&name.front()<0xd800)
        canvas.text(name.substr(0,1),b,d*.48f,theme.accent,720,Mid);
    else canvas.icon(ic::account_circle,b,d*.72f,theme.accent,true);
    if(!yt::profilePhotoUrl(picture)||(publicProfile&&GetEnvironmentVariableW(L"YADAMUSIC_OFFLINE",nullptr,0)))return;
    const auto id=(std::hash<View>{}(picture)&0x3fffffffffffffffull)|0x4000000000000000ull;
    int resolution=artworkSize(d*scale,false);
    if(canvas.imageSize(id)<resolution&&!pending.contains(id)&&!noArt.contains(id)&&pending.size()<32){
        pending.insert(id);
        auto token=operations.get_token();
        // Profile photos are displayed from memory. Avoid the shared public
        // album cache, and never attach account information to image requests.
        artworkWorkers[id%artworkWorkers.size()].enqueue([this,id,url=Str(picture),token,resolution,publicProfile]{
            auto image=profileArtwork(url,resolution,token);
            post([this,id,url,token,resolution,publicProfile,image=std::move(image)]()mutable{
                pending.erase(id);
                if(token.stop_requested())return;
                if(!publicProfile&&std::ranges::none_of(account.channels,[&](auto& p){return url==p.picture;}))return;
                if(image.width)uploadArt(id,image,resolution);
                else noArt.insert(id);
            });
        },true);
    }
    drawArt(id,b,d*.5f);
}
void App::accounts(){
    using P=yt::Page;using Op=yt::Action;
    heading(L"Accounts",ic::arrow_back);
    float x=mainRect.x+24,w=mainRect.w-48,y=pageContent().y+(canvas.bigSur?0.f:81.f);
    bool compact=w<660;
    bool starting=webState==WebState::Opening,opened=webState==WebState::Ready;
    auto who=account.signedIn()?&account.channels[account.active]:nullptr;
    beginScroll(y);
    float order=1;
    groups::Stack rows;
    auto section=[&](View title){
        y+=12;
        auto titleMotion=motion({x,y,w,38});
        canvas.text(title,{x+4,y,w-8,38},19,theme.ink,720);y+=45;
    };
    auto row=[&](Action cmd,wchar_t icon,View label,View sub=View{},bool selected=false,
                 const yt::Channel* profile=nullptr){
        float u=entryProgress(order++);
        float h=sub.empty()?56.f:73.f;
        Rect r{x,y+17*(1-u),w,h};y+=h+3;
        auto outline=rows.next();
        auto sr=screen(r);
        if(sr.b()<=scroller.y||sr.y>=scroller.b())return;
        outline=groups::clipEnds(outline,sr.y,sr.b(),scroller.y,scroller.b(),22);
        auto accountMotion=motion(r,u);
        auto& n=node(cmd,r,label,selected);
        float p=n.press.unit(),over=n.hover.unit();
        auto b=r.inset(1.7f*p);
        groupCell(r,outline,mix(theme.low,theme.tint,n.color.unit()),&n,theme.ink);
        auto mark=Rect{b.x+13,b.cy()-20,40,40};
        if(profile)profileAvatar(mark,profile->picture,profile->name);
        else{
            bool alt=icon==ic::file_open||icon==ic::playlist_play||icon==ic::history;
            canvas.form(mark,alt?theme.alt:theme.surface,alt?shape::Form::SoftSquare:shape::Form::Cookie,
                u*(1-.55f*p),-10+27*over-57*(1-u));
            animatedIcon(n,icon,mark,21,alt?theme.onAlt:theme.accent,true);
        }
        titleLine(n,label,{b.x+67,b.cy()-(sub.empty()?13.f:23.f),b.w-127,26},15.5f,theme.ink,650);
        if(!sub.empty())canvas.text(sub,{b.x+67,b.cy()+2,b.w-121,22},13.5f,theme.sub,510);
        animatedIcon(n,selected?ic::check:ic::chevron_right,{b.r()-51+over*3,b.y,40,b.h},21,
            selected?theme.accent:theme.sub,true);
    };
    // Keep the primary action in the first viewport even with a mini-player.
    float t=entryProgress(order++);
    Rect hero{x,y+18*(1-t),w,canvas.bigSur?116.f:compact?156.f:182.f};
    auto primaryLabel=starting||opened?L"Show window":who?L"Add account":!websiteError.empty()?L"Try again":L"Sign in";
    auto label=opened?L"Show YouTube Music window":starting?L"Connecting to YouTube Music":
        who?L"Add YouTube Music account":L"Sign in to YouTube Music";
    if(canvas.bigSur){
        auto heroMotion=motion(hero,t);
        canvas.box(hero,sur::tileRadius(hero),theme.low);
        float d=w<430?46.f:64.f;
        Rect photo{hero.x+16,hero.cy()-d*.5f,d,d};
        if(who)profileAvatar(photo,who->picture,who->name);
        else canvas.icon(ic::account_circle,photo,d,theme.accent,true);
        float left=photo.r()+16,room=hero.r()-left-16;
        canvas.text(L"YouTube Music",{left,hero.y+12,room,26},20,theme.ink,700);
        View hint=accountBusy?L"Updating account…":starting?L"Opening YouTube Music…":opened?L"Continue in the YouTube Music window.":
            who?View(who->name):L"Sign in to connect your account";
        canvas.text(hint,{left,hero.y+38,room,20},13,theme.sub,500);
        Rect primaryBox{left,hero.b()-46,std::min(room*.5f,139.f),32};
        auto& primary=node(A::MusicWebSignIn,primaryBox,label);
        primary.disabled=accountBusy;
        auto blue=accountBusy?theme.muted:theme.accent;
        sur::button(canvas,primaryBox,blue,theme.onAccent,primary.press.unit(),primary.hover.unit(),true);
        state(primary,primaryBox,sur::controlRadius(primaryBox),theme.onAccent,false);
        bool plus=who&&!starting&&!opened&&primaryBox.w>=112;
        if(plus)animatedIcon(primary,ic::add,{primaryBox.x+9,primaryBox.y,18,32},16,theme.onAccent,true);
        float pad=plus?18.f:0.f;
        canvas.text(primaryLabel,{primaryBox.x+pad,primaryBox.y,primaryBox.w-pad,32},13.5f,theme.onAccent,590,Mid);
        Rect secondary{primaryBox.r()+8,primaryBox.y,std::min(room-primaryBox.w-8,who?96.f:142.f),32};
        if(who)pill({A::MusicAccount,Id(Op::SignOut)},secondary,0,L"Sign out",theme.high,theme.ink,false,14);
        else pill(A::MusicBrowser,secondary,0,L"Open in browser",theme.high,theme.ink,false,14);
    }else{
        auto heroMotion=motion(hero,t);
        auto textX=hero.x+(compact?19:30);
        auto colWidth=hero.w-(compact?38.f:232.f);
        auto accent=theme.accent;
        canvas.gradient(hero,32,theme.tint,mix(theme.tint,theme.alt,.52f));
        canvas.mask(hero,32);
        float d=compact?68.f:99.f;
        auto portrait=Rect{hero.r()-d-(compact?24:56),hero.cy()-d*.5f-(compact?19.f:0.f),d,d};
        canvas.form(portrait.inset(-30).move(37,21),theme.alt,shape::Form::Clover,t,-27+44*t);
        canvas.form(portrait.inset(-14),theme.accent.alpha(.18f),shape::Form::SoftSquare,t,26-70*(1-t));
        canvas.form(portrait.inset(-9),theme.surface,shape::Form::Cookie,t,-52*(1-t)+12);
        if(who)profileAvatar(portrait,who->picture,who->name);
        else{
            canvas.form(portrait,theme.accent,shape::Form::Sunny,t,24-72*(1-t));
            canvas.rotatingIcon(ic::headphones,portrait,d*.47f,theme.onAccent,-15*(1-t),true);
        }
        if(!compact){
            auto sparkle=portrait.center(39,39).move(-d*.67f,-d*.58f);
            canvas.form(sparkle,theme.onAlt,shape::Form::Fan,t,63*t-20);
            canvas.icon(ic::music_note,sparkle,20,theme.alt,true);
        }
        float textWidth=std::max(190.f,portrait.x-textX-31);
        float top=hero.y+(compact?15:22);
        canvas.text(L"YouTube Music",{textX,top,textWidth,compact?35.f:44.f},compact?26.f:34.f,theme.onTint,760,Left,0,false,-.45f);
        View hint=accountBusy?L"Updating account…":starting?L"Opening YouTube Music…":opened?L"Continue in the YouTube Music window.":
            who?View(who->name):L"Sign in here to connect YadaMusic. Your browser uses a separate account.";
        canvas.text(hint,{textX,top+(compact?34.f:47.f),textWidth,compact?38.f:32.f},
            compact?13.5f:15.f,theme.onTint.alpha(.86f),520,Left,0,true);
        float bottom=hero.b()-(compact?63.f:73.f);
        auto& primary=node(A::MusicWebSignIn,{textX,bottom,166,46},label);
        primary.disabled=accountBusy;
        auto box=Rect{textX,bottom,166,46}.inset(1.6f*primary.press.unit());
        canvas.box(box,23-9*primary.press.unit(),accent);
        canvas.rotatingIcon(who?ic::add:ic::login,{box.x+11,box.y,31,box.h},22,theme.onAccent,
            -16*primary.press.get(),true);
        canvas.text(primaryLabel,{box.x+42,box.y,box.w-54,box.h},15,theme.onAccent,690,Mid);
        state(primary,box,23,theme.onAccent);
        Rect secondary{textX+175,bottom,std::min(195.f,colWidth-175),46};
        if(who)pill({A::MusicAccount,Id(Op::SignOut)},secondary,ic::logout,L"Sign out",theme.surface.alpha(.85f),theme.onTint,false,14);
        else pill(A::MusicBrowser,secondary,ic::open_in_new,L"Open in browser",theme.surface.alpha(.85f),theme.onTint,false,14);
        canvas.unmask();
    }
    y+=hero.h+10;
    if(!websiteError.empty()){
        canvas.text(websiteError,{x+8,y,w-16,48},14,theme.red,580,Left,0,true);y+=56;
    }
    spotifyAccountCard(x,y,w);
    if(accountBusy)row(A::AccountCancel,ic::cancel,L"Cancel account request",L"Waiting for Google…");
    else if(!account.channels.empty()){
        section(L"Saved accounts");
        rows={int(account.channels.size())+1};
        if(who)row({A::MusicAccount,Id(Op::SelectChannel),account.active},ic::person,who->name,
            L"Connected to YadaMusic",true,who);
        for(size_t i=0;i<account.channels.size();++i){
            auto& profile=account.channels[i];
            if(&profile==who)continue;
            auto op=profile.expired&&account.client?Op::SignIn:Op::SelectChannel;
            row({A::MusicAccount,Id(op),int(i)},ic::account_circle,profile.name,
                profile.expired?L"Sign in again":L"Switch account",false,&profile);
        }
        row({A::MusicAccount,Id(Op::UsePublic)},ic::public_,L"Browse anonymously",L"Keep your accounts saved on this device",account.active<0);
    }
    section(L"Your music");
    struct Shortcut {P page;wchar_t icon;View name;shape::Form form;};
    constexpr Shortcut links[]={
        {P::Library,ic::library_music,L"Library",shape::Form::Cookie},
        {P::MyPlaylists,ic::queue_music,L"Playlists",shape::Form::SoftSquare},
        {P::Albums,ic::album,L"Albums",shape::Form::Clover},
        {P::History,ic::history,L"History",shape::Form::Sunny}
    };
    float gap=canvas.bigSur?10.f:3.f,slot=(w+gap)/4;
    for(int i=0;i<4;++i){
        auto& item=links[i];
        float u=entryProgress(order++);
        Rect b{x+i*slot,y+16*(1-u),slot-gap,compact?95.f:108.f};
        if(screen(b).intersect(scroller).h<=0)continue;
        auto linkMotion=motion(b,u);
        auto& n=node({account.webSignedIn()?A::Catalog:A::MusicWeb,Id(item.page)},b,Str(item.name)+L" on YouTube Music");
        float over=n.hover.unit(),p=n.press.unit();
        auto alt=i==1||i==2;
        groupCell(b,groups::ends(i,4,25,7+2*over-2*p),mix(theme.low,alt?theme.alt:theme.tint,.21f*over),&n,theme.ink,false);
        auto emblem=b.center(46,46).move(0,-13-3*over);
        if(canvas.bigSur)canvas.icon(item.icon,emblem,26-2*p,theme.accent,true);
        else{
            canvas.form(emblem,alt?theme.alt:theme.tint,item.form,u*(1-.66f*p),-15+32*over-73*(1-u));
            canvas.rotatingIcon(item.icon,emblem,23,alt?theme.onAlt:theme.onTint,11*p,true);
        }
        canvas.text(item.name,{b.x+3,b.cy()+13,b.w-6,28},compact?14.f:16.f,theme.ink,660,Mid);
    }
    y+=compact?105:118;
    if(!accountBusy){
        if(who){
            section(L"Connected library");
            rows={7};
            row({A::Catalog,Id(P::Discover)},ic::home,L"Your home feed");
            row({A::Catalog,Id(P::Library)},ic::library_music,L"Songs");
            row({A::Catalog,Id(P::MyPlaylists)},ic::queue_music,L"Playlists");
            row({A::Catalog,Id(P::Likes)},ic::favorite,L"Liked songs");
            if(account.webSignedIn()){
                row({A::Catalog,Id(P::History)},ic::history,L"History");
                row({A::Catalog,Id(P::Albums)},ic::album,L"Saved albums");
            }else{
                row({A::MusicWeb,Id(P::History)},ic::history,L"History in YouTube Music");
                row({A::MusicWeb,Id(P::Albums)},ic::album,L"Saved albums in YouTube Music");
            }
            row({A::Catalog,Id(P::Subscriptions)},ic::artist,L"Artists");
        }
    }
    section(L"Audio quality");
    connected({x,y,w,45},{
        {{A::MusicQuality,0},0,L"Automatic",quality==yt::Quality::Automatic},
        {{A::MusicQuality,1},0,L"Data saver",quality==yt::Quality::Economy},
        {{A::MusicQuality,2},0,L"High",quality==yt::Quality::High}
    });y+=53;
    canvas.text(L"Some tracks require the YouTube Music player.",{x+6,y,w-12,30},14,theme.sub,500);y+=32;
    section(L"Account settings");
    const bool edits=!accountBusy&&account.client&&who&&!account.webSignedIn()&&!account.canEdit();
    const bool signOut=!accountBusy&&!who&&account.active>=0;
    const bool config=!accountBusy&&account.client&&std::ranges::none_of(account.channels,[](auto& p){return !p.web;});
    int extra=int(edits)+int(signOut)+int(config);
    const bool canClear=account.webSignedIn();
    rows={1+(canClear&&confirmSiteClear?0:int(canClear)+extra)};
    row(A::MusicSiteOpen,ic::open_in_new,L"Open YouTube Music in browser",L"Uses your browser’s own Google account");
    if(canClear&&confirmSiteClear){
        canvas.text(L"Sign out of this profile and clear its website data?",{x+5,y,w-10,36},15,theme.ink,600);y+=43;
        connected({x,y,w,46},{{A::MusicSiteClear,ic::close,L"Cancel",false,Tone::Surface,true},
            {A::MusicClearConfirm,ic::logout,L"Clear website data",false,Tone::Danger,true}});y+=55;
        rows={extra};
    }else if(canClear)row(A::MusicSiteClear,ic::logout,L"Clear YouTube Music sign-in data");
    if(edits)row({A::MusicAccount,Id(Op::EnableEdits)},ic::edit,L"Allow online playlist and rating changes");
    if(signOut)row({A::MusicAccount,Id(Op::SignOut)},ic::logout,L"Sign out and remove this account");
    if(config)row({A::MusicAccount,Id(Op::RemoveConfig)},ic::delete_,L"Remove saved sign-in settings");
    endScroll(y+6);
}
}
