#include "ui/windows.h.inl"
#include <shellapi.h>
#include <shlobj.h>
#include <roapi.h>
#include <fstream>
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
        else if(flag==L"--snapshot"){cfg.snapshot=fs::absolute(next());cfg.preview=cfg.hidden=true;}
        else if(flag==L"--expanded")cfg.fullPlayer=true;
        else if(flag==L"--cover-lyrics")cfg.fullPlayer=cfg.coverLyrics=true;
#if YADA_LYRIC_EFFECTS
        else if(flag==L"--lyric-style")cfg.motionStyle=std::clamp(_wtoi(next().c_str()),0,int(kinetic::styles)-1);
        else if(flag==L"--lyric-tools")cfg.motionGroup=std::clamp(_wtoi(next().c_str()),0,int(kinetic::groups)-1);
#endif
        else if(flag==L"--up-next")cfg.showQueue=true;
        else if(flag==L"--together")cfg.listen=true;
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
                {L"lyrics",Page::Lyrics},{L"eq",Page::Equalizer},{L"remix",Page::Remix},{L"settings",Page::Settings},{L"stats",Page::Stats},
                {L"liked",Page::Liked},{L"playlists",Page::Playlists},{L"tuner",Page::Tuner},{L"history",Page::History},
                {L"explore",Page::Music},{L"charts",Page::Music},{L"moods",Page::Music},{L"releases",Page::Music},
                {L"music",Page::Home},{L"accounts",Page::Accounts}};
            if(auto it=pages.find(name);it!=pages.end())cfg.page=it->second;
            if(name==L"charts")cfg.section=yt::Page::Trending;
            if(name==L"moods")cfg.section=yt::Page::Moods;
            if(name==L"releases")cfg.section=yt::Page::Releases;
        }else if(!flag.starts_with(L"--"))cfg.paths.push_back(fs::absolute(flag));
    }
    LocalFree(args);return cfg;
}
void App::validateScenario(){
    static int i=0;
    inputStamp=now();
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
    case 9:go(Page::Equalizer);break;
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
    std::ofstream f(file);
    f<<std::format(R"({{
"firstPresentMs":{:.3f},"libraryPresentMs":{:.3f},"interactiveMs":{:.3f},
"graphicsReadyMs":{:.3f},"deviceReadyMs":{:.3f},"resumeReadMs":{:.3f},"indexReadyMs":{:.3f},"playButtonMs":{:.3f},
"playRequestMs":{:.3f},"launchToAudioMs":{:.3f},"playToAudioMs":{:.3f},"estimatedPlayToOutputMs":{:.3f},
"monitorHz":{:.2f},"presents":{},"intervalSamples":{},"intervalP50":{:.3f},"intervalP95":{:.3f},"intervalP99":{:.3f},
"drawP50":{:.3f},"drawP95":{:.3f},"drawP99":{:.3f},
"responseSamples":{},"inputToPresentP95":{:.3f},"inputToPresentP99":{:.3f},
"audioFrames":{},"underruns":{},"software":{},"firstAudioMs":{:.3f},"prepared":{},"transitions":{},
"searchMs":{:.3f},"serviceRequests":{},"bodyBytes":{},"decodedBytes":{},"connectionsReused":{},
"memoryHits":{},"diskHits":{},"coalesced":{},"retries":{},
"playerReplies":{},"adTimelines":{},"audioFormats":{},"directFormats":{},"cipheredFormats":{}
}})",first*1000,meaningful*1000,interactive*1000,
        graphics*1000,accelerated*1000,resume*1000,indexed*1000,playable*1000,
        between(start,playIntent),between(start,signal),between(playIntent,signal),between(playIntent,audio.firstPresentation),
        hz,presents,intervals.size(),
        value(intervals,.5),value(intervals,.95),value(intervals,.99),value(draws,.5),value(draws,.95),value(draws,.99),
        inputs.size(),value(inputs,.95),value(inputs,.99),audio.frames.load(),audio.underruns.load(),software,
        audio.firstAudioMs.load(),audio.prepared.load(),audio.transitions.load(),search,
        service.requests,service.transferred,service.bytes,service.reused,service.memoryHits,service.diskHits,
        service.coalesced,service.retries,service.playerReplies,service.adTimelines,service.audioFormats,service.directFormats,
        service.cipheredFormats);
}
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,PWSTR,int show){
    double start=pm::now();
    if(FAILED(RoInitialize(RO_INIT_SINGLETHREADED)))return 2;
    int result=1;
    try{
        SetCurrentProcessExplicitAppUserModelID(L"YadaMusic.Windows");
        auto cfg=pm::parse();
        auto app=std::make_unique<pm::App>(std::move(cfg),start);
        result=app->run(instance,show);
    }catch(const std::exception& ex){
        auto msg=pm::wide(ex.what());
        OutputDebugStringW(msg.c_str());
        if(!wcsstr(GetCommandLineW(),L"--snapshot"))
            MessageBoxW(nullptr,msg.c_str(),L"YadaMusic could not start",MB_OK|MB_ICONERROR);
    }
    RoUninitialize();return result;
}
