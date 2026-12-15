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
        origin->audioBytes=0;
    }
    std::stop_source stop;
    auto cancelled=std::async(std::launch::async,[&]{
        try{StreamWindow w(base+L"/stall",stop.get_token());w.size();return false;}
        catch(MediaError e){return e.code==E_ABORT;}
    });
    Sleep(160);auto time=now();stop.request_stop();VERIFY(cancelled.get());VERIFY(now()-time<.45);
    printf("cancel %.2f ms\n",(now()-time)*1000);
    {
        Audio engine(nullptr);engine.volume=0;
        Source track{42,base+L"/audio.m4a"};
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
        }
        engine.close();
    }
    MFShutdown();CoUninitialize();return 0;
}catch(MediaError e){printf("Media error %08X\n",unsigned(e.code));return 1;}
catch(std::exception& e){puts(e.what());return 1;}
