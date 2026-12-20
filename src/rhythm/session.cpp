#include "rhythm/session.h"
#include <algorithm>
#include <cmath>

namespace pm::rhythm {
double Session::accuracy()const{
    return next?(counts[3]+.75*counts[2]+.4*counts[1])*100/next:100;
}
void Session::judge(Grade grade,double time,Point point){
    holding=-1;
    last=grade;lastTime=time;lastPoint=point;
    ++counts[int(grade)];++next;
    if(grade==Grade::Miss){combo=0;return;}
    best=std::max(best,++combo);
    constexpr int value[]{0,40,75,100};
    score+=value[int(grade)]+std::min(combo-1,50);
}
void Session::update(const Chart& map,double time,Point cursor){
    while(next<map.notes.size()){
        const auto& note=map.notes[next];
        if(holding>=0){
            double elapsed=std::max(0.,std::min(time,note.end)-lastSample);
            lastSample=std::max(time,lastSample);
            // Accumulate lost contact in media time, independent of frame rate.
            if(!down[holding]||distance(cursor,note.at(time))>map.radius*1.55f)offPath+=elapsed;
            if(offPath>.085*map.speed)judge(Grade::Miss,time,note.at(time));
            else if(time>=note.end)judge(head,time,note.tail);
            else break;
        }else if(time>note.time+map.window)judge(Grade::Miss,time,note.head);
        else break;
    }
}
void Session::key(const Chart& map,int key,bool pressed,double time,Point cursor){
    if(key<0||key>1||pressed==down[key])return;
    update(map,time,cursor);
    down[key]=pressed;
    if(next==map.notes.size())return;
    const Note& note=map.notes[next];
    if(holding>=0){
        if(!pressed&&holding==key){
            bool complete=note.end-time<=.064*map.speed&&distance(cursor,note.tail)<map.radius*1.65f;
            judge(complete?head:Grade::Miss,time,note.at(time));
        }
        return;
    }
    double error=std::abs(note.time-time);
    if(!pressed||error>map.window||distance(cursor,note.head)>map.radius)return;
    head=error<map.window*.34?Grade::Perfect:error<map.window*.68?Grade::Great:Grade::Good;
    if(note.kind==Kind::Slide){
        holding=key;lastSample=std::max(time,note.time);offPath=0;
    }else judge(head,time,note.head);
}
void Session::suspend(){
    // The resume count-in allows the same key to be re-gripped.
    down={};
}
void Session::finish(const Chart& map){
    while(next<map.notes.size()){
        auto& n=map.notes[next];
        judge(Grade::Miss,n.end,n.head);
    }
}
}
