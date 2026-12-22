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
        {L"Equalizer",{L"E"}},
        {L"Go back",{L"Backspace"}},
        {L"Close or go back",{L"Esc"}}
    }},
    {ic::library_music,L"Library",{
        {L"Open music files",{L"Ctrl",L"O"}},
        {L"Add a folder",{L"Ctrl",L"Shift",L"O"}},
        {L"New playlist",{L"Ctrl",L"N"}},
        {L"Like or unlike",{L"Ctrl",L"L"}},
        {L"Add bookmark",{L"Ctrl",L"B"}}
    }},
    {ic::volume_up,L"Player",{
        {L"Volume up 5%",{L"↑"}},
        {L"Volume down 5%",{L"↓"}},
        {L"Mute or unmute",{L"M"}},
        {L"Show lyrics",{L"L"}},
        {L"Expand or collapse",{L"F"}},
        {L"Full screen",{L"F11"}}
    }},
    {ic::bolt,L"Pulse",{
        {L"Open Pulse",{L"Ctrl",L"G"}},
        {L"Hit or hold a note",{L"Z",L"or",L"X"}},
        {L"Start, pause or resume",{L"Space"}},
        {L"Start or resume",{L"Enter"}},
        {L"Restart when stopped",{L"R"}},
        {L"Pause or exit",{L"Esc"}},
        {L"Mute or unmute",{L"M"}},
        {L"Toggle hit sounds",{L"S"}},
        {L"Full screen",{L"F11"}}
    }},
    {ic::tune,L"Focused controls",{
        {L"Next control",{L"Tab"}},
        {L"Previous control",{L"Shift",L"Tab"}},
        {L"Activate",{L"Enter",L"or",L"Space"}},
        {L"Context menu",{L"Menu"}},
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
    {ic::graphic_eq,L"Lists & Remix",{
        {L"Open Remix",{L"Ctrl",L"R"}},
        {L"Page up",{L"PgUp"}},
        {L"Page down",{L"PgDn"}},
        {L"Jump to top",{L"Home"}},
        {L"Jump to bottom",{L"End"}},
        {L"Move reorder handle",{L"↑",L"or",L"↓"}},
        {L"Hold on Compare",{L"Space"}},
        {L"Cancel cover drag",{L"Esc"}}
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
};
struct Card {
    Rect box;
    std::vector<Row> rows;
};
}

void App::shortcutButton(Rect r){
    auto& n=node(A::Shortcuts,r,L"Keyboard shortcuts");
    auto b=r.inset(1.5f*n.press.unit()-.75f*n.hover.unit());
    float radius=b.h*(.5f-.12f*n.press.unit());
    canvas.box(b,radius,theme.high);
    state(n,b,radius,theme.ink);
    canvas.text(L"?",b,b.h*.57f,theme.ink,700,Mid);
}

void App::shortcutPanel(DialogLayer& layer,bool active){
    const auto ink=Color::rgb(0xe6e3ee),accent=Color::rgb(0xc6c2ee),sub=Color::rgb(0xa9a6b7);
    const Rect full{0,0,canvas.w(),canvas.h()};
    const float s=std::clamp(full.w/1460.f,1.f,1.75f);
    const float margin=std::clamp(full.w*.05f,16.f,130.f);
    const float pad=(full.w<800?14.f:20.f)*s,gap=11*s;
    const float width=full.w-2*margin,inside=width-2*pad;
    const int columns=std::clamp(int((inside+gap)/(240*s)),1,5);
    const float column=(inside+gap)/columns-gap;
    const float inset=12*s,header=45*s,cardHeader=52*s;
    const float font=14*s,keySize=11.5f*s;
    const auto term=normalized(input);
    std::array<Card,std::size(sections)> cards{};
    std::array<float,5> heights{},unfiltered{};
    auto place=[&](auto& levels,float height){
        auto shortest=std::min_element(levels.begin(),levels.begin()+columns);
        Rect box{float(shortest-levels.begin())*(column+gap),*shortest,column,height};
        *shortest+=height+gap;
        return box;
    };
    // Measure the unfiltered grid too so that typing never moves the search field.
    for(size_t i=0;i<cards.size();++i){
        auto& card=cards[i];
        auto& section=sections[i];
        bool whole=term.empty()||normalized(section.title).contains(term);
        float height=cardHeader+inset,original=height;
        for(auto& item:section.rows){
            if(item.name.empty())break;
            Row row{&item};
            for(size_t j=0;j<item.keys.size()&&!item.keys[j].empty();++j){
                auto key=item.keys[j];
                float text=canvas.text(key,{0,0,200,30*s},keySize,{},500);
                row.widths[j]=key==L"or"?text:std::max(20*s,text+12*s);
                row.keysWidth+=row.widths[j]+(j?3*s:0);
            }
            float space=column-2*inset-row.keysWidth-7*s;
            DWRITE_TEXT_METRICS size{};
            canvas.typeset(item.name,space,120*s,font,500,Left,0,true)->GetMetrics(&size);
            row.height=std::max(26*s,size.height+5*s);
            original+=row.height;
            if(!whole&&!normalized(item.name).contains(term)&&!normalized(describe(item)).contains(term))continue;
            card.rows.push_back(row);
            height+=row.height;
        }
        place(unfiltered,original);
        if(!card.rows.empty())card.box=place(heights,height);
    }
    float total=*std::max_element(heights.begin(),heights.end())-gap;
    float natural=*std::max_element(unfiltered.begin(),unfiltered.end())-gap+3*pad+header;
    float height=std::min(natural,full.h-2*std::clamp(full.h*.06f,16.f,96.f));
    float u=layer.reveal.unit();
    auto shell=full.center(width,height).move(0,12*(1-u));
    auto body=shell.inset(pad);
    Rect area{body.x,body.y+header+pad,body.w,body.h-header-pad};
    if(active){popup=shell;menuList=area;}
    auto& list=layer.scroll;
    list.bounds(std::max(0.f,total-area.h),area.h,reduce);
    canvas.box(full,0,Color::rgb(0).alpha(.95f*u));
    if(u<1)canvas.mask(shell,21*s,u);
    canvas.box(shell,21*s,Color::rgb(0x0a0a0c));
    hitClip=shell;
    Rect mark{body.x,body.y,header,header};
    canvas.circle(mark.cx(),mark.cy(),header/2,accent);
    canvas.icon(ic::keyboard,mark,21*s,Color::rgb(0x414062));
    Rect search{body.r()-46*s,mark.cy()-20*s,std::min(300*s,inside-274*s),40*s};
    search.x-=search.w;
    Rect headingBox{mark.r()+12*s,mark.y+s,search.x-mark.r()-20*s,25*s};
    canvas.text(L"Keyboard shortcuts",headingBox,17*s,ink,610);
    canvas.text(L"Esc to close",headingBox.move(0,19*s),13*s,sub);
    auto& field=node(A::Field,search,L"Search shortcuts");
    field.edit=true;
    canvas.box(search,20*s,Color::rgb(0x17171f));
    canvas.icon(ic::search,{search.x,search.y,39*s,search.h},17*s,sub);
    Rect text{search.x+37*s,search.y,search.w-(input.empty()?50:76)*s,search.h};
    if(input.empty())canvas.text(L"Search shortcuts",text.move(2,0),14*s,sub);
    if(active&&typing){
        focus=field.key;
        editText(text,input,ink,accent);
    }else canvas.text(input,text,15,ink);
    if(keyboard&&focus==field.key)canvas.box(search,20*s,accent,1.5f);
    if(!input.empty())button(A::ClearSearch,{search.r()-36*s,search.cy()-16*s,32*s,32*s},ic::close,L"Clear shortcut search",{},sub,17*s);
    button(A::Cancel,{body.r()-38*s,search.cy()-19*s,38*s,38*s},ic::close,L"Close shortcuts",{},sub,21*s);

    canvas.clip(area);hitClip=area;
    if(total<=0){
        auto empty=area.center(area.w,36*s);
        node({A::Text,std::size(sections)},empty,L"No shortcuts found");
        canvas.icon(ic::manage_search,empty.move(0,-40*s),34*s,accent);
        canvas.text(L"No shortcuts found",empty,18*s,ink,620,Mid);
        canvas.text(L"Try another action or key.",empty.move(0,29*s),14*s,sub,500,Mid);
    }
    for(size_t i=0;i<cards.size();++i){
        auto& card=cards[i];
        auto box=card.box.move(area.x,area.y-list.get());
        if(card.rows.empty()||box.b()<=area.y||box.y>=area.b())continue;
        canvas.box(box,12*s,Color::rgb(0x141418));
        auto inner=box.inset(inset);
        Rect badge{inner.x,inner.y,32*s,32*s};
        canvas.circle(badge.cx(),badge.cy(),badge.w/2,Color::rgb(0x504f73));
        canvas.icon(sections[i].icon,badge,17*s,Color::rgb(0xe4e1ff));
        canvas.text(sections[i].title,{badge.r()+9*s,badge.y,inner.w-41*s,badge.h},14.5f*s,accent,590);
        float y=box.y+cardHeader;
        for(auto& row:card.rows){
            Rect line{inner.x,y,inner.w,row.height};
            y=line.b();
            if(line.b()<=area.y||line.y>=area.b())continue;
            auto& item=*row.item;
            float x=inner.r()-row.keysWidth;
            canvas.text(item.name,{line.x,line.y,x-line.x-7*s,line.h},font,ink,500,Left,0,true);
            for(size_t j=0;j<item.keys.size()&&row.widths[j];++j){
                Rect key{x,line.cy()-10*s,row.widths[j],20*s};
                if(item.keys[j]!=L"or")canvas.box(key,6*s,Color::rgb(0x39384c));
                canvas.text(item.keys[j],key,keySize,Color::rgb(0xc5c3d9),500,Mid);
                x=key.r()+3*s;
            }
            auto& info=node({A::Text,i,int(&item-sections[i].rows)},line,item.name);
            info.status=describe(item);
        }
    }
    canvas.unclip();
    if(list.maximum()>0){
        float thumb=std::max(28.f,area.h*area.h/total);
        float y=area.y+(area.h-thumb)*std::clamp(list.get()/float(list.maximum()),0.f,1.f);
        canvas.box({area.r()+pad*.45f-2,y,4,thumb},2,accent.alpha(.48f));
    }
    if(u<1)canvas.unmask();
    hitClip=full;
}
}
