// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/popover.h"
#include "ui/room_motion.h"
#include "ui/room_icons.h"
#include "plugins/market.h"

namespace pm {
namespace {
constexpr Id largeArt=0x8000000000000000ull;
float phase(float value,float from,float to){return flow::smooth((value-from)/(to-from));}
struct PlayerArt {float scale,space;Rect box;};
PlayerArt playerArt(Rect area,float s,bool karaoke){
    const float extra=karaoke?48.f:0.f;
    const float a=std::min(s,area.h/(484+extra*.5f));
    const float edge=std::min(area.w-39*a,area.h-(289+extra)*a);
    const float space=std::max(0.f,area.h-edge-(289+extra)*a);
    return {a,space,{area.cx()-edge*.5f,area.y+(49+extra)*a+space*.29f,edge,edge}};
}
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
    auto singer=fullEdition?room.member(room.music.karaoke.singer):nullptr;
    auto& n=node({A::Listen,Together::Open,int(entry)},box,singer?L"Return to karaoke room":L"Return to listening room",true);
    n.hideTooltip=true;
    n.status=singer?L"Current singer · "+singerNames(room.music.onStage()):
        std::format(L"{} listening · {} requests",room.people.size(),room.requests.size());
#if YADA_FULL
    if(together.startingMic)n.status+=L" · Starting mic · Ctrl + Shift + M to cancel";
    else if(together.sharingMic)n.status+=L" · Mic live · Ctrl + Shift + M to mute";
#endif
    if(launchingFrom(entry))return;
    auto b=box.inset(1.6f*n.press.unit());
    canvas.box(b,b.h/2,theme.tint);
    state(n,b,b.h/2,theme.onTint);
    roomMark(b,theme.onTint,1);
}
void App::roomMark(Rect b,Color ink,float opacity){
    auto& room=together.status;
    float x=b.x+std::min(22.f,b.w*.5f);
    if(fullEdition&&room.music.karaoke.singer)canvas.icon(together.sharingMic?ic::mic:ic::mic_off,{x-12,b.y,24,b.h},20,
        (together.sharingMic?theme.red:ink).alpha(opacity),true);
    else for(int i=0;i<4;++i){
        float h=playing&&!reduce?float(11+6*std::sin(clock*7+i*2.1)):6+3.f*(i%3);
        canvas.box({x-8+4.5f*i,b.cy()-h*.5f,2.8f,h},1.4f,ink.alpha(opacity));
    }
    auto label=b.w>128?std::format(L"{} · {}",fullEdition&&room.music.karaoke.singer?L"Karaoke":L"Together",room.people.size()):
        std::to_wstring(room.people.size());
    if(b.w>54)canvas.text(label,{x+16,b.y,b.r()-x-24,b.h},13.5f,ink.alpha(opacity),690);
    if(!room.knocks.empty()||!room.requests.empty())canvas.circle(b.r()-4,b.y+5,5,theme.accent.alpha(opacity));
}

void App::roomPanel(DialogLayer& layer,bool activePanel){
    using T=Together;
    auto& t=together;
    auto& room=t.status;
    const Rect full{0,0,canvas.w(),canvas.h()};
    const float u=reduce?1.f:layer.reveal.unit();
    const bool settled=u>=1.f&&layer.background.covered();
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
    if(!layer.roomVisible()||width<1||height<1)return;
    if(activePanel&&!reduce&&(room.music.playing||t.bassEnv>.002f||t.energyEnv>.002f))moving=true;
    struct Restore {Theme& target;Theme saved;~Restore(){target=saved;}} restore{theme,theme};
    tick(t.color,slowEffect);tick(t.sleeve,slow);tick(t.badge,fast);tick(t.detail,spatial);
    tick(t.arrival,slow);tick(t.queueSlide,spatial);tick(t.tab,spatial);
    tick(t.connection,{300,.96});
    t.livePill.to(room.live?1:0);
    tick(t.livePill,{300,.94});
    tick(t.knockReveal,{290,.88});tick(t.countPulse,{420,.64});
    tick(t.avatar,{335,.89});tick(t.shapeMotion,{185,.69});tick(t.nearbyMotion,spatial);
    t.playShape.to(room.music.playing);tick(t.playShape,{105,.78});
    moving|=t.rows.advance(dt,reduce);
    for(auto& row:t.presence){tick(row.appear,spatial);tick(row.slot,spatial);}
    std::erase_if(t.presence,[](const auto& row){return !row.appear.active()&&row.appear.goal==0;});
    if(t.paletteReady&&!canvas.bigSur)theme=t.before.blend(t.palette,t.color.unit());
    const auto origin=layer.source.w>0?layer.source:Rect{20,full.h-66,46,46};
    const float boardRadius=(canvas.bigSur?16.f:40.f)*s;
    const auto transition=roomMotion::at(origin,board,boardRadius,u);
    const bool badge=layer.subject.slot!=int(RoomEntry::Rail);
    const bool karaoke=fullEdition&&room.live&&room.music.karaoke.singer;
    const auto coverBox=playerArt(player,s,karaoke).box;
    const float headerY=std::min(20*s,(board.y-39*s)*.5f);
    const bool singleButton=immersive||canvas.bigSur;
    const float trailing=full.w-(singleButton?59:205)*s;
    const Rect screenButton{trailing,headerY,(singleButton?42.f:45.5f)*s,40*s};
    const auto& roomPalette=t.paletteReady?t.palette:theme;
    auto cardSurface=roomPalette.bg.alpha(dark?.55f:.59f);
    // Sample the cover wallpaper and liquid glass once at full resolution.
    // No drop shadow and no 1px border on the inner card.
    int wallResolution=current?canvas.imageSize(current|largeArt):0;
    if(!wallResolution&&current)wallResolution=-canvas.imageSize(current);
    if(!t.wallpaper.bitmap||t.wallId!=current||t.wallQuality!=wallResolution||
       t.wallSeed!=t.paletteSeed||t.wallDark!=dark){
        t.wallId=current;t.wallQuality=wallResolution;t.wallSeed=t.paletteSeed;t.wallDark=dark;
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
        t.wallDim=-1;t.prepared=0;
    }
    auto wallpaper=[&](Rect target){
        canvas.swapPage(t.wallpaper);canvas.drawPage(target);canvas.swapPage(t.wallpaper);
    };
    if(settled&&(!t.glass.bitmap||t.wallDim!=canvas.glassDim||t.solid!=canvas.solidMaterials)){
        t.wallDim=canvas.glassDim;t.solid=canvas.solidMaterials;
        canvas.beginLayer(t.glass,roomPalette.bg);
        wallpaper(full);
        canvas.panelGlass(board,boardRadius,roomPalette,-500,-500,1);
        canvas.box(board,boardRadius,cardSurface);
        canvas.endLayer(t.glass);
    }
    // Lay out text and controls once at their final resolution.
    auto paintGroup=[&](int part,bool interactive){
        Canvas::GlassItems lit(canvas,part<3?1.f:0.f);
        if(narrow&&part==0){
            Rect tabs{lobby.x,lobby.y,lobby.w,42*s};
            if(room.live){
                connected(tabs,{
                    {{A::Listen,T::Members},ic::people,L"Lobby",!t.upcoming,Tone::Glass,true},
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
            Rect heading{69*s,y,177*s,40*s};
            if(fullEdition&&karaoke)node({A::Text,0,203},heading,L"Karaoke room");
            canvas.icon(karaoke?ic::mic:ic::headphones,{heading.x,y,23*s,heading.h},21*s,theme.accent,true);
            canvas.text(fullEdition&&karaoke?L"Karaoke room":L"Listen together",
                        {heading.x+29*s,y,heading.w-29*s,heading.h},19*s,theme.ink,730);
            float liveU=t.livePill.unit();
            if(liveU>.01f&&full.w>884*s){
                auto label=std::format(L"{} listening",room.people.size());
                float pulse=1.f+.07f*std::sin(t.countPulse.unit()*3.14159265f)*(t.countPulse.active()?1.f:0.f);
                float pw=std::lerp(32.f*s,126.f*s,liveU)*pulse;
                float ph=32.f*s*pulse;
                Rect mark{249*s,y+20*s-ph*.5f,pw,ph};
                canvas.box(mark,ph*.5f,chrome.alpha(chrome.a*std::min(1.f,liveU*1.6f)));
                canvas.circle(mark.x+16*s,mark.cy(),4*s*(1.f+.35f*(pulse-1.f)*10.f),theme.accent.alpha(liveU));
                if(liveU>.25f){
                    canvas.clip(mark);
                    canvas.text(label,{mark.x+29*s,mark.y,91*s,mark.h},13*s,theme.ink.alpha(liveU),610);
                    canvas.unclip();
                }
            }
            const float remixWidth=104*s;
            connected({trailing-remixWidth-12*s,y,remixWidth,40*s},{
                {{A::Listen,T::Remix},ic::graphic_eq,soundTitle,false,Tone::Track,true}
            },false,13.5f*s);
            auto& screenMode=node(A::Fullscreen,screenButton,immersive?L"Exit full screen":L"Full screen");
            groupCell(screenButton,groups::ends(0,singleButton?1:4,20*s,6*s),
                theme.surface.alpha(.64f),&screenMode,theme.onTint,false);
            canvas.icon(immersive?ic::close_fullscreen:ic::open_in_full,
                screenButton.move(0,screenMode.press.unit()-screenMode.hover.unit()),21*s,theme.onTint);
#if YADA_FULL
            if(karaoke&&room.music.karaoke.interactive){
                bool error=!t.error.empty();
                View notice=error?View(t.error):clock<t.feedbackUntil?View(t.feedback):View{};
                roomVoice({0,board.b()+6*s,full.w,36*s},s,notice,error);
            }else
#endif
            if(!t.error.empty()||(!t.feedback.empty()&&clock<t.feedbackUntil)){
                bool error=!t.error.empty();
                auto text=error?View(t.error):View(t.feedback);
                float w=std::min(full.w-25*s,canvas.text(text,{0,0,700*s,40*s},13.5f*s,{},610)+43*s);
                Rect notice{full.cx()-w/2,board.b()+8*s,w,33*s};
                canvas.box(notice,(canvas.bigSur?8:17)*s,error?theme.red:theme.tint);
                canvas.text(text,notice,13.5f*s,error?theme.surface:theme.onTint,610,Mid);
            }
#if YADA_FULL
            else if(karaoke){
                auto notice=Rect{0,board.b()+6*s,full.w,36*s};
                if(t.hosting){
                    auto input=audio->mic.status();
                    bool mic=input.enabled();
                    auto buttons=notice.center(std::min(full.w-24*s,512*s),36*s);
                    pill({A::Listen,T::Monitor},{buttons.x,buttons.y,148*s,buttons.h},ic::mic,
                        input.state==Microphone::State::Starting?L"Starting mic…":mic?L"Local mic on":L"Local mic off",mic?theme.accent:chrome,
                        mic?theme.onAccent:theme.ink,mic,13*s);
                    notice={buttons.x+155*s,buttons.y,buttons.w-155*s,buttons.h};
                }
                canvas.text(L"Only music is shared. Your microphone stays local.",
                    notice,13*s,theme.ink,580,Mid);
            }
#endif
        }
    };
    // The empty player uses the same glyph as the launcher. Keep it out
    // of the cached text layer until the rotating glyph has faded away.
    auto emptyPlayerMark=[&]{
        const float alpha=badge?transition.content:transition.placeholder;
        if(room.music.current()||alpha<=0)return;
        const auto dest=transition.contentRect;
        const float k=dest.w/board.w;
        const auto box=dest.center(coverBox.w*k,coverBox.h*k)
            .move((coverBox.cx()-board.cx())*k,(coverBox.cy()-board.cy())*k);
        const float angle=reduce?0.f:float(std::sin(clock*.78)*4.32);
        canvas.rotatingIcon(karaoke?ic::mic:ic::headphones,box,box.w*.38f,theme.onTint.alpha(alpha),angle,true);
    };
    if(settled){
        t.prepared=0;
        if(activePanel){
            auto& analyzer=(t.guest()&&t.room)?t.room->visualizer():audio->visualizer;
            const bool listenAudio=room.music.playing&&!reduce;
            analyzer.active.store(listenAudio,std::memory_order_relaxed);
            if(t.guest()&&t.room)audio->visualizer.active.store(false,std::memory_order_relaxed);
            auto envelope=[&](float& cur,float target,float attack,float release){
                float k=target>cur?attack:release;
                cur+=(target-cur)*(1.f-std::exp(-float(std::clamp(dt,0.,.05))*k));
            };
            if(reduce){
                t.spec={};t.specPeak={};t.bassEnv=t.midEnv=t.highEnv=t.energyEnv=0.f;
            }else if(listenAudio){
                envelope(t.bassEnv,analyzer.bass.load(std::memory_order_relaxed),26.f,7.5f);
                envelope(t.midEnv,analyzer.mid.load(std::memory_order_relaxed),22.f,8.5f);
                envelope(t.highEnv,analyzer.high.load(std::memory_order_relaxed),30.f,11.f);
                envelope(t.energyEnv,analyzer.energy.load(std::memory_order_relaxed),20.f,7.f);
                for(size_t i=0;i<AudioScope::bandCount;++i){
                    float val=analyzer.bands[i].load(std::memory_order_relaxed);
                    envelope(t.spec[i],val,28.f,9.5f);
                    if(t.spec[i]>t.specPeak[i])t.specPeak[i]=t.spec[i];
                    else t.specPeak[i]*=std::exp(-float(std::clamp(dt,0.,.05))*3.2f);
                }
                t.wavePhase+=float(std::clamp(dt,0.,.05))*(.85f+2.6f*t.bassEnv+1.4f*t.energyEnv);
            }else{
                float fade=std::exp(-float(std::clamp(dt,0.,.05))*7.f);
                t.bassEnv*=fade;t.midEnv*=fade;t.highEnv*=fade;t.energyEnv*=fade;
                for(size_t i=0;i<AudioScope::bandCount;++i){
                    t.spec[i]*=fade;t.specPeak[i]*=fade;
                }
            }
        }
        canvas.drawLayer(t.glass,full,full);
        for(int part=0;part<4;++part)paintGroup(part,activePanel);
        emptyPlayerMark();
        if(!immersive&&!canvas.bigSur)windowButtons(screenButton,1,restore.saved.ink);
        if(activePanel&&t.avatar.unit()>.001f)avatarPanel(s);
        return;
    }
    // Spread preparation over the first frames. A dismissal needs the
    // complete snapshot immediately, even after a resize.
    if(t.prepared<4){
        const auto count=visible.size();
        canvas.beginOverlay(t.foreground,t.prepared==0);
        do{
            paintGroup(t.prepared++,false);
        }while(t.prepared<4&&transition.content>0);
        canvas.endLayer(t.foreground);
        visible.resize(count);
        hitClip=full;
    }
    // Keep the wallpaper and room chrome inside the moving launch clip.
    const auto background=layer.background.at(origin,full);
    if(!layer.background.covered())canvas.mask(background.clip,background.radius);
    wallpaper(background.dest);
    if(t.prepared==4){
        Rect header{0,0,full.w,board.y};
        Rect status{0,board.b(),full.w,full.b()-board.b()};
        canvas.drawLayer(t.foreground,header,header);
        canvas.drawLayer(t.foreground,status,status);
    }
    if(!layer.background.covered())canvas.unmask();
    const auto reveal=transition.sheet;
    const auto& colors=restore.saved;
    const float cardAngle=badge?0.f:transition.sheetAngle;
    const float glassAlpha=badge?transition.content:transition.glass;
    // Evaluate live rotated Liquid Glass directly against the moving parallax
    // wallpaper and underlying app UI throughout the entire spin, before
    // applying the D2D transform for the card contents.
    if(glassAlpha>0&&!canvas.solidMaterials){
        const float turnWeight=std::min(1.f,std::abs(cardAngle)/10.f);
        const float rad=cardAngle*.017453292519943295f;
        const float sheenX=reveal.cx()-reveal.w*.34f*std::cos(rad)+reveal.w*.42f*std::sin(rad);
        const float sheenY=reveal.y+reveal.h*.12f;
        const float lightX=std::lerp(-500.f,sheenX,turnWeight);
        const float lightY=std::lerp(-500.f,sheenY,turnWeight);
        canvas.panelGlass(reveal,transition.radius,roomPalette,lightX,lightY,glassAlpha,{},0,cardAngle);
    }
    // Rotate the clip, tint and content around the same point. Wide
    // text badges keep their baseline level throughout the hand-off.
    D2D1_MATRIX_3X2_F saved{};
    if(!badge){
        canvas.context()->GetTransform(&saved);
        canvas.context()->SetTransform(D2D1::Matrix3x2F::Rotation(
            cardAngle,{reveal.cx(),reveal.cy()})*saved);
    }
    const float pillAlpha=canvas.solidMaterials?transition.icon:1.f-glassAlpha;
    if(pillAlpha>0)
        canvas.box(reveal,transition.radius,(badge?colors.tint:room.live?colors.accent:colors.high).alpha(pillAlpha));
    if(transition.content>0){
        canvas.mask(reveal,transition.radius);
        canvas.box(reveal,transition.radius,cardSurface.alpha(cardSurface.a*transition.content));
        canvas.drawLayer(t.foreground,board,transition.contentRect,transition.content);
        emptyPlayerMark();
        canvas.unmask();
    }
    if(!badge)canvas.context()->SetTransform(saved);
    if(transition.icon>0){
        // Aim the headphones at the actual cover, including the offset
        // player column in narrow layouts. The counter stays upright.
        const auto target=badge?board:coverBox;
        const float k=1.f+u*(badge?.5f:2.3f);
        const float x=std::lerp(origin.cx(),target.cx(),u);
        const float y=std::lerp(origin.cy(),target.cy(),u);
        ItemScope mark(*this,pose.then({x-origin.cx()*k,y-origin.cy()*k,k}));
        if(badge)roomMark(origin,colors.onTint,transition.icon);
        else{
            canvas.rotatingIcon(ic::headphones,origin,23,(room.live?colors.onAccent:colors.ink).alpha(transition.icon),
                transition.iconAngle,room.live);
            if(room.live)roomCounter(origin,colors,transition.icon);
        }
    }
    if(activePanel)blockBelow();
    if(!immersive&&!canvas.bigSur)windowButtons(screenButton,u,colors.ink);
}

void App::roomPlayer(Rect area,float s,float open){
    using T=Together;
    auto& t=together;auto& room=t.status;auto& m=room.music;
    auto entry=m.current();
    auto group=motion(area,open,1,flow::Axis::None);
    auto singer=fullEdition&&room.live?room.member(m.karaoke.singer):nullptr;
    auto [a,space,art]=playerArt(area,s,singer!=nullptr);
    auto line=[&](float top,float h){return Rect{area.x,top,area.w,h*a};};
    const float edge=art.w;
    float y=area.y+space*.19f;
    if(singer){
        auto singerBar=line(y,42).center(std::min(area.w-6*a,352*a),42*a);
        auto turn=m.onStage();
        auto names=singerNames(turn);
        const bool choose=entry&&m.karaoke.interactive;
        const float inset=(choose?61:47)*a;
        const float nameWidth=canvas.text(names,{0,0,32000,22*a},15*a,{},710);
        auto who=singerBar;
        if(t.hosting){
            auto width=std::min(124*a,singerBar.w*.43f);
            // Make room for both singers before trimming either name.
            if(nameWidth+inset+width+4*a>singerBar.w)width=std::min(width,80*a);
            const bool showNext=nameWidth+inset+width+4*a<=singerBar.w;
            if(!showNext)width=singerBar.h;
            who.w-=width+4*a;
            connected({singerBar.r()-width,y,width,singerBar.h},{
                {{A::Listen,T::NextSinger},ic::person_next,L"Next singer",false,Tone::Soft,showNext,1,room.people.size()<2,false,L"Next"}
            },false,13*a);
        }
        auto label=(turn.partner?L"Duet · ":L"Current singer · ")+names;
        auto& card=node(choose?Action{A::Listen,T::Singers,int(entry->key)}:Action{A::Text,singer->id,201},who,label);
        if(choose)card.status=turn.open?L"Open duet · View singers":L"Choose singers or open a duet";
        groupCell(who,{21*a,21*a},theme.tint,choose?&card:nullptr,theme.onTint,false);
        canvas.icon(roomIcons::singers(turn),{who.x+8*a,y,25*a,who.h},21*a,theme.onTint,true);
        View role=turn.open?(turn.lead==room.me?L"Duet open":L"Join duet"):turn.partner?L"Duet":
                  turn.includes(room.me)?L"Your turn":L"Current singer";
        const float width=who.w-inset;
        if(auto partner=room.member(turn.partner);partner&&nameWidth>width){
            Rect first{who.x+37*a,y+2*a,width,19*a};
            titleLine(card,singer->name,first,13*a,theme.onTint,680);
            titleLine(card,partner->name,first.move(0,first.h),13*a,theme.onTint,680);
        }else{
            canvas.text(role,{who.x+37*a,y+2*a,width,16*a},11.5f*a,theme.onTint,540);
            titleLine(card,names,{who.x+37*a,y+17*a,width,22*a},15*a,theme.onTint,710);
        }
        if(choose)canvas.icon(ic::chevron_right,{who.r()-23*a,y,20*a,who.h},17*a,theme.onTint);
        const bool reduced=m.karaoke.reduceVocals;
        auto controls=singerBar.move(0,47*a);
        const auto reduction=t.hosting?Action{A::Listen,T::ReduceVocals}:Action{A::Text,0,202};
        connected(controls,{
            {{A::Listen,T::Lyrics},ic::lyrics,L"Open lyrics",false,Tone::Filled,true,.9f,!entry,false,L"Lyrics"},
            {reduction,reduced?ic::check:ic::graphic_eq,
             t.hosting?vocalLabel(true):reduced?(m.karaoke.leadOnly?L"Lead reduced":L"Vocals reduced"):L"Reduction off",
             reduced,Tone::Track,true,1.1f,
             false,false,t.hosting?L"Reduce":reduced?L"Reduced":L"Original"}
        },false,13*a);
    }else{
        SYSTEMTIME time{};GetLocalTime(&time);
        constexpr View days[]{L"Sun",L"Mon",L"Tue",L"Wed",L"Thu",L"Fri",L"Sat"};
        auto calendar=std::format(L"{}  {:02}",days[time.wDayOfWeek],time.wDay);
        auto stamp=std::format(L"{:02}:{:02}",(time.wHour+11)%12+1,time.wMinute);
        auto clockBox=line(y,33).center(196*a,32*a);
        auto day=Rect{clockBox.x,clockBox.y+2*a,69*a,28*a};
        canvas.box(day,(canvas.bigSur?7:14)*a,theme.tint.alpha(.82f));
        canvas.text(calendar,day,12.5f*a,theme.onTint,680,Mid);
        canvas.text(stamp,{day.r()+7*a,clockBox.y,78*a,clockBox.h},23.5f*a,theme.ink,710,Mid);
        canvas.text(time.wHour<12?L"AM":L"PM",{clockBox.r()-40*a,clockBox.y+2*a,36*a,clockBox.h},14*a,theme.accent,730,Mid);
    }
    auto arrive=t.arrival.unit(),fresh=t.sleeve.unit();
    float breathe=reduce?0.f:float(std::sin(clock*1.08))*t.playShape.unit();
    float playingShape=t.playShape.unit();
    float radius=std::clamp(.93f-.24f*playingShape+.055f*breathe,0.f,1.f);
    if(entry&&edge>4.f){
        float coverEdge=edge*.84f;
        auto coverArea=art.center(coverEdge,coverEdge);
        auto& sleeve=node({A::Listen,T::Lyrics},coverArea,L"Lyrics");
        sleeve.status=entry->title;
        float lift=reduce?0:sleeve.hover.unit()-sleeve.press.unit()*1.4f;
        // Crossfade cleanly through a circular silhouette on track change.
        if(t.priorCover&&fresh<1){
            auto old=coverArea.inset(coverEdge*.15f*fresh).move(-28*a*fresh,0);
            canvas.mask(old,0,1-fresh);
            if(canvas.bigSur)canvas.mask(old,std::min(13*a,old.w*.07f));
            else canvas.maskForm(old,shape::Form::SoftSquare,radius*(1-fresh),-16*fresh,shape::Start::Circle);
            cover(t.priorCover,old.inset(-coverEdge*.03f),0,true);
            canvas.unmask();canvas.unmask();
        }
        float reactive=reduce?0.f:phase(fresh,.15f,1.f)*phase(open,.25f,1.f);
        float punch=reactive*(.068f*t.bassEnv+.022f*t.energyEnv);
        auto box=coverArea.inset(coverEdge*(.088f*(1-t.sleeve.get())+.10f*(1-open)-lift*.012f-punch*.5f))
                          .move(23*a*(1-fresh),0);
        if(fresh<1)canvas.mask(coverArea.inset(-edge*.22f),0,fresh);
        // The host keeps the lyrics hit target, transitions and controls.
        // Only the artwork layer is delegated to the selected renderer.
        bool replaced=false;
        if(nativeEnabled&&!nativeBusy&&!extensions.safe&&!previewScope){
            bool singing=fullEdition&&room.live&&(m.karaoke.interactive||m.karaoke.singer);
            for(auto& plugin:extensions.entries){
                if(!plugin.active()||!plugin.module)continue;
                auto& key=plugin.module->roomEffects[singing];
                if(key.empty())continue;
                auto& opts=plugin.installed.options;
                auto option=std::ranges::find(opts,key,&plugins::Option::key);
                if(option==opts.end()||plugin.option(*option)=="System")continue;
                auto side=std::min(edge,box.w/.84f);
                nativeRegion(plugin.installed.id,singing?L"room.karaoke":L"room.listen",box.center(side,side));
                if(plugin.active()){replaced=true;break;}
            }
        }
        if(!replaced&&canvas.bigSur){
            // Match the rectangular sleeve in the player and queue. Keep
            // the beat response in the scale, including on track changes.
            cover(current,box,std::min(13*a,box.w*.07f),true);
        }else if(!replaced){
            // Build 64-point vertically mirrored NCS-style reactive wave rings.
            constexpr size_t pts=64;
            constexpr float pi=3.14159265358979323846f;
            std::array<float,pts> artRadii{},midRadii{},outerRadii{},ringBars{};
            auto bandAt=[&](size_t k,const auto& src){
                k=std::min(k,AudioScope::bandCount-1);
                size_t lo=k?k-1:0,hi=std::min(AudioScope::bandCount-1,k+1);
                return (src[lo]+2.f*src[k]+src[hi])*.25f;
            };
            const float bassWave=.55f*t.bassEnv+.45f*t.energyEnv;
            for(size_t i=0;i<pts;++i){
                size_t halfIdx=i<=pts/2?i:pts-i;
                size_t bin=std::min<size_t>(AudioScope::bandCount-1,halfIdx*(AudioScope::bandCount-1)/(pts/2));
                float b=bandAt(bin,t.spec)*reactive;
                float pk=bandAt(bin,t.specPeak)*reactive;
                float ang=-pi*.5f+2.f*pi*float(i)/float(pts);
                float harm=std::sin(ang*3.f+t.wavePhase)*t.midEnv+std::cos(ang*5.f-t.wavePhase*1.3f)*t.highEnv*.5f;
                float harm2=std::cos(ang*4.f-t.wavePhase*.9f)*bassWave+std::sin(ang*6.f+t.wavePhase*1.4f)*t.midEnv*.45f;
                float lowBlend=std::lerp(t.bassEnv,b,.62f)*reactive;
                artRadii[i]=1.f+reactive*(.036f*lowBlend+.022f*b+.010f*harm+.008f*breathe);
                midRadii[i]=1.032f+reactive*(.038f*t.bassEnv+.115f*b+.018f*harm);
                outerRadii[i]=1.076f+reactive*(.066f*t.bassEnv+.175f*pk+.026f*harm2);
                ringBars[i]=b;
            }
            if(!reduce&&(t.bassEnv>.005f||t.energyEnv>.005f)){
                canvas.glow(box.inset(-edge*(.06f+.16f*t.bassEnv)),theme.accent.alpha(.14f+.26f*t.bassEnv));
            }
            // Layered translucent NCS echo waves behind the morphing artwork.
            if(reactive>.01f&&(t.bassEnv>.004f||t.midEnv>.004f||t.highEnv>.004f)){
                canvas.blob(box,outerRadii,theme.accent.alpha(.15f+.20f*t.bassEnv),
                    theme.accent.alpha(.38f*t.bassEnv),1.4f*a);
                canvas.blob(box,midRadii,mix(theme.tint,theme.alt,t.highEnv).alpha(.32f+.25f*t.energyEnv),
                    mix(theme.onTint,theme.accent,.5f).alpha(.26f+.34f*t.midEnv),1.6f*a);
                // Symmetric radial NCS spectrum ticks orbiting the cover rim.
                const float cx=box.cx(),cy=box.cy(),baseR=std::min(box.w,box.h)*.5f;
                const float strokeW=std::clamp(edge*.011f,1.8f,3.4f);
                for(size_t i=0;i<pts;++i){
                    float b=ringBars[i];
                    float len=(2.5f+21.f*std::pow(b,1.15f))*a*reactive;
                    if(len<=1.2f*a)continue;
                    size_t halfIdx=i<=pts/2?i:pts-i;
                    float sym=float(halfIdx)/float(pts/2);
                    float ang=-pi*.5f+2.f*pi*float(i)/float(pts);
                    float ca=std::cos(ang),sa=std::sin(ang);
                    float r0=baseR*(midRadii[i]*.98f);
                    float r1=r0+len;
                    auto tickInk=mix(theme.onTint,theme.accent,.32f+.55f*sym*(1.f-.35f*t.highEnv))
                        .alpha(std::clamp(.40f+.55f*b,0.f,.95f));
                    canvas.line(cx+ca*r0,cy+sa*r0,cx+ca*r1,cy+sa*r1,strokeW,tickInk);
                }
            }
            // Subtle soft backdrop + audio-reactive liquid-morphing album art mask.
            canvas.blob(box.inset(-4*a),artRadii,theme.ink.alpha(.20f));
            canvas.maskBlob(box,artRadii);
            cover(current,box.inset(-coverEdge*(.025f+.12f*(1-fresh)+punch*.3f)),0,true);
            canvas.unmask();
            canvas.blob(box,artRadii,{},mix(theme.onTint,theme.accent,.35f+.5f*t.bassEnv)
                .alpha(.54f+.40f*t.bassEnv),2.1f*a);
        }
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
        if(canvas.bigSur)canvas.box(r,std::min(13*a,r.w*.07f),theme.tint);
        else{
            canvas.form(r.move(-edge*.105f,edge*.025f),theme.alt.alpha(.58f),shape::Form::Clover,.83f,-27-turn);
            canvas.form(r.move(edge*.105f,-edge*.02f),theme.ink.alpha(.13f),shape::Form::Fan,open,26+turn);
            canvas.form(r,theme.tint,shape::Form::Cookie,open,-9+turn);
        }
    }
    y=art.b()+18*a+space*.18f;
    auto songTitle=line(y,34);
    View name=entry?View(entry->title):t.guest()?L"Waiting for music":L"Choose a song";
    Str by=entry?(room.live?roomCredit(playback.cursor,entry->artist,false):entry->artist):
        room.live?L"Build the queue together":L"Listen with friends nearby";
    auto& n=node({A::Text,0,200},songTitle,name);
    n.status=by;
    if(arrive<1){
        canvas.text(t.priorSong.title,songTitle.move(0,-19*a*arrive),23*a,theme.ink.alpha(1-arrive),730,Mid);
        canvas.text(t.priorSong.artist,line(y+34*a,21).move(0,-19*a*arrive),14*a,theme.sub.alpha(1-arrive),500,Mid);
    }
    canvas.text(name,songTitle.move(0,19*a*(1-t.arrival.get())),23*a,theme.ink.alpha(arrive),735,Mid);
    auto credit=line(y+34*a,21).move(0,15*a*(1-t.arrival.get()));
    auto secondary=theme.ink.alpha(.8f*arrive);
    // The stage already names the singers. Keep the recording artist visible.
    if(singer&&entry&&!entry->artist.empty()){
        const float artistWidth=canvas.text(entry->artist,{0,0,32000,credit.h},14*a,{},550);
        credit=credit.center(std::min(credit.w,artistWidth+24*a),credit.h);
        canvas.icon(ic::artist,{credit.x,credit.y,18*a,credit.h},17*a,secondary,true);
        canvas.text(entry->artist,{credit.x+22*a,credit.y,credit.w-22*a,credit.h},14*a,secondary,550);
    }else canvas.text(by,credit,14*a,secondary,550,Mid);
    y+=66*a+space*.1f;
    auto w=std::min(301*a,area.w-24*a);
    auto seek=line(y,30).center(w,29*a);
    double pos=scrub>=0?scrub:position;
    double duration=m.duration;
    float progress=duration>0?float(std::clamp(pos/duration,0.,1.)):0;
    bool seekable=entry&&duration>0&&(!t.guest()||room.can(lan::SkipSongs));
    if(seekable){
        auto& control=node(A::Seek,seek,L"Seek");
        control.range=true;control.lo=0;control.hi=duration;control.value=pos;
        if(liquidSliders())glassTrack(control,seek,progress);
        if(keyboard&&control.key==focus)focusLayer(seek,10*a,theme.accent,1.5f);
    }
    if(!seekable||!liquidSliders())canvas.wave(seek,progress,reduce?0:3*a*playingShape,float(std::fmod(clock*32,32.)),theme.accent,theme.ink.alpha(.23f));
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
