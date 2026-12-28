// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
namespace pm {
using VocalMode=vocals::Mode;

void App::vocalDialog(bool room){
    if(together.guest())return;
    if(!room&&together.karaoke()){showToast(L"Choose Reduce vocals in the karaoke room");return;}
    if(room&&(!together.hosting||!together.karaoke()))return;
    vocal.forRoom=room;
    vocal.session=together.session;
    vocal.pick=room?vocal.room:vocal.mix;
    if(vocal.pick==VocalMode::Off)vocal.pick=VocalMode::All;
    show(Dialog::VocalSettings);
}
void App::vocalAction(Action a){
    if(!a.arg){vocalDialog(false);return;}
    if(dialog()!=Dialog::VocalSettings||together.guest())return;
    if(a.arg==1||a.arg==2){vocal.pick=VocalMode(a.arg);request();return;}
    if(a.arg!=3&&a.arg!=4)return;
    hide(true);
    if(vocal.session!=together.session)return;
    if(vocal.forRoom&&(!together.hosting||!together.karaoke()))return;
    if(!vocal.forRoom&&!fx.automatic.mode)return;
    (vocal.forRoom?vocal.room:vocal.mix)=a.arg==4?VocalMode::Off:vocal.pick;
    syncVocals();
    request();
}
void App::syncVocals(){
    if(!audio||!audio->vocalEngine)return;
    auto& engine=*audio->vocalEngine;
    bool room=together.karaoke()&&together.hosting;
    if(!fx.automatic.mode)vocal.mix=VocalMode::Off;
    auto& preference=room?vocal.room:vocal.mix;
    bool automatic=!room&&fx.automatic.mode&&!together.guest();
    if(vocals::failed(engine.status())){
        auto download=engine.status()==vocals::Status::DownloadError;
        preference=VocalMode::Off;
        showToast(download?L"Vocal download or verification failed. Check your connection and retry.":
                           L"Vocal AI unavailable. Original audio restored.");
    }
    engine.select(room||automatic?preference:VocalMode::Off);
    bool on=engine.session()!=0;
    audio->roomVocals=room&&on;
    audio->autoVocals=automatic&&on;
    if(room){
        auto state=together.room->status().music.karaoke;
        bool lead=on&&preference==VocalMode::Lead;
        if(state.reduceVocals!=on||state.leadOnly!=lead)together.room->setVocalReduction(on,lead);
    }
}
View App::vocalLabel(bool room)const{
    if(!room&&together.karaoke())return L"AI vocals · Karaoke has priority";
    auto mode=room?vocal.room:vocal.mix;
    if(mode==VocalMode::Off)return room?L"Reduce vocals":L"AI vocals · Off";
    if(audio->vocalEngine&&audio->vocalEngine->status()==vocals::Status::Preparing)
        return room?L"Preparing AI…":L"AI vocals · Preparing…";
    if(room)return mode==VocalMode::Lead?L"Lead reduced":L"Vocals reduced";
    return mode==VocalMode::Lead?L"AI vocals · Lead only":L"AI vocals · All vocals";
}
}
