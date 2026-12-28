#include "stream_origin.h"
#include "audio/stream.h"
#include <future>
#include <cstdio>
using namespace pm;
#define VERIFY(test) do{if(!(test)){printf("Failed line %d: %s\n",__LINE__,#test);return 1;}}while(false)
int wmain(int argc,wchar_t** argv)try{
    check(CoInitializeEx(nullptr,COINIT_MULTITHREADED));check(MFStartup(MF_VERSION));
    VERIFY(argc>=1&&argc<=3);
    std::unique_ptr<StreamOrigin> origin;
    if(argc==1)origin=std::make_unique<StreamOrigin>();
    Str base=origin?origin->base:Str(argv[1]);
    VERIFY(!Http::audioOrigin(L"https://music.youtube.com/watch?v=000"));
    VERIFY(!Http::audioOrigin(L"https://bad:secret@localhost/audio"));
    VERIFY(!Http::audioOrigin(L"http://example.com/no"));
    VERIFY(Http::audioOrigin(L"https://music.example.com/p"));
    if(origin){
        StreamLease lease;
        lease.seconds=20;
        lease.segments={{0,base+L"/cooldown.m4a"},{10,base+L"/audio.m4a"}};
        HlsWindow window(std::move(lease),{},{});
        Sleep(80); // Give a premature fetch of the wrong segment time to fail.
        VERIFY(window.segmentStart(1)==10&&window.duration()==20);
        VERIFY(window.readSegment(1).size()==origin->firstSize());
        VERIFY(origin->cooldownRequests==0);
    }
    if(base.starts_with(L"https://")){
        auto stats=std::make_shared<TransferStats>();double begin=now();
        StreamWindow w(base,{},stats);
        std::array<char,8192> buffer{};
        VERIFY(w.read(0,buffer)==buffer.size());
        printf("first 8 KiB %.1f ms, size %llu, fetched %llu, requests %llu\n",(now()-begin)*1000,w.size(),stats->bytes.load(),stats->requests.load());
        VERIFY(w.read(w.size()/2,buffer)==buffer.size());
        printf("midpoint %.1f ms, fetched %llu, peak %llu\n",(now()-begin)*1000,stats->bytes.load(),stats->peakBytes.load());
        w.cancel();
        Audio engine(nullptr);engine.volume=0;
        begin=now();engine.load({70,base});
        for(int i=0;i<2400&&SUCCEEDED(engine.error)&&!engine.frames;i++)Sleep(10);
        printf("first WASAPI frames %.1f ms (%.1f s duration), error %08x\n",(now()-begin)*1000,engine.duration.load(),unsigned(engine.error.load()));
        VERIFY(engine.frames>0);
        Sleep(2500);
        engine.load({70,base},{},engine.duration.load()*.6);
        auto start=engine.position.load();
        for(int i=0;i<1600&&engine.position<=start+.05&&SUCCEEDED(engine.error);i++)Sleep(10);
        Sleep(700);
        printf("seek %.2f -> %.2f s, underruns %u\n",start,engine.position.load(),engine.underruns.load());
        VERIFY(SUCCEEDED(engine.error)&&engine.position>start+.3);
        if(argc==3){
            VERIFY(Http::audioOrigin(argv[2]));
            auto previous=engine.underruns.load();
            engine.load({70,base},{71,argv[2]},std::max(0.,engine.duration.load()-5.));
            for(int i=0;i<2100&&SUCCEEDED(engine.error)&&(engine.current!=71||engine.position<.35);++i)Sleep(10);
            printf("HTTPS handoff id %llu, %.2f s, prepared %u, transitions %u, underruns %u\n",
                 engine.current.load(),engine.position.load(),engine.prepared.load(),engine.transitions.load(),
                 engine.underruns.load()-previous);
            VERIFY(SUCCEEDED(engine.error)&&engine.current==71&&engine.position>=.35&&engine.prepared==1);
            VERIFY(engine.transitions==1&&engine.underruns==previous&&engine.playing);
        }
        engine.close();return 0;
    }
    for(auto suffix:{L"/interrupt",L"/whole",L"/transient"}){
        if(!origin&&View(suffix)==L"/transient")continue;
        auto stats=std::make_shared<TransferStats>();
        StreamWindow w(base+suffix,{},stats);
        constexpr uint64_t length=251*37000;
        VERIFY(w.size()==length);
        std::vector<char> dst(77517);
        for(uint64_t off:{0ull,20ull,170005ull,7000010ull,144458ull,length-55ull,length}){
            size_t count=w.read(off,dst);
            VERIFY(count==std::min<uint64_t>(dst.size(),length-off));
            for(size_t i=0;i<count;i++)VERIFY(static_cast<unsigned char>(dst[i])==(i+off)%251);
        }
        VERIFY(stats->peakBytes<=StreamWindow::maxBytes);
        if(View(suffix)!=L"/whole")VERIFY(stats->retries>=1&&stats->bytes<length);
        printf("%ls: bytes %llu, peak %llu, requests %llu, retries %llu\n",suffix,stats->bytes.load(),
            stats->peakBytes.load(),stats->requests.load(),stats->retries.load());
    }
    for(auto suffix:{L"/bad",L"/expired",L"/busy",L"/changed"}){
        if(!origin&&(View(suffix)==L"/busy"||View(suffix)==L"/changed"))continue;
        auto stats=std::make_shared<TransferStats>();
        bool rejected=false;
        try{
            StreamWindow bad(base+suffix,{},stats);bad.size();
            std::array<char,120> data;bad.read(70000,data);
        }catch(MediaError){rejected=true;}
        VERIFY(rejected&&!stats->retries);
    }
    if(origin){
        StreamLease lease{base+L"/audio.m4a",L"mp4",origin->firstSize(),now()+1};
        std::atomic<unsigned> renewals{};
        auto renew=[&](std::stop_token){
            ++renewals;auto renewed=lease;renewed.expires=now()+60;return renewed;
        };
        {
            StreamWindow audio(lease,renew,{});
            std::array<char,64> data;VERIFY(audio.read(0,data)==data.size()&&renewals==1);
            VERIFY(audio.size()==origin->firstSize());
        }
        auto changed=[&](std::stop_token st){auto fresh=renew(st);fresh.format=L"other";return fresh;};
        bool refused=false;
        try{StreamWindow mismatch(lease,changed,{});mismatch.size();}
        catch(MediaError e){refused=e.code==MF_E_INVALID_FILE_FORMAT;}
        VERIFY(refused&&renewals==2);
        lease.expires=now()+60;
        lease.buffer=newStreamCache();
        auto sharedStats=std::make_shared<TransferStats>();
        std::array<char,4096> header,copy;
        {
            StreamWindow first(lease,renew,{},sharedStats);
            VERIFY(first.read(0,header)==header.size());
            StreamWindow parallel(lease,renew,{},sharedStats);
            VERIFY(parallel.read(0,copy)==copy.size()&&header==copy);
        }
        auto before=sharedStats->requests.load();
        {
            StreamWindow reopened(lease,renew,{},sharedStats);
            VERIFY(reopened.read(0,copy)==copy.size()&&header==copy);
        }
        VERIFY(sharedStats->requests==before);
        printf("Reopened decoder read cached header without a new request\n");
        lease.buffer=newStreamCache();
        lease.url=base+L"/expired";
        refused=false;
        auto deniedStats=std::make_shared<TransferStats>();
        for(int i=0;i<3;i++){
            refused=false;
            try{StreamWindow denied(lease,renew,{},deniedStats);denied.size();}
            catch(MediaError e){refused=e.code==E_ACCESSDENIED;}
            VERIFY(refused&&renewals==2);
        }
        VERIFY(deniedStats->requests==1&&deniedStats->retries==0);
        printf("Three opens of denied lease made just one HTTP request\n");
        // A service may supply another playable lease after expiry. Seek
        // and initial prime must recover at the requested media time.
        std::atomic<unsigned> resolves{},invalidated{};
        std::atomic<double> resumed{};
        Source resume{90,{},0,[&](std::stop_token){
            ++resolves;
            StreamLease result{base+(invalidated?L"/audio.m4a":L"/expired"),L"mp4",origin->firstSize(),now()+60};
            result.onRefused=[&]{++invalidated;};
            return result;
        }};
        Audio audio(nullptr);audio.volume=0;
        audio.load(resume,{},22.45);
        for(int i=0;i<400&&audio.position<22.60&&SUCCEEDED(audio.error);++i)Sleep(10);
        printf("Replacement lease at %.3f s, %u resolves, %u invalidations\n",
               audio.position.load(),resolves.load(),invalidated.load());
        VERIFY(audio.position>=22.60&&audio.position<23.5&&SUCCEEDED(audio.error));
        VERIFY(resolves==2&&invalidated==1);
        // Never repeat a normal denial. Repeated expiry is bounded too.
        for(bool renewable:{false,true}){
            resolves=invalidated=0;
            audio.load({91,{},0,[&,renewable](std::stop_token){
                ++resolves;
                StreamLease result{base+L"/expired",L"mp4",origin->firstSize(),now()+60};
                if(renewable)result.onRefused=[&]{++invalidated;};
                return result;
            }});
            for(int i=0;i<300&&SUCCEEDED(audio.error);++i)Sleep(10);
            VERIFY(audio.error==E_ACCESSDENIED&&resolves==(renewable?2u:1u));
            VERIFY(invalidated==(renewable?2u:0u));
        }
        // Expiry while a verse is playing must keep the audible stream and
        // clock moving together while a slow provider replaces the lease.
        resolves=invalidated=0;
        auto misses=audio.underruns.load();
        Source phrase{92,{},0,[&](std::stop_token stop){
            ++resolves;
            if(invalidated){
                for(int i=0;i<85&&!stop.stop_requested();++i)Sleep(10);
                resumed=audio.position.load();
            }
            StreamLease s{base+(invalidated?L"/audio.m4a":L"/temporary.m4a"),L"mp4",origin->firstSize(),now()+60};
            s.onRefused=[&]{++invalidated;};
            return s;
        }};
        audio.load(phrase);
        for(int i=0;i<300&&audio.position<.65&&SUCCEEDED(audio.error);++i)Sleep(10);
        VERIFY(audio.position>=.65);
        origin->expired=true;
        auto timeout=now()+15.;
        while(now()<timeout&&(!resumed||audio.position<resumed+2.6)&&SUCCEEDED(audio.error))Sleep(10);
        printf("Mid-song replacement at %.3f s, now %.3f s, underruns %u\n",
               resumed.load(),audio.position.load(),audio.underruns.load()-misses);
        VERIFY(resolves==2&&invalidated==1&&resumed>.65&&audio.position>=resumed+2.6);
        VERIFY(audio.underruns==misses&&audio.playing&&SUCCEEDED(audio.error));
        // A full reserve and a stopped output must not block a different
        // queue selection or leak the old song's queued samples into it.
        audio.pause(true);
        Sleep(150);
        auto switched=now();
        audio.load({93,base+L"/next.m4a"}, {}, 1.25);
        for(int i=0;i<200&&audio.position<1.38&&SUCCEEDED(audio.error);++i)Sleep(10);
        printf("Paused stream switch: %.1f ms to first audio, now %.3f s\n",audio.firstAudioMs.load(),audio.position.load());
        VERIFY(audio.current==93&&audio.position>=1.38&&audio.position<2&&audio.firstAudioMs>0);
        VERIFY(audio.playing&&SUCCEEDED(audio.error)&&now()-switched<1.5);
        audio.close();
        origin->audioBytes=0;origin->nextBytes=0;
    }
    std::stop_source stop;
    auto cancelled=std::async(std::launch::async,[&]{
        try{StreamWindow w(base+L"/stall",stop.get_token());w.size();return false;}
        catch(MediaError e){return e.code==E_ABORT;}
    });
    Sleep(160);auto time=now();stop.request_stop();VERIFY(cancelled.get());VERIFY(now()-time<.45);
    printf("cancel %.2f ms\n",(now()-time)*1000);
    {
        std::atomic<bool> opened{},pending{},abandoned{};
        Audio engine(nullptr);engine.volume=0;
        Source track{42,base+L"/audio.m4a"};track.remix={42,8};
        auto begin=now();
        engine.load(track);
        for(int i=0;i<400&&!engine.frames&&SUCCEEDED(engine.error);i++)Sleep(10);
        printf("time to first audio %.1f ms, status %08x\n",(now()-begin)*1000,unsigned(engine.error.load()));
        VERIFY(engine.frames>0&&engine.duration>60);
        if(origin){
            printf("at first WASAPI frames: %llu of %zu bytes sent\n",origin->audioBytes.load(),origin->firstSize());
            VERIFY(origin->audioBytes>0&&origin->audioBytes<origin->firstSize());
        }
        for(double v:{22.,8.,65.,37.}){engine.load(track,{},v);Sleep(45);}
        for(int i=0;i<400&&engine.position<=37.2&&SUCCEEDED(engine.error);i++)Sleep(10);
        printf("after seeks %.2f s, underruns %u\n",engine.position.load(),engine.underruns.load());
        VERIFY(engine.position>37.2&&engine.position<40&&SUCCEEDED(engine.error));
        if(origin){
            // A live rate change reuses the decoder and its range window.
            auto serial=engine.generation.load();
            Effects fx;fx.studio=studioPreset(2);
            engine.update(fx);
#ifdef YADA_AUDIO_ONLY
            // Lite ignores studio presets while continuing the same stream.
            const double before=engine.position;
            for(int i=0;i<200&&engine.position<before+.15;++i)Sleep(10);
            VERIFY(engine.position>=before+.15&&engine.playbackRate==1.&&engine.generation==serial&&engine.current==track.id);
#else
            for(int i=0;i<200&&engine.playbackRate!=1.25;++i)Sleep(10);
            VERIFY(engine.playbackRate==1.25&&engine.generation==serial&&engine.current==track.id);
            auto draft=track.remix;draft.choice={presetParams(1),true,true};
            engine.remix(draft);
            auto awaitRate=[&](double value){
                for(int i=0;i<200&&std::abs(engine.playbackRate-value)>.001;++i)Sleep(10);
                return std::abs(engine.playbackRate-value)<.001&&engine.generation==serial;
            };
            VERIFY(awaitRate(.85));
            draft.compare=true;engine.remix(draft);VERIFY(awaitRate(1.)); // Compare bypasses both scopes.
            draft.compare=false;engine.remix(draft);VERIFY(awaitRate(.85));
            draft.token=9;draft.choice.params.speed=150;engine.remix(draft);Sleep(220);
            VERIFY(awaitRate(.85));
#endif
            engine.update({});
            Source first{42,{},0,[&](std::stop_token){
                return StreamLease{base+L"/audio.m4a",L"mp4",origin->firstSize(),now()+60};
            }};
            Source second{43,{},0,[&](std::stop_token){
                return StreamLease{base+L"/next.m4a",L"mp4",origin->nextSize(),now()+60};
            }};
            auto duration=engine.duration.load();
            auto underruns=engine.underruns.load();
            engine.load(first,second,duration-2.5);
            for(int i=0;i<180&&engine.playing&&!origin->nextBytes&&SUCCEEDED(engine.error);++i)Sleep(10);
            VERIFY(origin->nextBytes&&engine.current==42);
            for(int i=0;i<600&&SUCCEEDED(engine.error)&&(engine.current!=43||engine.position<.25);++i)Sleep(10);
            printf("stream handoff id %llu, %.2f s, prepared %u, transitions %u, underruns %u\n",engine.current.load(),
                engine.position.load(),engine.prepared.load(),engine.transitions.load(),engine.underruns.load()-underruns);
            VERIFY(engine.current==43&&engine.position>.2&&engine.prepared==1&&engine.transitions==1);
            VERIFY(engine.underruns==underruns&&SUCCEEDED(engine.error)&&engine.playing);
            // Seeking into the final second can let the decoder reach EOF
            // before a valid next stream has finished opening. A late start
            // is allowed here, dropping the queued song is not.
            Source late{44,{},0,[&](std::stop_token token){
                for(int i=0;i<120&&!token.stop_requested();++i)Sleep(10);
                if(token.stop_requested())throw MediaError{E_ABORT};
                opened=true;
                return StreamLease{base+L"/next.m4a",L"mp4",origin->nextSize(),now()+60};
            }};
            engine.load(first,late,duration-.85);
            for(int i=0;i<480&&engine.playing&&SUCCEEDED(engine.error)&&(engine.current!=44||engine.position<.25);++i)Sleep(10);
            printf("Late queue handoff id %llu, %.2f s, opened %d, prepared %u, transitions %u\n",
                   engine.current.load(),engine.position.load(),int(opened.load()),engine.prepared.load(),engine.transitions.load());
            VERIFY(opened&&engine.current==44&&engine.position>=.2&&engine.position<2);
            VERIFY(engine.prepared==2&&engine.transitions==2&&SUCCEEDED(engine.error)&&engine.playing);
            // Editing the open queue while the producer is waiting at EOF
            // must wake it, cancel the superseded track and play the new one.
            Source removed{45,{},0,[&](std::stop_token token)->StreamLease{
                pending=true;
                for(int i=0;i<500&&!token.stop_requested();++i)Sleep(10);
                abandoned=token.stop_requested();
                throw MediaError{E_ABORT};
            }};
            engine.load(first,removed,duration-.8);
            for(int i=0;i<300&&(!pending||engine.position<duration-.19);++i)Sleep(10);
            VERIFY(pending&&!abandoned&&engine.current==42);
            engine.setNext(42,second);
            for(int i=0;i<300&&engine.playing&&(engine.current!=43||engine.position<.25);++i)Sleep(10);
            VERIFY(abandoned&&engine.current==43&&engine.position>.2&&engine.position<2);
            VERIFY(engine.prepared==3&&engine.transitions==3&&SUCCEEDED(engine.error)&&engine.playing);
            // An interrupted prefetch must still hand off exactly once,
            // even without a window to handle a natural EOF message.
            std::atomic<int> fetches{};
            Source delayed{46,{},0,[&](std::stop_token token)->StreamLease{
                if(++fetches==1)throw MediaError{HRESULT_FROM_WIN32(ERROR_CONNECTION_ABORTED)};
                return second.resolve(token);
            }};
            engine.load(first,delayed,duration-1.6);
            for(int i=0;i<500&&engine.playing&&(engine.current!=46||engine.position<.25);++i)Sleep(10);
            VERIFY(fetches==2&&engine.current==46&&engine.position>.2&&engine.position<2);
            VERIFY(engine.prepared==4&&engine.transitions==4&&SUCCEEDED(engine.error)&&engine.playing);
            // Replacing an entry during the delay cancels the retry.
            fetches=0;
            engine.load(first,delayed,duration-1.6);
            for(int i=0;i<250&&engine.playing&&!fetches;++i)Sleep(10);
            VERIFY(fetches==1);
            engine.setNext(42,second);
            for(int i=0;i<500&&engine.playing&&(engine.current!=43||engine.position<.25);++i)Sleep(10);
            VERIFY(fetches==1&&engine.current==43&&engine.position>.2&&engine.position<2);
            VERIFY(engine.prepared==5&&engine.transitions==5&&SUCCEEDED(engine.error)&&engine.playing);
            // Never retry a refusal in the background or replace the song
            // currently being heard with a prefetch error.
            fetches=0;
            Source rejected{47,{},0,[&](std::stop_token)->StreamLease{
                ++fetches;throw MediaError{E_ACCESSDENIED};
            }};
            engine.load(first,rejected,duration-1.2);
            for(int i=0;i<400&&engine.playing;++i)Sleep(10);
            VERIFY(fetches==1&&engine.current==42&&!engine.playing&&SUCCEEDED(engine.error));
            VERIFY(engine.prepared==5&&engine.transitions==5);
            std::atomic<int> opens{};
            auto openFirst=first.resolve,openSecond=second.resolve;
            first.resolve=[&](auto token){++opens;return openFirst(token);};
            second.resolve=[&](auto token){++opens;return openSecond(token);};
            first.remix={42,21,{presetParams(1),true}};
            second.remix={43,22,{presetParams(2),true}};
            fx={};engine.update(fx);
            engine.load(first,second,duration-2.);
            for(int i=0;i<100&&opens<2;i++)Sleep(10);
            VERIFY(opens==2);
            second.remix.choice.params.speed=130;
            engine.setNext(42,second);
            for(int i=0;i<500&&engine.current==42;++i){VERIFY(!engine.transition);Sleep(10);}
            VERIFY(opens==2&&engine.current==43&&engine.position<.3);
#ifdef YADA_AUDIO_ONLY
            VERIFY(engine.playbackRate==1.);
#else
            VERIFY(engine.playbackRate==1.30);
#endif
            puts("Prefetch retry, queue replacement and terminal refusal passed");
        }
        engine.close();
    }
    MFShutdown();CoUninitialize();return 0;
}catch(MediaError e){printf("Media error %08X\n",unsigned(e.code));return 1;}
catch(std::exception& e){puts(e.what());return 1;}
