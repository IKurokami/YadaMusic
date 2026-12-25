#pragma once
// Test-only, loopback-only HTTP origin. Serves the generated test tones
// through actual WinHTTP requests and deliberately interrupts selected ranges.
#include <winsock2.h>
#include <ws2tcpip.h>
#include "platform.h"
#include <atomic>
#include <fstream>
#include <thread>
#include <charconv>
#include <string>
#include <vector>

class StreamOrigin {
    struct Startup {
        Startup(){
            WSADATA info{};
            if(WSAStartup(MAKEWORD(2,2),&info)!=0)throw std::runtime_error("Winsock startup failed");
        }
        ~Startup(){WSACleanup();}
    } winsock;
    struct Socket {
        SOCKET s;
        ~Socket(){if(s!=INVALID_SOCKET)closesocket(s);}
    } server{WSASocketW(AF_INET,SOCK_STREAM,IPPROTO_TCP,nullptr,0,WSA_FLAG_NO_HANDLE_INHERIT)};
    std::string one,two,sample;
    std::atomic<bool> interrupted{},temporary{};
    std::vector<std::jthread> requests;
    std::jthread listener;
    static std::string recording(const pm::fs::path& name){
        auto path=pm::exeDir()/L"test-signals"/name;
        std::ifstream f(path,std::ios::ate|std::ios::binary);
        if(!f||f.tellg()<=0||f.tellg()>64*1024*1024)throw std::runtime_error("Missing test audio");
        std::string data(size_t(f.tellg()),0);f.seekg(0);
        if(!f.read(data.data(),data.size()))throw std::runtime_error("Could not load test audio");
        return data;
    }
    static bool write(SOCKET s,std::string_view data){
        while(!data.empty()){
            auto n=send(s,data.data(),int(std::min<size_t>(data.size(),9831)),0);
            if(n<=0)return false;
            data.remove_prefix(n);
        }
        return true;
    }
    static bool number(std::string_view s,size_t& result){
        auto [end,ec]=std::from_chars(s.data(),s.data()+s.size(),result);
        return ec==std::errc{}&&end==s.data()+s.size();
    }
    void serve(SOCKET sock,std::stop_token stop)try{
        Socket peer{sock};
        DWORD timeout=2000;
        setsockopt(sock,SOL_SOCKET,SO_RCVTIMEO,reinterpret_cast<char*>(&timeout),sizeof(timeout));
        setsockopt(sock,SOL_SOCKET,SO_SNDTIMEO,reinterpret_cast<char*>(&timeout),sizeof(timeout));
        std::string request;
        while(!request.contains("\r\n\r\n")){
            if(stop.stop_requested()||request.size()>8192)return;
            char buf[2048];int n=recv(sock,buf,sizeof(buf),0);if(n<=0)return;
            request.append(buf,n);
        }
        auto end=request.find(' ',4);
        if(!request.starts_with("GET /")||end==std::string::npos)return;
        auto path=request.substr(4,end-4);
        auto error=[&](int code){
            write(sock,std::format("HTTP/1.1 {} Error\r\nConnection: close\r\nContent-Length: 0\r\n\r\n",code));
        };
        if(path.starts_with("/lyrics/")){
            if(path!="/lyrics/Song%2001"){error(404);return;}
            auto attempt=++lyricRequests;
            if(attempt>1)for(int i=0;i<130&&!stop.stop_requested();++i)Sleep(10);
            std::string text=attempt==1?R"({"syncedLyrics":"[00:22]Server marker"})":R"({"lyrics":"Late answer"})";
            write(sock,std::format("HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nContent-Length: {}\r\nConnection: close\r\n\r\n{}",text.size(),text));
            return;
        }
        if(path=="/stall"){
            for(int i=0;i<220&&!stop.stop_requested();++i)Sleep(10);
            return;
        }
        if(path=="/expired"){error(403);return;}
        if(path=="/busy"){error(429);return;}
        // Exhaust one entire transfer window, then allow the app's new
        // decoder to resume at the requested time.
        if(path=="/drop.m4a"&&dropRequests.fetch_add(1)<4){error(503);return;}
        if(path=="/cooldown.m4a"&&cooldownRequests.fetch_add(1)<3){
            write(sock,"HTTP/1.1 429 Busy\r\nRetry-After: 1\r\nConnection: close\r\nContent-Length: 0\r\n\r\n");
            return;
        }
        if(path=="/transient"&&!temporary.exchange(true)){error(503);return;}
        bool first=path=="/audio.m4a"||path=="/temporary.m4a"||path=="/drop.m4a"||path=="/cooldown.m4a";
        bool second=path=="/next.m4a";
        auto& payload=first?one:second?two:sample;
        auto mime=first||second?"audio/mp4":"application/octet-stream";
        size_t a=0,b=payload.size()-1;
        auto start=request.find("\r\nRange: bytes=");
        bool range=path!="/whole"&&start!=std::string::npos;
        if(range){
            start+=std::string_view("\r\nRange: bytes=").size();
            auto marker=request.find('-',start),line=request.find("\r\n",start);
            std::string_view input=request;
            if(marker==std::string::npos||marker>=line||!number(input.substr(start,marker-start),a)||
               !number(input.substr(marker+1,line-marker-1),b)||a>b||a>=payload.size()){error(416);return;}
            b=std::min(b,payload.size()-1);
        }
        // Keep the third range pending until playback has actually started.
        // Prefetch depth should not decide when the expiry test runs.
        if(path=="/drop.m4a"&&a==320*1024){
            for(int i=0;i<500&&!stop.stop_requested()&&!interruptMid;++i)Sleep(10);
            if(interruptMid&&midRequests.fetch_add(1)<4){error(503);return;}
        }
        if(path=="/temporary.m4a"&&a>=320*1024){
            for(int i=0;i<300&&!stop.stop_requested()&&!expired;++i)Sleep(10);
            if(expired){error(403);return;}
        }
        auto head=std::string(range?"HTTP/1.1 206 Partial Content\r\n":"HTTP/1.1 200 OK\r\n");
        if(range)head+=std::format("Content-Range: bytes {}-{}/{}\r\n",a+(path=="/bad"?5:0),b,payload.size());
        auto etag=(path=="/changed"&&a)?"changed":"test";
        head+=std::format("Content-Length: {}\r\nContent-Type: {}\r\nETag: \"{}\"\r\nConnection: close\r\n\r\n",
                          b-a+1,mime,etag);
        if(!write(sock,head))return;
        auto data=std::string_view(payload).substr(a,b-a+1);
        if(path=="/interrupt"&&!interrupted.exchange(true))data=data.substr(0,1200);
        if(first)audioBytes+=data.size();
        if(second)nextBytes+=data.size();
        write(sock,data);
    }catch(...){}
public:
    pm::Str base;
    std::atomic<bool> expired{};
    std::atomic<unsigned> lyricRequests{};
    std::atomic<unsigned> dropRequests{},midRequests{},cooldownRequests{};
    std::atomic<bool> interruptMid{};
    std::atomic<uint64_t> audioBytes{},nextBytes{};
    auto firstSize()const{return one.size();}
    auto nextSize()const{return two.size();}
    explicit StreamOrigin(const pm::fs::path& first=L"Sweep.m4a"):
        one(recording(first)),two(recording(L"Pulse.m4a")),sample(251*37000,0){
        for(size_t i=0;i<sample.size();i++)sample[i]=char(i%251);
        BOOL exclusive=TRUE;
        sockaddr_in addr{};addr.sin_family=AF_INET;addr.sin_addr.s_addr=htonl(INADDR_LOOPBACK);int bytes=sizeof(addr);
        if(server.s==INVALID_SOCKET||setsockopt(server.s,SOL_SOCKET,SO_EXCLUSIVEADDRUSE,(const char*)&exclusive,sizeof(exclusive))||
           bind(server.s,(sockaddr*)&addr,bytes)||getsockname(server.s,(sockaddr*)&addr,&bytes)||listen(server.s,16))
            throw std::runtime_error("Local test origin unavailable");
        base=std::format(L"http://127.0.0.1:{}",ntohs(addr.sin_port));
        listener=std::jthread([this](std::stop_token stop){
            while(!stop.stop_requested()){
                WSAPOLLFD fd{server.s,POLLRDNORM,0};
                if(WSAPoll(&fd,1,35)<=0)continue;
                auto peer=accept(server.s,nullptr,nullptr);
                if(peer==INVALID_SOCKET)continue;
                requests.emplace_back([this,peer](std::stop_token st){serve(peer,st);});
            }
        });
    }
    ~StreamOrigin(){
        listener.request_stop();if(listener.joinable())listener.join();
        for(auto& thread:requests)thread.request_stop();
        requests.clear();
    }
};
