#pragma once
#include "rhythm/beatmap.h"

namespace pm::rhythm {
enum class Grade {Miss,Good,Great,Perfect};
enum class Cue {Hit,Improved,Miss,Early,Late,Aim,Head,Regrip,Tail};
struct Feedback {
    Cue cue{};
    Grade grade{};
    Point point;
    double time=-10,error{}; // signed source seconds, positive for late
    size_t note{};
    bool timed()const{return cue==Cue::Hit||cue==Cue::Improved||cue==Cue::Head;}
};
struct Session {
    size_t next{};
    std::array<bool,2> down{};
    std::array<double,2> pressedAt{-10,-10};
    int holding=-1;
    bool tracking{};
    int score{},combo{},best{},improvements{};
    double timingSum{}; // final signed head errors for successful notes only
    std::array<int,4> counts{};
    Grade last{};
    double lastTime=-10,retryUntil=-10;
    // Every press can have a visible response, even if two keys are
    // pressed and released between consecutive frames. No heap traffic.
    std::array<Feedback,24> feedback{};
    size_t events{};
    const Feedback& recent(size_t age=0)const;
    double accuracy()const;
    bool canImprove(const Chart&,double time)const;
    void update(const Chart&,double time,Point cursor);
    void key(const Chart&,int key,bool pressed,double time,Point cursor);
    void finish(const Chart&);
    void suspend();
private:
    Grade head{};
    double headTime{},headError{},lastSample{},offPath{},lostTotal{},lastError{};
    Point lastCursor;
    void emit(Cue,Grade,Point,double,double,size_t);
    void judge(Grade,double,Point,double error=0);
    void follow(const Chart&,const Note&,double time,Point cursor);
};
}
