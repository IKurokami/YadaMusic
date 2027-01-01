// SPDX-License-Identifier: GPL-3.0-only
// This pane takes the place of the music rail while the store is open.
{
    namespace ex=plugins;
    auto& s=extensions;
    auto action=[](ex::Operation op,int slot=0){return Action{A::Plugin,Id(op),slot};};
    auto blue=canvas.bigSur?Color::rgb(dark?0x429dff:0x087cff):theme.accent;
    const View backTitle=s.selected.empty()?L"Back to Music":
        s.confirm!=ex::Cancel||s.section==ex::Code||s.section==ex::Panel?L"Back to plugin":L"Back to Store";
    // A single selection plate retains velocity through rapid filter changes.
    const bool codeTree=s.section==ex::Code&&s.confirm==ex::Cancel&&!s.selected.empty();
    if(!codeTree){
        const float pitch=std::clamp((canvas.h()-156)/6,48.f,78.f);
        float index=float(storeMotion::rank(s.filter));
        Rect spot=w<150?Rect{5,(canvas.bigSur?88.f:rail::top)+(1+index)*pitch,w-10,pitch-4}
                        :Rect{10,106+34*index,w-20,32};
        if(w<150&&!canvas.bigSur)spot=spot.center(std::min(spot.w,56.f),33).move(0,-9);
        auto selection=storeMotionState.rail.update(spot,dt,reduce||previewScope||cfg.preview,moving);
        canvas.box(selection,w>=150?6.f:canvas.bigSur?8.f:16.f,
                   w>=150?theme.ink.alpha(.064f):canvas.bigSur?theme.accent.alpha(.14f):theme.tint.alpha(.90f));
    }
    if(w<150){
        float y=canvas.bigSur?88.f:rail::top;
        const float pitch=std::clamp((canvas.h()-156)/6,48.f,78.f);
        auto entry=[&](Action act,wchar_t glyph,View name,bool active=false){
            Rect r{5,y,w-10,pitch-4};
            auto& n=node(act,r,name,active);
            auto shape=canvas.bigSur?r:r.center(std::min(r.w,56.f),33).move(0,-9);
            canvas.box(shape,canvas.bigSur?8.f:16.f,canvas.bigSur?theme.accent.alpha(.08f*n.hover.unit()):
                       theme.tint.alpha(.1f*n.hover.unit()));
            animatedIcon(n,glyph,r.center(32,26).move(0,-9),21,active?blue:theme.ink,active);
            canvas.text(name,{1,r.cy()+4,w-2,18},w<68?10.f:w<90?11.f:12.f,active?blue:theme.ink,550,Mid);
            y+=pitch;
        };
        entry(A::Back,ic::chevron_left,L"Back");
        entry(action(ex::Browse),ic::star,canvas.bigSur?L"Discover":L"Explore",s.filter==ex::Browse);
        entry(action(ex::Categories),ic::grid_view,L"Categories",s.filter==ex::Categories);
        entry(action(ex::Installed),ic::download,L"Installed",s.filter==ex::Installed);
        entry(action(ex::Updates),ic::refresh,L"Updates",s.filter==ex::Updates);
        entry(action(ex::Studio),ic::edit_note,L"Studio");
        if(y+pitch<canvas.h()-60)entry(action(ex::Submit),ic::upload_file,L"Submit");
        button({A::Nav,Id(Page::Settings)},{w*.5f-20,canvas.h()-60,40,40},ic::settings,L"Settings",{},theme.sub,21);
        return;
    }
    auto item=[&](Action act,wchar_t glyph,View name,float y,bool on=false){
        Rect r{10,y,w-20,32};
        auto& c=node(act,r,name,on);
        c.hideTooltip=true;
        canvas.box(r,6,theme.ink.alpha(.045f*c.hover.unit()+.045f*c.press.unit()));
        animatedIcon(c,glyph,{15,y,25,32},17,on?blue:theme.ink,on);
        canvas.text(name,{44,y,w-60,32},13.3f,on?blue:theme.ink,on?650:490);
    };
    if(auto selected=s.find(s.selected);selected&&s.section==ex::Code&&s.confirm==ex::Cancel&&selected->display().bundle){
        auto& p=selected->display();
        auto entries=ex::projectTree(p);
        int fileCounts[4]{};
        for(auto& file:entries)++fileCounts[file.group];
        auto act=action;
        auto& storeView=s;
        int currentFile=s.file;
        const Rect tree{0,82,w,canvas.h()-96};
        item(A::Back,ic::chevron_left,backTitle,11);
        studioIcons::draw(canvas,{14,47,24,32},studioIcons::Project,22);
        canvas.text(wide(p.name),{45,47,w-57,32},15,theme.ink,700);
        #include "plugin_tree.inl"
        return;
    }
    item(A::Back,ic::chevron_left,backTitle,12);
    Rect searchBox{12,57,w-24,30};
    auto& field=node({A::Field,99},searchBox,L"Search plugins");field.edit=true;
    canvas.box(searchBox,7,theme.ink.alpha(.074f));
    canvas.icon(ic::search,{13,57,27,30},16,theme.sub);
    Rect value{40,57,w-76,30};
    if(settingsQuery.empty())canvas.text(L"Search",value,13,theme.sub);
    if(typing&&editIndex==99&&!modal&&!searchFocus){
        focus=field.key;editText(value,settingsQuery,theme.ink,blue);
    }else canvas.text(settingsQuery,value,13,theme.ink);
    if(!settingsQuery.empty())button(A::ClearSearch,{w-37,58,24,28},ic::close,L"Clear",{},theme.sub,14);
    item(action(ex::Browse),ic::star,L"Discover",106,s.filter==ex::Browse);
    item(action(ex::Categories),ic::grid_view,L"Categories",140,s.filter==ex::Categories);
    item(action(ex::Installed),ic::download,L"Installed",174,s.filter==ex::Installed);
    item(action(ex::Updates),ic::refresh,L"Updates",208,s.filter==ex::Updates);
    if(canvas.h()>446){
        canvas.text(L"Developer",{19,260,w-25,23},11.5f,theme.sub,650);
        item(action(ex::Studio),ic::edit_note,L"Plugin Studio",286);
        item(action(ex::Submit),ic::upload_file,L"Submit a plugin",320);
    }
    if(canvas.h()>450){
        auto& user=node({A::Nav,Id(Page::Accounts)},{10,canvas.h()-55,w-58,39},L"Account");
        auto profile=user.bounds;
        auto photo=profile.center(25,25);photo.x=17;
        View name=L"Sign in";
        if(account.signedIn()){
            const auto& channel=account.channels[account.active];
            profileAvatar(photo,channel.picture,channel.name);
            name=channel.name;
        }else{
            canvas.circle(photo.cx(),photo.cy(),12,theme.surface);
            canvas.icon(ic::person,photo,16,theme.accent,true);
        }
        canvas.text(name,{48,profile.y,w-100,39},13,theme.ink,620);
        button({A::Nav,Id(Page::Settings)},{w-45,canvas.h()-54,35,37},ic::settings,L"Settings",{},theme.sub,18);
    }else item({A::Nav,Id(Page::Settings)},ic::settings,L"Settings",canvas.h()-58);
    return;
}
