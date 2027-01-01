// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/clipboard.h"
#include "plugins/views.h"
#include "plugins/market.h"
#include "plugins/queue_access.h"
#include "art.h"
#include "spotify_views.inl"

namespace pm::plugins {
#include "module_host.inl"
}
namespace pm {
void App::bindNativePlugins(){
    if(auto module=extensions.module("native-spotify");module&&module->request&&module->cancel){
        if(!spotify.client||spotify.client->module!=module)
            spotify.client=std::make_shared<spotifyui::Client>(std::move(module),operations.get_token());
    }
}
void App::retireCatalog(plugins::Store* next){
    if(!spotify.client)return;
    if(next&&next->module("native-spotify")==spotify.client->module)return;
    spotify.client->lifetime.request_stop();
    spotify={};
    spotifyui::resetViews();
    auto reset=[&](Destination& page){
        if(!page.music||!page.music->query.source.id.starts_with(L"sp:"))return;
        if(&page==&dest)pageRequest.request_stop();
        auto& item=*page.music;
        item.busy=false;item.replacing=false;item.received=false;
        item.result=std::make_shared<yt::Result>();
        item.shelves.clear();item.completed.clear();item.index();
        item.error=L"Enable the Spotify plugin to open this item.";
    };
    reset(dest);
    for(auto& page:backstack)reset(page);
}
void App::nativePrepare(){
    using namespace plugins::views;
    static constexpr Name pageNames[]={"home","library","liked","playlists","history","settings","lyrics",
        "queue","search","collection","daily","stats","bookmarks","radio","duplicates","music","accounts","remix","osu","plugins"};
    static_assert(std::size(pageNames)==size_t(Page::Plugins)+1);
    nativeUI=std::make_shared<Document>(canvas.w(),canvas.h(),pageNames[size_t(dest.page)],canvas.bigSur);
    nativeUI->failed=[this](Name owner){
        if(auto e=extensions.find(owner)){
            e->error="Native view failed";e->enabled=false;
            request();
        }
    };
    nativeUI->region("titlebar").bounds={0,0,canvas.w(),TitleBar::musicTop};
    nativeUI->region("sidebar").bounds={0,0,rail::width(canvas.w(),canvas.bigSur),canvas.h()};
    plugins::Dynamic::dispatch(*this,"views",{},{},nativeUI.get());
}
void App::nativeActivate(Id key){
    auto doc=nativeUI;
    auto slot=doc?doc->accessory(key):nullptr;
    if(!slot||!slot->interactive||slot->bounds.w<=0)return;
    plugins::Dynamic::dispatch(*this,"activate",slot->owner,slot->id);
    request();
}
void App::nativePaint(){
    if(nativeUI){
        nativeUI->region("island").bounds=island.shell;
        nativeUI->region("page").bounds=mainRect;
        nativeUI->region("player").bounds=playerRect;
        nativeUI->beginVisibility();
        for(auto n:visible)if(auto el=nativeUI->find(n->key)){
            el->present=n->bounds.w>0&&n->bounds.h>0;
            el->bounds=n->bounds;el->disabled=n->disabled;el->text=n->label;
            if(n->range){el->tag="slider";el->value=n->value;el->minimum=n->lo;el->maximum=n->hi;}
            else if(n->edit)el->tag="field";
        }
        plugins::Dynamic::dispatch(*this,"inspect",{},{},nativeUI.get());
    }
}
std::vector<plugins::PanelItem> App::nativePanel(const std::string& owner,int slot){
    std::vector<plugins::PanelItem> result;
    plugins::Dynamic::dispatch(*this,slot<0?"panel":"panel.action",owner,
        slot<0?std::string{}:std::to_string(slot),nullptr,nullptr,&result);
    return result;
}
void App::nativeRegion(const std::string& owner,View name,Rect bounds){
    if(previewScope||name.empty()||bounds.w<=0||bounds.h<=0)return;
    plugins::views::Element el;
    el.id=utf8(name);el.bounds=screen(bounds);el.tag="region";
    plugins::views::Paint paint{canvas,theme,el,bounds,clock,0,0,reduce};
    canvas.clip(bounds);
    plugins::Dynamic::dispatch(*this,"paint",owner,el.id,nullptr,&paint);
    canvas.unclip();
    moving|=paint.animate&&!reduce;
}
void App::nativeEvent(std::string_view event){
    plugins::Dynamic::dispatch(*this,std::string(event));
}
}
