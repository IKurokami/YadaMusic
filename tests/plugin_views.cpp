// SPDX-License-Identifier: GPL-3.0-only
#include "plugins/views.h"
#include <cmath>
#include <cstdio>
#include <limits>
using namespace pm::plugins::views;
#define CHECK(v) do{if(!(v)){printf("Failure on line %d\n",__LINE__);return 1;}}while(0)
int main(){
    Document doc(1100,720,"home",true);
    auto& bar=doc.region("titlebar");
    auto& back=doc.append(bar,"button","back","back",{10,16,34,36},L"Back",13);
    back.hovered=true;
    CHECK(doc.querySelector("window.apple #titlebar > button.back:hover")==&back);
    CHECK(doc.querySelector("#page.home")&&back.closest("region")==&bar);
    CHECK(!doc.querySelector("window > button")&&!doc.querySelector("#titlebar >")&&!doc.querySelector("button:unknown"));
    CHECK(!doc.querySelector("button:pressed")&&doc.find(13)==&back);
    auto first=doc.querySelectorAll("button");
    doc.append(bar,"button","next","next",{});
    CHECK(first.size()==1&&doc.querySelectorAll("button").size()==2);
    CHECK(!doc.style("*",{}));
    auto paint=[](Paint&){};
    bool ok=true;
    doc.configure("native-one",[&](Document& d){
        ok&=d.style("button.back",{})&&d.replace("#titlebar button:hover",paint);
        ok&=!d.style("#titlebar > > button",{})&&!d.style("button:unsupported",{});
        ok&=d.titlebar().reserve({"meter",L"Meter",Edge::Trailing,100,48,1,paint});
        ok&=!d.titlebar().reserve({"meter",L"Meter",Edge::Leading,80,40,1,paint});
        ok&=!d.titlebar().reserve({"bad",L"Bad",Edge::Leading,std::numeric_limits<float>::quiet_NaN(),40,1,paint});
    });
    CHECK(ok&&doc.rule(back)&&doc.rule(back)->style.paint);
    try{
        doc.configure("bad",[&](Document& d){
            d.style("*",{});d.titlebar().reserve({"test",L"Test",Edge::Leading,100,48,1,paint});throw 1;
        });
    }catch(int){}
    CHECK(doc.accessories().size()==1&&doc.rule(back)->owner=="native-one");
    doc.configure("native-two",[&](Document& d){
        ok&=d.titlebar().reserve({"meter",L"Other",Edge::Trailing,76,44,15,paint});
        ok&=d.titlebar().reserve({"left",L"Lead",Edge::Leading,80,50,1,paint,false});
    });
    doc.configure("native-three",[&](Document& d){
        ok&=d.edit("button:hover",[](auto& element,Style& s){s.text=element.text+L" now";});
        ok&=d.style("#titlebar button",Style{.radius=8.f});
    });
    auto combined=doc.rule(back);
    CHECK(combined&&combined->style.paint&&combined->style.text==L"Back now"&&combined->style.radius==8.f);
    CHECK(ok&&doc.accessories().size()==3);
    auto& slots=doc.accessories();
    auto key=slots[1].key;
    CHECK(key!=slots[0].key&&doc.accessory(key)==&slots[1]);
    for(int w=320;w<=2400;w+=5){
        auto search=doc.fitSearch({w*.5f-100,14,200,40},32,w-32.f,160);
        CHECK(search.w>=160&&search.x>=31.99f&&search.r()<=w-31.99f);
        doc.arrange(Edge::Leading,32,search.x,34);
        doc.arrange(Edge::Trailing,search.r(),w-32.f,34);
        for(auto& s:slots)if(s.bounds.w>0){
            CHECK(s.bounds.w>=s.minimum&&s.bounds.w<=s.width&&s.bounds.x>=31.99f&&s.bounds.r()<=w-31.99f);
            CHECK(s.bounds.intersect(search).w<=.01f);
        }
        CHECK(slots[0].bounds.intersect(slots[1].bounds).w<=.01f);
    }
    doc.arrange(Edge::Trailing,150,215,34);
    CHECK(slots[1].bounds.w==59&&slots[0].bounds.w==0);
    doc.arrange(Edge::Trailing,150,115,34);
    CHECK(!slots[0].bounds.w&&!slots[1].bounds.w);
    auto preferred=doc.preferred(Edge::Trailing);
    doc.configure("native-osu",[&](Document& d){
        ok&=d.sidebar().add({"library",L"osu",L'o',true});
        ok&=!d.sidebar().add({"library",L"osu",L'o',true});
        ok&=d.edit("#island > label.pulse",[](auto& e,Style& s){s.text=L"osu "+e.text;});
    });
    CHECK(ok&&doc.sidebarCount()==1&&doc.navigation(0)->selected&&!doc.navigation(1));
    CHECK(doc.preferred(Edge::Trailing)==preferred);
    auto& hint=doc.append(doc.region("island"),"label","pulse-pull","pulse",{},L"Pulse");
    CHECK(doc.rule(hint)->style.text==L"osu Pulse");
    doc.beginVisibility();CHECK(!doc.querySelector(".back"));
    puts("Passed selectors, snapshots, rollback, identity, priority, overflow and resize");
}
