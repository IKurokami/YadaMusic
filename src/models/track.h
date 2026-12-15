#pragma once
#include "platform.h"
namespace pm {
using Id=uint64_t;
using Ids=std::vector<Id>;
Str lower(View s);
Str searchKey(View text);
Str trim(View s);
Str timeText(double seconds);
struct Track {
    Id id{};
    Str path,title,artist,album,genre,format;
    double duration{};
    unsigned hz{},bits{};
    int64_t modified{},last{};
    unsigned plays{};
    bool liked=false;
    float gain{};
    int offset=0;
    Str folded,description;
    Str image,artistId,albumId;
    void prepare();
    bool music()const{return path.starts_with(L"ytm:")&&path.size()==15;}
    bool online()const{return music()||path.starts_with(L"https://");}
};
}
