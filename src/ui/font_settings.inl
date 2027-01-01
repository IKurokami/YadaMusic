// SPDX-License-Identifier: GPL-3.0-only
void App::applyFonts(){
    auto& roles=canvas.typography;
    roles={};
    auto module=extensions.module("native-fonts");
    if(!module||!module->fonts||extensions.find("native-fonts")->options.empty())return;
    canvas.loadSystemFamilies();
    int resolved[4]{};
    module->fonts(this,[](void* ctx,const char* key)->int{
        auto& app=*static_cast<App*>(ctx);
        auto& options=app.extensions.find("native-fonts")->options;
        auto it=options.find(key);
        if(it==options.end())return 0;
        try{return app.canvas.installedFace(wide(it->second));}catch(...){return 0;}
    },resolved);
    roles={resolved[0],resolved[1],resolved[2],resolved[3]};
}

// The settings controls keep their own readable labels, even if the user
// chooses a symbol font for general interface text.
void App::fontSettings(float x,float& y,float w,plugins::Entry& e){
    canvas.loadSystemFamilies();
    constexpr int normal=Canvas::DefaultFace;
    const bool apple=canvas.bigSur;
    const auto accent=apple?Color::rgb(dark?0x409cff:0x007aff):theme.accent;
    const bool narrow=w<470;
    const float step=narrow?108.f:apple?74.f:83.f;
    const float pad=narrow?12.f:20.f;
    auto& options=e.installed.options;
    Rect logo{x,y,46,46};
    storeEmblem(e.installed,logo,10,true);
    canvas.text(wide(e.installed.name),{x+59,y-2,w-155,27},21,theme.ink,720,Left,normal);
    auto info=e.active()?std::to_wstring(canvas.systemFamilies.size())+L" font families on this PC":Str(L"Disabled · Enable to apply fonts");
    canvas.text(info,{x+59,y+24,w-155,21},13,theme.sub,490,Left,normal);
    auto command=[&](plugins::Operation op,View label,Rect area,Color ink,bool filled){
        auto& n=node({A::Plugin,Id(op)},area,label);
        n.disabled=extensions.busy;
        float radius=apple?7.f:area.h*.5f;
        if(filled)canvas.box(area,radius,apple?theme.low:theme.tint);
        state(n,area,radius,ink);
        canvas.text(label,area,apple?13.f:14.f,ink,610,Mid,normal);
    };
    command(plugins::Toggle,e.enabled?L"Disable":L"Enable",{x+w-89,y+6,89,34},apple?accent:theme.onTint,true);
    y+=65;
    const float radius=apple?13.f:24.f;
    auto surface=apple?theme.low:mix(theme.surface,theme.tint,.32f);
    Rect panelRect{x,y,w,step*options.size()};
    canvas.box(panelRect,radius,surface);
    if(apple)canvas.box(panelRect,radius,theme.ink.alpha(.09f),1);
    for(int i=0;i<int(options.size());++i){
        auto& o=options[i];
        auto label=wide(o.label);
        auto value=e.options.find(o.key);
        const bool custom=value!=e.options.end();
        auto name=custom?wide(value->second):Str(L"Default");
        int face=custom?canvas.installedFace(name):0;
        if(custom&&!face)name+=L" · Unavailable";
        Rect line{x,y,w,step};
        if(i)canvas.line(x+pad,y,x+w-pad,y,1,theme.ink.alpha(.09f));
        float width=narrow?w-2*pad:std::min(328.f,w*.43f);
        Rect field{x+w-pad-width,narrow?line.b()-(apple?45.f:61.f):line.cy()-(apple?16.f:26.f),
                   width,apple?32.f:52.f};
        float available=narrow?w-2*pad:field.x-x-pad-16;
        constexpr View samples[]={L"Library, playlists and settings",L"Listen Now",L"Song title",L"Lời bài hát · Lyrics"};
        View example=samples[i];
        if(i==2&&active())example=active()->title;
        if(!face)face=normal;
        if(apple){
            canvas.text(label,{x+pad,y+(narrow?4:12),available,23},15,theme.ink,625,Left,normal);
            canvas.text(example,{x+pad,y+(narrow?26:35),available,26},i==1?18:15,theme.sub,i==1?690:495,Left,face);
        }else{
            canvas.text(example,{x+pad,narrow?y+4:line.cy()-18,available,36},i==1?23:17,theme.ink,i==1?690:510,Left,face);
        }
        bool isOpen=dialog()==Dialog::FontPicker&&fontPicker.option==i;
        auto& control=node({A::Plugin,Id(plugins::OpenFont),i},field,label+L", "+name,isOpen);
        control.disabled=extensions.busy;
        const float hover=control.hover.unit(),press=control.press.unit();
        if(apple){
            canvas.box(field.move(0,1),7,Color::rgb(0x000000).alpha(.12f));
            canvas.box(field,7,mix(dark?Color::rgb(0x49494c):Color::rgb(0xffffff),theme.ink,.06f*hover+.06f*press));
            canvas.box(field,7,isOpen?accent:theme.ink.alpha(.13f),isOpen?2:1);
            Rect arrow{field.r()-26,field.cy()-11,22,22};
            canvas.box(arrow,5,mix(accent,theme.ink,.12f*press));
            for(int dir:{-1,1}){
                float cy=arrow.cy()+dir*3.3f;
                for(int side:{-1,1})canvas.line(arrow.cx()+side*3.5f,cy-dir,arrow.cx(),cy+dir*2,1.65f,Color::rgb(0xffffff));
            }
            canvas.text(name,{field.x+10,field.y,field.w-43,field.h},14,theme.ink,525,Left,normal);
        }else{
            auto outline=isOpen?accent:theme.ink.alpha(.48f+.36f*hover);
            canvas.box(field,5,outline,isOpen?2:1);
            float labelWidth=std::min(width-34,canvas.text(label,{0,0,300,20},12.5f,{},560,Left,normal)+10);
            Rect floating{field.x+11,field.y-10,labelWidth,20};
            canvas.box(floating,0,surface);
            canvas.text(label,floating,12.5f,isOpen?accent:theme.sub,565,Mid,normal);
            canvas.text(name,{field.x+16,field.y,field.w-50,field.h},16,theme.ink,465,Left,normal);
            canvas.rotatingIcon(ic::expand_more,{field.r()-40,field.y,33,field.h},23,isOpen?accent:theme.sub,180*control.select.unit());
        }
        y+=step;
    }
    y+=14;
    const float buttonWidth=std::min(w*.49f,apple?143.f:164.f);
    command(plugins::Remove,L"Uninstall Yada Fonts",{x,y,buttonWidth,38},theme.red,false);
    command(plugins::ResetOptions,L"Restore defaults",{x+w-buttonWidth,y,buttonWidth,38},apple?accent:theme.onTint,true);
    y+=44;
}

