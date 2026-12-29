// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"

namespace pm {
namespace {
using namespace devices;
#if YADA_FULL
constexpr View ports[]={L"Main output",L"Second output",L"Karaoke voices",L"Remix microphone",L"Room microphone"};
constexpr const wchar_t* keys[]={L"deviceMain",L"deviceAux",L"deviceVoice",L"deviceLocalMic",L"deviceRoomMic"};
#else
constexpr View ports[]={L"Main output",L"Second output"};
constexpr const wchar_t* keys[]={L"deviceMain",L"deviceAux"};
#endif
constexpr wchar_t icons[]={ic::volume_up,ic::headphones,ic::graphic_eq,ic::mic,ic::mic};
constexpr int perPage=5;
View automatic(Port p){
    return p==Aux?L"Off":p==Voice?L"Follow main output":L"Windows default";
}
}
void App::restoreDevices(){
    for(int i=0;i<int(std::size(keys));++i)
        devicePrefs.pin[i]={settings[keys[i]],settings[Str(keys[i])+L"Name"]};
    devicePrefs.mirror=!fullEdition||settings[L"deviceMirror"]==L"1";
    // Saved routes are immediately usable. The endpoint monitor is
    // scheduled after presentation unless this is a late DB restore.
    applyDevices();
    if(startupScanReady&&!scanningDevices)scanDevices();
}
void App::scanDevices(){
    if(closing)return;
    if(scanningDevices){rescanDevices=true;return;}
    scanningDevices=true;
    deviceWorker.enqueue([this]{
        if(!deviceMonitor||!deviceMonitor->watching())
            deviceMonitor=std::make_unique<devices::Monitor>(hwnd,devicesMessage);
        auto result=deviceMonitor->scan();
        bool watch=deviceMonitor->watching();
        if(!result.ready)deviceMonitor.reset();
        post([this,watch,result=std::move(result)]()mutable{
            scanningDevices=false;
            deviceError=!result.ready;
            if(result.ready){
                endpoints=std::move(result);
                if(dialog()==Dialog::Endpoint){
                    auto& layer=dialogs[dialogDepth-1];
                    auto& choices=layer.deviceChoices;
                    for(auto& endpoint:endpoints.list(Port(layer.subject.slot)).items){
                        auto existing=std::ranges::find(choices,endpoint.id,&devices::Endpoint::id);
                        if(existing==choices.end())choices.push_back(endpoint);
                        else existing->name=endpoint.name;
                    }
                }
                applyDevices();
            }
            if(!watch||deviceError)SetTimer(hwnd,devicesTimer,5000,nullptr);
            if(std::exchange(rescanDevices,false))scanDevices();
            request();
        });
    });
}
bool App::missingInput(devices::Port p)const{
    auto& id=devicePrefs.pin[p].id;
    return endpoints.ready&&!id.empty()&&!endpoints.inputs.find(id);
}
void App::applyDevices(){
    auto next=devicePrefs.resolve(endpoints);
#if YADA_FULL
    if(!routes.aux.empty()&&next.aux.empty()&&next.cue)
        showToast(L"DJ headphones unavailable · Cue muted");
#endif
    if(!routes.main.empty()&&routes.main!=next.main&&!devicePrefs.pin[Main].id.empty()&&
       !endpoints.outputs.find(devicePrefs.pin[Main].id))
        showToast(L"Main output disconnected · Using Windows default");
#if YADA_FULL
    // A removed, pinned mic is disarmed. Reconnecting it never starts capture.
    if(missingInput(LocalMic)&&audio->mic.status().enabled()){
        audio->mic.enable(false);
        together.monitorStarted=false;
        showToast(L"Remix microphone disconnected · Mic off");
    }
    if(together.room&&missingInput(RoomMic)&&(together.sharingMic||together.startingMic||together.room->microphone())){
        together.room->setMicrophone(false);
        together.sharingMic=together.startingMic=together.monitorOnStart=false;
        roomNotice(L"Room microphone disconnected · Mic muted");
    }
#endif
    if(routes==next)return;
#if YADA_FULL
    if(next.cue&&!routes.cue&&decks.mix.split){
        decks.mix.split=false;
        if(decks.engaged)publishDecks();
    }
#endif
    bool retest=guide.test&&routes.main!=next.main;
    routes=std::move(next);
    if(retest)startSoundCheck();
    audio->setOutputs(routes.main,routes.aux,routes.cue);
    audio->mic.setDevice(routes.localMic);
    if(together.room)together.room->setDevices(routes.main,routes.voice,routes.roomMic);
}
#if YADA_FULL
void App::adjustVoice(Action a,int v){
    auto& t=together;
    if(dialog()!=Dialog::VoiceLevels||!t.karaoke())return;
    if(a.arg==SelfLevel){setMicLevel(v);return;}
    if(a.arg==MicBoost)t.boost.micDb=std::clamp(v,0,lan::VoiceBoost::maxMicDb);
    else if(a.arg==SingerBoost){
        v=std::clamp(v,0,lan::VoiceBoost::maxOthersPercent);
        t.boost.othersDb=0;
        t.boost.othersPercent=v==100?-1:v;
    }else if(a.arg==RoomSinger||a.arg==LocalSinger){
        auto it=std::ranges::find(t.status.people,unsigned(a.slot),&lan::Member::id);
        if(it==t.status.people.end())return;
        auto mix=a.arg==RoomSinger?lan::VoiceMix::Room:lan::VoiceMix::Local;
        v=std::clamp(v,0,lan::Member::maxVoicePercent);
        if(t.room->setSingerPercent(it->id,mix,v)){
            int db=v<=0?-lan::Member::maxVoiceDb:std::clamp(int(std::lround(20.f*std::log10(v*.01f))),-lan::Member::maxVoiceDb,lan::Member::maxVoiceDb);
            int stored=v==100?-1:v;
            if(a.arg==RoomSinger){it->voiceDb=db;it->voicePercent=stored;}
            else{it->localDb=db;it->localPercent=stored;}
            request();
        }
        return;
    }else return;
    t.room->setVoiceBoost(t.boost);
    request();
}
#endif
void App::deviceAction(Action a){
    switch(a.arg){
#if YADA_FULL
    case OpenVoiceLevels:
        if(together.karaoke())show(Dialog::VoiceLevels);
        return;
    case VoiceTab:case SingerPage:{
        if(dialog()!=Dialog::VoiceLevels||!together.karaoke())return;
        auto& layer=dialogs[dialogDepth-1];
        if(a.arg==VoiceTab)layer.singerLevels=a.slot!=0;
        else layer.devicePage+=a.slot;
        focus=0;request();return;
    }
    case ResetRoomSinger:case ResetLocalSinger:
        adjustVoice({A::Devices,a.arg==ResetRoomSinger?RoomSinger:LocalSinger,a.slot},100);
        return;
    case ResetVoiceLevels:
        if(dialog()==Dialog::VoiceLevels&&together.karaoke()){
            together.boost={};
            together.room->setVoiceBoost(together.boost);
            setMicLevel(100);
        }
        return;
#endif
    case OpenDevices:
        if(!scanningDevices)scanDevices();
        show(Dialog::AudioDevices);return;
    case RefreshDevices:
        scanDevices();request();return;
    case ChoosePort:{
        if((dialog()!=Dialog::AudioDevices&&!(guide.active&&!modal&&guide.step==Guide::AudioIO))||
           unsigned(a.slot)>=std::size(ports))return;
        auto p=Port(a.slot);
        show(Dialog::Endpoint);
        auto& layer=dialogs[dialogDepth-1];
        layer.subject=a;
        // Keep existing indices stable. Hot-plug between press and release must
        // never select a different microphone under the same pointer.
        layer.deviceChoices=endpoints.list(p).items;
        for(int i=0;i<int(layer.deviceChoices.size());++i)
            if(layer.deviceChoices[i].id==devicePrefs.pin[p].id)layer.devicePage=i/perPage;
        return;
    }
    case DevicePage:{
        if(dialog()!=Dialog::Endpoint)return;
        auto& layer=dialogs[dialogDepth-1];
        int last=std::max(0,int(layer.deviceChoices.size())-1)/perPage;
        layer.devicePage=std::clamp(layer.devicePage+a.slot,0,last);
        focus=0;request();return;
    }
    case SelectDevice:{
        if(dialog()!=Dialog::Endpoint)return;
        auto& layer=dialogs[dialogDepth-1];
        auto p=Port(layer.subject.slot);
        devices::Endpoint choice;
        if(a.slot){
            if(unsigned(a.slot-1)>=layer.deviceChoices.size())return;
            choice=layer.deviceChoices[a.slot-1];
            if(!endpoints.list(p).find(choice.id)||(p==Aux&&choice.id==routes.main))return;
        }
        devicePrefs.pin[p]=std::move(choice);
        hide(true);break;
    }
#if YADA_FULL
    case AuxMode:
        devicePrefs.mirror=a.slot!=0;break;
#endif
    case MusicTiming:{
        auto& t=together;
        if(dialog()!=Dialog::AudioDevices||!t.guest()||!t.room)return;
        if(t.room->setMusicOffset(a.slot?t.room->musicOffset()+a.slot:0))request();
        return; // This correction belongs to the current route, never to the device preferences.
    }
    default:return;
    }
    Settings patch;
    for(int i=0;i<int(std::size(keys));++i){
        patch[keys[i]]=devicePrefs.pin[i].id;
        patch[Str(keys[i])+L"Name"]=devicePrefs.pin[i].name;
    }
#if YADA_FULL
    patch[L"deviceMirror"]=devicePrefs.mirror?L"1":L"0";
#endif
    for(auto& [key,value]:patch)settings[key]=value;
    if(!cfg.preview)files.enqueue([this,patch=std::move(patch)]{store.save(patch);});
    applyDevices();request();
}

View App::deviceTitle(const DialogLayer& layer)const{
    return layer.kind==Dialog::AudioDevices?L"Audio devices":ports[layer.subject.slot];
}
#if YADA_FULL
void App::singerLevelsPanel(DialogLayer& layer,Rect body){
    auto& t=together;
    auto turn=t.status.music.onStage();
    std::vector<const lan::Member*> people;
    for(auto& p:t.status.people)if(p.id!=t.status.me)people.push_back(&p);
    if(people.empty()){
        canvas.text(L"Waiting for other singers",body,15,theme.sub,580,Mid);
        return;
    }
    // Put both duet partners on the first page. Actions refer to member
    // IDs, never row indices that can change while the user drags.
    std::ranges::stable_sort(people,{},[&](auto p){return turn.includes(p->id)?0:p->mic?1:2;});
    int pagesCount=(int(people.size())+1)/2;
    int page=layer.devicePage=std::clamp(layer.devicePage,0,pagesCount-1);
    float x=body.x,w=body.w,y=body.y;
    canvas.text(t.hosting?L"Room affects everyone (0–500%). This device affects only you.":L"Adjust each person’s mic up to 500% on this device.",
                {x+4,y,w-8,27},13,theme.sub,550,Mid);
    y+=32;
    for(int i=page*2;i<std::min(int(people.size()),page*2+2);++i){
        auto& p=*people[i];
        int id=int(p.id);
        Rect card{x,y,w,138};
        groupCell(card,{20,20},theme.low);
        auto& n=node({A::Text,0,id},card,p.name);
        canvas.icon(p.mic?ic::mic:ic::mic_off,{x+10,y+6,26,30},20,p.mic?theme.accent:theme.sub);
        titleLine(n,p.name,{x+42,y+6,w-156,30},16,theme.ink,680);
        View role=p.id==turn.lead?L"Lead":p.id==turn.partner?L"Partner":p.mic?L"Mic live":L"Mic muted";
        canvas.text(role,{card.r()-107,y+6,92,30},13,theme.sub,590,Right);
        auto trim=[&](bool room,int value,float top){
            Str label=room?L"Room":L"This device";
            auto name=label+L" · "+p.name;
            bool edit=!room||t.hosting;
            auto ink=room?theme.accent:theme.ink;
            canvas.text(label,{x+14,top,86,40},13,ink,620);
            auto reading=std::format(L"{}%",value);
            canvas.text(reading,{card.r()-110,top,57,40},13,ink,660,Right);
            Rect rail{x+100,top,w-215,40};
            if(edit){
                constexpr float limit=lan::Member::maxVoicePercent;
                slider({A::Devices,room?RoomSinger:LocalSinger,id},rail,name,float(value),0,limit,
                       theme.accent,theme.sub.alpha(.26f));
                float mark=rail.x+rail.w*(100.f/limit);
                canvas.box({mark-1,rail.cy()+9,2,5},1,theme.sub);
                auto& reset=button({A::Devices,room?ResetRoomSinger:ResetLocalSinger,id},
                    {card.r()-44,top+2,36,36},ic::restore,L"Reset "+name,theme.surface,theme.sub,18);
                reset.disabled=value==100;
            }else{
                node({A::Text,p.id,210},rail,name+L" · "+reading);
                canvas.text(L"Set by host",rail,13,theme.sub,530,Mid);
            }
        };
        trim(true,p.effectiveVoicePercent(lan::VoiceMix::Room),y+40);
        trim(false,p.effectiveVoicePercent(lan::VoiceMix::Local),y+86);
        y+=144;
    }
    if(pagesCount>1){
        float top=body.b()-39;
        if(page)button({A::Devices,SingerPage,-1},{x,top,39,39},ic::chevron_left,L"Previous singers",theme.low,theme.ink,20);
        canvas.text(std::format(L"{} / {}",page+1,pagesCount),{x+44,top,w-88,39},14,theme.sub,620,Mid);
        if(page+1<pagesCount)button({A::Devices,SingerPage,1},{body.r()-39,top,39,39},ic::chevron_right,L"Next singers",theme.low,theme.ink,20);
    }
}
void App::voiceLevelsPanel(DialogLayer& layer,Rect body){
    auto& t=together;
    if(!t.karaoke()){
        canvas.text(L"Karaoke room closed",body,15,theme.sub,570,Mid);
        return;
    }
    connected({body.x,body.y,body.w,40},{
        {{A::Devices,VoiceTab,0},ic::headphones,L"My audio",!layer.singerLevels,Tone::Soft,true},
        {{A::Devices,VoiceTab,1},ic::people,L"Singers",layer.singerLevels,Tone::Soft,true}
    },false,14);
    body.y+=50;body.h-=50;
    if(layer.singerLevels){singerLevelsPanel(layer,body);return;}
    float x=body.x,w=body.w,y=body.y;
    // Show the shared input before limiting. A silent capture and muted
    // headphone playback have very different remedies.
    auto peak=t.room->micPeak();
    bool live=t.room->microphone();
    float db=20.f*std::log10(std::max(peak,.0001f));
    Str status=t.startingMic?L"Starting mic…":!live?L"Room mic muted":
        db<=-80?L"No mic signal":db>=-1?L"Peak limited · Lower mic boost":
        std::format(L"Mic peak {:+} dBFS",int(std::round(db)));
    auto color=db>=-1?theme.red:theme.accent;
    Rect meter{x+6,y,w-12,26};
    node({A::Text,0,209},meter,status);
    canvas.text(status,meter,13,live?color:theme.sub,630);
    canvas.text(muted?L"Master muted":std::format(L"Master {}%",int(std::round(volume*100))),
                meter,13,muted?theme.red:theme.sub,590,Right);
    Rect track{x+6,y+31,w-12,7};
    canvas.box(track,4,theme.sub.alpha(.22f));
    track.w*=std::clamp((db+60)/60,0.f,1.f);
    if(track.w>0)canvas.box(track,4,color);
    y+=53;
    const float pitch=(body.h-103)/3;
    auto row=[&](DeviceOp op,wchar_t icon,View name,View detail,int value,int maximum){
        Rect b{x,y,w,pitch-3};
        groupCell(b,{op==MicBoost?20.f:6.f,op==SingerBoost?20.f:6.f},theme.low);
        canvas.icon(icon,{x+10,y+5,28,23},19,theme.accent);
        canvas.text(name,{x+44,y+5,w-130,23},15,theme.ink,670);
        Str reading=op==MicBoost?(value?std::format(L"+{} dB",value):L"0 dB"):std::format(L"{}%",value);
        canvas.text(reading,{b.r()-90,y+5,74,23},14,theme.accent,690,Right);
        canvas.text(detail,{x+16,y+28,w-32,18},12.5f,theme.sub,520);
        Rect rail{x+16,y+46,w-32,b.h-46};
        slider({A::Devices,op},rail,name,float(value),0,float(maximum),
               theme.accent,theme.sub.alpha(.27f));
        if(op==SingerBoost){
            float mark=rail.x+rail.w*(100.f/float(maximum));
            canvas.box({mark-1,rail.cy()+9,2,5},1,theme.sub);
        }
        y+=pitch;
    };
    row(MicBoost,ic::mic,L"Mic boost",L"Your shared mic, including what you hear",
        t.boost.micDb,lan::VoiceBoost::maxMicDb);
    row(SelfLevel,ic::headphones,L"Self-monitor volume",L"Only you hear this change",
        t.monitorPercent,maxMicLevel());
    row(SingerBoost,ic::people,L"Other singers",L"Other people’s mics on this device (0–500%)",
        t.boost.effectiveOthersPercent(),lan::VoiceBoost::maxOthersPercent);
    canvas.text(L"Use headphones", {x+6,body.b()-38,w-164,38},13,theme.sub,550);
    pill({A::Devices,ResetVoiceLevels},{body.r()-145,body.b()-38,145,38},ic::restore,L"Reset levels",theme.tint,theme.onTint,false,13);
}
#endif
void App::devicePanel(DialogLayer& layer,Rect body){
    float x=body.x,y=body.y,w=body.w;
    if(layer.kind==Dialog::Endpoint){
        auto p=Port(layer.subject.slot);
        auto& choices=layer.deviceChoices;
        int total=int(choices.size()),first=layer.devicePage*perPage;
        auto& selected=devicePrefs.pin[p].id;
        auto& list=endpoints.list(p);
        // In setup the selector is a compact pop-up aligned with its field.
        const bool setup=guide.active;
        const float pitch=setup?32.f:std::min(49.f,(body.h-46)/6);
        auto menuInk=Color::rgb(dark?0xffffff:0x18181c);
        if(setup){
            float u=layer.reveal.unit();
            int count=1+std::clamp(total-first,1,perPage)+(total>perPage);
            float h=count*pitch+10;
            w=std::min(canvas.w()-32,std::max(w,320.f));
            x=std::clamp(body.r()-w,16.f,canvas.w()-w-16);
            y=std::clamp(body.y-5,16.f,canvas.h()-h-16);
            Rect menu{x,y,w,h};
            if(dialogDepth && &layer==&dialogs[dialogDepth-1])popup=menu;
            hitClip=menu;
            canvas.mask(menu,11,u);
            canvas.box(menu,11,Color::rgb(dark?0x303034:0xe9e9ee));
            x+=5;y+=5;w-=10;
        }
        auto item=[&](int index,View name,bool on,bool disabled,View detail){
            Rect b{x,y,w,pitch-3};
            auto& n=node({A::Devices,SelectDevice,index},b,name,on);
            n.disabled=disabled;n.status=detail;
            if(setup||canvas.bigSur){
                bool lit=!disabled&&(hot==n.key||(keyboard&&focus==n.key));
                auto color=lit?Color::rgb(0xffffff):menuInk.alpha(disabled?.44f:1.f);
                if(lit)canvas.box(b,6,Color::rgb(0x007aff));
                if(on)canvas.icon(ic::check,{x,y,26,b.h},16,color);
                float extra=detail.empty()?0:92.f;
                titleLine(n,name,{x+28,y,w-38-extra,b.h},14,color,520);
                if(extra)canvas.text(detail,{b.r()-96,y,88,b.h},12,color.alpha(.76f),500,Right);
                y+=pitch;
                return;
            }
            float radius=on?22.f:12.f;
            canvas.box(b,radius,on?theme.tint:theme.low);
            auto ink=disabled?theme.muted:on?theme.onTint:theme.ink;
            state(n,b,radius,ink);
            canvas.icon(on?ic::check:icons[p],{x+5,y,38,b.h},19,ink);
            float extra=detail.empty()?0:106.f;
            titleLine(n,name,{x+45,y,w-58-extra,b.h},14,ink,on?660:540);
            if(extra)canvas.text(detail,{b.r()-112,y,100,b.h},12,theme.sub,540,Right);
            y+=pitch;
        };
        item(0,automatic(p),selected.empty(),false,{});
        for(int i=first;i<std::min(total,first+perPage);++i){
            auto& device=choices[i];
            bool busy=p==Aux&&device.id==routes.main;
            bool gone=!list.find(device.id);
            item(i+1,device.name,device.id==selected,busy||gone,
                 gone?L"Disconnected":busy?L"Main output":device.id==list.current?L"Default":L"");
        }
        if(setup){
            if(!total)canvas.text(scanningDevices?L"Finding devices…":L"No active devices found",
                                   {x+28,y,w-36,pitch},13,menuInk.alpha(.66f),500);
            if(total>perPage){
                auto page=[&](int dir,View name){
                    Rect r{dir<0?x:x+w-42,y,42,pitch};
                    auto& n=node({A::Devices,DevicePage,dir},r,name);
                    canvas.icon(dir<0?ic::chevron_left:ic::chevron_right,r,19,
                                hot==n.key?Color::rgb(0x007aff):menuInk);
                };
                if(first)page(-1,L"Previous devices");
                if(first+perPage<total)page(1,L"Next devices");
                canvas.text(std::format(L"{} / {}",layer.devicePage+1,(total+perPage-1)/perPage),
                            {x+44,y,w-88,pitch},13,menuInk,550,Mid);
            }
            canvas.unmask();
            hitClip={0,0,canvas.w(),canvas.h()};
            return;
        }
        if(!total)canvas.text(scanningDevices?L"Finding devices…":L"No active devices found",{x+8,y,w-16,48},14,theme.sub,540);
        if(total>perPage){
            auto bottom=body.b()-38;
            if(first)button({A::Devices,DevicePage,-1},{x,bottom,38,38},ic::chevron_left,L"Previous devices",theme.low,theme.ink,20);
            canvas.text(std::format(L"{} / {}",layer.devicePage+1,(total+perPage-1)/perPage),
                        {x+44,bottom,w-88,38},14,theme.sub,620,Mid);
            if(first+perPage<total)button({A::Devices,DevicePage,1},{body.r()-38,bottom,38,38},ic::chevron_right,L"Next devices",theme.low,theme.ink,20);
        }else canvas.text(fullEdition&&p>=LocalMic?L"Selecting a microphone keeps a muted mic off.":
            p==Aux?L"Choose a device different from the main output.":L"Changes apply on this PC only.",
            {x+5,body.b()-36,w-10,36},13,theme.sub,510);
        return;
    }
    if(together.karaoke())
        pill({A::Devices,OpenVoiceLevels},{body.r()-220,y-55,130,39},ic::volume_up,L"Voice levels",theme.tint,theme.onTint,false,13);
    button({A::Devices,RefreshDevices},{body.r()-84,y-55,39,39},ic::refresh,L"Refresh devices",theme.low,theme.sub,21);
    auto heading=[&](View text,Str info){
        canvas.text(text,{x+6,y,w-12,28},14,theme.accent,720);
        canvas.text(info,{x+100,y,w-106,28},12,theme.sub,540,Right);
        y+=30;
    };
    bool calibrate=together.guest()&&together.room&&together.status.live&&together.status.music.karaoke.interactive;
    float pitch=fullEdition?(body.h-114-(calibrate?45:0))/5:63.f;
    auto row=[&](Port p,float top,float bottom){
        auto& pin=devicePrefs.pin[p];
        auto& list=endpoints.list(p);
        auto target=list.find(pin.id);
        bool problem=false;
        Str detail;
        if(pin.id.empty()){
            detail=automatic(p);
            if(p!=Aux){
                auto found=list.find(p==Voice?routes.main:list.current);
                if(found)detail+=L" · "+found->name;
                else if(endpoints.ready){detail+=L" · Unavailable";problem=true;}
            }
        }else if(endpoints.ready&&!target){
            problem=true;
            detail=p==Main?L"Offline · Windows default":p==Voice?L"Offline · Following main":L"Disconnected";
            detail+=L" · "+pin.name;
        }else if(p==Aux&&(routes.aux.empty()||audio->auxFailed)){
            problem=true;
            detail=pin.id==routes.main?L"Paused · Same as main output":L"Unavailable · "+pin.name;
        }else detail=target?target->name:pin.name;
        Rect b{x,y,w,pitch-3};
        auto& n=node({A::Devices,ChoosePort,p},b,ports[p]);
        n.status=detail;n.connected=true;
        groupCell(b,{top,bottom},mix(theme.low,theme.tint,n.hover.unit()*.7f),&n,theme.ink);
        auto circle=Rect{x+10,b.cy()-17,34,34};
        canvas.box(circle,17,theme.tint);
        canvas.icon(icons[p],circle,19,theme.onTint);
        canvas.text(ports[p],{x+55,b.cy()-20,w-95,21},14.5f,theme.ink,670);
        titleLine(n,detail,{x+55,b.cy(),w-95,20},12.5f,problem?theme.red:theme.sub,510);
        canvas.icon(ic::chevron_right,{b.r()-36,b.y,32,b.h},19,theme.sub);
        y+=pitch;
    };
    heading(L"Outputs",deviceError?L"Scan failed · Try refresh":scanningDevices?L"Finding devices…":
            std::format(L"{} available",endpoints.outputs.items.size()));
    row(Main,21,6);
    if(calibrate){
        auto ms=together.room->musicOffset();
        auto label=ms?std::format(L"Music {:+} ms",ms):Str(L"Music · Auto");
        float column=std::min(120.f,w*.32f);
        Rect caption{x+6,y,column-9,40};
        auto& info=node({A::Text,0,208},caption,label);
        auto lag=together.status.latency;
        Str detail=lag.rtt<0?L"Measuring…":ms==lag.correction?L"10 ms per step":
                   lag.correction?std::format(L"Now {:+} ms",lag.correction):L"Now 0 ms";
        info.status=L"Music and lyrics on this PC relative to the host. "+detail;
        caption.h=21;
        titleLine(info,label,caption,13,theme.ink,650);
        canvas.text(detail,caption.move(0,19),12,theme.sub,530);
        connected({x+column,y+1,w-column,39},{
            {{A::Devices,MusicTiming,-10},ic::remove,L"Earlier",false,Tone::Soft,true,1,ms<=-lan::timing::maxMusicOffset},
            {{A::Devices,MusicTiming,0},ic::restore,L"Reset",false,Tone::Glass,true,1,!ms},
            {{A::Devices,MusicTiming,10},ic::add,L"Later",false,Tone::Soft,true,1,ms>=lan::timing::maxMusicOffset}
        },false,13);
        y+=45;
    }
#if YADA_FULL
    row(Aux,6,6);
    connected({x,y+1,w,39},{
        {{A::Devices,AuxMode,0},ic::headphones,L"DJ cue",!devicePrefs.mirror,Tone::Soft,true},
        {{A::Devices,AuxMode,1},ic::volume_up,L"Mirror main",devicePrefs.mirror,Tone::Soft,true}
    });
    y+=45;
    row(Voice,6,21);y+=9;
    heading(L"Inputs",std::format(L"{} available",endpoints.inputs.items.size()));
    row(LocalMic,21,6);row(RoomMic,6,21);
#else
    row(Aux,6,21);
    canvas.text(L"The second output mirrors the main output.",{x+6,y+8,w-12,36},13,theme.sub,520);
#endif
}
}

