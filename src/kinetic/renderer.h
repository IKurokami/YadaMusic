// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "canvas.h"
#include "kinetic/catalog.h"

namespace pm::kinetic {
struct Frame {
    View text,language,title,artist;
    Arrangement arrangement;
    double time{},duration{},progress{};  // local seconds and fractional UTF-16 offset
    int index{};
    bool japanese{},wordTimed{};
    Color accent;
    View previous;
    Arrangement previousArrangement;
    double previousDuration{};
    int font{};
    Karaoke karaoke;
};
struct Report {
    unsigned glyphs{},commands{};
    size_t bytes{};
    bool drawn{};
};
// Each player owns its own cached Direct2D targets. A device reset, a seek,
// or a change of track never depends on the preceding frame being rendered.
class Renderer {
    struct State;
    std::unique_ptr<State> state;
    Report render(Canvas&,Rect,const Frame&,bool lyricsOnly);
public:
    Renderer();
    ~Renderer();
    Report draw(Canvas&,Rect,const Frame&);
    Report drawLyrics(Canvas&,Rect,Frame);
    void clear();
};
std::vector<Str> missingEffects();
}
