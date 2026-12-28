#pragma once
#include <cstdint>
#include <algorithm>
#include <cmath>
namespace pm {
struct Color {
    float r{},g{},b{},a=0;
    Color alpha(float opacity) const {return {r,g,b,a*opacity};}
    static Color rgb(uint32_t x){return {((x>>16)&255)/255.f,((x>>8)&255)/255.f,(x&255)/255.f,1};}
};
inline Color mix(Color a,Color b,float t){
    return {std::lerp(a.r,b.r,t),std::lerp(a.g,b.g,t),std::lerp(a.b,b.b,t),std::lerp(a.a,b.a,t)};
}
struct Theme {
    Color bg,surface,low,high,muted,ink,sub,accent,onAccent,tint,onTint,alt,onAlt,player,panel,red;
    static Theme make(uint32_t seed,bool dark);
    Color selectedPlay() const {return mix(alt,panel,.15f);}
    Theme blend(const Theme& other,float t) const;
};
}
