#include "rhythm/beatmap.h"
#include <algorithm>
#include <cmath>

namespace pm::rhythm {
float distance(Point a,Point b){
    auto d=a-b;
    return std::sqrt(d.x*d.x+d.y*d.y);
}
Point Note::at(double t)const{
    if(!path()||end<=time)return head;
    float u=float(std::clamp((t-time)/(end-time),0.,1.));
    if(kind==Kind::Reverse)u=1-std::abs(2*u-1);
    return head*((1-u)*(1-u))+bend*(2*u*(1-u))+tip()*(u*u);
}

namespace {
// Weighted interval scheduling avoids letting a weak anticipation displace
// a downbeat. A quieter phrase naturally has fewer eligible subdivisions.
std::vector<size_t> anchors(const Analysis& input,double gap,double recovery,double difficulty,
                            double bursts,double stamina,double fingers,double speed){
    auto& accents=input.accents;
    size_t count=accents.size(),before=0;
    std::vector<double> score(count+1);
    std::vector<size_t> previous(count+1);
    for(size_t i=0;i<count;++i){
        auto& a=accents[i];
        // A burst needs real subdivisions on both sides. Only shorten the
        // spacing inside a locally dense phrase, never across an empty bar.
        bool busy=i>=2&&i+2<count&&(accents[i+2].time-accents[i-2].time)<1.17*speed;
        double subdivision=1-.4*bursts-.47*std::max(stamina,0.);
        double localGap=busy?std::max(recovery,gap*subdivision):gap;
        // The local minimum may grow again at a phrase boundary.
        while(before&&a.time-accents[before-1].time<localGap)--before;
        while(before<i&&a.time-accents[before].time>=localGap)++before;
        double value=a.strength+a.pulse*(.78-.42*difficulty)-(.56-.43*difficulty);
        if(!input.bpm)value+=.16;
        else value+=fingers*(1-a.pulse)*.34;
        if(busy)value+=bursts*.19+stamina*.13;
        if(a.time<.18||a.time>input.duration-.28)value=0;
        score[i+1]=score[i];
        if(score[before]+value>score[i]){
            score[i+1]=score[before]+value;
            previous[i+1]=before;
        }
    }
    std::vector<size_t> result;
    for(size_t i=count;i;){
        if(score[i]>score[i-1]){result.push_back(i-1);i=previous[i];}
        else --i;
    }
    std::reverse(result.begin(),result.end());
    return result;
}

// Introduce a change in rhythm only where there is a real attack to
// play. Filling every subdivision would turn syncopation into a stream.
void syncopate(std::vector<size_t>& chosen,const Analysis& input,double bias,
               double recovery,double speed){
    if(bias<=0||chosen.size()<3)return;
    const auto& points=input.accents;
    std::vector<size_t> result;
    result.reserve(chosen.size());
    double nextChange=0;
    for(size_t i=0;i<chosen.size();++i){
        size_t index=chosen[i];
        auto& a=points[index];
        if(i&&i+1<chosen.size()&&a.time>=nextChange){
            double left=points[chosen[i-1]].time,right=points[chosen[i+1]].time;
            double dt=a.time-left;
            if(std::abs(right-a.time-dt)<.055*speed&&dt<.58*speed){
                // Break a rapid run on a weak subdivision, preserving
                // downbeats and resting fingers between two short groups.
                if(dt<.29*speed&&a.pulse<.45f&&a.strength<.6+.4*bias){
                    nextChange=a.time+speed*(2.1-1.6*bias);
                    continue;
                }
                size_t best=index;
                double quality=.66-.51*bias;
                for(size_t j=chosen[i-1]+1;j<index;++j){
                    auto& b=points[j];
                    if(b.time-left<recovery||a.time-b.time<recovery)continue;
                    if(b.strength>quality){quality=b.strength;best=j;}
                }
                if(best!=index){
                    result.push_back(best);
                    nextChange=a.time+speed*(3.2-2.2*bias);
                }
            }
        }
        result.push_back(index);
    }
    chosen=std::move(result);
}

bool inside(Point p){
    return p.x>=66&&p.x<=width-66&&p.y>=66&&p.y<=height-66;
}
Point direction(float angle){return {std::cos(angle),std::sin(angle)};}

// Pick a continuation of the current gesture. Try a fan of turns in both
// directions, penalising any still-visible heads and slide bodies. Travel is
// measured from the previous *tail*, with a hard speed limit in field units/s.
Point place(const Chart& chart,Point from,float& angle,float travel,double time,bool slide){
    Point best=from;
    float bestAngle=angle,bestScore=-1e9f;
    for(int i=0;i<24;++i){
        float turn=(i%2?1.f:-1.f)*((i+1)/2)*.2617994f;
        Point dir=direction(angle+turn);
        for(float fraction:{1.f,.76f,.55f}){
            float length=travel*fraction;
            Point p=from+dir*length;
            if(!inside(p)||length<chart.radius*2.12f)continue;
            float clearance=chart.radius*3.25f;
            for(auto it=chart.notes.rbegin();it!=chart.notes.rend();++it){
                if(time-it->end>chart.preview+.12*chart.speed)break;
                auto check=[&](Point prev){
                    clearance=std::min(clearance,distance(p,prev));
                    if(slide)clearance=std::min(clearance,distance((from+p)*.5f,prev));
                };
                check(it->head);
                if(it->path()){
                    check(it->tip());
                    check(it->at(std::lerp(it->time,it->end,it->kind==Kind::Reverse?.25:.5)));
                }
            }
            float cost=std::max(0.f,chart.radius*2.28f-clearance);
            float score=fraction*24-std::abs(turn)*9-cost*8-distance(p,{480,270})*.023f;
            if(score>bestScore){bestScore=score;best=p;bestAngle=angle+turn;}
        }
    }
    angle=bestAngle;
    return best;
}
}

Chart generate(const Analysis& input,Options options,double speed){
    Chart chart;
    chart.speed=speed=std::clamp(speed,.7,1.5);
    const double d=std::clamp(options.difficulty,0,100)*.01;
    auto bias=[&](Skill skill){return std::clamp(options.weights[skill],0,100)*.02-1;};
    chart.radius=float(48-20*d);
    // A symmetric outer window, still shorter than the closest possible
    // pair. Adjacent windows can overlap so aim also matters in a stream.
    chart.window=(.195-.090*d)*speed;
    chart.preview=(1.34-.69*d)*speed;
    const double gap=(.55-.43*d)*speed;
    const double pairGap=(.235-.125*d)*speed;
    const double recovery=(.29-.17*d)*speed;
    const double beat=input.bpm>0?60/input.bpm:.5;
    const auto& points=input.accents;
    const double stamina=bias(Stamina),fingers=bias(Fingers);
    auto chosen=anchors(input,gap,recovery,d,bias(Bursts),stamina,fingers,speed);
    syncopate(chosen,input,fingers,recovery,speed);
    // Carry fractional preferences across phrases. An unavailable pattern
    // can defer its turn, but must never build up a large backlog.
    double weights[]={double(options.singles),double(options.doubles),double(options.holds)};
    double total=weights[0]+weights[1]+weights[2];
    if(total<=0){weights[0]=total=1;}
    double credit[3]{};
    float angle=0;
    int number=0,rapid=0;
    auto append=[&](const Accent& a,Kind kind,double end){
        bool first=chart.notes.empty();
        double available=first?1.:(a.time-chart.notes.back().end)/speed;
        bool pair=kind==Kind::PairEnd;
        if(!pair&&(available>.95||number>=8||(kind==Kind::PairStart&&number==7)))number=0;
        Note n{a.time,end,{}, {}, {},kind,++number};
        float turn=a.brightness>.32f?-1.f:1.f;
        float smooth=float(bias(Flow));
        angle+=turn*(pair?.22f:.51f+.77f*a.strength)*(1-.72f*smooth);
        float speedLimit=float(700+700*d);
        // Fast phrases get shorter gestures. Jumps spend the extra travel
        // budget on spaced accents, without removing the hard velocity cap.
        float reach=pair?chart.radius*2.55f:float((168+125*d)*(1+.2*a.strength)*(1+.49*bias(Jumps)));
        if(!pair&&available<.31)reach*=1-.26f*std::max(0.f,smooth);
        reach=std::max(reach,chart.radius*2.3f);
        float travel=std::min(reach,float(available)*speedLimit);
        n.head=first?Point{width*.43f,height*.51f}:
            place(chart,chart.notes.back().tail,angle,travel,a.time,false);
        n.tail=n.bend=n.head;
        if(n.path()){
            angle+=turn*.38f;
            float tech=float(bias(Sliders));
            bool reverse=kind==Kind::Reverse;
            double span=(end-a.time)/speed/(reverse?2:1);
            float length=std::clamp(float(span*(310+155*d))*(1+.35f*tech),
                                    chart.radius*2.3f,315.f);
            auto tip=place(chart,n.head,angle,length,a.time,true);
            Point delta=tip-n.head;
            n.bend=(n.head+tip)*.5f+Point{-delta.y,delta.x}*(turn*(.23f+.2f*tech));
            if(!inside(n.bend))n.bend=(n.head+tip)*.5f;
            if(reverse){n.turn=tip;angle+=3.14159265f;}
            else n.tail=tip;
        }
        if(available>.29||n.sustained())rapid=0;
        if(!n.sustained())++rapid;
        chart.notes.push_back(n);
    };
    double runStart=-10;
    const double endurance=(3+7*d)*std::pow(3.,stamina);
    const int burstSize=std::clamp(int(std::round(9-2*bias(Bursts)+2*stamina)),5,9);
    // Limit sustained tapping in real time, even when a pair or slider
    // interrupts a run. Preserve a slot for an upcoming main beat.
    const auto budget=size_t(std::round((10+14*d)*(1+.53*stamina)));
    size_t window=0;
    double holdCredit=0,returnCredit=0;
    for(size_t index=0;index<chosen.size();++index){
        size_t start=chosen[index];
        auto& a=points[start];
        if(!chart.notes.empty()&&a.time-chart.notes.back().end<recovery-1e-6)continue;
        auto& notes=chart.notes;
        while(window<notes.size()&&a.time-notes[window].time>=4*speed)++window;
        size_t load=notes.size()-window;
        if(stamina<0&&(load>=budget||(load+1>=budget&&a.pulse<.6f)))continue;
        double gapSince=notes.empty()?10.:(a.time-notes.back().time)/speed;
        if(gapSince>=.46)runStart=a.time;
        // Separate short drills at weak subdivisions. A strong beat takes
        // precedence and can turn the passage into a continuous stream.
        if(bias(Bursts)>0&&rapid>=burstSize&&gapSince<=.29&&a.pulse<.6f)continue;
        // Insert breathing room on a weaker subdivision before a sustained
        // run piles up. The threshold ranges from short drills to long runs.
        if((a.time-runStart)/speed> endurance&&gapSince<.46&&a.pulse<.6f)continue;
        for(int j=0;j<3;++j)credit[j]=std::min(1.6,credit[j]+weights[j]/total);

        // A pair always uses two real attacks. Favour half-beats and avoid
        // stealing an upcoming strong pulse for a barely audible extra tap.
        size_t partner=start;
        double pairQuality=0;
        size_t limit=index+1<chosen.size()?chosen[index+1]:points.size()-1;
        for(size_t j=start+1;j<=limit;++j){
            double delta=points[j].time-a.time;
            if(delta>(.39-.06*d)*speed||points[j].time>input.duration-.28)break;
            if(delta<pairGap||points[j].strength<.14f)continue;
            double quality=points[j].strength+.2*points[j].pulse-(.55-.5*fingers)*std::abs(delta/beat-.5);
            if(quality>pairQuality){pairQuality=quality;partner=j;}
        }
        // Fit the trail to sustained audio. Leave room to release and move
        // to the next pronounced accent. Prefer a beat or half-beat ending.
        double minimum=.36*speed;
        double hold=std::min({a.sustain,(1.22+.2*d)*speed,input.duration-a.time-.28});
        double returnSpan=0;
        for(size_t j=index+1;j<chosen.size();++j){
            auto& b=points[chosen[j]];
            if(b.time-a.time>hold+recovery)break;
            if(b.pulse>.48f||b.strength>.82f){
                double space=b.time-a.time-recovery;
                // A close accent can mark the end of a slide instead of
                // forcing another tap before the gesture has begun.
                if(b.time-a.time<minimum)continue;
                double roundTrip=2*(b.time-a.time);
                if(b.pulse>.48f&&roundTrip<=hold+.001)returnSpan=roundTrip;
                hold=space>=minimum?space:std::min(hold,b.time-a.time);
                break;
            }
        }
        double snapped=std::floor((hold+.001)/(beat*.5))*beat*.5;
        if(snapped>=minimum)hold=snapped;
        int type=0;
        double priority=weights[0]?credit[0]:-10;
        // Group repeated half-beats for a steadier tapping rhythm. At
        // higher finger-control settings, favour isolated changes of pace.
        bool afterPair=!notes.empty()&&notes.back().kind==Kind::PairEnd&&gapSince<=.32;
        double pairScore=credit[1]+pairQuality*.17-fingers*(afterPair?1.3:-.25);
        if(weights[1]&&partner!=start&&(stamina>=0||load+2<=budget)&&pairScore>priority){
            type=1;priority=pairScore;
        }
        if(weights[2]&&hold>=minimum&&credit[2]+hold*.16+.12*bias(Sliders)>priority)type=2;
        if(weights[type])credit[type]-=1;
        if(type==2){
            // Favour stationary holds on short sounds. A strong accent
            // can mark the turn instead of the exit if the sound lasts
            // through the return trip. Otherwise use a long even division.
            auto kind=Kind::Slide;
            holdCredit+=(.27-.17*bias(Sliders))*(hold<.67*speed?1.35:.72);
            bool room=returnSpan>0||hold>=.76*speed;
            if(room)returnCredit+=.37+.18*bias(Sliders);
            if(room&&returnCredit>=1){
                kind=Kind::Reverse;
                if(returnSpan>0)hold=returnSpan;
                returnCredit-=1;
                ++chart.reverses;
            }else if(holdCredit>=1){
                kind=Kind::Hold;
                holdCredit-=1;
                ++chart.stationary;
            }
            append(a,kind,a.time+hold);
            ++chart.holds;
        }else if(type==1){
            append(a,Kind::PairStart,a.time);
            append(points[partner],Kind::PairEnd,points[partner].time);
            ++chart.doubles;
        }else{
            append(a,Kind::Tap,a.time);
            ++chart.singles;
        }
    }
    evaluate(chart);
    return chart;
}
}
