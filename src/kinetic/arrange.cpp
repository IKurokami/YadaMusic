// SPDX-License-Identifier: GPL-3.0-only
#include "kinetic/catalog.h"
#include <algorithm>
#include <cmath>
namespace pm::kinetic {
namespace {
struct Stream {
    uint32_t state;
    double operator()(){
        state^=state<<13;state^=state>>17;state^=state<<5;
        return state/4294967296.;
    }
};
bool familiar(Group group,View id){
    // Prefer a clear main line. Word times should stay readable under motion.
    static constexpr View safe[groups]{
        L" center mixed wave condensed vcols tyLineFocus tyBaseline ",
        L" riseMask wipe fadeStagger slideWhole pop snapRail dropMask ripple waveIn outlineFill inkBleed brushReveal cut ",
        L" still breathe float sway shimmer drift hWave pulse trackBreathe ",
        L" cut drift sinkMask riseOut waveOut wipe shrink ",
        L" dots twinkle sparks lightLeak waveLine rainRipples brushStroke heartsStars starField ",
        L" none softShadow outlineFill hardShadow toneShadow glow ",
        L" none auroraRibbons horizonGlow starfield sunsetSun meshBlobs nightMoon seigaiha asanoha ",
        L" push pullOut driftDiag orbitDrift floatNoise ",
        L" starGlint lightSweep ripple lightRays ",
        L" wipe diagonalWipe irisOpen xqSoftSweep xqWaveWipe "
    };
    auto list=safe[group];
    for(auto i=list.find(id);i!=View::npos;i=list.find(id,i+1))
        if(i>0&&list[i-1]==' '&&i+id.size()<list.size()&&list[i+id.size()]==' ')return true;
    return false;
}
}
std::span<const Part> lyricParts(int group){
    if(!textGroup(group))return {};
    if(group!=Hold&&group!=Treatment)return catalog[group];
    // These annotations are separate line numbers, underlines, paper,
    // crop marks, etc. They never move, shade or form a lyric glyph.
    static const auto selected=[]{
        std::array<std::vector<Part>,groups> result;
        constexpr View annotations[]{
            L"tzCaretBlink",L"tzUnderGrow",L"tzIndexCount",L"tzCounterRules",
            L"underline",L"strike",L"emphasisDots",L"tyHeadRules",L"tyIndexSup",
            L"xoGroundDots",L"xoLeadBar",L"xoDimLine",L"xoCropMarks",L"xoGlyphUnders",
            L"xoOffsetFrame",L"xoGlyphCorners",L"xoRuler",L"xoSwoosh",L"xoTapedNote",
            L"xoHiliter",L"xoAccentTicks",L"tzLineNo",L"tzSuperNote",L"tzTypeGuides",L"tzTocLeader"
        };
        for(int slot:{Hold,Treatment})for(auto part:catalog[slot]){
            if(std::ranges::find(annotations,part.key)==std::end(annotations))result[slot].push_back(part);
        }
        return result;
    }();
    return selected[group];
}
static Arrangement selectParts(const Request& q,bool textOnly){
    Arrangement out;
    if(q.text.empty()||q.style==Plain||q.duration<.14){out.still=true;return out;}
    // Hash the lyric, not playback order or wall time. Choruses repeat and
    // returning to a line by seeking yields the same composition.
    unsigned n=0,syllables=0;
    uint32_t h=uint32_t(q.track)^uint32_t(q.track>>32)^2166136261u;
    for(auto c:q.text){
        h=(h^uint32_t(c))*16777619u;
        if(c<=32||(c>=0xdc00&&c<=0xdfff)||(c>=0x300&&c<=0x36f))continue;
        ++n;
        if((c>=0x3040&&c<=0x9fff)||(c>=0xac00&&c<=0xd7af))++syllables;
    }
    out.seed=h?h:1;
    float rate=float((n+1.65*syllables)/q.duration);
    bool dense=q.duration<1.35||rate>14||n+syllables>(q.wide?54u:38u);
    bool strong=View(L"!！?？").contains(q.text.back())||n+syllables<9;
    bool soft=dense||q.style==Gentle||(q.style==Auto&&!strong&&rate<4.2);
    bool hit=!soft&&(q.style==Punchy||strong);
    bool wa=q.style==Japanese||(q.japanese&&q.style==Auto);
    bool all=q.style==Experimental;
    out.energy=soft?.23f:hit?.82f:std::clamp(rate*.065f,.35f,.68f);
    int mood=soft?Calm|Emotional:hit?Graphic|Pop:Emotional|Editorial|Pop;
    for(int i=0;i<groups;++i){
        if(textOnly&&!textGroup(i))continue;
        auto options=textOnly?lyricParts(i):catalog[i];
        const auto group=Group(i);
        auto& key=out.keys[i];
        if(q.pins[i]&&q.pins[i]<=options.size()){
            key=options[q.pins[i]-1].key;continue;
        }
        Stream random{out.seed^(0x9e3779b9u*unsigned(i+1))};
        if(i==Transition&&(!q.continuation||soft||random()>.32))continue;
        if(i==Effect&&(soft||q.duration<1.7||random()>(all?.6:hit?.42:.09)))continue;
        if(i==Decor&&(dense||random()>(hit?.68:soft?.14:.42)))continue;
        if(i==Layout&&(dense||(q.wordTimed&&n>19))){key=L"center";continue;}
        if(i==Enter&&q.duration<.72){key=L"cut";continue;}
        if(i==Exit&&q.duration<1.1){key=L"cut";continue;}
        if(i==Hold&&dense){key=L"still";continue;}
        double best=1.e12;
        for(auto& p:options){
            if(n<unsigned(p.minimum)||(p.maximum&&n>unsigned(p.maximum))||q.duration*1000<p.minMs)continue;
            if(!all&&((p.flags&Horror)||p.key.contains(L"Strobe")||p.key.contains(L"flash")))continue;
            if(!wa&&!all&&(p.flags&Wa))continue;
            if(!q.japanese&&p.key==L"vcols")continue;
            bool known=familiar(group,p.key);
            if(!all&&!known){
                if(q.style==Gentle||dense||q.wordTimed||(p.flags&(Strong|Busy)))continue;
                if(q.style==Auto&&!(wa&&(p.flags&Wa)))continue;
                if(q.style==Japanese&&!(p.flags&Wa))continue;
                if(q.style==Punchy&&!(p.flags&Kinetic))continue;
            }
            double weight=p.weight;
            if(p.moods&mood)weight*=2;
            if(wa&&(p.flags&Wa))weight*=5;
            if(hit&&(p.flags&Kinetic))weight*=2;
            if(soft&&(p.flags&Subtle))weight*=3;
            if(i==Layout&&p.key==L"center")weight*=soft?18:4;
            if(!all&&known)weight*=2.5;
            if(weight<=0)continue;
            double score=-std::log(std::max(random(),1.e-9))/weight;
            if(score<best){best=score;key=p.key;}
        }
    }
    return out;
}
Arrangement arrange(const Request& q){return selectParts(q,false);}
Arrangement arrangeLyrics(const Request& q){return selectParts(q,true);}
}
