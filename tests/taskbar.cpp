// SPDX-License-Identifier: GPL-3.0-only
// Standalone Windows integration test. No Explorer access or Windhawk installation.
#include "taskbar/client.cpp"
#include "taskbar/edge.h"
#include "taskbar/context_menu.h"
#include <cstdio>
#include <fstream>
#include <cassert>
#include <vector>
using namespace pm::taskbar;
namespace wire=::yada::wire;

// Use a separate non-input desktop. Never display the test popup on the
// user's desktop, move the cursor, or synthesize system input.
void checkContextMenu(){
    auto name=L"YadaMenuTest-"+std::to_wstring(GetCurrentProcessId());
    auto desktop=CreateDesktopW(name.c_str(),nullptr,nullptr,0,GENERIC_ALL,nullptr);
    if(!desktop){puts("Isolated popup test skipped (desktop unavailable)");return;}
    std::thread test([desktop]{
        if(!SetThreadDesktop(desktop)){puts("Isolated popup test skipped (desktop inaccessible)");return;}
        auto owner=CreateWindowW(L"STATIC",nullptr,WS_POPUP,0,0,1,1,nullptr,nullptr,nullptr,nullptr);
        assert(owner);
        static thread_local HMENU menu;
        static thread_local int step,scenario;
        menu=CreatePopupMenu();
        assert(menu&&AppendMenuW(menu,MF_STRING,1,L"Open")&&AppendMenuW(menu,MF_STRING,2,L"Exit"));
        for(scenario=0;scenario<5;++scenario){
            step=0;
            RAWINPUTDEVICE existing{HID_USAGE_PAGE_GENERIC,HID_USAGE_GENERIC_MOUSE,0,owner};
            if(scenario==4)assert(RegisterRawInputDevices(&existing,1,sizeof(existing)));
            UINT before{};
            GetRegisteredRawInputDevices(nullptr,&before,sizeof(RAWINPUTDEVICE));
            {
                ContextMenu tracking(owner,menu);
                UINT during{};
                GetRegisteredRawInputDevices(nullptr,&during,sizeof(RAWINPUTDEVICE));
                if(scenario==4)assert(during==before);
                else if(GetForegroundWindow()!=owner)assert(during==before+1);
                auto timer=SetTimer(owner,1,25,[](HWND window,UINT,UINT_PTR,DWORD){
                    RECT rect{};
                    assert(GetMenuItemRect(nullptr,menu,0,&rect));
                    POINT inside{(rect.left+rect.right)/2,(rect.top+rect.bottom)/2};
                    POINT outside{rect.left-100,rect.top-100};
                    ++step;
                    if(step==1){
                        ContextMenu::mouseEvent(RI_MOUSE_RIGHT_BUTTON_UP,outside);
                        ContextMenu::mouseEvent(RI_MOUSE_LEFT_BUTTON_DOWN,inside);
                    }else if(step==2){
                        if(scenario==0)ContextMenu::mouseEvent(RI_MOUSE_LEFT_BUTTON_DOWN,outside);
                        if(scenario==1)ContextMenu::mouseEvent(RI_MOUSE_RIGHT_BUTTON_DOWN,outside);
                        if(scenario==2)SendMessageW(window,WM_CANCELMODE,0,0);
                        if(scenario>=3)ContextMenu::cancel();
                    }else EndMenu();
                });
                assert(timer);
                auto choice=TrackPopupMenu(menu,TPM_RETURNCMD|TPM_RIGHTBUTTON,100,100,0,owner,nullptr);
                KillTimer(owner,timer);
                assert(!choice&&step==2);
            }
            UINT after{};
            GetRegisteredRawInputDevices(nullptr,&after,sizeof(RAWINPUTDEVICE));
            assert(before==after);
            if(scenario==4){
                RAWINPUTDEVICE original{};
                assert(GetRegisteredRawInputDevices(&original,&after,sizeof(original))==1);
                assert(original.hwndTarget==owner&&original.dwFlags==0);
                existing.dwFlags=RIDEV_REMOVE;existing.hwndTarget=nullptr;
                assert(RegisterRawInputDevices(&existing,1,sizeof(existing)));
            }
        }
        DestroyMenu(menu);DestroyWindow(owner);
        puts("Native popup outside clicks, cancellation, reopening and input cleanup passed");
    });
    test.join();
    CloseDesktop(desktop);
}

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

    HoverGate gate;
    Anchor anchor{{40,30,320,78},96,false,true,false,1,1};
    assert(gate.permits(anchor));
    // A pointer returning mid-collapse must leave again. Layout notifications
    // and motion over the stationary slot keep the same visit.
    gate.dismiss(anchor);
    anchor.bounds.left+=4;anchor.dpi=144;
    assert(!gate.permits(anchor));
    anchor.inside=false;
    assert(!gate.permits(anchor));
    anchor.inside=true;++anchor.visit;
    assert(gate.permits(anchor));
    gate.menu=true;
    ++anchor.visit;
    assert(!gate.permits(anchor));
    gate.dismiss(anchor);gate.menu=false;
    assert(!gate.permits(anchor));
    anchor.slot=2;++anchor.visit;
    assert(gate.permits(anchor));
    for(auto hit:{Open,Previous,Toggle,Next,Status}){
        assert(tapCommand(hit,true)==Menu);
        assert(tapCommand(hit,false)==hit);
    }
    puts("Return during collapse, context menu and fresh hover passed");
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

