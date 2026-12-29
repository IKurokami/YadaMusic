#include "canvas.h"
#include "ui/identity.h"
#include "ui/sur.h"
#include "ui/rail.h"
#include "audio/visualizer.h"
#include "choreography.h"
#include "scroll.h"
#include "ui/control_center.h"
#include "ui/dock_motion.h"
#include "ui/folder_motion.h"
#include "ui/room_motion.h"
#include "groups.h"
#include "ui/search_title.h"
#include "ui/cover_frame.h"
#include <cstdio>
#include <cstdlib>
using namespace pm;
#define VERIFY(cond) do{ if(!(cond)){printf("Failed line %d: %s\n",__LINE__,#cond);return 1;} }while(false)
int wmain(int argc,wchar_t** argv) try {
    // The brand should track the same point at different refresh rates,
    // release cleanly at the edge, and stop immediately on Reduce motion.
    for(auto hz:{30,60,144}){
        yada::Motion m;
        Rect card{40,20,400,200};
        for(int i=0;i<hz;++i)m.update(card,340,70,true,.5f,1./hz,false);
        VERIFY(std::abs(m.x.get()-.5f)<.002f&&std::abs(m.y.get()+.5f)<.002f);
        VERIFY(m.focus.unit()>.99f&&m.level.unit()>.99f);
        m.update(card,140,170,true,0,1./hz,false);
        VERIFY(m.x.get()<.5f&&m.y.get()>-.5f&&m.level.get()>0);
        for(int i=0;i<hz*2;++i)m.update(card,440,220,true,0,1./hz,false);
        VERIFY(!m.x.active()&&!m.y.active()&&!m.focus.active()&&!m.level.active());
        VERIFY(m.x.get()==0&&m.y.get()==0&&m.focus.get()==0&&m.level.get()==0);
        m.update(card,330,50,true,.1f,.03,false);
        VERIFY(!m.update(card,330,50,true,.1f,.01,true));
        VERIFY(!m.x.get()&&!m.y.get()&&!m.focus.get()&&!m.level.get());
        VERIFY(!m.update({},0,0,true,0,.016,false));
    }
    for(float width:{620.f,1000.f,1440.f})for(float height:{565.f,900.f}){
        Rect window{0,0,width,height},board=window.inset(32);
        for(Rect trigger:{Rect{20,height-66,46,46},Rect{width-210,84,180,38},Rect{24,28,38,36}}){
            auto same=[](Rect a,Rect b){
                return std::abs(a.x-b.x)<.001f&&std::abs(a.y-b.y)<.001f&&
                       std::abs(a.w-b.w)<.001f&&std::abs(a.h-b.h)<.001f;
            };
            roomMotion::Background bg;
            auto initial=bg.at(trigger,window);
            VERIFY(same(initial.clip,trigger)&&initial.radius==std::min(trigger.w,trigger.h)*.5f);
            VERIFY(initial.dest.w>=trigger.w&&initial.dest.h>=trigger.h&&initial.dest.w<window.w);
            bg.to(true);
            auto previous=initial;
            for(int i=1;i<=36;++i){
                bg.advance(.01,false);
                const auto [clip,wall,radius]=bg.at(trigger,window);
                VERIFY(clip.w>previous.clip.w&&clip.h>previous.clip.h&&radius<previous.radius);
                VERIFY(wall.w>previous.dest.w&&wall.h>previous.dest.h);
                VERIFY(std::abs(wall.w/window.w-wall.h/window.h)<.00001f);
                VERIFY(wall.x<=clip.x+.01f&&wall.y<=clip.y+.01f);
                VERIFY(wall.r()>=clip.r()-.01f&&wall.b()>=clip.b()-.01f);
                if(i<28){
                    // The clip is already expanding as it flies from the launcher.
                    VERIFY(std::abs(clip.cx()-window.cx())<std::abs(previous.clip.cx()-window.cx()));
                    VERIFY(std::abs(clip.cy()-window.cy())<std::abs(previous.clip.cy()-window.cy()));
                    VERIFY(bg.pose.zoom>0&&bg.pose.zoom<bg.pose.travel&&bg.pose.travel<1);
                }else VERIFY(std::abs(clip.cx()-window.cx())<.001f&&std::abs(clip.cy()-window.cy())<.001f);
                VERIFY(bg.covered()==(i==36));
                previous={clip,wall,radius};
            }
            VERIFY(same(previous.clip,window)&&same(previous.dest,window)&&previous.radius==0);
            bg.to(false);
            for(int i=1;i<=40;++i){
                bg.advance(.01,false);
                // All four edges return to the launcher together.
                const auto [clip,wall,radius]=bg.at(trigger,window);
                VERIFY(same(clip,mix(trigger,window,bg.pose.zoom)));
                VERIFY(wall.w<previous.dest.w&&wall.h<previous.dest.h);
                VERIFY(wall.x<=clip.x+.01f&&wall.y<=clip.y+.01f);
                VERIFY(wall.r()>=clip.r()-.01f&&wall.b()>=clip.b()-.01f);
                VERIFY(bg.visible()==(i<40));
                previous={clip,wall,radius};
            }
            VERIFY(same(bg.at(trigger,window).clip,trigger));

            auto last=roomMotion::at(trigger,board,40,0);
            for(int i=0;i<=200;++i){
                float u=i/200.f;
                auto frame=roomMotion::at(trigger,board,40,u);
                const auto& card=frame.sheet;
                const auto& art=frame.contentRect;
                if(!i){
                    VERIFY(card.x==trigger.x&&card.y==trigger.y&&card.w==trigger.w&&card.h==trigger.h);
                    VERIFY(frame.radius==std::min(trigger.w,trigger.h)*.5f);
                    VERIFY(frame.icon==1&&frame.glass==0);
                    VERIFY(frame.iconAngle==0&&frame.sheetAngle==-18);
                }else{
                    VERIFY(card.w>last.sheet.w&&card.h>last.sheet.h);
                    VERIFY(frame.icon<=last.icon&&frame.content>=last.content);
                    VERIFY(frame.glass>=last.glass&&frame.glass>=frame.content-.0001f&&frame.glass<=1);
                    VERIFY(frame.iconAngle>=last.iconAngle&&frame.iconAngle<=360);
                    VERIFY(frame.sheetAngle>=last.sheetAngle&&frame.sheetAngle<=0&&std::abs(frame.sheetAngle)<=18);
                }
                // The centre, size, crop and corner radius share a single zoom.
                VERIFY(std::abs(card.cx()-std::lerp(trigger.cx(),board.cx(),u))<.001f);
                VERIFY(std::abs(card.cy()-std::lerp(trigger.cy(),board.cy(),u))<.001f);
                VERIFY(std::abs(card.w-std::lerp(trigger.w,board.w,u))<.001f);
                VERIFY(std::abs(card.h-std::lerp(trigger.h,board.h,u))<.001f);
                VERIFY(frame.radius<=std::min(card.w,card.h)*.5f&&frame.radius>=last.radius);
                VERIFY(std::abs(art.cx()-card.cx())<.001f&&std::abs(art.cy()-card.cy())<.001f);
                VERIFY(art.w>=card.w-.001f&&art.h>=card.h-.001f);
                VERIFY(std::abs(art.w/board.w-art.h/board.h)<.00001f);
                VERIFY(std::abs(frame.icon+frame.content-1)<.00001f);
                VERIFY(frame.placeholder>=last.placeholder&&frame.placeholder<=1);
                VERIFY(frame.icon==0||frame.placeholder==0);
                if(i==100)VERIFY(frame.icon>0&&frame.content>0&&frame.glass==1&&frame.iconAngle>120&&frame.iconAngle<360&&frame.sheetAngle<0);
                if(i==200){
                    VERIFY(frame.radius==40&&frame.content==1&&frame.icon==0);
                    VERIFY(frame.iconAngle==360&&frame.sheetAngle==0&&frame.placeholder==1);
                    VERIFY(art.w==board.w&&art.h==board.h);
                }
                last=frame;
                for(float scale:{.9f,1.f,1.45f}){
                    Rect first{width-205*scale,20*scale,45.5f*scale,40*scale};
                    float edge=first.r();
                    for(int j=0;j<3;j++){
                        auto r=roomMotion::windowButton(j,width,first,u);
                        VERIFY(r.x>edge&&r.r()<=width&&r.h>=36.f);
                        if(!i)VERIFY(r.x==width-138+40*j&&r.y==14&&r.w==38&&r.h==38);
                        if(i==200)VERIFY(std::abs(r.x-first.x-(j+1)*47.5f*scale)<.002f);
                        edge=r.r();
                    }
                }
            }
        }
    }
    for(auto hz:{30.,60.,90.,120.,144.,200.}){
        Spring spring;
        for(double target:{1.,0.}){
            spring.to(target);
            double previousStep=1;
            int frames=0;
            while(spring.active()){
                auto last=spring.x;
                roomMotion::advance(spring,1/hz,false);
                double step=std::abs(spring.x-last);
                // Both directions start immediately and only decelerate.
                VERIFY(step>0&&step<=previousStep&&step*hz<=2/roomMotion::duration+1e-6);
                VERIFY((spring.x-last)*(target-last)>0&&spring.x>=0&&spring.x<=1);
                previousStep=step;
                VERIFY(++frames<hz);
            }
            VERIFY(std::abs(frames/hz-.4)<1/hz);
            VERIFY(spring.x==target&&spring.v==0);
        }
        // A late frame and repeated interruptions must never skip to an endpoint.
        for(double target:{1.,0.,1.,0.}){
            spring.to(target);
            double start=spring.x;
            roomMotion::advance(spring,0,false);
            VERIFY(spring.x==start);
            roomMotion::advance(spring,.167,false);
            VERIFY(std::abs(spring.x-start)<.17&&spring.active());
            VERIFY((spring.x-start)*(target-start)>0);
        }
        spring.to(1);roomMotion::advance(spring,1/hz,true);
        VERIFY(spring.unit()==1&&!spring.active());
        spring.to(0);roomMotion::advance(spring,1/hz,true);
        VERIFY(spring.unit()==0&&!spring.active());
    }
    static_assert(roomMotion::Background::bounce<0);
    for(auto hz:{30.,60.,90.,120.,144.,200.}){
        roomMotion::Background bg;
        Spring card;
        for(bool open:{true,false}){
            bg.to(open);
            card.to(open);
            int frames=0;
            while(bg.active()){
                auto last=bg.pose;
                bg.advance(1/hz,false);
                roomMotion::advance(card,1/hz,false);
                if(open){
                    VERIFY(bg.pose.travel>=last.travel&&bg.pose.travel<=1);
                    VERIFY(bg.pose.zoom>last.zoom&&bg.pose.zoom<=1);
                }else{
                    VERIFY(bg.pose.zoom==bg.pose.travel&&bg.pose.zoom<last.zoom);
                    // The wallpaper collapses more gradually than the card.
                    if(frames==0)VERIFY(bg.pose.zoom>card.unit());
                }
                VERIFY(++frames<hz);
            }
            VERIFY(std::abs(frames/hz-(open?.36:.40))<1/hz);
            if(open)VERIFY(bg.covered()&&card.active());
            else VERIFY(!bg.visible()&&!card.active());
            while(card.active())roomMotion::advance(card,1/hz,false);
        }
    }
    {
        roomMotion::Background bg;
        bg.to(true);
        bg.advance(.167,false);
        VERIFY(bg.pose.zoom>0&&bg.pose.zoom<bg.pose.travel&&bg.pose.travel<.25f);
        auto start=bg.pose;
        bg.to(false);
        bg.advance(0,false);
        VERIFY(bg.pose.travel==start.travel&&bg.pose.zoom==start.zoom);
        bg.advance(.12,false);
        const auto back=bg.pose;
        VERIFY(back.travel>0&&back.travel<start.travel);
        VERIFY(std::abs(back.travel*start.zoom-back.zoom*start.travel)<.00001f);
        bg.to(true);
        bg.advance(0,false);
        VERIFY(bg.pose.travel==back.travel&&bg.pose.zoom==back.zoom);
        bg.advance(1./60.,false);
        VERIFY(bg.pose.travel>back.travel&&bg.pose.zoom>back.zoom);
        bg.advance(0,true);
        VERIFY(bg.covered()&&!bg.active());
        bg.to(false);
        bg.advance(.20,false);
        VERIFY(bg.pose.zoom>.35f&&bg.pose.zoom<.5f);
        bg.advance(.199,false);
        VERIFY(bg.active()&&bg.visible());
        bg.advance(.001,false);
        VERIFY(!bg.active()&&!bg.visible());
        bg.to(true);bg.advance(0,true);
        bg.to(false);bg.advance(0,true);
        VERIFY(!bg.visible()&&!bg.active());
    }
    {
        ScrollMotion motion;
        motion.bounds(600,300,false);
        auto restTop=scrollThumb(motion,300,300,28,16);
        VERIFY(restTop.offset==0&&std::abs(restTop.size-100.f)<.01f&&restTop.over==0);
        motion.wheel(-120,false);
        motion.advance(1/60.);
        auto overTop=scrollThumb(motion,300,300,28,16);
        VERIFY(overTop.offset==0&&overTop.over>0&&overTop.size<restTop.size&&overTop.size>=16.f);
        for(int i=0;i<120&&motion.active();++i)motion.advance(1/60.);
        auto backTop=scrollThumb(motion,300,300,28,16);
        VERIFY(backTop.offset==0&&std::abs(backTop.size-restTop.size)<.01f);

        motion.jump(600);
        auto restBot=scrollThumb(motion,300,300,28,16);
        VERIFY(std::abs(restBot.offset+restBot.size-300.f)<.01f&&std::abs(restBot.size-100.f)<.01f);
        motion.wheel(120,false);
        motion.advance(1/60.);
        auto overBot=scrollThumb(motion,300,300,28,16);
        VERIFY(overBot.over>0&&overBot.size<restBot.size&&overBot.size>=16.f);
        VERIFY(std::abs(overBot.offset+overBot.size-300.f)<.01f);
        for(int i=0;i<120&&motion.active();++i)motion.advance(1/60.);
        auto backBot=scrollThumb(motion,300,300,28,16);
        VERIFY(std::abs(backBot.offset+backBot.size-300.f)<.01f&&std::abs(backBot.size-restBot.size)<.01f);
    }
    for(int count=1;count<17;++count)for(int i=0;i<count;++i){
        auto ends=groups::ends(i,count,24,6);
        VERIFY(ends.leading==(i?6:24)&&ends.trailing==(i+1==count?24:6));
        auto floating=groups::ends(i,count,24,6,1);
        VERIFY(floating.leading==24&&floating.trailing==24);
    }
    {
        // Middle row scrolled to the viewport top/bottom rounds its exposed edge.
        groups::Ends mid{6,6};
        auto topVis=groups::clipEnds(mid,100,165,100,500,22);
        VERIFY(std::abs(topVis.leading-22.f)<.01f&&std::abs(topVis.trailing-6.f)<.01f);
        auto innerVis=groups::clipEnds(mid,200,265,100,500,22);
        VERIFY(std::abs(innerVis.leading-6.f)<.01f&&std::abs(innerVis.trailing-6.f)<.01f);
        auto botVis=groups::clipEnds(mid,435,500,100,500,22);
        VERIFY(std::abs(botVis.leading-6.f)<.01f&&std::abs(botVis.trailing-22.f)<.01f);
        // Selected item in connected group rounds all 4 corners to full pill.
        std::array<groups::State,3> sel{};
        sel[1].checked=1.f;
        std::array<groups::Cell,3> cells{};
        groups::distribute(360,44,false,sel,cells);
        VERIFY(std::abs(cells[1].leading-22.f)<.01f&&std::abs(cells[1].trailing-22.f)<.01f);
        VERIFY(cells[0].trailing<=groups::inner+1&&cells[2].leading<=groups::inner+1);
    }
    for(int rows=1;rows<=7;++rows)for(int cols=1;cols<=7;++cols){
        groups::Stack mixed{rows};
        for(int i=0;i<rows;++i){
            auto ends=mixed.next(22,6);
            VERIFY(ends.leading==(i==0?22:6)&&ends.trailing==(i+1==rows?22:6));
            for(int j=0;j<cols;++j){
                auto [top,bottom]=groups::grid(i,j,rows,cols,22,6);
                VERIFY(top.leading==(i==0&&j==0?22:6));
                VERIFY(top.trailing==(i==0&&j+1==cols?22:6));
                VERIFY(bottom.leading==(i+1==rows&&j==0?22:6));
                VERIFY(bottom.trailing==(i+1==rows&&j+1==cols?22:6));
            }
        }
        VERIFY(mixed.count==1&&mixed.index==0);
    }
    {
        // Ragged 5-item, 3-column grid: (0,2) exposes bottom-right; (1,1) exposes bottom-right.
        auto r0c0=groups::gridCell(0,0,5,3,24,6);
        auto r0c1=groups::gridCell(0,1,5,3,24,6);
        auto r0c2=groups::gridCell(0,2,5,3,24,6);
        auto r1c0=groups::gridCell(1,0,5,3,24,6);
        auto r1c1=groups::gridCell(1,1,5,3,24,6);
        VERIFY(r0c0.top.leading==24&&r0c0.top.trailing==6&&r0c0.bottom.leading==6&&r0c0.bottom.trailing==6);
        VERIFY(r0c1.top.leading==6&&r0c1.top.trailing==6&&r0c1.bottom.leading==6&&r0c1.bottom.trailing==6);
        VERIFY(r0c2.top.leading==6&&r0c2.top.trailing==24&&r0c2.bottom.leading==6&&r0c2.bottom.trailing==24);
        VERIFY(r1c0.top.leading==6&&r1c0.top.trailing==6&&r1c0.bottom.leading==24&&r1c0.bottom.trailing==6);
        VERIFY(r1c1.top.leading==6&&r1c1.top.trailing==6&&r1c1.bottom.leading==6&&r1c1.bottom.trailing==24);
        // Single-column fallback rounds all 4 corners.
        auto single=groups::gridCell(0,0,3,1,24,6);
        VERIFY(single.top.leading==24&&single.top.trailing==24&&single.bottom.leading==24&&single.bottom.trailing==24);
        // Scrolled 2D grid promotes only outer left/right corners of visible top/bottom rows.
        groups::Corners midCell{{6,6},{6,6}};
        auto topLeft=groups::clipCorners(midCell,100,180,100,500,24,true,false);
        auto topMid=groups::clipCorners(midCell,100,180,100,500,24,false,false);
        auto topRight=groups::clipCorners(midCell,100,180,100,500,24,false,true);
        auto botLeft=groups::clipCorners(midCell,420,500,100,500,24,true,false);
        VERIFY(topLeft.top.leading==24&&topLeft.top.trailing==6);
        VERIFY(topMid.top.leading==6&&topMid.top.trailing==6);
        VERIFY(topRight.top.leading==6&&topRight.top.trailing==24);
        VERIFY(botLeft.bottom.leading==24&&botLeft.bottom.trailing==6);
        // Press-hold morphing interpolates unselected seams to rounded pill and back.
        auto chipOff=groups::morphEnds({5,5},120,35,0);
        auto chipMid=groups::morphEnds({5,5},120,35,.5f);
        auto chipOn=groups::morphEnds({5,5},120,35,1);
        VERIFY(chipOff.leading==5&&chipOff.trailing==5);
        VERIFY(chipMid.leading>5&&chipMid.leading<17.5f);
        VERIFY(std::abs(chipOn.leading-17.5f)<.01f&&std::abs(chipOn.trailing-17.5f)<.01f);
        auto rowOn=groups::morphEnds({6,6},400,65,1);
        VERIFY(std::abs(rowOn.leading-32.5f)<.01f&&std::abs(rowOn.trailing-32.5f)<.01f);
        auto tileOn=groups::morphCorners({{24,7},{7,7}},220,240,1);
        VERIFY(std::abs(tileOn.top.leading-28.f)<.01f&&std::abs(tileOn.bottom.trailing-28.f)<.01f);
    }
    {
        // AudioScope FFT separates bass energy (100 Hz) from treble energy (4 kHz).
        AudioScope vis;
        vis.active.store(true);
        std::array<float,1024*2> pcm{};
        constexpr double tau=6.28318530717958647692;
        for(size_t i=0;i<1024;++i){
            float s=float(.6*std::sin(tau*100.0*double(i)/48000.0));
            pcm[2*i]=pcm[2*i+1]=s;
        }
        vis.push(pcm.data(),1024);
        VERIFY(vis.bass.load()>.25f&&vis.bass.load()>vis.high.load()*2.f&&vis.energy.load()>.2f);
        for(size_t i=0;i<1024;++i){
            float s=float(.6*std::sin(tau*4000.0*double(i)/48000.0));
            pcm[2*i]=pcm[2*i+1]=s;
        }
        vis.push(pcm.data(),1024);
        VERIFY(vis.high.load()>.25f&&vis.high.load()>vis.bass.load()*2.f);
        vis.clear();
        VERIFY(vis.bass.load()==0.f&&vis.mid.load()==0.f&&vis.high.load()==0.f&&vis.energy.load()==0.f);
    }
    for(float width:{620.f,960.f,1440.f,2048.f})for(float height:{565.f,768.f,1080.f}){
        for(int count:{0,1,2,3,4,7,15,24,12456,50000}){
            Rect window{0,0,width,height};
            folder::Grid grid(window,count);
            VERIFY(grid.frame.x>0&&grid.frame.y>0&&grid.rows.b()<height);
            VERIFY(grid.frame.w>=width*.9f&&grid.frame.h>=height*.9f);
            if(count>=15&&width>=960)VERIFY(grid.columns>4);
            if(count)VERIFY(grid.tile(count-1,grid.overflow).b()+35<=grid.rows.b()+.01f);
            for(float offset:{0.f,grid.overflow*.5f,grid.overflow}){
                auto [first,end]=grid.visible(count,offset,window);
                VERIFY(first>=0&&first<=end&&end<=count);
                VERIFY(end-first<=(int(std::ceil(height/grid.stride))+1)*grid.columns);
                if(first>0)VERIFY(grid.tile(first-1,offset).y+grid.stride<=window.y+.5f);
                if(end<count)VERIFY(grid.tile(end,offset).y>=window.b()-.5f);
                if(count&&offset==grid.overflow)VERIFY(end==count);
            }
            Rect art{25,326,172,172};
            folder::Pocket idle(art,0),hover(art,1);
            VERIFY(hover.front.y>idle.front.y&&std::abs(hover.front.b()-idle.front.b())<.001f);
            VERIFY(hover.front.w>idle.front.w*1.12f);
            for(int step=1;step<=32;++step){
                folder::Pocket current(art,step/32.f),previous(art,(step-1)/32.f);
                VERIFY(current.front.w>previous.front.w);
                VERIFY(std::abs(current.front.cx()-art.cx())<.001f);
                VERIFY(std::abs(current.front.w*(1-2*current.taper)-idle.front.w)<.001f);
                VERIFY(std::abs(current.front.b()-idle.front.b())<.001f);
                VERIFY(current.front.x>=art.x-8&&current.front.r()<=art.r()+8);
            }
            for(int index:{0,1,2,std::max(0,count-1)}){
                if(index>=count)continue;
                auto start=idle.coverAt(index,count),held=hover.coverAt(index,count);
                VERIFY(held.y<start.y&&held.w>0);
                auto sleeve=hover.sleeve(index,count);
                if(count==1||(index%3==0&&count>=3)){
                    VERIFY(sleeve.degrees==0&&std::abs(held.cx()-art.cx())<.001f);
                }else{
                    VERIFY(std::abs(held.cx()-art.cx())>std::abs(start.cx()-art.cx()));
                    VERIFY(sleeve.degrees*(held.cx()-art.cx())>0);
                }
                for(int step=0;step<=32;++step){
                    auto pose=folder::Pocket(art,step/32.f).sleeve(index,count);
                    float a=std::abs(pose.degrees)*.017453293f;
                    float half=pose.face.w*.5f*(std::cos(a)+std::sin(a));
                    VERIFY(pose.face.cx()-half>=art.x-8&&pose.face.cx()+half<=art.r()+8);
                    VERIFY(pose.face.cy()-half>=art.y&&pose.face.cy()+half<=art.b());
                }
                auto end=grid.tile(index,index==count-1?grid.overflow:0.f);
                VERIFY(end.x>=0&&end.r()<width&&end.y>=grid.rows.y-.1f&&end.b()<=grid.rows.b()+.1f);
                float scroll=index==count-1?grid.overflow:0.f;
                auto first=folder::project(grid,start,index,count,scroll,0).image;
                auto last=folder::project(grid,start,index,count,scroll,1).image;
                float lastProgress=0;
                for(int frame=0;frame<=120;++frame){
                    auto flight=folder::project(grid,start,index,count,scroll,frame/120.f);
                    auto pose=flight.image;
                    VERIFY(flight.opening>=lastProgress&&pose.w>0&&pose.h>0);
                    VERIFY(std::isfinite(pose.x)&&std::isfinite(pose.y)&&pose.has(pose.cx(),pose.cy()));
                    VERIFY(pose.cx()>0&&pose.cx()<width&&pose.cy()>0&&pose.cy()<height);
                    lastProgress=flight.opening;
                }
                VERIFY(first.x==start.x&&first.y==start.y&&first.w==start.w);
                VERIFY(last.x==end.x&&last.y==end.y&&last.w==end.w);
            }
            if(grid.columns>=3&&count>=grid.columns){
                int middle=(grid.columns-1)/2;
                auto rim=folder::project(grid,art,0,count,0,.52f);
                auto inner=folder::project(grid,art,middle,count,0,.52f);
                VERIFY(rim.depth>inner.depth&&rim.image.w>inner.image.w);
                VERIFY(rim.image.cy()<inner.image.cy()||count<=grid.columns);
            }
        }
    }
    // Opening from a bottom player must not squeeze its wide page into
    // the narrower Settings pane, even on a partial Back / reopen.
    for(auto hz:{30,60,120,165})for(float width:{760.f,1400.f,1920.f}){
        const Rect gear=controls::settings(controls::destination(width,880));
        const Rect parent{90,76,width-106,688};
        const Rect page=width<1030?parent:Rect{90,76,width-534,788};
        const Rect back{page.x+26,page.y+18,40,40};
        Spring launch;
        for(int i=0;i<2*hz;i++){
            if(i==0||i==hz/6||i==hz/3||i==hz){
                const auto before=controls::SettingsFlight(gear,page,launch.unit());
                launch.to(1-launch.goal);
                const auto after=controls::SettingsFlight(gear,page,launch.unit());
                VERIFY(before.frame.x==after.frame.x&&before.frame.w==after.frame.w);
            }
            launch.step(1./hz,dock::settle,false,.00025);
            const float t=launch.unit();
            const controls::SettingsFlight flight(gear,page,t);
            VERIFY(std::abs(flight.content.w/flight.content.h-page.w/page.h)<.0001f);
            VERIFY(flight.content.w+.001f>=flight.frame.w&&flight.content.h+.001f>=flight.frame.h);
            auto hit=flight.hit(back,page);
            VERIFY(std::abs(hit.cx()-flight.content.x-46*flight.scale)<.001f);
            auto clip=controls::parentClip(parent,page,dock::Path(t).vertical);
            VERIFY(clip.x==parent.x&&clip.h==parent.h&&clip.w<=parent.w&&clip.w>=page.w);
            if(t==1)VERIFY(flight.frame.w==page.w&&hit.x==back.x&&clip.w==page.w);
            if(!t)VERIFY(flight.frame.x==gear.x&&flight.frame.h==gear.h&&clip.w==parent.w);
        }
        VERIFY(!launch.active()&&!launch.x);
    }
    for(float width:{620.f,785.f,1440.f})for(float height:{565.f,900.f})
    for(float button:{44.f,54.f,64.f}){
        Rect from{TitleBar{width}.right()-button,16,button,44};
        auto to=controls::destination(width,height);
        VERIFY(CoverFrame::volumeReveal(CoverFrame::landed)==0);
        VERIFY(CoverFrame::volumeReveal(1)==1);
        for(int j=1;j<=1000;++j){
            auto delta=CoverFrame::volumeReveal(j*.001f)-CoverFrame::volumeReveal((j-1)*.001f);
            VERIFY(delta>=0&&delta<.018f);
        }
        auto r=controls::surface(from,to,0);
        VERIFY(r.x==from.x&&r.y==from.y&&r.w==from.w&&r.h==from.h);
        for(int i=1;i<=100;i++){
            float t=i/100.f;
            auto next=controls::surface(from,to,t);
            VERIFY(next.x<=r.x&&next.r()>=r.r()-.001f&&next.y>=r.y&&next.h>=r.h);
            VERIFY(next.y<=from.b()+7&&next.x<=from.cx()&&next.r()>=from.cx());
            if(next.y<from.b())VERIFY(next.x>=from.x-9);
            VERIFY(std::abs(next.b()-std::lerp(from.b(),to.b(),t))<.001f);
            r=next;
        }
        VERIFY(r.x==to.x&&r.y==to.y&&r.w==to.w&&r.h==to.h);
        auto stretch=controls::surface(from,to,1.4f);
        VERIFY(stretch.y==to.y&&stretch.b()>to.b()&&stretch.b()<height);
    }
    for(float aspect:{1.f,4.f/3,16.f/9,21.f/9}){
        for(float h=620;h<=1800;h+=13){
            Rect room{0,0,h*aspect,h};
            auto photo=CoverFrame::fit(room,aspect);
            VERIFY(std::abs(photo.w/photo.h-aspect)<.0001f);
            VERIFY(photo.x>=CoverFrame::pad-.001f&&photo.r()<=room.r()-CoverFrame::shoulder+.001f);
            VERIFY(photo.y-CoverFrame::pad<=CoverFrame::lipLimit(photo));
            VERIFY(std::abs(photo.cy()-room.cy())<.001f);
        }
    }
    for(float width=620;width<=1600;width+=1){
        TitleBar mac{width,true};
        VERIFY(mac.light(2).r()==mac.light(0).x&&mac.light(0).r()==mac.light(1).x);
        VERIFY(mac.light(1).r()<mac.minimum()&&mac.light(2).cy()==mac.home().cy());
        for(float height:{480.f,540.f,768.f,1080.f})for(bool playing:{false,true}){
            Rect pane{142,0,width-142,height};
            auto safe=TitleBar::content(pane,height,playing);
            VERIFY(safe.y>mac.home().b()&&safe.w==pane.w&&safe.h>0);
            VERIFY(safe.b()<(playing?height-TitleBar::dockOffset-TitleBar::dockHeight:height));
            VERIFY(TitleBar::content(safe,height,playing).h==safe.h);
        }
        auto query=mac.home(), expanded=mac.expanded(false), edit=mac.expanded(true);
        VERIFY(query.x>=mac.minimum()&&query.w>=230&&query.r()<=mac.right()-(mac.addLabel()?226:124));
        VERIFY(expanded.x>=mac.minimum()&&expanded.r()<=mac.right()-112&&expanded.w>=query.w);
        VERIFY(edit.x>=mac.minimum()&&edit.r()<=mac.right()&&edit.w>=expanded.w);
        rail::Track sidebar(width,680,true);
        rail::MusicBar bar(width);
        const float titleEnd=bar.centre-.5f*bar.width;
        const float toolsStart=bar.centre+.5f*bar.width;
        VERIFY(bar.left>=sidebar.w&&bar.left>133&&bar.width>=230);
        VERIFY(titleEnd-bar.left>=114&&mac.right()-toolsStart>=114);
        if(sidebar.w<150){
            rail::Track compact(width,480,true);
            VERIFY(compact.row(rail::count)<=480-55);
        }
        VERIFY(sidebar.w==rail::width(width,true)&&sidebar.pitch>0);
        VERIFY(width>=820?sidebar.w>=170:sidebar.w==76);
        TitleBar toolbar{width};
        auto rest=toolbar.home(),notice=toolbar.expanded(false),focus=toolbar.expanded(true);
        VERIFY(rest.w>=230&&notice.w>=rest.w&&focus.w>=notice.w);
        VERIFY(focus.x>=TitleBar::left&&focus.r()<=toolbar.right());
        VERIFY(rest.x>=TitleBar::left&&rest.r()<=toolbar.right());
        for(float split:{0.f,.5f,1.f}){
            if(split>0&&width<1030)continue;
            toolbar.paneLeft=rail::width(width)+14;
            toolbar.paneRight=std::min(width-20-(std::clamp(width*.298f,328.f,440.f)+4)*split,toolbar.right());
            for(auto box:{toolbar.home(),toolbar.expanded(false),toolbar.expanded(true)}){
                VERIFY(box.x>=toolbar.paneLeft-.01f&&box.r()<=toolbar.paneRight+.01f);
                VERIFY(box.b()<TitleBar::materialTop&&box.w>=230);
            }
        }
    }
    {
        auto day=sur::palette(false,{},false),night=sur::palette(true,{},false);
        VERIFY(day.ink.g<.2f&&day.surface.g>.9f&&night.ink.g>.9f&&night.surface.g<.2f);
        VERIFY(day.accent.b>day.accent.r&&night.accent.b>night.accent.r);
        auto tinted=sur::palette(false,night,true);
        VERIFY(tinted.bg.g!=day.bg.g&&tinted.accent.b==day.accent.b&&tinted.surface.g==day.surface.g);
        Cache<int> weighted{3,12};
        weighted.add(1,7,5);weighted.add(2,4,6);
        VERIFY(*weighted.find(1)==7);
        weighted.add(3,22,4);
        VERIFY(!weighted.find(2)&&*weighted.find(1)==7);
        weighted.add(1,10,9);
        VERIFY(!weighted.find(3)&&*weighted.find(1)==10);
        weighted.clear();weighted.add(4,11,12);
        VERIFY(!weighted.find(1)&&*weighted.find(4)==11);

        Cache<int> covers{10,22};
        covers.add(1,1,2);
        for(size_t i=10;i<15;++i)covers.add(i,int(i),4);
        VERIFY(covers.find(10));
        covers.keepRecent(4,[](size_t key){return key>=10;});
        VERIFY(!covers.find(11)&&covers.find(10)&&covers.find(14));
        // Eviction must refund the four units before admitting another thumbnail.
        covers.add(2,2,4);
        VERIFY(covers.find(1)&&covers.find(2)&&covers.find(12)&&covers.find(13));
    }
    for(auto token:{fast,spatial,slow,fastEffect,effect,slowEffect,Token{160,1.4}}) {
        Spring exact;exact.to(1);exact.step(.1,token,false,0);
        for(double hz:{60.,90.,120.,144.,165.,240.}){
            Spring m;m.to(1);
            for(int i=0;i<int(hz*.1);++i)m.step(1/hz,token,false,0);
            m.step(.1-int(hz*.1)/hz,token,false,0);
            VERIFY(std::abs(m.x-exact.x)<1e-10&&std::abs(m.v-exact.v)<1e-10);
            double v=m.v;m.to(-2);VERIFY(v==m.v);
            m.step(0,token,true);VERIFY(m.x==-2&&!m.active());
        }
    }
    auto cookie=shape::Morph(shape::star(9,.8f,.5f),shape::star(8,.8f,.15f));
    using Form=shape::Form;
    shape::Path round;
    shape::fromCircle(Form::SoftSquare).sample(0,round);
    for(auto& curve:round)for(int j=0;j<=16;++j)
        VERIFY(std::abs((curve.split(j/16.f).first.q-shape::P{.5f,.5f}).len()-.5f)<.001f);
    for(auto morph:{&shape::playLeft(),&shape::playRight(),static_cast<const shape::Morph*>(&cookie),
        &shape::fromPill(Form::SoftSquare),&shape::fromPill(Form::Cookie),&shape::fromPill(Form::Fan),
        &shape::fromCircle(Form::SoftSquare),&shape::fromCircle(Form::Cookie),&shape::fromCircle(Form::Fan),
        &shape::fromCircle(Form::Sunny),&shape::fromCircle(Form::Diamond),&shape::fromCircle(Form::Clover),
        &shape::fromPill(Form::Sunny),&shape::fromPill(Form::Diamond),&shape::fromPill(Form::Clover)}){
        shape::Path path;
        for(int n=0;n<=100;n++){
            morph->sample(n*.01f,path);VERIFY(!path.empty());
            for(size_t i=0;i<path.size();i++){
                auto& c=path[i];VERIFY((c.q-path[(i+1)%path.size()].p).len()<.0001f);
                VERIFY(std::isfinite(c.length())&&c.length()<2);
            }
        }
    }
    auto t=Theme::make(0x4165bc,false);
    VERIFY(t.ink.r<t.surface.r);
    check(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED));
    auto hwnd=CreateWindowW(L"STATIC",L"Renderer test",WS_POPUP,0,0,800,330,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    VERIFY(hwnd);
    {
        Canvas c;c.init(hwnd);c.resize(800,330,96);c.begin(t.bg);
        auto shortTitle=SearchTitle::fit(c,L"marzuz",262,125,38);
        VERIFY(shortTitle.size==38&&!shortTitle.wrap&&shortTitle.second==View::npos);
        auto compact=SearchTitle::fit(c,L"Và Thế Giới Đã Mất Đi Một Người Cô Đơn",279,54,30);
        VERIFY(compact.wrap&&compact.height<=54&&compact.size>=17);
        for(View title:{L"春の空に浮かんだ小さな雲と街のあかり",L"مرحبًا أيها الصباح",L"Chờ ngày nắng lên 🌅"}){
            auto measured=SearchTitle::fit(c,title,185,54,32);
            VERIFY(measured.height>0&&measured.height<=54);
        }
        Str longTitle(185,L'W');
        auto overflow=SearchTitle::fit(c,longTitle,190,54,32);
        VERIFY(overflow.height<=54&&overflow.second>0&&overflow.second<longTitle.size());
        c.beginPage({20,10,200,70},t.tint);c.form({30,10,66,66},t.accent,Form::Cookie,.6f,42);
        c.endPage();c.turnPage();VERIFY(c.hasPrevious());
        auto preview=c.previewPage();VERIFY(preview&&preview->GetPixelSize().width==200);
        c.drawPreview({20,10,150,52},preview.Get());
        Pixels sample{30,30,std::vector<uint32_t>(900,0xff0000ffu)};
        c.upload(1,sample,384);
        VERIFY(c.imageSize(1)==384&&c.image(1,{30,22,28,28})&&c.image(1,{70,10,10,10}));
        c.clearImages();VERIFY(c.imageSize(1)==0);
        c.beginPage({20,10,200,70},t.surface);c.endPage();
        c.drawPage({20,10,200,70},true);c.drawPage({150,10,200,70});
        c.glass({14,6,460,98},t.surface.alpha(.5f),{28});
        c.text(L"YadaMusic  ·  Đêm mùa hè",{30,12,728,58},34,t.ink,750);
        c.text(L"Your mix   •   06 tracks",{30,70,430,28},17,t.sub);
        for(int i=0;i<6;i++){
            Rect b{30+125.f*i,115,100,80};c.box(b,20+i*4.f,t.accent);
            c.play(b.center(58,58),i*.2f,t.onAccent);b.y+=105;
            c.form(b.center(70,70),t.alt,Form(i),i?1.f:0.f,-21);c.icon(i%2?ic::favorite:ic::music_note,b,30,t.onAlt,i>2);
        }
        c.wave({460,70,300,28},.7f,4,11,t.accent,t.muted);
        if(argc>1)c.capture(argv[1]);
        check(c.end());
    }
    DestroyWindow(hwnd);CoUninitialize();
    puts("Motion, geometry, HCT and Direct2D rendering passed.");
} catch(const std::exception& ex){puts(ex.what());return 1;}
