// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "../src/taskbar/protocol.h"

#include <commctrl.h>
#include <dcomp.h>
#include <windows.ui.composition.interop.h>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.Devices.Input.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <algorithm>
#include <cmath>
#include <mutex>
#include <thread>
#include <memory>

namespace {
namespace ipc=::yada::wire;
namespace ui=winrt::Windows::UI;
namespace x=ui::Xaml;
namespace c=x::Controls;
namespace media=x::Media;
using Peer=x::Automation::Peers::FrameworkElementAutomationPeer;
namespace comp=ui::Composition;
namespace foundation=winrt::Windows::Foundation;
using Preview=x::Hosting::ElementCompositionPreview;
using ipc::Message;
using ipc::Op;
using ipc::U;
using Frame=x::FrameworkElement;

// One message-only HWND per root. All XAML references stay on its owning thread.
constexpr UINT syncMsg=WM_APP+1, retireMsg=WM_APP+2;
struct Entry {
    HWND hwnd{};
    void* identity{};
    DWORD thread{};
};
std::array<Entry,ipc::maxSlots> entries{};
std::mutex gate;
std::atomic_bool stopping{};
std::atomic<U> sequence{};
ipc::Handle stop,changed;

struct Request { U epoch{},extent{}; };
Request desired;
std::array<Message,64> queue;
size_t used{};

void request(U extent,bool reset){
    std::lock_guard lock(gate);
    if(reset){++desired.epoch;used=0;}
    desired.extent=extent;
    for(auto& e:entries)if(e.hwnd)PostMessageW(e.hwnd,syncMsg,0,0);
}
void publish(U epoch,const Message& m){
    if(!m.valid())return;
    std::lock_guard lock(gate);
    if(!desired.extent||desired.epoch!=epoch||stopping)return;
    // A burst of moves must never displace a layout, leave or tap.
    if(m.op==Op::Tap){
        if(used>=queue.size()-2*ipc::maxSlots)return;
    }else{
        for(size_t i=0;i<used;++i)if(queue[i].op!=Op::Tap&&queue[i].slot==m.slot&&
           (queue[i].op==Op::Hover)==(m.op==Op::Hover)){
            std::move(queue.begin()+i+1,queue.begin()+used,queue.begin()+i);
            --used;break;
        }
    }
    if(used<queue.size()){queue[used++]=m;SetEvent(changed.h);}
}
void reportSlotError(const wchar_t* message);
bool authorized(HANDLE pipe){
    ULONG pid{};
    // The Windhawk 1.7.3 MinGW import library lacks this entry point.
    auto getClient=reinterpret_cast<decltype(&GetNamedPipeClientProcessId)>(
        GetProcAddress(GetModuleHandleW(L"kernel32.dll"),"GetNamedPipeClientProcessId"));
    if(!getClient||!getClient(pipe,&pid))return false;
    ipc::Handle app(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid));
    WCHAR path[1024];
    DWORD n=std::size(path);
    if(!app||!ipc::sameUser(app.h,pid)||!QueryFullProcessImageNameW(app.h,0,path,&n))return false;
    auto base=wcsrchr(path,L'\\');
    return base&&!_wcsicmp(base+1,L"YadaMusic.exe");
}
void serve(HANDLE pipe){
    if(!authorized(pipe)){
        reportSlotError(L"Rejected an unauthorized taskbar client");
        return;
    }
    ipc::Channel link{pipe,stop.h};
    bool welcomed=false,active=false,hover=false;
    link.run(changed.h,[&](const Message& m){
        if(!welcomed){
            if(m.op!=Op::Hello||!(m.flags&ipc::Multiple))return false;
            Message reply(Op::Welcome);reply.flags=m.flags&ipc::capabilities;
            hover=bool(reply.flags&ipc::HoverInput);
            welcomed=true;
            return link.send(reply);
        }
        if(m.op==Op::Create&&!active){active=true;request(m.width,true);return true;}
        if(m.op==Op::Resize&&active){request(m.width,false);return true;}
        if(m.op==Op::Destroy&&active){active=false;request(0,true);return true;}
        return false;
    },[&]{
        std::array<Message,64> pending;
        size_t count;
        {
            std::lock_guard lock(gate);
            count=std::exchange(used,0);
            std::copy_n(queue.begin(),count,pending.begin());
        }
        for(size_t i=0;i<count;++i){
            if(pending[i].op==Op::Hover&&!hover)continue;
            if(!link.send(pending[i]))return false;
        }
        return true;
    });
}