void checkTransport(Graphics& g){
    using namespace std::chrono_literals;
    pm::Theme palette{};
    palette.accent=pm::Color::rgb(0x29bcab);palette.onAccent=pm::Color::rgb(0x05171e);
    palette.alt=pm::Color::rgb(0xbfa0ee);palette.onAlt=pm::Color::rgb(0x051534);
    palette.panel=pm::Color::rgb(0x212324);
    Song song{L"Now Playing",L"YadaMusic"};
    auto set=[&](bool playing){
        song.playing=playing;song.transport=transportColors(palette,playing);
    };
    auto now=Highlight::Clock::now();
    TransportMotion motion;
    set(false);motion.sync(song,now,false);
    assert(song.transport[2]==0xbfa0ee&&motion.value.selected==0);
    set(true);motion.sync(song,now,true);
    motion.sample(now+60ms);
    float mid=motion.value.selected;
    assert(mid>0&&mid<1);
    set(false);motion.sync(song,now+60ms,true);
    assert(motion.value.selected==mid);
    motion.sample(now+300ms);
    assert(!motion.moving&&motion.value.selected==0);
    // Only the palette changes while the song and playback state stay fixed.
    palette.accent=pm::Color::rgb(0x4593df);
    set(false);motion.sync(song,now+300ms,true);
    assert(motion.moving);
    motion.sample(now+540ms);
    assert(!motion.moving&&motion.value.colors[0].r==palette.accent.r);
    song.reduce=true;
    for(bool vertical:{false,true})for(unsigned length:{96u,280u}){
        wire::Message box(wire::Op::Layout);
        box.slot=1;box.dpi=96;box.flags=wire::Visible|wire::Dark;
        box.width=length;box.height=48;
        if(vertical){std::swap(box.width,box.height);box.flags|=wire::Vertical;}
        Controls bar(float(box.width),float(box.height),vertical);
        auto props=D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED));
        ComPtr<ID2D1Bitmap1> frame,readback;
        auto size=D2D1::SizeU(box.width,box.height);
        require(g.dc->CreateBitmap(size,nullptr,0,&props,&frame));
        props.bitmapOptions=D2D1_BITMAP_OPTIONS_CPU_READ|D2D1_BITMAP_OPTIONS_CANNOT_DRAW;
        require(g.dc->CreateBitmap(size,nullptr,0,&props,&readback));
        for(bool play:{true,false}){
            set(play);motion.sync(song,now+600ms,true);
            assert(!motion.moving&&motion.value.selected==float(play));
            g.dc->SetTarget(frame.Get());
            g.draw(box,song,motion.value,{},{});
            g.dc->SetTarget(nullptr);
            require(readback->CopyFromBitmap(nullptr,frame.Get(),nullptr));
            D2D1_MAPPED_RECT pixels{};
            require(readback->Map(D2D1_MAP_OPTIONS_READ,&pixels));
            auto pixel=[&](float x,float y){
                return reinterpret_cast<const unsigned*>(pixels.bits+unsigned(y)*pixels.pitch)[unsigned(x)];
            };
            for(auto part:{Back,Play,Forward}){
                auto b=bar.placement(part,float(box.width),float(box.height),true);
                if(!b.w)continue;
                auto fill=pixel(b.x+b.w*.5f,b.y+3);
                assert(fill==(0xff000000u|song.transport[part==Play?2:0]));
                if(part==Play){
                    auto corner=pixel(b.x+3,b.y+3);
                    assert(play?corner==0:(corner>>24)>200);
                }
            }
            require(readback->Unmap());
        }
    }
    puts("Taskbar palette, interrupted play/pause, reduced motion and button pixels passed");
}

