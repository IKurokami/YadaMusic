// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <windows.h>
#include <sddl.h>
#include <cstdint>
#include <string>
#include <array>
#include <atomic>
#include <utility>
#include <chrono>
#include <functional>

namespace yada::wire {
using U=uint32_t;
inline constexpr U signature=0x42544d59;
inline constexpr uint16_t version=1;
enum class Op:uint16_t { Hello=1,Welcome,Create,Resize,Destroy,Layout,Removed,Tap,Ping,Pong,Hover };
enum Capability:U { Surface=1, Pointer=2, Dynamic=4, Multiple=8, Style=16, HoverInput=32 };
enum Flag:U { Visible=1,Vertical=2,Dark=4,HighContrast=8,RightClick=16,Leave=32 };
inline constexpr U required=Surface|Pointer|Dynamic|Style,capabilities=required|Multiple|HoverInput;
inline constexpr U maxSlots=16,heartbeat=5000,lease=16000;
struct Message {
    U magic=signature;
    uint16_t revision=version;
    Op op{};
    U flags{},slot{},serial{},width{},height{},dpi{};
    int32_t x{},y{};
    uint64_t surface{};
    explicit Message(Op value={}):op(value){}
    bool valid()const{
        if(magic!=signature||revision!=version||slot>maxSlots)return false;
        const bool empty=!surface&&!x&&!y&&!dpi&&!height;
        switch(op){
        case Op::Hello:case Op::Welcome:
            return empty&&!slot&&!serial&&!width&&(flags&required)==required;
        case Op::Create:case Op::Resize:
            return empty&&!flags&&!slot&&!serial&&width>=64&&width<=512;
        case Op::Destroy:case Op::Ping:case Op::Pong:
            return empty&&!flags&&!slot&&!width&&!serial;
        case Op::Layout:
            return slot&&serial&&surface&&surface<=UINT32_MAX&&width&&height&&
                width<=4096&&height<=4096&&width*height<=2097152&&dpi>=48&&dpi<=768&&
                !(flags&~U(Visible|Vertical|Dark|HighContrast));
        case Op::Tap:case Op::Hover:
            return slot&&serial&&!surface&&!width&&!height&&!dpi&&x>=0&&y>=0&&x<4096&&y<4096&&
                (!flags||(op==Op::Tap?flags==RightClick:flags==Leave&&!x&&!y));
        case Op::Removed:return slot&&serial&&empty&&!width&&!flags;
        }
        return false;
    }
};
static_assert(sizeof(Message)==48);
struct Handle {
    HANDLE h=nullptr;
    Handle()=default;
    explicit Handle(HANDLE raw):h(raw==INVALID_HANDLE_VALUE?nullptr:raw){}
    Handle(const Handle&)=delete;
    Handle(Handle&& other)noexcept:h(std::exchange(other.h,nullptr)){}
    Handle& operator=(Handle&& other)noexcept{
        if(this!=&other){if(h)CloseHandle(h);h=std::exchange(other.h,nullptr);}
        return *this;
    }
    ~Handle(){if(h)CloseHandle(h);}
    explicit operator bool()const{return h!=nullptr;}
};
inline Handle event(bool manual=false){return Handle(CreateEventW(nullptr,manual,FALSE,nullptr));}
inline std::wstring pipeName(){
    DWORD id{};
    if(!ProcessIdToSessionId(GetCurrentProcessId(),&id))return {};
    return L"\\\\.\\pipe\\YadaMusic.NowPlaying.v1."+std::to_wstring(id);
}
inline std::wstring userSid(HANDLE process){
    HANDLE token{};
    if(!OpenProcessToken(process,TOKEN_QUERY,&token))return {};
    Handle owner(token);
    alignas(TOKEN_USER) unsigned char data[sizeof(TOKEN_USER)+SECURITY_MAX_SID_SIZE];
    DWORD size{};
    if(!GetTokenInformation(token,TokenUser,data,sizeof(data),&size))return {};
    LPWSTR sid=nullptr;
    if(!ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(data)->User.Sid,&sid))return {};
    std::wstring result(sid);LocalFree(sid);return result;
}
inline bool sameUser(HANDLE process,DWORD pid){
    DWORD a{},b{};
    auto self=userSid(GetCurrentProcess());
    return !self.empty()&&self==userSid(process)&&ProcessIdToSessionId(pid,&a)&&
        ProcessIdToSessionId(GetCurrentProcessId(),&b)&&a==b;
}
inline Handle serverPipe(std::wstring name=pipeName()){
    auto sid=userSid(GetCurrentProcess());
    if(sid.empty()||name.empty())return {};
    auto acl=L"D:P(A;;GA;;;"+sid+L")";
    PSECURITY_DESCRIPTOR desc{};
    if(!ConvertStringSecurityDescriptorToSecurityDescriptorW(acl.c_str(),SDDL_REVISION_1,&desc,nullptr))return {};
    SECURITY_ATTRIBUTES sa{sizeof(sa),desc,FALSE};
    Handle h(CreateNamedPipeW(name.c_str(),PIPE_ACCESS_DUPLEX|FILE_FLAG_OVERLAPPED|FILE_FLAG_FIRST_PIPE_INSTANCE,
        PIPE_TYPE_MESSAGE|PIPE_READMODE_MESSAGE|PIPE_REJECT_REMOTE_CLIENTS,1,8192,8192,0,&sa));
    LocalFree(desc);return h;
}
inline Handle clientPipe(std::wstring name=pipeName()){
    if(name.empty())return {};
    Handle pipe(CreateFileW(name.c_str(),GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_EXISTING,
        FILE_FLAG_OVERLAPPED|SECURITY_SQOS_PRESENT|SECURITY_IDENTIFICATION,nullptr));
    DWORD mode=PIPE_READMODE_MESSAGE;
    if(!pipe||!SetNamedPipeHandleState(pipe.h,&mode,nullptr,nullptr))return {};
    return pipe;
}
// Only worker threads own pipe I/O. Every pending request is retired before
// its OVERLAPPED structure or its message can leave scope.
struct Transfer {
    HANDLE pipe;
    Handle done=event(true);
    OVERLAPPED op{};
    bool pending=false;
    explicit Transfer(HANDLE p):pipe(p){op.hEvent=done.h;}
    ~Transfer(){
        if(pending){DWORD n{};CancelIoEx(pipe,&op);GetOverlappedResult(pipe,&op,&n,TRUE);}
    }
    bool start(BOOL success){
        if(!success&&GetLastError()!=ERROR_IO_PENDING)return false;
        pending=true;
        if(success)SetEvent(done.h);
        return true;
    }
    bool finish(bool connect=false){
        pending=false;DWORD n{};
        return GetOverlappedResult(pipe,&op,&n,FALSE)&&(connect||n==sizeof(Message));
    }
    bool wait(HANDLE stop,DWORD ms,bool connect=false){
        HANDLE events[]{stop,done.h};
        return WaitForMultipleObjects(2,events,FALSE,ms)==WAIT_OBJECT_0+1&&finish(connect);
    }
};
inline bool accept(HANDLE pipe,HANDLE stop){
    Transfer io(pipe);
    if(!io.done)return false;
    BOOL ok=ConnectNamedPipe(pipe,&io.op);
    if(!ok&&GetLastError()==ERROR_PIPE_CONNECTED)return true;
    return io.start(ok)&&io.wait(stop,INFINITE,true);
}
struct Deadline {
    using Clock=std::chrono::steady_clock;
    Clock::time_point at=Clock::time_point::max();
    std::function<bool()> fire;
    void after(int ms){at=Clock::now()+std::chrono::milliseconds(ms);}
    void cancel(){at=Clock::time_point::max();}
};
struct Channel {
    HANDLE pipe,stop;
    bool send(const Message& m)const{
        Transfer io(pipe);
        return m.valid()&&io.done&&io.start(WriteFile(pipe,&m,sizeof(m),nullptr,&io.op))&&io.wait(stop,1500);
    }
    template<class Receive,class Changed>
    void run(HANDLE change,Receive receive,Changed changed,Deadline* timer=nullptr,bool pump=false)const{
        Message m;
        Transfer read(pipe);
        if(!read.done)return;
        HANDLE events[]{stop,read.done.h,change};
        auto last=GetTickCount64(),due=last+heartbeat;
        bool first=true;
        for(;;){
            if(!read.pending){
                read.op={};read.op.hEvent=read.done.h;ResetEvent(read.done.h);
                if(!read.start(ReadFile(pipe,&m,sizeof(m),nullptr,&read.op)))return;
            }
            auto now=GetTickCount64();
            if(now-last>=lease)return;
            if(now>=due){
                if(first)return;
                if(!send(Message(Op::Ping)))return;
                due=now+heartbeat;
            }
            DWORD wait=DWORD(due-now);
            if(timer&&timer->at!=Deadline::Clock::time_point::max()){
                auto left=std::chrono::ceil<std::chrono::milliseconds>(timer->at-Deadline::Clock::now()).count();
                if(left<=0){
                    timer->cancel();
                    if(!timer->fire())return;
                    continue;
                }
                if(left<wait)wait=DWORD(left);
            }
            auto result=pump?MsgWaitForMultipleObjectsEx(3,events,wait,QS_ALLINPUT,MWMO_INPUTAVAILABLE):
                WaitForMultipleObjects(3,events,FALSE,wait);
            if(pump&&result==WAIT_OBJECT_0+3){
                MSG message{};
                for(int n=0;n<32&&PeekMessageW(&message,nullptr,0,0,PM_REMOVE);++n){
                    if(message.message==WM_QUIT)return;
                    DispatchMessageW(&message);
                }
                continue;
            }
            if(result==WAIT_TIMEOUT)continue;
            if(result==WAIT_OBJECT_0+2){if(!changed())return;continue;}
            if(result!=WAIT_OBJECT_0+1||!read.finish()||!m.valid())return;
            if(first&&m.op!=Op::Hello&&m.op!=Op::Welcome)return;
            first=false;
            last=GetTickCount64();
            if(m.op==Op::Ping){if(!send(Message(Op::Pong)))return;}
            else if(m.op!=Op::Pong&&!receive(m))return;
        }
    }
};
}
