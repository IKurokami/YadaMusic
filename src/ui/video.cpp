// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"

namespace pm {
bool App::videoSurfaceOpen()const{
    if(!current||pulse.active()||displayActivity.asleep())return false;
    auto it=tracks.find(current);
    if(it==tracks.end()||!it->second.music())return false;
    if(taskbarPanel||renderingTaskbarPanel)return true;
    if(IsIconic(hwnd)||canvas.occluded||(!cfg.hidden&&!IsWindowVisible(hwnd)))return false;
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
        videoRequested=0;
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
                        if(displayActivity.asleep()||IsIconic(hwnd)||canvas.occluded||(!cfg.hidden&&!IsWindowVisible(hwnd))){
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
    // A restored, paused song only needs its cover and the mode switch.
    // Keep a paused video visible once the listener has requested it.
    if(videoRequested!=current)videoRequested=0;
    if(playing||scrub>=0||expanded||coverLyrics||appleLyrics())videoRequested=current;
    bool want=videoEnabled&&videoRequested==current&&videoSurfaceOpen();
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
    if(!renderingTaskbarPanel&&(IsIconic(hwnd)||canvas.occluded||(!cfg.hidden&&!IsWindowVisible(hwnd))))return;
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
    // The per-track switch reflects the displayed mode. The global setting
    // still controls automatic video when playback starts.
    bool on=videoEnabled&&videoRequested==current;
    if(slot.w>=50){
        auto& n=node({A::VideoMode,0,1},slot,L"Switch between image and video",on);
        n.status=on?L"Video":L"Image";
        followPointer(n,slot);
        const bool held=drag.type==Drag::Type::VideoSwitch;
        if(held)n.select.jump(std::clamp(float(on)+(drag.lastX-drag.x)/drag.initial,0.f,1.f));
        float t=n.select.unit(),over=n.hover.unit(),press=held?1.f:n.press.unit();
        float wave=reduce?0.f:4*t*(1-t);
        float half=slot.w*.5f,pad=slot.h*.086f;
        float dx=n.tiltX.get(),dy=n.tiltY.get();
        const auto white=Color::rgb(0xffffff),black=Color::rgb(0x0b1020);
        bool paleInk=ink.g>.5f;
        canvas.box(slot,slot.h*.5f,(paleInk?black:white).alpha(.46f));
        canvas.gradient(slot,slot.h*.5f,ink.alpha(.055f),ink.alpha(.15f+.04f*over),true);
        if(!canvas.bigSur&&!season::festive())canvas.box(slot.inset(.5f),slot.h*.5f,ink.alpha(.15f),1);

        // Draw the magnified glyphs through a single moving glass lens.
        // The reflection follows the pointer independently of the spring.
        auto glyphs=[&](bool lens){
            float size=std::clamp(slot.h*.61f,14.f,21.f);
            for(int i=0;i<2;++i){
                auto icon=slot.center(half,slot.h).move((i-.5f)*(half-pad),0);
                if(lens)icon=icon.move(dx,dy*.65f-1.2f*wave);
                canvas.rotatingIcon(i?ic::slideshow:ic::album,icon,size*(lens?1.06f-.04f*press:.94f),
                    lens?black:mix(sub,ink,.36f+.28f*over),lens?dx*5.f+(i?-10.f:10.f)*wave:0.f,lens);
            }
        };
        glyphs(false);
        float travel=(n.select.get()-.5f)*(half-pad);
        float width=half-pad+slot.h*(.16f*wave+.055f*press);
        float height=slot.h-2*pad-press+wave;
        auto thumb=slot.center(width,height).move(travel+.65f*dx,.55f*dy-.6f*wave);
        float radius=height*.5f;
        if(!season::festive())canvas.box(thumb.move(0,1.3f).inset(-.75f),radius+.75f,black.alpha(.16f));
        canvas.gradient(thumb,radius,white,mix(white,theme.tint,.14f),true);
        if(!season::festive())canvas.box(thumb.inset(.45f),radius,white.alpha(.82f),.9f);
        float shine=thumb.cx()-dx*width*.14f;
        if(!season::festive())canvas.line(shine-width*.13f,thumb.y+1,shine+width*.13f,thumb.y+1,1,white);
        canvas.mask(thumb,radius);glyphs(true);canvas.unmask();
        if(keyboard&&focus==n.key)focusLayer(slot,slot.h*.5f,ink,1.5f,-2);
        return;
    }
    button({A::VideoMode,0,2},slot,on?ic::slideshow:ic::album,
           on?L"Turn off video (show image)":L"Switch to video",
           on?theme.accent.alpha(.9f):theme.surface.alpha(.68f),
           on?theme.onAccent:ink,std::min(20.f,slot.h*.54f),slot.h*.5f,on,on);
}
}
