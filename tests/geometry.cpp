#include "canvas.h"
#include "choreography.h"
#include "ui/control_center.h"
#include "ui/room_motion.h"
#include "groups.h"
#include "ui/search_title.h"
#include "ui/cover_frame.h"
#include <cstdio>
#include <cstdlib>
using namespace pm;
#define VERIFY(cond) do{ if(!(cond)){printf("Failed line %d: %s\n",__LINE__,#cond);return 1;} }while(false)
int wmain(int argc,wchar_t** argv) try {
    for(float width:{620.f,1000.f,1440.f})for(float height:{565.f,900.f}){
        Rect window{0,0,width,height},board=window.inset(32);
        for(Rect trigger:{Rect{20,height-66,46,46},Rect{width-210,84,180,38},Rect{24,28,38,36}}){
            // Opening and dismissal share a clip over stationary content.
            // Room controls must be visible before the sheet finishes.
            for(int i=0;i<=200;++i){
                float u=i/200.f;
                auto frame=roomMotion::at(trigger,board,window,u);
                if(!i)VERIFY(frame.sheet.x==trigger.x&&frame.sheet.y==trigger.y&&frame.icon==1);
                if(i==200)VERIFY(frame.sheet.w==board.w&&frame.caption==1&&frame.background==1);
                if(frame.content>0)VERIFY(frame.icon==0);
                if(i==80)VERIFY(frame.content==1&&frame.background<1);
                if(i==130)VERIFY(frame.wallpaper.y==0&&frame.wallpaper.h==window.h&&frame.background<1);
                if(frame.background==1){
                    VERIFY(frame.wallpaper.w==window.w&&frame.wallpaper.h==window.h);
                }
                VERIFY(std::abs(frame.sheet.x-std::lerp(trigger.x,board.x,u))<.002f);
                for(float scale:{.9f,1.f,1.45f}){
                    Rect first{width-205*scale,20*scale,45.5f*scale,40*scale};
                    float edge=first.r();
                    if(i==165){
                        VERIFY(frame.wallpaper.x<=first.x&&frame.wallpaper.r()>=first.r());
                        VERIFY(frame.content==1&&frame.caption>0&&frame.caption<1);
                        VERIFY(frame.sheet.w<board.w);
                    }
                    for(int j=0;j<3;j++){
                        auto r=roomMotion::windowButton(j,width,first,frame.caption);
                        VERIFY(r.x>edge&&r.r()<=width&&r.h>=36.f);
                        if(!i)VERIFY(r.x==width-139+44*j&&r.y==13);
                        if(i==200)VERIFY(std::abs(r.x-first.x-(j+1)*47.5f*scale)<.002f);
                        edge=r.r();
                    }
                }
            }
        }
    }
    for(auto hz:{60.,90.,120.,144.,200.}){
        Spring spring;
        for(double target:{1.,0.,1.,0.}){
            spring.to(target);
            for(int i=0;spring.active();i++){
                auto last=spring.unit();
                roomMotion::advance(spring,i==7?.167:1/hz,false);
                VERIFY(std::abs(spring.unit()-last)<.102f);
                VERIFY((spring.unit()-last)*(target-last)>=0);
                VERIFY(i<hz);
            }
            VERIFY(spring.unit()==target);
        }
        spring.to(1);roomMotion::advance(spring,1/hz,true);
        VERIFY(spring.unit()==1&&!spring.active());
    }
    for(int count=1;count<17;++count)for(int i=0;i<count;++i){
        auto ends=groups::ends(i,count,24,6);
        VERIFY(ends.leading==(i?6:24)&&ends.trailing==(i+1==count?24:6));
        auto floating=groups::ends(i,count,24,6,1);
        VERIFY(floating.leading==24&&floating.trailing==24);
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
    for(float width:{620.f,785.f,1440.f})for(float height:{565.f,900.f})
    for(float button:{44.f,54.f,64.f}){
        Rect from{TitleBar{width}.right()-button,16,button,44};
        auto to=controls::destination(width,height);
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
        TitleBar toolbar{width};
        auto rest=toolbar.home(),notice=toolbar.expanded(false),focus=toolbar.expanded(true);
        VERIFY(rest.w>=230&&notice.w>=rest.w&&focus.w>=notice.w);
        VERIFY(focus.x>=TitleBar::left&&focus.r()<=toolbar.right());
        VERIFY(notice.r()<=width-262&&rest.x>=76);
        if(width<935)VERIFY(notice.w>=rest.w+50&&focus.w>=rest.w+100);
    }
    {
        Cache<int> weighted{3,12};
        weighted.add(1,7,5);weighted.add(2,4,6);
        VERIFY(*weighted.find(1)==7);
        weighted.add(3,22,4);
        VERIFY(!weighted.find(2)&&*weighted.find(1)==7);
        weighted.add(1,10,9);
        VERIFY(!weighted.find(3)&&*weighted.find(1)==10);
        weighted.clear();weighted.add(4,11,12);
        VERIFY(!weighted.find(1)&&*weighted.find(4)==11);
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
        c.text(L"Pixel Music  ·  Đêm mùa hè",{30,12,728,58},34,t.ink,750);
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
