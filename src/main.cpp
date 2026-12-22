#include "ui/windows.h.inl"
#include "cadence.h"
#include "ui/music_site.h"
#include <dwmapi.h>
#include <shellapi.h>
#include <shlobj.h>
#include <windowsx.h>
#include <wtsapi32.h>
#include <roapi.h>
#include <fstream>


namespace pm {
App::App(Config c,double start):cfg(std::move(c)){
    metrics.start=start;
    playback.lookup=[this](Id id){return song(id);};
}
App::~App(){shutdown();}
void App::shutdown(){
    if(closing.exchange(true))return;operations.request_stop();
    if(watchUnlock){WTSUnRegisterSessionNotification(hwnd);watchUnlock=false;}
    pageRequest.request_stop();suggestionRequest.request_stop();lyricRequest.request_stop();accountRequest.request_stop();
    radioRequest.request_stop();primeRequest.request_stop();
    pulse.request.request_stop();
    together.lookup.request_stop();together.artRequest.request_stop();
    if(dialog()==Dialog::Together&&!together.room)saveRoomProfile();
    restoreLocalPlayer();
    together.room.reset();
    if(audio){
        if(playing)position=audio->position;
        persist();audio->close();
    }
    site.reset();editor.release();media.reset();automation.reset();
    pictures.finish(true);files.finish();network.finish(true);
    pulse.worker.finish(true);
    catalogWorker.finish(true);suggestionWorker.finish(true);lyricWorker.finish(true);accountWorker.finish(true);radioWorker.finish(true);
    for(auto& worker:artworkWorkers)worker.finish(true);
    if(graphics.joinable())graphics.join();
    if(audio&&!cfg.report.empty())metrics.write(cfg.report,*audio,canvas.software,searchMs,provider->stats());
}
void App::resetGraphics(ComPtr<ID3D11Device> readyDevice){
    for(auto& d:backstack)d.preview.Reset();
    for(auto& card:pages.order)card.preview.Reset();
    for(auto& card:sidebar.cards)card={};
    dest.preview.Reset();
#if PIXEL_LYRIC_EFFECTS
    stage.renderer.clear();
#endif
    bool startup=canvas.starting();
    cachedFrame=recordFrame=peek.cached=false;
    together.discardSurfaces();
    canvas.recover(std::move(readyDevice));
    if(cfg.dpi)canvas.resize(UINT(cfg.width*scale),UINT(cfg.height*scale),float(cfg.dpi));
    if(!startup){loadBrand();noArt.clear();}
    metrics.accelerated=now()-metrics.start;
    request();
}
int App::run(HINSTANCE instance,int show){
    constexpr auto cls=L"PixelMusic.Desktop";
    WNDCLASSEXW wc{sizeof(wc)};
    wc.hInstance=instance;wc.lpszClassName=cls;wc.lpfnWndProc=proc;
    wc.hIcon=LoadIconW(instance,MAKEINTRESOURCEW(1));wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);
    wc.hIconSm=static_cast<HICON>(LoadImageW(instance,MAKEINTRESOURCEW(1),IMAGE_ICON,
        GetSystemMetrics(SM_CXSMICON),GetSystemMetrics(SM_CYSMICON),LR_SHARED));
    wc.style=CS_DBLCLKS;
    if(!RegisterClassExW(&wc))throw std::runtime_error("Cannot register Pixel Music window");
    RECT area{};SystemParametersInfoW(SPI_GETWORKAREA,0,&area,0);
    auto dpi=cfg.dpi?cfg.dpi:GetDpiForSystem();scale=dpi/96.f;
    int w=int(cfg.width*scale),h=int(cfg.height*scale);
    if(!cfg.hidden){w=std::min(w,int(area.right-area.left)-36);h=std::min(h,int(area.bottom-area.top)-36);}
    int x=(area.right+area.left-w)/2,y=(area.bottom+area.top-h)/2;
    auto window=CreateWindowExW(cfg.hidden?WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE:WS_EX_APPWINDOW,
        cls,L"Pixel Music",WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,
        x,y,w,h,nullptr,nullptr,instance,this);
    if(!window)throw std::runtime_error("Cannot create Pixel Music window");
    MARGINS edges{0,0,0,1};DwmExtendFrameIntoClientArea(hwnd,&edges);
    DWM_WINDOW_CORNER_PREFERENCE corner=DWMWCP_ROUND;
    DwmSetWindowAttribute(hwnd,DWMWA_WINDOW_CORNER_PREFERENCE,&corner,sizeof(corner));
    COLORREF border=DWMWA_COLOR_NONE;
    DwmSetWindowAttribute(hwnd,DWMWA_BORDER_COLOR,&border,sizeof(border));
    audio=std::make_unique<Audio>(hwnd);provider=yt::connect(cfg.root);
    automation=std::make_unique<Accessibility>(hwnd);
    DragAcceptFiles(hwnd,TRUE);
    load();scrollSettings();canvas.init(hwnd,!cfg.preview);
    metrics.graphics=now()-metrics.start;
    if(!canvas.starting())metrics.accelerated=metrics.graphics;
    if(cfg.dpi)canvas.resize(w,h,float(cfg.dpi));
    else scale=canvas.dpi/96;
    themeMode=cfg.dark?2:cfg.light?1:0;panel.jump(0);
    initialized=true;
    // Use any resume state already posted while D3D was starting. Never
    // wait for a worker, a network response, or the complete track list.
    drain(true);
    if(!restored)updateTheme(true);
    if(!cfg.hidden){
        watchUnlock=WTSRegisterSessionNotification(hwnd,NOTIFY_FOR_THIS_SESSION)!=FALSE;
        ShowWindow(hwnd,show==SW_HIDE?SW_SHOWNOACTIVATE:show);
        if(!IsWindowVisible(hwnd)&&!cfg.report.empty())ShowWindow(hwnd,SW_SHOWNOACTIVATE);
    }
    render();
    if(canvas.starting()){
        graphics=std::jthread([this]{
            // Until the device is ready each animated frame runs on the CPU.
            // Don't let background priority prolong software rendering or exit.
            if(closing)return;
            auto device=Canvas::createHardware();
            post([this,device=std::move(device)]()mutable{
                if(canvas.starting())resetGraphics(std::move(device));
            });
        });
    }
    if(!cfg.snapshot.empty())SetTimer(hwnd,5,120,nullptr);
    Cadence cadence;cadence.refresh(hwnd);metrics.hz=cadence.frequency();
    MSG msg{};
    while(!closing){
        bool drawable=!IsIconic(hwnd)&&!canvas.occluded&&
            ((IsWindowVisible(hwnd)||cfg.hidden)&&(moving||dirty));
        HANDLE event=cadence.wait(canvas.waitable(),drawable,moving&&!dirty);
        DWORD n=event?1:0;
        auto result=MsgWaitForMultipleObjectsEx(n,&event,drawable&&!event?0:INFINITE,QS_ALLINPUT,MWMO_INPUTAVAILABLE);
        if(result==WAIT_FAILED)throw std::runtime_error("Frame wait failed");
        if(n&&result==WAIT_OBJECT_0)cadence.received(event);
        int processed=0;
        const auto inputStart=now();
        while(processed++<100&&editor.poll(msg)){
            if(msg.message==WM_QUIT){shutdown();return int(msg.wParam);}
            if(editor.keystroke(msg))continue;
            TranslateMessage(&msg);DispatchMessageW(&msg);
            if(msg.message==WM_DISPLAYCHANGE||msg.message==WM_WINDOWPOSCHANGED){
                cadence.refresh(hwnd,msg.message==WM_DISPLAYCHANGE);metrics.hz=cadence.frequency();
            }
            // Avoid postponing a ready frame behind a flood of work. Pulse
            // needs its original queue-empty rule for timestamped note input.
            if(!pulse.live()&&processed%8==0&&(moving||dirty)&&now()-inputStart>.0015)break;
        }
        if(pulse.live()&&processed<=100)pulse.queueEmpty=now();
        if(!closing&&!IsIconic(hwnd)&&!canvas.occluded&&((IsWindowVisible(hwnd)||cfg.hidden)&&(dirty||moving))&&
            !cadence.wait(canvas.waitable(),true,moving&&!dirty)){
            auto stamp=now();render();
            bool idle=stamp-lastInteraction>.5&&!pressed&&!drag.active&&!scroll.active()&&
                !expanded&&!coverLyrics&&!pulse.active()&&!modal&&!pages.visible()&&!shade.visible()&&
                !peek.key&&!sidebar.active&&!searchFocus&&scrub<0;
            bool ambient=canvas.starting()||(idle&&(!loaded||loading.waiting||importing||!pending.empty()||
                (playing&&dest.page!=Page::Lyrics&&dest.page!=Page::Remix)));
            bool listeningIdle=dialog()==Dialog::Together&&!dialogs.front().reveal.active()&&stamp-lastInteraction>.65&&!pressed&&
                !drag.active&&!menuScroll().active()&&!together.arrival.active()&&
                !together.sleeve.active()&&!together.badge.active()&&!together.tab.active()&&
                !together.avatar.active()&&!together.shapeMotion.active()&&!together.connection.active()&&
                together.rows.offsets.empty()&&!together.rows.emphasis.active()&&
                std::ranges::none_of(together.presence,[](const auto& p){return p.slot.active()||p.appear.active();});
            // A temporary CPU renderer only needs occasional animation
            // frames. Player actions and completed work bypass the wait.
            double minimum=roomInFlight()&&dialogs.front().reveal.active()?0.:canvas.starting()&&idle?1./12.:
                ambient||listeningIdle||(playing&&cachedFrame&&idle)?1./30.:0.;
            cadence.submitted(stamp,moving,minimum);
        }
    }
    return 0;
}
LRESULT CALLBACK App::proc(HWND hwnd,UINT m,WPARAM w,LPARAM l){
    auto self=reinterpret_cast<App*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    if(m==WM_NCCREATE){
        self=static_cast<App*>(reinterpret_cast<CREATESTRUCTW*>(l)->lpCreateParams);
        self->hwnd=hwnd;SetWindowLongPtrW(hwnd,GWLP_USERDATA,LONG_PTR(self));
    }
    if(!self)return DefWindowProcW(hwnd,m,w,l);
    try{return self->handle(m,w,l);}
    catch(const std::exception& e){self->messageError(wide(e.what()));return 0;}
}
void App::fullscreen(bool enable){
    if(enable==immersive)return;
    constexpr auto flags=SWP_NOACTIVATE|SWP_NOOWNERZORDER|SWP_FRAMECHANGED;
    auto setFrameStyle=[&](bool full){
        MARGINS margins{0,0,0,full?0:1};
        DwmExtendFrameIntoClientArea(hwnd,&margins);
        auto rounding=full?DWMWCP_DONOTROUND:DWMWCP_ROUND;
        DwmSetWindowAttribute(hwnd,DWMWA_WINDOW_CORNER_PREFERENCE,&rounding,sizeof(rounding));
    };
    if(enable){
        MONITORINFO info{sizeof(info)};
        const bool roomView=dialog()==Dialog::Together;
        if((!current&&!roomView)||!GetWindowPlacement(hwnd,&beforeFull)||
            !GetMonitorInfoW(MonitorFromWindow(hwnd,MONITOR_DEFAULTTONEAREST),&info))return;
        beforeStyle=GetWindowLongPtrW(hwnd,GWL_STYLE);
        if(!IsWindowVisible(hwnd))beforeFull.showCmd=SW_HIDE;
        // The room owns the window while it is visible, even in an empty
        // lobby. Leave the underlying player and its dock untouched.
        immersive=true;
        together.enteredFullscreen=roomView;
        if(!roomView)expanded=true;
        island.lyric.flying=false;
        auto style=(beforeStyle&~LONG_PTR(WS_OVERLAPPEDWINDOW|WS_MAXIMIZE))|WS_POPUP;
        SetWindowLongPtrW(hwnd,GWL_STYLE,style);
        setFrameStyle(true);
        auto r=info.rcMonitor;
        if(!SetWindowPos(hwnd,HWND_TOP,r.left,r.top,r.right-r.left,r.bottom-r.top,flags)){
            fullscreen(false);return;
        }
    }else{
        immersive=false;
        together.enteredFullscreen=false;
        if(!coverLyrics){stage.reveal.jump(0);stage.panel.jump(0);}
        SetWindowLongPtrW(hwnd,GWL_STYLE,beforeStyle);
        setFrameStyle(false);
        SetWindowPlacement(hwnd,&beforeFull);
        SetWindowPos(hwnd,nullptr,0,0,0,0,flags|SWP_NOZORDER|SWP_NOMOVE|SWP_NOSIZE);
    }
    cachedFrame=false;
    request();
}
LRESULT App::handle(UINT msg,WPARAM w,LPARAM l){
    if((msg>=WM_MOUSEFIRST&&msg<=WM_MOUSELAST)||(msg>=WM_KEYFIRST&&msg<=WM_KEYLAST)||
       (msg>=WM_POINTERUPDATE&&msg<=WM_POINTERUP)||msg==Accessibility::command)
        lastInteraction=now();
    switch(msg){
    case WM_SYSCOMMAND:
        // Bare Alt after a wheel gesture would enter the modal menu loop.
        // Keep explicit system commands, including Alt+Space and Alt+F4.
        if((w&0xfff0)==SC_KEYMENU&&l==0)return 0;
        break;
    case WM_NCCALCSIZE:
        if(w){
            if(!immersive&&IsZoomed(hwnd)){
                auto params=reinterpret_cast<NCCALCSIZE_PARAMS*>(l);
                MONITORINFO info{sizeof(info)};GetMonitorInfoW(MonitorFromWindow(hwnd,MONITOR_DEFAULTTONEAREST),&info);
                params->rgrc[0]=info.rcWork;
            }
            return 0;
        }
        return 0;
    case WM_SHOWWINDOW:if(!w)closePreview(true);request();break;
    case WM_ACTIVATEAPP:if(!w&&initialized){pausePulse();cancelContact();}break;
    case WM_KILLFOCUS:pausePulse();compareMix(false);break;
    case WM_GETMINMAXINFO:{
        if(immersive)return 0;
        auto mm=reinterpret_cast<MINMAXINFO*>(l);mm->ptMinTrackSize={LONG(620*scale),LONG(565*scale)};return 0;
    }
    case WM_NCHITTEST:{
        if(immersive)return HTCLIENT;
        POINT p{GET_X_LPARAM(l),GET_Y_LPARAM(l)};ScreenToClient(hwnd,&p);
        float x=p.x/scale,y=p.y/scale;
        if(initialized&&!IsZoomed(hwnd)){
            bool left=x<6,right=x>canvas.w()-6,top=y<6,bottom=y>canvas.h()-6;
            if(bottom&&pages.grip.has(x,y)){
                if(auto target=at(x,y);target&&target->action.type==A::Overview)return HTCLIENT;
            }
            if(top)return left?HTTOPLEFT:right?HTTOPRIGHT:HTTOP;
            if(bottom)return left?HTBOTTOMLEFT:right?HTBOTTOMRIGHT:HTBOTTOM;
            if(left||right)return left?HTLEFT:HTRIGHT;
        }
        if(pulse.active()||dialog()==Dialog::Together)return y<55&&!at(x,y)?HTCAPTION:HTCLIENT;
        if(coverLyrics&&!modal&&!shade.active&&!pages.active()){
            // Keep a small draggable top edge for the window. Do not reserve
            // a single layout pixel for it, and never intercept the tray.
            if(y<32&&!upNext.open&&!stage.tools)return HTCAPTION;
            return HTCLIENT;
        }
        if(y<71&&!modal&&!shade.active&&!pages.active()&&!at(x,y))return HTCAPTION;
        return HTCLIENT;
    }
    case WM_NCMOUSEMOVE:
        if(coverLyrics&&w==HTCAPTION)showStageControls();
        break;
    case WM_SETCURSOR:if(LOWORD(l)==HTCLIENT){
        if(pulse.live()){
            POINT pt{};
            if(GetCursorPos(&pt)&&ScreenToClient(hwnd,&pt)&&pulseBounds().has(pt.x/scale,pt.y/scale)){
                SetCursor(nullptr);
                return TRUE;
            }
        }
        if(!pulse.active()&&coverLyrics&&stage.controls.unit()<.01f){SetCursor(nullptr);return TRUE;}
        auto n=at(mx,my);
        bool grip=drag.active||(n&&n->action.type==A::Reorder);
        SetCursor(LoadCursorW(nullptr,grip?IDC_SIZEALL:!n?IDC_ARROW:n->edit?IDC_IBEAM:IDC_HAND));return TRUE;
    }break;
    case WM_ERASEBKGND:return TRUE;
    case WM_PAINT:{
        PAINTSTRUCT ps{};BeginPaint(hwnd,&ps);EndPaint(hwnd,&ps);canvas.occluded=false;request();return 0;
    }
    case WM_WTSSESSION_CHANGE:
        if(w==WTS_SESSION_UNLOCK&&initialized&&loaded){
            if(IsIconic(hwnd))resumePending=true;
            else arriveHome();
        }
        return 0;
    case WM_SIZE:
        if(sidebar.active){cancelGesture();sidebar={};}
        if(initialized&&w==SIZE_MINIMIZED){pausePulse();resumePending=true;}
        if(initialized&&w!=SIZE_MINIMIZED){
            if(resumePending){resumePending=false;arriveHome();}
            canvas.occluded=false;
            together.discardSurfaces();
            try{canvas.resize(LOWORD(l),HIWORD(l),96*scale);}
            catch(...){
                resetGraphics();
            }
            request();
        }return 0;
    case WM_DPICHANGED:case WM_DISPLAYCHANGE:{
        if(msg==WM_DPICHANGED)scale=HIWORD(w)/96.f;
        canvas.occluded=false;
        auto rect=msg==WM_DPICHANGED?reinterpret_cast<RECT*>(l):nullptr;
        MONITORINFO monitor{sizeof(monitor)};
        if(immersive&&GetMonitorInfoW(MonitorFromWindow(hwnd,MONITOR_DEFAULTTONEAREST),&monitor))
            rect=&monitor.rcMonitor;
        if(rect)SetWindowPos(hwnd,nullptr,rect->left,rect->top,rect->right-rect->left,rect->bottom-rect->top,
            SWP_NOZORDER|SWP_NOACTIVATE);
        request();return 0;
    }
    case WM_SETTINGCHANGE:if(initialized){scrollSettings();updateTheme();}return 0;
    case Canvas::occlusionMessage:canvas.occluded=false;request();return 0;
    case WM_GETOBJECT:if(automation&&LONG(l)==-25){
        auto result=automation->get(w,l);automation->sync(*this,scale);return result;
    }break;
    case Accessibility::command:
        if(automation){
            // Invoking a button through Narrator does not send a mouse or
            // keyboard message. Give those actions the same idle grace period.
            showStageControls();
            automation->apply(*this,w,l);
        }
        return 0;
    case WM_DROPFILES:{
        auto drop=reinterpret_cast<HDROP>(w);Paths paths;
        UINT count=DragQueryFileW(drop,0xffffffff,nullptr,0);
        for(UINT i=0;i<count;i++){
            Str path(DragQueryFileW(drop,i,nullptr,0)+1,0);
            path.resize(DragQueryFileW(drop,i,path.data(),UINT(path.size())));paths.emplace_back(path);
        }
        DragFinish(drop);scan(std::move(paths),false);return 0;
    }
    case WM_CANCELMODE:cancelContact();return 0;
    case WM_CAPTURECHANGED:
        cancelMixDrag();compareMix(false);
        if(!touching&&(peek.held||dwell.hold))closePreview();
        if(!touching){cancelGesture();scrub=-1;}
        textDragging=false;
        if(scroll.phase()==ScrollMotion::Mode::Thumb)scroll.release();
        pressed=0;request();return 0;
    case WM_POINTERDOWN:case WM_POINTERUPDATE:case WM_POINTERUP:case WM_POINTERCAPTURECHANGED:{
        if(pulse.active())break;
        POINTER_INPUT_TYPE type{};
        if(touchId==GET_POINTERID_WPARAM(w)||(GetPointerType(GET_POINTERID_WPARAM(w),&type)&&(type==PT_TOUCH||type==PT_PEN))){
            touchInput(msg,w,l);return 0;
        }
        break;
    }
    case WM_LBUTTONDOWN:case WM_LBUTTONUP:case WM_RBUTTONUP:case WM_MOUSEMOVE:case WM_MOUSELEAVE:case WM_LBUTTONDBLCLK:{
        if(pulse.active()){
            pointer(msg==WM_LBUTTONDBLCLK?WM_LBUTTONDOWN:msg,GET_X_LPARAM(l)/scale,GET_Y_LPARAM(l)/scale);
            if(msg==WM_MOUSEMOVE&&pulse.synced&&pulse.phase==Phase::Running&&pulse.session.holding>=0)
                pulse.session.update(pulse.chart,pulseTime(pulseEventWall()),pulsePointer());
            return 0;
        }
        if(touching||(GetMessageExtraInfo()&0xffffff00)==0xff515700)return 0;
        if(msg==WM_MOUSEMOVE&&pressed){
            // A captured slider owns this motion. Avoid starting an artwork
            // preview, hover animation or sheet gesture under the pointer.
            if(auto held=byKey(pressed);held&&held->range){
                pointer(msg,GET_X_LPARAM(l)/scale,GET_Y_LPARAM(l)/scale);return 0;
            }
        }
        if(msg==WM_MOUSELEAVE&&mixDrag.held&&!mixDrag.changed)cancelMixDrag();
        if(msg==WM_LBUTTONDOWN)inputStamp=now();
        if(msg!=WM_MOUSELEAVE)showStageControls();
        if(msg!=WM_MOUSELEAVE&&directGesture(msg==WM_LBUTTONDBLCLK?WM_LBUTTONDOWN:msg,
            GET_X_LPARAM(l)/scale,GET_Y_LPARAM(l)/scale))return 0;
        if(msg==WM_LBUTTONDOWN&&modal&&!popup.has(GET_X_LPARAM(l)/scale,GET_Y_LPARAM(l)/scale)){hide(true);return 0;}
        if(msg==WM_MOUSEMOVE||msg==WM_MOUSELEAVE){
            if(!immersive&&!coverLyrics)islandPointer(GET_X_LPARAM(l)/scale,GET_Y_LPARAM(l)/scale,msg==WM_MOUSELEAVE);
            if(!reduce&&msg==WM_MOUSEMOVE){
                auto n=at(GET_X_LPARAM(l)/scale,GET_Y_LPARAM(l)/scale);
                if(n&&(n->artwork.w>0||n->action.type==A::Mix||n->action.type==A::Daily))request();
            }
        }
        if(fieldPointer(msg,GET_X_LPARAM(l)/scale,GET_Y_LPARAM(l)/scale))return 0;
        // Dismissing a child outside the preview must not also start the
        // parent's leave timer from the same button-up.
        bool previewRelease=msg==WM_LBUTTONUP&&!modal;
        pointer(msg==WM_LBUTTONDBLCLK?WM_LBUTTONDOWN:msg,GET_X_LPARAM(l)/scale,GET_Y_LPARAM(l)/scale);
        if(msg==WM_LBUTTONDOWN&&pressed)previewPointer(mx,my,true);
        if(msg==WM_MOUSEMOVE||msg==WM_MOUSELEAVE||(previewRelease&&peek.shown()))previewPointer(mx,my);
        return 0;
    }
    case WM_MOUSEWHEEL:case WM_MOUSEHWHEEL:{
        if(pulse.active())return 0;
        showStageControls();
        POINT p{GET_X_LPARAM(l),GET_Y_LPARAM(l)};ScreenToClient(hwnd,&p);
        mx=p.x/scale;my=p.y/scale;
        INPUT_MESSAGE_SOURCE origin{};GetCurrentInputMessageSource(&origin);
        int delta=GET_WHEEL_DELTA_WPARAM(w);
        bool fine=origin.deviceType==IMDT_TOUCHPAD||delta%WHEEL_DELTA!=0;
        bool sideways=msg==WM_MOUSEHWHEEL||(GET_KEYSTATE_WPARAM(w)&MK_SHIFT);
        if(sideways&&msg==WM_MOUSEWHEEL)delta=-delta;
        wheel(delta,fine,sideways);return 0;
    }
    case WM_XBUTTONUP:
        if(GET_XBUTTON_WPARAM(w)==XBUTTON1){if(pulse.active())pulseKey(VK_ESCAPE,true,false);else back();}
        return TRUE;
    case NativeEdit::command:
        if(editor.bound()&&!editor.composing()){
            inputStamp=now();key(UINT(w),LOWORD(l)!=0,HIWORD(l)!=0);
        }
        return 0;
    case WM_COMMAND:
        if(editor.bound()&&HWND(l)==editor.handle()&&HIWORD(w)==EN_CHANGE)editor.update(true);
        return 0;
    case WM_NOTIFY:
        if(editor.bound()&&l&&reinterpret_cast<NMHDR*>(l)->hwndFrom==editor.handle())editor.update(false);
        return 0;

    case WM_KEYUP:
        if(w==VK_SPACE)compareMix(false);
        if(pulse.active()){pulseKey(UINT(w),false,false);return 0;}
        break;
    case WM_KEYDOWN:
        if(pulse.active()){pulseKey(UINT(w),true,(l&(1u<<30))!=0);return 0;}
        if(w==VK_SPACE&&!editor.bound())if(auto n=byKey(focus);n&&n->action.type==A::Compare){compareMix(true);return 0;}
        if((w==VK_F11||w=='L'||(w=='T'&&GetKeyState(VK_CONTROL)<0))&&(l&(1u<<30)))return 0;
        showStageControls();
        inputStamp=now();key(UINT(w),GetKeyState(VK_CONTROL)<0,GetKeyState(VK_SHIFT)<0);return 0;
    case WM_CHAR:
        if(editor.bound())SendMessageW(editor.handle(),msg,w,l);
        else if(w==L'?'&&!pulse.active()&&!(l&(1u<<30)))key(VK_F1,false,false);
        return 0;
    case WM_APPCOMMAND:{
        int command=GET_APPCOMMAND_LPARAM(l);
        if(together.guest()&&!pulse.active()&&command>=APPCOMMAND_MEDIA_NEXTTRACK&&command<=APPCOMMAND_MEDIA_PLAY_PAUSE){
            if(command==APPCOMMAND_MEDIA_PLAY_PAUSE)play();
            else if(command==APPCOMMAND_MEDIA_PREVIOUSTRACK)roomCommand(lan::Command::Previous);
            else if(command==APPCOMMAND_MEDIA_NEXTTRACK)roomCommand(lan::Command::Next);
            else roomCommand(lan::Command::Pause);
            return TRUE;
        }
        if(pulse.active()&&command>=APPCOMMAND_MEDIA_NEXTTRACK&&command<=APPCOMMAND_MEDIA_PLAY_PAUSE){
            if(command==APPCOMMAND_MEDIA_PLAY_PAUSE)pulseAction(A::PulsePause);
            else pausePulse();
            return TRUE;
        }
        if(command==APPCOMMAND_MEDIA_PLAY_PAUSE)play();
        else if(command==APPCOMMAND_MEDIA_PREVIOUSTRACK)skip(-1);
        else if(command==APPCOMMAND_MEDIA_NEXTTRACK)skip(1);
        else break;
        return TRUE;
    }
    case WM_TIMER:
        switch(w){
        case 2:case 6:case 7:case 11:case 12:case 13:KillTimer(hwnd,w);request();break;
        case 3:if(playing&&reduce&&!IsIconic(hwnd))request();else if(!playing||!reduce)KillTimer(hwnd,3);break;
        case 4:
            KillTimer(hwnd,4);
            if(pulse.active()){pausePulse();pulse.resumeMusic=false;}
            if(playing)play();stopAt=0;showToast(L"Sleep timer ended");break;
        case 5:request();if(!loaded&&now()-metrics.start>5)PostMessageW(hwnd,WM_CLOSE,0,0);break;
        case 8:PostMessageW(hwnd,WM_CLOSE,0,0);break;
        case 9:validateScenario();break;
        case 14:KillTimer(hwnd,14);suggestMusic();break;
        case 15:KillTimer(hwnd,15);previewTimer();break;
        case recoveryTimer:recoverPlayback();break;
        case primeTimer:releasePrime();break;
        case roomTimer:roomTick();break;
        case 10:if(!editor.bound())KillTimer(hwnd,10);
            else if(!IsIconic(hwnd)&&GetFocus()==editor.handle()&&editor.lo==editor.hi){blink=!blink;request();}
            break;
        }
        return 0;
    case dispatchMessage:drain();return 0;
    case Audio::started:
        if(audio&&w==audio->generation&&Id(l)==current&&recordPlay){recordPlay=false;markPlayed();}
        return 0;
    case Audio::ready:
        if(audio&&w==audio->generation){
            if(primedGeneration==w)return 0;
            if(pulse.active()){pulse.prepared=true;request();return 0;}
            if(audio->duration>0){length=audio->duration;if(active())active()->duration=length;}
            if(lyricsNeedLength&&active()&&active()->music()&&active()->duration>0)lookupMusicLyrics(*active());
            mediaUpdate();request();
        }return 0;
    case Audio::failed:
        if(audio&&w==audio->generation){
            if(primedGeneration==w){releasePrime();return 0;}
            if(pulse.active())endPulse(true);
            else playbackFailed(HRESULT(l));
        }
        return 0;
    case Audio::changed:
        if(audio&&w==audio->generation&&song(Id(l))){
            if(!playback.advance(Id(l))){skip(1,true);return 0;}
            cancelRecovery();
            previousCover=current;trackDirection=1;
            leaveMix();mixState=audio->promoted();mixUndo.reset();
            current=Id(l);position=audio->position;recordPlay=false;playbackProblem.clear();
            switched(true);request();
        }return 0;
    case Audio::finished:
        if(audio&&w==audio->generation){
            if(pulse.active())endPulse(false);
            else skip(1,true);
        }
        return 0;
    case mediaMessage:
        if(together.guest()&&!pulse.active()){
            if(w==1)roomCommand(lan::Command::Play);
            else if(w==2||w==5)roomCommand(lan::Command::Pause);
            else if(w==3||w==4)roomCommand(w==3?lan::Command::Next:lan::Command::Previous);
            else if(w==6)seek(l/1000.);
            return 0;
        }
        if(pulse.active()){
            if(w==1&&pulse.phase==Phase::Paused)pulseAction(A::PulsePause);
            else if(w==2||w==5)pausePulse();
            return 0;
        }
        if((w==1&&!playing&&!playPending)||(w==2&&(playing||playPending)))play();
        if(w==3||w==4)skip(w==3?1:-1);
        if(w==5){if(playing||playPending)play();releasePrime();leaveMix();mixState=initialMix(current);mixUndo.reset();audio->stop();readyToPlay=false;position=0;mediaUpdate();request();}
        if(w==6)seek(l/1000.);
        return 0;
    case WM_ENDSESSION:if(w)shutdown();return 0;
    case WM_CLOSE:shutdown();DestroyWindow(hwnd);return 0;
    case WM_DESTROY:PostQuitMessage(0);return 0;
    }
    return DefWindowProcW(hwnd,msg,w,l);
}
}
