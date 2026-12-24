#pragma once
#include <algorithm>
#include <array>
#include <cmath>
namespace pm {
struct StudioEq {
    bool enabled{};
    int preset{};
    std::array<float,10> bands{};
    std::array<int,4> enhance{};
    bool operator==(const StudioEq&)const=default;
    static constexpr std::array<float,10> hz{31.25f,62.5f,125,250,500,1000,2000,4000,8000,16000};
    static constexpr std::array<float,10> curves[]={{},{5,4,3,1,-1,-1,1,3,4,5},
        {-1,2,4,5,5,4,2,1,2,2},{6,8,4,1,-1,-1,1,1,3,4},{3,2,1,2,-1,-1,0,2,3,4},
        {4,3,2,1,-1,-1,0,2,4,4},{5,6,2,0,-1,1,0,2,6,7},{7,9,6,3,0,0,0,0,0,0}};
    void select(int index){
        preset=index;bands=curves[index];enabled=true;
    }
};
struct RemixParams {
    int preset{},speed=100,wet{},decay=18;
    bool keep{},custom{};
    bool reverbOff{},orbit{};
    int depth=65,hz=10;
    bool water{},vintage{},karaoke{},overrideBass{};
    int cutoff=900,drive=20,noise=-48,strength=75,bass=6;
    // Version 1 edits inherit the output EQ and, optionally, bass. Studio
    // edits are complete snapshots and never stack two copies of a filter.
    bool ownTone{};
    StudioEq eq;
    int intensity=100;
    bool operator==(const RemixParams&)const=default;

