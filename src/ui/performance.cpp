// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/performance_actions.h"
#include <nlohmann/json.hpp>
#include <shlobj.h>

namespace pm {
namespace {
using Json=nlohmann::json;
using D=Decks;
using namespace performance;
constexpr View formats[]{L"MP4",L"WAV",L"FLAC"};
constexpr View codecs[]{L"H.264",L"HEVC",L"AV1",L"NVENC",L"Intel QSV",L"AMD AMF"};
constexpr int heights[]{1080,1440,2160};
constexpr View names[]{L"Voice",L"Drums",L"Bass",L"Music"};
fs::path takeRoot(){
    PWSTR p=nullptr;check(SHGetKnownFolderPath(FOLDERID_Videos,KF_FLAG_CREATE,nullptr,&p));
    fs::path root(p);CoTaskMemFree(p);return root/L"YadaMusic";
}
Str timestamp(){
    SYSTEMTIME t{};GetLocalTime(&t);
    return std::format(L"{:04}-{:02}-{:02} {:02}-{:02}-{:02}-{:03}",t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,t.wSecond,t.wMilliseconds);
}
void saveJson(const fs::path& file,const Json& data){
    std::ofstream f(file,std::ios::binary);
    f<<data.dump(-1,' ',false,Json::error_handler_t::replace);f.close();
    if(!f)throw std::runtime_error("Cannot save performance");
}
bool invokeStudio(const fs::path& task,std::stop_token stop){
    auto studio=exeDir()/L"studio";
    auto python=studio/L"engine"/L"Scripts"/L"python.exe";
    if(!fs::exists(python))python=studio/L"engine"/L"python.exe";
    Str cmd=std::format(L"\"{}\" -I \"{}\" \"{}\"",python.native(),(studio/L"performance.py").native(),task.native());
    Handle job(CreateJobObjectW(nullptr,nullptr));
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION info{};
    info.BasicLimitInformation.LimitFlags=JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    if(!job||!SetInformationJobObject(job,JobObjectExtendedLimitInformation,&info,sizeof(info)))return false;
    STARTUPINFOW si{sizeof(si)};
    PROCESS_INFORMATION pi{};
    if(!CreateProcessW(python.c_str(),cmd.data(),nullptr,nullptr,FALSE,
            CREATE_SUSPENDED|CREATE_NO_WINDOW|BELOW_NORMAL_PRIORITY_CLASS,nullptr,studio.c_str(),&si,&pi))return false;
    Handle process(pi.hProcess),thread(pi.hThread);
    if(!AssignProcessToJobObject(job,process)||ResumeThread(thread)==DWORD(-1)){
        TerminateProcess(process,1);return false;
    }
    std::stop_callback cancel(stop,[&]{TerminateJobObject(job,1);});
    DWORD code=1;
    return WaitForSingleObject(process,INFINITE)==WAIT_OBJECT_0&&GetExitCodeProcess(process,&code)&&!code;
}
}
void App::tickTake(bool finish){
    auto& s=decks.session;
    if(!s.tape)return;
    auto& m=decks.mix;
    if(current!=s.recorded[0]||decks.deck[1].id!=s.recorded[1]||s.tape->failed||!s.events)finish=true;
    if(finish)audio->capture.detach();
    auto sample=static_cast<long long>(s.tape->head.load());
    if(!finish&&s.samples==sample&&sample>0)return;
    if(!finish&&sample==0&&s.status==L"Armed")return;
    if(!finish&&sample==0)s.status=L"Armed";
    auto row=[&](int i){
        auto& channel=m.side[i];
        auto eq=m.strip(i);
        Json gains=Json::array();
        for(int j=0;j<4;++j)gains.push_back(channel.parts.level(j));
        int pad=0;
        auto& held=decks.contact;
        if(held.active&&held.button.slot==i&&held.button.arg>=D::Pad&&held.button.arg<D::Pad+8)
            pad=int(held.button.arg-D::Pad)+1;
        else if(channel.pads)for(int k=0;k<8;++k)if(channel.pads&(257u<<k)){pad=k+1;break;}
        return Json::array({std::clamp(deckPosition(i),0.,86400.),gains,
            {eq.trim,eq.high,eq.mid,eq.low,eq.filter,eq.level},pad,playing&&(i?m.runB:!m.holdA),
            {channel.parts.pulse,channel.parts.fx,channel.parts.slice,channel.parts.send==0,channel.parts.duck,
             held.active&&held.button.slot==i&&held.button.arg==D::Jog}});
    };
    auto fxState=[&](int i){
        auto& unit=m.beat(i);
        return Json::array({m.fxOn?unit.effect:0,m.route,unit.division,unit.depth});
    };
    auto snapshot=Json::array({m.cross,fxState(0),row(0),row(1),audio->meterA.load(),audio->meterB.load(),
                            fxState(1),m.linked,m.tempo(0),m.tempo(1)});
    s.events<<Json::array({sample,snapshot}).dump()<<'\n';
    s.samples=sample;
    if(finish){
        KillTimer(hwnd,1828);
        s.events.close();
        auto tape=std::shared_ptr<performance::Tape>(std::move(s.tape));
        tape->finish=true;
        s.busy=true;s.status=L"Saving take…";
        s.worker.enqueue([this,tape,ok=bool(s.events)&&sample>=2400]{
            if(tape->writer.joinable())tape->writer.join();
            post([this,good=ok&&!tape->failed]{
                auto& t=decks.session;
                t.busy=false;
                if(good){
                    t.in=0;t.out=t.samples;
                    t.takes.push_back(t.folder);t.take=int(t.takes.size())-1;
                    t.status=L"Saved  ·  "+timeText(t.samples/48000.);
                    t.open=true;t.target=2;
                }else{
                    t.status=L"Take incomplete · check disk space and playback";
                    t.samples=t.in=t.out=0;
                }
                request();
            });
        });
    }
}
void App::runPerformance(int command,int side){
    auto& s=decks.session;
    if(s.busy||s.tape)return;
    const bool prep=command==D::Prepare;
    auto runtime=exeDir()/L"studio"/L"engine";
    if(!fs::exists(runtime/L"python.exe")&&!fs::exists(runtime/L"Scripts"/L"python.exe")){
        showToast(L"Set up Studio first · run studio/prepare-performance.ps1 in the Full folder");
        return;
    }
    Json job;
    auto& d=decks.deck[side];auto id=d.id;
    fs::path destination;
    auto dir=cfg.root/L"Remix";
    fs::create_directories(dir);
    if(prep){
        auto t=song(id);
        if(!t||t->online()||t->path.empty()||!fs::is_regular_file(t->path)){
            showToast(L"Prepare stems from a local audio file");return;
        }
        auto hash=stableId(t->path+std::to_wstring(t->modified)+(s.fine?L".ft":L".base"));
        destination=dir/L"stems"/(std::to_wstring(hash)+L".f32");
        job={{"op","prepare"},{"source",utf8(t->path)},{"file",utf8(destination.native())},{"model",s.fine?"htdemucs_ft":"htdemucs"}};
    }else{
        if(!s.samples||s.out<=s.in){showToast(L"Record a take before exporting");return;}
        int format=command==D::MonitorTake?1:s.format;
        destination=s.folder.parent_path()/((command==D::MonitorTake?L"Listen ":L"Mix ")+timestamp()+std::array{L".mp4",L".wav",L".flac"}[format]);
        job={{"op","export"},{"folder",utf8(s.folder.native())},{"output",utf8(destination.native())},
             {"first",s.in},{"end",s.out},{"omit",Json::array({s.cutFirst,s.cutEnd})},{"fps",s.fps},{"height",heights[s.quality]},
             {"codec",s.codec},{"portrait",s.portrait},{"master",s.master},{"player",utf8((exeDir()/L"YadaMusic.exe").native())}};
    }
    auto task=dir/(L"job "+timestamp()+L".json");
    saveJson(task,job);
    s.cancel=std::stop_source{};
    s.busy=true;s.status=prep?L"Preparing stems and beat grid…":L"Rendering take…";
    s.worker.enqueue([this,task,destination,side,command,prep,id,stop=s.cancel.get_token()]{
        Json data;
        bool ok=false;
        try{
            ok=invokeStudio(task,stop)&&fs::is_regular_file(destination);
            if(ok&&prep){
                auto info=destination;info.replace_extension(L".json");
                std::ifstream f(info);data=Json::parse(std::istreambuf_iterator<char>(f),std::istreambuf_iterator<char>{});
                ok=fs::file_size(destination)==data.at("samples").get<uint64_t>()*32;
            }
        }catch(...){ok=false;}
        std::error_code ignored;fs::remove(task,ignored);
        post([this,ok,cancelled=stop.stop_requested(),destination,side,command,prep,id,data=std::move(data)]{
            auto& state=decks.session;state.busy=false;
            auto& item=decks.deck[side];
            if(cancelled)state.status=L"Cancelled";
            else if(!ok)state.status=prep?L"Preparation failed · check Remix/engine.log":L"Export failed · check encoder or Remix/engine.log";
            else if(prep){
                if(item.id==id&&!fx.automatic.mode){
                    item.prepared=destination;item.musicalKey=wide(data.at("key").get<std::string>());
                    item.beats=data.at("beats").get<std::vector<double>>();
                    item.downbeats=data.at("bars").get<std::vector<double>>();
                    item.sections=data.at("sections").get<std::vector<double>>();
                    double bpm=data.at("bpm").get<double>();
                    if(bpm>=40&&bpm<=240&&item.beats.size()>=8)
                        item.grid={bpm,item.downbeats.empty()?item.beats.front():item.downbeats.front(),1,int(item.beats.size())};
                    decks.mix.side[side].parts.file=destination;
                    state.status=side?L"Deck B ready":L"Deck A ready";publishDecks();
                }else state.status=L"Stems cached · track changed";
            }else{
                state.output=destination;state.status=L"Saved  ·  "+destination.filename().native();
                if(command==D::MonitorTake)openExternal(destination.native(),L"Open the take in Videos");
            }
            request();
        });
    });
}

void App::performanceAction(Action a){
    auto& s=decks.session;
    if(together.guest()||fx.automatic.mode||a.slot<0||a.slot>1)return;
    int i=a.slot;
    auto& d=decks.deck[i];auto& p=decks.mix.side[i].parts;
    try{
        if(a.arg==PageExport&&!s.loaded&&!s.tape&&!s.busy){
            s.loaded=true;
            auto root=cfg.hidden?cfg.root/L"Takes":takeRoot();
            if(fs::exists(root)){
                for(auto& f:fs::directory_iterator(root)){
                    auto path=f.path();
                    if(path.filename().native().starts_with(L"Take ")&&f.is_directory()&&
                       fs::is_regular_file(path/L"session.json")&&fs::is_regular_file(path/L"moves.jsonl")&&
                       fs::is_regular_file(path/L"master.f32")&&fs::file_size(path/L"master.f32")>=19200&&
                       std::ranges::find(s.takes,path)==s.takes.end())s.takes.push_back(path);
                }
                std::ranges::sort(s.takes);
                if(!s.takes.empty()){
                    if(s.folder.empty()||!s.samples){
                        s.folder=s.takes.back();s.samples=s.out=fs::file_size(s.folder/L"master.f32")/8;
                        s.status=s.folder.filename().native();
                    }
                    s.take=int(std::ranges::find(s.takes,s.folder)-s.takes.begin());
                }
            }
        }
        if(a.arg==D::ShowLive||a.arg>=PageStems&&a.arg<=PageExport){
            int index=a.arg==D::ShowLive?0:int(a.arg-PageStems);
            s.open=!s.open||s.target!=index;
            s.target=index;
            if(s.open){
                for(auto& channel:decks.mix.side)if(!channel.parts.fx)channel.parts.fx=-1;
                if(active())publishDecks();
            }
        }else if(a.arg==D::CancelJob){
            if(s.busy)s.cancel.request_stop();
        }
        else if(a.arg==D::Folder){
            auto root=takeRoot();fs::create_directories(root);
            openExternal(root.native(),L"Open Videos / YadaMusic");
        }else if(a.arg==D::Record){
            if(s.tape){tickTake(true);return;}
            if(!active()||s.busy){showToast(L"Load a local track and finish preparation first");return;}
            Json entries=Json::array();
            for(auto& deck:decks.deck){
                auto t=song(deck.id);
                if(!t||t->online()||t->path.empty()){
                    showToast(L"Record using local audio files on both decks");return;
                }
                Json cues=Json::array();
                for(auto& cue:deck.hot)cues.push_back(cue.value_or(0.));
                entries.push_back({{"title",utf8(t->title)},{"artist",utf8(t->artist)},{"source",utf8(t->path)},
                    {"duration",t->duration>0?t->duration:1.},{"bpm",std::clamp(deck.bpm()?deck.bpm():120.,40.,240.)},
                    {"phase",deck.phase()},{"wave",deck.envelope},{"cues",cues}});
            }
            auto folder=(cfg.hidden?cfg.root/L"Takes":takeRoot())/(L"Take "+timestamp());
            fs::create_directories(folder);
            saveJson(folder/L"session.json",{{"decks",entries},{"title","Live session"},
                {"bpm",std::clamp(decks.mix.tempo(0)>0?decks.mix.tempo(0):120.,45.,240.)},
                {"scenes",Json::array({Json::array({0,"Live mix"})})}});
            auto tape=std::make_unique<performance::Tape>(folder/L"master.f32");
            s.events.open(folder/L"moves.jsonl",std::ios::binary);
            if(!s.events||!SetTimer(hwnd,1828,16,nullptr)){
                s.events.close();showToast(L"Cannot create the take");return;
            }
            s.folder=folder;s.samples=0;s.in=s.out=s.cutFirst=s.cutEnd=0;
            s.recorded={decks.deck[0].id,decks.deck[1].id};
            s.tape=std::move(tape);s.status=L"Recording";
            publishDecks();tickTake();audio->capture.live=s.tape.get();
        }else if(a.arg==D::Prepare||a.arg==D::Render||a.arg==D::MonitorTake)runPerformance(int(a.arg),i);
        else if(a.arg==D::Format)s.format=(s.format+1)%3;
        else if(a.arg==D::Quality)s.quality=(s.quality+1)%3;
        else if(a.arg==D::Rate)s.fps=90-s.fps;
        else if(a.arg==D::Codec)s.codec=(s.codec+1)%6;
        else if(a.arg==D::Shape)s.portrait=!s.portrait;
        else if(a.arg==D::Mastering)s.master=!s.master;
        else if(a.arg==D::Model)s.fine=!s.fine;
        else if(a.arg==PreviousTake||a.arg==NextTake){
            if(s.busy||s.tape||s.takes.empty())return;
            int n=int(s.takes.size());
            s.take=(s.take+n+(a.arg==NextTake?1:-1))%n;
            s.folder=s.takes[s.take];
            s.in=s.cutFirst=s.cutEnd=0;s.samples=s.out=fs::file_size(s.folder/L"master.f32")/8;
            s.status=s.folder.filename().native();
        }else if(a.arg==SetCut||a.arg==ClearCut){
            if(s.tape||s.busy||!s.samples)return;
            if(a.arg==SetCut){
                if(s.in<2400||s.out>s.samples-2400){showToast(L"Set In and Out inside the take first");return;}
                s.cutFirst=s.in;s.cutEnd=s.out;s.in=0;s.out=s.samples;
            }else s.cutFirst=s.cutEnd=0;
        }else if(a.arg==D::InTrim||a.arg==D::OutTrim||a.arg==ClearTrim){
            if(s.tape||s.busy||!s.samples)return;
            if(a.arg==ClearTrim){s.in=0;s.out=s.samples;}
            else if(a.arg==D::InTrim)s.in=std::clamp(s.in+(i?12000:-12000),0LL,(s.cutEnd?s.cutFirst:s.out)-2400);
            else s.out=std::clamp(s.out+(i?12000:-12000),(s.cutEnd?s.cutEnd:s.in)+2400,s.samples);
        }else{
            if(!active())return;
            if(a.arg==D::DeckSelect)s.selected=i;
            else if(a.arg==Slip)s.slip[i]=!s.slip[i];
            else if(a.arg==D::ResetParts){
                auto file=p.file;p={};p.file=file;
            }else if(a.arg>=D::Slice&&a.arg<D::Slice+8){
                p.slice=int(a.arg-D::Slice);p.fx=1;++p.pulse;
            }else if(a.arg>=D::Trick&&a.arg<D::Trick+5){
                p.fx=2+int(a.arg-D::Trick);++p.pulse;
            }else if(a.arg>=Section&&a.arg<Section+8){
                auto j=a.arg-Section;
                if(j<d.sections.size())deckSeek(i,d.sections[j]);
                else showToast(L"Prepare a longer track to find section changes");
            }else if(a.arg==Jump){
                if(d.downbeats.empty()){showToast(L"Prepare stems first to detect downbeats");return;}
                auto it=std::upper_bound(d.downbeats.begin(),d.downbeats.end(),deckPosition(i)+.05);
                if(it!=d.downbeats.end())deckSeek(i,*it);
            }else if(p.file.empty()){showToast(L"Prepare stems on this deck first");return;}
            else if(a.arg>=TonePad&&a.arg<TonePad+4){
                auto& color=p.tone[a.arg-TonePad];
                color=color==0?45:color>0?-45:0;
            }else if(a.arg>=EchoPad&&a.arg<EchoPad+4){
                int k=int(a.arg-EchoPad);
                p.echo=p.echo==k?-1:k;
            }
            else if(a.arg==D::Duck)p.duck=!p.duck;
            else if(a.arg==D::Chop)p.send=p.send==0?-1:0;
            else if(a.arg>=D::Stem&&a.arg<D::Stem+4){
                auto& level=p.gain[a.arg-D::Stem];level=level?0:100;
            }else if(a.arg>=D::StemSolo&&a.arg<D::StemSolo+4){
                int n=int(a.arg-D::StemSolo);p.solo=p.solo==n?-1:n;
            }else if(a.arg>=D::SwapStem&&a.arg<D::SwapStem+4){
                auto& q=decks.mix.side[1-i].parts;
                if(q.file.empty()){showToast(L"Prepare both decks before swapping");return;}
                int k=int(a.arg-D::SwapStem);
                if(p.gain[k]&&q.gain[k])p.gain[k]=0;
                else std::swap(p.gain[k],q.gain[k]);
                p.solo=q.solo=-1;
            }
            publishDecks();
        }
    }catch(...){showToast(L"Check the local file and free space in Videos");}
    request();
}

float App::performancePanel(float x,float y,float w,bool draw){
    auto& s=decks.session;
    bool narrow=w<640;
    float height=46;
    if(s.open)height+=s.target==0?258.f:s.target==1?197.f:281.f;
    if(narrow&&!s.open)height+=42;
    if(!draw)return height;
    int i=s.selected;
    auto& d=decks.deck[i];auto& p=decks.mix.side[i].parts;
    
    auto button=[&](Id id,int slot,Rect r,View label,bool selected=false,bool disabled=false){
        auto bg=selected?theme.accent:theme.high;
        auto ink=selected?theme.onAccent:theme.ink;
        if(disabled){
            canvas.box(r,canvas.bigSur?7:15,theme.low);
            canvas.text(label,r,12,theme.sub.alpha(.65f),600,Mid);return;
        }
        pill({A::Deck,id,slot},r,0,label,bg,ink,selected,r.w<85?11.5f:13.f);
    };
    auto rect=[&](int index,int n,float h=34.f){
        return Rect{x+index*(w+4)/n,y,(w+4)/n-4,h};
    };
    float rec=narrow?100:126;
    bool busy=s.busy||s.tape;
    connected({x,y,w-rec-6,38},{
        {{A::Deck,PageStems},0,L"Stems",s.open&&s.target==0,Tone::Soft,true},
        {{A::Deck,PagePads},0,L"Pads",s.open&&s.target==1,Tone::Soft,true},
        {{A::Deck,PageExport},0,L"Export",s.open&&s.target==2,Tone::Soft,true}
    },false,narrow?12.f:14.f);
    auto caption=s.tape?L"Stop  "+timeText(double(s.tape->head.load())/48000.):s.busy?Str(L"Cancel"):Str(L"Record");
    pill({A::Deck,s.busy?D::CancelJob:D::Record},{x+w-rec,y,rec,38},0,caption,
        s.tape?Color::rgb(0xb82341):theme.tint,s.tape?Color::rgb(0xffffff):theme.onTint,false,13);
    y+=46;
    if(!s.open){
        if(narrow)canvas.text(s.status,{x+6,y,w-12,30},13,theme.sub,600);
        return height;
    }
    if(s.target<2){
        float sw=std::min(220.f,w*.42f);
        connected({x,y,sw,34},{
            {{A::Deck,D::DeckSelect,0},0,L"Deck A",!i,Tone::Soft,true},
            {{A::Deck,D::DeckSelect,1},0,L"Deck B",bool(i),Tone::Soft,true}
        },false,12);
        auto status=d.musicalKey.empty()?s.status:d.musicalKey+std::format(L"   ·   {} bars",d.downbeats.size());
        if(s.busy||s.status.find(L"failed")!=Str::npos)status=s.status;
        if(s.target==0&&!p.file.empty())button(D::ResetParts,i,{x+w-72,y,72,34},L"Reset");
        canvas.text(status,{x+sw+9,y,w-sw-18-(s.target==0&&!p.file.empty()?76:0),34},13,theme.sub,620);
        y+=42;
    }
    if(s.target==0){
        for(int k=0;k<4;++k){
            auto r=rect(k,4,55);
            studioFader(r,{A::DeckValue,D::StemGain+k,i},names[k],p.gain[k],0,125,
                std::to_wstring(p.gain[k])+L"%",groups::grid(0,k,1,4,18,6));
        }
        y+=60;
        for(int k=0;k<4;++k){
            button(D::Stem+k,i,rect(2*k,8),L"Mute",!p.gain[k],p.file.empty());
            button(D::StemSolo+k,i,rect(2*k+1,8),L"Solo",p.solo==k,p.file.empty());
        }
        y+=38;
        for(int k=0;k<4;++k)button(D::SwapStem+k,i,rect(k,4),Str(L"Swap ")+Str(names[k]),false,p.file.empty());
        y+=38;
        for(int k=0;k<4;++k){
            button(TonePad+k,i,rect(2*k,8),p.tone[k]>0?L"Air":p.tone[k]<0?L"Warm":L"Tone",p.tone[k]!=0,p.file.empty());
            button(EchoPad+k,i,rect(2*k+1,8),L"Echo",p.echo==k,p.file.empty());
        }
        y+=38;
        button(D::Prepare,i,rect(0,4),p.file.empty()?L"Prepare":L"Prepared",true,busy);
        button(D::Model,i,rect(1,4),s.fine?L"Fine · 4×":L"Standard",s.fine,busy);
        button(D::Duck,i,rect(2,4),L"Sidechain",p.duck!=0,p.file.empty());
        button(D::Chop,i,rect(3,4),L"Vocal chop",p.send==0,p.file.empty());
    }else if(s.target==1){
        canvas.text(L"Slice  ·  last 4 beats",{x+6,y,w-110,29},13,theme.sub,640);
        button(Slip,i,{x+w-101,y,101,29},L"Slip jog",s.slip[i]);
        y+=34;
        for(int k=0;k<8;++k)button(D::Slice+k,i,rect(k,8),std::to_wstring(k+1),p.fx==1&&p.slice==k);
        y+=39;
        constexpr View labels[]{L"Roll",L"Backspin",L"Brake",L"Echo",L"Gate FX"};
        for(int k=0;k<5;++k)button(D::Trick+k,i,rect(k,5),labels[k],p.fx==k+2);
        y+=39;
        button(Jump,i,rect(0,5),L"Next bar");
        for(int k=0;k<8;++k){
            auto r=rect(k+2,10);
            bool found=k<int(d.sections.size());
            button(Section+k,i,r,found?timeText(d.sections[k]):L"–",false,!found);
        }
    }else{
        const bool unavailable=!s.samples||busy;
        float u=std::min(124.f,w*.29f);
        button(PreviousTake,0,{x,y,u*.5f-2,34},L"‹",false,busy||s.takes.size()<2);
        button(NextTake,0,{x+u*.5f,y,u*.5f-2,34},L"›",false,busy||s.takes.size()<2);
        auto text=s.status.empty()?Str(L"Record a local mix to start"):s.status;
        canvas.text(text,{x+u+8,y,w-u-110,34},13,theme.sub,620);
        button(D::Folder,0,{x+w-98,y,98,34},L"Videos");
        y+=40;
        // Each side of the selection grabs the nearest handle, but drags over the whole take.
        Rect timeline{x+6,y,w-12,32};
        float left=timeline.x+4,spanWidth=timeline.w-8;
        auto mark=[&](long long frame){return left+float(double(frame)/std::max(1LL,s.samples))*spanWidth;};
        float a=mark(s.in),b=mark(s.out),middle=(a+b)*.5f;
        canvas.box({left,y+12,spanWidth,8},4,theme.muted);
        if(!unavailable){
            canvas.box({a,y+12,b-a,8},4,theme.accent);
            if(s.cutEnd)canvas.box({mark(s.cutFirst),y+12,mark(s.cutEnd)-mark(s.cutFirst),8},3,theme.low);
            for(int edge=0;edge<2;++edge){
                Rect area=edge?Rect{middle,y,timeline.r()-middle,32}:Rect{timeline.x,y,middle-timeline.x,32};
                auto& n=node({A::DeckValue,edge?D::OutTrim:D::InTrim},area,edge?L"Trim end":L"Trim start");
                n.range=true;n.lo=0;n.hi=s.samples/48000.;n.value=(edge?s.out:s.in)/48000.;
                n.track=screen(timeline);n.status=timeText(n.value);
                float radius=5+2*n.hover.unit()+2*n.press.unit();
                canvas.box({(edge?b:a)-radius,y+4,2*radius,24},radius,theme.accent);
            }
        }
        y+=36;
        button(D::InTrim,0,rect(0,6),L"In −",false,unavailable);
        button(D::InTrim,1,rect(1,6),L"In +",false,unavailable);
        auto span=std::format(L"{:.2f} – {:.2f} s",s.in/48000.,s.out/48000.);
        button(ClearTrim,0,{rect(2,6).x,y,2*rect(2,6).w+4,34},span,false,unavailable);
        button(D::OutTrim,0,rect(4,6),L"Out −",false,unavailable);
        button(D::OutTrim,1,rect(5,6),L"Out +",false,unavailable);
        y+=40;
        auto cut=s.cutEnd?std::format(L"Cut  {:.2f} – {:.2f} s",s.cutFirst/48000.,s.cutEnd/48000.):Str(L"Remove In to Out");
        button(SetCut,0,rect(0,2),cut,s.cutEnd!=0,unavailable);
        button(ClearCut,0,rect(1,2),L"Undo cut",false,!s.cutEnd||busy);
        y+=40;
        button(D::Format,0,rect(0,4),formats[s.format],true);
        button(D::Quality,0,rect(1,4),std::to_wstring(heights[s.quality])+L"p",false,s.format!=0);
        button(D::Rate,0,rect(2,4),std::to_wstring(s.fps)+L" fps",false,s.format!=0);
        button(D::Shape,0,rect(3,4),s.portrait?L"9 : 16":L"16 : 9",false,s.format!=0);
        y+=40;
        button(D::Codec,0,rect(0,4),codecs[s.codec],false,s.format!=0);
        button(D::Mastering,0,rect(1,4),L"Master",s.master);
        button(D::MonitorTake,0,rect(2,4),L"Listen",false,unavailable);
        button(D::Render,0,rect(3,4),L"Export",true,unavailable);
        y+=38;
        canvas.text(L"Videos / YadaMusic   ·   48 kHz stereo   ·   trim ±0.25 s",{x+5,y,w-10,19},12,theme.sub,580);
    }
    return height;
}
}
