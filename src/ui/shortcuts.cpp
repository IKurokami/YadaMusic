#include "ui/app.h"

namespace pm {
namespace {
// A row describes a chord. "or" separates alternatives, not simultaneous keys.
struct Shortcut {
    View name;
    std::array<View,5> keys;
};
struct Section {
    wchar_t icon;
    View title;
    Shortcut rows[9];
};
constexpr Section sections[]{
    {ic::play_circle,L"Playback",{
        {L"Play or pause",{L"Space"}},
        {L"Previous song",{L"Ctrl",L"←"}},
        {L"Next song",{L"Ctrl",L"→"}},
        {L"Back 5 seconds",{L"←"}},
        {L"Forward 5 seconds",{L"→"}},
        {L"Shuffle",{L"S"}},
        {L"Cycle repeat mode",{L"R"}}
    }},
    {ic::grid_view,L"Navigation",{
        {L"Keyboard shortcuts",{L"?",L"or",L"F1"}},
        {L"Navigation drawer",{L"Ctrl",L"D"}},
        {L"Control center",{L"Ctrl",L"J"}},
        {L"Settings",{L"Ctrl",L","}},
        {L"Play queue",{L"Q"}},
        {L"Go back",{L"Backspace"}},
        {L"Close or go back",{L"Esc"}}
    }},
    {ic::library_music,L"Library",{
        {L"Open music files",{L"Ctrl",L"O"}},
        {L"Add a folder",{L"Ctrl",L"Shift",L"O"}},
        {L"New playlist",{L"Ctrl",L"N"}},
        {L"Play focused song next",{L"Ctrl",L"Enter"}},
        {L"Queue focused song",{L"Ctrl",L"Shift",L"Enter"}},
        {L"Like or unlike",{L"Ctrl",L"L"}},
        {L"Add bookmark",{L"Ctrl",L"B"}}
    }},
    {ic::volume_up,L"Player",{
        {L"Volume up 5%",{L"↑"}},
        {L"Volume down 5%",{L"↓"}},
        {L"Mute or unmute",{L"M"}},
        {L"Show lyrics",{L"L"}},
        {L"Expand or collapse",{L"F"}},
        {L"Full screen",{L"F11"}},
        {L"Open Mini Player",{L"Ctrl",L"Shift",L"P"}}
    }},
#if YADA_FULL
    {ic::bolt,L"Pulse",{
        {L"Choose difficulty in osu! Library",{L"Ctrl",L"G"}},
        {L"Play or pause",{L"Space"}},
        {L"Seek 5 seconds",{L"←",L"or",L"→"}},
        {L"Return to player",{L"Esc"}},
        {L"Full screen",{L"F11"}}
    }},
#endif
    {ic::tune,L"Focused controls",{
        {L"Next control",{L"Tab"}},
        {L"Previous control",{L"Shift",L"Tab"}},
        {L"Activate",{L"Enter",L"or",L"Space"}},
        {L"Context menu",{L"Menu"}},
        {L"Interactive preview",{L"Shift",L"F10"}},
        {L"Increase slider",{L"↑",L"or",L"→"}},
        {L"Decrease slider",{L"↓",L"or",L"←"}},
        {L"Minimum",{L"Home"}},
        {L"Maximum",{L"End"}}
    }},
    {ic::history,L"Recents",{
        {L"Show recents",{L"Ctrl",L"M"}},
        {L"Quick switch",{L"Ctrl",L"Tab"}},
        {L"Switch back",{L"Ctrl",L"Shift",L"Tab"}},
        {L"Select a card",{L"←",L"or",L"→"}},
        {L"Open card",{L"Enter"}},
        {L"Dismiss card",{L"Delete",L"or",L"↑"}}
    }},
    {ic::edit_note,L"Text editing",{
        {L"Select all",{L"Ctrl",L"A"}},
        {L"Copy",{L"Ctrl",L"C"}},
        {L"Cut",{L"Ctrl",L"X"}},
        {L"Paste",{L"Ctrl",L"V"}},
        {L"Undo",{L"Ctrl",L"Z"}},
        {L"Redo",{L"Ctrl",L"Y"}},
        {L"Submit form",{L"Enter"}}
    }},
#if YADA_FULL
    {ic::graphic_eq,L"Lists & Remix",{
        {L"Open Remix",{L"Ctrl",L"R",L"or",L"E"}},
        {L"DJ keys in Remix",{L"Ctrl",L"/"}},
#else
    {ic::graphic_eq,L"Lists & equalizer",{
        {L"Open equalizer",{L"Ctrl",L"R",L"or",L"E"}},
#endif
        {L"Page up",{L"PgUp"}},
        {L"Page down",{L"PgDn"}},
        {L"Jump to top",{L"Home"}},
        {L"Jump to bottom",{L"End"}},
        {L"Move reorder handle",{L"↑",L"or",L"↓"}},
#if YADA_FULL
        {L"Hold on Compare",{L"Space"}},
        {L"Cancel cover drag",{L"Esc"}}
#endif
    }},
    {ic::search,L"Search",{
        {L"Find music",{L"Ctrl",L"K",L"or",L"Ctrl",L"F"}},
        {L"Next suggestion",{L"↓",L"or",L"Tab"}},
        {L"Previous suggestion",{L"↑",L"or",L"Shift",L"Tab"}},
        {L"Open result",{L"Enter"}},
        {L"Close search",{L"Esc"}}
    }},
    {ic::headphones,L"Media keys",{
        {L"Play or pause",{L"Play/Pause"}},
        {L"Previous song",{L"Previous"}},
        {L"Next song",{L"Next"}}
    }},
    {ic::music_cast,L"Listen together",{
        {L"Open listening room",{L"Ctrl",L"T"}},
        {L"Full screen in a room",{L"F11"}},
        {L"Copy invite as host",{L"Ctrl",L"I"}},
#if YADA_FULL
        {L"Share or mute karaoke mic",{L"Ctrl",L"Shift",L"M"}},
#endif
        {L"Back to player · stay in room",{L"Esc"}}
    }}
};

Str normalized(View s){
    Str result;
    for(auto ch:lower(s)){
        if(ch==L'↑')result+=L"up";
        else if(ch==L'↓')result+=L"down";
        else if(ch==L'←')result+=L"left";
        else if(ch==L'→')result+=L"right";
        else if(ch!=L'+'&&!iswspace(ch))result+=ch;
    }
    return result;
}
View keyName(View key){
    if(key==L"↑")return L"Up";
    if(key==L"↓")return L"Down";
    if(key==L"←")return L"Left";
    if(key==L"→")return L"Right";
    return key;
}
Str describe(const Shortcut& shortcut){
    Str result;
    for(auto key:shortcut.keys){
        if(key.empty())break;
        if(key==L"or")result+=L" or ";
        else{
            if(!result.empty()&&result.back()!=L' ')result+=L" + ";
            result+=keyName(key);
        }
    }
    return result;
}
struct Row {
    const Shortcut* item;
    float height{},keysWidth{};
    std::array<float,5> widths{};
    shortcutMotion::Cue cue;
};
struct SectionLayout {
    Rect box;
    std::vector<Row> rows;
};

void tileBackground(Canvas& canvas,Rect full,const Theme& theme,float progress){
    if(full.w<=0||full.h<=0)return;
    const shortcutMotion::TileGrid grid(full.w,full.h);
    std::vector<Canvas::SceneTile> tiles;
    tiles.reserve((grid.rows+1)*(grid.columns+1));
    for(int row=grid.rows;row>=0;--row){
        for(int col=0;col<=grid.columns;++col){
            auto tile=grid.tile(row,col,progress);
            if(tile.opacity>0)tiles.push_back(tile);
        }
    }
    std::stable_sort(tiles.begin(),tiles.end(),[](const auto& a,const auto& b){
        return a.elevation<b.elevation;
    });
    if(season::festive())for(auto& tile:tiles)tile.elevation=0;
    canvas.sceneTiles(tiles,theme);
}
}

void App::cornerButton(Rect r){
    if(!canvas.bigSur){
        button({A::Nav,Id(Page::Settings)},r,ic::settings,L"Settings",theme.high,theme.ink,22,20,false,dest.page==Page::Settings);
        return;
    }
    auto& n=node(A::Shortcuts,r,L"Keyboard shortcuts");
    auto b=r.inset(1.5f*n.press.unit()-.75f*n.hover.unit());
    float radius=b.h*(.5f-.12f*n.press.unit());
    canvas.box(b,radius,theme.high);
    state(n,b,radius,theme.ink);
    canvas.text(L"?",b,b.h*.57f,theme.ink,700,Mid);
}

void App::shortcutHeader(DialogLayer& layer,float s,float margin,float top,bool active){
    const float w=canvas.w(),offset=layer.scroll.get();
    const bool narrow=w<800;
    const float chip=(narrow?34:38)*s,edge=18*s;
    const float font=(narrow?19:25)*s,markSize=(narrow?46:54)*s;
    const float titleWidth=markSize+16*s+canvas.text(L"Keyboard shortcuts",{0,0,w,40*s},font,{},700);
    const float toolsWidth=std::min(378*s,w-2*margin-titleWidth-16*s);
    // Travel up with the first group. By the time it reaches the top,
    // both clusters fit in the gutters and the whole viewport is usable.
    const float fold=flow::smooth((offset-top+18*s)/(48*s));
    const float y=std::max(12*s,top-offset);
    const float fade=layer.shortcuts.opacity(layer.shortcuts.arrival(y/canvas.h()),.085f)
        *layer.shortcuts.visibility(y/canvas.h());
    const auto target=byKey(hot);
    const auto hovered=target&&!touching&&active?target->action.type:A::None;
    const bool docked=fold>.5f;
    const bool editing=docked&&active&&typing&&(textDragging||editor.composing());
    layer.titleHover.to(docked&&hovered==A::Shortcuts);
    layer.searchHover.to(docked&&(hovered==A::Field||hovered==A::ClearSearch||hovered==A::Cancel||editing));
    tick(layer.titleHover,{650,.94});
    tick(layer.searchHover,{650,.94});

    // The outside edges stay put during hover, so the pointer can move
    // from the sticker into the glass without leaving the hit region.
    auto cluster=[&](bool left,float width,float hover){
        float collapsed=left&&narrow?chip:2*chip+2*s;
        float extent=std::lerp(collapsed,width+16*s,hover);
        Rect natural{left?margin:w-margin-width,y,width,56*s};
        Rect dock{left?edge:w-edge-extent,y,extent,std::lerp(chip,64*s,hover)};
        auto r=mix(natural,dock,fold);
        if(fold>0&&fade>0){
            float radius=r.h*.5f;
            canvas.panelGlass(r,radius,theme,mx,my,hover*fold*fade);
            canvas.box(r,radius,mix(theme.high,theme.surface,hover).alpha(fade*fold*(1-.14f*hover)));
            if(!canvas.bigSur&&!season::festive())canvas.box(r.inset(.5f),radius-.5f,theme.ink.alpha(.18f*fold*hover*fade),1);
        }
        return r;
    };
    float titleHover=layer.titleHover.unit(),searchHover=layer.searchHover.unit();
    auto titleBox=cluster(true,titleWidth,titleHover);
    auto tools=cluster(false,toolsWidth,searchHover);
    Canvas::GlassItems lit(canvas,std::max(titleHover,searchHover)*fold*fade);
    // Glass samples the page outside of any Direct2D opacity layer.
    if(fade<1)canvas.mask({0,0,w,canvas.h()},0,fade);
    float titleOpen=1-fold*(1-titleHover),toolsOpen=1-fold*(1-searchHover);
    float d=std::lerp(chip,markSize,titleOpen);
    Rect mark{titleBox.x+6*s*fold*titleHover,titleBox.cy()-d/2,d,d};
    if(fold>0){
        auto& back=node(A::Shortcuts,titleBox,L"Back to top");
        back.hideTooltip=true;
        state(back,titleBox,titleBox.h*.5f,theme.ink);
    }
    canvas.form(mark,theme.accent,shape::Form::Cookie,titleOpen,0,shape::Start::Circle);
    canvas.icon(ic::keyboard,mark,d*.52f,theme.onAccent);
    float x=mark.r()+12*s,caption=titleWidth-markSize-12*s;
    float fit=std::min(1.f,(titleBox.r()-x-6*s*fold*titleHover)/caption);
    float opacity=flow::smooth((fit-.48f)/.24f);
    if(!narrow&&fit<.48f){
        float arrow=flow::smooth((.48f-fit)/.16f);
        canvas.icon(ic::arrow_upward,{titleBox.r()-chip,mark.y,chip,mark.h},18*s,theme.ink.alpha(arrow));
    }
    if(opacity>0){
        ItemScope label{*this,pose.then({x,titleBox.cy(),fit})};
        Rect heading{0,-27*s,caption,32*s};
        canvas.text(L"Keyboard shortcuts",heading,font,theme.ink.alpha(opacity),700);
        canvas.text(docked?L"Back to top":L"Esc to close",heading.move(0,26*s),13*s,theme.sub.alpha(opacity),500);
    }

    float pad=8*s*fold*searchHover;
    float size=std::lerp(chip,44*s,toolsOpen);
    // Mirror the search icon's inset throughout expansion. Keep the
    // outside padding clickable as the glass grows under the pointer.
    Rect close{tools.r()-pad-size,tools.cy()-size/2,size,size};
    Rect search{tools.x+pad,tools.cy()-size/2,close.x-tools.x-pad-std::lerp(2*s,10*s,toolsOpen),size};
    auto& field=node(A::Field,{tools.x,tools.y,close.x-tools.x,tools.h},L"Search shortcuts");
    field.edit=true;
    canvas.icon(ic::search,{search.x,search.y,size,size},std::lerp(19*s,22*s,toolsOpen),theme.ink);
    Rect text{search.x+size,search.y,search.w-size-(input.empty()?14:38)*s,search.h};
    if(active){
        textBox={};
        if(typing)focus=field.key;
    }
    if(text.w>12*s){
        if(input.empty()){
            float zoom=std::min(1.f,text.w/(138*s));
            ItemScope hint{*this,pose.then({text.x+2,text.cy(),zoom})};
            canvas.text(L"Search shortcuts",{0,-15*s,138*s,30*s},15*s,theme.sub.alpha(flow::smooth((zoom-.55f)/.25f)));
        }
        if(active&&typing)editText(text,input,theme.ink,theme.accent);
        else canvas.text(input,text,15,theme.ink);
        if(!input.empty())button(A::ClearSearch,{search.r()-36*s,search.cy()-16*s,32*s,32*s},ic::close,L"Clear shortcut search",{},theme.sub,17*s);
    }
    if(keyboard&&focus==field.key)focusLayer(search,size/2,theme.accent,1.5f);
    auto& dismiss=button(A::Cancel,close,ic::close,L"Close shortcuts",theme.high.alpha(1-fold),theme.ink,21*s);
    dismiss.bounds={close.x,tools.y,tools.r()-close.x,tools.h};
    if(fade<1)canvas.unmask();
}

void App::shortcutPanel(DialogLayer& layer,bool active){
    const Rect full{0,0,canvas.w(),canvas.h()};
    if(active)popup=menuList=full;
    auto& entrance=layer.shortcuts;
    const bool narrow=full.w<800;
    const float s=std::clamp(full.w/1440.f,1.f,1.65f);
    // The two side margins also hold the collapsed header. Rows keep
    // their widths as the header moves, including during a live search.
    const float margin=narrow?36.f:104*s;
    const float left=narrow?58.f:margin,right=narrow?96.f:margin;
    const float gap=(narrow?12:20)*s,inside=full.w-left-right;
    const int columns=std::clamp(int((inside+gap)/(268*s+gap)),2,4);
    const float column=(inside+gap)/columns-gap;
    const float top=(narrow?24:36)*s,first=top+82*s;
    const float inset=(narrow?10:14)*s,heading=44*s,seam=groups::gap*s;
    const float font=(narrow?13.5f:14.5f)*s,keySize=(narrow?11.5f:12.5f)*s;
    const auto term=normalized(input);
    std::array<SectionLayout,std::size(sections)> layouts{};
    std::array<float,4> heights{};
    for(size_t i=0;i<layouts.size();++i){
        auto& group=layouts[i];
        auto& section=sections[i];
#if YADA_FULL
        if(section.title==L"Pulse"&&!pulse.enabled)continue;
#endif
        bool whole=term.empty()||normalized(section.title).contains(term);
        float height=heading-seam;
        for(auto& item:section.rows){
            if(item.name.empty())break;
            if(!canvas.bigSur&&item.name==L"Control center")continue;
            if(!whole&&!normalized(item.name).contains(term)&&!normalized(describe(item)).contains(term))continue;
            Row row{&item};
            for(size_t j=0;j<item.keys.size()&&!item.keys[j].empty();++j){
                auto key=item.keys[j];
                float text=canvas.text(key,{0,0,200,30*s},keySize,{},620);
                row.widths[j]=key==L"or"?text:std::max(24*s,text+12*s);
                row.keysWidth+=row.widths[j]+(j?4*s:0);
            }
            float space=column-2*inset-row.keysWidth-8*s;
            DWRITE_TEXT_METRICS size{};
            canvas.typeset(item.name,space,120*s,font,500,Left,0,true)->GetMetrics(&size);
            row.height=std::max((narrow?38:42)*s,size.height+12*s);
            group.rows.push_back(row);
            height+=row.height+seam;
        }
        if(group.rows.empty())continue;
        auto shortest=std::min_element(heights.begin(),heights.begin()+columns);
        group.box={left+float(shortest-heights.begin())*(column+gap),first+*shortest,column,height};
        *shortest+=height+gap;
    }
    auto& list=layer.scroll;
    const auto rowColor=dark?theme.low:theme.high,keyColor=dark?theme.high:theme.surface;
    float total=*std::max_element(heights.begin(),heights.end());
    list.bounds(first+total-gap+top-full.h,full.h,reduce);
    if(!entrance.done){
        // Use one sequence across all columns. Reserve every row's normal
        // space, but only schedule rows on screen when the menu opens.
        std::vector<shortcutMotion::Cue*> wave;
        for(auto& group:layouts){
            float y=group.box.y+heading;
            for(auto& row:group.rows){
                if(y>=full.h)break;
                row.cue={group.box.x,std::round(y*scale)/scale};
                wave.push_back(&row.cue);
                y+=row.height+seam;
            }
        }
        entrance.schedule(wave);
    }
    if(entrance.sweeping())tileBackground(canvas,full,theme,entrance.progress());
    const bool hoverRows=active&&!hot&&!pressed&&!touching&&!textDragging&&!drag.active&&
        !list.held()&&std::abs(list.velocity())<30;
    if(total==0){
        auto empty=full.center(full.w,36*s);
        float fade=entrance.visibility(.5f);
        if(fade<1)canvas.mask(full,0,fade);
        node({A::Text,std::size(sections)},empty,L"No shortcuts found");
        canvas.icon(ic::manage_search,empty.move(0,-40*s),34*s,theme.accent);
        canvas.text(L"No shortcuts found",empty,18*s,theme.ink,620,Mid);
        canvas.text(L"Try another action or key.",empty.move(0,29*s),14*s,theme.sub,500,Mid);
        if(fade<1)canvas.unmask();
    }
    for(size_t i=0;i<layouts.size();++i){
        auto& group=layouts[i];
        auto box=group.box.move(0,-list.get());
        if(group.rows.empty()||box.y>=full.h||box.b()<=0)continue;
        Rect label{box.x+6*s,box.y,box.w-12*s,heading-6*s};
        const float titleStart=std::max(entrance.arrival(label.y/full.h),group.rows.front().cue.start-shortcutMotion::neutral);
        auto ink=theme.accent.alpha(entrance.opacity(titleStart,.075f)*entrance.visibility(label.y/full.h));
        canvas.icon(sections[i].icon,{label.x,label.y,24*s,label.h},21*s,ink);
        canvas.text(sections[i].title,{label.x+32*s,label.y,label.w-32*s,label.h},17*s,ink,680);
        node({A::Text,i,-1},label,sections[i].title);
        float y=box.y+heading;
        groups::Stack rows{int(group.rows.size())};
        for(auto& row:group.rows){
            Rect line{box.x,y,box.w,row.height};
            y=line.b()+seam;
            auto ends=rows.next(18*s,5*s);
            if(screen(line).b()<=0||screen(line).y>=full.h)continue;
            auto& item=*row.item;
            auto& info=node({A::Text,i,int(&item-sections[i].rows)},line,item.name);
            info.status=describe(item);
            const float opacity=entrance.opacity(row.cue.start)*entrance.visibility(line.y/full.h);
            info.hover.to(opacity==1&&hoverRows&&info.unclipped.has(mx,my));
            tick(info.hover,{460,.83},.001);
            if(opacity<=0)continue;
            if(opacity<1){
                canvas.clip(line.inset(-5*s));
                canvas.mask(line,0,opacity);
            }
            // The wave borrows the actual hover styling, never the pointer
            // state. A real hover can take over without a second animation.
            float h=std::max(info.hover.unit(),entrance.hover(row.cue.start)),lift=reduce?0:h;
            auto face=line.center(line.w+8*s*lift,line.h);
            info.bounds=screen(face).intersect(hitClip);
            groupCell(face,groups::morphEnds(ends,face.w,face.h,.75f*lift),mix(rowColor,theme.accent,.14f*h));
            float x=line.r()-inset-row.keysWidth;
            Rect name{line.x+inset,line.y,x-line.x-inset-8*s,line.h};
            canvas.text(item.name,name.move(4*s*lift,0),font,theme.ink,500,Left,0,true);
            x+=4*s*lift;
            for(size_t j=0;j<item.keys.size()&&row.widths[j];++j){
                Rect key{x,line.cy()-12*s,row.widths[j],24*s};
                bool alternative=item.keys[j]==L"or";
                if(!alternative){
                    if(!season::festive())canvas.box(key.move(0,1.5f*s),7*s,mix(theme.muted,theme.accent,.35f*h));
                    key=key.move(0,-2.5f*s*lift);
                    canvas.box(key,7*s,mix(keyColor,theme.tint,h));
                    if(!season::festive())canvas.box(key.inset(.4f*s),6.6f*s,theme.ink.alpha(.08f),.8f*s);
                }
                canvas.text(item.keys[j],key,keySize,alternative?theme.sub:mix(theme.ink,theme.onTint,h),620,Mid);
                x=key.r()+4*s;
            }
            if(opacity<1){canvas.unmask();canvas.unclip();}
        }
    }
    shortcutHeader(layer,s,margin,top,active);
    if(active)guideScroll(list,{full.r()-18,10,16,full.h-20},L"Scroll shortcuts",
        .4f*entrance.opacity(entrance.arrival(0))*entrance.visibility(0));
}
}
