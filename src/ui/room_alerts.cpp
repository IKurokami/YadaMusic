// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/room_icons.h"
#include <shellapi.h>

namespace pm {
namespace {
constexpr unsigned requester=lan::RequestSongs;
constexpr unsigned contributor=requester|lan::AddSongs|lan::EditQueue;
constexpr unsigned dj=lan::allAccess;
// The OS notification contains display text only. Approval always goes
// through a fresh host-side lookup, including when the window is restored.
template<size_t N> void copyNotice(wchar_t (&dst)[N],View text){
    auto size=std::min(N-1,text.size());
    if(size&&IS_HIGH_SURROGATE(text[size-1]))--size;
    std::copy_n(text.data(),size,dst);
    dst[size]=0;
}
}

void App::roomBalloon(View headingText,View message){
    auto& n=together.notices;
    if(cfg.hidden||cfg.preview)return;
    NOTIFYICONDATAW data{};
    data.cbSize=sizeof(data);data.hWnd=hwnd;data.uID=1;
    if(headingText.empty()){
        if(n.tray)Shell_NotifyIconW(NIM_DELETE,&data);
        n.tray=false;return;
    }
    data.uFlags=NIF_ICON|NIF_TIP|NIF_MESSAGE|NIF_INFO;
    data.uCallbackMessage=roomNotification;
    data.hIcon=reinterpret_cast<HICON>(GetClassLongPtrW(hwnd,GCLP_HICON));
    if(!data.hIcon)data.hIcon=LoadIconW(nullptr,IDI_APPLICATION);
    data.dwInfoFlags=NIIF_INFO|NIIF_NOSOUND|NIIF_RESPECT_QUIET_TIME;
    copyNotice(data.szTip,L"YadaMusic · Room requests");
    copyNotice(data.szInfoTitle,headingText);copyNotice(data.szInfo,message);
    if(n.tray&&Shell_NotifyIconW(NIM_MODIFY,&data))return;
    n.tray=Shell_NotifyIconW(NIM_ADD,&data)!=FALSE;
    if(!n.tray){
        FLASHWINFO flash{sizeof(FLASHWINFO),hwnd,FLASHW_TRAY,3,0};
        FlashWindowEx(&flash);
    }
}
void App::roomBalloonEvent(LPARAM event){
    if(event!=NIN_BALLOONUSERCLICK&&event!=WM_LBUTTONUP)return;
    auto& n=together.notices;
    if(!n.tray||n.pending.empty())return;
    ShowWindow(hwnd,IsIconic(hwnd)?SW_RESTORE:SW_SHOW);
    SetForegroundWindow(hwnd);
    if(dialog()!=Dialog::Together)selectRoomNotice(n.pending.front());
    else if(n.pending.front().join){together.upcoming=false;together.selected=0;}
    else roomPage(Together::Panel::Requests);
    roomBalloon();request();
}
void App::selectRoomNotice(Together::Alert item){
    auto& n=together.notices;
    n.current=item;n.roles=false;n.access.reset();n.shown=item.id!=0;
    n.serial=n.serial==INT_MAX?1:n.serial+1;
    n.until=now()+14;
    request();
}
void App::syncRoomNotices(const lan::Status& state){
    auto& t=together;auto& n=t.notices;
    bool background=!cfg.hidden&&(IsIconic(hwnd)||!IsWindowVisible(hwnd)||GetForegroundWindow()!=hwnd);
    bool inside=dialog()==Dialog::Together;
    if(t.status.knocks!=state.knocks||t.status.requests!=state.requests){
        // A cancellation and another arrival may have exactly the same
        // count. Match typed IDs, since song and admission IDs can overlap.
        std::vector<Together::Alert> incoming;
        Together::Alert first{};
        Str message;
        auto push=[&](Together::Alert key,View name,View song){
            incoming.push_back(key);
            if(first.id||std::ranges::find(n.pending,key)!=n.pending.end())return;
            first=key;
            message=key.join?Str(name)+L" wants to join":Str(name)+L" requested "+Str(song);
        };
        for(auto& p:state.knocks)push({p.id,true},p.name,{});
        for(auto& r:state.requests)if(!r.direct){
            if(auto p=state.member(r.member))push({r.id,false},p->name,r.song.title);
        }
        n.pending=std::move(incoming);
        if(n.pending.empty()){
            n.shown=false;n.roles=false;roomBalloon();
        }else if(first.id){
            if(background){
                if(n.pending.size()>1)message+=std::format(L" · {} pending",n.pending.size());
                roomBalloon(first.join?L"YadaMusic · Join request":L"YadaMusic · Song request",message);
            }else if(inside)roomNotice(message);
            if(!inside&&(!n.shown||std::ranges::find(n.pending,n.current)==n.pending.end()))
                selectRoomNotice(first);
            else if(n.shown)n.until=now()+14;
        }else if(n.shown&&std::ranges::find(n.pending,n.current)==n.pending.end())
            selectRoomNotice(n.pending.front());
        request();
    }
    if(!background&&n.background&&!n.pending.empty()){
        roomBalloon();
        if(inside)roomNotice(std::format(L"{} pending · Check Lobby and Requests",n.pending.size()));
        else selectRoomNotice(n.pending.front());
    }
    n.background=background;
    if(inside)n.shown=false;
    if(n.shown&&!background){
        if(n.roles||searchFocus||modal||island.shell.has(mx,my)||peek.key||shade.visible()||pages.visible())
            n.until=now()+14;
        if(now()>n.until){n.shown=false;request();}
    }
}
void App::roomNoticeAction(Action a){
    using T=Together;
    auto& t=together;auto& n=t.notices;
    if(!t.room||!t.status.live||!t.hosting)return;
    if(a.arg==T::AlertReview){
        if(!n.pending.empty())selectRoomNotice(n.pending.front());
        n.preview=false;return;
    }
    if(!n.shown||a.slot!=n.serial||n.pending.empty())return;
    auto key=n.current;
    auto found=std::ranges::find(n.pending,key);
    if(found==n.pending.end())return;
    n.until=now()+14;
    if(a.arg==T::AlertClose){n.shown=false;n.roles=false;request();return;}
    if(a.arg==T::AlertNext){
        selectRoomNotice(++found==n.pending.end()?n.pending.front():*found);return;
    }
    if(a.arg==T::AlertRoles){n.roles=!n.roles;request();return;}
    auto live=t.room->status();
    auto songRequest=std::ranges::find(live.requests,key.id,&lan::Suggestion::id);
    if(key.join){
        if(std::ranges::find(live.knocks,key.id,&lan::Member::id)==live.knocks.end())return;
    }else if(songRequest==live.requests.end()||songRequest->direct)return;
    if(a.arg==T::AlertRequest||a.arg==T::AlertAdd||a.arg==T::AlertDJ){
        unsigned access=a.arg==T::AlertRequest?requester:a.arg==T::AlertAdd?contributor:dj;
        if(key.join)n.access=access;
        else if(!t.room->setAccess(songRequest->member,access))return;
        n.roles=false;request();return;
    }
    bool accept=a.arg==T::AlertAccept;
    if(!accept&&a.arg!=T::AlertReject)return;
    bool done=key.join?t.room->admit(key.id,accept,n.access):
        accept?queueRequest(*songRequest,songRequest->placement):t.room->decide(key.id,false);
    if(!done){showToast(L"Request unavailable · Check the room");return;}
    std::erase(n.pending,key);
    if(!n.pending.empty())selectRoomNotice(n.pending.front());
    else{n.roles=n.shown=false;roomBalloon();}
    request();
}

void App::roomNoticeMotion(){
    auto& t=together;auto& n=t.notices;
    bool free=t.room&&t.status.live&&!modal&&!searchFocus&&!peek.key&&!shade.visible()&&
        !pages.visible()&&!pulse.active();
    bool show=free&&n.shown&&!n.background;
    n.reveal.to(show?1:0);n.options.to(show&&n.roles?1:0);
    tick(n.reveal,{670,.78});tick(n.options,{750,.81});
    // A short dwell previews the live room even while music is paused.
    // The gap between the launcher and card is traversable with a mouse.
    auto source=byKey(hot);
    if(n.preview&&n.card.inset(-6).has(mx,my))n.previewUntil=clock+.32;
    else if(free&&!show&&source&&source->action.type==A::Listen&&source->action.arg==Together::Open&&
       source->bounds.has(mx,my)&&!pressed&&clock-hoverStart>.42){
        n.anchor=source->bounds;n.preview=true;n.previewUntil=clock+.32;
    }else if(clock>n.previewUntil)n.preview=false;
    if(!free||show)n.preview=false;
    n.hover.to(n.preview?1:0);tick(n.hover,{740,.82});
}
void App::drawRoomPreview(){
    using T=Together;
    auto& t=together;auto& n=t.notices;auto& room=t.status;
    auto alpha=n.hover.unit();
    if(alpha<.002f||!room.live||modal)return;
    auto x=std::clamp(n.anchor.cx()-144.f,12.f,canvas.w()-300);
    auto y=n.anchor.y>155?n.anchor.y-139:n.anchor.b()+10;
    n.card={x,y,288,129};
    auto b=n.card.move(0,(n.anchor.y>155?10.f:-10.f)*(1-alpha));
    scope=117;hitClip={0,0,canvas.w(),canvas.h()};
    auto caption=fullEdition&&t.karaoke()?L"Karaoke room":L"Listening room";
    auto count=std::format(L"{} listening",room.people.size());
    auto songs=std::ranges::count_if(room.requests,[](auto& r){return !r.direct;});
    auto detail=std::format(L"{} waiting to join  ·  {} song requests",room.knocks.size(),songs);
    auto& card=node(A::Listen,b,Str(L"Preview, ")+caption);
    card.status=count+L" · "+detail;
    card.disabled=!n.preview;card.hideTooltip=true;
    if(!season::festive())canvas.box(b.move(0,5),canvas.bigSur?11:26,Color::rgb(0x060812).alpha(.22f*alpha));
    canvas.box(b,canvas.bigSur?11:26,theme.high.alpha(alpha));
    canvas.mask(b,canvas.bigSur?11:26,alpha);
    canvas.icon(t.karaoke()?ic::mic:ic::headphones,{b.x+15,b.y+12,26,25},21,theme.accent,true);
    canvas.text(caption,{b.x+46,b.y+10,139,30},15,theme.ink,680);
    canvas.text(count,{b.r()-104,b.y+12,88,26},13,theme.accent,640,Right);
    canvas.text(detail,{b.x+18,b.y+40,b.w-32,29},13,theme.sub,540);
    if(n.preview&&alpha>.7f){
        if(n.pending.empty())pill(A::Listen,{b.x+13,b.b()-50,b.w-26,38},ic::arrow_forward,L"Open room",theme.tint,theme.onTint);
        else connected({b.x+12,b.b()-50,b.w-24,38},{
            {A::Listen,ic::headphones,L"Open room",false,Tone::Soft,true},
            {{A::Listen,T::AlertReview},ic::playlist_add,L"Review",false,Tone::Filled,true}
        },false,13);
    }
    canvas.unmask();
}
void App::drawRoomNotice(Rect r){
    using T=Together;
    auto& t=together;auto& n=t.notices;auto& room=t.status;
    if(r.w<80||r.h<1||modal)return;
    auto u=n.reveal.unit();
    auto radius=canvas.bigSur?sur::tileRadius(r):std::min(r.h*.5f,23+9*u);
    scope=118;
    // Reuse the search island's live spring rectangle. The shell leads,
    // followed by identity, decision buttons and finally the role chooser.
    if(!season::festive())canvas.box(r.move(0,5*u),radius,Color::rgb(0x05070b).alpha(.2f*u));
    canvas.box(r,radius,mix(theme.surface,theme.high,u));
    if(!canvas.bigSur&&!season::festive())canvas.box(r,radius,theme.ink.alpha(.11f*u),1);
    auto key=n.current;
    auto songIt=std::ranges::find(room.requests,key.id,&lan::Suggestion::id);
    auto guest=std::ranges::find(room.knocks,key.id,&lan::Member::id);
    auto person=key.join?(guest==room.knocks.end()?nullptr:&*guest):
        songIt==room.requests.end()?nullptr:room.member(songIt->member);
    if(!person||r.w<188||u<.025f)return;
    auto headingText=key.join?person->name+L" wants to join":songIt->song.title;
    auto subtitle=key.join?std::format(L"{} listening",room.people.size()):L"Requested by "+person->name;
    if(!key.join)subtitle+=L"  ·  "+Str(roomIcons::placement(songIt->placement).label);
    auto rights=key.join?n.access:std::optional<unsigned>{person->access};
    if(rights)subtitle+=*rights==dj?L"  ·  DJ":*rights==contributor?L"  ·  Add songs":
        *rights==requester?L"  ·  Request only":L"  ·  Custom";
    else subtitle+=L"  ·  Room defaults";
    if(n.pending.size()>1)subtitle+=std::format(L"  ·  {} pending",n.pending.size());
    if(n.roles){
        if(auto option=byKey(hot);option&&option->action.type==A::Listen){
            switch(option->action.arg){
            case T::AlertRequest:subtitle=L"Can request songs for approval";break;
            case T::AlertAdd:subtitle=L"Can add songs directly and edit the queue";break;
            case T::AlertDJ:subtitle=L"Can edit the queue, control playback and change sound";break;
            }
        }
    }
    hitClip=r;
    auto& bg=node({A::Listen,T::AlertRoles,n.serial},r,headingText);
    bg.status=subtitle;bg.hideTooltip=true;
    canvas.mask(r,radius,u);
    Rect face{r.x+15,r.y+14-(1-u)*10,43,43};
    canvas.box(face,canvas.bigSur?9:22,theme.tint);
    canvas.icon(key.join?ic::person_add:ic::music_note,face,23,theme.onTint,true);
    float tail=n.pending.size()>1?92.f:51.f;
    canvas.text(headingText,{face.r()+11,face.y-2,r.w-tail-69,26},16,theme.ink,710);
    canvas.text(subtitle,{face.r()+11,face.y+23,r.w-tail-69,20},13,theme.sub,550);
    if(n.shown&&u>.64f&&r.h>95){
        auto actionFor=[&](T::Op op){return Action{A::Listen,op,n.serial};};
        button(actionFor(T::AlertClose),{r.r()-46,r.y+15,35,35},ic::close,L"Dismiss room notification",
            theme.low,theme.ink,18);
        if(n.pending.size()>1)button(actionFor(T::AlertNext),{r.r()-86,r.y+15,35,35},ic::chevron_right,
            L"Next request",theme.tint,theme.onTint,20);
        auto row=Rect{r.x+14,r.y+71+(1-u)*15,r.w-28,43};
        bool compact=r.w<360;
        connected(row,{
            {actionFor(T::AlertRoles),ic::tune,L"Room roles",n.roles,Tone::Soft,!compact,.84f,false,false,L"Role"},
            {actionFor(T::AlertReject),ic::close,key.join?L"Decline join request":L"Decline song request",
             false,Tone::Danger,true,1,false,false,L"Decline"},
            {actionFor(T::AlertAccept),ic::check,key.join?L"Accept join request":L"Accept song request",
             false,Tone::Filled,true,1,false,false,L"Accept"}
        },false,13);
        if(n.roles&&n.options.unit()>.45f&&r.h>152){
            auto option=[&](T::Op op,View label,unsigned access,View shortName){
                return Part{actionFor(op),0,label,rights==access,Tone::Soft,true,1,false,false,shortName};
            };
            connected({row.x,r.y+121,row.w,39},{
                option(T::AlertRequest,L"Request only",requester,L"Request"),
                option(T::AlertAdd,L"Add songs",contributor,L"Add"),
                option(T::AlertDJ,L"DJ",dj,L"DJ")
            },false,13);
        }
    }
    canvas.unmask();hitClip={0,0,canvas.w(),canvas.h()};
}
}
