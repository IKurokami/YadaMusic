#include "ui/app.h"

namespace pm {
namespace {
constexpr float trayStep=62;
}
bool App::validQueueHold(const Drag::QueueHold& hold)const{
    const auto& t=together;
    auto& slice=hold.slice;
    if(hold.from<0||size_t(hold.from)>=slice.count()||size_t(hold.to)>=slice.count()||
       hold.session!=t.session||hold.revision!=t.queueRevision||(!t.hosting&&hold.order!=t.published)||
       (t.guest()&&!t.status.can(lan::EditQueue)))return false;
    if(slice!=QueueSlice{playback.queue.size(),playback.cursor,slice.room,playback.repeat}||
       playback.queue[slice.index(hold.from)]!=hold.track)return false;
    if(!slice.room)return !modal&&upNext.open&&upNext.rows.h>0;
    auto& m=t.status.music;
    if(dialog()!=Dialog::Together||t.panel!=Together::Panel::Queue||menuList.h<=0||t.queueStep<=0)return false;
    return !t.room||t.hosting||(m.order&&m.order==hold.order&&m.order->size()==slice.size&&m.cursor==slice.cursor&&m.repeat==slice.repeat);
}
bool App::armQueueHold(float x,float y,bool room){
    auto& t=together;
    QueueSlice slice{playback.queue.size(),playback.cursor,room,playback.repeat};
    if(slice.count()<2||(room&&dialog()!=Dialog::Together))return false;
    // Resolve the row behind any nested action. Short taps still go to
    // the original button. Vertical drags can start on the cover as well.
    for(auto it=accessible.rbegin();it!=accessible.rend();++it){
        const auto& n=**it;
        auto a=n.action;
        if(!n.bounds.has(x,y))continue;
        int row{};
        if(room&&!t.room){
            if(a.type!=A::Jump)continue;
            if(size_t(a.slot)>=slice.size||playback.queue[a.slot]!=a.arg)return false;
            row=int((size_t(a.slot)+slice.size-slice.cursor-1)%slice.size);
        }else if(room){
            if(a.type!=A::Listen||a.arg!=Together::Jump)continue;
            auto found=roomIndex(unsigned(a.slot));
            if(!found||*found>=slice.size)return false;
            row=int((*found+slice.size-slice.cursor-1)%slice.size);
        }else{
            if(a.type!=A::Jump)continue;
            row=a.slot-(size_t(a.slot)>slice.cursor);
            if(size_t(row)>=slice.count()||playback.queue[slice.index(row)]!=a.arg)return false;
        }
        if(size_t(row)>=slice.count())return false;
        Drag::QueueHold hold{slice,t.hosting?nullptr:t.published,playback.queue[slice.index(row)],row,row,t.session,t.queueRevision};
        if(!validQueueHold(hold))return false;
        hold.cover=!room&&n.artwork.w>0&&n.artwork.inset(-5).has(x,y);
        drag.hold=std::move(hold);
        drag.initial=y-n.unclipped.cy();
        return true;
    }
    return false;
}
void App::beginQueueHold(){
    if(drag.type!=Drag::Type::Pending||drag.hold.from<0)return;
    KillTimer(hwnd,queueHoldTimer);
    if(!validQueueHold(drag.hold)){cancelGesture();return;}
    cancelPreviewDwell();
    releaseCandidates(Drag::Type::None);
    auto& list=drag.hold.slice.room?menuScroll():upNext.list;
    list.jump(list.get());
    drag.type=Drag::Type::QueueOrder;drag.active=true;
    pressed=focus=hot=0;
    updateQueueHold(drag.y,false);
    request();
}
int App::heldQueueRow(bool room)const{
    return drag.type==Drag::Type::QueueOrder&&drag.hold.slice.room==room?drag.hold.from:-1;
}
void App::updateQueueHold(float y,bool scrollEdge){
    auto& hold=drag.hold;
    if(!validQueueHold(hold)){cancelGesture();return;}
    bool room=hold.slice.room;
    auto view=room?menuList:upNext.rows;
    auto& list=room?menuScroll():upNext.list;
    float step=room?together.queueStep:trayStep;
    if(scrollEdge&&list.maximum()>0&&view.inset(-38).has(drag.lastX,y)){
        auto edge=std::min(step*.8f,view.h*.25f);
        auto speed=std::clamp((y-view.b()+edge)/edge,0.f,1.f)-std::clamp((view.y+edge-y)/edge,0.f,1.f);
        if(speed!=0&&std::abs(y-drag.y)>4){
            auto old=list.get();
            list.jump(old+std::min(.04,dt)*speed*735);
            moving|=list.get()!=old;
        }
    }
    float center=y-drag.initial-view.y+list.get();
    if(!room)center=queueSections(true).contentY(center,step);
    hold.to=std::clamp(int(std::floor(center/step)),0,int(hold.slice.count())-1);
}
float App::queueRowTop(bool room,int index,Rect view,float step,float height){
    auto& rows=room?together.rows:trayRows;
    float origin=view.y-(room?menuScroll():upNext.list).get();
    auto sections=room?QueueSections{}:queueSections(true);
    origin+=sections.offset(index);
    int held=heldQueueRow(room);
    if(held>=0){
        if(index==held){
            float y=std::clamp(drag.lastY-drag.initial-height*.5f,view.y,std::max(view.y,view.b()-height));
            // Seed the existing room/tray reflow from the actual drop pose.
            rows.offsets[index].jump((y-origin)/step-index);
            return y;
        }
        float goal=(sections.top(int(movedIndex(index,held,drag.hold.to)),step)-sections.top(index,step))/step;
        if(goal||rows.offsets.contains(index)){
            auto& offset=rows.offsets[index];
            if(reduce)offset.jump(goal);
            else if(offset.goal!=goal){offset.to(goal);moving=true;}
        }
    }
    return origin+(index+rows.offset(index))*step;
}
void App::finishQueueHold(const Drag& last,bool commit){
    auto& hold=last.hold;
    auto& slice=hold.slice;
    auto& rows=slice.room?together.rows:trayRows;
    for(auto& [_,offset]:rows.offsets)offset.to(0);
    auto view=slice.room?menuList:upNext.rows;
    if(!commit||hold.from==hold.to||!view.inset(-38).has(last.lastX,last.lastY)||!validQueueHold(hold))return;
    if(changeRoomQueue(slice.index(hold.from),slice.target(hold.from,hold.to))&&slice.room)roomTick();
}
void App::queueEdit(int from,int to,int oldCursor){
    if(drag.type==Drag::Type::QueueSwipe||(drag.type==Drag::Type::Pending&&drag.swipeRow))cancelGesture();
    queueSwipe={};
    if(drag.hold.from>=0)cancelGesture();
    noteQueueEdit(from,to);
    const int cursor=int(playback.cursor);
    if(dest.page==Page::Queue&&reorder.from<0)pageRows.edit(from,to,reduce);
    // Up next pins the current occurrence above the list. Account for the
    // missing row on each side of the edit, including moves from history.
    if(upNext.open){
        if(from!=oldCursor){
            trayRows.edit(from-(from>oldCursor),to-(to>cursor),reduce);
        }else if(to<0)trayRows.edit(cursor,-1,reduce);
    }
    previewQueueEdit(from,to);
}
void App::orderRows(int from,int to){
    if(!sortable()||from<0||to<0||from>=int(items.size())||to>=int(items.size())||from==to)return;
    if(dest.page==Page::Queue){
        if(playback.queue!=items||!changeRoomQueue(from,to)||together.guest())return;
    }else{
        auto it=lists.find(dest.title);
        if(it==lists.end())return;
        if(!movePlaylistEntry(it->second,items,from,to,[this](Id id){return available(id);}))return;
        if(reorder.from<0)pageRows.edit(from,to,reduce);
        saveList(dest.title,OrderChange::Reorder);
        // An open preview may need retargeting. Otherwise the move below
        // already updates the list without refiltering or showing a loader.
        if(peek.key)libraryDirty=true;
    }
    moveEntry(items,from,to);
    request();
}
void App::dragOrder(float y){
    if(reorder.from<0||items.empty())return;
    reorder.y=y;
    const float stride=songStride();
    float centre=y-reorder.grab-rowsTop+scroll.get();
    if(dest.page==Page::Queue)centre=queueSections(false).contentY(centre,stride);
    reorder.to=std::clamp(int(std::floor(centre/stride)),0,int(items.size())-1);
    request();
}
void App::reorderMotion(){
    if(drag.hold.from>=0){
        if(!validQueueHold(drag.hold))cancelGesture();
        else if(drag.active)updateQueueHold(drag.lastY,true);
    }
    moving|=pageRows.advance(dt,reduce);
    moving|=trayRows.advance(dt,reduce);
    if(reorder.from>=0){
        if(!sortable()||reorder.from>=int(items.size())||items[reorder.from]!=reorder.id){
            cancelGesture();reorder={};return;
        }
        auto area=scroller.intersect(pageContent());
        float edge=std::clamp(area.h*.25f,1.f,62.f);
        float speed=std::clamp((reorder.y-(area.b()-edge))/edge,0.f,1.f)
                   -std::clamp((area.y+edge-reorder.y)/edge,0.f,1.f);
        if(speed!=0&&maxScroll>0){
            float old=scroll.get();
            scroll.jump(old+std::min(.04,dt)*speed*735);
            if(old!=scroll.get()){dragOrder(reorder.y);moving=true;}
        }
    }
    if(!tick(reorder.lift,fast,.002)&&reorder.from<0)reorder.settling=-1;
    const float stride=songStride();
    std::erase_if(reorder.neighbors,[&](const auto& p){
        return !sortable()||std::abs(rowsTop-scroller.y+p.first*stride-scroll.get()-scroller.h*.5f)>scroller.h*.5f+3*stride||
            (reorder.from<0&&!p.second.active()&&p.second.x==0);
    });
}
void App::finishOrder(bool commit){
    int from=reorder.from;
    if(from<0)return;
    int to=commit?reorder.to:from;
    bool valid=sortable()&&from<int(items.size())&&to>=0&&to<int(items.size())&&items[from]==reorder.id;
    if(!valid){reorder={};return;}
    const float stride=songStride(),half=(stride-3)*.5f;
    auto area=scroller.intersect(pageContent());
    float centre=std::clamp(reorder.y-reorder.grab,area.y+half,area.b()-half);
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
    released.jump(centre-rowsTop-half+scroll.get()-(dest.page==Page::Queue?queueSections(false).top(to,stride):to*stride));released.to(0);
    if(commit)orderRows(from,to);
    reorder.from=reorder.to=-1;reorder.settling=to;reorder.lift.to(0);request();
}
}
