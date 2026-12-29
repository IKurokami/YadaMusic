// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "plugins/views.h"

namespace pm {
namespace {
using namespace plugins::views;
Name role(Action a){
    switch(a.type){
    case A::Nav:{
        constexpr Name names[]={"home","library","liked","playlists","history","settings","lyrics",
            "queue","search","collection","daily","stats","bookmarks","radio","duplicates","music",
            "accounts","remix","osu","plugins"};
        static_assert(std::size(names)==size_t(Page::Plugins)+1);
        return a.arg<std::size(names)?names[a.arg]:"navigation";
    }
    case A::Play:case A::IslandPlay:return "play";
    case A::Previous:case A::IslandPrevious:return "previous";
    case A::Next:case A::IslandNext:return "next";
    case A::Search:return "search";
    case A::ClearSearch:return "clear-search";
    case A::Back:return "back";
    case A::Like:return "like";
    case A::Shuffle:return "shuffle";
    case A::Repeat:return "repeat";
    case A::Lyrics:return "lyrics";
    case A::Queue:return "queue";
    case A::Volume:return "volume";
    case A::Seek:return "seek";
    case A::Mute:return "mute";
    case A::Tab:return "tab";
    case A::Text:return "text";
    case A::More:return "more";
    case A::Sort:return "sort";
    case A::Import:return "import";
    case A::Listen:return "listen";
    case A::Close:return "close";
    case A::Maximize:return "maximize";
    case A::Minimize:return "minimize";
    case A::Select:case A::MusicRow:return "song";
    case A::Collection:return "collection";
    case A::NativeAccessory:return "accessory";
    default:return "control";
    }
}
bool invokePainter(Document& document,Name owner,const Painter& painter,Paint& p,bool& moving){
    p.canvas.clip(p.rect);
    try{painter(p);}
    catch(...){
        p.canvas.unclip();
        document.failed(owner);
        return false;
    }
    p.canvas.unclip();
    moving|=p.animate&&!p.reduced;
    return true;
}
}
void UI::nativeNode(const Control& n){
    auto& doc=*nativeUI;
    Name region=scope==1||scope==93?"sidebar":scope==0?"titlebar":scope==5?"player":
        scope==11?"island":scope==22||(scope>=40&&scope<60)?"dialog":"page";
    auto kind=role(n.action);
    Name tag=n.action.type==A::NativeAccessory?"accessory":n.action.type==A::Text?"label":
        (n.action.type==A::Seek||n.action.type==A::Volume)?"slider":"button";
    auto& e=doc.append(doc.region(region),tag,{},kind,n.bounds,n.label,n.key);
    if(n.action.type==A::NativeAccessory)if(auto s=doc.accessory(n.action.arg)){
        e.id=s->owner+"-"+s->id;
        if(s->icon){e.tag="button";e.role="navigation";}
    }
    e.action=n.action.type;e.argument=n.action.arg;e.index=n.action.slot;
    e.hovered=n.key==hot;e.pressed=n.key==pressed;e.selected=n.selected;
}
bool UI::nativeFace(Control& n,Rect r,wchar_t icon,Color bg,Color ink,bool caption,float font){
    if(previewScope||r.w<=0||r.h<=0||n.action.type==A::Plugin||n.action.type==A::SettingsSection||
       n.action.type==A::Close||n.action.type==A::Minimize||n.action.type==A::Maximize)return false;
    auto e=nativeUI->find(n.key);
    if(!e)return false;
    e->bounds=n.bounds;e->disabled=n.disabled;
    if(n.range){e->tag="slider";e->value=n.value;e->minimum=n.lo;e->maximum=n.hi;}
    if(e->tag=="toggle")e->bounds=screen(r);
    auto rule=nativeUI->rule(*e);
    if(!rule)return false;
    auto& s=rule->style;
    auto h=n.hover.unit(),p=n.press.unit();
    if(!s.paint&&(n.range||e->tag=="toggle"))return false;
    if(s.paint){
        Paint paint{canvas,theme,*e,r,clock,h,p,reduce};
        if(!invokePainter(*nativeUI,rule->owner,s.paint,paint,moving))return false;
    }else{
        if(s.text){e->text=n.label=*s.text;caption=true;}
        if(s.icon)icon=*s.icon;
        bg=s.background.value_or(bg);ink=s.foreground.value_or(ink);
        float radius=std::min(s.radius.value_or(canvas.bigSur?8.f:r.h*.5f),std::min(r.w,r.h)*.5f);
        auto face=r.inset(1.5f*p);
        canvas.clip(r);
        canvas.box(face,radius,mix(bg,ink,.08f*h+.09f*p));
        if(icon)canvas.icon(icon,caption?Rect{r.x+5,r.y,25,r.h}:r,caption?17:font,ink,n.selected);
        if(caption){
            float pad=icon?32.f:4.f;
            if(r.w>pad+3)canvas.text(n.label,{r.x+pad,r.y,r.w-pad-3,r.h},font,ink,590,icon?Left:Mid);
        }
        canvas.unclip();
    }
    if(keyboard&&focus==n.key)focusLayer(r,8,theme.accent,1.5f);
    return true;
}
bool App::nativeTitle(Rect r,View text,float size){
    auto& doc=*nativeUI;
    auto& e=doc.append(doc.region("titlebar"),"label","page-title","title",screen(r),text);
    auto rule=doc.rule(e);
    if(!rule)return false;
    auto& s=rule->style;
    if(s.paint){
        Paint paint{canvas,theme,e,r,clock,0,0,reduce};
        return invokePainter(doc,rule->owner,s.paint,paint,moving);
    }
    if(s.text)e.text=*s.text;
    if(s.background)canvas.box(r,std::min(s.radius.value_or(0.f),r.h*.5f),*s.background);
    canvas.text(e.text,r,size,s.foreground.value_or(theme.ink),720,Left,0,false,-.35f);
    return true;
}
int App::nativeSidebarCount()const{
    return nativeUI?nativeUI->sidebarCount():0;
}
void App::nativeSidebar(int index,Rect r,bool compact){
    auto item=nativeUI?nativeUI->navigation(index):nullptr;
    if(!item||previewScope)return;
    item->bounds=r;
    auto& n=node({A::NativeAccessory,item->key},r,item->label,item->selected);
    auto highlight=n.color.unit();
    auto ink=mix(theme.accent,theme.onAccent,highlight);
    auto fill=mix(theme.ink.alpha(.055f*n.hover.unit()+.10f*n.press.unit()),theme.accent,highlight);
    if(nativeFace(n,r,item->icon,fill,ink,!compact,compact?20.f:13.5f))return;
    const bool stacked=compact&&r.h>=34;
    auto face=compact?r.center(std::min(48.f,r.w),std::min(30.f,r.h)).move(0,stacked?-7.f:0.f):r;
    canvas.box(face.inset(n.press.unit()),canvas.bigSur?8.f:14.f,fill);
    animatedIcon(n,item->icon,compact?face:Rect{r.x+8,r.y,24,r.h},compact?20.f:18.f,ink,item->selected);
    if(!compact)canvas.text(item->label,{r.x+39,r.y,r.w-44,r.h},13.5f,
        mix(theme.ink,theme.onAccent,highlight),item->selected?625:515);
    else if(stacked)canvas.text(item->label,{r.x,r.cy()+5,r.w,16},11,theme.ink,575,Mid);
    if(keyboard&&focus==n.key)focusLayer(r,8,theme.accent,1.5f);
}
bool App::nativeIslandLabel(std::string_view id,Str& text,Rect r,float opacity,int weight){
    auto& doc=*nativeUI;
    auto& e=doc.append(doc.region("island"),"label",id,"pulse",screen(r),text);
    auto rule=doc.rule(e);
    if(!rule)return false;
    auto& s=rule->style;
    if(s.text)e.text=text=*s.text;
    if(s.paint){
        Paint paint{canvas,theme,e,r,clock,0,0,reduce};
        return invokePainter(doc,rule->owner,s.paint,paint,moving);
    }
    if(s.background)canvas.box(r,std::min(s.radius.value_or(0.f),r.h*.5f),s.background->alpha(opacity));
    canvas.text(text,r,13,s.foreground.value_or(theme.ink).alpha(opacity),weight,Left,0,true);
    return true;
}
void App::nativeAccessories(float& left,float right,Rect search,float cy){
    auto& doc=*nativeUI;
    const float titleSpace=canvas.bigSur&&!barTitle.empty()?70.f:0.f;
    left=doc.arrange(Edge::Leading,left,search.x-10-titleSpace,cy).left;
    doc.arrange(Edge::Trailing,search.r()+6,right-4,cy);
    for(auto& slot:doc.accessories()){
        auto r=slot.bounds;
        if(slot.icon||r.w<=0)continue;
        auto n=slot.interactive?&node({A::NativeAccessory,slot.key},r,slot.label):nullptr;
        auto e=n?doc.find(n->key):&doc.append(doc.region("titlebar"),"accessory",{},"accessory",screen(r),slot.label);
        if(!e)continue;
        e->id=slot.owner+"-"+slot.id;
        Paint paint{canvas,theme,*e,r,clock,n?n->hover.unit():0,n?n->press.unit():0,reduce};
        if(!invokePainter(doc,slot.owner,slot.paint,paint,moving)){
            if(n)n->disabled=true;
        }else if(n&&keyboard&&n->key==focus)focusLayer(r,8,theme.accent,1.5f);
    }
}
}
