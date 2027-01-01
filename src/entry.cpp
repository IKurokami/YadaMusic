#include "ui/windows.h.inl"
#if YADA_FULL
#include "ui/performance_actions.h"
#endif
#include <shellapi.h>
#include <shlobj.h>
#include <roapi.h>
#include <fstream>
#include <map>
#include "startup.h"
#include "memory_report.h"
#include "profile_reset.h"
#include "ui/updates.h"
// MSVC puts compiler-generated dynamic initializers in XCU. Bracket
// them without replacing the CRT entry point, TLS callbacks or SEH.
extern "C" {
#pragma comment(linker, "/include:yadaEarlyC")
#pragma comment(linker, "/include:yadaEarlyCpp")
#pragma comment(linker, "/include:yadaLateCpp")
static int beforeC(){pm::startup::log.crt=pm::startup::ticks();return 0;}
void beforeCpp(){pm::startup::log.constructors=pm::startup::ticks();}
void afterCpp(){pm::startup::log.constructed=pm::startup::ticks();}
#pragma section(".CRT$XIB",read)
#pragma section(".CRT$XCT",read)
#pragma section(".CRT$XCV",read)
__declspec(allocate(".CRT$XIB")) int (*yadaEarlyC)()=beforeC;
__declspec(allocate(".CRT$XCT")) void (*yadaEarlyCpp)()=beforeCpp;
__declspec(allocate(".CRT$XCV")) void (*yadaLateCpp)()=afterCpp;
}

