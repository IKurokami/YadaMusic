#pragma once
#include <array>
#include <cstddef>
#include <span>
#include <stop_token>
#include <vector>

namespace pm::rhythm {
// All timestamps are in source seconds. Limits on human motion and timing
// judgments are in real seconds, including when the player speeds up a track.
struct Accent {
    double time{},sustain{};
    float strength{},brightness{},pulse{}; // pulse = proximity to a tracked beat
};
struct Analysis {
    double duration{},bpm{},confidence{};
    std::vector<Accent> accents;
};
// Feed contiguous interleaved stereo PCM at 48 kHz. Only short-time features
// survive each window, even for tracks read in small network blocks.
class Analyzer {
    struct Frame {float flux,level,brightness;};
    std::array<float,256> samples{};
    std::array<float,128> previous{};
    std::vector<Frame> frames;
    std::size_t count{};
    float sum{};
    void measure();
public:
    void feed(std::span<const float> stereo);
    Analysis finish(std::stop_token stop={});
};

enum Skill {Jumps,Flow,Bursts,Stamina,Fingers,Sliders,SkillCount};
using Profile=std::array<int,SkillCount>;
struct Options {
    int difficulty=40,singles=65,doubles=30,holds=25;
    Profile weights{50,50,50,50,50,50};
};
struct Point {
    float x{},y{};
    Point operator+(Point b)const{return {x+b.x,y+b.y};}
    Point operator-(Point b)const{return {x-b.x,y-b.y};}
    Point operator*(float k)const{return {x*k,y*k};}
};
float distance(Point a,Point b);
inline constexpr float width=960,height=540;
enum class Kind {Tap,PairStart,PairEnd,Slide,Hold,Reverse};
struct Note {
    double time{},end{};
    Point head{},bend{},tail{};
    Kind kind{};
    int number{};
    Point turn{}; // far end of a return path. tail is always the exit point
    bool path()const{return kind==Kind::Slide||kind==Kind::Reverse;}
    bool sustained()const{return path()||kind==Kind::Hold;}
    Point tip()const{return kind==Kind::Reverse?turn:tail;}
    Point at(double time)const;
};
struct Chart {
    std::vector<Note> notes;
    int singles{},doubles{},holds{},stationary{},reverses{};
    float radius{};
    double preview{},window{},speed=1;
    static constexpr double perfect=.34,great=.68;
    Profile measured{};
    int effort{},peak{};
    double peakAt{};
};
void evaluate(Chart&);
Chart generate(const Analysis&,Options,double speed=1);
}
