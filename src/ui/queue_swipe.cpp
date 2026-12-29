// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"

namespace pm {
bool App::canSwipeQueue(Action row,bool tray)const{
    auto index=size_t(row.slot);
    if(modal||pages.visible()||shade.visible()||searchFocus||islandPull.shown()||peek.shown()||
       index>=playback.queue.size()||playback.queue[index]!=row.arg)return false;
    if(together.guest()&&(!together.status.can(lan::EditQueue)||
       (index==playback.cursor&&!together.status.can(lan::SkipSongs))))return false;
    if(tray)return upNext.open&&upNext.rows.h>0&&index!=playback.cursor;
    // The page copies its order during rebuild(), one frame after the
    // underlying queue changes. Use the authoritative slot during reflow.
    return !expanded&&dest.page==Page::Queue;
}

bool App::validQueueSwipe()const{
    auto& s=queueSwipe;
    return s.count==playback.queue.size()&&s.cursor==playback.cursor&&
        s.session==together.session&&s.revision==together.queueRevision&&canSwipeQueue(s.row,s.tray);
}

bool App::beginQueueSwipe(){
    auto row=drag.swipeRow;
    if(!canSwipeQueue(row,drag.swipeTray)||drag.swipeWidth<1)return false;
    auto& s=queueSwipe;
    if(!s.matches(row,drag.swipeTray)||!validQueueSwipe())s={};
    s.row=row;s.tray=drag.swipeTray;
    s.count=playback.queue.size();s.cursor=playback.cursor;
    s.session=together.session;s.revision=together.queueRevision;
    auto index=size_t(row.slot);
    // Use the queue menu's primary action for this occurrence, including
    // the current song and the last song of a two-entry queue.
    s.right=index==s.cursor?A::AddTo:index!=s.cursor+1?A::AddNext:
            index+1<s.count?A::Append:A::AddTo;
    s.motion.begin(s.motion.active()?s.motion.width:drag.swipeWidth);
    return true;
}

void App::finishQueueSwipe(double velocity){
    if(!validQueueSwipe()){queueSwipe={};return;}
    if(int direction=queueSwipe.motion.release(velocity))commitQueueSwipe(direction,velocity);
}

void App::commitQueueSwipe(int direction,double velocity){
    if(!validQueueSwipe()){queueSwipe={};request();return;}
    const auto s=queueSwipe;
    auto command=direction<0?A::RemoveQueue:s.right;
    if(direction<0&&!reduce&&!together.guest()&&s.motion.phase!=QueueSwipeMotion::Phase::Removing){
        queueSwipe.motion.remove(velocity);
        request();return;
    }
    // The model owns playback, radio boundaries, persistence and room
    // edits. Never find by track ID alone, a song may occur several times.
    queueSwipe={};
    if(command==A::AddTo){chosen=s.row.arg;pendingList=false;}
    auto oldSections=queueSections(false);
    action({command,s.row.arg,s.row.slot});
    if(direction>0&&command!=A::AddTo&&!reduce&&!together.guest()){
        // Carry the lateral offset onto the moving occurrence. RowMotion
        // handles its vertical journey and the surrounding rows' reflow.
        auto& rows=s.tray?trayRows:pageRows;
        int target=rows.raised;
        if(target>=0){
            if(!rows.offsets.contains(target)){
                int from=s.row.slot-(s.tray&&size_t(s.row.slot)>s.cursor);
                rows.offsets[target].x=from-target;
            }
            queueSwipe=s;
            queueSwipe.row.slot=target+(s.tray&&size_t(target)>=playback.cursor);
            queueSwipe.cursor=playback.cursor;
            queueSwipe.revision=together.queueRevision;
            queueSwipe.motion.close();
        }
    }
    // Queue edits also move the Autoplay divider. Transfer its displacement
    // to the same springs as the rows, including the skipped pinned row.
    if(command!=A::AddTo&&!reduce&&!together.guest()){
        auto sync=[&](RowMotion& rows,bool tray,float stride){
            auto before=oldSections;
            if(tray&&before.split>=0)--before.split;
            auto after=queueSections(tray);
            int from=s.row.slot-(tray&&size_t(s.row.slot)>s.cursor);
            if(before.split!=after.split)
                rows.moveDivider(before,after,from,rows.raised,stride);
        };
        if(dest.page==Page::Queue)sync(pageRows,false,songStride());
        if(upNext.open&&size_t(s.row.slot)!=s.cursor)sync(trayRows,true,62);
    }
    request();
}

void App::advanceQueueSwipe(){
    auto& s=queueSwipe;
    if(!s.motion.active())return;
    if(!validQueueSwipe()){
        if(drag.type==Drag::Type::QueueSwipe)cancelGesture();
        s={};return;
    }
    moving|=s.motion.advance(std::min(dt,.05),reduce);
    if(s.motion.phase==QueueSwipeMotion::Phase::Removing&&s.motion.offset.x<=-.985*s.motion.width)
        commitQueueSwipe(-1);
}

App::QueueReveal::QueueReveal(App& app,Rect& r,Id id,int index,bool tray,bool enabled){
    auto& s=app.queueSwipe;
    auto& m=s.motion;
    if(!enabled||app.previewScope||!m.active()||!s.matches({A::Jump,id,index},tray))return;
    float zoom=std::max(.1f,app.pose.scale);
    float dx=std::clamp(m.offset.get()/zoom,-r.w+.5f,r.w-.5f);
    float distance=std::abs(dx);
    if(distance<.4f)return;
    auto& c=app.canvas;
    auto& colours=app.theme;
    bool left=dx<0;
    float armed=m.confirmation.unit();
    float departure=m.phase==QueueSwipeMotion::Phase::Removing?
        flow::smooth((distance/r.w-.54f)/.44f):0;
    lift=flow::smooth(distance/48);
    float gap=4*lift;
    float cap=(m.threshold()+68)/zoom;
    float span=std::min(distance-gap,cap);
    float h=r.h-4*lift+4*armed;
    float w=std::lerp(span,std::min(h,span),departure);
    Rect pad{left?r.r()-w:r.x,r.cy()-h*.5f,w,h};
    auto command=left?A::RemoveQueue:s.right;
    auto glyph=left?ic::playlist_remove:command==A::AddNext?ic::queue_play_next:
               command==A::Append?ic::queue_music:ic::playlist_add;
    View captionText=left?L"Remove":command==A::AddNext?L"Play next":
               command==A::Append?L"Move to end":L"Add to playlist";
    auto ink=left?(colours.low.g<.5f?Color::rgb(0x620b10):Color::rgb(0xffffff)):colours.onAlt;
    auto strong=left?colours.red:colours.alt;
    auto soft=mix(colours.surface,strong,.17f);
    float fade=flow::smooth(distance/27)*(1-departure);
    float hover=0,press=0;
    bool focused=false;
    if(m.open()&&w>=32){
        auto& button=app.node({A::QueueSwipe,id,index},pad,left?View(L"Remove from queue"):captionText);
        button.hideTooltip=true;
        hover=button.hover.unit();press=button.press.unit();
        focused=app.keyboard&&app.focus==button.key;
    }
    float radius=std::min({w*.5f,h*.5f,18.f+6*armed+3*hover});
    auto face=pad.inset(1.6f*press);
    c.box(face,radius,mix(soft,strong,.80f+.20f*armed).alpha(fade));
    if(focused)app.focusLayer(face,radius+1,ink,2,3);
    if(w>12&&fade>.01f){
        c.clip(pad);
        float caption=flow::smooth((w-(command==A::AddTo?74.f:55.f))/21);
        float bump=app.reduce?0:std::sin(armed*3.14159265f);
        float size=(22+3*hover+3*armed+3*bump-2*press)*flow::smooth(w/37);
        auto icon=pad.center(34,32).move(0,-9*caption);
        c.rotatingIcon(glyph,icon,size,ink.alpha(fade),(left?-1:1)*18*(1-lift),true);
        if(caption>.001f){
            auto label=pad.center(w-4,18).move(0,13+4*(1-caption));
            c.text(captionText,label,w<91?11.f:12.5f,ink.alpha(caption*fade),690,Mid);
        }
        if(armed>0){
            auto mark=pad.center(20,20).move((left?-1:1)*(w*.5f-17),0);
            c.circle(mark.cx(),mark.cy(),9*armed,ink.alpha(armed*fade));
            c.icon(ic::check,mark,14*armed,strong.alpha(armed*fade),true);
        }
        c.unclip();
    }
    // Move the edge under the finger. Fit the actual row and its controls
    // into the space left over, keeping the cover and first words readable.
    owner=&app;saved=app.hitClip;
    auto exposed=r.intersect(r.move(dx,0));
    app.hitClip=saved.intersect(app.screen(exposed));
    c.mask(exposed,std::min(exposed.w*.5f,(tray?18.f:22.f)*lift));
    float minimum=std::min(r.w,151.f);
    r.x=exposed.x;
    r.w=std::max(minimum,exposed.w);
    if(left){
        // A few pixels of parallax keep the leading art connected to the
        // gesture while the far end and trailing controls travel fully.
        float slip=4*lift+2*armed;
        r.x-=slip;r.w+=slip;
    }
}
App::QueueReveal::~QueueReveal(){
    if(owner){owner->canvas.unmask();owner->hitClip=saved;}
}
}
