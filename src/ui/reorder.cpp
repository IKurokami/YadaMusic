#include "ui/app.h"

namespace pm {
namespace {
constexpr float stride=68;
}
void App::queueEdit(int from,int to,int oldCursor){
    const int cursor=int(playback.cursor);
    if(dest.page==Page::Queue&&reorder.from<0)pageRows.edit(from,to,reduce);
    // Up next pins the current occurrence above the list. Account for the
    // missing row on each side of the edit, including moves from history.
    if(upNext.open){
        if(from!=oldCursor){
            trayRows.edit(from-(from>oldCursor),to-(to>cursor),reduce);
        }else if(to<0)trayRows.edit(cursor,-1,reduce);
    }
    if(from<0||peek.action.type!=A::Jump||peek.action.slot!=from)return;
    if(to<0){peek.removed=true;return;}
    peek.action.slot=to;peek.retarget=true;
    auto& list=peek.tray?upNext.list:scroll;
    float step=peek.tray?62.f:stride;
    float y=(to-(peek.tray&&to>cursor))*step;
    if(y<list.get()||y+step>list.get()+list.page())
        list.to(std::max(0.f,y-step));
}
void App::orderRows(int from,int to){
    if(!sortable()||from<0||to<0||from>=int(items.size())||to>=int(items.size())||from==to)return;
    if(dest.page==Page::Queue){
        int cursor=int(playback.cursor);
        if(playback.queue!=items||!playback.move(from,to))return;
        queueEdit(from,to,cursor);
        // A pending replacement must not undo the listener's edit.
        saveQueue(tuning<0);
    }else{
        auto it=lists.find(dest.title);
        if(it==lists.end())return;
        // A playlist may contain missing files. Convert the visible indices
        // back to occurrences in storage, without discarding those entries.
        auto& list=it->second;
        size_t source=list.size(),target=list.size();
        int row=0;
        for(size_t j=0;j<list.size();++j)if(available(list[j])){
            if(row==from)source=j;
            if(row==to)target=j;
            ++row;
        }
        if(!moveEntry(list,source,target))return;
        if(reorder.from<0)pageRows.edit(from,to,reduce);
        saveList(dest.title);
    }
    moveEntry(items,from,to);
    libraryDirty=true;request();
}
void App::dragOrder(float y){
    if(reorder.from<0||items.empty())return;
    reorder.y=y;
    float centre=y-reorder.grab-scroller.y+scroll.get();
    reorder.to=std::clamp(int(std::floor(centre/stride)),0,int(items.size())-1);
    request();
}
void App::reorderMotion(){
    moving|=pageRows.advance(dt,reduce);
    moving|=trayRows.advance(dt,reduce);
    if(reorder.from>=0){
        if(!sortable()||reorder.from>=int(items.size())||items[reorder.from]!=reorder.id){
            cancelGesture();reorder={};return;
        }
        float edge=std::min(62.f,scroller.h*.25f);
        float speed=std::clamp((reorder.y-(scroller.b()-edge))/edge,0.f,1.f)
                   -std::clamp((scroller.y+edge-reorder.y)/edge,0.f,1.f);
        if(speed!=0&&maxScroll>0){
            float old=scroll.get();
            scroll.jump(old+std::min(.04,dt)*speed*735);
            if(old!=scroll.get()){dragOrder(reorder.y);moving=true;}
        }
    }
    if(!tick(reorder.lift,fast,.002)&&reorder.from<0)reorder.settling=-1;
    std::erase_if(reorder.neighbors,[&](const auto& p){
        return !sortable()||std::abs(p.first*stride-scroll.get()-scroller.h*.5f)>scroller.h*.5f+3*stride||
            (reorder.from<0&&!p.second.active()&&p.second.x==0);
    });
}
void App::finishOrder(bool commit){
    int from=reorder.from;
    if(from<0)return;
    int to=commit?reorder.to:from;
    bool valid=sortable()&&from<int(items.size())&&to>=0&&to<int(items.size())&&items[from]==reorder.id;
    if(!valid){reorder={};return;}
    float centre=std::clamp(reorder.y-reorder.grab,scroller.y+31.5f,scroller.b()-31.5f);
    // Transfer each visible row's current displacement to its new slot.
    // A fast release (before the neighbours settle) stays continuous.
    auto old=std::move(reorder.neighbors);
    reorder.neighbors.clear();
    for(auto& [index,offset]:old){
        int target=int(movedIndex(index,from,to));
        offset.x+=(index-target)*stride;offset.to(0);
        reorder.neighbors.emplace(target,offset);
    }
    auto& released=reorder.neighbors[to];
    released.jump(centre-scroller.y-31.5f+scroll.get()-to*stride);released.to(0);
    if(commit)orderRows(from,to);
    reorder.from=reorder.to=-1;reorder.settling=to;reorder.lift.to(0);request();
}
}
