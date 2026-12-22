#include "rhythm/beatmap.h"
#include <algorithm>
#include <cmath>

namespace pm::rhythm {
namespace {
double unit(double x){return std::clamp(x,0.,1.);}
int rating(double x){return int(std::lround(100*unit(x)));}
}

// These indices describe what must be played, not what was requested.
// Nothing here reads Options. Re-evaluate after fitting the chart to audio,
// so a sparse track cannot score highly for bursts just by setting a slider.
void evaluate(Chart& chart){
    auto& notes=chart.notes;
    chart.measured={};chart.effort=chart.peak=0;chart.peakAt=0;
    if(notes.empty())return;
    std::array<double,SkillCount> sum{};
    std::vector<double> strain(notes.size());
    double previousGap=0,rolling=0,average=0,peak=0;
    Point lastMove{};
    int taps=0;
    auto finishRun=[&]{
        // A continuous stream of 10+ taps contributes to sustained load,
        // while the bursts tag describes discrete groups of 5–9.
        if(taps>=5&&taps<=9)sum[Bursts]+=taps;
        taps=0;
    };
    size_t first=0,visible=0;
    for(size_t i=0;i<notes.size();++i){
        auto& n=notes[i];
        bool slide=n.path();
        double dt=i?(n.time-notes[i-1].time)/chart.speed:2.;
        double travel=i?(n.time-notes[i-1].end)/chart.speed:2.;
        auto move=i?n.head-notes[i-1].tail:Point{};
        double length=distance({},move);
        double speed=length/std::max(.01,travel);
        double direction=(move.x*lastMove.x+move.y*lastMove.y)/
            std::max(1.,length*distance({},lastMove));
        double quick=unit((.46-travel)/.29);
        double jump=unit((length-2*chart.radius)/240.)*unit(speed/620.);
        double flow=quick*unit(.5+.5*direction);
        double variation=previousGap>0&&dt<.78&&previousGap<.78?
            unit(std::abs(std::log2(dt/previousGap))):0;
        double follow=0;
        if(slide){
            auto mid=(n.head+n.tip())*.5f;
            auto chord=distance(n.head,n.tip());
            double curve=distance(n.bend,mid)/std::max(1.f,chord);
            double legs=n.kind==Kind::Reverse?2:1;
            follow=unit(legs*chord*chart.speed/(std::max(.01,n.end-n.time)*820)+curve);
        }
        if(n.sustained()||dt>.29)finishRun();
        if(!n.sustained())++taps;
        sum[Jumps]+=jump;sum[Flow]+=flow;
        sum[Fingers]+=variation;sum[Sliders]+=follow;
        // Reading load depends on concurrent objects. Precision depends on
        // the radius. Both contribute to effort without encouraging clutter.
        while(visible<notes.size()&&notes[visible].time<=n.time+chart.preview)++visible;
        double reading=unit((double(visible-i)-1)/4);
        double precision=unit((48-chart.radius)/20);
        strain[i]=.29*jump+.23*quick+.12*variation+.12*follow+.14*reading+.10*precision;
        rolling+=strain[i];
        while((n.time-notes[first].time)/chart.speed>=4)rolling-=strain[first++];
        double activity=unit(double(i-first+1)/20);
        sum[Stamina]+=activity*activity;
        double section=unit(rolling/(i-first+1)*.84+activity*.32);
        average+=section;
        if(section>peak){peak=section;chart.peakAt=notes[first].time;}
        lastMove=slide?n.tail-n.bend:move;
        previousGap=n.sustained()?0:dt;
    }
    finishRun();
    // Normalise across the entire chart. A single difficult slide should
    // affect its section, not label a four-minute track as slider-heavy.
    constexpr double factors[]{1.05,1.68,1.,1.25,1.7,4.5};
    for(int i=0;i<SkillCount;++i)chart.measured[i]=rating(sum[i]*factors[i]/notes.size());
    chart.peak=rating(peak);
    chart.effort=rating(.72*average/notes.size()+.28*peak);
}
}
