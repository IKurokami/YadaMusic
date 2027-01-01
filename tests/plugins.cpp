#include "plugins/store.h"
#include "plugins/runtime.h"
#include "library.h"
#include "../plugins/native/native-smart-mix/mix.h"
#include <cstdio>
#include <fstream>
#include <chrono>
#include <cmath>
using namespace pm::plugins;
#define CHECK(x) do{if(!(x)){std::printf("Failed at line %d\n",__LINE__);return 1;}}while(false)
int main(int argc,char** argv){
    Store directory;
    if(!bundled().empty()){
        directory.mergeIndex(bundled());
        CHECK(directory.find("native-osu")&&directory.find("native-spotify"));
        for(auto& row:directory.entries){
            const auto& p=row.offered;
            CHECK(p.object.size()==64&&p.bytes&&!p.bundle&&p.source.empty()&&p.digest.empty());
            CHECK(!row.installed&&!row.module&&!row.active());
        }
        auto changed=std::string(bundled());
        changed.at(changed.find("Spotify"))='X';
        try{directory.mergeIndex(changed);CHECK(false);}catch(...){}
        CHECK(directory.find("native-spotify")->offered.name=="Spotify");
    }
    // Real signed module install, configuration and restart assertions live in
    // store_lifecycle. Unit tests below use the source checkout as a Lua fixture.
    auto luaFixture=read(pm::fs::path(YADA_TEST_PLUGINS)/"catalog.json",catalogLimit);
    Store s;s.merge(luaFixture);
    {
        namespace sm=pm::smartMix;
        std::vector<sm::Spec> specs;
        for(int i=0;i<5;++i){
            auto spec=sm::preset(i);spec.id=i+1;CHECK(spec.valid());specs.push_back(spec);
        }
        CHECK(sm::decode(sm::encode(specs)).size()==5);
        constexpr int64_t stamp=1800000000,day=86400;
        pm::Track t{1};t.artist=L"Trịnh Công Sơn";t.liked=true;t.plays=6;t.last=stamp-30*day;
        pm::MixActivity facts{stamp-6*day,3,5};
        auto matches=[&](const sm::Spec& spec){
            sm::Selection q(spec);q.consider(t,facts,stamp,0);return !q.finish().empty();
        };
        CHECK(matches(specs[0])&&matches(specs[1])&&matches(specs[2])&&!matches(specs[3])&&matches(specs[4]));
        t.liked=false;t.last=stamp;CHECK(!matches(specs[0])&&matches(specs[3]));
        facts={stamp-7*day,2,4};CHECK(!matches(specs[1])&&!matches(specs[2])&&!matches(specs[4]));
        auto spec=specs.front();spec.rules={{sm::Artist,L"công"},{sm::Liked}};
        CHECK(!matches(spec));spec.any=true;CHECK(matches(spec));
        spec.rules={{sm::Recent,L"0"}};CHECK(!spec.valid());
        spec.rules={{sm::Plays,L"1"}};spec.order=sm::Most;spec.limit=0;
        sm::Selection top(spec);
        for(unsigned i=1;i<=50;++i){t.id=t.plays=i;top.consider(t,facts,stamp,i);}
        auto ids=top.finish();CHECK(ids.size()==10&&ids.front()==50&&ids.back()==41);
    }
    CHECK(s.entries[0].display().id=="b2-spirit"&&!s.hasOverlay());
    CHECK(s.blocked.contains("pocket-paws"));
    if(argc==2){
        std::ifstream input(argv[1],std::ios::binary);CHECK(input);
        std::string snapshot(std::istreambuf_iterator<char>(input),{});
        s.restore(snapshot);
        CHECK(!s.hasOverlay()&&!s.find("pocket-paws"));
        puts("Retired preview not activated");
        return 0;
    }
    bool full=s.entries[0].display().compatible();
    if(!full){
        CHECK(!s.mutate(Install,0));
        // Test generic Store transactions on Lite independently of the 3D renderer.
        s.entries[0].offered.edition="both";
    }
    CHECK(s.mutate(Install,0)&&s.hasOverlay());
    CHECK(s.mutate(Choose,0,1));
    Store t;t.merge(luaFixture);t.restore(s.snapshot());
    CHECK(t.hasOverlay()==full&&t.entries[0].options.at("size")=="40");
    CHECK(!t.mutate(Choose,0,63));
    CHECK(t.mutate(AllOff,0)&&!t.hasOverlay());
    CHECK(t.mutate(Remove,0)&&!t.entries[0].installed);
    auto pet=s.entries[0];
    auto bundle=pet.installed.bundle;
    CHECK(bundle&&bundle->files.contains("flight.lua")&&bundle->files.contains("wake.lua"));
    CHECK(bundle->images.size()==3&&bundle->images.contains("icon.png")&&bundle->images.contains("laser.png"));
    Context ctx;ctx.event="startup";ctx.full=full;
    CHECK(run(pet,ctx).error.empty());
    ctx.event="frame";
    auto& f=ctx.frame;
    f={1.,.005,120,300,1100,780,0,0,0,true};
    if(full){
        std::vector<double> costs;
        for(int i=0;i<1000;++i){
            f.time+=f.dt;
            f.pressed=i<150?1:0;
            f.click=i==1?1:0;f.clickX=890;f.clickY=300;
            f.x=120+std::min(650,i*5);
            f.wheel=i==12?1:i==40?-1:0;
            auto start=std::chrono::steady_clock::now();
            auto r=run(pet,ctx);
            costs.push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count());
            CHECK(r.error.empty()&&!r.strokes.empty());
            auto& image=r.strokes.back();
            CHECK(image.kind==Stroke::Model&&std::string_view(image.image)=="b2");
            if(i==1)CHECK(r.strokes.front().kind==Stroke::Line);
            if(i==65)CHECK(image.index==1&&image.phase>.5&&r.strokes.size()>20);
            if(i==110)CHECK(image.x>525&&image.index==2);
            if(i==210)CHECK(image.index==0&&std::abs(image.x-770)<26);
            f.memory=r.memory;
        }
        std::ranges::sort(costs);
        std::printf("B-2 200 Hz simulation, 1000 Lua frames p95 %.3f ms\n",costs[949]);
        f.wheel=-1;
        auto rolled=run(pet,ctx);
        CHECK(!rolled.strokes.empty()&&rolled.strokes.back().index==2);
        f.memory=rolled.memory;f.wheel=0;ctx.pausedOverlay=true;
        auto dock=run(pet,ctx);
        CHECK(dock.strokes.size()==1&&dock.strokes.back().index==0);
        ctx.pausedOverlay=false;ctx.reduced=true;f.wheel=1;
        auto parked=run(pet,ctx);
        CHECK(parked.strokes.size()==1&&parked.strokes.back().index==0);
        CHECK(!parked.strokes.back().animating);
        ctx.reduced=false;
        for(int hz:{30,60,120,144,200}){
            for(bool corner:{false,true}){
                pet.options["size"]=corner?"200":"60";
                f={10.,1./hz,corner?2.:550.,corner?3.:390.,1100,780,0,0,0,true};
                int pulses=0;
                bool firing=false;
                double peak=0,brake=0;
                for(int i=0;i<=6*hz;i++){
                    const double idle=i*f.dt;
                    f.time=10+idle;
                    auto r=run(pet,ctx);
                    CHECK(r.error.empty()&&!r.strokes.empty());
                    auto& model=r.strokes.back();
                    CHECK(model.x>0&&model.x<f.w&&model.y>0&&model.y<f.h);
                    if(idle<4.99)CHECK(model.animating);
                    if(idle>5.5)CHECK(!model.animating&&r.strokes.size()==1);
                    // Compare screen displacement across refresh rates. The
                    // spring velocity only describes its final integration substep.
                    double speed=std::hypot(model.x-f.memory[0],model.y-f.memory[1])/f.dt;
                    if(idle>1.3&&idle<2.)peak=std::max(peak,speed);
                    if(idle>2.68&&idle<2.77)brake=std::max(brake,speed);
                    bool hit=false;
                    for(auto& draw:r.strokes)if(draw.kind==Stroke::Line&&draw.color==0x1568ff){
                        CHECK(draw.w==f.x&&draw.h==f.y&&idle>=2.78&&idle<3.08);
                        hit=true;
                    }
                    if(hit&&!firing)++pulses;
                    firing=hit;
                    if(hit){
                        auto moved=ctx;
                        moved.frame.memory=r.memory;moved.frame.time+=f.dt;moved.frame.x+=12;
                        auto chase=run(pet,moved);
                        CHECK(chase.error.empty()&&chase.strokes.back().animating);
                        for(auto& draw:chase.strokes)CHECK(draw.color!=0x1568ff);
                    }
                    f.memory=r.memory;
                }
                CHECK(pulses==1&&peak>650&&brake<peak*.08);
            }
        }
        for(int hz:{30,60,120,144,200}){
            f.inside=false;f.memory={};f.stageX=550;f.stageY=210;f.dt=1./hz;f.wheel=0;
            f.stageWidth=360;f.stageHeight=154;
            pet.options["size"]="200";
            for(int i=0;i<hz;++i){
                f.time+=f.dt;
                auto r=run(pet,ctx);
                CHECK(r.error.empty()&&!r.strokes.empty());
                auto& image=r.strokes.back();
                CHECK(std::abs(image.y-f.stageY)+image.w*110<f.stageHeight/2);
                CHECK(std::abs(image.x-f.stageX)+image.w*110<f.stageWidth/2);
                f.memory=r.memory;
            }
        }
    }else{
        CHECK(run(pet,ctx).strokes.empty());
        pet.installed.source=R"(draw("model",1,1,1,0,0,"b2",1,0,0))";
        CHECK(!run(pet,ctx).error.empty());
    }
    pet.installed.source=R"(draw("model",1,1,1,0,0,"unknown",1,0,0))";
    CHECK(!run(pet,ctx).error.empty());
    for(auto code:{"use('../other.lua')","draw('box',0/0,1,2,3,1,0)","for i=1,181 do draw('line',0,0,1,1,1,0) end",
        "while true do end","emit('volume',1)","error('failure')","local a='x' for i=1,25 do a=a..a end","return os.execute('')"}){
        pet.installed.source=code;CHECK(!run(pet,ctx).error.empty());
    }
    pet.installed.source=R"(assert(utf8.len("é")==1 and table.concat({"a","b"})=="ab" and string.upper("yes")=="YES" and not string.dump and not string.rep and not table.move))";
    CHECK(run(pet,ctx).error.empty());
    pet.installed.permissions={"ui"};
    pet.installed.source="assert(not draw and not remember and not yada.x and not os and not io and not load and not require and not debug)";
    CHECK(run(pet,ctx).error.empty());
    ctx.event="startup";pet.installed.source="emit('seek',0)";
    CHECK(!run(pet,ctx).error.empty());
    ctx.event="command";pet.installed.permissions={"playback.control"};
    CHECK(run(pet,ctx).outputs.size()==1);
    ctx.live.available=YADA_DECKS;ctx.live.decks[1].bpm=128;ctx.live.bands[0]=.5f;
    ctx.live.people=3;ctx.live.plays=17;ctx.live.seed=123;ctx.live.beat=.25f;
    pet.installed.source=R"(assert(not yada.spectrum and not yada.beat and not yada.waveform and
        not yada.decks and not yada.palette and not yada.stats and not yada.people and not yada.loopStart)
        emit("deck","A.play"))";
    CHECK(!run(pet,ctx).error.empty());
    pet.installed.permissions={"remix.control"};
    CHECK(run(pet,ctx).outputs.size()==1);
    pet.installed.permissions={"audio.spectrum","audio.beat","stats.read","room.read","track.palette",
        "remix.read","remix.control","playback.speed","playback.loop","lyrics.read"};
    pet.installed.source=R"(assert(#yada.spectrum==32 and #yada.waveform==128 and yada.spectrum[1]==.5)
        assert(yada.beat==.25 and yada.stats.plays==17 and yada.people==3 and yada.palette.seed==123)
        assert(yada.decks.B.bpm==128 and yada.lineIndex==0)
        emit("speed",.8) emit("loop","2,4") emit("deck","B.level=65"))";
    CHECK(run(pet,ctx).outputs.size()==3);
    ctx.event="tick";CHECK(!run(pet,ctx).error.empty());ctx.event="command";
    LiveState live;
    CHECK(live.loopValid(1,2,3)&&!live.loopValid(1,1.1,3)&&!live.loopValid(-1,2,3)&&
          !live.loopValid(1,4,3)&&!live.loopValid(1,NAN,3));
    pet.installed.permissions={"ui","window.read","playlists.read","audio","room.read","player.layout","library.control"};
    ctx.playlists={{"Test",5}};ctx.command=3;ctx.focused=true;ctx.room=true;
    pet.installed.source=R"(assert(yada.command==3 and yada.playlists[1].count==5 and yada.focused and yada.room)
        emit("button1","One") emit("button8","Eight") emit("bookmark",1))";
    CHECK(run(pet,ctx).outputs.size()==3);
    pet.installed.source="emit('button9','Nine')";CHECK(!run(pet,ctx).error.empty());
    pet.installed.source="emit('queueLibrary',1)";CHECK(!run(pet,ctx).error.empty());
    pet.installed.permissions={"queue.control","library.read"};
    CHECK(run(pet,ctx).outputs.size()==1);
    ctx.event="frame";pet.installed.permissions={"overlay"};
    pet.installed.source=R"(draw("sprite",1,1,20,20,0,"page.png",1,4,4,16))";
    CHECK(!run(pet,ctx).error.empty());
    auto local=s;
    auto& config=local.entries[0].installed.options.emplace_back();
    config.key="sample";config.choices={"Default"};config.kind="text";
    local.draft=L"Custom text";int last=int(local.entries[0].installed.options.size())-1;
    CHECK(local.mutate(SaveField,0,last)&&local.entries[0].option(config)=="Custom text");
    local.draft=L"Invalid\ntext";CHECK(!local.mutate(SaveField,0,last));
    auto updated=s.entries[0].installed.manifest;
    auto v=updated.find("\"version\":\"1.1.0\"");
    CHECK(v!=updated.npos);updated.replace(v+11,5,"1.1.1");
    auto catalog=[&](std::string body){return "{\"schema\":1,\"revision\":"+std::to_string(s.revision+1)+
        ",\"blocked\":[],\"plugins\":["+body+"]}";};
    auto bad=updated;bad.replace(bad.find("\"flight.lua\"")+1,10,"../xyz.lua");
    auto forged=updated;forged.replace(forged.find("\"overlay\""),9,"\"native\"");
    for(auto input:{catalog(updated+","+updated),catalog(bad),catalog(forged),std::string("{}"),luaFixture}){
        try{s.merge(input);CHECK(false);}catch(...){}
        CHECK(s.hasOverlay());
    }
    s.merge(catalog(updated));
    if(!full){
        CHECK(!s.mutate(Install,0));
        s.entries[0].offered.edition="both";
    }
    CHECK(s.entries[0].update()&&s.mutate(Install,0));
    CHECK(s.entries[0].options.at("size")=="40");
    CHECK(s.mutate(Rollback,0)&&s.entries[0].installed.version=="1.1.0");
    s.merge("{\"schema\":1,\"revision\":"+std::to_string(s.revision+1)+",\"blocked\":[\"b2-spirit\"],\"plugins\":[]}");
    CHECK(!s.hasOverlay()&&!s.mutate(Toggle,0));
    puts("Passed bundle, poses, privacy, permissions, sandbox, upgrade, rollback and withdrawal checks");
}