void App::fontChoices(){
    auto& f=fontPicker;
    auto key=searchKey(trim(input));
    f.filter=key;
    f.matches.clear();
    if(key.empty()||searchKey(L"Default").contains(key))f.matches.push_back(0);
    for(int i=0;i<int(canvas.systemFamilies.size());++i)
        if(key.empty()||searchKey(canvas.systemFamilies[i]).contains(key))f.matches.push_back(i+1);
    f.cursor=0;
    if(key.empty()){
        auto it=std::ranges::find(f.matches,f.current);
        if(it!=f.matches.end())f.cursor=int(it-f.matches.begin());
    }
    menuScroll().jump(0);f.reveal=true;
    request();
}
bool App::fontKey(int vk){
    auto& f=fontPicker;
    int last=int(f.matches.size())-1;
    int page=std::max(1,int(f.height/(canvas.bigSur?35:48))-1);
    switch(vk){
    case VK_UP:--f.cursor;break;
    case VK_DOWN:++f.cursor;break;
    case VK_PRIOR:f.cursor-=page;break;
    case VK_NEXT:f.cursor+=page;break;
    case VK_RETURN:
        if(f.cursor>=0&&f.cursor<=last)pluginAction({A::Plugin,Id(plugins::PickFont),f.matches[f.cursor]});
        return true;
    default:return false;
    }
    f.cursor=std::clamp(f.cursor,0,std::max(0,last));f.reveal=true;keyboard=true;
    request();return true;
}

