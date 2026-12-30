// SPDX-License-Identifier: GPL-3.0-only
// The popup lives on the app UI thread. Only placement crosses from the pipe
// worker. Playback, texture caches, fonts and the player itself have one owner.
void captureTexture(ID3D11Device*,ID3D11Texture2D*,const fs::path&,bool);
struct App::TaskbarPanel final: UI {
    App& app;
    taskbar::Anchor anchor{};
    taskbar::Edge edge;
    enum : UINT_PTR { Dwell=81,Leave,FollowLyrics };
    Cadence pacing;
    bool dismissed{},over{},dead{},drawing{},mounted{},wakePending{};
    Spring reveal{};
    double stamp{};
    Canvas::Auxiliary surface;
    taskbar::DesktopBackdrop desktop;
    ComPtr<IDCompositionDevice> compositor;
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual> visual;
    ComPtr<IDXGISwapChain1> chain;
    ComPtr<ID2D1Bitmap1> output;
    ComPtr<ID2D1ImageBrush> playerBrush;
    ComPtr<IDWriteFactory> labelFonts;
    ComPtr<ID2D1SolidColorBrush> labelPen;
    taskbar::Label titleLabel,artistLabel;
    ID3D11Device* device{};
    UpNext queue;
    PanelLyricView lines;
    std::array<Rect,6> parts{};
    unsigned lyricRevision{};
    RowMotion rows;
    Rect bounds{},art{};
    Spring side{1},expandedSize{},lyricsStage{},swipe{},volumeHover{},volumeLevel{},wave{},coverIn{1};
    Id flyingId{},track{},previous{};
    int previewKey{};
    bool full{},coverMode{},record{},queueDrag{};
    float dragLift{};
    bool coverDrag{};
    double seekPreview=-1;
    explicit TaskbarPanel(App& owner):app(owner){
        lines.reveal.jump(app.panelLyrics.enabled);
        queue.open=app.upNext.open||app.pendingTaskbarQueue;
        queue.lift.jump(queue.open);queue.recenter=queue.open;
        volumeLevel.jump(app.muted?0:app.volume);
    }
    ~TaskbarPanel()override{
        resetMini();
        desktop.clear();
        dead=true;
        if(hwnd)DestroyWindow(hwnd);
    }
    bool acceptsFocus()const override{return false;}
    static LRESULT CALLBACK procedure(HWND window,UINT msg,WPARAM w,LPARAM l)noexcept{
        if(msg==WM_NCCREATE){
            auto self=static_cast<TaskbarPanel*>(reinterpret_cast<CREATESTRUCTW*>(l)->lpCreateParams);
            self->hwnd=window;
            SetWindowLongPtrW(window,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(self));
        }
        auto self=reinterpret_cast<TaskbarPanel*>(GetWindowLongPtrW(window,GWLP_USERDATA));
        if(self&&!self->dead)try{return self->event(msg,w,l);}catch(...){self->retire();return 0;}
        return DefWindowProcW(window,msg,w,l);
    }
    bool create(){
        WNDCLASSW wc{};wc.hInstance=GetModuleHandleW(nullptr);
        wc.lpfnWndProc=procedure;wc.lpszClassName=L"YadaMusic.NowPlaying.Edge";
        wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);
        if(!RegisterClassW(&wc)&&GetLastError()!=ERROR_CLASS_ALREADY_EXISTS)return false;
        return CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE|WS_EX_NOREDIRECTIONBITMAP,
            wc.lpszClassName,L"YadaMusic Now playing",WS_POPUP,0,0,0,0,nullptr,nullptr,wc.hInstance,this)!=nullptr;
    }
    void collapse(){
        // Once the closing spring starts it owns the rest of this flight.
        // Dwell, pointer tracking and synthetic mouse moves cannot reverse it.
        dismissed=true;
        KillTimer(hwnd,Dwell);KillTimer(hwnd,Leave);
        reveal.to(0);wake();
    }
    void retire(){
        if(dead)return;
        if(dismissed)app.taskbarHover.dismiss(app.taskbarPlayer.anchor());
        resetMini();
        dead=true;
        if(hwnd){
            if(GetCapture()==hwnd)ReleaseCapture();
            ShowWindow(hwnd,SW_HIDE);
        }
        PostMessageW(app.hwnd,taskbar::message,taskbar::Status,0);
    }
    void resetMini(){
        if(anchor.slot)app.taskbarPlayer.expand({});
    }
    bool cursorInside(POINT& pt)const{
        return mounted&&GetCursorPos(&pt)&&PtInRect(&edge.bounds,pt);
    }
    void checkLeave(){
        if(dismissed||!mounted||pressed||GetCapture()==hwnd)return;
        POINT pt{};
        if(cursorInside(pt)){
            // The pointer can outrun the moving image and then stop. A
            // stationary pointer need not generate a second WM_MOUSEMOVE.
            reveal.to(1);
            POINT local=pt;ScreenToClient(hwnd,&local);
            input(WM_MOUSEMOVE,local.x/scale-edge.dx(reveal.unit()),local.y/scale-edge.dy(reveal.unit()));
            return;
        }
        if(anchor.inside&&PtInRect(&anchor.bounds,pt))return;
        over=false;anchor.inside=false;collapse();
    }
    void enter(taskbar::Anchor next){
        if(dead)return;
        if(next.lost){retire();return;}
        if(dismissed)return;
        if(mounted&&next.inside&&(!EqualRect(&anchor.bounds,&next.bounds)||anchor.dpi!=next.dpi||
            anchor.vertical!=next.vertical)){
            MONITORINFO info{sizeof(info)};
            taskbar::Edge moved;
            if(!GetMonitorInfoW(MonitorFromRect(&next.bounds,MONITOR_DEFAULTTONEAREST),&info)||
               !moved.place(info.rcWork,next))return retire();
            if(moved.side!=edge.side||moved.width!=edge.width||moved.height!=edge.height||
               moved.density!=edge.density){
                mounted=false;over=false;ShowWindow(hwnd,SW_HIDE);releaseSurface();reveal.jump(0);
            }else{
                if(!EqualRect(&edge.bounds,&moved.bounds))
                    SetWindowPos(hwnd,nullptr,moved.bounds.left,moved.bounds.top,0,0,SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE);
                edge=moved;anchor=next;
            }
        }
        if(!next.inside){
            anchor.inside=false;KillTimer(hwnd,Dwell);
            if(!mounted)retire();
            else if(!pressed)SetTimer(hwnd,Leave,310,nullptr);
            return;
        }
        anchor=next;
        KillTimer(hwnd,Leave);
        if(mounted){reveal.to(1);wake();}
        else SetTimer(hwnd,Dwell,210,nullptr);
    }
    void wake(){wakePending=true;}
    bool queueWanted()const{return app.upNext.open||app.pendingTaskbarQueue;}
    void setQueue(bool show,bool publish){
        queue.open=show;
        queue.lift.to(show);
        if(show){queue.recenter=true;rows={};}
        if(!publish)return;
        // Keep one intent, but independent viewports, scroll bounds and springs.
        if(show&&!app.expanded&&!app.sidePlayer(app.dest.page)){
            app.pendingTaskbarQueue=true;
            app.request();
        }else app.toggleUpNext(show);
    }
    // The desktop backdrop is composed by Windows. A settled, paused
    // panel needs no polling, even when the main surface is in the tray.
    uint64_t paintedRevision{};
    bool animating{},wasPlaying{};
    float palettePosition{};
    bool scheduled()const{
        return mounted&&!dead&&!drawing&&(wakePending||animating||app.playing||wasPlaying||
            (!queueDrag&&queue.open!=queueWanted())||
            track!=app.current||lyricRevision!=app.lyricRevision||
            paintedRevision!=app.invalidation||palettePosition!=app.palette.unit());
    }
    HANDLE wait(){return pacing.wait(nullptr,scheduled(),!wakePending);}
    void drawIfReady()noexcept{
        if(scheduled()&&!wait())try{paint();}catch(...){retire();}
    }
    void releaseSurface(){
        desktop.clear();
        titleLabel={};artistLabel={};labelPen.Reset();
        playerBrush.Reset();output.Reset();target.Reset();visual.Reset();chain.Reset();compositor.Reset();
        surface={};device=nullptr;
    }
    void prepare(){
        auto& c=app.canvas;
        if(!app.initialized){
            c.init(app.hwnd,false);
            app.initialized=true;app.scale=c.dpi/96;app.updateTheme(true);
            app.metrics.accelerated=app.metrics.graphics=now()-app.metrics.start;
        }
        if(!c.nativeDevice()||!c.context()||c.starting())return;
        device=c.nativeDevice();
        if(!labelFonts)check(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),
            reinterpret_cast<IUnknown**>(labelFonts.GetAddressOf())));
        auto r=edge.bounds;
        surface.init(c,r.right-r.left,r.bottom-r.top,96*edge.density);
        ComPtr<IDXGIDevice> dx;check(device->QueryInterface(IID_PPV_ARGS(&dx)));
        ComPtr<IDXGIAdapter> adapter;check(dx->GetAdapter(&adapter));
        ComPtr<IDXGIFactory2> factory;check(adapter->GetParent(IID_PPV_ARGS(&factory)));
        DXGI_SWAP_CHAIN_DESC1 desc{};
        desc.Width=surface.width;desc.Height=surface.height;desc.Format=DXGI_FORMAT_B8G8R8A8_UNORM;
        desc.SampleDesc.Count=1;desc.BufferUsage=DXGI_USAGE_RENDER_TARGET_OUTPUT;desc.BufferCount=2;
        desc.Scaling=DXGI_SCALING_STRETCH;desc.SwapEffect=DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
        desc.AlphaMode=DXGI_ALPHA_MODE_PREMULTIPLIED;
        check(factory->CreateSwapChainForComposition(device,&desc,nullptr,&chain));
        if(c.solidMaterials||!desktop.attach(hwnd,chain.Get(),surface.width,surface.height)){
            check(DCompositionCreateDevice(dx.Get(),IID_PPV_ARGS(&compositor)));
            check(compositor->CreateTargetForHwnd(hwnd,TRUE,&target));
            check(compositor->CreateVisual(&visual));check(visual->SetContent(chain.Get()));
            check(target->SetRoot(visual.Get()));check(compositor->Commit());
        }
        ComPtr<IDXGISurface> buffer;check(chain->GetBuffer(0,IID_PPV_ARGS(&buffer)));
        auto props=D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET|D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
            D2D1::PixelFormat(desc.Format,D2D1_ALPHA_MODE_PREMULTIPLIED),surface.dpi,surface.dpi);
        check(c.context()->CreateBitmapFromDxgiSurface(buffer.Get(),&props,&output));
        scale=edge.density;
        bounds={edge.side==taskbar::Edge::Left?edge.padding:0,edge.side==taskbar::Edge::Top?edge.padding:0,
                edge.width-std::abs(edge.nx())*edge.padding,edge.height-std::abs(edge.ny())*edge.padding};
        // Extend the last texel of the real player through the fade. No extra
        // strip of a different background below Up next or alongside the art.
        D2D1_IMAGE_BRUSH_PROPERTIES brush{bounds.raw(),D2D1_EXTEND_MODE_CLAMP,
            D2D1_EXTEND_MODE_CLAMP,D2D1_INTERPOLATION_MODE_LINEAR};
        check(c.context()->CreateImageBrush(surface.bitmap.Get(),&brush,nullptr,&playerBrush));
        pacing.refresh(hwnd,true);
    }
    unsigned tries{};
    void open(){
        if(dead||dismissed||mounted)return;
        if(app.taskbarHover.menu||(GetAsyncKeyState(GetSystemMetrics(SM_SWAPBUTTON)?VK_LBUTTON:VK_RBUTTON)&0x8000)){
            app.taskbarHover.dismiss(app.taskbarPlayer.anchor());
            return retire();
        }
        POINT cursor{};
        MONITORINFO info{sizeof(info)};
        if(!anchor.inside||!app.active()||!GetCursorPos(&cursor)||!PtInRect(&anchor.bounds,cursor)||
           !GetMonitorInfoW(MonitorFromPoint(cursor,MONITOR_DEFAULTTONEAREST),&info)||!edge.place(info.rcWork,anchor))
            return retire();
        auto r=edge.bounds;
        if(!SetWindowPos(hwnd,HWND_TOPMOST,r.left,r.top,r.right-r.left,r.bottom-r.top,SWP_NOACTIVATE))return retire();
        prepare();
        if(!chain){
            if(++tries>14)return retire();
            SetTimer(hwnd,Dwell,100,nullptr);return;
        }
        mounted=true;
        app.ensurePanelLyrics();
        reveal.to(1);stamp=now()-1./pacing.frequency();
        paint();
        if(!dead)SetWindowPos(hwnd,HWND_TOPMOST,0,0,0,0,SWP_SHOWWINDOW|SWP_NOACTIVATE|SWP_NOMOVE|SWP_NOSIZE);
    }
    // Swap only transient layout/interaction state. The actual actions and
    // library always belong to the main player, even while it is in the tray.
    void exchange()noexcept{
        using std::swap;
        app.exchangeControls(*this);
        swap(app.panel,side);swap(app.expand,expandedSize);swap(app.expanded,full);
        swap(app.stage.reveal,lyricsStage);swap(app.coverLyrics,coverMode);
        swap(app.upNext,queue);swap(app.trayRows,rows);
        // Only geometry and gesture state belong to this surface. The
        // persisted enabled flag stays on the player throughout the draw.
        swap(static_cast<PanelLyricView&>(app.panelLyrics),lines);
        swap(app.launchParts,parts);
        swap(app.playerRect,bounds);swap(app.artRect,art);swap(app.artSwipe,swipe);
        swap(app.volumeWidth,volumeHover);swap(app.volumeFill,volumeLevel);
        swap(app.amplitude,wave);swap(app.nowArt,coverIn);
        swap(app.previousCover,previous);swap(app.reduce,reduce);
        swap(app.flying,flyingId);swap(app.peek.key,previewKey);
        swap(app.recordFrame,record);swap(app.scrub,seekPreview);
        app.renderingTaskbarPanel=!app.renderingTaskbarPanel;
    }
    size_t imageKey{};
    bool lifting{};
    taskbar::Lift mini{};
    void backdrop(){
        auto& c=app.canvas;
        if(c.solidMaterials)return;
        Rect paneBounds{0,0,c.w(),c.h()};
        auto& colors=app.theme;
        c.gradient(paneBounds,0,colors.player,colors.accent,true);
        if(imageKey)c.image(imageKey,paneBounds,0,desktop.target?.32f:.60f);
        c.glow({-paneBounds.w*.46f,-paneBounds.h*.02f,paneBounds.w*1.55f,paneBounds.h*.8f},colors.alt.alpha(.43f));
        c.glow({paneBounds.w*.16f,paneBounds.h*.42f,paneBounds.w*1.4f,paneBounds.h*.65f},colors.accent.alpha(.44f));
        Lens lens{App::paneRadius,app.reduce?0.f:1.f,0,0,app.mx,app.my};
        lens.material=Lens::Material::Taskbar;
        c.glass(paneBounds,mix(colors.surface,colors.player,.34f).alpha(desktop.target?.56f:.82f),lens);
    }
    void renderPlayer(taskbar::Flight* transfer){
        auto& a=app;
        a.paintStart();
        if(track!=a.current){
            a.previousCover=track;
            track=a.current;a.panelLyrics.manualUntil=0;a.panelLyrics.scroll.reset();
            a.upNext.recenter=true;
            a.nowArt.jump(a.previousCover?std::abs(a.artSwipe.get()):1);
            a.artSwipe.jump(0);a.nowArt.to(1);a.scrub=-1;
        }
        if(lyricRevision!=a.lyricRevision||!a.panelLyrics.enabled){
            lyricRevision=a.lyricRevision;
            a.panelLyrics.manualUntil=0;
            if(a.panelLyrics.enabled)a.panelLyrics.scroll.reset();
        }
        a.tick(a.nowArt,{305,.89});
        if(!a.nowArt.active())a.previousCover=0;
        if(a.playing&&a.audio->current==a.current&&!a.together.guest()){
            a.position=a.audio->position.load();
            if(a.audio->duration>0)a.length=a.audio->duration;
        }
        if(a.together.guest()){
            a.position=a.together.status.music.position;
            if(a.playing)a.position+=std::clamp(a.clock-a.together.status.updated,0.,.6)*a.together.status.music.rate;
        }
        if(!IsWindowVisible(a.hwnd)||IsIconic(a.hwnd)||a.canvas.occluded){
            a.canvas.advancePanelFrame();
            a.theme=a.desired;
            a.advanceLyricClock();
        }
        if(a.recordFrame)a.recordFrame=false;
        a.amplitude.to(a.playing&&!a.reduce&&a.scrub<0);a.tick(a.amplitude,slowEffect);
        a.volumeFill.to(a.muted?0:a.volume);
        if(auto held=a.byKey(a.pressed);held&&held->action.type==A::Volume)a.volumeFill.jump(a.volumeFill.goal);
        else a.tick(a.volumeFill,effect);
        if(!queueDrag)a.tick(a.upNext.lift,{345,.89});
        if(!coverDrag)a.tick(a.artSwipe,{420,.91});
        a.moving|=a.upNext.list.advanceTo(a.clock);
        a.moving|=a.upNext.filters.advanceTo(a.clock);
        a.moving|=a.panelLyrics.scroll.advanceTo(a.clock);
        a.panelLyrics.reveal.to(a.panelLyrics.enabled);a.tick(a.panelLyrics.reveal,spatial);
        a.panelLyrics.bounds={};
        a.syncVideo();
        imageKey=a.current|0x8000000000000000ull;
        if(!a.canvas.imageSize(imageKey))imageKey=a.canvas.imageSize(a.current)?a.current:0;
        backdrop();
        lifting=imageKey&&!a.videoShowing()&&reveal.unit()<CoverFrame::landed&&a.panelLyrics.reveal.unit()<.05f;
        a.flying=lifting?a.current:0;
        const Rect r=a.playerRect;
        a.hitClip=r;
        a.player({0,r.b()-96,r.w,96},r,r,transfer);
        if(!transfer)a.paintEnd();
    }

    void sleeve(float p){
        auto b=anchor.bounds;
        float dpi=anchor.dpi/96.f;
        float w=(b.right-b.left)/dpi,h=(b.bottom-b.top)/dpi;
        taskbar::Controls compactBar(w,h,anchor.vertical);
        float gap=(std::min(w,h)-compactBar.edge)*.5f;
        float ox=(b.left-edge.bounds.left)/scale,oy=(b.top-edge.bounds.top)/scale;
        Rect from{ox+(compactBar.vertical?gap:compactBar.lead)*dpi/scale,oy+(compactBar.vertical?compactBar.lead:gap)*dpi/scale,
                  compactBar.edge*dpi/scale,compactBar.edge*dpi/scale};
        // Interpolate one physical image across two adjacent render targets.
        // Only the thin portion still inside the taskbar is drawn by the worker.
        float t=std::clamp(p/CoverFrame::landed,0.f,1.f);
        float size=std::lerp(from.w,art.w,t*t*(2-t));
        auto sleeveRect=mix(from,art,t).center(size,std::lerp(from.h,art.h,t*t*(2-t)));
        float curve=4*t*(1-t);
        sleeveRect=sleeveRect.move(edge.ny()*curve*18,edge.nx()*curve*18);
        // Keep the sleeve below the header as the bottom edge rises. Cap the
        // initial lag by travel distance so short panels still move forward.
        if(edge.side==taskbar::Edge::Bottom){
            float lag=std::clamp((from.cy()-art.cy())*.126f,0.f,70.f);
            sleeveRect.y+=lag*(1-std::exp(-7.6f*t))*(1-t)*(1-t);
        }
        if(!compactBar.vertical){
            sleeveRect.x=std::lerp(from.x,art.x,t)-curve*(1-t)*18;
        }
        // The sleeve is composed outside the moving panel. Meet the in-panel
        // artwork at its translated position, not its final screen position.
        auto follow=flow::smooth(std::clamp((t-.55f)/.45f,0.f,1.f));
        sleeveRect=sleeveRect.move(edge.dx(p)*follow,edge.dy(p)*follow);
        if(lifting){
            int x=std::lround((sleeveRect.x-ox)*scale),y=std::lround((sleeveRect.y-oy)*scale);
            int len=std::lround(sleeveRect.w*scale);
            if(x+len>0&&y+len>0&&x<b.right-b.left&&y<b.bottom-b.top){
                mini.x=x;mini.y=y;mini.size=float(len);
            }
            app.canvas.image(imageKey,sleeveRect,std::lerp(from.w*.2f,28.f,t));
        }
    }
    void movingControls(taskbar::Flight& transfer){
        // The overlay lives in window coordinates, outside the page edge fade.
        // Convert its input boxes back to the same coordinates as other controls.
        auto& a=app;
        auto t=a.active();
        float progress=transfer.travel(taskbar::Title);
        auto titleBox=transfer.move(taskbar::Title,transfer.title);
        auto artistBox=transfer.move(taskbar::Artist,transfer.artist);
        auto ink=a.theme.onTint;
        float alpha=transfer.bar.labels?1.f:std::clamp((transfer.p-.69f)/.27f,0.f,1.f);
        auto label=[&](unsigned part,const Str& value,Rect box,float compactSize,float expandedSize,Color color){
            if(box.w<=1||alpha<=0||value.empty())return;
            bool primary=part==taskbar::Title;
            if(mini.boxes[part].w>0){
                auto dc=a.canvas.context();
                const auto inkColor=D2D1::ColorF(color.r,color.g,color.b,alpha);
                if(!labelPen)check(dc->CreateSolidColorBrush(inkColor,&labelPen));
                else labelPen->SetColor(inkColor);
                auto& run=primary?titleLabel:artistLabel;
                run.draw(labelFonts.Get(),dc,value,box.raw(),compactSize,primary,false,labelPen.Get());
            }else{
                a.canvas.text(value,box,std::lerp(compactSize,expandedSize,progress),color.alpha(alpha),primary?760:520);
            }
        };
        bool flip=!t->artist.empty()&&a.extensions.artistFirst();
        label(taskbar::Title,flip?t->artist:t->title,titleBox,transfer.titleFont,transfer.font,ink);
        if(!transfer.two)alpha*=std::clamp((transfer.p-.69f)/.27f,0.f,1.f);
        label(taskbar::Artist,flip?t->title:t->artist,artistBox,transfer.artistFont,15.5f,mix(a.theme.sub,ink,.42f));
        auto start=a.visible.size();
        a.hitClip={0,0,edge.width,edge.height};
        a.transport(transfer.buttons,&transfer);
        auto x=edge.dx(transfer.p),y=edge.dy(transfer.p);
        for(size_t i=start;i<a.visible.size();++i){
            auto n=a.visible[i];
            n->bounds=n->bounds.move(-x,-y);
            n->unclipped=n->unclipped.move(-x,-y);
        }
        a.paintEnd();
    }
    void compose(taskbar::Flight* transfer){
        auto& c=app.canvas;
        auto dc=c.context();
        const float p=reveal.unit();
        const float x=edge.dx(p),y=edge.dy(p);
        const bool horizontal=edge.nx()!=0;
        const float fade=std::min(p*edge.extent(),edge.padding+12+76*(1-p));
        const float ax=edge.nx()>0?edge.width:0,ay=edge.ny()>0?edge.height:0;
        Rect mask{ax-edge.nx()*fade,ay-edge.ny()*fade,edge.nx()*fade,edge.ny()*fade};
        Rect page{x,y,edge.width,edge.height};
        // Round only the free corners. The edge mask remains fixed in screen
        // space while the actual player travels behind it from the taskbar.
        constexpr float r=App::paneRadius;
        groups::Corners corners{{r,r},{r,r}};
        if(edge.ny()>0)corners.bottom={0,0};
        if(edge.ny()<0)corners.top={0,0};
        if(edge.nx()>0)corners.top.trailing=corners.bottom.trailing=0;
        if(edge.nx()<0)corners.top.leading=corners.bottom.leading=0;
        dc->SetTarget(output.Get());dc->BeginDraw();dc->Clear(D2D1::ColorF(0,0.f));
        try{
            if(p>.0001f){
                c.fadeMask(mask,horizontal);
                c.mask(page,corners);
                playerBrush->SetTransform(D2D1::Matrix3x2F::Translation(x,y));
                dc->FillRectangle(page.raw(),playerBrush.Get());
                c.unmask();c.unmask();
            }
            sleeve(p);
            if(transfer){
                exchange();
                try{movingControls(*transfer);}catch(...){exchange();throw;}
                exchange();
            }
        }catch(...){dc->EndDraw();throw;}
        check(dc->EndDraw());
        if(anchor.slot)app.taskbarPlayer.expand(mini);
    }
    void paint(const fs::path* capture=nullptr){
        if(dead||!mounted||drawing)return;
        if(!app.active()||app.closing||device!=app.canvas.nativeDevice())return retire();
        auto currentTime=now();
        reduce=app.reduce;
        reveal.step(std::clamp(currentTime-stamp,.001,.035),reveal.goal?Token{318,.94}:Token{470,.99},reduce);
        stamp=currentTime;
        if(!capture&&!dismissed&&reveal.active()&&!pressed){
            POINT pt{};
            if(cursorInside(pt)){
                reveal.to(1);
                ScreenToClient(hwnd,&pt);
                input(WM_MOUSEMOVE,pt.x/scale-edge.dx(reveal.unit()),pt.y/scale-edge.dy(reveal.unit()));
            }
        }
        if(!capture&&reveal.goal==0&&reveal.unit()<=.0002f)return retire();
        auto& c=app.canvas;
        auto dc=c.context();
        D2D1_MATRIX_3X2_F transform;dc->GetTransform(&transform);
        if(!queueDrag&&queue.open!=queueWanted())setQueue(queueWanted(),false);
        drawing=true;surface.exchange(c);
        struct Restore {
            TaskbarPanel& fly;
            D2D1_MATRIX_3X2_F transform;
            ~Restore(){
                auto& c=fly.app.canvas;
                fly.surface.exchange(c);
                c.context()->SetTransform(transform);
                fly.drawing=false;
            }
        } restore{*this,transform};
        dc->SetTransform(D2D1::Matrix3x2F::Identity());
        dc->BeginDraw();
        auto tint=app.theme.panel;
        dc->Clear(D2D1::ColorF(tint.r,tint.g,tint.b,1));
        taskbar::Flight geometry(anchor,edge.bounds,edge.density,reveal.unit(),!app.active()->artist.empty(),mini);
        auto transfer=geometry.p<.9995f?&geometry:nullptr;
        exchange();
        try{renderPlayer(transfer);}catch(...){exchange();dc->EndDraw();throw;}
        exchange();
        check(dc->EndDraw());
        compose(transfer);
        if(capture){
            ComPtr<ID3D11Texture2D> buffer;
            check(chain->GetBuffer(0,IID_PPV_ARGS(&buffer)));
            captureTexture(device,buffer.Get(),*capture,true);
            return;
        }
        check(chain->Present(0,0));
        // Sweeping ink needs frame updates but should not force an idle
        // hover panel to render at the monitor's maximum refresh rate.
        const bool singing=app.panelLyrics.enabled&&app.lyrics.timed&&app.playing&&!reduce;
        const bool motion=reveal.active()||pressed||queue.lift.active()||queue.list.active()||
            queue.filters.active()||lines.reveal.active()||lines.scroll.active()||(moving&&!singing);
        animating=motion;
        wasPlaying=app.playing;
        paintedRevision=app.invalidation;
        palettePosition=app.palette.unit();
        pacing.submitted(currentTime,motion||wasPlaying,motion?0.:singing?1./60.:app.playing&&!reduce?1./30.:.3);
        wakePending=false;
    }
    // Exercise the production composition pass using an invisible --snapshot window.
    void snapshot(const fs::path& dir,taskbar::Anchor slot,const wchar_t* name){
        anchor=slot;
        if(!create()||!edge.place({0,0,1295,814},slot))return;
        auto r=edge.bounds;
        SetWindowPos(hwnd,nullptr,0,0,r.right-r.left,r.bottom-r.top,SWP_NOACTIVATE|SWP_NOZORDER|SWP_NOMOVE);
        prepare();
        if(!chain)return;
        std::ofstream(dir/(Str(name)+L"-backdrop.txt"))<<std::hex<<desktop.status;
        mounted=true;
        auto save=[&](float fraction,const wchar_t* suffix){
            reveal.jump(fraction);
            auto file=dir/(Str(name)+suffix+L".png");
            paint(&file);
        };
        save(.56f,L"-opening");
        save(1,L"");
        if(app.lyrics.rich&&fs::is_directory(dir/L"lyrics")){
            // Offline --snapshot check. Exercise both toggle directions on
            // the same panel, without interacting with the Windows taskbar.
            const bool initial=app.panelLyrics.enabled;
            if(!initial)action({A::PanelLyrics});
            lines.reveal.jump(1);
            save(1,L"-lyrics");
            if(!app.panelLyrics.enabled||lines.bounds.h<50)throw std::runtime_error("Taskbar lyrics unavailable");
            app.action({A::PanelLyrics});
            lines.reveal.jump(0);
            save(1,L"-art");
            if(app.panelLyrics.enabled||lines.bounds.h>0)throw std::runtime_error("Taskbar lyrics still visible");
            if(initial)app.action({A::PanelLyrics});
            lines.reveal.jump(initial);
        }
        if(edge.side==taskbar::Edge::Bottom&&fs::is_directory(dir/L"motion")){
            reveal.jump(0);
            std::ofstream log(dir/L"motion"/L"geometry.txt");
            for(int i=0;i<116;++i){
                reveal.to(i>=9&&i<78);
                stamp=now()-1./60;
                auto frameFile=dir/L"motion"/std::format(L"{:03}.png",i);
                paint(&frameFile);
                log<<mini.progress<<" "<<mini.x<<" "<<mini.y<<" "<<mini.size;
                for(auto box:mini.boxes)log<<" "<<box.x<<" "<<box.y<<" "<<box.w<<" "<<box.h;
                log<<"\n";
            }
        }
        if(!app.playing&&imageKey&&fs::is_directory(dir/L"idle")){
            // Drive a hidden production swap chain to rest without moving the
            // mouse. Main-window invalidations must also wake a paused panel.
            reveal.jump(1);
            wake();
            unsigned frames=0;
            while(scheduled()&&frames<240){
                lastFrame=now()-1./60;
                paint();
                ++frames;
            }
            std::ofstream report(dir/L"idle"/(Str(name)+L".txt"));
            report<<"frames to settle: "<<frames<<'\n';
            if(dead||scheduled())report<<"failed to settle";
            else{
                app.request();
                if(!scheduled())report<<"missed invalidation";
                else{
                    paint();
                    report<<(dead||scheduled()?"unexpected redraw":"idle and wake passed");
                }
            }
        }
        // Rebuild the open panel's input targets after the closing sequence.
        if(queue.open){
            setQueue(false,true);queue.lift.jump(0);
            save(1,L"-collapsed");
        }else if(reveal.unit()<1)save(1,L"-reopened");
        auto handle=queue.handle;
        auto point=MAKELPARAM(int(handle.cx()*scale),int(handle.cy()*scale));
        event(WM_MOUSEMOVE,0,point);
        if(!hot||!byKey(hot)||byKey(hot)->action.type!=A::QueueSheet)return;
        event(WM_LBUTTONDOWN,MK_LBUTTON,point);
        event(WM_LBUTTONUP,0,point);
        if(!queue.open||!queueWanted())throw std::runtime_error("Taskbar queue did not reach player");
        queue.lift.jump(1);
        save(1,L"-queue");
        app.toggleUpNext(false);
        save(1,L"-queue-closing");
        if(queue.open||queue.lift.goal!=0)throw std::runtime_error("Taskbar did not follow player queue");
        app.toggleUpNext(true);
        save(1,L"-queue-return");
        if(!queue.open||queue.lift.goal!=1)throw std::runtime_error("Taskbar queue did not reopen");
        setQueue(false,true);
        if(queueWanted())throw std::runtime_error("Taskbar close did not reach player");
    }
    void showMain(Action a){
        app.openFromTaskbar(a.type==A::Expand);
        if(a.type!=A::Expand)app.action(a);
    }
    void action(Action a)override{
        if(app.closing||!app.active())return;
        switch(a.type){
        case A::None:case A::Text:return;
        case A::Expand:
            if(a.arg==1){collapse();return;}
            return showMain(a);
        case A::QueueSheet:
            setQueue(!queue.open,true);break;
        case A::QueueScroll:
            queue.filters.to(queue.filters.goal()+a.slot*queue.filters.page()*.75);break;
        case A::PanelLyrics:
            setQueue(false,true);
            lines.manualUntil=0;
            app.action(a);
            break;
        case A::Continue:lines.manualUntil=0;break;
        case A::SeekLyric:lines.manualUntil=0;app.action(a);break;
        case A::Play:case A::Next:case A::Previous:
            app.handle(mediaMessage,a.type==A::Next?3:a.type==A::Previous?4:(app.playing||app.playPending)?2:1,0);
            break;
        case A::Like:case A::Shuffle:case A::Repeat:case A::Jump:case A::QueueFilter:
        case A::VideoMode:case A::Mute:
            app.action(a);break;
        default:return showMain(a);
        }
        app.request();wake();
    }
    void context(Action a)override{
        if(a.type==A::Jump)showMain({A::More,a.arg});
        else showMain({A::More,app.current});
    }
    void adjust(Action a,double value,bool final)override{
        if(a.type==A::Seek){
            seekPreview=final?-1:value;
            if(final)app.handle(mediaMessage,6,LPARAM(value*1000));
        }else if(a.type==A::Volume)app.setVolume(float(value));
        wake();
    }
    void dragThumb(int,float)override{}
    float startX{},startY{};
    void input(UINT msg,float x,float y){
        if(!mounted||dead||dismissed)return;
        if(msg==WM_MOUSELEAVE){
            over=false;pointer(msg,x,y);
            if(!anchor.inside&&!pressed)SetTimer(hwnd,Leave,205,nullptr);
            wake();return;
        }
        if(!over){over=true;KillTimer(hwnd,Leave);reveal.to(1);}
        if(msg==WM_LBUTTONDOWN){startX=x;startY=y;dragLift=queue.lift.get();}
        auto held=byKey(pressed);
        if(held&&msg==WM_MOUSEMOVE){
            if(held->action.type==A::QueueSheet&&std::abs(startY-y)>5)queueDrag=true;
            if(held->action.type==A::Expand&&!held->action.arg&&std::abs(startX-x)>6)coverDrag=true;
        }
        if(queueDrag||coverDrag){
            if(queueDrag)queue.lift.jump(std::clamp(dragLift+(startY-y)/std::max(1.f,queue.travel),0.f,1.f));
            if(coverDrag)swipe.jump(std::clamp((x-startX)/std::max(1.f,art.w),-1.f,1.f));
            if(msg==WM_LBUTTONUP){
                if(queueDrag)setQueue(queue.lift.unit()>.45f,true);
                if(coverDrag&&std::abs(swipe.get())>.26f)action(swipe.get()>0?A::Previous:A::Next);
                swipe.to(0);pressed=0;coverDrag=queueDrag=false;
                if(GetCapture()==hwnd)ReleaseCapture();
            }
        }else pointer(msg,x,y);
        if(!dead){
            if(auto n=at(x,y);n&&n->action.type!=A::Text&&!n->disabled)
                SetCursor(LoadCursorW(nullptr,IDC_HAND));
            wake();
        }
    }
    LRESULT event(UINT msg,WPARAM w,LPARAM l){
        switch(msg){
        case WM_NCHITTEST:{
            if(!mounted||dismissed)return HTTRANSPARENT;
            POINT pt{GET_X_LPARAM(l),GET_Y_LPARAM(l)};ScreenToClient(hwnd,&pt);
            if(reveal.goal>0)return HTCLIENT;
            auto x=pt.x/scale-edge.dx(reveal.unit()),y=pt.y/scale-edge.dy(reveal.unit());
            return x<0||y<0||x>=edge.width||y>=edge.height?HTTRANSPARENT:HTCLIENT;
        }
        case WM_MOUSEACTIVATE:return MA_NOACTIVATE;
        case WM_ERASEBKGND:return 1;
        case WM_CLOSE:case WM_DISPLAYCHANGE:case WM_CANCELMODE:retire();return 0;
        case WM_TIMER:
            KillTimer(hwnd,w);
            if(w==Dwell){open();return 0;}
            if(w==Leave)checkLeave();
            if(w==Leave||w==FollowLyrics||w==7)wake();
            return 0;
        case WM_MOUSEWHEEL:case WM_MOUSEHWHEEL:{
            POINT pt{GET_X_LPARAM(l),GET_Y_LPARAM(l)};ScreenToClient(hwnd,&pt);
            float x=pt.x/scale-edge.dx(reveal.unit()),y=pt.y/scale-edge.dy(reveal.unit());
            INPUT_MESSAGE_SOURCE source{};GetCurrentInputMessageSource(&source);
            int units=GET_WHEEL_DELTA_WPARAM(w);
            bool fine=source.deviceType==IMDT_TOUCHPAD||units%WHEEL_DELTA!=0;
            float delta=float(units)/WHEEL_DELTA;
            if(msg==WM_MOUSEHWHEEL){
                if(queue.open&&queue.chips.has(x,y)){queue.filters.wheel(delta*58,fine);wake();}
                return 0;
            }
            if(queue.open){
                if(queue.chips.has(x,y))queue.filters.wheel(-delta*58,fine);
                else queue.list.wheel(-delta*102,fine);
            }else if(app.panelLyrics.enabled&&lines.bounds.has(x,y)){
                lines.manualUntil=now()+3;lines.scroll.wheel(-delta*85,fine);
                SetTimer(hwnd,FollowLyrics,3010,nullptr);
            }else app.setVolume(std::clamp(app.volume+delta*.035f,0.f,1.f));
            wake();return 0;
        }
        case WM_CAPTURECHANGED:
            pressed=0;seekPreview=-1;queueDrag=coverDrag=false;queue.lift.to(queue.open);swipe.to(0);wake();
            if(!over&&!anchor.inside)SetTimer(hwnd,Leave,205,nullptr);
            return 0;
        case WM_MOUSEMOVE:case WM_MOUSELEAVE:case WM_LBUTTONDOWN:case WM_LBUTTONUP:case WM_RBUTTONUP:
            input(msg,GET_X_LPARAM(l)/scale-edge.dx(reveal.unit()),GET_Y_LPARAM(l)/scale-edge.dy(reveal.unit()));
            return 0;
        }
        return DefWindowProcW(hwnd,msg,w,l);
    }
};
void App::updateTaskbarPanel(bool dismiss){
    if(dismiss||!taskbarPlayer.visible()||(taskbarPanel&&taskbarPanel->dead)){
        if(taskbarPanel&&taskbarPanel->drawing)return;
        if(taskbarPanel){
            taskbarPanel.reset();
#if YADA_FULL
            if(videoPlayer&&!closing)syncVideo();
#endif
        }
        return;
    }
    if(taskbarHover.menu)return;
    auto a=taskbarPlayer.anchor();
    if(!taskbarPanel){
        if(!taskbarHover.permits(a)||!active())return;
        taskbarPanel=std::make_unique<TaskbarPanel>(*this);
        if(!taskbarPanel->create()){taskbarPanel.reset();return;}
    }
    taskbarPanel->enter(a);
}
