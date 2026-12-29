// SPDX-License-Identifier: GPL-3.0-only
// A private IPC endpoint. Never update the user's real Discord activity.
#include "rpc.h"
#include <thread>
#include <iostream>
#include <cassert>
using namespace presence;
static Json readFrame(HANDLE server,DWORD op=1){
    DWORD header[2]{},size{};
    assert(ReadFile(server,header,8,&size,nullptr)&&size==8&&header[0]==op&&header[1]<65536);
    string raw(header[1],0);
    assert(ReadFile(server,raw.data(),header[1],&size,nullptr)&&size==header[1]);
    return Json::parse(raw);
}
static void respond(HANDLE server,Json payload,DWORD op=1){
    auto text=payload.dump();
    DWORD header[]{op,DWORD(text.size())},n{};
    assert(WriteFile(server,header,8,&n,nullptr));
    assert(WriteFile(server,text.data(),header[1],&n,nullptr));
}
int main(){
    auto prefix=L"\\\\.\\pipe\\yada-presence-test-"+std::to_wstring(GetCurrentProcessId())+L"-";
    Handle server(CreateNamedPipeW((prefix+L"0").c_str(),PIPE_ACCESS_DUPLEX|FILE_FLAG_FIRST_PIPE_INSTANCE,
        PIPE_TYPE_BYTE|PIPE_WAIT|PIPE_REJECT_REMOTE_CLIENTS,1,16384,16384,3000,nullptr));
    assert(server.valid());
    State state;
    state.id="1587494927678447802";
    Song song{"Track A","Artist","Album","abcdefghijk",1700000000,180,true,true,true,true};
    state.update(song);
    std::thread worker([&]{state.run([]{},prefix);});
    auto handshake=[&]{
        assert(ConnectNamedPipe(server.h,nullptr)||GetLastError()==ERROR_PIPE_CONNECTED);
        auto hello=readFrame(server.h,0);
        assert(hello["client_id"]==state.id&&hello["v"]==1);
        respond(server.h,{{"ping",true}},3);
        assert(readFrame(server.h,4).at("ping")==true);
        respond(server.h,{{"evt","READY"}});
    };
    auto activity=[&]{
        auto data=readFrame(server.h);
        assert(data["cmd"]=="SET_ACTIVITY"&&data["args"]["pid"]==GetCurrentProcessId());
        respond(server.h,{{"nonce",data.at("nonce")},{"evt",nullptr}});
        return data.at("args").at("activity");
    };
    handshake();
    auto a=activity();
    assert(a["details"]=="Track A"&&a["state"]=="Artist"&&a["type"]==2);
    assert(a["timestamps"]["end"]==1700000180&&a["buttons"].size()==1&&a["assets"].contains("large_image"));
    const string thumbnail="https://i.ytimg.com/vi/abcdefghijk/hqdefault.jpg";
    assert(a["assets"]["large_image"]==thumbnail);
    const string cover="https://lh3.googleusercontent.com/album-art=w384-h384-l90-rj";
    song.artwork=cover+"?private=removed";
    state.update(song);
    a=activity();
    assert(a["assets"]["large_image"]==cover&&a["assets"]["large_text"]=="Album");
    assert(a["timestamps"]["start"]==1700000000);
    const auto revision=state.revision;
    state.update(song);
    assert(state.revision==revision);
    for(auto unsafe:{"file:///C:/Music/album.jpg","http://localhost/cover","https://lh3.googleusercontent.com.evil.org/x",
                     "https://lh3.googleusercontent.com@evil.org/x","https://lh3.googleusercontent.com/bad path"}){
        song.artwork=unsafe;
        assert(song.cover()==thumbnail);
    }
    song.artwork=cover;song.art=false;
    assert(!song.activity().contains("assets"));
    song.art=true;song.artwork.clear();song.video="0123456789_";
    song.title="Track B";song.start+=45;state.update(song);
    a=activity();
    assert(a["details"]=="Track B"&&a["timestamps"]["start"]==1700000045);
    assert(a["assets"]["large_image"]=="https://i.ytimg.com/vi/0123456789_/hqdefault.jpg");
    state.update({});
    assert(readFrame(server.h)["args"]["activity"].is_null());
    DisconnectNamedPipe(server.h);
    song.playing=false;song.video.clear();song.artwork=cover;state.update(song);
    handshake();
    a=activity();
    assert(!a.contains("timestamps")&&!a.contains("buttons")&&!a.contains("assets"));
    assert(a["state"]=="Paused · Artist");
    SetEvent(state.stop.h);
    assert(readFrame(server.h)["args"]["activity"].is_null());
    worker.join();
    std::cout<<"Private IPC handshake, ping, listening, late cover, privacy, song change, clear, reconnect, pause, shutdown OK\n";
}