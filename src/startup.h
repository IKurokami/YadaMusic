#pragma once
#include <windows.h>
#include <cstdint>

namespace pm::startup {
// One UI thread, fixed storage. Absolutely no I/O or allocation in the
// timed path. Workers pass timestamps via the existing completion queue.
inline int64_t ticks(){
    LARGE_INTEGER v;
    QueryPerformanceCounter(&v);
    return v.QuadPart;
}
struct Timeline {
    int64_t crt{},constructors{},constructed{},entry{},apartment{},config{},app{},windowClass{},window{},input{};
    int64_t audio{},provider{},load{},factory{},fontStart{},fontReady{},font{},device{},surface{},drained{},theme{},shown{};
    int64_t render{},layout{},laidOut{},submit{},raster{},present{},pump{},gpuStart{},gpuPrepared{},switchBegin{},hardware{};
    int64_t pane{},artStart{},artEnd{},labels{},controls{},mouseDown{},chrome{},rail{},page{},firstText{},textReady{},firstGlyph{};
    int64_t focus{},text{},textFrame{},navigation{},navFrame{},wheel{},scrollFrame{},resume{},hydrated{};
    unsigned textChanges{};
    bool warpModule{},d3dModule{};
    const char* path="warp";
};
inline constinit Timeline log;
inline void once(int64_t& field){if(!field)field=ticks();}
}
