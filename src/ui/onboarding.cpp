// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/setup_layout.h"
#include "art.h"
#include <numbers>
#include <sstream>

namespace pm {
void App::stopSoundCheck(){
    if(!guide.test)return;
    KillTimer(hwnd,soundCheckTimer);
    auto check=std::move(guide.test);
    check->state=SoundCheck::Cancelled;
    deviceWorker.enqueue([check]{check->close();});
    request();
}
void App::startSoundCheck(){
    stopSoundCheck();
    if(!guide.active||guide.step!=Guide::AudioIO||guide.closing||closing)return;
    guide.testError=false;
    auto check=guide.test=std::make_shared<SoundCheck>();
    check->volume=cfg.hidden||muted?0:volume;
    deviceWorker.enqueue([check,id=routes.main]{check->start(id);});
    SetTimer(hwnd,soundCheckTimer,100,nullptr);
    request();
}
void App::pollSoundCheck(){
    if(!guide.test)return;
    auto state=guide.test->state.load();
    if(state==SoundCheck::Loading||state==SoundCheck::Playing)return;
    guide.testError=state==SoundCheck::Failed;
    stopSoundCheck();
}
void App::startGuide(bool folderOnly){
    KillTimer(hwnd,Guide::peekTimer);
    stopSoundCheck();
    // Restart only the drawer. Leave the profile's completion flag, account
    // and preferences intact even if the window closes during a replay.
    guide={};
    guide.active=true;
    guide.folderOnly=folderOnly;
    guide.open.to(1);
    if(!cfg.preview){
        int draft=_wtoi(settings[L"setupDraft"].c_str());
        if(folderOnly){
            guide.step=guide.from=Guide::Folder;
            guide.paused=Guide::resumable(draft);
        }else if(Guide::resumable(draft)){
            guide.step=guide.from=Guide::available(draft-1);
            if(guide.step==Guide::AudioIO&&!scanningDevices)scanDevices();
        }
        loadFolders();
    }
    pressed=focus=hot=0;
    request();
}
void App::loadFolders(){
    // A completed guide has no draft, but its music sources are permanent.
    Paths folders;
    std::wistringstream savedFolders(settings[L"setupFolders"]);
    for(Str path;std::getline(savedFolders,path);)if(!path.empty())folders.emplace_back(path);
    if(folders.empty()&&settings[L"foldersManaged"]!=L"1"){
        // Earlier builds cleared the roots on Skip/Done. Recover only
        // directories evidenced by local songs, without scanning the disk.
        std::unordered_set<Str> known;
        for(Id id:all){
            auto it=tracks.find(id);
            if(it==tracks.end()||it->second.online())continue;
            const auto& path=it->second.path;
            auto slash=path.find_last_of(L"\\/");
            if(slash==Str::npos)continue;
            auto parent=path.substr(0,slash+1);
            if(known.insert(lower(parent)).second)folders.emplace_back(std::move(parent));
        }
        // A known parent already represents its nested album directories.
        std::erase_if(folders,[&](const fs::path& dir){
            auto path=lower(dir.native());
            for(auto i=path.find_first_of(L"\\/");i!=Str::npos&&i+1<path.size();i=path.find_first_of(L"\\/",i+1))
                if(known.contains(path.substr(0,i+1)))return true;
            return false;
        });
    }
    if(!folders.empty())addGuideFolders(std::move(folders),true);
}
void App::rememberGuide(bool pause){
    auto& g=guide;
    if(g.folderOnly)return;
    settings[L"setupDraft"]=pause?std::to_wstring(g.step+1):L"0";
}
void App::resumeGuide(float y){
    startGuide();
    auto& g=guide;
    g.down=g.dragging=g.lifting=true;
    g.start=g.last=y;
    g.stamp=now();
    g.open.jump(0);
}
void App::indexGuideFolders(const Ids& ids){
    // Look up ancestor directories once per song instead of comparing each
    // song against every folder when restoring a large local collection.
    std::unordered_map<Str,size_t> roots;
    for(size_t i=0;i<guide.folders.size();++i)roots.emplace(lower(guide.folders[i].prefix),i);
    for(Id id:ids){
        auto track=tracks.find(id);
        if(track==tracks.end()||track->second.online())continue;
        auto path=lower(track->second.path);
        for(auto i=path.find_last_of(L"\\/");i!=Str::npos;i=path.find_last_of(L"\\/",i-1)){
            path.resize(i+1);
            if(auto hit=roots.find(path);hit!=roots.end()){
                auto& folder=guide.folders[hit->second];
                if(folder.tracks.insert(id).second&&folder.samples.size()<24)folder.samples.push_back(id);
            }
            if(!i)break;
        }
    }
}
void App::addGuideFolders(Paths paths,bool restore){
    auto& g=guide;
    if(!restore&&!g.active)loadFolders();
    bool addedFolder=false;
    std::unordered_set<Str> known;
    for(auto& folder:g.folders)known.insert(lower(folder.prefix));
    for(auto& path:paths){
        path=path.lexically_normal();
        if(!path.is_absolute())continue;
        if(!path.has_filename()&&path!=path.root_path())path=path.parent_path();
        auto prefix=path.native();
        if(!prefix.ends_with(L'\\'))prefix+=L'\\';
        if(!known.insert(lower(prefix)).second)continue;
        auto name=path.has_filename()?path.filename().wstring():prefix;
        g.folders.push_back({std::move(name),std::move(prefix),{},{}});
        addedFolder=true;
        g.revealAdded=g.active&&!restore;
    }
    if(restore){
        if(g.active)indexGuideFolders(all);
        return;
    }
    if(addedFolder){
        g.reflow=g.active;
        if(g.active)rememberGuide(true);
        saveFolders();
    }
    if(!g.active)g.folders.clear();
    // Picking an existing source is also a way to rescan for new songs.
    scan(std::move(paths),false);
}
void App::saveFolders(){
    auto& saved=settings[L"setupFolders"];
    saved.clear();
    for(auto& folder:guide.folders)saved+=folder.prefix+L"\n";
    // An intentionally empty selection must survive legacy folder recovery.
    settings[L"foldersManaged"]=L"1";
    // An empty folder or an already indexed parent changes the grid even
    // when the scanner sends no new song rows.
    invalidateOrder();
    libraryDirty=true;
    persist();
}
void App::removeFolder(DialogLayer& layer){
    auto& g=guide;
    auto found=std::ranges::find(g.folders,layer.folderPath,&Guide::MusicFolder::prefix);
    if(found==g.folders.end()){hide();return;}
    if(layer.forgetSongs&&(importing||together.room||!layer.folderSongs)){
        layer.forgetSongs=false;request();return;
    }
    auto ids=layer.forgetSongs?layer.folderSongs:nullptr;
    int slot=int(found-g.folders.begin());
    g.folders.erase(found);
    if(g.pinnedFolder==slot)g.pinnedFolder=-1;
    else if(g.pinnedFolder>slot)--g.pinnedFolder;
    g.revealAdded=false;g.reflow=true;
    if(g.folders.empty()){g.grid={};g.fan.jump(0);}
    hide();
    if(ids&&!ids->empty()){
        // The confirmation is a snapshot. Never include a later import, an
        // online track or a song now covered by another selected folder.
        for(const auto& folder:g.folders)for(auto id:folder.tracks)ids->erase(id);
        std::erase_if(*ids,[&](Id id){auto t=song(id);return !t||t->online();});
        auto drop=[&](Id id){return ids->contains(id);};
        cancelMusicBatch(true);resetShuffle();invalidateOrder();
        libraryOrder.removeIf(drop);
        for(auto& [name,list]:lists)std::erase_if(list,drop);
        playback.eraseTracks(drop);
        if(drop(current)){
            if(playback.queue.empty()){
                cancelRecovery();leaveMix();playing=readyToPlay=false;
                current=playback.cursor=0;audio->stop();mediaUpdate();
            }else moveTo(playback.cursor,0,playing);
        }
        for(auto id:*ids){
            tracks.erase(id);dirtyMusic.erase(id);locations.erase(id);
            marks.available(id,false);
        }
        ++trackRevision;libraryDirty=true;
        files.enqueue([this,removed=Ids(ids->begin(),ids->end())]{
            for(auto id:removed)stagedMusic.erase(id);
            store.removeLocal(removed);
        });
        saveQueue();
    }
    saveFolders();request();
}
void App::advanceGuide(){
    auto& g=guide;
    if(cfg.preview)return;
    if(g.peeking()){
        // While fully lowered, render and hit-test the real application.
        // Capture a fresh frame on the way back, including the user's changes.
        if(g.layoutPeek==Guide::Peek::Holding)return;
        if(g.layoutPeek==Guide::Peek::WaitingForRelease){
            if(modal||touching||pressed||drag.active||GetCapture()==hwnd)return;
            if(peek.key)closePreview(true);
            if(searchFocus)dismissSearch();
            lostFocus();focus=hot=0;
            g.layoutPeek=Guide::Peek::Returning;
            g.open.to(1);
        }
        tick(g.open,{510,1},.0005);
        if(g.layoutPeek==Guide::Peek::Lowering&&!g.open.active()){
            g.player={};
            if(SetTimer(hwnd,Guide::peekTimer,Guide::peekMs,nullptr)){
                g.layoutPeek=Guide::Peek::Holding;
                return;
            }
            g.layoutPeek=Guide::Peek::Returning;
            g.open.to(1);request();
        }
        if(g.layoutPeek==Guide::Peek::Returning&&!g.open.active())
            g.layoutPeek=Guide::Peek::None;
    }else if(!g.dragging)tick(g.open,{145,1.02},.0005);
    if(g.progress<1){
        const bool burn=g.step==Guide::Account||g.from==Guide::Account;
        const double duration=g.step==Guide::Done?2.05:burn?.92:.34;
        g.progress=reduce?1:std::min(1.f,g.progress+float(std::min(dt,.06)/duration));
        moving=true;
        if(g.progress==1){g.oldPage={};g.newPage={};}
    }
    if((g.closing&&g.open.x==0)||(g.step==Guide::Done&&g.progress>=1)){
        bool paused=g.paused;
        g={};g.paused=paused;pressed=focus=hot=0;request();return;
    }
    if(!g.playerVisible()&&g.player.bitmap)g.player={};
    if(g.step==Guide::Folder)moving|=g.grid.advanceTo(clock);
    bool over=g.viewport.has(mx,my)&&!g.dragging&&!reduce;
    g.fan.to(g.step==Guide::Folder&&g.folders.empty()&&(filePicker.active()||over));
    tick(g.fan,{145,.83});
}
void App::setupAction(Id command,int slot){
    using G=Guide;
    auto& g=guide;
    if(!g.active||g.busy()||modal)return;
    if(command==G::Grip&&keyboard)command=G::Pause;
    // A keyboard page change can arrive between pointer down and up. The
    // transition consumes input, so release the old page's contact first.
    if(g.down&&(command==G::Back||command==G::Next||command==G::Skip||command==G::Pause)){
        g.down=g.dragging=g.lifting=false;
        g.grid.release(1);
        g.open.to(1);
        pressed=0;
        if(!touching&&GetCapture()==hwnd)ReleaseCapture();
    }
    if(command==G::Back||command==G::Next||command==G::Skip||command==G::Pause){
        stopSoundCheck();
        g.testError=false;
    }
    if(g.folderOnly&&(command==G::Next||command==G::Back||command==G::Pause||command==G::Skip)){
        g.closing=true;g.open.to(0);
        pressed=focus=hot=0;request();return;
    }
    if(command==G::Skip||command==G::Pause||(command==G::Next&&g.step==G::Support)){
        g.paused=command==G::Pause;
        rememberGuide(g.paused);
        settings[L"setupComplete"]=L"1";
        persist();
        if(command==G::Skip||g.paused){
            g.closing=true;g.open.to(0);
        }else{
            g.from=g.step;g.step=G::Done;g.progress=0;
        }
        pressed=focus=hot=0;request();return;
    }
    switch(command){
    case G::Next:case G::Back:
        if(command==G::Back&&g.step==G::Welcome)return;
        if(g.step!=G::Folder)g.fan.jump(0);
        g.from=g.step;g.step=G::next(g.step,command==G::Next?1:-1);g.progress=0;
        g.open.jump(1);pressed=focus=hot=0;
        rememberGuide(true);
        if(g.step==G::AudioIO&&!scanningDevices)scanDevices();
        break;
    case G::MaterialLayout:case G::MusicLayout:
        if(g.step!=G::Layout||cfg.preview)break;
        if(canvas.bigSur!=(command==G::MusicLayout)){
            performAction({A::InterfaceStyle,Id(command==G::MusicLayout)});
            // The drawer covers the palette switch. Capture the destination
            // colours immediately, even when replaying setup from Settings.
            palette.jump(1);theme=desired;
            persist();
        }
        g.release();
        g.layoutPeek=G::Peek::Lowering;
        g.open.to(0);
        pressed=hot=0;
        if(g.down){
            g.down=g.dragging=g.lifting=false;
            if(!touching&&GetCapture()==hwnd)ReleaseCapture();
        }
        break;
    case G::LaunchTray:performAction(A::StartInTray);break;
    case G::CloseTray:performAction(A::CloseToTray);break;
    case G::LaunchPlay:performAction(A::PlayOnStartup);break;
    case G::Compact:performAction(A::CompactHome);break;
    case G::Gain:if(!together.guest()){performAction(A::Normalize);persist();}break;
#if YADA_FULL
    case G::ManualMix:case G::AutoMashup:case G::AutoVina:
        chooseAutoMix(AutoRemix::Mode(command-G::ManualMix));break;
#endif
    case G::Glass:if(!highContrast){performAction(A::GlassEnabled);persist();}break;
    case G::Motion:performAction(A::Reduced);break;
    case G::LookSystem:case G::LookLight:case G::LookDark:
        if(themeMode!=int(command-G::LookSystem)){
            performAction({A::CycleTheme,Id(1+command-G::LookSystem)});
            persist();
        }
        break;
    case G::SignIn:if(!accountBusy)musicAction(A::MusicWebSignIn);break;
    case G::RemoveFolder:
        if(g.step==G::Folder&&size_t(slot)<g.folders.size()){
            auto& folder=g.folders[slot];
            show(Dialog::RemoveFolder);
            auto& layer=dialogs[dialogDepth-1];
            layer.folderPath=folder.prefix;
            if(!importing&&!together.room){
                layer.folderSongs=std::make_shared<std::unordered_set<Id>>(folder.tracks);
                for(auto& other:g.folders)if(&other!=&folder)
                    for(Id id:other.tracks)layer.folderSongs->erase(id);
            }
            layer.forgetSongs=layer.folderSongs&&!layer.folderSongs->empty();
        }
        break;
    case G::PreviewFolder:
        if(g.step==G::Folder&&size_t(slot)<g.folders.size())
            g.pinnedFolder=g.pinnedFolder==slot?-1:slot;
        break;
    case G::Import:importDialog(true,false);break;
    case G::TestSound:
        if(g.test)stopSoundCheck();else startSoundCheck();
        break;
    case G::Output:deviceAction({A::Devices,ChoosePort,devices::Main});break;
#if YADA_FULL
    case G::Input:deviceAction({A::Devices,ChoosePort,devices::LocalMic});break;
#endif
    case G::Donate:openExternal(L"https://yadamusic.pages.dev/donate",L"Couldn’t open the donation page.");break;
    default:break;
    }
    request();
}
void App::setupKey(UINT vk,bool shift){
    if(guide.peeking()&&(vk==VK_ESCAPE||vk==VK_BACK)){
        KillTimer(hwnd,Guide::peekTimer);
        guide.layoutPeek=Guide::Peek::WaitingForRelease;
        request();return;
    }
    if(guide.busy())return;
    keyboard=true;
    if(auto n=byKey(focus);n&&n->action.type==A::Volume){
        switch(vk){
        case VK_LEFT:case VK_DOWN:setVolume((muted?0:volume)-.05f);return;
        case VK_RIGHT:case VK_UP:setVolume((muted?0:volume)+.05f);return;
        case VK_HOME:setVolume(0);return;
        case VK_END:setVolume(1);return;
        }
    }
    switch(vk){
    case VK_UP:case VK_DOWN:case VK_PRIOR:case VK_NEXT:case VK_HOME:case VK_END:
        if(guide.step==Guide::Folder){
            auto& grid=guide.grid;
            double stride=(vk==VK_UP||vk==VK_DOWN)?78.:grid.page()*.86;
            grid.to(vk==VK_HOME?0:vk==VK_END?grid.maximum():
                    grid.goal()+((vk==VK_UP||vk==VK_PRIOR)?-stride:stride));
            request();
        }
        break;
    case VK_ESCAPE:case VK_BACK:case VK_LEFT:setupAction(Guide::Back);break;
    case VK_RIGHT:setupAction(Guide::Next);break;
    case VK_TAB:cycleFocus(shift);break;
    case VK_SPACE:case VK_RETURN:
        if(auto n=byKey(focus);keyboard&&n&&n->action.type==A::Setup&&!n->disabled)activate(n);
        else if(vk==VK_RETURN)setupAction(Guide::Next);
        break;
    }
}
bool App::setupGesture(UINT msg,float x,float y){
    auto& g=guide;
    if(g.busy())return true;
    const float height=std::max(1.f,canvas.h());
    // The lens follows the pointer even inside the same hit target.
    if(msg==WM_MOUSEMOVE&&g.step==Guide::Folder&&!reduce&&(x!=mx||y!=my)&&
       (g.viewport.has(x,y)||g.viewport.has(mx,my)))request();
    if(msg==WM_LBUTTONDOWN){
        g.lifting=false;
        g.down=true;g.dragging=false;g.start=g.last=y;g.origin=g.open.unit();
        g.stamp=now();g.velocity=0;
        if(g.step==Guide::Folder&&g.grid.maximum()>0&&g.viewport.has(x,y)){
            g.grid.advanceTo(g.stamp);
            g.grid.grab();
        }
        // UI::pointer captures enabled buttons. Capturing the same HWND twice
        // sends WM_CAPTURECHANGED synchronously and cancels the pending click.
        auto target=at(x,y);
        if(!touching&&!cfg.hidden&&(!target||target->disabled))SetCapture(hwnd);
    }else if(g.down&&(msg==WM_MOUSEMOVE||msg==WM_LBUTTONUP)){
        if(auto held=byKey(pressed);held&&held->range){
            if(msg==WM_LBUTTONUP)g.down=false;
            return false;
        }
        double time=now();
        if(g.grid.held()){
            // A tap is still a button press until the finger actually scrolls.
            if(g.last==g.start&&std::abs(y-g.start)<=6){
                if(msg==WM_LBUTTONUP){g.down=false;g.grid.release(1);}
                return false;
            }
            pressed=0;
            if(y!=g.last){
                g.grid.drag(g.last-y,time-g.stamp);
                g.last=y;g.stamp=time;
            }
            if(msg==WM_LBUTTONUP){
                g.down=false;
                g.grid.release(time-g.stamp);
                if(!touching&&GetCapture()==hwnd)ReleaseCapture();
            }
            request();return true;
        }
        float dy=y-g.start;
        if(!g.dragging&&std::abs(dy)>7&&(dy>0||g.origin<.99f)){
            g.dragging=true;pressed=0;
        }
        if(g.dragging){
            if(time-g.stamp>.002){
                float speed=(y-g.last)/float(time-g.stamp);
                g.velocity=std::lerp(g.velocity,speed,.58f);
                g.last=y;g.stamp=time;
            }
            g.open.jump(std::clamp(g.origin-dy/height,0.f,1.f));
            mx=x;my=y;request();
        }
        if(msg==WM_LBUTTONUP){
            g.down=false;
            if(std::exchange(g.dragging,false)){
                bool dismiss=g.lifting?!(dy<-height*.20f||(dy<-38&&g.velocity<-560)):
                                      dy>height*.28f||(dy>46&&g.velocity>720);
                g.lifting=false;
                g.open.v=std::clamp(-double(g.velocity)/height,-3.,3.);
                if(dismiss)setupAction(Guide::Pause);else g.open.to(1);
                if(!touching&&GetCapture()==hwnd)ReleaseCapture();
                return true;
            }
        }
    }
    return g.dragging;
}
void App::drawGuide(){
    auto& g=guide;
    blockBelow();translate();
    Rect full{0,0,canvas.w(),canvas.h()};
    float top=full.h*(1-g.open.unit());
    if(g.progress<1||g.step==Guide::Done){
        auto capture=[&](Canvas::Layer& layer,int step){
            if(layer.bitmap)return;
            canvas.beginLayer(layer,theme.bg);
            setupPage(step,0,false);
            if(g.step==Guide::Done)setupControls(step,0,false);
            canvas.endLayer(layer);
        };
        capture(g.oldPage,g.from);
        bool done=g.step==Guide::Done;
        if(!done)capture(g.newPage,g.step);
        auto& next=done?g.player:g.newPage;
        bool burn=g.step==Guide::Account||g.from==Guide::Account;
        bool rendered=false;
        if(burn&&g.from==Guide::Account)
            rendered=canvas.revealSetup(next,g.oldPage,1-g.progress,Canvas::Reveal::Account,dark);
        else if(done||burn){
            auto effect=done?(canvas.bigSur?Canvas::Reveal::Music:Canvas::Reveal::Material):Canvas::Reveal::Account;
            rendered=canvas.revealSetup(g.oldPage,next,g.progress,effect,dark);
        }
        if(!rendered){
            if(burn||done){
                canvas.drawLayer(g.oldPage,full,full);
                canvas.drawLayer(next,full,full,flow::smooth(g.progress));
            }else{
                // Fade through the page colour so the two headings never stack.
                float out=flow::smooth(g.progress/.50f);
                float in=flow::smooth((g.progress-.38f)/.62f);
                float direction=Guide::page(g.step)>Guide::page(g.from)?1.f:-1.f;
                canvas.box(full,0,Color::rgb(dark?0x101014:0xf6f6fa));
                canvas.drawLayer(g.oldPage,full,full.move(-direction*out*17,0),1-out);
                canvas.drawLayer(next,full,full.move(direction*(1-in)*22,0),in);
            }
        }
        // Only the final, full-window reveal includes the controls in its textures.
        if(!done)setupControls(g.step,0,false);
        return;
    }
    const bool interactive=!g.busy()&&!g.dragging;
    if(top<full.h)setupPage(g.step,top,interactive);
    if(top>0)canvas.drawLayer(g.player,full,full.move(0,top-full.h));
    setupControls(g.step,top,interactive);
}
namespace {
constexpr float pi=std::numbers::pi_v<float>;
void sleeve(Canvas& c,Rect box,int index,float angle){
    float w=box.w;
    auto rgb=Color::rgb;
    c.tilt(angle,box.cx(),box.cy());
    c.mask(box,w*.074f);
    auto bloom=[&](float x,float y,float a,float b,Color color){
        c.glow(box.center(a*w,b*w).move(x*w,y*w),color);
    };
    if(index==0){
        c.gradient(box,0,rgb(0xff2686),rgb(0x9b002b));
        for(int i=0;i<5;i++){
            float y=box.y+(.1f+.16f*i)*w;
            c.quadratic({box.x-.08f*w,y},{box.cx(),y+(.53f-.08f*i)*w},
                {box.r()+.08f*w,y-.29f*w},w*.17f,mix(rgb(0xab003f),rgb(0xff0088),i*.25f));
        }
        bloom(.29f,.18f,.84f,.36f,rgb(0xff96e0));
        bloom(-.27f,-.25f,.58f,.85f,rgb(0xff0daf));
    }else if(index==1){
        c.gradient(box,0,rgb(0x010748),rgb(0x160862));
        for(int wing:{-1,1}){
            for(int i=0;i<9;i++){
                float t=i*.114f;
                float x=.1f-.31f*t,y=wing*(.01f+.235f*t+.05f*std::sin(17*t));
                bloom(x,y,.40f,.39f,rgb(0x44fcca));
                bloom(x+.019f,y,.33f,.35f,rgb(0xff6092));
                bloom(x+.038f,y,.21f,.25f,rgb(0xffef8e).alpha(1-.55f*t));
                bloom(x+.03f,y,.12f,.09f,rgb(0xffed9f).alpha(.87f-.56f*t));
            }
            for(int i=0;i<8;i++)
                bloom(.09f+i*.032f,wing*i*.034f,.105f,.13f,rgb(0xffcca7).alpha(.7f-i*.068f));
        }
        bloom(.07f,0,.36f,.32f,rgb(0xffffcf));
        for(int i=0;i<5;i++)
            bloom(-.05f-.062f*i,.05f*std::sin(3*i),.28f,.13f,rgb(0xfffc9a).alpha(.86f-.13f*i));
    }else{
        c.gradient(box,0,rgb(0x0926ff),rgb(0x590da3));
        bloom(.24f,.27f,1.1f,.97f,rgb(0x59ffff));
        bloom(-.34f,.18f,1.12f,.78f,rgb(0xa6ff48));
        bloom(.06f,-.21f,.76f,.65f,rgb(0xffc9ff));
    }
    c.unmask();
    c.tilt(0,0,0);
}
template<class Draw>
void folderArt(Canvas& c,float x,float y,float d,float fan,bool dark,View name,View detail,
               float pointerX,float pointerY,Draw draw){
    auto rgb=Color::rgb;
    float peek=flow::smooth(fan/.42f),spread=flow::smooth((fan-.42f)/.58f);
    float w=std::min({395.f,c.w()*.53f,d*std::lerp(.99f,.615f,spread),
                      d*.925f/(.94f+spread*.60f)});
    float base=y+d*(.89f+.07f*peek+.035f*spread);
    Rect pocket{x-.50f*w,base-.62f*w,w,.62f*w};
    auto sheet=rgb(dark?0x242428:0xffffff);
    auto back=rgb(dark?0x575760:0xe1e3ed);
    auto ink=rgb(dark?0xffffff:0x12121a);
    float rad=.058f*w;
    if(!c.solidMaterials){
        c.glow(pocket.center(w*1.62f,w*.98f).move(-.15f*w,-.07f*w),rgb(0x7e88ff).alpha(.25f));
        c.glow(pocket.center(w*1.31f,w*.89f).move(.21f*w,-.10f*w),rgb(0xff8ec0).alpha(.18f));
    }
    c.box({x-.025f*w,base-.73f*w,.52f*w,.45f*w},rad,back);
    auto rear=pocket.inset(.01f*w).move(0,-.035f*w);
    if(c.solidMaterials)c.box(rear,rad,back);
    else c.gradient(rear,rad,back,rgb(dark?0x303551:0xc3d2f4),true);
    for(int i:{0,2,1}){
        float side=float(i-1);
        float offset=side*(.047f+.03f*peek+.267f*spread);
        float rise=flow::smooth((fan-.38f-.044f*i)/(.53f-.009f*i));
        float lift=std::lerp(.405f+.011f*i+peek*(i==1?.235f:.095f+.025f*i),
                             1.24f-.06f*std::abs(side),rise);
        Rect card=pocket.center(.83f*w,.58f*w).move(w*offset,w*(.31f-lift));
        float angle=i==1?3.8f*peek*(1-spread):side*(1+peek*2.5f+spread*4);
        draw(card,i,angle);
    }
    if(c.solidMaterials){
        c.box({pocket.x,pocket.y,.43f*w,.33f*w},rad,sheet);
        c.box({pocket.x,pocket.y+.09f*w,w,.53f*w},rad,sheet);
    }else{
        Lens lens{rad,.45f+.55f*peek,0,spread,pointerX,pointerY};
        lens.material=Lens::Material::Folder;
        c.glass(pocket,sheet.alpha(.12f),lens);
    }
    float pad=w*.078f;
    float nameH=std::max(15.f,.112f*w),detailH=std::max(12.f,.085f*w);
    float lineY=base-.072f*w-detailH;
    c.text(name,{pocket.x+pad,lineY-nameH,w-2*pad,nameH},
        std::max(12.f,.068f*w),ink,650);
    c.text(detail,{pocket.x+pad,lineY,w-2*pad,detailH},
        std::max(10.f,.046f*w),ink.alpha(.72f),510,Left,MonoFace);

}
// A brushed aluminium speaker with a recessed cone, like the Big Sur Sound pane.
void speaker(Canvas& c,Rect icon){
    float d=icon.w;
    auto rgb=Color::rgb;
    auto disk=[&](float size,unsigned top,unsigned bottom){
        c.gradient(icon.center(size*d,size*d),size*d*.5f,rgb(top),rgb(bottom),true);
    };
    c.gradient(icon,d*.236f,rgb(0xeaf0f7),rgb(0x9da6b4),true);
    disk(.848f,0x909ba9,0xf7faff);
    disk(.819f,0x0e1219,0x30343b);
    disk(.753f,0x586271,0x15181f);
    disk(.649f,0x090c12,0x424956);
    disk(.587f,0x1b1f27,0x5b626e);
    disk(.358f,0x080b10,0x22262f);
    disk(.317f,0x78828e,0x14171c);
    c.glow(icon.center(d*.245f,d*.134f).move(0,-.066f*d),rgb(0xdbe9ff).alpha(.49f));
}
void waveMark(Canvas& c,float cx,float cy,float d,Color tint,float phase){
    for(int i=-15;i<=15;i++){
        float t=i/15.f;
        float a=std::abs(std::sin(1.85f*i+phase))*(1-t*t);
        float h=d*(.036f+a*a*.47f);
        c.box({cx+t*d*.88f-.012f*d,cy-h*.5f,.024f*d,h},d*.012f,tint.alpha(.38f+.55f*a));
    }
}
}
void App::folderGrid(Rect area,bool night,bool interactive){
    auto& g=guide;
    const int total=int(g.folders.size());
    constexpr float gutter=16,minimum=138;
    int columns=1;
    float side=0;
    // Use the largest common size that fits every folder. Beyond a readable
    // minimum, flow into additional rows on one continuous scroll surface.
    int capacity=std::max(1,std::min(total,int((area.w+gutter)/(minimum+gutter))));
    for(int n=1;n<=capacity;n++){
        int lines=(total+n-1)/n;
        float fit=std::min((area.w+gutter)/n,(area.h+gutter)/lines)-gutter;
        if(fit>side){columns=n;side=fit;}
    }
    if(side<minimum){columns=capacity;side=std::min(minimum,area.w);}
    side=std::min(side,425.f);
    int rows=(total+columns-1)/columns;
    float pitch=side+gutter;
    float height=rows*pitch-gutter;
    g.viewport=area;
    g.grid.bounds(height-area.h,area.h,reduce);
    if(g.revealAdded){
        g.revealAdded=false;
        g.grid.to(g.grid.maximum());
        moving|=g.grid.active();
    }
    // Animate in content space. Drawer translation and scroll are applied
    // separately so a wheel or touch gesture never has to chase a spring.
    float origin=std::max(0.f,(area.h-height)*.5f);
    float firstY=area.y+origin-g.grid.get();
    bool animate=g.reflow&&!reduce;
    const double stepTime=std::min(dt,.032);
    bool settling=false;
    int first=animate?0:std::max(0,int((area.y-firstY)/pitch))*columns;
    auto face=Color::rgb(night?0x222226:0xffffff);
    int wanted=artworkSize(std::min(320.f,side*.8f)*scale,false);
    for(int k=first;k<total;k++){
        int row=k/columns,col=k%columns;
        int inRow=std::min(columns,total-row*columns);
        float targetX=(col-(inRow-1)*.5f)*pitch;
        float targetY=origin+row*pitch+side*.5f;
        auto& folder=g.folders[k];
        if(!animate||!folder.placed){
            // Leave room for the old last tile while the row closes up.
            folder.center.jump(targetX+(animate&&col>0?side*.38f:0.f));
            folder.top.jump(targetY+(animate?side*.09f:0.f));
            folder.side.jump(side*(animate?.32f:1.f));
            folder.placed=true;
        }
        if(animate){
            auto follow=[&](Spring& value,float target){
                value.to(target);
                settling|=value.step(stepTime,{285,.94},false,.035);
            };
            follow(folder.center,targetX);
            follow(folder.top,targetY);
            follow(folder.side,side);
        }
        float size=folder.side.get();
        float x=area.cx()+folder.center.get();
        float y=area.y+folder.top.get()-size*.5f-g.grid.get();
        if(y>=area.b()){if(!animate)break;continue;}
        if(y+size<=area.y)continue;
        Rect tile{x-size*.5f,y,size,size};
        bool inserting=false;
        // Decode up to three covers per visible folder. Reuse the player's cache
        // and try another song when a file has no embedded or nearby cover.
        int waiting=0;
        size_t count=0;
        for(auto& s:folder.sleeves){
            if(!s.id)break;
            ++count;
            if(canvas.imageSize(s.id)<wanted)queueCover(s.id,wanted,false);
        }
        for(Id id:folder.samples){
            if(count+waiting>=folder.sleeves.size())break;
            if(noArt.contains(id)||std::ranges::find(folder.sleeves,id,&Guide::Sleeve::id)!=folder.sleeves.end())continue;
            if(!canvas.imageSize(id)&&!canvas.imageSize(id|(Id(1)<<63))){
                queueCover(id,wanted,false);++waiting;continue;
            }
            double at=count?std::max(clock,folder.sleeves[count-1].arrived+.095):clock;
            folder.sleeves[count++]={id,at};
        }
        // Only use track-derived fallback artwork when no sampled song has art.
        if(!count&&!waiting&&!importing&&!folder.samples.empty()){
            folder.sleeves[0]={folder.samples.front(),clock};
            count=1;
        }
        if(count&&!reduce&&!g.dragging&&!g.lifting){
            inserting=clock<folder.sleeves[count-1].arrived+.58;
            moving|=inserting;
        }
        auto songs=folder.tracks.size();
        auto detail=!songs&&importing?Str(L"Scanning…"):std::format(L"{} {}",songs,songs==1?L"song":L"songs");
        bool over=interactive&&!reduce&&!animate&&!g.grid.active()&&area.has(mx,my)&&tile.has(mx,my);
        float press=0;
        if(interactive){
            bool pinned=g.pinnedFolder==k;
            auto& item=node({A::Setup,Guide::PreviewFolder,k},tile.intersect(area),folder.name,pinned);
            item.status=detail;item.hideTooltip=true;
            if(keyboard&&focus==item.key)focusLayer(item.bounds,18,Color::rgb(0x007aff),2,-3);
            if(!reduce)press=item.press.unit();
            double rest=over&&!g.grid.held()?.83:.52;
            folder.fan.to(pinned||inserting?1.:rest);
            tick(folder.fan,{210,.87});
        }
        float inset=size*.016f*press;
        folderArt(canvas,x,y+inset,size-2*inset,folder.fan.unit(),night,folder.name,detail,
            over?mx:-500.f,over?my:-500.f,
            [&](Rect card,int i,float angle){
                // First actual cover is always front and centre, even for a
                // single-track folder. The other two tuck behind that cover.
                auto& entry=folder.sleeves[i==1?0:i==0?1:2];
                if(!entry.id)return;
                float a=reduce?1.f:flow::smooth(float(clock-entry.arrived)/.42f);
                if(a<1)moving=true;
                if(a<=0)return;
                float drift=1-a;
                float w=card.w;
                card=card.inset(.12f*w*drift).move((i-1)*w*.18f*drift,-w*.27f*drift);
                canvas.tilt(angle+(i==0?-10:9)*drift,card.cx(),card.cy());
                auto key=entry.id;
                if(!canvas.imageSize(key))key|=Id(1)<<63;
                if(canvas.imageSize(key))canvas.box(card,w*.074f,face.alpha(a));
                if(!canvas.image(key,card,w*.074f,a)&&noArt.contains(entry.id))
                    substituteArt(entry.id,card,w*.074f);
                canvas.tilt(0,0,0);
            });
        // Keep removal independent of the cover fan and its hover transform.
        Rect remove{tile.r()-37,tile.y+1,36,36};
        float radius=11.5f*std::min(1.f,size/side);
        bool focused=false;
        if(interactive&&size>=side*.75f&&area.has(remove.cx(),remove.cy())){
            auto& minus=node({A::Setup,Guide::RemoveFolder,k},remove.intersect(area),
                             L"Remove folder · "+folder.name);
            minus.status=folder.prefix;minus.hideTooltip=true;
            radius+=1.5f*minus.hover.unit()-1.4f*minus.press.unit();
            focused=keyboard&&focus==minus.key;
        }
        auto red=Color::rgb(night?0xff453a:0xe93235);
        canvas.circle(remove.cx(),remove.cy(),radius,red);
        canvas.box(remove.center(radius,2.2f),1.1f,Color::rgb(0xffffff));
        if(focused)focusLayer(remove.inset(3),15,red,2,-2);
    }
    g.reflow=settling;moving|=settling;
    if(g.grid.maximum()>0){
        auto thumb=scrollThumb(g.grid,area.h,area.h);
        canvas.box({area.r()+9,area.y+thumb.offset,4,thumb.size},2,
                   Color::rgb(night?0x85858a:0xbcbcc2));
    }
}
void App::setupControls(int step,float top,bool interactive){
    using G=Guide;
    auto& g=guide;
    float w=canvas.w(),h=canvas.h(),x=w*.5f;
    const auto [width,left,buttonH,bottom,barY]=SetupLayout(w,h,top);
    // The circular reveal reaches the handle before the corners.
    float burn=step==G::Account?g.progress:g.from==G::Account?1-g.progress:0;
    auto ink=Color::rgb((dark!=(burn>.56f))?0xf9f9fe:0x141417);
    auto blue=Color::rgb(0x007aff);
    auto link=Color::rgb((dark!=(burn>.72f))?0x49a2ff:0x0069df);
    Control inert;
    auto bind=[&](G::Command cmd,Rect r,View label,bool selected=false)->Control&{
        if(!interactive){inert.select.jump(selected);return inert;}
        auto& item=node({A::Setup,cmd},r,label,selected);
        item.hideTooltip=true;
        if(keyboard&&focus==item.key)focusLayer(r,11,link,2,-3);
        return item;
    };
    float handleY=top+std::lerp(w<740?-5.f:-8.f,15.f,1-top/h);
    Rect grip{x-88,handleY-15,176,30};
    auto& hand=bind(G::Grip,grip,L"Drag down to pause setup");
    recentHandle(grip,hand.hover.unit(),g.dragging?1:hand.press.unit(),ink.alpha(.78f));
    if(g.folderOnly){
        Rect done{left,bottom,width,buttonH};
        auto& finish=bind(G::Next,done,L"Done");
        canvas.box(done,10,mix(blue,ink,.12f*finish.press.unit()));
        canvas.text(L"Done",done,16,Color::rgb(0xffffff),610,Mid);
        return;
    }
    Rect skip{w-86,barY-8,70,38};
    auto& skipNode=bind(G::Skip,skip,L"Skip setup");
    canvas.text(L"Skip",skip,16,link.alpha(1-.43f*skipNode.press.unit()),620,Mid);
    float phase=g.step==G::Done?1.f:flow::smooth(g.progress);
    float backAlpha=std::lerp(g.from!=G::Welcome?1.f:0.f,step!=G::Welcome?1.f:0.f,phase);
    if(backAlpha>0){
        Rect back{15,barY-8,78,38};
        auto& previousStep=bind(G::Back,back,L"Back");
        auto backInk=link.alpha(backAlpha*(1-.43f*previousStep.press.unit()));
        canvas.icon(ic::arrow_back_ios_new,{back.x,back.y,22,back.h},16,backInk);
        canvas.text(L"Back",back.move(10,0),16,backInk,580,Mid);
    }
    for(int i:G::order){
        if(i==G::Done)break;
        auto r=Rect{x+(G::page(i)-.5f*(G::page(G::Done)-1))*17-3,barY+8,6,6};
        float active=std::lerp(i==g.from?1.f:0.f,i==step?1.f:0.f,phase);
        canvas.box(r,3,mix(ink.alpha(.16f),blue,active));
    }
    Rect next{left,bottom,width,buttonH};
    auto& proceed=bind(G::Next,next,L"Continue");
    auto fill=mix(blue,Color::rgb(0x003e99),.10f*proceed.hover.unit()+.22f*proceed.press.unit());
    canvas.box(next,10,fill);
    canvas.text(L"Continue",next,16,Color::rgb(0xffffff),610,Mid);
}
void App::setupPage(int step,float top,bool interactive){
    using G=Guide;
    auto& g=guide;
    float w=canvas.w(),h=canvas.h();
    bool night=dark!=(step==G::Account);
    auto white=Color::rgb(0xffffff);
    auto bg=Color::rgb(night?(step==G::Account?0x000000:0x101014):(step==G::Account?0xffffff:0xf6f6fa));
    auto face=Color::rgb(night?0x222226:0xffffff);
    auto ink=Color::rgb(night?0xf9f9fe:0x141417);
    auto sub=Color::rgb(night?0xa9a9b3:0x64646e);
    auto blue=Color::rgb(0x007aff);
    auto link=Color::rgb(night?0x49a2ff:0x0069df);
    float x=w*.5f;
    const auto [width,left,buttonH,bottom,barY]=SetupLayout(w,h,top);
    bool shortWindow=h<555;
    Rect page{0,top,w,h};
    canvas.box(page,0,bg);
    Control inert;
    auto bind=[&](G::Command cmd,Rect r,View label,bool selected=false)->Control&{
        if(!interactive){inert.select.jump(selected);return inert;}
        auto& item=node({A::Setup,cmd},r,label,selected);
        item.hideTooltip=true;
        if(keyboard&&focus==item.key)focusLayer(r,11,link,2,-3);
        return item;
    };
    if(step==G::Welcome){
        const float room=bottom-barY-30;
        float size=std::clamp(room*.45f,100.f,std::min(228.f,w*.34f));
        float cy=barY+30+room*.45f-46;
        const float turn=reduce?0.f:1-g.open.unit();
        waveMark(canvas,x,cy,size*1.42f,link,turn*5);
        yada::Badge{{x-size*.5f,cy-size*.5f,size,size}}.draw(canvas,turn*4);
        Rect title{24,cy+size*.5f+std::clamp(room*.05f,13.f,35.f),w-48,shortWindow?40.f:56.f};
        Rect detail{left-12,title.b()+4,width+24,44};
        constexpr View welcome=L"Welcome to YadaMusic";
        constexpr View intro=L"Let’s set up your player, music and audio devices.";
        canvas.text(welcome,title,shortWindow?30.f:std::min(42.f,w*.055f),ink,760,Mid);
        canvas.text(intro,detail,shortWindow?14.f:16.f,sub,480,Mid,0,true);
        if(interactive){node({A::Text,932,step},title,welcome);node({A::Text,933,step},detail,intro);}
        return;
    }
    // Two layouts × two appearances, decoded lazily from actual Home captures.
    auto preview=[&](bool music,bool dim,Rect shot,float radius){
        int index=2*int(music)+int(dim);
        auto key=0x5941444154484d00ull+index;
        if(!canvas.imageSize(key)){
            auto resource=FindResourceW(nullptr,MAKEINTRESOURCEW(211+index),RT_RCDATA);
            auto data=resource?LoadResource(nullptr,resource):nullptr;
            auto bytes=data?static_cast<const char*>(LockResource(data)):nullptr;
            if(bytes)canvas.upload(key,decodeArtwork({bytes,SizeofResource(nullptr,resource)},800),800);
        }
        canvas.image(key,shot,radius);
    };
    if(step==G::Layout){
        const float room=bottom-barY-32;
        float gutter=std::clamp(w*.018f,12.f,24.f);
        float span=std::min({(w-56-gutter)*.5f,448.f,std::max(210.f,(room-164)*1.6f)});
        float picture=span*.625f;
        float header=shortWindow?76.f:102.f;
        float y=barY+32+std::max(0.f,(room-header-picture-80)*.44f);
        Rect title{24,y,w-48,shortWindow?36.f:48.f};
        Rect detail{24,title.b(),w-48,30};
        constexpr View heading=L"Choose a layout";
        constexpr View explanation=L"You can change this later in Settings → Themes.";
        canvas.text(heading,title,shortWindow?26.f:34.f,ink,750,Mid);
        canvas.text(explanation,detail,shortWindow?13.f:15.f,sub,480,Mid);
        if(interactive){node({A::Text,932,step},title,heading);node({A::Text,933,step},detail,explanation);}
        constexpr View names[]{L"Material 3 Expressive",L"Apple Music"};
        constexpr View notes[]{L"Large controls and a side player",L"Library sidebar and a floating player"};
        for(int i=0;i<2;++i){
            bool chosen=canvas.bigSur==bool(i);
            Rect card{x+(i?gutter*.5f:-span-gutter*.5f),y+header,span,picture+75};
            auto& n=bind(i?G::MusicLayout:G::MaterialLayout,card,names[i],chosen);
            n.status=chosen?L"Selected":L"Available";
            float sel=n.select.unit();
            float k=reduce?1.f:.965f+.035f*sel+.012f*n.hover.unit()-.027f*n.press.unit();
            Rect art{card.x,card.y,span,picture};
            preview(i!=0,night,art.center(span*k,picture*k),11);
            float labelW=i?152.f:std::min(span-8,220.f);
            auto label=Rect{card.cx()-labelW*.5f,art.b()+13,labelW,31};
            canvas.box(label,15.5f,mix(face,blue,sel));
            canvas.text(names[i],label.move(8*sel,0),span<260?13.f:15.f,mix(ink,white,sel),620,Mid);
            if(sel>0)canvas.icon(ic::check,{label.x+8,label.y,19,31},16,white.alpha(sel),true);
            canvas.text(notes[i],{card.x,label.b()+4,span,24},span<285?12.f:13.f,sub,480,Mid);
        }
        return;
    }
    if(step==G::Folder&&!g.folders.empty()){
        Rect heading{left,barY+29,width,shortWindow?32.f:43.f};
        Rect add{left,bottom-buttonH-12,width,buttonH};
        Rect area{25,heading.b()+9,w-50,add.y-heading.b()-24};
        folderGrid(area,night,interactive);
        // The glass pass ends D2D drawing, so clip the scrolling area by
        // repainting the opaque header and footer after all GPU lenses.
        canvas.box({0,top,w,area.y-top},0,bg);
        canvas.box({0,area.b(),w,top+h-area.b()},0,bg);
        canvas.text(L"Music on this PC",heading,shortWindow?23.f:29.f,ink,740,Mid);
        if(interactive)node({A::Text,932,step},heading,L"Music on this PC");
        auto& more=bind(G::Import,add,L"Add more folders");
        canvas.box(add,10,mix(bg,blue,(night?.26f:.11f)+.06f*more.hover.unit()+.08f*more.press.unit()));
        canvas.icon(ic::folder_open,{add.r()-43,add.y,34,add.h},18,link,true);
        canvas.text(L"Add more folders",add,16,link,610,Mid);
        return;
    }
    float rowH=std::clamp((h-280)*.19f,42.f,62.f);
    float room=bottom-(barY+32);
    float d=std::clamp((room-200)*.58f,56.f,154.f);
    float titleH=shortWindow?34.f:48.f;
    float copyH=shortWindow?38.f:49.f;
    float spacing=std::clamp((h-390)*.058f,8.f,26.f);
    float rows=step==G::Folder?buttonH+rowH*.29f+45:rowH*2+5;
    if(step==G::Startup||step==G::Look||step==G::Remix)rows=3*rowH+10;
    if(step==G::AudioIO)rows=(fullEdition?3:2)*std::min(rowH+3,48.f)+rowH+12;
    const float pickerW=std::min(w-54, std::clamp((h-320)*1.55f,390.f,654.f));
    const float previewPitch=(pickerW+12)/3;
    const float pickerH=(previewPitch-12)*.625f+33;
    if(step==G::Look){
        rows+=pickerH+12;
        if(h<655){titleH=36;copyH=0;spacing=9;}
    }
    float available=room-titleH-copyH-2*spacing-rows;
    d=step==G::Folder?std::clamp(available,110.f,525.f):std::min(d,std::max(40.f,available-14));
    if(step==G::Look)d=0;
    float bodyH=d+spacing+titleH+copyH+spacing+rows;
    float y=barY+32+std::max(0.f,(room-bodyH)*.43f);
    float cy=y+d*.5f;
    Rect emblem{x-d*.5f,y,d,d};
    const auto* who=account.signedIn()?&account.channels[account.active]:nullptr;
    if(step==G::Startup){
        auto laptop=emblem.center(d*1.17f,d*.82f).move(0,-.065f*d);
        canvas.gradient(laptop,.085f*d,Color::rgb(0x434753),Color::rgb(0x171925),true);
        auto screen=laptop.inset(.036f*d);
        canvas.mask(screen,.055f*d);
        canvas.gradient(screen,0,Color::rgb(0x0c388e),Color::rgb(0xff89a9),true);
        canvas.circle(x+.29f*d,cy-.255f*d,.104f*d,Color::rgb(0xffecb0));
        for(int i=0;i<3;i++){
            float dy=cy+(i*.10f+.19f)*d;
            canvas.quadratic({x-d,dy},{x+.31f*d,dy-.65f*d},{x+d,dy+.09f*d},.29f*d,
                Color::rgb(i==0?0x4b93fe:i==1?0x175ac6:0x102a80));
        }
        canvas.unmask();
        canvas.gradient(emblem.center(1.36f*d,.085f*d).move(0,.38f*d),.044f*d,
                        Color::rgb(0xe4e9f2),Color::rgb(0x838992),true);
#if YADA_FULL
    }else if(step==G::Remix){
        canvas.gradient(emblem,d*.235f,Color::rgb(0xff866a),Color::rgb(0xe91063),true);
        canvas.circle(x,cy,.417f*d,Color::rgb(0x211b30));
        for(int i=0;i<6;i++)canvas.arc(x,cy,(.24f+i*.029f)*d,0,2*pi,d*.007f,white.alpha(.13f));
        canvas.circle(x,cy,d*.19f,Color::rgb(0xff6176));
        canvas.circle(x,cy,d*.045f,Color::rgb(0x141622));
        canvas.line(x+.37f*d,cy-.355f*d,x+.265f*d,cy+.135f*d,d*.033f,white);
        canvas.circle(x+.37f*d,cy-.355f*d,d*.05f,white);
        canvas.circle(x+.265f*d,cy+.135f*d,d*.044f,white);
#endif
    }else if(step==G::Account){
        if(who)profileAvatar(emblem,who->picture,who->name);
        else{
            canvas.gradient(emblem,d*.5f,Color::rgb(0xff4c62),Color::rgb(0xe10020),true);
            canvas.arc(x,cy,d*.334f,0,2*pi,d*.018f,white);
            canvas.icon(ic::play_arrow,emblem,d*.54f,white,true);
        }
        if(who){
            canvas.circle(x+d*.34f,cy+d*.34f,d*.155f,bg);
            canvas.icon(ic::check_circle,emblem.move(d*.34f,d*.34f),d*.29f,blue,true);
        }
    }else if(step==G::Folder){
        g.viewport=emblem.center(std::min({d*1.05f,w*.88f,640.f}),d);
        float fan=g.fan.get();
        if(cfg.preview&&cfg.hoverX>=0)fan=g.viewport.has(float(cfg.hoverX),float(cfg.hoverY))?.42f:0.f;
        folderArt(canvas,x,y,d,fan,night,L"My Music",L"Offline",
                  !reduce&&interactive?mx:-500.f,!reduce&&interactive?my:-500.f,
                  [&](Rect card,int i,float angle){sleeve(canvas,card,i,angle);});
    }else if(step==G::AudioIO){
        speaker(canvas,emblem);
    }else if(step==G::Support){
        waveMark(canvas,x,cy,d,Color::rgb(0xff5686),.9f);
        canvas.icon(ic::favorite,emblem,d,Color::rgb(0xff2d65),true);
        canvas.icon(ic::music_note,emblem.move(0,-d*.05f),d*.41f,white,true);
    }
    y+=d+spacing;
    View titles[]{L"Appearance",L"Music on this PC",L"Audio devices",
#if YADA_FULL
        L"Remix mode",
#endif
        L"Startup and closing",L"YouTube Music",L"Support YadaMusic"};
    View details[]{L"Choose how your player looks and moves.",
        L"Hold Ctrl to select several music folders at once.",
#if YADA_FULL
        g.testError?L"Couldn’t play the sample. Check your output and try again.":
            L"Play a short sample to check your speakers. Your microphone stays off until you turn it on.",
        together.guest()?L"Leave the listening room to change your remix mode.":
            L"Choose a default for your queue. Change it anytime in Deck.",
#else
        g.testError?L"Couldn’t play the sample. Check your output and try again.":
            L"Play a short sample to check your speakers or headphones.",
#endif
        L"Choose how YadaMusic starts and what happens when you close the window.",
        who?L"Your YouTube Music account is already selected.":L"Sign in for your playlists and recommendations, or continue as a guest.",
        L"YadaMusic is free and open source. An optional donation helps keep it going."};
    static_assert(std::size(titles)==std::size(details)&&std::size(titles)==G::page(G::Done)-G::page(G::Look));
    const int pageNumber=G::page(step)-G::page(G::Look);
    Rect headingBox{left-12,y,width+24,titleH};
    Rect copy{left,y+titleH,width,copyH};
    canvas.text(titles[pageNumber],headingBox,std::min(shortWindow?24.f:34.f,width/11.5f),ink,760,Mid);
    if(copyH>0)canvas.text(details[pageNumber],copy,shortWindow?13.f:15.f,sub,490,Mid,0,true);
    if(interactive){node({A::Text,932,step},headingBox,titles[pageNumber]);node({A::Text,933,step},copy,details[pageNumber]);}
    y=copy.b()+spacing;
    auto row=[&](G::Command cmd,wchar_t icon,View name,View detail,bool on,bool disabled){
        Rect area{left,y,width,rowH};
        auto& n=bind(cmd,area,name,on);
        n.disabled=disabled;n.status=detail;
        canvas.box(area,14,mix(face,blue,.045f*n.hover.unit()+.075f*n.press.unit()));
        canvas.icon(icon,{left+9,y,40,rowH},23,link,true);
        float line=detail.empty()?rowH:rowH*.5f;
        canvas.text(name,{left+54,y+(detail.empty()?0:2),width-122,line},15,ink,640);
        if(!detail.empty())canvas.text(detail,{left+54,y+line-2,width-122,line},12,sub,470);
        Rect track{area.r()-61,area.cy()-13,45,26};
        float amount=n.select.unit();
        canvas.box(track,13,mix(Color::rgb(night?0x48484d:0xd1d1d6),blue,amount));
        canvas.circle(track.x+13+19*amount,track.cy(),10.5f,white);
        y+=rowH+5;
    };
    auto button=[&](G::Command cmd,Rect r,View label,wchar_t icon,bool disabled=false){
        auto& n=bind(cmd,r,label);
        n.disabled=disabled;
        auto base=mix(bg,blue,night?.26f:.11f);
        auto fill=mix(base,ink,n.hover.unit()*.047f+n.press.unit()*.095f);
        canvas.box(r.inset(1.5f*n.press.unit()),10,fill);
        canvas.text(label,r,16,link.alpha(disabled?.58f:1.f),610,Mid);
        canvas.icon(icon,{r.r()-43,r.y,34,r.h},18,link,true);
    };
    if(step==G::Look){
        constexpr View names[]={L"System",L"Light",L"Dark"};
        for(int i=0;i<3;++i){
            Rect part{x-pickerW*.5f+previewPitch*i,y,previewPitch-12,pickerH};
            auto& n=bind(G::Command(G::LookSystem+i),part,names[i],themeMode==i);
            float sel=n.select.unit(),over=n.hover.unit();
            float zoom=reduce?1.f:.965f+.035f*sel+.022f*over-.033f*n.press.unit();
            Rect shot{part.x,part.y,part.w,part.h-33};
            shot=shot.center(shot.w*zoom,shot.h*zoom);
            bool dim=i==0?SetupLayout::systemDark:i==2;
            preview(canvas.bigSur,dim,shot,9);
            Rect caption{part.x,part.b()-29,part.w,27};
            canvas.box(caption.center(94,27),14,blue.alpha(sel));
            canvas.text(names[i],caption.move(sel*9,0),14,mix(ink,white,sel),620,Mid);
            if(sel>0)canvas.icon(ic::check,caption.center(17,17).move(-24,0),15,white.alpha(sel));
        }
        y+=pickerH+12;
        row(G::Glass,ic::bubble_chart,L"Liquid Glass",highContrast?L"Managed by Windows":L"Translucent controls and panels",glassEnabled&&!highContrast,highContrast);
        row(G::Motion,ic::speed,L"Reduce motion",motionHint(),reduce,false);
        row(G::Compact,ic::view_list,L"Compact Home",L"Show more music in each section",compactHome,false);
    }else if(step==G::Startup){
        row(G::LaunchTray,ic::bedtime,L"Start in system tray",L"Open without showing the player",startInTray,false);
        row(G::LaunchPlay,ic::play_arrow,L"Play on startup",L"Resume your last song automatically",playOnStartup,false);
        row(G::CloseTray,ic::close,L"Close to system tray",L"Keep playing when you close the window",closeToTray,false);
#if YADA_FULL
    }else if(step==G::Remix){
        auto choice=[&](G::Command cmd,wchar_t icon,View label,View description){
            Rect area{left,y,width,rowH};
            bool selected=cmd-G::ManualMix==fx.automatic.mode;
            auto& n=bind(cmd,area,label,selected);
            n.status=description;n.disabled=together.guest();
            auto amount=n.select.unit();
            auto activeInk=mix(link,white,amount);
            canvas.box(area,14,mix(face,blue,std::max(amount,.065f*n.hover.unit()+.12f*n.press.unit())));
            canvas.icon(icon,{left+8,y,42,rowH},22,activeInk,true);
            canvas.text(label,{left+54,y+2,width-108,rowH*.5f},15,mix(ink,white,amount),635);
            canvas.text(description,{left+54,y+rowH*.5f-2,width-108,rowH*.5f},12,mix(sub,white,amount),480);
            canvas.icon(ic::check_circle,{area.r()-47,y,40,rowH},22,white.alpha(amount),true);
            y+=rowH+5;
        };
        choice(G::ManualMix,ic::tune,L"Manual",L"Control the decks yourself");
        choice(G::AutoMashup,ic::shuffle,L"Mashup",L"Blend the current song with the next one");
        choice(G::AutoVina,ic::bolt,L"Vinahouse",L"Speed up the beat with drums and bass");
#endif
    }else if(step==G::AudioIO){
        float pitch=std::min(rowH+3,48.f);

        auto device=[&](devices::Port port,G::Command cmd,wchar_t icon,View name){
            auto& pin=devicePrefs.pin[port];
            View selected=pin.id.empty()?View(L"Windows default"):View(pin.name);
            if(!pin.id.empty()&&endpoints.ready&&!endpoints.list(port).find(pin.id))selected=L"Unavailable · Windows default";
            float labelW=std::min(130.f,width*.29f);
            Rect menu{left+labelW,y+(pitch-33)*.5f,width-labelW,33};
            auto& n=bind(cmd,menu,name);
            n.status=selected;
            canvas.text(name,{left,y,labelW-12,pitch},14,ink,540,Right);
            auto fill=mix(Color::rgb(night?0x47474b:0xffffff),blue,.05f*n.hover.unit()+.13f*n.press.unit());
            canvas.box(menu,7,fill);
            canvas.icon(icon,{menu.x+4,menu.y,29,menu.h},17,sub,true);
            canvas.text(selected,{menu.x+35,menu.y,menu.w-72,menu.h},14,ink,520);
            Rect arrows{menu.r()-26,menu.y+4,22,25};
            canvas.gradient(arrows,5,Color::rgb(0x409fff),Color::rgb(0x0670f8),true);
            for(float k:{-1.f,1.f}){
                float a=arrows.cx(),b=arrows.cy()+k*3;
                canvas.line(a-3.5f,b,a,b+k*3,1.65f,white);
                canvas.line(a,b+k*3,a+3.5f,b,1.65f,white);
            }
            y+=pitch;
        };
        device(devices::Main,G::Output,ic::volume_up,L"Sound output");
#if YADA_FULL
        device(devices::LocalMic,G::Input,ic::mic,L"Sound input");
#endif
        float labelW=std::min(130.f,width*.29f);
        bool testing=bool(g.test);
        View testLabel=testing?L"Stop test":L"Play test";
        Rect play{left+4,y+(pitch-32)*.5f,labelW-16,32};
        auto& test=bind(G::TestSound,play,testLabel,testing);
        auto rect=play.inset(1.2f*test.press.unit());
        canvas.gradient(rect,8,mix(Color::rgb(0x419fff),blue,test.press.unit()),
                        mix(Color::rgb(0x0670f8),Color::rgb(0x005bce),test.hover.unit()),true);
        if(testing)canvas.box({play.x+13,play.cy()-5,10,10},2,white);
        else canvas.icon(ic::play_arrow,{play.x+5,play.y,26,play.h},19,white,true);
        canvas.text(testLabel,{play.x+30,play.y,play.w-37,play.h},14,white,610,Mid);
        float level=muted?0.f:volume;
        float railX=left+labelW+34;
        Rect rail{railX,y+(pitch-36)*.5f,left+width-railX-55,36};
        auto percent=std::format(L"{}%",int(std::lround(level*100)));
        float radius=9;
        if(interactive){
            auto& control=node(A::Volume,rail,L"Volume");
            control.range=true;control.vertical=false;
            control.lo=0;control.hi=1;control.value=level;
            control.track=screen(rail);control.status=percent;
            radius+=control.hover.unit()+control.press.unit();
            if(keyboard&&focus==control.key)focusLayer(rail,10,link,2,-2);
        }
        canvas.icon(level?ic::volume_up:ic::volume_off,{left+labelW,rail.y,29,36},18,sub,true);
        auto track=rail.center(rail.w-8,5);
        canvas.box(track,2.5f,Color::rgb(night?0x505055:0xd5d5db));
        track.w*=level;
        if(track.w>0)canvas.box(track,2.5f,blue);
        canvas.circle(track.r(),track.cy(),radius+.8f,Color::rgb(night?0x626268:0xc1c1c7));
        canvas.circle(track.r(),track.cy(),radius,white);
        canvas.text(percent,{rail.r()+6,rail.y,49,rail.h},14,sub,570,Right);
        y+=pitch+9;
        row(G::Gain,ic::graphic_eq,L"ReplayGain",L"Balance volume across tagged songs",fx.normalize,together.guest());
    }else{
        Rect option{left,y+rowH*.29f,width,buttonH};
        if(step==G::Account){
            if(who||!websiteError.empty()){
                canvas.text(who?View(who->name):View(websiteError),{left,y,width,rowH*.72f},15,who?ink:sub,650,Mid);
                option.y=y+rowH*.82f;
            }
            button(G::SignIn,option,accountBusy?L"Checking your account…":who?L"Add another account":L"Sign in to YouTube Music",ic::login,accountBusy);
        }else if(step==G::Folder){
            button(G::Import,option,L"Choose folders",ic::folder_open);
        }else button(G::Donate,option,L"Donate",ic::open_in_new);
    }
}
}
