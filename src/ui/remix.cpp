#include "ui/app.h"
namespace pm {
static constexpr View mixNames[]{L"Neutral",L"Slowed + Reverb",L"Nightcore",L"8D Audio",L"Underwater",
    L"Vintage",L"Karaoke",L"Bass Club",L"Lo-fi Café",L"Live Hall"};
static_assert(std::size(mixNames)==studioPresetCount+1);
static int cutoffPosition(int hz){
    return int(std::round(100*std::log(hz/300.)/std::log(5000./300)));
}
static Str mixName(const RemixParams& p){
    if(!p.ownTone&&p.preset==7)return L"Bass Boost";
    if(!p.ownTone&&p.preset)return Str(mixNames[p.preset]);
    if(!p.preset&&!p.custom)return L"Neutral";
    auto tone=matchingPreset(p,PresetPart::EqAndBass),effects=matchingPreset(p,PresetPart::FxAndSpeed);
    if(tone&&effects){
        if(tone==effects)return Str(mixNames[tone]);
        return std::format(L"{} + {} EQ",mixNames[effects],mixNames[tone]);
    }
    if(effects)return std::format(L"{} + custom EQ",mixNames[effects]);
    if(tone)return std::format(L"Custom FX + {} EQ",mixNames[tone]);
    return L"Custom";
}
Str App::mixTitle()const{
    const auto& c=mixState.choice;
    if(mixState.compare)return L"Original";
    if(!(c.enabled?c.params:fx.studio).intensity)return L"Bypassed";
    if(c.enabled&&!c.dirty&&c.version)if(auto v=versions.find(mixState.track,c.version))return v->name;
    const auto& p=c.enabled?c.params:fx.studio;
    return mixName(p);
}
RemixSnapshot App::initialMix(Id id){
    RemixSnapshot s{id,++mixToken};
    if(auto v=versions.pinned(id))s.choice={v->params,true,false,v->id};
    return s;
}
void App::leaveMix(bool keepDecks){
    if(!keepDecks)clearDecks();
    cancelMixDrag();
    together.localCompare=false;together.compareOwner=0;
    // A room may reference the same recording as a personal queue entry.
    // A guest's transient mix must never replace that recording's draft.
    if(!together.guest()&&mixState.choice.dirty)drafts[mixState.track]=mixState.choice;
    if(mixState.compare&&GetCapture()==hwnd)ReleaseCapture();
    mixUndo.reset();mixState={};studioGlobal=false;studioDragKey=0;presetPart=PresetPart::Full;
}
void App::writeVersion(VersionOp op,Version v){
    if(writingMix)return;
    writingMix=true;
    files.enqueue([this,op,v,token=editingToken,guest=together.guest()]{
        try{
            auto saved=store.change(op,v);
            bool invalid=false;VersionIndex rows(store.versions(invalid));
            post([this,op,saved,token,guest,rows=std::move(rows)]()mutable{
                writingMix=false;
                auto old=std::exchange(versions,std::move(rows));
                files.enqueue([release=std::move(old)]{});
                auto& c=mixState.choice;
                if(op==VersionOp::Delete){
                    deletedMix=saved;
                    if(c.version==saved.id){c.version=0;c.dirty=true;}
                    if(mixUndo&&mixUndo->version==saved.id)mixUndo.reset();
                }
                if(op==VersionOp::Restore)deletedMix.reset();
                if(op==VersionOp::Save||op==VersionOp::Update){
                    if(token==mixState.token){
                        if(!studioGlobal&&mixState.settings(fx.studio)==saved.params){
                            c={saved.params,true,false,saved.id};
                            publishMix();
                        }else if(!c.dirty&&c.version==saved.id){
                            c.params=saved.params;
                            if(c.enabled)publishMix();
                        }
                    }
                    if(auto it=drafts.find(saved.track);!guest&&it!=drafts.end()&&it->second.params==saved.params)drafts.erase(it);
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
        if(auto v=versions.find(current,a.arg)){
            editingMix=*v;editingToken=mixState.token;editingSong=active()->title;show(Dialog::VersionsMenu);
        }
        break;
    case 1:case 12:case 13:case 14:{
        hide();
        if(editingToken!=mixState.token)break;
        if(together.guest()&&!together.status.can(lan::EditSound)){
            roomNotice(L"Ask the host to enable sound controls");break;
        }
        auto saved=RemixSnapshot{current,0,{editingMix.params,true}}.settings(fx.studio);
        if(a.slot==14){
            // Copy the sound, never the song's pin, playback options or Undo.
            // Resolve inherited tone before replacing the shared default.
            studioScope(true);
            changeStudio(saved);
        }else{
            if(!together.guest()&&c.dirty)drafts[current]=c;
            mixUndo=c;
            if(a.slot==1)c={editingMix.params,true,false,editingMix.id};
            else{
                auto part=a.slot==12?PresetPart::EqAndBass:PresetPart::FxAndSpeed;
                c={combineStudio(mixState.settings(fx.studio),saved,part),true,true};
            }
            studioGlobal=false;publishMix();
        }
        presetPart=PresetPart::Full;remixJump={1,!cfg.hidden};
        break;
    }
    case 2:
        if(editingToken!=mixState.token){hide();break;}
        editingOp=VersionOp::Update;editingMix.params=mixState.settings(fx.studio);show(Dialog::VersionUpdate);break;
    case 3:editingOp=VersionOp::Rename;show(Dialog::VersionName);input=editingMix.name;break;
    case 4:{
        editingMix.id=0;editingMix.pinned=false;editingOp=VersionOp::Duplicate;
        show(Dialog::VersionName);
        input=versions.duplicateName(editingMix);
        break;
    }
    case 5:editingMix.pinned=!editingMix.pinned;writeVersion(VersionOp::Pin,editingMix);hide();break;
    case 6:writeVersion(VersionOp::Delete,editingMix);hide();break;
    case 7:
        if(!active()||(active()->online()&&!active()->music()))break;
        editingToken=mixState.token;editingSong=active()->title;
        editingOp=VersionOp::Save;editingMix={0,current,{},mixState.settings(fx.studio)};show(Dialog::VersionName);break;
    case 8:
        if(editingOp!=VersionOp::Update){
            if(!versionError(input,editingMix.track,editingMix.id,versions).empty())break;
            editingMix.name=input;
        }
        writeVersion(editingOp,editingMix);hide();break;
    case 9:editingMix.pinned=!editingMix.pinned;break;
    case 10:if(deletedMix)writeVersion(VersionOp::Restore,*deletedMix);break;
    case 11:if(!together.guest()&&drafts.contains(current)){studioGlobal=false;mixUndo=c;c=drafts.at(current);c.enabled=true;publishMix();}break;
    }
}
void App::publishMix(){
    if(together.guest()){
        if(!together.status.can(lan::EditSound)){
            applyRoomSound(together.status.music.sound,false,true);roomNotice(L"Ask the host to enable sound controls");return;
        }
        together.sendRemix=true;together.soundUntil=now()+.48;request();return;
    }
    if(primedGeneration)releasePrime();
    if(decks.engaged)publishDecks();
    audio->remix(mixState);if(!playing)mediaUpdate();request();
}
void App::compareMix(bool held){
    // Only the person holding Compare may release it. Focus changes,
    // navigation and unrelated mouse-up events happen on every device.
    if(!held&&!together.localCompare)return;
    if(held&&mixState.compare)return;
    if(held&&together.guest()&&!together.status.can(lan::EditSound)){
        roomNotice(L"Ask the host to enable sound controls");return;
    }
    together.localCompare=held;
    if(held==mixState.compare)return;
    if(together.hosting)together.compareOwner=0;
    mixState.compare=held;publishMix();
}
void App::cancelMixDrag(){
    if(!mixDrag.held)return;
    mixDrag.held=false;
    if(mixDrag.before.token==mixState.token){
        mixState.choice=mixDrag.before.choice;studioGlobal=mixDrag.global;publishMix();
    }
    if(GetCapture()==hwnd)ReleaseCapture();
}
bool App::remixPointer(UINT msg,float x,float y){
    auto& d=mixDrag;
    if(msg==WM_LBUTTONDOWN){
        auto n=at(x,y);
        if(!n||n->action.type!=A::MixCover)return false;
        if(together.guest()&&!together.status.can(lan::EditSound)){
            roomNotice(L"Ask the host to enable sound controls");return true;
        }
        d={true,false,x,y,n->unclipped.w,n->unclipped.h,mixState,studioGlobal};
        scroll.jump(scroll.get());focus=n->key;return true;
    }
    if(!d.held)return false;
    if(d.before.token!=mixState.token){cancelMixDrag();return true;}
    if(msg==WM_MOUSEMOVE||msg==WM_LBUTTONUP){
        if(!d.changed&&(std::abs(x-d.x)>6||std::abs(y-d.y)>6)){
            d.changed=true;if(!touching)SetCapture(hwnd);
        }
        if(d.changed){
            auto p=d.before.songSettings(fx.studio);
            if(std::abs(y-d.y)>6&&p.reverbOff){p.reverbOff=false;p.wet=0;}
            p=coverChange(p,x-d.x,y-d.y,d.w,d.h);
            studioGlobal=false;
            p.custom=true;mixState.choice={p,true,true};publishMix();
        }
        if(msg==WM_LBUTTONUP){
            if(d.changed){
                mixUndo=d.before.choice;
                if(d.global&&mixUndo->dirty&&!together.guest())drafts[current]=*mixUndo;
            }
            d.held=false;if(GetCapture()==hwnd)ReleaseCapture();
        }
    }
    return true;
}
bool App::editingGlobal()const{
    return studioGlobal||!current||(!tracks.contains(current)&&!together.temporary.contains(current));
}
void App::studioScope(bool global){
    if(!active()||studioGlobal==global)return;
    auto& c=mixState.choice;
    // Audition the default while editing it. Keep the song's complete edit
    // so switching back never overwrites a saved version or an unsaved take.
    studioGlobal=global;studioDragKey=0;presetPart=PresetPart::Full;
    bool enabled=!global&&(c.dirty||c.version);
    if(enabled!=c.enabled||together.guest()){c.enabled=enabled;publishMix();}
    request();
}
void App::changeStudio(RemixParams p,bool checkpoint,bool fromDeck){
    if(editingGlobal()&&!fromDeck){
        if(fx.studio==p)return;
        if(checkpoint)studioUndo=fx.studio;
        fx.studio=p;applyFx();
        if(decks.engaged)publishDecks();
        if(!playing)mediaUpdate();
    }else{
        auto& c=mixState.choice;
        if(c.enabled&&c.params==p)return;
        // A performance gesture edits only Deck A, even when the
        // listener was auditioning the shared default in Studio.
        if(checkpoint)mixUndo=c;
        if(studioGlobal&&c.dirty&&!together.guest())drafts[current]=c;
        studioGlobal=false;
        c={p,true,true};publishMix();
    }
}
void App::remixAction(Action a,bool final,bool fromDeck){
    if(a.type==A::MixEdit&&a.arg==Studio::ScrollPresets){presetsRow.step(a.slot);request();return;}
    if(a.type==A::MixEdit&&a.arg==Studio::ChoosePart){
        if(a.slot>=0&&a.slot<=int(PresetPart::FxAndSpeed))presetPart=PresetPart(a.slot);
        request();return;
    }
    if(together.guest()&&!together.status.can(lan::EditSound)){
        roomNotice(L"Ask the host to enable sound controls");return;
    }
    auto& c=mixState.choice;
    switch(a.type){
    case A::StudioScope:studioScope(a.arg!=0);return;
    case A::StudioUndo:
        if(editingGlobal()){
            if(studioUndo){changeStudio(*studioUndo,false);studioUndo.reset();}
        }else if(mixUndo){
            c=*mixUndo;mixUndo.reset();
            c.enabled=c.dirty||c.version;
            publishMix();
        }
        return;
    case A::StudioReset:
        presetPart=PresetPart::Full;
        if(editingGlobal())changeStudio(studioPreset(0));
        else if(c.enabled){mixUndo=c;c={};publishMix();}
        return;
    case A::StudioPreset:{
        if(!a.arg||a.arg>studioPresetCount)return;
        auto live=mixState.settings(fx.studio);
        if(presetPart!=PresetPart::Full&&matchingPreset(live,presetPart)==int(a.arg))return;
        changeStudio(combineStudio(live,studioPreset(int(a.arg)),presetPart));
        return;
    }
    default:break;
    }
    const auto before=fromDeck?mixState.songSettings(fx.studio):mixState.settings(fx.studio);
    auto p=before;
    const bool checkpoint=!pressed||pressed!=studioDragKey;
    if(final)studioDragKey=0;
    if(a.type==A::MixValue){
        switch(a.arg){
        case Studio::Speed:p.speed=std::clamp(a.slot,70,150);break;
        case Studio::Reverb:
            if(p.reverbOff&&!a.slot)return; // Keep a muted legacy value until the fader moves.
            p.wet=a.slot;p.reverbOff=false;break;
        case Studio::Decay:p.decay=a.slot;break;
        case Studio::Rate:p.hz=a.slot;break;
        case Studio::Depth:p.depth=a.slot;break;
        case Studio::Cutoff:
            // The fader has fewer steps than the stored Hz range.
            if(a.slot==cutoffPosition(p.cutoff))return;
            p.cutoff=int(std::round(300*std::pow(5000./300,a.slot*.01)));break;
        case Studio::Drive:p.drive=a.slot;break;
        case Studio::Noise:p.noise=a.slot;break;
        case Studio::Reduction:p.strength=a.slot;break;
        case Studio::Bass:p.bass=a.slot;break;
        case Studio::Intensity:p.intensity=std::clamp(a.slot,0,100);break;
        default:return;
        }
    }else if(a.type==A::MixEdit){
        switch(a.arg){
        case Studio::KeepPitch:p.keep=!p.keep;break;
        case Studio::Orbit:p.orbit=!p.orbit;break;
        case Studio::Water:p.water=!p.water;break;
        case Studio::Tape:p.vintage=!p.vintage;break;
        case Studio::Vocals:p.karaoke=!p.karaoke;break;
        case Studio::Classic:case Studio::MatchBeats:fx.beatMix=a.arg==Studio::MatchBeats;applyFx();return;
        default:return;
        }
    }else if(a.type==A::Band&&a.arg<p.eq.bands.size()){
        const auto gain=float(std::clamp(a.slot,-12,12));
        if(p.eq.bands[a.arg]==gain)return;
        p.eq.bands[a.arg]=gain;p.eq.enabled=true;p.eq.preset=-1;
    }else if(a.type==A::Enhance&&a.arg<p.eq.enhance.size()){
        p.eq.enhance[a.arg]=std::clamp(a.slot,0,100);
    }else if(a.type==A::ToggleEQ)p.eq.enabled=!p.eq.enabled;
    else if(a.type==A::Preset&&a.arg<std::size(StudioEq::curves))p.eq.select(int(a.arg));
    else return;
    // Pressing an unmoved thumb must not consume Undo. The first actual
    // change in a pointer drag owns the checkpoint until release.
    if(p==before)return;
    if(!final)studioDragKey=pressed;
    if(a.type!=A::MixValue||a.arg!=Studio::Intensity)p.custom=true;
    changeStudio(p,checkpoint,fromDeck);
}
void App::remixPanel(){
    const float inset=mainRect.w<690?16.f:24.f;
    float x=mainRect.x+inset,w=mainRect.w-2*inset,y=mainRect.y+12;
    if(deckKeys.open&&!previewScope){deckKeyPanel(x,y,w);return;}
    bool compact=w<665;
    button(A::Back,{x,y,42,42},ic::arrow_back,L"Back",theme.low,theme.ink);
    const bool track=active()!=nullptr;
    bool wideKeys=w>965||(!track&&w>700);
    canvas.text(L"Remix",{x+52,y,112,42},wideKeys?32.f:27.f,theme.ink,765,Left,0,false,-.6f);
    if(wideKeys)
        pill(A::Listen,{x+158,y+1,174,40},ic::mic,L"Karaoke room",theme.tint,theme.onTint);
    else
        button(A::Listen,{x+145,y+1,40,40},ic::mic,L"Karaoke room",theme.tint,theme.onTint);
    if(wideKeys)
        pill(A::DeckKeys,{x+338,y+1,114,40},ic::keyboard,L"DJ keys",theme.high,theme.ink);
    else
        button(A::DeckKeys,{x+189,y+1,40,40},ic::keyboard,L"DJ keys",theme.high,theme.ink);
    button(A::Devices,{x+(wideKeys?458.f:233.f),y+1,40,40},ic::headphones,L"Audio devices",theme.tint,theme.onTint);
    const float header=y+52;
    if(!track){
        if(!previewScope)remixJump={};
        if(!all.empty()&&!together.guest()){
            if(w>=475)
                pill(A::DeckLibrary,{x+w-192,y+1,144,40},ic::search,L"Find tracks",theme.accent,theme.onAccent);
            else
                button(A::DeckLibrary,{x+w-84,y+1,40,40},ic::search,L"Find tracks",theme.accent,theme.onAccent);
            button(A::Import,{x+w-40,y+1,40,40},ic::add,L"Add music",theme.tint,theme.onTint);
        }else pill(A::Import,{x+w-144,y+1,144,40},ic::add,L"Add music",theme.tint,theme.onTint);
        y=header;beginScroll(y);
        studioRack(x,y,w);
        endScroll(y);return;
    }
    auto oldStudio=decks.sections[1];
    bool anchored=oldStudio>0&&std::abs(scroll.get()-oldStudio)<1&&!scroll.active();
    int section=scroll.get()+18>=oldStudio&&oldStudio>0?1:0;
    if(scroll.get()>0&&(scroll.get()+1>=maxScroll||
        (decks.sections[2]>0&&scroll.get()+18>=decks.sections[2])))section=2;
    if(!previewScope&&remixJump.section>=0)section=remixJump.section;
    auto menuW=std::min(402.f,w-279);
    connected({x+w-menuW,y,menuW,42},{
        {{A::MixSection,0},compact?L'\0':ic::graphic_eq,L"Decks",section==0,Tone::Soft,true},
        {{A::MixSection,1},compact?L'\0':ic::auto_awesome,L"Studio",section==1,Tone::Soft,true},
        {{A::MixSection,2},compact?L'\0':ic::library_music,L"Versions",section==2,Tone::Soft,true}
    },false,compact?12.5f:14.f);
    y=header;
    beginScroll(y,58);
    if(!previewScope)syncDecks();
    deckSurface(x,y,w);
    decks.sections[1]=y-header;
    studioRack(x,y,w);
    decks.sections[2]=y-header;
    versionRack(x,y,w);
    // Even on tall windows with no saved takes, Studio can land at the
    // top and Versions has its own distinct scroll destination.
    endScroll(std::max(y,scroller.b()+decks.sections[1]+22));
    // All songs adds Playback, and enabling an effect can add more rows.
    // Resolve navigation after both offsets and scroll bounds are current,
    // even when a scope change and a section click arrive in the same frame.
    if(!previewScope){
        auto jump=std::exchange(remixJump,{});
        if(jump.section>=0)setScroll(decks.sections[jump.section],jump.animate);
        else if(anchored&&oldStudio!=decks.sections[1])setScroll(decks.sections[1],false);
    }
    bool stable=!active()->online()||active()->music();
    auto actions=std::min(w,452.f);
    if(w-actions>120){
        auto live=mixState.resolve(fx.studio);
        auto info=std::format(L"{}   ·   {:.2f}×   ·   {}% reverb   ·   {}",
            mixTitle(),live.speed*.01,live.wet,live.eq.enabled?L"EQ on":L"EQ off");
        canvas.text(info,{x,mainRect.b()-53,w-actions-16,44},14,theme.sub,620);
    }
    connected({x+w-actions,mainRect.b()-52,actions,44},{{A::Compare,0,L"Compare",mixState.compare,Tone::Soft,true},
        {A::StudioReset,ic::refresh,L"Reset",false,Tone::Surface,true},
        {{A::VersionAction,0,7},0,L"Save as",false,Tone::Filled,true,1,!stable||writingMix}});
}

void App::jogArt(Rect photo){
    auto live=mixState.resolve(fx.studio);
    bool animate=!reduce&&playing&&!expanded&&!modal&&screen(photo).intersect(hitClip).h>0;
    if(animate)remixLevel+=float(1-std::exp(-dt*8))*(std::min(1.f,audio->rms.load()*5)-remixLevel);
    float energy=animate?remixLevel:.35f;
    auto art=photo;
    if(live.preset==1&&animate)art=art.inset(2+2*std::sin(float(clock*.785398)));
    if(!season::festive()){
        if(live.preset==2)for(int i=1;i<=6;i++)
            canvas.box(photo.inset(-i*(.5f+energy)),photo.w*.5f+i,theme.accent.alpha(.12f));
    }
    cover(current,art,photo.w*.5f,true);
    if(live.water)canvas.box(art,photo.w*.5f,Color::rgb(0x047ecd).alpha(.37f));
    if(live.vintage){
        canvas.mask(art,art.w*.5f);
        std::minstd_rand grain(17);
        for(int i=0;i<380;i++)canvas.circle(art.x+11+float(grain()%1000)*.001f*(art.w-22),
            art.y+11+float(grain()%1000)*.001f*(art.h-22),.75f,theme.surface.alpha(.32f));
    }
    if(live.vintage)canvas.unmask();
    if(live.orbit)canvas.arc(art.cx(),art.cy(),art.w*.48f,-2.24f+(animate?audio->orbitPan.load()*1.8f:0),1.34f,5,theme.alt);
    if(live.karaoke){
        Rect badge{art.cx()-17,art.cy()-17,34,34};canvas.box(badge,20,theme.accent);
        canvas.icon(ic::mic,badge,24,theme.onAccent,true);
    }
    if(season::festive()){
        if((live.overrideBass&&live.bass>0)||live.preset==2)
            canvas.box(art,photo.w*.5f,theme.accent.alpha(.06f+.15f*energy));
    }else{
        if(live.overrideBass&&live.bass>0)canvas.box(art,photo.w*.5f,theme.accent,2+5*energy);
    }
    node(A::MixCover,photo,L"Drag horizontally for speed, vertically for reverb");
}

void App::studioPresets(float x,float& y,float w,const RemixParams& p){
    auto& row=presetsRow;
    const int chosenPreset=matchingPreset(p,presetPart);
    moving|=row.advance(clock);
    constexpr int count=studioPresetCount;
    constexpr float gap=3;
    float h=scroller.h<420?49.f:62.f;
    if(screen({x,y,w,h}).intersect(hitClip).h<=0&&!row.offset.held()){
        row.bounds={};
        y+=h+(scroller.h<420?8:12);
        return;
    }
    std::array<float,count> widths{};
    float needed=(count-1)*gap;
    for(int i=0;i<count;++i){
        widths[i]=std::max(82.f,canvas.text(mixNames[i+1],{0,0,300,44},14,{},670)+26);
        needed+=widths[i];
    }
    const bool overflow=needed>w;
    Rect strip=overflow?Rect{x+39,y,w-78,h}:Rect{x,y,w,h};
    int slots=overflow?std::max(1,int((strip.w+gap)/(*std::ranges::max_element(widths)+gap))):count;
    auto stride=(strip.w+gap)/slots;
    bool resized=std::abs(stride-row.stride)>.5f;
    float previousSlot=std::round(row.offset.goal()/row.stride);
    row.stride=stride;
    row.offset.bounds((count-slots)*stride,strip.w,reduce);
    if(!row.offset.held()&&(resized||lastStudioPreset!=chosenPreset)){
        // Reopen the selected preset when switching scope, restoring a
        // version or resizing. Manual scrolling remains independent.
        if(chosenPreset)previousSlot=std::clamp(previousSlot,float(chosenPreset-slots),float(chosenPreset-1));
        row.offset.jump(previousSlot*stride);
        lastStudioPreset=chosenPreset;
    }
    auto prior=hitClip;hitClip=screen(strip).intersect(prior);
    row.bounds=overflow?hitClip:Rect{};
    if(hitClip.h>0){
        canvas.mask(strip,22);
        float left=strip.x-row.offset.get();
        for(int i=1;i<=count;i++){
            float chipWidth=overflow?stride-gap:widths[i-1]+(w-needed)/count;
            Rect chip{left,y,chipWidth,h};
            left+=chipWidth+gap;
            if(chip.r()<=strip.x||chip.x>=strip.r())continue;
            auto& n=node({A::StudioPreset,Id(i)},chip,mixNames[i],chosenPreset==i);
            auto ink=mix(theme.ink,theme.onAccent,n.color.unit());
            auto accent=mix(theme.accent,theme.onAccent,n.color.unit());
            float seam=6+2*n.hover.unit()-2*n.press.unit();
            groupCell(chip,groups::ends(i-1,count,22,seam),mix(theme.high,theme.accent,n.color.unit()),&n,ink,false);
            // A small preview of the preset's actual ten gains.
            const auto profile=studioPreset(i);
            auto dy=n.press.unit()-n.hover.unit();
            float cy=y+h*.31f+dy;
            for(int j=0;j<10;++j){
                float size=std::max(3.f,11+profile.eq.bands[j]*1.85f);
                canvas.box({chip.cx()+(j-4.5f)*5-1.55f,cy-size*.5f,3.1f,size},1.55f,accent);
            }
            canvas.text(mixNames[i],{chip.x+2,y+h*.48f+dy,chip.w-4,h*.46f},14,ink,650,Mid);
        }
        canvas.unmask();
    }
    hitClip=prior;
    if(overflow){
        button({A::MixEdit,Studio::ScrollPresets,-1},{x,strip.cy()-20,36,40},ic::arrow_back,L"Previous presets",theme.low,theme.ink);
        button({A::MixEdit,Studio::ScrollPresets,1},{x+w-36,strip.cy()-20,36,40},ic::arrow_forward,L"Next presets",theme.low,theme.ink);
    }
    y+=h+(scroller.h<420?8:12);
}

void App::studioRack(float x,float& y,float w){
    const auto p=mixState.settings(fx.studio);
    const bool global=editingGlobal(),track=active()!=nullptr;
    const bool canUndo=global?studioUndo.has_value():mixUndo.has_value();
    const bool shortView=scroller.h<420;
    const float tools=track?std::min(464.f,w):298.f;
    const bool separate=w-tools<338;
    const float partWidth=separate?w:std::min(365.f,w-tools-12);
    const float heading=w-tools-(separate?0:partWidth+12);
    if(heading>164){
        canvas.text(L"Sound Studio",{x,y,heading-10,44},23,theme.ink,730);
        if(heading>304){
            View scopeLabel=global?L"All songs":!mixState.choice.enabled?L"Using defaults":
                mixState.choice.dirty?L"Unsaved mix":L"Saved version";
            canvas.text(scopeLabel,{x+166,y,heading-176,44},14,theme.sub,590);
        }
    }
    if(track){
        auto left=x+w-tools;
        float scopeW=tools*.51f;
        connected({left,y+1,scopeW,42},{
            {{A::StudioScope,0},0,L"This song",!global,Tone::Soft,true},
            {{A::StudioScope,1},0,L"All songs",global,Tone::Soft,true}
        },false,tools<400?12.5f:14.f);
        connected({left+scopeW+9,y+1,tools-scopeW-9,42},{
            {{A::MixEdit,Studio::KeepPitch},0,L"Keep pitch",p.keep,Tone::Soft,true,1.35f},
            {A::StudioUndo,0,L"Undo",false,Tone::Surface,true,1,!canUndo}
        },false,tools<400?12.5f:14.f);
    }else{
        connected({x+w-tools,y+1,tools,42},{
            {{A::MixEdit,Studio::KeepPitch},0,L"Keep pitch",p.keep,Tone::Soft,true,1.35f},
            {A::StudioUndo,0,L"Undo",false,Tone::Surface,true,1,!canUndo},
            {A::StudioReset,ic::refresh,L"Reset",false,Tone::Surface,true,1.2f}
        });
        if(w-tools<=164)canvas.text(L"All songs",{x,y,w-tools-5,44},14,theme.sub,650);
    }
    if(separate)y+=shortView?46:49;
    float partX=separate?x:x+heading;
    float partH=separate&&shortView?34.f:42.f;
    if(separate&&partWidth>=440)canvas.text(L"Preset",{partX,y,78,partH},14,theme.sub,640);
    auto labelW=separate&&partWidth>=440?74.f:0.f;
    connected({partX+labelW,y+1,partWidth-labelW,partH},{
        {{A::MixEdit,Studio::ChoosePart,int(PresetPart::Full)},0,L"Full mix",presetPart==PresetPart::Full,Tone::Soft,true},
        {{A::MixEdit,Studio::ChoosePart,int(PresetPart::EqAndBass)},0,L"EQ + bass",presetPart==PresetPart::EqAndBass,Tone::Soft,true},
        {{A::MixEdit,Studio::ChoosePart,int(PresetPart::FxAndSpeed)},0,L"FX + speed",presetPart==PresetPart::FxAndSpeed,Tone::Soft,true}
    },false,partWidth<350?13.f:14.f);
    y+=partH+(shortView?7:11);
    studioPresets(x,y,w,p);
    // Share the height of the EQ with the four main controls. At smaller
    // widths, move those controls above the EQ in two short rows.
    const bool wide=w>=844;
    float height=std::clamp(scroller.h*.54f,320.f,379.f);
    float controlsW=wide?std::clamp(w*.265f,236.f,384.f):w;
    int cols=wide?1:2;
    float dx=(controlsW+3)/cols;
    float dy=wide?(height+3)/4:scroller.h<420?62.f:70.f;
    auto primary=[&](int i,Id id,View label,int v,int low,int high,Str text){
        int row=i/cols,col=i%cols;
        Rect tile{x+col*dx,y+row*dy,dx-3,dy-3};
        studioFader(tile,{A::MixValue,id},label,v,low,high,text,groups::grid(row,col,4/cols,cols,24,7),i==0);
    };
    auto percent=[](int v){return std::format(L"{}%",v);};
    const auto live=mixState.resolve(fx.studio);
    auto readout=[](int value,int result,auto format){
        auto text=format(value);
        if(result!=value)text+=L" → "+format(result);
        return text;
    };
    auto appliedPercent=[&](int target,int output,float width){
        if(target!=output&&width<244)return std::format(L"{}→{}%",target,output);
        return readout(target,output,percent);
    };
    auto speed=[](int v){return std::format(L"{:.2f}×",v*.01);};
    auto bass=[](int v){return std::format(L"+{} dB",v);};
    auto wet=p.reverbOff?0:p.wet;
    primary(0,Studio::Intensity,L"Intensity",p.intensity,0,100,
            mixState.compare?L"Original":p.intensity?percent(p.intensity):L"0% · Bypass");
    primary(1,Studio::Speed,L"Speed",p.speed,70,150,readout(p.speed,live.speed,speed));
    primary(2,Studio::Reverb,L"Reverb",wet,0,60,readout(wet,live.wet,percent));
    primary(3,Studio::Bass,L"Bass boost",p.bass,0,12,readout(p.bass,live.overrideBass?live.bass:0,bass));
    float eqX=x;
    if(wide)eqX+=controlsW+12;
    else{
        y+=2*dy+8;
        height=std::clamp(scroller.h*.62f,286.f,352.f);
    }
    studioEq({eqX,y,x+w-eqX,height},p);
    y+=height+12;
    constexpr View names[]{L"Clarity",L"Ambience",L"Surround",L"Dynamic Boost"};
    cols=w>=790?4:2;
    dx=(w+3)/cols;
    for(int i=0;i<4;++i){
        int row=i/cols,col=i%cols;
        auto v=p.eq.enhance[i];
        studioFader({x+col*dx,y+row*71,dx-3,68},{A::Enhance,Id(i)},names[i],v,0,100,
                    appliedPercent(v,live.eq.enhance[i],dx-3),
                    groups::grid(row,col,4/cols,cols,24,7));
    }
    y+=4/cols*71+10;
    connected({x,y,w,42},{
        {{A::MixEdit,Studio::Orbit},0,L"8D motion",p.orbit,Tone::Soft,true},
        {{A::MixEdit,Studio::Water},0,L"Low-pass",p.water,Tone::Soft,true},
        {{A::MixEdit,Studio::Tape},0,L"Tape",p.vintage,Tone::Soft,true},
        {{A::MixEdit,Studio::Vocals},0,L"Vocal cut",p.karaoke,Tone::Soft,true}
    },false,w<460?13.f:14.f);
    y+=50;
    if(p.karaoke){
        canvas.text(audio->monoMix?L"Vocal cut needs a stereo track.":L"Vocal cut can also soften instruments in the center.",
            {x,y,w,34},13,theme.sub,560,Mid,0,true);y+=38;
    }
    // Only expose parameters for effects that contribute to this mix.
    int count=int(!p.reverbOff&&p.wet>0)+2*p.orbit+p.water+2*p.vintage+p.karaoke;
    if(count){
        cols=std::min(count,std::clamp(int(w/218),1,4));
        int i=0;
        auto extra=[&](Id id,View label,int v,int low,int high,Str status){
            int row=i/cols,col=i%cols,across=std::min(cols,count-row*cols);
            auto cell=(w+3)/across;
            studioFader({x+col*cell,y+row*69,cell-3,66},{A::MixValue,id},label,v,low,high,status,
                        groups::gridCell(row,col,count,cols,23,7));
            ++i;
        };
        if(!p.reverbOff&&p.wet)extra(Studio::Decay,L"Decay",p.decay,3,60,std::format(L"{:.1f} s",p.decay*.1));
        if(p.orbit){
            extra(Studio::Rate,L"Orbit rate",p.hz,3,30,std::format(L"{:.2f} Hz",p.hz*.01));
            extra(Studio::Depth,L"Depth",p.depth,0,100,appliedPercent(p.depth,live.orbit?live.depth:0,w/cols));
        }
        if(p.water)extra(Studio::Cutoff,L"Cutoff",cutoffPosition(p.cutoff),0,100,std::format(L"{} Hz",p.cutoff));
        if(p.vintage){
            extra(Studio::Drive,L"Drive",p.drive,0,100,percent(p.drive));
            extra(Studio::Noise,L"Noise",p.noise,-61,-36,p.noise==-61?L"Off":std::format(L"{} dBFS",p.noise));
        }
        if(p.karaoke)extra(Studio::Reduction,L"Center reduction",p.strength,0,100,
                           appliedPercent(p.strength,live.karaoke?live.strength:0,w/cols));
        y+=((count+cols-1)/cols)*69+4;
    }
    // Transitions and normalization belong to the queue, outside of a song version.
    if(!global){y+=8;return;}
    canvas.text(L"Playback",{x,y,w,39},18,theme.ink,690);y+=41;
    const bool stack=w<716;
    float fadeW=stack?w:w*.38f;
    studioFader({x,y,fadeW,66},A::Fade,L"Crossfade",fx.fade,0,15,fx.fade?std::format(L"{} s",fx.fade):Str(L"Off"),
                groups::grid(0,0,1,1,22,8));
    float start=stack?x:x+fadeW+10;
    if(stack)y+=64;
    connected({start,y+12,x+w-start,42},{
        {{A::MixEdit,Studio::Classic},0,L"Classic",!fx.beatMix,Tone::Soft,true},
        {{A::MixEdit,Studio::MatchBeats},0,L"Beat mix",fx.beatMix,Tone::Soft,true},
        {A::Normalize,0,L"ReplayGain",fx.normalize,Tone::Soft,true}
    });
    y+=82;
}

void App::versionRack(float x,float& y,float w){
    auto& c=mixState.choice;
    auto visibleRow=[&]{return screen({x,y,w,42}).intersect(hitClip).h>0;};
    if(visibleRow())canvas.text(L"My Versions",{x,y,w,42},21,theme.ink,725);
    y+=46;
    bool stable=!active()->online()||active()->music();
    if(!stable){
        if(visibleRow())canvas.text(L"Preview only · This link has no stable song ID",{x,y,w,42},14,theme.sub);
        y+=48;
    }
    if(!together.guest()&&drafts.contains(current)){
        if(visibleRow())pill({A::VersionAction,0,11},{x,y,w,42},ic::refresh,L"Restore draft",theme.tint,theme.onTint);
        y+=48;
    }
    if(deletedMix&&deletedMix->track==current){
        if(visibleRow())pill({A::VersionAction,0,10},{x,y,w,42},ic::refresh,L"Undo delete",theme.tint,theme.onTint);
        y+=48;
    }
    const auto& rows=versions.forSong(current);
    if(stable&&rows.empty()){
        if(visibleRow())canvas.text(L"Use Save as to keep a version for this song.",{x,y,w,32},14,theme.sub);
        y+=38;
    }
    // Keep the full scroll extent, but only format timestamps and publish
    // controls for visible cards. A preview can have its own scale.
    constexpr float stride=75;
    float top=y;
    y+=stride*rows.size();
    auto first=screen({x,top,w,stride});
    if(rows.empty()||first.h<=0||first.y>=hitClip.b())return;
    int count=int(rows.size());
    int begin=std::clamp(int(std::floor((hitClip.y-first.y)/first.h)),0,count);
    for(int i=begin;i<count;++i){
        Rect card{x,top+i*stride,w,72};
        auto sr=screen(card);
        if(sr.y>=hitClip.b())break;
        if(sr.b()<=hitClip.y)continue;
        auto& v=rows[i];
        auto label=v.name+(v.pinned?L" · Default":L"");
        auto stamp=std::chrono::sys_seconds{std::chrono::seconds(v.updated/1000)};
        auto live=v.params.rendered();
        auto details=std::format(L"{} · {:.2f}× · {} · {:%F %R} UTC",mixName(v.params),live.speed*.01,
            v.params.ownTone?std::format(L"{}% intensity",v.params.intensity):Str(L"Shared EQ"),stamp);
        auto& n=node({A::VersionAction,v.id},card,label,c.enabled&&c.version==v.id&&!c.dirty);
        n.status=details;
        auto outline=groups::clipEnds(groups::ends(i,count,22,6),sr.y,sr.b(),scroller.y,scroller.b(),22);
        groupCell(card,outline,mix(theme.low,theme.tint,n.color.unit()),&n,theme.ink);
        canvas.text(label,{x+14,card.y+6,w-60,29},16,theme.ink,660);
        canvas.text(details,{x+14,card.y+35,w-45,28},12,theme.sub);
        canvas.text(L"⋮",{x+w-42,card.y,40,72},24,theme.ink,650,Mid);
    }
}
}
