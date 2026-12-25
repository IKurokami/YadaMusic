// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"

namespace pm {
bool App::videoSurfaceOpen()const{
    if(!current||pulse.active()||IsIconic(hwnd)||canvas.occluded||(!cfg.hidden&&!IsWindowVisible(hwnd)))return false;
    auto it=tracks.find(current);
    if(it==tracks.end()||!it->second.music())return false;
    if(coverLyrics)return true;
    if(appleLyrics())return true;
    if(expanded)return true;
    return panel.unit()>.05f;
}
bool App::videoShowing()const{
    return videoEnabled&&videoSurfaceOpen()&&videoStatus.trackId==current&&
           videoStatus.available&&videoStatus.hasFrame&&!videoStatus.failed&&
           canvas.videoWidth()>0&&canvas.videoHeight()>0;
}
void App::syncVideo(){
    auto t=active();
    bool music=current&&t&&t->music()&&!together.temporary.contains(current);
    if(!music){
        videoStatus={};
        if(videoPlayer)videoPlayer->setTrack(0,{},quality);
        if(canvas.videoWidth())canvas.clearVideo();
        videoAspect.to(1);
        tick(videoAspect,{310,.94});
        return;
    }
    if(!videoPlayer&&provider){
        videoPlayer=std::make_unique<VideoPlayer>(
            [this](View id,std::stop_token st){return provider->videoInfo(id,st);},
            [this](View id,yt::Quality q){return provider->videoResolver(id,q);},
            [this]{
                bool expected=false;
                if(!closing&&videoWakePending.compare_exchange_strong(expected,true)){
                    post([this]{
                        videoWakePending.store(false,std::memory_order_relaxed);
                        if(IsIconic(hwnd)||canvas.occluded||(!cfg.hidden&&!IsWindowVisible(hwnd))){
                            syncVideo();
                            return;
                        }
                        request();
                    });
                }
            });
    }
    if(!videoPlayer)return;
    Str vid=t->path.substr(4);
    videoPlayer->setTrack(current,vid,quality);
    bool want=videoEnabled&&videoSurfaceOpen();
    UINT maxW=(expanded||coverLyrics||appleLyrics())?1280u:640u;
    double rate=together.guest()?together.status.music.rate:audio->playbackRate.load();
    double pos=scrub>=0?scrub:position;
    videoPlayer->sync(pos,playing&&scrub<0,rate,want,maxW);
    videoStatus=videoPlayer->status();
    if(videoStatus.trackId!=current||!videoStatus.hasFrame||videoStatus.failed){
        if(canvas.videoWidth())canvas.clearVideo();
    }else if(want){
        videoPlayer->consumePendingFrame([this](const uint8_t* bgra,UINT w,UINT h,UINT stride,uint64_t frameSerial){
            canvas.uploadVideo(w,h,bgra,stride,frameSerial);
        });
    }
    if(IsIconic(hwnd)||canvas.occluded||(!cfg.hidden&&!IsWindowVisible(hwnd)))return;
    float targetAspect=videoShowing()?std::clamp(videoStatus.aspect,1.f,16.f/9.f):1.f;
    videoAspect.to(targetAspect);
    tick(videoAspect,{310,.94});
}
void App::drawVideoCover(Rect crop,float radius,float opacity){
    if(videoShowing()&&canvas.drawVideo(crop,radius,opacity))return;
    cover(current,crop,radius,true);
}
void App::videoToggleControls(Rect slot,Color ink,Color sub){
    if(slot.w<24||slot.h<18)return;
    (void)sub;
    bool on=videoEnabled;
    if(slot.w>=50){
        connected(slot,{
            {{A::VideoMode,1},ic::album,L"Image",!on,Tone::Track,false,1,false,!on},
            {{A::VideoMode,2},ic::slideshow,L"Video",on,Tone::Track,false,1,false,on}
        },false,std::clamp(slot.h*.52f,13.f,18.f));
        return;
    }
    button({A::VideoMode,0},slot,on?ic::slideshow:ic::album,
           on?L"Turn off video (show image)":L"Switch to video",
           on?theme.accent.alpha(.9f):theme.surface.alpha(.68f),
           on?theme.onAccent:ink,std::min(20.f,slot.h*.54f),slot.h*.5f,on,on);
}
}
