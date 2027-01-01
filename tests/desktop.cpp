// Drive the shipped UI through the public Windows accessibility surface.
// This test uses its own profile and a muted session.
#include "stream_origin.h"
#include "plugins/market.h"
#include "lyric_source.h"
#include "ui/native_edit.h"
#include "ui/queue_slice.h"
#include "vault.h"
#include "profile_reset.h"
#include "innertube/youtube.h"
#include "lan/room.h"
#include <ole2.h>
#include <uiautomation.h>
#include <nlohmann/json.hpp>
#include <psapi.h>
#include <bit>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <iostream>
#include <unordered_set>
using namespace pm;
int wmain(int argc,wchar_t** argv)try{
    constexpr auto toolsLabel=YADA_LYRIC_EFFECTS?L"Lyric effects and sync":L"Lyric sync and captions";
    if(argc<2||argc>3)return 2;
    setvbuf(stdout,nullptr,_IONBF,0);
    bool remix=argc==3&&View(argv[2])==L"--remix";
    bool manyVersions=argc==3&&View(argv[2])==L"--remix-versions";
    bool compactRemix=argc==3&&View(argv[2])==L"--remix-compact";
    bool emptyStudio=argc==3&&View(argv[2])==L"--studio-empty";
    bool firstDeck=argc==3&&View(argv[2])==L"--deck-first";
    bool shortcuts=argc==3&&View(argv[2])==L"--shortcuts";
    bool compactSettings=argc==3&&View(argv[2])==L"--settings-compact";
    bool reset=argc==3&&View(argv[2])==L"--reset";
    bool settingsPage=compactSettings||(argc==3&&View(argv[2])==L"--settings");
    bool narrowListening=argc==3&&View(argv[2])==L"--listening-compact";
    bool liveListening=argc==3&&View(argv[2])==L"--listening-online";
    bool listening=narrowListening||liveListening||(argc==3&&View(argv[2])==L"--listening");
    bool faders=argc==3&&View(argv[2])==L"--faders";
    bool startup=argc==3&&View(argv[2])==L"--startup";
    bool responsiveness=argc==3&&View(argv[2])==L"--responsiveness";
    bool collections=argc==3&&View(argv[2])==L"--collections";
    bool mixed=argc==3&&View(argv[2])==L"--mixed-library";
    bool roomListener=argc==3&&View(argv[2])==L"--room-listener";
    bool roomCollections=argc==3&&View(argv[2])==L"--room-collections";
    bool largeRoom=roomCollections||roomListener||(argc==3&&View(argv[2])==L"--room-queue");
    bool microphone=argc==3&&View(argv[2])==L"--microphone";
    bool discovery=argc==3&&View(argv[2])==L"--discovery";
    bool pulseCancel=argc==3&&View(argv[2])==L"--pulse-cancel";
    bool primeCancel=argc==3&&View(argv[2])==L"--prime-cancel";
    bool catalogActions=argc==3&&View(argv[2])==L"--catalog-actions";
    bool catalogClose=argc==3&&View(argv[2])==L"--catalog-close";
    bool refresh=argc==3&&View(argv[2])==L"--refresh";
    bool music=argc==3&&View(argv[2])==L"--music";
    bool duet=argc==3&&View(argv[2])==L"--duet";
    bool signIn=argc==3&&View(argv[2])==L"--sign-in-page";
    bool browserLinks=argc==3&&View(argv[2])==L"--browser-links";
    bool accounts=argc==3&&View(argv[2])==L"--accounts";
    bool compact=argc==3&&View(argv[2])==L"--compact";
    bool stage=argc==3&&View(argv[2])==L"--stage";
    bool lyricList=argc==3&&View(argv[2])==L"--lyrics-list";
    bool pulseRepair=argc==3&&View(argv[2])==L"--pulse-repair";
    bool pulse=pulseRepair||(argc==3&&View(argv[2])==L"--pulse");
    bool folderExit=argc==3&&View(argv[2])==L"--folder-exit";
    bool previewLayers=argc==3&&View(argv[2])==L"--preview-layers";
    bool previewLive=argc==3&&View(argv[2])==L"--preview-live";
    bool preview=previewLayers||previewLive||(argc==3&&(View(argv[2])==L"--preview"||View(argv[2])==L"--preview-compact"));
    bool compactGestures=argc==3&&(View(argv[2])==L"--gestures-compact"||View(argv[2])==L"--preview-compact");
    bool gestures=folderExit||preview||compactGestures||(argc==3&&View(argv[2])==L"--gestures");
    bool recording=argc==3&&View(argv[2])==L"--recording";
    bool recovery=argc==3&&View(argv[2])==L"--recovery";
    bool likedRadio=argc==3&&View(argv[2])==L"--liked-radio";
    std::unique_ptr<StreamOrigin> origin;
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    check(CoInitializeEx(nullptr,COINIT_MULTITHREADED));
    auto profile=exeDir()/std::format(L"interaction-state-{}-{}",GetCurrentProcessId(),GetTickCount64());
    fs::path application=argv[1];
    if(settingsPage){
        HMODULE binary=LoadLibraryExW(application.c_str(),nullptr,LOAD_LIBRARY_AS_DATAFILE);
        if(!binary)throw std::runtime_error("Cannot inspect theme captures");
        bool complete=true;
        for(int id=215;id<=218;++id){
            auto png=FindResourceW(binary,MAKEINTRESOURCEW(id),RT_RCDATA);
            complete&=png&&SizeofResource(binary,png)>0;
        }
        FreeLibrary(binary);
        if(!complete)throw std::runtime_error("Missing Home captures in Themes");
    }
    const auto components=application.parent_path();
    Str command=std::format(L"\"{}\" --mute --test-hidden --seconds 55 --profile \"{}\" --report \"{}\"",
        application.wstring(),profile.wstring(),(exeDir()/(startup?L"startup-metrics.json":mixed?L"mixed-metrics.json":
        roomCollections?L"room-collection-metrics.json":collections?L"collection-metrics.json":responsiveness?L"response-metrics.json":
        catalogActions?L"catalog-actions.json":catalogClose?L"catalog-close.json":
        microphone?L"mic-metrics.json":music?L"catalog-interaction.json":
        signIn?L"sign-in-interaction.json":L"interaction-metrics.json")).wstring());
    Ids originalQueue,sparse;
    auto remoteId=[](int index){return stableId(std::format(L"ytm:test_{:06}",index));};
    if(reset){
        Store db;db.open(profile);
        Track track;track.path=(profile/L"original.wav").wstring();track.id=stableId(track.path);
        track.title=L"Saved song";track.plays=5;track.liked=true;
        db.playlist(L"Saved playlist",{track.id},false,{track});
        db.save({{L"theme",L"2"},{L"recentSearch0",L"Saved query"}});
        for(auto folder:{L"cache",L"lyrics",L"YouTubeMusic.WebView2/Default"})fs::create_directories(profile/folder);
        for(auto file:{L"original.wav",L"notes.txt",L"lyrics/42.lrc",L"cache/vocal-example.sse",
                       L"catalog-cache.db",L"room.123.bgra",L"google.dat",L"ytm-session.dat",
                       L"YouTubeMusic.WebView2/Default/Cookies"})
            if(!writeText(profile/file,L"fixture"))throw std::runtime_error("Reset fixture missing");
        if(resetProfile(profile)!=ResetResult::Busy)throw std::runtime_error("Reset ignored open database");
        command+=L" --page settings --size 1440x960 --dpi 96";
    }else if(refresh){
        Store db;db.open(profile);
        Track t;t.path=L"ytm:videoSwitch";t.id=stableId(t.path);t.title=L"Switch fixture";t.artist=L"Test";t.duration=83;
        db.playlist(L"",{t.id},false,{t});
        db.save({{L"videoEnabled",L"1"},{L"autoplayRadio",L"0"},{L"syncSources",L"0"},{L"onlineSuggestions",L"0"}});
        command+=L" --page releases --size 1480x940 --dpi 96";
    }else if(catalogActions||catalogClose){
        Store db;db.open(profile);
        db.save({{L"autoplayRadio",L"0"},{L"syncSources",L"0"},{L"onlineSuggestions",L"0"}});
        command+=L" --page explore --size 1480x1020 --dpi 96 --seconds 75";
    }else if(primeCancel){
        Store db;db.open(profile);
        Track t;t.path=L"ytm:primeCancel";t.id=stableId(t.path);t.plays=1;
        t.title=L"Saved";t.artist=L"Fixture";t.duration=83;
        Track analysis;analysis.path=L"ytm:pulseCancel";analysis.id=stableId(analysis.path);
        analysis.title=L"Analysis";analysis.artist=L"Fixture";analysis.duration=83;
        Track next;next.id=11;next.title=L"Following";next.artist=L"Fixture";next.duration=83;
        next.path=(exeDir()/L"test-signals"/L"Sweep.m4a").wstring();
        db.playlist(L"",{t.id,analysis.id,next.id},false,{t,analysis,next});
        db.save({{L"autoplayRadio",L"0"},{L"onlineSuggestions",L"0"},{L"syncSources",L"0"},{L"cache",L"64"}});
        command+=L" --size 1480x1020 --dpi 96";
    }else if(pulseCancel||discovery){
        Store db;db.open(profile);
        if(pulseCancel){
            Track t;t.path=L"ytm:pulseCancel";t.id=stableId(t.path);
            t.title=L"Analysis";t.artist=L"Fixture";t.duration=83;
            db.playlist(L"",{t.id},false,{t});
        }
        db.save({{L"autoplayRadio",L"0"},{L"onlineSuggestions",L"0"}});
        command+=L" --page library --size 1480x1020 --dpi 96";
    }else if(microphone){
        Store db;db.open(profile);
        Track t;t.id=11;t.title=L"Signal";t.artist=L"Test";t.duration=83;
        t.path=(exeDir()/L"test-signals"/L"Sweep.m4a").wstring();
        db.playlist(L"",{t.id},false,{t});
        db.save({{L"autoplayRadio",L"0"},{L"syncSources",L"0"}});
        command+=L" --page remix --size 1920x1080 --dpi 96";
    }else if(responsiveness||largeRoom||collections||mixed){
        Store db;db.open(profile);
        auto file=(exeDir()/L"test-signals"/L"Sweep.m4a").wstring();
        std::vector<Track> rows(30000);
        for(size_t i=0;i<rows.size();++i){
            auto& t=rows[i];t.id=i+10;t.path=file;t.duration=83;
            t.title=std::format(L"Song {:05}",i);
            t.artist=std::format(L"Artist {:05}",(i+14000)%rows.size());
            t.album=std::format(L"Record {:04}",i%1500);
            if(i==29999){t.liked=true;t.last=1700000010;t.plays=7;}
            if(i==16000){t.last=1700000000;t.plays=11;}
            if(collections){t.plays=2;t.last=1700000000+i;}
            originalQueue.push_back(t.id);
        }
        originalQueue.insert(originalQueue.begin()+3,11); // The current song is its second occurrence.
        if(roomCollections){
            rows[1].album=rows[29998].album=L"Related pair";
            rows[3].album=L"Only one";
            // Every local occurrence precedes the first shareable song.
            for(int i=0;i<3;++i)sparse.insert(sparse.end(),originalQueue.begin(),originalQueue.end());
            originalQueue.resize(7);
            std::vector<Track> online;
            for(unsigned i=0;i<lan::maxCollection;++i){
                int n=i==1?0:int(i);
                if(i!=1){
                    Track t;t.id=remoteId(n);t.path=std::format(L"ytm:test_{:06}",n);
                    t.title=std::format(L"Selection {:05}",n);t.artist=L"Guest";t.duration=90;
                    online.push_back(std::move(t));
                }
                sparse.push_back(remoteId(n));
            }
            db.playlist(L"Sparse",sparse,false,online);
        }
        db.playlist(L"",originalQueue,false,rows);
        db.save({{L"autoplayRadio",L"0"},{L"syncSources",L"0"},{L"onlineSuggestions",L"0"},
                 {L"cursor",L"3"},{L"position",L"17000"}});
        if(mixed){
            // Synthetic metadata only. The playable queue stays local.
            Ids list;
            for(int i=0;i<int(rows.size());++i){
                auto& t=rows[i];t={};
                t.id=remoteId(i);t.path=std::format(L"ytm:test_{:06}",i);
                t.title=std::format(L"Virtual {:05}",i);t.artist=L"Test";
                t.plays=3;t.last=1800000000+i;t.liked=i==0;
                list.push_back(t.id);
            }
            db.playlist(L"Temporary",list,false,rows);
            db.playlist(L"Keep",{list[2],list[2],list[3]});
            db.save({{L"marks"+std::to_wstring(list[1]),L"5.00 "}});
        }else if(collections){
            // A missing library record and a repeated occurrence in a
            // large playlist must survive all transitions in the right order.
            Ids playlist(originalQueue.rbegin(),originalQueue.rend());
            playlist.insert(playlist.begin()+1,999999);
            db.playlist(L"Large list",playlist);
        }else if(responsiveness){
            Settings positions;
            for(auto& t:rows)if(t.id!=11)positions[L"marks"+std::to_wstring(t.id)]=L"5.00 ";
            db.save(positions);
            db.playlist(L"Large list",Ids(originalQueue.rbegin(),originalQueue.rend()));
        }
        command+=L" --page library --size 1480x900 --dpi 96 --seconds 95";
    }else if(startup){
        Store db;db.open(profile);
        // A duplicate tests the saved occurrence, not only the song ID.
        auto file=(exeDir()/L"test-signals"/L"Sweep.m4a").wstring();
        std::vector<Track> rows(30000);
        for(size_t i=0;i<rows.size();++i){
            auto& t=rows[i];t.id=i+10;t.path=file;t.artist=L"Test";t.duration=83;
            t.title=std::format(L"Bài hát {:05}",rows.size()-i);
        }
        rows[1].plays=1;
        db.playlist(L"",{11,14,12,11,13},false,rows);
        db.remove(14); // A hole before the second occurrence must not change the live song.
        db.save({{L"autoplayRadio",L"0"},{L"syncSources",L"0"},{L"cursor",L"3"},{L"position",L"42300"},
                 {L"shuffle",L"1"},{L"originalOrder",L"11 11 12 13 "},{L"marks11",L"17.5 "}});
        command+=L" --page settings --size 1248x760 --dpi 96";
    }else if(pulse){
        Store store;store.open(profile);
        Track t;
        t.title=L"Motion";t.artist=L"Test";t.duration=6;
        t.path=(profile/L"Motion.wav").wstring();t.id=stableId(t.path);
        fs::copy_file(exeDir()/L"test-signals-rhythm.wav",t.path);
        auto dir=profile/L"Songs"/L"fixture";
        fs::create_directories(dir);
        fs::copy_file(t.path,dir/L"test.wav");
        for(auto name:{"Easy","Hard"}){
            std::ofstream(dir/(std::string(name)+".osu"))
                <<"osu file format v14\n[General]\nAudioFilename: test.wav\n[Metadata]\nTitle:Local test map\nArtist:Test\nVersion:"
                <<name<<"\n[Difficulty]\nApproachRate:5\n[HitObjects]\n64,192,1500,1,0\n320,100,2500,1,0\n";
        }
        auto apply=[&](plugins::Operation op){
            plugins::Store state;
            state.load(profile,false);
            state.market=components/L"PluginStore";
            state.refreshMarket();
            auto item=state.find("native-osu");
            if(!item||!state.mutate(op,size_t(item-state.entries.data())))
                throw std::runtime_error("Build the signed osu test feed first");
            state.commit(profile);
            plugins::collectPackages(profile,state);
            return item->module?item->module->directory:fs::path{};
        };
        auto installed=apply(plugins::Install);
        if(pulseRepair){
            for(auto file:{L"YadaOsu.exe",L"pulse_aria.dll",L"YadaPulse.exe"}){
                if(file==std::wstring_view(L"YadaPulse.exe")&&!fs::exists(installed/file))continue;
                fs::remove(installed/file);
                plugins::Store check;check.load(profile,false);
                if(check.active("native-osu"))throw std::runtime_error("Missing payload accepted");
                apply(plugins::Remove);
                installed=apply(plugins::Install);
            }
        }
        command+=L" --osu-fixture \""+profile.wstring()+L"\"";
        store.playlist(L"",{t.id},false,{t});
        store.save({{L"autoplayRadio",L"0"},{L"syncSources",L"0"},{L"repeat",L"2"},{L"interfaceStyle",L"0"}});
        command+=L" --page library --size 1248x784 --dpi 96 --at 1.5 --seconds 85";
    }else if(recovery||likedRadio){
        Store store;store.open(profile);
        std::vector<Track> rows;
        Ids order;
        auto add=[&](Str name,Str path,Str artist=L"Test"){
            Track t;
            t.title=std::move(name);t.path=std::move(path);t.artist=std::move(artist);
            t.id=stableId(t.music()?t.path:t.title);t.liked=likedRadio;t.duration=83;
            order.push_back(t.id);rows.push_back(std::move(t));
        };
        auto file=(exeDir()/L"test-signals"/L"Pulse.m4a").wstring();
        if(recovery){
            origin=std::make_unique<StreamOrigin>();
            add(L"Recover",origin->base+L"/drop.m4a");
            add(L"Missing",(profile/L"absent.m4a").wstring());
            add(L"Healthy",file);
            add(L"Cooldown",origin->base+L"/cooldown.m4a");
            add(L"Manual",file);
            command+=L" --page queue --at 12.25";
        }else{
            add(L"A local song",file);
            add(L"Blinding Lights",L"ytm:J7p4bzqLvCw",L"The Weeknd");
            // More than the radio prefetch threshold. The original bug
            // queued these unrelated local favourites after the seed.
            for(int i=1;i<=12;++i)add(std::format(L"Nhạc cục bộ {:02}",i),file);
            command+=L" --page liked";
        }
        store.playlist(L"",order,false,rows);
        store.save({{L"autoplayRadio",likedRadio?L"1":L"0"},{L"syncSources",L"0"}});
        command+=L" --size 1248x784 --dpi 96 --seconds 60";
    }
    else if(music)command+=L" --query \"Sơn Tùng M-TP\"";
    else if(duet)command+=L" --size 1280x800 --dpi 96 --query \""+test::lyricRecording().title+L"\" --seconds 90";
    else if(firstDeck){
        Store store;store.open(profile);
        Track t;t.title=L"First deck";t.id=stableId(t.title);t.duration=83;
        t.path=(exeDir()/L"test-signals"/L"Pulse.m4a").wstring();
        store.playlist(L"",{},false,{t});
        store.save({{L"autoplayRadio",L"0"},{L"syncSources",L"0"}});
        command+=L" --page remix --size 1248x800 --dpi 96 --seconds 60";
    }
    else if(emptyStudio)command+=L" --page remix --size 620x565 --dpi 144 --light";
    else if(gestures||remix||manyVersions||compactRemix||shortcuts||listening||faders||settingsPage||lyricList){
        Store store;store.open(profile);
        std::vector<Track> library;
        Ids order;
        for(int i=1;i<=36;++i){
            Track t;
            t.title=std::format(L"Song {:02}",i);t.id=stableId(t.title);
            // Model a local copy of the same recording the host will play.
            // Keep the fixture offline while sharing its stable recording ID.
            if(listening&&i==1)t.id=stableId(L"ytm:sameTrack01");
            t.path=(exeDir()/L"test-signals"/L"Pulse.m4a").wstring();
            t.artist=i==1?L"An; Bình":i==2?L"Bình":L"Test";
            if(previewLayers&&i==3)t.artist=L"Vy; Vân; Vinh; Vũ; Xuân; Yên; Yến";
            t.album=L"Diagnostics";t.duration=83;t.plays=1;t.last=i;t.liked=true;
            order.push_back(t.id);library.push_back(std::move(t));
        }
        // The DJ picker must reach songs which are absent from the queue.
        if(remix){order.resize(4);store.save({{L"queueManualEnd",L"2"}});}
        store.playlist(L"",order,false,library);
        if(compactRemix)store.change(VersionOp::Save,{0,order.front(),L"Hall profile",studioPreset(9)});
        if(manyVersions){
            // Descending by timestamp and id. The source is first and its
            // oldest numbered copy is just above the end of the scroll range.
            for(int i=2;i<=900;++i)
                store.change(VersionOp::Save,{0,order.front(),std::format(L"Warm ({})",i),studioPreset(1)});
            store.change(VersionOp::Save,{0,order.front(),L"Warm",studioPreset(9)});
            store.change(VersionOp::Save,{0,order[1],L"Warm (901)",studioPreset(2)});
        }
        for(int i=1;i<=12;++i)store.playlist(std::format(L"List {:02}",i),order);
        if(preview){
            store.playlist(L"List 02",{order[3],order[1],order[3],order[5]});
            store.playlist(L"List 03",{});
            store.save({{L"marks"+std::to_wstring(order[1]),L"8 17 23 "}});
            if(previewLayers){
                store.playlist(L"List 04",{order[5],order[3],order[5],order[1]});
                store.save({{L"onlineSuggestions",L"0"}});
            }
        }
        store.save({{L"autoplayRadio",L"0"},{L"syncSources",L"0"}});
        if(folderExit||lyricList)store.save({{L"interfaceStyle",L"0"}});
        if(lyricList){
            origin=std::make_unique<StreamOrigin>();
            store.save({{L"syncSources",L"1"},{L"lyricSource",L"embedded"},
                {L"lyricSource."+std::to_wstring(order.front()),L"files"}});
        }
        if(settingsPage){
            // Upgrade a pre-Studio profile. A song edit through the new
            // shortcut must leave these inherited master settings intact.
            store.save({{L"eq",L"1"},{L"preset",L"-1"},{L"bass",L"2"},{L"band5",L"-3"},
                        {L"enhance2",L"27"},{L"speedMode",L"2"},{L"speedPercent",L"115"}});
        }
        if(narrowListening){
            auto key=L"room."+std::to_wstring(stableId(L"profile:"))+L".";
            lan::Portrait portrait{};
            portrait.fill(0xff183d9b);
            std::ofstream out(profile/(key+L"bgra"),std::ios::binary);
            out.write(reinterpret_cast<const char*>(portrait.data()),sizeof(portrait));
            // Compact room drags must also work without row animations.
            store.save({{key+L"photo",L"1"},{L"reduced",L"1"}});
        }
        command+=(compactGestures||compactRemix||narrowListening)?L" --page library --size 620x565 --dpi 144 --track 1":
            L" --page library --size 1248x760 --dpi 96 --track 1";
        command+=gestures&&!compactGestures&&!preview?L" --seconds 150":L" --seconds 115";
    }
    else if(accounts){
        // Both profiles are synthetic. Check the same local identity in
        // Settings, Accounts and a loopback-only listening room.
        vault::save(profile/L"ytm-session.dat",R"({"active":"ym_a","accounts":[
            {"profile":"ym_a","name":"First profile","cookie":"SAPISID=fixture-a"},
            {"profile":"ym_b","name":"Second profile","cookie":"SAPISID=fixture-b"}
        ]})",L"YadaMusic WebView2 session v1");
        command+=L" --page settings --size 740x680 --dpi 96";
    }
    else if(browserLinks)command+=L" --size 1248x1080 --dpi 96";
    else if(signIn)command+=L" --size 620x565 --dpi 144 --seconds 110";
    else if(recording){
        // Simulate upgrading a profile with an old line-only LRCLIB entry.
        auto t=test::lyricRecording();
        Store store;
        store.open(profile);
        store.playlist(L"",{t.id},false,{t});
        store.save({{L"autoplayRadio",L"0"}});
        fs::create_directories(profile/L"cache");
        if(!writeText(lyricPath(profile,t.id),L"[00:01]Old timing\n[00:59]Cached"))
            throw std::runtime_error("Could not seed the lyric cache");
        command+=L" --page library --size 1248x760 --dpi 96 --at 13 --seconds 85";
    }
    else command+=L" \""+(exeDir()/L"test-signals").wstring()+L"\"";
    // These scenarios exercise the Material drawer, toolbar or side player.
    // The wide Settings scenario starts with no saved layout.
    if(compactSettings||refresh||accounts||browserLinks||gestures||largeRoom||reset||
       previewLive||listening||collections||shortcuts||faders){
        Store style;style.open(profile);
        style.save({{L"interfaceStyle",L"0"}});
    }
    if(remix)command+=L" --size 1250x900";
    if(shortcuts)command+=L" --page remix --size 1920x1080 --track 1 --dpi 96";
    if(settingsPage)command+=compactSettings?L" --page settings --size 620x565 --dpi 144 --light":
        L" --page settings --size 1600x900 --dpi 96 --dark";
    if(compact)command+=L" --size 620x565 --dpi 144 --page eq";
    STARTUPINFOW si{};si.cb=sizeof(si);si.dwFlags=STARTF_USESHOWWINDOW;si.wShowWindow=SW_SHOWNOACTIVATE;
    PROCESS_INFORMATION pi{};
    auto started=now();
    if(!CreateProcessW(application.c_str(),command.data(),nullptr,nullptr,FALSE,0,nullptr,nullptr,&si,&pi))return 3;
    Handle process(pi.hProcess),thread(pi.hThread);
    // Other local test instances can advertise rooms at the same time.
    // Long display names exercise the icon-only singer controls on narrow windows.
    auto roomName=narrowListening?std::format(L"Hoàng Minh Anh {}",pi.dwProcessId):std::format(L"Minh{}",pi.dwProcessId);
    HWND hwnd=nullptr;
    struct Window {DWORD pid;HWND value;};Window info{pi.dwProcessId,{}};
    for(int i=0;i<150&&!hwnd;i++){
        EnumWindows([](HWND h,LPARAM value)->BOOL{
            auto& info=*reinterpret_cast<Window*>(value);
            DWORD pid=0;GetWindowThreadProcessId(h,&pid);
            wchar_t cls[128]{};GetClassNameW(h,cls,128);
            if(pid==info.pid&&!wcscmp(cls,L"YadaMusic.Desktop")){info.value=h;return FALSE;}return TRUE;
        },LPARAM(&info));hwnd=info.value;if(!startup||!hwnd)Sleep(startup?10:40);
    }
    if(!hwnd)throw std::runtime_error("App window not found");
    struct Close {HWND hwnd;~Close(){if(hwnd)PostMessageW(hwnd,WM_CLOSE,0,0);}}close{hwnd};
    ComPtr<IUIAutomation> uia;check(CoCreateInstance(CLSID_CUIAutomation,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&uia)));
    ComPtr<IUIAutomationElement> root;check(uia->ElementFromHandle(hwnd,&root));
    if(!root)throw std::runtime_error("No UI Automation root for the app window");
    // The hidden window is created before the first frame and before the
    // initial music folder has finished importing on a cold start.
    bool firstControl=true;
    auto find=[&](const wchar_t* label,DWORD waitMs=0){
        VARIANT v{};v.vt=VT_BSTR;v.bstrVal=SysAllocString(label);
        ComPtr<IUIAutomationCondition> cond;check(uia->CreatePropertyCondition(UIA_NamePropertyId,v,&cond));VariantClear(&v);
        ComPtr<IUIAutomationElement> elem;
        auto deadline=GetTickCount64()+(waitMs?waitMs:pulse?45000:signIn?28000:firstControl?20000:music||duet||liveListening||previewLive?14000:5000);
        firstControl=false;
        while(!elem&&GetTickCount64()<deadline){
            if(WaitForSingleObject(process,startup?5:65)!=WAIT_TIMEOUT)
                throw std::runtime_error("App exited while waiting for "+utf8(label));
            check(root->FindFirst(TreeScope_Children,cond.Get(),&elem));
        }
        if(!elem){
            ComPtr<IUIAutomationCondition> any;check(uia->CreateTrueCondition(&any));
            ComPtr<IUIAutomationElementArray> nodes;check(root->FindAll(TreeScope_Children,any.Get(),&nodes));
            int count{};if(nodes)check(nodes->get_Length(&count));
            for(int i=0;i<count;++i){
                ComPtr<IUIAutomationElement> item;
                if(FAILED(nodes->GetElement(i,&item))||!item)continue;
                BSTR name{};if(SUCCEEDED(item->get_CurrentName(&name))&&name){printf("[%s]",utf8(name).c_str());SysFreeString(name);}
            }
            throw std::runtime_error("Missing control: "+utf8(label));
        }
        return elem;
    };
    auto invokePattern=[&](const wchar_t* label){
        auto element=find(label);
        ComPtr<IUIAutomationInvokePattern> inv;
        check(element->GetCurrentPatternAs(UIA_InvokePatternId,IID_PPV_ARGS(&inv)));
        if(!inv)throw std::runtime_error("Missing invoke pattern");
        return inv;
    };
    auto invoke=[&](const wchar_t* label){
        check(invokePattern(label)->Invoke());printf("Invoked %s\n",utf8(label).c_str());Sleep(150);
    };

    auto expectHidden=[&](const wchar_t* label){
        VARIANT v{};v.vt=VT_BSTR;v.bstrVal=SysAllocString(label);
        ComPtr<IUIAutomationCondition> cond;check(uia->CreatePropertyCondition(UIA_NamePropertyId,v,&cond));VariantClear(&v);
        ComPtr<IUIAutomationElement> found;check(root->FindFirst(TreeScope_Children,cond.Get(),&found));
        if(found)throw std::runtime_error("Covered player control still accessible: "+utf8(label));
    };
    auto checkPinnedQueue=[&]{
        RECT seek{},header{};
        check(find(L"Collapse Up next")->get_CurrentBoundingRectangle(&header));
        check(find(L"Seek")->get_CurrentBoundingRectangle(&seek));
        if(seek.bottom>header.top)throw std::runtime_error("Pinned queue overlaps the playback timeline");
    };
    auto slider=[&](const wchar_t* label,double value){
        auto element=find(label);ComPtr<IUIAutomationRangeValuePattern> p;
        check(element->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&p)));
        if(!p)throw std::runtime_error("Missing range pattern");
        check(p->SetValue(value));double n=0;
        double tolerance=View(label)==L"Volume"?.005:.6;
        for(int i=0;i<35;++i){
            Sleep(35);check(p->get_CurrentValue(&n));
            if(std::abs(value-n)<=tolerance)break;
            if(i==13&&View(label)==L"Seek")check(p->SetValue(value));
        }
        printf("%s: %.2f\n",utf8(label).c_str(),n);
        if(std::abs(value-n)>tolerance)throw std::runtime_error("Range value mismatch");
    };
    auto scrollBy=[&](double distance){
        ComPtr<IUIAutomationRangeValuePattern> range;
        check(find(L"Scroll")->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&range)));
        double offset{},maximum{};check(range->get_CurrentValue(&offset));check(range->get_CurrentMaximum(&maximum));
        slider(L"Scroll",std::clamp(offset+distance,0.,maximum));Sleep(180);
    };
    auto drag=[&](const wchar_t* label,int dx,int dy,bool flick=false,int reverseY=0){
        // Only address the test process. A system cursor or foreground
        // window isn't needed to exercise capture, release and hit testing.
        Sleep(435);
        RECT rect{};
        check(find(label)->get_CurrentBoundingRectangle(&rect));
        POINT start{(rect.left+rect.right)/2,(rect.top+rect.bottom)/2};
        ScreenToClient(hwnd,&start);
        int dpi=compact||compactGestures||compactSettings?144:gestures||duet||settingsPage||lyricList?96:GetDpiForWindow(hwnd);
        auto move=[&](UINT msg,int step){
            int x=start.x+MulDiv(dx*step,dpi,96*18);
            int y=start.y+MulDiv(dy*step,dpi,96*18);
            if(!PostMessageW(hwnd,msg,msg==WM_LBUTTONUP?0:MK_LBUTTON,MAKELPARAM(x,y)))
                throw std::runtime_error("Could not post test gesture");
        };
        move(WM_LBUTTONDOWN,0);
        for(int i=1;i<=18;i++){Sleep(flick?7:13);move(WM_MOUSEMOVE,i);}
        if(reverseY){
            start.x+=MulDiv(dx,dpi,96);start.y+=MulDiv(dy,dpi,96);
            dx=0;dy=reverseY;
            for(int i=1;i<=18;i++){Sleep(13);move(WM_MOUSEMOVE,i);}
        }
        if(!flick)Sleep(108);
        move(WM_LBUTTONUP,18);
        printf("Dragged %s from (%ld,%ld) by (%d, %d) at %d DPI\n",utf8(label).c_str(),start.x,start.y,dx,dy,dpi);
        Sleep(240);
    };
    auto catalogOrder=[&](int base){
        Ids ids;
        for(int i=0;i<2500;++i)if(i!=1)ids.push_back(remoteId(base+(i==3?0:i)));
        return ids;
    };
    auto gate=[&](const wchar_t* name){
        auto fixture=microphone?L"Mic":discovery?L"Discovery":L"Reader";
        auto path=std::format(L"Local\\YadaMusic.{}.{}.{}",fixture,pi.dwProcessId,name);
        auto event=OpenEventW(SYNCHRONIZE|EVENT_MODIFY_STATE,FALSE,path.c_str());
        if(!event)throw std::runtime_error("Missing simulated "+utf8(fixture)+" endpoint");
        return Handle(event);
    };
    auto blocked=[](HANDLE phase){
        if(WaitForSingleObject(phase,3500)!=WAIT_OBJECT_0)
            throw std::runtime_error("Expected worker phase did not start");
    };
    auto probeUI=[&](HANDLE event,HANDLE resume,const char* phase){
        blocked(event);
        DWORD_PTR result{};
        auto start=now();
        if(!SendMessageTimeoutW(hwnd,WM_NULL,0,0,SMTO_BLOCK|SMTO_ABORTIFHUNG,1200,&result)){
            SetEvent(resume);
            throw std::runtime_error(std::string("UI waited during ")+phase);
        }
        printf("UI probe during blocked %s %.3f ms\n",phase,(now()-start)*1000);
    };
    if(reset){
        invoke(L"Privacy settings");
        PostMessageW(hwnd,WM_KEYDOWN,VK_END,1);Sleep(450);
        auto openReset=[&]{
            invoke(L"Delete all app data");
            BOOL enabled=TRUE;
            check(find(L"Delete and restart")->get_CurrentIsEnabled(&enabled));
            if(enabled)throw std::runtime_error("Reset enabled before acknowledgement");
            invoke(L"I understand this cannot be undone");
            check(find(L"Delete and restart")->get_CurrentIsEnabled(&enabled));
            if(!enabled)throw std::runtime_error("Reset blocked after acknowledgement");
        };
        openReset();invoke(L"Cancel");
        find(L"Delete all app data");
        if(!fs::exists(profile/L"google.dat")||!fs::exists(profile/L"lyrics/42.lrc"))
            throw std::runtime_error("Cancelling reset deleted data");
        openReset();invoke(L"Delete and restart");
    }else if(primeCancel){
        auto reading=gate(L"reading"),stopping=gate(L"stopping"),resume=gate(L"resume");
        auto resumePrime=gate(L"resumePrime");
        struct ReleaseReaders {
            HANDLE prime,pulse;
            ~ReleaseReaders(){SetEvent(prime);SetEvent(pulse);}
        } release{resumePrime,resume};
        find(L"Next song");
        blocked(reading);
        invoke(L"Next song");
        probeUI(stopping,resumePrime,"resume cancellation");
        find(L"Analysis");
        invoke(L"Pause");
#if YADA_FULL
        // Opening the new Pulse page never requests an analysis stream.
        expectHidden(L"Choose osu! difficulty");expectHidden(L"Search storyboards");
#endif
        SetEvent(resume);
        invoke(L"Next song");
        find(L"Following");
        invoke(L"Pause");
        SetEvent(resumePrime);
        find(L"Play");
    }else if(pulseCancel){
        invoke(L"Current song options");expectHidden(L"Pulse");
        PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);Sleep(250);
        expectHidden(L"Search storyboards");expectHidden(L"Choose osu! difficulty");
        expectHidden(L"osu! Library");expectHidden(L"osu");
    }else if(discovery){
        auto polling=gate(L"polling"),closing=gate(L"closing"),resume=gate(L"resume");
        auto probe=[&](HANDLE event,const char* phase){probeUI(event,resume,phase);};
        invoke(L"Listen together");probe(polling,"poll");
        invoke(L"Refresh networks");invoke(L"Use an invite");find(L"Paste invite");
        SetEvent(resume);probe(closing,"refresh");
        invoke(L"Nearby rooms");expectHidden(L"Join Result 1");
        SetEvent(resume);find(L"Join Result 2");expectHidden(L"Join Result 1");
        invoke(L"Back to player");probe(closing,"back");
        invoke(L"Listen together");find(L"Use an invite");expectHidden(L"Join Result 2");
        SetEvent(resume);find(L"Join Result 3");
        invoke(L"Create room");probe(closing,"create");
        find(L"Copy invite");SetEvent(resume);
        invoke(L"End room");find(L"Join Result 4");
    }else if(refresh){
#if YADA_FULL
        auto button=L"Switch between image and video";
        auto mode=[&](View expected){
            BSTR value{};check(find(button)->get_CurrentItemStatus(&value));
            bool matches=value&&expected==value;SysFreeString(value);
            if(!matches)throw std::runtime_error("Unexpected cover switch state");
        };
        auto videoOpened=gate(L"videoOpened");
        mode(L"Image");
        if(WaitForSingleObject(videoOpened,200)!=WAIT_TIMEOUT)
            throw std::runtime_error("Paused restore opened a video stream");
        invoke(button);mode(L"Video");blocked(videoOpened);
        drag(button,-36,0);mode(L"Image");
#else
        expectHidden(L"Switch between image and video");
#endif
        RECT add{},controls{};
        check(find(L"Add music")->get_CurrentBoundingRectangle(&add));
        check(find(L"Control center")->get_CurrentBoundingRectangle(&controls));
        if(controls.left-add.right>3||controls.left<add.right||controls.top!=add.top)
            throw std::runtime_error("Disconnected toolbar controls");
        drag(L"Edition 0 · Album",0,35);
        find(L"Edition 0 · Album");
        RECT card{};check(find(L"Edition 0 · Album")->get_CurrentBoundingRectangle(&card));
        POINT hover{(card.left+card.right)/2,(card.top+card.bottom)/2};ScreenToClient(hwnd,&hover);
        drag(L"Edition 0 · Album",0,174);
#if YADA_FULL
        auto park=[&](int dy){PostMessageW(hwnd,WM_MOUSEMOVE,0,MAKELPARAM(hover.x,hover.y+dy));};
        park(174);
        POINT wheelPoint{hover.x,hover.y+174};ClientToScreen(hwnd,&wheelPoint);
        PostMessageW(hwnd,WM_MOUSEWHEEL,MAKEWPARAM(0,-WHEEL_DELTA),MAKELPARAM(wheelPoint.x,wheelPoint.y));
        Sleep(1070);expectHidden(L"Close preview");expectHidden(L"Edition 1 · Album");
        Sleep(570);park(0);Sleep(920);expectHidden(L"Close preview");
        find(L"Edition 1 · Album");Sleep(900);expectHidden(L"Close preview");
        park(12);Sleep(920);expectHidden(L"Close preview");
#else
        find(L"Edition 1 · Album",900);expectHidden(L"Close preview");
#endif
        invoke(L"Explore Singles & EPs");
        find(L"Try again");find(L"Edition 1 · Album");
        invoke(L"Try again");find(L"Full discography · Album");
        expectHidden(L"Try again");
        Sleep(600);
        RECT pill{};check(find(L"Search music")->get_CurrentBoundingRectangle(&pill));
        POINT p{(pill.left+pill.right)/2,(pill.top+pill.bottom)/2};ScreenToClient(hwnd,&p);
        auto contact=[&](UINT msg,int dy=0){
            PostMessageW(hwnd,msg,msg==WM_LBUTTONDOWN?MK_LBUTTON:0,MAKELPARAM(p.x,p.y+dy));
        };
        auto holdIsland=[&]{
            check(find(L"Search music")->get_CurrentBoundingRectangle(&pill));
            p={(pill.left+pill.right)/2,(pill.top+pill.bottom)/2};ScreenToClient(hwnd,&p);
            contact(WM_LBUTTONDOWN);Sleep(690);contact(WM_LBUTTONUP);
        };
        auto outsideIsland=[&](POINT pt){
            POINT screen=pt;ClientToScreen(hwnd,&screen);
            DWORD_PTR hit{};
            if(!SendMessageTimeoutW(hwnd,WM_NCHITTEST,0,MAKELPARAM(screen.x,screen.y),
                  SMTO_BLOCK|SMTO_ABORTIFHUNG,1500,&hit)||hit!=HTCLIENT)
                throw std::runtime_error("Outside press would drag the window instead of closing the Island");
            auto xy=MAKELPARAM(pt.x,pt.y);
            PostMessageW(hwnd,WM_LBUTTONDOWN,MK_LBUTTON,xy);
            PostMessageW(hwnd,WM_LBUTTONUP,0,xy);
            find(L"Search music");Sleep(430);
            expectHidden(L"Collapse Island");expectHidden(L"Open library");expectHidden(L"Dismiss search");
        };
        contact(WM_MOUSEMOVE);Sleep(875);expectHidden(L"Dismiss search");expectHidden(L"Collapse Island");
        holdIsland();find(L"Open library");expectHidden(L"Seek in Island");
        outsideIsland({16,36});find(L"Full discography · Album");
        holdIsland();find(L"Open library");
        invoke(L"Search music");find(L"Dismiss search");invoke(L"Dismiss search");Sleep(600);
        slider(L"Seek",8);slider(L"Volume",.5);
        auto checkLevel=[&](double expected){
            ComPtr<IUIAutomationRangeValuePattern> level;
            check(find(L"Volume")->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&level)));
            double v=0;check(level->get_CurrentValue(&v));
            if(std::abs(v-expected)>.028)throw std::runtime_error("Island horizontal volume gesture");
        };
        drag(L"Search music",71,2);checkLevel(.75);
        drag(L"Search music",-71,-2);checkLevel(.50);
        drag(L"Search music",1,-32);find(L"Dismiss search");
        invoke(L"Dismiss search");Sleep(610);
        holdIsland();
        find(L"Open Apple Lyrics");find(L"Seek in Island");
        invoke(L"Collapse Island");Sleep(625);
        PostMessageW(hwnd,WM_KEYDOWN,'F',1);find(L"Collapse player");Sleep(520);
        RECT collapse{};check(find(L"Collapse player")->get_CurrentBoundingRectangle(&collapse));
        POINT covered{(collapse.left+collapse.right)/2,(collapse.top+collapse.bottom)/2};
        ScreenToClient(hwnd,&covered);
        holdIsland();find(L"Seek in Island");expectHidden(L"Close preview");
        // A click on the covered player's collapse button dismisses just the Island.
        outsideIsland(covered);find(L"Collapse player");
        holdIsland();find(L"Collapse Island");
        PostMessageW(hwnd,WM_ACTIVATE,WA_INACTIVE,0);find(L"Collapse player");
        expectHidden(L"Collapse Island");Sleep(410);
        invoke(L"Collapse player");find(L"Full discography · Album");Sleep(530);
        drag(L"Search music",0,35);find(L"Search music");expectHidden(L"Collapse Island");
        RECT beforeLyrics{},duringLyrics{};
        check(GetWindowRect(hwnd,&beforeLyrics)?S_OK:E_FAIL);
        drag(L"Search music",0,210);find(L"Play on cover");find(L"Lyrics list settings");
        if(!GetWindowRect(hwnd,&duringLyrics)||!EqualRect(&beforeLyrics,&duringLyrics)||
           !(GetWindowLongPtrW(hwnd,GWL_STYLE)&WS_THICKFRAME))
            throw std::runtime_error("Island changed the native window while opening Apple Lyrics");
        PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);find(L"Collapse Island");invoke(L"Collapse Island");
        find(L"Full discography · Album");
        invoke(L"Recent pages");find(L"Done");Sleep(485);
        expectHidden(L"Open page");expectHidden(L"Older page");expectHidden(L"Newer page");
        RECT client{};GetClientRect(hwnd,&client);p={client.right/2,client.bottom-7};
        contact(WM_LBUTTONDOWN);contact(WM_MOUSEMOVE,-12);Sleep(125);contact(WM_LBUTTONUP,-12);
        Sleep(380);find(L"Done");
        contact(WM_LBUTTONDOWN);
        for(int j=1;j<=12;++j){Sleep(14);contact(WM_MOUSEMOVE,-j*11);}
        contact(WM_LBUTTONUP,-132);Sleep(680);
        expectHidden(L"Done");find(L"Recent pages");find(L"Search music");
        puts("Cover switch, toolbar, refresh, shelf recovery, Island and Recents gestures passed.");
    }else if(catalogClose){
        invoke(L"Fixture artist · Artist");
        auto shuffle=invokePattern(L"Shuffle"),append=invokePattern(L"Add all to queue");
        originalQueue=catalogOrder(0);
        // These operations must finish in order even if closing precedes
        // collection of the first chunk or the shuffle worker's reply.
        check(shuffle->Invoke());
        check(append->Invoke());
    }else if(catalogActions){
        // Check the saved order from this process. The player must remain
        // free to handle input while metadata, order and artwork are prepared.
        Store reader;reader.open(profile);
        auto saved=[&](const Ids& ids,bool shuffled=false){
            auto until=now()+9;
            for(;;){
                Sleep(70);
                auto data=reader.read();
                if(data.queue==ids&&!shuffled)break;
                if(shuffled&&data.queue.size()==ids.size()&&data.queue!=ids){
                    auto expected=ids;
                    std::sort(data.queue.begin(),data.queue.end());std::sort(expected.begin(),expected.end());
                    if(data.queue==expected)break;
                }
                if(now()>=until)throw std::runtime_error(std::format("Unexpected catalog order ({} rows, expected {})",data.queue.size(),ids.size()));
            }
        };
        auto click=[&](const wchar_t* label,const wchar_t* holdUntil=nullptr){
            RECT r{};check(find(label)->get_CurrentBoundingRectangle(&r));
            POINT p{(r.left+r.right)/2,(r.top+r.bottom)/2};ScreenToClient(hwnd,&p);
            for(UINT msg:{WM_LBUTTONDOWN,WM_LBUTTONUP}){
                DWORD_PTR result{};
                auto stamp=now();
                if(!SendMessageTimeoutW(hwnd,msg,msg==WM_LBUTTONDOWN?MK_LBUTTON:0,MAKELPARAM(p.x,p.y),
                                        SMTO_BLOCK|SMTO_ABORTIFHUNG,2500,&result))
                    throw std::runtime_error("Catalog gesture blocked");
                if(msg==WM_LBUTTONUP)printf("%s mouse-up %.3f ms\n",utf8(label).c_str(),(now()-stamp)*1000);
                else if(holdUntil)find(holdUntil);
            }
        };
        auto artist=catalogOrder(0),playlist=catalogOrder(10000),station=catalogOrder(20000);
        invoke(L"Fixture artist · Artist");find(L"Add all to queue");Sleep(520);
        click(L"Add all to queue");saved(artist);
        invoke(L"Back");find(L"Fixture playlist · Playlist");Sleep(520);
        click(L"Fixture playlist · Playlist",L"Preview, Fixture playlist");
        find(L"Play all next");Sleep(520);click(L"Play all next");
        auto combined=artist;
        combined.insert(combined.begin()+1,playlist.begin(),playlist.end());
        saved(combined);click(L"Add all to queue");
        combined.insert(combined.end(),playlist.begin(),playlist.end());
        saved(combined);click(L"Play all");saved(playlist);find(L"Close preview");
        click(L"Shuffle");saved(playlist,true);
        // Obtain all patterns first. Looking up each control introduces a
        // delay long enough to hide races between successive commands.
        auto shuffle=invokePattern(L"Shuffle"),playAll=invokePattern(L"Play all");
        auto append=invokePattern(L"Add all to queue"),next=invokePattern(L"Play all next");
        auto dismiss=invokePattern(L"Close preview");
        check(shuffle->Invoke());check(next->Invoke());check(append->Invoke());
        auto triple=playlist;
        triple.insert(triple.begin()+1,playlist.begin(),playlist.end());
        triple.insert(triple.begin()+1+playlist.size(),playlist.begin(),playlist.end());
        saved(triple,true);
        auto shuffled=reader.read().queue;
        if(shuffled.size()!=triple.size()||
           !std::equal(playlist.begin(),playlist.end(),shuffled.begin()+1)||
           !std::equal(playlist.begin(),playlist.end(),shuffled.begin()+1+playlist.size()))
            throw std::runtime_error("A queued edit overtook Shuffle");
        // The replacement cancels the earlier append. Both subsequent
        // edits survive dismissing the preview which supplied their rows.
        check(append->Invoke());check(playAll->Invoke());check(append->Invoke());
        check(next->Invoke());check(dismiss->Invoke());
        saved(triple);
        puts("Rapid Shuffle, Play, Add next, Append and preview dismissal preserved the queue.");
        find(L"Fixture station · Radio");Sleep(500);
        invoke(L"Fixture station · Radio");find(L"Fixture 20002 · Song");Sleep(530);
        auto other=invokePattern(L"Fixture 20004 · Song");
        auto chosen=invokePattern(L"Fixture 20002 · Song");
        check(other->Invoke());check(chosen->Invoke());
        saved(station);find(L"Pause");invoke(L"Pause");
        // Clicking the same recording at another occurrence must be able
        // to select the second slot after a different song has been played.
        invoke(L"Next song");find(L"Fixture 20000");invoke(L"Pause");
        // This filter exists only on a per-song radio. The test catalog
        // repeats the seed and a played song among the suggestions.
        invoke(L"Play queue");invoke(L"Fixture genre");
        originalQueue.assign(station.begin(),station.begin()+3);
        for(int id:{20013,20010,22499})originalQueue.push_back(remoteId(id));
        saved(originalQueue);find(L"Play");
        invoke(L"Play queue");find(L"Fixture 20002 · Song");
        puts("Current-track filter preserved history, the paused duplicate and cursor.");
        // Close immediately after a final append. The caller must not
        // need to wait for the last metadata slice or an extra frame.
        invoke(L"Back");find(L"Fixture artist · Artist");
        invoke(L"Fixture artist · Artist");find(L"Add all to queue");
        originalQueue.insert(originalQueue.begin()+3,artist.begin(),artist.end());
        check(invokePattern(L"Add all to queue")->Invoke());
    }else if(microphone){
        // Require a positive handshake with the test driver before the
        // very first click. A production binary cannot open these gates.
        auto opening=gate(L"opening"),closing=gate(L"closing"),resume=gate(L"resume");
        auto off=L"Enable local microphone",starting=L"Cancel microphone start",live=L"Disable local microphone";
        auto button=find(off);Sleep(470);
        auto label=[&](View expected){
            for(auto until=now()+2.5;now()<until;Sleep(2)){
                BSTR name{};check(button->get_CurrentName(&name));
                bool same=name&&View(name)==expected;SysFreeString(name);
                if(same)return;
            }
            throw std::runtime_error("Mic control did not change to "+utf8(expected));
        };
        auto click=[&](View before,View after){
            label(before);
            RECT r{};check(button->get_CurrentBoundingRectangle(&r));
            POINT p{(r.left+r.right)/2,(r.top+r.bottom)/2};ScreenToClient(hwnd,&p);
            auto stamp=now();
            for(UINT msg:{WM_LBUTTONDOWN,WM_LBUTTONUP}){
                DWORD_PTR result{};
                if(!SendMessageTimeoutW(hwnd,msg,msg==WM_LBUTTONDOWN?MK_LBUTTON:0,
                        MAKELPARAM(p.x,p.y),SMTO_BLOCK|SMTO_ABORTIFHUNG,2000,&result))
                    throw std::runtime_error("Mic button waited for the driver");
            }
            auto handled=now();
            label(after);
            printf("%s: mouse messages %.2f ms, accessible state %.2f ms\n",
                utf8(before).c_str(),(handled-stamp)*1000,(now()-stamp)*1000);
        };
        click(off,starting);blocked(opening);
        click(starting,off);SetEvent(resume);blocked(closing);
        click(off,starting);click(starting,off);click(off,starting);
        SetEvent(resume);blocked(opening);SetEvent(resume);label(live);
        click(live,off);blocked(closing);
        slider(L"Microphone level",37);
        click(off,starting);SetEvent(resume);blocked(opening);SetEvent(resume);label(live);
        click(live,off);blocked(closing);SetEvent(resume);
        // Monitoring alone must still be reset even when no deck control
        // has been used, including while the capture device is opening.
        click(off,starting);blocked(opening);
        invoke(L"Reset decks");label(off);
        SetEvent(resume);blocked(closing);SetEvent(resume);
        puts("Mixer stayed interactive during capture startup, cancellation, teardown and reopen.");

        // Only the test player shares the gated Microphone implementation.
        // A loopback guest enables room voice without any physical inputs.
        invoke(L"Library");invoke(L"Listen together");find(L"This device");Sleep(480);
        RECT field{};check(find(L"Display name")->get_CurrentBoundingRectangle(&field));
        POINT at{(field.left+field.right)/2,(field.top+field.bottom)/2};
        ScreenToClient(hwnd,&at);
        PostMessageW(hwnd,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(at.x,at.y));
        PostMessageW(hwnd,WM_LBUTTONUP,0,MAKELPARAM(at.x,at.y));
        Sleep(160);
        auto host=std::format(L"MicTest{}",pi.dwProcessId);
        for(auto ch:host)PostMessageW(hwnd,WM_CHAR,ch,0);
        Sleep(180);
        lan::Discovery scan(lan::networks(true).front());
        invoke(L"Create karaoke room");find(L"Local mic off");
        std::optional<lan::Nearby> nearby;
        for(auto until=now()+6;!nearby&&now()<until;Sleep(20)){
            for(auto& room:scan.poll())if(room.name==host){nearby=room;break;}
        }
        if(!nearby)throw std::runtime_error("Simulated microphone room was not advertised");
        lan::AudioPipe sink,input,voices;
        auto guest=lan::Room::join({},L"Listener",0,true,&sink,{},0,nearby,{&input,&voices});
        invoke(L"Allow listener");find(L"Share mic");
        auto expectVoice=[&](bool live){
            for(auto until=now()+3;now()<until;Sleep(15)){
                auto state=guest->status();
                if(state.live&&state.people.size()==2&&state.people.front().mic==live)return;
            }
            throw std::runtime_error("Room microphone state did not reach the listener");
        };
        invoke(L"Open lyrics");find(L"Hide cover lyrics");
        invoke(L"Share mic");blocked(opening);SetEvent(resume);find(L"Mute my mic");
        expectVoice(true);
        invoke(L"Hear myself");invoke(L"Stop hearing myself");find(L"Hear myself");
        expectVoice(true);
        invoke(L"Mute my mic");blocked(closing);SetEvent(resume);find(L"Share mic");
        expectVoice(false);
        invoke(L"Return to karaoke room");find(L"Local mic off");
        puts("Lyrics microphone and independent self-monitor reached the guest correctly.");
        invoke(L"Share mic");blocked(opening);invoke(L"Cancel mic");find(L"Share mic");
        SetEvent(resume);blocked(closing);
        invoke(L"Share mic");find(L"Cancel mic");SetEvent(resume);
        blocked(opening);SetEvent(resume);find(L"Mute my mic");
        invoke(L"Hear myself");invoke(L"Mute my mic");blocked(closing);
        // Leaving must not join the blocked capture thread on the UI.
        invoke(L"End room");find(L"Create room");SetEvent(resume);
        puts("Room microphone cancelled, reopened, muted and left with the driver blocked.");
    }else if(mixed){
        find(L"Song 00000 · Artist 14000");
        auto click=[&](const wchar_t* label){
            RECT r{};check(find(label)->get_CurrentBoundingRectangle(&r));
            POINT p{(r.left+r.right)/2,(r.top+r.bottom)/2};ScreenToClient(hwnd,&p);
            DWORD_PTR result{};
            for(UINT msg:{WM_LBUTTONDOWN,WM_LBUTTONUP}){
                auto before=now();
                if(!SendMessageTimeoutW(hwnd,msg,msg==WM_LBUTTONDOWN?MK_LBUTTON:0,MAKELPARAM(p.x,p.y),
                                        SMTO_BLOCK|SMTO_ABORTIFHUNG,2500,&result))
                    throw std::runtime_error("Blocked mixed library control");
                printf("Mixed %s %s %.3f ms\n",utf8(label).c_str(),msg==WM_LBUTTONDOWN?"down":"up",(now()-before)*1000);
            }
        };
        invoke(L"History");find(L"Virtual 29999 · Test");invoke(L"Clear history");
        find(L"Clear");Sleep(480);click(L"Clear");Sleep(500);
        expectHidden(L"Virtual 29999 · Test");
        invoke(L"Playlists");invoke(L"Temporary");find(L"Virtual 00000 · Test");
        invoke(L"Delete playlist");find(L"Delete");Sleep(480);click(L"Delete");
        find(L"Keep");expectHidden(L"Temporary");invoke(L"Keep");
        find(L"Virtual 00002 · Test");find(L"Virtual 00003 · Test");
        invoke(L"Liked");find(L"Virtual 00000 · Test");find(L"Song 29999 · Artist 13999");
        invoke(L"Open navigation drawer");invoke(L"Audio bookmarks");find(L"Virtual 00001");
    }else if(collections){
        find(L"Song 00000 · Artist 14000");
        auto click=[&](const wchar_t* label,const wchar_t* held=nullptr){
            RECT r{};check(find(label)->get_CurrentBoundingRectangle(&r));
            POINT p{(r.left+r.right)/2,(r.top+r.bottom)/2};ScreenToClient(hwnd,&p);
            auto send=[&](UINT msg,WPARAM w){
                DWORD_PTR result{};
                auto before=now();
                if(!SendMessageTimeoutW(hwnd,msg,w,MAKELPARAM(p.x,p.y),SMTO_BLOCK|SMTO_ABORTIFHUNG,2500,&result))
                    throw std::runtime_error("Blocked collection control");
                return (now()-before)*1000;
            };
            auto down=send(WM_LBUTTONDOWN,MK_LBUTTON);
            if(held)find(held);
            printf("30k %s down/up %.2f/%.2f ms\n",utf8(label).c_str(),down,send(WM_LBUTTONUP,0));
        };
        invoke(L"Playlists");find(L"Large list");Sleep(480);
        click(L"Large list",L"Preview, Large list");
        find(L"Preview track, Song 29999 · Artist 13999");find(L"Play all");Sleep(480);
        click(L"Play all");Sleep(450);
        click(L"Play all next");Sleep(450);
        click(L"Add all to queue");Sleep(450);
        invoke(L"Close preview");find(L"Pause");invoke(L"Pause");
        {
            Ids list(originalQueue.rbegin(),originalQueue.rend()),expected=list;
            expected.insert(expected.begin()+1,list.begin(),list.end());
            expected.insert(expected.begin()+1+list.size(),list.begin(),list.end());
            Store reader;reader.open(profile);
            auto deadline=now()+12;
            while(reader.read().queue!=expected){
                if(now()>deadline)throw std::runtime_error("Play next or append changed the 90003 occurrences");
                Sleep(100);
            }
        }
        find(L"Large list");Sleep(480);invoke(L"Large list");
        find(L"Song 29999 · Artist 13999");find(L"Song 29998 · Artist 13998");Sleep(480);
        click(L"Play all");find(L"Pause");invoke(L"Pause");
        // Exercise the row command as well as Play all. The missing
        // record is not a playable slot and must not move the cursor.
        click(L"Song 29998 · Artist 13998");find(L"Pause");invoke(L"Pause");
        invoke(L"History");find(L"Clear history");Sleep(450);
        click(L"Clear history");find(L"Clear");Sleep(450);click(L"Clear");
        Sleep(500);expectHidden(L"Song 29999 · Artist 13999");
        invoke(L"Next song");find(L"Song 29997 · Artist 13997");invoke(L"Pause");
        expectHidden(L"Song 29998 · Artist 13998");
    }else if(responsiveness){
        find(L"Song 00000 · Artist 14000");find(L"Repeat off");
        std::vector<double> dispatch;
        double longest=0;
        Str slowest;
        auto send=[&](UINT msg,WPARAM w,LPARAM l,View label={}){
            DWORD_PTR result{};
            auto before=now();
            if(!SendMessageTimeoutW(hwnd,msg,w,l,SMTO_BLOCK|SMTO_ABORTIFHUNG,2500,&result))
                throw std::runtime_error("UI stopped responding to an input message");
            dispatch.push_back((now()-before)*1000);
            if(dispatch.back()>longest){
                longest=dispatch.back();
                slowest=label.empty()?std::format(L"{} {}",msg==WM_KEYDOWN?L"key":L"char",w):
                    std::format(L"{} {}",label,msg==WM_LBUTTONDOWN?L"down":L"up");
            }
        };
        auto key=[&](WPARAM vk){send(WM_KEYDOWN,vk,1);};
        auto click=[&](const wchar_t* label,const wchar_t* holdUntil=nullptr){
            RECT r{};check(find(label)->get_CurrentBoundingRectangle(&r));
            POINT p{(r.left+r.right)/2,(r.top+r.bottom)/2};ScreenToClient(hwnd,&p);
            send(WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(p.x,p.y),label);
            if(holdUntil)find(holdUntil);
            send(WM_LBUTTONUP,0,MAKELPARAM(p.x,p.y),label);
            return dispatch[dispatch.size()-2]+dispatch.back();
        };
        // The lobby shows the real local queue before a room is created.
        // Our current occurrence is #4, so the next row must be Song 00003.
        printf("30k queue, open lobby mouse messages %.2f ms\n",click(L"Listen together"));
        find(L"This device");find(L"Song 00003");expectHidden(L"Song 00002");
        // Hidden players only advertise on loopback. Creating and editing
        // the shared queue must keep the selected occurrence in place.
        Sleep(490);
        printf("30k queue, create room mouse messages %.2f ms\n",click(L"Create room"));
        find(L"Copy invite");find(L"Song 00003");find(L"Up next  9999");Sleep(460);
        printf("30k queue, move down mouse messages %.2f ms\n",click(L"Move down"));
        auto above=[&](const wchar_t* a,const wchar_t* b){
            for(auto until=now()+4;now()<until;){
                RECT x{},y{};
                check(find(a)->get_CurrentBoundingRectangle(&x));
                check(find(b)->get_CurrentBoundingRectangle(&y));
                if(x.top<y.top)return;
            }
            throw std::runtime_error("Shared queue order did not update");
        };
        above(L"Song 00004",L"Song 00003");Sleep(440);
        printf("30k queue, restore row mouse messages %.2f ms\n",click(L"Move down"));
        above(L"Song 00003",L"Song 00004");
        auto idleEditor=FindWindowExW(hwnd,nullptr,L"RICHEDIT50W",nullptr);
        if(idleEditor&&((GetWindowLongPtrW(idleEditor,GWL_STYLE)&WS_VISIBLE)||
            GetWindowThreadProcessId(idleEditor,nullptr)!=GetWindowThreadProcessId(hwnd,nullptr)))
            throw std::runtime_error("Idle editor is visible or belongs to a worker");
        printf("30k library, editor ready %d, add a song mouse messages %.2f ms\n",
            int(idleEditor!=nullptr),click(L"Add a song"));
        invoke(L"Dismiss search");find(L"Back to room");Sleep(430);
        printf("30k library, room search mouse messages %.2f ms\n",click(L"Search in Library"));
        invoke(L"Search music");find(L"Dismiss search");
        for(auto ch:View(L"Song 29999"))send(WM_CHAR,ch,1);
        PostMessageW(FindWindowExW(hwnd,nullptr,L"RICHEDIT50W",nullptr),WM_KEYDOWN,VK_RETURN,1);
        find(L"Song 29999 · Artist 13999");expectHidden(L"Song 00000 · Artist 14000");
        invoke(L"Back to room");find(L"Song 00003");
        expectHidden(L"Song 29999");
        printf("30k queue, end room mouse messages %.2f ms\n",click(L"End room"));
        find(L"Create room");
        invoke(L"Back to player");find(L"Sort");Sleep(430);
        // Opening a queue preview should need only its visible rows.
        click(L"Next song",L"Preview, Up next");
        find(L"Preview track, Song 00003 · Artist 14003");invoke(L"Close preview");find(L"Sort");Sleep(450);
        // Pending folder previews must retain their selection and enable
        // list actions only once all tracks have been indexed.
        click(L"Folders",L"Preview, Folders");find(L"Browse, test-signals");
        invoke(L"Browse, test-signals");find(L"Preview track, Song 00000 · Sweep.m4a");
        find(L"Play all");find(L"Shuffle");invoke(L"Close preview");find(L"Sort");Sleep(450);
        click(L"Liked",L"Preview, Liked songs");find(L"Preview track, Song 29999 · Artist 13999");
        invoke(L"Close preview");find(L"Sort");Sleep(450);
        click(L"Artists",L"Preview, Artists");find(L"Browse, Artist 00000");
        invoke(L"Close preview");find(L"Sort");Sleep(450);
        auto sortBy=[&](const wchar_t* column,const wchar_t* expected){
            invoke(L"Sort");find(column);Sleep(340);
            click(column);
            // Let the list rebuild, then dispatch independent player commands
            // while row collection and ordering can still be in flight.
            Sleep(45);
            for(int i=0;i<6;++i){key('M');Sleep(48);}
            find(expected);find(L"Sort");
        };
        sortBy(L"Artist",L"Song 16000 · Artist 00000");
        sortBy(L"Artist",L"Song 15999 · Artist 29999");
        sortBy(L"Title",L"Song 00000 · Artist 14000");
        click(L"Artists");Sleep(45);key('M');Sleep(55);key('M');
        find(L"Artist 00000");
        // Replace a large pending folder grid with an album grid.
        click(L"Folders");Sleep(35);click(L"Albums");find(L"Record 0000");
        invoke(L"Record 0000");find(L"Song 01500 · Artist 15500");invoke(L"Back");
        invoke(L"Folders");
        auto folder=(exeDir()/L"test-signals").wstring();
        find(folder.c_str());Sleep(430);click(folder.c_str());key('M');key('M');
        find(L"Play collection");find(L"Song 00000 · Artist 14000");invoke(L"Back");
        invoke(L"Songs");find(L"Song 00000 · Artist 14000");
        invoke(L"Like");find(L"Unlike");invoke(L"Unlike");
        click(L"Liked");find(L"Song 29999 · Artist 13999");expectHidden(L"Song 16000 · Artist 00000");
        click(L"History");find(L"Clear history");find(L"Song 16000 · Artist 00000");
        click(L"Playlists");find(L"Large list");Sleep(450);
        click(L"Large list",L"Preview, Large list");
        find(L"Preview track, Song 29999 · Artist 13999");find(L"Play all");find(L"Shuffle");
        invoke(L"Close preview");find(L"Large list");Sleep(450);
        invoke(L"Large list");find(L"Song 29999 · Artist 13999");Sleep(450);
        check(find(L"Drag to reorder")->SetFocus());Sleep(100);
        key(VK_DOWN);
        printf("30k playlist, move one row key message %.2f ms\n",dispatch.back());
        above(L"Song 29998 · Artist 13998",L"Song 29999 · Artist 13999");
        click(L"Home");find(L"Play your mix");find(L"Daily mix");
        invoke(L"Open navigation drawer");invoke(L"Listening stats");
        find(L"Plays");find(L"Song 16000 · Artist 00000");find(L"Song 29999 · Artist 13999");
        invoke(L"Open navigation drawer");invoke(L"Music tuner");
        invoke(L"Radio artist, Artist 00000");invoke(L"Discovery");click(L"Create radio");
        find(L"Song 16000 · Artist 00000");find(L"Play collection");
        invoke(L"Search music");find(L"Dismiss search");
        auto editor=FindWindowExW(hwnd,nullptr,L"RICHEDIT50W",nullptr);
        if(!editor)throw std::runtime_error("Missing search editor");
        DWORD_PTR length{};
        if(!SendMessageTimeoutW(editor,WM_GETTEXTLENGTH,0,0,SMTO_ABORTIFHUNG|SMTO_BLOCK,2500,&length)||length)
            throw std::runtime_error("Personal search retained text from the room picker");
        for(auto ch:View(L"Song 29999"))send(WM_CHAR,ch,1);
        find(L"Song 29999");
        if(idleEditor&&editor!=idleEditor)throw std::runtime_error("Search replaced the idle editor");
        PostMessageW(editor,WM_KEYDOWN,VK_RETURN,1);
        find(L"Search in Library");Sleep(550);
        click(L"Search in Library",L"Preview, Song 29999");
        find(L"Preview track, Song 29999 · Artist 13999");invoke(L"Close preview");
        invoke(L"Search in Library");find(L"Sort");find(L"Song 29999 · Artist 13999");
        expectHidden(L"Song 00000 · Artist 14000");
        key('Q');find(L"Save as playlist");Sleep(430);
        invoke(L"Move down");Sleep(410);invoke(L"Move down");Sleep(410);
        auto waitShuffle=[&](bool on){
            for(double until=now()+12;now()<until;){
                BSTR value{};check(find(L"Shuffle")->get_CurrentItemStatus(&value));
                bool selected=value&&View(value)==L"Selected";SysFreeString(value);
                if(selected==on)return;
            }
            throw std::runtime_error("Unexpected shuffle state");
        };
        key('S');key('S'); // Cancel an outstanding request or undo a finished one.
        key('R');find(L"Repeat all");waitShuffle(false);
        key('S');
        for(int i=0;i<10;++i){Sleep(44);key('M');}
        waitShuffle(true);key('S');waitShuffle(false);
        key('S');waitShuffle(true);
        invoke(L"Open navigation drawer");find(L"Audio bookmarks");Sleep(420);
        printf("30k bookmarks, open page mouse messages %.2f ms\n",click(L"Audio bookmarks"));
        find(L"Song 00000");find(L"Song 00002");find(L"Remove bookmark");
        invoke(L"Remove bookmark");expectHidden(L"Song 00000");
        invoke(L"Bookmark current position");find(L"Song 00001");
        scrollBy(30000.*67);
        find(L"Song 29999");expectHidden(L"Song 00002");
        scrollBy(-30000.*67);
        find(L"Song 00002");expectHidden(L"Song 29999");
        std::sort(dispatch.begin(),dispatch.end());
        printf("30k tracks, %zu dispatched inputs, median %.3f ms, p95 %.3f ms, max %.3f ms\n",
            dispatch.size(),dispatch[dispatch.size()/2],dispatch[dispatch.size()*95/100],dispatch.back());
        printf("Slowest dispatched input: %s\n",utf8(slowest).c_str());
    }else if(startup){
        auto button=find(L"Play");
        auto ready=(now()-started)*1000;
        ComPtr<IUIAutomationInvokePattern> press;
        check(button->GetCurrentPatternAs(UIA_InvokePatternId,IID_PPV_ARGS(&press)));
        if(!press)throw std::runtime_error("Play is not actionable");
        check(press->Invoke());
        find(L"Pause");
        ComPtr<IUIAutomationRangeValuePattern> timeline;
        check(find(L"Seek")->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&timeline)));
        if(!timeline)throw std::runtime_error("No playback position");
        double seconds{};
        for(auto until=now()+10;now()<until;Sleep(20)){
            check(timeline->get_CurrentValue(&seconds));
            if(seconds>42.5)break;
        }
        if(seconds<=42.5||seconds>55)throw std::runtime_error("Saved audio position did not advance");
        find(L"Reduce motion"); // Available only after the rest of the library is ready.
        invoke(L"Pause");find(L"Play");
        invoke(L"Play");find(L"Pause");
        invoke(L"Pause");find(L"Play");
        PROCESS_MEMORY_COUNTERS_EX memory{sizeof(memory)};
        FILETIME created{},exited{},kernel{},user{};
        if(!GetProcessTimes(process,&created,&exited,&kernel,&user)||
           !GetProcessMemoryInfo(process,reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&memory),sizeof(memory)))
            throw std::runtime_error("Could not inspect the test player");
        printf("Play available %.1f ms, CPU %.1f ms over %.1f ms, private %.1f MiB, peak working set %.1f MiB\n",
            ready,(std::bit_cast<uint64_t>(kernel)+std::bit_cast<uint64_t>(user))/10000.,(now()-started)*1000,
            memory.PrivateUsage/1048576.,memory.PeakWorkingSetSize/1048576.);
    }else if(faders){
        auto checkFader=[&](bool horizontal=false){
            find(L"Volume");Sleep(790);
            auto elem=find(L"Volume");
            ComPtr<IUIAutomationRangeValuePattern> range;
            check(elem->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&range)));
            if(!range)throw std::runtime_error("Missing volume range");
            RECT r{};check(elem->get_CurrentBoundingRectangle(&r));
            MapWindowPoints(HWND_DESKTOP,hwnd,reinterpret_cast<POINT*>(&r),2);
            bool vertical=r.bottom-r.top>r.right-r.left;
            if(vertical==horizontal)throw std::runtime_error("Unexpected volume orientation");
            auto at=[&](double v,int off=0){
                int x=(r.left+r.right)/2,y=(r.top+r.bottom)/2;
                if(vertical){y=r.bottom-5-int(v*(r.bottom-r.top-10));x+=off;}
                else{x=r.left+4+int(v*(r.right-r.left-8));y+=off;}
                return MAKELPARAM(x,y);
            };
            auto verify=[&](double target){
                double level=0;
                for(int n=0;n<80;++n){
                    Sleep(16);check(range->get_CurrentValue(&level));
                    if(std::abs(level-target)<.021)return;
                }
                printf("Target %.2f, actual %.3f\n",target,level);
                throw std::runtime_error("Fader lost pointer capture or used stale geometry");
            };
            PostMessageW(hwnd,WM_MOUSEMOVE,0,at(.5));Sleep(350);
            RECT hovered{};check(elem->get_CurrentBoundingRectangle(&hovered));
            MapWindowPoints(HWND_DESKTOP,hwnd,reinterpret_cast<POINT*>(&hovered),2);
            if(!EqualRect(&hovered,&r))throw std::runtime_error("Volume hover shifted the pointer target");
            PostMessageW(hwnd,WM_LBUTTONDOWN,MK_LBUTTON,at(.1));
            verify(.1);
            for(int i=1;i<=72;++i){
                // Cross the neighbouring controls while holding the same
                // thumb. The active axis should still map to the full range.
                PostMessageW(hwnd,WM_MOUSEMOVE,MK_LBUTTON,at(.1+i/90.,i%2?0:-70));
                if(i%18==0)verify(.1+i/90.);
                Sleep(5);
            }
            PostMessageW(hwnd,WM_LBUTTONUP,0,at(.65));
            verify(.65);
            PostMessageW(hwnd,WM_MOUSEMOVE,0,at(.2));Sleep(280);verify(.65);
        };
        checkFader();
        invoke(L"Control center");checkFader(true);
        PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);Sleep(600);
        invoke(L"Listen together");checkFader(true);
        expectHidden(L"Mute");expectHidden(L"Unmute");
        invoke(L"Back to player");find(L"Library");
        puts("Player, Control center and listening room faders followed the captured pointer.");
    }else if(listening||largeRoom){
        auto type=[&](const wchar_t* field,View content){
            RECT r{};check(find(field)->get_CurrentBoundingRectangle(&r));
            POINT pt{(r.left+r.right)/2,(r.top+r.bottom)/2};ScreenToClient(hwnd,&pt);
            PostMessageW(hwnd,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(pt.x,pt.y));
            PostMessageW(hwnd,WM_LBUTTONUP,0,MAKELPARAM(pt.x,pt.y));
            Sleep(165);
            for(auto ch:content)PostMessageW(hwnd,WM_CHAR,ch,0);
            Sleep(150);
        };
        auto enterRoomSearch=[&](const wchar_t* button){
            invoke(button);invoke(L"Dismiss search");find(L"Back to room");
            expectHidden(L"Song or link");
        };
        auto submitRoomSearch=[&](View value,bool local=false){
            if(local)invoke(L"Search in Library");
            invoke(L"Search music");find(L"Dismiss search");
            for(auto ch:value)PostMessageW(hwnd,WM_CHAR,ch,1);
            auto editor=FindWindowExW(hwnd,nullptr,L"RICHEDIT50W",nullptr);
            if(!editor)throw std::runtime_error("Room search has no editor");
            PostMessageW(editor,WM_KEYDOWN,VK_RETURN,1);
            find(L"Back to room");
        };
        auto awaitRoom=[](auto test,const char* problem){
            for(int i=0;i<300;++i){if(test())return;Sleep(20);}
            throw std::runtime_error(problem);
        };
        auto holdQueue=[&](const wchar_t* source,const wchar_t* target,bool cancel=false){
            Sleep(480);
            auto point=[&](const wchar_t* label){
                RECT rect{};check(find(label)->get_CurrentBoundingRectangle(&rect));
                POINT p{(rect.left+rect.right)/2,(rect.top+rect.bottom)/2};
                ScreenToClient(hwnd,&p);return p;
            };
            auto first=point(source),last=point(target);
            last.x=first.x;
            PostMessageW(hwnd,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(first.x,first.y));
            Sleep(510);
            PostMessageW(hwnd,WM_MOUSEMOVE,MK_LBUTTON,MAKELPARAM(last.x,last.y));
            Sleep(100);
            if(cancel)PostMessageW(hwnd,WM_CANCELMODE,0,0);
            PostMessageW(hwnd,WM_LBUTTONUP,0,MAKELPARAM(last.x,last.y));
            Sleep(220);
        };
        auto network=lan::networks(true).front();
        if(roomCollections){
            find(L"Song 00000 · Artist 14000");invoke(L"Remix");
            auto browse=[&](View expected){
                BSTR value{};check(find(L"Browse play queue")->get_CurrentItemStatus(&value));
                bool match=value&&View(value)==expected;SysFreeString(value);return match;
            };
            invoke(L"Deck A shift");invoke(L"Load A");
            awaitRoom([&]{return browse(L"Song 29998");},"Deck A missed a late album match");
            invoke(L"Next song");find(L"Pause");invoke(L"Pause");
            invoke(L"Deck A shift");invoke(L"Load A");find(L"Dismiss notification");
            if(!browse(L"Song 00004"))throw std::runtime_error("No-match lookup replaced the selected deck");
            invoke(L"Library");find(L"Song 00000 · Artist 14000");
            // Time a harmless message while the UI prepares rows and the
            // room streams them. Transfer duration is a separate quantity.
            auto responsive=[&](auto complete,const char* operation){
                auto start=now();
                std::vector<double> probes;
                do{
                    auto stamp=now();
                    DWORD_PTR result{};
                    if(!SendMessageTimeoutW(hwnd,WM_NULL,0,0,SMTO_BLOCK|SMTO_ABORTIFHUNG,2500,&result))
                        throw std::runtime_error("Blocked while preparing a collection");
                    probes.push_back((now()-stamp)*1000);
                    if(now()-start>15)throw std::runtime_error(std::string("Collection timed out: ")+operation);
                    Sleep(8);
                }while(!complete());
                std::sort(probes.begin(),probes.end());
                printf("%s, %zu probes p95 %.3f ms max %.3f ms, transfer %.3f s\n",operation,probes.size(),
                       probes[(probes.size()-1)*95/100],probes.back(),now()-start);
            };
            lan::AudioPipe audio;
            auto name=std::format(L"Local{}",pi.dwProcessId);
            auto host=lan::Room::host(network,name,audio,{},0,false);
            awaitRoom([&]{return host->status().live;},"Missing local collection host");
            lan::Music shared;
            shared.order=std::make_shared<lan::Queue>(lan::Queue{
                {L"Song 29999",L"Artist 13999",83,1,{},name}});
            shared.shared=true;
            if(!host->publish(shared))throw std::runtime_error("Cannot publish local song");
            invoke(L"Listen together");find(L"This device");Sleep(480);
            type(L"Display name",roomName);invoke(L"Use an invite");
            type(L"Paste invite",host->status().invite);invoke(L"Join room");
            find(L"Song 29999");invoke(L"Back to player");find(L"Library");Sleep(500);
#if YADA_FULL
            expectHidden(L"Choose osu! difficulty");expectHidden(L"Search storyboards");
#endif
            if(!host->takeCommands().empty())throw std::runtime_error("Pulse changed the host transport");
            invoke(L"Playlists");invoke(L"Sparse");find(L"Song 00000 · Artist 14000");Sleep(490);
            auto send=[&](bool shuffle,lan::Placement expectedPlacement){
                invoke(shuffle?L"Shuffle":L"Play all");
                lan::Collection batch;
                responsive([&]{batch=host->pendingCollection();return bool(batch.songs);},
                           shuffle?"Guest shuffle":"Guest play all");
                if(batch.songs->size()!=lan::maxCollection||batch.placement!=expectedPlacement)
                    throw std::runtime_error("Incomplete or misplaced guest collection");
                Ids actual,expected(sparse.end()-lan::maxCollection,sparse.end());
                for(auto& song:*batch.songs){
                    if(song.key!=actual.size()+1||!song.addedBy.empty()||!song.editedBy.empty())
                        throw std::runtime_error("Leaked attribution or invalid guest key");
                    actual.push_back(stableId(L"ytm:"+song.video));
                }
                if((actual==expected)==shuffle)throw std::runtime_error("Incorrect guest collection order");
                std::sort(expected.begin(),expected.end());std::sort(actual.begin(),actual.end());
                if(expected!=actual||host->finishCollection(batch,true)!=roomName)
                    throw std::runtime_error("Guest lost a duplicate or its sender");
            };
            // Shared playback grants SkipSongs. Turning it off should
            // preserve direct additions but move the next batch after us.
            send(false,lan::Placement::Now);
            shared.shared=false;
            if(!host->publish(shared))throw std::runtime_error("Cannot turn off shared controls");
            Sleep(1100);send(true,lan::Placement::Next);
            auto guestId=host->status().people.back().id;
            if(!host->setAccess(guestId,lan::RequestSongs))throw std::runtime_error("Could not revoke direct adds");
            Sleep(500);invoke(L"Play all");Sleep(500);
            if(host->pendingCollection().songs)throw std::runtime_error("Read-only guest added a collection");
            shared.order=std::make_shared<lan::Queue>(lan::Queue{
                {L"Borrowed recording",L"Test",83,2,L"test_400000",name}});
            shared.position=15;
            if(!host->publish(shared))throw std::runtime_error("Cannot publish a borrowed recording");
            find(L"Borrowed recording");invoke(L"Open navigation drawer");invoke(L"Audio bookmarks");
            invoke(L"Bookmark current position");find(L"Remove bookmark");
            invoke(L"Listen together");invoke(L"Leave room");find(L"Create room");host.reset();
            // Reverse roles. A full guest batch belongs right after the
            // current song, ahead of the local autoplay tail.
            lan::Discovery scan(network);
            invoke(L"Create room");find(L"Copy invite");
            lan::Nearby nearby;
            awaitRoom([&]{
                for(auto& r:scan.poll())if(r.name==roomName){nearby=r;return true;}
                return false;
            },"Collection host was not advertised on loopback");
            lan::AudioPipe sink,input,voices;
            auto guest=lan::Room::join({},L"Sender",0,true,&sink,{},0,nearby,{&input,&voices});
            invoke(L"Allow listener");
            awaitRoom([&]{return guest->status().live&&guest->status().music.current();},"Missing host order");
            const auto beforeUpload=guest->status().music;
            const auto insertion=beforeUpload.cursor+1;
            const auto autoplayKey=beforeUpload.order->at(insertion).key;
            lan::Queue upload;
            for(unsigned i=0;i<lan::maxCollection;++i){
                int n=100000+(i==2?1:int(i));
                auto video=std::format(L"test_{:06}",n);
                upload.push_back({std::format(L"Added {}",n),L"From room",88,0,video});
                originalQueue.insert(originalQueue.begin()+insertion+i,remoteId(n));
            }
            if(!guest->enqueue(std::move(upload),lan::Placement::End))throw std::runtime_error("Upload refused");
            responsive([&]{
                auto q=guest->status().music.order;
                if(!q||q->size()==7)return false;
                if(q->size()!=originalQueue.size())throw std::runtime_error("A partial batch became visible");
                if(q->at(insertion+lan::maxCollection).key!=autoplayKey)
                    throw std::runtime_error("Guest collection displaced the remaining autoplay order");
                for(size_t i=insertion;i<insertion+lan::maxCollection;++i){
                    auto& song=q->at(i);
                    if(stableId(L"ytm:"+song.video)!=originalQueue[i]||song.addedBy!=L"Sender"||
                       !song.key||song.key==q->at(i-1).key)throw std::runtime_error("Bad host occurrence or credit");
                }
                return true;
            },"Host import");
            invoke(L"End room");find(L"Create room");
            puts("Late matches, sparse guest collection, duplicate, shuffle, permissions and host import passed.");
        }else if(roomListener){
            // Exercise the reverse direction too. A guest gets a bounded
            // window even when the host has a much longer queue.
            find(L"Song 00000 · Artist 14000");
            lan::AudioPipe audio;
            auto name=std::format(L"Radio{}",pi.dwProcessId);
            auto host=lan::Room::host(network,name,audio,{},0,true);
            auto original=std::make_shared<lan::Queue>();
            for(unsigned i=0;i<2*lan::maxQueue;++i)
                original->push_back({std::format(L"Remote {:05}",i==3?1:i),L"Guest test",85,i+1,{},name});
            lan::Music sharedOrder;
            sharedOrder.shared=true;sharedOrder.cursor=3;sharedOrder.order=original;
            auto publish=[&]{
                if(!host->publish(sharedOrder))throw std::runtime_error("Test host rejected the queue");
            };
            publish();
            invoke(L"Listen together");find(L"This device");Sleep(480);
            type(L"Display name",roomName);
            invoke((L"Join "+name).c_str());
            awaitRoom([&]{return !host->status().knocks.empty();},"Missing request for the large room");
            host->admit(host->status().knocks.front().id,true);
            // Transfer time includes 500 network chunks, not input latency.
            find(L"Remote 00001",20000);find(L"Up next  9996");find(L"Remote 00004");
            expectHidden(L"Remote 00002");
            std::unordered_set<unsigned> wanted;
            awaitRoom([&]{
                for(auto key:host->takeWanted()){wanted.insert(key);host->supply(key,{});}
                return wanted.contains(4|lan::fullArt)&&wanted.contains(5);
            },"Listener did not request the current duplicate and next cover");
            invoke(L"Move down");
            awaitRoom([&]{
                for(auto& e:host->takeEdits())if(e.kind==lan::Change::Move&&e.key==5&&e.target==6)return true;
                return false;
            },"Wrong listener move");
            auto changed=std::make_shared<lan::Queue>(*original);
            std::swap(changed->at(4),changed->at(5));changed->at(5).editedBy=roomName;
            sharedOrder.order=changed;sharedOrder.cursor=4;sharedOrder.position=12.5;publish();
            find(L"Up next  9995",20000);find(L"Remote 00005");find(L"Remote 00004");
            invoke(L"Move down");
            awaitRoom([&]{
                for(auto& e:host->takeEdits())if(e.kind==lan::Change::Move&&e.key==5&&e.target==7)return true;
                return false;
            },"Guest used the order from before the move");
            sharedOrder.cursor=12000;publish();
            find(L"Remote 12000",20000);find(L"Up next  5499");find(L"Remote 12001");
            expectHidden(L"Remote 00004");
            // A host-only recording has no entry in the local track index.
            // It still supports a per-song mix and in-session bookmarks.
            invoke(L"Remix");invoke(L"Studio");find(L"This song");
            invoke(L"Open navigation drawer");invoke(L"Audio bookmarks");
            invoke(L"Bookmark current position");find(L"Remove bookmark");find(L"Remote 12000");
            invoke(L"Listen together");find(L"Up next  5499");
            // Supersede a large transfer by an empty room. The old
            // metadata must not replace the empty player or the next room.
            sharedOrder.cursor=3;publish();Sleep(90);
            if(!host->publish({}))throw std::runtime_error("Could not clear guest order");
            find(L"Waiting for music");expectHidden(L"Move down");
            publish();find(L"Remote 00001",20000);
            RECT r{};check(find(L"Leave room")->get_CurrentBoundingRectangle(&r));
            POINT p{(r.left+r.right)/2,(r.top+r.bottom)/2};ScreenToClient(hwnd,&p);
            auto before=now();
            for(UINT msg:{WM_LBUTTONDOWN,WM_LBUTTONUP}){
                DWORD_PTR result{};
                if(!SendMessageTimeoutW(hwnd,msg,msg==WM_LBUTTONDOWN?MK_LBUTTON:0,
                        MAKELPARAM(p.x,p.y),SMTO_BLOCK|SMTO_ABORTIFHUNG,2500,&result))
                    throw std::runtime_error("Leaving a large room blocked input");
            }
            printf("Large listener, Leave room mouse messages %.2f ms\n",(now()-before)*1000);
            find(L"Create room");find(L"Song 00003");Sleep(500);
            expectHidden(L"Remote 00001");expectHidden(L"Remote 00004");
            invoke(L"Back to player");find(L"Bookmark current position");
            expectHidden(L"Remove bookmark");expectHidden(L"Remote 12000");
            puts("Large listener, duplicate art, move, window jump, cancellation and local restore passed.");
        }else if(largeRoom){
            // Measure dispatch separately. Here the real guest must receive
            // the full network window, including the right duplicate.
            find(L"Song 00000 · Artist 14000");invoke(L"Listen together");find(L"This device");Sleep(490);
            type(L"Display name",roomName);
            lan::Discovery scan(network);
            invoke(L"Create karaoke room");find(L"Song 00003");find(L"Local mic off");
            lan::Nearby nearby;
            awaitRoom([&]{
                for(auto& r:scan.poll())if(r.name==roomName){nearby=r;return true;}
                return false;
            },"Large room was not advertised on loopback");
            lan::AudioPipe sink,input,voices;
            auto guest=lan::Room::join({},L"Listener",0,true,&sink,{},0,nearby,{&input,&voices});
            invoke(L"Allow listener");find(L"Listener");
            auto receive=[&](auto valid,const char* reason){
                for(auto until=now()+20;now()<until;Sleep(20)){
                    auto state=guest->status();
                    if(!state.error.empty())throw std::runtime_error(utf8(state.error));
                    auto& m=state.music;
                    if(state.live&&m.current()&&m.order->size()==lan::maxQueue&&valid(m))return m;
                }
                throw std::runtime_error(reason);
            };
            auto first=receive([](const lan::Music& m){return m.cursor==3&&m.karaoke.interactive;},
                               "The 10000-song window never reached the listener");
            auto at=[&](size_t i){return first.order->at(i).key;};
            if(!at(3)||at(1)==at(3)||first.order->at(1).title!=first.current()->title||
               first.current()->title!=L"Song 00001"||first.order->back().title!=L"Song 09998")
                throw std::runtime_error("Wrong duplicate or queue window");
            invoke(L"Register to sing");invoke(L"Register solo");invoke(L"Back to queue");
            receive([&](const lan::Music& m){return m.singers(at(4)).lead==1;},"Solo did not arrive");
            holdQueue(L"Song 00003",L"Song 00004",true);
            // Two edits in one burst invalidate an in-flight revision. Each
            // targets the original occurrence, even after the first move.
            for(auto target:{at(5),at(6)})if(!guest->edit({lan::Change::Move,at(4),target}))
                throw std::runtime_error("Could not move a room occurrence");
            receive([&](const lan::Music& m){
                auto& q=*m.order;
                return m.current()->key==at(3)&&q[4].key==at(5)&&q[5].key==at(6)&&q[6].key==at(4)&&
                       q[6].editedBy==L"Listener"&&m.singers(at(4)).lead==1;
            },"A replacement queue lost a move, its credit or its singer");
            if(!guest->edit({lan::Change::Move,at(4),at(5)})||!guest->edit({lan::Change::Jump,at(4)}))
                throw std::runtime_error("Could not jump while restoring the queue");
            receive([&](const lan::Music& m){
                return m.cursor==4&&m.current()->key==at(4)&&m.onStage().lead==1&&m.playing;
            },"Playing occurrence did not follow the edit");
            invoke(L"Pause");find(L"Play");
            enterRoomSearch(L"Register a song");invoke(L"Open duet");
            submitRoomSearch(L"29999 Artist 13999",true);invoke(L"Song 29999 · Artist 13999");
            auto registered=receive([&](const lan::Music& m){
                auto& entry=m.order->at(5);
                return !m.playing&&m.cursor==4&&entry.title==L"Song 29999"&&
                       m.singers(entry.key)==lan::Singers{1,0,true};
            },"A pending picker registration was lost");
            if(!guest->edit({lan::Change::Remove,registered.order->at(5).key}))
                throw std::runtime_error("Could not remove a registered copy");
            receive([&](const lan::Music& m){
                return m.order->at(5).key==at(5)&&!m.singers(registered.order->at(5).key).lead;
            },"Removing a copy did not restore the queue");
            invoke(L"End room");find(L"Create room");
            invoke(L"Song 00004");find(L"Pause");find(L"Song 00005");invoke(L"Pause");
            puts("Large host, 10000 rows, duplicate, rapid guest edits, karaoke turns and lobby jump passed.");
        }else{
        // Compact icon captions retain the full UIA name and independent
        // hit targets, including the read-only button for an assigned role.
        auto roomButtons=[&](std::initializer_list<const wchar_t*> labels,View selected={}){
            RECT previous{};
            for(auto label:labels){
                auto item=find(label);
                RECT bounds{};check(item->get_CurrentBoundingRectangle(&bounds));
                if(bounds.right-bounds.left<35||bounds.bottom-bounds.top<26||
                   (previous.right&&previous.right>bounds.left))
                    throw std::runtime_error("Room button missing space: "+utf8(label));
                if(selected==label){
                    BSTR status{};check(item->get_CurrentItemStatus(&status));
                    bool current=status&&View(status)==L"Selected";
                    SysFreeString(status);
                    if(!current)throw std::runtime_error("Lost selected room option: "+utf8(label));
                }
                previous=bounds;
            }
        };
        // The title bar travels as a single set of native hit targets.
        auto captions=[&]{
            std::array<RECT,3> boxes{};
            int index=0;
            for(auto name:{L"Minimize",L"Maximize",L"Close"}){
                VARIANT v{};v.vt=VT_BSTR;v.bstrVal=SysAllocString(name);
                ComPtr<IUIAutomationCondition> match;check(uia->CreatePropertyCondition(UIA_NamePropertyId,v,&match));VariantClear(&v);
                ComPtr<IUIAutomationElementArray> matches;check(root->FindAll(TreeScope_Children,match.Get(),&matches));
                int count{};if(matches)check(matches->get_Length(&count));
                if(count!=1)throw std::runtime_error("Missing or duplicate title bar button: "+utf8(name));
                ComPtr<IUIAutomationElement> button;check(matches->GetElement(0,&button));
                check(button->get_CurrentBoundingRectangle(&boxes[index++]));
            }
            return boxes;
        };
        const bool checkDraft=!narrowListening&&!liveListening;
        if(checkDraft){
            invoke(L"Remix");invoke(L"Studio");invoke(L"Slowed + Reverb");
            invoke(L"Library");find(L"Song 01");
        }
        find(L"Listen together");
        auto playerCaption=captions();
        invoke(L"Listen together");captions();find(L"This device");Sleep(490);
        auto roomCaption=captions();
        for(size_t i=0;i<roomCaption.size();++i){
            if(EqualRect(&roomCaption[i],&playerCaption[i])||(i&&roomCaption[i-1].right>roomCaption[i].left))
                throw std::runtime_error("Caption controls did not move into the room group");
        }
        expectHidden(L"Listen together");
        RECT roomBounds{};GetWindowRect(hwnd,&roomBounds);
        auto originalStyle=GetWindowLongPtrW(hwnd,GWL_STYLE);
        auto roomWindow=[&](bool full){
            find(full?L"Exit full screen":L"Full screen");
            RECT actual{};GetWindowRect(hwnd,&actual);
            if(!full){
                if(!EqualRect(&actual,&roomBounds)||GetWindowLongPtrW(hwnd,GWL_STYLE)!=originalStyle)
                    throw std::runtime_error("Room did not restore placement and window style");
                find(L"Minimize");return;
            }
            MONITORINFO info{sizeof(info)};
            GetMonitorInfoW(MonitorFromWindow(hwnd,MONITOR_DEFAULTTONEAREST),&info);
            RECT client{};GetClientRect(hwnd,&client);
            MapWindowPoints(hwnd,nullptr,reinterpret_cast<POINT*>(&client),2);
            if(!EqualRect(&actual,&info.rcMonitor)||!EqualRect(&client,&actual)||
               (GetWindowLongPtrW(hwnd,GWL_STYLE)&(WS_CAPTION|WS_THICKFRAME)))
                throw std::runtime_error("Room did not occupy the monitor");
            for(auto name:{L"Minimize",L"Maximize",L"Close",L"Mute",L"Unmute"})expectHidden(name);
        };
        invoke(L"Full screen");roomWindow(true);find(L"Create room");
        PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);roomWindow(false);find(L"This device");
        expectHidden(L"Mute");expectHidden(L"Unmute");
        roomButtons({L"Create room",L"Create karaoke room"});
        invoke(L"Change avatar and shape");find(L"Choose photo");invoke(L"Clover");invoke(L"Done");Sleep(360);
        type(L"Display name",roomName);
        auto meLabel=roomName+L" (you)";
        auto singerLabel=L"Current singer · "+roomName;
        lan::Nearby karaokeStage;
        {
            lan::Discovery karaokeScan(network);
            invoke(L"Create karaoke room");find(singerLabel.c_str());find(L"Open lyrics");
            find(L"Local mic off");expectHidden(L"Local mic on");
            awaitRoom([&]{
                for(auto& r:karaokeScan.poll())if(r.name==roomName){karaokeStage=r;return true;}
                return false;
            },"Karaoke room not advertised");
            lan::AudioPipe sink;
            auto singer=lan::Room::join({},L"Linh",0,true,&sink,{},0,karaokeStage);
            invoke(L"Allow listener");find(L"Linh");
            awaitRoom([&]{
                auto s=singer->status();
                return s.live&&s.music.karaoke.singer&&!s.music.karaoke.reduceVocals;
            },"Guest did not receive karaoke backing track state");
            find(L"Share mic");expectHidden(L"Mute my mic");
            invoke(L"Voice levels");roomButtons({L"My audio",L"Singers"},L"My audio");
            auto expectLevel=[&](const wchar_t* label,double expected){
                ComPtr<IUIAutomationRangeValuePattern> range;
                check(find(label)->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&range)));
                double value{};check(range->get_CurrentValue(&value));
                if(value!=expected)throw std::runtime_error("Unexpected voice level: "+utf8(label));
            };
            expectLevel(L"Self-monitor volume",100);
            expectLevel(L"Other singers",100);
            slider(L"Mic boost",12);slider(L"Self-monitor volume",200);slider(L"Other singers",500);
            invoke(L"Reset levels");expectLevel(L"Mic boost",0);expectLevel(L"Self-monitor volume",100);expectLevel(L"Other singers",100);
            invoke(L"Singers");slider(L"Room · Linh",500);slider(L"This device · Linh",70);
            awaitRoom([&]{
                auto s=singer->status();auto me=s.member(s.me);
                return me&&me->voicePercent==500&&me->voiceDb==14&&me->localPercent==-1&&!me->mic;
            },"Room mix did not arrive independently of local mix");
            invoke(L"Reset Room · Linh");invoke(L"Dismiss");find(L"Share mic");
            invoke(L"Audio devices");find(L"Room microphone");find(L"Karaoke voices");
            expectHidden(L"Music · Auto");
            invoke(L"Dismiss");find(L"Share mic");expectHidden(L"Mute my mic");
            invoke(singerLabel.c_str());
            roomButtons({L"Lead",L"Duet"},L"Lead");
            roomButtons({L"Open duet",L"Pass turn"});
            invoke(L"Open duet");
            awaitRoom([&]{return singer->status().music.onStage().open;},"Duet didn't open");
            auto initial=singer->status().music;
            if(!initial.current()||!singer->sing(initial.current()->key,lan::Turn::Join))
                throw std::runtime_error("Couldn't join duet");
            auto duetLabel=L"Duet · "+roomName+L" & Linh";
            find(duetLabel.c_str());
            // Close the duplicate text summary to check the player card itself.
            invoke(L"Back to queue");find(L"Song 02");
            roomButtons({duetLabel.c_str(),L"Next singer"});
            invoke(duetLabel.c_str());find(meLabel.c_str());
            if(singer->microphone())throw std::runtime_error("Joining a duet opened the guest microphone");
            expectHidden(L"Mute my mic");
            invoke(L"Sing solo");find(singerLabel.c_str());invoke(L"Back to queue");
            find(L"Song 02");find(L"Song 03");
            invoke(L"Register to sing");
            roomButtons({L"Register solo",L"Open duet"});
            invoke(L"Register solo");
            auto key=initial.order->at(1).key;
            awaitRoom([&]{return singer->status().music.singers(key).lead==1;},"Solo signup wasn't shared");
            invoke(L"Back to queue");
            holdQueue(L"Remove from queue",L"Song 03");
            awaitRoom([&]{
                auto state=singer->status().music;
                return state.order&&state.order->size()==36&&state.order->at(2).key==key&&
                       state.singers(key).lead==1&&state.cursor==0;
            },"Dragging from a row button removed a song or lost its registration");
            holdQueue(L"Song 02",L"Song 03");
            awaitRoom([&]{return singer->status().music.order->at(1).key==key;},"Karaoke reorder didn't reverse");
            invoke(L"Singers");invoke(L"Withdraw");invoke(L"Back to queue");
            awaitRoom([&]{return !singer->status().music.singers(key).lead;},"Withdrawal wasn't shared");
            enterRoomSearch(L"Register a song");find(L"Solo");invoke(L"Open duet");
            roomButtons({L"Solo",L"Open duet",L"Music only"},L"Open duet");
            roomButtons({L"Add to queue",L"Play next",L"Play now"},L"Add to queue");
            unsigned duetCopy{};
            invoke(L"Play next");submitRoomSearch(L"Song 02",true);invoke(L"Song 02 · Bình");
            awaitRoom([&]{
                auto state=singer->status().music;
                if(!state.order||state.order->size()!=37||state.cursor!=0)return false;
                duetCopy=state.order->at(1).key;
                return duetCopy!=key&&state.order->at(2).key==key&&state.singers(duetCopy)==lan::Singers{1,0,true}
                    &&!state.singers(key).lead;
            },"The picker did not register the duplicate as a separate duet");
            invoke(L"Remove from queue");
            awaitRoom([&]{
                auto state=singer->status().music;
                return state.order&&state.order->size()==36&&state.order->at(1).key==key&&
                       !state.karaoke.turns.contains(duetCopy);
            },"A quick tap did not remove only the registered copy");
            if(narrowListening)invoke(L"Lobby");
            puts("Karaoke picker, solo, duet, self-mute default and hold from row controls passed.");
            if(singer->nextSinger()||singer->setVocalReduction(false))
                throw std::runtime_error("Guest changed the karaoke session");
            invoke(L"Reduce vocals");find(L"All vocals");invoke(L"Lead only");invoke(L"Cancel");
            awaitRoom([&]{return !singer->status().music.karaoke.reduceVocals;},"Reduction stayed on");
            invoke(L"Next singer");find(L"Current singer · Linh");
            awaitRoom([&]{auto s=singer->status();return s.music.karaoke.singer==s.me;},"Turn did not sync");
            singer.reset();find(singerLabel.c_str());
            invoke(L"Reduce vocals");invoke(L"Cancel");invoke(L"End room");find(L"Create room");
        }
        {
            lan::AudioPipe source,input,voices;
            auto reference=lan::Room::host(network,L"Timing reference",source,{},0,false,
                                           lan::RoomMode::Karaoke,{&input,&voices});
            awaitRoom([&]{return reference->status().live;},"Timing room did not start");
            invoke(L"Use an invite");type(L"Paste invite",reference->status().invite);invoke(L"Join room");
            find(L"Share mic");invoke(L"Audio devices");find(L"Music · Auto");
            invoke(L"Voice levels");slider(L"Self-monitor volume",180);invoke(L"Singers");
            expectHidden(L"Room · Timing reference");
            slider(L"This device · Timing reference",5);invoke(L"Dismiss");find(L"Music · Auto");
            roomButtons({L"Earlier",L"Reset",L"Later"});
            invoke(L"Earlier");find(L"Music -10 ms");invoke(L"Reset");find(L"Music · Auto");
            invoke(L"Later");find(L"Music +10 ms");invoke(L"Dismiss");
            find(L"Share mic");expectHidden(L"Mute my mic");
            invoke(L"Leave room");find(L"Create room");
            puts("Karaoke guest adjusted music both ways and returned to Auto without opening a mic.");
        }
        lan::Discovery scan(network);
        invoke(L"Create room");find(meLabel.c_str());find(L"Copy invite");
        expectHidden(L"Next singer");expectHidden(L"Reduce vocals");expectHidden(L"Local mic off");
        lan::Nearby nearRoom;
        awaitRoom([&]{
            for(auto& r:scan.poll())if(r.name==roomName&&r.publicKey!=karaokeStage.publicKey){nearRoom=r;return true;}
            return false;
        },"The desktop host did not advertise itself");
        {
            lan::AudioPipe sink;
            // Outside the room, approve a join from the expanded island and
            // set the guest's role before the first roster arrives.
            if(!narrowListening){
                invoke(L"Back to player");find(L"Listen together");Sleep(520);
                RECT box{};check(find(L"Listen together")->get_CurrentBoundingRectangle(&box));
                POINT p{(box.left+box.right)/2,(box.top+box.bottom)/2};ScreenToClient(hwnd,&p);
                PostMessageW(hwnd,WM_MOUSEMOVE,0,MAKELPARAM(p.x,p.y));
                BSTR summary{};
                check(find(L"Preview, Listening room")->get_CurrentItemStatus(&summary));
                bool counts=summary&&View(summary).contains(L"1 listening")&&View(summary).contains(L"0 song requests");
                SysFreeString(summary);
                if(!counts)throw std::runtime_error("Room preview has no live counts");
                PostMessageW(hwnd,WM_MOUSEMOVE,0,MAKELPARAM(10,10));
            }
            auto listener=lan::Room::join({},L"An",0,true,&sink,{},0,nearRoom);
            if(narrowListening)invoke(L"Allow listener");
            else{
                invoke(L"Room roles");invoke(L"DJ");invoke(L"Accept join request");
                awaitRoom([&]{return listener->status().can(lan::SkipSongs);},"Role was lost at admission");
                invoke(L"Listen together");
            }
            find(L"An");
            awaitRoom([&]{auto s=listener->status();return s.live&&s.music.order&&s.music.order->size()==36&&
                s.people.front().shape==3&&(!narrowListening||(s.people.front().photo&&
                    s.people.front().photo->front()==0xff183d9b));},"Public admission, queue or avatar did not sync");
            if(narrowListening)invoke(L"Up next");
            auto roomQueue=listener->status().music.order;
            auto firstKey=roomQueue->at(1).key;
            holdQueue(L"Song 02",L"Song 03",true);
            if(listener->status().music.order->at(1).key!=firstKey)throw std::runtime_error("Canceled hold moved a song");
            holdQueue(L"Song 02",L"Song 03");
            awaitRoom([&]{return listener->status().music.order->at(2).key==firstKey;},"Room drag didn't sync");
            holdQueue(L"Song 02",L"Song 03");
            awaitRoom([&]{return listener->status().music.order->at(1).key==firstKey;},"Room drag didn't reverse");
            if(!listener->suggest({L"Shared song",L"Test",135},L"abc012345_9",lan::Placement::Next))
                throw std::runtime_error("Cannot add a recording");
            awaitRoom([&]{auto list=listener->status().music.order;return list&&list->size()==37&&
                list->at(1).addedBy==L"An"&&list->at(1).video==L"abc012345_9";},"Host did not credit direct addition");
            auto list=listener->status().music.order;
            listener->edit({lan::Change::Move,list->at(1).key,list->at(2).key});
            awaitRoom([&]{auto q=listener->status().music.order;return q&&q->size()==37&&
                q->at(2).editedBy==L"An";},"Host did not credit a queue move");
            listener->edit({lan::Change::Remove,list->at(1).key});
            awaitRoom([&]{auto s=listener->status();return s.music.order&&s.music.order->size()==36&&
                s.music.activity.size()>=3;},"Host did not apply remote removal");
            invoke(narrowListening?L"Requests":L"Requests  0");invoke(L"Review songs");
            awaitRoom([&]{return !listener->status().can(lan::AddSongs);},"Room moderation did not turn on");
            if(!narrowListening){
                invoke(L"Back to player");find(L"Listen together");
                if(!listener->suggest({L"Island song",L"Test",120},L"abc012345_5",lan::Placement::End))
                    throw std::runtime_error("Island selection failed");
                invoke(L"Room roles");invoke(L"Request only");
                awaitRoom([&]{return !listener->status().can(lan::SkipSongs);},"Role change didn't reach guest");
                invoke(L"Decline song request");
                awaitRoom([&]{return listener->status().requests.empty();},"Decline failed");
                invoke(L"Listen together");invoke(L"An");invoke(L"Edit queue");invoke(L"Back to lobby");
                awaitRoom([&]{return listener->status().can(lan::EditQueue);},"Guest needs queue edits");
                invoke(L"Requests  0");
            }
            if(!listener->suggest({L"Another request",L"Test",120},L"abc012345_8",lan::Placement::End))
                throw std::runtime_error("Moderated selection failed");
            find(L"Another request");invoke(L"Top votes");invoke(L"Another request");
            roomButtons({L"Add to queue",L"Play next",L"Play now"});
            puts("Room icon buttons retained names, selection and independent hit targets.");
            invoke(L"Back to requests");invoke(L"Accept and play next");
            awaitRoom([&]{auto q=listener->status().music.order;return q&&q->size()==37&&
                q->at(1).video==L"abc012345_8"&&q->at(1).addedBy==L"An";},"Approval lost the queue position or credit");
            listener->edit({lan::Change::Remove,listener->status().music.order->at(1).key});
            awaitRoom([&]{return listener->status().music.order->size()==36;},"Removal after approval failed");
            invoke(L"Review songs");
            awaitRoom([&]{return listener->status().can(lan::AddSongs);},"Moderation did not release direct adds");
            if(!listener->enqueue({{L"Music A",L"T",135,0,L"abc012345_7"},{L"Music B",L"T",99,0,L"abc012345_6"}},
                                  lan::Placement::End))throw std::runtime_error("Cannot add an album");
            awaitRoom([&]{auto q=listener->status().music.order;return q->size()==38&&
                listener->status().music.queued==3&&q->at(2).addedBy==L"An"&&q->at(2).video==L"abc012345_7"&&q->at(3).video==L"abc012345_6"&&
                q->at(4).title==L"Song 03";},"Album order or attribution incorrect");
            auto album=listener->status().music.order;
            listener->edit({lan::Change::Remove,album->at(2).key});
            listener->edit({lan::Change::Remove,album->at(3).key});
            awaitRoom([&]{return listener->status().music.order->size()==36;},"Album removal failed");
        }
        invoke(narrowListening?L"Up next":L"Up next  35");
        invoke(L"Song 02");find(L"Pause");
        slider(L"Volume",.2);invoke(L"Pause");
        if(narrowListening)invoke(L"Lobby");
        PostMessageW(hwnd,WM_KEYDOWN,VK_F11,1);roomWindow(true);find(meLabel.c_str());
        slider(L"Volume",.73);invoke(L"Exit full screen");roomWindow(false);
        RECT railEntry{},playerEntry{};
        for(int i=0;i<3;++i){
            if(i==2){invoke(L"Full screen");roomWindow(true);}
            invoke(L"Back to player");captions();find(L"Library");expectHidden(L"Back to player");
            auto returned=captions();
            for(size_t j=0;j<returned.size();++j)if(!EqualRect(&returned[j],&playerCaption[j]))
                throw std::runtime_error("Caption did not return to its original bounds");
            RECT actual{};GetWindowRect(hwnd,&actual);
            if(!EqualRect(&actual,&roomBounds)||GetWindowLongPtrW(hwnd,GWL_STYLE)!=originalStyle)
                throw std::runtime_error("Back from full screen room did not restore the player");
            auto entryBounds=[&](const wchar_t* name,RECT& initial){
                RECT b{};check(find(name)->get_CurrentBoundingRectangle(&b));
                if(!i)initial=b;
                if(IsRectEmpty(&b)||!EqualRect(&initial,&b))
                    throw std::runtime_error("Listening room shortcut changed bounds after returning");
                POINT center{(b.left+b.right)/2,(b.top+b.bottom)/2};
                ScreenToClient(hwnd,&center);return center;
            };
            auto launch=entryBounds(L"Listen together",railEntry);
            if(!narrowListening){
                auto badge=entryBounds(L"Return to listening room",playerEntry);
                if(playerEntry.left<=railEntry.right||playerEntry.bottom>=railEntry.top)
                    throw std::runtime_error("The two room shortcuts are not in their own positions");
                if(i==1)launch=badge;
            }
            if(i==2)invoke(L"Listen together");
            else{
                auto point=MAKELPARAM(launch.x,launch.y);
                PostMessageW(hwnd,WM_MOUSEMOVE,0,point);
                PostMessageW(hwnd,WM_LBUTTONDOWN,MK_LBUTTON,point);
                PostMessageW(hwnd,WM_LBUTTONUP,0,point);
            }
            find(meLabel.c_str());expectHidden(L"Listen together");expectHidden(L"Return to listening room");
        }
        invoke(L"End room");find(L"Create room");
        lan::AudioPipe source;
        auto hostName=std::format(L"Mai{}",pi.dwProcessId);
        auto host=lan::Room::host(network,hostName,source,{},0,true);
        lan::Music nowPlaying;
        nowPlaying.order=std::make_shared<lan::Queue>(lan::Queue{
            {L"Room track",L"Test",95,1,{},hostName},{L"Another song",L"Test",70,2,{},L"An"},
            {L"Second track",L"Test",70,3,{},hostName}});
        nowPlaying.playing=true;nowPlaying.shared=true;host->publish(nowPlaying);
        invoke((L"Join "+hostName).c_str());
        awaitRoom([&]{return !host->status().knocks.empty();},"Guest did not knock");
        Sleep(570);
        RECT cancel{},avatar{};
        check(find(L"Cancel")->get_CurrentBoundingRectangle(&cancel));
        check(find(L"Change avatar and shape")->get_CurrentBoundingRectangle(&avatar));
        if(cancel.top<=avatar.bottom||cancel.bottom-cancel.top<(avatar.bottom-avatar.top)*.8f||
           cancel.bottom>avatar.top+15*(avatar.bottom-avatar.top))
            throw std::runtime_error("Waiting room overflowed the lobby or clipped Cancel");
        host->admit(host->status().knocks.front().id,true);
        find(hostName.c_str());find(meLabel.c_str());find(L"Room track");expectHidden(L"Guest playback");
        auto guestId=host->status().people.back().id;
        if(narrowListening)invoke(L"Up next");
        find(L"Another song");
        std::unordered_set<unsigned> art;
        awaitRoom([&]{
            for(auto id:host->takeWanted()){art.insert(id);host->supply(id,{});}
            return art.contains(1|lan::fullArt)&&art.contains(2)&&art.contains(3);
        },"The guest did not request the full cover and visible queue thumbnails");
        if(liveListening){
            // Anonymous public search, with a local-only host. Select a
            // result by artist so this check tolerates changes in ranking.
            enterRoomSearch(L"Add a song");
            submitRoomSearch(L"Tycho A Walk");
            invoke(L"Play next");
            ComPtr<IUIAutomationCondition> any;check(uia->CreateTrueCondition(&any));
            Str publicTitle;
            for(int i=0;i<140&&publicTitle.empty();i++){
                ComPtr<IUIAutomationElementArray> all;check(root->FindAll(TreeScope_Children,any.Get(),&all));
                int count=0;check(all->get_Length(&count));
                for(int j=0;j<count&&publicTitle.empty();++j){
                    ComPtr<IUIAutomationElement> item;
                    if(FAILED(all->GetElement(j,&item))||!item)continue;
                    BSTR by=nullptr;
                    bool tycho=SUCCEEDED(item->get_CurrentItemStatus(&by))&&by&&View(by).contains(L"Tycho");
                    SysFreeString(by);
                    if(!tycho)continue;
                    BSTR name=nullptr;
                    if(SUCCEEDED(item->get_CurrentName(&name))&&name)publicTitle=name;
                    SysFreeString(name);
                }
                if(publicTitle.empty())Sleep(100);
            }
            if(publicTitle.empty())throw std::runtime_error("Public song picker returned no Tycho recordings");
            invoke(publicTitle.c_str());
            awaitRoom([&]{return !host->status().requests.empty();},"Public song selection was not delivered");
            auto received=host->status().requests.front();
            if(!received.direct||received.member!=guestId||received.video.size()!=11||
               !publicTitle.starts_with(received.song.title)||!received.song.artist.contains(L"Tycho")||
               received.placement!=lan::Placement::Next)throw std::runtime_error("Public selection changed in transit");
            printf("Selected %s by %s from the live song picker.\n",utf8(publicTitle).c_str(),utf8(received.song.artist).c_str());
            host->decide(received.id,true);
            awaitRoom([&]{return host->status().requests.empty();},"Public selection was not acknowledged");
        }
        auto pickTrack=[&](const wchar_t* button){
            enterRoomSearch(button);
            submitRoomSearch(L"https://music.youtube.com/watch?v=abc012345_9&list=RDabc012345_9");
            invoke(L"Video · abc012345_9 · Song");
            awaitRoom([&]{return !host->status().requests.empty();},"No song selected");
        };
        pickTrack(L"Add a song");
        auto pending=host->status().requests.front();
        if(!pending.direct||pending.video!=L"abc012345_9"||pending.member!=guestId)
            throw std::runtime_error("Incorrect recording or credit");
        host->decide(pending.id,true);host->setAccess(guestId,lan::allAccess&~lan::AddSongs);
        pickTrack(L"Request song");find(L"Withdraw request");
        if(host->status().requests.front().direct)throw std::runtime_error("Moderation failed");
        invoke(L"Withdraw request");
        awaitRoom([&]{return host->status().requests.empty();},"Withdrawal not delivered");
        invoke(narrowListening?L"Up next":L"Up next  2");find(L"Another song");
        auto edit=[&](lan::Change kind){
            lan::Edit result;
            awaitRoom([&]{
                for(auto& e:host->takeEdits())if(e.kind==kind){result=e;return true;}
                return false;
            },"Missing edit from desktop");
            return result;
        };
        // Queue editing and playback control are independent grants.
        host->setAccess(guestId,lan::EditQueue|lan::RequestSongs);
        find(L"Play next");
        holdQueue(L"Another song",L"Second track");
        auto held=edit(lan::Change::Move);
        if(held.key!=2||held.target!=3||!host->takeCommands().empty())
            throw std::runtime_error("Guest hold did not preserve the queue occurrence");
        host->setAccess(guestId,lan::RequestSongs);Sleep(420);
        expectHidden(L"Remove from queue");
        holdQueue(L"Another song",L"Second track");
        if(!host->takeEdits().empty())throw std::runtime_error("Read-only guest reordered songs");
        host->setAccess(guestId,lan::allAccess&~lan::AddSongs);
        invoke(L"Play next");auto move=edit(lan::Change::Move);
        if(move.key!=3||move.target!=2)throw std::runtime_error("Moved wrong occurrence");
        invoke(L"Open queue");find(L"Another song · Test");invoke(L"Move down");edit(lan::Change::Move);
        invoke(L"Return to listening room");find(hostName.c_str());
        invoke(L"Remix");invoke(L"Studio");invoke(L"Nightcore");
        auto scene=edit(lan::Change::Remix).sound;
        if(scene.remix!=studioPreset(2))throw std::runtime_error("Incomplete studio preset in room");
        nowPlaying.sound=scene;host->publish(nowPlaying);
        invoke(L"All songs");
        // Like the real host, acknowledge the scope change. Otherwise the
        // next host snapshot can restore This song during compact scrolling.
        auto global=edit(lan::Change::Remix).sound;
        if(!global.global||global.enabled)throw std::runtime_error("Missing global studio scope");
        nowPlaying.sound=global;host->publish(nowPlaying);
        if(narrowListening)scrollBy(180);
        invoke(L"Rock");
        auto sharedEq=edit(lan::Change::Equalizer).sound.fx;
        if(sharedEq.studio.eq.preset!=1)throw std::runtime_error("Missing shared room EQ");
        nowPlaying.sound.fx=sharedEq;host->publish(nowPlaying);
        invoke(L"Listen together");find(hostName.c_str());invoke(L"Back to player");Sleep(590);invoke(L"Pause");
        awaitRoom([&]{
            for(auto c:host->takeCommands())if(c==lan::Command::Pause)return true;
            return false;
        },"Back to player discarded the room session");
        if(!narrowListening){
            // A local copy can be analysed without pausing anyone else.
            auto order=std::make_shared<lan::Queue>(*nowPlaying.order);
            order->front()={L"Song 03",L"Test",83,4,{},hostName};
            nowPlaying.order=order;host->publish(nowPlaying);find(L"Song 03");
            invoke(L"Library");
#if YADA_FULL
            expectHidden(L"Choose osu! difficulty");expectHidden(L"Search storyboards");
#endif
            find(L"Pause");
            if(!host->takeCommands().empty())throw std::runtime_error("Local Pulse interrupted shared playback");
        }
        nowPlaying.playing=false;nowPlaying.cursor=2;host->publish(nowPlaying);
        find(L"Play");
        nowPlaying.position=33.5;host->publish(nowPlaying);
        awaitRoom([&]{
            ComPtr<IUIAutomationRangeValuePattern> range;
            check(find(L"Seek")->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&range)));
            double v=0;
            return range&&SUCCEEDED(range->get_CurrentValue(&v))&&std::abs(v-33.5)<.1;
        },"The paused player ignored a remote seek");
        invoke(L"Listen together");find(L"Second track");find(L"Play");
        invoke(L"Full screen");roomWindow(true);
        host->publish({});find(L"Waiting for music");roomWindow(true);
        host->publish(nowPlaying);find(L"Second track");
        PostMessageW(hwnd,WM_KEYDOWN,VK_F11,1);roomWindow(false);
        invoke(L"Leave room");find(L"Create room");find(L"Song 02");Sleep(390);
        invoke(L"Use an invite");type(L"Paste invite",host->status().invite);invoke(L"Join room");
        find(hostName.c_str());find(L"Second track");
        if(checkDraft){
            nowPlaying.order=std::make_shared<lan::Queue>(lan::Queue{
                {L"Song 01",L"An; Bình",83,5,L"sameTrack01",hostName}});
            nowPlaying.cursor=0;nowPlaying.sound={};nowPlaying.sound.enabled=true;
            nowPlaying.sound.remix.speed=125;host->publish(nowPlaying);
            find(L"Song 01");invoke(L"Remix");invoke(L"Versions");Sleep(450);
            expectHidden(L"Restore draft");
            invoke(L"Listen together");find(hostName.c_str());
        }
        invoke(L"Leave room");find(L"Song 02");
        PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);find(L"Library");
        if(checkDraft){
            invoke(L"Previous song");find(L"Song 01");
            invoke(L"Remix");invoke(L"Versions");invoke(L"Restore draft");invoke(L"Studio");
            ComPtr<IUIAutomationRangeValuePattern> speed;
            check(find(L"Speed")->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&speed)));
            double value{};check(speed->get_CurrentValue(&value));
            if(value!=85)throw std::runtime_error("Guest remix overwrote the personal draft");
            invoke(L"Next song");find(L"Song 02");invoke(L"Pause");
        }
        puts("Discovery, admission, attribution, direct adds, moderation, shared player, sound and restoration passed.");
        }
    }else if(firstDeck){
        find(L"Add music");invoke(L"Find tracks");find(L"Search DJ library");
        find(L"Load A · First deck");expectHidden(L"Load B · First deck");
        invoke(L"Load A · First deck");find(L"Deck A play");find(L"Beat match");
        invoke(L"Find tracks");find(L"Load B · First deck");invoke(L"Load B · First deck");
        find(L"Deck B play");
    }else if(emptyStudio){
        find(L"Intensity");find(L"Keep pitch");
        expectHidden(L"This song");expectHidden(L"Save as");expectHidden(L"Compare");
        invoke(L"Slowed + Reverb");slider(L"Intensity",65);
        invoke(L"FX + speed");invoke(L"Nightcore");
        invoke(L"Reset");invoke(L"Undo");
        find(L"Turn equalizer off");
    }else if(lyricList){
        auto key=[&](WPARAM vk){PostMessageW(hwnd,WM_KEYDOWN,vk,1);Sleep(370);};
        auto bounds=[&](const wchar_t* name){
            RECT b{};check(find(name)->get_CurrentBoundingRectangle(&b));return b;
        };
        auto value=[&](const wchar_t* name){
            ComPtr<IUIAutomationRangeValuePattern> range;
            check(find(name)->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&range)));
            double n{};check(range->get_CurrentValue(&n));return n;
        };
        constexpr auto mic=L"Show lyrics in Now Playing",art=L"Show artwork in Now Playing";
        find(mic);Sleep(530);find(L"Volume");
        auto left=bounds(mic),middle=bounds(L"Sleep timer"),right=bounds(L"Play queue");
        if(left.top!=middle.top||middle.top!=right.top||std::abs(middle.left-left.right)>5||
           std::abs(right.left-middle.right)>5)throw std::runtime_error("Now Playing tools split apart");
        expectHidden(L"Pulse · Play with Z / X  (Ctrl + G)");
        find(L"Expand Up next");
        invoke(mic);find(art);find(L"Second marker");Sleep(520);
        expectHidden(L"Expand Up next");expectHidden(L"Volume");find(L"Repeat off");
        auto sleeve=bounds(L"Expand artwork");
        if(sleeve.top-left.bottom<400||sleeve.bottom-sleeve.top>55)
            throw std::runtime_error("Artwork still consumes the lyric area");
        auto libraryOffset=value(L"Scroll");
        drag(L"Second marker",0,-58);find(L"Follow");
        if(std::abs(value(L"Scroll")-libraryOffset)>1)throw std::runtime_error("Lyric drag scrolled library");
        invoke(L"Follow");expectHidden(L"Follow");
        invoke(L"Second marker");
        if(std::abs(value(L"Seek")-22)>.5)throw std::runtime_error("Lyric did not seek to the line");
        invoke(L"Play queue");find(L"Save as playlist");find(art);
        invoke(L"Play queue");find(L"Songs");find(art);
        invoke(L"Open lyrics list");find(L"Play on cover");expectHidden(L"Search music");
        invoke(L"Lyrics options");invoke(L"Classic");find(L"Import lyrics");
        invoke(L"Lyrics sources");find(L"This song");find(L"Default");find(L"Local files");
        find(L"Lyrics.ovh");find(L"Unison");find(L"LRCLIB");find(L"Better Lyrics");
        invoke(L"Use default");find(L"Find lyrics");expectHidden(L"Second marker");
        invoke(L"Lyrics sources");invoke(L"Custom API");find(L"Text field");Sleep(280);
        for(auto ch:origin->base+L"/lyrics/{title}")PostMessageW(hwnd,WM_CHAR,ch,1);
        Sleep(360);invoke(L"Save and use");find(L"Server marker");
        invoke(L"Find lyrics for this song");
        for(int i=0;i<80&&origin->lyricRequests<2;++i)Sleep(20);
        if(origin->lyricRequests!=2)throw std::runtime_error("Expected a manual lyric refresh");
        invoke(L"Lyrics sources");invoke(L"Local files");find(L"Second marker");
        Sleep(1450);expectHidden(L"Late answer");find(L"Second marker");
        if(std::abs(value(L"Seek")-22)>.5)throw std::runtime_error("Lyrics source change moved playback");
        invoke(L"Lyrics sources");invoke(L"Default");invoke(L"Automatic");find(L"Second marker");
        invoke(L"Lyrics list settings");find(L"Classic");invoke(L"Apple Music");
        find(L"Play on cover");find(L"Second marker");expectHidden(L"Search music");expectHidden(mic);
        slider(L"Seek",68);invoke(L"End");
        if(std::abs(value(L"Seek")-70)>.5)throw std::runtime_error("Full list seek failed");
        key(VK_F11);find(L"Play on cover");expectHidden(L"Collapse player");
        key(VK_ESCAPE);find(L"Play on cover");
        key(VK_END);find(L"Follow");invoke(L"Follow");
        Sleep(2850);expectHidden(L"Lyrics options");expectHidden(L"Back");
        key(VK_TAB);invoke(L"Lyrics options");invoke(L"Classic");
        find(L"Import lyrics");find(L"Search music");
        invoke(L"Back");find(art);find(L"Songs");
        invoke(art);find(mic);find(L"Expand Up next");Sleep(480);find(L"Volume");
        if(!SetWindowPos(hwnd,nullptr,0,0,1030,565,SWP_NOMOVE|SWP_NOACTIVATE|SWP_NOZORDER))
            throw std::runtime_error("Cannot resize lyrics test");
        invoke(mic);find(L"End");Sleep(490);
        if(bounds(L"Expand artwork").top-bounds(art).bottom<250)
            throw std::runtime_error("No room for lyrics on a short window");
        invoke(L"Open lyrics list");invoke(L"Lyrics list settings");invoke(L"Apple Music");
        find(L"Play on cover");key(VK_ESCAPE);find(art);find(L"Songs");
        puts("Panel layout, scroll isolation, timed seek, theme selection, fullscreen and return passed.");
    }else if(settingsPage){
        auto key=[&](WPARAM vk){PostMessageW(hwnd,WM_KEYDOWN,vk,1);Sleep(155);};
        auto focus=[&](const wchar_t* label){check(find(label)->SetFocus());Sleep(90);};
        auto bounds=[&](const wchar_t* label){
            RECT r{};check(find(label)->get_CurrentBoundingRectangle(&r));return r;
        };
        auto end=[&]{if(compactSettings){key(VK_END);Sleep(350);}};
        find(L"Sign in to YouTube Music");find(L"Manage accounts");
        Sleep(430);
        if(!compactSettings){
            expectHidden(L"Control center");
            if(bounds(L"Close").right>bounds(L"Minimize").left)
                throw std::runtime_error("Missing default Apple Music layout");
            // Starting directly in Settings leaves no parent on the stack.
            // A second Back on Home must not return to the dismissed pane.
            invoke(L"Settings");Sleep(350);expectHidden(L"General settings");
            PostMessageW(hwnd,WM_XBUTTONUP,MAKEWPARAM(0,XBUTTON1),0);
            Sleep(330);expectHidden(L"General settings");
            invoke(L"Settings");find(L"General settings");
            invoke(L"Settings");Sleep(350);expectHidden(L"General settings");
            invoke(L"Settings");find(L"General settings");
            invoke(L"Themes");invoke(L"Material 3 Expressive");Sleep(390);invoke(L"General settings");
        }
        auto first=bounds(L"General settings"),last=bounds(L"About YadaMusic and shortcuts");
        if(compactSettings?first.right>=last.left:first.bottom>=last.top)
            throw std::runtime_error("Settings section layout did not adapt to the pane");
        invoke(L"Themes");find(L"Material 3 Expressive");invoke(L"Apple Music");
        Sleep(380);
        expectHidden(L"Add music");expectHidden(L"Control center");expectHidden(L"Open navigation drawer");
        auto backButton=bounds(L"Back"),musicSearch=bounds(L"Search music"),preferences=bounds(L"Settings");
        if(backButton.left<preferences.right||backButton.right>=musicSearch.left||
           std::abs((backButton.top+backButton.bottom)-(musicSearch.top+musicSearch.bottom))>4||
           preferences.top<musicSearch.bottom)
            throw std::runtime_error("Apple Music sidebar and Back placement");
        if(bounds(L"Close").right>bounds(L"Minimize").left||bounds(L"Minimize").right>bounds(L"Maximize").left)
            throw std::runtime_error("Apple Music window control order");
        if(compactSettings)slider(L"Scroll",160);
        find(L"Use colours from album art");invoke(L"Light");invoke(L"Dark");
        if(bounds(L"Back").top!=backButton.top||bounds(L"Settings").top!=preferences.top)
            throw std::runtime_error("Page controls moved during scroll");
        if(compactSettings)slider(L"Scroll",0);
        invoke(L"Material 3 Expressive");
        if(compactSettings)slider(L"Scroll",174);
        invoke(L"Light");invoke(L"Dark");invoke(L"System");
        auto motionOn=[&]{
            BSTR value{};
            check(find(L"Reduce motion")->get_CurrentItemStatus(&value));
            bool on=value&&View(value)==L"On";
            SysFreeString(value);
            return on;
        };
        auto appearance=[&]{
            invoke(L"Themes");
            if(compactSettings){
                ComPtr<IUIAutomationRangeValuePattern> scroll;
                check(find(L"Scroll")->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&scroll)));
                double maximum{};check(scroll->get_CurrentMaximum(&maximum));
                slider(L"Scroll",maximum);
            }else{focus(L"Themes");key(VK_END);Sleep(400);}
        };
        appearance();
        if(motionOn())invoke(L"Reduce motion");
        invoke(L"General settings");
        invoke(L"Run setup again");find(L"Welcome to YadaMusic");Sleep(530);
        expectHidden(L"Reduce motion");expectHidden(L"Back");
        invoke(L"Continue");find(L"Choose a layout");find(L"Material 3 Expressive");
        auto chooseLayout=[&](const wchar_t* name){
            auto start=GetTickCount64();
            invoke(name);
            Sleep(530);
            expectHidden(L"Continue");expectHidden(L"Skip setup");
            find(L"Search music",900);
            invoke(L"Playback settings");
            find(L"Normalise volume with ReplayGain",800);
            invoke(L"General settings");
            find(L"Choose a layout");
            if(GetTickCount64()-start<1500)throw std::runtime_error("Layout peek closed too early");
        };
        chooseLayout(L"Apple Music");invoke(L"Continue");find(L"Appearance");
        invoke(L"Back");find(L"Choose a layout");
        BOOL selected{};
        ComPtr<IUIAutomationElement> style=find(L"Apple Music");
        BSTR status{};check(style->get_CurrentItemStatus(&status));
        selected=status&&View(status)==L"Selected";SysFreeString(status);
        if(!selected)throw std::runtime_error("Setup layout lost after Back");
        invoke(L"Apple Music");key(VK_ESCAPE);find(L"Choose a layout",2500);
        chooseLayout(L"Material 3 Expressive");invoke(L"Continue");find(L"Reduce motion");
        invoke(L"Reduce motion");invoke(L"Skip setup");
        find(L"Run setup again");appearance();
        if(!motionOn())throw std::runtime_error("Setup motion state missing from Settings");
        invoke(L"Reduce motion");
        if(motionOn())throw std::runtime_error("Settings failed to restore animations");
        invoke(L"Reduce motion");
        focus(L"Reduce motion");key(VK_TAB);
        for(int percent:{100,0,37})slider(L"Liquid Glass dimming in percent",percent);
        invoke(L"General settings");focus(L"General settings");key(VK_END);Sleep(450);
        for(auto label:{L"Start in system tray",L"Close to system tray",L"Play on startup"}){
            auto verify=[&](View expected){
                BSTR value{};check(find(label)->get_CurrentItemStatus(&value));
                bool correct=value&&View(value)==expected;SysFreeString(value);
                if(!correct)throw std::runtime_error("Wrong startup toggle: "+utf8(label));
            };
            verify(L"Off");invoke(label);verify(L"On");
        }
        key(VK_HOME);Sleep(380);
        focus(L"General settings");key(VK_RIGHT);
        find(L"Normalise volume with ReplayGain");expectHidden(L"Manage accounts");
        invoke(L"Audio devices");find(L"Refresh devices");
        find(L"Main output");find(L"Second output");
