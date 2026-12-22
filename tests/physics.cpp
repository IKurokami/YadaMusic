#include "scroll.h"
#include "groups.h"
#include "overview.h"
#include "ui/flow.h"
#include "ui/gesture.h"
#include "ui/rail.h"
#include "ui/lift.h"
#include "ui/popover.h"
#include "ui/row_motion.h"
#include <cstdio>
#include <cstdlib>
#include <random>
#include <vector>
using namespace pm;
#define VERIFY(cond) do{if(!(cond)){std::printf("Failure at line %d: %s\n",__LINE__,#cond);std::exit(1);}}while(false)

void run(ScrollMotion& s,int hz,double seconds){
    auto frames=int(seconds*hz);
    for(int i=0;i<frames;i++){
        s.advance(1./hz);
        VERIFY(std::isfinite(s.get())&&std::isfinite(s.velocity()));
        VERIFY(s.get()>-119&&s.get()<s.maximum()+119);
    }
    s.advance(seconds-frames/double(hz));
}
void testHz(int hz){
    ScrollMotion a;a.bounds(1400,520,false);
    a.jump(200);
    a.wheel(96,false);VERIFY(a.velocity()==0);
    run(a,hz,.045);
    VERIFY(a.get()>206&&a.get()<246&&a.velocity()>100);
    double v=a.velocity();a.wheel(96,false);
    VERIFY(a.velocity()==v);
    run(a,hz,2);VERIFY(!a.active()&&std::abs(a.get()-392)<.001);
    a.wheel(96,false);run(a,hz,.065);
    auto before=a.get();v=a.velocity();a.wheel(-96,false);
    VERIFY(v==a.velocity()&&before==a.get());
    run(a,hz,.1);VERIFY(a.velocity()<0&&a.get()<before);
    run(a,hz,2);VERIFY(!a.active());
    for(int sign:{1,-1}){
        double edge=sign==1?1400:0;
        a.jump(edge);
        a.wheel(sign*96,false);run(a,hz,.061);
        VERIFY((a.get()-edge)*sign>3);
        auto outside=a.get();
        a.grab();VERIFY(outside==a.get());
        a.drag(sign*50,.016);auto first=a.get();
        a.drag(sign*50,.016);auto second=a.get();
        VERIFY((first-outside)*sign>(second-first)*sign);
        VERIFY((second-edge)*sign<108);
        a.release(.35);run(a,hz,1);
        VERIFY(!a.active()&&a.get()==edge);
        a.wheel(sign*36,true);run(a,hz,.035);
        VERIFY((a.get()-edge)*sign>0);
        run(a,hz,1.5);VERIFY(!a.active()&&a.get()==edge);
        a.jump(edge-40*sign);
        a.grab();a.drag(38*sign,.016);a.release();
        run(a,hz,.035);VERIFY((a.get()-edge)*sign>0);
        run(a,hz,2);VERIFY(!a.active()&&a.get()==edge);
    }
    a.jump(700);
    for(int i=0;i<80;i++){a.wheel(1.25,true);run(a,hz,.006);}
    run(a,hz,1.2);VERIFY(!a.active()&&std::abs(a.get()-800)<.01);
    a.wheel(300,false);run(a,hz,.04);a.grab(true);a.thumb(50);a.release();
    VERIFY(!a.active()&&a.get()==50&&a.velocity()==0);
    a.bounds(1400,520,true);a.wheel(-250,false);VERIFY(!a.active()&&a.get()==0);
    a.grab();a.drag(3000,.02);a.release();VERIFY(a.get()==1400&&!a.active());
    a.bounds(100,520,false);VERIFY(a.get()==100);
    a.reset();a.bounds(0,600,false);a.wheel(300,false);VERIFY(!a.active());
    printf("Gesture trace and boundary tests passed at %d Hz\n",hz);
}
std::vector<double> trace(int hz){
    ScrollMotion m;m.bounds(1100,540,false);
    std::vector<double> result;
    auto sample=[&](double dt){run(m,hz,dt);result.push_back(m.get());result.push_back(m.velocity());};
    m.jump(817);m.wheel(300,false);sample(.04);m.wheel(200,false);
    sample(.06);sample(.08);sample(.11);m.wheel(-130,false);sample(.033);sample(.13);
    m.grab();m.drag(-450,.1);m.release();sample(.13);sample(.052);sample(.16);sample(.24);
    return result;
}
void viewportMotion(){
    using namespace pm::flow;
    constexpr Rect view{42,93,570,570};
    auto approx=[](float a,float b){return std::abs(a-b)<.001f;};
    for(auto axis:{Axis::X,Axis::Y}){
        bool x=axis==Axis::X;
        auto card=[&](float position){return Rect{x?position+view.x:view.cx()-80,x?view.cy()-80:position+view.y,160,160};};
        auto centre=item(card(205),view,axis);
        VERIFY(centre.scale==1&&centre.dx==0&&centre.dy==0&&centre.artX==0&&centre.artY==0);
        float previous=0;
        for(int i=0;i<=1600;++i){
            float hidden=160-i*.1f;
            auto a=card(-hidden),b=card(410+hidden);
            auto leading=item(a,view,axis),trailing=item(b,view,axis);
            auto aa=leading.map(a),bb=trailing.map(b);
            VERIFY(approx(leading.scale,trailing.scale)&&leading.scale>=.63f&&leading.scale<=1);
            VERIFY(leading.scale>=previous-.00001f&&(!previous||leading.scale-previous<.001f));
            previous=leading.scale;
            VERIFY((x?aa.x-view.x:aa.y-view.y)<=.001f&&(x?bb.r()-view.r():bb.b()-view.b())>=-.001f);
            VERIFY(approx(x?leading.artX:leading.artY,x?-trailing.artX:-trailing.artY));
            auto stack=Pose{8,-161,1}.then(leading).then(item(a,view,Axis::None,.74f,2));
            auto raw=stack.inverse(stack.map(a));
            VERIFY(approx(raw.x,a.x)&&approx(raw.y,a.y)&&approx(raw.w,a.w)&&approx(raw.h,a.h));
        }
        VERIFY(previous==1&&item(card(-140),view,axis).scale<.7f);
    }
    for(int i=0;i<=1000;++i){
        float u=i*.001f;
        VERIFY(reveal(u,0)>=reveal(u,1)&&reveal(u,1)>=reveal(u,4));
        auto first=item({50,130,184,104},view,Axis::None,u,0);
        auto last=item({50,189,184,104},view,Axis::None,u,6);
        VERIFY(first.scale>=last.scale&&last.scale>=.7799f);
    }
    VERIFY(reveal(0,0)==0&&reveal(1,20)==1);
    puts("Viewport motion, no dead strips, nested hit testing and staggered reveals passed.");
}
void inputSurfaces(){
    using namespace gesture;
    VERIFY(direction(3,4,false,true)==Axis::Pending);
    VERIFY(direction(7,0,true,false)==Axis::Pending);
    VERIFY(direction(7,7,false,false)==Axis::Pending);
    VERIFY(direction(7,7,false,true)==Axis::Vertical);
    VERIFY(direction(16,4,true,false)==Axis::Horizontal);
    VERIFY(direction(-8,-19,true,false)==Axis::Vertical);
    VERIFY(!commit(15,2400,380)&&!commit(64,0,620)&&commit(58,1500,1200));
    VERIFY(commit(160,0,1900)&&!commit(174,-1600,965));
    WheelTabs tabs;
    VERIFY(tabs.step(1,.7,true,true)==0&&tabs.step(1.06,.52,true,true)==1);
    for(int i=1;i<=8;++i)VERIFY(tabs.step(1.06+.04*i,.7,true,true)==0);
    VERIFY(tabs.step(1.7,-1.5,true,true)==-1);
    VERIFY(tabs.step(2,1.5,true,false)==0&&tabs.step(2.01,-1.2,true,true)==0);
    VERIFY(tabs.step(2.5,1,false,true)==1&&tabs.step(2.55,-1,false,true)==-1);
    ScrollMotion list;list.bounds(2000,560,false);list.jump(700);
    list.grab();list.drag(100,.026);list.release();list.advance(.02);
    VERIFY(list.velocity()>620);auto p=list.get();
    list.grab();VERIFY(list.velocity()==0&&list.get()==p);
    list.drag(-7,.018);list.release();list.advance(.09);
    VERIFY(list.get()<p);
    unsigned cases=0;
    for(auto frame:{Rect{0,0,620,565},Rect{0,0,760,980},Rect{0,0,1330,848},Rect{0,0,1920,1080}}){
        for(int i=0;i<=32;i++)for(int j=0;j<=32;j++){
            Rect anchor{(frame.w-44)*i/32,(frame.h-42)*j/32,44,42};
            for(auto size:{Rect{0,0,320,211},Rect{0,0,352,533},Rect{0,0,422,406},Rect{0,0,246,442}}){
                auto result=popover::place(frame,anchor,size.w,size.h,size.w==246);
                if(size.w==352){
                    auto fit=popover::menuWidth(frame,anchor,size.w,size.h);
                    VERIFY(fit<=size.w&&fit>=248);
                    VERIFY(popover::place(frame,anchor,fit,size.h).side!=popover::Side::Center);
                }
                auto r=result.box;
                VERIFY(r.x>=12&&r.y>=12&&r.r()<=frame.r()-12&&r.b()<=frame.b()-12);
                VERIFY(r.w==size.w&&r.h==size.h);
                if(result.side!=popover::Side::Center){
                    VERIFY(r.intersect(anchor).w<=0||r.intersect(anchor).h<=0);
                    VERIFY(std::hypot(result.tipX-result.x,result.tipY-result.y)<48);
                }
                ++cases;
            }
        }
    }
    printf("Axis lock, interrupted flings and %u anchored popup placements passed.\n",cases);
}
void liftPaths(){
    // The last visible preview frames must coincide with the real control,
    // including its parallax crop and text, however far it travelled.
    Rect card{122,610,698,63},thumb{131,619.5f,44,44},caption{190,618.5f,285,24};
    auto target=lift::layout({0,0,1248,760},card,thumb,3,false);
    auto image=thumb.inset(-3).move(1.5f,-2);
    for(int i=0;i<=1000;++i){
        float t=lift::detached*(i/1000.f);
        lift::Motion motion(card,t);
        VERIFY(motion.reflow==0);
        for(auto box:{card,thumb,image,caption}){
            auto moved=motion.move(box,target.hero);
            VERIFY(moved.x==box.x&&moved.y==box.y+motion.dy&&moved.w==box.w&&moved.h==box.h);
        }
        VERIFY(motion.compact()>=0&&motion.compact()<=1);
        VERIFY(motion.compact()==1||motion.artwork==1);
        if(t<=lift::atRest)VERIFY(motion.dy==0);
        if(t<=lift::docked)VERIFY(motion.artwork==0&&motion.compact()==1&&motion.dy==0);
    }
    constexpr float delta=.0001f;
    auto joined=lift::Motion(card,lift::detached);
    auto after=lift::Motion(card,lift::detached+delta);
    VERIFY(joined.alpha==1&&joined.compact()==0);
    VERIFY(after.reflow/delta<.004f);
    for(int hz:{30,60,90,120,144,240}){
        Spring open;
        for(double goal:{1.,0.}){
            open.to(goal);
            int overlap=0;
            for(int i=0;i<hz&&open.active();++i){
                double before=open.x;
                lift::advance(open,1./hz,false);
                VERIFY(open.x>=0&&open.x<=1&&std::abs(open.x-before)<7./hz);
                VERIFY(goal?open.x>before:open.x<before);
                lift::Motion motion(card,open.unit()),prior(card,float(before));
                VERIFY(goal?motion.reflow>=prior.reflow:motion.reflow<=prior.reflow);
                VERIFY(goal?motion.compact()<=prior.compact():motion.compact()>=prior.compact());
                if(motion.artwork>0&&motion.compact()>0)++overlap;
                auto line=motion.move({24,10,90,24},{230,370,310,42});
                auto pose=lift::linePose(line,42,std::lerp(.45f,1.f,motion.reflow));
                auto mapped=pose.map({0,0,310,42});
                VERIFY(mapped.x==line.x&&std::abs(mapped.cy()-line.cy())<.0001f);
            }
            if(!goal)VERIFY(overlap>=hz/10);
            VERIFY(!open.active()&&open.x==goal);
        }
        // Releasing partway through the lift preserves the current pose
        // and velocity. Even a stalled frame cannot skip to the endpoint.
        open.to(1);
        lift::advance(open,.2,false);
        VERIFY(open.x>0&&open.x<.11);
        auto x=open.x,v=open.v;
        open.to(0);
        VERIFY(open.x==x&&open.v==v);
        for(int i=0;i<hz;++i)lift::advance(open,1./hz,false);
        VERIFY(!open.active()&&open.x==0);
        open.to(1);VERIFY(!lift::advance(open,1./hz,true)&&open.x==1);
    }
    unsigned tested=0;
    for(auto view:{Rect{0,0,620,565},Rect{0,0,760,980},Rect{0,0,1248,760},Rect{0,0,1920,1080}}){
        for(int i=0;i<=16;++i)for(int j=0;j<=16;++j){
            for(auto source:{Rect{0,0,156,211},Rect{0,0,349,59},Rect{0,0,view.w-122,63},Rect{0,0,view.w*.61f,220}}){
                source.x=(view.w-source.w)*i/16;source.y=(view.h-source.h)*j/16;
                auto art=source.h<100?Rect{source.x+9,source.cy()-22,44,44}:source.center(140,140);
                for(bool video:{false,true})for(int n=1;n<=3;n++){
                    auto m=lift::layout(view,source,art,n,video);
                    auto h=m.hero;
                    VERIFY(h.w>=source.w&&h.h>source.h&&h.x>=17&&h.y>=17&&h.r()<=view.r()-17);
                    VERIFY(m.menu.b()<=view.b()-17&&m.menu.y>h.b()&&m.menu.h>=(m.landscape?50:n*44));
                    VERIFY(m.menu.x>=h.x&&m.menu.r()<=h.r()+.01f);
                    VERIFY(m.art.x>=h.x&&m.art.r()<=h.r()&&m.art.y>=h.y&&m.art.b()<=h.b());
                    VERIFY(m.text.w>120&&m.text.h>52&&m.text.r()<=h.r()&&m.text.b()<=h.b());
                    auto overlap=m.art.intersect(m.text);
                    VERIFY(overlap.w<=0||overlap.h<=0);
                    auto start=lift::Motion(source,0).move(source,h),end=lift::Motion(source,1).move(source,h);
                    VERIFY(start.x==source.x&&start.y==source.y&&start.w==source.w&&start.h==source.h);
                    VERIFY(end.x==h.x&&end.y==h.y&&end.w==h.w&&end.h==h.h);
                    for(int k=0;k<=12;++k){
                        lift::Motion motion(source,k/12.f);
                        auto plate=motion.move(source,h);
                        auto glass=lift::envelope(m,plate,motion.reflow);
                        VERIFY(glass.x>=0&&glass.y>=0&&glass.r()<=view.r()+.01f&&glass.b()<=view.b()+.01f);
                        VERIFY(glass.x==plate.x&&glass.w==plate.w&&glass.y==plate.y&&glass.b()>=plate.b());
                    }
                    ++tested;
                }
            }
        }
    }
    printf("Lift, layout change and return geometry guaranteed for %u combinations.\n",tested);
}
void railMotion(){
    unsigned samples=0;
    for(float w:{620.f,739.f,740.f,1330.f})for(float h:{565.f,647.f,760.f,1440.f}){
        rail::Track track(w,h);
        VERIFY(track.hit(-1,90)==-1&&track.hit(track.w,91)==-1);
        VERIFY(track.hit(1,rail::top-.01f)==-1&&track.hit(3,track.row(rail::count))==-1);
        VERIFY(track.within(track.w+15)&&!track.within(track.w+77)&&!track.within(-46));
        for(int start=0;start<rail::count;start++)for(float fraction:{.02f,.25f,.51f,.97f}){
            float down=track.row(start)+track.pitch*fraction;
            VERIFY(track.hit(track.w*.5f,down)==start);
            VERIFY(track.position(start,down,down)==start);
            for(int slot=0;slot<rail::count;slot++){
                VERIFY(std::abs(track.position(start,track.center(start),track.center(slot))-slot)<.00001f);
                auto y=track.row(slot)+track.pitch*.5f;
                VERIFY(rail::nearest(track.position(start,down,y))==slot);
                auto pose=rail::frame(float(slot),slot,h);
                VERIFY(pose.shift==0&&pose.scale==1);
            }
            for(int hz:{60,90,120,144,240}){
                float previous=-1,lastShift=-2*h;
                for(int j=0;j<=2*hz;j++){
                    float y=std::lerp(-100.f,h+100,j/(2.f*hz));
                    float pos=track.position(start,down,y);
                    float shift=rail::frame(pos,0,h).shift;
                    VERIFY(pos>=previous&&shift>=lastShift-.001f&&pos>=-.125f&&pos<=rail::count-1+.125f);
                    int closest=rail::nearest(pos);
                    auto pose=rail::frame(pos,closest,h);
                    VERIFY(pose.scale>=.97f&&pose.scale<=1&&std::abs(pose.shift)<.52f*h);
                    auto next=rail::frame(pos,closest+1,h);
                    VERIFY(std::abs(pose.shift-next.shift-h-6)<.002f);
                    previous=pos;lastShift=shift;samples++;
                }
                // Release and settle on the closest stop without crossing
                // into another page, including on low-refresh displays.
                Spring release(start+.497);release.to(start);
                for(int j=0;j<hz;j++){
                    release.step(1./hz,{510,.97},false,.0001);
                    VERIFY(rail::nearest(release.get())==start);
                }
                VERIFY(!release.active());
            }
        }
    }
    printf("Sidebar continuous travel, endpoints and release verified at %u samples.\n",samples);
}
int main(){
    for(int hz:{30,60,120}){
        RowMotion rows;rows.end=7;
        rows.edit(4,1,false);
        VERIFY(rows.raised==1&&rows.offset(1)==3&&rows.offset(2)==-1&&rows.offset(4)==-1);
        VERIFY(rows.advance(1./hz,false));
        auto offset=rows.offset(1);
        VERIFY(0<offset&&offset<3&&rows.offset(2)>-1&&rows.offset(2)<0);
        rows.edit(1,3,false);
        VERIFY(std::abs(3+rows.offset(3)-(1+offset))<.00001f);
        for(int i=0;i<2*hz;++i)rows.advance(1./hz,false);
        VERIFY(rows.offsets.empty()&&rows.raised<0);
        rows.edit(2,-1,false);
        VERIFY(rows.offset(1)==0&&rows.offset(2)==1&&rows.offset(4)==1);
        VERIFY(!rows.advance(1./hz,true)&&rows.offsets.empty());
        rows.edit(-1,3,false);
        VERIFY(rows.offset(3)==0&&rows.offset(4)==-1);
        VERIFY(!rows.advance(1./hz,true));
        rows.edit(5,0,true);
        VERIFY(rows.offsets.empty()&&rows.raised<0);
        rows.first=10;rows.end=14;
        const uint64_t oldOrder[]={8,2,8,4},newOrder[]={2,8,4,8},removed[]={8,4,8};
        rows.reflow(oldOrder,newOrder);
        VERIFY(rows.offset(10)==1&&rows.offset(11)==-1&&rows.offset(12)==1&&rows.offset(13)==-1);
        rows.reflow(newOrder,removed);
        VERIFY(rows.offset(10)==0&&rows.offset(11)==2&&rows.offset(12)==0);
        VERIFY(!rows.advance(1./hz,true));
    }
    railMotion();
    inputSurfaces();
    liftPaths();
    viewportMotion();
    for(float lag:{-.7f,0.f,.7f}){
        auto prev=overview::pose(-2,lag,1);
        for(int i=-1999;i<=2000;++i){
            auto p=overview::pose(i*.001f,lag,1);
            VERIFY(p.x>prev.x&&p.x-prev.x<.0014f);
            VERIFY(std::abs(p.scale-prev.scale)<.00022f&&std::abs(p.y-prev.y)<.025f);
            VERIFY(p.zoom>=0&&std::abs(p.drift)<=1);
            prev=p;
        }
    }
    for(uint32_t origin:{1000u,0xffffffd0u}){
        overview::Swipe swipe;
        for(unsigned i=0;i<=12;i++)swipe.push(origin+i*10,800.f-i*14);
        VERIFY(std::abs(swipe.speed(origin+120,632.f)+1400)<1);
        VERIFY(swipe.speed(origin+200,632.f)==0);
        swipe.push(origin+212,632);swipe.push(origin+212,629);
        VERIFY(swipe.speed(origin+222,637)>0);
    }
    for(float h:{565.f,848.f,1440.f}){
        VERIFY(overview::dismiss(56,0,h,0));
        VERIFY(overview::dismiss(56,0,h,16));
        VERIFY(overview::dismiss(72,1800,h,40));
        VERIFY(overview::dismiss(h*.25f,0,h,450));
        VERIFY(!overview::dismiss(14,2400,h,4));
        VERIFY(!overview::dismiss(18,2200,h,8));
        VERIFY(!overview::dismiss(64,0,h,140));
        VERIFY(!overview::dismiss(84,-1200,h,100));
        float prior=0;
        for(int y=0;y<=int(h);++y){
            const float progress=overview::pull(float(y),h);
            VERIFY(progress>=prior&&progress<=1&&progress-prior<=1/(h*.34f)+1.e-6f);
            prior=progress;
        }
        VERIFY(overview::pull(-8,h)==0&&overview::pull(h*.34f,h)>.8f);
    }
    auto settled=overview::pose(0,0,1);
    VERIFY(settled.scale==1&&settled.x==0&&settled.zoom==0&&settled.y==0);
    VERIFY(overview::remainingFocus(3,1,6)==2&&overview::remainingFocus(5,5,6)==4);
    VERIFY(overview::remainingFocus(1,1,4)==1&&overview::remainingFocus(0,1,2)==0);
    auto ref=trace(240);
    for(int hz:{60,75,90,120,144,165,200,240}){
        testHz(hz);auto values=trace(hz);
        for(size_t i=0;i<ref.size();i++){
            if(std::abs(ref[i]-values[i])>.04)printf("Trace mismatch at %zu, %d Hz: %.6f vs %.6f\n",i,hz,ref[i],values[i]);
            VERIFY(std::abs(ref[i]-values[i])<=.04);
        }
    }
    std::mt19937 random(139);
    for(int trial=0;trial<12000;++trial){
        const size_t n=2+random()%11;
        std::array<groups::State,16> states{};
        std::array<groups::Cell,16> layout{};
        float size=float(n*(42+random()%80));
        for(size_t j=0;j<n;j++){
            auto sample=[&](){return (int(random()%1200)-100)*.001f;};
            states[j]={sample(),sample(),sample(),.6f+(random()%130)*.01f,36.f};
        }
        groups::distribute(size,42,trial%2,{states.data(),n},layout);
        VERIFY(layout[0].start==0);
        for(size_t i=0;i<n;i++){
            auto b=layout[i];VERIFY(b.size>35.99f);
            float full=std::min(42.f,b.size)*.5f;
            VERIFY(std::min(b.leading,b.trailing)>=2&&std::max(b.leading,b.trailing)<=21.01f);
            if(i>0&&states[i].checked<=0)VERIFY(b.leading<=groups::inner+1);
            if(i+1<n&&states[i].checked<=0)VERIFY(b.trailing<=groups::inner+1);
            if(states[i].checked>=1.f)VERIFY(std::abs(b.leading-full)<.01f&&std::abs(b.trailing-full)<.01f);
            if(i)VERIFY(b.start-(layout[i-1].start+layout[i-1].size)>=1.24f);
        }
        VERIFY(std::abs(layout[n-1].start+layout[n-1].size-size)<.001f);
    }
    puts("12,000 connected-group geometries passed.");
}
