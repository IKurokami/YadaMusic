// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "canvas.h"
#include <deque>
#include <functional>
#include <optional>
#include <string_view>
#include <vector>
#include <unordered_map>

namespace pm { enum class Act; }
namespace pm::plugins::views {
// Private drawing IDs. These symbols are paths, never font lookups.
inline constexpr wchar_t scrobbleSymbol=0xf801,waveSymbol=0xf802,spotifySymbol=0xf803;
using Name=std::string_view;
enum class Edge { Leading, Trailing };
struct Element {
    std::string tag,id,role;
    const Element* parent{};
    Rect bounds{}; // screen-space DIPs in the client
    Str text;
    int key{};
    Act action{};
    uint64_t argument{};
    int index{};
    double value{},minimum{},maximum{};
    bool selected{},hovered{},pressed{},disabled{},present=true;
    bool matches(Name selector)const;
    const Element* closest(Name selector)const;
};
struct Paint {
    Canvas& canvas;
    const Theme& theme;
    const Element& element;
    Rect rect; // local coordinates inside the current canvas transform
    double time;
    float hover,press;
    bool reduced;
    bool animate{};
};
using Painter=std::function<void(Paint&)>;
struct Style {
    std::optional<Color> background,foreground;
    std::optional<float> radius;
    std::optional<Str> text;
    std::optional<wchar_t> icon;
    Painter paint;
};
struct Accessory {
    std::string id;
    Str label;
    Edge edge=Edge::Trailing;
    float width=100,minimum=44;
    int priority{};
    Painter paint;
    bool interactive=true;
};
struct NavigationItem {
    std::string id;
    Str label;
    wchar_t icon{};
    bool selected{};
};
struct Slot : Accessory {
    wchar_t icon{};
    bool selected{};
    std::string owner;
    uint64_t key{};
    Rect bounds{};
};
using Editor=std::function<void(const Element&,Style&)>;
struct Rule {std::string selector,owner;Style style;Editor editor;};
struct Lanes {float left{},right{};};

class Document {
    std::deque<Element> elements;
    std::unordered_map<int,Element*> controls;
    std::vector<Rule> rules;
    std::vector<Slot> slots;
    std::string owner;
    bool add(Accessory accessory,wchar_t icon=0,bool selected=false);
public:
    Document(float width,float height,Name page,bool music);
    Document(const Document&)=delete;
    Document& operator=(const Document&)=delete;
    std::function<void(Name)> failed;
    Element* find(int key)const{
        auto it=controls.find(key);
        return it==controls.end()?nullptr:it->second;
    }
    void beginVisibility(){for(auto& [key,e]:controls)e->present=false;}
    const Element& root()const{return elements[0];}
    Element& region(Name id);
    Element& append(const Element& parent,Name tag,Name id,Name role,Rect bounds,View text={},int key=0);
    const Element* querySelector(Name selector)const;
    std::vector<const Element*> querySelectorAll(Name selector)const;
    std::optional<Rule> rule(const Element& element)const;
    const auto& accessories()const{return slots;}
    const Slot* accessory(uint64_t key)const;
    float preferred(Edge edge)const;
    Rect fitSearch(Rect base,float left,float right,float minSearch)const;
    Lanes arrange(Edge edge,float left,float right,float centerY);
    // One transaction per module. A failed registration never takes space.
    template<class F> void configure(Name module,F fn){
        const auto nr=rules.size(),ns=slots.size();
        owner=module;
        try{fn(*this);}
        catch(...){rules.resize(nr);slots.resize(ns);owner.clear();throw;}
        owner.clear();
    }
    class Titlebar {
        Document& document;
    public:
        explicit Titlebar(Document& doc):document(doc){}
        bool reserve(Accessory accessory){return document.add(std::move(accessory));}
    };
    Titlebar titlebar(){return Titlebar(*this);}
    class Sidebar {
        Document& document;
    public:
        explicit Sidebar(Document& doc):document(doc){}
        bool add(NavigationItem item){
            if(!item.icon||document.sidebarCount()>=4)return false;
            return document.add({std::move(item.id),std::move(item.label)},item.icon,item.selected);
        }
    };
    Sidebar sidebar(){return Sidebar(*this);}
    int sidebarCount()const;
    Slot* navigation(int index);
    bool edit(Name selector,Editor editor);
    bool style(Name selector,Style style);
    bool replace(Name selector,Painter painter){
        Style s;s.paint=std::move(painter);return style(selector,std::move(s));
    }
};
}
