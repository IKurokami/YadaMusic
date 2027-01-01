// SPDX-License-Identifier: GPL-3.0-only
#include "plugins/studio.h"
#include "plugins/market.h"
#include "plugins/queue_access.h"
#include "../plugins/native/native-remote/server.h"
#include <cstdio>
using namespace pm::plugins;
// Deterministic catalog and queue for the browser fixture. Exercise the real
// request dispatcher, matching, playback order and HTTP server without an account.
struct TestCatalog {
    pm::PlaybackQueue playback;
    std::map<std::string,std::unique_ptr<SongSearch>> jobs;
    std::vector<pm::Track> songs;
    bool enabled=true;
    TestCatalog(){
        for(auto title:{L"Blue Hour",L"Afterglow",L"Đêm xanh",L"Blue Skies",L"Blue Moon",L"Blue Horizon",L"Midnight Blue"}){
            auto& t=songs.emplace_back();t.id=songs.size();t.title=title;t.artist=L"Yada Sessions";
            t.path=L"C:\\Private\\sample.mp3";t.duration=180+t.id*7;t.prepare();
        }
        playback.queue={1,2};
    }
    std::string get(std::string key){
        if(key=="queue.available")return enabled?"1":"0";
        if(key=="queue.editable")return enabled?"1":"0";
        if(key.starts_with("queue.thumb.")||key.starts_with("songs.thumb."))return "-";
        if(key.starts_with("queue.page."))return QueueAccess{playback}.page(key.substr(11),[this](pm::Id id){return &songs.at(id-1);});
        if(key=="queue.upcoming"){
            auto rows=nlohmann::json::array();
            for(size_t i=playback.cursor+1;i<playback.queue.size();++i){
                auto& t=songs.at(playback.queue[i]-1);
                rows.push_back(SongSearch::describe(t.title,t.artist,t.duration));
            }
            return rows.dump();
        }
        if(key.starts_with("songs.results."))return jobs.at(key.substr(14))->reply;
        return {};
    }
    bool send(std::string op,std::string key,std::string term={}){
        if(op=="songs.replay"){
            playback.select(playback.insert(std::stoull(key),true));return true;
        }
        if(op.starts_with("queue.")){
            QueueAccess access{playback};
            auto from=access.resolve(key);
            if(!from)return false;
            if(op=="queue.play"){playback.select(*from);return true;}
            if(op=="queue.remove"){playback.erase(*from);return true;}
            auto to=access.resolve(term);
            return op=="queue.move"&&to&&playback.move(*from,*to);
        }
        if(op=="songs.enqueue"){
            auto it=jobs.find(key.substr(0,key.find('.')));
            if(it==jobs.end()||!it->second->matches.contains(key))return false;
            auto& match=it->second->matches.at(key);
            playback.insert(match.local?match.local:4,term=="next");return true;
        }
        auto& job=jobs[key];job=std::make_unique<SongSearch>();job->ticket=key;
        if(op=="songs.search.library"){
            for(auto& t:songs)job->library(t,{pm::searchKey(pm::wide(term))});
            job->finish();
        }else if(op=="songs.search.music"){
            pm::yt::Entry song{pm::yt::Kind::Song,L"Abcd1234567",L"Blue Skies",L"Yada Sessions"};
            job->music({song,song,pm::yt::Entry{}});
        }else return false;
        return true;
    }
};
#define CHECK(x) do{if(!(x)){std::printf("Failed at line %d\n",__LINE__);return 1;}}while(false)
int main(int argc,char** argv){
    Store s;
    const auto source=pm::fs::path(YADA_TEST_PLUGINS)/"native";
    const auto remotePage=read(source/"native-remote"/"remote.html",262144);
    CHECK(!remotePage.empty());
    if(argc>1&&std::string_view(argv[1])=="--lan"){
        unsigned checked=0;
        for(const auto& adapter:pm::lan::networks()){
            if(adapter.link!=pm::lan::Link::Lan)continue;
            yada::remote::Server lan;
            lan.start(adapter,remotePage);
            sockaddr_in addr{};int len=sizeof(addr);
            CHECK(!getsockname(lan.listener.fd,reinterpret_cast<sockaddr*>(&addr),&len));
            CHECK(pm::lan::ipText(addr.sin_addr)==adapter.address&&addr.sin_addr.s_addr!=INADDR_ANY);
            auto post=[&](std::string auth){
                yada::remote::Socket client;
                client.fd=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
                if(connect(client.fd,reinterpret_cast<sockaddr*>(&addr),sizeof(addr)))return false;
                DWORD timeout=2000;
                setsockopt(client.fd,SOL_SOCKET,SO_RCVTIMEO,reinterpret_cast<char*>(&timeout),sizeof(timeout));
                auto command="POST /control HTTP/1.1\r\nHost: "+lan.host+"\r\nOrigin: "+lan.address()+
                    "\r\nAuthorization: Bearer "+auth+"\r\nX-Yada-Command: pause\r\nContent-Length: 0\r\n\r\n";
                if(send(client.fd,command.data(),int(command.size()),0)!=int(command.size()))return false;
                char reply[128]{};int n=recv(client.fd,reply,sizeof(reply),0);
                return n>0&&std::string_view(reply,n).starts_with(auth==lan.key?"HTTP/1.1 202":"HTTP/1.1 403");
            };
            CHECK(post("unpaired")&&post(lan.key));
            std::lock_guard guard(lan.mutex);
            CHECK(lan.commands.size()==1&&lan.commands.front().name=="pause");
            ++checked;
        }
        std::printf("Private LAN adapters tested: %u\n",checked);
        return checked?0:1;
    }
    yada::remote::Server server;
    server.start(pm::lan::networks(true).front(),remotePage);
    std::string result;
    auto request=[&](std::string route,std::string headers="",std::string origin=""){
        result.clear();
        int code=server.route("POST /"+route+" HTTP/1.1\r\nHost: "+server.host+"\r\nOrigin: "+
            (origin.empty()?server.address():origin)+"\r\n"+headers+"\r\n",result);
        return code;
    };
    auto auth="Authorization: Bearer "+server.key+"\r\n";
    CHECK(request("state")==403&&request("state",auth)==200);
    server.state=R"({"position":1.25})";
    server.sampledAt=pm::now()-.125;
    CHECK(request("state",auth)==200);
    auto sample=nlohmann::json::parse(result);
    CHECK(sample.at("position")==1.25&&sample.at("ageMs").get<double>()>=124.);
    CHECK(request("artwork")==403&&request("artwork",auth)==200);
    CHECK(request("artwork",auth+"X-Yada-Art: 0\r\n")==200);
    CHECK(request("artwork",auth+"X-Yada-Art: 1\r\n")==409&&result.empty());
    CHECK(request("lyrics")==403);
    CHECK(request("lyrics",auth)==409&&result.empty());
    server.lyricVersion="21";
    server.lyricLines=R"({"timed":true,"lines":["First","Second"]})";
    const auto sheet=auth+"X-Yada-Lyrics: 21\r\n";
    CHECK(request("lyrics",sheet)==200&&result==server.lyricLines);
    CHECK(request("lyrics",auth+"X-Yada-Lyrics: 20\r\n")==409&&result.empty());
    CHECK(request("control",auth+"X-Yada-Command: lyric:2\r\n")==409);
    for(std::string v:{"0","-1","2.5","30001","2a",""})
        CHECK(request("control",sheet+"X-Yada-Command: lyric:"+v+"\r\n")==400);
    CHECK(request("control",sheet+"X-Yada-Command: lyric:2\r\n")==202);
    CHECK(server.commands.size()==1&&server.commands.front().name=="lyric"&&
          server.commands.front().value==2&&server.commands.front().argument=="21");
    server.commands.clear();server.nextCommand=0;
    server.lyricVersion.clear();server.lyricLines.clear();
    CHECK(request("state",auth,"https://example.org")==403);
    CHECK(request("pair","X-Yada-Pin: "+server.pin+"\r\n")==200);
    CHECK(request("control",auth+"X-Yada-Command: volume:1001\r\n")==400);
    CHECK(request("control",auth+"X-Yada-Command: seek:500\r\n")==202);
    CHECK(server.commands.size()==1&&server.commands.front().value==.5);
    server.commands.clear();
    server.nextCommand=0;
    CHECK(request("control",auth+"X-Yada-Command: previous-track\r\n")==202);
    CHECK(server.commands.size()==1&&server.commands.front().name=="previous-track");
    server.commands.clear();
    CHECK(request("queue-art",auth+"X-Yada-Action: next\r\nX-Yada-Item: ../bad\r\n")==400);
    CHECK(request("queue-art",auth+"X-Yada-Action: previous\r\nX-Yada-Item: 2.1\r\n")==202);
    CHECK(server.commands.size()==1&&server.commands.front().argument=="2.1.previous");
    server.commands.clear();
    CHECK(request("search")==403&&request("enqueue")==403&&request("queue")==403&&request("result")==403);
    CHECK(request("queue-edit")==403&&request("queue-art")==403&&request("song-art")==403);
    CHECK(request("queue-edit",auth+"X-Yada-Action: clear\r\nX-Yada-Item: 0.0.1\r\n")==400);
    CHECK(request("queue-edit",auth+"X-Yada-Action: move\r\nX-Yada-Item: 0.0.1\r\n")==400);
    CHECK(request("queue-edit",auth+"X-Yada-Action: remove\r\nX-Yada-Item: -1.0.1\r\n")==400);
    CHECK(request("queue",auth+"X-Yada-Offset: -1\r\n")==400);
    CHECK(request("song-art",auth+"X-Yada-Item: 1.2.3\r\n")==400);
    CHECK(request("song-art",auth+"X-Yada-Item: ../file\r\n")==400);
    CHECK(request("search",auth+"X-Yada-Source: library\r\nX-Yada-Query: %00\r\n")==400);
    CHECK(request("search",auth+"X-Yada-Source: library\r\nX-Yada-Query: %FF\r\n")==400);
    CHECK(request("enqueue",auth+"X-Yada-Song: ../file\r\n")==400);
    {
        TestCatalog catalog;
        yada::remote::Requests requests;
        auto process=[&]{
            auto cmd=server.commands.front();server.commands.pop_front();
            requests.process(server,cmd,pm::now(),catalog);
        };
        CHECK(request("search",auth+"X-Yada-Source: library\r\nX-Yada-Query: dem%20xanh\r\n")==202);
        auto ticket=result;
        CHECK(request("result",auth+"X-Yada-Ticket: "+ticket+"\r\n")==202);
        process();
        CHECK(request("result",auth+"X-Yada-Ticket: "+ticket+"\r\n")==200);
        CHECK(result.contains("Đêm xanh")&&!result.contains("Private"));
        CHECK(request("song-art",auth+"X-Yada-Item: "+ticket+".0\r\n")==202);
        CHECK(server.commands.front().name=="songThumb");
        auto imageTicket=result;process();
        CHECK(request("result",auth+"X-Yada-Ticket: "+imageTicket+"\r\n")==200&&result=="-");
        CHECK(request("enqueue",auth+"X-Yada-Song: "+ticket+".0\r\n")==202);
        auto added=result;process();
        CHECK(request("result",auth+"X-Yada-Ticket: "+added+"\r\n")==200&&result.contains("added"));
        CHECK(catalog.playback.queue==pm::Ids({1,3,2})&&catalog.playback.cursor==0);
        server.nextSearch=0;
        CHECK(request("search",auth+"X-Yada-Source: music\r\nX-Yada-Query: %C4%90%C3%AAm\r\n")==202);
        CHECK(server.commands.front().argument=="Đêm");ticket=result;process();
        CHECK(request("result",auth+"X-Yada-Ticket: "+ticket+"\r\n")==200);
        CHECK(nlohmann::json::parse(result).size()==1&&result.contains("Blue Skies"));
        server.nextAdd=0;catalog.enabled=false;
        CHECK(request("enqueue",auth+"X-Yada-Song: "+ticket+".0\r\n")==202);
        added=result;process();
        CHECK(request("result",auth+"X-Yada-Ticket: "+added+"\r\n")==200&&result.contains("blocked"));
        CHECK(catalog.playback.queue.size()==3);
        auto& p=catalog.playback;
        server.nextAdd=0;catalog.enabled=true;
        auto songHeader=auth+"X-Yada-Song: "+ticket+".0\r\nX-Yada-Placement: ";
        CHECK(request("enqueue",songHeader+"invalid\r\n")==400);
        CHECK(request("enqueue",songHeader+"next\r\n")==202);
        added=result;process();
        CHECK(request("result",auth+"X-Yada-Ticket: "+added+"\r\n")==200&&result.contains("added"));
        CHECK(p.queue==pm::Ids({1,4,3,2})&&p.cursor==0);
        p.erase(1);catalog.enabled=false;
        p.insert(3,false);
        CHECK(request("queue",auth+"X-Yada-Offset: 0\r\n")==202);
        ticket=result;process();
        CHECK(request("result",auth+"X-Yada-Ticket: "+ticket+"\r\n")==200);
        auto page=nlohmann::json::parse(result);
        CHECK(page.at("total")==3&&page.at("rows").size()==3);
        auto first=page.at("rows").at(0).at("item").get<std::string>();
        auto second=page.at("rows").at(1).at("item").get<std::string>();
        auto third=page.at("rows").at(2).at("item").get<std::string>();
        CHECK(first!=second&&!QueueAccess{p}.resolve(QueueAccess{p}.version()+".0"));
        auto edit=[&](std::string action,std::string item,std::string target=""){
            server.nextEdit=0;
            if(request("queue-edit",auth+"X-Yada-Action: "+action+"\r\nX-Yada-Item: "+item+"\r\n"+
                (target.empty()?"":"X-Yada-Target: "+target+"\r\n"))!=202)return std::string{};
            auto token=result;process();
            if(request("result",auth+"X-Yada-Ticket: "+token+"\r\n")!=200)return std::string{};
            return result;
        };
        CHECK(edit("remove",first).contains("blocked"));
        catalog.enabled=true;
        CHECK(edit("move",second,third).contains("edited")&&p.queue==pm::Ids({1,3,2,3}));
        CHECK(edit("remove",second).contains("stale")&&p.queue.size()==4);
        CHECK(edit("remove",QueueAccess{p}.version()+".3").contains("edited")&&p.queue==pm::Ids({1,3,2}));
        auto old=QueueAccess{p}.version();
        CHECK(edit("play",old+".1").contains("edited")&&p.cursor==1&&p.queue[1]==3);
        CHECK(edit("remove",old+".2").contains("stale")&&p.queue.size()==3);
        CHECK(edit("remove",QueueAccess{p}.version()+".1").contains("stale"));
        p.queue.resize(50,1);
        CHECK(nlohmann::json::parse(catalog.get("queue.page.40")).at("rows").size()==8);
        CHECK(request("replay")==403);
        CHECK(request("replay",auth+"X-Yada-Play: file\r\n")==400);
        auto replay=[&](std::string key){
            server.nextAdd=0;
            if(request("replay",auth+"X-Yada-Play: "+key+"\r\n")!=202)return std::string{};
            auto id=result;process();
            request("result",auth+"X-Yada-Ticket: "+id+"\r\n");return result;
        };
        CHECK(replay("1").contains("stale"));
        auto heard=requests.remember("5");
        CHECK(requests.remember("5")==heard);
        CHECK(replay(heard).contains("played")&&p.queue[p.cursor]==5);
        for(int i=0;i<52;++i)requests.remember(i%2?"1":"2");
        CHECK(replay(heard).contains("stale"));
    }
    for(int i=0;i<5;++i)CHECK(request("pair","X-Yada-Pin: bad\r\n")==403);
    CHECK(request("pair","X-Yada-Pin: "+server.pin+"\r\n")==429);
    if(argc>1&&std::string_view(argv[1])=="--browser"){
        bool extended=argc>2&&std::string_view(argv[2])=="--queue";
        server.attempts=0;
        server.nextAdd=server.nextSearch=0;
        {std::lock_guard guard(server.mutex);
        server.lyricVersion="7";
        server.lyricLines=R"({"timed":true,"lines":["Quiet streets","The last train home","And all the lights come on","The city glows in shades of blue","We watch the stars come into view","And for a moment we are still","Above the evening rush","A window opens","Lights along the river","One last turn","Back to the station","The sky is getting lighter"]})";
        server.state=R"({"title":"Blue Hour","artist":"Yada Sessions","playing":true,"position":57,"duration":216,"available":true,"color":5666027,"volume":0.62,"muted":false,"repeat":"0","shuffle":false,"lyricVersion":"7","index":"4","progress":14,"next":"Afterglow · Yada Sessions"})";}
        {auto state=nlohmann::json::parse(server.state);state["canQueue"]=true;state["canEdit"]=true;
         state["queueVersion"]="0.0";state["music"]=true;server.state=state.dump();}
        std::jthread controller([&](std::stop_token stop){
            TestCatalog catalog;
            if(extended)for(int i=0;i<24;++i)catalog.playback.queue.push_back(i%7+1);
            yada::remote::Requests requests;
            while(!stop.stop_requested()){
                yada::remote::Command cmd;
                {std::lock_guard guard(server.mutex);
                if(!server.commands.empty()){cmd=server.commands.front();server.commands.pop_front();}}
                requests.process(server,cmd,pm::now(),catalog);
                if(cmd.name=="lyric"&&cmd.value<=12){
                    std::lock_guard guard(server.mutex);
                    auto state=nlohmann::json::parse(server.state);
                    state["index"]=std::to_string(int(cmd.value));
                    state["position"]=cmd.value*14;
                    server.state=state.dump();
                }
                if(cmd.name.starts_with("queue.")||cmd.name=="enqueue"){
                    auto& p=catalog.playback;
                    std::lock_guard guard(server.mutex);
                    auto state=nlohmann::json::parse(server.state);
                    state["title"]=pm::utf8(catalog.songs.at(p.queue[p.cursor]-1).title);
                    state["queueVersion"]=QueueAccess{p}.version();
                    server.state=state.dump();
                }
                if(cmd.ticket.empty()&&!cmd.name.empty())std::printf("%s %.3f\n",cmd.name.c_str(),cmd.value);
                Sleep(20);
            }
        });
        std::printf("%s %s %s\n",server.address().c_str(),server.key.c_str(),server.pin.c_str());
        std::fflush(stdout);
        std::getchar();
        return 0;
    }
    auto profile=pm::fs::temp_directory_path()/std::format(L"yada-studio-test-{}-{}",GetCurrentProcessId(),GetTickCount64());
    auto root=profile/"PluginProjects";
    auto lua=studio::create(root,false);
    auto good=studio::compile(lua);
    if(!good.entry.active())std::puts(pm::utf8(good.log).c_str());
    CHECK(good.entry.active()&&good.entry.development);
    s.entries.push_back(good.entry);
    CHECK(!s.snapshot().contains("dev-lua-"));
    studio::install(good,lua);
    s.entries.back()=good.entry;
    save(profile/"plugins.json",s.snapshot());
    save(lua/"main.lua","invalid ! lua");
    CHECK(!studio::compile(lua).entry.active());
    Store reopened;reopened.load(profile,false);
    CHECK(reopened.active(good.entry.installed.id));
    CHECK(reopened.find(good.entry.installed.id)->installed.source==good.entry.installed.source);
    Store safe;safe.load(profile,true);
    CHECK(!safe.active(good.entry.installed.id));
    CHECK(!studio::editable("../test.cpp")&&!studio::editable("a.dll"));
    if(argc>1&&std::string_view(argv[1])=="--cpp"){
        auto cpp=studio::create(root,true);
        auto preview=studio::compile(cpp);
        std::puts(pm::utf8(preview.log).c_str());
        CHECK(preview.entry.active());
        studio::load(preview);CHECK(preview.entry.module->handle);
        studio::install(preview,cpp);
        auto project=preview.entry.installed.id;
        s.entries.push_back(preview.entry);
        save(profile/"plugins.json",s.snapshot());
        {
            Store live;live.load(profile,false);CHECK(live.module(project)!=nullptr);
            Store disabled;disabled.load(profile,true);
            CHECK(!disabled.module(project)&&disabled.find(project)&&!disabled.find(project)->module);
        }
        save(cpp/"plugin.cpp","not valid source");
        CHECK(!studio::compile(cpp).entry.active()&&preview.entry.module->handle);
        s.entries.pop_back();preview.entry.module.reset();
        save(preview.dll,"changed");
        Store changed;changed.load(profile,false);
        CHECK(!changed.module(project)&&!changed.active(project)&&changed.active(good.entry.installed.id));
        for(auto id:{"native-visualizer","native-scrobbler","native-remote","native-titlebar","native-spotify","native-smart-mix","native-fonts"}){
            Package p;
            auto files=std::make_shared<Bundle>();
            p.id=id;p.name=id;p.source="plugin.cpp";p.permissions={"native"};
            p.manifest=read(source/id/"plugin.json",262144);
            for(auto& file:pm::fs::directory_iterator(source/id))
                if(file.is_regular_file()&&studio::editable(file.path().filename().string()))
                    files->files[file.path().filename().string()]=read(file.path(),262144);
            p.bundle=files;
            auto copy=studio::create(root,true,&p);
            auto fork=studio::compile(copy);std::puts(pm::utf8(fork.log).c_str());
            CHECK(fork.entry.active());studio::load(fork);CHECK(fork.entry.module->handle);
        }
    }
    auto localId=good.entry.installed.id;
    auto selected=s.find(localId);
    CHECK(selected&&s.mutate(Remove,size_t(selected-s.entries.data())));
    s.commit(profile);
    CHECK(!pm::fs::exists(lua/"build"/(good.entry.localBuild+".dat")));
    CHECK(pm::fs::exists(lua/"main.lua")&&pm::fs::exists(lua/"plugin.json"));
    pm::fs::remove_all(profile);
}