c::Panel findPanel(const x::DependencyObject& node,int depth=5){
    if(!node||depth<0)return nullptr;
    if(auto panel=node.try_as<c::Panel>();panel&&panel.Name()==L"SystemTrayFrameGrid")return panel;
    for(int i=0,n=media::VisualTreeHelper::GetChildrenCount(node);i<n;++i){
        auto found=findPanel(media::VisualTreeHelper::GetChild(node,i),depth-1);
        if(found)return found;
    }
    return nullptr;
}
template<typename Collection,typename Item>
void eraseOwned(const Collection& list,const Item& value){
    U at{};
    if(value&&list.IndexOf(value,at))list.RemoveAt(at);
}
struct Slot {
    HWND hwnd{};
    U index{},epoch{},serial{};
    winrt::weak_ref<Frame> frame;
    c::Panel panel{nullptr};
    c::Border host{nullptr};
    Peer hostBounds{nullptr},frameBounds{nullptr};
    c::ColumnDefinition column{nullptr};
    c::RowDefinition row{nullptr};
    ipc::Handle handle;
    Message last;
    bool vertical{},scheduled{},rejected{};
    x::FrameworkElement::Unloaded_revoker unloaded;
    x::FrameworkElement::Loaded_revoker loaded;
    x::FrameworkElement::Loaded_revoker mounted;
    x::FrameworkElement::LayoutUpdated_revoker layout;
    x::FrameworkElement::ActualThemeChanged_revoker theme;
    x::UIElement::Tapped_revoker tap;
    x::UIElement::RightTapped_revoker menu;
    x::UIElement::PointerEntered_revoker entered;
    x::UIElement::PointerMoved_revoker moved;
    x::UIElement::PointerExited_revoker exited;
    x::UIElement::PointerCanceled_revoker canceled;
    x::XamlRoot::Changed_revoker rootChanged;

