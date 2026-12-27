#include "color.h"
#include "season.h"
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
#if YADA_NEW_YEAR
    if(season::festive()){
        // Keep the cover hue in secondary surfaces, without shifting the gold
        // controls or the midnight sky. Light mode uses a warm paper surface.
        auto c=[&](uint32_t day,uint32_t night){return Color::rgb(dark?night:day);};
        return {c(0xeee9df,0x070e20),c(0xfffbf4,0x0f1931),c(0xf6f0e6,0x172441),
            c(0xeee5d6,0x223254),c(0xd5c8b2,0x3d5176),c(0x14203a,0xfff8e8),
            c(0x46506a,0xb5c5e3),c(0x835300,0xffd278),c(0xffffff,0x302008),
            c(0xffe3a6,0x36344a),c(0x402800,0xffe6ae),
            mix(c(0xd9e6ff,0xadcaff),tone(chroma,89,80),.23f),c(0x122547,0x0c1c38),
            mix(c(0xf6e7c9,0x1b2b50),tone(28,88,20),.19f),
            mix(c(0xfff4e3,0x24385d),tone(23,94,26),.22f),c(0xb3261e,0xffb4aa)};
    }
#endif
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
