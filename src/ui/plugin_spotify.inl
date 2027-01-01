// SPDX-License-Identifier: GPL-3.0-only
// Spotify login & backend diagnostics surface styled for both Material 3 Expressive and Apple Music.
{
    const auto& auth=content[0];
    const std::wstring authStage=auth.label;
    const int flags=auth.slot;
    const bool busy=(flags&1)!=0;
    const bool confirmOut=(flags&2)!=0;
    const bool offline=(flags&4)!=0;
    const bool hasProfile=(flags&8)!=0;
    const bool hasProduct=(flags&16)!=0;
    const bool pendingFlush=(flags&32)!=0;
    const bool hasQr=(flags&64)!=0;

    auto findPart=[&](std::string_view kind)->const plugins::PanelItem*{
        for(const auto& item:content)if(item.kind==kind)return &item;
        return nullptr;
    };
    const auto* profPart=findPart("spotify.profile");
    const auto* metaPart=findPart("spotify.meta");
    const auto* diagPart=findPart("spotify.diag");
    const auto* avatarPart=findPart("spotify.avatar");

    const bool stacked=w<540.f;
    const auto white=Color::rgb(0xffffff);
    const auto spotifyGreen=theme.accent;
    const auto onSpotify=theme.onAccent;
    const auto brand=theme.accent;
    const bool showSettings=(spotify.tab!=spotifyui::HubTab::Account);
    const auto soft=theme.ink.alpha(dark?.078f:.058f);
    const auto cardBg=material?theme.low:theme.low;
    const float cardRadius=material?26.f:12.f;
    const float tileRadius=material?20.f:10.f;
    const auto cmd=[&](int slot){return act(ex::PanelAction,slot);};

    auto drawSpotifyMark=[&](Rect box,float sz,Color ink){
        const float cx=box.cx(),cy=box.cy(),s=sz/20.f;
        canvas.quadratic({cx-5.0f*s,cy-2.7f*s},{cx+.2f*s,cy-5.0f*s},{cx+5.3f*s,cy-1.8f*s},1.85f*s,ink);
        canvas.quadratic({cx-4.2f*s,cy+.6f*s},{cx+.1f*s,cy-1.4f*s},{cx+4.3f*s,cy+1.4f*s},1.6f*s,ink);
        canvas.quadratic({cx-3.2f*s,cy+3.7f*s},{cx,cy+2.1f*s},{cx+3.2f*s,cy+4.2f*s},1.35f*s,ink);
    };
    auto drawSpotifyBadge=[&](Rect box){
        const float d=std::min(box.w,box.h);
        if(material)canvas.form(box,spotifyGreen,shape::Form::Sunny,1.f,0.f);
        else canvas.circle(box.cx(),box.cy(),d*.5f,spotifyGreen);
        drawSpotifyMark(box,d*.84f,onSpotify);
    };
    auto actionButton=[&](Action id,Rect rect,wchar_t glyph,View label,Color fill,Color ink,bool primary=false){
        auto& ctl=node(id,rect,label);
        ctl.disabled=busy&&id.slot!=2;
        if(!material){
            sur::button(canvas,rect,fill,ink,ctl.press.unit(),ctl.hover.unit(),primary);
            state(ctl,rect,sur::controlRadius(rect),ink,false);
            float tw=std::min(rect.w-(glyph?34.f:14.f),canvas.text(label,{0,0,700,24},13.5f,{},600));
            float left=rect.cx()-(tw+(glyph?22.f:0.f))*.5f;
            if(glyph)animatedIcon(ctl,glyph,{left,rect.y,18,rect.h},16,ink,primary);
            canvas.text(label,{left+(glyph?22.f:0.f),rect.y,tw+4,rect.h},13.5f,ink,600);
            return;
        }
        auto b=rect.inset(1.5f*ctl.press.unit());
        const float cr=b.h*.5f;
        canvas.box(b,cr,fill);
        state(ctl,b,cr,ink);
        float tw=std::min(b.w-(glyph?38.f:18.f),canvas.text(label,{0,0,700,24},14,{},650));
        float left=b.cx()-(tw+(glyph?24.f:0.f))*.5f;
        if(glyph)animatedIcon(ctl,glyph,{left,b.y,19,b.h},18,ink,primary);
        canvas.text(label,{left+(glyph?24.f:0.f),b.y,tw+4,b.h},14,ink,650);
    };
    auto statusPill=[&](Rect area,View text,Color dotColor){
        float tw=canvas.text(text,{0,0,400,24},12,{},630)+28;
        Rect badge{area.x,area.y,std::min(area.w,tw),24};
        canvas.box(badge,12,dotColor.alpha(dark?.16f:.12f));
        canvas.circle(badge.x+11,badge.cy(),3.5f,dotColor);
        canvas.text(text,{badge.x+20,badge.y,std::max(1.f,badge.w-24),badge.h},12,dotColor,630);
    };
    auto parseAvatarColor=[&]()->Color{
        if(!avatarPart||avatarPart->label.size()!=6)return spotifyGreen;
        uint32_t rgb=0;
        for(wchar_t c:avatarPart->label){
            rgb<<=4;
            if(c>=L'0'&&c<=L'9')rgb|=uint32_t(c-L'0');
            else if(c>=L'a'&&c<=L'f')rgb|=uint32_t(c-L'a'+10);
            else if(c>=L'A'&&c<=L'F')rgb|=uint32_t(c-L'A'+10);
            else return spotifyGreen;
        }
        return Color::rgb(rgb);
    };

    // Header bar
    const float headY=y+2;
    drawSpotifyBadge({x,headY+2,32,32});
    const float titleW=canvas.text(L"Spotify",{x+42,headY,std::min(w-120,160.f),36},24,theme.ink,740);
    if(w>=360){
        View badgeText=authStage==L"signed_in"?(hasProfile?L"Connected":L"Signed in"):authStage==L"waiting"?L"Authorizing":
            authStage==L"starting"?L"Connecting":authStage==L"revoked"?L"Expired":
            authStage==L"loading"?L"Loading":authStage==L"error"?L"Error":L"Signed out";
        Color dot=authStage==L"signed_in"?(hasProfile?brand:Color::rgb(dark?0xffb74d:0xb45309)):
            authStage==L"revoked"||authStage==L"error"?theme.red:
            authStage==L"waiting"||authStage==L"starting"?Color::rgb(dark?0xffb74d:0xb45309):theme.sub;
        statusPill({x+52+titleW,headY+6,w-titleW-104,24},badgeText,dot);
    }
    button(cmd(9),{x+w-37,headY,37,36},ic::tune,L"Client token & language",soft,theme.ink,20);
    y+=48;

    // Account | Settings switcher only — all Spotify music browsing lives natively in Home,
    // Explore (Charts / Releases / Moods), Radio, Library, Liked, Playlists and Search.
    connected({x,y,std::min(w,296.f),material?40.f:36.f},{
        {{A::Spotify,Id(spotifyui::Op::SelectTab),int(spotifyui::HubTab::Account)},ic::person,L"Account",!showSettings,Tone::Surface,true},
        {{A::Spotify,Id(spotifyui::Op::SelectTab),int(spotifyui::HubTab::Settings)},ic::settings,L"Settings",showSettings,Tone::Surface,true}
    },false,13.5f);
    y+=material?52.f:48.f;

    if(showSettings){
        spotifyHubView(x,y,w,material,brand,onSpotify);
        return;
    }

    // Error / Offline banners
    if(offline){
        Rect note{x,y,w,42};
        canvas.box(note,tileRadius,Color::rgb(dark?0x3b2f15:0xfff3d6));
        canvas.icon(ic::wifi_off,{note.x+12,note.y,22,note.h},18,Color::rgb(dark?0xffcf6e:0x8a5a00));
        canvas.text(L"Offline mode enabled. Network sign-in and refresh are paused.",
                    {note.x+40,note.y,note.w-52,note.h},13,Color::rgb(dark?0xffdf99:0x6b4700),560);
        y+=52;
    }
    if(diagPart&&!diagPart->body.empty()&&authStage!=L"waiting"){
        const float eh=std::max(44.f,std::ceil(canvas.wrappedHeight(diagPart->body,w-60,4000,13,560,Left,0))+18);
        Rect errBox{x,y,w,eh};
        canvas.box(errBox,tileRadius,theme.red.alpha(dark?.16f:.11f));
        canvas.icon(ic::error,{errBox.x+12,errBox.y,22,errBox.h},19,theme.red);
        canvas.text(diagPart->body,{errBox.x+40,errBox.y+9,errBox.w-52,eh-18},13,theme.red,560,Left,0,true);
        y+=eh+10;
    }

    // Main stage surface
    if(authStage==L"signed_out"||authStage==L"error"||authStage==L"loading"||authStage==L"starting"){
        const bool isApple=!material;
        const float heroH=isApple?(stacked?192.f:158.f):(stacked?252.f:220.f);
        Rect hero{x,y,w,heroH};
        if(isApple){
            canvas.box(hero,cardRadius,cardBg);
            canvas.box(hero,cardRadius,theme.ink.alpha(.09f),1);
            const float d=stacked?52.f:72.f;
            Rect badge{hero.x+20,hero.y+(stacked?18.f:(heroH-d)*.5f),d,d};
            drawSpotifyBadge(badge);
            float tx=badge.r()+18,tw=hero.r()-tx-20;
            canvas.text(L"Sign in to Spotify",{tx,hero.y+22,tw,30},21,theme.ink,720);
            View desc=authStage==L"starting"?L"Requesting device authorization code from accounts.spotify.com…":
                authStage==L"loading"?L"Checking saved DPAPI session…":
                L"Uses Gravify's OAuth 2.0 Device Flow. Credentials stay encrypted with Windows DPAPI inside this profile.";
            canvas.text(desc,{tx,hero.y+54,tw,44},13,theme.sub,490,Left,0,true);
            Rect primary{tx,hero.b()-52,std::min(tw,192.f),34};
            if(authStage==L"starting"||authStage==L"loading")
                actionButton(cmd(2),primary,ic::close,L"Cancel",soft,theme.ink,false);
            else
                actionButton(cmd(1),primary,ic::login,authStage==L"error"?L"Try again":L"Sign in with Spotify",brand,onSpotify,true);
            if(authStage==L"error"&&tw>primary.w+126)
                actionButton(cmd(12),{primary.r()+10,primary.y,116,34},ic::refresh,L"Reload",soft,theme.ink,false);
        }else{
            canvas.gradient(hero,cardRadius,theme.tint,mix(theme.tint,theme.alt,.50f));
            canvas.mask(hero,cardRadius);
            const float d=stacked?62.f:92.f;
            Rect emblem{hero.r()-d-(stacked?18.f:44.f),hero.cy()-d*.5f-(stacked?20.f:0.f),d,d};
            canvas.form(emblem.inset(-26).move(28,18),spotifyGreen.alpha(dark?.14f:.18f),shape::Form::Clover,1.f,18.f);
            canvas.form(emblem.inset(-11),theme.surface.alpha(dark?.35f:.55f),shape::Form::Cookie,1.f,-14.f);
            drawSpotifyBadge(emblem);
            float tx=hero.x+(stacked?20.f:30.f);
            float tw=std::max(170.f,emblem.x-tx-24.f);
            canvas.text(L"Spotify",{tx,hero.y+(stacked?18.f:28.f),tw,stacked?34.f:44.f},stacked?26.f:34.f,
                theme.onTint,760,Left,0,false,-.4f);
            View desc=authStage==L"starting"?L"Contacting Spotify…":
                authStage==L"loading"?L"Restoring saved session…":
                L"Device Authorization Flow with DPAPI vault encryption and rotating refresh tokens.";
            canvas.text(desc,{tx,hero.y+(stacked?54.f:76.f),tw,stacked?54.f:46.f},stacked?13.f:15.f,
                theme.onTint.alpha(.86f),510,Left,0,true);
            Rect primary{tx,hero.b()-64,std::min(tw,208.f),44};
            if(authStage==L"starting"||authStage==L"loading")
                actionButton(cmd(2),primary,ic::close,L"Cancel",theme.surface.alpha(.88f),theme.onTint,false);
            else
                actionButton(cmd(1),primary,ic::login,authStage==L"error"?L"Try again":L"Sign in with Spotify",
                    spotifyGreen,onSpotify,true);
            canvas.unmask();
        }
        y+=heroH+14;

        // Architecture / backend checklist card
        Rect info{x,y,w,material?138.f:128.f};
        canvas.box(info,tileRadius,cardBg);
        if(!material)canvas.box(info,tileRadius,theme.ink.alpha(.09f),1);
        canvas.text(L"Backend ready for login test",{info.x+18,info.y+12,info.w-36,24},14.5f,theme.ink,680);
        constexpr View bullets[]={
            L"•  OAuth 2.0 Device Flow (no client secret, no redirect port)",
            L"•  DPAPI encryption via pm::vault (YadaMusic profile isolated)",
            L"•  Crash-safe atomic persistence + Local\\YadaSpotifySessionRefresh mutex",
            L"•  Protobuf client-token + Pathfinder account & Nebula product state"
        };
        float by=info.y+42;
        for(auto line:bullets){
            canvas.text(line,{info.x+18,by,info.w-36,20},12.5f,theme.sub,490);
            by+=material?22.f:20.f;
        }
        y=info.b()+12;
        return;
    }

    if(authStage==L"waiting"&&metaPart){
        const float qrEdge=stacked?184.f:206.f;
        const float panelH=stacked?474.f:296.f;
        Rect board{x,y,w,panelH};
        if(material){
            canvas.gradient(board,cardRadius,theme.tint,mix(theme.tint,theme.alt,.42f));
        }else{
            canvas.box(board,cardRadius,cardBg);
            canvas.box(board,cardRadius,theme.ink.alpha(.09f),1);
        }
        const float pad=22.f;
        const float infoW=stacked?w-2*pad:std::max(220.f,w-qrEdge-pad*3);
        const Rect leftArea{board.x+pad,board.y+pad,infoW,stacked?220.f:panelH-2*pad};

        canvas.text(L"Approve in Spotify",{leftArea.x,leftArea.y,leftArea.w,30},21,theme.ink,730);
        canvas.text(L"Scan the QR code or enter this code at spotify.com/pair.",
                    {leftArea.x,leftArea.y+31,leftArea.w,34},13,theme.sub,490,Left,0,true);

        Rect codePlate{leftArea.x,leftArea.y+72,std::min(leftArea.w,268.f),52};
        canvas.box(codePlate,material?16.f:10.f,dark?white.alpha(.09f):white.alpha(.85f));
        if(!material)canvas.box(codePlate,10.f,theme.ink.alpha(.10f),1);
        canvas.text(metaPart->label,codePlate,25,theme.ink,740,Mid,MonoFace);

        float expireSec=diagPart?float(diagPart->slot):0.f;
        Str pollLine=diagPart&&!diagPart->label.empty()?diagPart->label:L"Waiting for approval…";
        if(expireSec>0)pollLine+=std::format(L"  ·  {}m {:02}s",int(expireSec)/60,int(expireSec)%60);
        canvas.text(pollLine,{leftArea.x,codePlate.b()+8,leftArea.w,22},12.5f,theme.sub,530);

        const float bw1=std::min(156.f,leftArea.w*.48f);
        const float by1=codePlate.b()+38;
        actionButton(cmd(3),{leftArea.x,by1,bw1,material?40.f:34.f},ic::open_in_new,L"Open Spotify",
            brand,onSpotify,true);
        actionButton(cmd(4),{leftArea.x+bw1+8,by1,std::min(126.f,leftArea.w-bw1-8),material?40.f:34.f},
            ic::content_copy,L"Copy code",soft,theme.ink,false);

        const float by2=by1+(material?48.f:42.f);
        actionButton(cmd(5),{leftArea.x,by2,std::min(124.f,leftArea.w*.45f),material?36.f:32.f},
            ic::content_copy,L"Copy link",soft,theme.ink,false);
        actionButton(cmd(2),{leftArea.x+std::min(124.f,leftArea.w*.45f)+8,by2,102.f,material?36.f:32.f},
            ic::close,L"Cancel",theme.red.alpha(dark?.16f:.12f),theme.red,false);

        // QR Code region
        Rect qrBox=stacked
            ?Rect{board.cx()-qrEdge*.5f,board.b()-qrEdge-22.f,qrEdge,qrEdge}
            :Rect{board.r()-qrEdge-pad,board.cy()-qrEdge*.5f,qrEdge,qrEdge};
        canvas.box(qrBox.inset(-6),material?20.f:12.f,white);
        if(!material)canvas.box(qrBox.inset(-6),12.f,theme.ink.alpha(.10f),1);
        if(hasQr)nativeRegion(e.installed.id,L"spotify.qr",qrBox);
        else canvas.text(L"QR unavailable",qrBox,13,Color::rgb(0x334155),550,Mid);

        y=board.b()+12;
        return;
    }

    // Signed-in or Revoked account dashboard
    const Str displayName=profPart&&!profPart->label.empty()?profPart->label:L"Spotify account";
    const Str accountMeta=profPart?profPart->body:L"";
    const Color avColor=parseAvatarColor();

    Rect hero{x,y,w,material?118.f:102.f};
    if(material){
        canvas.gradient(hero,cardRadius,theme.tint,mix(theme.tint,theme.alt,.45f));
    }else{
        canvas.box(hero,cardRadius,cardBg);
        canvas.box(hero,cardRadius,theme.ink.alpha(.09f),1);
    }
    const float avSize=stacked?52.f:64.f;
    Rect av{hero.x+18,hero.cy()-avSize*.5f,avSize,avSize};
    canvas.circle(av.cx(),av.cy(),avSize*.5f,avColor);
    if(!displayName.empty()&&displayName.front()>32&&displayName.front()<0xd800){
        const bool lightAv=(avColor.r*.299f+avColor.g*.587f+avColor.b*.114f)>.62f;
        canvas.text(displayName.substr(0,1),av,avSize*.44f,lightAv?Color::rgb(0x0b1510):white,740,Mid);
    }else{
        drawSpotifyMark(av,avSize*.68f,white);
    }
    const float tx=av.r()+16,tw=std::max(100.f,hero.r()-tx-18);
    const auto titleInk=material?theme.onTint:theme.ink;
    const auto subInk=material?theme.onTint.alpha(.84f):theme.sub;
    canvas.text(displayName,{tx,hero.y+(material?22.f:17.f),tw,30},material?22.f:20.f,titleInk,730);
    if(!accountMeta.empty())
        canvas.text(accountMeta,{tx,hero.y+(material?52.f:45.f),tw,22},13,subInk,520);
    if(hasProduct&&diagPart&&!diagPart->label.empty()){
        const bool prem=diagPart->label==L"premium";
        statusPill({tx,hero.y+(material?78.f:70.f),tw,24},
            prem?L"Premium":diagPart->label==L"free"?L"Free":diagPart->label,
            prem?brand:Color::rgb(dark?0x93c5fd:0x1d4ed8));
    }else if(hasProfile){
        statusPill({tx,hero.y+(material?78.f:70.f),tw,24},L"Session active",brand);
    }
    y=hero.b()+12;

    if(pendingFlush){
        Rect warn{x,y,w,40};
        canvas.box(warn,tileRadius,Color::rgb(dark?0x3b2f15:0xfff3d6));
        canvas.text(L"Rotated token is held in memory pending disk save.",
                    {warn.x+16,warn.y,warn.w-32,warn.h},13,Color::rgb(dark?0xffdf99:0x6b4700),580);
        y=warn.b()+10;
    }

    // Actions row
    if(confirmOut){
        Rect ask{x,y,w,material?98.f:90.f};
        canvas.box(ask,tileRadius,theme.red.alpha(dark?.14f:.09f));
        canvas.text(L"Sign out of Spotify? This removes the DPAPI session files from this profile.",
                    {ask.x+16,ask.y+12,ask.w-32,26},13.5f,theme.ink,610);
        actionButton(cmd(10),{ask.x+16,ask.b()-46,164,material?36.f:32.f},ic::logout,L"Confirm sign out",
            theme.red,white,true);
        actionButton(cmd(11),{ask.x+188,ask.b()-46,104,material?36.f:32.f},ic::close,L"Cancel",
            soft,theme.ink,false);
        y=ask.b()+12;
    }else{
        const float bh=material?40.f:34.f;
        float bx=x;
        auto placeBtn=[&](int slot,wchar_t glyph,View label,float bw,Color fill,Color ink,bool prim){
            if(bx+bw>x+w+.5f){bx=x;y+=bh+8;}
            actionButton(cmd(slot),{bx,y,bw,bh},glyph,label,fill,ink,prim);
            bx+=bw+8;
        };
        if(authStage==L"revoked"){
            placeBtn(1,ic::login,L"Sign in again",156,brand,onSpotify,true);
        }else{
            placeBtn(6,ic::refresh,busy?L"Working…":L"Refresh profile",160,brand,onSpotify,true);
            placeBtn(7,ic::sync,L"Test token refresh",176,soft,theme.ink,false);
        }
        placeBtn(8,ic::logout,L"Sign out",112,theme.red.alpha(dark?.16f:.11f),theme.red,false);
        y+=bh+14;
    }

    // Session & Backend diagnostics card
    if(metaPart){
        std::vector<Str> lines;
        View rem=metaPart->body;
        while(!rem.empty()){
            auto nl=rem.find(L'\n');
            lines.emplace_back(rem.substr(0,nl));
            if(nl==View::npos)break;
            rem.remove_prefix(nl+1);
        }
        if(!metaPart->label.empty())lines.push_back(L"Device ID: "+metaPart->label+L"…");
        if(hasProduct&&diagPart&&diagPart->slot>0)
            lines.push_back(std::format(L"Product attributes: {}",diagPart->slot));

        const int cols=stacked||lines.size()<4?1:2;
        const int rows=(int(lines.size())+cols-1)/cols;
        const float rowH=material?36.f:31.f;
        const float diagH=44.f+float(rows)*rowH+10.f;
        Rect diag{x,y,w,diagH};
        canvas.box(diag,tileRadius,cardBg);
        if(!material)canvas.box(diag,tileRadius,theme.ink.alpha(.09f),1);
        canvas.text(L"Backend diagnostics",{diag.x+18,diag.y+12,diag.w-36,24},14.5f,theme.ink,690);
        const float colW=(diag.w-36.f)/float(cols);
        for(size_t i=0;i<lines.size();++i){
            int c=int(i)%cols,r=int(i)/cols;
            float lx=diag.x+18.f+float(c)*colW;
            float ly=diag.y+42.f+float(r)*rowH;
            auto sep=lines[i].find(L": ");
            if(sep!=Str::npos){
                canvas.text(lines[i].substr(0,sep),{lx,ly,colW*.44f,rowH},12.5f,theme.sub,510);
                canvas.text(lines[i].substr(sep+2),{lx+colW*.44f,ly,colW*.56f-10.f,rowH},12.5f,theme.ink,620);
            }else{
                canvas.text(lines[i],{lx,ly,colW-10.f,rowH},12.5f,theme.ink,540);
            }
            if(!material&&r+1<rows)canvas.line(lx,ly+rowH-1,lx+colW-12,ly+rowH-1,1,hair);
        }
        y=diag.b()+12;
    }
}