#if YADA_FULL
        find(L"Room microphone");
#else
        expectHidden(L"Room microphone");expectHidden(L"Remix microphone");
        expectHidden(L"Karaoke voices");expectHidden(L"DJ cue");
#endif
        invoke(L"Refresh devices");invoke(L"Main output");invoke(L"Windows default");
        invoke(L"Second output");invoke(L"Off");
#if YADA_FULL
        invoke(L"Karaoke voices");invoke(L"Follow main output");
        invoke(L"Remix microphone");invoke(L"Windows default");
        invoke(L"Room microphone");key(VK_ESCAPE);find(L"Remix microphone");
        invoke(L"Mirror main");invoke(L"DJ cue");invoke(L"Mirror main");
#endif
        invoke(L"Dismiss");find(L"Normalise volume with ReplayGain");
        expectHidden(L"Bass boost in dB");expectHidden(L"Crossfade in seconds");
#if YADA_FULL
        expectHidden(L"Beat mix");
        if(compactSettings){focus(L"Playback settings");key(VK_NEXT);Sleep(400);}
        invoke(L"Data saver");invoke(L"Playback settings");
        invoke(L"Open Sound Studio");find(L"Intensity");slider(L"Bass boost",4);
#else
        expectHidden(L"Beat mix");
        if(compactSettings){focus(L"Playback settings");key(VK_NEXT);Sleep(400);}
        invoke(L"Data saver");invoke(L"Playback settings");
        invoke(L"Open equalizer");find(L"Turn equalizer off");expectHidden(L"Intensity");
