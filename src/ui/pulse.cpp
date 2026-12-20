#include "ui/app.h"
#include "audio/decoder.h"
#include <mfapi.h>
#include <shobjidl.h>

namespace pm {
namespace {
struct MediaFoundation {
    HRESULT status=MFStartup(MF_VERSION);
    ~MediaFoundation(){if(SUCCEEDED(status))MFShutdown();}
};
Str sceneKey(Id id){return std::format(L"pulseScene{}",id);}
Str pickBackground(HWND owner){
    ComPtr<IFileOpenDialog> picker;
    check(CoCreateInstance(CLSID_FileOpenDialog,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&picker)));
    COMDLG_FILTERSPEC filter{L"Background images",L"*.png;*.jpg;*.jpeg;*.webp;*.bmp"};
    picker->SetFileTypes(1,&filter);
    picker->SetTitle(L"Choose a background for this song");
    FILEOPENDIALOGOPTIONS flags{};
    picker->GetOptions(&flags);
    picker->SetOptions(flags|FOS_FORCEFILESYSTEM|FOS_FILEMUSTEXIST|FOS_NOCHANGEDIR);
    if(FAILED(picker->Show(owner)))return {};
    ComPtr<IShellItem> item;
    check(picker->GetResult(&item));
    PWSTR file{};
    check(item->GetDisplayName(SIGDN_FILESYSPATH,&file));
    Str path=file;
    CoTaskMemFree(file);
    return path;
}
}

void App::pulseImage(Str file){
    // Queue the built-in scene before analysis, independent of the library
    // thumbnail queue. Rehydrate it on demand after a graphics device reset.
    if(file.empty()){
        if(canvas.imageSize(Pulse::twilight)||noArt.contains(Pulse::twilight)||
           !pending.insert(Pulse::twilight).second)return;
        pulse.worker.enqueue([this]{
            SetThreadPriority(GetCurrentThread(),THREAD_PRIORITY_NORMAL);
            auto img=artworkFile(exeDir()/L"assets"/L"PulseTwilight.png",2048);
            post([this,img=std::move(img)]{
                pending.erase(Pulse::twilight);
                if(img.width)canvas.upload(Pulse::twilight,img,2048);
                else noArt.insert(Pulse::twilight);
            });
        },true);
        return;
    }
    // Decode off the render and audio threads. A different choice or a
    // track change invalidates a pending read, even for the same file.
    pulse.readingImage=true;
    pulse.imageError.clear();
    pulse.worker.enqueue([this,file=std::move(file),ticket=++pulse.imageRequest]{
        auto image=artworkFile(file,2048);
        post([this,ticket,file,image=std::move(image)]{
            if(ticket!=pulse.imageRequest||!pulse.active())return;
            pulse.readingImage=false;
            if(!image.width){
                pulse.imageError=L"Image unavailable. Choose another file.";
                if(pulse.scene==Pulse::Scene::File&&!canvas.imageAspect(Pulse::custom))
                    pulse.scene=Pulse::Scene::Twilight;
                return;
            }
            canvas.upload(Pulse::custom,image);
            pulse.imageFile=file;
            pulse.imageSeed=image.seed;
            pulse.automatic=false;
            pulse.scene=Pulse::Scene::File;
            settings[sceneKey(pulse.track)]=file;
            pulse.art.jump(0);
        });
    },true);
}