    // Keep the editable targets intact, including while auditioning zero.
    RemixParams rendered()const{
        if(!intensity)return {};
        auto p=*this;
        if(p.reverbOff)p.wet=0;
        if(intensity==100)return p;
        auto scale=[&](int v){return int(std::round(v*intensity*.01));};
        p.speed=100+scale(p.speed-100);
        p.wet=scale(p.wet);p.depth=scale(p.depth);p.strength=scale(p.strength);
        p.bass=scale(p.bass);
        for(auto& db:p.eq.bands)db*=intensity*.01f;
        for(auto& level:p.eq.enhance)level=scale(level);
        return p;
    }
};
struct RemixChoice {
    RemixParams params;
    bool enabled{},dirty{};
    Id version{};
    bool operator==(const RemixChoice&)const=default;
};
inline RemixParams presetParams(int index){
    RemixParams p;p.preset=index;
    if(index==1){p.speed=85;p.wet=25;p.decay=24;}
    if(index==2)p.speed=125;
    if(index==3)p.orbit=true;
    if(index==4){p.water=true;p.wet=18;}
    if(index==5)p.vintage=true;
    if(index==6)p.karaoke=true;
    if(index==7)p.overrideBass=true;
    return p;
}
// The first seven IDs retain their original speed, pitch and effect.
inline constexpr int studioPresetCount=9;
inline RemixParams studioPreset(int index){
    auto p=presetParams(index);
    p.ownTone=p.overrideBass=true;p.bass=0;
    auto tone=[&](std::array<float,10> gains,std::array<int,4> amounts){
        p.eq={true,-1,gains,amounts};
    };
    switch(index){
    case 1: // Slowed + Reverb
        tone({1,2,2,0,-1,0,1,1,-1,-2},{12,8,18,0});break;
    case 2: // Nightcore
        tone({1,2,1,0,-1,0,1,2,2,0},{18,0,14,12});break;
    case 3: // 8D Audio
        p.wet=9;tone({0,1,0,-1,0,1,1,1,2,1},{8,16,36,0});break;
    case 4: // Underwater
        tone({0,2,1,0,-2,-3,-4,-5,-6,-6},{0,20,18,0});break;
    case 5: // Vintage
        tone({-2,-1,2,2,1,0,1,-1,-2,-3},{0,9,0,15});break;
    case 6: // Karaoke
        tone({0,1,1,0,-1,-1,-2,-1,1,1},{6,6,18,6});break;
    case 7: // Bass Club
        p.bass=5;p.wet=5;p.decay=6;
        tone({2,2,1,-1,-2,0,1,1,2,1},{14,0,12,27});break;
    case 8: // Lo-fi Cafe
        p.speed=92;p.keep=true;p.wet=12;p.decay=14;
        p.vintage=true;p.drive=15;p.noise=-56;
        tone({-2,1,3,2,0,-1,-1,-2,-3,-4},{0,13,10,8});break;
    case 9: // Live Hall
        p.wet=21;p.decay=32;
        tone({-1,1,1,-2,-1,1,2,2,1,2},{23,18,32,11});break;
    }
    return p;
}
// Preset buttons and stored versions replace the same groups of targets.
// A partial import keeps the current intensity, including a zero audition.
enum class PresetPart {Full,EqAndBass,FxAndSpeed};
inline RemixParams combineStudio(const RemixParams& current,const RemixParams& source,PresetPart part){
    if(part==PresetPart::Full)return source;
    const auto& tone=part==PresetPart::EqAndBass?source:current;
    auto p=part==PresetPart::EqAndBass?current:source;
    p.ownTone=p.overrideBass=p.custom=true;
    p.eq=tone.eq;p.bass=tone.bass;
    p.preset=0;p.intensity=current.intensity;
    return p;
}
// Match edited or reloaded parts by value. No extra provenance is needed in
// the file format and neither the source ID nor its intensity affects a match.
inline int matchingPreset(const RemixParams& p,PresetPart part){
    const auto effects=combineStudio({},p,PresetPart::FxAndSpeed);
    for(int i=1;i<=studioPresetCount;++i){
        const auto candidate=studioPreset(i);
        if(part!=PresetPart::FxAndSpeed&&(p.eq!=candidate.eq||p.bass!=candidate.bass))continue;
        if(part!=PresetPart::EqAndBass&&effects!=combineStudio({},candidate,PresetPart::FxAndSpeed))continue;
        return i;
    }
    return 0;
}
// Compare bypasses the studio. The room still needs its backing track.
// Use the stronger setting when the DJ has already applied vocal reduction.
inline RemixParams roomBacking(RemixParams p,bool reduceVocals){
    if(reduceVocals){
        p.strength=p.karaoke?std::max(p.strength,75):75;
        p.karaoke=true;
    }
    return p;
}
inline RemixParams coverChange(RemixParams p,float dx,float dy,float width,float height){
    if(std::abs(dx)>6)p.speed=std::clamp(p.speed+int(std::round(80*dx/width)),70,150);
    if(std::abs(dy)>6)p.wet=std::clamp(p.wet-int(std::round(100*dy/height)),0,60);
    return p;
}
struct RemixSnapshot {
    Id track{},token{};
    RemixChoice choice;
    bool compare{};
    RemixParams settings(const RemixParams& general)const{
        return choice.enabled?songSettings(general):general;
    }
    // Deck A edits the song even while Studio auditions the shared sound.
    // Only a song without a version or draft starts from the shared values.
    RemixParams songSettings(const RemixParams& general)const{
        if(!choice.enabled&&!choice.dirty&&!choice.version)return general;
        auto p=choice.params;
        if(!p.ownTone||!p.overrideBass){
            // A legacy edit stores speed and FX at full strength. Inherit
            // only the audible shared tone, even if its intensity is zero.
            const auto shared=general.rendered();
            if(!p.ownTone){
                p.eq=shared.eq;p.ownTone=true;
                if(general.intensity>0&&general.intensity<100&&p.eq.preset>0)p.eq.preset=-1;
                if(p.preset==7){p.preset=0;p.custom=true;} // Legacy Bass Boost, not Bass Club.
            }
            if(!p.overrideBass){p.bass=shared.overrideBass?shared.bass:0;p.overrideBass=true;}
        }
        return p;
    }
    RemixParams resolve(const RemixParams& general=studioPreset(0))const{
        if(compare)return {};
        return settings(general).rendered();
    }
};
}
