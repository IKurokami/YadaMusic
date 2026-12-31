// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/clipboard.h"
#include "plugins/views.h"
#include "plugins/market.h"
#include "plugins/queue_access.h"
#include "art.h"
#include "../../plugins/native/native-visualizer/plugin.inl"
#include "../../plugins/native/native-scrobbler/plugin.inl"
#include "../../plugins/native/native-remote/plugin.inl"

namespace pm::plugins {
// Explicit allowlist. Never include native code discovered on disk or by
// globbing a submission folder. Each specialization has App friendship.
#if YADA_NATIVE_UI_EXAMPLE
#include "../../plugins/native/native-titlebar/plugin.inl"
#endif
#include "module_host.inl"
using Modules=decltype(std::tuple_cat(std::tuple<>{}
#if YADA_NATIVE_UI_EXAMPLE
    ,std::tuple<Native<TitlebarExample>>{}
#endif
));
template<class F> void visit(App& app,Store& store,bool& busy,F callback){
    if(busy||store.safe)return;
    busy=true;
    struct Reset {bool& busy;~Reset(){busy=false;}} reset{busy};
    auto invoke=[&]<class T>(T&){
        auto e=store.find(T::id);
        if(!e||!e->active()||!e->installed.allows("native"))return;
        try{callback.template operator()<T>(app,*e);}
        catch(...){e->error="Native callback failed";e->enabled=false;}
    };
    Modules modules;
    std::apply([&](auto&... mod){(invoke(mod),...);},modules);
}
}
namespace pm {
void App::bindNativePlugins(){
    // Built-in modules use exactly the same event ABI as signed DLLs.
    if(extensions.safe)return;
    auto bind=[&](const char* id,YadaHandlerV1 handle){
        auto entry=extensions.find(id);
        if(!entry||!entry->active()||!entry->installed.digest.empty()||
           entry->installed.source!="built-in"||!entry->installed.allows("native"))return;
        entry->module=std::make_shared<plugins::Module>();
        entry->module->handle=handle;
        entry->module->directory=cfg.root/L"plugin-data"/id;
    };
    bind("native-visualizer",::yada::visualizer::handle);
    bind("native-scrobbler",::yada::scrobbler::handle);
    bind("native-remote",::yada::remote::handle);
}
bool App::nativeAction(Action& action){
    if(action.type==A::Plugin||action.type==A::SettingsSection)return false;
    bool consumed=false;
    plugins::visit(*this,extensions,nativeBusy,[&]<class T>(App& app,const plugins::Entry& e){
        if constexpr(requires(const plugins::views::Element& item){T::click(app,e,item);}){
            if(!consumed&&nativeUI&&invoking)if(auto el=nativeUI->find(invoking);el&&el->present)
                consumed=T::click(app,e,*el);
        }
        if constexpr(requires{T::action(app,e,action);})if(!consumed)consumed=T::action(app,e,action);
    });
    return consumed;
}
void App::nativeMessage(UINT msg,WPARAM w,LPARAM l){
    plugins::visit(*this,extensions,nativeBusy,[&]<class T>(App& app,const plugins::Entry& e){
        if constexpr(requires{T::message(app,e,msg,w,l);})T::message(app,e,msg,w,l);
    });
}
void App::nativeLayout(Rect& bounds){
    plugins::visit(*this,extensions,nativeBusy,[&]<class T>(App& app,const plugins::Entry& e){
        if constexpr(requires{T::layout(app,e,bounds);})T::layout(app,e,bounds);
    });
}
void App::nativeTheme(Theme& colors){
    plugins::visit(*this,extensions,nativeBusy,[&]<class T>(App& app,const plugins::Entry& e){
        if constexpr(requires{T::theme(app,e,colors);})T::theme(app,e,colors);
    });
}
void App::nativeSource(const Track& track,Source& source){
    plugins::visit(*this,extensions,nativeBusy,[&]<class T>(App& app,const plugins::Entry& e){
        if constexpr(requires{T::source(app,e,track,source);})T::source(app,e,track,source);
    });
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
    plugins::visit(*this,extensions,nativeBusy,[&]<class T>(App& app,const plugins::Entry& e){
        if constexpr(requires{T::views(app,e,*nativeUI);})
            nativeUI->configure(T::id,[&](Document& doc){T::views(app,e,doc);});
    });
    plugins::Dynamic::dispatch(*this,"views",{},{},nativeUI.get());
}
void App::nativeActivate(Id key){
    auto doc=nativeUI;
    auto slot=doc?doc->accessory(key):nullptr;
    if(!slot||!slot->interactive||slot->bounds.w<=0)return;
    plugins::visit(*this,extensions,nativeBusy,[&]<class T>(App& app,const plugins::Entry& e){
        if constexpr(requires{T::activate(app,e,std::string_view(slot->id));})
            if(slot->owner==T::id)T::activate(app,e,std::string_view(slot->id));
    });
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
        plugins::visit(*this,extensions,nativeBusy,[&]<class T>(App& app,const plugins::Entry& e){
            const auto& doc=*nativeUI;
            if constexpr(requires{T::inspect(app,e,doc);})T::inspect(app,e,doc);
        });
    }
    plugins::visit(*this,extensions,nativeBusy,[]<class T>(App& app,const plugins::Entry& e){
        if constexpr(requires{T::paint(app,e);})T::paint(app,e);
    });
}
void App::nativeVolume(float& v){
    plugins::visit(*this,extensions,nativeBusy,[&]<class T>(App& app,const plugins::Entry& e){
        if constexpr(requires{T::volume(app,e,v);})T::volume(app,e,v);
    });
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
    plugins::visit(*this,extensions,nativeBusy,[&]<class T>(App& app,const plugins::Entry& e){
        if constexpr(requires{T::event(app,e,event);})T::event(app,e,event);
    });
}
}
