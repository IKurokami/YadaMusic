// SPDX-License-Identifier: GPL-3.0-only
#include "rpc.h"
#include "yada.hpp"

namespace presence {
static std::shared_ptr<State> current;
static bool enabled=false;
static ULONGLONG retryAt{};
static unsigned retries{};
static void watchCover(const Song& song){
    retries=song.art&&song.publicVideo()&&song.artwork.starts_with("https://i.ytimg.com/")?5:0;
    retryAt=GetTickCount64()+700;
}
static Song readSong(yada::Event e){
    Song song;
    song.playing=e.get("playing")=="1";
    if(!song.playing&&e.get("setting.pause")!="Show paused")return {};
    const auto video=e.get("track.videoId");
    if(video.empty()&&e.get("setting.local")!="On")return {};
    song.title=e.get("track.title");
    song.artist=e.get("track.artist");
    song.album=e.get("track.album");
    song.video=video;
    song.link=e.get("setting.link")=="On";
    song.art=e.get("setting.art")=="On";
    if(song.art&&song.publicVideo()){
        song.artwork=e.get("track.cover");
        if(song.artwork.empty())song.artwork=e.get("track.artwork"); // YadaMusic 2.7.0
        song.artwork=song.cover();
    }
    song.timer=e.get("setting.timer")=="On";
    song.duration=std::strtod(e.get("duration").c_str(),nullptr);
    song.start=double(std::time(nullptr))-std::strtod(e.get("position").c_str(),nullptr);
    return song;
}
static void stop(){
    if(current)SetEvent(current->stop.h);
    current.reset();enabled=false;retries=0;
}
static void start(yada::Event e){
    stop();
    current=std::make_shared<State>();
    auto& s=*current;
    s.id=e.get("setting.application");
    if(e.get("setting.share")!="On"){s.status="Sharing is off";return;}
    if(e.get("offline")=="1"){s.status="Offline session";return;}
    if(s.id.size()<17||s.id.size()>20||s.id.find_first_not_of("0123456789")!=string::npos){
        s.status="Enter a valid Application ID in Settings.";return;
    }
    s.status="Connecting to Discord Desktop";
    auto song=readSong(e);
    watchCover(song);
    s.update(std::move(song),true);
    enabled=s.stop.valid()&&s.change.valid()&&e.work([s=current](auto wake){s->run(wake);});
    if(!enabled)s.status="Could not start Discord integration.";
}
}
void YadaPluginV1(const YadaEventV1* raw){
    using namespace presence;
    yada::Event e{raw};
    if(!e.valid())return;
    auto name=e.name();
    if(name=="shutdown"){stop();return;}
    if(name=="startup"){start(e);return;}
    if(name=="views"){
        // 2.7.0 has track.artwork but no cover-change event. Only recheck
        // missing album covers on normal layout passes, with bounded backoff.
        if(e.send("panel.available"))retries=0;
        else if(enabled&&retries&&GetTickCount64()>=retryAt){
            --retries;
            retryAt=GetTickCount64()+(700ULL<<(5-retries));
            auto song=readSong(e);
            if(!song.artwork.empty()&&!song.artwork.starts_with("https://i.ytimg.com/")){
                retries=0;
                current->update(std::move(song));
            }
        }
        return;
    }
    if(!current)return;
    if(name=="track"||name=="artwork"||name=="playback"||name=="seek"){
        if(enabled){
            auto song=readSong(e);
            if(name=="track"||name=="playback")watchCover(song);
            current->update(std::move(song),name=="seek");
        }
    }else if(name=="panel"){
        e.send("header","Discord Rich Presence","YadaMusic   ·   Desktop connection");
        string status;
        {std::lock_guard lock(current->mutex);status=current->status;}
        e.send("status",status,enabled?"Keep Discord Desktop open and enable activity sharing in Discord.":
               "Turn on Share activity in Settings to publish your current song to Discord.");
        e.button(1,"Settings",true);
        if(enabled)e.button(2,"Reconnect");
        auto song=readSong(e);
        if(!song.title.empty()){
            e.send("note","Activity preview",song.title+"\n"+song.artist+(song.playing?"":"   ·   Paused"));
        }else e.send("note","No activity to show","Play a YouTube Music song or allow local tracks in Settings.");
        e.send("note","Privacy","Only the song details you enable are shared. File paths, account credentials and listening history stay private.");
    }else if(name=="panel.action"){
        if(e.target()=="1")e.send("settings");
        if(e.target()=="2")start(e);
    }
}