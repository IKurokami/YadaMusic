// SPDX-License-Identifier: GPL-3.0-only
#include "../../sdk/yada.hpp"
#include "server.h"
#include "../../../third_party/qrcodegen/qrcodegen.hpp"
#include <nlohmann/json.hpp>
#include <cmath>

namespace yada::remote {
struct Remote {
    std::unique_ptr<Server> server;
    Requests requests;
    std::optional<qrcodegen::QrCode> qr;
    std::vector<pm::lan::Network> adapters;
    size_t selected{};
    bool connected{},lyrics{},hide{};
    double publishAt{};
    double retryArtAt{};
    std::string track;
    std::string error;
    void scan(Event e){
        adapters.clear();selected=0;
        if(e.get("hidden")!="1"&&e.get("offline")!="1")
            for(auto& net:pm::lan::networks())if(net.link==pm::lan::Link::Lan)adapters.push_back(net);
        adapters.push_back(pm::lan::networks(true).front());
    }
    void update(Event e){
        if(!server)return;
        auto& s=*server;
        Command cmd;
        {
            std::lock_guard guard(s.mutex);
            if(!s.commands.empty()){cmd=std::move(s.commands.front());s.commands.pop_front();}
        }
        double now=pm::now();
        requests.process(s,cmd,now,e);
        if(cmd.name=="lyric"&&lyrics)e.send("lyrics.seek",cmd.argument,{},cmd.value);
        else if(!cmd.name.empty()&&cmd.ticket.empty())e.send("playback.transport",cmd.name,{},cmd.value);
        else if(!cmd.name.starts_with("queue.")&&now<publishAt)return;
        bool live=now-s.lastSeen.load()<4;
        if(live!=connected){connected=live;e.send("panel.refresh");}
        publishAt=now+(live?.14:1.);
        auto id=e.get("track.id");
        const bool changed=track!=id;
        if(changed||(!id.empty()&&s.artwork.empty()&&now>=retryArtAt)){
            track=std::move(id);
            auto jpeg=e.get("track.thumbnail");
            retryArtAt=now+(changed?.18:1.);
            if(jpeg!=s.artwork){
                std::lock_guard guard(s.mutex);
                s.artwork=std::move(jpeg);
                ++s.artVersion;
            }
        }
        YadaLiveV1 data{};
        e.snapshot(YADA_PALETTE|YADA_TRANSPORT,data);
        const auto sampledAt=pm::now();
        auto position=e.get("playback.position");
        if(position.empty())position=e.get("position");
        nlohmann::json info={{"title",e.get("track.title")},{"artist",e.get("track.artist")},
            {"playing",e.get("playing")=="1"},{"volume",std::atof(e.get("volume").c_str())},
            {"muted",e.get("muted")=="1"},{"duration",std::atof(e.get("duration").c_str())},
            {"position",std::atof(position.c_str())},{"color",data.seed},{"next",e.get("queue.next")},
            {"shuffle",e.get("playback.shuffle")=="1"},{"repeat",e.get("playback.repeat")},
            {"art",s.artwork.empty()?0:s.artVersion},{"available",e.get("playback.available")=="1"},
            {"canQueue",e.get("queue.available")=="1"},{"music",e.get("offline")!="1"},
            {"canEdit",e.get("queue.editable")=="1"},{"queueVersion",e.get("queue.version")}};
        if(!track.empty()&&info["playing"]==true)info["playId"]=requests.remember(track);
        if(lyrics){
            auto version=e.get("lyrics.version");
            if(version!=s.lyricVersion){
                auto page=version.empty()?std::string{}:e.get("lyrics.lines");
                std::lock_guard guard(s.mutex);
                s.lyricVersion=version;
                s.lyricLines=std::move(page);
            }
            if(!s.lyricLines.empty()){
                info["lyricVersion"]=s.lyricVersion;
                info["lyricShift"]=std::atof(e.get("lyrics.shift").c_str());
                info["rate"]=data.speed;
            }
            info["index"]=e.get("lyrics.index");info["progress"]=std::atof(e.get("lyrics.progress").c_str());
        }
        auto json=info.dump(-1,' ',false,nlohmann::json::error_handler_t::replace);
        std::lock_guard guard(s.mutex);s.state=std::move(json);s.sampledAt=sampledAt;
    }
    void action(Event e){
        auto a=e.target();
        if(a=="9"){e.send("settings");return;}
        if(a=="2"){
            server.reset();requests={};qr.reset();e.send("controller.unsubscribe");scan(e);return;
        }
        if(server&&!hide&&a=="6"){e.send("clipboard.copy",server->address());return;}
        if(server){if(a=="5")hide=!hide;return;}
        if(a=="3"){scan(e);error.clear();}
        if(a=="4"&&!adapters.empty())selected=(selected+1)%adapters.size();
        if(a!="1"||adapters.empty()||(e.get("preview")=="1"&&adapters[selected].link!=pm::lan::Link::Loopback))return;
        try{
            auto next=std::make_unique<Server>();
            next->start(adapters.at(selected),e.get("file.remote.html"));
            qr=qrcodegen::QrCode::encodeText((next->address()+"/#"+next->key).c_str(),qrcodegen::QrCode::Ecc::MEDIUM);
            if(!e.controller())throw std::runtime_error("Timer unavailable");
            server=std::move(next);error.clear();track.clear();hide=connected=false;publishAt=retryArtAt=0;
            lyrics=e.get("setting.lyrics")=="On";
            update(e);
        }catch(...){server.reset();qr.reset();e.send("controller.unsubscribe");error="Cannot open this network. Refresh and try again.";}
    }
    void panel(Event e){
        if(adapters.empty())scan(e);
        const auto& net=adapters.at(selected);
        const int flags=(server?1:0)|(server&&connected?2:0)|(server&&hide?4:0)|
            (net.link==pm::lan::Link::Loopback?8:0)|(adapters.size()>1?16:0);
        if(e.send("pairing","Yada Remote",error,flags)){
            e.send("pairing.network",pm::utf8(net.name),pm::utf8(net.address));
            if(server&&!hide)e.send("pairing.code",server->address(),server->pin);
            return;
        }
        e.send("header","Yada Remote",!server?"Off":connected?"Connected  ·  Remote active":"Waiting for a phone");
        e.tool(9,"Remote settings","settings");
        if(!server){
            e.send("note","Control music from your phone","Connect your phone and PC to the same trusted local network. Start a session, then scan the QR code in your camera app.");
            e.send("status",pm::utf8(net.name),pm::utf8(net.address)+(net.link==pm::lan::Link::Loopback?"   ·   Test on this PC only":"   ·   Local network"));
            if(!error.empty())e.send("status",error);
            e.button(1,"Start remote",true);
            if(adapters.size()>1)e.button(4,"Switch network");
            e.button(3,"Refresh");
            e.send("note","Private networks only","HTTP is unencrypted. Paired devices can search your library and YouTube Music, view covers, control playback and edit your queue. Stop to revoke access.");
        }else{
            e.button(2,"Stop remote",true);e.button(5,hide?"Show code":"Hide code");
            if(!hide){
                e.region("pair",240);
                e.send("status","Scan the QR code or open "+server->address(),"Pairing PIN    "+server->pin+"    ·    Keep this code private.");
            }
            e.send("track.header",e.get("track.title").empty()?"No song selected":e.get("track.title"),e.get("track.artist"));
        }
    }
    void paint(Event e){
        if(!qr||hide)return;
        float w=e.e->width,h=e.e->height;
        int n=qr->getSize();
        float unit=std::floor(std::min(w,h)/(n+8)),edge=(n+8)*unit;
        float x=std::floor((w-edge)/2),y=std::floor((h-edge)/2);
        auto rect=[&](float a,float b,float width,float height,uint32_t ink){
            e.e->draw(e.e->context,nullptr,a,b,width,height,0,ink);
        };
        rect(x,y,edge,edge,0xffffffff);
        for(int row=0;row<n;++row)for(int col=0;col<n;){
            if(!qr->getModule(col,row)){++col;continue;}
            int first=col++;
            while(col<n&&qr->getModule(col,row))++col;
            rect(x+(first+4)*unit,y+(row+4)*unit,(col-first)*unit,unit,0xff10131a);
        }
    }
};
inline void handle(const YadaEventV1* raw){
    Event e{raw};if(!e.valid())return;
    static Remote remote;
    auto event=e.name();
    if(event=="startup"||event=="shutdown")remote={};
    else if(event=="views"){
        e.send("panel.available");e.sidebar("remote","Remote","devices",e.get("panel")=="1");
    }else if(event=="activate"&&e.target()=="remote")e.send("panel.open");
    else if(event=="panel")remote.panel(e);
    else if(event=="panel.action")remote.action(e);
    else if(event=="controller")remote.update(e);
    else if(event=="paint"&&e.target()=="pair")remote.paint(e);
}
}