#endif
        invoke(L"Back");find(L"Playback settings");
        invoke(L"Library settings");end();invoke(L"Listening stats");find(L"Back");
        invoke(L"Back");find(L"Audio bookmarks");expectHidden(L"Manage accounts");
        invoke(L"Lyrics settings");invoke(L"Lyrics sources");find(L"Embedded tags");find(L"Edit API");invoke(L"Local files");
        end();find(L"Open lyrics list");find(L"Classic");invoke(L"Apple Music");
        if(compactSettings){key(VK_HOME);Sleep(350);}
        drag(L"Sync lyrics",-315,0);
        find(L"Material 3 Expressive");invoke(L"Privacy settings");
        find(L"Save new searches on this device");end();
        const auto cache=L"Cache limit in MB";
        slider(cache,88);focus(cache);key(VK_RIGHT);
        ComPtr<IUIAutomationRangeValuePattern> range;
        check(find(cache)->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&range)));
        double value{};check(range->get_CurrentValue(&value));
        if(value!=96)throw std::runtime_error("Cache limit arrow key did not advance by one step");
        invoke(L"About YadaMusic and shortcuts");
        const auto product=YADA_LYRIC_EFFECTS?L"YadaMusic Full":L"YadaMusic Lite";
        find(product);find(L"Open source");expectHidden(L"Dismiss");
        invoke(L"Keyboard shortcuts");find(L"Search shortcuts");expectHidden(product);
        invoke(L"Close shortcuts");find(product);
        end();find(L"Open-source licences");
        invoke(L"General settings");appearance();find(L"Reduce motion");
        puts("Settings navigation, keyboard, gestures, controls, edition and shortcuts passed.");
    }else if(shortcuts){
#if !YADA_FULL
        find(L"Equalizer");Sleep(520);invoke(L"Equalizer");
        find(L"Turn equalizer on");expectHidden(L"Speed");expectHidden(L"Decks");
        invoke(L"Rock");find(L"Turn equalizer off");
        invoke(L"Reset EQ");find(L"Turn equalizer on");
        invoke(L"Keyboard shortcuts");find(L"Open equalizer");
        expectHidden(L"Open Pulse");expectHidden(L"Open Remix");expectHidden(L"DJ keys in Remix");
        invoke(L"Close shortcuts");Sleep(400);invoke(L"Listen together");
        find(L"Create room");expectHidden(L"Create karaoke room");
#else
        auto bounds=[&](const wchar_t* name){
            RECT r{};check(find(name)->get_CurrentBoundingRectangle(&r));return r;
        };
        auto click=[&](const wchar_t* name){
            auto r=bounds(name);
            POINT pt{(r.left+r.right)/2,(r.top+r.bottom)/2};ScreenToClient(hwnd,&pt);
            PostMessageW(hwnd,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(pt.x,pt.y));
            PostMessageW(hwnd,WM_LBUTTONUP,0,MAKELPARAM(pt.x,pt.y));
        };
        auto type=[&](View input){
            for(wchar_t ch:input)PostMessageW(hwnd,WM_CHAR,ch,0);
        };
        find(L"Studio");Sleep(520);invoke(L"Studio");find(L"Speed");Sleep(520);
        auto left=bounds(L"Back").left,rightEdge=bounds(L"Save as").right;
        // The main controls and EQ share one workspace and outside margins.
        auto aligned=[&](const wchar_t* first,const wchar_t* last){
            return std::abs(left-bounds(first).left)<=1&&std::abs(rightEdge-bounds(last).right)<=1;
        };
        if(!aligned(L"Slowed + Reverb",L"Live Hall")||!aligned(L"Speed",L"Turn equalizer on")||
           bounds(L"Compare").left<left-1||bounds(L"Speed").right>bounds(L"Flat").left)
            throw std::runtime_error("Studio controls have different margins or overlap");
        expectHidden(L"Next presets");expectHidden(L"Master");expectHidden(L"Song FX");
        auto help=bounds(L"Keyboard shortcuts");
        if(help.left<bounds(L"Expand player").right)throw std::runtime_error("Help overlaps Expand player");
        expectHidden(L"Dark theme");expectHidden(L"Light theme");
        click(L"Keyboard shortcuts");
        find(L"Search shortcuts");expectHidden(L"Choose difficulty in osu! Library");expectHidden(L"Turn equalizer on");
        type(L"Ctrl+Shift+O");
        find(L"Clear shortcut search");Sleep(140);
        auto result=find(L"Add a folder");
        CONTROLTYPEID role{};check(result->get_CurrentControlType(&role));
        if(role!=UIA_TextControlTypeId)throw std::runtime_error("Shortcut exposed as an action");
        expectHidden(L"Open Pulse");expectHidden(L"Open music files");
        type(L"???");find(L"No shortcuts found");
        invoke(L"Clear shortcut search");find(L"Volume up 5%");
        PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);
        find(L"Turn equalizer on");expectHidden(L"Search shortcuts");
        type(L"?");find(L"Search shortcuts");
        type(L"remix");find(L"Open Remix");find(L"Cancel cover drag");expectHidden(L"Open Pulse");
        invoke(L"Close shortcuts");find(L"Turn equalizer on");
        // Let this filtered view finish closing before testing a fresh wave.
        Sleep(360);
        auto windowClose=bounds(L"Close");
        auto width=[](RECT r){return r.right-r.left;};
        auto hover=[&](RECT r){
            POINT p{(r.left+r.right)/2,(r.top+r.bottom)/2};ScreenToClient(hwnd,&p);
            PostMessageW(hwnd,WM_MOUSEMOVE,0,MAKELPARAM(p.x,p.y));Sleep(450);
        };
        BOOL animate=TRUE;SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION,0,&animate,0);
        PostMessageW(hwnd,WM_MOUSELEAVE,0,0);
        PostMessageW(hwnd,WM_KEYDOWN,VK_F1,1);
        auto backRow=find(L"Back 5 seconds"),forwardRow=find(L"Forward 5 seconds");
        auto first=bounds(L"Back 5 seconds"),next=bounds(L"Forward 5 seconds");
        expectHidden(L"Choose difficulty in osu! Library");expectHidden(L"Clear shortcut search");
        if(animate){
            // Follow two adjacent rows through the wave, before moving the
            // pointer. Their centres and vertical positions must stay put.
            auto pulsing=[&](IUIAutomationElement* row,RECT base){
                RECT r{};check(row->get_CurrentBoundingRectangle(&r));
                if(r.top!=base.top||r.bottom!=base.bottom||std::abs(r.left+r.right-base.left-base.right)>2)
                    throw std::runtime_error("Shortcut moved during the entrance");
                return width(r)>width(base);
            };
            bool lower=false,upper=false,settled=false;
            auto deadline=GetTickCount64()+6500;
            while(GetTickCount64()<deadline){
                bool a=pulsing(backRow.Get(),first),b=pulsing(forwardRow.Get(),next);
                if(a&&!lower)throw std::runtime_error("Shortcut wave did not start with the lower row");
                lower|=b;upper|=a;
                if(upper&&!a&&!b){settled=true;break;}
                Sleep(12);
            }
            if(!settled)throw std::runtime_error("Shortcut hover wave did not rise and settle");
        }
        auto search=bounds(L"Search shortcuts");
        hover(first);
        if((animate&&width(bounds(L"Back 5 seconds"))<=width(first))||
           width(bounds(L"Forward 5 seconds"))!=width(next))
            throw std::runtime_error("Shortcut hover did not isolate the current row");
        hover(next);
        if(width(bounds(L"Back 5 seconds"))!=width(first)||
           (animate&&width(bounds(L"Forward 5 seconds"))<=width(next)))
            throw std::runtime_error("Hover did not follow the pointer between read-only rows");
        PostMessageW(hwnd,WM_MOUSELEAVE,0,0);Sleep(450);
        if(width(bounds(L"Forward 5 seconds"))!=width(next))
            throw std::runtime_error("Shortcut hover stuck after mouse leave");
        auto track=bounds(L"Scroll shortcuts");
        POINT corner{};ClientToScreen(hwnd,&corner);
        RECT client{};GetClientRect(hwnd,&client);
        if(track.right<corner.x+client.right-10||track.top>corner.y+20||track.bottom<corner.y+client.bottom-20)
            throw std::runtime_error("Shortcut scrollbar does not span the right edge");
        // The header and rows start out on the same scrolling surface.
        slider(L"Scroll shortcuts",12);
        if(std::abs(search.top-bounds(L"Search shortcuts").top-12)>1||
           std::abs(first.top-bounds(L"Back 5 seconds").top-12)>1)
            throw std::runtime_error("Shortcuts header did not scroll with its rows");
        PostMessageW(hwnd,WM_KEYDOWN,VK_END,1);Sleep(650);
        auto backToTop=bounds(L"Back to top"),right=bounds(L"Search shortcuts");
        auto smallClose=bounds(L"Close shortcuts");
        if(backToTop.right>=first.left||right.left<=search.right||width(right)>width(search)/3)
            throw std::runtime_error("Collapsed shortcuts header did not move into the margins");
        hover(backToTop);
        if(width(bounds(L"Back to top"))<2*width(backToTop)||width(bounds(L"Search shortcuts"))!=width(right))
            throw std::runtime_error("Hovering the title should expand just the title");
        hover(right);
        auto expandedSearch=bounds(L"Search shortcuts"),expandedClose=bounds(L"Close shortcuts");
        if(width(expandedSearch)<width(search)-2||width(bounds(L"Back to top"))>width(backToTop)+2)
            throw std::runtime_error("Hovering shortcut search did not reveal the field");
        if(std::abs(expandedClose.right-smallClose.right)>1||width(expandedClose)<=width(smallClose)||
           std::abs(expandedSearch.right-expandedClose.left)>1||expandedSearch.top!=expandedClose.top||
           expandedSearch.bottom!=expandedClose.bottom)
            throw std::runtime_error("Close button drifted out of expanded shortcut search");
        type(L"ctrl+shift+o");find(L"Add a folder");expectHidden(L"Scroll shortcuts");
        if(bounds(L"Search shortcuts").top!=search.top)throw std::runtime_error("Filtering did not restore the header");
        invoke(L"Clear shortcut search");find(L"Back 5 seconds");
        drag(L"Scroll shortcuts",0,550);
        expectHidden(L"Back 5 seconds");find(L"Back to top");
        invoke(L"Back to top");find(L"Back 5 seconds");Sleep(450);
        if(width(bounds(L"Search shortcuts"))!=width(search))throw std::runtime_error("Header stayed collapsed");
        // A click in the page margin used to dismiss the old dialog.
        PostMessageW(hwnd,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(20,100));
        PostMessageW(hwnd,WM_LBUTTONUP,0,MAKELPARAM(20,100));
        Sleep(150);expectHidden(L"Turn equalizer on");find(L"Search shortcuts");
        // Deliver the second click after the player has painted its own X.
        PostMessageW(hwnd,WM_KEYDOWN,VK_END,1);Sleep(650);
        hover(right);
        auto closePage=bounds(L"Close shortcuts");
        RECT overlap{};
        if(!IntersectRect(&overlap,&windowClose,&closePage))throw std::runtime_error("Missing close-button overlap");
        POINT hit{(overlap.left+overlap.right)/2,(overlap.top+overlap.bottom)/2};ScreenToClient(hwnd,&hit);
        for(UINT down:{WM_LBUTTONDOWN,WM_LBUTTONDBLCLK}){
            PostMessageW(hwnd,down,MK_LBUTTON,MAKELPARAM(hit.x,hit.y));
            PostMessageW(hwnd,WM_LBUTTONUP,0,MAKELPARAM(hit.x,hit.y));
            find(L"Turn equalizer on");expectHidden(L"Search shortcuts");
        }
        invoke(L"Library");find(L"Expand Up next");Sleep(520);
        if(bounds(L"Keyboard shortcuts").left<bounds(L"Expand Up next").right)
            throw std::runtime_error("Help overlaps Up next");
        invoke(L"Open navigation drawer");invoke(L"Shortcuts");find(L"Search shortcuts");
        puts("Remix margins, shortcut entrance, search, scrolling, hover and double-click dismissal passed.");
