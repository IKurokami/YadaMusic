// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "lan/room.h"
#include <nlohmann/json.hpp>

namespace pm::lan::wire {
using Json=nlohmann::json;
constexpr size_t maxPacket=49152, songsPerChunk=20, pictureChunk=12288;
enum class Type:unsigned char {
    Hello,Welcome,Name,State,Clock,Audio,Command,Ping,Full,Photo,
    Suggest,Withdraw,Receipt,Vote,Edit,Order,Want,Picture,Waiting,Denied,Collection,QueuePatch,
    Turn,Microphone,Voice,Timing,TimedAudio
};
Str label(View,size_t limit);
Str displayName(View);
double seconds(const Json&);
bool videoId(View);
bool validSuggestion(const Song&,View video);
std::string suggest(const Song&,View video,Placement,Singing=Singing::None);
Suggestion readSuggestion(std::string_view);
std::string change(const Edit&);
Edit readChange(std::string_view);
std::string snapshot(const Music&,const std::vector<Member>&,const std::vector<Suggestion>&,unsigned revision);
unsigned readSnapshot(Status&,std::string_view);
std::string order(const Queue&,unsigned revision,size_t from);
std::string queuePatch(const Queue& before,const Queue& after,unsigned revision);
std::shared_ptr<const Queue> applyPatch(const Queue& before,unsigned revision,std::string_view);
struct Assembly {
    unsigned revision{};
    Queue queue;
    size_t expected{};
    std::shared_ptr<const Queue> append(std::string_view,size_t limit=maxQueue);
};
std::string profile(const Member&);
bool readProfile(Member&,std::string_view);
}
