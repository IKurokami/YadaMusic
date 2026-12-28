#pragma once
#include "audio/console.h"
#include "audio/deck_trace.h"
#include "ui/ui.h"
#include "library.h"

namespace pm {
struct DeckKeys {
    bool enabled=true,open{};
    int capture=-1,conflict=-1;
    Str notice;
    std::vector<unsigned> bindings;
    struct Hold {
        Id command{};
        int deck{};
        double start{};
        unsigned mask{};
        Id track{};
    };
    std::map<unsigned,Hold> held;
    struct FxReturn {
        DjMix::BeatControls unit;
        int route{};
        bool power{};
    } fxReturn;
    void load(View saved);
    Str encode()const;
};
struct Decks {
    static constexpr UINT_PTR resetTimer=59;
    static constexpr UINT resetDelay=1600;
    enum Command:Id {
        Start,Cue,Tap,Sync,In,Out,Loop,Half,Twice,Pitch,Shift,Prev,Next,Listen,
        Smart,Color,Split,Neutral,Quantize,Auto,Range,Division,Mic,Route,SelectFx,FxPower,LoadA,LoadB,Browse,MasterCue,
        Mode=30,MicEq=34,MicEcho,Talkover,Pad=40,
        Trim=60,High,Mid,Low,Filter,Level,Echo,Cross,Tempo,Seek,Phones,Blend,Master,Jog,MicLevel,Depth,
        ManualMix=90,AutoMash,AutoVina,AutoDrop,AutoDrums,AutoBass,AutoTempo,AutoDepth
    };
    static bool modeTab(Action a){return a.type==A::Deck&&a.arg>=ManualMix&&a.arg<=AutoVina;}
    struct TabFeedback {
        Spring selected{-1},trail{-1},automatic,vinahouse,tempo;
        Spring wave[2],reading[2];
        std::shared_ptr<const AutoOverview> overview[2];
        AutoRemix lastAuto;
        bool retiring{};
        Id tab{};
        double ended{};
        float progress{};
        bool completed{};
    } tabs;
    struct Deck {
        Id id{};
        int mode{},range{},keyBase{},jumpSize{},hotKey{},loopPad=-1,adjustEnd{},zoom{};
        struct Mark { double time,span; };
        std::vector<Mark> memory;
        std::optional<Mark> called,automatic;
        std::array<double,8> hotSpan{};
        bool vinyl=true,selectKey{};
        int jump(int k)const{return (k%2?1:-1)*(1<<(k/2+jumpSize));}
        int note(int k)const{return keyBase+(k+4)%8;}
        int span()const{return std::array{50,6,10,16}[range];}
        bool shift{},keep{},marking{},quantize{},scanning{};
        std::array<std::optional<double>,8> hot{};
        std::array<float,180> peaks{};
        static constexpr int samplesPerSecond=DeckTrace::hz;
        std::vector<float> envelope;
        double envelopeStart{};
        std::shared_ptr<DeckTrace> trace;
        BeatGrid grid;
        double cue{},tap{},in{},scrub=-1,previous=-1;
        int taps{};
        double tapped{},tapPhase{};
        std::stop_source stop;
        double bpm()const{return tapped?tapped:grid.reliable()?grid.bpm:0.;}
        double phase()const{return tapped?tapPhase:grid.phase;}
        double snap(double time)const{
            if(!quantize||!bpm())return time;
            return std::max(0.,phase()+std::round((time-phase())*bpm()/60.)*60/bpm());
        }
    } deck[2];
    struct Contact {
        Action button{};
        Rect rect{};
        double down{},angle{},origin{},last{};
        bool active{},bend{},search{},audition{};
        unsigned pads{};
        DjMix::BeatControls unit;
        int route{};
        bool power{};
        std::stop_source stop;
    } contact;
    DjMix mix;
    bool engaged{},queueOnly{},timed{};
    int mic=24;
    Id browse{};
    unsigned sequence{},loopSeq{},sampleSlots{};
    double fxTap{},lastLoad{};
    int loaded=-1,master{};
    std::array<float,3> sections{};
    float peaks[2]{};
    Worker worker;
    Worker clips;
};
}