#endif
    }else if(compactRemix){
        find(L"Expand player");Sleep(500);
        RECT next{},button{},lyrics{};
        check(find(L"Next song")->get_CurrentBoundingRectangle(&next));
        check(find(L"Open Remix")->get_CurrentBoundingRectangle(&button));
        check(find(L"Lyrics")->get_CurrentBoundingRectangle(&lyrics));
        if(button.left<next.right||button.right>lyrics.left||button.right-button.left<54)
            throw std::runtime_error("Compact Remix button is too small or overlaps playback");
        POINT pt{(button.left+button.right)/2,(button.top+button.bottom)/2};
        ScreenToClient(hwnd,&pt);
        PostMessageW(hwnd,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(pt.x,pt.y));
        PostMessageW(hwnd,WM_LBUTTONUP,0,MAKELPARAM(pt.x,pt.y));
        find(L"Compare");find(L"Save as");find(L"Drag horizontally for speed, vertically for reverb");
        invoke(L"Audio devices");find(L"Remix microphone");invoke(L"Dismiss");
        invoke(L"DJ keys");find(L"Remap Deck A Play / pause");find(L"Remap Deck B Play / pause");
        invoke(L"Remap Deck B Play / pause");
        PostMessageW(hwnd,WM_KEYDOWN,VK_OEM_2,1);
        PostMessageW(hwnd,WM_CHAR,L'?',1);
        Sleep(160);expectHidden(L"Search shortcuts");
        PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);Sleep(140);
        invoke(L"Back to Remix");
        invoke(L"Studio");find(L"Slowed + Reverb");find(L"Speed");find(L"Intensity");
        invoke(L"Next presets");find(L"8D Audio");
        invoke(L"Previous presets");find(L"Slowed + Reverb");
        invoke(L"Slowed + Reverb");slider(L"Intensity",65);slider(L"Bass boost",4);
        invoke(L"FX + speed");invoke(L"Nightcore");find(L"EQ + bass");invoke(L"Full mix");
        scrollBy(232);find(L"Turn equalizer off");invoke(L"Jazz");slider(L"1k Hz",-2);
        invoke(L"Studio");find(L"Speed");find(L"Keep pitch");
        // Do not wait for layout between the two commands. Playback makes
        // the page taller and the old scroll limit hides the saved version.
        auto shared=invokePattern(L"All songs"),versions=invokePattern(L"Versions");
        check(shared->Invoke());check(versions->Invoke());
        find(L"Hall profile");find(L"ReplayGain");invoke(L"Hall profile");
        find(L"Apply full mix");find(L"Use effects and speed");find(L"Default for this song");find(L"Delete");
        invoke(L"Use for all songs");find(L"Live Hall");find(L"Intensity");find(L"Keep pitch");
        puts("Studio edited a hybrid and applied a saved mix to all songs at 150%.");
    }else if(manyVersions){
        find(L"Minimize player");invoke(L"Remix");find(L"Deck A cue");
        expectHidden(L"Warm");invoke(L"Versions");find(L"Warm");find(L"Warm (900)");
        expectHidden(L"Warm (2)");expectHidden(L"Warm (901)");
        scrollBy(1000000);find(L"Warm (2)");expectHidden(L"Warm");
        invoke(L"Versions");invoke(L"Warm");find(L"Duplicate");Sleep(430);
        RECT button{};check(find(L"Duplicate")->get_CurrentBoundingRectangle(&button));
        POINT point{(button.left+button.right)/2,(button.top+button.bottom)/2};ScreenToClient(hwnd,&point);
        for(auto msg:{WM_LBUTTONDOWN,WM_LBUTTONUP}){
            DWORD_PTR result{};
            auto start=now();
            if(!SendMessageTimeoutW(hwnd,msg,msg==WM_LBUTTONDOWN?MK_LBUTTON:0,MAKELPARAM(point.x,point.y),
                    SMTO_BLOCK|SMTO_ABORTIFHUNG,2500,&result))
                throw std::runtime_error("Duplicate blocked the player");
            printf("900 versions, Duplicate mouse %s %.3f ms\n",msg==WM_LBUTTONDOWN?"down":"up",(now()-start)*1000);
        }
        find(L"Version name");invoke(L"Save");find(L"Warm (901)");find(L"Warm");
        invoke(L"Decks");find(L"Deck A cue");expectHidden(L"Warm");
    }else if(remix){
        find(L"Minimize player");Sleep(450);invoke(L"Remix");
        find(L"Deck A cue");find(L"Deck B cue");find(L"Deck B play");expectHidden(L"Equalizer");
        find(L"Beat match");
        invoke(L"Find tracks");find(L"Search DJ library");
        for(wchar_t ch:View(L"song 24"))PostMessageW(hwnd,WM_CHAR,ch,0);
        find(L"Load B · Song 24");expectHidden(L"Load B · Song 01");
        invoke(L"Load B · Song 24");find(L"Deck B play");
        invoke(L"Find tracks");find(L"Search DJ library");
        for(wchar_t ch:View(L"binh"))PostMessageW(hwnd,WM_CHAR,ch,0);
        find(L"Load A · Song 01");find(L"Load B · Song 02");expectHidden(L"Load B · Song 03");
        invoke(L"Load B · Song 02");find(L"Deck B play");
        auto read=[&](const wchar_t* label){
            ComPtr<IUIAutomationRangeValuePattern> p;
            check(find(label)->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&p)));
            double result=0;check(p->get_CurrentValue(&result));return result;
        };
        auto selected=[&](const wchar_t* label){
            BSTR status{};check(find(label)->get_CurrentItemStatus(&status));
            bool yes=status&&View(status)==L"Selected";SysFreeString(status);return yes;
        };
        // Posted key, pointer and focus messages take effect on the UI thread.
        // Check the presented control state before sending the next gesture.
        auto waitFor=[](auto ready,const char* message){
            auto limit=GetTickCount64()+2500;
            while(!ready()){
                if(GetTickCount64()>=limit)throw std::runtime_error(message);
                Sleep(20);
            }
        };
        auto touch=[&](const wchar_t* label,UINT message,float x=0,float y=0){
            RECT r{};check(find(label)->get_CurrentBoundingRectangle(&r));
            POINT p{(r.left+r.right)/2+LONG(x*(r.right-r.left)),(r.top+r.bottom)/2+LONG(y*(r.bottom-r.top))};
            ScreenToClient(hwnd,&p);
            PostMessageW(hwnd,message,message==WM_LBUTTONUP?0:MK_LBUTTON,MAKELPARAM(p.x,p.y));
            Sleep(100);
        };
        // Clockwise quarter turn in search mode. Moving the right deck must
        // not touch the current song's clock or the cover's XY controls.
        invoke(L"Deck B shift");touch(L"Deck B jog search",WM_LBUTTONDOWN,.35f);
        touch(L"Deck B jog wheel",WM_MOUSEMOVE,0,.35f);
        touch(L"Deck B jog wheel",WM_LBUTTONUP,0,.35f);
        if(std::abs(read(L"Deck B seek")-7.5)>.15||read(L"Deck A seek")>.01)
            throw std::runtime_error("Shift + jog did not seek just B");
        invoke(L"Deck B cue");touch(L"Deck B cue",WM_LBUTTONDOWN);find(L"Deck B pause");
        touch(L"Deck B cue",WM_LBUTTONUP);find(L"Deck B play");
        if(std::abs(read(L"Deck B seek")-7.5)>.15)throw std::runtime_error("Cue preview did not return");
        auto pressKey=[&](UINT vk,bool repeat=false){
            PostMessageW(hwnd,WM_KEYDOWN,vk,1);
            if(repeat)PostMessageW(hwnd,WM_KEYDOWN,vk,1u<<30);
            PostMessageW(hwnd,WM_KEYUP,vk,1);Sleep(145);
        };
        auto expectKey=[&](const wchar_t* label,View expected){
            auto until=GetTickCount64()+2500;
            do{
                BSTR status{};check(find(label)->get_CurrentItemStatus(&status));
                bool ok=status&&View(status)==expected;SysFreeString(status);
                if(ok)return;
                Sleep(35);
            }while(GetTickCount64()<until);
            throw std::runtime_error("DJ key mismatch for "+utf8(label));
        };
        // A Vietnamese IME may replace the virtual key while retaining the
        // hardware position. Both edges must reach the same binding.
        PostMessageW(hwnd,WM_KEYDOWN,VK_PROCESSKEY,0x230001);find(L"Deck B pause");
        PostMessageW(hwnd,WM_KILLFOCUS,0,0);find(L"Deck B play");
        PostMessageW(hwnd,WM_KEYUP,VK_PROCESSKEY,0xc0230001);
        if(std::abs(read(L"Deck B seek")-7.5)>.15)throw std::runtime_error("Keyboard cue did not return");
        pressKey('V');pressKey('C');
        if(read(L"Crossfader")!=45)throw std::runtime_error("Keyboard crossfader");
        pressKey('B');if(read(L"Crossfader")!=50)throw std::runtime_error("Crossfader right");
        pressKey('G',true);if(!selected(L"Beat FX power"))throw std::runtime_error("Repeated FX toggle");
        pressKey('G');
        auto playA=L"Remap Deck A Play / pause",playB=L"Remap Deck B Play / pause";
        invoke(L"Audio devices");find(L"DJ cue");invoke(L"Dismiss");
        invoke(L"DJ keys");expectKey(playA,L"Z");expectKey(playB,L"N");
        invoke(playA);pressKey('N');expectKey(playA,L"Waiting for key");
        pressKey(VK_ESCAPE);expectKey(playA,L"Z");expectKey(playB,L"N");
        invoke(playA);pressKey(VK_BACK);expectKey(playA,L"Unbound");
        invoke(L"Defaults");expectKey(playA,L"Z");
        invoke(playA);pressKey('N');pressKey(VK_RETURN);
        expectKey(playA,L"N");expectKey(playB,L"Z");
        invoke(L"Keys on");find(L"Keys off");pressKey(VK_ESCAPE);
        find(L"Deck B play");pressKey('Z');find(L"Deck B play");
        invoke(L"DJ keys");invoke(L"Keys off");find(L"Keys on");
        invoke(L"Back to Remix");find(L"Deck B play");
        pressKey('Z',true);find(L"Deck B pause");find(L"Deck A play");
        pressKey('Z');find(L"Deck B play");
        pressKey('L',true);find(L"Deck B Pad FX 1 · Verb");
        PostMessageW(hwnd,WM_KEYDOWN,VK_PROCESSKEY,0x080001);PostMessageW(hwnd,WM_KEYDOWN,'8',1);
        expectKey(L"Deck B Pad FX 1 · Verb",L"Selected");expectKey(L"Deck B Pad FX 2 · LPF",L"Selected");
        PostMessageW(hwnd,WM_SYSKEYUP,VK_PROCESSKEY,0xe0080001);Sleep(180);
        if(selected(L"Deck B Pad FX 1 · Verb")||!selected(L"Deck B Pad FX 2 · LPF"))
            throw std::runtime_error("Independent keyboard pad release failed");
        PostMessageW(hwnd,WM_KILLFOCUS,0,0);Sleep(180);
        if(selected(L"Deck B Pad FX 2 · LPF"))throw std::runtime_error("Keyboard pad stuck after focus loss");
        PostMessageW(hwnd,WM_KEYUP,'8',1);
        puts("Compact DJ keys, swap, cancel, clear, reset, repeat, cue and pad release passed.");
        invoke(L"Deck B Pad FX");
        for(UINT up:{WM_LBUTTONUP,WM_CAPTURECHANGED}){
            auto pad=L"Deck B Pad FX 1 · Verb";
            touch(pad,WM_LBUTTONDOWN);
            waitFor([&]{return selected(pad);},"Pad FX did not engage");
            touch(pad,up);
            waitFor([&]{return !selected(pad);},"Pad FX stuck after release");
        }
        find(L"Enable local microphone");invoke(L"Deck B shift");invoke(L"Deck B Loop");
        find(L"Deck B Loop 1 · ¼");find(L"Deck B Loop 8 · 32");
        invoke(L"Deck B Jump");find(L"Deck B Jump 1 · -1");find(L"Deck B Jump 8 · +8");
        invoke(L"Deck A shift");invoke(L"Deck A Key ±");find(L"Deck A Key ± 1 · +4");
        invoke(L"Deck A Hot cue");invoke(L"Deck A Hot cue 1 · 1");find(L"Deck A Hot cue 1 · 0:00");
        invoke(L"Deck A shift");invoke(L"Deck A Hot cue 1 · Clear");find(L"Deck A Hot cue 1 · 1");
        slider(L"Deck A High",5);slider(L"Deck B Low",-3);slider(L"Crossfader",48);
        invoke(L"Beat FX power");invoke(L"Select beat effect");invoke(L"Beat FX channel");
        invoke(L"Deck A shift");invoke(L"Release FX");
        if(selected(L"Beat FX power"))throw std::runtime_error("Release did not stop Beat FX");
        invoke(L"Deck B shift");invoke(L"Switch Beat FX mode");
        slider(L"Beat FX depth",73);invoke(L"Beat FX channel");
        if(read(L"Beat FX depth")!=38)throw std::runtime_error("Single FX modified both decks");
        invoke(L"Beat FX channel");invoke(L"Beat FX channel");
        if(read(L"Beat FX depth")!=73)throw std::runtime_error("Single FX forgot deck B");
        invoke(L"Deck A shift");invoke(L"Switch Beat FX mode");invoke(L"Beat FX channel");
        if(read(L"Beat FX depth")!=73)throw std::runtime_error("Multi FX did not link depth");
        slider(L"Scroll",126);
        invoke(L"Voice EQ");invoke(L"Mic echo");invoke(L"Talkover");
        if(!selected(L"Voice EQ")||!selected(L"Mic echo")||!selected(L"Talkover"))
            throw std::runtime_error("Local mic settings did not engage");
        slider(L"Scroll",0);find(L"Enable local microphone");slider(L"Scroll",126);
        invoke(L"Reset decks");invoke(L"Studio");invoke(L"Slowed + Reverb");find(L"Play");
        if(read(L"Speed")!=85||read(L"Reverb")!=25||read(L"62 Hz")!=2||!selected(L"This song"))
            throw std::runtime_error("Studio preset missing");
        slider(L"Speed",86);
        if(selected(L"Slowed + Reverb"))throw std::runtime_error("Edited full mix still selected");
        slider(L"Speed",85);
        if(!selected(L"Slowed + Reverb"))throw std::runtime_error("Restored full mix not recognized");
        // Build a hybrid entirely in the preset strip, without saving versions.
        invoke(L"Lo-fi Café");slider(L"Intensity",70);invoke(L"EQ + bass");invoke(L"Bass Club");
        if(read(L"Speed")!=92||read(L"Reverb")!=12||read(L"Intensity")!=70||read(L"Bass boost")!=5||
           read(L"62 Hz")!=2||!selected(L"Keep pitch")||!selected(L"Bass Club"))
            throw std::runtime_error("Preset EQ import changed the tape mix");
        invoke(L"FX + speed");
        if(!selected(L"Lo-fi Café"))throw std::runtime_error("Hybrid lost its effect selection");
        invoke(L"Nightcore");
        if(read(L"Speed")!=125||read(L"Reverb")!=0||read(L"Bass boost")!=5||read(L"Intensity")!=70||
           selected(L"Keep pitch"))throw std::runtime_error("Preset FX import changed the bass mix");
        invoke(L"Undo");invoke(L"EQ + bass");
        if(!selected(L"Bass Club")||read(L"Speed")!=92)throw std::runtime_error("Undo lost the hybrid");
        invoke(L"Full mix");invoke(L"Slowed + Reverb");
        invoke(L"All songs");slider(L"Speed",90);slider(L"Bass boost",3);invoke(L"Rock");
        if(read(L"62 Hz")!=4)throw std::runtime_error("Default EQ missing");
        // Tapping the 0 dB thumb must not turn Flat into a custom EQ or
        // replace the one-step Undo that should restore Rock.
        invoke(L"Flat");touch(L"1k Hz",WM_LBUTTONDOWN);touch(L"1k Hz",WM_LBUTTONUP);
        if(!selected(L"Flat")||read(L"1k Hz")!=0)throw std::runtime_error("Unmoved band changed Flat");
        invoke(L"Undo");
        if(!selected(L"Rock")||read(L"62 Hz")!=4)throw std::runtime_error("Unmoved band consumed Undo");
        invoke(L"Underwater");scrollBy(246);
        slider(L"Cutoff",read(L"Cutoff"));invoke(L"Studio");find(L"Speed");
        if(!selected(L"Underwater"))throw std::runtime_error("Unmoved cutoff changed the preset");
        invoke(L"Undo");
        if(!selected(L"Rock")||read(L"Speed")!=90)throw std::runtime_error("Unmoved cutoff consumed Undo");
        invoke(L"This song");
        if(read(L"Speed")!=85||read(L"Bass boost")!=0||read(L"62 Hz")!=2)
            throw std::runtime_error("Default edit leaked into the song");
        invoke(L"Live Hall");slider(L"Intensity",38);invoke(L"Undo");
        if(read(L"Intensity")!=100||read(L"Reverb")!=21)throw std::runtime_error("Intensity undo failed");
        invoke(L"Slowed + Reverb");
        invoke(L"Decks");Sleep(450);
        drag(L"Drag horizontally for speed, vertically for reverb",-36,-30);
        invoke(L"Studio");
        if(read(L"Speed")>=85||read(L"Reverb")<=25)throw std::runtime_error("Diagonal drag failed");
        slider(L"Speed",82);slider(L"Reverb",32);
        invoke(L"Decks");Sleep(450);
        RECT cover{};check(find(L"Drag horizontally for speed, vertically for reverb")->get_CurrentBoundingRectangle(&cover));
        POINT pt{(cover.left+cover.right)/2,(cover.top+cover.bottom)/2};ScreenToClient(hwnd,&pt);
        for(bool escape:{true,false}){
            PostMessageW(hwnd,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(pt.x,pt.y));
            PostMessageW(hwnd,WM_MOUSEMOVE,MK_LBUTTON,MAKELPARAM(pt.x+50,pt.y+20));Sleep(160);
            if(read(L"Deck A tempo")<=82)throw std::runtime_error("Drag did not start");
            PostMessageW(hwnd,escape?WM_KEYDOWN:WM_CAPTURECHANGED,escape?VK_ESCAPE:0,0);Sleep(200);
            if(read(L"Deck A tempo")!=82)throw std::runtime_error("Drag cancellation lost speed");
        }
        invoke(L"Studio");
        if(read(L"Speed")!=82||read(L"Reverb")!=32)throw std::runtime_error("Drag cancellation lost draft");
        auto compare=find(L"Compare");check(compare->SetFocus());
        waitFor([&]{
            BOOL focused{};check(compare->get_CurrentHasKeyboardFocus(&focused));return focused;
        },"Compare did not receive focus");
        auto comparing=[&]{
            BSTR status{};check(compare->get_CurrentItemStatus(&status));
            bool on=status&&View(status)==L"Selected";SysFreeString(status);return on;
        };
        PostMessageW(hwnd,WM_KEYDOWN,VK_SPACE,1);
        waitFor(comparing,"Compare did not start");
        PostMessageW(hwnd,WM_KILLFOCUS,0,0);
        waitFor([&]{return !comparing();},"Compare did not stop on focus loss");
        if(read(L"Speed")!=82)throw std::runtime_error("Compare did not restore draft");
        slider(L"1k Hz",-4);slider(L"Bass boost",6);slider(L"Intensity",75);
        scrollBy(246);slider(L"Clarity",36);
        BSTR clarity{};check(find(L"Clarity")->get_CurrentItemStatus(&clarity));
        bool scaled=clarity&&View(clarity)==L"36% → 27%";SysFreeString(clarity);
        if(!scaled||read(L"Clarity")!=36)throw std::runtime_error("Clarity target and output did not follow Intensity");
        invoke(L"Studio");
        auto saveVersion=[&](const wchar_t* name,bool pin){
            invoke(L"Save as");find(L"Version name");
            auto versionEdit=FindWindowExW(hwnd,nullptr,L"RICHEDIT50W",nullptr);
            if(!versionEdit)throw std::runtime_error("Missing version name editor");
            SendMessageW(versionEdit,EM_SETSEL,0,-1);
            SendMessageW(versionEdit,EM_REPLACESEL,TRUE,LPARAM(name));
            Sleep(240);
            if(pin)invoke(L"Use by default for this song");
            invoke(L"Save");
            waitFor([&]{
                BOOL enabled{};check(find(L"Save as")->get_CurrentIsEnabled(&enabled));return enabled;
            },"Saving the mix did not complete");
        };
        saveVersion(L"Sau nửa đêm",true);
        invoke(L"Reset");find(L"Play");
        if(read(L"Speed")!=90||read(L"Reverb")!=0||read(L"62 Hz")!=4||read(L"Bass boost")!=3)
            throw std::runtime_error("Song reset failed to restore shared settings");
        invoke(L"Undo");
        if(read(L"Speed")!=82||read(L"Intensity")!=75||read(L"1k Hz")!=-4||read(L"Bass boost")!=6)
            throw std::runtime_error("Song undo lost studio controls");
        // Tempo and the DJ keys edit the target, without applying Intensity twice.
        invoke(L"Decks");find(L"Deck A tempo");
        if(read(L"Deck A tempo")!=82)throw std::runtime_error("Tempo read back the rendered speed");
        pressKey(VK_OEM_PLUS);
        waitFor([&]{return read(L"Deck A tempo")==83;},"Tempo key lost target at 75 percent");
        slider(L"Deck A tempo",84);
        invoke(L"Studio");
        if(read(L"Speed")!=84||read(L"Intensity")!=75)throw std::runtime_error("Deck changed intensity");
        invoke(L"All songs");invoke(L"Decks");
        if(read(L"Deck A tempo")!=84)throw std::runtime_error("Deck lost its song target during shared audition");
        slider(L"Deck A tempo",95);
        invoke(L"Studio");
        if(read(L"Speed")!=95||!selected(L"This song")||read(L"Intensity")!=75||
           read(L"Reverb")!=32||read(L"1k Hz")!=-4||read(L"Bass boost")!=6)
            throw std::runtime_error("Deck tempo replaced the song mix with shared settings");
        invoke(L"Undo");
        if(read(L"Speed")!=84)throw std::runtime_error("Deck lost previous song draft");
        invoke(L"All songs");
        if(read(L"Speed")!=90)throw std::runtime_error("Deck overwrote the shared tempo");
        saveVersion(L"Shared snapshot",false);
        if(!selected(L"All songs"))throw std::runtime_error("Saving changed the editing scope");
        slider(L"Speed",94);invoke(L"This song");
        if(read(L"Speed")!=84||read(L"Intensity")!=75||read(L"1k Hz")!=-4)
            throw std::runtime_error("Saving defaults discarded the song draft");
        invoke(L"Versions");invoke(L"Shared snapshot");invoke(L"Apply full mix");find(L"Speed");
        if(read(L"Speed")!=90||read(L"62 Hz")!=4||read(L"Bass boost")!=3||!selected(L"This song"))
            throw std::runtime_error("Shared snapshot tracked later edits");
        invoke(L"Undo");
        if(read(L"Speed")!=84||read(L"Intensity")!=75)throw std::runtime_error("Song undo crossed scopes");
        invoke(L"All songs");
        if(read(L"Speed")!=94)throw std::runtime_error("Loading a snapshot changed the shared speed");
        invoke(L"Undo");
        if(read(L"Speed")!=90)throw std::runtime_error("Shared undo crossed scopes");
        invoke(L"This song");invoke(L"Nightcore");slider(L"Intensity",55);
        auto combine=[&](const wchar_t* part){
            invoke(L"Versions");invoke(L"Sau nửa đêm · Default");invoke(part);find(L"Speed");
        };
        combine(L"Use EQ and bass");
        if(read(L"Speed")!=125||read(L"Reverb")||read(L"Intensity")!=55||
           read(L"1k Hz")!=-4||read(L"Bass boost")!=6)
            throw std::runtime_error("Importing the tone replaced song effects or Intensity");
        invoke(L"Undo");
        combine(L"Use effects and speed");
        if(read(L"Speed")!=82||read(L"Reverb")!=32||read(L"Intensity")!=55||
           read(L"1k Hz")||read(L"Bass boost"))
            throw std::runtime_error("Importing effects replaced the tone or Intensity");
        combine(L"Use for all songs");
        if(!selected(L"All songs")||read(L"Intensity")!=75||read(L"Speed")!=82||
           read(L"Reverb")!=32||read(L"1k Hz")!=-4||read(L"Bass boost")!=6)
            throw std::runtime_error("Shared default did not receive the saved mix");
        invoke(L"Undo");
        if(read(L"Speed")!=90||read(L"62 Hz")!=4||read(L"Bass boost")!=3)
            throw std::runtime_error("Could not undo copying a version to all songs");
        invoke(L"This song");
        if(read(L"Speed")!=82||read(L"Intensity")!=55||read(L"1k Hz")||read(L"Bass boost"))
            throw std::runtime_error("Copying to all songs lost the local hybrid");
        invoke(L"Undo");
        if(read(L"Speed")!=125||read(L"Intensity")!=55)
            throw std::runtime_error("Copying to all songs consumed the local Undo");
        combine(L"Apply full mix");
        if(read(L"Intensity")!=75||read(L"1k Hz")!=-4||read(L"Bass boost")!=6)
            throw std::runtime_error("Saved mix changed after hybrid editing");
        invoke(L"Decks");invoke(L"Find tracks");find(L"Search DJ library");
        for(wchar_t ch:View(L"song 17"))PostMessageW(hwnd,WM_CHAR,ch,0);
        invoke(L"Load A · Song 17");find(L"Deck A play");
    }else if(pulse){
        invoke(L"osu");find(L"Search osu! Library");
        Sleep(450);
        RECT back{},search{};
        check(find(L"Back")->get_CurrentBoundingRectangle(&back));
        check(find(L"Search music")->get_CurrentBoundingRectangle(&search));
        if(back.right>search.left||std::abs((back.top+back.bottom)-(search.top+search.bottom))>4)
            throw std::runtime_error("osu! Back must share the search toolbar");
        find(L"Local test map");
        if(!pulseRepair){
            invoke(L"Sort by Title");invoke(L"Artist");find(L"Sort by Artist");
            invoke(L"Group by None");invoke(L"Difficulty");find(L"Group by Difficulty");
            invoke(L"All modes");invoke(L"mania");find(L"No matching beatmaps");
            invoke(L"mania");invoke(L"All modes");find(L"Local test map");
            slider(L"Minimum stars",10);find(L"No matching beatmaps");
            slider(L"Minimum stars",0);find(L"Local test map");
            invoke(L"Search osu! Library");
            for(auto ch:View(L"Hard"))PostMessageW(hwnd,WM_CHAR,ch,0);
            find(L"Clear search",4000);find(L"Hard");expectHidden(L"Easy");
            invoke(L"Clear search");find(L"Easy");
        }
        invoke(L"Local test map");find(L"Easy");find(L"Hard");
        find(L"Search osu! Library");expectHidden(L"Close Pulse chooser");expectHidden(L"Search storyboards");
        if(!pulseRepair){
            // A short pull from another section navigates to osu! and
            // prepares the chart, but releasing early must not enter it.
            invoke(L"Library");expectHidden(L"Search osu! Library");
            drag(L"Show osu! difficulties",0,262,true);
            find(L"Search osu! Library");expectHidden(L"Return to player");
            drag(L"Show osu! difficulties",0,744);
            find(L"Return to player",9000);
            PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);find(L"Search osu! Library");
        }
        invoke(L"Hard");find(L"Return to player");expectHidden(L"Score");expectHidden(L"Search Store");
        PostMessageW(hwnd,WM_KEYDOWN,VK_SPACE,1);Sleep(150);
        PostMessageW(hwnd,WM_KEYDOWN,VK_RIGHT,1);Sleep(100);
        PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);find(L"Search osu! Library");
        // The osu! page uses the compact transport even on wide screens.
        find(L"Easy");find(L"Hard");
        invoke(L"Easy");find(L"Return to player");
        PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);find(L"Search osu! Library");
        expectHidden(L"Close Pulse chooser");find(L"Search osu! Library");
        if(!pulseRepair){
            invoke(L"Hard");find(L"Return to player");
            PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);find(L"Search osu! Library");
            invoke(L"All modes");invoke(L"osu!");
            invoke(L"Search osu! Library");
            for(auto ch:View(L"unsavedkeyword"))PostMessageW(hwnd,WM_CHAR,ch,0);
            find(L"No matching beatmaps",4000);
        }
        puts("Local scan, grouping, inline difficulty column, viewer and return passed");
    }else if(recovery){
        auto until=[&](auto test,const char* error,int timeout=6000){
            auto limit=GetTickCount64()+timeout;
            while(!test()){
                if(GetTickCount64()>limit)throw std::runtime_error(error);
                Sleep(30);
            }
        };
        invoke(L"Play");
        until([&]{return origin->dropRequests>=5;},"Player never reopened the interrupted stream");
        auto seek=find(L"Seek");
        ComPtr<IUIAutomationRangeValuePattern> timeline;
        check(seek->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&timeline)));
        double at=0;
        until([&]{check(timeline->get_CurrentValue(&at));return at>12.52;},"Retry lost the playback position",3500);
        printf("Recovered after four 503 responses at %.2f seconds\n",at);
        origin->interruptMid=true;
        double high=at;
        until([&]{
            check(timeline->get_CurrentValue(&at));
            if(at+1.<high)throw std::runtime_error("Decoder restarted the song after an interrupted range");
            high=std::max(at,high);
            return origin->midRequests>=5;
        },"Player never recovered after a mid-song failure",18000);
        auto resumed=at;
        until([&]{check(timeline->get_CurrentValue(&at));return at>=resumed+.45;},
              "Playback clock stuck after reconnect",3500);
        printf("Mid-song interruption recovered at %.2f seconds and continued to %.2f seconds\n",resumed,at);
        invoke(L"Next song");find(L"Healthy");find(L"Pause");
        invoke(L"Next song");
        until([&]{return origin->cooldownRequests==1;},"Missing first rate limit");
        invoke(L"Pause");Sleep(1250);find(L"Play");
        if(origin->cooldownRequests!=1)throw std::runtime_error("Retry overrode Pause");
        invoke(L"Play");
        until([&]{return origin->cooldownRequests==2;},"Missing second rate limit");
        invoke(L"Next song");Sleep(1250);find(L"Manual");find(L"Pause");
        if(origin->cooldownRequests!=2)throw std::runtime_error("Stale retry overrode Next");
        invoke(L"Cooldown · Test");
        until([&]{return origin->cooldownRequests==3;},"Missing final rate limit");
        auto limited=GetTickCount64();
        // Run the retry with the rendering path suspended.
        SendMessageW(hwnd,WM_SYSCOMMAND,SC_MINIMIZE,0);
        if(!IsIconic(hwnd))throw std::runtime_error("Could not minimize test window");
        until([&]{return origin->cooldownRequests>=4;},"Retry did not run while minimized");
        if(GetTickCount64()-limited<650)throw std::runtime_error("Did not respect Retry-After");
        Sleep(850);
        puts("Skipped a missing track, honored Pause and Next, and resumed while minimized");
    }else if(likedRadio){
        find(L"Blinding Lights · The Weeknd");invoke(L"Play all");
        invoke(L"Expand Up next");find(L"Queue, Blinding Lights · The Weeknd");
        find(L"Queue, Nhạc cục bộ 01 · Test");
        invoke(L"Blinding Lights · The Weeknd");
        auto id=stableId(L"ytm:J7p4bzqLvCw");
        Store reader;reader.open(profile);
        Library state;
        auto limit=GetTickCount64()+20000;
        do{
            Sleep(125);state=reader.read();
            if(state.queue.size()>5&&state.queue.front()==id)break;
        }while(GetTickCount64()<limit);
        if(state.queue.size()<=5||state.queue.front()!=id||
           std::unordered_set<Id>(state.queue.begin(),state.queue.end()).size()!=state.queue.size())
            throw std::runtime_error("Liked did not start a fresh song radio");
        Str first;
        for(auto key:state.queue){
            auto t=std::ranges::find(state.tracks,key,&Track::id);
            if(t==state.tracks.end()||!t->music())throw std::runtime_error("Local favourites leaked into song radio");
            if(key==state.queue[1])first=L"Queue, "+t->title+L" · "+t->artist;
        }
        find(L"Collapse Up next");expectHidden(L"Seek");
        expectHidden(L"Queue, Nhạc cục bộ 01 · Test");
        invoke(first.c_str());find(L"Collapse Up next");expectHidden(L"Seek");
        printf("Liked single pick received %zu distinct station entries instead of local list order\n",state.queue.size()-1);
    }else if(duet){
        auto song=test::lyricRecording().title+L" · Song";
        auto status=[&](const wchar_t* label,View wanted){
            auto el=find(label);
            BSTR value{};check(el->get_CurrentItemStatus(&value));
            Str actual=value?value:L"";SysFreeString(value);
            if(actual!=wanted)throw std::runtime_error("Wrong selection, expected "+utf8(wanted)+", got "+utf8(actual));
        };
        for(auto artist:{L"Changg",L"marzuz"}){
            find(song.c_str());Sleep(650);
            RECT r{};check(find(song.c_str())->get_CurrentBoundingRectangle(&r));
            POINT p{(r.left+r.right)/2,(r.top+r.bottom)/2};ScreenToClient(hwnd,&p);
            PostMessageW(hwnd,WM_RBUTTONUP,0,MAKELPARAM(p.x,p.y));
            invoke(L"View artist");find(L"marzuz");find(L"Changg");invoke(artist);
            find(L"Shuffle");status(L"Copy link",artist);
            printf("Selected the artist page for %s through the duet picker.\n",utf8(artist).c_str());
            invoke(L"Back");
        }
        find(song.c_str());
        drag(song.c_str(),-184,2);status(L"Search filter, Songs",L"Selected");
        drag(L"Search filter, Songs",190,2);status(L"Search filter, All",L"Selected");
        drag(L"Search in YouTube Music",-190,2);status(L"Search in Library",L"Selected");
        drag(L"Search in Library",190,2);status(L"Search in YouTube Music",L"Selected");
        find(song.c_str());
        puts("Search filter and source swipe passed without starting playback.");
    }else if(gestures){
        auto bounds=[&](const wchar_t* label){
            RECT r{};check(find(label)->get_CurrentBoundingRectangle(&r));
            return r;
        };
        auto point=[&](const wchar_t* label){
            auto r=bounds(label);
            POINT p{(r.left+r.right)/2,(r.top+r.bottom)/2};ScreenToClient(hwnd,&p);
            return p;
        };
        auto mouse=[&](UINT msg,POINT p){
            if(!PostMessageW(hwnd,msg,msg==WM_LBUTTONDOWN?MK_LBUTTON:0,MAKELPARAM(p.x,p.y)))
                throw std::runtime_error("Could not post pointer event");
        };
        auto click=[&](const wchar_t* label){
            auto p=point(label);mouse(WM_MOUSEMOVE,p);
            mouse(WM_LBUTTONDOWN,p);mouse(WM_LBUTTONUP,p);Sleep(430);
        };
        auto position=[&]{
            auto element=find(L"Scroll");ComPtr<IUIAutomationRangeValuePattern> slider;
            check(element->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&slider)));
            double y=-1;check(slider->get_CurrentValue(&y));return y;
        };
        auto escape=[&]{PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);Sleep(510);};
        auto keyTo=[&](int key,const wchar_t* label){
            PostMessageW(hwnd,WM_KEYDOWN,key,1);
            auto element=find(label);
            for(int i=0;i<20;++i){
                BOOL focused=FALSE;
                check(element->get_CurrentHasKeyboardFocus(&focused));
                if(focused)return;
                Sleep(25);
            }
            throw std::runtime_error("Keyboard focus escaped the lifted preview at "+utf8(label));
        };
        auto tabTo=[&](const wchar_t* label){keyTo(VK_TAB,label);};
        find(L"Song 02 · Bình");Sleep(650);
        auto holdOpen=[&](const wchar_t* label,const wchar_t* expected){
            auto p=point(label);
            mouse(WM_LBUTTONDOWN,p);find(expected);
            mouse(WM_LBUTTONUP,p);Sleep(560);
            find(expected);find(L"Close preview");expectHidden(L"Library");
        };
        // A title change alone also passes on an instantaneous page swap.
        // Follow the original lifted control throughout the actual turn.
        auto checkPreviewTurn=[&](const wchar_t* source,const wchar_t* button,const wchar_t* target){
            auto sheet=find(source);
            auto p=point(button);
            RECT prior{};check(sheet->get_CurrentBoundingRectangle(&prior));
            mouse(WM_MOUSEMOVE,p);mouse(WM_LBUTTONDOWN,p);mouse(WM_LBUTTONUP,p);
            auto until=GetTickCount64()+480;
            int steps=0;
            do{
                Sleep(9);
                RECT r{};check(sheet->get_CurrentBoundingRectangle(&r));
                if(!EqualRect(&prior,&r)){prior=r;++steps;}
            }while(GetTickCount64()<until);
            auto end=bounds(target);
            BOOL animations=TRUE;SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION,0,&animations,0);
            if(animations&&steps<3)throw std::runtime_error("Preview jumped at "+utf8(button));
            printf("%s to %s: %d changes in preview bounds.\n",utf8(source).c_str(),utf8(target).c_str(),steps);
            return end;
        };
        if(folderExit){
            auto path=(exeDir()/L"test-signals").wstring();
            click(L"Folders");Sleep(480);
            const auto anchor=bounds(path.c_str());
            for(bool closingButton:{false,true}){
                auto pt=point(path.c_str());
                mouse(WM_MOUSEMOVE,pt);
                mouse(WM_RBUTTONUP,pt);
                find(L"Preview, test-signals");find(L"Close preview");Sleep(830);
                POINT grid{400,360};ClientToScreen(hwnd,&grid);
                auto wheel=[&](int delta){
                    PostMessageW(hwnd,WM_MOUSEWHEEL,MAKEWPARAM(0,delta),MAKELPARAM(grid.x,grid.y));
                };
                auto before=bounds(L"Song 02");
                wheel(-120);Sleep(120);
                if(bounds(L"Song 02").top>=before.top)
                    throw std::runtime_error("Folder preview did not scroll");
                if(closingButton)check(invokePattern(L"Close preview")->Invoke());
                else PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);
                Sleep(32);wheel(-12);Sleep(800);
                expectHidden(L"Close preview");
                auto restored=bounds(path.c_str());
                if(!EqualRect(&anchor,&restored))throw std::runtime_error("Folder moved during dismissal");
            }
            puts("Scrolled folder returned to its original bounds after Escape and Close.");
        }else if(previewLive){
            auto matching=[&](View prefix,View alternative={}){
                ComPtr<IUIAutomationCondition> any;check(uia->CreateTrueCondition(&any));
                auto until=GetTickCount64()+18000;
                Str last;
                do{
                    Sleep(125);
                    ComPtr<IUIAutomationElementArray> all;
                    check(root->FindAll(TreeScope_Children,any.Get(),&all));
                    int count=0;check(all->get_Length(&count));last.clear();
                    for(int i=0;i<count;++i){
                        ComPtr<IUIAutomationElement> item;
                        if(FAILED(all->GetElement(i,&item))||!item)continue;
                        BSTR name{};if(FAILED(item->get_CurrentName(&name)))continue;
                        Str title=name?name:L"";SysFreeString(name);
                        if(title.starts_with(prefix)||(!alternative.empty()&&title.starts_with(alternative)))return title;
                        last+=L"["+title+L"]";
                    }
                }while(GetTickCount64()<until);
                throw std::runtime_error("Missing live preview entry "+utf8(prefix)+" in "+utf8(last));
            };
            click(L"Open navigation drawer");find(L"Close drawer");
            auto chart=point(L"Charts");
            mouse(WM_LBUTTONDOWN,chart);find(L"Preview, Charts");mouse(WM_LBUTTONUP,chart);
            escape();find(L"Close drawer");
            holdOpen(L"New releases",L"Preview, New releases");
            // New releases can start with a video shelf instead of albums.
            // Both must lead to a playable item and a real artist result.
            auto firstRow=matching(L"Browse, ",L"Preview track, ");
            bool collection=firstRow.starts_with(L"Browse, ");
            if(collection){
                invoke(firstRow.c_str());find(L"Back in preview");
            }
            auto song=matching(L"Preview track, ");
            printf("Loaded release %s.\n",utf8(song).c_str());
            auto detail=matching(L"Preview song, ");
            // Video shelves can omit duration. Check the same player before
            // and after exploring the artist, then require a live seek range
            // and an advancing decoder clock once playback starts.
            auto player=L"Preview, "+detail.substr(View(L"Preview song, ").size());
            invoke(detail.c_str());find(player.c_str());find(L"Play");
            invoke(L"Preview artist");find(L"Back in preview");
            auto artistRow=matching(L"Preview track, ",L"Browse, ");
            printf("Loaded artist result %s.\n",utf8(artistRow).c_str());
            escape();find(player.c_str());find(L"Play");
            invoke(L"Play");find(L"Pause");
            auto seek=find(L"Seek in preview");
            ComPtr<IUIAutomationRangeValuePattern> timeline;
            check(seek->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&timeline)));
            double first=0,second=0;check(timeline->get_CurrentValue(&first));
            auto limit=GetTickCount64()+23000;
            do{Sleep(185);check(timeline->get_CurrentValue(&second));}while(second<=first+.3&&GetTickCount64()<limit);
            if(second<=first+.3)throw std::runtime_error("Live preview did not advance its playback clock");
            printf("Live preview audio clock advanced %.2f -> %.2f.\n",first,second);
            invoke(L"Pause");find(L"Play");escape();find(song.c_str());
            if(collection)escape();
            find(L"Preview, New releases");
            escape();find(L"Close drawer");escape();find(L"Library");
        }else if(previewLayers){
            // The direct player link and View artist in a child menu used
            // to take different rendering paths for the same two credits.
            auto checkCredits=[&]{
                auto first=bounds(L"An"),last=bounds(L"Bình");
                auto gap=last.top-first.bottom;
                if(first.left!=last.left||first.right!=last.right||
                   first.bottom-first.top<55||last.bottom-last.top<55||gap<1||gap>3)
                    throw std::runtime_error("Artist choices should share a two-DIP seam");
            };
            click(L"An; Bình");checkCredits();
            keyTo(VK_END,L"Bình");keyTo(VK_UP,L"An");keyTo(VK_DOWN,L"Bình");
            escape();find(L"Library");
            holdOpen(L"Song 01 · An; Bình",L"Preview, Song 01");
            click(L"Add to playlist");find(L"New playlist");expectHidden(L"Play next");
            PostMessageW(hwnd,WM_KEYDOWN,VK_BACK,1);find(L"Preview, Song 01");Sleep(470);
            click(L"Add to playlist");find(L"New playlist");click(L"Dismiss");find(L"Preview, Song 01");
            click(L"More options");click(L"Add to playlist");find(L"New playlist");
            PostMessageW(hwnd,WM_APPCOMMAND,WPARAM(hwnd),MAKELPARAM(0,APPCOMMAND_BROWSER_BACKWARD));
            find(L"View artist");Sleep(470);escape();find(L"Preview, Song 01");
            click(L"More options");click(L"View artist");checkCredits();
            escape();find(L"View artist");escape();find(L"Preview, Song 01");
            click(L"Preview artist");find(L"Browse, An");find(L"Browse, Bình");
            auto leftCredit=bounds(L"Browse, An"),rightCredit=bounds(L"Browse, Bình");
            if(leftCredit.top!=rightCredit.top||leftCredit.bottom!=rightCredit.bottom||
               rightCredit.left-leftCredit.right<1||rightCredit.left-leftCredit.right>3)
                throw std::runtime_error("Duet portraits must form one horizontal group");
            click(L"Browse, Bình");find(L"Preview track, Song 02 · Diagnostics");
            escape();find(L"Browse, An");escape();find(L"Preview, Song 01");escape();
            puts("Artist picker returned to the original player.");
            // Exercise a credit outside the first six menu rows, and
            // check that the three-row grid keeps its last caption visible.
            holdOpen(L"Song 03 · Vy; Vân; Vinh; Vũ; Xuân; Yên; Yến",L"Preview, Song 03");
            click(L"More options");click(L"View artist");find(L"Vy");expectHidden(L"Yến");
            keyTo(VK_END,L"Yến");expectHidden(L"Vy");
            keyTo(VK_PRIOR,L"Vy");keyTo(VK_NEXT,L"Yến");keyTo(VK_HOME,L"Vy");
            escape();escape();click(L"Preview artist");
            auto first=bounds(L"Browse, Vy"),last=bounds(L"Browse, Yến");
            auto third=bounds(L"Browse, Vinh"),fourth=bounds(L"Browse, Vũ");
            if(first.left!=fourth.left||third.right!=last.right||
               std::abs((first.bottom-first.top)-(last.bottom-last.top))>1||
               fourth.top-first.bottom<1||fourth.top-first.bottom>3||
               last.top-fourth.bottom<1||last.top-fourth.bottom>3)
                throw std::runtime_error("A seven-artist preview must show three complete rows");
            keyTo(VK_END,L"Browse, Yến");keyTo(VK_UP,L"Browse, Xuân");
            PostMessageW(hwnd,WM_KEYDOWN,VK_RETURN,1);find(L"Preview, Xuân");
            escape();keyTo(VK_UP,L"Browse, Vinh");
            escape();escape();find(L"Library");
            puts("Seven credits, menu paging, balanced rows and keyboard return passed.");
            click(L"Open navigation drawer");find(L"Close drawer");
            holdOpen(L"Listening stats",L"Preview, Most played");
            click(L"More, Song 02");find(L"Track details");
            escape();find(L"Preview, Most played");
            click(L"Play next, Song 02");find(L"Preview, Most played");
            escape();find(L"Close drawer");
            holdOpen(L"Audio bookmarks",L"Preview, Audio bookmarks");
            find(L"Preview bookmark, Song 02  ·  0:17");escape();find(L"Close drawer");
            holdOpen(L"Music tuner",L"Preview, Music tuner");
            click(L"Browse, Test");find(L"Preview, Test");escape();escape();find(L"Close drawer");
            holdOpen(L"Play queue",L"Preview, Play queue");
            click(L"Open queue");expectHidden(L"Close drawer");find(L"Song 02 · Bình");
            click(L"Library");find(L"Albums");
            puts("Drawer previews, child menu return and navigation passed.");
            click(L"Control center");find(L"Close control center");
            holdOpen(L"Next song",L"Preview, Up next");
            find(L"Preview track, Song 02 · Bình");escape();find(L"Close control center");
            holdOpen(L"Play",L"Preview, Song 01");click(L"More options");find(L"Track details");
            escape();find(L"Preview, Song 01");click(L"Play");find(L"Pause");click(L"Pause");
            escape();find(L"Close control center");escape();find(L"Library");
            click(L"Lyrics");find(L"Hide cover lyrics");Sleep(420);
            holdOpen(L"Play on cover",L"Preview, Song 01");
            find(L"Preview lyric, Second marker");click(L"Preview lyric, Second marker");find(L"Pause");
            click(L"Pause");escape();find(L"Play on cover");
            holdOpen(L"Hide cover lyrics",L"Preview, Song 01");find(L"Follow");escape();find(L"Hide cover lyrics");
            escape();find(L"Library");find(L"Play");
            puts("Control center, transport and on-cover lyric holds passed.");
            click(L"Playlists");click(L"List 01");find(L"Song 04 · Test");
            holdOpen(L"Playlists",L"Preview, Playlists");
            click(L"Browse, List 02");click(L"More, Song 04");find(L"Remove from playlist");
            click(L"Remove from playlist");find(L"Song 04 · Test");
            holdOpen(L"Playlists",L"Preview, Playlists");
            click(L"Browse, List 02");find(L"Preview track, Song 04 · Test");
            if(point(L"Preview track, Song 02 · Bình").y>=point(L"Preview track, Song 04 · Test").y)
                throw std::runtime_error("Removed the wrong duplicate or edited the underlying playlist");
            escape();escape();
            puts("Only the addressed occurrence was removed from the previewed playlist.");
            invoke(L"Search music");find(L"Dismiss search");
            for(auto ch:View(L"Song 07"))PostMessageW(hwnd,WM_CHAR,ch,0);
            find(L"Song 07");Sleep(450);
            holdOpen(L"Song 07",L"Preview, Song 07");
            click(L"More options");find(L"Track details");escape();
            find(L"Preview, Song 07");escape();find(L"Dismiss search");find(L"Clear search");
            PostMessageW(hwnd,WM_KEYDOWN,VK_DOWN,1);
            PostMessageW(hwnd,NativeEdit::command,VK_F10,MAKELPARAM(FALSE,TRUE));
            find(L"Preview, Song 07");find(L"Close preview");Sleep(450);
            click(L"Preview album");find(L"Preview, Diagnostics");escape();
            find(L"Preview, Song 07");
            mouse(WM_LBUTTONDOWN,{12,18});mouse(WM_LBUTTONUP,{12,18});
            find(L"Dismiss search");find(L"Song 07");find(L"Clear search");expectHidden(L"Close preview");
            escape();find(L"Song 04 · Test");
            puts("Search hold, keyboard preview, child menu, outside dismissal and query restoration passed.");
            click(L"Expand Up next");find(L"Collapse Up next");Sleep(400);
            auto queued=L"Queue, Song 04 · Test";
            auto box=bounds(queued);
            POINT cover{box.left+29,(box.top+box.bottom)/2};ScreenToClient(hwnd,&cover);
            mouse(WM_LBUTTONDOWN,cover);find(L"Preview, Song 04");mouse(WM_LBUTTONUP,cover);
            find(L"Start playback at");find(L"Remove from queue");escape();
            find(L"Collapse Up next");find(L"Play");
            auto title=point(queued),next=point(L"Queue, Song 05 · Test");
            mouse(WM_LBUTTONDOWN,title);Sleep(650);expectHidden(L"Close preview");
            mouse(WM_MOUSEMOVE,next);mouse(WM_LBUTTONUP,next);Sleep(560);
            if(point(queued).y<=point(L"Queue, Song 05 · Test").y)
                throw std::runtime_error("Up next artwork preview intercepted title reordering");
            box=bounds(queued);
            cover={box.left+29,(box.top+box.bottom)/2};ScreenToClient(hwnd,&cover);
            auto previous=point(L"Queue, Song 05 · Test");previous.x=cover.x;
            mouse(WM_LBUTTONDOWN,cover);find(L"Preview, Song 04");
            mouse(WM_MOUSEMOVE,previous);mouse(WM_LBUTTONUP,previous);Sleep(560);
            expectHidden(L"Close preview");
            if(point(queued).y>=point(L"Queue, Song 05 · Test").y)
                throw std::runtime_error("Holding on the artwork prevented a reorder");
            puts("Up next cover preview and hold-drag reordering passed.");
            click(L"Collapse Up next");find(L"Expand Up next");
            holdOpen(L"Playlists",L"Preview, Playlists");
            click(L"Browse, List 04");click(L"Play all next");click(L"Add all to queue");
            find(L"Preview, List 04");click(L"Preview song, Song 02");
            click(L"Preview bookmarks");expectHidden(L"Save position");escape();
            click(L"Preview queue");find(L"Preview, Up next");find(L"Play");
            auto expectOrder=[&](bool tail){
                ComPtr<IUIAutomationCondition> any;check(uia->CreateTrueCondition(&any));
                ComPtr<IUIAutomationElementArray> nodes;check(root->FindAll(TreeScope_Children,any.Get(),&nodes));
                int count=0;check(nodes->get_Length(&count));
                Str order;
                constexpr View prefix=L"Preview track, Song ";
                for(int i=0;i<count;++i){
                    ComPtr<IUIAutomationElement> item;check(nodes->GetElement(i,&item));
                    BSTR name{};check(item->get_CurrentName(&name));
                    Str label=name?name:L"";SysFreeString(name);
                    if(label.starts_with(prefix))order+=label.substr(prefix.size(),2);
                }
                if(tail?!order.ends_with(L"343536"):!order.starts_with(L"0106040602"))
                    throw std::runtime_error("Wrong collection order in preview queue: "+utf8(order));
            };
            expectOrder(false);
            PostMessageW(hwnd,WM_KEYDOWN,VK_END,1);find(L"Preview track, Song 36 · Test");
            expectOrder(true);
            click(L"Close preview");find(L"Song 01");find(L"Play");
            puts("Collection queue edits preserved duplicates, the playing occurrence and pause state.");
            // Lift the first upcoming occurrence, then put an entire album
            // before it. The original song should stay under the preview,
            // even though it has moved beyond the old scroll limit.
            holdOpen(L"Playlists",L"Preview, Playlists");
            click(L"Browse, List 04");click(L"Play all");click(L"Close preview");find(L"Pause");
            click(L"Pause");find(L"Play");
            click(L"Expand Up next");find(L"Collapse Up next");Sleep(410);
            box=bounds(queued);
            cover={box.left+29,(box.top+box.bottom)/2};ScreenToClient(hwnd,&cover);
            mouse(WM_LBUTTONDOWN,cover);find(L"Preview, Song 04");mouse(WM_LBUTTONUP,cover);
            click(L"Preview album");find(L"Preview, Diagnostics");
            click(L"Play all next");find(L"Preview, Diagnostics");escape();
            find(L"Preview, Song 04");find(L"Remove from queue");find(L"Play next");expectHidden(L"Move to end");escape();
            find(queued);find(L"Queue, Song 36 · Test");find(L"Play");
            puts("Inserting a whole album kept the original Up next preview open.");
        }else if(preview){
            auto status=[&](const wchar_t* label,View expected){
                auto element=find(label);
                for(int i=0;i<35;++i){
                    BSTR text{};check(element->get_CurrentItemStatus(&text));
                    auto value=Str(text?text:L"");SysFreeString(text);
                    if(value==expected)return;
                    Sleep(35);
                }
                throw std::runtime_error("Incorrect preview status for "+utf8(label));
            };
            auto row=L"Preview track, Song 02 · Bình";
            auto fourth=L"Preview track, Song 04 · Test";
            holdOpen(L"Artists",L"Preview, Artists");find(L"Browse, An");find(L"Browse, Bình");
            // A burst can be delivered between paints on a busy machine.
            for(auto key:{VK_HOME,VK_RIGHT,VK_RETURN})PostMessageW(hwnd,WM_KEYDOWN,key,1);
            find(L"Preview track, Song 02 · Diagnostics");escape();find(L"Preview, Artists");escape();
            holdOpen(L"Albums",L"Preview, Albums");holdOpen(L"Browse, Diagnostics",L"Preview, Diagnostics");
            find(fourth);escape();escape();
            holdOpen(L"Playlists",L"Preview, Playlists");
            holdOpen(L"Browse, List 01",L"Preview, List 01");
            status(row,L"Play");find(L"Open playlist");find(L"Play all");find(L"Shuffle");
            // Check the interactive geometry as exposed to assistive tech at
            // both 100% and 150%. A visible seam must not steal a tap.
            auto songRow=bounds(row);
            int rowDpi=compactGestures?144:96;
            int minTarget=MulDiv(36,rowDpi,96)-1,maxSeam=MulDiv(4,rowDpi,96)+1;
            RECT previousButton{};
            for(auto label:{L"Preview song, Song 02",L"Play next, Song 02",L"More, Song 02"}){
                auto target=bounds(label);
                auto seam=target.left-previousButton.right;
                if(target.right-target.left<minTarget||target.bottom-target.top<minTarget||
                   target.top<songRow.top||target.bottom>songRow.bottom||target.right>songRow.right||
                   target.left<(songRow.left+songRow.right)/2||
                   std::abs(target.top+target.bottom-songRow.top-songRow.bottom)>2||
                   (previousButton.bottom&&(seam<1||seam>maxSeam)))
                    throw std::runtime_error("Playlist action group is clipped or misaligned at "+utf8(label));
                previousButton=target;
            }
            auto nextRow=bounds(L"Preview track, Song 03 · Test");
            if(nextRow.top<=songRow.bottom||nextRow.top-songRow.bottom>maxSeam||
               nextRow.left!=songRow.left||nextRow.right!=songRow.right)
                throw std::runtime_error("Consecutive songs should share one aligned playlist group");
            auto lost=point(fourth);
            mouse(WM_LBUTTONDOWN,lost);
            PostMessageW(hwnd,WM_CAPTURECHANGED,0,0);Sleep(610);
            mouse(WM_LBUTTONUP,lost);find(L"Preview, List 01");status(fourth,L"Play");
            auto slide=lost;slide.x+=55;
            mouse(WM_LBUTTONDOWN,lost);mouse(WM_MOUSEMOVE,slide);Sleep(610);
            mouse(WM_LBUTTONUP,slide);find(L"Preview, List 01");status(fourth,L"Play");
            mouse(WM_LBUTTONDOWN,lost);find(L"Preview, Song 04");
            escape();mouse(WM_LBUTTONUP,lost);find(L"Preview, List 01");status(fourth,L"Play");
            holdOpen(fourth,L"Preview, Song 04");find(L"Back in preview");find(L"Start playback at");
            click(L"Preview album");find(L"Preview, Diagnostics");escape();find(L"Preview, Song 04");
            auto beforeTurn=checkPreviewTurn(L"Preview, Song 04",L"Back in preview",L"Preview, List 01");
            auto sourceRow=bounds(row);
            checkPreviewTurn(L"Preview, List 01",L"Preview song, Song 02",L"Preview, Song 02");
            auto returned=checkPreviewTurn(L"Preview, Song 02",L"Back in preview",L"Preview, List 01");
            auto restoredRow=bounds(row);
            if(!EqualRect(&beforeTurn,&returned)||!EqualRect(&sourceRow,&restoredRow))
                throw std::runtime_error("Returning to a playlist moved the header or the source song");
            click(L"Preview song, Song 02");find(L"Preview, Song 02");
            click(L"Play");find(L"Pause");escape();status(row,L"Pause");
            click(row);status(row,L"Play");
            click(L"Play next, Song 04");status(row,L"Play");
            click(row);status(row,L"Pause");find(L"Close preview");
            click(row);status(row,L"Play");
            // Resuming a paused row must not reconstruct its source playlist
            // and silently discard the newly inserted next occurrence.
            click(L"Preview song, Song 02");
            auto playerBounds=bounds(L"Preview, Song 02");
            checkPreviewTurn(L"Preview, Song 02",L"Preview queue",L"Preview, Up next");
            if(point(fourth).y>=point(L"Preview track, Song 03 · Test").y)
                throw std::runtime_error("Resuming a playlist preview discarded Play next");
            auto afterQueue=checkPreviewTurn(L"Preview, Up next",L"Back in preview",L"Preview, Song 02");
            if(!EqualRect(&playerBounds,&afterQueue))throw std::runtime_error("Queue changed the song preview position");
            escape();find(L"Preview, List 01");
            click(L"More, Song 04");find(L"Track details");escape();find(row);
            auto wheelPoint=point(fourth);ClientToScreen(hwnd,&wheelPoint);
            PostMessageW(hwnd,WM_MOUSEWHEEL,MAKEWPARAM(0,-2*WHEEL_DELTA),MAKELPARAM(wheelPoint.x,wheelPoint.y));
            Sleep(850);expectHidden(row);find(L"Preview, List 01");
            drag(L"Preview track, Song 06 · Test",0,-148);
            expectHidden(fourth);find(L"Preview, List 01");
            PostMessageW(hwnd,WM_KEYDOWN,VK_END,1);Sleep(250);
            auto lastSong=bounds(L"Preview track, Song 36 · Test");
            click(L"Preview song, Song 36");find(L"Preview, Song 36");
            PostMessageW(hwnd,WM_KEYDOWN,VK_BROWSER_BACK,1);Sleep(490);
            auto lastSongAgain=bounds(L"Preview track, Song 36 · Test");
            if(!EqualRect(&lastSong,&lastSongAgain))throw std::runtime_error("Back lost the scrolled playlist position");
            expectHidden(row);find(L"Preview, List 01");
            PostMessageW(hwnd,WM_KEYDOWN,VK_HOME,1);Sleep(250);find(row);
            click(L"Back in preview");find(L"Preview, Playlists");find(L"Browse, List 02");
            click(L"Browse, List 03");find(L"Preview, List 03");expectHidden(L"Play all");escape();
            click(L"Browse, List 02");find(fourth);
            // Choose the second occurrence. Only it should offer Pause.
            for(auto key:{VK_HOME,VK_DOWN,VK_DOWN,VK_RETURN})PostMessageW(hwnd,WM_KEYDOWN,key,1);
            VARIANT label{};label.vt=VT_BSTR;label.bstrVal=SysAllocString(fourth);
            ComPtr<IUIAutomationCondition> match;check(uia->CreatePropertyCondition(UIA_NamePropertyId,label,&match));
            VariantClear(&label);
            // A small viewport may still be moving from the prior sheet.
            // Query both occurrences after the queued key events are drawn.
            bool secondPlaying=false;
            for(int i=0;i<50&&!secondPlaying;++i){
                ComPtr<IUIAutomationElementArray> copies;check(root->FindAll(TreeScope_Children,match.Get(),&copies));
                int count{};check(copies->get_Length(&count));
                if(count>2)throw std::runtime_error("Extra duplicate in the preview playlist");
                if(count==2){
                    ComPtr<IUIAutomationElement> secondCopy;check(copies->GetElement(1,&secondCopy));
                    BSTR state{};check(secondCopy->get_CurrentItemStatus(&state));
                    secondPlaying=state&&View(state)==L"Pause";SysFreeString(state);
                }
                if(!secondPlaying)Sleep(40);
            }
            if(!secondPlaying)throw std::runtime_error("Second occurrence did not start in preview");
            status(fourth,L"Play");
            click(row);status(row,L"Pause");
            click(L"Close preview");find(L"Song 02");find(L"Pause");
            if(!compactGestures){
                auto seek=find(L"Seek");ComPtr<IUIAutomationRangeValuePattern> timeline;
                check(seek->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&timeline)));
                double first=0,second=0;check(timeline->get_CurrentValue(&first));Sleep(650);
                check(timeline->get_CurrentValue(&second));
                if(second<=first+.2)throw std::runtime_error("Preview did not start the audio clock");
            }
            invoke(L"Next song");find(L"Song 04");invoke(L"Next song");find(L"Song 06");invoke(L"Pause");
            puts("Playlist drill-down, empty state, nested menu, wheel, drag, keyboard, real playback and duplicate order passed.");
            click(L"Playlists");find(L"List 01");Sleep(300);
            auto homeSlot=bounds(L"List 01");
            holdOpen(L"List 01",L"Preview, List 01");
            click(L"Play next, Song 02");find(L"Preview, List 01");
            auto outside=POINT{12,90};
            mouse(WM_LBUTTONDOWN,outside);mouse(WM_LBUTTONUP,outside);Sleep(530);
            auto restoredSlot=bounds(L"List 01");
            if(!EqualRect(&homeSlot,&restoredSlot))throw std::runtime_error("Preview scrolled the page underneath");
            invoke(L"Next song");find(L"Song 02");invoke(L"Pause");
            click(L"Library");click(L"Albums");Sleep(280);
            holdOpen(L"Diagnostics",L"Preview, Diagnostics");find(L"Open album");find(row);escape();
            click(L"Artists");Sleep(310);
            holdOpen(L"Bình",L"Preview, Bình");find(L"View artist");
            find(L"Preview track, Song 02 · Diagnostics");
            auto artistHead=bounds(L"Preview, Bình");
            auto shuffle=bounds(L"Shuffle"),playAll=bounds(L"Play all");
            auto track=bounds(L"Preview track, Song 02 · Diagnostics");
            auto firstSong=bounds(L"Preview track, Song 01 · Diagnostics");
            if(shuffle.top<artistHead.bottom||shuffle.bottom>firstSong.top||firstSong.bottom>track.top||
               std::abs(shuffle.left+shuffle.right-artistHead.left-artistHead.right)>3||
               shuffle.right-shuffle.left<=playAll.right-playAll.left||playAll.right>shuffle.left)
                throw std::runtime_error("Artist portrait, centered shuffle and song hit targets must stay separate");
            click(L"View artist");find(L"Play collection");find(L"Add all to queue");
            find(L"Song 02 · Bình");find(L"Back");
            holdOpen(L"Play collection",L"Preview, Bình");find(L"Play all next");
            escape();click(L"Back");find(L"Artists");find(L"Bình");
            click(L"Songs");Sleep(330);
            holdOpen(L"Song 02 · Bình",L"Preview, Song 02");
            auto artistLink=bounds(L"Preview artist"),albumLink=bounds(L"Preview album");
            if(artistLink.bottom-artistLink.top<40||albumLink.bottom-albumLink.top<40||
               artistLink.bottom>=albumLink.top||albumLink.bottom>bounds(L"Seek in preview").top)
                throw std::runtime_error("Metadata buttons overlap one another or the preview scrubber");
            slider(L"Seek in preview",12);
            click(L"Preview album");find(L"Preview, Diagnostics");find(fourth);escape();
            click(L"Preview bookmarks");find(L"Preview bookmark, Song 02  ·  0:17");
            click(L"Preview bookmark, Song 02  ·  0:17");escape();
            click(L"Pause");find(L"Play");find(L"Preview lyrics");
            click(L"Preview lyrics");find(L"Preview lyric, Start");click(L"Follow");
            click(L"Preview lyric, Second marker");escape();click(L"Pause");find(L"Play");
            click(L"Play");find(L"Pause");click(L"Pause");find(L"Play");
            escape();find(L"Play");
            holdOpen(L"Song 03 · Test",L"Preview, Song 03");
            slider(L"Start playback at",15);click(L"Play from here");find(L"Pause");
            click(L"Pause");find(L"Seek in preview");
            click(L"Preview queue");find(L"Preview, Up next");find(L"Open queue");
            click(fourth);status(fourth,L"Pause");
            click(L"Play next, Song 06");
            if(point(L"Preview track, Song 06 · Test").y>=point(L"Preview track, Song 05 · Test").y)
                throw std::runtime_error("Queue preview did not follow the move");
            escape();escape();find(L"Song 04");find(L"Pause");
            invoke(L"Pause");find(L"Play");
            puts("Restored source, inline Play next, album, artist, seek, bookmarks and queue handoff passed.");
        }else{
        {
            auto trigger=bounds(L"Control center");
            auto anchor=point(L"Control center");
            auto pull=[&](POINT p,int distance){
                p.y+=MulDiv(distance,compactGestures?144:96,96);
                mouse(WM_MOUSEMOVE,p);Sleep(120);
                return p;
            };
            // Cancel a nearly complete pull. Restore the starting state,
            // even when the pointer has crossed the release threshold.
            mouse(WM_LBUTTONDOWN,anchor);
            auto end=pull(anchor,385);
            expectHidden(L"Library");
            escape();mouse(WM_LBUTTONUP,end);
            find(L"Library");expectHidden(L"Close control center");
            click(L"Control center");find(L"Collapse control center");
            auto live=bounds(L"Control center");
            if(!EqualRect(&trigger,&live))throw std::runtime_error("Control center lost its toolbar anchor");
            auto grip=point(L"Collapse control center");
            mouse(WM_LBUTTONDOWN,grip);
            end=pull(grip,-365);
            PostMessageW(hwnd,WM_CANCELMODE,0,0);Sleep(450);mouse(WM_LBUTTONUP,end);
            find(L"Close control center");expectHidden(L"Library");
            // Reverse the closing spring from the same button.
            mouse(WM_LBUTTONDOWN,anchor);mouse(WM_LBUTTONUP,anchor);Sleep(70);
            click(L"Control center");find(L"Close control center");
            drag(L"Collapse control center",0,-340,false,290);
            find(L"Close control center");
            click(L"Control center");find(L"Library");expectHidden(L"Close control center");
            puts("Control center anchor, pull cancellation, retarget and reverse drag passed.");
        }
        auto selectedRail=[&](const wchar_t* label){
            auto el=find(label);
            for(int i=0;i<20;i++){
                BSTR value{};check(el->get_CurrentItemStatus(&value));
                bool on=value&&View(value)==L"Selected";SysFreeString(value);
                if(on)return;
                Sleep(35);
            }
            throw std::runtime_error("Rail did not follow pointer to "+utf8(label));
        };
        const auto library=point(L"Library"),liked=point(L"Liked"),history=point(L"History");
#if YADA_FULL
        constexpr auto soundPage=L"Remix",recentSoundPage=L"Open Remix",soundControl=L"Decks";
#else
        constexpr auto soundPage=L"Equalizer",recentSoundPage=L"Open Equalizer",soundControl=L"Turn equalizer on";
#endif
        const auto remixRail=point(soundPage),playlists=point(L"Playlists");
        const auto explore=point(L"Explore"),home=point(L"Home");
        slider(L"Scroll",246);
        auto checkRailRestored=[&]{
            selectedRail(L"Library");find(L"Songs");
            if(std::abs(position()-246)>1)throw std::runtime_error("Rail lost the live scroll position");
            find(L"Play");
        };
        auto scrub=[&](POINT p,const wchar_t* name){
            mouse(WM_MOUSEMOVE,p);selectedRail(name);
            expectHidden(L"Show curve");expectHidden(L"Song 02 · Bình");
        };
        mouse(WM_LBUTTONDOWN,library);
        scrub(liked,L"Liked");scrub(playlists,L"Playlists");scrub(history,L"History");
        scrub(explore,L"Explore");scrub(home,L"Home");scrub(library,L"Library");
        mouse(WM_LBUTTONUP,library);Sleep(510);checkRailRestored();
        mouse(WM_LBUTTONDOWN,library);scrub(history,L"History");
        mouse(WM_LBUTTONUP,{history.x+266,history.y});Sleep(520);checkRailRestored();
        mouse(WM_LBUTTONDOWN,library);scrub(playlists,L"Playlists");
        PostMessageW(hwnd,WM_CANCELMODE,0,0);Sleep(520);checkRailRestored();
        mouse(WM_LBUTTONDOWN,library);scrub(explore,L"Explore");escape();checkRailRestored();
        mouse(WM_LBUTTONDOWN,liked);scrub(remixRail,soundPage);
        scrub(history,L"History");scrub(remixRail,soundPage);
        mouse(WM_LBUTTONUP,remixRail);find(soundControl);Sleep(450);
        invoke(L"Back");Sleep(470);checkRailRestored();
        click(L"Library");Sleep(500);
        if(position()>.6)throw std::runtime_error("Tap on the current rail icon failed to return to top");
        puts("Rail follows, reverses, cancels and restores scroll with a single Back entry.");
        auto sideways=[&](const wchar_t* label,int delta,int events){
            auto p=point(label);ClientToScreen(hwnd,&p);
            for(int i=0;i<events;i++){
                PostMessageW(hwnd,WM_MOUSEHWHEEL,MAKEWPARAM(0,delta),MAKELPARAM(p.x,p.y));
                Sleep(27);
            }
            Sleep(510);
        };
        sideways(L"Song 02 · Bình",35,13);find(L"Diagnostics");expectHidden(L"An");
        sideways(L"Diagnostics",-120,1);find(L"Song 02 · Bình");
        // Visit the same destination twice. Dismiss both
        // visible neighbours and leave before either animation can settle.
        invoke(L"History");invoke(soundPage);invoke(L"History");invoke(L"Library");Sleep(490);
        invoke(L"Recent pages");find(L"Done");Sleep(380);
        expectHidden(L"Older page");expectHidden(L"Newer page");expectHidden(L"Open page");
        PostMessageW(hwnd,WM_KEYDOWN,VK_LEFT,1);Sleep(495);
        auto recent=point(L"Open History"),older=point(recentSoundPage);
        mouse(WM_LBUTTONDOWN,recent);mouse(WM_MOUSEMOVE,{recent.x,recent.y-110});
        PostMessageW(hwnd,WM_CANCELMODE,0,0);Sleep(490);
        find(L"Open History");
        mouse(WM_LBUTTONDOWN,recent);
        mouse(WM_LBUTTONUP,{recent.x,recent.y-72});
        Sleep(430);find(L"Open History");
        mouse(WM_LBUTTONDOWN,recent);
        mouse(WM_LBUTTONUP,{recent.x,recent.y/5});
        mouse(WM_LBUTTONDOWN,older);
        mouse(WM_LBUTTONUP,{older.x,older.y/5});
        escape();
        invoke(L"Recent pages");Sleep(485);
        find(L"Open Library");expectHidden(L"Older page");
        expectHidden(L"Open History");expectHidden(recentSoundPage);
        expectHidden(L"Open Home");find(L"Close Library");find(L"Clear all");
        escape();find(L"Song 02 · Bình");
        invoke(L"Home");invoke(L"Recent pages");Sleep(470);
        expectHidden(L"Open Home");find(L"Open Library");
        drag(L"Open Library",8,216);Sleep(450);find(L"Song 02 · Bình");
        invoke(L"History");invoke(L"Recent pages");Sleep(500);
        auto heldCard=point(L"Open History");
        mouse(WM_LBUTTONDOWN,heldCard);
        mouse(WM_MOUSEMOVE,{heldCard.x,heldCard.y-242});
        Sleep(460);find(L"Open History");find(L"Open Library");
        mouse(WM_MOUSEMOVE,heldCard);Sleep(235);mouse(WM_LBUTTONUP,heldCard);
        Sleep(460);find(L"Close History");
        invoke(L"Close History");Sleep(720);find(L"Open Library");expectHidden(L"Open History");
        invoke(L"Clear all");Sleep(1050);expectHidden(L"Done");find(L"Recent pages");
        invoke(L"Recent pages");Sleep(135);expectHidden(L"Done");expectHidden(L"Open Home");
        Sleep(565);selectedRail(L"Home");find(L"Recent pages");
        invoke(L"Library");Sleep(540);find(L"Song 02 · Bình");
        puts("Recents excludes Home, pulls down to open, closes the foreground and clears to an empty Home.");
        puts("Rapid dismissals survived immediate exit and reopening, including duplicate pages.");
        auto source=bounds(L"Song 02 · Bình");
        auto hold=point(L"Song 02 · Bình");
        mouse(WM_LBUTTONDOWN,hold);Sleep(275);expectHidden(L"Preview, Song 02");
        find(L"Preview, Song 02");Sleep(495);
        auto expanded=bounds(L"Preview, Song 02");
        expectHidden(L"Song 02 · Bình");
        if((expanded.bottom-expanded.top)<2*(source.bottom-source.top)||
           std::abs(expanded.top-source.top)+std::abs(expanded.left-source.left)<30||
           (expanded.right-expanded.left)<=(source.right-source.left))
            throw std::runtime_error("Long press did not enlarge and move the original item");
        auto actions=bounds(L"Add to playlist");
        if(actions.top<=expanded.bottom)throw std::runtime_error("Lifted controls covered the preview");
        mouse(WM_LBUTTONUP,hold);Sleep(590);
        find(L"Preview, Song 02");find(L"Start playback at");find(L"Play");escape();
        auto restored=bounds(L"Song 02 · Bình");
        if(!EqualRect(&source,&restored))throw std::runtime_error("Long press did not restore original slot");
        expectHidden(L"Preview, Song 02");find(L"Play");
        mouse(WM_LBUTTONDOWN,hold);find(L"Preview, Song 02");
        mouse(WM_LBUTTONUP,hold);find(L"Close preview");escape();
        restored=bounds(L"Song 02 · Bình");
        if(!EqualRect(&source,&restored))throw std::runtime_error("Interrupted preview moved the source row");
        expectHidden(L"Preview, Song 02");find(L"Play");
        auto coverName=compactGestures?L"Open player":L"Expand artwork";
        auto coverBounds=bounds(coverName),volumeBounds=bounds(L"Volume");
        auto coverPoint=point(coverName);
        mouse(WM_LBUTTONDOWN,coverPoint);find(L"Preview, Song 01");Sleep(680);
        auto largeArt=bounds(L"Preview, Song 01");
        RECT client{};GetClientRect(hwnd,&client);
        if(largeArt.bottom-largeArt.top<client.bottom*.94||
           std::abs((largeArt.right-largeArt.left)-(largeArt.bottom-largeArt.top))>3)
            throw std::runtime_error("Held cover did not fill the window at its own aspect ratio");
        find(L"Close preview");find(L"Lyrics");expectHidden(L"Play next");expectHidden(L"Library");
        expectHidden(L"Volume");
        mouse(WM_LBUTTONUP,coverPoint);Sleep(540);find(L"Close preview");escape();
        auto coverHome=bounds(coverName),volumeHome=bounds(L"Volume");
        if(!EqualRect(&coverBounds,&coverHome)||!EqualRect(&volumeBounds,&volumeHome))
            throw std::runtime_error("Cover preview did not restore the original artwork and fader");
        expectHidden(L"Preview, Song 01");find(L"Play");
        // Open a child by sliding from the expanded artwork. Back out
        // through two more menus without landing or starting playback.
        invoke(coverName);Sleep(480);
        mouse(WM_LBUTTONDOWN,point(L"Exit full player"));find(L"Preview, Song 01");Sleep(710);
        auto fullArt=bounds(L"Preview, Song 01");
        auto options=point(L"More options");
        mouse(WM_MOUSEMOVE,options);Sleep(110);mouse(WM_LBUTTONUP,options);
        find(L"Track details");expectHidden(L"Close preview");Sleep(390);
        find(L"Sleep timer");find(L"Unlike");expectHidden(L"Play next");
        click(L"Sleep timer");find(L"10 minutes");escape();find(L"Track details");
        click(L"Add to playlist");find(L"New playlist");expectHidden(L"Track details");
        click(L"New playlist");find(L"Create");expectHidden(L"List 02");
        escape();find(L"List 02");click(L"Dismiss");find(L"Track details");
        escape();find(L"Close preview");find(L"Play");
        auto returnedArt=bounds(L"Preview, Song 01");
        if(!EqualRect(&fullArt,&returnedArt)||!EqualRect(&largeArt,&fullArt))
            throw std::runtime_error("Cover preview changed size across player modes or nested menus");
        click(L"Close preview");find(L"Exit full player");invoke(L"Collapse player");Sleep(520);
        find(coverName);find(L"Play");
        puts("Window-sized cover and layered More, Add to playlist and New playlist passed.");
        mouse(WM_LBUTTONDOWN,hold);find(L"Preview, Song 02");Sleep(475);
        auto more=point(L"More options");mouse(WM_MOUSEMOVE,more);Sleep(110);mouse(WM_LBUTTONUP,more);
        find(L"Track details");escape();find(L"Preview, Song 02");escape();find(L"Play");
        if(compactGestures){
            click(L"Add music");find(L"Choose songs or a playlist");find(L"Open a YouTube Music link");escape();
            drag(L"Song 02 · Bình",-180,4);find(L"Diagnostics");Sleep(435);
            auto before=bounds(L"Diagnostics");
            holdOpen(L"Diagnostics",L"Preview, Diagnostics");
            auto after=bounds(L"Preview, Diagnostics");auto below=bounds(L"Shuffle");
            find(L"Open album");find(L"Play all");expectHidden(L"Play next");
            if(after.right-after.left<=before.right-before.left||after.bottom>=below.top)
                throw std::runtime_error("The album did not expand above its menu at 150% scaling");
            escape();find(L"Diagnostics");
            restored=bounds(L"Diagnostics");
            if(!EqualRect(&before,&restored))
                throw std::runtime_error("Album did not return to the same position");
            click(L"Artists");Sleep(300);
            holdOpen(L"Bình",L"Preview, Bình");
            find(L"View artist");find(L"Play all");escape();
            click(L"Playlists");Sleep(420);
            holdOpen(L"List 01",L"Preview, List 01");
            click(L"Open playlist");find(L"Add songs");Sleep(370);
            holdOpen(L"Song 02 · Bình",L"Preview, Song 02");
            find(L"Add to queue");expectHidden(L"Add to playlist");escape();
            click(L"Liked");Sleep(420);
            holdOpen(L"Song 02 · Bình",L"Preview, Song 02");
            find(L"Unlike");find(L"Play next");expectHidden(L"Add to playlist");escape();
            find(L"Play");
            puts("Compact at 150%: tab gestures, native long press, song and album reflow, original slot and actions passed.");
        }else{
        drag(L"Song 03 · Test",5,-162);auto distance=position();
        if(distance<145||distance>190)throw std::runtime_error("Direct page drag was ignored or coasted after hold");
        find(L"Play");find(L"An; Bình");
        invoke(L"Library");Sleep(490);
        drag(L"Song 02 · Bình",-224,11);find(L"Diagnostics");find(L"Play");
        drag(L"Diagnostics",-208,2);find(L"Bình");find(L"An");
        invoke(L"Songs");Sleep(540);
        auto p=point(L"Song 02 · Bình");
        auto openHeld=[&](POINT pt,const wchar_t* name){
            mouse(WM_LBUTTONDOWN,pt);find(name);mouse(WM_LBUTTONUP,pt);Sleep(470);
        };
        mouse(WM_MOUSEMOVE,p);Sleep(925);expectHidden(L"Preview, Song 02");
        openHeld(p,L"Preview, Song 02");
        auto photo=point(L"Preview, Song 02");
        auto choice=point(L"Add to playlist");
        if(photo.y>=choice.y)throw std::runtime_error("Preview options were not placed below the content");
        mouse(WM_MOUSEMOVE,choice);Sleep(350);click(L"Add to playlist");
        find(L"New playlist");find(L"List 02");
        drag(L"List 02",0,-153);find(L"List 09");escape();find(L"Preview, Song 02");escape();
        auto adjacent=point(L"Song 05 · Test");
        adjacent.x=132;
        openHeld(point(L"Song 03 · Test"),L"Preview, Song 03");
        mouse(WM_MOUSEMOVE,adjacent);Sleep(850);expectHidden(L"Preview, Song 05");
        find(L"Preview, Song 03");escape();
        mouse(WM_MOUSEMOVE,{20,25});Sleep(805);expectHidden(L"Preview, Song 03");
        find(L"Play");find(L"An; Bình");
        openHeld(point(L"Song 02 · Bình"),L"Preview, Song 02");
        tabTo(L"Preview, Song 02");tabTo(L"Close preview");
        // A deliberate hold opens the player. Its credits, timeline and
        // context-dependent transport precede the menu in keyboard order.
        tabTo(L"Preview artist");tabTo(L"Preview album");tabTo(L"Start playback at");
        tabTo(L"Play");
        auto nextAction=find(L"Play next");
        BOOL reachedNext=FALSE;
        for(int i=0;i<5&&!reachedNext;++i){
            PostMessageW(hwnd,WM_KEYDOWN,VK_TAB,1);
            Sleep(135);check(nextAction->get_CurrentHasKeyboardFocus(&reachedNext));
        }
        if(!reachedNext)throw std::runtime_error("Preview transport lost focus before the menu");
        tabTo(L"Add to playlist");
        tabTo(L"More options");
        PostMessageW(hwnd,WM_KEYDOWN,VK_RETURN,1);find(L"Track details");escape();
        find(L"Preview, Song 02");tabTo(L"Preview, Song 02");
        escape();find(L"Song 02 · Bình");
        auto wheelPoint=point(L"Song 03 · Test");
        mouse(WM_MOUSEMOVE,wheelPoint);Sleep(870);expectHidden(L"Preview, Song 03");
        ClientToScreen(hwnd,&wheelPoint);
        PostMessageW(hwnd,WM_MOUSEWHEEL,MAKEWPARAM(0,-WHEEL_DELTA),MAKELPARAM(wheelPoint.x,wheelPoint.y));
        Sleep(570);expectHidden(L"Preview, Song 03");
        if(position()<20)throw std::runtime_error("The first wheel stroke was lost");
        // Exercise the Alt release command without changing global keyboard state.
        PostMessageW(hwnd,WM_MOUSEWHEEL,MAKEWPARAM(0,-WHEEL_DELTA),MAKELPARAM(wheelPoint.x,wheelPoint.y));
        PostMessageW(hwnd,WM_SYSCOMMAND,SC_KEYMENU,0);
        PostMessageW(hwnd,WM_KEYDOWN,VK_HOME,1);Sleep(555);
        if(position()>1)throw std::runtime_error("Alt after wheel blocked navigation until a click");
        mouse(WM_LBUTTONDOWN,hold);find(L"Preview, Song 02");Sleep(390);
        PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);Sleep(100);
        mouse(WM_LBUTTONUP,hold);Sleep(470);find(L"Song 02 · Bình");find(L"Play");
        expectHidden(L"Preview, Song 02");
        puts("Preview focus cycle, Escape during hold and first wheel stroke passed.");
        auto sort=point(L"Sort");click(L"Sort");auto dismiss=point(L"Dismiss");
        if(std::abs(sort.x-dismiss.x)>220||std::abs(sort.y-dismiss.y)>132)
            throw std::runtime_error("Sort menu no longer attached to its trigger");
        escape();
        click(L"An; Bình");find(L"An");click(L"Bình");find(L"Back");
        find(L"Song 01 · An; Bình");find(L"Song 02 · Bình");expectHidden(L"Song 03 · Test");
        drag(L"Back",229,2);find(L"Folders");
        auto openMotionSettings=[&]{
            invoke(L"Settings");invoke(L"Themes");
            find(L"Material 3 Expressive");Sleep(330);
            scrollBy(1000);
            find(L"Reduce motion");
        };
        invoke(L"Control center");openMotionSettings();
        drag(L"Back",217,1);find(L"Close control center");
        openMotionSettings();invoke(L"Reduce motion");
        drag(L"Back",213,0);find(L"Close control center");openMotionSettings();invoke(L"Reduce motion");
        invoke(L"Back");invoke(L"Close control center");Sleep(495);
        drag(L"Expand artwork",1,-287);find(L"Collapse Up next");
        // The docked queue pins the transport above its header. Only the
        // full-screen tray below covers the seek control.
        checkPinnedQueue();
        auto firstY=point(L"Queue, Song 05 · Test").y;
        drag(L"Queue, Song 04 · Test",1,74,false,-199);find(L"Queue, Song 05 · Test");
        if(firstY-point(L"Queue, Song 05 · Test").y<110)throw std::runtime_error("Reversed swipe did not return to the queue");
        drag(L"Queue, Song 05 · Test",0,390);find(L"Expand Up next");find(L"Seek");
        drag(L"Expand artwork",-207,7);find(L"Song 02");find(L"Bình");find(L"Play");
        drag(L"Expand artwork",210,0);find(L"An; Bình");
        drag(L"Expand artwork",2,194);find(L"Open player");
        drag(L"Open player",0,-161);find(L"Expand artwork");
        invoke(L"Lyrics");find(L"Play on cover");
        drag(L"Play on cover",1,-319);find(L"Collapse Up next");expectHidden(L"Seek");
        drag(L"Collapse Up next",1,321);find(L"Hide cover lyrics");
        drag(L"Play on cover",1,188);find(L"Expand artwork");find(L"Play");
        // A hold can transfer directly to the identically sized lyric stage.
        mouse(WM_LBUTTONDOWN,point(L"Expand artwork"));find(L"Close preview");Sleep(450);
        auto lyricButton=point(L"Lyrics");
        mouse(WM_MOUSEMOVE,lyricButton);mouse(WM_LBUTTONUP,lyricButton);
        find(L"Play on cover");expectHidden(L"Close preview");escape();find(L"Expand artwork");
        click(L"Expand Up next");find(L"Queue, Song 05 · Test");
        auto firstSlot=point(L"Queue, Song 02 · Bình");
        drag(L"Queue, Song 05 · Test",-79,3);
        find(L"Remove from queue");expectHidden(L"Preview, Song 05");
        escape();expectHidden(L"Remove from queue");
        find(L"Queue, Song 05 · Test");find(L"Play");
        auto previewQueueCover=[&]{
            // Holding the row starts reordering. Hold the sleeve to open its player.
            auto row=bounds(L"Queue, Song 05 · Test");
            POINT art{row.left+29,(row.top+row.bottom)/2};ScreenToClient(hwnd,&art);
            openHeld(art,L"Preview, Song 05");
        };
        previewQueueCover();
        find(L"Remove from queue");click(L"Play next");
        if(std::abs(point(L"Queue, Song 05 · Test").y-firstSlot.y+QueueSections::gap)>4||
           point(L"Queue, Song 02 · Bình").y<firstSlot.y+45||
           point(L"Autoplay · 34").y>=point(L"Queue, Song 02 · Bình").y)
            throw std::runtime_error("Up next did not move the chosen occurrence and its neighbors");
        previewQueueCover();
        find(L"Move to end");expectHidden(L"Play next");escape();
        click(L"Collapse Up next");click(L"Play queue");find(L"Save as playlist");Sleep(350);
        auto oldSlot=point(L"Song 05 · Test");
        holdOpen(L"Song 04 · Test",L"Preview, Song 04");
        click(L"More options");find(L"Remove from queue");click(L"Play next");Sleep(320);
        if(std::abs(point(L"Song 04 · Test").y-oldSlot.y)>4||
           point(L"Song 05 · Test").y<oldSlot.y+50||
           point(L"Song 06 · Test").y>oldSlot.y+4*68+QueueSections::gap+4)
            throw std::runtime_error("Queue submenu did not move the chosen song in place");
        find(L"Play");
        puts("Contextual actions, cover to lyrics, Up next and Queue menus passed.");
        drag(L"Song 05 · Test",207,2);
        if(std::abs(point(L"Song 05 · Test").y-oldSlot.y)>6)
            throw std::runtime_error("Queue swipe did not move the song next");
        drag(L"Song 04 · Test",-216,-3);
        expectHidden(L"Song 04 · Test");find(L"Song 05 · Test");find(L"Play");
        click(L"Expand Up next");find(L"Queue, Song 03 · Test");
        drag(L"Queue, Song 03 · Test",78,-2);
        click(L"Play next");find(L"Play");
        if(point(L"Queue, Song 03 · Test").y>=point(L"Queue, Song 05 · Test").y)
            throw std::runtime_error("Up next did not dispatch the revealed action");
        drag(L"Queue, Song 05 · Test",-206,4);
        expectHidden(L"Queue, Song 05 · Test");expectHidden(L"Song 05 · Test");
        find(L"Queue, Song 03 · Test");find(L"Play");find(L"Collapse Up next");
        puts("Queue and Up next horizontal drag, cancel, reveal, move and removal passed.");
        puts("Page drag, tab swipes, artist selection, preview, menus, Settings Back, queue handoff and cover swipes passed.");
        }
        }
    }else if(recording){
        invoke(L"Lyrics");
        auto cover=find(L"Play on cover");
        auto fixture=test::lyricRecording();
        auto path=profile/L"cache"/L"vocal-SDNEti5YyJU.sse";
        Lyrics lyrics;
        for(int i=0;i<350&&lyrics.lines.empty();++i){
            if(fs::is_regular_file(path))lyrics=parseLyricStream(utf8(readText(path,4*1024*1024)),fixture);
            Sleep(60);
        }
        if(lyrics.lines.size()!=33||!lyrics.wordTimed()||lyrics.source!=L"Better Lyrics")
            throw std::runtime_error("The shipped player did not upgrade the old lyric cache");
        auto verify=[&](int line){
            for(int i=0;i<80;++i){
                BSTR text{};
                check(cover->get_CurrentItemStatus(&text));
                Str actual=text?text:L"";SysFreeString(text);
                if(line<0?actual.empty():actual.substr(0,actual.find(L'\n'))==lyrics.lines[line].text)return;
                Sleep(20);
            }
            throw std::runtime_error("The visible line did not match the ytm-rs recording at the seek target");
        };
        verify(0);
        find(L"Volume");invoke(toolsLabel);
        slider(L"Seek",12.81);verify(-1);invoke(L"Add 50 ms");verify(0);
        invoke(L"Reset lyric sync");verify(-1);
        slider(L"Seek",14.72);verify(0);
        slider(L"Seek",14.79);verify(1);
        slider(L"Seek",159.2);verify(28);
        slider(L"Seek",168.72);verify(29);
        slider(L"Seek",168.78);verify(30);
        slider(L"Seek",190.50);verify(32);
        slider(L"Seek",192.45);verify(-1);
        slider(L"Seek",13.0);verify(0);
        invoke(L"Close lyric tools");invoke(L"Hide cover lyrics");
        find(L"Lyrics");
        puts("SDNEti5YyJU in the app: cached line-only upgrade, lead, held line, duet, overlap, outro and backward seek passed.");
    }else if(stage){
        invoke(L"Library");invoke(L"Albums");invoke(L"Diagnostics");invoke(L"Play all");
        invoke(L"Pause");Sleep(480);
        RECT initial{};GetWindowRect(hwnd,&initial);
        auto originalStyle=GetWindowLongPtrW(hwnd,GWL_STYLE);
        MONITORINFO monitor{sizeof(monitor)};
        GetMonitorInfoW(MonitorFromWindow(hwnd,MONITOR_DEFAULTTONEAREST),&monitor);
        auto fullscreen=[&]{
            RECT actual{},client{};
            GetWindowRect(hwnd,&actual);
            GetClientRect(hwnd,&client);
            MapWindowPoints(hwnd,nullptr,reinterpret_cast<POINT*>(&client),2);
            if(!EqualRect(&actual,&monitor.rcMonitor)||!EqualRect(&client,&actual)||
               (GetWindowLongPtrW(hwnd,GWL_STYLE)&(WS_CAPTION|WS_THICKFRAME)))
                throw std::runtime_error("Title bar, frame or work-area insets in full screen");
            for(auto name:{L"Search music",L"Add music",L"Open navigation drawer",L"Minimize",L"Maximize",L"Close"})
                expectHidden(name);
            auto top=MAKELPARAM(actual.left+75,actual.top+8);
            if(SendMessageW(hwnd,WM_NCHITTEST,0,top)!=HTCLIENT)
                throw std::runtime_error("Top of the lyric surface still behaves as a title bar");
        };
        auto restored=[&]{
            find(L"Search music");
            RECT actual{};GetWindowRect(hwnd,&actual);
            if(!EqualRect(&actual,&initial)||GetWindowLongPtrW(hwnd,GWL_STYLE)!=originalStyle)
                throw std::runtime_error("Player did not restore placement and style");
        };
        auto fullWindow=[&]{
            RECT actual{},client{};GetWindowRect(hwnd,&actual);GetClientRect(hwnd,&client);
            MapWindowPoints(hwnd,nullptr,reinterpret_cast<POINT*>(&client),2);
            if(!EqualRect(&actual,&initial)||!EqualRect(&client,&actual)||GetWindowLongPtrW(hwnd,GWL_STYLE)!=originalStyle)
                throw std::runtime_error("Lyrics changed the window bounds, frame or placement");
            for(auto name:{L"Search music",L"Add music",L"Open navigation drawer",L"Minimize",L"Maximize",L"Close"})
                expectHidden(name);
            auto top=MAKELPARAM(actual.left+75,actual.top+int(GetDpiForWindow(hwnd)*.18));
            auto edge=MAKELPARAM(actual.right-2,actual.top+120);
            if(SendMessageW(hwnd,WM_NCHITTEST,0,top)!=HTCAPTION||SendMessageW(hwnd,WM_NCHITTEST,0,edge)!=HTRIGHT)
                throw std::runtime_error("Window cannot be dragged or resized in lyrics");
        };
        // Open directly from the side player, without expanding or F11.
        invoke(L"Lyrics");find(L"Hide cover lyrics");Sleep(620);fullWindow();
        // The owner can still resize a lyrics window. Closing the overlay
        // must keep that new placement, including when the layout flips.
        auto saved=initial;
        auto resize=[&](int width,int height){
            if(!SetWindowPos(hwnd,nullptr,0,0,width,height,SWP_NOMOVE|SWP_NOACTIVATE|SWP_NOZORDER))
                throw std::runtime_error("Could not resize lyrics window");
            Sleep(415);GetWindowRect(hwnd,&initial);
        };
        auto dpi=GetDpiForWindow(hwnd);
        resize(MulDiv(650,dpi,96),MulDiv(884,dpi,96));
        if(initial.right-initial.left>=initial.bottom-initial.top)
            throw std::runtime_error("Lyrics did not adopt the portrait shape");
        fullWindow();find(L"Volume");find(L"Hide cover lyrics");
        invoke(L"Hide cover lyrics");Sleep(620);restored();
        resize(saved.right-saved.left,saved.bottom-saved.top);
        invoke(L"Lyrics");find(L"Hide cover lyrics");Sleep(620);fullWindow();
        invoke(L"Hide cover lyrics");Sleep(620);restored();find(L"Expand artwork");
        PostMessageW(hwnd,WM_KEYDOWN,'L',1);
        find(L"Hide cover lyrics");Sleep(640);fullWindow();
        PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);
        Sleep(580);restored();find(L"Expand artwork");
        invoke(L"Expand artwork");Sleep(600);
        invoke(L"Lyrics");find(L"Hide cover lyrics");fullWindow();
        invoke(L"Hide cover lyrics");Sleep(580);restored();find(L"Collapse player");
        invoke(L"Full screen");find(L"Exit full screen");fullscreen();
        invoke(L"Lyrics");find(L"Hide cover lyrics");find(toolsLabel);fullscreen();
        invoke(L"Hide cover lyrics");Sleep(630);find(L"Lyrics");fullscreen();
        invoke(L"Lyrics");find(L"Hide cover lyrics");
        PostMessageW(hwnd,WM_KEYDOWN,VK_F11,1);Sleep(570);
        find(L"Hide cover lyrics");fullWindow();
        invoke(toolsLabel);find(L"Close lyric tools");Sleep(400);
        invoke(L"Lyrics sources");find(L"This song");invoke(L"Dismiss");find(L"Close lyric tools");