    void schedule()noexcept{
        if(!scheduled&&!stopping)scheduled=PostMessageW(hwnd,syncMsg,0,0)!=FALSE;
    }
    void clear()noexcept{
        entered.revoke();moved.revoke();exited.revoke();canceled.revoke();
        mounted.revoke();layout.revoke();theme.revoke();tap.revoke();menu.revoke();rootChanged.revoke();
        if(last.slot){
            Message m(Op::Removed);m.serial=serial;m.slot=index;publish(epoch,m);
            last=Message();
        }
        if(host)try{Preview::SetElementChildVisual(host,nullptr);}catch(...){}
        if(panel){
            try{eraseOwned(panel.Children(),host);}catch(...){}
            try{if(column)eraseOwned(panel.as<c::Grid>().ColumnDefinitions(),column);}catch(...){}
            try{if(row)eraseOwned(panel.as<c::Grid>().RowDefinitions(),row);}catch(...){}
        }
        column=nullptr;row=nullptr;hostBounds=nullptr;frameBounds=nullptr;
        host=nullptr;panel=nullptr;handle={};
    }
    ~Slot(){loaded.revoke();unloaded.revoke();clear();}
    void input(foundation::Point point,bool right)noexcept{
        if(!last.slot)return;
        Message m(Op::Tap);m.slot=index;m.serial=serial;m.flags=right?ipc::RightClick:0;
        m.x=int(point.X*last.dpi/96);m.y=int(point.Y*last.dpi/96);
        publish(epoch,m);
    }
    void hover(const x::Input::PointerRoutedEventArgs& e,bool leave)noexcept{
        if(!last.slot||!(last.flags&ipc::Visible))return;
        try{
            if(e.Pointer().PointerDeviceType()==winrt::Windows::Devices::Input::PointerDeviceType::Touch)return;
            Message m(Op::Hover);m.slot=index;m.serial=serial;
            if(!leave){
                auto p=e.GetCurrentPoint(host).Position();
                m.x=int(std::floor(p.X*last.dpi/96));m.y=int(std::floor(p.Y*last.dpi/96));
                leave=U(m.x)>=last.width||U(m.y)>=last.height;
            }
            if(leave){m.flags=ipc::Leave;m.x=m.y=0;}
            publish(epoch,m);
        }catch(...){}
    }
    void surface(){
        HANDLE raw{};
        winrt::check_hresult(DCompositionCreateSurfaceHandle(COMPOSITIONOBJECT_ALL_ACCESS,nullptr,&raw));
        handle=ipc::Handle(raw);
        auto compositor=Preview::GetElementVisual(host).Compositor();
        auto interop=compositor.as<ABI::Windows::UI::Composition::ICompositorInterop>();
        comp::ICompositionSurface surface{nullptr};
        winrt::check_hresult(interop->CreateCompositionSurfaceForHandle(raw,
            reinterpret_cast<ABI::Windows::UI::Composition::ICompositionSurface**>(winrt::put_abi(surface))));
        auto visual=compositor.CreateSpriteVisual();
        visual.RelativeSizeAdjustment({1,1});
        visual.Clip(compositor.CreateInsetClip());
        auto brush=compositor.CreateSurfaceBrush(surface);
        brush.Stretch(comp::CompositionStretch::Fill);
        visual.Brush(brush);
        Preview::SetElementChildVisual(host,visual);
    }

