// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"

namespace pm {
// Lite applies one EQ to every track, independent of pinned Full mixes.
RemixSnapshot App::initialMix(Id id){return {id,++mixToken};}
void App::leaveMix(bool){mixState={};studioDragKey=0;}
Str App::mixTitle()const{return fx.studio.eq.enabled?L"Equalizer":L"Original";}

void App::remixPanel(){
    float inset=mainRect.w<690?16.f:24.f;
    float w=std::min(960.f,mainRect.w-2*inset);
    float x=mainRect.cx()-w*.5f,y=pageContent().y+14;
    if(canvas.bigSur){
        heading(L"Sound",ic::arrow_back);
        barTools=Tools::Equalizer;
    }else{
        button(A::Back,{x,y,42,42},ic::arrow_back,L"Back",theme.low,theme.ink);
        canvas.text(L"Sound",{x+56,y,w-170,42},28,theme.ink,740);
        pill(A::StudioReset,{x+w-104,y+1,104,40},ic::refresh,L"Reset EQ",theme.tint,theme.onTint,false,13);
        y+=56;
    }
    beginScroll(y);
    auto height=std::clamp(mainRect.b()-y-24,w<626?345.f:305.f,550.f);
    studioEq({x,y,w,height},fx.studio);
    endScroll(y+height+18);
}
void App::remixAction(Action a,bool final,bool){
    if(together.guest()&&!together.status.can(lan::EditSound)){
        roomNotice(L"Ask the host to enable sound controls");return;
    }
    auto& tone=fx.studio.eq;
    switch(a.type){
    case A::ToggleEQ:tone.enabled=!tone.enabled;break;
    case A::Preset:
        if(a.arg>=std::size(StudioEq::curves))return;
        tone.select(int(a.arg));break;
    case A::Band:
        if(a.arg>=tone.bands.size())return;
        tone.bands[a.arg]=float(std::clamp(a.slot,-12,12));
        tone.enabled=true;tone.preset=-1;break;
    case A::StudioReset:tone=studioPreset(0).eq;break;
    default:return;
    }
    applyFx();
    if(final&&!together.guest())persist();
}

// Shared window lifecycle hooks have no deck, drag or singer state in Lite.
void App::releaseDeckKeys(){}
void App::endDeckContact(bool){}
void App::clearDecks(bool){}
void App::cancelMixDrag(){}
void App::compareMix(bool){}
void App::publishMix(){}
Str App::singerNames(lan::Singers)const{return {};}
}
