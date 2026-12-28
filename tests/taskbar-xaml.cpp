// SPDX-License-Identifier: GPL-3.0-only
// Exercise the actual Windhawk slot on a private, hidden XAML island.
#include "../windhawk/slot.h"
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>
#include <cstdio>
#include <cassert>

namespace {
void reportSlotError(const wchar_t* message){std::fprintf(stderr,"Taskbar: %ls\n",message);}
}

void drain(const Frame& root){
    for(int pass=0;pass<10;++pass){
        root.Measure({640,480});
        root.Arrange({0,0,640,480});
        root.UpdateLayout();
        MSG msg{};
        for(int n=0;n<64&&PeekMessage(&msg,nullptr,0,0,PM_REMOVE);++n){
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
}
void exercise(const x::Hosting::DesktopWindowXamlSource& island,bool grid,bool upright,HANDLE pipe=nullptr){
    c::Border root;
    c::Border neighbor;
    neighbor.Width(32);neighbor.Height(32);
    c::Panel panel{nullptr};
    if(grid){
        c::Grid g;
        c::ColumnDefinition col;col.Width({1,x::GridUnitType::Auto});
        g.ColumnDefinitions().Append(col);
        c::RowDefinition row;row.Height({1,x::GridUnitType::Auto});
        g.RowDefinitions().Append(row);
        panel=g;
    }else{
        c::StackPanel p;
        p.Orientation(upright?c::Orientation::Vertical:c::Orientation::Horizontal);
        panel=p;
    }
    panel.Children().Append(neighbor);
    panel.Name(L"SystemTrayFrameGrid");
    panel.HorizontalAlignment(x::HorizontalAlignment::Left);
    panel.VerticalAlignment(x::VerticalAlignment::Top);
    if(upright)panel.Width(48);else panel.Height(48);
    root.Child(panel);island.Content(root);
    drain(root);
    request(220,true); // A player can connect before the first shell measurement.
    observe(root);drain(root);
    if(!used||panel.Children().Size()!=2){
        printf("Missing layout: loaded=%d connected=%d count=%u messages=%zu\n",
            root.IsLoaded(),bool(root.XamlRoot()),panel.Children().Size(),used);
        throw E_FAIL;
    }
    assert(queue[used-1].op==Op::Layout&&queue[used-1].valid());
    auto serial=queue[used-1].serial;
    Message move(Op::Hover);move.slot=queue[used-1].slot;move.serial=serial;
    for(int x=0;x<100;++x){move.x=x;publish(desired.epoch,move);}
    assert(used==2&&queue[0].op==Op::Layout&&queue[1].op==Op::Hover&&queue[1].x==99);
    move.flags=ipc::Leave;move.x=0;publish(desired.epoch,move);
    assert(used==2&&queue[1].flags==ipc::Leave);
    if(pipe){
        auto stopTest=ipc::event(true);
        ipc::Channel channel{pipe,stopTest.h};
        assert(channel.send(queue[0]));
        ipc::Transfer ack(pipe);Message result;
        assert(ack.start(ReadFile(pipe,&result,sizeof(result),nullptr,&ack.op)));
        assert(ack.wait(stopTest.h,10000)&&result.valid()&&result.op==Op::Destroy);
    }
    double before=upright?panel.ActualHeight():panel.ActualWidth();
    assert(before>=251);
    request(160,false);drain(root);
    assert(queue[used-1].serial==serial);
    assert((upright?panel.ActualHeight():panel.ActualWidth())<before);
    request(0,true);drain(root);
    assert(panel.Children().Size()==1&&panel.Children().GetAt(0)==neighbor);
    if(grid)assert(panel.as<c::Grid>().ColumnDefinitions().Size()==1);
    request(180,true);drain(root);
    assert(panel.Children().Size()==2&&used&&queue[0].op==Op::Layout&&queue[0].serial!=serial);
    request(0,true);request(190,true);drain(root);
    assert(panel.Children().Size()==2&&used&&queue[0].op==Op::Layout);
    request(0,true);drain(root);
    assert(panel.Children().Size()==1&&panel.Children().GetAt(0)==neighbor);
    island.Content(nullptr);drain(root);
    for(auto& e:entries)if(e.hwnd)SendMessage(e.hwnd,retireMsg,0,0);
    printf("XAML %s %s reservation, resize and cleanup passed\n",grid?"Grid":"StackPanel",upright?"vertical":"horizontal");
}
int main(int argc,char**){
    try{
        ipc::Handle pipe;
        if(argc==2){
            pipe=ipc::serverPipe(ipc::pipeName()+L".island."+std::to_wstring(GetCurrentProcessId()));
            auto timeout=ipc::Handle(CreateWaitableTimerW(nullptr,TRUE,nullptr));
            LARGE_INTEGER due{};due.QuadPart=-100000000;
            assert(pipe&&timeout&&SetWaitableTimer(timeout.h,&due,0,nullptr,nullptr,FALSE));
            assert(ipc::accept(pipe.h,timeout.h));
        }
        winrt::init_apartment(winrt::apartment_type::single_threaded);
        changed=ipc::event();
        auto manager=x::Hosting::WindowsXamlManager::InitializeForCurrentThread();
        HWND parent=CreateWindowW(L"Static",L"",WS_POPUP,0,0,640,480,nullptr,nullptr,nullptr,nullptr);
        assert(parent);
        x::Hosting::DesktopWindowXamlSource island;
        auto native=island.as<IDesktopWindowXamlSourceNative>();
        winrt::check_hresult(native->AttachToWindow(parent));
        HWND child{};winrt::check_hresult(native->get_WindowHandle(&child));
        SetWindowPos(child,nullptr,0,0,640,480,SWP_NOACTIVATE|SWP_NOZORDER|SWP_SHOWWINDOW);
        exercise(island,false,false,pipe.h);
        exercise(island,false,true);
        exercise(island,true,false);
        island.Close();DestroyWindow(parent);manager.Close();
    }catch(const winrt::hresult_error& e){printf("XAML HRESULT %08lx %ls\n",long(e.code()),e.message().c_str());return 1;}
    catch(HRESULT hr){printf("XAML HRESULT %08lx\n",hr);return 1;}
}
