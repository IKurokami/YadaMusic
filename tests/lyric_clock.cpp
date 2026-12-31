// SPDX-License-Identifier: GPL-3.0-only
// The default suite uses only synthetic lyrics. --live also compares a
// public recording to the ytm-rs e7ccea1 reference without shipping lyrics.
#include "lyric_source.h"
#include "ui/mini_lyrics.h"
#include "lyric_sources.h"
#include "background_work.h"
#include "audio/audio.h"
#include "innertube/youtube.h"
#include "innertube/innertube.h"
#include <bcrypt.h>
#include <array>
#include <cstdio>

using namespace pm;
namespace {
#define VERIFY(cond) do{if(!(cond))throw std::runtime_error(std::format("Line {}: {}",__LINE__,#cond));}while(false)
bool nearValue(double value,double expected){return std::abs(value-expected)<.00001;}
struct Temp {
    fs::path dir=fs::temp_directory_path()/std::format(L"YadaClock-{}-{}",GetCurrentProcessId(),GetTickCount64());
    Temp(){VERIFY(fs::create_directory(dir));}
    ~Temp(){std::error_code ec;fs::remove_all(dir,ec);}
};
std::string sha(std::string_view s){
    std::array<UCHAR,32> data{};
    check(BCryptHash(BCRYPT_SHA256_ALG_HANDLE,nullptr,0,reinterpret_cast<PUCHAR>(const_cast<char*>(s.data())),
        ULONG(s.size()),data.data(),ULONG(data.size())));
    std::string hex;
    for(auto b:data)hex+=std::format("{:02x}",b);
    return hex;
}
void offline(){
    {
        // Probe only this test thread. Verify that the worker can run
        // foreground work again even after cancellation via an exception.
        const auto thread=GetCurrentThread();
        auto memory=[&]{
            MEMORY_PRIORITY_INFORMATION value{};
            GetThreadInformation(thread,ThreadMemoryPriority,&value,sizeof(value));
            return value.MemoryPriority;
        };
        auto power=[&]{
            THREAD_POWER_THROTTLING_STATE value{THREAD_POWER_THROTTLING_CURRENT_VERSION,0,0};
            GetThreadInformation(thread,ThreadPowerThrottling,&value,sizeof(value));
            return std::pair(value.ControlMask,value.StateMask);
        };
        const auto oldMemory=memory();
        const auto oldPower=power();
        try{
            BackgroundWork scan(BackgroundWork::Kind::BulkRead);
            VERIFY(memory()<=oldMemory&&power()==oldPower);
            const auto scanMemory=memory();
            {
                BackgroundWork cleanup(BackgroundWork::Kind::Maintenance);
                VERIFY(memory()<=scanMemory);
                std::printf("Background priority %lu -> %lu, power masks %lu / %lu\n",
                    oldMemory,memory(),power().first,power().second);
            }
            VERIFY(memory()==scanMemory&&power()==oldPower);
            throw 1;
        }catch(int){}
        VERIFY(memory()==oldMemory&&power()==oldPower);
    }
    {
        Temp tmp;
        auto dir=tmp.dir/L"cache";
        cacheLyrics(dir/L"first",Str(620000,L'a'),1);
        fs::last_write_time(dir/L"first",fs::file_time_type::clock::now()-std::chrono::hours(1));
        cacheLyrics(dir/L"latest",Str(620000,L'b'),1);
        VERIFY(!fs::exists(dir/L"first")&&fs::exists(dir/L"latest"));
        cacheLyrics(dir/L"latest",Str(620000,L'c'),1);
        VERIFY(fs::file_size(dir/L"latest")==620000);
        for(int i=0;i<30;i++)cacheLyrics(dir/L"small",L"Test",1);
        VERIFY(fs::exists(dir/L"latest")&&fs::exists(dir/L"small"));
        fs::create_directory(dir/L"nested");
        trimCache(dir,0);
        VERIFY(!fs::exists(dir/L"latest")&&!fs::exists(dir/L"small")&&fs::is_directory(dir/L"nested"));
        cacheLyrics(dir/L"disabled",L"Test",0);
        VERIFY(!fs::exists(dir/L"disabled"));
    }
    LyricClock clock;
    VERIFY(clock.tick(10,true,1)==10);
    VERIFY(nearValue(clock.tick(10.01,true,1.02),10.0188));
    VERIFY(clock.tick(9.95,true,1.021)>=10.01879);
    VERIFY(clock.tick(9.95,false,1.08)==9.95&&clock.tick(9.95,true,20)==9.95);
    VERIFY(clock.tick(1.5,true,20.02)==1.5&&clock.tick(14,true,20.05)==14);
    VERIFY(nearValue(clock.tick(14.03,true,20.07,1.5),14.03));
    VERIFY(nearValue(clock.tick(14.055,true,20.09,1.25),14.055));
    VERIFY(clock.tick(60,true,21,.8)==60);
    for(int i=1;i<=100;i++)VERIFY(nearValue(clock.tick(60+i*.008,true,21+i*.01,.8),60+i*.008));
    VERIFY(nearValue(clock.tick(60.8,false,24,.8),60.8));
    // Take a high-priority TTML match over a late or early line-only
    // event. Never spread a hold over the time reserved for a second voice.
    Track t;
    t.id=81;t.path=L"ytm:a-b_cde1234";t.duration=20;
    const std::string low="data: {malformed}\r\n\r\n"
        "data: {\"provider\":\"lrclib\",\"results\":{\"synced\":\"[00:12.00]low\"}}\r\n\r\n";
    const std::string rich=R"test(event: result
data: {"provider":"golyrics","results":{"lyrics":"<tt xmlns:ttm='urn:ttm'><body><div><p begin='10.0' end='15.5'><span begin='12.978' end='14.576'>Mây</span> <span ttm:role='x-bg'><span begin='13.2' end='13.5'>xa</span></span></p><p begin='14.3' end='18'><span begin='14.3' end='14.9'>a 🌟🌟</span> <span begin='17.1' end='17.4'>êm</span></p></div></body></tt>"}}

)test";
    auto l=parseLyricStream(low+rich+low,t);
    VERIFY(l.timed&&l.wordTimed()&&l.ttml&&l.source==L"Better Lyrics"&&l.lines.size()==2);
    VERIFY(lyricRank(l)==0&&lyricRank(parseLyricStream(low,t))==9);
    using S=LyricSource;
    auto bini=R"test(data: {"provider":"binimum","results":{"lyrics":"[00:02]Bini test"}}

)test";
    VERIFY(parseLyricStream(rich+low,t,S::Lrclib).source==L"LRCLIB");
    VERIFY(parseLyricStream(rich+low+bini,t,S::Bini).source==L"BiniLyrics");
    VERIFY(parseLyricStream(rich+low,t,S::Bini).lines.empty());
    VERIFY(parseLyricStream(rich+low,t,S::Legato).lines.empty());
    VERIFY(lyricSourceAvailable(S::YouTube,&t,false)&&!lyricSourceAvailable(S::Unison,&t,false));
    VERIFY(lyricSourceAvailable(S::Files,&t,false)&&!lyricSourceAvailable(S::Embedded,&t,true));
    for(size_t i=0;i<std::size(lyricSources);++i)
        VERIFY(lyricSourceFromKey(lyricSources[i].key)==S(i));
    VERIFY(lyricSourceFromKey(L"retired")==S::Auto);
    Track local;local.path=L"C:\\Test\\sample.flac";local.title=L"Test / ? #";local.artist=L"Đ & {album}";local.duration=42.9;
    VERIFY(lyricSourceAvailable(S::Unison,&local,true)&&!lyricSourceAvailable(S::YouTube,&local,true));
    VERIFY(!lyricSourceAvailable(S::Portato,&local,true)&&!lyricSourceAvailable(S::Custom,&local,false));
    auto url=lyricApiUrl(L"https://example.org/text/{artist}/{title}?seconds={duration}",local);
    VERIFY(url==L"https://example.org/text/%C4%90%20%26%20%7Balbum%7D/Test%20%2F%20%3F%20%23?seconds=43");
    VERIFY(lyricApiUrl(L"https://example.org/v/{videoId}",t)==L"https://example.org/v/a-b_cde1234");
    VERIFY(lyricApiUrl(L"http://127.0.0.1:9999/{title}",local).starts_with(L"http://127.0.0.1:9999/"));
    for(auto pattern:{L"http://example.org/{title}",L"https://{artist}.example.org/{title}",
                      L"https://example.org/{path}",L"https://example.org/?missing={artist}",
                      L"https://name:key@example.org/{title}",L"https://example.org/{title}\r\nBad",
                      L"https://example.org/{title}/{other}",L"https://example.org/{title}#frag"})
        VERIFY(lyricApiUrl(pattern,local).empty());
    auto ovh=parseLyricResponse(R"({"lyrics":"Test one\nTest two"})",local,S::Ovh);
    VERIFY(ovh.lines.size()==2&&!ovh.timed&&ovh.source==L"Lyrics.ovh");
    auto custom=parseLyricResponse(R"({"data":{"plainLyrics":"Test","syncedLyrics":"[00:02.12]Matched"}})",local,S::Custom);
    VERIFY(custom.timed&&custom.source==L"Custom API"&&custom.index(2.13)==0);
    VERIFY(parseLyricResponse("[00:01]One",local,S::Custom).timed);
    VERIFY(parseLyricResponse("<html>Not lyrics</html>",local,S::Custom).lines.empty());
    VERIFY(parseLyricResponse(R"({"error":"missing"})",local,S::Ovh).lines.empty());
    VERIFY(parseLyricResponse("[]",local,S::Ovh).lines.empty());
    VERIFY(parseLyricResponse("[ ]",local,S::Custom).lines.empty());
    VERIFY(parseLyricResponse("{bad",local,S::Custom).lines.empty());
    VERIFY(nearValue(l.lead(),.15)&&nearValue(l.lines[0].time,12.978)&&nearValue(l.lines[0].end,14.576));
    VERIFY(l.playhead(12.827).active==-1&&l.playhead(12.828).active==0&&l.at(12.828).active==-1);
    VERIFY(l.playhead(12.778,50).active==0&&l.playhead(12.828,-50).active==-1);
    auto& a=l.lines[0];auto& b=l.lines[1];
    VERIFY(a.tokens.size()==2&&a.tokens[1].backing&&!a.tokens[0].backing);
    VERIFY(nearValue(a.tokens[0].end,14.576)&&nearValue(a.tokens[1].end,13.5));
    std::vector<LyricCue> fallback;
    auto duet=miniKaraoke(a,13.35,fallback);
    VERIFY(duet.tokens.data()==a.tokens.data()&&fallback.empty());
    VERIFY(duet.ink(a.tokens[0]).visible()&&duet.ink(a.tokens[1]).visible());
    VERIFY(!a.karaoke(13.199).ink(a.tokens[1]).visible());
    auto half=duet.ink(a.tokens[1]);
    VERIFY(nearValue(half.solid,.4)&&nearValue(half.edge,.5)&&nearValue(half.opacity,1));
    VERIFY(!duet.glyph(3,1).visible()&&duet.glyph(4,1).visible()&&!duet.glyph(5,1).visible());
    VERIFY(l.playhead(14.18).active==1&&l.playhead(14.18).overlapping==0&&l.at(14.576).overlapping==-1);
    VERIFY(b.tokens.size()==3&&nearValue(b.tokens[0].end,14.5)&&b.tokens[1].last-b.tokens[1].first==4);
    VERIFY(nearValue(b.end,17.4)&&l.at(15.).active==-1&&nearValue(l.at(15.).nextVocal,17.1));
    VERIFY(l.at(17.1).active==1&&l.at(17.4).active==-1);
    auto shortRest=parseLyrics(L"[00:02]<00:02>Mây<00:03>\n[00:04]<00:04>xa<00:05>\n[00:14]Qua");
    VERIFY(shortRest.at(3.4).active==-1&&shortRest.at(3.4).displayed==0);
    VERIFY(shortRest.at(5.02).displayed==1&&shortRest.at(5.05).displayed==-1);
    VERIFY(nearValue(shortRest.lines[0].tokens[0].end,3.)&&nearValue(shortRest.lines[0].visibleUntil,4.));
    VERIFY(l.playhead(12.828).active==0); // Seek back across the duet.
    auto line=parseLyrics(L"[00:10]Mây trôi êm\n[00:28]Test");
    VERIFY(line.lines.size()==2&&!line.wordTimed()&&nearValue(line.lead(),.115));
    auto& initial=line.lines.front();
    VERIFY(initial.tokens.size()==3&&nearValue(initial.tokens[1].start,10.05)&&nearValue(initial.tokens[2].start,10.1));
    VERIFY(line.playhead(9.885).active==0&&line.playhead(9.884).active==-1&&line.at(18).active==-1);
    VERIFY(nearValue(initial.karaoke(10.165).ink(initial.tokens[0]).opacity,.802403));
    VERIFY(!initial.karaoke(10.01).ink(initial.tokens[1]).visible()&&initial.karaoke(10.435).ink(initial.tokens[2]).complete());
    auto preview=miniKaraoke(initial,10.165,fallback);
    VERIFY(preview.tokens.size()==3&&nearValue(preview.tokens.front().start,10));
    VERIFY(preview.ink(preview.tokens.front()).visible()&&!preview.ink(preview.tokens[1]).visible());
    VERIFY(nearValue(preview.tokens.back().end,initial.end)&&initial.end<18);
    VERIFY(preview.tokens[1].start==preview.tokens[0].end&&preview.tokens.back().first==initial.tokens.back().first);
    VERIFY(nearValue(initial.tokens[1].start,10.05)); // Never mutate the main player's line timing.
    VERIFY(!parseLyrics(L"Plain text").timed);
    auto portato=R"test(data: {"provider":"qq","results":{"lyrics":"{\"lyrics\":\"[1200,2500]La(1200,450) la(2100,450)\"}"}}

)test";
    auto selected=parseLyricStream(low+portato+low,t);
    VERIFY(selected.rich&&selected.source==L"Portato"&&selected.lines[0].tokens.size()==2);
    VERIFY(nearValue(selected.lines[0].tokens[1].start,2.1));
    VERIFY(parseLyricStream(rich+low+portato,t,S::Portato).source==L"Portato");
    auto qrc=parseQrc(L"[1200,2500]La(1200,450) la(2100,450)",t);
    VERIFY(qrc.wordTimed()&&qrc.lines[0].tokens.size()==2&&nearValue(qrc.lines[0].end,2.55));
    auto wrapped=parseLyricStream(R"test(data: {"provider":"golyrics","results":{"lyrics":"{\"ttml\":\"<tt><body><p begin='2' end='3'><span begin='2' end='2.5'>sky</span></p></body></tt>\"}"}})test",t);
    VERIFY(wrapped.wordTimed()&&wrapped.lines.size()==1&&nearValue(wrapped.lines.front().end,2.5));
    Track shortVersion=t;shortVersion.duration=10;
    VERIFY(parseLyricStream(rich,shortVersion).lines.empty());
    VERIFY(parseLyricStream("data: {}\n\ndata: [DONE]\n",t).lines.empty());
    VERIFY(parseLyricStream(std::string(4*1024*1024+1,' '),t).lines.empty());
    Temp tmp;
    fs::create_directories(tmp.dir/L"cache");
    VERIFY(writeText(lyricPath(tmp.dir,t.id),L"[00:12.00]low"));
    VERIFY(readLyrics(t,tmp.dir).needsLookup());
    VERIFY(readPlayerLyrics(t,tmp.dir,S::Portato,true,{}).lines.empty());
    auto response=tmp.dir/L"cache"/L"vocal-a-b_cde1234.sse";
    VERIFY(writeText(response,wide(portato)));
    auto own=readPlayerLyrics(t,tmp.dir,S::Auto,true,{});
    VERIFY(own.rich&&own.source==L"Portato"&&!own.needsLookup());
    VERIFY(readPlayerLyrics(t,tmp.dir,S::Portato,true,{}).rich);
    VERIFY(readPlayerLyrics(t,tmp.dir,S::Auto,false,{}).source==L"LRCLIB");
    VERIFY(readPlayerLyrics(t,tmp.dir,S::Lrclib,true,{}).source==L"LRCLIB");
    const auto other=tmp.dir/L"other-profile";
    VERIFY(fs::create_directory(other));
    VERIFY(readPlayerLyrics(t,other,S::Auto,true,{}).lines.empty());
    fs::last_write_time(response,fs::file_time_type::clock::now()-std::chrono::hours(24*29));
    VERIFY(readPlayerLyrics(t,tmp.dir,S::Auto,true,{}).needsLookup());
    VERIFY(!fitsLyrics(parseLyrics(L"[0:0.001]a\n[0:0.002]b\n[0:0.003]c\n[0:0.004]d\n[0:0.005]e\n[0:0.006]f\n[0:0.007]g\n[0:0.008]h"),t));
    auto plain=parseLyrics(L"text only");plain.source=L"Better Lyrics";
    VERIFY(lyricRank(plain)>lyricRank(readLyrics(t,tmp.dir,S::Lrclib)));
    auto stray=parseLyrics(L"[00:01]<00:01>first<00:02>\n[00:03]second\n[00:05]third");
    stray.source=L"Better Lyrics";
    VERIFY(lyricRank(stray)>lyricRank(selected));

    VERIFY(writeText(tmp.dir/L"cache"/L"better-81.json",LR"({"ttml":"<tt><body><p begin='1' end='2'><span begin='1' end='2'>test</span></p></body></tt>"})"));
    Track direct=t;direct.title=L"Test";direct.artist=L"Fixture";
    VERIFY(syncedLyrics(direct,{},tmp.dir,8,S::Better).rich);
    VERIFY(writeText(tmp.dir/L"cache"/L"vocal-a-b_cde1234.sse",wide(rich)));
    VERIFY(betterLyrics(t,{},tmp.dir,8).wordTimed());
    VERIFY(betterLyrics(t,{},tmp.dir,8,S::Better).wordTimed());
    fs::create_directory(tmp.dir/L"lyrics");
    VERIFY(writeText(tmp.dir/L"lyrics"/L"81.lrc",L"[00:04]Keep me"));
    auto imported=readPlayerLyrics(t,tmp.dir,S::Auto,true,{});
    VERIFY(!imported.needsLookup()&&imported.lines.size()==1&&imported.lines[0].text==L"Keep me");
    std::stop_source stop;stop.request_stop();
    VERIFY(syncedLyrics(t,stop.get_token(),tmp.dir,8).lines.empty());
    VERIFY(readLyrics(t,tmp.dir,S::Auto,stop.get_token()).lines.empty());
    VERIFY(syncedLyrics(t,stop.get_token(),tmp.dir,8,S::Custom,L"https://example.org/{title}").lines.empty());
    puts("Offline: source preference, TTML, QRC, Unicode, overlap, pauses, offset, line fade and cache passed.");
}
void compare(const Lyrics& lyrics){
    VERIFY(lyrics.wordTimed()&&lyrics.source==L"Better Lyrics"&&nearValue(lyrics.lead(),.15));
    std::string times,words;
    size_t count=0,backing=0;
    for(size_t i=0;i<lyrics.lines.size();++i){
        auto& row=lyrics.lines[i];
        times+=std::format("Row {} {:.0f} {:.0f} {}\n",i,row.time*1000,row.end*1000,row.text.size());
        words+=utf8(row.text)+"\n";
        VERIFY(lyrics.playhead(row.time-.15).active==int(i));
        for(auto& word:row.tokens){
            ++count;backing+=word.backing;
            times+=std::format("Cue {} {:.0f} {:.0f} {} {}\n",i,word.start*1000,word.end*1000,int(word.backing),word.last-word.first);
            words+=utf8(View(row.text).substr(word.first,word.last-word.first))+"\n";
            auto middle=lyrics.playhead((word.start+word.end)*.5-.15);
            VERIFY(middle.active==int(i)||middle.overlapping==int(i));
            VERIFY(!row.karaoke(word.start-.001).ink(word).visible());
            auto ink=row.karaoke(middle.seconds).ink(word);
            VERIFY(nearValue(ink.solid,.4)&&nearValue(ink.edge,.5));
        }
    }
    auto timingHash=sha(times),wordHash=sha(words);
    printf("%zu vocal lines, %zu timed words (%zu backing), %.0f ms lead.\nTime SHA256 %s\nText SHA256 %s\n",
        lyrics.lines.size(),count,backing,lyrics.lead()*1000,timingHash.c_str(),wordHash.c_str());
    VERIFY(lyrics.lines.size()==33&&count==345&&backing==10);
    VERIFY(timingHash=="1909e0186422461c78889fd698181ddfb884b006d3da22d1bd203030c6493789");
    VERIFY(wordHash=="efc38d3e1396ba2b6566a42db209f6780436f6b1d53ed695ac6a81663cced417");
    VERIFY(lyrics.playhead(12.827).active==-1&&lyrics.playhead(14.426).active==-1);
    VERIFY(lyrics.playhead(14.526).displayed==0&&lyrics.playhead(14.759).displayed==1);
    VERIFY(lyrics.playhead(168.8).active==30&&lyrics.playhead(168.8).overlapping==29);
    VERIFY(!lyrics.lines.back().karaoke(190.5).ink(lyrics.lines.back().tokens.back()).visible());
    VERIFY(lyrics.playhead(192.319).active==-1&&lyrics.playhead(200.).active==-1);
}
void playback(const Lyrics& lyrics,const Track& t,const fs::path& dir){
    // Test the actual WASAPI position from a guest stream, at zero volume.
    // This is a clock comparison, not an estimate of human vocal onsets.
    auto stream=yt::connect(dir);
    VERIFY(!stream->status().signedIn());
    Audio audio(nullptr);audio.volume=0;
    audio.load({1,{},0,stream->resolver(t.path.substr(4),yt::Quality::Automatic)});
    LyricClock clock;
    std::vector<std::pair<double,int>> edges;
    for(size_t i=0;i<lyrics.lines.size();++i)
        for(auto& token:lyrics.lines[i].tokens)edges.emplace_back(token.start-.15,int(i));
    std::sort(edges.begin(),edges.end());
    unsigned underruns=0,visible=0;
    size_t next=0;
    double peak=0,at=now(),last=0;
    bool outro=false,overlap=false;
    while(audio.playing&&now()-at<t.duration+45&&SUCCEEDED(audio.error)){
        Sleep(4);
        auto position=audio.position.load();
        auto n=audio.underruns.load();
        auto shown=clock.tick(position,audio.firstAudioMs>0&&underruns==n,now());
        if(n!=underruns&&(underruns==0||n/50!=underruns/50))
            printf("Audio waiting at %.3f s, callback %u\n",position,n);
        underruns=n;
        auto cursor=lyrics.playhead(shown);
        while(next<edges.size()&&edges[next].first<=shown){
            auto [start,line]=edges[next++];
            peak=std::max(peak,std::abs(position-start));
            if(cursor.active==line||cursor.overlapping==line)++visible;
        }
        if(cursor.active==30&&cursor.overlapping==29)overlap=true;
        if(position>193&&cursor.active<0)outro=true;
        if(position>=last+30){
            printf("Clock %.3f s, %zu/%zu onsets, %u underruns\n",position,next,edges.size(),n);
            last=position;
        }
    }
    printf("Muted playback %.3f s, %u/%zu visible onsets, max clock sampling error %.1f ms, underruns %u, status %08X\n",
        audio.position.load(),visible,edges.size(),1000*peak,underruns,unsigned(audio.error.load()));
    VERIFY(SUCCEEDED(audio.error)&&audio.position>200&&audio.frames>200*Audio::rate);
    VERIFY(next==edges.size()&&visible==next&&peak<.1&&overlap&&outro);
    audio.close();
}
void live(View mode){
    auto t=test::lyricRecording();
    Temp tmp;
    auto lyrics=syncedLyrics(t,{},tmp.dir,8);
    compare(lyrics);
    VERIFY(fs::is_regular_file(tmp.dir/L"cache"/L"vocal-SDNEti5YyJU.sse"));
    auto cached=betterLyrics(t,{},tmp.dir,8);
    VERIFY(cached.wordTimed()&&cached.lines.size()==lyrics.lines.size());
    puts("SDNEti5YyJU: text and timestamps match ytm-rs. Cache reread passed.");
    if(mode==L"--play")playback(lyrics,t,tmp.dir);
#if YADA_LYRIC_EFFECTS
    if(mode==L"--render")test::verifyLitWords(t,lyrics);
#endif
}
}
int wmain(int argc,wchar_t** argv)try{
    setvbuf(stdout,nullptr,_IONBF,0);
    check(CoInitializeEx(nullptr,COINIT_MULTITHREADED));
    offline();
    if(argc>1){
        VERIFY(argc==2&&(View(argv[1])==L"--live"||View(argv[1])==L"--play"||(YADA_LYRIC_EFFECTS&&View(argv[1])==L"--render")));
        live(argv[1]);
    }
    CoUninitialize();
    return 0;
}catch(const std::exception& e){
    printf("FAIL: %s\n",e.what());
    return 1;
}