void App::fontMenu(DialogLayer& layer,bool activePanel){
    auto& f=fontPicker;
    auto& list=layer.scroll;
    const bool apple=canvas.bigSur;
    const auto accent=apple?Color::rgb(dark?0x2386fb:0x007aff):theme.accent;
    const auto bg=apple?(dark?Color::rgb(0x303034):Color::rgb(0xfafafa)):mix(theme.surface,theme.tint,.45f);
    const float step=apple?35.f:48.f;
    const float radius=apple?13.f:10.f;
    const float gap=apple?6.f:8.f;
    const float header=apple?51.f:64.f;
    auto anchor=layer.source;
    float width=std::min(canvas.w()-28,std::max(apple?315.f:330.f,anchor.w));
    float below=canvas.h()-anchor.b()-18,above=anchor.y-18;
    bool upward=below<header+step*4&&above>below;
    float room=upward?above:below;
    float height=std::min(canvas.h()-32,header+step*(apple?8:7)+gap);
    if(!apple&&room>=header+step*3)height=std::min(height,room);
    float x=std::clamp(anchor.r()-width,14.f,canvas.w()-width-14);
    float y=apple?anchor.cy()-header-step*.5f:upward?anchor.y-height-5:anchor.b()+5;
    y=std::clamp(y,16.f,canvas.h()-height-16);
    const float u=layer.reveal.unit();
    Rect menu{x,y+(1-u)*(upward?9.f:-9.f),width,height};
    if(activePanel)popup=menu;
    for(int i=4;i>=1;--i)
        canvas.box(menu.inset(-i*2.f).move(0,i*1.f),radius+i*2.f,Color::rgb(0).alpha(.038f*u));
    canvas.mask(menu,radius,u);
    canvas.box(menu,radius,bg);
    auto saved=hitClip;
    hitClip=menu;
    auto search=Rect{x+gap+4,menu.y+gap+3,width-2*gap-8,header-2*gap-7};
    auto& field=node(A::Field,search,L"Search fonts");
    field.edit=true;
    canvas.box(search,apple?7.f:22.f,theme.ink.alpha(.07f));
    canvas.icon(ic::search,{search.x,search.y,36,search.h},19,theme.sub);
    Rect text{search.x+35,search.y,search.w-70,search.h};
    if(input.empty())canvas.text(L"Search fonts",text.move(2,0),14,theme.sub,475,Left,Canvas::DefaultFace);
    if(activePanel&&typing){focus=field.key;editText(text,input,theme.ink,accent);}
    else canvas.text(input,text,14,theme.ink,500,Left,Canvas::DefaultFace);
    if(!input.empty())button(A::ClearSearch,{search.r()-34,search.cy()-15,30,30},ic::close,L"Clear search",{},theme.sub,17);
    Rect view{x+gap,menu.y+header,width-2*gap,height-header-gap};
    const bool justOpened=f.height==0;
    f.height=view.h;
    if(activePanel)menuList=hitClip=view;
    int total=int(f.matches.size());
    list.bounds(std::max(0.f,total*step-view.h),view.h,reduce);
    if(activePanel&&std::exchange(f.reveal,false)){
        auto target=std::clamp(list.get(),std::min((f.cursor+1)*step-view.h,f.cursor*step),f.cursor*step);
        // macOS pop-up buttons put the chosen item under the pointer.
        // The Material menu stays next to the field and centers its selection.
        if(justOpened){
            float center=apple?anchor.cy()-y-header:view.h*.5f;
            target=(f.cursor+.5f)*step-std::clamp(center,step*.5f,std::max(step*.5f,view.h-step*.5f));
        }
        list.jump(std::clamp(target,0.f,float(list.maximum())));
    }
    canvas.clip(view);
    if(!total)canvas.text(L"No matching fonts",view,15,theme.sub,530,Mid,Canvas::DefaultFace);
    int first=std::max(0,int(list.get()/step));
    int end=std::min(total,first+int(view.h/step)+2);
    for(int j=first;j<end;++j){
        int entry=f.matches[j];
        View name=entry?View(canvas.systemFamilies[entry-1]):View(L"Default");
        auto row=Rect{view.x,view.y+j*step-list.get(),view.w-5,step};
        const bool selected=f.current==entry;
        auto& n=node({A::Plugin,Id(plugins::PickFont),entry},row,name,selected);
        float over=std::max(n.hover.unit(),n.press.unit());
        if(j==f.cursor&&(keyboard||(!f.filter.empty()&&hot==0)))over=1;
        auto fg=theme.ink;
        if(apple){
            canvas.box(row,6,accent.alpha(over));
            fg=mix(fg,Color::rgb(0xffffff),over);
        }else{
            if(selected)canvas.box(row,6,theme.tint);
            canvas.box(row,6,theme.ink.alpha(.10f*over));
            if(selected)fg=theme.onTint;
        }
        if(selected)canvas.icon(ic::check,{row.x+2,row.y,26,row.h},17,fg);
        canvas.text(name,{row.x+31,row.y,row.w-103,row.h},apple?14.f:15.f,fg,selected?635:490,Left,Canvas::DefaultFace);
        canvas.text(L"Aa",{row.r()-65,row.y,60,row.h},apple?20.f:23.f,fg.alpha(.9f),510,Mid,-1-entry);
    }
    if(auto thumb=scrollThumb(list,view.h,view.h,23.f,14.f);thumb.max>0)
        canvas.box({view.r()-3,view.y+thumb.offset,3,thumb.size},2,theme.sub.alpha(.44f));
    canvas.unclip();hitClip=saved;
    canvas.unmask();
    canvas.box(menu,radius,theme.ink.alpha(.13f*u),1);
}

