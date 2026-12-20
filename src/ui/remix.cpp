#include "ui/app.h"
namespace pm {
static constexpr View mixNames[]{L"Neutral",L"Slowed + Reverb",L"Nightcore",L"8D Audio",L"Underwater",L"Vintage",L"Karaoke",L"Bass Boost"};
Str App::mixTitle()const{
    auto& c=mixState.choice;
    if(!c.enabled||mixState.compare)return L"Original";
    if(!c.dirty&&c.version)for(auto& v:versions)if(v.id==c.version)return v.name;
    return (c.params.custom?L"Custom · ":L"")+Str(mixNames[c.params.preset])+(c.dirty?L" •":L"");
}
RemixSnapshot App::initialMix(Id id){
    RemixSnapshot s{id,++mixToken};
    for(auto& v:versions)if(v.track==id&&v.pinned){s.choice={v.params,true,false,v.id};break;}
    return s;
}
void App::leaveMix(){
    cancelMixDrag();
    if(mixState.choice.dirty)drafts[mixState.track]=mixState.choice;
    if(mixState.compare&&GetCapture()==hwnd)ReleaseCapture();
    mixUndo.reset();mixState={};
}
void App::writeVersion(VersionOp op,Version v){
    if(writingMix)return;
    writingMix=true;
    files.enqueue([this,op,v,token=editingToken]{
        try{
            auto saved=store.change(op,v);
            bool invalid=false;auto rows=store.versions(invalid);
            post([this,op,saved,token,rows=std::move(rows)]()mutable{
                writingMix=false;versions=std::move(rows);
                auto& c=mixState.choice;
                if(op==VersionOp::Delete){
                    deletedMix=saved;
                    if(c.version==saved.id){c.version=0;c.dirty=true;}
                    if(mixUndo&&mixUndo->version==saved.id)mixUndo.reset();
                }
                if(op==VersionOp::Restore)deletedMix.reset();
                if(op==VersionOp::Save||op==VersionOp::Update){
                    if(token==mixState.token&&c.params==saved.params){c.version=saved.id;c.dirty=false;}
                    if(auto it=drafts.find(saved.track);it!=drafts.end()&&it->second.params==saved.params)drafts.erase(it);
                }
                syncNext();showToast(op==VersionOp::Delete?L"Version deleted · Undo in My Versions":L"My Versions updated");
            });
        }catch(...){post([this]{writingMix=false;messageError(L"Could not save changes. Your remix is still available.");});}
    });
}
void App::versionAction(Action a){
    if(writingMix)return;
    auto& c=mixState.choice;
    switch(a.slot){
    case 0:
        for(auto& v:versions)if(v.id==a.arg&&v.track==current){
            editingMix=v;editingToken=mixState.token;editingSong=active()->title;show(Dialog::VersionsMenu);break;
        }
        break;
    case 1:
        hide();
        if(editingToken==mixState.token){if(c.dirty)drafts[current]=c;mixUndo=c;c={editingMix.params,true,false,editingMix.id};publishMix();}
        break;
    case 2:
        if(editingToken!=mixState.token){hide();break;}
        editingOp=VersionOp::Update;editingMix.params=c.params;show(Dialog::VersionUpdate);break;
    case 3:editingOp=VersionOp::Rename;show(Dialog::VersionName);input=editingMix.name;break;
    case 4:{
        editingMix.id=0;editingMix.pinned=false;editingOp=VersionOp::Duplicate;
        show(Dialog::VersionName);
        for(int i=2;;i++){
            input=(editingMix.name.size()<54?editingMix.name:L"Remix")+std::format(L" ({})",i);
            if(versionError(input,editingMix.track,0,versions).empty())break;
        }
        break;
    }
    case 5:editingMix.pinned=!editingMix.pinned;writeVersion(VersionOp::Pin,editingMix);hide();break;
    case 6:writeVersion(VersionOp::Delete,editingMix);hide();break;
    case 7:
        if(!active()||(active()->online()&&!active()->music()))break;
        editingToken=mixState.token;editingSong=active()->title;
        editingOp=VersionOp::Save;editingMix={0,current,{},c.params};show(Dialog::VersionName);break;
    case 8:
        if(editingOp!=VersionOp::Update){
            if(!versionError(input,editingMix.track,editingMix.id,versions).empty())break;
            editingMix.name=input;
        }
        writeVersion(editingOp,editingMix);hide();break;
    case 9:editingMix.pinned=!editingMix.pinned;break;
    case 10:if(deletedMix)writeVersion(VersionOp::Restore,*deletedMix);break;
    case 11:if(drafts.contains(current)){mixUndo=c;c=drafts.at(current);c.enabled=true;publishMix();}break;
    }
}
void App::publishMix(){
    audio->remix(mixState);if(!playing)mediaUpdate();request();
}
void App::compareMix(bool held){
    if(held==mixState.compare)return;
    mixState.compare=held;publishMix();
}
void App::cancelMixDrag(){
    if(!mixDrag.held)return;
    mixDrag.held=false;
    if(mixDrag.before.token==mixState.token){
        mixState.choice=mixDrag.before.choice;publishMix();
    }
    if(GetCapture()==hwnd)ReleaseCapture();
}
bool App::remixPointer(UINT msg,float x,float y){
    auto& d=mixDrag;
    if(msg==WM_LBUTTONDOWN){
        auto n=at(x,y);
        if(!n||n->action.type!=A::MixCover)return false;
        d={true,false,x,y,n->unclipped.w,n->unclipped.h,mixState};
        scroll.jump(scroll.get());focus=n->key;return true;
    }
    if(!d.held)return false;
    if(d.before.token!=mixState.token){cancelMixDrag();return true;}
    if(msg==WM_MOUSEMOVE||msg==WM_LBUTTONUP){
        if(!d.changed&&(std::abs(x-d.x)>6||std::abs(y-d.y)>6)){
            d.changed=true;if(!touching)SetCapture(hwnd);
        }
        if(d.changed){
            auto p=coverChange(d.before.resolve(),x-d.x,y-d.y,d.w,d.h);
            if(std::abs(y-d.y)<=6&&d.before.choice.enabled&&d.before.choice.params.reverbOff){
                p.reverbOff=true;p.wet=d.before.choice.params.wet;
            }
            p.custom=true;mixState.choice={p,true,true};publishMix();
        }
        if(msg==WM_LBUTTONUP){
            d.held=false;if(GetCapture()==hwnd)ReleaseCapture();
        }
    }
    return true;
}
void App::remixAction(Action a){
    if(a.type==A::MixEdit&&(a.arg==20||a.arg==21)){fx.beatMix=a.arg==21;applyFx();return;}
    auto& c=mixState.choice;
    auto& p=c.params;
    if(a.type==A::MixValue){
        if(!c.enabled){mixUndo=c;p={};}
        if(a.arg==0)p.speed=a.slot;
        if(a.arg==1){p.wet=a.slot;p.reverbOff=false;}
        if(a.arg==2)p.decay=a.slot;
        if(a.arg==3){p.hz=a.slot;p.orbit=true;}
        if(a.arg==5){p.cutoff=int(std::round(300*std::pow(5000./300,a.slot*.01)));p.water=true;}
        if(a.arg==6){p.drive=a.slot;p.vintage=true;}
        if(a.arg==7){p.noise=a.slot;p.vintage=true;}
        if(a.arg==8){p.strength=a.slot;p.karaoke=true;}
        if(a.arg==9){p.bass=a.slot;p.overrideBass=true;}
        if(a.arg==4){p.depth=a.slot;p.orbit=true;}
        c.enabled=c.dirty=p.custom=true;
    }else if(a.arg==10)c.enabled=!c.enabled;
    else if(a.arg==11&&mixUndo){c=*mixUndo;mixUndo.reset();}
    else if(a.arg==12){p.keep=!p.keep;c.enabled=c.dirty=p.custom=true;}
    else if(a.arg==13){advancedMix=!advancedMix;request();return;}
    else if(a.arg==14){p.orbit=!p.orbit;c.enabled=c.dirty=p.custom=true;}
    else if(a.arg==15){presetsRow.step(a.slot);request();return;}
    else if(a.arg>=16&&a.arg<=19){
        bool* fields[]{&p.water,&p.vintage,&p.karaoke,&p.overrideBass};
        auto& field=*fields[a.arg-16];field=!field;
        c.enabled=c.dirty=p.custom=true;
    }
    else if(a.arg==22){
        if(!p.wet){p.wet=25;p.reverbOff=false;}
        else p.reverbOff=!p.reverbOff;
        c.enabled=c.dirty=p.custom=true;
    }
    else if(a.arg<10){mixUndo=c;c={presetParams(int(a.arg)),true,true};}
    publishMix();
}
void App::remixPanel(){
    float w=std::min(680.f,mainRect.w-44),x=mainRect.cx()-w/2,y=mainRect.y+14;
    button(A::Back,{x,y,42,42},ic::arrow_back,L"Back",theme.low,theme.ink);
    canvas.text(L"Remix",{x+54,y,w-54,42},28,theme.ink,745);
    y+=52;
    if(active()&&(mini||canvas.w()<1030)){seekBar({x,y,w,24});y+=30;}
    if(!active()){canvas.text(L"Play a song to remix it",{x,y,w,42},16,theme.sub);return;}
    auto& c=mixState.choice;
    auto p=c.enabled?c.params:RemixParams{};
    mainRect.h-=62;beginScroll(y);
    canvas.text(active()->title,{x,y,w,34},19,theme.ink,690,Mid);y+=40;
    float side=std::clamp(std::min(mainRect.h*.38f,scroller.h-140),98.f,235.f);
    Rect photo{mainRect.cx()-side/2,y,side,side};
    auto live=mixState.resolve();
    bool animate=!reduce&&playing&&!expanded&&!modal&&screen(photo).intersect(hitClip).h>0;
    if(animate)remixLevel+=float(1-std::exp(-dt*8))*(std::min(1.f,audio->rms.load()*5)-remixLevel);
    float energy=animate?remixLevel:.35f;
    auto art=photo;
    if(live.preset==1&&animate)art=art.inset(2+2*std::sin(float(clock*.785398)));
    if(live.preset==2)for(int i=1;i<=6;i++)
        canvas.box(photo.inset(-i*(.5f+energy)),32+i,theme.accent.alpha(.12f));
    cover(current,art,32,true);
    if(live.water)canvas.box(art,32,Color::rgb(0x047ecd).alpha(.37f));
    if(live.vintage){
        std::minstd_rand grain(17);
        for(int i=0;i<380;i++)canvas.circle(art.x+11+float(grain()%1000)*.001f*(art.w-22),
            art.y+11+float(grain()%1000)*.001f*(art.h-22),.75f,theme.surface.alpha(.32f));
    }
    if(live.orbit)canvas.arc(art.cx(),art.cy(),art.w*.48f,-2.24f+(animate?audio->orbitPan.load()*1.8f:0),1.34f,5,theme.alt);
    if(live.karaoke){
        Rect badge{art.x+12,art.y+12,40,40};canvas.box(badge,20,theme.accent);
        canvas.icon(ic::mic,badge,24,theme.onAccent,true);
    }
    if(live.overrideBass)canvas.box(art,32,theme.accent,2+5*energy);
    node(A::MixCover,photo,L"Drag horizontally for speed, vertically for reverb");
    Rect hint{photo.x+5,photo.b()-39,photo.w-10,32};
    canvas.box(hint,16,theme.surface.alpha(.88f));
    canvas.text(std::format(L"↔ {:.2f}×  ↕ {}%",p.speed*.01,p.reverbOff?0:p.wet),hint,side<110?10.f:12.f,theme.ink,670,Mid);
    y+=side+6;
    canvas.text(std::format(L"{}   ·   {:.2f}×   ·   {}%",mixTitle(),resolveSpeed(fx.speed,mixState).ratio(),mixState.resolve().wet),
        {x,y,w,39},15,theme.ink,670,Mid);y+=43;
    if(p.karaoke){
        canvas.text(audio->monoMix?L"Stereo required":L"Reduces centered vocals. Some instruments may also fade.",
            {x,y,w,42},13,theme.sub,560,Mid,0,true);y+=46;
    }
    auto& row=presetsRow;
    moving|=row.advance(clock);
    Rect strip{x+38,y,w-76,44};
    row.stride=158;row.bounds=screen(strip).intersect(hitClip);
    row.offset.bounds(std::max(0.f,(std::size(mixNames)-1)*row.stride-strip.w),strip.w,reduce);
    auto prior=hitClip;hitClip=row.bounds;canvas.clip(strip);
    for(int i=1;i<int(std::size(mixNames));i++){
        Rect chip{strip.x+(i-1)*row.stride-row.offset.get(),y,152,44};
        connected(chip,{{{A::MixEdit,Id(i)},0,mixNames[i],c.enabled&&p.preset==i,Tone::Soft,true}});
    }
    canvas.unclip();hitClip=prior;
    button({A::MixEdit,15,-1},{x,y+4,34,36},ic::arrow_back,L"Previous presets",theme.low,theme.ink);
    button({A::MixEdit,15,1},{x+w-34,y+4,34,36},ic::arrow_forward,L"Next presets",theme.low,theme.ink);
    y+=54;
    auto control=[&](Id id,View label,int value,int lo,int hi,Str readout){
        canvas.text(label,{x,y,w-85,26},14,theme.ink,620);
        canvas.text(readout,{x+w-85,y,85,26},14,theme.accent,670,Right);
        auto before=visible.size();
        slider({A::MixValue,id},{x,y+26,w,34},label,float(value),float(lo),float(hi),theme.accent,theme.high);
        if(visible.size()>before)visible.back()->status=readout;
        y+=68;
    };
    control(0,L"Speed",p.speed,70,150,std::format(L"{:.2f}×",p.speed*.01));
    control(1,L"Reverb",p.reverbOff?0:p.wet,0,60,p.reverbOff?L"Off":std::format(L"{}%",p.wet));
    control(2,L"Decay",p.decay,3,60,std::format(L"{:.1f} s",p.decay*.1));
    connected({x,y,w,42},{{{A::MixEdit,12},0,L"Keep pitch",p.keep,Tone::Soft,true},
        {{A::MixEdit,10},0,c.enabled?L"Original":L"Resume remix",false,Tone::Surface,true,1,!c.enabled&&!c.dirty&&!c.version},
        {{A::MixEdit,11},0,L"Undo",false,Tone::Surface,true,1,!mixUndo}});
    y+=52;
    connected({x,y,w,42},{{{A::MixEdit,13},0,L"Advanced",advancedMix,Tone::Soft,true}});
    y+=52;
    if(advancedMix){
        connected({x,y,w,42},{{{A::MixEdit,22},0,L"Reverb",!p.reverbOff&&p.wet>0,Tone::Soft,true}});
        y+=50;
        connected({x,y,w,42},{{{A::MixEdit,14},0,L"8D Audio · Try headphones",p.orbit,Tone::Soft,true}});
        y+=50;
        control(3,L"Orbit rate",p.hz,3,30,std::format(L"{:.2f} Hz",p.hz*.01));
        control(4,L"Depth",p.depth,0,100,std::format(L"{}%",p.depth));
        auto module=[&](Id id,View label,bool on){
            connected({x,y,w,42},{{{A::MixEdit,id},0,label,on,Tone::Soft,true}});
            y+=52;
        };
        module(16,L"Underwater",p.water);
        control(5,L"Low-pass",int(std::round(100*std::log(p.cutoff/300.)/std::log(5000./300))),0,100,std::format(L"{} Hz",p.cutoff));
        module(17,L"Vintage",p.vintage);
        control(6,L"Drive",p.drive,0,100,std::format(L"{}%",p.drive));
        control(7,L"Noise",p.noise,-61,-36,p.noise==-61?L"Off":std::format(L"{} dBFS",p.noise));
        module(18,L"Karaoke",p.karaoke);
        control(8,L"Center reduction",p.strength,0,100,std::format(L"{}%",p.strength));
        module(19,p.overrideBass?L"Bass · Override":L"Bass · Inherit",p.overrideBass);
        control(9,L"Bass boost",p.bass,0,12,std::format(L"+{} dB",p.bass));
    }
    pill({A::Nav,Id(Page::Settings)},{x,y,w,44},ic::tune,L"Remix Transition",theme.low,theme.ink);y+=52;
    canvas.text(L"My Versions",{x,y,w,42},21,theme.ink,725);y+=46;
    bool stable=!active()->online()||active()->music();
    if(!stable){canvas.text(L"Preview only · This link has no stable song ID",{x,y,w,42},14,theme.sub);y+=48;}
    if(drafts.contains(current)){
        pill({A::VersionAction,0,11},{x,y,w,42},ic::refresh,L"Restore draft",theme.tint,theme.onTint);y+=48;
    }
    if(deletedMix&&deletedMix->track==current){
        pill({A::VersionAction,0,10},{x,y,w,42},ic::refresh,L"Undo delete",theme.tint,theme.onTint);y+=48;
    }
    if(stable&&std::ranges::none_of(versions,[&](const auto& v){return v.track==current;})){
        canvas.text(L"Use Save as to keep a version for this song.",{x,y,w,32},14,theme.sub);y+=38;
    }
    for(auto& v:versions)if(v.track==current){
        auto label=v.name+(v.pinned?L" · Default":L"");
        auto stamp=std::chrono::sys_seconds{std::chrono::seconds(v.updated/1000)};
        auto details=std::format(L"{} · {:.2f}× · {:%F %R} UTC",mixNames[v.params.preset],v.params.speed*.01,stamp);
        Rect card{x,y,w,72};
        auto& n=node({A::VersionAction,v.id},card,label+L" · "+details,c.enabled&&c.version==v.id&&!c.dirty);
        canvas.box(card,20,n.selected?theme.tint:theme.low);state(n,card,20,theme.ink);
        canvas.text(label,{x+14,y+6,w-60,29},16,theme.ink,660);
        canvas.text(details,{x+14,y+35,w-45,28},12,theme.sub);
        canvas.text(L"⋮",{x+w-42,y,40,72},24,theme.ink,650,Mid);y+=78;
    }
    endScroll(y);mainRect.h+=62;hitClip=mainRect;
    connected({x,mainRect.b()-54,w,46},{{A::Compare,0,L"Compare",mixState.compare,Tone::Soft,true},
        {{A::MixEdit,0},ic::refresh,L"Reset",false,Tone::Surface,true},
        {{A::VersionAction,0,7},0,L"Save as",false,Tone::Filled,true,1,!stable||writingMix}});
}
}
