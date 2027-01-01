#include "ui/app.h"
#include "ui/taskbar_flight.h"
#include "startup.h"
#include "ui/cover_frame.h"
#include "ui/lift.h"
#include "ui/dock_motion.h"
#include "ui/player_stage.h"
namespace pm {
void App::transport(Rect r,taskbar::Flight* transfer,float emphasis){
    bool pause=playing||playPending;
    bool noSkip=together.guest()&&!together.status.can(lan::SkipSongs);
    bool noPlay=together.guest()&&!together.status.can(lan::PlayPause);
    Part buttons[]{
        {A::Previous,ic::skip_previous,L"Previous song",false,Tone::Transport,false,1,noSkip,true},
        {A::Play,ic::play_arrow,pause?L"Pause":L"Play",pause,Tone::Play,false,1.09f,noPlay},
        {A::Next,ic::skip_next,L"Next song",false,Tone::Transport,false,1,noSkip,true}
    };
#if YADA_FULL
    if(dest.page==Page::Osu&&pulse.flight.live()){
        for(int i=0;i<3;++i)
            buttons[i].offsetY=(pulse.flight.at(4+i)-pulse.flight.at(9))*66;
    }
#endif
    for(auto& part:buttons)part.emphasis=emphasis;
    buttons[1].weight+=.38f*emphasis;
    if(canvas.bigSur)r=r.center(std::min(212.f+74*emphasis,r.w),r.h);
    connected(r,buttons,false,14,1,transfer);
}
void App::volumeBar(Rect hit,float s){
    // Keep both the pointer mapping and the surrounding layout still.
    // Only the thickness of the line changes under the pointer.
    auto& control=node(A::Volume,hit,L"Volume");
    control.range=control.hideTooltip=true;
    control.vertical=false;control.lo=0;control.hi=1;control.value=muted?0:volume;
    control.track=screen(hit);
    const bool focused=keyboard&&focus==control.key;
    const float u=focused?1.f:std::max(control.hover.unit(),control.press.unit());
    const float thickness=std::lerp(4.5f,11.f,u)*s;
    auto track=hit.center(canvas.bigSur?hit.w:std::max(1.f,hit.w-8),thickness);
    if(liquidSliders()){
        glassTrack(control,hit,float(control.value));
        control.status=std::format(L"{}%",int(std::round(control.value*100)));
    }else if(fader.recording&&pressed==control.key){
        fader.kind=Fader::Panel;fader.track=screen(track);
    }else drawFader({Fader::Panel,track},volumeFill.unit());
    if(focused)focusLayer(track,thickness*.5f,theme.ink,1.5f,-4);
}
void App::seekBar(Rect r){
    auto pos=scrub>=0?scrub:position;
    auto& n=node(A::Seek,r,L"Seek");n.range=true;n.value=pos;n.lo=0;n.hi=std::max(1.,length);
    float amp=reduce?0.f:3.5f*amplitude.unit();
    // A cached wave is replayed above the scene. When the sheet is up the
    // seek bar belongs to the underlying player and must stay behind it.
    if(liquidSliders()){
        glassTrack(n,r,length>0?std::clamp(float(pos/length),0.f,1.f):0.f);
    }else if(recordFrame&&upNext.lift.unit()<=.001f)waveBounds=r;
    else canvas.wave(r,length>0?float(pos/length):0.f,amp,float(std::fmod(clock*38,32.)),theme.accent,theme.onTint.alpha(.22f));
    if(n.key==focus&&keyboard)focusLayer(r,10,theme.accent,2);
    if((hot==n.key||n.key==pressed)&&length>0&&upNext.lift.unit()<=.001f){
        float inset=n.sliderScale>0?DimmingMotion::inset(r.w,n.sliderScale):4.f;
        auto x=std::clamp(mx,r.x+inset,r.r()-inset);
        Rect tip{x-28,r.y-26,56,27};
        canvas.box(tip,13,theme.ink);
        canvas.text(timeText(n.key==pressed?pos:length*(x-r.x-inset)/(r.w-2*inset)),tip,12,theme.surface,650,Mid);
    }
}
namespace {
using PlayerPlacement=playerStage::Placement;
PlayerPlacement sideLayout(Rect r,float aspect){
    aspect=std::clamp(aspect,1.f,16.f/9.f);
    PlayerPlacement p;
    r.h-=65;
    bool tight=r.h<650;
    auto inner=r.inset(std::clamp(r.w*.066f,18.f,32.f));
    float controls=tight?233.f:281.f;
    float maxArt=std::max(65.f,r.h-71-controls-16);
    // Reserve the entire volume capsule up front. Hovering the fader must
    // never resize the cover, move the title or change the playback targets.
    float s=std::min({inner.w,maxArt,r.w-76});
    float start=r.y+65+std::max(0.f,(maxArt-s/aspect)*.35f);
    p.album={r.cx()-s*.5f-14,start,s,s/aspect};
    float y=std::max(p.album.b()+10,r.b()-controls-9);
    float x=inner.x,w=inner.w;
    p.title={x,y,w,36};p.byline={x,y+34,w,26};
    y+=tight?63:72;
    p.seek={x,y,w,32};y+=32+(tight?30:39);
    p.buttons={x,y,w,tight?48.f:62.f};y=p.buttons.b()+(tight?10:15);
    p.actions={x,y,w,tight?40.f:48.f};
    return p;
}
PlayerPlacement smallPlacement(Rect r,float controlsWidth){
    PlayerPlacement p;
    float d=std::min(r.h-26.f,68.f);
    p.album={r.x+15,r.cy()-d*.5f,d,d};
    // Reserve the whole action row before distributing the remaining
    // space. Keep the transport usable at the minimum window width.
    float available=r.w-controlsWidth;
    bool medium=available>=550;
    float tw=medium?200.f:std::clamp(available*.39f,144.f,182.f);
    float tx=r.x+(medium?available*.55f-tw*.5f:available-tw);
    p.buttons={tx,r.cy()-23,tw,46};
    float x=p.album.r()+33;
    p.title={x,r.cy()-26,tx-x-14,26};
    p.byline={x,r.cy()+1,tx-x-14,23};
    p.seek={p.buttons.r()+18,r.cy()-18,medium?r.r()-controlsWidth-p.buttons.r()-18:0,36};
    if(p.seek.w<112){
        // At narrow widths put the timeline under the caption and controls.
        // It remains the same accessible range as the player expands.
        p.seek={x-3,r.b()-21,r.r()-x-19,19};
        p.buttons.y-=7;p.title.y-=7;p.byline.y-=7;
    }
    p.font=17;
    return p;
}
PlayerPlacement musicPlacement(Rect bar){
    PlayerPlacement p;
    bool compact=bar.w<665;
    p.buttons={bar.x+(compact?13:48),bar.cy()-21,compact?103.f:123.f,42};
    p.album={p.buttons.r()+(compact?8:43),bar.cy()-22,44,44};
    float left=p.album.r()+10,right=bar.r()-(compact?104:263);
    p.title={left,bar.y+6,right-left-6,21};
    p.byline=p.title.move(0,19);
    p.seek={left-3,bar.b()-22,p.title.w+6,18};
    p.font=14;
    return p;
}
float enter(float value,float start,float end){
    auto t=std::clamp((value-start)/(end-start),0.f,1.f);
    return t*t*(3-2*t);
}
}
void App::player(Rect bottom,Rect side,Rect full,taskbar::Flight* transfer){
    auto r=playerRect;auto t=active();if(!t)return;
    const bool artistFirst=!t->artist.empty()&&extensions.artistFirst();
    const auto& primaryText=artistFirst?t->artist:t->title;
    const auto& secondaryText=artistFirst?t->title:t->artist;
    auto tint=theme.player;
    auto ink=canvas.bigSur?theme.ink:theme.onTint;
    auto sub=mix(theme.sub,ink,.42f);
    float split=panel.unit(),grown=expand.unit();
    float lyricMix=stage.reveal.unit()*grown;
    bool onCover=lyricMix>.001f;
    // The music layout has a single compact transport, floating over the
    // shelves. Expanded playback and the taskbar use the full player below.
    if(canvas.bigSur&&!transfer&&!renderingTaskbarPanel&&!immersive&&!onCover&&grown<=.0001f){
        hitClip=r;
        upNext.rows=upNext.handle=upNext.chips={};
        panelLyrics.bounds={};
        auto& dockButton=node({A::Expand,0,2},r,L"Expand player");
        dockButton.connected=true;
        float round=r.h*.5f;
        auto plate=mix(theme.player,theme.surface,.25f);
        Lens lens{round,.15f+.15f*dockButton.hover.unit()};
        lens.pointerX=mx;lens.pointerY=my;
        lens.material=Lens::Material::MusicDock;
        canvas.glass(r,plate.alpha(1),lens);
        if(keyboard&&focus==dockButton.key)focusLayer(r,round,theme.accent,2);
        auto layout=musicPlacement(r);
        float cy=r.cy(),x=r.x+13;
        const bool compact=r.w<665;
        const float unit=compact?30.f:35.f;
        auto command=[&](Action a,wchar_t icon,View label,bool on=false){
            button(a,{x,cy-17,unit,34},icon,label,{},on?theme.accent:theme.ink,20,9,on,on);
            x+=unit;
        };
        if(!compact)command(A::Shuffle,ic::shuffle,L"Shuffle",playback.shuffled);
        transport(layout.buttons);x=layout.buttons.r();
        if(!compact)command(A::Repeat,playback.repeat==2?ic::repeat_one:ic::repeat,L"Repeat",playback.repeat!=0);
        artRect=layout.album;
        auto& artwork=node(A::Expand,artRect,L"Open player");
        artwork.artwork=artRect;
        if(flying!=current){
            float dx=artSwipe.get();
            canvas.mask(artRect,8);
            cover(current,artRect.move(dx*44,0),0);
            if(std::abs(dx)>.001f&&playback.queue.size()>1){
                int dir=dx>0?-1:1;
                auto slot=(playback.cursor+playback.queue.size()+dir)%playback.queue.size();
                cover(playback.queue[slot],artRect.move((dx+dir)*44,0),0);
            }
            canvas.unmask();
        }
        state(artwork,artRect,8,theme.ink);
        bool remote=together.temporary.contains(current);
        auto& heading=node({remote?A::FindRecording:(artistFirst?A::OpenArtist:A::OpenAlbum),current},layout.title,primaryText);
        titleLine(heading,primaryText,layout.title,layout.font,theme.ink,600,artistFirst?0:canvas.typography.song);
        auto& by=node({remote?A::FindRecording:(artistFirst?A::OpenAlbum:A::OpenArtist),current},layout.byline,secondaryText);
        titleLine(by,secondaryText,layout.byline,12.5f,theme.sub,450,artistFirst?canvas.typography.song:0);
        if(desktopLaunch||cfg.preview){
            launchParts[0]=artRect;launchParts[1]=layout.title;launchParts[2]=layout.byline;
            auto b=layout.buttons;
            for(int i=0;i<3;++i)launchParts[3+i]={b.x+i*b.w/3,b.y,b.w/3,b.h};
        }
        seekBar(layout.seek);
        x=layout.title.r()+6;
        if(!compact){
            if(remote)command({A::FindRecording,current},ic::search,L"Find recording");
            else command({A::Like,current},ic::favorite,t->liked?L"Unlike":L"Like",t->liked);
        }
        command({A::More,current},ic::more_horiz,L"Current song options");
        command(A::Lyrics,ic::lyrics,L"Lyrics",dest.page==Page::Lyrics);
        command({A::Nav,Id(Page::Queue)},ic::queue_music,L"Play queue",dest.page==Page::Queue);
        if(!compact){
            command(A::Mute,muted?ic::volume_off:ic::volume_up,muted?L"Unmute":L"Mute",muted);
            volumeBar({x+1,cy-15,66,30},1);
        }
        if(!metrics.presents)startup::once(startup::log.controls);
        return;
    }
    const dock::Path travel(split);
    float open=std::lerp(travel.vertical,1.f,grown);
    // Shield the controls from the moving page until the glass dock lands.
    float opaque=std::max(enter(open,.19f,.96f),enter(split,.01f,.27f)*(1-grown));
    opaque=std::max(opaque,enter(grown,.02f,.58f));
    auto corners=renderingTaskbarPanel?groups::Corners{{0,0},{0,0}}:
        paneCorners(presentedPage(),1,immersive?0.f:paneRadius*(1-lyricMix));
    if(canvas.bigSur&&!renderingTaskbarPanel&&!onCover&&!immersive){
        float corner=std::lerp(bottom.h*.5f,0.f,enter(grown,0,1));
        corners={{corner,corner},{corner,corner}};
    }
    // Crossfade the mini-player lens into the large player's own surface.
    // At full size the background never samples the scene behind it.
    const bool panelBackground=!immersive&&!onCover;
    if(panelBackground&&opaque<1){
        Lens glass{corners.bottom.trailing,.12f};
        glass.leftRadius=corners.bottom.leading;
        glass.topRadius=corners.top.trailing;
        glass.opacity=1-opaque;
        if(canvas.bigSur&&!renderingTaskbarPanel){
            glass.material=Lens::Material::MusicDock;
            glass.pointerX=mx;glass.pointerY=my;
            canvas.glass(r,mix(theme.player,theme.surface,.25f).alpha(1),glass);
        }else canvas.glass(r,theme.surface.alpha(.51f),glass);
    }
    canvas.mask(r,corners);hitClip=r;
    if(canvas.bigSur&&renderingTaskbarPanel&&panelBackground&&opaque<1)
        canvas.box(r,0,theme.player.alpha((dark?.24f:.37f)*(1-opaque)));
    if(opaque>0&&(!renderingTaskbarPanel||canvas.solidMaterials)){
        if(panelBackground)canvas.box(r,0,(dark?theme.surface:theme.panel).alpha(opaque));
        if(canvas.bigSur)canvas.box(r,0,theme.player.alpha(opaque));
        else canvas.gradient(r,0,theme.panel.alpha(.64f*opaque),tint.alpha(.76f*opaque),true);
    }
    if(grown>0&&!renderingTaskbarPanel&&!highContrast){
        float light=enter(grown,.02f,.94f)*(1-lyricMix);
        auto dye=mix(theme.accent,Color::rgb(seed),.66f);
        auto pool=mix(theme.alt,dye,.29f);
        canvas.gradient(r,0,dye.alpha((dark?.18f:.12f)*light),theme.bg.alpha(.72f*light),true);
        canvas.glow({r.x-.22f*r.w,r.y-.32f*r.h,r.w*.95f,r.h*1.36f},dye.alpha(.38f*light));
        canvas.glow({r.x+.46f*r.w,r.y+.49f*r.h,r.w*.82f,r.h*.97f},pool.alpha((dark?.16f:.13f)*light));
    }
    if(onCover)canvas.box(r,0,Color::rgb(0x000000).alpha(lyricMix));
    Canvas::GlassItems lit(canvas,panelBackground?1-opaque:0);
    const Rect playerSurface=r;
    const bool hasCaption=!canvas.bigSur&&!renderingTaskbarPanel&&!transfer&&!immersive;
    if(hasCaption||(canvas.bigSur&&!renderingTaskbarPanel&&!transfer&&!immersive)){
        // The expanded surface owns the caption in either layout.
        auto reserve=[](Rect& bounds,float height){bounds.y+=height;bounds.h-=height;};
        if(hasCaption)reserve(side,38);
        reserve(full,38*(1-lyricMix));
        reserve(r,38*(hasCaption?open:grown)*(1-lyricMix));
    }
    // Derive all three resting geometries before interpolation. Changing
    // orientation while the player expands must not change its target midway.
    constexpr float helpSlot=44;
    const float remixWidth=bottom.w>=660?100.f:40.f;
    const float remixLeft=92+helpSlot+remixWidth+4;
    const auto docked=canvas.bigSur?musicPlacement(bottom):smallPlacement(bottom,remixLeft+10);
    const float aspect=videoAspect.get();
    auto normal=sideLayout(side,aspect);
    // Side queue shrinks the playing artwork and pushes live controls UP to
    // the top above the rising queue (no duplicate cover inside the queue).
    const float sideQueue=upNext.lift.unit()*split*(1-grown);
    const bool pinnedSideQueue=split>.05f&&grown<.5f;
    // Reserve just a sleeve, an inline timeline and a single playback
    // row below the lyrics. Keep the same live controls through the move.
    const float lines=panelLyrics.reveal.unit()*(1-sideQueue);
    const float compact=std::max(lines,sideQueue);
    if(lines>0){
        float x=side.x+20,w=side.w-40,y=side.b()-146;
        normal.album=mix(normal.album,{x,y,46,46},lines);
        normal.title=mix(normal.title,{x+60,y-1,w-60,25},lines);
        normal.byline=mix(normal.byline,{x+60,y+24,w-60,22},lines);
        normal.font=std::lerp(normal.font,18.f,lines);
        normal.seek=mix(normal.seek,{x+43,y+51,w-86,30},lines);
        normal.buttons=mix(normal.buttons,{x+53,y+85,w-106,46},lines);
    }
    const float qTop=side.y+60.f;
    const float qHeaderBottom=qTop+136.f;
    if(sideQueue>0){
        float x=side.x+20,w=side.w-40,y=qTop;
        normal.album=mix(normal.album,{x,y,48,48},sideQueue);
        normal.title=mix(normal.title,{x+60,y+1,w-60,24},sideQueue);
        normal.byline=mix(normal.byline,{x+60,y+26,w-60,21},sideQueue);
        normal.font=std::lerp(normal.font,17.5f,sideQueue);
        normal.seek=mix(normal.seek,{x+43,y+53,w-86,26},sideQueue);
        normal.buttons=mix(normal.buttons,{x+53,y+82,w-106,44},sideQueue);
    }
    const auto big=playerStage::layout(full,aspect);
    const bool stageQueue=grown>=.94f&&!onCover&&!renderingTaskbarPanel;
    const float reveal=stageQueue?upNext.lift.unit():0.f;
    if(stageQueue)upNext.beginStage(current,int(playback.cursor),!reduce&&nowArt.unit()<1);
    else upNext.resetStage();
    const bool canFly=stageQueue&&!reduce&&nowArt.unit()<1&&
                      (big.landscape||reveal<.01f)&&!videoShowing()&&std::abs(artSwipe.x)<.001f;
    const auto& swipe=upNext.swipe;
    const bool swiping=stageQueue&&swipe.step&&previousCover==swipe.source&&
                       std::abs(artSwipe.x)<.0005f&&nowArt.unit()<1;
    const float slide=swiping?playerStage::slide(swipe.distance,nowArt.unit()):nowArt.unit();
    const bool airborne=canFly&&!swiping&&upNext.takeoff.w>0;
    auto& backCover=upNext.returning;
    // The old slot must still identify the same occurrence after a queue edit.
    if(!canFly||backCover.id!=previousCover||size_t(backCover.slot)>=playback.queue.size()||
       playback.queue[backCover.slot]!=backCover.id||!available(backCover.id))backCover={};
    if((airborne||backCover.id)&&flying==current)flying=0;
    const float simple=enter(grown,.08f,.68f);
    // All curves use the live spring coordinate, never the direction flag.
    // Let the sleeve clear the right column before lifting its labels.
    const float lift=big.landscape?std::lerp(grown,grown*grown*grown,split):grown;
    auto path=[&](Rect a,Rect b,Rect c){
        auto origin=travel.place(a,b);
        auto bounds=mix(origin,c,grown);
        bounds.y=std::lerp(origin.y,c.y,lift);
        return bounds;
    };
    // The cover follows the leading edge, but scales with the available
    // height on both axes. Keep the lift arc for full-screen expansion only.
    auto sleeve=travel.place(docked.album,normal.album);
    sleeve.w=std::lerp(docked.album.w,normal.album.w,travel.vertical);
    artRect=mix(sleeve,big.album,grown);
    if(big.landscape&&split>0){
        // Translate the right-hand sleeve first. Enlarging too early would
        // sweep the volume rail across the title during the turn.
        const float resize=std::lerp(grown,enter(grown,.39f,1.f),split);
        artRect.w=std::lerp(sleeve.w,big.album.w,resize);
        artRect.h=std::lerp(sleeve.h,big.album.h,resize);
        artRect.y=std::lerp(sleeve.y,big.album.y,resize);
    }
    auto arc=4*grown*(1-grown)*(1-split);
    if(canvas.bigSur&&!renderingTaskbarPanel){
        artRect.x=std::max(r.x+9,std::lerp(sleeve.x,big.album.x,1-(1-grown)*(1-grown)));
    }
    artRect.y=std::max(r.y+9,artRect.y-65*arc);
    if(onCover)artRect=mix(artRect,stagePlacement(full),lyricMix);
    const bool sideVideo=videoShowing()&&split>.05f&&grown<.99f&&!onCover;
    // Morph ONE single video surface between the full-bleed dissolved top
    // hero and artRect so opening Queue/Lyrics or expanding never reveals
    // a second rectangle inside the bleeding video.
    const float heroShape=sideVideo?enter(split,.45f,1.f)*(1.f-enter(compact,0.f,1.f))*(1.f-enter(grown,0.f,.85f)):0.f;
    const float dissolve=enter(heroShape,.35f,1.f);
    const float heroH=heroShape>0?std::min(r.h*.62f,std::max(sideLayout(side,aspect).byline.b()-r.y+44.f,r.w*.78f)):0.f;
    const Rect heroFullRect{r.x,r.y,r.w,heroH};
    const Rect heroRect=mix(artRect,heroFullRect,heroShape);
    const float heroRad=std::lerp(std::min(28.f,artRect.w*.165f),0.f,heroShape);
    auto layer=[&](float opacity,auto paint){
        if(opacity<.001f)return;
        auto begin=visible.size();
        if(opacity<.999f)canvas.mask(playerSurface,0,opacity);
        paint();
        if(opacity<.999f)canvas.unmask();
        if(opacity<.52f)visible.resize(begin);
    };
    if(heroShape>.001f&&(!flying||flying!=current)){
        // Dissolve the video smoothly across the upper half of the right Now
        // Playing panel, sitting underneath the top bar buttons.
        float fadeStart=std::lerp(heroRect.b(),heroRect.y+heroRect.h*.42f,dissolve);
        float fadeEnd=heroRect.b()+(1.f-dissolve)*heroRect.h*2.f;
        if(dissolve>.001f)canvas.fadeMask({heroRect.x,fadeStart,heroRect.w,std::max(1.f,fadeEnd-fadeStart)},false);
        drawVideoCover(heroRect,heroRad,1.f);
        if(dissolve>.001f)canvas.unmask();
        if(dissolve>.001f){
            canvas.gradient({heroRect.x,heroRect.y,heroRect.w,std::min(84.f,heroRect.h)},0,
                Color::rgb(0x06070d).alpha(.36f*dissolve),Color::rgb(0x06070d).alpha(0),true);
            float tintTop=std::max(heroRect.y,fadeStart-12.f);
            canvas.gradient({heroRect.x,tintTop,heroRect.w,std::max(1.f,heroRect.b()-tintTop)},0,
                tint.alpha(0),tint.alpha(.62f*dissolve),true);
        }
    }
    bool large=grown>.5f;
    layer(enter(open,.56f,.94f)*(1-enter(lyricMix,0,.36f)),[&]{
        float top=r.y+16-11*(1-open);
        // Keep the collapse button attached to the moving player, on the
        // same centre line as the native caption controls once docked.
        float dockedHeader=hasCaption?open:0.f;
        float captionY=playerSurface.y+roomMotion::windowButton(0,canvas.w(),{},0).cy()-framePad-19;
        button({A::Expand,1},{r.x+17,std::lerp(top,captionY,dockedHeader),38,38},ic::keyboard_arrow_down,
            large?L"Collapse player":L"Minimize player",theme.surface.alpha(.68f*(1-simple)),ink,22);
    });
    layer((1-simple)*enter(open,.56f,.94f)*(1-enter(lyricMix,0,.36f)),[&]{
        float top=r.y+16-11*(1-open);
        float dockedHeader=hasCaption?open:0.f;
        bool switchable=split>.5f&&(renderingTaskbarPanel||dest.page!=Page::Lyrics);
        const bool miniTabs=renderingTaskbarPanel&&upNext.open;
        const bool showWords=!miniTabs&&panelLyrics.enabled;
        const Part tools[]{
            {A::PanelLyrics,ic::mic,showWords?L"Show artwork in Now Playing":L"Show lyrics in Now Playing",showWords,Tone::Track},
            {A::Timer,stopAt?ic::bedtime:ic::timer,L"Sleep timer",stopAt>0,Tone::Track},
            {{A::Nav,Id(Page::Queue)},ic::queue_music,L"Play queue",renderingTaskbarPanel?miniTabs:dest.page==Page::Queue,Tone::Track}
        };
        auto group=std::span(tools).subspan(switchable?0:1);
        float width=44.f*group.size();
        float labelInset=std::lerp(63.f,20.f,dockedHeader);
        Rect label{r.x+labelInset,top,r.w-labelInset-25-width,38};
        if(switchable&&showWords){
            if(together.status.live){
                roomBadge({label.x,top,label.w-43,38},RoomEntry::Player);
                label={label.r()-38,top,38,38};
            }else label.w=78;
            auto& openList=node({A::Nav,Id(Page::Lyrics)},label,L"Open lyrics list");
            state(openList,label,18,ink);
            if(!together.status.live)canvas.text(L"Lyrics",{label.x+3,top,49,38},15,ink,700);
            animatedIcon(openList,ic::open_in_full,{label.r()-28,top,20,38},17,ink);
        }else if(together.status.live)roomBadge({label.x,top,std::min(180.f,label.w),38},RoomEntry::Player);
        else canvas.text(L"Now playing",label,15,ink,680);
        connected({r.r()-17-width,top,width,40},group);
    });
    auto firstControl=visible.size();
    auto fullTray=upNext.lift.unit()>=.99999f&&open>.999f&&!pinnedSideQueue;
    if(fullTray&&onCover){
        queueSheet(r,firstControl);
        canvas.unmask();return;
    }
    if(fullTray&&!stageQueue&&!(big.landscape&&grown>.999f)){
        auto area=r;area.y+=62;area.h-=62;
        queueSheet(area,firstControl,false,enter(grown,.32f,.94f));
        canvas.unmask();
        return;
    }
    layer(enter(lines,.55f,1)*enter(split,.88f,1)*(1-enter(grown,0,.15f)),[&]{
        panelLyricView({r.x+15,r.y+62,r.w-30,normal.title.y-side.y-74});
    });
    const bool heroSurface=heroShape>.001f;
    const Rect hitArt=dissolve>.5f?Rect{r.x,r.y+56.f,r.w,std::max(1.f,normal.title.y-r.y-64.f)}:artRect;
    auto& artworkButton=node(onCover?A::CoverTap:A::Expand,hitArt,onCover?(playing?L"Pause on cover":L"Play on cover"):
        open<.52f?L"Open player":large?L"Exit full player":L"Expand artwork");
    artworkButton.artwork=heroSurface?Rect{}:hitArt;
    if(!onCover&&!heroSurface)followPointer(artworkButton,hitArt);
    else artworkButton.hideTooltip=true;
    float hover=onCover?0:artworkButton.hover.unit(),down=onCover?0:artworkButton.press.unit();
    auto crop=artRect.inset(down*std::min(5.f,artRect.w*.035f));
    auto sleevePhoto=[&](Rect bounds,float fraction){
        float depth=std::max(hover,std::abs(fraction));
        float margin=reduce?0:bounds.w*std::lerp(.048f,.031f,grown)*depth;
        return bounds.inset(-margin).move(
            margin*std::clamp(-fraction-.78f*artworkButton.tiltX.get(),-1.f,1.f),
            -margin*.83f*artworkButton.tiltY.get());
    };
    bool carrying=!heroSurface&&peek.key==artworkButton.key;
    if(carrying)artworkButton.artwork=crop;
    float radius=std::lerp(canvas.bigSur?std::min(10.f,crop.w*.15f):std::min(28.f,crop.w*.165f)+hover*4-4*down,CoverFrame::radius(crop),lyricMix);
    const float sleeveAlpha=big.landscape?1.f:1-enter(reveal,.20f,.70f);
    float cardAlpha=heroShape>.001f?0.f:sleeveAlpha;
    if(renderingTaskbarPanel||desktopLaunch||cfg.preview){
        launchParts={};
        if(cardAlpha>.005f)launchParts[0]=artRect;
    }
    if(sleeveAlpha<.52f)artworkButton.disabled=true;
    if(!metrics.presents)startup::once(startup::log.artStart);
    if((!flying||flying!=current)&&cardAlpha>.005f){
        LiftOrigin origin(*this,artworkButton);
        if(cardAlpha<.999f)canvas.mask(crop,radius,cardAlpha);
        else canvas.mask(crop,radius);
        auto slice=[&](Id id,float fraction,bool full){
            if(!id||std::abs(fraction)>=1)return;
            auto bounds=crop.move(fraction*crop.w,0);
            auto photo=sleevePhoto(bounds,fraction);
            if(carrying&&id==current){peek.image=photo;peek.imageRadius=radius;}
            canvas.clip(bounds);
            if(id==current&&videoShowing()&&open>.05f)drawVideoCover(photo,0);
            else cover(id,photo,0,full);
            canvas.box(bounds,0,theme.bg.alpha(.25f*std::abs(fraction)));
            canvas.unclip();
        };
        if(swiping){
            // Keep the same two images and direction as the last drag frame.
            // Previous folds the outgoing image into its own queue slot below.
            if(backCover.id&&swipe.step<0){
                const float settle=playerStage::arrival(nowArt.unit());
                slice(current,(swipe.distance-1)*(1-settle),true);
            }else{
                slice(previousCover,-swipe.step*slide,true);
                slice(current,swipe.step*(1-slide),true);
            }
        }else if(backCover.id){
            // Uncover the previous song underneath the departing sleeve.
            slice(current,0,true);
        }else if(airborne){
            // Keep the previous sleeve underneath until the incoming art lands.
            if(previousCover&&available(previousCover))slice(previousCover,0,true);
            else canvas.box(crop,radius,theme.surface);
        }else if(std::abs(artSwipe.x)>.0005f&&playback.queue.size()>1){
            auto direction=artSwipe.x>0?-1:1;
            auto index=(playback.cursor+playback.queue.size()+direction)%playback.queue.size();
            slice(current,artSwipe.get(),true);slice(playback.queue[index],artSwipe.get()+direction,stageQueue);
        }else if(previousCover&&previousCover!=current&&available(previousCover)&&nowArt.unit()<1){
            slice(previousCover,-trackDirection*nowArt.unit(),true);
            slice(current,trackDirection*(1-nowArt.unit()),true);
        }else slice(current,0,true);
        if(!onCover&&!carrying&&!reduce&&!touching&&!modal&&hover>.01f){
            float level=playing?std::clamp(3.6f*audio->rms.load(std::memory_order_relaxed),0.f,1.f):0;
            yada::coverLight(canvas,crop,artworkButton.tiltX.get(),artworkButton.tiltY.get(),
                hover*(1-down),level,float(position*4));
        }
        canvas.unmask();
    }
    // Direct3D samples the just-rendered artwork outside all D2D layers.
    canvas.unmask();
    lift::Motion motion(artworkButton.bounds,carrying?peek.open.unit():0.f);
    auto visibility=motion.compact()*(1.f-enter(compact,0.f,.28f))*sleeveAlpha;
    auto visibleCrop=crop.move(0,motion.dy);
    if(!onCover&&dissolve<=.5f){
        auto count=visible.size();
        // Reveal the glass shoulder after the sleeve lands, in either direction.
        float rail=renderingTaskbarPanel&&transfer?CoverFrame::volumeReveal(transfer->p):1.f;
        if(visibility>0&&rail>0&&cardAlpha>.05f&&!(renderingTaskbarPanel&&flying==current))
            coverGlass(visibleCrop,radius,open,false,visibility*cardAlpha*rail*
                       (canvas.bigSur&&!renderingTaskbarPanel?enter(grown,.10f,.69f):1.f));
        if(carrying)visible.resize(count);
    }else if(onCover){
        // D3D samples the original artwork before text and outside D2D layers.
        auto count=visible.size();
        coverGlass(crop,radius,1.f,true);
        if(lyricMix<.65f||stage.controls.unit()<.45f)visible.resize(count);
    }
    canvas.mask(r,corners);
    if(!onCover&&dissolve>.001f&&lines<=.01f){
        // Recessed vertical volume groove tucked inside the video frame edge.
        float vTop=r.y+66.f;
        float vBottom=std::max(vTop+76.f,normal.title.y-18.f);
        float vh=std::min(190.f,vBottom-vTop);
        recessedVolume({r.r()-34.f,(vTop+vBottom-vh)*.5f,30.f,vh},dissolve);
    }
    if(lyricMix>=.36f){
        layer(enter(lyricMix,.36f,.96f),[&]{stagePlayer(r,crop,radius,firstControl,artworkButton);});
        canvas.unmask();return;
    }
    if(onCover)canvas.mask(r,0,1-enter(lyricMix,0,.36f));
    if(visibility>0){
        if(visibility<1)canvas.mask(visibleCrop,0,visibility);
        if(!heroSurface)state(artworkButton,visibleCrop,radius,theme.ink);
        else if(keyboard&&focus==artworkButton.key)focusLayer(hitArt,18,theme.accent,2,2);
        if(!onCover&&hover>.01f){
            auto badgeAnchor=dissolve>.5f?hitArt:artRect;
            bool insideVolume=dissolve>.5f||(videoShowing()&&open>.05f);
            float rx=insideVolume?badgeAnchor.r()-74:badgeAnchor.r()-45;
            Rect g{rx,badgeAnchor.b()-45+8*(1-hover)+motion.dy,36,36};
            canvas.box(g,18,theme.surface.alpha(.86f*hover));
            animatedIcon(artworkButton,large?ic::close_fullscreen:ic::open_in_full,g,20,ink.alpha(hover));
        }
        if(visibility<1)canvas.unmask();
    }
    // Only the secondary actions fade out when the layout rotates. The shared
    // title, transport, art and progress track move to their new positions.
    const float secondary=transfer?enter(transfer->p,.925f,.995f):1.f;
    // The large queue shares the backdrop with the transport. Fold the
    // controls away before its rows arrive instead of hiding them with a sheet.
    layer(1-enter(reveal,0,.32f),[&]{
        auto detail=enter(open,.64f,.97f);
        auto titleRect=path(docked.title,normal.title,big.title);
        if(!metrics.presents)startup::once(startup::log.artEnd);
        auto artistRect=path(docked.byline,normal.byline,big.byline);
        auto buttons=path(docked.buttons,normal.buttons,big.buttons);
        auto sliderRect=path(docked.seek,normal.seek,big.seek);
        if(canvas.bigSur&&grown>0&&!renderingTaskbarPanel){
            // Slide playback under the lifting sleeve, then arc into the column.
            float across=1-(1-grown)*(1-grown);
            buttons.x=std::lerp(docked.buttons.x,big.buttons.x,across);
            buttons.y=std::lerp(docked.buttons.y,big.buttons.y,grown*grown);
        }
#if YADA_FULL
        if(dest.page==Page::Osu&&pulse.flight.live()){
            auto wave=[&](int i){return (pulse.flight.at(i)-pulse.flight.at(9))*46;};
            titleRect.y+=wave(5);
            artistRect.y+=wave(7);
            sliderRect.y+=wave(8);
        }
#endif
        // While the caption is beside the sleeve, bound it by the live cover
        // and transport, not the two unrelated endpoint column widths.
        if(split>0&&split<1&&grown<1){
            // As the sleeve rounds the corner, slide the buttons clear of its
            // volume tab before letting the two settle on the same baseline.
            float overlap=artRect.r()+36-buttons.x;
            float room=std::max(0.f,r.b()-buttons.b()-10);
            float drop=std::clamp(artRect.b()+10-buttons.y,0.f,room);
            buttons.y+=drop*enter(overlap,-24,4)*(1-grown);
            float avoid=enter(artRect.b()+10-buttons.y,0,10)*(1-grown);
            float shiftRight=std::max(0.f,overlap)*avoid;
            buttons.x+=shiftRight;
            buttons.w=std::max(0.f,std::min(buttons.w,r.r()-buttons.x-14));
            float beside=(1-enter(travel.vertical,.31f,.48f))*(1-grown);
            float align=enter(split,.13f,.44f)*beside;
            float dy=(artRect.cy()-(titleRect.y+artistRect.b())*.5f)*align;
            titleRect.y+=dy;artistRect.y+=dy;
            float space=enter(buttons.y-artistRect.b(),2,26);
            float reserve=std::max(0.f,artRect.r()+154-buttons.x);
            buttons.x+=reserve*(1-space)*beside;
            buttons.w=std::max(0.f,std::min(buttons.w,r.r()-buttons.x-14));
            float right=std::lerp(titleRect.r(),std::lerp(buttons.x-14,r.r()-24,space),beside);
            titleRect.x=std::lerp(titleRect.x,artRect.r()+33,beside);
            titleRect.w=std::max(0.f,right-titleRect.x);
        }
        auto extra=path(docked.buttons,normal.actions,big.actions);
        bool cross=big.landscape&&grown>0&&grown<1;
        auto roomBesideArt=[&](Rect& box){
            if(!cross||box.y>artRect.b()+12)return;
            float rail=enter(artRect.cy()+std::min(116.f,artRect.h*.41f)-box.y,0,40);
            float edge=artRect.r()+13+30*rail;
            if(box.x>=edge)return;
            float left=std::lerp(box.x,edge,enter(artRect.b()+12-box.y,0,22));
            box.w=std::max(0.f,box.r()-left);box.x=left;
        };
        if(reveal>0){
            const float liftAway=enter(reveal,0,.4f);
            titleRect.y-=22*liftAway;artistRect.y-=23*liftAway;
            sliderRect.y-=32*liftAway;
            buttons=buttons.inset(4*liftAway).move(0,-46*liftAway);
        }
        roomBesideArt(buttons);
        roomBesideArt(sliderRect);
        roomBesideArt(extra);
        roomBesideArt(titleRect);
        artistRect.x=titleRect.x;artistRect.w=titleRect.w;
        auto w=titleRect.w;
        float reserve=detail*std::lerp(w>258?91.f:45.f,45.f,enter(simple,.38f,1));
        float captionWidth=w-reserve;
        float font=std::lerp(std::lerp(docked.font,normal.font,split),big.font,grown);
        float shift=trackDirection*19*(1-nowArt.unit())+15*artSwipe.get();
        // Keep the live title legible for the entire expansion and its reverse.
        float dockFade=1-enter(travel.vertical,.21f,.31f)+enter(travel.vertical,.48f,.77f);
        float readability=enter(captionWidth,40,80)*std::lerp(dockFade,1.f,enter(grown,0,.12f));
        if(renderingTaskbarPanel||desktopLaunch||cfg.preview){
            launchParts[0]=artRect;
            launchParts[1]=titleRect;launchParts[2]=artistRect;
            launchParts[1].w=launchParts[2].w=std::max(0.f,captionWidth);
            for(int i=0;i<3;++i)launchParts[3+i]={buttons.x+i*buttons.w/3,buttons.y,buttons.w/3,buttons.h};
        }
        if(transfer){
            transfer->title=titleRect;transfer->artist=artistRect;
            transfer->title.w=transfer->artist.w=captionWidth;
            transfer->font=font;transfer->buttons=buttons;
        }else layer(readability,[&]{
            const float phase=nowArt.unit();
            // Let the outgoing caption clear the stage before the next one arrives.
            const float opacity=stageQueue?enter(phase,.36f,.95f):phase;
            const float outgoing=stageQueue?1-enter(phase,0,.39f):1-phase;
            auto titleBox=titleRect;auto byBox=artistRect;
            titleBox.w=byBox.w=captionWidth;
            if(previousCover&&previousCover!=current&&outgoing>.05f){
                if(auto last=song(previousCover)){
                    auto prevShift=-trackDirection*15*(1-outgoing);
                    canvas.text((artistFirst?last->artist:last->title),titleBox.move(prevShift,0),font,ink.alpha(outgoing),760,Left,artistFirst?0:canvas.typography.song);
                    canvas.text((artistFirst?last->title:last->artist),byBox.move(prevShift*.62f,0),14+1.5f*open,sub.alpha(outgoing),520,Left,artistFirst?canvas.typography.song:0);
                }
            }
            auto& songTitle=node({together.temporary.contains(current)?A::FindRecording:(artistFirst?A::OpenArtist:A::OpenAlbum),current},titleBox,primaryText);
            titleLine(songTitle,primaryText,titleBox.move(shift,0),font,mix(ink,theme.accent,songTitle.hover.unit()*.72f).alpha(opacity),700+int(60*open),artistFirst?0:canvas.typography.song);
            if(keyboard&&focus==songTitle.key)focusLayer(titleBox,9,theme.accent,2);
            auto subtitle=mixState.choice.enabled||mixState.compare||fx.studio.custom||fx.studio.preset?
                std::format(L"{:.2f}× · {} · {}",resolveSpeed(fx,mixState).ratio(),mixTitle(),secondaryText):secondaryText;
            if(together.status.live)subtitle=roomCredit(playback.cursor,subtitle,false);
            if(playing&&audio->transition)subtitle=L"Auto Remix · "+subtitle;
            auto& by=node({together.temporary.contains(current)?A::FindRecording:(artistFirst?A::OpenAlbum:A::OpenArtist),current},byBox,subtitle);
            auto byInk=mix(sub,theme.accent,by.hover.unit()).alpha(opacity);
            auto activeSong=together.status.music.current();
            if(together.status.live&&captionWidth<164&&activeSong&&!activeSong->addedBy.empty()){
                // The compact dock has space for the contributor's name or
                // the lead-in, but rarely both. Keep the full label in UIA.
                auto compact=byBox.move(shift*.55f,0);
                canvas.icon(ic::playlist_add,{compact.x,compact.y,16,compact.h},15,byInk,true);
                compact.x+=19;compact.w=std::max(0.f,compact.w-19);
                titleLine(by,activeSong->addedBy,compact,13.5f+open,byInk,620);
            }else titleLine(by,subtitle,byBox.move(shift*.55f,0),14+1.5f*open,byInk,520,artistFirst?canvas.typography.song:0);
            if(keyboard&&focus==by.key)focusLayer(byBox,9,theme.accent,2);
        });
        layer(secondary*detail*enter(simple,.55f,1)*enter(w,97,198),[&]{
            button({A::More,current},{titleRect.r()-40,titleRect.y+8,40,40},ic::more_horiz,L"Playback and song options",{},ink,23);
        });
        layer(secondary*detail*(1-enter(simple,0,.55f))*enter(w,97,198),[&]{
            auto y=titleRect.y+7-4*compact;
            bool remote=together.temporary.contains(current);
            if(w>258)connected({titleRect.r()-86,y,86,42},{
                {{remote?A::FindRecording:A::Like,current},remote?ic::search:ic::favorite,remote?L"Find recording":t->liked?L"Unlike":L"Like",t->liked,Tone::Track},
                {{A::More,current},ic::more_vert,L"Current song options",false,Tone::Track}
            });else button({A::More,current},{titleRect.r()-41,y,41,42},ic::more_vert,L"Current song options",theme.surface,ink);
        });
        if(!metrics.presents)startup::once(startup::log.labels);
        float dockVisible=1-enter(std::lerp(travel.horizontal,1.f,grown),.07f,.31f);
        if(!canvas.bigSur)layer(dockVisible,[&]{
            const float cy=r.cy()+(docked.buttons.cy()-bottom.cy());
            auto shiftControl=[&](int index){
#if YADA_FULL
                if(dest.page==Page::Osu)return (pulse.flight.at(index)-pulse.flight.at(9))*62.f;
#endif
                return 0.f;
            };
            Rect remix{r.r()-remixLeft,cy-20+shiftControl(7),remixWidth,40};
            bool selected=dest.page==Page::Remix;
            auto bg=selected?theme.accent:theme.surface.alpha(.6f);
            auto fg=selected?theme.onAccent:ink;
            if(remixWidth>40)pill({A::Nav,Id(Page::Remix)},remix,ic::graphic_eq,soundTitle,bg,fg,selected);
            else button({A::Nav,Id(Page::Remix)},remix,ic::graphic_eq,fullEdition?L"Open Remix":L"Open equalizer",bg,fg,22,20,selected,selected);
            Part tools[]{
                {A::Lyrics,ic::lyrics,L"Lyrics",false,Tone::Track},
                {{A::Expand,0,2},ic::keyboard_arrow_up,L"Expand player",false,Tone::Track}
            };
            tools[0].offsetY=shiftControl(8);
            tools[1].offsetY=shiftControl(10);
            connected({r.r()-92-helpSlot,cy-20,82,40},tools);
            cornerButton({r.r()-50,cy-20+shiftControl(11),40,40});
        });
        if(!fullTray)layer(secondary*std::max(dockVisible+detail,enter(grown,0,.07f))*enter(sliderRect.w,46,112),[&]{seekBar(sliderRect);});
        float timing=enter(buttons.y-sliderRect.b(),17,30);
        layer(secondary*detail*timing*enter(sliderRect.w,147,205)*(1-enter(compact,0,.35f)),[&]{
            float x=sliderRect.x,y=sliderRect.b();
            canvas.text(timeText(scrub>=0?scrub:position),{x,y,62,21},12.5f,sub,620);
            layer(1-simple,[&]{
                Str formatLabel=t->format;
                if(mixState.choice.enabled||mixState.compare||fx.studio.custom||fx.studio.preset)
                    formatLabel=std::format(L"{:.2f}× · {}",resolveSpeed(fx,mixState).ratio(),mixTitle());
                else if(t->hz&&sliderRect.w>237)formatLabel+=std::format(L"  ·  {:g} kHz",t->hz/1000.);
#if YADA_FULL
                const bool canVideo=t->music()&&videoStatus.trackId==current&&videoStatus.available&&!videoStatus.failed;
                if(canVideo){
                    float avail=std::max(0.f,sliderRect.w-96.f);
                    float tagW=std::min(avail,canvas.text(formatLabel,{0,0,200,25},11,{},650)+16);
                    float toggleW=!formatLabel.empty()&&avail>=tagW+82.f?76.f:0.f;
                    if(toggleW>0){
                        float total=tagW+6+toggleW;
                        float left=sliderRect.cx()-total*.5f;
                        Rect badge{left,y-1,tagW,23};
                        canvas.box(badge,11.5f,ink.alpha(.07f));
                        canvas.text(formatLabel,badge,11,sub,650,Mid);
                        videoToggleControls({badge.r()+6,y-1,toggleW,23},ink,sub);
                    }else{
                        float w=avail>=50.f?std::min(76.f,avail):std::min(34.f,avail);
                        videoToggleControls({sliderRect.cx()-w*.5f,y-1,w,23},ink,sub);
                    }
                }else
#endif
                {
                    float tag=std::min(sliderRect.w-116.f,canvas.text(formatLabel,{0,0,200,25},11,{},650)+20);
                    Rect badge{sliderRect.cx()-tag/2,y,tag,21};
                    canvas.box(badge,11,ink.alpha(.07f));canvas.text(formatLabel,badge,11,sub,650,Mid);
                }
            });
            canvas.text(timeText(length),{sliderRect.r()-62,y,62,21},12.5f,sub,620,Right);
        });
        if(!transfer)layer(enter(buttons.w,60,98),[&]{transport(buttons,nullptr,grown);});
        if(!metrics.presents)startup::once(startup::log.controls);
        const Part shuffle{A::Shuffle,ic::shuffle,L"Shuffle",playback.shuffled,Tone::Track};
        const Part repeat{A::Repeat,playback.repeat==2?ic::repeat_one:ic::repeat,
            playback.repeat==0?L"Repeat off":playback.repeat==1?L"Repeat all":L"Repeat one",playback.repeat!=0,Tone::Track};
        layer(secondary*enter(compact,.82f,1),[&]{
            canvas.text(timeText(scrub>=0?scrub:position),{sliderRect.x-43,sliderRect.y,43,sliderRect.h},12,sub,620);
            canvas.text(timeText(length),{sliderRect.r(),sliderRect.y,43,sliderRect.h},12,sub,620,Right);
            connected({buttons.x-53,buttons.y,46,46},{shuffle});
            connected({buttons.r()+7,buttons.y,46,46},{repeat});
        });
        layer(secondary*detail*(1-simple)*enter(extra.w,163,228)*(1-enter(compact,0,.22f)),[&]{
            auto group=extra.move(0,std::max(23*(1-detail),buttons.b()+9-extra.y));
            canvas.box(group,canvas.bigSur?9:25,theme.surface.alpha(.58f));
            connected(group.inset(4),{
                shuffle,repeat,
                {A::Lyrics,ic::lyrics,L"Lyrics",dest.page==Page::Lyrics,Tone::Track},
                {{A::Nav,Id(Page::Remix)},ic::graphic_eq,soundTitle,dest.page==Page::Remix,Tone::Track}
            });
        });
    });
    if(open>.86f){
        auto area=r;
        const float column=big.landscape?grown:grown*(1-upNext.lift.unit());
        area.x=std::lerp(r.x,big.title.x-15,column);
        area.w=std::lerp(r.w,big.title.w+30,column);
        float topY=pinnedSideQueue?qHeaderBottom:r.y+62;
        area.y=topY;
        area.h=std::max(61.f,r.b()-topY);
        const float hideTray=std::max(panelLyrics.reveal.unit(),enter(lyricMix,0,.36f))*(1-upNext.lift.unit());
        area=area.move(0,(1-enter(open,.86f,1))*65+hideTray*68);
        const float quiet=enter(grown,.32f,.94f)*(1-enter(lyricMix,0,.36f));
        if(hideTray<.999f)layer(secondary,[&]{queueSheet(area,firstControl,pinnedSideQueue,quiet);});
        else upNext.travel=std::max(1.f,area.h-61);
    }
    if(airborne){
        auto p=nowArt.unit();
        auto card=playerStage::transfer(upNext.takeoff,crop,p);
        upNext.incoming=card;
        cover(current,card,std::lerp(std::min(upNext.takeoff.w*.22f,12.f),radius,p),true);
    }
    if(backCover.id){
        const float phase=nowArt.unit();
        const Rect start=backCover.from.w>0?backCover.from:crop;
        const bool visibleTarget=backCover.target.w>0;
        // A distant jump may put the old song outside the visible list.
        // In that case recede locally without inventing a destination row.
        const Rect end=visibleTarget?backCover.target:crop.center(crop.w*.78f,crop.h*.78f);
        const float alpha=visibleTarget?1.f:1-enter(phase,0,.78f);
        if(swiping&&swipe.step<0){
            const auto flight=playerStage::returnSwipe(crop,end,swipe.distance,phase);
            backCover.live=flight.photo;
            const float corner=std::lerp(radius,visibleTarget?backCover.radius:radius,phase);
            if(alpha>.001f){
                canvas.mask(flight.mask,corner,alpha);
                const float tintAlpha=.25f*swipe.distance*(1-flight.phase);
                // Unwind the drag's parallax crop continuously as the
                // returning image peels away from the sleeve.
                const auto photo=mix(sleevePhoto(flight.photo,swipe.distance),flight.photo,flight.phase);
                canvas.mask(flight.photo,corner*flight.phase);
                cover(backCover.id,photo,0,true);
                canvas.box(flight.photo,0,theme.bg.alpha(tintAlpha));
                canvas.unmask();
                canvas.unmask();
            }
        }else{
            backCover.live=playerStage::transfer(end,start,1-phase);
            if(alpha>.001f){
                if(alpha<.999f)canvas.mask(backCover.live,0,alpha);
                cover(backCover.id,backCover.live,std::lerp(radius,visibleTarget?backCover.radius:radius,phase),true);
                if(alpha<.999f)canvas.unmask();
            }
        }
    }
    if(onCover)canvas.unmask();
    canvas.unmask();
}
void App::recessedVolume(Rect hit,float opacity){
    if(opacity<=.001f||hit.h<24)return;
    auto& sliderControl=node(A::Volume,hit,L"Volume");
    sliderControl.range=sliderControl.vertical=sliderControl.hideTooltip=true;
    sliderControl.value=muted?0:volume;
    sliderControl.lo=0;sliderControl.hi=1;
    sliderControl.track=screen(hit);
    bool held=pressed==sliderControl.key;
    bool over=hot==sliderControl.key||(keyboard&&focus==sliderControl.key);
    volumeWidth.to(held||over);
    tick(volumeWidth,{485,.84});
    auto u=volumeWidth.unit();
    float width=std::lerp(5.f,13.f,u);
    Rect track=hit.center(width,std::max(12.f,hit.h-8));
    if(liquidSliders()&&opacity>.99f){
        glassTrack(sliderControl,hit,float(sliderControl.value));
        if(keyboard&&focus==sliderControl.key)focusLayer(hit,12,theme.ink,1.5f);
        return;
    }
    Fader level{Fader::Recessed,track,opacity,u};
    if(fader.recording&&held){
        fader.track=screen(track);fader.kind=level.kind;fader.opacity=opacity;fader.emphasis=u;
    }else drawFader(level,volumeFill.unit());
    if(keyboard&&focus==sliderControl.key)focusLayer(track,width*.5f,theme.ink,1.5f,-3);
}
void App::coverGlass(Rect crop,float radius,float open,bool onStage,float visibility){
    if(videoShowing()&&open>.05f){
        float opacity=(onStage?stage.controls.unit()*open:1.f)*visibility;
        if(opacity<=.001f||crop.w<56||crop.h<48)return;
        float height=std::min(crop.h*.73f,209.f);
        recessedVolume({crop.r()-34.f,crop.cy()-height*.5f-5,30.f,height+10},opacity);
        return;
    }
    auto fit=enter(crop.w,65,195)*(onStage?1.f:open);
    auto pad=std::lerp(3.f,CoverFrame::pad,fit);
    auto centre=crop.r()+std::lerp(12.f,19.f,fit);
    auto stageMix=onStage?enter(stage.reveal.unit(),0.f,.36f):0.f;
    auto opacity=std::lerp(1.f,stage.controls.unit()*open,stageMix);
    const float shoulder=opacity*visibility;
    const float targetCentre=centre;
    centre=std::lerp(crop.r()-26.f,targetCentre,shoulder);
    auto height=std::min(crop.h*.73f,209.f);
    auto hitWidth=std::lerp(22.f,36.f,fit);
    auto hit=Rect{targetCentre-hitWidth*.5f,crop.cy()-height*.5f-5,hitWidth,height+10};
    auto& sliderControl=node(A::Volume,hit,L"Volume");
    sliderControl.range=sliderControl.vertical=sliderControl.hideTooltip=true;
    sliderControl.value=muted?0:volume;
    sliderControl.lo=0;sliderControl.hi=1;
    sliderControl.track={hit.x,hit.y+1,hit.w,height+8};
    if(shoulder<=.47f)sliderControl.disabled=true;
    bool held=pressed==sliderControl.key;
    bool over=hot==sliderControl.key||(keyboard&&focus==sliderControl.key);
    volumeWidth.to(held||over);
    tick(volumeWidth,{485,.84});
    auto u=volumeWidth.unit();
    auto width=std::lerp(3.5f+fit*1.5f,11.f+fit*10.f,u);
    auto bowl=std::lerp(18.f+fit*10.f,22.f+fit*14.f,u);
    Rect chamber{targetCentre-bowl*.5f,crop.cy()-height*.5f-6,bowl,height+12};
    // The glass follows the outer contour and blends into the fader.
    // It is sampled before the fill so that the level always reads true.
    if(!flying||flying!=current){
        // The same clear lens surrounds the actual artwork at every size.
        // Only its right shoulder retracts when the lyrics controls sleep.
        // Keep the capture bounds and reflection scale stable during reveal.
        Lens surface{radius+pad,shoulder,0,0,-500,-500,chamber,15+11*fit,Lens::Material::Cover};
        if(canvas.solidMaterials)surface.joined.x=centre-bowl*.5f;
        surface.opacity=visibility;
        auto rim=CoverFrame::rim(crop,surface,onStage?stage.reveal.unit():0.f,playerRect.y,pad);
        canvas.glass(rim,theme.player,surface);
    }
    opacity=enter(shoulder,.47f,1.f);
    if(opacity<=.001f)return;
    if(liquidSliders()&&opacity>.99f){
        glassTrack(sliderControl,hit,float(sliderControl.value));
        if(keyboard&&focus==sliderControl.key)focusLayer(hit,12,theme.ink,1.5f);
        return;
    }
    Rect track{centre-width*.5f,crop.cy()-height*.5f,width,height};
    Fader level{Fader::Cover,track,opacity,u};
    if(fader.recording&&held){
        fader.track=track;fader.kind=level.kind;fader.opacity=opacity;fader.emphasis=u;
    }else drawFader(level,volumeFill.unit());
}
}
