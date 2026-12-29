// SPDX-License-Identifier: GPL-3.0-only
#include "taskbar/transition.h"
#include "taskbar/protocol.h"
#include "taskbar/labels.h"
#include "taskbar/style.h"
#include "groups.h"
#include "ui/sur_symbols.h"
#include <dcomp.h>
#include <d2d1_1helper.h>
#include <cmath>
#include <d3d11.h>
#include <dxgi1_3.h>
#include <d2d1_1.h>
#include <dwrite.h>
#include <wincodec.h>
#include <wrl/client.h>
#include <algorithm>
#include <atomic>
#include <mutex>
#include <thread>
#include <map>

namespace pm::taskbar {
using Microsoft::WRL::ComPtr;
namespace {
namespace ipc=::yada::wire;
using ipc::Message;
using ipc::Op;
using ipc::U;
void require(HRESULT hr){if(FAILED(hr))throw hr;}
struct Highlight {
    using Clock=ipc::Deadline::Clock;
    using Levels=std::array<float,Next+1>;
    Levels value{},from{};
    Command target=Status; // no highlighted hit region
    Clock::time_point start{};
    bool moving{};
    void sample(Clock::time_point now){
        float t=std::clamp(std::chrono::duration<float>(now-start).count()/.145f,0.f,1.f);
        float ease=1-(1-t)*(1-t)*(1-t);
        for(size_t i=Open;i<=Next;++i)value[i]=std::lerp(from[i],i==target?1.f:0.f,ease);
        moving=t<1;
    }
    bool select(Command next,Clock::time_point now,bool animate){
        if(next==target)return false;
        if(moving)sample(now);
        from=value;target=next;start=now;moving=animate;
        if(!animate){value={};if(next!=Status)value[next]=1;}
        return true;
    }
};
struct TransportMotion {
    using Clock=Highlight::Clock;
    struct Frame {
        std::array<Color,4> colors{};
        float selected{};
    } value,from,to;
    Clock::time_point start{};
    std::array<unsigned,4> target{};
    bool moving{};
    void sample(Clock::time_point now){
        float t=std::clamp(std::chrono::duration<float>(now-start).count()/.20f,0.f,1.f);
        float ease=1-(1-t)*(1-t)*(1-t);
        for(size_t i=0;i<value.colors.size();++i)value.colors[i]=mix(from.colors[i],to.colors[i],ease);
        value.selected=std::lerp(from.selected,to.selected,ease);
        moving=t<1;
    }
    void sync(const Song& song,Clock::time_point now,bool animate){
        animate=animate&&!song.reduce;
        if(animate&&target==song.transport&&to.selected==float(song.playing))return;
        if(moving)sample(now);
        from=value;start=now;
        moving=animate&&target[0]!=target[1]&&song.transport[0]!=song.transport[1];
        target=song.transport;
        for(size_t i=0;i<target.size();++i)to.colors[i]=Color::rgb(target[i]);
        to.selected=float(song.playing);
        if(!moving)value=to;
    }
};
struct Graphics {
    ComPtr<ID3D11Device> device;
    ComPtr<IDXGIFactoryMedia> factory;
    ComPtr<ID2D1DeviceContext> dc;
    ComPtr<IDWriteFactory> fonts;
    ComPtr<IWICImagingFactory> wic;
    ComPtr<ID2D1Bitmap> cover;
    ComPtr<ID2D1SolidColorBrush> brush;
    Label titleLabel,artistLabel,iconLabel;
    std::shared_ptr<const std::string> source;
    // The compact strip owns a separate D2D device. Build the same paths
    // as the main Canvas once per device, never in Explorer or over IPC.
    std::map<wchar_t,ComPtr<ID2D1PathGeometry>> glyphs;
    void symbol(wchar_t glyph,float x,float y,float size,ID2D1Brush* brush){
        auto& geometry=glyphs[glyph];
        if(!geometry){
            ComPtr<ID2D1Factory> shapes;dc->GetFactory(&shapes);
            require(shapes->CreatePathGeometry(&geometry));
            ComPtr<ID2D1GeometrySink> sink;require(geometry->Open(&sink));
            sink->SetFillMode(D2D1_FILL_MODE_ALTERNATE);
            sur::symbol(glyph,true,[&](bool,auto paint){paint(sink.Get());});
            require(sink->Close());
        }
        D2D1_MATRIX_3X2_F old;dc->GetTransform(&old);
        dc->SetTransform(D2D1::Matrix3x2F::Scale(size/24,size/24)*
                         D2D1::Matrix3x2F::Translation(x-size/2,y-size/2)*old);
        dc->FillGeometry(geometry.Get(),brush);
        dc->SetTransform(old);
    }
    Graphics(){
        for(auto driver:{D3D_DRIVER_TYPE_HARDWARE,D3D_DRIVER_TYPE_WARP}){
            if(SUCCEEDED(D3D11CreateDevice(nullptr,driver,nullptr,D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                    nullptr,0,D3D11_SDK_VERSION,&device,nullptr,nullptr)))break;
        }
        if(!device)throw E_FAIL;
        ComPtr<IDXGIDevice> dx;require(device.As(&dx));
        ComPtr<IDXGIAdapter> adapter;require(dx->GetAdapter(&adapter));
        require(adapter->GetParent(IID_PPV_ARGS(&factory)));
        ComPtr<ID2D1Device> d2;require(D2D1CreateDevice(dx.Get(),nullptr,&d2));
        require(d2->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE,&dc));
        require(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),
            reinterpret_cast<IUnknown**>(fonts.GetAddressOf())));
        require(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&wic)));
    }
    void artwork(const Song& song){
        if(song.cover==source)return;
        cover.Reset();source=song.cover;
        if(!source||source->empty()||source->size()>4*1024*1024)return;
        ComPtr<IWICStream> stream;ComPtr<IWICBitmapDecoder> decoder;ComPtr<IWICBitmapFrameDecode> frame;
        ComPtr<IWICFormatConverter> fmt;
        if(FAILED(wic->CreateStream(&stream))||
           FAILED(stream->InitializeFromMemory((BYTE*)source->data(),DWORD(source->size())))||
           FAILED(wic->CreateDecoderFromStream(stream.Get(),nullptr,WICDecodeMetadataCacheOnDemand,&decoder))||
           FAILED(decoder->GetFrame(0,&frame))||FAILED(wic->CreateFormatConverter(&fmt))||
           FAILED(fmt->Initialize(frame.Get(),GUID_WICPixelFormat32bppPBGRA,WICBitmapDitherTypeNone,
                                  nullptr,0,WICBitmapPaletteTypeCustom)))return;
        dc->CreateBitmapFromWicBitmap(fmt.Get(),nullptr,&cover);
    }
    void image(D2D1_RECT_F art,float radius,float opacity){
        using namespace D2D1;
        ComPtr<ID2D1Factory> shapes;dc->GetFactory(&shapes);
        ComPtr<ID2D1RoundedRectangleGeometry> clip;
        require(shapes->CreateRoundedRectangleGeometry(RoundedRect(art,radius,radius),&clip));
        auto bounds=cover->GetSize();float len=std::min(bounds.width,bounds.height);
        float x=(bounds.width-len)/2,y=(bounds.height-len)/2;
        dc->PushLayer(LayerParameters1(InfiniteRect(),clip.Get()),nullptr);
        dc->DrawBitmap(cover.Get(),art,opacity,D2D1_INTERPOLATION_MODE_LINEAR,RectF(x,y,x+len,y+len));
        dc->PopLayer();
    }
    void draw(const Message& box,const Song& song,const TransportMotion::Frame& style,const Highlight::Levels& hot,Lift lift){
        using namespace D2D1;
        artwork(song);
        const bool dark=box.flags&ipc::Dark;
        float scale=box.dpi/96.f,w=box.width/scale,h=box.height/scale;
        Controls ui(w,h,box.flags&ipc::Vertical);
        if(lift.slot!=box.slot)lift={};
        auto placement=[&](unsigned part){
            if(!lift.slot)return ui.placement(part,w,h,h>=34&&!song.artist.empty());
            auto b=lift.boxes[part];
            return Box{b.x/scale,b.y/scale,b.w/scale,b.h/scale};
        };
        bool vertical=ui.vertical;
        if(!brush)require(dc->CreateSolidColorBrush(ColorF(0xffffff),&brush));
        auto fg=ColorF(dark?0xffffff:0x11131b),accent=ColorF(dark?0x9eceff:0x0066ce);
        if(box.flags&ipc::HighContrast){
            auto c=GetSysColor(COLOR_WINDOWTEXT);
            accent=fg=ColorF(GetRValue(c)/255.f,GetGValue(c)/255.f,GetBValue(c)/255.f);
        }
        auto text=[&](const std::wstring& value,D2D1_RECT_F rect,float size,bool strong,bool icon=false){
            auto& run=icon?iconLabel:strong?titleLabel:artistLabel;
            run.draw(fonts.Get(),dc.Get(),value,rect,size,strong,icon,brush.Get());
        };
        dc->SetDpi(float(box.dpi),float(box.dpi));
        dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        dc->BeginDraw();
        try{
            dc->Clear(ColorF(0,0.f));
            float minor=std::min(w,h);
            auto tint=[&](float amount){
                auto color=fg;color.a=amount*(dark?.16f:.115f);brush->SetColor(color);
            };
            if(!lift.slot&&hot[Open]>0&&ui.first>3){
                auto back=vertical?RectF(1,1,w-1,ui.first-1):RectF(1,1,ui.first-1,h-1);
                tint(hot[Open]);
                dc->FillRoundedRectangle(RoundedRect(back,minor*.23f,minor*.23f),brush.Get());
            }
            float edge=ui.edge;
            float gap=(minor-edge)*.5f;
            float ax=vertical?gap:ui.lead,ay=vertical?ui.lead:gap;
            float grow=edge*.033f*hot[Open];
            if(!lift.slot||lift.size>0){
                auto art=lift.slot?RectF(lift.x/scale,lift.y/scale,(lift.x+lift.size)/scale,(lift.y+lift.size)/scale)
                                   :RectF(ax-grow,ay-grow,ax+edge+grow,ay+edge+grow);
                brush->SetColor(ColorF(dark?0x31465f:0xd1e7ff));
                dc->FillRoundedRectangle(RoundedRect(art,edge*.2f,edge*.2f),brush.Get());
                if(cover)image(art,edge*.2f,1);
                else{
                    brush->SetColor(accent);
                    if(song.bigSur)symbol(ic::music_note,(art.left+art.right)*.5f,(art.top+art.bottom)*.5f,edge*.63f,brush.Get());
                    else text(L"\xe8d6",art,edge*.52f,false,true);
                }
            }
            if(ui.labels){
                auto title=placement(Title),artist=placement(Artist);
                brush->SetColor(fg);

                if(title.w>0)text(song.title.empty()?L"YadaMusic":song.title,
                     RectF(title.x,title.y,title.x+title.w,title.y+title.h),
                     std::clamp(h*.29f,10.f,14.f),true);
                if(artist.w>0){
                    auto secondary=fg;secondary.a=.78f+.22f*hot[Open];brush->SetColor(secondary);
                    text(song.artist,RectF(artist.x,artist.y,artist.x+artist.w,artist.y+artist.h),
                        std::clamp(h*.255f,10.f,12.f),false);
                }
            }
            for(int i=0;i<ui.count;++i){
                bool main=i==ui.count/2;
                auto cell=placement(main?Play:i?Forward:Back);
                if(cell.w<=0||cell.h<=0)continue;
                float x=cell.x+cell.w*.5f,y=cell.y+cell.h*.5f;
                float focus=hot[main?Toggle:(i?Next:Previous)];
                float depth=std::min(cell.w,cell.h)*.5f;
                int pair=main?2:0;
                auto fill=accent,ink=ColorF(dark?0x11131b:0xffffff);
                if(song.transport[pair]!=song.transport[pair+1]){
                    auto color=[](Color c){return ColorF(c.r,c.g,c.b);};
                    fill=color(style.colors[pair]);ink=color(style.colors[pair+1]);
                }
                // The collapsed strip sits on the shell backdrop. Use the
                // shell foreground here, even if the player uses another mode.
                const bool plain=song.bigSur&&!(box.flags&ipc::HighContrast);
                if(plain){
                    ink=accent;
                    fill=fg;
                    fill.a=.12f*focus;
                }
                if(box.flags&ipc::HighContrast){
                    fill=fg;auto bg=GetSysColor(COLOR_WINDOW);
                    ink=ColorF(GetRValue(bg)/255.f,GetGValue(bg)/255.f,GetBValue(bg)/255.f);
                }
                fill.r=std::lerp(fill.r,ink.r,.085f*focus);
                fill.g=std::lerp(fill.g,ink.g,.085f*focus);
                fill.b=std::lerp(fill.b,ink.b,.085f*focus);
                brush->SetColor(fill);
                float rx=cell.w*.5f,ry=cell.h*.5f;
                if(!plain&&!lift.slot){
                    if(vertical)rx+=std::min(minor*.035f*focus,std::max(0.f,ry-rx));
                    else ry+=std::min(minor*.035f*focus,std::max(0.f,rx-ry));
                }
                auto rect=RectF(x-rx,y-ry,x+rx,y+ry);
                // A lone Play button keeps the same interior corners as in the full group.
                auto outline=groups::buttonEnds(main?1:i,3,depth,vertical,focus,0,main?style.selected:0.f);
                for(int end=0;end<2;++end){
                    auto cut=vertical?RectF(x-rx-1,end?y:y-ry-1,x+rx+1,end?y+ry+1:y):
                                      RectF(end?x:x-rx-1,y-ry-1,end?x+rx+1:x,y+ry+1);
                    float radius=plain?std::min(6.f,depth):end?outline.trailing:outline.leading;
                    dc->PushAxisAlignedClip(cut,D2D1_ANTIALIAS_MODE_ALIASED);
                    dc->FillRoundedRectangle(RoundedRect(rect,radius,radius),brush.Get());
                    dc->PopAxisAlignedClip();
                }
                brush->SetColor(ink);
                float unit=std::min(1.f,depth/14.f)*(1+.09f*focus);
                if(song.bigSur){
                    auto glyph=main?(song.playing?ic::pause:ic::play_arrow):i?ic::skip_next:ic::skip_previous;
                    symbol(glyph,x,y,(main?19.f:20.f)*unit,brush.Get());
                }else if(main&&song.playing){
                    for(float dx:{-3.4f,3.4f}){
                        float cx=x+dx*unit;
                        dc->FillRoundedRectangle(RoundedRect(RectF(cx-1.8f*unit,y-6.4f*unit,cx+1.8f*unit,y+6.4f*unit),
                            1.8f*unit,1.8f*unit),brush.Get());
                    }
                }else{
                    // A solid transport glyph, with the stop bar on the outside.
                    float sign=i==0&&!main?-1.f:1.f;
                    for(int j=0;j<11;++j){
                        float dx=(j-(main?4.f:6.f))*unit*sign;
                        float span=(11-j)*unit*.54f;
                        dc->DrawLine(Point2F(x+dx,y-span),Point2F(x+dx,y+span),brush.Get(),1.4f*unit);
                    }
                    if(!main){
                        float cx=x+6*unit*sign;
                        dc->FillRoundedRectangle(RoundedRect(RectF(cx-unit,y-6*unit,cx+unit,y+6*unit),unit,unit),brush.Get());
                    }
                }
            }
        }catch(...){dc->EndDraw();throw;}
        require(dc->EndDraw());
    }
};
struct Surface {
    Lift lift{};
    Message box;
    Highlight hover;
    TransportMotion transport;
    ipc::Handle handle;
    ComPtr<IDXGISwapChain1> swap;
    ComPtr<ID2D1Bitmap1> target;
    void layout(Graphics& g,HANDLE explorer,const Message& next,const Song& song){
        bool create=!swap||box.serial!=next.serial;
        bool resize=box.width!=next.width||box.height!=next.height;
        bool redraw=create||resize||box.flags!=next.flags||box.dpi!=next.dpi;
        if(!create&&box.surface!=next.surface)throw E_INVALIDARG;
        if(create||resize||!(next.flags&ipc::Visible)||((box.flags^next.flags)&ipc::Vertical))hover={};
        if(create||!(next.flags&ipc::Visible)||!(box.flags&ipc::Visible))
            transport.sync(song,Highlight::Clock::now(),false);
        box=next;
        if(create||resize)target.Reset();
        if(create){
            swap.Reset();
            HANDLE h{};
            if(!DuplicateHandle(explorer,reinterpret_cast<HANDLE>(uintptr_t(box.surface)),GetCurrentProcess(),
                                &h,COMPOSITIONOBJECT_WRITE,FALSE,0))throw E_ACCESSDENIED;
            handle=ipc::Handle(h);
            DXGI_SWAP_CHAIN_DESC1 desc{};
            desc.Width=box.width;desc.Height=box.height;desc.Format=DXGI_FORMAT_B8G8R8A8_UNORM;
            desc.SampleDesc.Count=1;desc.BufferUsage=DXGI_USAGE_RENDER_TARGET_OUTPUT;desc.BufferCount=2;
            desc.Scaling=DXGI_SCALING_STRETCH;desc.SwapEffect=DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
            desc.AlphaMode=DXGI_ALPHA_MODE_PREMULTIPLIED;
            require(g.factory->CreateSwapChainForCompositionSurfaceHandle(g.device.Get(),handle.h,&desc,nullptr,&swap));
        }else if(resize)require(swap->ResizeBuffers(0,box.width,box.height,DXGI_FORMAT_UNKNOWN,0));
        if(redraw)paint(g,song);
    }
    void paint(Graphics& g,const Song& song){
        if(!(box.flags&ipc::Visible))return;
        // DXGI buffer zero stays bound until ResizeBuffers or slot recreation.
        if(!target){
            ComPtr<IDXGISurface> buffer;require(swap->GetBuffer(0,IID_PPV_ARGS(&buffer)));
            auto props=D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET|D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED));
            require(g.dc->CreateBitmapFromDxgiSurface(buffer.Get(),&props,&target));
        }
        g.dc->SetTarget(target.Get());
        try{g.draw(box,song,transport.value,hover.value,lift);}catch(...){g.dc->SetTarget(nullptr);throw;}
        g.dc->SetTarget(nullptr);
        require(swap->Present(1,0));
    }
};
}


