// SPDX-License-Identifier: GPL-3.0-only
// UI-thread only. The two images are our own render targets. No screen grab,
// shell hooks or frame transport. All geometry below is in physical pixels.
struct App::DesktopLaunch {
    static constexpr UINT_PTR timeout=0x6d21;
    HWND owner{},window{},foregroundAtClick{};
    static void raisePlayer(HWND player){
        if(!IsWindowVisible(player)||IsIconic(player))return;
        constexpr UINT flags=SWP_NOSIZE|SWP_NOMOVE|SWP_NOOWNERZORDER;
        // Explorer forwards the click over IPC. It does not always grant
        // activation to the receiving process. Keep visibility and keyboard
        // focus separate and never leave the player permanently on top.
        SetWindowPos(player,HWND_TOP,0,0,0,0,flags);
        if(GetForegroundWindow()==player||SetForegroundWindow(player))return;
        if(GetWindowLongPtrW(player,GWL_EXSTYLE)&WS_EX_TOPMOST)return;
        if(SetWindowPos(player,HWND_TOPMOST,0,0,0,0,flags|SWP_NOACTIVATE)){
            if(!SetWindowPos(player,HWND_NOTOPMOST,0,0,0,0,flags|SWP_NOACTIVATE))
                SetWindowPos(player,HWND_NOTOPMOST,0,0,0,0,flags);
        }
    }
    void reveal(){
        if(!cloaked)return;
        BOOL off=FALSE;
        if(SUCCEEDED(DwmSetWindowAttribute(owner,DWMWA_CLOAK,&off,sizeof(off))))cloaked=false;
    }
    void handoff(){
        reveal();
        // Do not take focus back if the user switched to another app
        // during the flight. The animation layer is still visible here.
        auto front=GetForegroundWindow();
        if(!front||front==foregroundAtClick||front==owner)raisePlayer(owner);
    }
    taskbar::Anchor source{};
    RECT viewport{};
    Rect origin{},destination{},player{},sheetCrop{};
    std::array<Rect,6> from{},to{};
    bool cloaked{},disableTransitions{};
    double started{};
    ComPtr<ID2D1Bitmap1> sheet,frame,target;
    ComPtr<ID2D1DeviceContext> dc;
    ComPtr<ID2D1BitmapBrush> sheetBrush,frameBrush;
    ComPtr<IDXGISwapChain1> swap;
    ComPtr<IDCompositionDevice> composition;
    ComPtr<IDCompositionTarget> root;
    ComPtr<IDCompositionVisual> visual;
    ~DesktopLaunch(){
        if(owner){
            KillTimer(owner,timeout);
            BOOL off=FALSE;
            if(cloaked)DwmSetWindowAttribute(owner,DWMWA_CLOAK,&off,sizeof(off));
            if(disableTransitions)DwmSetWindowAttribute(owner,DWMWA_TRANSITIONS_FORCEDISABLED,&off,sizeof(off));
        }
        if(window)DestroyWindow(window);
    }
    static Rect pixels(Rect r,float dpi){return {r.x*dpi,r.y*dpi,r.w*dpi,r.h*dpi};}
    static Rect box(RECT r){return {float(r.left),float(r.top),float(r.right-r.left),float(r.bottom-r.top)};}
    static float ease(float time,float delay,float stop){
        float u=std::clamp((time-delay)/(stop-delay),0.f,1.f);
        float v=1-u;
        return 1-v*v*v*(1+3*u);
    }
    static Rect project(Rect part,Rect base,Rect dest){
        return {dest.x+(part.x-base.x)*dest.w/base.w,dest.y+(part.y-base.y)*dest.h/base.h,
                part.w*dest.w/base.w,part.h*dest.h/base.h};
    }
    void start(App& a){
        auto pane=a.taskbarPanel.get();
        bool hover=pane&&pane->mounted&&!pane->dead&&pane->reveal.unit()>.45f;
        source=hover?pane->anchor:a.taskbarPlayer.anchor(true);
        if(!source.dpi||IsRectEmpty(&source.bounds))throw std::runtime_error("No taskbar geometry");
        origin=box(source.bounds);
        if(hover){
            float p=pane->reveal.unit();
            auto region=box(pane->edge.bounds);
            auto surface=region.move(pane->edge.dx(p)*pane->scale,pane->edge.dy(p)*pane->scale);
            origin=surface.intersect(region);
            sheet=pane->surface.bitmap;
            if(sheet){
                auto size=sheet->GetSize();
                sheetCrop=project(origin,surface,{0,0,size.width,size.height});
            }
            for(size_t i=0;i<from.size();++i)
                from[i]=pixels(pane->parts[i],pane->scale).move(surface.x-origin.x,surface.y-origin.y);
        }
        owner=a.hwnd;
        foregroundAtClick=GetForegroundWindow();
        if(!SetTimer(owner,timeout,1200,nullptr))throw std::runtime_error("Launch timeout unavailable");
        if(!IsWindowVisible(owner)||IsIconic(owner)){
            BOOL yes=TRUE;
            disableTransitions=SUCCEEDED(DwmSetWindowAttribute(owner,DWMWA_TRANSITIONS_FORCEDISABLED,&yes,sizeof(yes)));
            cloaked=SUCCEEDED(DwmSetWindowAttribute(owner,DWMWA_CLOAK,&yes,sizeof(yes)));
        }
    }
    void prepare(App& a,bool test){
        POINT pos{};
        if(!test&&!ClientToScreen(a.hwnd,&pos))throw std::runtime_error("No desktop target");
        Rect client{0,0,a.canvas.w(),a.canvas.h()};
        destination=pixels(client,a.scale).move(float(pos.x),float(pos.y));
        if(destination.w<1||destination.h<1)throw std::runtime_error("No desktop surface");
        viewport={LONG(std::floor(std::min(origin.x,destination.x))),LONG(std::floor(std::min(origin.y,destination.y))),
                  LONG(std::ceil(std::max(origin.r(),destination.r()))),LONG(std::ceil(std::max(origin.b(),destination.b())))};
        LONG width=viewport.right-viewport.left,height=viewport.bottom-viewport.top;
        if(width<=0||height<=0||int64_t(width)*height>12582912)throw std::runtime_error("Large desktop span");
        origin=origin.move(-float(viewport.left),-float(viewport.top));
        destination=destination.move(-float(viewport.left),-float(viewport.top));
        player=pixels(a.playerRect.intersect(client),a.scale);
        if(player.w<1||player.h<1)player={0,0,destination.w,destination.h};
        for(size_t i=0;i<to.size();++i)to[i]=pixels(a.launchParts[i].intersect(client),a.scale);
        auto ratio=source.dpi/96.f;
        float w=origin.w/ratio,h=origin.h/ratio;
        taskbar::Controls controls(w,h,source.vertical);
        auto gap=(std::min(w,h)-controls.edge)*.5f;
        if(!sheet)from[0]=pixels({controls.vertical?gap:controls.lead,controls.vertical?controls.lead:gap,controls.edge,controls.edge},ratio);
        for(unsigned i=0;!sheet&&i<taskbar::Parts;++i){
            auto r=controls.placement(i,w,h,a.active()&&!a.active()->artist.empty());
            from[i+1]=pixels({r.x,r.y,r.w,r.h},ratio);
        }
        auto device=a.canvas.nativeDevice();
        auto context=a.canvas.context();
        ComPtr<ID2D1Device> d2;context->GetDevice(&d2);
        check(d2->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE,&dc));
        // One GPU copy. The main window continues to lay out at its final
        // size instead of crossing responsive breakpoints on every frame.
        ComPtr<ID2D1Image> image;context->GetTarget(&image);
        ComPtr<ID2D1Bitmap1> backBuffer;check(image.As(&backBuffer));
        check(context->Flush());
        auto props=D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,backBuffer->GetPixelFormat(),96,96);
        check(dc->CreateBitmap(backBuffer->GetPixelSize(),nullptr,0,&props,&frame));
        check(frame->CopyFromBitmap(nullptr,backBuffer.Get(),nullptr));
        window=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_TRANSPARENT|WS_EX_NOACTIVATE|WS_EX_NOREDIRECTIONBITMAP,
            L"STATIC",L"",WS_POPUP,viewport.left,viewport.top,width,height,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
        if(!window)throw std::runtime_error("No composition window");
        ComPtr<IDXGIDevice> dx;check(device->QueryInterface(IID_PPV_ARGS(&dx)));
        ComPtr<IDXGIAdapter> adapter;check(dx->GetAdapter(&adapter));
        ComPtr<IDXGIFactory2> factory;check(adapter->GetParent(IID_PPV_ARGS(&factory)));
        DXGI_SWAP_CHAIN_DESC1 desc{};
        desc.Width=width;desc.Height=height;desc.Format=DXGI_FORMAT_B8G8R8A8_UNORM;
        desc.SampleDesc.Count=1;desc.BufferUsage=DXGI_USAGE_RENDER_TARGET_OUTPUT;desc.BufferCount=2;
        desc.Scaling=DXGI_SCALING_STRETCH;desc.SwapEffect=DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
        desc.AlphaMode=DXGI_ALPHA_MODE_PREMULTIPLIED;
        check(factory->CreateSwapChainForComposition(device,&desc,nullptr,&swap));
        check(DCompositionCreateDevice(dx.Get(),IID_PPV_ARGS(&composition)));
        check(composition->CreateTargetForHwnd(window,TRUE,&root));
        check(composition->CreateVisual(&visual));check(visual->SetContent(swap.Get()));
        check(root->SetRoot(visual.Get()));check(composition->Commit());
        ComPtr<IDXGISurface> buffer;check(swap->GetBuffer(0,IID_PPV_ARGS(&buffer)));
        props=D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET|D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
            D2D1::PixelFormat(desc.Format,D2D1_ALPHA_MODE_PREMULTIPLIED),96,96);
        check(dc->CreateBitmapFromDxgiSurface(buffer.Get(),&props,&target));
        dc->SetTarget(target.Get());
        started=now();
    }
    void tile(ID2D1Bitmap1* bitmap,Rect crop,Rect r,float radius,float alpha){
        if(alpha<=.001f||crop.w<1||crop.h<1||r.w<1||r.h<1)return;
        auto& brush=bitmap==sheet.Get()?sheetBrush:frameBrush;
        if(!brush)check(dc->CreateBitmapBrush(bitmap,brush.GetAddressOf()));
        auto sx=r.w/crop.w,sy=r.h/crop.h;
        brush->SetTransform(D2D1::Matrix3x2F(sx,0,0,sy,r.x-crop.x*sx,r.y-crop.y*sy));
        brush->SetOpacity(alpha);
        dc->FillRoundedRectangle(D2D1::RoundedRect(r.raw(),radius,radius),brush.Get());
    }
    void draw(App& a,float t){
        const float density=a.scale;
        auto landing=player.move(destination.x,destination.y);
        auto fly=[&](Rect first,Rect last,float u){
            auto r=mix(first,last,u);
            float arc=4*u*(1-u)*std::min(54.f*density,.14f*std::hypot(first.cx()-last.cx(),first.cy()-last.cy()));
            if(source.vertical)r.x+=arc*(first.cx()<last.cx()?1:-1);
            else r.y+=arc*(first.cy()<last.cy()?1:-1);
            return r;
        };
        float rise=ease(t,0,.94f),spread=ease(t,.18f,1),lock=ease(t,.43f,.86f);
        auto pane=fly(origin,landing,rise);
        // Finish the aspect change before the surrounding page comes into
        // focus, keeping album art, typography and the dock on one grid.
        float uniform=std::min(pane.w/landing.w,pane.h/landing.h);
        pane=mix(pane,pane.center(landing.w*uniform,landing.h*uniform),ease(t,.12f,.52f));
        float radius=std::min({pane.w*.45f,pane.h*.45f,density*std::lerp(18.f,30.f,rise)});
        dc->BeginDraw();
        dc->Clear(D2D1::ColorF(0,0.f));
        {
            // Expand a crop out of the real destination pane. The rest of
            // the desktop unfolds around the shared player without stretching.
            Rect full{0,0,destination.w,destination.h};
            auto crop=mix(player,full,spread);
            auto desktop=project(crop,player,pane);
            tile(frame.Get(),crop,desktop,std::lerp(radius,8*density,spread),a.expanded?lock:ease(t,.18f,.65f));
        }
        float show=1-ease(t,.66f,.98f);
        // Extend a sliver of the actual pane's inner gutter. Its gradient
        // already matches the surface behind the lettering and controls.
        float inset=std::min(16*density,std::min(player.w,player.h)*.2f);
        Rect gutter{player.x+inset*.45f,player.y+inset,2,player.h-2*inset};
        tile(frame.Get(),gutter,pane,radius,show);
        if(sheet)tile(sheet.Get(),sheetCrop,pane,radius,1-ease(t,.03f,.35f));
        tile(frame.Get(),player,pane,radius,lock*show);
        if(lock<1){
            for(size_t i=0;i<to.size();++i){
                auto part=to[i];
                if(part.w<1||part.h<1)continue;
                auto start=from[i].move(origin.x,origin.y);
                float opacity=(1-lock)*(sheet?ease(t,.04f,.28f):1.f);
                if(start.w<=0||start.h<=0){
                    start=origin.center(1,1);opacity*=ease(t,.12f,.32f);
                }
                float delay=i==0?0.f:i<=2?.028f:.04f+(i-3)*.019f;
                auto path=fly(start,part.move(destination.x,destination.y),ease(t,delay,.88f+delay));
                auto r=mix(path,project(part,player,pane),ease(t,.19f,.54f));
                if(i==0&&t<.55f){
                    float size=std::min(r.w/part.w,r.h/part.h);
                    r=r.center(part.w*size,part.h*size);
                }
                else if(i<=2&&t<.55f){
                    float size=std::min(r.h/part.h,r.w/part.w);
                    r={r.x,r.cy()-part.h*size*.5f,part.w*size,part.h*size};
                }
                tile(frame.Get(),part,r,i?0:std::min(26*density,r.w*.19f),opacity);
            }
        }
        check(dc->EndDraw());
    }
};
void App::openFromTaskbar(bool expandPlayer){
    if(!desktopLaunch&&!reduce&&active()&&!cfg.hidden&&!guide.active){
        try{
            auto launch=std::make_shared<DesktopLaunch>();
            launch->start(*this);desktopLaunch=std::move(launch);
            launchParts={};
        }catch(...){desktopLaunch.reset();}
    }
    if(taskbarPanel)taskbarPanel->retire();
    if(expandPlayer&&active()){
        // The launch samples one frame. Lay out its final destination before
        // ShowWindow can synchronously invalidate the client.
        if(searchFocus)dismissSearch();
        coverLyrics=false;
        expanded=true;
        if(pendingTaskbarQueue)toggleUpNext(true);
        if(desktopLaunch){
            expand.jump(1);stage.reveal.jump(0);playerPull.jump(0);flying=0;
            upNext.lift.jump(upNext.open);
            panelLyrics.reveal.jump(0);
        }
    }
    showPlayer();
    if(!cfg.hidden&&(!desktopLaunch||!desktopLaunch->cloaked))
        DesktopLaunch::raisePlayer(hwnd);
}
void App::drawDesktopLaunch(){
    if(cfg.hidden&&cfg.preview&&!desktopLaunch){
        // Run the same GPU path on a hidden composition target for --snapshot.
        auto folder=cfg.snapshot.parent_path();
        for(bool vertical:{false,true}){
            DesktopLaunch probe;
            probe.source={vertical?RECT{-48,120,0,400}:RECT{674,720,954,768},96,vertical};
            probe.origin=DesktopLaunch::box(probe.source.bounds);
            probe.prepare(*this,true);
            for(int step:{0,20,40,60,80,100}){
                probe.draw(*this,step*.01f);
                ComPtr<ID3D11Texture2D> buffer;
                check(probe.swap->GetBuffer(0,IID_PPV_ARGS(&buffer)));
                captureTexture(canvas.nativeDevice(),buffer.Get(),folder/std::format(L"launch-{}-{}.png",
                    vertical?L"side":L"bottom",step),true);
            }
        }
        return;
    }
    auto launch=desktopLaunch;
    if(!launch)return;
    try{
        bool first=!launch->window;
        if(first)launch->prepare(*this,false);
        float t=float((now()-launch->started)/.48);
        if(t<1&&!reduce&&active()){
            launch->draw(*this,t);
            check(launch->swap->Present(0,0));
            if(first&&!SetWindowPos(launch->window,HWND_TOPMOST,0,0,0,0,
                SWP_NOACTIVATE|SWP_SHOWWINDOW|SWP_NOMOVE|SWP_NOSIZE))throw std::runtime_error("Launch presentation failed");
            return;
        }
    }catch(...){/* Always restore the real window on device loss or an unsupported compositor. */}
    if(launch==desktopLaunch&&!closing)launch->handoff();
    desktopLaunch.reset();
    request();
}
