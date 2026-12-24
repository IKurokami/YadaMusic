// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"

namespace pm {
namespace {
using namespace devices;
constexpr View ports[]={L"Main output",L"Second output",L"Karaoke voices",L"Remix microphone",L"Room microphone"};
constexpr const wchar_t* keys[]={L"deviceMain",L"deviceAux",L"deviceVoice",L"deviceLocalMic",L"deviceRoomMic"};
constexpr wchar_t icons[]={ic::volume_up,ic::headphones,ic::graphic_eq,ic::mic,ic::mic};
constexpr int perPage=5;
View automatic(Port p){
    return p==Aux?L"Off":p==Voice?L"Follow main output":L"Windows default";
}
}
void App::restoreDevices(){
    for(int i=0;i<Count;++i)
        devicePrefs.pin[i]={settings[keys[i]],settings[Str(keys[i])+L"Name"]};
    devicePrefs.mirror=settings[L"deviceMirror"]==L"1";
    applyDevices();
    scanDevices();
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
    if(!routes.aux.empty()&&next.aux.empty()&&next.cue)
        showToast(L"DJ headphones unavailable · Cue muted");
    if(!routes.main.empty()&&routes.main!=next.main&&!devicePrefs.pin[Main].id.empty()&&
       !endpoints.outputs.find(devicePrefs.pin[Main].id))
        showToast(L"Main output disconnected · Using Windows default");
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
    if(routes==next)return;
    if(next.cue&&!routes.cue&&decks.mix.split){
        decks.mix.split=false;
        if(decks.engaged)publishDecks();
    }
    routes=std::move(next);
    audio->setOutputs(routes.main,routes.aux,routes.cue);
    audio->mic.setDevice(routes.localMic);
    if(together.room)together.room->setDevices(routes.main,routes.voice,routes.roomMic);
}
void App::deviceAction(Action a){
    switch(a.arg){
    case OpenDevices:
        if(!scanningDevices)scanDevices();
        show(Dialog::AudioDevices);return;
    case RefreshDevices:
        scanDevices();request();return;
    case ChoosePort:{
        if(dialog()!=Dialog::AudioDevices||unsigned(a.slot)>=Count)return;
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
    case AuxMode:
        devicePrefs.mirror=a.slot!=0;break;
    case MusicTiming:{
        auto& t=together;
        if(dialog()!=Dialog::AudioDevices||!t.guest()||!t.room)return;
        if(t.room->setMusicOffset(a.slot?t.room->musicOffset()+a.slot:0))request();
        return; // This correction belongs to the current route, never to the device preferences.
    }
    default:return;
    }
    Settings patch;
    for(int i=0;i<Count;++i){
        patch[keys[i]]=devicePrefs.pin[i].id;
        patch[Str(keys[i])+L"Name"]=devicePrefs.pin[i].name;
    }
    patch[L"deviceMirror"]=devicePrefs.mirror?L"1":L"0";
    for(auto& [key,value]:patch)settings[key]=value;
    if(!cfg.preview)files.enqueue([this,patch=std::move(patch)]{store.save(patch);});
    applyDevices();request();
}

View App::deviceTitle(const DialogLayer& layer)const{
    return layer.kind==Dialog::AudioDevices?L"Audio devices":ports[layer.subject.slot];
}
void App::devicePanel(DialogLayer& layer,Rect body){
    float x=body.x,y=body.y,w=body.w;
    if(layer.kind==Dialog::Endpoint){
        auto p=Port(layer.subject.slot);
        auto& choices=layer.deviceChoices;
        int total=int(choices.size()),first=layer.devicePage*perPage;
        auto& selected=devicePrefs.pin[p].id;
        auto& list=endpoints.list(p);
        const float pitch=std::min(49.f,(body.h-46)/6);
        auto item=[&](int index,View name,bool on,bool disabled,View detail){
            Rect b{x,y,w,pitch-3};
            auto& n=node({A::Devices,SelectDevice,index},b,name,on);
            n.disabled=disabled;n.status=detail;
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
        if(!total)canvas.text(scanningDevices?L"Finding devices…":L"No active devices found",{x+8,y,w-16,48},14,theme.sub,540);
        if(total>perPage){
            auto bottom=body.b()-38;
            if(first)button({A::Devices,DevicePage,-1},{x,bottom,38,38},ic::chevron_left,L"Previous devices",theme.low,theme.ink,20);
            canvas.text(std::format(L"{} / {}",layer.devicePage+1,(total+perPage-1)/perPage),
                        {x+44,bottom,w-88,38},14,theme.sub,620,Mid);
            if(first+perPage<total)button({A::Devices,DevicePage,1},{body.r()-38,bottom,38,38},ic::chevron_right,L"Next devices",theme.low,theme.ink,20);
        }else canvas.text(p>=LocalMic?L"Selecting a microphone keeps a muted mic off.":
            p==Aux?L"Choose a device different from the main output.":L"Changes apply on this PC only.",
            {x+5,body.b()-36,w-10,36},13,theme.sub,510);
        return;
    }
    button({A::Devices,RefreshDevices},{body.r()-84,y-55,39,39},ic::refresh,L"Refresh devices",theme.low,theme.sub,21);
    auto heading=[&](View text,Str info){
        canvas.text(text,{x+6,y,w-12,28},14,theme.accent,720);
        canvas.text(info,{x+100,y,w-106,28},12,theme.sub,540,Right);
        y+=30;
    };
    bool calibrate=together.guest()&&together.room&&together.status.live&&together.status.music.karaoke.interactive;
    float pitch=(body.h-114-(calibrate?45:0))/5;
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
    row(Aux,6,6);
    connected({x,y+1,w,39},{
        {{A::Devices,AuxMode,0},ic::headphones,L"DJ cue",!devicePrefs.mirror,Tone::Soft,true},
        {{A::Devices,AuxMode,1},ic::volume_up,L"Mirror main",devicePrefs.mirror,Tone::Soft,true}
    });
    y+=45;
    row(Voice,6,21);y+=9;
    heading(L"Inputs",std::format(L"{} available",endpoints.inputs.items.size()));
    row(LocalMic,21,6);row(RoomMic,6,21);
}
}

