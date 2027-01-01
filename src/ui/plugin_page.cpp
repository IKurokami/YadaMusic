// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/plugin_tree.h"
#include "art.h"
#include "plugins/views.h"
#include "plugins/market.h"
#include "ui/sur.h"
#include "plugins/runtime.h"

namespace pm {
static void pluginBadge(Canvas& canvas,const plugins::Package& package,Rect r){
    if(package.id=="native-spotify"){
        canvas.gradient(r,r.w*.22f,Color::rgb(0x1ed760),Color::rgb(0x0b6b2f),true);
        const float cx=r.cx(),cy=r.cy(),s=std::min(r.w,r.h)/20.f;
        const auto ink=Color::rgb(0xffffff);
        canvas.quadratic({cx-4.8f*s,cy-2.6f*s},{cx+.2f*s,cy-4.8f*s},{cx+5.1f*s,cy-1.7f*s},1.75f*s,ink);
        canvas.quadratic({cx-4.0f*s,cy+.6f*s},{cx+.1f*s,cy-1.3f*s},{cx+4.1f*s,cy+1.4f*s},1.55f*s,ink);
        canvas.quadratic({cx-3.1f*s,cy+3.6f*s},{cx,cy+2.1f*s},{cx+3.1f*s,cy+4.1f*s},1.3f*s,ink);
        return;
    }
    if(package.id=="native-smart-mix"){
        canvas.gradient(r,r.w*.22f,Color::rgb(0x9980ff),Color::rgb(0x4020b6),true);
        canvas.icon(ic::tune,r,r.w*.65f,Color::rgb(0xffffff),true);
        return;
    }
    if(package.id=="native-fonts"){
        canvas.gradient(r,r.w*.22f,Color::rgb(0xff9569),Color::rgb(0xc22c71),true);
        canvas.text(L"Aa",r,r.w*.57f,Color::rgb(0xffffff),620,Mid,SerifFace);
        return;
    }
    if(package.id=="native-remote"){
        canvas.gradient(r,r.w*.22f,Color::rgb(0x50d9ed),Color::rgb(0x1650df),true);
        canvas.icon(ic::devices,r,r.w*.64f,Color::rgb(0xffffff),true);
        return;
    }
    if(package.id=="native-scrobbler"){
        canvas.gradient(r,r.w*.2f,Color::rgb(0x215769),Color::rgb(0x14172f),true);
        auto color=Color::rgb(0x73efd0);
        auto scale=std::min(r.w,r.h);
        for(int i=0;i<24;++i){
            float angle=i*.2617994f;
            float dx=std::sin(angle)*scale,dy=-std::cos(angle)*scale;
            canvas.line(r.cx()+dx*.31f,r.cy()+dy*.31f,r.cx()+dx*.39f,r.cy()+dy*.39f,
                        scale*.038f,color.alpha(i<17?1.f:.32f));
        }
        for(int i=-2;i<=2;++i)
            canvas.box(r.center(scale*.047f,scale*(.38f-.12f*std::abs(i))).move(i*scale*.084f,0),
                       scale*.023f,Color::rgb(0xffffff));
        return;
    }
    if(package.category=="Visuals"){
        canvas.gradient(r,r.w*.2f,Color::rgb(0x5548c5),Color::rgb(0x101435),true);
        for(int i=0;i<7;++i){
            constexpr float heights[]={.19f,.35f,.55f,.28f,.63f,.39f,.22f};
            auto bar=r.center(r.w*.065f,r.h*heights[i]).move((i-3)*r.w*.10f,0);
            canvas.box(bar,bar.w/2,mix(Color::rgb(0x5df4ef),Color::rgb(0xff8acb),i/6.f));
        }
        return;
    }
    if(package.category=="Social"||package.category=="Community"){
        bool social=package.category=="Social";
        canvas.gradient(r,r.w*.2f,Color::rgb(social?0x8090ff:0xff7464),Color::rgb(social?0x493dd3:0xde0631));
        canvas.icon(social?ic::headphones:ic::subtitles,r,r.w*.60f,Color::rgb(0xffffff),true);
        return;
    }
    if(package.category=="Music"){
        canvas.gradient(r,r.w*.2f,Color::rgb(0xfe82ac),Color::rgb(0xc0286e));
        canvas.icon(ic::album,r,r.w*.66f,Color::rgb(0xffffff),true);
        return;
    }
    canvas.gradient(r,r.w*.20f,Color::rgb(0x3994ff),Color::rgb(0x174dc0));
    canvas.icon(ic::grid_view,r,r.w*.53f,Color::rgb(0xffffff),true);
}
void App::beginStoreMotion(Rect surface){
    using storeMotion::Change;
    auto& m=storeMotionState;
    const bool changedSize=m.viewport.w!=surface.w||m.viewport.h!=surface.h||m.apple!=canvas.bigSur;
    if(!extensions.ready){m.scene={};m.outgoing={};return;}
    const bool instant=reduce||cfg.preview||canvas.framebuffer()||
                       (m.scene.seen&&changedSize);
    auto& f=m.flight;
    const bool leaving=extensions.selected.empty()&&!m.scene.route.id.empty();
    if(!instant&&leaving)f.launch(m.scene.route.id,m.header,false);
    const bool changed=m.scene.advance(extensions,dt,instant);
    if(changed){
        if(m.scene.kind==Change::Open){
            f.featured=m.tappedArt.w>m.tappedArt.h*1.5f;
            f.launch(extensions.selected,m.tappedArt,f.featured);
        }else if((m.scene.kind==Change::Prompt||m.scene.kind==Change::Tab)&&m.header.w>0&&
                 m.header.intersect(surface).h>0){
            f.launch(extensions.selected,m.header,false);
        }else if(m.scene.kind!=Change::Back){
            f.id.clear();f.last={};f.from={};
        }
        m.tappedArt={};
        for(auto& cursor:m.choices)cursor.ready=false;
    }
    if(instant||!m.scene.active()){f.id.clear();f.last={};}
    f.to={};m.header={};
    m.viewport=m.blendClip=surface;m.apple=canvas.bigSur;
    if(instant||!m.scene.active())m.outgoing={};
    if(changed){
        if(m.scene.kind!=Change::Tab)m.tabs.ready=false;
        if(m.scene.kind!=Change::File)m.files.ready=false;
        if(m.scene.kind!=Change::Filter)m.categories.ready=false;
        if(changedSize)m.rail.ready=false;
        if(m.scene.kind==Change::Editor||m.scene.kind==Change::Entry)
            for(int i=0;i<4;i++)m.groups[i].jump(!(extensions.collapsed&(1u<<i)));
        if(!instant&&m.scene.kind!=Change::Entry&&canvas.hasPage(surface)){
            // Reuse the last composited frame, including an interrupted transition.
            // Never redraw an outgoing page or register its controls a second time.
            canvas.swapPage(m.outgoing);
        }else m.outgoing={};
    }
    moving|=m.scene.active();
}
void App::blendStoreMotion(Rect surface){
    using storeMotion::Change;
    auto& m=storeMotionState;
    auto& scene=m.scene;
    auto& f=m.flight;
    auto item=f.to.w>0?extensions.find(f.id):nullptr;
    if(m.outgoing.bitmap){
        const float t=flow::smooth(scene.progress*1.76f);
        const float outgoing=1-flow::smooth(scene.progress*2.75f);
        const float incoming=flow::smooth((scene.progress-.19f)*2.7f);
        const bool vertical=scene.kind==Change::Prompt;
        const float travel=scene.kind==Change::File?10.f:scene.kind==Change::Open||scene.kind==Change::Back?34.f:18.f;
        const float d=-scene.direction*t*travel;
        Rect old=surface.move(vertical?0.f:d,vertical?d:0.f);
        auto clip=m.blendClip.intersect(surface);
        // Fade through the page colour instead of displaying two sets of
        // overlapping text. Keep the stationary tab strip outside this pass.
        if(incoming<1)canvas.box(clip,0,theme.surface.alpha(1-incoming));
        auto layer=[&](Rect part){
            if(outgoing<=0||part.w<=0||part.h<=0)return;
            canvas.clip(part);
            canvas.drawPreviewPane(m.outgoing,old,outgoing);
            canvas.unclip();
        };
        // The old bitmap already contains the icon. Cut it out before
        // drawing the live artwork so a second copy never trails behind.
        auto hole=f.from.inset(-.65f).move(old.x-surface.x,old.y-surface.y).intersect(clip);
        if(incoming>=1)m.outgoing={};
        else if(!item||hole.w<=0||hole.h<=0)layer(clip);
        else{
            layer({clip.x,clip.y,clip.w,hole.y-clip.y});
            layer({clip.x,hole.y,hole.x-clip.x,hole.h});
            layer({hole.r(),hole.y,clip.r()-hole.r(),hole.h});
            layer({clip.x,hole.b(),clip.w,clip.b()-hole.b()});
        }
    }
    if(!item)return;
    const auto& package=item->display();
    auto art=f.sample(scene.progress);
    float radius=std::lerp(art.h*(canvas.bigSur?.197f:.23f),canvas.bigSur?9.f:18.f,f.coverNow);
    canvas.clip(surface);
    // Keep a single subject while the wide cover folds into its icon.
    const float cross=flow::smooth((f.coverNow-.065f)*8.f);
    if(cross<.999f&&!pluginImage(package,"icon.png",art,radius))pluginBadge(canvas,package,art);
    if(cross>.001f){
        canvas.mask(art,radius,cross);
        pluginImage(package,"cover.png",art,0);
        canvas.unmask();
    }
    canvas.unclip();
}
bool App::storeLanding(const plugins::Package& package,Rect r,bool banner){
    auto& m=storeMotionState;
    auto& f=m.flight;
    if(previewScope||!m.scene.active()||f.from.w<=0||f.id!=package.id)return false;
    if(m.scene.kind==storeMotion::Change::Back&&f.featured!=banner)return false;
    if(r.intersect(m.viewport).h<=0)return false;
    f.to=r;f.coverTo=float(banner);
    return true;
}
void App::storeEmblem(const plugins::Package& package,Rect r,float radius,bool header){
    if(header&&!previewScope)storeMotionState.header=screen(r);
    if(storeLanding(package,screen(r),false))return;
    if(!pluginImage(package,"icon.png",r,radius))pluginBadge(canvas,package,r);
}
void App::storeFeedback(){
    const auto& m=storeMotionState;
    const float t=float(clock-m.tappedAt)/.31f;
    if(t<0||t>=1||reduce||cfg.preview||modal||m.tap.w<=0||m.tap.h<=0)return;
    // Keep a short highlight at the actual activation point even when
    // a command replaces its own control before the first rendered frame.
    moving=true;
    if(m.tap.h>100)return;
    auto r=m.tap;
    if(auto c=byKey(m.tapKey);c&&c->frame==frame&&c->bounds.w>0&&
       c->bounds.h>0&&std::abs(c->bounds.cy()-r.cy())<14)r=c->bounds;
    const float flash=std::sin(3.14159265f*std::sqrt(t));
    auto b=r.inset(-flash*1.5f);
    canvas.box(b,std::min(b.h*.48f,canvas.bigSur?8.f:19.f),theme.accent.alpha(.14f*flash*(1-t)));
}
void App::storeArtwork(Control& n,const plugins::Package& p,Rect r,float radius){
    n.artwork=screen(r);
    if(storeLanding(p,n.artwork,true))return;
    followPointer(n,r);
    float lift=reduce?0:n.hover.unit(),down=reduce?0:n.press.unit();
    float bleed=std::min(r.w,r.h)*(.043f*lift+.012f*down);
    canvas.mask(r,radius);
    pluginImage(p,"cover.png",r.inset(-bleed-1).move(-.8f*bleed*n.tiltX.get(),-.6f*bleed*n.tiltY.get()),0);
    canvas.unmask();
}
void App::storeRefresh(Action act,Rect r,Color base,Color ink){
    auto& n=node(act,r,L"Refresh catalog");
    n.disabled=extensions.busy;
    if(base.a>0)canvas.box(r,canvas.bigSur?7.f:r.h*.5f,base);
    state(n,r,canvas.bigSur?7.f:r.h*.5f,ink);
    const bool spin=n.disabled&&!reduce&&!previewScope&&!cfg.preview;
    moving|=spin;
    const float turn=spin?float(std::fmod(clock*380.,360.)):reduce?0:32*n.hover.unit()-60*n.press.unit();
    canvas.rotatingIcon(ic::refresh,r,canvas.bigSur?19:18,ink,turn);
}

bool studioIcons::draw(Canvas& canvas,Rect area,Icon index,float size){
    constexpr size_t key=0x5941444153544943ull;
    if(!canvas.hasSprite(key)){
        auto sheet=decodeArtwork(png(),columns*cell);
        if(sheet.width!=columns*cell||sheet.height!=rows*cell)return false;
        canvas.uploadSprite(key,std::move(sheet));
    }
    return canvas.sprite(key,area.center(size,size),columns,rows,index,1.f);
}

#include "plugin_code.inl"
#include "font_settings.inl"
#include "plugin_studio.inl"
void App::pluginStore(){
    if(extensions.section==plugins::Code&&extensions.confirm==plugins::Cancel){
        auto entry=extensions.find(extensions.selected);
        if(entry&&entry->display().bundle){pluginCode(*entry);return;}
    }
    const bool sidebarSearch=mainRect.x>=150;
    const bool detail=extensions.find(extensions.selected)!=nullptr;
    float w=std::min(mainRect.w-36,extensions.section==plugins::Code?1480.f:1090.f);
    float x=mainRect.cx()-w*.5f,y=(sidebarSearch&&canvas.bigSur&&extensions.section!=plugins::Panel?mainRect.y:pageContent().y)+14;
    beginScroll(y);
    if(!sidebarSearch&&!detail){
        const float height=canvas.bigSur?38.f:52.f;
        Rect field{x,y,w,height};
        auto& n=node({A::Field,99},field,L"Search plugins");
        n.edit=true;
        canvas.box(field,height*.5f,canvas.bigSur?theme.low:theme.high);
        animatedIcon(n,ic::search,{x+10,y,32,height},21,theme.sub);
        Rect text{x+49,y,w-95,height};
        if(settingsQuery.empty())canvas.text(L"Search plugins",text,15,theme.sub);
        if(!modal&&!searchFocus&&typing){
            focus=n.key;
            editText(text,settingsQuery,theme.ink,theme.accent);
        }else canvas.text(settingsQuery,text,14,theme.ink);
        if(!settingsQuery.empty())button(A::ClearSearch,{field.r()-41,field.cy()-16,32,32},ic::close,L"Clear plugin search",{},theme.sub,18);
        y+=height+10;
    }
    {
        const bool tabs=detail&&extensions.confirm==plugins::Cancel&&extensions.section!=plugins::Panel;
        const bool chips=!detail&&!canvas.bigSur&&storeMotionState.scene.kind==storeMotion::Change::Filter&&
                         (extensions.filter==plugins::Browse||extensions.filter==plugins::Categories);
        ItemScope entry(*this,tabs||chips||previewScope?pose:pose.then(storeMotionState.scene.enter({x,y,w,scroller.h})));
        pluginPage(x,y,w,detail?Str{}:searchKey(trim(settingsQuery)));
    }
    endScroll(y+38);
}

void App::pluginPage(float x,float& y,float w,View search){
    namespace ext=plugins;
    auto& s=extensions;

    auto action=[](ext::Operation op,int slot=0){return Action{A::Plugin,Id(op),slot};};
    auto item=[&](ext::Operation op,View text,bool primary=false,int slot=0,bool danger=false){
        auto r=Rect{x,y,w,canvas.bigSur?36.f:43.f};
        y=r.b()+5;
        if(screen(r).intersect(scroller).h<=0)return;
        pill(action(op,slot),r,0,text,primary?theme.accent:theme.low,
             primary?theme.onAccent:danger?theme.red:theme.ink,primary,14);
    };
    auto line=[&](View text,float h=25,bool heading=false){
        canvas.text(text,{x+3,y,w-6,h},heading?16.f:13.f,heading?theme.ink:theme.sub,heading?700:490);
        y+=h;
    };
    auto paragraph=[&](View text){
        // Text in a permissions prompt must remain readable at narrow widths.
        while(!text.empty()){
            size_t n=std::min(text.size(),size_t(std::max(12.f,w/6)));
            while(n>1&&canvas.text(text.substr(0,n),{0,0,4096,24},13,{},490)>w-8)--n;
            if(n<text.size()){
                auto split=text.substr(0,n).rfind(L' ');
                if(split!=View::npos&&split)n=split;
                if(text[n-1]>=0xd800&&text[n-1]<0xdc00&&n>1)--n;
            }
            line(text.substr(0,n),20);
            text.remove_prefix(n);while(!text.empty()&&text.front()==' ')text.remove_prefix(1);
        }
        y+=9;
    };
    auto access=[&](const ext::Package& p,const ext::Package* previous=nullptr){
        if(p.permissions.empty())line(L"No additional access");
        for(auto& key:p.permissions){
            View explanation;
            if(key=="ui")explanation=L"Show cards, buttons and notifications";
            else if(key=="theme")explanation=L"Read appearance and change accent colors";
            else if(key=="player.layout")explanation=L"Change Now Playing and taskbar layout";
            else if(key=="track.read")explanation=L"Read song metadata and playback progress";
            else if(key=="queue.read")explanation=L"Read the queue and current position";
            else if(key=="library.read")explanation=L"Read library metadata";
            else if(key=="lyrics.read")explanation=L"Read lyrics and the current line";
            else if(key=="storage")explanation=L"Save private plugin settings on this device";
            else if(key=="playback.control")explanation=L"Read progress and control playback";
            else if(key=="queue.control")explanation=L"Jump in the queue, shuffle and repeat";
            else if(key=="audio")explanation=L"Read and change volume and normalization";
            else if(key=="audio.spectrum")explanation=L"Read frequency levels and a short waveform of the playing audio";
            else if(key=="audio.beat")explanation=L"Read beat pulses from the playing audio";
            else if(key=="track.palette")explanation=L"Read colors derived from the current artwork";
            else if(key=="stats.read")explanation=L"Read your total song, play and like counts";
            else if(key=="remix.read")explanation=L"Read DJ deck positions, tempo and mixer settings";
            else if(key=="remix.control")explanation=L"Control the decks and mixer when you click a command";
            else if(key=="playback.speed")explanation=L"Read and change the current song’s playback speed";
            else if(key=="playback.loop")explanation=L"Read, start or stop a repeating section of the song";
            else if(key=="navigation")explanation=L"Open pages in YadaMusic";
            else if(key=="overlay")explanation=L"Draw over the player and read pointer gestures inside YadaMusic";
            else if(key=="local.textures")explanation=L"Load local PNG sheets in this plugin’s graphics folder";
            else if(key=="window.read")explanation=L"Read window size and foreground state";
            else if(key=="playlists.read")explanation=L"Read playlist names and song counts";
            else if(key=="library.control")explanation=L"Change likes and save bookmarks when you click a command";
            else if(key=="room.read")explanation=L"Read room status, the number of people and request count";
            else if(key=="music.source")explanation=L"Offer HTTPS audio streams for you to open";
            else if(key=="native")explanation=L"Full access through native C++ code";
            else explanation=L"Unknown permission";
            auto prefix=previous&&!previous->allows(key)?L"New   ·   ":L"•  ";
            paragraph(Str(prefix)+Str(explanation));
        }
    };
    if(!s.ready){line(L"Loading Plugin Store…");return;}
    auto selected=s.find(s.selected);
    if(selected){
        auto& e=*selected;
        if(s.confirm==ext::Cancel){pluginStudio(x,y,w,e);return;}
        auto& p=s.confirm==ext::Rollback?e.prior:s.confirm==ext::Remove?e.installed:e.display();
        storeEmblem(p,{x,y,58,58},12,true);
        canvas.text(wide(p.name),{x+72,y,w-72,33},21,theme.ink,740);
        canvas.text(wide(p.author+"   ·   v"+p.version+"   ·   "+p.license+"   ·   API "+std::to_string(p.api)),
                    {x+72,y+32,w-72,23},13,theme.sub,490);
        y+=73;
        if(s.confirm!=ext::Cancel){
            const bool removing=s.confirm==ext::Remove;
            line(removing?L"Remove plugin and its data?":L"Review access",33,true);
            if(removing)paragraph(e.development?
                L"The installed build and its settings will be deleted. Your source project stays in Plugin Studio.":
                L"This deletes the installed files, previous version, local settings and plugin data for this profile. This cannot be undone.");
            else if(p.bytes)paragraph(std::format(L"{} KB · {}",(p.bytes+1023)/1024,
                s.market.empty()?L"Download from GitHub after confirmation":L"Install from your local offline kit"));
            if(!removing){
                if(p.allows("native"))paragraph(L"Native C++ runs with full access to the player and your Windows account. Enable only trusted packages.");
                paragraph(wide(p.description));
                access(p,e.installed?&e.installed:nullptr);
                paragraph(L"Only install plugins you trust. You can disable a plugin at any time.");
                if(p.allows("native")&&p.bundle)item(ext::Code,L"View plugin source");
                else if(p.review>=0)item(ext::Source,L"View source on GitHub");
            }
            item(ext::Confirm,removing?L"Remove plugin":s.confirm==ext::Rollback?L"Restore previous version":
                 e.installed&&!e.legacy?L"Install update":p.bytes&&s.market.empty()?L"Download and enable":L"Install and enable",!removing,0,removing);
            item(ext::Cancel,L"Cancel");
            return;
        }
    }
    #include "plugin_play.inl"
    const auto blue=Color::rgb(dark?0x489eff:0x087cff);
    const bool categories=s.filter==ext::Categories;
    auto categoryTitle=categories?L"Categories":s.filter==ext::Updates?L"Updates":s.filter==ext::Installed?L"Installed":L"Discover";
    canvas.text(categoryTitle,{x,y,w-42,36},24,theme.ink,740);
    storeRefresh(action(ext::Refresh),{x+w-34,y,34,34},{},blue);
    y+=47;
    if(categories){
        int columns=w<460?1:w<720?2:3;
        std::set<std::string> seen;
        int n=0;
        for(int i=0;i<int(s.entries.size());i++){
            auto& p=s.entries[i].display();
            if(s.entries[i].blocked||!seen.insert(p.category).second)continue;
            Rect r{x+(n%columns)*w/columns,y+(n/columns)*48.f,w/columns-18,46};
            auto reveal=storeEnter(r,1+n);
            auto& c=node(action(ext::Category,i),r,wide(p.category),s.category==p.category);
            canvas.box(r,5,blue.alpha(.105f*c.select.unit()+c.hover.unit()*.055f));
            canvas.icon(p.allows("overlay")?ic::star:p.allows("theme")?ic::palette:ic::music_note,{r.x+4,r.y,34,46},23,
                Color::rgb(p.allows("overlay")?0xf78b26:0x169aff),true);
            canvas.text(wide(p.category),{r.x+46,r.y,r.w-48,46},14,theme.ink,550);
            canvas.line(r.x+45,r.b(),r.r(),r.b(),1,theme.ink.alpha(.1f));++n;
        }
        y+=48*((n+columns-1)/columns)+25;
        line(s.category.empty()?L"All plugins":wide(s.category),37,true);y+=6;
    }
    if(search.empty()&&s.filter==ext::Installed)pluginPanel(x,y,w);
    // Keep a lone entry full width. Larger catalogs use two compact lists.
    int columns=w>=790&&s.entries.size()>1?2:1;
    float tile=(w-(columns-1)*26)/columns;
    int shown=0;
    for(int i=0;i<int(s.entries.size());++i){
        auto& e=s.entries[i];auto& p=s.filter==ext::Installed&&e.installed?e.installed:e.display();
        if(s.filter==ext::Installed&&!e.installed)continue;
        if(s.filter==ext::Updates&&(!e.update()||e.blocked))continue;
        if((categories||s.filter==ext::Browse)&&(!e.offered||e.blocked))continue;
        if(categories&&!s.category.empty()&&p.category!=s.category)continue;
        if(!search.empty()&&!searchKey(wide(p.name+" "+p.author+" "+p.category+" "+p.description+" "+p.id)).contains(search))continue;
        if(!shown&&s.filter==ext::Browse&&search.empty()&&p.bundle&&p.bundle->images.contains("cover.png")){
            float height=std::min(285.f,w*.315f);
            Rect card{x,y,w,height};
            auto reveal=storeEnter(card,1);
            auto& feature=node(action(ext::Details,i),card,wide(p.name));
            storeArtwork(feature,p,card.inset(reduce?0:2*feature.press.unit()),9);
            y+=height+22;
            line(L"Featured plugins",36,true);
        }
        Rect r{x+(shown%columns)*(tile+26),y,tile,88};
        if(++shown%columns==0)y+=89;
        if(screen(r).intersect(scroller).h<=0)continue;
        auto reveal=storeEnter(r,shown+1);
        auto& c=node(action(ext::Details,i),r,wide(p.name));
        const float push=reduce?0.f:c.press.unit();
        auto squeeze=1-.014f*push;
        ItemScope pressMotion(*this,pose.then({r.cx()*(1-squeeze),r.cy()*(1-squeeze),squeeze}));
        canvas.box(r,7,theme.ink.alpha(c.hover.unit()*.04f+push*.05f));
        Rect badge{r.x+3,r.y+13,62,62};
        if(!reduce)badge=badge.inset(2*c.press.unit()-1.15f*c.hover.unit()).move(0,-1.7f*c.hover.unit());
        c.artwork=screen(badge);
        storeEmblem(p,badge,12);
        canvas.text(wide(p.name),{r.x+80,r.y+9,tile-180,26},16,theme.ink,670);
        canvas.text(wide(p.description),{r.x+80,r.y+34,tile-180,20},13,theme.sub);
        auto version=e.update()?"Installed "+e.installed.version+"  →  "+e.offered.version:p.version;
        canvas.text(wide(p.author+"   ·   "+version),{r.x+80,r.y+55,tile-175,19},12,theme.sub,540);
        auto label=e.blocked?L"Blocked":!p.compatible()?(p.edition=="full"?L"Full only":p.edition=="lite"?L"Lite only":L"Unavailable"):
            e.update()?L"Update":e.installed?L"Open":L"Get";
        Rect tag{r.r()-86,r.cy()-14,82,28};
        if(!reduce)tag=tag.inset(1.5f*c.press.unit());
        canvas.box(tag,12,blue.alpha(.09f+.055f*c.hover.unit()));canvas.text(label,tag,13,blue,700,Mid);
        canvas.line(r.x+80,r.b(),r.r(),r.b(),1,theme.ink.alpha(.10f));
    }
    if(shown%columns)y+=89;
    if(!shown)line(!search.empty()?L"No matching plugins":s.filter==ext::Updates?L"All plugins are up to date":L"No plugins here yet",55);
    y+=18;
    if(s.filter==ext::Installed&&shown)item(ext::AllOff,L"Disable all plugins");
    line(s.status);

}
}
