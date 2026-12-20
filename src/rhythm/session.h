#pragma once
#include "rhythm/beatmap.h"

namespace pm::rhythm {
enum class Grade {Miss,Good,Great,Perfect};
struct Session {
    size_t next{};
    std::array<bool,2> down{};
    int holding=-1;
    int score{},combo{},best{};
    std::array<int,4> counts{};
    Grade last{};
    double lastTime=-10;
    Point lastPoint;
    double accuracy()const;
    void update(const Chart&,double time,Point cursor);
    void key(const Chart&,int key,bool pressed,double time,Point cursor);
    void finish(const Chart&);
    void suspend();
private:
    Grade head{};
    double lastSample{},offPath{};
    void judge(Grade,double,Point);
};
}