void App::openPulse(){
    if(pulse.active())return;
    if(!active()){showToast(L"Choose a song to play Pulse");return;}
    cancelContact();
    lostFocus();
    focus=hot=0;
    pulse.track=current;
    pulse.resumeMusic=playing;
    if(playing)play();
    // Release the existing decoder and its queue before scanning the song.
    // The regular player's position stays untouched throughout the round.
    audio->stop();
    readyToPlay=recordPlay=false;
    cancelRecovery();
    pulse.phase=Phase::Setup;
    pulse.reveal.jump(0);
    pulse.page.jump(1);
    pulse.art.jump(0);
    pulse.shade.jump(0);
    pulse.tab=0;
    pulse.imageError.clear();
    pulse.imageFile.clear();
    pulse.scene=Pulse::Scene::Twilight;
    pulseImage({});
    auto saved=settings.find(sceneKey(current));
    pulse.automatic=saved==settings.end()||saved->second.empty();
    if(!pulse.automatic){
        if(saved->second==L"art")pulse.scene=Pulse::Scene::Artwork;
        else if(saved->second!=L"twilight")pulseImage(saved->second);
    }
    pulse.analyzing=true;
    pulse.error.clear();
    pulse.progress=0;
    pulse.request=std::stop_source{};
    pulse.worker.enqueue([this,source=playSource(*active()),token=pulse.request.get_token()]{
        if(token.stop_requested())return;
        // This dedicated worker gates Start. A background-priority scanner
        // can be starved indefinitely while the other cores are busy.
        SetThreadPriority(GetCurrentThread(),THREAD_PRIORITY_NORMAL);
        pm::rhythm::Analysis result;
        Str error;
        try{
            MediaFoundation mf;
            mfcheck(mf.status);
            Reader reader(source,0,token);
            pm::rhythm::Analyzer analyzer;
            std::array<float,16384> data;
            int progress=0;
            while(!token.stop_requested()){
                auto frames=reader.pull(data.data(),unsigned(data.size()/2));
                if(!frames)break;
                analyzer.feed(std::span(data).first(frames*2));
                double elapsed=double(reader.cursor)/Audio::rate;
                if(reader.info.duration>0){
                    int percent=int(std::clamp(elapsed/reader.info.duration,0.,1.)*97);
                    if(percent>=progress+2){
                        progress=percent;
                        post([this,token,percent]{if(!token.stop_requested())pulse.progress=percent;});
                    }
                }
            }
            if(token.stop_requested())return;
            result=analyzer.finish(token);
            if(result.accents.empty())error=L"No clear attacks found. Try a different song.";
        }catch(...){error=L"Couldn’t read the complete audio. Try again or choose a local track.";}
        if(token.stop_requested())return;
        post([this,token,result=std::move(result),error=std::move(error)]()mutable{
            if(token.stop_requested()||!pulse.active()||current!=pulse.track)return;
            pulse.analyzing=false;
            pulse.error=std::move(error);
            pulse.analysis=std::move(result);
            pulse.chart=pm::rhythm::generate(pulse.analysis,pulse.options,resolveSpeed(fx.speed,mixState).ratio());
        });
    });
    cachedFrame=false;
    request();
}
void App::leavePulse(bool restore){
    if(pulse.live()&&GetForegroundWindow()==hwnd)SetCursor(LoadCursorW(nullptr,IDC_ARROW));
    pulse.request.request_stop();
    ++pulse.imageRequest;
    pulse.readingImage=false;
    pulse.phase=Phase::Off;
    pulse.analysis={};
    pulse.chart={};
    pulse.session={};
    audio->stop();
    readyToPlay=false;
    if(restore&&current==pulse.track&&active()&&pulse.resumeMusic){
        audio->load(playSource(*active()),nextSong(),position,true);
        playing=readyToPlay=true;
        lyricClock={};
    }
    focus=hot=pressed=0;
    showStageControls();
    mediaUpdate();
    request();
}
void App::pausePulse(){
    if(!pulse.live())return;
    if(GetForegroundWindow()==hwnd)SetCursor(LoadCursorW(nullptr,IDC_ARROW));
    audio->pause(true);
    pulse.session.suspend();
    pulse.phase=Phase::Paused;
    pulse.reveal.jump(0);
    focus=0;
    request();
}
void App::endPulse(bool failed){
    if(GetForegroundWindow()==hwnd)SetCursor(LoadCursorW(nullptr,IDC_ARROW));
    pulse.reveal.jump(0);
    if(failed){
        pulse.error=L"Playback failed. Check the audio output or try another song.";
        pulse.phase=Phase::Setup;
    }else{
        pulse.session.update(pulse.chart,pulseTime(),pulsePointer());
        pulse.session.finish(pulse.chart);
        pulse.phase=Phase::Results;
    }
    focus=0;
    request();
}
void App::pulseAction(Action a){
    if(a.type==A::Pulse){openPulse();return;}
    if(!pulse.active())return;
    switch(a.type){
    case A::PulseBack:leavePulse();return;
    case A::PulseTab:
        if(pulse.tab!=int(a.arg)){pulse.tab=int(a.arg);pulse.page.jump(0);}
        break;
    case A::PulseDim:
        pulse.dim=std::clamp(int(a.arg),0,100);
        break;
    case A::PulseScene:
        if(a.arg==2){
            try{
                auto file=pickBackground(hwnd);
                if(!file.empty()&&pulse.phase==Phase::Setup)pulseImage(std::move(file));
            }catch(...){pulse.imageError=L"Couldn’t open the image picker.";}
        }else{
            ++pulse.imageRequest;
            pulse.readingImage=false;
            pulse.imageError.clear();
            pulse.automatic=false;
            pulse.scene=a.arg?Pulse::Scene::Artwork:Pulse::Scene::Twilight;
            settings[sceneKey(current)]=a.arg?L"art":L"twilight";
            pulse.art.jump(0);
        }
        break;
    case A::PulseSetup:
        audio->stop();
        pulse.phase=Phase::Setup;
        pulse.reveal.jump(0);
        break;
    case A::PulseReset:
        if(pulse.tab==2){
            pulse.dim=58;
            ++pulse.imageRequest;
            pulse.readingImage=false;
            pulse.imageError.clear();
            pulse.automatic=true;
            pulse.scene=Pulse::Scene::Twilight;
            settings[sceneKey(current)].clear();
            break;
        }
        pulse.options={};pulse.offset=0;
        pulse.chart=pm::rhythm::generate(pulse.analysis,pulse.options,resolveSpeed(fx.speed,mixState).ratio());
        break;
    case A::PulseStart:
        if(pulse.analyzing||!active())return;
        if(pulse.chart.notes.empty()){
            if(!pulse.error.empty()){leavePulse();openPulse();}
            return;
        }
        pulse.error.clear();
        pulse.session={};
        pulse.prepared=false;
        pulse.countdown=0;
        pulse.phase=Phase::CountIn;
        audio->load(playSource(*active()),{},0,false);
        break;
    case A::PulsePause:
        if(pulse.live())pausePulse();
        else if(pulse.phase==Phase::Paused){
            pulse.phase=Phase::CountIn;
            pulse.countdown=0;
        }
        break;
    case A::Fullscreen:fullscreen(!immersive);break;
    case A::Mute:
        muted=!muted;
        if(!muted&&volume<.01f)volume=.55f;
        audio->volume=cfg.hidden||muted?0:volume;
        break;
    default:return;
    }
    focus=0;request();
}
double App::pulseTime()const{
    return audio->position.load()-pulse.offset*.001*pulse.chart.speed;
}
Rect App::pulseBounds()const{
    Rect area{12,74,canvas.w()-24,canvas.h()-136};
    auto factor=std::min(area.w/pm::rhythm::width,area.h/pm::rhythm::height);
    return area.center(pm::rhythm::width*factor,pm::rhythm::height*factor);
}
pm::rhythm::Point App::pulsePointer()const{
    auto r=pulseBounds();
    float ratio=pm::rhythm::width/std::max(1.f,r.w);
    return {(mx-r.x)*ratio,(my-r.y)*ratio};
}
void App::pulseKey(UINT vk,bool pressedNow,bool repeat){
    if(repeat)return;
    if(vk=='Z'||vk=='X'){
        if(pulse.phase==Phase::Running&&audio->firstAudioMs>0)
            pulse.session.key(pulse.chart,vk=='X',pressedNow,pulseTime(),pulsePointer());
        else if(pulse.phase==Phase::CountIn&&pulse.session.holding>=0)
            pulse.session.down[vk=='X']=pressedNow;
        request();
        return;
    }
    if(!pressedNow)return;
    if(vk==VK_ESCAPE){
        if(pulse.live())pausePulse();
        else leavePulse();
    }else if(vk==VK_F11)pulseAction(A::Fullscreen);
    else if(vk=='M')pulseAction(A::Mute);
    else if(vk=='R'&&!pulse.live())pulseAction(A::PulseStart);
    else if(vk==VK_SPACE||vk==VK_MEDIA_PLAY_PAUSE){
        pulseAction(pulse.phase==Phase::Setup||pulse.phase==Phase::Results?A::PulseStart:A::PulsePause);
    }else if(vk==VK_TAB)cycleFocus(GetKeyState(VK_SHIFT)<0);
    else if(auto control=byKey(focus);keyboard&&control){
        if(vk==VK_RETURN)activate(control);
        if(control->range&&(vk==VK_LEFT||vk==VK_RIGHT||vk==VK_UP||vk==VK_DOWN))
            setValue(control->key,control->value+((vk==VK_RIGHT||vk==VK_UP)?1:-1));
    }else if(vk==VK_RETURN&&!pulse.live())pulseAction(pulse.phase==Phase::Paused?A::PulsePause:A::PulseStart);
    request();
}
}
