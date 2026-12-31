// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "plugins/store.h"
#include "plugins/live.h"
namespace pm::plugins {
inline constexpr UINT_PTR tickTimer=0x5941;
struct Song {
    std::string title,artist,album,genre,format;
    double duration{};
    bool liked{};
};
inline constexpr UINT_PTR overlayTimer=0x5942;
struct Stroke {
    enum Kind{Box,Line,Image,Sprite,Model} kind{};
    float x{},y{},w{},h{},r{},alpha{},phase{};
    bool animating{};
    unsigned color{};
    char image[64]{};
    int cols{},rows{},index{};
};
struct Frame {
    double time{},dt{},x{},y{},w{},h{};
    unsigned pressed{},click{};
    int wheel{};
    bool inside{};
    double stageX{},stageY{},stageWidth{},stageHeight{};
    std::array<double,32> memory{};
    double clickX{},clickY{};
};
struct Context {
    YadaLiveV1 live{};
    int lineIndex=-1;
    double lineTime{},lineEnd{};
    Frame frame;
    unsigned command{};
    bool focused{},muted{},glass{},apple{},room{},guest{},pausedOverlay{};
    int repeat{};
    std::vector<std::pair<std::string,size_t>> playlists;
    std::string event,page,line;
    bool playing{},dark{},reduced{},full{},normalized{};
    double position{},volume{},duration{};
    size_t cursor{},total{},libraryCount{};
    std::optional<Song> track;
    std::vector<Song> queue,library;
    std::vector<std::pair<double,std::string>> lyrics;
};
struct Result {
    std::string error;
    std::vector<std::pair<std::string,std::string>> outputs;
    std::vector<Stroke> strokes;
    std::array<double,32> memory{};
};
Result run(const Entry&,const Context&);
}
