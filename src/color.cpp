#include "color.h"
#include "cpp/cam/hct.h"
namespace pm {
Theme Theme::make(uint32_t rgb,bool dark) {
    using material_color_utilities::Hct;
    Hct seed(rgb|0xff000000u);
    double hue=seed.get_hue();
    double chroma=std::clamp(seed.get_chroma()*1.3,44.,70.);
    auto tone=[&](double c,double light,double night,double shift=0.){
        return Color::rgb(Hct(hue+shift,c,dark?night:light).ToInt());
    };
    return {tone(9,96,6),tone(6,99,11),tone(10,94,15),tone(14,91,20),tone(17,83,32),
        tone(13,12,94),tone(13,36,77),tone(chroma,35,82),tone(chroma,100,17),
        tone(41,88,30),tone(41,18,92),tone(49,86,79,74),tone(36,18,17,74),
        tone(28,88,20),tone(23,94,26),Color::rgb(dark?0xffb4aa:0xb3261e)};
}
Theme Theme::blend(const Theme& o,float t) const {
    return {mix(bg,o.bg,t),mix(surface,o.surface,t),mix(low,o.low,t),mix(high,o.high,t),
        mix(muted,o.muted,t),mix(ink,o.ink,t),mix(sub,o.sub,t),mix(accent,o.accent,t),
        mix(onAccent,o.onAccent,t),mix(tint,o.tint,t),mix(onTint,o.onTint,t),mix(alt,o.alt,t),
        mix(onAlt,o.onAlt,t),mix(player,o.player,t),mix(panel,o.panel,t),mix(red,o.red,t)};
}
}
