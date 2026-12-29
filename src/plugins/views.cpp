// SPDX-License-Identifier: GPL-3.0-only
#include "plugins/views.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace pm::plugins::views {
namespace {
bool identifier(Name word){
    return !word.empty()&&word.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-_")==Name::npos;
}
Name trim(Name s){
    while(!s.empty()&&s.front()==' ')s.remove_prefix(1);
    while(!s.empty()&&s.back()==' ')s.remove_suffix(1);
    return s;
}
// A null node validates the same grammar used by the matcher.
bool compound(Name s,const Element* e){
    if(s.empty())return false;
    auto end=s.find_first_of("#.:");
    auto tag=s.substr(0,end);
    if(!tag.empty()&&tag!="*"&&(!identifier(tag)||(e&&e->tag!=tag)))return false;
    while(end!=Name::npos){
        char kind=s[end];
        s.remove_prefix(end+1);end=s.find_first_of("#.:");
        auto word=s.substr(0,end);
        if(!identifier(word))return false;
        if(kind=='#'){if(e&&e->id!=word)return false;}
        else if(kind=='.'){if(e&&e->role!=word)return false;}
        else if(word=="selected"){if(e&&!e->selected)return false;}
        else if(word=="hover"){if(e&&!e->hovered)return false;}
        else if(word=="pressed"){if(e&&!e->pressed)return false;}
        else if(word=="disabled"){if(e&&!e->disabled)return false;}
        else return false;
    }
    return true;
}
bool match(Name s,const Element* e){
    s=trim(s);
    auto split=s.find_last_of(" >");
    if(split==Name::npos)return compound(s,e);
    if(!compound(s.substr(split+1),e))return false;
    auto prefix=trim(s.substr(0,split+1));
    bool direct=prefix.ends_with('>');
    if(direct)prefix.remove_suffix(1);
    if(!e)return match(prefix,nullptr);
    for(auto p=e->parent;p;p=direct?nullptr:p->parent)
        if(match(prefix,p))return true;
    return false;
}
constexpr float gap=6;
}
bool Element::matches(Name selector)const{
    return selector.size()<=160&&match(selector,this);
}
const Element* Element::closest(Name selector)const{
    for(auto p=this;p;p=p->parent)if(p->matches(selector))return p;
    return nullptr;
}
Document::Document(float width,float height,Name page,bool music){
    elements.push_back({"window","window",music?"apple":"material",nullptr,{0,0,width,height}});
    for(auto id:{"titlebar","sidebar","page","player","dialog","island"})
        append(root(),"region",id,Name(id)=="page"?page:Name(id),{});
}
Element& Document::region(Name id){
    for(size_t i=1;i<=6;++i)if(elements[i].id==id)return elements[i];
    throw std::invalid_argument("Unknown UI region");
}
Element& Document::append(const Element& parent,Name tag,Name id,Name role,Rect bounds,View text,int key){
    elements.push_back({std::string(tag),std::string(id),std::string(role),&parent,bounds,Str(text),key});
    if(key)controls[key]=&elements.back();
    return elements.back();
}
const Element* Document::querySelector(Name selector)const{
    for(auto& e:elements)if(e.present&&e.matches(selector))return &e;
    return nullptr;
}
std::vector<const Element*> Document::querySelectorAll(Name selector)const{
    std::vector<const Element*> result;
    for(auto& e:elements)if(e.present&&e.matches(selector))result.push_back(&e);
    return result;
}
std::optional<Rule> Document::rule(const Element& e)const{
    std::optional<Rule> result;
    for(auto& r:rules)if(e.matches(r.selector)){
        Style next=r.style;
        if(r.editor)try{r.editor(e,next);}catch(...){if(failed)failed(r.owner);continue;}
        if(!result)result.emplace();
        auto& s=result->style;
        if(next.background)s.background=next.background;
        if(next.foreground)s.foreground=next.foreground;
        if(next.radius&&std::isfinite(*next.radius)&&*next.radius>=0)s.radius=next.radius;
        if(next.text&&next.text->size()<=512)s.text=std::move(next.text);
        if(next.icon)s.icon=next.icon;
        if(next.paint){s.paint=std::move(next.paint);result->owner=r.owner;}
    }
    return result;
}
bool Document::edit(Name selector,Editor editor){
    if(!editor||!style(selector,{}))return false;
    rules.back().editor=std::move(editor);
    return true;
}
bool Document::style(Name selector,Style s){
    if(owner.empty()||rules.size()>=128||selector.size()>160||!match(selector,nullptr)||
       (s.radius&&(!std::isfinite(*s.radius)||*s.radius<0))||(s.text&&s.text->size()>512))return false;
    rules.push_back({std::string(selector),owner,std::move(s)});
    return true;
}
int Document::sidebarCount()const{
    return int(std::ranges::count_if(slots,[](auto& s){return s.icon!=0;}));
}
Slot* Document::navigation(int index){
    for(auto& s:slots)if(s.icon&&index--==0)return &s;
    return nullptr;
}
bool Document::add(Accessory item,wchar_t icon,bool selected){
    if(owner.empty()||slots.size()>=32||!identifier(item.id)||item.id.size()>48||
       item.label.empty()||item.label.size()>128||(!icon&&!item.paint)||!std::isfinite(item.width)||
       !std::isfinite(item.minimum)||item.minimum<24||item.width<item.minimum||item.width>1024)return false;
    uint64_t key=14695981039346656037ull;
    for(unsigned char c:owner+"/"+item.id)key=(key^c)*1099511628211ull;
    if(!key||accessory(key))return false;
    slots.push_back({std::move(item),icon,selected,owner,key});
    return true;
}
const Slot* Document::accessory(uint64_t key)const{
    for(auto& s:slots)if(s.key==key)return &s;
    return nullptr;
}
float Document::preferred(Edge edge)const{
    float width=0;
    for(auto& s:slots)if(!s.icon&&s.edge==edge)width+=s.width+gap;
    return width;
}
Rect Document::fitSearch(Rect base,float left,float right,float minSearch)const{
    if(slots.empty()||right-left<minSearch||base.w<=0)return base;
    float l=preferred(Edge::Leading),r=preferred(Edge::Trailing);
    if(l+r==0)return base;
    float spare=right-left-minSearch;
    if(l+r>spare){float k=spare/(l+r);l*=k;r*=k;}
    float width=std::min(base.w,std::max(minSearch,right-left-l-r));
    float x=std::clamp(base.cx()-width*.5f,left+l,std::max(left+l,right-r-width));
    return {x,base.y,width,base.h};
}
Lanes Document::arrange(Edge edge,float left,float right,float cy){
    std::vector<Slot*> chosen;
    for(auto& s:slots)if(!s.icon&&s.edge==edge){s.bounds={};chosen.push_back(&s);}
    std::stable_sort(chosen.begin(),chosen.end(),[](auto a,auto b){return a->priority>b->priority;});
    float room=right-left;
    for(auto p:chosen){
        if(room<p->minimum+gap)continue;
        p->bounds.w=p->minimum;room-=p->minimum+gap;
    }
    for(auto p:chosen)if(p->bounds.w>0){
        float extra=std::min(room,p->width-p->minimum);
        room-=extra;
        float w=p->minimum+extra;
        if(edge==Edge::Trailing)right-=w;
        p->bounds={edge==Edge::Leading?left:right,cy-17,w,34};
        if(edge==Edge::Leading)left+=w+gap;
        else right-=gap;
    }
    return {left,right};
}
}