struct Client::Worker {
    HWND owner;
    ipc::Handle stop=ipc::event(true),wake=ipc::event(),retry=ipc::event();
    std::mutex mutex;
    Song pending;
    Lift motion{};
    Anchor panelAnchor{},clicked{};
    U hoverSlot{},attachedSlot{};
    unsigned long long visit{};
    void point(const Message& b,const Message* pointer,bool layout=false){
        if(!pointer&&attachedSlot!=b.slot)return;
        bool inside=layout?hoverSlot==b.slot:pointer&&!(pointer->flags&ipc::Leave);
        if(pointer&&(inside==(hoverSlot==b.slot)))return;
        hoverSlot=inside?b.slot:0;
        if(inside)attachedSlot=b.slot;
        Anchor next{};
        next.slot=b.slot;
        if(pointer&&inside){
            // A toggle or Explorer restart may replace the worker.
            static std::atomic<unsigned long long> nextVisit{};
            visit=++nextVisit;
        }
        next.visit=visit;
        next.inside=inside;next.lost=!pointer&&!layout;
        if(next.lost)attachedSlot=0;
        else{
            POINT p{};
            LONG x=b.x,y=b.y;
            RECT reported{x,y,x+LONG(b.width),y+LONG(b.height)};
            if(pointer&&inside&&GetCursorPos(&p)&&!PtInRect(&reported,p)){
                x=p.x-pointer->x;y=p.y-pointer->y;
            }
            next.bounds={x,y,x+LONG(b.width),y+LONG(b.height)};
            next.dpi=b.dpi;next.vertical=(b.flags&ipc::Vertical)||b.height>b.width;
        }
        {std::lock_guard lock(mutex);panelAnchor=next;}
        PostMessageW(owner,message,Hover,0);
    }
    enum State { Waiting,Connected,Showing,Error };
    std::atomic<State> state{Waiting};
    std::thread worker;
    explicit Worker(HWND w):owner(w){
        if(!stop||!wake||!retry)throw E_FAIL;
        worker=std::thread([this]{
            if(FAILED(CoInitializeEx(nullptr,COINIT_MULTITHREADED))){set(Error);return;}
            DWORD pause=500;
            while(WaitForSingleObject(stop.h,0)==WAIT_TIMEOUT){
                try{connect();}catch(...){set(Error);}
                if(state==Showing||state==Connected)pause=500;
                if(state!=Error)set(Waiting);
                HANDLE handles[]{stop.h,retry.h};
                auto event=WaitForMultipleObjects(2,handles,FALSE,pause);
                if(event==WAIT_OBJECT_0)break;
                pause=event==WAIT_OBJECT_0+1?500:std::min<DWORD>(30000,pause*2);
            }
            CoUninitialize();
        });
    }
    ~Worker(){SetEvent(stop.h);worker.join();}
    void set(State value){
        if(state.exchange(value)!=value)PostMessageW(owner,message,Status,0);
    }
    void connect(){
        auto pipe=ipc::clientPipe();
        if(!pipe)return;
        ULONG pid{};DWORD shell{};
        GetWindowThreadProcessId(GetShellWindow(),&shell);
        if(!GetNamedPipeServerProcessId(pipe.h,&pid)||!pid||pid!=shell)return;
        ipc::Handle explorer(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION|PROCESS_DUP_HANDLE,FALSE,pid));
        if(!explorer||!ipc::sameUser(explorer.h,pid)||!GetWindowThreadProcessId(GetShellWindow(),&shell)||shell!=pid)return;
        ipc::Channel link{pipe.h,stop.h};
        Message hello(Op::Hello);hello.flags=ipc::capabilities;
        if(!link.send(hello))return;
        auto snapshot=[&]{std::lock_guard lock(mutex);return pending;};
        Song song=snapshot();
        std::unique_ptr<Graphics> graphics;
        hoverSlot=attachedSlot=0;
        std::map<U,Surface> slots;
        bool ready=false,allowHover=false,presented=false;
        unsigned retries=0;
        ipc::Deadline timer;
        U width{};
        auto size=[&](Op op){
            auto longest=std::max(song.title.size(),song.artist.size());
            U requested=std::clamp<U>(168+U(std::min<size_t>(longest,24))*6,248,312);
            if(!slots.empty()&&std::all_of(slots.begin(),slots.end(),[](const auto& item){
                const auto& b=item.second.box;
                return (b.flags&ipc::Vertical)||b.height>b.width;
            }))requested=184;
            if(width==requested)return true;
            Message m(op);m.width=width=requested;
            return link.send(m);
        };
        auto update=[&]{
            bool available=false;
            for(auto& [id,s]:slots)available|=bool(s.box.flags&ipc::Visible);
            if(available&&!presented){presented=true;timer.cancel();}
            if(slots.empty()&&presented){presented=false;retries=0;timer.after(1800);}
            set(available?Showing:Connected);
        };
        timer.fire=[&]{
            if(!presented){
                // A healthy pipe doesn't imply that the first XAML measure succeeded.
                // Renew the reservation only during startup or after losing every root.
                if(retries>=3)return true;
                if(!link.send(Message(Op::Destroy)))return false;
                slots.clear();width=0;
                if(!size(Op::Create))return false;
                if(++retries<3)timer.after(1800<<retries);
                return true;
            }
            const auto now=ipc::Deadline::Clock::now();
            for(auto& [id,s]:slots)if(s.hover.moving||s.transport.moving){
                if(s.hover.moving)s.hover.sample(now);
                if(s.transport.moving)s.transport.sample(now);
                if(s.hover.moving||s.transport.moving)timer.at=now+std::chrono::milliseconds(14);
                s.paint(*graphics,song);
            }
            return true;
        };
        link.run(wake.h,[&](const Message& m){
            if(!ready){
                if(m.op!=Op::Welcome)return false;
                allowHover=(m.flags&ipc::HoverInput)!=0;
                timer.after(1800);
                ready=true;set(Connected);return size(Op::Create);
            }
            if(m.op==Op::Layout){
                if(!graphics)graphics=std::make_unique<Graphics>();
                point(m,nullptr,(m.flags&ipc::Visible)!=0);
                slots[m.slot].layout(*graphics,explorer.h,m,song);
                update();return size(Op::Resize);
            }
            auto it=slots.find(m.slot);
            if(m.op!=Op::Tap&&m.op!=Op::Removed&&!(m.op==Op::Hover&&allowHover))return false;
            if(it==slots.end()||it->second.box.serial!=m.serial)return true;
            if(m.op==Op::Removed){
                point(m,nullptr);
                slots.erase(it);update();return slots.empty()||size(Op::Resize);
            }
            auto& b=it->second.box;
            if(!(b.flags&ipc::Visible))return true;
            bool inside=U(m.x)<b.width&&U(m.y)<b.height;
            float scale=b.dpi/96.f;
            Controls controls(b.width/scale,b.height/scale,b.flags&ipc::Vertical);
            const auto& lifted=it->second.lift;
            auto hit=lifted.slot?lifted.hit(float(m.x),float(m.y)):controls.hit(m.x/scale,m.y/scale);
            if(m.op==Op::Hover){
                point(b,&m);
                auto target=inside&&!(m.flags&ipc::Leave)?hit:Status;
                auto& s=it->second;
                if(target==s.hover.target)return true;
                s.hover.select(target,ipc::Deadline::Clock::now(),!song.reduce);
                if(s.hover.moving)timer.after(1);
                else s.paint(*graphics,song);
            }else if(inside){
                auto cmd=tapCommand(hit,(m.flags&ipc::RightClick)!=0);
                if(cmd==Status)return true;
                if(cmd==Open||cmd==Menu||song.title.empty()){
                    // Keep tap geometry even when Leave invalidates the hover
                    // slot before the app handles Open (including touch).
                    RECT bounds{b.x,b.y,b.x+LONG(b.width),b.y+LONG(b.height)};
                    {
                        std::lock_guard lock(mutex);
                        if(panelAnchor.inside&&panelAnchor.slot==b.slot)bounds=panelAnchor.bounds;
                        clicked={bounds,b.dpi,controls.vertical,false,false,b.slot};
                    }
                    // Keep the current pointer visit through the context menu.
                    // Only leaving and entering again can start a new dwell.
                    if(cmd!=Menu)point(b,nullptr);
                }
                PostMessageW(owner,message,song.title.empty()&&cmd!=Menu?Open:cmd,0);
            }
            return true;
        },[&]{
            Lift current;
            bool changed;
            {
                std::lock_guard lock(mutex);
                current=motion;changed=song!=pending;
                if(changed)song=pending;
            }
            if(!ready)return true;
            if(changed&&!size(Op::Resize))return false;
            auto now=Highlight::Clock::now();
            for(auto& [id,s]:slots){
                auto lift=current.slot==id?current:Lift{};
                if(!changed&&lift==s.lift)continue;
                if(changed){
                    s.transport.sync(song,now,(s.box.flags&ipc::Visible)!=0);
                    if(s.transport.moving)timer.after(1);
                }
                s.lift=lift;s.paint(*graphics,song);
            }
            return true;
        },&timer);
        if(ready&&!WaitForSingleObject(stop.h,0)){
            Message destroy(Op::Destroy);
            // Disconnect is also a release, even when I/O was cancelled.
            DWORD written{};
            OVERLAPPED ov{};auto done=ipc::event();ov.hEvent=done.h;
            if(done&&!WriteFile(pipe.h,&destroy,sizeof(destroy),&written,&ov)&&GetLastError()==ERROR_IO_PENDING){
                if(WaitForSingleObject(done.h,50)!=WAIT_OBJECT_0)CancelIoEx(pipe.h,&ov);
                GetOverlappedResult(pipe.h,&ov,&written,TRUE);
            }
        }
    }
};
Client::Client()=default;
Client::~Client()=default;
void Client::enable(HWND window,bool on)noexcept{
    if(!on){worker.reset();return;}
    if(!worker)try{worker=std::make_unique<Worker>(window);}catch(...){}
}
void Client::publish(Song value){
    if(!worker)return;
    std::lock_guard lock(worker->mutex);
    if(worker->pending==value)return;
    worker->pending=std::move(value);SetEvent(worker->wake.h);
}
void Client::reconnect(){if(worker)SetEvent(worker->retry.h);}
void Client::expand(const Lift& next){
    if(!worker)return;
    // After the last element clears the seam the slot stays blank. Stop
    // scheduling taskbar frames until something actually returns to it.
    Lift visible=next;
    if(!next.size&&std::none_of(next.boxes.begin(),next.boxes.end(),[](auto b){return b.w>0;}))
        visible.progress=next.slot?1.f:0.f;
    std::lock_guard lock(worker->mutex);
    if(visible==worker->motion)return;
    worker->motion=visible;SetEvent(worker->wake.h);
}
bool Client::visible()const{return worker&&worker->state==Worker::Showing;}
Anchor Client::anchor(bool click)const{
    if(!worker)return {};
    std::lock_guard lock(worker->mutex);
    return click?worker->clicked:worker->panelAnchor;
}
const wchar_t* Client::status()const{
    if(!worker)return L"Show a mini player with the YadaMusic Windhawk mod";
    switch(worker->state.load()){
    case Worker::Showing:return L"Connected to the Windows taskbar";
    case Worker::Connected:return L"Waiting for a compatible taskbar layout";
    case Worker::Error:return L"Taskbar surface unavailable. Retrying…";
    default:return L"Waiting for the YadaMusic Windhawk mod";
    }
}
}