void checkLabels(Graphics& g){
    auto dc=g.dc.Get();
    auto size=D2D1::SizeU(340,48);
    auto props=D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED));
    ComPtr<ID2D1Bitmap1> frame,read;
    require(dc->CreateBitmap(size,nullptr,0,&props,&frame));
    props.bitmapOptions=D2D1_BITMAP_OPTIONS_CPU_READ|D2D1_BITMAP_OPTIONS_CANNOT_DRAW;
    require(dc->CreateBitmap(size,nullptr,0,&props,&read));
    Song song{L"Short",L"Artist"};
    wire::Message box(wire::Op::Layout);
    box.flags=wire::Visible|wire::Dark;box.dpi=96;box.height=48;box.width=340;
    auto pixels=[&]{
        dc->SetTarget(frame.Get());
        g.draw(box,song,{},{},{});
        dc->SetTarget(nullptr);
        require(read->CopyFromBitmap(nullptr,frame.Get(),nullptr));
        D2D1_MAPPED_RECT map{};
        require(read->Map(D2D1_MAP_OPTIONS_READ,&map));
        std::vector<unsigned char> result;
        for(unsigned i=0;i<size.height;++i){
            auto row=map.bits+i*map.pitch;
            result.insert(result.end(),row,row+size.width*4);
        }
        require(read->Unmap());
        return result;
    };
    const auto first=pixels();
    assert(first==pixels());
    song.title=L"Long title with Vietnamese accents • Thư viện nhạc • A long final section";
    assert(pixels()!=first);
    for(auto width:{200u,340u,228u}){
        box.width=width;
        auto reused=pixels();
        g.titleLabel={};g.artistLabel={};
        assert(reused==pixels());
    }
    song.title=L"Short";box.width=340;
    assert(pixels()==first);
    puts("Cached labels match fresh layouts after text, fade and width changes");
}

void checkRendering(){
    using namespace wire;
    Graphics g;
    checkTransport(g);
    checkLabels(g);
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
    assert(g.cover&&slot.target);
    auto initialTarget=slot.target.Get();
    for(auto command:{Open,Previous,Toggle,Next,Status}){
        slot.hover.select(command,Highlight::Clock::now(),false);
        slot.paint(g,song);
    }
    assert(slot.target.Get()==initialTarget);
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
                assert(tapCommand(lifted.hit(x,y),true)==Menu);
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
    checkContextMenu();
    if(FAILED(CoInitializeEx(nullptr,COINIT_MULTITHREADED)))return 1;
    try{
        checkPipe();puts("Pipe handshake, version rejection and cancellation passed");
        checkHover();checkDeadline();puts("Hover, interrupted transitions, reduced motion and idle wake-up passed");
        checkRendering();puts("DirectComposition, artwork, resize, orientation and hit tests passed");
        crossProcess();
    }catch(HRESULT hr){printf("HRESULT %08lx\n",hr);return 1;}
    CoUninitialize();
}
