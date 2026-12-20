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
// These layouts measure and wrap the full phrase inside a box. They can fit
// more narrow Latin letters than the catalog's full-width character limit.
bool wrapsPhrase(View key){
    return key==L"xaPullQuote"||key==L"xaBlockquote"||key==L"xaScreenplay"||key==L"xaLetterhead";
}
bool readableMotion(Group group,const Part& part,bool dense,bool wordTimed){
    auto key=part.key;
    if(part.flags&(Busy|Strong)||key.contains(L"Blink")||key.contains(L"Flicker")||
       key==L"flicker"||key.starts_with(L"overexpose"))return false;
    if(group==Treatment){
        // Thin, cut-away or hollow strokes can hide a tone mark or the sung colour.
        constexpr View obscured[]{
            L"dotted",L"outline",L"neonOutline",L"cutShift",L"stencilGap",L"fadeChars",
            L"xoTopCrop",L"xoOverlapKern",L"xoHalfScreen",L"xoFadeHem",L"xoBorderBands",
            L"xoTwinOutline",L"xoContour",L"xoBlobKnock",L"xoHollowBlock",L"xoAltHollow"
        };
        if(std::ranges::find(obscured,key)!=std::end(obscured))return false;
    }
    // Keep the words in reading order while the karaoke clock sweeps them.
    // Let short, untimed phrases use the more spatial layouts as well.
    if(group==Layout&&wordTimed){
        constexpr View ordered[]{
            L"lowerThird",L"frameBox",L"quote",L"bubble",L"elastic",L"headlineDeck",L"tyJustify",
            L"xdSlowSpread",L"xdWindSway",L"xdSunShadow",L"xdRipple",L"tzTrackClose"
        };
        return wrapsPhrase(key)||std::ranges::find(ordered,key)!=std::end(ordered);
    }
    if(dense||wordTimed){
        if(key.contains(L"glitch")||key.starts_with(L"scramble")||key==L"flipSwap"||
           key==L"ransom"||key==L"xkKaraoke"||key==L"karaoke"||key==L"xkZigzagFlip")return false;
        if(dense&&!(part.moods&(Calm|Emotional|Editorial)))return false;
    }
    return true;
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
static Arrangement selectParts(const Request& q,bool textOnly,unsigned lineIndex){
    Arrangement out;
    if(q.text.empty()||q.style==Plain||q.duration<.14){out.still=true;return out;}
    // Repeated choruses can differ, but seeking to the same line is stable.
    unsigned n=0,syllables=0,latin=0;
    uint32_t track=uint32_t(q.track)^uint32_t(q.track>>32)^2166136261u;
    uint32_t h=track^(lineIndex*0x9e3779b9u);
    for(auto c:q.text){
        h=(h^uint32_t(c))*16777619u;
        if(c<=32||(c>=0xdc00&&c<=0xdfff)||(c>=0x300&&c<=0x36f))continue;
        ++n;
        if((c>=L'A'&&c<=L'Z')||(c>=L'a'&&c<=L'z')||(c>=0xc0&&c<=0x24f)||(c>=0x1e00&&c<=0x1eff))++latin;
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
        auto salt=0x9e3779b9u*unsigned(i+1);
        Stream random{out.seed^salt};
        if(i==Transition&&(!q.continuation||soft||random()>.32))continue;
        if(i==Effect&&(soft||q.duration<1.7||random()>(all?.6:hit?.42:.09)))continue;
        if(i==Decor&&(dense||random()>(hit?.68:soft?.14:.42)))continue;
        if(i==Layout&&(dense||(!textOnly&&q.wordTimed&&n>19))){key=L"center";continue;}
        if(i==Enter&&q.duration<.72){key=L"cut";continue;}
        if(i==Exit&&q.duration<1.1){key=L"cut";continue;}
        if(i==Hold&&dense&&(!textOnly||q.duration<.85)){key=L"still";continue;}
        // Interleave eligible effects into independent weighted draws. Rotate
        // through them by lyric position, even when the same words repeat.
        // A prime cycle avoids lining up with four- or eight-line verses.
        struct Pick {double score=1.e12;View key;};
        constexpr unsigned cycle=13;
        std::array<Pick,cycle> picks{};
        unsigned eligible=0;
        for(auto& p:options){
            if(n<unsigned(p.minimum)||q.duration*1000<p.minMs)continue;
            if(p.maximum&&n>unsigned(p.maximum)){
                if(!textOnly||i!=Layout||!wrapsPhrase(p.key)||n-latin/3>unsigned(p.maximum))continue;
            }
            if(!all&&((p.flags&Horror)||p.key.contains(L"Strobe")||p.key.contains(L"flash")))continue;
            if(!wa&&!all&&(p.flags&Wa))continue;
            if(!q.japanese&&p.key==L"vcols")continue;
            if(textOnly&&!q.japanese&&p.key==L"tzKanaSmall")continue;
            bool known=familiar(group,p.key);
            if(textOnly&&!all&&q.style!=Gentle){
                if(!known&&!(wa&&(p.flags&Wa))&&!readableMotion(group,p,dense,q.wordTimed))continue;
            }else if(!all&&!known){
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
            if(!textOnly&&i==Layout&&p.key==L"center")weight*=soft?18:4;
            if(!all&&known)weight*=textOnly?1.3:2.5;
            if(weight<=0)continue;
            auto& pick=picks[eligible++%(textOnly?cycle:1)];
            double score=-std::log(std::max(random(),1.e-9))/weight;
            if(score<pick.score)pick={score,p.key};
        }
        if(eligible){
            auto count=textOnly?std::min(eligible,cycle):1u;
            // Shuffle each group independently but keep the order stable
            // throughout the song. Adjacent catalog entries often look alike.
            Stream order{track^salt};
            for(unsigned j=count;j>1;--j)std::swap(picks[j-1],picks[unsigned(order()*j)]);
            key=picks[lineIndex%count].key;
        }
    }
    return out;
}
Arrangement arrange(const Request& q){return selectParts(q,false,0);}
Arrangement arrangeLyrics(const Request& q,unsigned lineIndex){return selectParts(q,true,lineIndex);}
}
