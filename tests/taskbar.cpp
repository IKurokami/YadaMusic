// SPDX-License-Identifier: GPL-3.0-only
// Standalone Windows integration test. No Explorer access or Windhawk installation.
#include "taskbar/client.cpp"
#include "taskbar/edge.h"
#include <cstdio>
#include <fstream>
#include <cassert>
using namespace pm::taskbar;
namespace wire=::yada::wire;

void checkPipe(){
    using namespace wire;
    auto name=pipeName()+L".test."+std::to_wstring(GetCurrentProcessId());
    auto server=serverPipe(name);
    assert(server&&!serverPipe(name));
    auto stop=event(true),dirty=event(),ack=event();
    unsigned received=0;
    std::thread service([&]{
        assert(accept(server.h,stop.h));
        Channel link{server.h,stop.h};
        link.run(dirty.h,[&](const Message& m){
            ++received;
            if(m.op==Op::Hello){
                Message reply(Op::Welcome);reply.flags=capabilities;
                return link.send(reply);
            }
            if(m.op==Op::Create)SetEvent(ack.h);
            return true;
        },[]{return false;});
    });
    auto client=clientPipe(name);
    assert(client);
    Channel link{client.h,stop.h};
    Message hello(Op::Hello);hello.flags=capabilities;
    assert(link.send(hello));
    Transfer response(client.h);Message result;
    assert(response.start(ReadFile(client.h,&result,sizeof(result),nullptr,&response.op)));
    assert(response.wait(stop.h,3000)&&result.valid()&&result.op==Op::Welcome);
    Message create(Op::Create);create.width=240;
    assert(link.send(create)&&WaitForSingleObject(ack.h,3000)==WAIT_OBJECT_0);
    ++create.revision;
    assert(!link.send(create));
    Transfer raw(client.h);
    assert(raw.start(WriteFile(client.h,&create,sizeof(create),nullptr,&raw.op))&&raw.wait(stop.h,3000));
    service.join();
    assert(received==2);
    client={};server={};
    server=serverPipe(name);
    assert(server);
    SetEvent(stop.h);
    assert(!accept(server.h,stop.h));
}

void checkHover(){
    using namespace wire;
    Message m(Op::Hover);m.slot=1;m.serial=2;m.x=20;m.y=8;
    assert(m.valid());
    m.flags=Leave;assert(!m.valid());
    m.x=m.y=0;assert(m.valid());
    m.flags=RightClick;assert(!m.valid());

    Highlight hover;
    using namespace std::chrono_literals;
    auto now=Highlight::Clock::now();
    assert(hover.select(Previous,now,true));
    hover.sample(now+45ms);
    assert(hover.moving&&hover.value[Previous]>0&&hover.value[Previous]<1);
    auto before=hover.value;
    assert(!hover.select(Previous,now+45ms,true));
    assert(hover.select(Toggle,now+45ms,true)&&hover.value==before);
    hover.sample(now+200ms);
    assert(!hover.moving&&hover.value[Toggle]==1&&hover.value[Previous]==0);
    assert(hover.select(Status,now+205ms,true));
    hover.sample(now+360ms);
    assert(!hover.moving&&hover.value==Highlight::Levels{});
    assert(hover.select(Open,now+370ms,false)&&!hover.moving&&hover.value[Open]==1);
}

void checkDeadline(){
    using namespace wire;
    auto name=pipeName()+L".deadline."+std::to_wstring(GetCurrentProcessId());
    auto server=serverPipe(name),client=clientPipe(name),stop=event(true),dirty=event();
    assert(client&&server&&accept(server.h,stop.h));
    Channel link{server.h,stop.h};
    Deadline timer;
    int calls=0;
    timer.fire=[&]{
        assert(timer.at==Deadline::Clock::time_point::max());
        if(++calls==2)return false;
        timer.after(15);return true;
    };
    timer.after(10);
    link.run(dirty.h,[](auto&){return false;},[]{return false;},&timer,true);
    assert(calls==2);
}