#if YADA_LYRIC_EFFECTS
        invoke(L"Next lyric font");invoke(L"Previous lyric font");
        invoke(L"Center");invoke(L"Previous effect group");find(L"None");
        invoke(L"Next effect group");find(L"Center");invoke(L"Reset effects");
#else
        expectHidden(L"Next lyric font");expectHidden(L"Reset effects");find(L"Lyrics list");
#endif
        // Cross the vocal cue by changing only the offset while paused,
        // then let the real muted WASAPI clock carry it into a long rest.
        auto cover=find(L"Play on cover");
        auto status=[&]{
            BSTR text{};check(cover->get_CurrentItemStatus(&text));
            Str value=text?text:L"";SysFreeString(text);return value;
        };
        auto caption=[&](View wanted){
            for(int i=0;i<110;++i){
                if(status()==wanted)return;
                Sleep(20);
            }
            throw std::runtime_error("Cover line did not follow the playback clock");
        };
        constexpr View marker=L"Second marker\nMốc thứ hai";
        slider(L"Seek",21.825);caption(L"");
        invoke(L"Add 50 ms");caption(marker);
        invoke(L"Subtract 50 ms");caption(L"");
        invoke(L"Add 50 ms");caption(marker);
        invoke(L"Reset lyric sync");caption(L"");invoke(L"Close lyric tools");
        slider(L"Seek",21.45);
        auto seek=find(L"Seek");
        ComPtr<IUIAutomationRangeValuePattern> timeline;
        check(seek->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&timeline)));
        if(!timeline)throw std::runtime_error("Missing playback clock");
        invoke(L"Play");
        auto idle=GetTickCount64()+3800;
        caption(marker);double start{},end{};check(timeline->get_CurrentValue(&start));
        caption(L"");check(timeline->get_CurrentValue(&end));
        printf("Live lyric cue %.3f s, cleared at %.3f s, expected 21.850 and 23.250 s with 150 ms lead and 50 ms exit\n",start,end);
        if(start<21.835||start>22.00||end<23.235||end>23.4)
            throw std::runtime_error("Cover line and audio time disagree");
        auto elapsed=GetTickCount64();
        if(idle>elapsed)Sleep(DWORD(idle-elapsed));
        caption(L"");
        expectHidden(L"Seek");expectHidden(L"Volume");expectHidden(toolsLabel);
        PostMessageW(hwnd,WM_MOUSEMOVE,0,MAKELPARAM(381,205));
        find(L"Seek");find(L"Volume");invoke(L"Pause");
        invoke(L"Expand Up next");Sleep(590);expectHidden(L"Seek");
        invoke(L"Queue, Sweep · Test");Sleep(400);find(L"Collapse Up next");expectHidden(L"Seek");
        // Closing a tray that was open past the idle timeout should still
        // reveal the transport for the selected track.
        Sleep(3100);expectHidden(L"Seek");find(L"Collapse Up next");
        invoke(L"Collapse Up next");Sleep(610);find(L"Seek");find(L"Hide cover lyrics");
        fullWindow();PostMessageW(hwnd,WM_KEYDOWN,'L',1);Sleep(560);
        find(L"Full screen");restored();expectHidden(L"Hide cover lyrics");
        find(L"Lyrics");invoke(L"Collapse player");
        puts("Full window, frame unchanged, F11 independent, idle fade, live lyric timing and queue passed.");
    }else if(compact){
        auto fieldWidth=[&](){
            RECT r{};
            check(find(L"Search music")->get_CurrentBoundingRectangle(&r));
            return r.right-r.left;
        };
        auto expectNoGear=[&](){
            VARIANT name{};name.vt=VT_BSTR;name.bstrVal=SysAllocString(L"Settings");
            ComPtr<IUIAutomationCondition> cond;check(uia->CreatePropertyCondition(UIA_NamePropertyId,name,&cond));
            VariantClear(&name);ComPtr<IUIAutomationElement> found;
            check(root->FindFirst(TreeScope_Children,cond.Get(),&found));
            if(found)throw std::runtime_error("The title bar includes Settings");
        };
        invoke(L"Pause");expectNoGear();
        invoke(L"Keyboard shortcuts");
        find(L"Search shortcuts");find(L"Back 5 seconds");
        PostMessageW(hwnd,WM_KEYDOWN,VK_END,1);Sleep(650);
        expectHidden(L"Back 5 seconds");
        PostMessageW(hwnd,WM_KEYDOWN,VK_HOME,1);
        find(L"Back 5 seconds");invoke(L"Close shortcuts");find(L"Expand player");
        invoke(L"Expand player");Sleep(500);
        drag(L"Expand Up next",0,-235);find(L"Collapse Up next");
        invoke(L"Queue, Sweep · Test");Sleep(500);expectHidden(L"Seek");find(L"Collapse Up next");
        invoke(L"Next song");find(L"Collapse Up next");
        drag(L"Collapse Up next",0,235);find(L"Seek");
        invoke(L"Collapse player");Sleep(450);invoke(L"Pause");
        // On Remix, S belongs to Deck A. Exercise the global Shuffle shortcut.
        invoke(L"Library");find(L"Folders");
        // Import and playback notices clear independently.
        auto rest=fieldWidth();
        for(int n=0;n<55&&rest>365;++n){Sleep(55);rest=fieldWidth();}
        PostMessageW(hwnd,WM_KEYDOWN,'S',0);
        find(L"Dismiss notification");Sleep(310);
        auto notice=fieldWidth();
        find(L"Control center");find(L"Add music");
        invoke(L"Search music");Sleep(340);
        auto focusWidth=fieldWidth();
        printf("Compact search at 150%%: %ld idle, %ld notice, %ld focused\n",rest,notice,focusWidth);
        if(rest<310||rest>365||notice<rest+50||focusWidth<notice+100)
            throw std::runtime_error("Compact field did not grow around the content");
        invoke(L"Dismiss search");Sleep(490);
        find(L"Control center");find(L"Folders");
        drag(L"Recent pages",0,-265,true);
        find(L"Music accounts and quality");find(L"Sign in");expectNoGear();
        invoke(L"Control center");invoke(L"Settings");find(L"Reduce motion");
        find(L"Sign in to YouTube Music");find(L"Manage accounts");
    }else if(accounts){
        find(L"Add account");find(L"Sign out");
        invoke(L"Listen together");invoke(L"Create room");find(L"First profile (you)");
        invoke(L"End room");invoke(L"Back to player");invoke(L"Switch account");
        find(L"Add YouTube Music account");find(L"First profile");invoke(L"Second profile");
        auto saved=[&]{
            auto service=yt::connect(profile);
            service->apply({yt::Action::Restore},{});
            return service->status();
        };
        auto selected=saved();
        if(selected.active!=1)throw std::runtime_error("Account selection was not persisted");
        invoke(L"Back");invoke(L"Sign out");invoke(L"Cancel");
        if(saved().active!=1)throw std::runtime_error("Cancel removed account");
        invoke(L"Sign out");find(L"Cancel");invoke(L"Sign out");
        find(L"Sign in to YouTube Music");invoke(L"Switch account");
        find(L"First profile");expectHidden(L"Second profile");
        invoke(L"First profile");find(L"Add YouTube Music account");
        selected=saved();
        if(!selected.webSignedIn()||selected.channels.size()!=1||selected.channels[0].id!=L"ym_a")
            throw std::runtime_error("Sign out affected the wrong profile");
        puts("Settings and Accounts switch profiles, cancel and confirm sign out.");
    }else if(browserLinks){
        auto checkLink=[&](const wchar_t* label,View expected){
            invoke(label);
            auto capture=profile/L"test-browser-url.txt";
            for(auto until=now()+3;now()<until&&readText(capture)!=expected;)Sleep(40);
            if(readText(capture)!=expected)throw std::runtime_error("Wrong browser destination for "+utf8(label));
            if(fs::exists(profile/L"YouTubeMusic.WebView2"))throw std::runtime_error("Website link started WebView2");
        };
        invoke(L"Music accounts and quality");
        checkLink(L"Library on YouTube Music",L"https://music.youtube.com/library");
        checkLink(L"Playlists on YouTube Music",L"https://music.youtube.com/library/playlists");
        checkLink(L"Albums on YouTube Music",L"https://music.youtube.com/library/albums");
        checkLink(L"History on YouTube Music",L"https://music.youtube.com/history");
        checkLink(L"Open YouTube Music in browser",L"https://music.youtube.com/");
        find(L"Sign in to YouTube Music");
        invoke(L"Back");
        invoke(L"Open a YouTube Music link");
        constexpr View artist=L"https://music.youtube.com/channel/UC0123456789012345678901";
        for(wchar_t ch:artist)PostMessageW(hwnd,WM_CHAR,ch,0);
        invoke(L"Open");
        auto before=readText(profile/L"test-browser-url.txt");
        invoke(L"Copy link");
        auto copied=profile/L"test-clipboard.txt";
        for(auto until=now()+3;now()<until&&readText(copied)!=artist;)Sleep(40);
        if(readText(copied)!=artist||readText(profile/L"test-browser-url.txt")!=before)
            throw std::runtime_error("Copy link must copy the artist URL without opening a browser");
        invoke(L"Back");
        invoke(L"Control center");invoke(L"Settings");invoke(L"Library settings");
        checkLink(L"Downloads in YouTube Music",L"https://music.youtube.com/downloads");
        puts("Artist artwork, account links and downloads reached the browser without starting WebView2.");
    }else if(signIn){
        // Launch the real sign-in button at the smallest supported window
        // size, with a new profile. No user data or manual login is involved.
        find(L"Sign in");invoke(L"Music accounts and quality");
        find(L"Open in browser");
        invoke(L"Sign in to YouTube Music");
        find(L"Show YouTube Music window");
        auto siteWindow=[&]{
            Window target{pi.dwProcessId,{}};
            EnumWindows([](HWND h,LPARAM value)->BOOL{
                auto& target=*reinterpret_cast<Window*>(value);
                DWORD pid{};GetWindowThreadProcessId(h,&pid);
                if(pid!=target.pid)return TRUE;
                wchar_t cls[64]{};
                GetClassNameW(h,cls,64);
                if(View(cls)==L"YadaMusic.YouTubeMusic"){
                    target.value=h;return FALSE;
                }
                return TRUE;
            },LPARAM(&target));
            return target.value;
        };
        HWND view=siteWindow();
        if(!view||IsWindowVisible(view))throw std::runtime_error("Expected one hidden Google sign-in window");
        wchar_t title[128]{};GetWindowTextW(view,title,128);
        if(!View(title).starts_with(L"accounts.google.com ")&&!View(title).starts_with(L"consent.google.com ")&&
           !View(title).starts_with(L"consent.youtube.com "))throw std::runtime_error("Unexpected sign-in destination");
        invoke(L"Show YouTube Music window");
        if(view!=siteWindow())throw std::runtime_error("The second click replaced the account page");
        PostMessageW(view,WM_CLOSE,0,0);
        find(L"Sign in to YouTube Music");
        puts("WebView2 Google sign-in opened from Home. Reopening preserved the window and closing restored the action.");
        if(fs::exists(profile/L"google.dat"))throw std::runtime_error("Guest flow created a native account");
    }else if(music){
        auto row=[&](View suffix,bool click=false){
            ComPtr<IUIAutomationCondition> cond;check(uia->CreateTrueCondition(&cond));
            for(int i=0;i<64;++i){
                Sleep(115);
                ComPtr<IUIAutomationElementArray> all;
                check(root->FindAll(TreeScope_Children,cond.Get(),&all));
                int n=0;check(all->get_Length(&n));
                for(int j=0;j<n;++j){
                    ComPtr<IUIAutomationElement> item;check(all->GetElement(j,&item));
                    BSTR name{};if(FAILED(item->get_CurrentName(&name)))continue;
                    Str title=name?name:L"";SysFreeString(name);
                    if(!title.ends_with(suffix))continue;
                    printf("Live row %s\n",utf8(title).c_str());
                    if(click)invoke(title.c_str());
                    return title;
                }
            }
            throw std::runtime_error("No live row ending in "+utf8(suffix));
        };
        find(L"Refresh music results");
        invoke(L"Search filter, Albums");row(L" · Album",true);find(L"Copy link");
        invoke(L"Back");
        invoke(L"Search filter, Artists");row(L" · Artist",true);find(L"Copy link");invoke(L"Back");
        invoke(L"Search filter, Playlists");find(L"Search filter, Featured playlists");row(L" · Playlist");
        invoke(L"Search filter, Community playlists");row(L" · Playlist");
        invoke(L"Search filter, Videos");row(L" · Video");
        invoke(L"Search filter, Songs");row(L" · Song",true);find(L"Pause");
        invoke(L"Song options");invoke(L"Song radio");find(L"Song options");find(L"Copy link");
        invoke(L"Back");invoke(L"Song options");invoke(L"Related music");find(L"Song options");invoke(L"Back");
        invoke(L"Song options");invoke(L"Play next");
        invoke(L"Play queue");invoke(L"Move down");
        invoke(L"Shuffle");invoke(L"Shuffle");invoke(L"Repeat off");find(L"Repeat all");
        puts("Live catalog UI and queue actions passed. Playback is tested independently.");
    }else{
    invoke(L"Library");invoke(L"Albums");invoke(L"Diagnostics");
    // The album may already be open when the next scan batch arrives.
    // Check the collection itself as well as the queue built from it.
    find(L"Pulse · Test");find(L"Sweep · Test");invoke(L"Play all");
    drag(L"Expand Up next",0,-396);checkPinnedQueue();
    invoke(L"Queue, Sweep · Test");Sleep(420);checkPinnedQueue();
    invoke(L"Queue, Pulse · Test");Sleep(420);checkPinnedQueue();
    drag(L"Collapse Up next",0,422);find(L"Seek");
    find(L"Volume");expectHidden(L"Volume panel");expectHidden(L"Open equalizer");expectHidden(L"Unmute");
    slider(L"Volume",.64);slider(L"Volume",.04);slider(L"Volume",0);
    find(L"Pause");slider(L"Seek",24);invoke(L"Pause");invoke(L"Next song");
    invoke(L"Lyrics");invoke(toolsLabel);invoke(L"Lyrics list");
    find(L"Pause on cover");invoke(L"Lyrics list settings");invoke(L"Classic");
    find(L"Add 50 ms");invoke(L"Add 50 ms");invoke(L"Subtract 50 ms");
    invoke(L"Remix");Sleep(500);invoke(L"Studio");invoke(L"All songs");invoke(L"Jazz");invoke(L"Show curve");slider(L"1k Hz",-3);
    slider(L"Speed",130);invoke(L"Keep pitch");slider(L"Bass boost",4);
    invoke(L"Turn equalizer off");invoke(L"Show bands");slider(L"Speed",85);slider(L"Speed",100);
    scrollBy(250);
    slider(L"Clarity",31);slider(L"Ambience",25);slider(L"Surround",47);slider(L"Dynamic Boost",22);
    expectHidden(L"Crossfade");expectHidden(L"Beat mix");
    invoke(L"Studio");invoke(L"Reset");invoke(L"Library");Sleep(520);
    invoke(L"Play queue");invoke(L"Move down");drag(L"Drag to reorder",0,136);invoke(L"Home");
    drag(L"Control center",0,317);find(L"Close control center");
    invoke(L"Album colours");invoke(L"Album colours");
    invoke(L"Settings");find(L"Reduce motion");
    find(L"Sign in to YouTube Music");find(L"Manage accounts");
    invoke(L"Back");find(L"Close control center");drag(L"Collapse control center",0,-308);
    drag(L"Open navigation drawer",330,0);find(L"Close drawer");invoke(L"Music tuner");
    invoke(L"Radio artist, Test");invoke(L"Focused");invoke(L"Create radio");find(L"Play all");
    invoke(L"Library");Sleep(360);
    drag(L"Recent pages",0,-289);find(L"Done");
    drag(L"Open Library",490,0);find(L"Close Test radio");
    drag(L"Open Test radio",-490,0);PostMessageW(hwnd,WM_KEYDOWN,VK_LEFT,1);Sleep(420);
    invoke(L"Open Test radio");Sleep(370);find(L"Play all");
    drag(L"Recent pages",399,0);find(L"Folders");
    drag(L"Recent pages",-399,0);find(L"Play all");invoke(L"Home");
    invoke(L"Open navigation drawer");invoke(L"Settings");invoke(L"Light");invoke(L"Dark");invoke(L"System");invoke(L"Home");
    invoke(L"Search music");
    for(wchar_t ch:View(L"Pulse"))PostMessageW(hwnd,WM_CHAR,ch,0);
    find(L"Pulse");
    auto editor=FindWindowExW(hwnd,nullptr,L"RICHEDIT50W",nullptr);
    if(!editor)throw std::runtime_error("Native text services missing");
    PostMessageW(editor,WM_KEYDOWN,VK_RETURN,1);
    find(L"Pulse · Test");
    invoke(L"Search in Library");find(L"Sort");find(L"Pulse · Test");find(L"Song options");
    invoke(L"Clear search");
    for(wchar_t ch:View(L"Sweep"))PostMessageW(hwnd,WM_CHAR,ch,0);
    find(L"Sweep");
    editor=FindWindowExW(hwnd,nullptr,L"RICHEDIT50W",nullptr);
    if(!editor)throw std::runtime_error("Library search text service missing");
    PostMessageW(editor,WM_KEYDOWN,VK_RETURN,1);
    find(L"Sweep · Test");find(L"Sort");
    invoke(L"Search in YouTube Music");find(L"Search filter, All");find(L"Sweep · Test");
    invoke(L"Clear search");
    invoke(L"Dismiss search");
    invoke(L"Home");invoke(L"Minimize player");Sleep(620);invoke(L"Open player");Sleep(650);
    invoke(L"Expand artwork");Sleep(600);invoke(L"Collapse player");Sleep(600);
    invoke(L"Pause");
    }
    if(!reset)PostMessageW(hwnd,WM_CLOSE,0,0);
    close.hwnd=nullptr;
    if(catalogActions||catalogClose){
        // A stale key behind WM_CLOSE must not alter the accepted cursor
        // or cancel the pending operation on the now hidden window.
        PostMessageW(hwnd,WM_KEYDOWN,VK_MEDIA_NEXT_TRACK,1);
        PostMessageW(hwnd,WM_CLOSE,0,0);
    }
    if(WaitForSingleObject(process,pulse||responsiveness||collections||mixed||largeRoom?28000:6500)!=WAIT_OBJECT_0)throw std::runtime_error("Close timed out");
    if(pulse&&!pulseRepair){
        Store reader;reader.open(profile);
        auto prefs=reader.resume().settings;
        auto folder=profile/L"Songs"/L"fixture";
        auto id=stableId(L"osu-library:"+lower((folder/L"test.wav").wstring()));
        if(prefs.at(L"osuActive")!=L"1"||prefs.at(L"osuLastSong")!=std::to_wstring(id)||
           prefs.at(L"osuMap:"+std::to_wstring(id))!=std::to_wstring(stableId((folder/L"Hard.osu").wstring()))||
           prefs.at(L"osuSort")!=L"1"||prefs.at(L"osuGroup")!=L"3"||prefs.at(L"osuMode")!=L"1")
            throw std::runtime_error("Last osu! song, difficulty or dropdowns were lost");
        for(auto& [key,value]:prefs)if(value.contains(L"unsavedkeyword"))
            throw std::runtime_error("osu! search keyword persisted");
    }
    if(reset){
        for(auto file:{L"lyrics",L"cache",L"catalog-cache.db",L"room.123.bgra",L"google.dat",
                       L"ytm-session.dat",L"YouTubeMusic.WebView2",L"library.db-wal",L"library.db-shm"})
            if(fs::exists(profile/file))throw std::runtime_error("Reset retained "+utf8(file));
        if(readText(profile/L"original.wav")!=L"fixture"||readText(profile/L"notes.txt")!=L"fixture")
            throw std::runtime_error("Reset damaged unrelated files");
        auto previous=profile/L"old";
        {Store old;old.open(previous);old.save({{L"theme",L"1"}});}
        Store fresh;fresh.open(profile,previous);
        auto state=fresh.read();
        if(!state.tracks.empty()||!state.settings.empty()||!state.lists.empty()||!state.queue.empty())
            throw std::runtime_error("Reset did not restore a fresh library");
    }
    if(lyricList||settingsPage){
        Store reader;reader.open(profile);
        auto settings=reader.resume().settings;
        if(settingsPage&&(!fs::is_regular_file(profile/L"start-in-tray")||
            settings.at(L"closeToTray")!=L"1"||settings.at(L"playOnStartup")!=L"1"))
            throw std::runtime_error("Startup preferences did not persist");
        if(settings.at(L"lyricTheme")!=L"1"||settings.at(L"panelLyrics")!=(lyricList?L"1":L"0"))
            throw std::runtime_error("Lyrics list and panel preferences did not persist independently");
        if(settings.at(L"lyricSource")!=(lyricList?L"auto":L"files")||
           (lyricList&&(settings.at(L"lyricSource."+std::to_wstring(stableId(L"Song 01")))!=L"files"||
                        settings.at(L"lyricApi")!=origin->base+L"/lyrics/{title}")))
            throw std::runtime_error("Lyrics source preferences did not persist independently");
    }
    if(catalogClose){
        Store reader;reader.open(profile);auto data=reader.read();
        auto size=originalQueue.size();
        if(data.queue.size()!=size*2||data.settings.at(L"cursor")!=L"0"||
           data.settings.at(L"resumeTrack")!=std::to_wstring(data.queue.front())||
           data.settings.at(L"shuffle")!=L"1"||
           !std::equal(originalQueue.begin(),originalQueue.end(),data.queue.begin()+1))
            throw std::runtime_error("Close lost the shuffle, appended block or resume point");
        std::wistringstream saved(data.settings.at(L"originalOrder"));
        auto restored=originalQueue;
        auto anchor=std::ranges::find(restored,data.queue.front());
        if(anchor==restored.end())throw std::runtime_error("Missing shuffle anchor");
        restored.insert(anchor+1,originalQueue.begin(),originalQueue.end());
        for(auto expected:restored){
            Id id{};
            if(!(saved>>id)||id!=expected)throw std::runtime_error("Incomplete original order on close");
        }
        Id extra{};
        if(saved>>extra)throw std::runtime_error("Extra original rows on close");
        data.queue.erase(data.queue.begin()+1,data.queue.begin()+1+size);
        std::sort(data.queue.begin(),data.queue.end());
        std::sort(originalQueue.begin(),originalQueue.end());
        if(data.queue!=originalQueue)throw std::runtime_error("Close lost a shuffled occurrence");
        puts("Immediate close preserved the shuffle, ordered append, duplicates and resume point.");
    }
    if(catalogActions){
        Store reader;reader.open(profile);auto data=reader.read();
        auto last=std::ranges::find(data.tracks,remoteId(22499),&Track::id);
        if(data.queue!=originalQueue)
            throw std::runtime_error(std::format("Catalog close saved {} rows, expected {}",data.queue.size(),originalQueue.size()));
        auto added=std::ranges::find(data.tracks,remoteId(2499),&Track::id);
        if(data.settings.at(L"cursor")!=L"2"||added==data.tracks.end()||added->credits.size()!=3||
           last==data.tracks.end()||last->credits.size()!=3||last->album.empty())
            throw std::runtime_error("Missing station metadata or selected occurrence");
        puts("Catalog artist, preview batch edits, shuffle, duplicate selection and immediate close passed.");
        auto metrics=nlohmann::json::parse(utf8(readText(exeDir()/L"catalog-actions.json")));
        if(metrics.at("catalogBatches").get<unsigned>()<9||metrics.at("batchSamples").get<unsigned>()==0)
            throw std::runtime_error("Missing deferred catalog work");
        printf("Catalog preparation p50 %.2f p95 %.2f max %.2f ms, shared slice p95 %.3f max %.3f ms\n",
               metrics.at("catalogReadyP50").get<double>(),metrics.at("catalogReadyP95").get<double>(),
               metrics.at("catalogReadyMax").get<double>(),metrics.at("batchP95").get<double>(),
               metrics.at("batchMax").get<double>());
        auto& slow=metrics.at("slowestCommand");
        printf("Catalog commands p95 %.4f ms max %.4f ms (type %u), input to present p95 %.3f ms\n",
               metrics.at("commandP95").get<double>(),slow.at("ms").get<double>(),slow.at("type").get<unsigned>(),
               metrics.at("inputToPresentP95").get<double>());
    }
    if(mixed){
        Store reader;reader.open(profile);
        auto data=reader.read();
        if(data.queue!=originalQueue||data.tracks.size()!=30004||data.lists.contains(L"Temporary")||
           data.lists.at(L"Keep")!=Ids{remoteId(2),remoteId(2),remoteId(3)}||
           std::ranges::any_of(data.tracks,[](const Track& t){return t.plays||t.last;}))
            throw std::runtime_error("Mixed library lost retained songs, duplicates or history state");
        auto metrics=nlohmann::json::parse(utf8(readText(exeDir()/L"mixed-metrics.json")));
        auto& worst=metrics.at("slowestCommand");
        printf("Mixed commands p95 %.4f ms, max %.4f ms (type %u), input to present p95 %.3f ms\n",
               metrics.at("commandP95").get<double>(),worst.at("ms").get<double>(),
               worst.at("type").get<unsigned>(),metrics.at("inputToPresentP95").get<double>());
    }
    if(collections){
        Store reader;reader.open(profile);
        auto data=reader.read();
        Ids order(originalQueue.rbegin(),originalQueue.rend());
        if(data.queue!=order||data.settings.at(L"cursor")!=L"2")
            throw std::runtime_error("Collection playback lost an occurrence or selected another row");
        auto replayed=order[2];
        order.insert(order.begin()+1,999999);
        if(data.lists.at(L"Large list")!=order||data.tracks.size()!=30000||
           std::ranges::any_of(data.tracks,[&](const Track& t){
               return t.id==replayed?t.plays!=1||!t.last:t.plays||t.last;
           }))
            throw std::runtime_error("History reset changed a playlist or left play counts");
        auto metrics=nlohmann::json::parse(utf8(readText(exeDir()/L"collection-metrics.json")));
        auto& worst=metrics.at("slowestCommand");
        printf("30k collection commands %u, p95 %.4f ms, max %.4f ms (type %u op %u)\n",
               metrics.at("commandSamples").get<unsigned>(),metrics.at("commandP95").get<double>(),
               worst.at("ms").get<double>(),worst.at("type").get<unsigned>(),worst.at("operation").get<unsigned>());
    }
    if(microphone){
        auto metrics=nlohmann::json::parse(utf8(readText(exeDir()/L"mic-metrics.json")));
        if(metrics.at("micDisableSamples")!=2)throw std::runtime_error("Expected two live microphone disable commands");
        if(metrics.contains("micDisableFrames")){
            if(metrics.at("micDisableFrames")!=2||metrics.at("micDisableInputToPresentMax").get<double>()<=0)
                throw std::runtime_error("Missing presented frames for live microphone disable");
            printf("Disable local microphone input to present max %.3f ms\n",metrics.at("micDisableInputToPresentMax").get<double>());
        }
        printf("Disable local microphone command max %.4f ms, command p95 %.4f ms across %u actions\n",
            metrics.at("micDisableMax").get<double>(),metrics.at("commandP95").get<double>(),
            metrics.at("commandSamples").get<unsigned>());
    }
    if(largeRoom){
        Store reader;reader.open(profile);
        auto data=reader.read();
        if(data.queue!=originalQueue||data.settings.at(L"cursor")!=(roomListener?L"3":roomCollections?L"4":L"5")||
           (roomListener&&data.settings.at(L"position")!=L"17000"))
            throw std::runtime_error("Leaving the large room or jumping in the lobby lost the local order");
        if(roomCollections){
            if(data.lists.at(L"Sparse")!=sparse||data.tracks.size()!=30000+2*(lan::maxCollection-1)+1||
               !std::ranges::contains(data.tracks,remoteId(400000),&Track::id)||
               std::stod(data.settings.at(L"marks"+std::to_wstring(remoteId(400000))))!=15.)
                throw std::runtime_error("A borrowed bookmark, the playlist or a saved batch was lost");
            auto metrics=nlohmann::json::parse(utf8(readText(exeDir()/L"room-collection-metrics.json")));
            printf("Room commands p95 %.4f ms, max %.4f ms, input to present p95 %.3f ms\n",
                   metrics.at("commandP95").get<double>(),metrics.at("slowestCommand").at("ms").get<double>(),
                   metrics.at("inputToPresentP95").get<double>());
        }
        if(roomListener&&std::ranges::any_of(data.settings,[](auto& item){return item.first.starts_with(L"marks");}))
            throw std::runtime_error("A host-only bookmark leaked into the local library");
    }
    if(responsiveness){
        Store reader;reader.open(profile);
        auto data=reader.read();
        Ids saved;std::wistringstream order(data.settings.at(L"originalOrder"));
        for(Id id;order>>id;)saved.push_back(id);
        Ids playlist(originalQueue.rbegin(),originalQueue.rend());
        std::swap(playlist[0],playlist[1]);
        if(data.lists.at(L"Large list")!=playlist)throw std::runtime_error("A playlist move changed other rows");
        if(saved!=originalQueue||data.queue==originalQueue||data.queue.size()!=originalQueue.size()||
           !std::equal(originalQueue.begin(),originalQueue.begin()+4,data.queue.begin())||
           data.settings.at(L"cursor")!=L"3"||data.settings.at(L"shuffle")!=L"1"||
           data.settings.at(L"repeat")!=L"1"||data.settings.at(L"muted")!=L"1"||
           !data.settings.at(L"marks10").empty()||data.settings.at(L"marks30009")!=L"5.00 "||
           std::stod(data.settings.at(L"marks11"))!=17.)
            throw std::runtime_error("Large queue lost its original order, current occurrence or preferences");
        std::sort(data.queue.begin(),data.queue.end());std::sort(originalQueue.begin(),originalQueue.end());
        if(data.queue!=originalQueue)throw std::runtime_error("Shuffle lost or duplicated songs");
        auto metrics=nlohmann::json::parse(utf8(readText(exeDir()/L"response-metrics.json")));
        auto ms=[&](const char* key){return metrics.at(key).get<double>();};
        printf("%.0f input samples, input to present p95/p99 %.2f/%.2f ms, draw p95/p99 %.2f/%.2f ms\n",
            ms("responseSamples"),ms("inputToPresentP95"),ms("inputToPresentP99"),ms("drawP95"),ms("drawP99"));
        if(metrics.contains("slowestResponse")){
            auto& worst=metrics.at("slowestResponse");
            printf("Before draw/draw/submit p95 %.2f/%.2f/%.2f ms, slowest frame %.2f/%.2f/%.2f ms\n",
                ms("inputToDrawP95"),ms("inputDrawP95"),ms("inputSubmitP95"),
                worst.at("beforeDraw").get<double>(),worst.at("draw").get<double>(),worst.at("submit").get<double>());
        }
        if(ms("responseSamples")<10)throw std::runtime_error("Insufficient frames with input");
        if(metrics.contains("prepareEditorMs")){
            printf("Idle editor %.3f ms, first Add a song command %.3f ms\n",ms("prepareEditorMs"),ms("firstComposeMs"));
            if(ms("prepareEditorMs")<=0||ms("firstComposeMs")<=0)
                throw std::runtime_error("Missed idle editor preparation or first Compose");
        }
        if(metrics.contains("commandSamples")){
            auto& worstCommand=metrics.at("slowestCommand");
            if(ms("commandSamples")<30)throw std::runtime_error("Insufficient instrumented controls");
            if(metrics.contains("commandsByControl")){
                unsigned counted=0,frames=0;
                for(auto& control:metrics.at("commandsByControl")){
                    auto commands=control.at("samples").get<unsigned>();
                    counted+=commands;
                    if(!control.contains("singleCommandFrames"))continue;
                    auto n=control.at("singleCommandFrames").get<unsigned>();
                    auto maximum=control.at("inputToPresentMax").get<double>();
                    if(n>commands||(n!=0)!=(maximum>0)||control.at("inputToPresentP95").get<double>()>maximum||
                       control.at("bufferWaitMax").get<double>()>maximum)
                        throw std::runtime_error("Invalid per-control frame attribution");
                    frames+=n;
                }
                if(metrics.contains("micDisableFrames")&&(frames<10||frames>ms("responseSamples")))
                    throw std::runtime_error("Missing or double-counted control frames");
                if(counted!=ms("commandSamples"))throw std::runtime_error("Incomplete control timings");
            }
            printf("%.0f commands, p95/p99 %.4f/%.4f ms, worst type %u op %u at %.4f ms, EndDraw/Present p95 %.2f/%.2f ms\n",
                ms("commandSamples"),ms("commandP95"),ms("commandP99"),worstCommand.at("type").get<unsigned>(),
                worstCommand.at("operation").get<unsigned>(),worstCommand.at("ms").get<double>(),ms("inputEndDrawP95"),ms("inputPresentP95"));
        }
    }
    if(listening){
        Store reader;reader.open(profile);
        auto data=reader.read();
        bool shape=false,name=false;
        for(auto& [k,v]:data.settings)if(k.starts_with(L"room.")){
            shape|=k.ends_with(L".shape")&&v==L"3";
            name|=k.ends_with(L".name")&&v==roomName;
        }
        if(!shape||!name||data.queue.size()!=36||data.settings.at(L"cursor")!=L"1")
            throw std::runtime_error("The local queue or room profile did not survive");
    }
    DWORD code=1;GetExitCodeProcess(process,&code);
    if(startup){
        Store reader;reader.open(profile);
        auto state=reader.resume();
        if(state.track.id!=11||state.track.plays!=2||state.settings.at(L"cursor")!=L"3"||
           state.settings.at(L"shuffle")!=L"1"||_wtoi(state.settings.at(L"position").c_str())<42500)
            throw std::runtime_error("Resume lost the queue position or counted a speculative play");
        auto data=reader.read();
        if(data.queue!=Ids{11,12,11,13}||data.settings.at(L"originalOrder")!=L"11 11 12 13 "||
           std::stod(data.settings.at(L"marks11"))!=17.5)throw std::runtime_error("Incomplete queue or bookmarks");
        auto metrics=nlohmann::json::parse(utf8(readText(exeDir()/L"startup-metrics.json")));
        auto ms=[&](const char* key){return metrics.at(key).get<double>();};
        printf("First frame %.1f ms, index %.1f ms, Play to signal %.1f ms, estimated output %.1f ms\n",
            ms("firstPresentMs"),ms("indexReadyMs"),ms("playToAudioMs"),ms("estimatedPlayToOutputMs"));
        if(ms("playButtonMs")<=0||ms("launchToAudioMs")<=ms("playRequestMs")||ms("playToAudioMs")<=0||
           ms("estimatedPlayToOutputMs")<ms("playToAudioMs")||ms("audioFrames")<=0)
            throw std::runtime_error("Missing onset signal from the output callback");
    }
    if(compactRemix){
        Store reader;reader.open(profile);
        auto state=reader.read();
        RemixParams defaults;
        if(!decodeMix(state.settings.at(L"studio"),defaults)||defaults!=studioPreset(9)||
           state.versions.size()!=1||state.versions.front().pinned)
            throw std::runtime_error("The shared version was lost or pinned to the song");
    }
    if(firstDeck){
        Store reader;reader.open(profile);
        if(reader.read().queue!=Ids{stableId(L"First deck")})
            throw std::runtime_error("The first deck must load paused with a single queue entry");
    }
    if(emptyStudio){
        Store reader;reader.open(profile);
        auto state=reader.resume();
        RemixParams saved,expected=combineStudio(studioPreset(1),studioPreset(2),PresetPart::FxAndSpeed);
        expected.intensity=65;
        if(state.track.id||!decodeMix(state.settings.at(L"studio"),saved)||saved!=expected)
            throw std::runtime_error("Studio lost the shared mix with an empty library");
    }
    if(settingsPage){
        Store reader;reader.open(profile);
        auto state=reader.resume();
        if(state.settings[L"deviceMirror"]!=(YADA_FULL?L"1":L"")||!state.settings[L"deviceAux"].empty())
            throw std::runtime_error("Audio device settings did not persist");
        if(state.settings[L"glassDim"]!=L"37")
            throw std::runtime_error("Liquid Glass dimming did not persist after leaving Settings");
        RemixParams migrated;
        if(!decodeMix(state.settings.at(L"studio"),migrated)||!migrated.ownTone||
           !migrated.eq.enabled||migrated.eq.preset!=-1||migrated.eq.bands[5]!=-3||
           migrated.bass!=2||migrated.eq.enhance[2]!=27||migrated.speed!=115||!migrated.keep)
            throw std::runtime_error("Legacy master controls were lost or changed by a song edit");
    }
    if(manyVersions){
        Store reader;reader.open(profile);
        auto rows=reader.read().versions;
        if(rows.size()!=902||rows.front().track!=stableId(L"Song 01")||
           rows.front().name!=L"Warm (901)"||rows.front().params!=studioPreset(9)||rows.front().pinned)
            throw std::runtime_error("Duplicate lost the first available name, song or sound");
    }
    if(remix){
        Store reader;reader.open(profile);
        auto state=reader.read();
        if(state.queue!=Ids{stableId(L"Song 01"),stableId(L"Song 17"),stableId(L"Song 02"),stableId(L"Song 03"),stableId(L"Song 04")}||
           state.settings.at(L"cursor")!=L"1"||state.settings.at(L"queueManualEnd")!=L"3")
            throw std::runtime_error("Loading from the DJ library lost a pending song or changed the source");
        auto song=std::ranges::find(state.versions,L"Sau nửa đêm",&Version::name);
        auto shared=std::ranges::find(state.versions,L"Shared snapshot",&Version::name);
        if(state.versions.size()!=2||song==state.versions.end()||!song->pinned||
           song->params.speed!=82||song->params.wet!=32||
           song->params.eq.bands[5]!=-4||song->params.eq.enhance[0]!=36||
           song->params.bass!=6||song->params.intensity!=75||
           shared==state.versions.end()||shared->pinned||shared->track!=song->track)
            throw std::runtime_error("Version did not survive restart");
        if(!state.settings.at(L"djKeys1").starts_with(L"1 78 90 "))
            throw std::runtime_error("Swapped DJ keys were not persisted");
        RemixParams defaults;
        if(!decodeMix(state.settings.at(L"studio"),defaults)||defaults.speed!=90||defaults.bass!=3||
           defaults.eq.preset!=1||shared->params!=defaults)
            throw std::runtime_error("Shared studio settings lost or overwritten by song version");
    }
    if(recovery){
        Store reader;reader.open(profile);
        auto state=reader.read();
        if(state.settings.at(L"cursor")!=L"3"||_wtoi(state.settings.at(L"position").c_str())<200)
            throw std::runtime_error("Minimized playback failed to advance the audio clock");
        for(auto& track:state.tracks){
            unsigned want=track.title==L"Missing"?0:1;
            if(track.plays!=want)throw std::runtime_error("Unexpected play count for "+utf8(track.title));
        }
    }
    // Sign-out also starts WebView2 to clear the selected profile. Its
    // separate runtime can hold the test directory after the player exits.
    std::error_code error;
    const auto cleanupDeadline=GetTickCount64()+((signIn||accounts)?15000:5000);
    do{
        fs::remove_all(profile,error);
        if(!error)break;
        Sleep(200);
    }while(GetTickCount64()<cleanupDeadline);
    if(error)throw fs::filesystem_error("Could not release the temporary profile",profile,error);
    printf("App exit %lu\n",code);return int(code);
}catch(const std::exception& e){puts(e.what());return 1;}