    void attach(const x::XamlRoot& root,double extent){
        serial=++sequence;
        host=c::Border();
        host.Name(L"YadaMusicNowPlaying");
        host.Background(media::SolidColorBrush(ui::Colors::Transparent()));
        if(vertical)host.Height(extent);else host.Width(extent);
        surface();
        auto over=[this](auto&&,const auto& e)noexcept{hover(e,false);};
        auto out=[this](auto&&,const auto& e)noexcept{hover(e,true);};
        entered=host.PointerEntered(winrt::auto_revoke,over);
        moved=host.PointerMoved(winrt::auto_revoke,over);
        exited=host.PointerExited(winrt::auto_revoke,out);
        canceled=host.PointerCanceled(winrt::auto_revoke,out);
        tap=host.Tapped(winrt::auto_revoke,[this](auto&&,const auto& e)noexcept{
            try{input(e.GetPosition(host),false);e.Handled(true);}catch(...){}
        });
        menu=host.RightTapped(winrt::auto_revoke,[this](auto&&,const auto& e)noexcept{
            try{input(e.GetPosition(host),true);e.Handled(true);}catch(...){}
        });
        mounted=host.Loaded(winrt::auto_revoke,[this](auto&&,auto&&)noexcept{schedule();});
        layout=host.LayoutUpdated(winrt::auto_revoke,[this](auto&&,auto&&)noexcept{schedule();});
        theme=host.ActualThemeChanged(winrt::auto_revoke,[this](auto&&,auto&&)noexcept{schedule();});
        rootChanged=root.Changed(winrt::auto_revoke,[this](auto&&,auto&&)noexcept{schedule();});
        if(auto stack=panel.try_as<c::StackPanel>()){
            if((stack.Orientation()==c::Orientation::Vertical)!=vertical)winrt::throw_hresult(E_NOTIMPL);
            stack.Children().InsertAt(0,host);
        }else{
            // Leave the shell's original indexes, bindings and spans untouched.
            auto grid=panel.as<c::Grid>();
            auto n=vertical?grid.RowDefinitions().Size():grid.ColumnDefinitions().Size();
            if(!n)winrt::throw_hresult(E_NOTIMPL);
            for(auto item:grid.Children()){
                auto child=item.as<Frame>();
                int end=vertical?c::Grid::GetRow(child)+c::Grid::GetRowSpan(child):
                                 c::Grid::GetColumn(child)+c::Grid::GetColumnSpan(child);
                if(end>int(n))winrt::throw_hresult(E_NOTIMPL);
            }
            if(vertical){
                row=c::RowDefinition();row.Height({1,x::GridUnitType::Auto});
                c::Grid::SetRow(host,n);
                c::Grid::SetColumnSpan(host,std::max(1u,grid.ColumnDefinitions().Size()));
                grid.RowDefinitions().Append(row);
            }else{
                column=c::ColumnDefinition();column.Width({1,x::GridUnitType::Auto});
                c::Grid::SetColumn(host,n);
                c::Grid::SetRowSpan(host,std::max(1u,grid.RowDefinitions().Size()));
                grid.ColumnDefinitions().Append(column);
            }
            grid.Children().Append(host);
        }
    }
    void report(const x::XamlRoot& root){
        auto width=host.ActualWidth(),height=host.ActualHeight();
        if(width<=0||height<=0)return;
        auto scale=root.RasterizationScale();
        auto rect=host.TransformToVisual(panel).TransformBounds({0,0,float(width),float(height)});
        for(auto child:panel.Children()){
            if(child==host||child.Visibility()==x::Visibility::Collapsed)continue;
            auto size=child.RenderSize();
            if(size.Width<=0||size.Height<=0)continue;
            auto b=child.TransformToVisual(panel).TransformBounds({0,0,size.Width,size.Height});
            float dx=std::min(b.X+b.Width,rect.X+rect.Width)-std::max(b.X,rect.X);
            float dy=std::min(b.Y+b.Height,rect.Y+rect.Height)-std::max(b.Y,rect.Y);
            if(std::min(dx,dy)*scale>1)winrt::throw_hresult(E_BOUNDS);
        }
        Message m(Op::Layout);
        m.slot=index;m.serial=serial;m.surface=uintptr_t(handle.h);
        m.width=std::lround(width*scale);m.height=std::lround(height*scale);
        m.dpi=std::lround(96*scale);
        if(!hostBounds)hostBounds=Peer(host);
        auto location=hostBounds.GetBoundingRectangle();
        m.x=std::lround(location.X);m.y=std::lround(location.Y);
        if(root.IsHostVisible()&&host.IsLoaded()&&host.Visibility()==x::Visibility::Visible)m.flags|=ipc::Visible;
        if(vertical)m.flags|=ipc::Vertical;
        if(host.ActualTheme()==x::ElementTheme::Dark)m.flags|=ipc::Dark;
        HIGHCONTRASTW hc{sizeof(hc)};
        if(SystemParametersInfoW(SPI_GETHIGHCONTRAST,sizeof(hc),&hc,0)&&(hc.dwFlags&HCF_HIGHCONTRASTON))
            m.flags|=ipc::HighContrast;
        if(!m.valid())winrt::throw_hresult(E_BOUNDS);
        if(memcmp(&last,&m,sizeof(m))){last=m;publish(epoch,m);}
    }
    void sync()noexcept{
        scheduled=false;
        Request req;
        {std::lock_guard lock(gate);req=desired;}
        try{
            if(epoch!=req.epoch){clear();epoch=req.epoch;rejected=false;}
            if(!req.extent||rejected||stopping)return;
            auto parent=frame.get();
            if(!parent)return;
            auto root=parent.XamlRoot();
            if(!root)return;
            if(host&&media::VisualTreeHelper::GetParent(host)!=panel)clear();
            if(!panel)panel=findPanel(parent);
            if(!panel)return;
            auto size=root.Size();
            bool upright=size.Height>size.Width;
            if(auto stack=panel.try_as<c::StackPanel>())upright=stack.Orientation()==c::Orientation::Vertical;
            if(host&&upright!=vertical){clear();schedule();return;}
            vertical=upright;
            // Use the taskbar island's available length, including secondary displays.
            // Some hosts size their XAML root to the notification area alone.
            double length=std::max(size.Width,size.Height);
            if(!frameBounds)frameBounds=Peer(parent);
            auto bounds=frameBounds.GetBoundingRectangle();
            POINT p{LONG(bounds.X+bounds.Width/2),LONG(bounds.Y+bounds.Height/2)};
            MONITORINFO info{sizeof(info)};
            if(GetMonitorInfoW(MonitorFromPoint(p,MONITOR_DEFAULTTONEAREST),&info)){
                auto r=info.rcMonitor;
                length=(vertical?r.bottom-r.top:r.right-r.left)/root.RasterizationScale();
            }
            double native=vertical?panel.ActualHeight():panel.ActualWidth();
            if(host)native-=vertical?host.ActualHeight():host.ActualWidth();
            double extent=std::floor(std::min({double(req.extent),length*.22,length*.5-native}));
            if(extent<64){clear();return;}
            if(!host){attach(root,extent);return;}
            if((vertical?host.Height():host.Width())!=extent){
                if(vertical)host.Height(extent);else host.Width(extent);
                return;
            }
            report(root);
        }catch(...){
            clear();
            rejected=true;
            reportSlotError(L"Unsupported taskbar layout or composition surface");
        }
    }
};

