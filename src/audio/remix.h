#pragma once
#include <cmath>
namespace pm {
struct RemixParams {
    int preset{},speed=100,wet{},decay=18;
    bool keep{},custom{};
    bool reverbOff{},orbit{};
    int depth=65,hz=10;
    bool water{},vintage{},karaoke{},overrideBass{};
    int cutoff=900,drive=20,noise=-48,strength=75,bass=6;
    bool operator==(const RemixParams&)const=default;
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
inline RemixParams coverChange(RemixParams p,float dx,float dy,float width,float height){
    if(std::abs(dx)>6)p.speed=std::clamp(p.speed+int(std::round(80*dx/width)),70,150);
    if(std::abs(dy)>6)p.wet=std::clamp(p.wet-int(std::round(100*dy/height)),0,60);
    return p;
}
struct RemixSnapshot {
    Id track{},token{};
    RemixChoice choice;
    bool compare{};
    RemixParams resolve()const{
        if(!choice.enabled||compare)return {};
        auto p=choice.params;
        if(p.reverbOff)p.wet=0;
        return p;
    }
};
}
