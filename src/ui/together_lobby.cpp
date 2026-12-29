// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/popover.h"
#include "ui/room_icons.h"

namespace pm {
void App::roomField(Rect r,int index,View hint,float s,bool active){
    auto& t=together;
    auto& value=index?t.invite:t.name;
    auto& n=node({A::Field,Id(index)},r,hint);
    n.edit=true;
    bool editing=active&&typing&&editIndex==index;
    canvas.box(r,(canvas.bigSur?8:17)*s,theme.ink.alpha(index?.085f:.034f));
    if(editing||(keyboard&&focus==n.key))focusLayer(r,(canvas.bigSur?8:17)*s,theme.accent,1.5f);
    float start=(index?39:13)*s;
    if(index)canvas.icon(ic::content_paste,{r.x+10*s,r.y,22*s,r.h},18*s,theme.sub);
    else canvas.icon(ic::edit,{r.r()-31*s,r.y,22*s,r.h},16*s,theme.sub);
    Rect label{r.x+start,r.y,r.w-start-(index?10:35)*s,r.h};
    if(value.empty())canvas.text(hint,label,14*s,theme.sub,520);
    if(editing){focus=n.key;editText(label,value,theme.ink,theme.accent);}
    else if(!value.empty())canvas.text(index==1?L"Invite entered":value,label,(index?14:16)*s,theme.ink,index?510:660);
}
void App::roomLobby(Rect r,float s,float open,bool activePanel){
    using T=Together;
    auto& t=together;auto& room=t.status;
    auto group=motion(r,open,0,flow::Axis::None);
    // Every lobby state uses the same connected three-slot card stack so
    // transitions smoothly resize cards and clip content with zero fading.
    const float c=reduce?1.f:t.connection.unit();
    const float ce=flow::smooth(c);
    auto ink=theme.ink,sub=theme.sub,blue=theme.accent,soft=ink.alpha(.074f);
    const float gap=3*s,pad=13*s;
    const bool compactSetup=r.h<501*s;
    const float setupNetH=(compactSetup?146:180)*s;
    auto card=[&](Rect box,int index=0,int count=1){
        groupCell(box,groups::ends(index,count,26*s,6*s),theme.surface.alpha(.63f));
    };
    auto top=[&](Rect box,View name,wchar_t icon,float pop=1.f){
        float d=21*s*pop;
        canvas.icon(icon,{box.x+pad,box.y+8*s,25*s,32*s},d,blue,true);
        canvas.text(name,{box.x+pad+32*s,box.y+8*s,box.w-2*pad-112*s,32*s},16*s,ink,680);
    };
    auto pager=[&](Rect box,T::Op action,int& page,int pages){
        page=std::clamp(page,0,std::max(0,pages-1));
        if(pages<2)return;
        if(page>0)button({A::Listen,action,-1},{box.r()-80*s,box.y+7*s,32*s,32*s},ic::chevron_left,L"Previous page",soft,blue,19*s);
        if(page+1<pages)button({A::Listen,action,1},{box.r()-44*s,box.y+7*s,32*s,32*s},ic::chevron_right,L"Next page",soft,blue,19*s);
    };
    auto avatar=[&](Rect box){
        t.avatarBox=screen(box);
        auto& n=node({A::Listen,T::Avatar},box,L"Change avatar and shape");
        if(activePanel&&t.avatar.unit()>.001f)return;
        myRoomPhoto(box.inset(2*s*n.press.unit()-s*n.hover.unit()));
        if(keyboard&&focus==n.key)focusLayer(box,box.w/2,blue,1.5f,-2*s);
    };
    if(!t.room){
        const bool leaving=c<1.f;
        const float liveTopH=68*s,liveStopH=41*s,liveRightsH=40*s,liveBottomH=liveRightsH+gap+liveStopH;
        const float liveMidH=std::max(80*s,r.h-liveTopH-gap-liveBottomH-9*s);
        auto identity=Rect{r.x,r.y,r.w,leaving?std::lerp(liveTopH,66*s,ce):66*s};
        card(identity,0,3);
        avatar({identity.x+11*s,identity.cy()-22*s,44*s,44*s});
        roomField({identity.x+64*s,identity.cy()-22*s,identity.w-74*s,44*s},0,L"Display name",s,activePanel);
        bool compact=compactSetup;
        float netH=leaving?std::lerp(liveMidH,setupNetH,ce):setupNetH;
        auto net=Rect{r.x,identity.b()+gap,r.w,netH};
        card(net,1,3);
        canvas.clip(net);
        if(!compact){
            top(net,L"Network",ic::devices);
            button({A::Listen,T::Refresh},{net.r()-43*s,net.y+7*s,32*s,32*s},ic::refresh,L"Refresh networks",soft,sub,19*s);
        }
        float y=net.y+(compact?9:46)*s;
        Rect line{net.x+10*s,y,net.w-20*s,44*s};
        bool valid=size_t(t.network)<t.networks.size();
        auto nextIndex=valid?(t.network+1)%int(t.networks.size()):0;
        auto networkName=valid?t.networks[t.network].name:Str(t.scanning?L"Checking networks…":L"No active network");
        auto address=valid?t.networks[t.network].address:Str(t.scanning?L"Looking for a LAN or VPN":L"Connect to a LAN or VPN");
        auto& n=node({A::Listen,T::Choose,nextIndex},line,networkName);
        n.status=address;
        float corner=(canvas.bigSur?7:15)*s;
        canvas.box(line,corner,soft);state(n,line,corner,ink);
        canvas.icon(valid&&t.networks[t.network].link==lan::Link::Lan?ic::settings_ethernet:ic::lock,
                    {line.x+8*s,line.y,26*s,line.h},19*s,blue);
        float w=line.w-(compact?111:76)*s;
        canvas.text(networkName,{line.x+40*s,line.cy()-20*s,w,22*s},14*s,ink,650);
        canvas.text(address,{line.x+40*s,line.cy()+s,w,18*s},12*s,sub,480);
        if(t.networks.size()>1)canvas.icon(ic::swap_vert,{line.r()-(compact?67:33)*s,line.y,24*s,line.h},20*s,blue);
        if(compact)button({A::Listen,T::Refresh},{line.r()-37*s,line.cy()-17*s,34*s,34*s},ic::refresh,L"Refresh networks",{},sub,18*s);
        Rect visibility{line.x,line.b()+s,line.w,35*s};
        auto& publish=node({A::Listen,T::Visible},visibility,L"Visible nearby",t.discoverable);
        state(publish,visibility,14*s,ink);
        canvas.icon(t.discoverable?ic::visibility:ic::visibility_off,{visibility.x+4*s,visibility.y,24*s,visibility.h},17*s,sub);
        canvas.text(t.discoverable?L"Visible nearby":L"Invite only",{visibility.x+34*s,visibility.y,visibility.w-93*s,visibility.h},13.5f*s,ink,570);
        toggle({visibility.r()-45*s,visibility.cy()-11*s,41*s,22*s},publish);
        Rect create{line.x,net.b()-51*s,line.w,41*s};
        connected(create,{
            {{A::Listen,T::Create},ic::headphones,L"Create room",false,Tone::Filled,true,.86f,!valid||!loaded},
#if YADA_FULL
            {{A::Listen,T::CreateKaraoke},ic::mic,L"Create karaoke room",false,Tone::Accent,true,1.14f,!valid||!loaded,false,L"Karaoke"}
#endif
        },false,13*s);
        canvas.unclip();
        float nearbyTop=net.b()+gap;
        Rect nearby{r.x,nearbyTop,r.w,std::max(1.f,r.b()-nearbyTop)};
        card(nearby,2,3);
        canvas.clip(nearby);
        top(nearby,t.manual?L"Join by invite":L"Nearby rooms",t.manual?ic::link:ic::music_cast);
        Rect swap{nearby.x+10*s,nearby.b()-46*s,nearby.w-20*s,36*s};
        pill({A::Listen,T::Manual},swap,t.manual?ic::arrow_back:ic::link,t.manual?L"Nearby rooms":L"Use an invite",soft,blue,false,13*s);
        Rect list{nearby.x+10*s,nearby.y+46*s,nearby.w-20*s,std::max(0.f,nearby.b()-46*s-nearby.y-50*s)};
        if(t.manual){
            auto block=list.center(list.w,90*s);
            roomField({block.x,block.y,block.w,41*s},1,L"Paste invite",s,activePanel);
            Rect joinBtn{block.x,block.b()-42*s,block.w,42*s};
            t.lastJoinRect=joinBtn;
            pill({A::Listen,T::Join},joinBtn,ic::login,L"Join room",theme.tint,theme.onTint,false,14*s);
        }else if(t.nearby.empty()){
            bool scanning=t.scanning||t.discoveryAvailable;
            auto mark=list.center(48*s,48*s).move(0,-17*s);
            float loop=reduce||!scanning?.5f:float(std::fmod(clock*.51,1.));
            if(!reduce&&scanning)moving=true;
            canvas.form(mark.inset(-loop*16*s),blue.alpha((1-loop)*.14f),shape::Form::Cookie,1,loop*36);
            canvas.form(mark,theme.tint,shape::Form::Cookie,1,loop*36);
            canvas.icon(scanning?ic::music_cast:ic::wifi_off,mark,24*s,theme.onTint);
            canvas.text(scanning?L"Looking for rooms…":L"Discovery unavailable",
                list.center(list.w,22*s).move(0,26*s),14*s,ink,620,Mid);
            if(list.h>148*s)canvas.text(scanning?L"On "+networkName:L"Refresh or use an invite",
                list.center(list.w-18*s,21*s).move(0,48*s),12.5f*s,sub,490,Mid);
        }else{
            int count=std::max(1,int(list.h/(53*s)));
            pager(nearby,T::NearbyPage,t.nearbyPage,(int(t.nearby.size())+count-1)/count);
            for(int i=0;i<count;++i){
                auto index=t.nearbyPage*count+i;
                if(index>=int(t.nearby.size()))break;
                auto& item=t.nearby[index];
                Rect row{list.x,list.y+i*53*s,list.w,50*s};
                auto reveal=motion(row,t.nearbyMotion.unit(),float(i),flow::Axis::None);
                auto& join=node({A::Listen,T::JoinNearby,index},row,L"Join "+item.name);
                if(pressed==join.key||hot==join.key||i==0)t.lastJoinRect=row;
                join.disabled=item.people>=lan::maxPeople;
                join.status=std::format(L"{} listening · {}",item.people,item.address);
                auto shown=std::min(count,int(t.nearby.size())-t.nearbyPage*count);
                groupCell(row,groups::ends(i,shown,18*s,5*s),theme.tint.alpha(.85f),&join,theme.onTint);
                drawRoomPhoto({}, {row.x+8*s,row.cy()-17*s,34*s,34*s},5,item.name,t.nearbyMotion.unit());
                canvas.text(item.name,{row.x+50*s,row.cy()-21*s,row.w-96*s,23*s},15*s,theme.onTint,680);
                canvas.text(join.disabled?L"Room full":join.status,{row.x+50*s,row.cy()+s,row.w-96*s,19*s},12*s,theme.onTint.alpha(.8f),480);
                canvas.icon(ic::login,{row.r()-40*s,row.y,31*s,row.h},20*s,theme.onTint);
            }
        }
        canvas.unclip();
        return;
    }
    if(!room.live){
        // Keep the listener's identity card anchored; card 1 grows from setup's
        // network height while the bottom card shrinks cleanly into Cancel.
        const float targetBodyH=std::max(1.f,r.h-68*s-2*gap-41*s);
        Rect head{r.x,r.y,r.w,std::lerp(66*s,68*s,ce)};
        card(head,0,3);
        avatar({head.x+11*s,head.cy()-22*s,44*s,44*s});
        auto displayName=t.name.empty()?(t.hosting?Str(L"Host"):Str(L"Listener")):t.name;
        float subSlide=(1.f-ce)*10*s;
        canvas.clip(head);
        canvas.text(displayName,{head.x+65*s,head.cy()-22*s,head.w-82*s,23*s},16*s,ink,690);
        canvas.text(t.hosting?L"Starting room…":room.waiting?L"Waiting for approval…":L"Connecting…",
                    {head.x+65*s,head.cy()+s+subSlide,head.w-82*s,20*s},12.5f*s,sub,510);
        canvas.unclip();
        Rect body{r.x,head.b()+gap,r.w,std::lerp(setupNetH,targetBodyH,ce)};
        card(body,1,3);
        canvas.clip(body);
        float markSide=std::lerp(42*s,82*s,ce);
        Rect mark=body.center(markSide,markSide).move(0,-28*s*ce);
        canvas.form(mark,theme.tint,shape::Form::Cookie,std::max(.3f,ce),reduce||t.hosting?0.f:float(std::fmod(clock*55,360.)));
        moving|=!reduce&&!t.hosting;
        const bool karaoke=fullEdition&&room.music.karaoke.singer!=0;
        canvas.icon(karaoke?ic::mic:ic::headphones,mark,std::min(39*s,mark.h*.48f),theme.onTint);
        canvas.text(karaoke?L"Opening karaoke room…":t.hosting?L"Opening room…":room.waiting?L"Waiting for the host…":L"Joining room…",
                    body.center(body.w-24*s,35*s).move(0,26*s+(1.f-ce)*16*s),17*s,ink,660,Mid);
        canvas.unclip();
        Rect stopSlot{r.x,body.b()+gap,r.w,std::max(1.f,r.b()-body.b()-gap)};
        t.lastStopRect={r.x,r.b()-41*s,r.w,41*s};
        card(stopSlot,2,3);
        canvas.clip(stopSlot);
        Rect cancelBox{stopSlot.x+8*s*(1.f-ce),stopSlot.cy()-std::lerp(18*s,20.5f*s,ce),
                       stopSlot.w-16*s*(1.f-ce),std::lerp(36*s,41*s,ce)};
        pill({A::Listen,T::Stop},cancelBox,ic::close,L"Cancel",soft,ink);
        canvas.unclip();
        return;
    }
    const bool entering=c<1.f;
    // Linked 3-slot stack: Card 0 keeps the identity anchored; Card 1 (Lobby)
    // expands downward from setup's Network card height; Card 2 compresses
    // cleanly into the Rights + Stop bar anchored at the bottom (zero fades).
    Rect net{r.x,r.y,r.w,entering?std::lerp(66*s,68*s,ce):68*s};
    card(net,0,2);
    avatar({net.x+11*s,net.cy()-22*s,44*s,44*s});
    float copyReserve=t.hosting?std::lerp(82.f,132.f,ce):82.f;
    float w=net.w-copyReserve*s;
    auto me=room.member(room.me);
    auto subtitle=room.network+L"  ·  "+(t.hosting?(room.advertising?Str(L"Visible nearby"):Str(L"Invite only")):room.address);
    canvas.clip(net);
    canvas.text(me?me->name:t.name,{net.x+65*s,net.cy()-22*s,w,23*s},16*s,ink,690);
    const float detailY=net.cy()+s+(entering?(1.f-ce)*10*s:0.f);
    const auto access=t.hosting?(room.advertising?ic::visibility:ic::lock):ic::link;
    canvas.icon(access,{net.x+65*s,detailY,15*s,20*s},14*s,sub);
    canvas.text(subtitle,{net.x+84*s,detailY,w-19*s,20*s},12.5f*s,sub,510);
    if(t.hosting){
        bool copied=clock<t.copied;
        Rect copyTarget{net.r()-56*s,net.cy()-21*s,44*s,42*s};
        float copyW=std::max(1.f,copyTarget.w*ce);
        Rect copyDraw{copyTarget.r()-copyW,copyTarget.y,copyW,copyTarget.h};
        canvas.clip(copyDraw);
        auto& copyNode=node({A::Listen,T::Copy},copyTarget,copied?L"Invite copied":L"Copy invite");
        float p=copyNode.press.unit(),h=copyNode.hover.unit();
        Rect face=copyDraw.inset(1.5f*p-.5f*h);
        canvas.box(face,(canvas.bigSur?8:16)*s,copied?theme.alt:theme.tint);
        state(copyNode,face,16*s,copied?theme.onAlt:theme.onTint);
        canvas.icon(copied?ic::check:ic::content_copy,face,20*s,copied?theme.onAlt:theme.onTint);
        canvas.unclip();
    }
    canvas.unclip();

    Rect stopTarget{r.x,r.b()-41*s,r.w,41*s};
    t.lastStopRect=stopTarget;
    Rect rightsTarget{r.x,stopTarget.y-43*s,r.w,40*s};
    Rect membersTarget{r.x,net.b()+gap,r.w,rightsTarget.y-net.b()-gap-9*s};
    float memH=entering?std::lerp(std::min(setupNetH,membersTarget.h),membersTarget.h,ce):membersTarget.h;
    Rect members{membersTarget.x,membersTarget.y,membersTarget.w,memH};
    float footGap=entering?std::lerp(gap,9*s,ce):9*s;
    Rect footRegion{r.x,members.b()+footGap,r.w,std::max(1.f,r.b()-members.b()-footGap)};
    if(entering){
        // Bottom slot smoothly compresses from setup's Nearby height into the
        // live Rights + Stop stack without fading or popping.
        Rect rightsDraw{footRegion.x,footRegion.y+std::max(0.f,footRegion.h-84*s),footRegion.w,40*s};
        Rect stopDraw{footRegion.x,stopTarget.y,footRegion.w,41*s};
        if(footRegion.h>84.5f*s){
            groups::Ends footEnds{std::lerp(6*s,21*s,ce),std::lerp(26*s,21*s,ce)};
            groupCell(footRegion,footEnds,theme.surface.alpha(.63f));
        }
        canvas.clip(footRegion);
        if(t.hosting){
            auto& share=node({A::Listen,T::Share},rightsTarget,L"Guest playback",t.shared);
            groupCell(rightsDraw,{21*s,6*s},theme.surface.alpha(.68f),&share,ink);
            canvas.icon(ic::tune,{rightsDraw.x+12*s,rightsDraw.y,25*s,rightsDraw.h},19*s,blue);
            canvas.text(L"Guest playback",{rightsDraw.x+44*s,rightsDraw.y,rightsDraw.w-110*s,rightsDraw.h},13.5f*s,ink,620);
            toggle({rightsDraw.r()-52*s,rightsDraw.cy()-11*s,41*s,22*s},share);
        }else{
            auto capability=[&](int index,lan::Access access,wchar_t icon,View text){
                bool enabled=room.can(access);
                float width=(rightsDraw.w-10*s)/6;
                Rect box{rightsDraw.x+index*(width+2*s),rightsDraw.y,width,rightsDraw.h};
                node({A::Text,Id(access),230},box,text).status=enabled?L"Allowed":L"Off";
                groupCell(box,groups::ends(index,6,17*s,5*s),enabled?theme.tint:soft,nullptr,{},false);
                canvas.icon(icon,box,19*s,enabled?theme.onTint:sub.alpha(.55f),enabled);
            };
            capability(0,lan::RequestSongs,ic::playlist_add,L"Request access");
            capability(1,lan::AddSongs,ic::playlist_add_check,L"Direct additions");
            capability(2,lan::EditQueue,ic::swap_vert,L"Edit queue");
            capability(3,lan::PlayPause,ic::play_arrow,L"Play or pause");
            capability(4,lan::SkipSongs,ic::skip_next,L"Skip songs");
            capability(5,lan::EditSound,ic::equalizer,L"Edit sound");
        }
        auto leave=t.hosting?L"End room":L"Leave room";
        auto& end=node({A::Listen,T::Stop},stopTarget,leave);
        groupCell(stopDraw,{6*s,21*s},mix(theme.surface,theme.red,.10f),&end,theme.red);
        canvas.icon(ic::logout,{stopDraw.x+11*s,stopDraw.y,25*s,stopDraw.h},19*s,theme.red);
        canvas.text(leave,stopDraw,14*s,theme.red,660,Mid);
        canvas.unclip();
    }else{
        auto leave=t.hosting?L"End room":L"Leave room";
        auto& end=node({A::Listen,T::Stop},stopTarget,leave);
        groupCell(stopTarget,{6*s,21*s},mix(theme.surface,theme.red,.10f),&end,theme.red);
        canvas.icon(ic::logout,{stopTarget.x+11*s,stopTarget.y,25*s,stopTarget.h},19*s,theme.red);
        canvas.text(leave,stopTarget,14*s,theme.red,660,Mid);
        if(t.hosting){
            auto& share=node({A::Listen,T::Share},rightsTarget,L"Guest playback",t.shared);
            groupCell(rightsTarget,{21*s,6*s},theme.surface.alpha(.68f),&share,ink);
            canvas.icon(ic::tune,{rightsTarget.x+12*s,rightsTarget.y,25*s,rightsTarget.h},19*s,blue);
            canvas.text(L"Guest playback",{rightsTarget.x+44*s,rightsTarget.y,rightsTarget.w-110*s,rightsTarget.h},13.5f*s,ink,620);
            toggle({rightsTarget.r()-52*s,rightsTarget.cy()-11*s,41*s,22*s},share);
        }else{
            auto capability=[&](int index,lan::Access access,wchar_t icon,View text){
                bool enabled=room.can(access);
                float width=(rightsTarget.w-10*s)/6;
                Rect box{rightsTarget.x+index*(width+2*s),rightsTarget.y,width,rightsTarget.h};
                node({A::Text,Id(access),230},box,text).status=enabled?L"Allowed":L"Off";
                groupCell(box,groups::ends(index,6,17*s,5*s),enabled?theme.tint:soft,nullptr,{},false);
                canvas.icon(icon,box,19*s,enabled?theme.onTint:sub.alpha(.55f),enabled);
            };
            capability(0,lan::RequestSongs,ic::playlist_add,L"Request access");
            capability(1,lan::AddSongs,ic::playlist_add_check,L"Direct additions");
            capability(2,lan::EditQueue,ic::swap_vert,L"Edit queue");
            capability(3,lan::PlayPause,ic::play_arrow,L"Play or pause");
            capability(4,lan::SkipSongs,ic::skip_next,L"Skip songs");
            capability(5,lan::EditSound,ic::equalizer,L"Edit sound");
        }
    }
    if(entering)groupCell(members,{6*s,std::lerp(6*s,26*s,ce)},theme.surface.alpha(.63f));
    else card(members,1,2);
    canvas.clip(members);
    if(auto selected=room.member(t.selected);t.hosting&&selected){
        auto move=motion(members,t.detail.unit(),0,flow::Axis::None);
        button({A::Listen,T::BackToList},{members.x+9*s,members.y+8*s,33*s,33*s},ic::arrow_back,L"Back to lobby",soft,ink,18*s);
        canvas.text(selected->name,{members.x+51*s,members.y+8*s,members.w-65*s,33*s},16*s,ink,660);
        Rect options{members.x+8*s,members.y+49*s,members.w-16*s,members.h-57*s};
        auto permission=[&](lan::Access bit,wchar_t icon,View label){
            return Part{{A::Listen,T::Permission,int(bit)},icon,label,bool(selected->access&bit),Tone::Soft,true};
        };
        connected(options,{
            permission(lan::RequestSongs,ic::playlist_add,L"Request songs"),
            permission(lan::AddSongs,ic::playlist_add_check,L"Add without approval"),
            permission(lan::EditQueue,ic::swap_vert,L"Edit queue"),
            permission(lan::PlayPause,ic::play_arrow,L"Play or pause"),
            permission(lan::SkipSongs,ic::skip_next,L"Skip and seek"),
            permission(lan::EditSound,ic::equalizer,L"Edit sound")
        },true,13.5f*s,t.detail.unit());
        canvas.unclip();
        return;
    }
    float countScale=t.countPulse.active()?1.f+.14f*std::sin(t.countPulse.unit()*3.14159265f):1.f;
    top(members,std::format(L"Lobby · {}",room.people.size()),ic::people,countScale);
    Rect list{members.x+8*s,members.y+48*s,members.w-16*s,std::max(1.f,members.h-56*s)};
    const float kv=reduce?(t.hosting&&!room.knocks.empty()?1.f:0.f):t.knockReveal.unit();
    if(t.hosting&&kv>.01f){
        const bool hasLive=!room.knocks.empty();
        const auto& guest=hasLive?room.knocks.front():t.lastKnock;
        Rect fullPrompt{list.x,list.y,list.w,58*s};
        t.lastKnockRect=fullPrompt;
        float ph=std::max(1.f,58*s*kv);
        Rect prompt{list.x,list.y,list.w,ph};
        canvas.clip(prompt);
        canvas.box(fullPrompt,(canvas.bigSur?10:18)*s,theme.tint);
        float d=36*s;
        Rect portrait{fullPrompt.x+10*s,fullPrompt.cy()-d*.5f,d,d};
        drawRoomPhoto(guest.photo,portrait,guest.shape,guest.name,kv);
        canvas.text(guest.name,{portrait.r()+9*s,fullPrompt.cy()-22*s,fullPrompt.w-156*s,24*s},15*s,theme.onTint,690);
        canvas.text(L"Wants to join",{portrait.r()+9*s,fullPrompt.cy(),fullPrompt.w-156*s,21*s},12*s,theme.onTint,510);
        if(hasLive){
            connected({fullPrompt.r()-96*s,fullPrompt.cy()-20*s,89*s,40*s},{
                {{A::Listen,T::Decline,int(guest.id)},ic::close,L"Decline listener",false,Tone::Danger},
                {{A::Listen,T::Allow,int(guest.id)},ic::check,L"Allow listener",false,Tone::Filled}
            });
        }
        canvas.unclip();
        float reserve=64*s*kv;
        list.y+=reserve;
        list.h=std::max(0.f,list.h-reserve);
    }
    int perPage=std::max(1,int(list.h/(47*s)));
    int total=int(room.people.size());
    pager(members,T::PeoplePage,t.peoplePage,(total+perPage-1)/perPage);
    float pitch=std::min(61*s,list.h/std::min(perPage,std::max(total,1)));
    if(t.hosting&&total==1&&room.knocks.empty()&&list.h>pitch+132*s){
        Rect space{list.x,list.y+pitch,list.w,list.h-pitch};
        auto mark=space.center(53*s,53*s).move(0,-28*s);
        float wave=reduce?.45f:float(std::fmod(clock*.48,1.));
        canvas.form(mark.inset(-wave*16*s),blue.alpha(.15f*(1-wave)),shape::Form::Cookie,1,wave*36);
        canvas.form(mark,theme.tint,shape::Form::Cookie,1,wave*36);
        canvas.icon(room.advertising?ic::music_cast:ic::lock,mark,25*s,theme.onTint,true);
        canvas.text(fullEdition&&room.music.karaoke.singer?L"Waiting for singers":L"Waiting for listeners",
                    space.center(space.w-14*s,23*s).move(0,18*s),15*s,ink,660,Mid);
        canvas.text(room.advertising?L"Friends nearby can ask to join":L"Share an invite to get started",
                    space.center(space.w-14*s,21*s).move(0,42*s),12.5f*s,sub,500,Mid);
        if(!reduce)moving=true;
    }
    auto drawMember=[&](Together::Presence& data,bool clipToMembers){
        auto& member=data.person;
        bool gone=data.appear.goal==0;
        float slot=data.slot.get()-t.peoplePage*perPage;
        if(slot<=-1||slot>=perPage)return;
        float visibility=data.appear.unit();
        float easeV=flow::smooth(visibility);
        bool host=member.id==1,you=member.id==room.me,manage=t.hosting&&!host&&!gone;
        auto turn=fullEdition?room.music.onStage():lan::Singers{};
        bool singer=fullEdition&&turn.includes(member.id);
        float targetY=list.y+slot*pitch;
        // Admitted guests slide cleanly from the collapsing knock banner into
        // their slot; arrivals expand and settle with tint-to-soft (no opacity fade).
        float rowY=targetY;
        if(data.fromKnock&&visibility<1.f&&data.startY>0.f){
            rowY=std::lerp(data.startY,targetY,easeV);
        }else if(!gone&&visibility<1.f){
            rowY=targetY+(1.f-easeV)*12*s;
        }
        float rowH=gone?std::max(0.f,(pitch-2.5f*s)*easeV):(pitch-2.5f*s);
        if(rowH<1.f)return;
        Rect row{list.x,rowY,list.w,rowH};
        if(clipToMembers){
            canvas.clip(members);
            hitClip=screen(members);
        }
        auto name=member.name+(you?L" (you)":L"");
        auto baseFill=you?theme.tint.alpha(.7f):soft;
        auto fill=(!gone&&visibility<1.f)?mix(theme.tint.alpha(.92f),baseFill,easeV):baseFill;
        auto baseTone=you?theme.onTint:ink;
        auto tone=(!gone&&visibility<1.f)?mix(theme.onTint,baseTone,easeV):baseTone;
        auto rowIndex=int(std::round(data.slot.goal))-t.peoplePage*perPage;
        auto shown=std::min(perPage,total-t.peoplePage*perPage);
        auto ends=groups::ends(rowIndex,shown,18*s,5*s,1-easeV);
        Control* btn=nullptr;
        if(!gone){
            auto& control=node(manage?Action{A::Listen,T::Manage,int(member.id)}:Action{A::Text,member.id,100},row,name);
            control.status=singer?(turn.partner?L"Duet singer":L"Current singer"):host?L"Host":manage?L"Member permissions":L"Listener";
            if(fullEdition&&room.music.karaoke.interactive)control.status+=member.mic?L" · Mic live":L" · Mic muted";
            if(manage)btn=&control;
        }
        groupCell(row,ends,fill,btn,tone);
        if(gone)canvas.clip(row);
        float d=std::min(39*s,std::max(1.f,(pitch-2.5f*s)-6*s));
        Rect portrait{row.x+8*s,row.cy()-d/2,d,d};
        drawRoomPhoto(member.photo,portrait,member.shape,member.name,gone?easeV:1.f);
        const bool hostStar=host&&row.w>=280*s;
        const float tagWidth=(hostStar?63:48)*s;
        const bool voice=fullEdition&&room.music.karaoke.interactive;
        const float iconWidth=(int(singer)+int(voice))*23*s;
        const float trailing=host?tagWidth+20*s:manage?42*s:17*s;
        const float left=portrait.r()+9*s;
        const float available=row.r()-left-trailing-iconWidth;
        const bool stack=(host||you||singer||voice)&&canvas.text(name,{0,0,32000,24*s},14*s,{},620)>available;
        float center=row.cy();
        float x=row.r()-trailing-iconWidth+8*s;
        if(stack){
            // Give the name a full line. Put identity and voice indicators
            // beside one another below it, leaving the settings button fixed.
            canvas.text(member.name,{left,center-22*s,row.r()-left-(manage?42:9)*s,21*s},13*s,tone,620);
            center+=10*s;
            x=left;
            if(you){
                canvas.text(L"You",{x,center-10*s,28*s,20*s},11.5f*s,tone.alpha(.8f),560);
                x+=30*s;
            }
        }else canvas.text(name,{left,row.y,available,row.h},14*s,tone,620);
        auto mark=[&](wchar_t icon,Color color,bool filled){
            canvas.icon(icon,{x,center-10*s,21*s,20*s},18*s,color,filled);
            x+=23*s;
        };
        if(voice)mark(member.mic?ic::mic:ic::mic_off,member.mic?theme.accent:tone.alpha(.57f),member.mic);
        if(singer)mark(turn.partner||turn.open?roomIcons::singers(turn):ic::artist,tone,true);
        if(host){
            float height=(stack?21:24)*s;
            Rect tag{x+3*s,center-height*.5f,tagWidth,height};
            canvas.box(tag,height*.5f,tone.alpha(.095f));
            if(hostStar){
                canvas.icon(ic::star,{tag.x+7*s,tag.y,15*s,tag.h},14*s,tone,true);
                tag.x+=16*s;tag.w-=16*s;
            }
            canvas.text(L"Host",tag,12*s,tone,650,Mid);
        }else if(manage)canvas.icon(ic::tune,{row.r()-34*s,row.y,25*s,row.h},18*s,sub);
        if(gone)canvas.unclip();
        if(clipToMembers){
            canvas.unclip();
            hitClip=screen(list);
        }
    };
    canvas.clip(list);hitClip=screen(list);
    for(auto& data:t.presence){
        bool flyingKnock=data.fromKnock&&data.appear.unit()<1.f&&data.startY>0.f;
        if(!flyingKnock)drawMember(data,false);
    }
    hitClip={0,0,canvas.w(),canvas.h()};canvas.unclip();
    for(auto& data:t.presence){
        bool flyingKnock=data.fromKnock&&data.appear.unit()<1.f&&data.startY>0.f;
        if(flyingKnock)drawMember(data,true);
    }
    canvas.unclip();
    hitClip={0,0,canvas.w(),canvas.h()};
}

void App::myRoomPhoto(Rect box){
    auto& t=together;
    float p=t.shapeMotion.unit();
    auto shape=t.shape;
    if(t.priorShape!=t.shape){
        if(p<.43f){shape=t.priorShape;p=1-p/.43f;}
        else p=(p-.43f)/.57f;
    }
    drawRoomPhoto(t.photo,box,shape,t.name,p);
}
void App::avatarPanel(float s){
    using T=Together;
    auto& t=together;
    auto full=Rect{0,0,canvas.w(),canvas.h()};
    auto u=t.avatar.unit();
    auto w=std::min(408*s,full.w-32*s),h=std::min(383*s,full.h-32*s);
    auto target=full.center(w,h);
    auto r=mix(t.avatarBox,target,u);
    auto hero=target.center(94*s,94*s).move(0,-78*s);
    auto radius=std::min((canvas.bigSur?15:34)*s,r.h*.5f);
    auto visibleBefore=visible.size();
    if(t.avatarOpen){
        blockBelow();scope=73;
        node({A::Listen,T::Avatar},full,L"Dismiss avatar editor");
    }
    canvas.box(full,0,Color::rgb(0x0b0916).alpha(.42f*u));
    canvas.panelGlass(r,radius,theme,mx,my,u);
    canvas.box(r,radius,theme.surface.alpha(.945f*u));
    Canvas::GlassItems lit(canvas,u);
    canvas.mask(r,radius,flow::smooth((u-.36f)/.58f));
    {
        auto inside=motion(target,u,0,flow::Axis::None);
        auto x=target.x+22*s,y=target.y+18*s,width=w-44*s;
        canvas.text(L"Your avatar",{x,y,width-52*s,37*s},22*s,theme.ink,710);
        button({A::Listen,T::Avatar},{target.r()-56*s,y,37*s,37*s},ic::close,L"Done",theme.high,theme.ink,19*s);
        canvas.text(t.name.empty()?L"Listener":t.name,{x,hero.b()+5*s,width,28*s},17*s,theme.ink,660,Mid);
        constexpr View names[]{L"Circle",L"Soft square",L"Sunny",L"Clover",L"Diamond",L"Cookie",L"Fan"};
        float stride=width/lan::shapeCount;
        y=hero.b()+46*s;
        for(unsigned i=0;i<lan::shapeCount;++i){
            Rect cell{x+i*stride,y,stride,52*s};
            auto cellMotion=motion(cell,u,float(i)*.6f,flow::Axis::None);
            auto& n=node({A::Listen,T::Shape,int(i)},cell,names[i],t.shape==i);
            auto fill=mix(theme.high,theme.accent,n.color.unit());
            groupCell(cell.inset(s),groups::ends(i,lan::shapeCount,20*s,5*s),fill,&n,theme.ink,false);
            float d=std::min(35*s,stride-9*s)*(1+.085f*n.hover.unit()-.07f*n.press.unit());
            auto amount=flow::reveal(u,float(i)*.57f)*(1-.42f*n.hover.unit());
            drawRoomPhoto(t.photo,cell.center(d,d),i,t.name,amount);
        }
        y+=69*s;
        Rect actions{x,y,width,91*s};
        auto upload=t.choosingPhoto?L"Loading photo…":L"Choose photo";
        auto choice=[&](T::Op op,Rect b,groups::Ends ends,View label,wchar_t icon,Color fill,Color ink){
            auto& n=node({A::Listen,op},b,label);
            n.disabled=op==T::Photo&&t.choosingPhoto;
            groupCell(b,ends,fill,&n,ink);
            canvas.icon(icon,{b.x+12*s,b.y,24*s,b.h},20*s,ink);
            canvas.text(label,b,14*s,ink,650,Mid);
        };
        choice(T::Photo,{x,y,width,44*s},{21*s,5*s},upload,ic::upload_file,theme.accent,theme.onAccent);
        auto lower=Rect{x,actions.b()-44*s,width,44*s};
        if(account.signedIn())connected(lower,{
            {{A::Listen,T::UseProfile},ic::account_circle,L"Use account",t.photoMode==0,Tone::Soft,true},
            {{A::Listen,T::RemovePhoto},ic::close,L"Remove photo",false,Tone::Soft,true}
        },false,13.5f*s);
        else choice(T::RemovePhoto,lower,{5*s,21*s},L"Remove photo",ic::close,theme.high,theme.ink);
    }
    canvas.unmask();
    myRoomPhoto(mix(t.avatarBox,hero,u));
    if(!t.avatarOpen)visible.resize(visibleBefore);
    else if(u<.74f)blockBelow();
}
}
