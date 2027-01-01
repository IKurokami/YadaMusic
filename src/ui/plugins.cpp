// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "http.h"
#include "plugins/market.h"
#include "plugins/studio.h"

namespace pm {
namespace {
constexpr View projectURL=L"https://github.com/IKurokami/YadaMusic";
}
void App::pluginAction(Action a){
    using namespace plugins;
    auto& s=extensions;
    auto op=Operation(a.arg);
    if(!s.ready){
        if(s.busy||!loaded)return;
        s.busy=true;
        files.enqueue([this]{
            plugins::Store state;state.load(cfg.root,cfg.safePlugins);
            post([this,state=std::move(state)]()mutable{
                if(dest.page==Page::Plugins)if(auto e=state.find(extensions.selected)){
                    state.selected=extensions.selected;
                    if(e->installed)state.section=Preferences;
                }
                extensions=std::move(state);pluginsChanged();
            });
        });
        return;
    }
    if(s.busy){showToast(L"Please wait for the current change");return;}
    if(op==Smart){smartAction(a.slot);return;}
    if(op==plugins::Studio||op==EditCopy){
        if(s.safe||cfg.preview){showToast(L"Studio is unavailable in safe mode or preview");return;}
        if(op==EditCopy){
            auto row=s.find(s.selected);
            if(!row||!row->display().object.empty()){showToast(L"Download this plugin to edit a local copy");return;}
        }
        auto item=op==EditCopy?s.find(s.selected):nullptr;
        try{
            studio::open(hwnd,cfg.root/L"PluginProjects",item?&item->display():nullptr,
                [this](std::string id,Entry preview)->Str{
                    auto& store=extensions;
                    if(closing||store.safe||store.busy||nativeBusy)return L"Player busy. Try again.";
                    auto old=store.find(id);
                    if(store.blocked.contains(id)||(old&&!old->development))return L"Choose another project ID.";
                    bool run=preview.active(),installing=!preview.localBuild.empty();
                    bool saved=old&&!old->localBuild.empty();
                    if(!run&&!old)return L"This project is not running.";
                    if(!old&&std::ranges::count_if(store.entries,[](auto& row){return bool(row.installed);})>=32)
                        return L"Remove another plugin first. The player supports 32 installed plugins.";
                    if(old&&run){
                        preview.options=old->options;preview.data=old->data;
                        if(!installing)preview.localBuild=old->localBuild;
                    }
                    pluginStop(&store);
                    if(!run&&saved){old->enabled=false;old->module.reset();}
                    else if(!run)store.entries.erase(store.entries.begin()+(old-store.entries.data()));
                    else if(old)*old=std::move(preview);
                    else store.entries.push_back(std::move(preview));
                    store.selected.clear();store.confirm=Cancel;store.filter=Installed;store.section=Overview;
                    store.category.clear();settingsQuery.clear();scroll.jump(0);
                    pluginsChanged();
                    if(run){
                        auto added=store.find(id);
                        if(!added||!added->active())return L"Plugin startup failed. Check Installed for details.";
                        if(added->module){store.selected=id;store.section=Panel;}
                    }
                    if(installing||(!run&&saved)){
                        auto snapshot=store.snapshot();
                        files.enqueue([this,data=std::move(snapshot)]{
                            try{plugins::save(cfg.root/L"plugins.json",data);}
                            catch(...){post([this]{showToast(L"Could not save local plugin installation");});}
                        });
                    }
                    request();
                    if(installing)return L"Installed locally. Manage this build in Plugins > Installed.";
                    if(!run)return saved?L"Local plugin stopped and disabled. Source files kept.":L"Preview stopped. Source files kept.";
                    return L"Running in YadaMusic. Check Plugins > Installed. Stop or rebuild at any time.";
                });
        }catch(const std::exception& e){messageError(wide(e.what()));}
        return;
    }
    auto open=[&](Str url){openExternal(std::move(url),L"Could not open GitHub");};
    if(op==plugins::Command){if(a.slot>=0)pluginCommand(size_t(a.slot));return;}
    if(op==Submit)return open(Str(projectURL)+L"/blob/plugin-store/docs/DEVELOPMENT.md");
    if(op==plugins::Refresh){
        s.busy=true;s.status=L"Checking the community catalog…";
        network.enqueue([this,copy=s,stop=operations.get_token()]()mutable{
            try{
                copy.refresh(cfg.root,stop);
                if(stop.stop_requested())return;
                post([this,copy=std::move(copy)]()mutable{
                    pluginStop(&copy);extensions=std::move(copy);extensions.busy=false;
                    pluginsChanged();
                });
            }catch(...){post([this]{
                extensions.busy=false;extensions.status=L"Could not refresh · using last saved catalog";
            });}
        });
        request();return;
    }
    if(s.selected.empty()&&(op==Details||op==Panel||op==Install||op==Preferences||op==Toggle)){
        storeMotionState.listScroll=std::max(0.f,scroll.get());
        storeMotionState.listSaved=true;
    }
    if(s.selected.empty()&&(op==Install||op==Panel||op==Preferences||op==Toggle)){
        if(a.slot<0||size_t(a.slot)>=s.entries.size()||s.safe)return;
        auto& target=s.entries[a.slot];
        if(target.blocked||!target.display().compatible())return;
        if(op==Toggle&&(!target.installed||target.enabled))return;
        s.selected=target.display().id;s.confirm=Cancel;s.section=Overview;
        s.file=s.sheet=s.gallery=0;s.collapsed=0;
        scroll.jump(0);
    }
    if(op==Code||op==Details)pluginTreeScroll.reset();
    if(op==Tree){
        if(a.slot>=0&&a.slot<4)s.collapsed^=1u<<a.slot;
        request();return;
    }
    if(op==Category){
        if(a.slot<0||size_t(a.slot)>=s.entries.size())return;
        auto key=s.entries[a.slot].display().category;
        s.category=s.category==key?"":key;scroll.jump(0);request();return;
    }
    if(op==Browse||op==Updates||op==Installed||op==Categories){
        if(s.filter!=op||op==Browse)s.category.clear();
        settingsQuery.clear();
        s.filter=op;s.selected.clear();s.section=Overview;s.confirm=Cancel;
    }else if(op==Cancel)s.confirm=Cancel;
    else if(op==Details){
        if(a.slot<0||size_t(a.slot)>=s.entries.size())return;
        s.selected=s.entries[a.slot].display().id;s.confirm=Cancel;
        s.section=Overview;s.file=s.sheet=s.gallery=0;s.collapsed=0;
    }else{
        auto e=s.find(s.selected);
        if(!e&&op!=AllOff)return;
        if(op==OpenFont||op==PickFont){
            if(!e||s.safe||e->blocked||e->installed.id!="native-fonts"||s.section!=Preferences)return;
            auto& picker=fontPicker;
            int index=op==OpenFont?a.slot:picker.option;
            if(index<0||size_t(index)>=e->installed.options.size())return;
            const auto& option=e->installed.options[index];
            if(option.kind!="font")return;
            canvas.loadSystemFamilies();
            if(op==OpenFont){
                picker={};
                picker.option=index;
                picker.current=std::max(0,-1-canvas.installedFace(wide(e->option(option))));
                show(Dialog::FontPicker);
                fontChoices();
                focusField();
                return;
            }
            if(dialog()!=Dialog::FontPicker||a.slot<0||size_t(a.slot)>canvas.systemFamilies.size())return;
            hide(true);
            if(a.slot==picker.current&&(!e->options.contains(option.key)||a.slot))return;
            s.draft=a.slot?canvas.systemFamilies[a.slot-1]:Str{};
            op=SaveField;a.slot=index;
        }
        if(op==Overview||op==Preferences||op==Docs||op==Code||op==plugins::File||op==PreviousFile||op==NextFile||op==Gallery){
            if(op==plugins::File){s.file=a.slot;s.sheet=0;}
            else if(op==Gallery)s.gallery=a.slot;
            else if(op==PreviousFile||op==NextFile)s.sheet=std::max(0,s.sheet+(op==NextFile?1:-1));
            else {s.section=op;s.file=s.sheet=0;}
            s.confirm=Cancel;
            if(op!=Gallery)scroll.jump(0);
            request();return;
        }
        if(op==Panel&&e->active()&&e->panelOnly&&!s.safe){
            s.section=Panel;s.confirm=Cancel;scroll.jump(0);request();return;
        }
        if(op==PanelAction){
            if(e->active()&&e->module&&!s.safe&&s.section==Panel&&a.slot>0){
                nativePanel(e->installed.id,a.slot);
                request();
            }
            return;
        }
        if(op==RunCommand){
            if(a.slot>=1&&a.slot<=8&&!s.safe&&e->active()&&!e->commands[a.slot-1].empty()&&!modal&&!guide.active)
                pluginEvent("command",e->installed.id,unsigned(a.slot));
            return;
        }
        if(op==StationPlay){
            if(!e->active()||s.safe||!e->installed.bundle||!e->installed.allows("music.source")||
                together.guest()||pulse.active()||a.slot<0||size_t(a.slot)>=e->installed.bundle->stations.size())return;
            auto& row=e->installed.bundle->stations[a.slot];
            auto path=wide(row.url);auto id=stableId(path);
            auto [it,fresh]=tracks.try_emplace(id);
            auto& t=it->second;
            if(!fresh&&t.path!=path)return;
            if(fresh){
                t.path=path;t.id=id;t.title=wide(row.title);t.artist=wide(e->installed.name);t.format=L"Stream";
                t.prepare();marks.available(id,true);saveTrack(id);
            }
            start({id});return;
        }
        if(op==Report)return open(Str(projectURL)+L"/issues/new?title=Plugin%20"+wide(s.selected));
        if(op==plugins::Source){
            auto& p=s.confirm==Rollback?e->prior:e->display();
            if(p.review==0)return open(Str(projectURL)+(p.allows("native")?
                L"/tree/plugin-store/plugins/native/":L"/tree/plugin-store/plugins/entries/")+wide(p.id));
            if(p.review<0)return;
            if(p.review)return open(Str(projectURL)+L"/pull/"+std::to_wstring(p.review)+L"/files");
            return open(Str(projectURL)+L"/tree/main/plugins/entries/"+wide(p.id));
        }
        if(op==Install||op==Rollback||op==Remove){s.confirm=op;}
        else{
            if(op==Confirm){op=s.confirm;s.confirm=Cancel;}
            if(op==Cancel||!s.ready||cfg.preview)return;
            auto copy=s;
            if(!copy.mutate(op,e?size_t(e-s.entries.data()):0,a.slot)){
                messageError(op==SaveField?L"Use a single line of up to 512 UTF-8 bytes.":L"Check compatibility, safe mode and the 32-plugin limit.");return;
            }
            if(op==Install||op==Rollback){
                copy.section=e&&e->display().allows("native")&&e->display().id!="native-visualizer"&&e->display().id!="native-fonts"&&e->display().id!="native-smart-mix"?Overview:Preferences;
                copy.file=copy.sheet=0;scroll.jump(0);
            }
            if(op==Remove)scroll.jump(0);
            bool eraseMix=op==Remove&&e&&e->installed.id=="native-smart-mix";
            if(eraseMix&&smart)smart.reset();
            const bool removing=op==Remove;
            auto removed=removing&&e?e->installed.id:std::string{};
            // A typography change must not restart a running Remote server or
            // interrupt a listening session in another plugin.
            if(e&&e->installed.id=="native-fonts"&&(op==SaveField||op==ResetOptions)){
                s.busy=true;
                files.enqueue([this,copy=std::move(copy)]()mutable{
                    try{
                        auto data=copy.snapshot();
                        if(data.size()>10*catalogLimit)throw std::runtime_error("Plugin profile too large");
                        plugins::save(cfg.root/L"plugins.json",data);
                        auto values=std::move(copy.find("native-fonts")->options);
                        post([this,values=std::move(values)]()mutable{
                            extensions.busy=false;extensions.draft.clear();
                            if(auto fonts=extensions.find("native-fonts"))fonts->options=std::move(values);
                            applyFonts();
                            cachedFrame=false;previewReady=false;
                            for(auto& page:backstack){page.preview.Reset();page.redrawPreview=true;}
                            request();
                        });
                    }catch(...){post([this]{extensions.busy=false;messageError(L"Could not save font preferences.");});}
                });
                request();return;
            }
            s.busy=true;
            auto& worker=op==Install?network:files;
            if(op==Install)s.status=s.market.empty()?L"Downloading and verifying plugin…":L"Verifying offline package…";
            if(removing)s.status=L"Removing plugin and its local data…";
            worker.enqueue([this,copy=std::move(copy),stop=operations.get_token(),removed,removing,installing=op==Install]()mutable{
                try{
                    if(removing)store.beginPluginErase(removed);
                    copy.commit(cfg.root,stop);
                    post([this,copy=std::move(copy),removing,installing,removed]()mutable{
                        pluginStop(&copy);extensions=std::move(copy);extensions.busy=removing;
                        if(removed=="native-osu"){
                            std::erase_if(settings,[](const auto& pair){return pm::Store::osuPreference(pair.first);});
#if YADA_FULL
                            pulse.lastSong=pulse.resumeSong=0;
                            pulse.sort=pulse.group=pulse.mode=0;
                            pulse.collectionName.clear();pulse.preferredMaps.clear();
#endif
                        }
                        pluginsChanged();
                        if(installing)extensions.status=L"Plugin installed and verified";
                        files.enqueue([this,root=cfg.root,state=extensions,removing,removed]{
                            bool historyOK=true;
                            if(removing)try{store.finishPluginErase(removed,false);}catch(...){historyOK=false;}
                            collectPackages(root,state);
                            if(removing){
                                auto pending=cleanupPending(root);
                                post([this,pending,historyOK]{
                                    extensions.busy=false;
                                    extensions.status=!historyOK?L"Plugin removed · library cleanup pending":
                                        pending?L"Plugin disabled · cleanup pending until files are released":
                                                L"Plugin and local data removed";
                                    request();
                                });
                            }
                        });
                    });
                }catch(...){
                    if(removing)try{store.finishPluginErase(removed,true);}catch(...){}
                    post([this]{extensions.busy=false;extensions.status=L"Plugin change failed";smartChanged();messageError(L"Check the connection, package files, signature and profile permissions.");});
                }
            });
            request();return;
        }
    }
    scroll.jump(0);request();
}
}