void checkRendering(){
    using namespace wire;
    Graphics g;
    HANDLE h{};
    require(DCompositionCreateSurfaceHandle(COMPOSITIONOBJECT_ALL_ACCESS,nullptr,&h));
    Handle owner(h);
    Message box(Op::Layout);
    box.surface=uintptr_t(h);box.width=280;box.height=48;box.dpi=96;box.flags=Visible|Dark;
    box.serial=1;box.slot=1;
    assert(box.valid());
    pm::taskbar::Surface slot;
    Song song{L"YadaMusic",L"Now Playing",{},true};
    slot.layout(g,GetCurrentProcess(),box,song);
    std::ifstream stream("assets/YadaMusic.png",std::ios::binary);
    assert(stream);
    song.cover=std::make_shared<const std::string>(std::istreambuf_iterator<char>(stream),std::istreambuf_iterator<char>());
    slot.paint(g,song);
    assert(g.cover);
    for(auto command:{Open,Previous,Toggle,Next,Status}){
        slot.hover.select(command,Highlight::Clock::now(),false);
        slot.paint(g,song);
    }
    box.width=560;box.height=96;box.dpi=192;box.flags=Visible;
    slot.layout(g,GetCurrentProcess(),box,song);
    std::swap(box.width,box.height);box.flags=Visible|Vertical|HighContrast;
    slot.layout(g,GetCurrentProcess(),box,song);
    Controls controls(280,48,false),upright(48,280,true),narrow(96,48,false);
    assert(controls.hit(5,24)==Open&&controls.hit(180,24)==Previous);
    assert(controls.hit(225,24)==Toggle&&controls.hit(270,24)==Next);
    assert(upright.hit(24,upright.first+1.5f*upright.step)==Toggle&&narrow.hit(92,24)==Toggle);
    assert(!upright.labels&&!narrow.labels&&!Controls(230,48,true).labels&&!Controls(48,180,false).labels);
    for(int w=64;w<=320;++w){
        Controls bar(float(w),48,false);
        assert(!bar.labels||bar.textRight-bar.textLeft>=71.9f);
        assert(bar.lead>=0&&bar.step>0&&bar.first+bar.count*bar.step<=w+.01f);
        assert(bar.hit(bar.first+bar.step*(bar.count/2+.5f),24)==Toggle);
        for(bool column:{false,true}){
            float width=column?48.f:float(w),height=column?float(w):48.f;
            Controls moving(width,height,column);
            Lift shown{1};
            for(unsigned i=0;i<Parts;++i){
                auto b=shown.boxes[i]=moving.placement(i,width,height,true);
                assert(b.x>=0&&b.y>=0&&b.x+b.w<=width+.01f&&b.y+b.h<=height+.01f);
                if(column&&i<=Artist)assert(!b.w);
                if(!b.w)continue;
                float x=b.x+b.w/2,y=b.y+b.h/2;
                assert(shown.hit(x,y)==moving.hit(x,y));
                Lift lifted{1,1.f};
                assert(lifted.hit(x,y)==Status);
            }
            assert(shown.boxes[Play].w>0&&shown.boxes[Play].h>0);
        }
    }
    song.title=L"A very long title should fade instead of collapsing to dots";
    box.dpi=120;box.width=211;box.height=59;box.flags=Visible|Dark;
    slot.layout(g,GetCurrentProcess(),box,song);
    assert(Controls(211/1.25f,59/1.25f,false).labels);
    for(float t:{0.f,.5f,1.f,.5f,0.f}){
        slot.lift={box.slot,t,5,-16,t==1?0.f:38.f};
        if(t<1){
            slot.lift.boxes[Title]={54,2-t*50,80,20};
            slot.lift.boxes[Play]={138,8-t*50,42,42};
        }
        slot.paint(g,song);
    }
    Edge e;
    for(unsigned dpi:{96,120,144,192,240}){
        auto verify=[&](RECT area,Anchor anchor,Edge::Side side,LONG seam){
            assert(e.place(area,anchor)&&e.side==side);
            auto r=e.bounds;
            assert(r.left>=area.left&&r.right<=area.right&&r.top>=area.top&&r.bottom<=area.bottom);
            assert((side==Edge::Top?r.top:side==Edge::Bottom?r.bottom:side==Edge::Left?r.left:r.right)==seam);
            assert(std::abs(e.dx(0))+std::abs(e.dy(0))==e.extent()&&e.dx(1)==0&&e.dy(1)==0);
            assert(e.dx(.5f)*e.nx()+e.dy(.5f)*e.ny()==e.extent()/2);
        };
        verify({0,0,1920,1032},{{1640,1036,1880,1076},dpi,false},Edge::Bottom,1032);
        verify({0,48,1920,1080},{{0,0,225,48},dpi,false},Edge::Top,48);
        verify({-1920,0,-48,1080},{{-48,830,0,1080},dpi,true},Edge::Right,-48);
        verify({48,0,1920,1080},{{0,30,48,230},dpi,true},Edge::Left,48);
        verify({0,0,800,600},{{80,540,320,600},dpi,false},Edge::Bottom,540);
    }
    assert(!e.place({0,0,80,150},{{0,110,70,150},96,false}));
    puts("Compact bars, four edge reveals, auto-hide, negative origins and DPI passed");
    box.dpi=0;assert(!box.valid());
}
void crossProcess(){
    using namespace wire;
    STARTUPINFOW startup{sizeof(startup)};
    PROCESS_INFORMATION pi{};
    wchar_t run[]=L"out\\shell\\taskbar-xaml.exe --share";
    assert(CreateProcessW(L"out\\shell\\taskbar-xaml.exe",run,nullptr,nullptr,FALSE,CREATE_NO_WINDOW,
                          nullptr,nullptr,&startup,&pi));
    Handle child(pi.hProcess),thread(pi.hThread),pipe;
    auto name=pipeName()+L".island."+std::to_wstring(pi.dwProcessId);
    for(int i=0;i<200&&!pipe;++i){
        pipe=clientPipe(name);
        if(!pipe&&WaitForSingleObject(child.h,25)!=WAIT_TIMEOUT)break;
    }
    ULONG pid{};
    assert(pipe&&GetNamedPipeServerProcessId(pipe.h,&pid)&&pid==pi.dwProcessId);
    Transfer layout(pipe.h);Message m;
    assert(layout.start(ReadFile(pipe.h,&m,sizeof(m),nullptr,&layout.op)));
    assert(layout.wait(child.h,10000)&&m.valid()&&m.op==Op::Layout);
    // This island stays hidden. Explicitly submit one frame to its real compositor.
    m.flags|=Visible;
    Graphics graphics;
    pm::taskbar::Surface target;
    target.layout(graphics,child.h,m,Song{L"Now Playing",L"YadaMusic",{},true});
    Channel link{pipe.h,child.h};
    assert(link.send(Message(Op::Destroy)));
    DWORD code{};
    assert(WaitForSingleObject(child.h,10000)==WAIT_OBJECT_0&&GetExitCodeProcess(child.h,&code)&&code==0);
    puts("Presentation to the XAML surface of a separate process passed");
}
int main(){
    if(FAILED(CoInitializeEx(nullptr,COINIT_MULTITHREADED)))return 1;
    try{
        checkPipe();puts("Pipe handshake, version rejection and cancellation passed");
        checkHover();checkDeadline();puts("Hover, interrupted transitions, reduced motion and idle wake-up passed");
        checkRendering();puts("DirectComposition, artwork, resize, orientation and hit tests passed");
        crossProcess();
    }catch(HRESULT hr){printf("HRESULT %08lx\n",hr);return 1;}
    CoUninitialize();
}
