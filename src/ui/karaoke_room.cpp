// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/room_icons.h"

namespace pm {
Str App::singerNames(lan::Singers singers)const{
    auto& room=together.status;
    auto lead=room.member(singers.lead),partner=room.member(singers.partner);
    if(!lead)return L"Choose singers";
    if(partner)return lead->name+L" & "+partner->name;
    return lead->name;
}

void App::roomVoice(Rect area,float s,View notice,bool error){
    using T=Together;
    auto& t=together;auto& state=t.status;
    if(!t.room)return;
    auto& room=*t.room;
    auto voiceBar=area.center(std::min(area.w-24*s,900*s),36*s);
    bool live=t.sharingMic;
    bool voiceChat=state.music.karaoke.voiceChat;
    unsigned liveCount=0;
    for(auto& p:state.people)if(p.mic)++liveCount;
    auto mic=audio->mic.status();
    bool local=live?room.monitoring():t.hosting&&mic.enabled();
    bool openingLocal=!live&&t.hosting&&mic.state==Microphone::State::Starting;
    bool showControlLabels=voiceBar.w>=650*s;
    auto controls=Rect{voiceBar.x,voiceBar.y,showControlLabels?std::min(voiceBar.w*.49f,430*s):132*s,voiceBar.h};
    const auto chatAction=t.hosting?Action{A::Listen,T::VoiceChat}:Action{A::Text,0,211};
    connected(controls,{
        {{A::Listen,T::ShareMic},t.startingMic?ic::close:live?ic::mic:ic::mic_off,t.startingMic?L"Cancel mic":live?L"Mute my mic":L"Share mic",live,
         live?Tone::Danger:Tone::Filled,showControlLabels,1.08f,false,false,t.startingMic?L"Cancel":live?L"Mute":L"Mic"},
        {{A::Listen,T::Monitor},ic::headphones,live||!t.hosting?L"Hear myself":openingLocal?L"Starting mic…":local?L"Local mic on":L"Local mic off",
         local,Tone::Glass,showControlLabels,1.04f,t.startingMic||(!live&&!t.hosting),false,live||!t.hosting?L"Monitor":L"Local"},
        {chatAction,ic::podcasts,t.hosting?L"Voice chat":voiceChat?L"Voice chat on":L"Voice chat",
         voiceChat,voiceChat?Tone::Accent:Tone::Glass,showControlLabels,.96f,false,voiceChat,L"Chat"}
    },false,12.5f*s);
    button(A::Devices,{voiceBar.r()-36*s,voiceBar.y,36*s,voiceBar.h},ic::tune,L"Audio devices",theme.tint,theme.onTint,19*s);
    float width=voiceBar.w>=820*s?128*s:36*s;
    Rect levels{voiceBar.r()-42*s-width,voiceBar.y,width,voiceBar.h};
    connected(levels,{{{A::Devices,OpenVoiceLevels},ic::volume_up,L"Voice levels",false,Tone::Soft,width>36*s}},false,13*s);
    auto info=Rect{controls.r()+8*s,voiceBar.y,levels.x-controls.r()-14*s,voiceBar.h};
    auto lag=state.latency;
    Str timing=lag.rtt<0?state.people.size()==1?L"Waiting for singers":L"Measuring latency…":
        std::format(L"{}RTT {} ms  ·  {} {} ms",t.hosting&&state.people.size()>2?L"Max ":L"",
                    lag.rtt,lag.limited?L"Sync limit":L"Music",lag.music);
    Str adjustment;
    if(lag.correction)adjustment=std::format(L"  ·  Local {:+} ms",lag.correction);
    if(lag.audience)adjustment+=std::format(L"  ·  Voice sync {} ms",lag.audience);
    if(auto requested=room.musicOffset();requested!=lag.correction){
        bool capped=int(lag.music)-lag.correction>=int(lan::timing::maxDelay);
        adjustment+=capped&&requested<lag.correction?L"  ·  Offset limited":L"  ·  Adjusting…";
    }
    Str status=t.startingMic?L"Starting mic…":live?L"Mic live":L"Mic muted";
    if(voiceChat)status+=liveCount?std::format(L"  ·  Voice chat ({} live)",liveCount):Str(L"  ·  Voice chat on");
    else if(liveCount)status+=std::format(L" ({} live)",liveCount);
    auto label=notice.empty()?status+L"  ·  "+timing+adjustment:Str(notice);
    auto& n=node({A::Text,0,204},info,label);
    n.status=std::format(L"{}{} · Network jitter {} ms · Local buffer ≈ {} ms · Ctrl + Shift + M",
                         voiceChat?L"Voice chat on · Everyone can open mic and talk together · ":L"",
                         timing+adjustment,lag.jitter,lag.extra);
    if(lag.limited)n.status+=L" · The connection is too slow to keep the music in sync";
    canvas.box(info,(canvas.bigSur?8:18)*s,error?theme.red:theme.surface.alpha(.78f));
    auto indicator=error?ic::error:!notice.empty()?ic::info:lag.limited?ic::wifi_off:
                   t.startingMic?ic::hourglass_empty:live?ic::graphic_eq:lag.rtt<0?ic::hourglass_empty:ic::sync;
    auto ink=error?theme.surface:!notice.empty()?theme.accent:live||lag.limited?theme.red:theme.sub;
    canvas.icon(indicator,{info.x+9*s,info.y,20*s,info.h},18*s,ink,true);
    Rect text{info.x+34*s,info.y,info.w-44*s,info.h};
    if(notice.empty()&&(!adjustment.empty()||info.w<314*s)){
        text.h=18*s;
        titleLine(n,status+adjustment,text,11.5f*s,theme.ink,650);
        titleLine(n,timing,text.move(0,text.h),11.5f*s,theme.sub,560);
    }else titleLine(n,label,text,12.5f*s,error?theme.surface:theme.ink,620);
}

void App::roomSingers(DialogLayer& layer,Rect area,float s,bool activePanel){
    using T=Together;using Turn=lan::Turn;
    auto& t=together;auto& state=t.status;auto& m=state.music;
    auto index=roomIndex(t.singerKey);
    if(!index)return;
    auto entry=roomRow(*index);
    auto turn=m.singers(entry.key);
    bool onStage=playback.cursor==*index;
    bool mine=turn.includes(state.me);
    bool manage=t.hosting||turn.lead==state.me;
    bool allowed=state.can(lan::RequestSongs);
    auto surface=theme.surface.alpha(.72f);
    auto appear=motion(area,t.tab.unit(),0,flow::Axis::None);
    auto line=[&](float h){
        Rect r{area.x,area.y,area.w,h*s};area.y+=r.h+6*s;area.h-=r.h+6*s;return r;
    };
    auto head=line(60);
    groupCell(head,{24*s,6*s},surface);
    button({A::Listen,T::Upcoming},{head.x+4*s,head.cy()-20*s,40*s,40*s},ic::arrow_back,
           L"Back to queue",{},theme.ink,20*s);
    bool canClear=t.hosting&&!onStage&&turn.lead;
    auto caption=Rect{head.x+49*s,head.y+7*s,head.w-(canClear?101:63)*s,24*s};
    if(canClear)button({A::Listen,T::TurnAction,int(Turn::Clear)},
        {head.r()-43*s,head.cy()-19*s,38*s,38*s},ic::close,L"Clear singers",{},theme.ink,18*s);
    auto& n=node({A::Text,entry.key,205},head,entry.title);
    titleLine(n,entry.title,caption,15*s,theme.ink,690);
    canvas.text(onStage?L"Now singing":L"Song registration",caption.move(0,21*s),12.5f*s,theme.sub,560);

    auto card=line(78);
    groupCell(card,{6*s,22*s},theme.tint);
    float left=card.x+13*s;
    for(auto id:{turn.lead,turn.partner})if(auto p=state.member(id)){
        auto box=Rect{left,card.cy()-20*s,40*s,40*s};
        canvas.circle(box.cx(),box.cy(),22*s,theme.tint);
        drawRoomPhoto(p->photo,box,p->shape,p->name);
        left+=32*s;
    }
    if(!turn.lead){
        canvas.icon(ic::mic_add,{left,card.y,32*s,card.h},29*s,theme.onTint,true);left+=27*s;
    }
    left+=17*s;
    auto name=singerNames(turn);
    View mode=turn.partner?L"Duet":turn.open?L"Open duet":turn.lead?L"Solo":L"Available";
    auto& names=node({A::Text,entry.key,206},card,Str(mode)+L" · "+name);
    auto nameBox=Rect{left,card.cy()-23*s,card.r()-left-11*s,24*s};
    auto leadSinger=state.member(turn.lead),duetSinger=state.member(turn.partner);
    bool splitNames=leadSinger&&duetSinger&&canvas.text(name,{0,0,32000,nameBox.h},16*s,{},710)>nameBox.w;
    if(splitNames)nameBox.y-=10*s;
    auto modeBox=nameBox;
    if(turn.lead){
        canvas.icon(roomIcons::singers(turn),{modeBox.x,modeBox.y,17*s,modeBox.h},17*s,theme.onTint,true);
        modeBox.x+=21*s;modeBox.w-=21*s;
    }
    canvas.text(mode,modeBox,12.5f*s,theme.onTint.alpha(.82f),590);
    if(splitNames){
        titleLine(names,leadSinger->name,nameBox.move(0,20*s),14*s,theme.onTint,680);
        titleLine(names,duetSinger->name,nameBox.move(0,40*s),14*s,theme.onTint,680);
    }else titleLine(names,name,nameBox.move(0,21*s),16*s,theme.onTint,710);
    auto option=[](Turn op,wchar_t icon,View label,bool disabled=false,Tone tone=Tone::Filled){
        return Part{{A::Listen,T::TurnAction,int(op)},icon,label,false,tone,true,1,disabled};
    };
    auto actions=line(42);
    if(!turn.lead){
        connected(actions,{option(Turn::Register,ic::mic_add,L"Register solo",!allowed),
                           option(Turn::Open,ic::person_add,L"Open duet",!allowed,Tone::Soft)},false,13*s);
    }else if(manage){
        auto modeButton=turn.open||turn.partner?option(Turn::Solo,ic::mic,L"Sing solo",!allowed):
                                                option(Turn::Open,ic::person_add,L"Open duet",!allowed);
        const bool pass=onStage&&turn.partner!=state.me;
        auto leave=option(Turn::Leave,pass?ic::person_next:ic::person_remove,
                          turn.partner==state.me?L"Leave duet":onStage?L"Pass turn":L"Withdraw",
                          onStage&&state.people.size()<2,Tone::Glass);
        if(t.hosting&&turn.open&&!mine)connected(actions,{option(Turn::Join,ic::people,L"Join duet"),modeButton},false,13*s);
        else if(mine)connected(actions,{modeButton,leave},false,13*s);
        else connected(actions,{modeButton},false,13*s);
    }else if(mine)connected(actions,{option(Turn::Leave,ic::person_remove,L"Leave duet",false,Tone::Glass)},false,13*s);
    else if(turn.open)connected(actions,{option(Turn::Join,ic::people,L"Join duet",!allowed)},false,13*s);
    else canvas.text(turn.partner?L"Both duet spots are filled":L"Waiting for the singer to open a duet",
                     actions,13*s,theme.ink,580,Mid);

    auto subhead=line(29);
    canvas.text(t.hosting?L"Choose a lead or duet partner":L"Singers in the room",subhead,13*s,theme.ink,650,Mid);
    if(area.h<1)return;
    if(activePanel)menuList=screen(area);
    const auto step=52*s;
    // Keep the role buttons aligned across rows, even when scrolling.
    const float nameSpace=area.w-(4+8+32+13+7+150)*s;
    const bool roleIcons=t.hosting&&std::ranges::any_of(state.people,[&](const auto& member){
        return canvas.text(member.name,{0,0,32000,21*s},13*s,{},610)>nameSpace;
    });
    auto& listScroll=layer.scroll;
    listScroll.bounds(std::max(0.f,float(state.people.size())*step-area.h),area.h,reduce);
    auto saved=hitClip;
    canvas.clip(area);hitClip=screen(area).intersect(saved);
    for(int i=0;i<int(state.people.size());++i){
        auto& p=state.people[i];
        auto row=Rect{area.x,area.y+i*step-listScroll.get(),area.w-4*s,step-2*s};
        if(row.b()<=area.y||row.y>=area.b())continue;
        bool lead=p.id==turn.lead,partner=p.id==turn.partner;
        auto ends=groups::clipEnds(groups::ends(i,int(state.people.size()),19*s,5*s),row.y,row.b(),area.y,area.b(),19*s);
        groupCell(row,ends,turn.includes(p.id)?theme.tint:surface);
        auto photo=Rect{row.x+8*s,row.cy()-16*s,32*s,32*s};
        drawRoomPhoto(p.photo,photo,p.shape,p.name);
        auto fullName=p.name+(state.me==p.id?L" (you)":L"");
        auto& who=node({A::Text,p.id,207},row,fullName);
        View role=lead?L"Lead":partner?L"Partner":p.mic?L"Mic live":L"";
        who.status=role;
        const float width=(t.hosting?(roleIcons?86:150):role.empty()?0:90)*s;
        Rect buttons{row.r()-width-7*s,row.cy()-18*s,width,36*s};
        auto tone=turn.includes(p.id)?theme.onTint:theme.ink;
        Rect label{photo.r()+8*s,row.y,buttons.x-photo.r()-13*s,row.h};
        Str detail;
        if(state.me==p.id&&(roleIcons||canvas.text(fullName,{0,0,32000,label.h},13*s,{},610)>label.w))
            detail=L"You";
        if(roleIcons&&!role.empty()){
            if(!detail.empty())detail+=L" · ";
            detail+=role;
        }
        if(!detail.empty()){
            label.y+=5*s;label.h=21*s;
            canvas.text(detail,label.move(0,18*s),11.5f*s,tone.alpha(.8f),560);
        }
        titleLine(who,detail.empty()?fullName:p.name,label,(roleIcons?12.f:13.f)*s,tone,610);
        if(t.hosting)connected(buttons,{
            {{A::Listen,T::Lead,int(p.id)},ic::mic,L"Lead",lead,Tone::Role,!roleIcons,1,lead},
            {{A::Listen,T::Partner,int(p.id)},ic::people,L"Duet",partner,Tone::Role,!roleIcons,1,!turn.lead||lead||partner}
        },false,12*s);
        else if(!role.empty()){
            auto glyph=lead?ic::artist:partner?ic::people:ic::mic;
            auto roleInk=turn.includes(p.id)?theme.onTint:theme.accent;
            canvas.icon(glyph,{buttons.x+4*s,buttons.y,20*s,buttons.h},18*s,roleInk,true);
            canvas.text(role,{buttons.x+28*s,buttons.y,buttons.w-28*s,buttons.h},12.5f*s,roleInk,640);
        }
    }
    hitClip=saved;canvas.unclip();
    if(auto guide=scrollThumb(listScroll,area.h,area.h,26*s,14*s,s);guide.max>0)
        canvas.box({area.r()-3*s,area.y+guide.offset,3*s,guide.size},2*s,theme.accent.alpha(.58f));
}
}
