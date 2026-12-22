#include "rhythm/session.h"
#include <algorithm>
#include <cmath>

namespace pm::rhythm {
namespace {
constexpr int value[]{0,40,75,100};
constexpr double releaseGrace=.065,recoverGrace=.125;
Grade gradeFor(const Chart& map,double error){
    double delta=std::abs(error);
    return delta<=map.window*Chart::perfect+1e-9?Grade::Perfect:
        delta<=map.window*Chart::great+1e-9?Grade::Great:Grade::Good;
}
}

double Session::accuracy()const{
    return next?(counts[3]+.75*counts[2]+.4*counts[1])*100/next:100;
}
const Feedback& Session::recent(size_t age)const{
    return feedback[(events+feedback.size()-1-age)%feedback.size()];
}
void Session::emit(Cue cue,Grade grade,Point point,double time,double error,size_t note){
    // Retire a prompt once corrected. Preserve independent reactions for
    // neighbouring notes, and the timing of a slider head after its tail.
    for(auto& f:feedback)if(f.note==note&&f.time>=time-2){
        if(!f.timed()||cue==Cue::Improved)f.time=-10;
    }
    feedback[events++%feedback.size()]={cue,grade,point,time,error,note};
}
void Session::judge(Grade grade,double time,Point point,double error){
    bool sustained=holding>=0;
    holding=-1;tracking=false;retryUntil=-10;
    last=grade;lastTime=time;lastError=error;
    emit(grade==Grade::Miss?Cue::Miss:sustained?Cue::Tail:Cue::Hit,grade,point,time,error,next);
    ++counts[int(grade)];++next;
    if(grade==Grade::Miss){combo=0;return;}
    timingSum+=sustained?headError:error;
    best=std::max(best,++combo);
    score+=value[int(grade)]+std::min(combo-1,50);
}
bool Session::canImprove(const Chart& map,double time)const{
    if(!next||holding>=0||lastError>=0||last==Grade::Perfect||last==Grade::Miss)return false;
    auto& note=map.notes[next-1];
    return !note.sustained()&&time<=note.time+map.window*(last==Grade::Good?Chart::great:Chart::perfect)+1e-9;
}
void Session::follow(const Chart& map,const Note& note,double time,Point cursor){
    double until=std::clamp(time,note.time,note.end);
    double elapsed=until-lastSample;
    float reach=map.radius*1.55f;
    if(elapsed>0){
        // Integrate the cursor between samples. A single delayed paint
        // must not charge the entire interval to its final mouse position.
        int steps=std::clamp(int(std::ceil(elapsed/(.008*map.speed))),1,256);
        double step=elapsed/steps;
        for(int i=0;i<steps;++i){
            float fraction=(i+.5f)/steps;
            auto p=lastCursor+(cursor-lastCursor)*fraction;
            auto at=note.at(lastSample+step*(i+.5));
            if(down[holding]&&distance(p,at)<=reach)offPath=0;
            else{offPath+=step;lostTotal+=step;}
            if(offPath>recoverGrace*map.speed+1e-9||lostTotal>.24*map.speed+1e-9){
                judge(Grade::Miss,time,at);
                return;
            }
        }
        lastSample=until;
    }
    lastCursor=cursor;
    tracking=down[holding]&&distance(cursor,note.at(time))<=reach;
    if(time>=note.end)
        judge(tracking||offPath<=releaseGrace*map.speed?head:Grade::Miss,note.end,note.tail);
}
void Session::update(const Chart& map,double time,Point cursor){
    while(next<map.notes.size()){
        const auto& note=map.notes[next];
        if(holding>=0){
            follow(map,note,time,cursor);
            if(holding>=0)break;
        }else{
            double close=std::max(note.time+map.window,retryUntil);
            if(time<=close+1e-9)break;
            judge(Grade::Miss,close,note.head);
        }
    }
}
void Session::key(const Chart& map,int key,bool pressed,double time,Point cursor){
    if(key<0||key>1||pressed==down[key])return;
    update(map,time,cursor);
    down[key]=pressed;
    if(pressed)pressedAt[key]=time;
    if(holding>=0){
        const auto& note=map.notes[next];
        bool near=distance(cursor,note.at(time))<=map.radius*1.55f;
        if(!pressed&&holding==key){
            if(note.end-time<=releaseGrace*map.speed&&distance(cursor,note.tail)<=map.radius*1.65f){
                judge(head,time,note.tail);
            }else if(down[1-key]&&pressedAt[1-key]>=headTime)holding=1-key;
            else tracking=false; // grace starts now, either key can recover
        }else if(pressed&&near){
            // A second strike can improve the head without restarting
            // the hold or forgiving time spent away from its path.
            double error=time-note.time;
            auto grade=gradeFor(map,error);
            if(headError<0&&grade>head&&distance(cursor,note.head)<=map.radius){
                head=grade;headError=error;
                ++improvements;
                emit(Cue::Improved,head,note.head,time,error,next);
            }else if(!tracking)emit(Cue::Regrip,head,note.at(time),time,0,next);
            if(!tracking){holding=key;tracking=true;}
        }
        return;
    }
    if(!pressed)return;
    // Search only the open windows under the pointer. An overdue note
    // must not eat a well-aimed press on its neighbour in a fast phrase.
    for(size_t i=next;i<map.notes.size();++i){
        const auto& note=map.notes[i];
        double error=time-note.time;
        if(error < -map.window-1e-9)break;
        if(i>next&&time<map.notes[i-1].time)break;
        if(distance(cursor,note.head)>map.radius&&
           !(note.path()&&error>0&&distance(cursor,note.at(time))<=map.radius))continue;
        while(next<i)judge(Grade::Miss,time,map.notes[next].head);
        head=gradeFor(map,error);
        if(note.sustained()){
            holding=key;tracking=true;headTime=time;headError=error;
            lastSample=std::max(time,note.time);lastCursor=cursor;
            offPath=lostTotal=0;
            emit(Cue::Head,head,note.head,time,error,next);
        }else judge(head,time,note.head,error);
        return;
    }
    // An early non-perfect tap already scored. A better press on that
    // same target replaces its grade without awarding a second combo.
    if(canImprove(map,time)){
        const auto& note=map.notes[next-1];
        if(distance(cursor,note.head)<=map.radius){
            auto grade=gradeFor(map,time-note.time);
            if(grade>last){
                score+=value[int(grade)]-value[int(last)];
                timingSum+=time-note.time-lastError;
                ++improvements;
                --counts[int(last)];++counts[int(grade)];
                last=grade;lastTime=time;lastError=time-note.time;
                emit(Cue::Improved,last,note.head,time,lastError,next-1);
            }
            return;
        }
    }
    if(next){
        const auto& prev=map.notes[next-1];
        if(time-lastTime<.2*map.speed&&distance(cursor,prev.head)<=map.radius){
            if(last==Grade::Miss)emit(Cue::Late,Grade::Miss,prev.head,time,time-prev.time,next-1);
            return;
        }
    }
    if(next==map.notes.size())return;
    const auto& note=map.notes[next];
    float aim=distance(cursor,note.head);
    auto cue=aim<=map.radius?Cue::Early:Cue::Aim;
    // A late strike just outside a tap's rim leaves a single short
    // opportunity to re-aim. It cannot extend into the next beat, chain
    // further retries, or turn an untouched miss into a hit.
    double close=note.time+map.window;
    if(!note.sustained()&&retryUntil<0&&aim>map.radius&&aim<=map.radius*1.55f&&time<=close){
        double until=std::min(close+.050*map.speed,time+.090*map.speed);
        if(next+1<map.notes.size())until=std::min(until,map.notes[next+1].time);
        if(until>close)retryUntil=until;
    }
    emit(cue,Grade::Miss,cue==Cue::Early?note.head:cursor,time,time-note.time,next);
}
void Session::suspend(){
    down={};pressedAt={-10,-10};
    tracking=false;
}
void Session::finish(const Chart& map){
    while(next<map.notes.size()){
        auto& n=map.notes[next];
        judge(Grade::Miss,n.end,n.head);
    }
}
}