LRESULT CALLBACK dispatch(HWND hwnd,UINT msg,WPARAM w,LPARAM l,UINT_PTR id,DWORD_PTR data){
    auto slot=reinterpret_cast<Slot*>(data);
    if(msg==syncMsg){slot->sync();return 0;}
    if(msg==retireMsg){DestroyWindow(hwnd);return 0;}
    if(msg==WM_NCDESTROY){
        RemoveWindowSubclass(hwnd,dispatch,id);
        {std::lock_guard lock(gate);entries[slot->index-1]={};}
        delete slot;
    }
    return DefSubclassProc(hwnd,msg,w,l);
}

void observe(const Frame& parent){
    DWORD tid=GetCurrentThreadId();
    void* key=winrt::get_abi(parent);
    {
        std::lock_guard lock(gate);
        for(auto& e:entries)if(e.identity==key&&e.thread==tid){
            if(desired.extent)PostMessageW(e.hwnd,syncMsg,0,0);
            return;
        }
    }
    auto slot=std::make_unique<Slot>();
    slot->frame=winrt::make_weak(parent);
    HWND hwnd=CreateWindowExW(0,L"Static",nullptr,0,0,0,0,0,HWND_MESSAGE,nullptr,nullptr,nullptr);
    if(!hwnd)return;
    slot->hwnd=hwnd;
    try{
        slot->loaded=parent.Loaded(winrt::auto_revoke,[hwnd](auto&&,auto&&)noexcept{
            PostMessageW(hwnd,syncMsg,0,0);
        });
        slot->unloaded=parent.Unloaded(winrt::auto_revoke,[hwnd](auto&&,auto&&)noexcept{
            PostMessageW(hwnd,retireMsg,0,0);
        });
        std::lock_guard lock(gate);
        if(!stopping)for(U i=0;i<entries.size();++i)if(!entries[i].hwnd){
            slot->index=i+1;
            if(!SetWindowSubclass(hwnd,dispatch,1,DWORD_PTR(slot.get())))break;
            entries[i]={hwnd,key,tid};
            if(desired.extent)slot->schedule();
            slot.release();
            return;
        }
    }catch(...){}
    DestroyWindow(hwnd);
}

}