namespace pm {
static Config parse(){
    Config cfg;PWSTR path=nullptr;
    check(SHGetKnownFolderPath(FOLDERID_LocalAppData,KF_FLAG_DEFAULT,nullptr,&path));
    cfg.root=fs::path(path)/L"YadaMusic";CoTaskMemFree(path);
    // Only the default profile can import the pre-1.1 Windows library.
    cfg.previousLibrary=cfg.root.parent_path()/L"PixelMusic";
    int argc=0;auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
    for(int i=1;i<argc;i++){
        Str flag=args[i];
        auto next=[&]()->Str{return i+1<argc?args[++i]:L"";};
        if(flag==L"--profile"){cfg.root=fs::absolute(next());cfg.previousLibrary.clear();}
        else if(flag==L"--after-update")cfg.afterUpdate=true;
        else if(flag==L"--deck-audio"||flag==L"--deck-video"){
            cfg.deckProject=fs::absolute(next());cfg.deckAudio=flag==L"--deck-audio";
            cfg.preview=cfg.hidden=cfg.muted=true;
        }
        else if(flag==L"--plugin"){cfg.pluginPage=true;cfg.page=Page::Plugins;cfg.searchText=next();}
        else if(flag==L"--plugins"){cfg.pluginPage=true;cfg.page=Page::Plugins;}
        else if(flag==L"--safe-mode")cfg.safePlugins=true;
        else if(flag==L"--snapshot"){cfg.snapshot=fs::absolute(next());cfg.preview=cfg.hidden=true;}
        else if(flag==L"--peek")cfg.previewItems.push_back(next());
        else if(flag==L"--expanded")cfg.fullPlayer=true;
        else if(flag==L"--cover-lyrics")cfg.fullPlayer=cfg.coverLyrics=true;
#if YADA_LYRIC_EFFECTS
        else if(flag==L"--osu-library")cfg.osuLibrary=true;
        else if(flag==L"--osu-song"){cfg.osuLibrary=true;cfg.osuSong=_wtoi(next().c_str());}
        else if(flag==L"--osu-reveal")cfg.osuPreviewStage=std::clamp(float(_wtof(next().c_str())),0.f,1.f);
        else if(flag==L"--osu-difficulty")cfg.osuDifficulty=_wtoi(next().c_str());
        else if(flag==L"--osu-fixture")cfg.osuFixture=fs::absolute(next());
        else if(flag==L"--lyric-style")cfg.motionStyle=std::clamp(_wtoi(next().c_str()),0,int(kinetic::styles)-1);
        else if(flag==L"--lyric-tools")cfg.motionGroup=std::clamp(_wtoi(next().c_str()),0,int(kinetic::groups)-1);
#endif
        else if(flag==L"--up-next")cfg.showQueue=true;
        else if(flag==L"--together")cfg.listen=true;
        else if(flag==L"--setup-step")cfg.setupStep=std::clamp(_wtoi(next().c_str()),0,9);
        else if(flag==L"--setup-progress")cfg.setupProgress=std::clamp(float(_wtof(next().c_str())),0.f,1.f);
        else if(flag==L"--audio-devices")cfg.audioDevices=true;
        else if(flag==L"--scroll")cfg.previewScroll=std::clamp(float(_wtof(next().c_str())),0.f,100000.f);
        else if(flag==L"--report")cfg.report=fs::absolute(next());
        else if(flag==L"--size"){
            auto v=next();int w=0,h=0;
            if(swscanf_s(v.c_str(),L"%dx%d",&w,&h)==2){
                cfg.width=std::clamp(w,620,4000);cfg.height=std::clamp(h,565,2300);
            }
        }else if(flag==L"--dpi")cfg.dpi=std::clamp(_wtoi(next().c_str()),96,288);
        else if(flag==L"--dark")cfg.dark=true;
        else if(flag==L"--light")cfg.light=true;
        else if(flag==L"--play")cfg.autoplay=true;
        else if(flag==L"--mute")cfg.muted=true;
        else if(flag==L"--track")cfg.startTrack=_wtoi(next().c_str())-1;
        else if(flag==L"--at")cfg.startPosition=std::clamp(_wtof(next().c_str()),0.,86400.);
        else if(flag==L"--pointer"){cfg.hoverX=_wtoi(next().c_str());cfg.hoverY=_wtoi(next().c_str());}
        else if(flag==L"--focus-search"){cfg.focusSearch=true;cfg.searchText=next();}
        else if(flag==L"--query"){cfg.page=Page::Search;cfg.searchText=next();}
        else if(flag==L"--exercise")cfg.exercise=true;
        else if(flag==L"--controls")cfg.controls=true;
        else if(flag==L"--drawer")cfg.drawer=true;
        else if(flag==L"--overview")cfg.overview=true;
        else if(flag==L"--test-hidden"){cfg.hidden=cfg.muted=true;cfg.seconds=55;}
        else if(flag==L"--seconds")cfg.seconds=std::clamp(_wtof(next().c_str()),1.,86400.);
        else if(flag==L"--page"){
            auto name=next();
            static const std::map<Str,Page> pages{{L"library",Page::Library},{L"queue",Page::Queue},
                {L"lyrics",Page::Lyrics},{L"eq",Page::Remix},{L"remix",Page::Remix},{L"settings",Page::Settings},{L"stats",Page::Stats},
                {L"liked",Page::Liked},{L"playlists",Page::Playlists},{L"tuner",Page::Tuner},{L"history",Page::History},
                {L"explore",Page::Music},{L"charts",Page::Music},{L"moods",Page::Music},{L"releases",Page::Music},
                {L"music",Page::Home},{L"accounts",Page::Accounts}};
            if(auto it=pages.find(name);it!=pages.end())cfg.page=it->second;
            if(name==L"themes"){cfg.page=Page::Settings;cfg.previewThemes=true;}
            if(name==L"charts")cfg.section=yt::Page::Trending;
            if(name==L"moods")cfg.section=yt::Page::Moods;
            if(name==L"releases")cfg.section=yt::Page::Releases;
        }else if(!flag.starts_with(L"--"))cfg.paths.push_back(fs::absolute(flag));
    }
    LocalFree(args);return cfg;
}
void App::validateScenario(){
    static int i=0;
#if YADA_FULL
    // Explicit opt-in only for the isolated, muted integration fixture.
    if(cfg.hidden&&cfg.muted&&cfg.previousLibrary.empty()&&cfg.page==Page::Remix&&
       fs::exists(cfg.root/L"test-performance.flag")){
        if(!active()||!loaded)return;
        auto& session=decks.session;
        if(session.busy)return;
        switch(i++){
        case 0:
            chooseAutoMix(AutoRemix::Off);syncDecks();
            if(fs::exists(cfg.root/L"reopen-take.flag")){
                performanceAction({A::Deck,performance::PageExport});
                deckAdjust({A::DeckValue,Decks::InTrim},.25,true);
                deckAdjust({A::DeckValue,Decks::OutTrim},.75,true);
                performanceAction({A::Deck,performance::SetCut});
                performanceAction({A::Deck,Decks::Format});
                performanceAction({A::Deck,Decks::Render});
                i=10;break;
            }
            performanceAction({A::Deck,performance::PageStems});
            performanceAction({A::Deck,Decks::Prepare,0});break;
        case 1:
            if(decks.deck[0].prepared.empty()){PostMessageW(hwnd,WM_CLOSE,0,0);break;}
            performanceAction({A::Deck,Decks::Record});
            if(!playing)deckAction({A::Deck,Decks::Start,0});
            break;
        case 2:deckAction({A::Deck,Decks::Start,1});break;
        case 3:performanceAction({A::Deck,Decks::StemSolo,0});break;
        case 4:deckAdjust({A::DeckValue,Decks::Cross},67,true);break;
        case 5:performanceAction({A::Deck,Decks::StemSolo,0});break;
        case 6:performanceAction({A::Deck,Decks::Trick,0});break;
        case 7:performanceAction({A::Deck,Decks::Slice+1,0});break;
        case 8:tickTake(true);if(playing)play();break;
        case 9:performanceAction({A::Deck,Decks::Render});break;
        default:PostMessageW(hwnd,WM_CLOSE,0,0);break;
        }
        return;
    }
#endif
    if(!inputStamp)inputStamp=now();
    switch(i++%16){
    case 0:go(Page::Library);break;
    case 1:wheel(-360);break;
    case 2:wheel(240);break;
    case 3:action({A::Tab,1});break;
    case 4:go(Page::Home);break;
    case 5:action({A::Rotate,1});break;
    case 6:if(playing)skip(1);break;
    case 7:go(Page::Lyrics);break;
    case 8:go(Page::Queue);break;
    case 9:go(Page::Remix);break;
    case 10:mini=true;break;
    case 11:mini=false;break;
    case 12:go(Page::Home);break;
    case 13:expanded=true;break;
    case 14:expanded=false;break;
    case 15:go(Page::Settings);break;
    }
    request();
}
void Metrics::write(const fs::path& file,const Audio& audio,bool software,double search,const yt::Statistics& service){
    auto value=[](std::vector<double>& v,double fraction){
        if(v.empty())return 0.;
        std::sort(v.begin(),v.end());return v[size_t((v.size()-1)*fraction)];
    };
    auto between=[](double from,double to){return from>0&&to>from?(to-from)*1000:0.;};
    auto signal=audio.firstSignal.load();
    // Aggregate after shutdown so profiling does not affect the render loop.
    std::vector<double> totals,beforeDraw,inputDraw,submit,endDraw,present,commandTimes;
    struct Control {
        std::vector<double> commands,frames;
        double bufferMax{};
    };
    std::map<std::pair<int,unsigned>,Control> byControl;
    std::vector<double> micDisables,micFrames;
    Command worst{};
    for(auto command:commands){
        commandTimes.push_back(command.ms);
        byControl[{int(command.type),command.operation}].commands.push_back(command.ms);
        if(command.micDisable)micDisables.push_back(command.ms);
        if(command.ms>worst.ms)worst=command;
    }
    // Several commands can share a frame. Only attribute a frame to a
    // control when it was the sole command after the first input stamp.
    // A discarded stamp (e.g. while minimized) has no later attribution.
    for(auto& sample:inputs){
        auto index=sample.wait.firstCommand;
        if(index>=sample.commandCount||sample.commandCount-index!=1)continue;
        auto& command=commands[index];
        auto& control=byControl.at({int(command.type),command.operation});
        control.frames.push_back(sample.total());
        control.bufferMax=std::max(control.bufferMax,sample.wait.buffer);
        if(command.micDisable)micFrames.push_back(sample.total());
    }
    // Report all exercised controls. A slow operation used only once can
    // otherwise disappear below the overall 95th percentile.
    std::string breakdown;
    for(auto& [key,control]:byControl){
        if(!breakdown.empty())breakdown+=',';
        auto p95=value(control.commands,.95),frameP95=value(control.frames,.95);
        breakdown+=std::format(R"({{"type":{},"operation":{},"samples":{},"p95":{:.4f},"max":{:.4f},)"
                               R"("singleCommandFrames":{},"inputToPresentP95":{:.3f},"inputToPresentMax":{:.3f},"bufferWaitMax":{:.3f}}})",
                               key.first,key.second,control.commands.size(),p95,control.commands.back(),
                               control.frames.size(),frameP95,control.frames.empty()?0.:control.frames.back(),control.bufferMax);
    }
    Response slowest{},slowestWait{};
    for(auto sample:inputs){
        totals.push_back(sample.total());
        beforeDraw.push_back(sample.beforeDraw);
        inputDraw.push_back(sample.draw);
        submit.push_back(sample.submit);
        endDraw.push_back(sample.submit-sample.present);
        present.push_back(sample.present);
        if(sample.total()>slowest.total())slowest=sample;
        if(sample.beforeDraw>slowestWait.beforeDraw)slowestWait=sample;
    }
    const auto& wait=slowestWait.wait;
    std::ofstream f(file);
    LARGE_INTEGER hzQpc{};
    QueryPerformanceFrequency(&hzQpc);
    auto& t=startup::log;
    f<<"{\"qpcHz\":"<<hzQpc.QuadPart<<",\"bootstrap\":\""<<t.path<<"\",\"warpModule\":"<<t.warpModule
     <<",\"d3dModule\":"<<t.d3dModule<<",\"textChanges\":"<<t.textChanges<<",\"qpc\":{";
    // Zero denotes an unobserved milestone, including failed GPU promotion.
    auto mark=[&](const char* key,int64_t tick){f<<'\"'<<key<<"\":"<<tick<<',';};
    mark("crt",t.crt);
    mark("constructors",t.constructors);
    mark("constructed",t.constructed);
    mark("entry",t.entry);
    mark("apartment",t.apartment);
    mark("config",t.config);
    mark("app",t.app);
    mark("windowClass",t.windowClass);
    mark("window",t.window);
    mark("input",t.input);
    mark("audio",t.audio);
    mark("provider",t.provider);
    mark("load",t.load);
    mark("factory",t.factory);
    mark("fontStart",t.fontStart);
    mark("fontReady",t.fontReady);
    mark("font",t.font);
    mark("device",t.device);
    mark("surface",t.surface);
    mark("drained",t.drained);
    mark("theme",t.theme);
    mark("shown",t.shown);
    mark("render",t.render);
    mark("layout",t.layout);
    mark("chrome",t.chrome);
    mark("rail",t.rail);
    mark("page",t.page);
    mark("pane",t.pane);
    mark("artStart",t.artStart);
    mark("artEnd",t.artEnd);
    mark("labels",t.labels);
    mark("controls",t.controls);
    mark("laidOut",t.laidOut);
    mark("mouseDown",t.mouseDown);
    mark("firstText",t.firstText);
    mark("textReady",t.textReady);
    mark("firstGlyph",t.firstGlyph);
    mark("submit",t.submit);
    mark("raster",t.raster);
    mark("present",t.present);
    mark("pump",t.pump);
    mark("gpuStart",t.gpuStart);
    mark("gpuPrepared",t.gpuPrepared);
    mark("switchBegin",t.switchBegin);
    mark("hardware",t.hardware);
    mark("focus",t.focus);
    mark("text",t.text);
    mark("textFrame",t.textFrame);
    mark("navigation",t.navigation);
    mark("navFrame",t.navFrame);
    mark("wheel",t.wheel);
    mark("scrollFrame",t.scrollFrame);
    mark("resume",t.resume);
    f<<"\"hydrated\":"<<t.hydrated<<"},";
    f<<std::format(R"(
"firstPresentMs":{:.3f},"libraryPresentMs":{:.3f},"interactiveMs":{:.3f},
"graphicsReadyMs":{:.3f},"deviceReadyMs":{:.3f},"resumeReadMs":{:.3f},"indexReadyMs":{:.3f},"playButtonMs":{:.3f},
"hardwarePreparedMs":{:.3f},"graphicsHandoffMs":{:.3f},
"playRequestMs":{:.3f},"launchToAudioMs":{:.3f},"playToAudioMs":{:.3f},"estimatedPlayToOutputMs":{:.3f},
"monitorHz":{:.2f},"presents":{},"intervalSamples":{},"intervalP50":{:.3f},"intervalP95":{:.3f},"intervalP99":{:.3f},
"drawP50":{:.3f},"drawP95":{:.3f},"drawP99":{:.3f},
"responseSamples":{},"inputToPresentP95":{:.3f},"inputToPresentP99":{:.3f},
"inputToDrawP95":{:.3f},"inputDrawP95":{:.3f},"inputSubmitP95":{:.3f},
"inputEndDrawP95":{:.3f},"inputPresentP95":{:.3f},
"slowestResponse":{{"beforeDraw":{:.3f},"draw":{:.3f},"submit":{:.3f},"present":{:.3f},"commandCount":{}}},
"longestInputWait":{{"ms":{:.3f},"buffer":{:.3f},"pacing":{:.3f},"previousFrame":{:.3f},"message":{},"timer":{},"handlerMs":{:.3f}}},
"longestMessage":{{"message":{},"timer":{},"ms":{:.3f}}},
"batchSamples":{},"batchP95":{:.3f},"batchMax":{:.3f},
"catalogBatches":{},"catalogReadyP50":{:.3f},"catalogReadyP95":{:.3f},"catalogReadyMax":{:.3f},
"prepareEditorMs":{:.4f},"firstComposeMs":{:.4f},
"commandSamples":{},"commandP95":{:.4f},"commandP99":{:.4f},
"slowestCommand":{{"type":{},"operation":{},"ms":{:.4f}}},
"commandsByControl":[{}],
"micDisableSamples":{},"micDisableMax":{:.4f},
"micDisableFrames":{},"micDisableInputToPresentMax":{:.3f},
"audioFrames":{},"underruns":{},"software":{},"firstAudioMs":{:.3f},"prepared":{},"transitions":{},
"firstCatalogMs":{:.3f},"searchMs":{:.3f},"serviceRequests":{},"bodyBytes":{},"decodedBytes":{},"connectionsReused":{},
"memoryHits":{},"diskHits":{},"coalesced":{},"retries":{},
"playerReplies":{},"adTimelines":{},"audioFormats":{},"directFormats":{},"cipheredFormats":{}
}})",first*1000,meaningful*1000,interactive*1000,
        graphics*1000,accelerated*1000,resume*1000,indexed*1000,playable*1000,
        hardwarePrepared*1000,graphicsHandoff*1000,
        between(start,playIntent),between(start,signal),between(playIntent,signal),between(playIntent,audio.firstPresentation),
        hz,presents,intervals.size(),
        value(intervals,.5),value(intervals,.95),value(intervals,.99),value(draws,.5),value(draws,.95),value(draws,.99),
        inputs.size(),value(totals,.95),value(totals,.99),
        value(beforeDraw,.95),value(inputDraw,.95),value(submit,.95),
        value(endDraw,.95),value(present,.95),
        slowest.beforeDraw,slowest.draw,slowest.submit,slowest.present,slowest.commandCount,
        slowestWait.beforeDraw,wait.buffer,wait.pacing,wait.previousFrame,wait.handler.number,wait.handler.timer,wait.handler.ms,
        longest.number,longest.timer,longest.ms,batches.size(),value(batches,.95),value(batches,1),
        catalogReady.size(),value(catalogReady,.5),value(catalogReady,.95),value(catalogReady,1),
        prepareEditorMs,firstComposeMs,
        commands.size(),value(commandTimes,.95),value(commandTimes,.99),
        int(worst.type),worst.operation,worst.ms,breakdown,micDisables.size(),value(micDisables,1),
        micFrames.size(),value(micFrames,1),
        audio.frames.load(),audio.underruns.load(),software,
        audio.firstAudioMs.load(),audio.prepared.load(),audio.transitions.load(),firstCatalog*1000,search,
        service.requests,service.transferred,service.bytes,service.reused,service.memoryHits,service.diskHits,
        service.coalesced,service.retries,service.playerReplies,service.adTimelines,service.audioFormats,service.directFormats,
        service.cipheredFormats);
}
}
static bool reopenPlayer(const pm::fs::path& root,bool custom,bool updated){
    // Never replay the old launch arguments (files, --play, or test options).
    wchar_t path[32768];
    auto size=GetModuleFileNameW(nullptr,path,DWORD(std::size(path)));
    if(!size||size>=std::size(path))return false;
    auto exe=updated?pm::updates::root()/L"YadaLauncher.exe":pm::fs::path(path);
    auto command=std::format(L"\"{}\"",exe.native());
    if(custom)command+=std::format(L" --profile \"{}\"",root.native());
    if(updated)command+=L" --after-update";
    STARTUPINFOW startup{sizeof(startup)};
    PROCESS_INFORMATION process{};
    if(!CreateProcessW(exe.c_str(),command.data(),nullptr,nullptr,FALSE,0,nullptr,nullptr,&startup,&process))return false;
    CloseHandle(process.hThread);CloseHandle(process.hProcess);
    return true;
}
static int finishReset(const pm::fs::path& root,bool custom,bool hidden){
    using namespace pm;
    auto fail=[hidden](const wchar_t* message){
        if(!hidden)MessageBoxW(nullptr,message,L"YadaMusic reset",MB_OK|MB_ICONWARNING);
        return 1;
    };
    auto status=resetProfile(root);
    for(int i=0;i<30&&status==ResetResult::Busy;++i){
        Sleep(100);
        status=resetProfile(root);
    }
    if(status==ResetResult::Busy)
        return fail(L"YadaMusic could not access this profile. Close other copies of the player and try again.");
    if(status==ResetResult::Unsafe)
        return fail(L"YadaMusic found an unexpected file or linked folder. No data was deleted.");
    if(status!=ResetResult::Done)
        return fail(L"The reset was interrupted. Some data may remain. Reopen YadaMusic and try again.");
    if(hidden||reopenPlayer(root,custom,false))return 0;
    return fail(L"Your app data was deleted. Open YadaMusic again to finish restarting.");
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,PWSTR,int show){
    using namespace pm::startup;
    pm::startup::log.entry=ticks();
    pm::footprint::open();
    if(pm::footprint::log)pm::footprint::Sample{}.write("entry");
    double start=pm::now();
    if(FAILED(RoInitialize(RO_INIT_SINGLETHREADED)))return 2;
    int result=1;
    try{
        pm::startup::log.apartment=ticks();
        SetCurrentProcessExplicitAppUserModelID(pm::updates::root().empty()?L"YadaMusic.Windows":
            YADA_LYRIC_EFFECTS?L"YadaMusic.Windows.Full":L"YadaMusic.Windows.Lite");
        auto cfg=pm::parse();
        pm::startup::log.config=ticks();
        auto profile=cfg.root.lexically_normal();
        if(!profile.has_filename())profile=profile.parent_path();
        const bool custom=cfg.previousLibrary.empty(),hidden=cfg.hidden;
        auto app=std::make_unique<pm::App>(std::move(cfg),start);
        pm::startup::log.app=ticks();
        result=app->run(instance,show);
        if(!result&&app->resettingProfile()){
            app.reset();
            result=finishReset(profile,custom,hidden);
        }else if(!result&&app->restartingForUpdate()){
            app.reset();
            if(!reopenPlayer(profile,custom,true)){
                MessageBoxW(nullptr,L"Reopen YadaMusic from the Start menu to finish updating.",
                            L"Could not restart YadaMusic",MB_OK|MB_ICONWARNING);
                result=1;
            }
        }
    }catch(const std::exception& ex){
        auto msg=pm::wide(ex.what());
        OutputDebugStringW(msg.c_str());
        if(wcsstr(GetCommandLineW(),L"--deck-audio")||wcsstr(GetCommandLineW(),L"--deck-video")){
            std::string error=std::string(ex.what())+"\n";
            DWORD count{};WriteFile(GetStdHandle(STD_ERROR_HANDLE),error.data(),DWORD(error.size()),&count,nullptr);
        }else if(!wcsstr(GetCommandLineW(),L"--snapshot"))
            MessageBoxW(nullptr,msg.c_str(),L"YadaMusic could not start",MB_OK|MB_ICONERROR);
    }
    pm::footprint::close();
    RoUninitialize();return result;
}
