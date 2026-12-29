// SPDX-License-Identifier: GPL-3.0-only
#include "osu/library.h"
#include "ui/osu_motion.h"
#include <fstream>
#include <iostream>
using namespace pm;
#define EXPECT(expr) do{if(!(expr)){std::cerr<<#expr<<" failed on "<<__LINE__<<'\n';return 1;}}while(0)
int wmain(int argc,wchar_t** argv){
    if(argc==2&&View(argv[1])==L"--installed"){
        auto library=osu::discover({});
        size_t maps=0,notes=0,empty=0;
        for(auto& song:library.songs)for(auto& map:song.maps){
            ++maps;
            try{notes+=osu::readChart(map,{}).notes.size();}catch(...){++empty;}
        }
        std::cout<<library.songs.size()<<" songs, "<<maps<<" maps, "<<notes<<" notes, "
                 <<empty<<" empty or unreadable, "<<library.failures<<" indexing errors\n";
        return library.songs.empty()||library.failures;
    }
    // Reversing during expansion must keep each group's height continuous.
    for(int hz:{30,60,144}){
        for(int loadFrames:{0,2,30}){
            osu::BackdropMotion bg;
            float prior=0;
            for(int frame=0;frame<=hz;++frame){
                float stage=std::clamp((frame-loadFrames)*4.f/hz,0.f,1.f);
                bool active=false;
                float crop=bg.advance(true,stage,1./hz,false,active);
                EXPECT(crop>=prior&&crop<=1);
                EXPECT(osu::BackdropMotion::opacity(stage)==0||crop==1);
                prior=crop;
            }
            bool active=false;
            EXPECT(bg.advance(false,0,1./hz,false,active)<1&&active);
            EXPECT(bg.advance(false,0,0,true,active)==0);
            EXPECT(bg.advance(true,1,0,true,active)==1);
        }
    }
    EXPECT(osu::BackdropMotion::opacity(1)==1);
    osu::CarouselMotion anim;
    bool moving=false;
    anim.update(1,0,520,0,false,moving);
    EXPECT(moving&&anim.height==0);
    anim.update(1,0,520,.05,false,moving);
    EXPECT(std::abs(anim.height-260)<.01f);
    anim.update(1,1,104,.05,false,moving);
    EXPECT(std::abs(anim.before(1)-260)<.01f);
    anim.update(1,1,104,.1,false,moving);
    EXPECT(std::abs(anim.before(1)-130)<.01f&&std::abs(anim.height-182)<.01f);
    anim.update(1,0,520,.1,false,moving);
    EXPECT(std::abs(anim.height-182)<.01f);
    moving=false;
    anim.update(1,0,520,1.2,false,moving);
    EXPECT(!moving&&anim.height==520&&anim.groups.size()==1);
    anim.row(10,1.2);
    anim.update(2,2,156,1.3,true,moving);
    EXPECT(anim.rows.empty()&&anim.height==156&&!moving);
    anim.update(3,-1,0,1.4,true,moving);
    EXPECT(anim.height==0&&anim.groups.empty());
    // The crop must stay inside the texture at maximum pointer/scroll
    // displacement. Reduced motion also cancels a running hover spring.
    osu::ArtDrift drift;
    for(float sign:{-1.f,1.f}){
        drift.update(sign,sign,-sign,-sign,-sign,.016,true,false,moving);
        EXPECT(drift.x==26*sign&&drift.y==49*sign);
    }
    moving=false;
    drift.update(0,0,0,0,0,.016,false,false,moving);
    EXPECT(moving&&drift.x>0&&drift.x<16);
    moving=false;
    drift.update(1,1,1,1,1,.016,false,true,moving);
    EXPECT(!moving&&!drift.x&&!drift.y);
    // A fling may reverse every few frames. Only row art follows the
    // changing depth, and a captured pointer cannot move the large cover.
    for(int hz:{30,60,120,200}){
        Spring axis(.4);
        for(int i=0;i<hz;++i){
            float depth=(i%2)?1.f:-1.f;
            moving=false;
            drift.update(0,.4f,depth,0,0,1./hz,false,false,moving);
            EXPECT(std::abs(drift.y-(2.8f-32*depth))<.001f);
            EXPECT(osu::BackdropMotion::followPointer(axis,.4f,false,1./hz,false,moving)==.4f);
            EXPECT(osu::BackdropMotion::followPointer(axis,depth,true,1./hz,false,moving)==.4f);
            EXPECT(!moving);
        }
        auto resumed=osu::BackdropMotion::followPointer(axis,-1,false,1./hz,false,moving);
        EXPECT(moving&&resumed<.4f&&resumed>-1);
        EXPECT(osu::BackdropMotion::followPointer(axis,0,false,1./hz,true,moving)==0);
    }
    osu::Fade fade;
    fade.step(true,1,.4f,.2f,false,moving);
    auto halfway=fade.step(true,1.2,.4f,.2f,false,moving);
    EXPECT(halfway>0&&halfway<1&&fade.step(false,1.2,.4f,.2f,false,moving)==halfway);
    EXPECT(fade.step(false,1.4,.4f,.2f,true,moving)==0);
    auto temp=fs::temp_directory_path()/std::format(L"Yada-chart-{}-{}.osu",GetCurrentProcessId(),GetTickCount64());
    struct Remove {fs::path path;~Remove(){std::error_code ec;fs::remove(path,ec);}} cleanup{temp};
    std::ofstream(temp)<<R"([Difficulty]
ApproachRate:8
SliderMultiplier:1.4
CircleSize:7
[TimingPoints]
0,500,4,2,0,100,1,0
500,-50,4,2,0,100,0,0
[HitObjects]
256,230,5500,128,0,6150:0:0:0:0:
10,100,1000,2,0,L|150:100,2,140
64,88,450,1,0
bad,invalid,line
)";
    osu::Difficulty map{temp.wstring(),{},L"Test",L"osu",0};
    auto c=osu::readChart(map,{});
    EXPECT(c.notes.size()==3&&c.lead==750&&c.keys==7);
    EXPECT(c.notes[0].time==450&&c.notes[2].end==6150);
    auto& slider=c.notes[1];
    EXPECT(slider.end==1500&&slider.repeats==2);
    EXPECT(osu::location(slider,1125).x==80);
    EXPECT(osu::location(slider,1250).x==150);
    EXPECT(osu::location(slider,1500).x==10);
    std::stop_source stop;stop.request_stop();
    EXPECT(osu::readChart(map,stop.get_token()).notes.empty());

    // The index is disposable. A corrupt file must never prevent a fresh
    // scan, and cancelling a scan must preserve the previous good file.
    auto root=temp;root+=L".fixture";
    if(!fs::create_directory(root))return 1;
    struct Fixture {
        fs::path root;
        ~Fixture(){std::error_code ec;fs::remove_all(root,ec);}
    } fixture{root};
    auto songs=root/L"Songs",cache=root/L"cache"/L"index.json";
    fs::create_directories(songs);
    std::ofstream(songs/L"audio.wav")<<"fixture";
    std::ofstream(songs/L"song.osu")<<"[General]\nAudioFilename: audio.wav\n[Metadata]\nTitle: First\nVersion: Easy\n";
    std::string previous;
    EXPECT(osu::cachedIndex({},cache,previous).songs.empty());
    auto initial=osu::refreshIndex({},root,cache,previous);
    EXPECT(initial&&initial->songs.size()==1);
    EXPECT(initial->songs.front().audio.title==L"First");
    auto saved=osu::cachedIndex({},cache,previous);
    EXPECT(!previous.empty()&&saved.songs.size()==1&&saved.songs.front().audio.title==L"First");
    EXPECT(!osu::refreshIndex({},root,cache,previous));
    EXPECT(osu::cachedIndex(stop.get_token(),cache,previous).songs.empty());
    EXPECT(osu::cachedIndex({},cache,previous).songs.size()==1);
    std::ofstream(cache)<<"{invalid";
    EXPECT(osu::cachedIndex({},cache,previous).songs.empty()&&previous.empty());
    EXPECT(osu::refreshIndex({},root,cache,previous).has_value());
    EXPECT(osu::cachedIndex({},cache,previous).songs.size()==1);
}
