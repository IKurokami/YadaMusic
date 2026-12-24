// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <array>
#include <memory>
#include <string>
#include <vector>

namespace pm::devices {
enum Port { Main, Aux, Voice, LocalMic, RoomMic, Count };
struct Endpoint {
    std::wstring id,name;
};
struct List {
    std::wstring current;
    std::vector<Endpoint> items;
    const Endpoint* find(const std::wstring& id)const{
        for(auto& device:items)if(device.id==id)return &device;
        return nullptr;
    }
};
struct Catalog {
    List outputs,inputs;
    bool ready{};
    const List& list(Port p)const{return p>=LocalMic?inputs:outputs;}
};
struct Routes {
    std::wstring main,aux,voice,localMic,roomMic;
    bool cue{};
    bool operator==(const Routes&)const=default;
};
struct Preferences {
    std::array<Endpoint,Count> pin;
    bool mirror{};
    bool dedicated()const{return !mirror&&!pin[Aux].id.empty();}
    // Keep user choices separate from temporary fallbacks. A missing microphone
    // must never become an empty ID, which would open another person's input.
    Routes resolve(const Catalog& c)const{
        Routes r;
        auto& out=c.outputs;
        r.main=pin[Main].id;
        if(c.ready&&!out.find(r.main))r.main=out.current;
        r.voice=pin[Voice].id;
        if(r.voice.empty()||(c.ready&&!out.find(r.voice)))r.voice=r.main;
        // Only pair two positively identified, distinct render endpoints.
        if(c.ready&&out.find(r.main)&&out.find(pin[Aux].id)&&pin[Aux].id!=r.main)
            r.aux=pin[Aux].id;
        r.cue=dedicated(); // Still reserve the cue bus on disconnect.
        r.localMic=pin[LocalMic].id;
        r.roomMic=pin[RoomMic].id;
        return r;
    }
};

// Create, scan and release on the same COM worker. Never activates a stream.
class Monitor {
    struct Impl;
    std::unique_ptr<Impl> impl;
public:
    Monitor(void* window,unsigned message);
    ~Monitor();
    bool watching()const;
    Catalog scan()const;
};
}

