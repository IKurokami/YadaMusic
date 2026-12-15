#include "ui/app.h"
#include "overview.h"
#include <windowsx.h>
namespace pm {
void App::scrollSettings(){
    SystemParametersInfoW(SPI_GETWHEELSCROLLLINES,0,&wheelLines,0);
    SystemParametersInfoW(SPI_GETWHEELSCROLLCHARS,0,&wheelChars,0);
}
void App::breakFollow(){
    if(dest.page==Page::Lyrics){
        freeScrollUntil=now()+4;SetTimer(hwnd,6,4010,nullptr);
    }
}
bool App::gestureStart(float x,float y){
    if(drag.type!=Drag::Type::None)cancelGesture();
    if(modal||!loaded)return false;
    if(pages.menu&&!pages.sheet.has(x,y)&&!brandRect().has(x,y)){toggleDrawer(false);return true;}
    if(shade.active&&!shade.surface.has(x,y)){
        toggleControls(false);return true;
    }
    auto n=at(x,y);
    if(n&&(n->disabled||n->range||n->edit))return false;
    auto type=n?n->action.type:A::None;
    using Type=Drag::Type;
    if(pages.menu){
        drag.type=Type::Drawer;drag.initial=pages.drawer.unit();
    }else if(pages.recent){
        if(type==A::ChooseRecent&&n->action.slot==0){
            pages.snapAt=0;
            drag.type=Type::PanCards;drag.slot=int(n->action.arg);drag.initial=pages.offset.get();
        }else if(!n){toggleOverview(false);return true;}
        else return false;
    }else if(!shade.active&&!searchFocus&&(type==A::Drawer||(x<32&&y>=72&&!expanded))){
        drag.type=Type::Drawer;drag.initial=pages.drawer.unit();
    }else if(type==A::Overview){
        drag.type=Type::Indicator;
    }else if(type==A::Controls||(shade.active&&(shade.grip.has(x,y)||(!n&&shade.surface.has(x,y))))){
        drag.type=Type::Shade;drag.initial=shade.active?1.f:0.f;
    }else if(!shade.active&&!searchFocus&&type==A::QueueSheet){
        drag.type=Type::QueueSheet;drag.initial=upNext.lift.unit();
    }else if(!shade.active&&!searchFocus&&upNext.chips.has(x,y)){
        drag.type=Type::QueueChips;
    }else if(!shade.active&&!searchFocus&&upNext.rows.has(x,y)){
        drag.type=Type::QueueList;
    }else if(!shade.active&&type==A::Reorder&&sortable()){
        drag.type=Type::Reorder;drag.slot=n->action.slot;
        drag.initial=y-(scroller.y+drag.slot*68+31.5f-scroll.get());
    }else if(!shade.active&&type==A::Expand&&artRect.has(x,y)&&playback.queue.size()>1){
        drag.type=Type::Artwork;
    }else if(!shade.active&&!expanded&&!reduce&&!searchFocus&&!backstack.empty()&&
             ((previewReady&&canvas.hasPrevious())||backstack.back().preview)&&
             mainRect.has(x,y)&&x-mainRect.x<25&&nav.unit()>.95f&&!dest.viaPanel){
        drag.type=Type::Back;
    }else if(auto index=carouselAt(x,y);index!=-1){
        drag.type=Type::Carousel;drag.carousel=index;
    }else return false;
    drag.x=drag.lastX=x;drag.y=drag.lastY=y;drag.lastTime=now();
    if(!touching&&!n&&!cfg.hidden)SetCapture(hwnd);
    return false;
}
void App::cancelGesture(){
    using Type=Drag::Type;
    auto last=std::exchange(drag,{});
    if(last.type==Type::None)return;
    if(last.active){
        switch(last.type){
        case Type::Reorder:finishOrder(false);break;
        case Type::Carousel:if(auto row=carousel(last.carousel)){row->offset.release(1);row->snap();}break;
        case Type::Back:backDrag.to(0);break;
        case Type::Shade:toggleControls(last.initial>.5f);break;
        case Type::Artwork:artSwipe.to(0);break;
        case Type::Drawer:toggleDrawer(last.initial>.5f);break;
        case Type::QueueSheet:toggleUpNext(upNext.open);break;
        case Type::QueueList:upNext.list.release(1);break;
        case Type::QueueChips:upNext.filters.release(1);break;
        case Type::Overview:toggleOverview(false);break;
        case Type::Quick:pages.quick.to(0);break;
        case Type::PanCards:stepRecent(0);break;
        case Type::RemoveCard:pages.dismiss.to(0);break;
        default:break;
        }
    }
    pressed=0;
    if(!touching&&GetCapture()==hwnd)ReleaseCapture();
    request();
}
bool App::directGesture(UINT msg,float x,float y,DWORD eventTime){
    using Type=Drag::Type;
    if(msg==WM_LBUTTONDOWN){
        auto handled=gestureStart(x,y);
        if(drag.type==Type::Indicator)drag.lift.push(eventTime,y);
        return handled;
    }
    if(drag.type==Type::None)return false;
    bool end=msg==WM_LBUTTONUP;
    if(!end&&msg!=WM_MOUSEMOVE)return drag.active;
    float dx=x-drag.x,dy=y-drag.y;
    double time=now(),elapsed=std::max(.001,time-drag.lastTime);
    if(!drag.active){
        if(std::hypot(dx,dy)<5.5f){
            if(end)drag={};
            return false;
        }
        bool sideways=std::abs(dx)>1.08f*std::abs(dy);
        if(drag.type==Type::Indicator){
            bool canSwitch=!backstack.empty()&&((previewReady&&canvas.hasPrevious())||backstack.back().preview);
            drag.type=sideways&&canSwitch?Type::Quick:Type::Overview;
        }
        if(drag.type==Type::PanCards&&!sideways&&dy<0&&drag.slot>=0&&
            drag.slot<int(pages.order.size())&&pages.order[drag.slot]>=0)
            drag.type=Type::RemoveCard;
        if(drag.type==Type::QueueList&&dy>0&&upNext.list.get()<=.1f){
            drag.type=Type::QueueSheet;drag.initial=upNext.lift.unit();
        }
        if(((drag.type==Type::Carousel||drag.type==Type::Artwork||drag.type==Type::QueueChips)&&!sideways)||(drag.type==Type::Back&&(!sideways||dx<0))||
            (drag.type==Type::Shade&&sideways)||(drag.type==Type::Drawer&&!sideways)){
            drag={};pressed=0;return false;
        }
        if(scroll.held())scroll.release(1);
        switch(drag.type){
        case Type::Reorder:
            if(drag.slot<0||drag.slot>=int(items.size())){cancelGesture();return true;}
            scroll.jump(scroll.get());
            reorder={};reorder.from=reorder.to=drag.slot;reorder.id=items[drag.slot];
            reorder.grab=drag.initial;reorder.lift.to(1);break;
        case Type::Back:backPreview=true;backDrag.jump(0);break;
        case Type::Drawer:toggleDrawer(true);break;
        case Type::QueueList:upNext.list.grab();break;
        case Type::QueueChips:upNext.filters.grab();break;
        case Type::Overview:toggleOverview(true);break;
        case Type::Quick:pages.swapping=true;pages.sign=dx>0?1:-1;pages.quick.jump(0);break;
        case Type::RemoveCard:pages.removing=drag.slot;pages.dismiss.jump(0);break;
        case Type::Shade:toggleControls(true);break;
        case Type::Carousel:
            if(auto row=carousel(drag.carousel)){
                row->snapAt=0;row->offset.advanceTo(time);row->offset.grab();
            }else{cancelGesture();return true;}
            break;
        default:break;
        }
        drag.active=true;pressed=focus=hot=0;
    }
    mx=x;my=y;
    float stepX=x-drag.lastX,stepY=y-drag.lastY;
    if(stepX||stepY){
        bool horizontal=drag.type==Type::Back||drag.type==Type::Artwork||drag.type==Type::Quick||
                        drag.type==Type::Drawer||drag.type==Type::PanCards||drag.type==Type::QueueChips;
        auto speed=std::clamp((horizontal?stepX:stepY)/elapsed,-2400.,2400.);
        if(drag.type==Type::PanCards||drag.type==Type::RemoveCard||drag.type==Type::Quick||drag.type==Type::QueueSheet)
            drag.velocity=std::lerp(drag.velocity,speed,1-std::exp(-elapsed/.038));
        else drag.velocity=speed;
        drag.lastTime=time;drag.lastX=x;drag.lastY=y;
    }else if(elapsed>.065)drag.velocity=0;
    switch(drag.type){
    case Type::QueueSheet:upNext.lift.jump(std::clamp(drag.initial-dy/upNext.travel,0.f,1.f));break;
    case Type::QueueList:case Type::QueueChips:{
        bool horizontal=drag.type==Type::QueueChips;
        auto& surface=horizontal?upNext.filters:upNext.list;
        float delta=horizontal?stepX:stepY;
        if(delta)surface.drag(-delta,elapsed);
        if(end)surface.release(time-drag.lastTime);
        break;
    }
    case Type::Drawer:pages.drawer.jump(std::clamp(drag.initial+dx/324.f,0.f,1.f));break;
    case Type::Overview:
        // Ease into the stack without hitting a hard stop on fast swipes.
        if(end)drag.velocity=drag.lift.speed(eventTime,y);
        else drag.lift.push(eventTime,y);
        pages.overview.jump(overview::pull(-dy,canvas.h()));break;
    case Type::Quick:pages.quick.jump(std::clamp(pages.sign*dx/mainRect.w,0.f,1.f));break;
    case Type::PanCards:{
        float pos=drag.initial+dx/pages.stride;
        float limit=float(pages.order.size())-1;
        float edge=std::clamp(pos,0.f,std::max(0.f,limit));
        float extra=pos-edge;
        pages.offset.jump(edge+extra/(1+5.8f*std::abs(extra)));
        pages.panY.to(std::clamp(dy*.21f,-30.f,25.f));break;
    }
    case Type::RemoveCard:pages.dismiss.jump(std::clamp(-dy/canvas.h(),0.f,1.f));break;
    case Type::Reorder:dragOrder(y);break;
    case Type::Carousel:
        if(auto row=carousel(drag.carousel)){
            if(stepX)row->offset.drag(-stepX,elapsed);
            if(end){row->offset.release(time-drag.lastTime);row->snap();}
        }
        break;
    case Type::Shade:
        shade.open.jump(std::clamp(drag.initial+dy/310.f,0.f,1.f));break;
    case Type::Back:backDrag.jump(std::clamp(dx/mainRect.w,0.f,1.f));break;
    case Type::Artwork:artSwipe.jump(std::clamp(dx/std::max(70.f,artRect.w),-1.f,1.f));break;
    default:break;
    }
    if(end){
        auto last=std::exchange(drag,{});
        if(!touching&&GetCapture()==hwnd)ReleaseCapture();
        if(last.type==Type::QueueSheet){
            auto velocity=-last.velocity/upNext.travel;
            auto projected=upNext.lift.x+velocity*.16;
            toggleUpNext(projected>(upNext.open?.69:.31));
            upNext.lift.v=velocity;
        }
        if(last.type==Type::Drawer){
            toggleDrawer(pages.drawer.x+last.velocity*.00037>.48);
            pages.drawer.v=last.velocity/324;
        }
        if(last.type==Type::Overview){
            if(last.velocity<-850&&dy<-65){
                flickHome(-last.velocity);
            }else{
                bool stay=pages.overview.x-last.velocity*.00028>.43;
                pages.recent=stay;pages.overview.to(stay?1:0);
                pages.overview.v=-last.velocity/(canvas.h()*.34);
            }
        }
        if(last.type==Type::Quick){
            bool commit=pages.quick.x+pages.sign*last.velocity*.17/mainRect.w>.26;
            if(commit)quickSwitch(pages.sign,pages.quick.unit());
            else pages.quick.to(0);
            pages.quick.v=pages.sign*last.velocity/mainRect.w;
        }
        if(last.type==Type::PanCards){
            auto projected=pages.offset.x+last.velocity*.14/pages.stride;
            pages.offset.to(std::clamp(std::round(projected),0.,double(pages.order.size()-1)));
            pages.offset.v=last.velocity/pages.stride;
        }
        if(last.type==Type::RemoveCard){
            if(pages.dismiss.x-last.velocity*.13/canvas.h()>.19)forgetRecent(last.slot);
            else pages.dismiss.to(0);
        }
        if(last.type==Type::Reorder)finishOrder(scroller.inset(-38).has(x,y));
        if(last.type==Type::Shade){
            toggleControls(shade.open.x+last.velocity*.00026>.41);
            shade.open.v=last.velocity/310;
        }
        if(last.type==Type::Back){
            if(backDrag.x+last.velocity*.16/mainRect.w>.34){
                back();nav.v=std::max(0.,last.velocity/mainRect.w);
            }else{backDrag.to(0);backDrag.v=last.velocity/mainRect.w;}
        }
        if(last.type==Type::Artwork){
            double velocity=last.velocity/std::max(70.f,artRect.w);
            if(std::abs(artSwipe.x+.11*velocity)>.32&&std::abs(artSwipe.x)>.07&&playback.queue.size()>1){
                auto step=artSwipe.x<0?1:-1;
                auto next=(playback.cursor+playback.queue.size()+step)%playback.queue.size();
                double progress=std::abs(artSwipe.x);
                moveTo(next,0,playing);
                trackDirection=step;
                nowArt.jump(progress);nowArt.to(1);nowArt.v=-velocity*step;
                artSwipe.jump(0);
            }else{artSwipe.to(0);artSwipe.v=velocity;}
        }
    }
    request();return true;
}
void App::wheel(int delta,bool fine,bool horizontalAxis){
    if(!delta||touch.id||drag.active)return;
    if(pages.recent){
        if(!fine)stepRecent(delta<0?1:-1);
        else{
            pages.offset.to(std::clamp(pages.offset.goal-delta/260.,0.,double(pages.order.size()-1)));
            pages.snapAt=now()+.13;
            request();
        }
        return;
    }
    if(pages.menu||searchFocus||(!shade.active&&island.shell.has(mx,my)))return;
    if(!modal){
        if(auto n=at(mx,my);!horizontalAxis&&n&&n->action.type==A::Volume){
            setVolume((muted?0:volume)+delta/120.f*.04f);return;
        }
        if(auto n=at(mx,my);n&&n->range&&!horizontalAxis&&(n->dial||n->action.type==A::Band)){
            if(!fine&&(!canScroll||maxScroll<=0||(GetKeyState(VK_CONTROL)<0))){
                setValue(n->key,n->value+delta/120.f);return;
            }
        }
    }
    if(shade.active)return;
    auto units=horizontalAxis?wheelChars:wheelLines;
    if(!units)return;
    ScrollMotion* owner=nullptr;
    if(modal){
        if(dialog==Dialog::AddTo&&popup.has(mx,my)&&!horizontalAxis)owner=&menuScroll;
    }else if(upNext.chips.has(mx,my)){
        owner=&upNext.filters;
    }else if(upNext.rows.has(mx,my)){
        if(!horizontalAxis)owner=&upNext.list;
    }else if(upNext.handle.has(mx,my)){
        if(!horizontalAxis)toggleUpNext(delta<0);
        return;
    }else if(horizontalAxis){
        if(auto row=carousel(carouselAt(mx,my))){
            if(!fine){row->step(delta/WHEEL_DELTA);request();return;}
            owner=&row->offset;row->snap(.135);
        }
    }else if(canScroll&&(!expanded||expand.get()<.5f)){
        owner=&scroll;breakFollow();
    }
    if(!owner||owner->maximum()<=0)return;
    double unit=horizontalAxis?24.:32.;
    double distance=units==WHEEL_PAGESCROLL?owner->page()*.9:std::min(.92*owner->page(),unit*units);
    owner->advanceTo(now());
    owner->wheel(double(delta)/WHEEL_DELTA*distance*(horizontalAxis?1:-1),fine);
    request();
}
void App::dragThumb(int message,float y){
    if(message==WM_LBUTTONDOWN){
        scroll.advanceTo(now());breakFollow();scroll.grab(true);
        if(y<thumbRect.y||y>thumbRect.b())thumbOffset=thumbRect.h*.5f;
        else thumbOffset=y-thumbRect.y;
    }
    scroll.thumb(maxScroll*(y-scrollTrack.y-thumbOffset)/std::max(1.f,scrollTrack.h-thumbRect.h));
    if(message==WM_LBUTTONUP)scroll.release();
    request();
}
void App::cancelContact(){
    cancelGesture();
    if(scroll.held())scroll.release(1);
    if(menuScroll.held())menuScroll.release(1);
    touch={};touching=false;pressed=0;scrub=-1;request();
}
void App::touchInput(UINT message,WPARAM w,LPARAM l){
    auto id=GET_POINTERID_WPARAM(w);
    if(touch.id&&touch.id!=id)return;
    if(message==WM_POINTERCAPTURECHANGED||IS_POINTER_CANCELED_WPARAM(w)){cancelContact();return;}
    POINT p{GET_X_LPARAM(l),GET_Y_LPARAM(l)};ScreenToClient(hwnd,&p);
    float x=p.x/scale,y=p.y/scale;
    POINTER_INFO pi{};
    bool info=GetPointerInfo(id,&pi)!=FALSE;
    DWORD timestamp=info?pi.dwTime:GetTickCount();
    double time=now();
    using Owner=Contact::Owner;
    if(message==WM_POINTERDOWN){
        if(modal&&!popup.has(x,y)){hide();return;}
        inputStamp=time;
        touch={};touch.id=id;touching=true;
        if(directGesture(WM_LBUTTONDOWN,x,y,timestamp)){touch={};touching=false;return;}
        touch.x=touch.lastX=x;touch.y=touch.lastY=y;touch.time=touch.lastMotion=time;touch.timestamp=timestamp;
        Control* n=at(x,y);
        bool overContent=!modal&&!shade.active&&!pages.active()&&canScroll&&scroller.has(x,y)&&!expanded&&
            drag.type!=Drag::Type::Indicator;
        bool menu=modal&&dialog==Dialog::AddTo&&menuScroll.maximum()>0;
        if((n&&n->range)||(!overContent&&!menu)||drag.type==Drag::Type::Reorder)touch.owner=Owner::Control;
        else{
            auto& surface=menu?menuScroll:scroll;
            surface.advanceTo(time);
            touch.interrupted=std::abs(surface.velocity())>55;
            surface.grab();
            if(auto row=carousel(drag.carousel))touch.interrupted|=std::abs(row->offset.velocity())>55;
        }
        if(!touch.interrupted)pointer(WM_LBUTTONDOWN,x,y);
        else{hot=pressed=0;request();}
        return;
    }
    if(!touch.id)return;
    bool end=message==WM_POINTERUP;
    if(directGesture(end?WM_LBUTTONUP:WM_MOUSEMOVE,x,y,timestamp)){
        touch.owner=Owner::Gesture;
        if(end){touch={};touching=false;mx=my=-500;hot=pressed=0;request();}
        return;
    }
    if(touch.owner==Owner::Gesture){
        if(end)cancelContact();
        return;
    }
    if(touch.owner==Owner::Pending&&std::hypot(x-touch.x,y-touch.y)>6){
        if(modal)touch.owner=Owner::Menu;
        else{
            touch.owner=Owner::Vertical;
            breakFollow();
        }
        pressed=hot=focus=0;mx=my=-500;
    }
    if(touch.owner==Owner::Control){
        pointer(end?WM_LBUTTONUP:WM_MOUSEMOVE,x,y);
    }else if(touch.owner==Owner::Pending){
        if(end){
            scroll.release(1);menuScroll.release(1);
            if(!touch.interrupted)pointer(WM_LBUTTONUP,x,y);
        }
    }else{
        auto& surface=touch.owner==Owner::Menu?menuScroll:scroll;
        auto distance=touch.lastY-y;
        double elapsed=double(timestamp-touch.timestamp)*.001;
        if(elapsed<=0||elapsed>.25)elapsed=std::max(.001,time-touch.time);
        surface.advanceTo(time);
        if(std::abs(distance)>.01f){
            surface.drag(distance,elapsed);touch.lastMotion=time;touch.time=time;
            touch.lastX=x;touch.lastY=y;touch.timestamp=timestamp;
        }
        if(end)surface.release(time-touch.lastMotion);
        request();
    }
    if(end){
        touch={};touching=false;mx=my=-500;hot=0;pressed=0;request();
    }
}
}
