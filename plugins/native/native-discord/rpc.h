// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <windows.h>
#include <nlohmann/json.hpp>
#include <string>
#include <string_view>
#include <mutex>
#include <memory>
#include <cmath>
#include <ctime>
#include <utility>

namespace presence {
using Json=nlohmann::json;
using std::string;
struct Handle {
    HANDLE h;
    explicit Handle(HANDLE value=nullptr):h(value){}
    Handle(const Handle&)=delete;
    Handle& operator=(const Handle&)=delete;
    ~Handle(){if(valid())CloseHandle(h);}
    bool valid()const{return h&&h!=INVALID_HANDLE_VALUE;}
};
struct Disconnected {};
struct Rejected {};
struct Pipe {
    Handle pipe,event{CreateEventW(nullptr,TRUE,FALSE,nullptr)};
    explicit Pipe(const std::wstring& prefix){
        for(int i=0;i<10&&!pipe.valid();++i){
            auto path=prefix+std::to_wstring(i);
            pipe.h=CreateFileW(path.c_str(),GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_EXISTING,
                FILE_FLAG_OVERLAPPED|SECURITY_SQOS_PRESENT|SECURITY_IDENTIFICATION,nullptr);
        }
        if(!pipe.valid()||!event.valid())throw Disconnected{};
    }
    void transfer(bool write,void* data,DWORD count,DWORD timeout=2200){
        auto p=static_cast<char*>(data);
        auto deadline=GetTickCount64()+timeout;
        while(count){
            OVERLAPPED op{};
            op.hEvent=event.h;ResetEvent(event.h);
            DWORD done{};
            BOOL ok=write?WriteFile(pipe.h,p,count,nullptr,&op):ReadFile(pipe.h,p,count,nullptr,&op);
            if(!ok&&GetLastError()!=ERROR_IO_PENDING)throw Disconnected{};
            auto now=GetTickCount64();
            if(!ok&&WaitForSingleObject(event.h,now>=deadline?0:DWORD(deadline-now))!=WAIT_OBJECT_0){
                CancelIoEx(pipe.h,&op);
                GetOverlappedResult(pipe.h,&op,&done,TRUE);
                throw Disconnected{};
            }
            if(!GetOverlappedResult(pipe.h,&op,&done,FALSE)||done==0)throw Disconnected{};
            p+=done;count-=done;
        }
    }
    void frame(DWORD opcode,const string& payload,DWORD timeout=2200){
        if(payload.size()>65536)throw Rejected{};
        DWORD header[]{opcode,DWORD(payload.size())};
        string packet(reinterpret_cast<char*>(header),sizeof(header));packet+=payload;
        transfer(true,packet.data(),DWORD(packet.size()),timeout);
    }
    Json receive(){
        DWORD header[2]{};
        transfer(false,header,sizeof(header));
        if(header[1]>262144||header[0]==2)throw Disconnected{};
        string data(header[1],'\0');
        transfer(false,data.data(),header[1]);
        if(header[0]==3){frame(4,data);return nullptr;}
        if(header[0]!=1)return nullptr;
        auto message=Json::parse(data);
        auto evt=message.find("evt");
        if(evt!=message.end()&&*evt=="ERROR")throw Rejected{};
        return message;
    }
    void expect(const char* key,const string& val){
        for(int i=0;i<8;i++){
            auto j=receive();
            if(auto f=j.find(key);f!=j.end()&&*f==val)return;
        }
        throw Disconnected{};
    }
    void connect(const string& id){
        frame(0,Json{{"v",1},{"client_id",id}}.dump());
        expect("evt","READY");
    }
    void publish(Json activity,unsigned serial,bool closing=false){
        auto nonce=std::to_string(serial);
        Json args={{"pid",GetCurrentProcessId()},{"activity",std::move(activity)}};
        frame(1,Json{{"cmd","SET_ACTIVITY"},{"args",std::move(args)},{"nonce",nonce}}.dump(),closing?200:2200);
        if(!closing)expect("nonce",nonce);
    }
    void service(){
        DWORD available{};
        if(!PeekNamedPipe(pipe.h,nullptr,0,nullptr,&available,nullptr))throw Disconnected{};
        if(available)receive();
    }
};
inline string trimText(string text){
    if(text.size()>124){
        size_t cut=124;
        while(cut&&(static_cast<unsigned char>(text[cut])&192)==128)--cut;
        text.resize(cut);text+="…";
    }
    if(text.size()==1)text+=" ·";
    return text;
}
struct Song {
    string title,artist,album,video;
    double start{},duration{};
    bool playing{},art{},link{},timer{};
    string artwork;
    bool publicVideo()const{
        return video.size()==11&&video.find_first_not_of("0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz_-")==video.npos;
    }
    string cover()const{
        if(!art||!publicVideo())return {};
        // Only pass a public thumbnail path to Discord, never signed query
        // strings, private artwork services, file paths or local URLs.
        std::string_view url(artwork);
        url=url.substr(0,url.find_first_of("?#"));
        if(url.size()<=256&&url.find_first_not_of(
                "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789:/-_.=~")==url.npos){
            for(auto prefix:{"https://lh3.googleusercontent.com/","https://yt3.googleusercontent.com/",
                             "https://yt3.ggpht.com/"}){
                if(url.starts_with(prefix)&&url.size()>std::string_view(prefix).size())return string(url);
            }
        }
        return "https://i.ytimg.com/vi/"+video+"/hqdefault.jpg";
    }
    bool same(const Song& other)const{
        return title==other.title&&artist==other.artist&&video==other.video&&album==other.album&&
            art==other.art&&link==other.link&&timer==other.timer&&(!art||artwork==other.artwork)&&
            playing==other.playing&&duration==other.duration&&(!playing||std::abs(start-other.start)<1.8);
    }
    Json activity()const{
        if(title.empty())return nullptr;
        Json data={{"type",2},{"details",trimText(title)},{"state",trimText(playing?
            (artist.empty()?"YadaMusic":artist):("Paused · "+(artist.empty()?"YadaMusic":artist)))}};
        if(timer&&playing&&start>0){
            data["timestamps"]["start"]=int64_t(start);
            if(duration>1)data["timestamps"]["end"]=int64_t(start+duration);
        }
        if(auto url=cover();!url.empty())data["assets"]={{"large_image",url},
            {"large_text",trimText(album.empty()?title:album)}};
        if(publicVideo()&&link)data["buttons"]=Json::array({{{"label","Listen on YouTube Music"},
            {"url","https://music.youtube.com/watch?v="+video}}});
        return data;
    }
};
struct State {
    Handle stop{CreateEventW(nullptr,TRUE,FALSE,nullptr)},change{CreateEventW(nullptr,FALSE,FALSE,nullptr)};
    std::mutex mutex;
    string id,status;
    Song song;
    unsigned revision=0;
    bool stopped()const{return WaitForSingleObject(stop.h,0)!=WAIT_TIMEOUT;}
    void update(Song next,bool force=false){
        std::lock_guard lock(mutex);
        if(force||!song.same(next)){
            song=std::move(next);++revision;SetEvent(change.h);
        }
    }
    void run(auto wake,const std::wstring& prefix=L"\\\\?\\pipe\\discord-ipc-"){
        auto announce=[&](string value){
            {std::lock_guard lock(mutex);if(value==status)return;status=std::move(value);}
            wake();
        };
        // Serialize retiring and replacement sessions so an old clear cannot
        // erase the new activity after a settings change.
        static std::mutex sessions;
        std::lock_guard session(sessions);
        HANDLE signals[]{stop.h,change.h};
        DWORD delay=2500;
        unsigned serial=0;
        while(!stopped()){
            bool empty;
            {std::lock_guard lock(mutex);empty=song.title.empty();}
            if(empty){
                announce("Waiting for a track");
                if(WaitForMultipleObjects(2,signals,FALSE,INFINITE)!=WAIT_OBJECT_0+1)return;
                continue;
            }
            try{
                Pipe pipe(prefix);pipe.connect(id);
                unsigned sent=0;
                ULONGLONG earliest=0;
                while(!stopped()){
                    Song next;unsigned rev;
                    {std::lock_guard lock(mutex);next=song;rev=revision;}
                    if(next.title.empty())break;
                    auto time=GetTickCount64();
                    if(sent!=rev&&time>=earliest){
                        pipe.publish(next.activity(),++serial);sent=rev;
                        earliest=GetTickCount64()+4000;delay=2500;
                        announce(next.playing?"Sharing now":"Sharing paused status");
                    }
                    time=GetTickCount64();
                    DWORD wait=sent==rev?15000:earliest>time?DWORD(earliest-time):0;
                    if(WaitForMultipleObjects(2,signals,FALSE,wait)==WAIT_TIMEOUT)pipe.service();
                }
                if(sent)pipe.publish(nullptr,++serial,true);
                continue;
            }catch(const Rejected&){
                announce("Discord rejected the activity. Check the Application ID.");
                delay=60000;
            }catch(...){announce("Waiting for Discord Desktop");}
            if(WaitForMultipleObjects(2,signals,FALSE,delay)==WAIT_OBJECT_0)return;
            delay=std::min<DWORD>(delay*2,60000);
        }
    }
};
}