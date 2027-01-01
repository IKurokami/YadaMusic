// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "plugins/runtime.h"
#include <charconv>
#include <cmath>
#include "art.h"
#if YADA_FULL
#include "wing_flight.h"
#endif

namespace pm {
namespace {
constexpr std::string_view pagesById[]={"home","library","liked","playlists","history","settings","lyrics",
    "queue","search","collection","daily","stats","bookmarks","radio","duplicates","music","accounts","remix","osu","plugins"};
plugins::Song metadata(const Track& t){
    auto cut=[](View v){return utf8(v.substr(0,256));};
    return {cut(t.title),cut(t.artist),cut(t.album),cut(t.genre),cut(t.format),t.duration,t.liked};
}
std::optional<double> numeric(std::string_view value){
    double v{};
    auto r=std::from_chars(value.data(),value.data()+value.size(),v);
    if(r.ec!=std::errc{}||r.ptr!=value.data()+value.size()||!std::isfinite(v))return {};
    return v;
}
unsigned liveFields(const plugins::Package& p){
    if(p.api<3)return 0;
    unsigned fields=0;
    if(p.allows("audio.spectrum")||p.allows("audio.beat"))fields|=YADA_AUDIO;
    if(p.allows("track.palette"))fields|=YADA_PALETTE;
    if(p.allows("stats.read"))fields|=YADA_STATS;
    if(p.allows("room.read"))fields|=YADA_ROOM;
    if(p.allows("remix.read"))fields|=YADA_DECKS;
    if(p.allows("playback.loop")||p.allows("playback.speed"))fields|=YADA_TRANSPORT;
    return fields;
}
void currentLyric(plugins::Context& ctx,const Lyrics& lyrics,int offset){
    auto index=lyrics.playhead(ctx.position,offset).anchor;
    if(index<0||size_t(index)>=lyrics.lines.size())return;
    auto& line=lyrics.lines[index];
    ctx.lineIndex=index;ctx.lineTime=line.time;ctx.lineEnd=line.end;
    ctx.line=utf8(View(line.text).substr(0,512));
}
}
struct App::PluginHost {
    Worker worker;
    std::atomic<bool> cancelled{};
    unsigned pending{};
    bool playing{},timer{};
    std::set<std::string> ticking;
    struct Layer {
        plugins::Entry recipient;
        plugins::Result result;
        std::string lastFamily;
        size_t lastTexture{};
        int lastCell{};
        double poseClock{},lastPose{};
    };
    std::vector<std::shared_ptr<Layer>> layers;
    double last{},origin=now();
    unsigned delay{};
    bool drawing{};
    std::set<size_t> loading,unavailable;
    std::map<std::string,size_t> imageKeys;
    std::set<std::string> warmed;
};
void App::pluginStop(plugins::Store* next){
    retireCatalog(next);
    stopPluginLoop();
    if(hwnd)KillTimer(hwnd,plugins::controllerTimer);
    if(hwnd)KillTimer(hwnd,plugins::heartbeatTimer);
    pluginLive={};
    if(nativeEnabled)nativeEvent("shutdown");
    nativeUI.reset();
    nativeEnabled=overlays=false;
    canvas.clearSprites();
#if YADA_FULL
    wing={};
#endif
    pluginPointerKnown=false;pluginButtons=pluginClicks=0;pluginWheel=0;
    if(hwnd)KillTimer(hwnd,plugins::overlayTimer);
    if(auto host=std::exchange(pluginHost,{})){
        if(hwnd)KillTimer(hwnd,plugins::tickTimer);
        host->cancelled=true;
        host->worker.finish(true);
    }
}
void App::pluginsChanged(){
    if(!extensions.ready)return;
    bindNativePlugins();
    applyFonts();
    smartChanged();
    if(extensions.section==plugins::Panel&&!extensions.module(extensions.selected))extensions.section=plugins::Overview;
    bool lua=false;
    for(auto& e:extensions.entries){
        e.commands={};e.title.clear();e.button.clear();e.note.clear();e.accent.reset();e.panelOnly=false;
        if(!e.active()||extensions.safe)continue;
        if(e.installed.allows("native"))nativeEnabled=true;
        else if(e.installed.api>=2)lua=true;
    }
    if(lua){
        pluginHost=std::make_shared<PluginHost>();
        for(auto& e:extensions.entries)if(e.active()&&e.installed.api==3&&e.installed.allows("overlay")){
            auto& layer=pluginHost->layers.emplace_back(std::make_shared<PluginHost::Layer>());
            layer->recipient.installed=e.installed;layer->recipient.enabled=true;
            layer->recipient.options=e.options;layer->recipient.data=e.data;
            if(pluginHost->layers.size()==4)break;
        }
        overlays=!pluginHost->layers.empty();
        if(overlays){pluginMotionAt=now();overlayFrame();}
    }
    panel.to(sidePlayer(dest.page));
    cachedFrame=false;previewReady=false;
    for(auto& page:backstack){page.preview.Reset();page.redrawPreview=true;}
    updateTheme();
    pluginEvent("startup");
#if YADA_FULL
    if(pulse.enabled&&!extensions.active("native-osu"))disableOsu();
    else if(pulse.enabled&&!pulse.indexed&&!pulse.restoringQueue&&pulse.session.contains(current))scanOsu();
#endif
}
bool App::pluginImage(const plugins::Package& p,const std::string& name,Rect box,float radius){
    if(!p.bundle)return false;
    auto it=p.bundle->images.find(name);
    if(it==p.bundle->images.end())return false;
    auto key=std::hash<std::string>{}(it->second)^0xa04ef8c07129ba83ull;
    if(!canvas.imageSize(key)){
        auto pixels=decodeArtwork(it->second,1024);
        if(pixels.data.empty())return false;
        canvas.upload(key,std::move(pixels),1024);
    }
    return canvas.image(key,box,radius);
}
void App::overlayFrame(){
    auto host=pluginHost;
    if(!host||!overlays||closing)return;
    bool suspended=displayActivity.asleep()||IsIconic(hwnd)||canvas.occluded||(!cfg.hidden&&!IsWindowVisible(hwnd))
        ||extensions.busy||guide.active||modal||pulse.active();
    auto stamp=now();
    // Live motion rides the same presentation clock as the player. A slow
    // timer keeps sleeping poses and occlusion recovery off the hot path.
    const bool chase=!suspended&&!reduce&&stamp-pluginMotionAt<1.25;
    unsigned delay=suspended?500u:reduce?100u:chase?100u:stamp-pluginMotionAt>7.?120u:40u;
    if(host->delay!=delay){
        host->delay=SetTimer(hwnd,plugins::overlayTimer,delay,nullptr)?delay:0;
    }
    if(chase)moving=true;
    if(suspended||host->drawing||canvas.w()<1||canvas.h()<1)return;
    if(chase&&stamp-host->last<.002)return;
    plugins::Context ctx;
    ctx.event="frame";ctx.dark=dark;ctx.full=fullEdition;ctx.reduced=reduce;
    ctx.page=pagesById[size_t(dest.page)];
#if YADA_FULL
    ctx.pausedOverlay=wing.refreshing;
#endif
    ctx.playing=playing;ctx.position=position;ctx.duration=length;ctx.focused=GetForegroundWindow()==hwnd;
    ctx.normalized=fx.normalize;ctx.volume=volume;ctx.muted=muted;ctx.apple=canvas.bigSur;
    ctx.glass=glassEnabled;ctx.guest=together.guest();ctx.room=ctx.guest||together.hosting;
    unsigned fields=0;
    for(auto& layer:host->layers){
        auto& p=layer->recipient.installed;
        if(!extensions.active(p.id))continue;
        fields|=liveFields(p);
        if(p.allows("lyrics.read"))currentLyric(ctx,lyrics,active()?active()->offset:0);
    }
    if(fields)ctx.live=pluginSnapshot(fields);
    auto& f=ctx.frame;f.w=canvas.w();f.h=canvas.h();
    f.time=stamp-host->origin;f.dt=std::clamp(stamp-host->last,.001,.15);host->last=stamp;
    f.x=pluginPointerKnown?pluginX:mx;f.y=pluginPointerKnown?pluginY:my;
    f.inside=f.x>=0&&f.y>=0&&f.x<f.w&&f.y<f.h;
    f.pressed=f.inside?pluginButtons:0;f.click=std::exchange(pluginClicks,0u);f.wheel=pluginWheel/WHEEL_DELTA;
    pluginWheel%=WHEEL_DELTA;
    if(f.click){
        f.clickX=pluginClickX;f.clickY=pluginClickY;
        if(f.clickX<0||f.clickY<0||f.clickX>=f.w||f.clickY>=f.h)f.click=0;
    }
    if(f.click||f.pressed)pluginMotionAt=stamp;
    if(pluginStage.w>0){
        f.stageX=pluginStage.cx();f.stageY=pluginStage.cy();
        f.stageWidth=pluginStage.w;f.stageHeight=pluginStage.h;
    }
    host->drawing=true;
    host->worker.enqueue([this,weak=std::weak_ptr(host),stageId=extensions.selected,ctx=std::move(ctx)]()mutable{
        auto lock=weak.lock();if(!lock)return;
        std::vector<plugins::Result> frames;
        double stageWidth=ctx.frame.stageWidth;
        for(auto& layer:lock->layers){
            if(lock->cancelled)return;
            ctx.frame.memory=layer->result.memory;
            ctx.frame.stageWidth=layer->recipient.installed.id==stageId?stageWidth:0;
            frames.push_back(plugins::run(layer->recipient,ctx));
        }
        post([this,weak,frames=std::move(frames)]()mutable{
            auto h=weak.lock();if(!h||h!=pluginHost)return;
            h->drawing=false;
            bool live=false;
            for(size_t i=0;i<frames.size();++i){
                auto& layer=*h->layers[i];
                auto e=extensions.find(layer.recipient.installed.id);
                if(!e||!e->active()){layer.recipient.enabled=false;continue;}
                layer.result=std::move(frames[i]);
                if(!layer.result.error.empty()){
                    e->error=layer.result.error;e->enabled=layer.recipient.enabled=false;
                }else{
                    live=true;
                    // An orbit can outlast the last mouse event. Renew the
                    // presentation clock only for frames still in motion.
                    if(!reduce&&std::ranges::any_of(layer.result.strokes,[](const auto& s){return s.animating;}))
                        pluginMotionAt=now();
                }
            }
            if(!live){overlays=false;KillTimer(hwnd,plugins::overlayTimer);}
            if(!moving||!live||reduce||now()-pluginMotionAt>=1.25)request();
        },DuringClose::Discard,false);
    });
}
void App::paintPlugins(){
    if(!pluginHost||modal||guide.active||pulse.active()||previewScope)return;
#if YADA_FULL
    if(!wing.refreshing&&wing.joined)pluginMotionAt=clock;
#endif
    if(!reduce&&now()-pluginMotionAt<1.25)overlayFrame();
#if YADA_FULL
    wing.present=false;
#endif
    for(auto& layer:pluginHost->layers){
        auto& p=layer->recipient.installed;
        auto e=extensions.find(p.id);
        if(!e||!e->active())continue;
        for(auto& s:layer->result.strokes){
            auto color=Color::rgb(s.color).alpha(s.alpha);
            if(s.kind==plugins::Stroke::Model){
#if YADA_FULL
                if(!wing.present&&std::string_view(s.image)=="b2"){
                    wing.present=true;
                    float phase=wing.refreshing?pullRefresh.phase(clock):-1.f;
                    float reveal=wing.refreshing?pullRefresh.drop.unit():1.f;
                    float roll=s.index==1?6.2831853f*s.phase:s.index==2?-6.2831853f*s.phase:0.f;
                    auto point=wing.fly({s.x,s.y,s.w,s.h,s.r+roll},clock,phase,reveal);
                    if(wing.departed)moving=true;
                    // Keep pitch and roll still at low repaint rates when parked.
                    if(!reduce&&(s.animating||wing.refreshing||wing.departed))
                        layer->poseClock+=std::clamp(clock-layer->lastPose,0.,.075);
                    layer->lastPose=clock;
                    canvas.aircraft(point.x,point.y,point.scale,point.turn,point.bank,
                        float(std::fmod(layer->poseClock,628.3185307179586)),reveal,phase,s.alpha);
                }
#endif
            }else if(s.kind==plugins::Stroke::Line)canvas.line(s.x,s.y,s.w,s.h,s.r,color);
            else if(s.w>0&&s.h>0){
                Rect box{s.x,s.y,s.w,s.h};
                if(s.kind==plugins::Stroke::Sprite){
                    const std::string name=s.image;
                    if(!p.bundle||name.size()<5||name.size()>52||!name.ends_with(".png")||
                       name.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-")<name.size()-4)continue;
                    if(!p.bundle->images.contains(name)&&!p.allows("local.textures"))continue;
                    auto load=[&](const std::string& file){
                        auto tag=p.id+"/"+p.version+"/"+file;
                        auto& host=*pluginHost;
                        if(host.imageKeys.size()>=512&&!host.imageKeys.contains(tag))return size_t{};
                        auto key=host.imageKeys.try_emplace(tag,host.imageKeys.size()+1).first->second;
                        if(canvas.hasSprite(key)||host.unavailable.contains(key)||host.loading.size()>=3||
                           !host.loading.insert(key).second)return key;
                        files.enqueue([this,weak=std::weak_ptr(pluginHost),data=p.bundle,id=p.id,key,file]{
                            if(weak.expired())return;
                            Pixels pixels;
                            try{
                                auto image=data->images.find(file);
                                if(image!=data->images.end())pixels=decodeArtwork(image->second,1024);
                                else{
                                    auto path=exeDir()/L"assets"/L"plugins"/wide(id)/wide(file);
                                    auto bytes=plugins::read(path,2u<<20);
                                    if(bytes.starts_with("\x89PNG\r\n\x1a\n"))pixels=decodeArtwork(bytes,1024);
                                }
                            }catch(...){}
                            post([this,weak,key,pixels=std::move(pixels)]()mutable{
                                auto h=weak.lock();if(!h||h!=pluginHost)return;
                                h->loading.erase(key);
                                if(pixels.data.empty())h->unavailable.insert(key);
                                else canvas.uploadSprite(key,std::move(pixels));
                                if(!moving)request();
                            });
                        });
                        return key;
                    };
                    auto key=load(name);
                    bool drawn=canvas.sprite(key,box,s.cols,s.rows,s.index,s.alpha);
                    const auto separator=name.find('-');
                    const bool sequence=separator!=std::string::npos&&name.find('-',separator+1)!=std::string::npos;
                    if(sequence&&drawn){
                        layer->lastFamily=name.substr(0,separator);
                        layer->lastTexture=key;layer->lastCell=s.index;
                    }
                    // Directional local sheets use <family>0..7.png. While a turn
                    // decodes, hold the nearest facing of this exact family only.
                    if(key&&p.allows("local.textures")&&!p.bundle->images.contains(name)&&name.size()>5){
                        size_t pos=name.size()-5;
                        int facing=name[pos]-'0';
                        if(facing>=0&&facing<8){
                            auto adjacent=name;
                            auto family=p.id+"/"+name.substr(0,pos);
                            auto& host=*pluginHost;
                            bool warm=host.warmed.contains(family);
                            if(warm&&drawn)continue;
                            // Only prefetch once. Several overlays may share the
                            // budget, so don't reload evicted views on every frame.
                            bool ready=true;
                            for(int delta:{1,7,2,6,3,5,4}){
                                adjacent[pos]=char('0'+(facing+delta)%8);
                                size_t other{};
                                if(warm){
                                    auto it=host.imageKeys.find(p.id+"/"+p.version+"/"+adjacent);
                                    if(it==host.imageKeys.end())continue;
                                    other=it->second;
                                }else{
                                    other=load(adjacent);
                                    if(other&&!canvas.hasSprite(other)&&!host.loading.contains(other)&&
                                       !host.unavailable.contains(other))ready=false;
                                }
                                if(!drawn)drawn=canvas.sprite(other,box,s.cols,s.rows,s.index,s.alpha);
                            }
                            if(!warm&&ready)host.warmed.insert(family);
                            if(!drawn&&sequence&&layer->lastTexture&&name.substr(0,separator)==layer->lastFamily)
                                canvas.sprite(layer->lastTexture,box,s.cols,s.rows,layer->lastCell,s.alpha);
                        }
                    }
                }else if(s.kind==plugins::Stroke::Image)pluginImage(p,s.image,box,s.r);
                else canvas.box(box,std::min({s.r,s.w*.5f,s.h*.5f}),color);
            }
        }
    }
}
void App::pluginTick(){
    if(!pluginHost||!playing||displayActivity.asleep())return;
    pluginEvent("tick");
}
void App::pluginCommand(size_t i){
    if(!pluginHost||extensions.busy||i>=extensions.entries.size()||modal||guide.active)return;
    auto& e=extensions.entries[i];
    if(e.active()&&!e.button.empty())pluginEvent("command",e.installed.id);
}
void App::pluginEvent(std::string_view event,std::string_view target,unsigned command){
    if(event=="track"||(event=="room"&&together.guest()))stopPluginLoop();
    if(event=="track"||event=="liked")pluginLive.statsUntil=0;
    if(!loaded||closing||extensions.safe)return;
    auto host=pluginHost;
    if(nativeEnabled)nativeEvent(event);
    if(event=="playback"&&host&&host->playing==playing)return;
    if(!host||extensions.busy)return;
    host->playing=playing;
    if(!playing&&host->timer){KillTimer(hwnd,plugins::tickTimer);host->timer=false;}
    if(playing&&!host->timer&&!host->ticking.empty())
        host->timer=SetCoalescableTimer(hwnd,plugins::tickTimer,1000,nullptr,100)!=0;
    if(host->pending>=8){
        if(event=="command")showToast(L"Plugin busy · try again");
        return;
    }
    bool playlistRead=false,queueRead=false,libraryRead=false,lyricsRead=false,trackRead=false;
    unsigned fields=0;
    std::vector<plugins::Entry> recipients;
    for(auto& e:extensions.entries){
        auto& p=e.installed;
        if(!e.active()||p.api<2||p.allows("native")||(!target.empty()&&target!=p.id))continue;
        if(event=="tick"&&!host->ticking.contains(p.id))continue;
        if((event=="focus"||event=="blur"||event=="resize")&&!p.allows("window.read"))continue;
        if((event=="audio"||event=="volume")&&!p.allows("audio"))continue;
        if(event=="queue"&&!p.allows("queue.read"))continue;
        if(event=="playlists"&&!p.allows("playlists.read"))continue;
        if(event=="room"&&!p.allows("room.read"))continue;
        if(event=="remix"&&!p.allows("remix.read"))continue;
        if((event=="seek"||event=="liked")&&!p.allows("track.read"))continue;
        if(event!="command"&&event!="startup"&&event!="tick"){
            if(p.bundle&&!p.bundle->events.empty()){
                if(!p.bundle->events.contains(std::string(event)))continue;
            }else if(event!="page"&&event!="track"&&event!="lyrics"&&event!="playback")continue;
        }
        playlistRead|=p.allows("playlists.read");
        fields|=liveFields(p);
        queueRead|=p.allows("queue.read");libraryRead|=p.allows("library.read");
        lyricsRead|=p.allows("lyrics.read");trackRead|=p.allows("track.read");
        auto& copy=recipients.emplace_back();
        copy.installed.api=p.api;copy.installed.id=p.id;copy.installed.edition=p.edition;
        copy.installed.permissions=p.permissions;copy.installed.options=p.options;
        copy.installed.source=p.source;copy.installed.bundle=p.bundle;
        copy.options=e.options;copy.enabled=true;copy.data=e.data;
    }
    if(recipients.empty())return;
    plugins::Context ctx;
    if(fields)ctx.live=pluginSnapshot(fields);
    ctx.command=command;ctx.frame.w=canvas.w();ctx.frame.h=canvas.h();
    ctx.apple=canvas.bigSur;ctx.glass=glassEnabled;ctx.focused=GetForegroundWindow()==hwnd;
    ctx.guest=together.guest();ctx.room=ctx.guest||together.hosting;ctx.muted=muted;ctx.repeat=playback.repeat;
    if(playlistRead)for(auto& [name,ids]:lists){
        if(ctx.playlists.size()>=128)break;
        ctx.playlists.emplace_back(utf8(View(name).substr(0,256)),ids.size());
    }
    ctx.event=event;ctx.playing=playing;ctx.position=position;ctx.duration=length;
    ctx.full=fullEdition;ctx.dark=dark;ctx.reduced=reduce;ctx.normalized=fx.normalize;
    static_assert(std::size(pagesById)==size_t(Page::Plugins)+1);
    ctx.page=pagesById[size_t(dest.page)];ctx.volume=volume;
    if(trackRead)if(auto t=active())ctx.track=metadata(*t);
    if(lyricsRead){
        currentLyric(ctx,lyrics,active()?active()->offset:0);
        for(auto& l:lyrics.lines){
            if(ctx.lyrics.size()>=128)break;
            ctx.lyrics.emplace_back(l.time,utf8(View(l.text).substr(0,512)));
        }
    }
    if(queueRead){
        ctx.cursor=playback.cursor;ctx.total=playback.queue.size();
        for(size_t i=0;i<std::min<size_t>(ctx.total,64);++i){
            if(auto t=song(playback.queue[i]))ctx.queue.push_back(metadata(*t));
            else ctx.queue.emplace_back();
        }
    }
    Ids libraryIds;
    if(libraryRead){
        ctx.libraryCount=all.size();
        for(auto id:all){
            if(ctx.library.size()>=64)break;
            if(auto t=song(id)){ctx.library.push_back(metadata(*t));libraryIds.push_back(id);}
        }
    }
    ++host->pending;
    host->worker.enqueue([this,weak=std::weak_ptr(host),track=current,libraryIds=std::move(libraryIds),ctx=std::move(ctx),recipients=std::move(recipients)]{
        std::vector<std::pair<std::string,plugins::Result>> results;
        for(auto& e:recipients){
            auto currentHost=weak.lock();
            if(closing||!currentHost||currentHost->cancelled)return;
            results.emplace_back(e.installed.id,plugins::run(e,ctx));
        }
        post([this,weak,track,libraryIds,results=std::move(results),event=ctx.event]()mutable{
            auto host=weak.lock();if(!host||host!=pluginHost)return;
            --host->pending;
            if(closing||extensions.busy||track!=current)return;
            bool paletteChanged=false,saveData=false;
            for(auto& [id,result]:results){
                auto e=extensions.find(id);if(!e||!e->active())continue;
                if(!result.error.empty()){
                    e->error=result.error;e->enabled=false;e->button.clear();host->ticking.erase(id);
                    paletteChanged|=e->accent.has_value();continue;
                }
                bool acted=false;
                for(auto& [k,v]:result.outputs){
                    if(k=="title")e->title=wide(v).substr(0,120);
                    else if(k.size()==7&&k.starts_with("button"))e->commands[k.back()-'1']=wide(v).substr(0,80);
                    else if(k=="button")e->button=wide(v).substr(0,80);
                    else if(k=="note")e->note=wide(v).substr(0,300);
                    else if(k=="toast"&&event!="tick")showToast(wide(v).substr(0,120));
                    else if(k=="timer"){
                        if(v=="on")host->ticking.insert(id);else host->ticking.erase(id);
                    }else if(k=="save"&&event=="command"&&v!=e->data){e->data=v;saveData=true;}
                    else if(k=="accent"&&event!="theme"&&v.size()==7&&v[0]=='#'){
                        unsigned value{};
                        auto parsed=std::from_chars(v.data()+1,v.data()+7,value,16);
                        if(parsed.ec==std::errc{}&&parsed.ptr==v.data()+7&&value!=e->accent){
                            e->accent=value;paletteChanged=true;
                        }
                    }else if(event=="command"&&!acted&&!modal&&!guide.active&&!together.guest()&&!pulse.active()){
                        acted=true;
                        auto n=numeric(v);
                        if(k=="like"&&current)action({A::Like,current});
                        else if(k=="bookmark"&&current)addBookmark();
                        else if((k=="playLibrary"||k=="queueLibrary"||k=="nextLibrary")&&n&&*n>=1&&*n<=libraryIds.size()&&*n==std::floor(*n)){
                            auto songId=libraryIds[size_t(*n)-1];
                            if(available(songId)){
                                if(k=="playLibrary")start({songId});
                                else queueCollection({songId},k=="nextLibrary");
                            }
                        }else if(k=="play"&&current&&!playing)play();
                        else if(k=="pause"&&playing)play();
                        else if(k=="next")skip(1);
                        else if(k=="previous")skip(-1);
                        else if(k=="seek"&&n)seek(*n);
                        else if(k=="speed"||k=="loop"||k=="deck")pluginControl(id,k,v);
                        else if(k=="volume"&&n)setVolume(float(std::clamp(*n,0.,1.)));
                        else if(k=="normalize"&&(v=="on"||v=="off")){fx.normalize=v=="on";applyFx();}
                        else if(k=="shuffle")action(A::Shuffle);
                        else if(k=="repeat")action(A::Repeat);
                        else if(k=="jump"&&n&&*n>=1&&*n<=playback.queue.size()&&*n==std::floor(*n))
                            moveTo(size_t(*n)-1);
                        else if(k=="navigate"){
                            for(auto page:{Page::Home,Page::Library,Page::Liked,Page::Playlists,Page::History,
                                Page::Queue,Page::Lyrics,Page::Stats,Page::Bookmarks,Page::Remix,Page::Settings})
                                if(v==pagesById[size_t(page)]&&(page!=Page::Remix||fullEdition)){go(page);break;}
                        }
                    }
                }
            }
            if(saveData&&!cfg.preview){
                auto data=extensions.snapshot();
                files.enqueue([this,data=std::move(data)]{
                    try{plugins::save(cfg.root/L"plugins.json",data);}
                    catch(...){post([this]{showToast(L"Could not save plugin data");});}
                });
            }
            if(host->timer&&host->ticking.empty()){KillTimer(hwnd,plugins::tickTimer);host->timer=false;}
            if(!host->timer&&playing&&!host->ticking.empty())
                host->timer=SetCoalescableTimer(hwnd,plugins::tickTimer,1000,nullptr,100)!=0;
            if(paletteChanged)updateTheme();
            request();
        });
    });
}
void App::pluginPanel(float x,float& y,float w){
    if(!pluginHost)return;
    for(size_t i=0;i<extensions.entries.size();++i){
        auto& e=extensions.entries[i];
        if(!e.active()||(e.title.empty()&&e.button.empty()&&e.note.empty()))continue;
        const float h=e.note.empty()?54.f:72.f;
        Rect card{x,y,w,h};y+=h+6;
        if(screen(card).intersect(scroller).h<=0)continue;
        canvas.box(card,canvas.bigSur?11.f:22.f,theme.tint);
        const float buttonW=e.button.empty()?0:std::min(170.f,w*.44f);
        canvas.text(e.title.empty()?wide(e.installed.name):e.title,{x+14,card.y+5,w-buttonW-36,44},
            15,theme.onTint,690);
        if(!e.note.empty())canvas.text(e.note,{x+14,card.y+36,w-buttonW-36,24},13,theme.onTint.alpha(.8f));
        if(buttonW)pill({A::Plugin,plugins::Command,int(i)},{card.r()-buttonW-9,card.cy()-18,buttonW,36},
            0,e.button,theme.accent,theme.onAccent,true,13);
    }
}
}
