// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/popover.h"
#include "ui/room_motion.h"

namespace pm {
namespace {
constexpr Id largeArt=0x8000000000000000ull;
float phase(float value,float from,float to){return flow::smooth((value-from)/(to-from));}
}
void App::roomCounter(Rect box,const Theme& colors,float opacity){
    const auto& room=together.status;
    canvas.circle(box.r()-3,box.y+4,11,colors.tint.alpha(opacity));
    canvas.text(std::to_wstring(room.people.size()),{box.r()-14,box.y-7,22,22},11,colors.onTint.alpha(opacity),720,Mid);
    if(!room.knocks.empty()||!room.requests.empty())
        canvas.circle(box.x+4,box.y+5,5,colors.alt.alpha(opacity));
}
void App::roomBadge(Rect box,RoomEntry entry){
    auto& room=together.status;
    if(!room.live||box.w<28)return;
    auto& n=node({A::Listen,Together::Open,int(entry)},box,L"Return to listening room",true);
    n.status=std::format(L"{} listening · {} requests",room.people.size(),room.requests.size());
    if(launchingFrom(entry)){n.hideTooltip=true;return;}
    auto b=box.inset(1.6f*n.press.unit());
    canvas.box(b,b.h/2,theme.tint);
    state(n,b,b.h/2,theme.onTint);
    roomMark(b,theme.onTint,1);
}
void App::roomMark(Rect b,Color ink,float opacity){
    auto& room=together.status;
    float x=b.x+std::min(22.f,b.w*.5f);
    for(int i=0;i<4;++i){
        float h=playing&&!reduce?float(11+6*std::sin(clock*7+i*2.1)):6+3.f*(i%3);
        canvas.box({x-8+4.5f*i,b.cy()-h*.5f,2.8f,h},1.4f,ink.alpha(opacity));
    }
    auto label=b.w>128?std::format(L"Together · {}",room.people.size()):std::to_wstring(room.people.size());
    if(b.w>54)canvas.text(label,{x+16,b.y,b.r()-x-24,b.h},13.5f,ink.alpha(opacity),690);
    if(!room.knocks.empty()||!room.requests.empty())canvas.circle(b.r()-4,b.y+5,5,theme.accent.alpha(opacity));
}

void App::roomPanel(DialogLayer& layer,bool activePanel){
    using T=Together;
    auto& t=together;
    auto& room=t.status;
    const Rect full{0,0,canvas.w(),canvas.h()};
    const float u=reduce?1.f:layer.reveal.unit();
    const float s=immersive?std::clamp(std::min(full.w/1280,full.h/780),.9f,2.75f):
        std::clamp(std::min(full.w/1370,full.h/840),.9f,1.45f);
    const float width=std::min(full.w-36*s,1190*s);
    const float height=std::min(full.h-116*s,642*s);
    const bool narrow=width<930*s;
    const float gap=12*s;
    auto board=full.center(width,height).move(0,8*s);
    auto inside=board.inset(14*s);
    float left=narrow?(inside.w-gap)*.505f:inside.w*.292f;
    Rect lobby{inside.x,inside.y,left,inside.h};
    Rect queue{inside.r()-inside.w*.351f,inside.y,inside.w*.351f,inside.h};
    Rect player{lobby.r()+gap,inside.y,(narrow?inside.r():queue.x-gap)-lobby.r()-gap,inside.h};
    if(activePanel){popup=full;menuList={};}
    hitClip=full;
    if(u<=.001f||height<1)return;
    if(activePanel&&!reduce&&(room.music.playing||t.busy))moving=true;
    struct Restore {Theme& target;Theme saved;~Restore(){target=saved;}} restore{theme,theme};
    tick(t.color,slowEffect);tick(t.sleeve,slow);tick(t.badge,fast);tick(t.detail,spatial);
    tick(t.arrival,slow);tick(t.queueSlide,spatial);tick(t.tab,spatial);tick(t.connection,spatial);
    tick(t.avatar,{335,.89});tick(t.shapeMotion,{185,.69});tick(t.nearbyMotion,spatial);
    t.playShape.to(room.music.playing);tick(t.playShape,{105,.78});
    moving|=t.rows.advance(dt,reduce);
    for(auto& row:t.presence){tick(row.appear,spatial);tick(row.slot,spatial);}
    std::erase_if(t.presence,[](const auto& row){return !row.appear.active()&&row.appear.goal==0;});
    if(t.paletteReady)theme=t.before.blend(t.palette,t.color.unit());
    // The wallpaper and the new controls share a reveal. The window
    // controls are always drawn separately at their animated positions.
    auto origin=layer.source.w>0?layer.source:Rect{20,full.h-66,46,46};
    auto transition=roomMotion::at(origin,board,full,u);
    auto reveal=transition.sheet;
    auto radius=std::min({reveal.w*.5f,reveal.h*.5f,std::lerp(origin.h*.5f,40*s,u)});
    const float headerY=std::min(20*s,(board.y-39*s)*.5f);
    const float trailing=full.w-(immersive?59:205)*s;
    const Rect screenButton{trailing,headerY,(immersive?42.f:45.5f)*s,40*s};
    bool badge=layer.subject.slot!=int(RoomEntry::Rail);
    auto launch=badge?restore.saved.tint:room.live?restore.saved.accent:restore.saved.high;
    auto fill=mix(launch,theme.accent,phase(u,0,.19f));
    // Sample the cover and the glass once at their resting resolution.
    // Rendering the blur anew at every intermediate width used to grow
    // the D3D copy buffer and flush the entire library on each frame.
    int wallResolution=current?canvas.imageSize(current|largeArt):0;
    if(!wallResolution&&current)wallResolution=-canvas.imageSize(current);
    if(u>.025f&&(!t.wallpaper.bitmap||t.wallId!=current||t.wallQuality!=wallResolution||
       t.wallSeed!=t.paletteSeed||t.wallDark!=dark)){
        t.wallId=current;t.wallQuality=wallResolution;t.wallSeed=t.paletteSeed;t.wallDark=dark;
        const auto& roomPalette=t.paletteReady?t.palette:theme;
        canvas.swapPage(t.wallpaper);
        canvas.beginPage(full,roomPalette.bg);
        auto photo=full.inset(-std::min(full.w,full.h)*.02f);
        if(!wallResolution||!canvas.image(wallResolution>0?current|largeArt:current,photo,0)){
            canvas.gradient(full,0,roomPalette.bg,roomPalette.tint,true);
            canvas.glow({-.18f*full.w,.11f*full.h,.85f*full.w,full.h},roomPalette.accent.alpha(.42f));
            canvas.glow({.48f*full.w,-.31f*full.h,.81f*full.w,full.h},roomPalette.alt.alpha(.61f));
        }
        canvas.gradient(full,0,roomPalette.bg.alpha(dark?.45f:.58f),roomPalette.bg.alpha(dark?.57f:.68f),true);
        canvas.endPage();canvas.swapPage(t.wallpaper);
        t.wallBlur=-1;
    }
    auto wallpaper=[&](float alpha){
        canvas.swapPage(t.wallpaper);canvas.drawPage(full,false,alpha);canvas.swapPage(t.wallpaper);
    };
    if(u>.14f&&(!t.glass.bitmap||t.wallBlur!=canvas.glassBlur||t.solid!=canvas.solidMaterials)){
        const auto& roomPalette=t.paletteReady?t.palette:theme;
        t.wallBlur=canvas.glassBlur;t.solid=canvas.solidMaterials;
        canvas.beginLayer(t.glass,roomPalette.bg);
        wallpaper(1);
        popover::shadow(canvas,board,40*s,1);
        canvas.panelGlass(board,40*s,roomPalette,-500,-500,1);
        canvas.box(board,40*s,roomPalette.bg.alpha(dark?.55f:.59f));
        canvas.endLayer(t.glass);
    }
    if(u>=1)canvas.drawLayer(t.glass,full,full);
    else{
        if(transition.background<1)canvas.mask(transition.wallpaper,30*s*(1-transition.background));
        wallpaper(phase(u,.015f,.21f));
        if(transition.background<1)canvas.unmask();
        auto refract=phase(u,.145f,.35f);
        popover::shadow(canvas,reveal,radius,u);
        if(refract<1)canvas.box(reveal,radius,fill);
        if(refract>0){
            canvas.mask(reveal,radius);
            canvas.drawLayer(t.glass,full,full,refract);
            canvas.unmask();
        }
    }
    canvas.box(reveal,radius,theme.ink.alpha(.11f*u),1);
    if(transition.icon>0){
        auto mark=badge?restore.saved.onTint:room.live?restore.saved.onAccent:restore.saved.ink;
        auto ink=mix(mark,theme.onAccent,phase(u,0,.19f));
        if(badge)roomMark(reveal.center(origin.w,origin.h),ink,transition.icon);
        else{
            canvas.rotatingIcon(ic::headphones,reveal,23+25*u,ink.alpha(transition.icon),-106*phase(u,0,.58f),room.live);
            if(room.live)roomCounter(reveal.center(origin.w,origin.h),restore.saved,transition.icon);
        }
    }
    // Keep the room at its final pixel grid behind the moving clip.
    // Only the caption buttons travel between the two title bars.
    auto paintGroup=[&](int part,bool interactive){
        if(narrow&&part==0){
            Rect tabs{lobby.x,lobby.y,lobby.w,42*s};
            if(room.live){
                connected(tabs,{
                    {{A::Listen,T::Members},ic::group_work,L"Lobby",!t.upcoming,Tone::Glass,true},
                    {{A::Listen,T::Upcoming},ic::queue_music,L"Up next",t.upcoming&&t.panel==T::Panel::Queue,Tone::Glass,true},
                    {{A::Listen,T::Inbox},ic::playlist_add,L"Requests",t.upcoming&&t.panel==T::Panel::Requests,Tone::Glass},
                    {{A::Listen,T::History},ic::history,L"Room activity",t.upcoming&&t.panel==T::Panel::Activity,Tone::Glass}
                },false,13*s);
                if(!room.requests.empty()&&(!t.upcoming||t.panel!=T::Panel::Requests)){
                    auto tag=tabs.r()-.225f*tabs.w;
                    canvas.circle(tag,tabs.y+7*s,(4+2*(1-t.badge.unit()))*s,theme.alt);
                }
                if(t.upcoming&&!room.knocks.empty())canvas.circle(tabs.x+14*s,tabs.y+7*s,4*s,theme.alt);
            }else connected(tabs,{
                {{A::Listen,T::Members},ic::headphones,L"Room",!t.upcoming,Tone::Glass,true},
                {{A::Listen,T::Upcoming},ic::queue_music,L"Up next",t.upcoming,Tone::Glass,true}
            },false,13*s);
        }
        auto area=lobby;
        if(narrow){area.y+=50*s;area.h-=50*s;}
        if(part==0){
            if(!narrow||!t.upcoming)roomLobby(area,s,1,interactive);
            else roomList(layer,area,s,1,interactive,true);
        }else if(part==1)roomPlayer(player,s,1);
        else if(part==2){
            if(!narrow)roomList(layer,queue,s,1,interactive,false);
        }else{
            hitClip=full;
            auto y=headerY;
            auto chrome=theme.surface.alpha(.77f);
            button({A::Listen,T::Return},{18*s,y,40*s,40*s},ic::arrow_back,L"Back to player",chrome,theme.ink,21*s);
            canvas.text(L"Listen together",{70*s,y,195*s,40*s},19*s,theme.ink,730);
            if(room.live&&full.w>884*s){
                auto label=std::format(L"{} listening",room.people.size());
                Rect mark{249*s,y+4*s,126*s,32*s};
                canvas.box(mark,16*s,chrome);
                canvas.circle(mark.x+16*s,mark.cy(),4*s,theme.accent);
                canvas.text(label,{mark.x+29*s,mark.y,mark.w-35*s,mark.h},13*s,theme.ink,610);
            }
            if(current){
                bool wide=full.w>850*s;
                float w=(wide?240:92)*s;
                connected({trailing-w-12*s,y,w,40*s},{
                    {{A::Listen,T::Remix},ic::auto_awesome,L"Remix",false,Tone::Track,wide},
                    {{A::Listen,T::Equalizer},ic::equalizer,L"Equalizer",false,Tone::Track,wide}
                },false,13.5f*s);
            }
            auto& screenMode=node(A::Fullscreen,screenButton,immersive?L"Exit full screen":L"Full screen");
            groupCell(screenButton,groups::ends(0,immersive?1:4,20*s,6*s),
                theme.surface.alpha(.64f),&screenMode,theme.onTint,false);
            canvas.icon(immersive?ic::close_fullscreen:ic::open_in_full,
                screenButton.move(0,screenMode.press.unit()-screenMode.hover.unit()),21*s,theme.onTint);
            if(!t.error.empty()||(!t.feedback.empty()&&clock<t.feedbackUntil)){
                bool error=!t.error.empty();
                auto text=error?View(t.error):View(t.feedback);
                float w=std::min(full.w-25*s,canvas.text(text,{0,0,700*s,40*s},13.5f*s,{},610)+43*s);
                Rect notice{full.cx()-w/2,board.b()+8*s,w,33*s};
                canvas.box(notice,17*s,error?theme.red:theme.tint);
                canvas.text(text,notice,13.5f*s,error?theme.surface:theme.onTint,610,Mid);
            }
        }
    };
    if(u>=1){
        t.prepared=0;
        for(int part=0;part<4;++part)paintGroup(part,activePanel);
        if(!immersive)windowButtons(screenButton,1,restore.saved.ink);
        if(activePanel&&t.avatar.unit()>.001f)avatarPanel(s);
        return;
    }
    // Spread the initial layout across the launch, before the content is
    // visible. A reversal reuses the same surfaces and the same spring.
    constexpr float start[]{.015f,.06f,.12f,.17f};
    if(t.prepared<4&&u>=start[t.prepared]){
        const auto count=visible.size();
        canvas.beginOverlay(t.foreground,t.prepared==0);
        do{
            paintGroup(t.prepared++,false);
        }while(t.prepared<4&&transition.content>.001f);
        canvas.endLayer(t.foreground);
        visible.resize(count);
        hitClip=full;
    }
    if(t.prepared==4&&transition.content>.001f){
        canvas.mask(reveal,radius);
        canvas.drawLayer(t.foreground,board,board,transition.content);
        canvas.unmask();
        // No delayed entrance for Remix, Equalizer, Back or Full screen.
        // Reveal them in place, at the same instant as their background.
        if(transition.background<1)canvas.mask(transition.wallpaper,30*s*(1-transition.background));
        Rect header{0,0,full.w,board.y};
        Rect status{0,board.b(),full.w,full.b()-board.b()};
        canvas.drawLayer(t.foreground,header,header);
        canvas.drawLayer(t.foreground,status,status);
        if(transition.background<1)canvas.unmask();
    }
    if(activePanel)blockBelow();
    if(!immersive)windowButtons(screenButton,transition.caption,restore.saved.ink);
}

void App::roomPlayer(Rect area,float s,float open){
    using T=Together;
    auto& t=together;auto& room=t.status;auto& m=room.music;
    auto entry=m.current();
    auto group=motion(area,open,1,flow::Axis::None);
    float a=std::min(s,area.h/484);
    auto line=[&](float top,float h){return Rect{area.x,top,area.w,h*a};};
    float edge=std::min(area.w-39*a,area.h-289*a);
    float space=std::max(0.f,area.h-edge-289*a);
    float y=area.y+space*.19f;
    SYSTEMTIME time{};GetLocalTime(&time);
    constexpr View days[]{L"Sun",L"Mon",L"Tue",L"Wed",L"Thu",L"Fri",L"Sat"};
    auto calendar=std::format(L"{}  {:02}",days[time.wDayOfWeek],time.wDay);
    auto stamp=std::format(L"{:02}:{:02}",(time.wHour+11)%12+1,time.wMinute);
    auto clockBox=line(y,33).center(196*a,32*a);
    auto day=Rect{clockBox.x,clockBox.y+2*a,69*a,28*a};
    canvas.box(day,14*a,theme.tint.alpha(.82f));
    canvas.text(calendar,day,12.5f*a,theme.onTint,680,Mid);
    canvas.text(stamp,{day.r()+7*a,clockBox.y,78*a,clockBox.h},23.5f*a,theme.ink,710,Mid);
    canvas.text(time.wHour<12?L"AM":L"PM",{clockBox.r()-40*a,clockBox.y+2*a,36*a,clockBox.h},14*a,theme.accent,730,Mid);
    y+=49*a+space*.1f;
    auto art=area.center(edge,edge);art.y=y;
    auto arrive=t.arrival.unit(),fresh=t.sleeve.unit();
    float arrivalAngle=(1-open)*17+(1-t.sleeve.get())*21;
    float breathe=reduce?0.f:float(std::sin(clock*1.08))*t.playShape.unit();
    float playingShape=t.playShape.unit();
    float radius=std::clamp(.93f-.24f*playingShape+.055f*breathe,0.f,1.f);
    if(entry){
        auto& sleeve=node({A::Listen,T::Lyrics},art,L"Lyrics");
        sleeve.status=entry->title;
        float lift=reduce?0:sleeve.hover.unit()-sleeve.press.unit()*1.4f;
        // The image stays upright and at full resolution. Two consecutive
        // shapes meet in the circular pose on a track change.
        if(t.priorCover&&fresh<1){
            auto old=art.inset(edge*.15f*fresh).move(-28*a*fresh,0);
            canvas.mask(old,0,1-fresh);
            canvas.maskForm(old,shape::Form::SoftSquare,radius*(1-fresh),-16*fresh,shape::Start::Circle);
            cover(t.priorCover,old.inset(-edge*.03f),0,true);
            canvas.unmask();canvas.unmask();
        }
        auto box=art.inset(edge*(.088f*(1-t.sleeve.get())+.10f*(1-open)-lift*.008f)).move(23*a*(1-fresh),0);
        float tilt=arrivalAngle+breathe*1.35f-1.5f*lift;
        auto silhouette=shape::Form::SoftSquare;
        float form=(radius-.16f*lift)*phase(fresh,.19f,1)*phase(open,.25f,1);
        if(fresh<1)canvas.mask(box,0,fresh);
        canvas.form(box.inset(-10*a),theme.tint.alpha(.34f),silhouette,form*.91f,tilt-4+3*breathe,shape::Start::Circle);
        canvas.form(box.inset(-5*a),theme.ink.alpha(.22f),silhouette,form,tilt,shape::Start::Circle);
        canvas.maskForm(box,silhouette,form,tilt,shape::Start::Circle);
        cover(current,box.inset(-edge*(.018f+.12f*(1-fresh))),0,true);
        canvas.unmask();
        float hint=keyboard&&focus==sleeve.key?1.f:sleeve.hover.unit();
        if(hint>0){
            auto badge=box.center(47*a,47*a).move(0,(1-hint)*8*a);
            canvas.box(badge,badge.h/2,theme.surface.alpha(.85f*hint));
            canvas.icon(ic::lyrics,badge,23*a,theme.ink.alpha(hint),true);
        }
        if(fresh<1)canvas.unmask();
    }else{
        float turn=reduce?0:float(std::sin(clock*.78)*6);
        auto r=art.inset(edge*.11f);
        canvas.form(r.move(-edge*.105f,edge*.025f),theme.alt.alpha(.58f),shape::Form::Clover,.83f,-27-turn);
        canvas.form(r.move(edge*.105f,-edge*.02f),theme.ink.alpha(.13f),shape::Form::Fan,open,26+turn);
        canvas.form(r,theme.tint,shape::Form::Cookie,open,-9+turn);
        canvas.rotatingIcon(ic::headphones,r,edge*.38f,theme.onTint,turn*.72f,true);
    }
    y=art.b()+18*a+space*.18f;
    auto songTitle=line(y,34);
    View name=entry?View(entry->title):t.guest()?L"Waiting for music":L"Choose a song";
    Str by=entry?(room.live?roomCredit(m.cursor,entry->artist,false):entry->artist):
        room.live?L"Build the queue together":L"Listen with friends nearby";
    auto& n=node({A::Text,0,200},songTitle,name);
    n.status=by;
    if(arrive<1){
        canvas.text(t.priorSong.title,songTitle.move(0,-19*a*arrive),23*a,theme.ink.alpha(1-arrive),730,Mid);
        canvas.text(t.priorSong.artist,line(y+34*a,21).move(0,-19*a*arrive),14*a,theme.sub.alpha(1-arrive),500,Mid);
    }
    canvas.text(name,songTitle.move(0,19*a*(1-t.arrival.get())),23*a,theme.ink.alpha(arrive),735,Mid);
    canvas.text(by,line(y+34*a,21).move(0,15*a*(1-t.arrival.get())),14*a,theme.ink.alpha(.8f*arrive),550,Mid);
    y+=66*a+space*.1f;
    auto w=std::min(301*a,area.w-24*a);
    auto seek=line(y,30).center(w,29*a);
    double pos=scrub>=0?scrub:position;
    double duration=m.duration;
    if(entry&&duration>0&&(!t.guest()||room.can(lan::SkipSongs))){
        auto& control=node(A::Seek,seek,L"Seek");
        control.range=true;control.lo=0;control.hi=duration;control.value=pos;
        if(keyboard&&control.key==focus)canvas.box(seek,10*a,theme.accent,1.5f);
    }
    float progress=duration>0?float(std::clamp(pos/duration,0.,1.)):0;
    canvas.wave(seek,progress,reduce?0:3*a*playingShape,float(std::fmod(clock*32,32.)),theme.accent,theme.ink.alpha(.23f));
    auto timings=Rect{seek.x,seek.b()-3*a,seek.w,19*a};
    canvas.text(timeText(pos),timings,12*a,theme.ink,510);
    canvas.text(duration>0?timeText(duration):L"–:––",timings,12*a,theme.ink,510,Right);
    y+=54*a+space*.1f;
    if(entry){
        bool play=!t.guest()||room.can(lan::PlayPause),skip=!t.guest()||room.can(lan::SkipSongs);
        bool edit=!t.guest()||room.can(lan::EditQueue);
        auto controls=line(y,55).center(std::min(312*a,area.w-12*a),55*a);
        connected(controls,{
            {A::Shuffle,ic::shuffle,L"Shuffle",m.shuffled,Tone::Track,false,.79f,!edit},
            {{A::Listen,T::Previous},ic::skip_previous,L"Previous song",false,Tone::Transport,false,1,!skip},
            {{A::Listen,T::Toggle},ic::play_arrow,play?(m.playing?L"Pause":L"Play"):L"Host playback",
             m.playing,Tone::Play,false,1.42f,!play},
            {{A::Listen,T::Next},ic::skip_next,L"Next song",false,Tone::Transport,false,1,!skip},
            {A::Repeat,m.repeat==2?ic::repeat_one:ic::repeat,
                m.repeat==2?L"Repeat one":m.repeat?L"Repeat all":L"Repeat off",m.repeat!=0,Tone::Track,false,.79f,!edit}
        });
    }else if(!t.guest()||room.can(lan::RequestSongs)){
        pill({A::Listen,room.live?T::Compose:T::Library},line(y,55).center(188*a,46*a),ic::library_music,
            L"Choose music",theme.accent,theme.onAccent,false,14*a);
    }
    y+=65*a+space*.12f;
    volumeBar(line(y,38).center(std::min(218*a,area.w-26*a),38*a),a);
}
}
