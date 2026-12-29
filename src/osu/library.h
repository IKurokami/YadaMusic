// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "models/track.h"
#include "shapes.h"
#include <stop_token>
#include <optional>
namespace pm::osu {
struct Aria;
struct Difficulty {
    Str chart,background,name,mode;
    double stars{};
    Str mapper,grade;
    std::vector<Str> collections;
};
struct Song {
    Track audio;
    std::vector<Difficulty> maps;
};
struct Library {
    std::vector<Song> songs;
    int failures{};
};
using Point=shape::P;
struct Note {
    int time,x,y,end;
    int repeats=1;
    std::vector<Point> path;
    std::vector<float> distances;
    int type{},number=1,combo{},sound{};
    float tickStep{},stack{};

};
Point location(const Note&,float ms);
Point atDistance(const Note&,float fraction);
void makePath(Note&,char curve,float length);
struct Chart {
    std::vector<Note> notes;
    float lead=1200,radius=32,fade=400;
    std::vector<uint32_t> colors;
    int keys=4,longest=0;
    Str mode;
};
Library discover(std::stop_token stop,const fs::path& fixture={});
Library cachedIndex(std::stop_token,const fs::path& cache,std::string& previous);
std::optional<Library> refreshIndex(std::stop_token,const fs::path& fixture,
                                    const fs::path& cache,const std::string& previous, const fs::path& provider=exeDir()/L"plugins/native-osu");
Chart readChart(const Difficulty&,std::stop_token);
}
