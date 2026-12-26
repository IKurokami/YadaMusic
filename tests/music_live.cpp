// Opt-in live probes. --account restores the app's grant for read-only checks.
// Exit 2 means the requested direct playback was unavailable, never a pass.
#include "innertube/youtube.h"
#include "innertube/innertube.h"
#include "audio/decoder.h"
#include "library.h"
#include "online.h"
#include <cstdio>
#include <shlobj.h>
#include <set>
#include <psapi.h>
using namespace pm;
using namespace pm::yt;
namespace {
void require(bool ok,const char* why){
    if(!ok)throw std::runtime_error(why);
}
void report(const Result& r,double start){
    std::set<Kind> types;
    for(auto& row:r.rows){require(row.valid()&&!row.title.empty(),"Invalid catalog entry");types.insert(row.kind);}
    printf("%zu entries, %zu types, next=%d in %.1f ms",r.rows.size(),types.size(),int(!r.more.empty()),(now()-start)*1000.);
    if(!r.rows.empty())printf(" | %s / %s",utf8(r.rows.front().title).c_str(),utf8(r.rows.front().artist).c_str());
    printf("\n");
    for(auto& shelf:r.shelves){
        require(shelf.first+shelf.count<=r.rows.size(),"Bad shelf range");
        printf("    %s (%zu)\n",utf8(shelf.title).c_str(),shelf.count);
    }
}
struct Temp {
    fs::path dir=fs::temp_directory_path()/std::format(L"YadaMusic-Live-{}-{}",GetCurrentProcessId(),GetTickCount64());
    Temp(){if(!fs::create_directory(dir))throw std::runtime_error("Unable to create test directory");}
    ~Temp(){std::error_code ec;fs::remove_all(dir,ec);}
};
void sample(const char* mode){
    auto cpu=[](){
        FILETIME c{},e{},k{},u{};
        require(GetProcessTimes(GetCurrentProcess(),&c,&e,&k,&u)!=0,"No process times");
        auto ticks=[](FILETIME t){return (uint64_t(t.dwHighDateTime)<<32)|t.dwLowDateTime;};
        return (ticks(k)+ticks(u))*1.e-7;
    };
    auto start=now(),before=cpu();
    Sleep(8000);
    double used=cpu()-before,duration=now()-start;
    PROCESS_MEMORY_COUNTERS_EX pm{};pm.cb=sizeof(pm);
    require(GetProcessMemoryInfo(GetCurrentProcess(),reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pm),sizeof(pm))!=0,"No memory counters");
    printf("%s %.2fs, CPU %.2f%% of one core, working set %.2f MiB, private %.2f MiB\n",
           mode,duration,100.*used/duration,pm.WorkingSetSize/1048576.,pm.PrivateUsage/1048576.);
}
int playback(YouTubeMusic& provider,const Entry& a,const Entry& b,bool personal=false,bool through=false,bool remix=false){
    auto first=provider.resolver(a.id,Quality::Automatic);
    auto second=[resolve=provider.resolver(b.id,Quality::Automatic)](std::stop_token stop)mutable{
        auto start=now();
        try{
            auto lease=resolve(stop);
            printf("Next track resolved in %.1f ms, %u bps\n",(now()-start)*1000.,lease.bitrate);
            return lease;
        }catch(const MediaError& e){
            printf("Next track unavailable after %.1f ms, status=%08X, cancelled=%d\n",
                   (now()-start)*1000.,unsigned(e.code),stop.stop_requested());
            throw;
        }
    };
    sample("Idle");
    printf("Requesting InnerTube audio for %s\n",personal?"liked track":utf8(a.title).c_str());
    Audio engine(nullptr);engine.volume=0;
    Source one{101,{},0,first},two{102,{},0,second};
    auto wait=[&](auto good,double timeout=24.){
        auto end=now()+timeout;
        while(!good()&&now()<end&&engine.playing&&SUCCEEDED(engine.error))Sleep(10);
        printf("WASAPI frames=%lld position=%.2f underruns=%u status=%08X\n",engine.frames.load(),
            engine.position.load(),engine.underruns.load(),unsigned(engine.error.load()));
        if(!good())printf("Playing=%d, primed=%u, transitions=%u\n",
            engine.playing.load(),engine.prepared.load(),engine.transitions.load());
        require(good()&&SUCCEEDED(engine.error),"Playback did not reach the requested state");
    };
    if(remix){
        one.remix={101,1,{presetParams(1),true}};
        two.remix={102,2,{presetParams(2),true}};
        Effects fx;fx.beatMix=true;fx.fade=1;engine.update(fx);
    }
    engine.load(one,two);
    wait([&]{return engine.frames.load()>20000&&engine.rms>.0001f&&engine.duration>5;});
    printf("First WASAPI frames %.1f ms; RMS %.5f\n",engine.firstAudioMs.load(),engine.rms.load());
    if(remix){
        require(std::abs(engine.playbackRate-.85)<.001,"Missing Slowed preset");
        auto original=one.remix;original.compare=true;
        engine.remix(original);wait([&]{return engine.playbackRate==1.;});
        engine.remix(one.remix);wait([&]{return std::abs(engine.playbackRate-.85)<.001;});
    }
    sample("Playback");
    require(engine.position>3&&SUCCEEDED(engine.error),"Playback interrupted");
    double d=engine.duration;
    if(!through){
        engine.load(one,two,d*.5);wait([&]{return engine.position>d*.5+.3;});
        engine.load(one,two,d-3);
    }
    wait([&]{return engine.current==two.id&&engine.position>.2;},through?d+24.:24.);
    require(engine.transitions==1&&engine.transitionGapMs>=0&&engine.rms>.00001f,"Missing second audio");
    if(remix)require(engine.playbackRate==1.25&&engine.position>1.,"Incoming Nightcore overlap missing");
    printf("Handoff gap %.2f ms\n",engine.transitionGapMs.load());
    engine.close();return 0;
}
int run(int argc,wchar_t** argv){
    require(argc>=2,"Use --search, --catalog, --play, --lyrics or --resolve with an optional search term, --next title or --row n");
    View command=argv[1];
    if(command==L"--account"){
        PWSTR dir=nullptr;
        check(SHGetKnownFolderPath(FOLDERID_LocalAppData,KF_FLAG_DEFAULT,nullptr,&dir));
        auto folder=fs::path(dir)/L"YadaMusic";CoTaskMemFree(dir);
        auto begin=now();auto profile=connect(folder);
        profile->apply({Action::Restore},{});
        require(profile->status().signedIn(),"No active Google account");
        printf("Google account restored in %.2f ms\n",(now()-begin)*1000.);
        bool ok=true;
        auto probe=[&](const char* what,Query q){
            try{
                auto start=now();auto result=profile->get(q,{});printf("%.1f ms ",1000*(now()-start));
                printf("%s: %zu rows, %zu shelves, %d continuation\n",what,result.rows.size(),result.shelves.size(),!result.more.empty());
                return result;
            }catch(const std::exception& e){printf("%s: %s\n",what,e.what());ok=false;return Result{};}
        };
        auto home=probe("Home",{Page::Discover});
        require(home.notice.empty(),"Account shelf request failed");
        if(argc>2&&View(argv[2])==L"--station"){
            auto page=home;
            for(int depth=0;depth<5;++depth){
                for(auto& shelf:page.shelves){
                    std::map<Kind,size_t> counts;
                    for(size_t i=0;i<shelf.count;++i)++counts[page.rows.at(shelf.first+i).kind];
                    printf("  shelf %zu (%s) more=%d:",shelf.count,utf8(shelf.title).c_str(),shelf.more.valid());
                    for(auto [kind,count]:counts)printf(" %d=%zu",int(kind),count);
                    puts("");
                }
                if(page.more.empty()||depth==4)break;
                page=probe("More home",{Page::Discover,{},{},page.more});
            }
            auto it=std::ranges::find(home.rows,Kind::Song,&Entry::kind);
            if(it==home.rows.end())it=std::ranges::find_if(home.rows,[](auto& e){return e.track();});
            require(it!=home.rows.end(),"No tracks on Home");
            Query q{Page::Radio,{},*it};
            auto station=probe("Radio",q);
            for(auto& chip:station.chips)
                printf("  %s selected=%d video=%d playlist=%d params=%zu\n",utf8(chip.label).c_str(),
                    chip.selected,!chip.command.video.empty(),!chip.command.playlist.empty(),chip.command.params.size());
            auto filter=std::ranges::find(station.chips,false,&RadioChip::selected);
            require(filter!=station.chips.end(),"No alternative station filters");
            q.tuning=filter->command;
            auto tuned=probe("Filtered",q);
            require(!tuned.rows.empty(),"Empty tuned station");
            for(auto& chip:tuned.chips)if(chip.selected)printf("  selected %s\n",utf8(chip.label).c_str());
            if(!tuned.more.empty()){
                q.token=tuned.more;
                require(!probe("Filtered continuation",q).rows.empty(),"No continuation tracks");
            }
            auto lyrics=parseLyrics(profile->lyrics(it->id,{}));
            printf("Home track lyrics: %zu lines, timed=%d\n",lyrics.lines.size(),lyrics.timed);
            return ok?0:1;
        }
        {
            auto lists=probe("Playlists",{Page::MyPlaylists});
            require(std::ranges::all_of(lists.rows,[](const auto& item){
                return item.kind==Kind::Playlist&&(item.id!=L"LM"||!item.editable);
            }),"Unexpected account playlist entry");
            if(!lists.rows.empty()){
                Query list{Page::Details,{},lists.rows.front()};
                auto contents=probe("Playlist contents",list);
                if(!contents.more.empty()){
                    list.token=contents.more;
                    probe("Playlist continuation",list);
                }
            }
            probe("Song library",{Page::Library});
            auto liked=probe("Liked music",{Page::Likes});
            require(std::ranges::all_of(liked.rows,[](const auto& row){return row.track();}),
                    "A non-track appeared in Liked Music");
            if(argc>2&&(View(argv[2])==L"--liked-radio"||View(argv[2])==L"--liked-play")){
                require(!liked.rows.empty(),"Need a liked track to test song radio");
                auto& seed=liked.rows.front();
                auto station=probe("Liked song radio",{Page::Radio,{},seed});
                require(std::ranges::any_of(station.rows,[&](const auto& row){return row.track()&&row.valid()&&row.id!=seed.id;}),
                        "The liked song did not return a recommendation");
            }
            if(argc>2&&View(argv[2])==L"--liked-play"){
                require(liked.rows.size()>=2,"Need at least two liked tracks");
                playback(*profile,liked.rows[0],liked.rows[1],true);
            }
            probe("Subscriptions",{Page::Subscriptions});
        }
        Query test{Page::Search,L"Cartoon On and On NCS"};test.filter=Filter::Songs;
        auto results=probe("Search",test);
        require(results.rows.size()>=2,"Missing matches");
        if(argc>2&&View(argv[2])==L"--play")playback(*profile,results.rows[0],results.rows[1]);
        return ok&&!home.rows.empty()?0:1;
    }
    require(command==L"--search"||command==L"--catalog"||command==L"--play"||command==L"--lyrics"||command==L"--artists"||command==L"--resolve"||command==L"--shelves","Unknown test");
    Str term=argc>2?argv[2]:L"Daft Punk";
    Temp profile;
    auto begin=now();auto client=connect(profile.dir);
    printf("Cold backend init %.2f ms\n",(now()-begin)*1000.);
    require(!client->status().signedIn(),"Expected an anonymous session");
    auto get=[&](const char* msg,Query q){
        printf("%s: ",msg);fflush(stdout);
        auto started=now();auto result=client->get(q,{});
        report(result,started);return result;
    };
    if(command==L"--shelves"){
        // Only public browse metadata. Exercise the actual links, including
        // the server's artist-specific filter for singles and EPs.
        auto checkLinks=[&](const Result& page,View prefix){
            require(!page.rows.empty(),"Empty catalog page");
            size_t found=0;
            for(auto& group:page.shelves){
                if(!group.more.valid()||!group.more.id.starts_with(prefix))continue;
                auto full=get(utf8(group.title).c_str(),{Page::Details,{},group.more});
                require(!full.rows.empty(),"Empty shelf destination");
                ++found;
            }
            require(found>0,"Missing browse link");
        };
        checkLinks(get("New releases",{Page::Releases}),L"FEmusic_new_releases");
        Query query{Page::Search,term};
        query.filter=Filter::Artists;
        auto artists=get("Artists",query);
        auto artist=std::ranges::find(artists.rows,Kind::Channel,&Entry::kind);
        require(artist!=artists.rows.end(),"Artist not found");
        checkLinks(get("Discography",{Page::Details,{},*artist}),L"MPAD");
        return 0;
    }
    Query search{Page::Search,term};search.filter=Filter::Songs;
    auto songs=get("Songs",search);
    require(songs.rows.size()>=2&&songs.rows.front().track(),"Expected at least two songs");
    if(command==L"--artists"){
        for(auto& row:songs.rows)if(row.credits.size()>=2){
            printf("Track %s (%s), %zu credits\n",utf8(row.title).c_str(),utf8(row.id).c_str(),row.credits.size());
            std::set<Str> ids;
            for(auto& credit:row.credits){
                Entry artist{Kind::Channel,credit.channel,credit.name};
                require(artist.valid()&&ids.insert(artist.id).second,"Invalid or duplicated artist");
                auto page=get("Artist details",{Page::Details,{},artist});
                printf("  %s  ->  %s  [%s]\n",utf8(credit.name).c_str(),utf8(page.title).c_str(),utf8(artist.id).c_str());
                require(!page.rows.empty(),"Empty artist page");
                if(ids.size()>=4)break;
            }
            return 0;
        }
        throw std::runtime_error("No shared track in these results");
    }
    if(command==L"--lyrics"){
        size_t row=0;
        bool timings=false;
        for(int i=3;i<argc;++i){
            if(View(argv[i])==L"--row"&&i+1<argc)row=size_t(_wtoi(argv[++i]));
            else if(View(argv[i])==L"--timings")timings=true;
            else throw std::runtime_error("Unknown lyrics option");
        }
        require(row<songs.rows.size(),"Invalid song index");
        auto& item=songs.rows[row];
        Track t;
        t.artist=item.artist;t.title=item.title;t.album=item.album;t.duration=item.seconds;t.path=L"ytm:"+item.id;
        printf("Recording %s, %s / %s, album %s, %.2f s\n",utf8(item.id).c_str(),utf8(t.title).c_str(),
            utf8(t.artist).c_str(),utf8(t.album).c_str(),t.duration);
        auto lines=syncedLyrics(t,{});
        if(!lines.timed){
            auto original=parseLyrics(client->lyrics(item.id,{}));
            original.source=L"YouTube Music";
            if(lyricRank(original)<lyricRank(lines))lines=std::move(original);
        }
        if(lines.timed&&!lines.lines.empty()){
            size_t total=0,backing=0;
            for(size_t i=0;i<lines.lines.size();++i){
                auto& line=lines.lines[i];
                if(timings)printf("Row %zu %.0f %.0f %zu\n",i,line.time*1000,line.end*1000,line.text.size());
                for(auto& cue:line.tokens){
                    ++total;backing+=cue.backing;
                    if(timings)printf("Cue %zu %.0f %.0f %d %zu\n",i,cue.start*1000,cue.end*1000,cue.backing,cue.last-cue.first);
                }
            }
            printf("Source %s, %zu vocal lines, %zu tokens (%zu backing), lead %.0f ms, %.3f to %.3f s\n",
                utf8(lines.source).c_str(),lines.lines.size(),total,backing,lines.lead()*1000,lines.lines.front().time,lines.lines.back().end);
        }
        return !lines.timed||lines.lines.empty()?2:0;
    }
    if(command==L"--play"||command==L"--resolve"){
        auto reportPlayer=[&]{
            auto s=client->stats();
            printf("Player replies=%llu ad timelines=%llu audio formats=%llu direct URLs=%llu ciphered formats=%llu\n",
                s.playerReplies,s.adTimelines,s.audioFormats,s.directFormats,s.cipheredFormats);
        };
        try{
            if(command==L"--play"){
                auto next=songs.rows[1];
                bool through=false,remix=false;
                for(int i=3;i<argc;++i){
                    auto arg=View(argv[i]);
                    if(arg==L"--through")through=true;
                    else if(arg==L"--remix")remix=true;
                    else if(arg==L"--next"&&i+1<argc){
                        Query q{Page::Search,argv[++i]};q.filter=Filter::Songs;
                        auto found=get("Next song",q);
                        require(!found.rows.empty()&&found.rows.front().track(),"Missing next track");
                        next=found.rows.front();
                    }else throw std::runtime_error("Unknown playback option");
                }
                require(!songs.rows.front().same(next),"Two distinct guest tracks required");
                auto code=playback(*client,songs.rows[0],next,false,through,remix);reportPlayer();return code;
            }
            int row=argc>4&&View(argv[3])==L"--row"?_wtoi(argv[4])-1:0;
            require(row>=0&&size_t(row)<songs.rows.size(),"Bad result number");
            printf("Resolve result %d: %s / %s\n",row+1,utf8(songs.rows[row].title).c_str(),utf8(songs.rows[row].artist).c_str());
            auto resolve=client->resolver(songs.rows[row].id,Quality::Automatic);
            auto lease=resolve({});
            auto count=client->stats().requests;
            auto warm=resolve({});
            require(client->stats().requests==count&&lease.format==warm.format&&lease.expires>now(),"Warm lease invalid");
            reportPlayer();
            printf("Direct format offered: %u bps, %llu bytes\n",lease.bitrate,lease.bytes);return 0;
        }catch(...){reportPlayer();throw;}
    }
    auto totals=client->stats();auto warm=get("Cached search",search);
    require(client->stats().requests==totals.requests&&warm.rows[0].same(songs.rows[0]),"Memory cache miss");
    if(!songs.more.empty()){
        search.token=songs.more;auto more=get("Song continuation",search);
        require(!more.rows.empty()&&!more.rows[0].same(songs.rows[0]),"No new songs on continuation");
        search.token.clear();
    }
    auto choices=client->suggestions(term,{});
    printf("Suggestions: %zu terms, %zu matches\n",choices.terms.size(),choices.matches.size());
    require(!choices.terms.empty(),"No suggestions");
    auto all=get("Combined search",{Page::Search,term});require(!all.rows.empty(),"Empty search");
    for(auto [name,filter,kind]:{std::tuple{"Artists",Filter::Artists,Kind::Channel},{"Albums",Filter::Albums,Kind::Album},
                                   {"Videos",Filter::Videos,Kind::Video},{"Playlists",Filter::Playlists,Kind::Playlist},
                                   {"Community",Filter::Community,Kind::Playlist}}){
        search.filter=filter;
        auto page=get(name,search);
        auto item=std::ranges::find(page.rows,kind,&Entry::kind);
        require(item!=page.rows.end(),"Missing requested entry type");
        if(command!=L"--search"&&kind!=Kind::Video){
            auto details=get("Details",{Page::Details,{},*item});
            require(!details.rows.empty(),"Empty details");
        }
    }
    if(command==L"--search"){
        auto info=client->stats();
        printf("Search network: requests=%llu HTTP body=%llu decoded=%llu reused=%llu memory hits=%llu retries=%llu\n",
            info.requests,info.transferred,info.bytes,info.reused,info.memoryHits,info.retries);
        require(info.transferred>0,"libcurl did not report response bytes");
        return 0;
    }
    auto home=get("Home",{Page::Discover});require(!home.rows.empty(),"Empty home");
    if(!home.more.empty())get("Home continuation",{Page::Discover,{},{},home.more});
    for(auto [name,p]:{std::pair{"Explore",Page::Explore},{"Charts",Page::Trending},{"Releases",Page::Releases},{"Moods",Page::Moods}}){
        auto r=get(name,{p});require(!r.rows.empty(),"Empty browse");
        if(p==Page::Moods)require(!get("Mood collection",{Page::Details,{},r.rows.front()}).rows.empty(),"Empty collection");
    }
    auto seed=songs.rows.front();
    auto link=yt::parseLink(seed.link());
    require(link.has_value(),"Invalid song URL");
    auto linked=get("Linked track",{Page::Details,{},*link});
    require(linked.rows.size()==1&&linked.rows.front().id==seed.id,"Link changed the selected track");
    auto panel=get("Radio",{Page::Radio,{},seed});
    require(!panel.rows.empty(),"Missing radio queue");
    if(!panel.more.empty())get("Radio continuation",{Page::Radio,{},seed,panel.more});
    require(!get("Related",{Page::Related,{},seed}).rows.empty(),"No related songs");
    {
        auto text=client->lyrics(seed.id,{});
        printf("Lyrics: %zu UTF-16 units\n",text.size());
    }
    require(!seed.image.empty(),"No artwork in results");
    auto image=client->artwork(seed.image,{});require(!image.empty(),"Empty artwork");
    printf("Cover: %zu bytes\n",image.size());
    auto count=client->stats();
    printf("Requests=%llu response bytes=%llu memory hits=%llu retries=%llu\n",count.requests,count.bytes,count.memoryHits,count.retries);
    client.reset();auto restart=connect(profile.dir);
    auto restored=restart->get({Page::Discover},{});
    require(!restored.rows.empty()&&restart->stats().diskHits==1,"Cold disk cache miss");
    if(!restored.more.empty()){
        auto extra=restart->get({Page::Discover,{},{},restored.more},{});
        require(!extra.rows.empty(),"Empty Home continuation after restart");
        printf("Home after restart: %zu entries plus %zu more\n",restored.rows.size(),extra.rows.size());
    }
    return 0;
}
}
int wmain(int argc,wchar_t** argv){
    setvbuf(stdout,nullptr,_IONBF,0);
    CoInitializeEx(nullptr,COINIT_MULTITHREADED);
    int rc=1;
    try{rc=run(argc,argv);}
    catch(const MediaError& e){printf("Playback unavailable: %08X %s\n",unsigned(e.code),utf8(e.reason).c_str());rc=2;}
    catch(const std::exception& e){printf("FAIL: %s\n",e.what());}
    CoUninitialize();return rc;
}
