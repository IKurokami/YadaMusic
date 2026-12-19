// SPDX-License-Identifier: GPL-3.0-only
// Hash, seeded random stream and normalisation adapted from JIZURA 0.14.0 (MIT).
#include "kinetic/values.h"
#include <cwctype>
namespace pm::kinetic::expr {
namespace {
uint32_t hash(Arguments a,size_t start=0){
    uint32_t h=0x9e3779b9u^a[start].integer();
    h=(h^(h>>16))*0x85ebca6bu;
    h+=(a[start+1].integer()+0x632be5abu)*0xc2b2ae35u;
    h=(h^(h>>13))*0xc2b2ae35u;
    h+=(a[start+2].integer()+0x5bd1e995u)*0x27d4eb2fu;
    h=(h^(h>>15))*0x165667b1u;
    h+=(a[start+3].integer()+0x1b873593u)*0x85ebca6bu;
    h=(h^(h>>16))*0x27d4eb2fu;
    h+=(a[start+4].integer()+0x68e31da4u)*0x9e3779b1u;
    h=(h^(h>>15))*0x2c1b3c6du;h=(h^(h>>12))*0x297a2d39u;
    return h^(h>>15);
}
}
void installPhrasing(V root);
V randomStream(uint32_t seed){
    auto state=pool->make(seed);
    auto draw=[state](){
        uint32_t x=(*state+=0x6d2b79f5u);
        x=(x^(x>>15))*(x|1u);
        x^=x+(x^(x>>7))*(x|61u);
        return (x^(x>>14))/4294967296.;
    };
    V random=formula([draw](Arguments)->V{return draw();});
    random.at(L"range"_k)=formula([draw](Arguments a)->V{return std::lerp(a[0].number(),a[1].number(),draw());});
    random.at(L"int"_k)=formula([draw](Arguments a)->V{return std::floor(std::lerp(a[0].number(),1.+a[1].number(),draw()));});
    random.at(L"chance"_k)=formula([draw](Arguments a)->V{return draw()<a[0].number();});
    random.at(L"pick"_k)=formula([draw](Arguments a)->V{return a[0][unsigned(draw()*a[0].size())];});
    random.at(L"wpick"_k)=formula([draw](Arguments a)->V{
        auto parts=a[0].items();double sum=0;
        auto weight=[](V part){return (part.kind==V::List?part[1u]:part[L"w"_k]).number();};
        for(auto p:parts)sum+=weight(p);
        auto x=sum*draw();
        for(auto p:parts)if((x-=weight(p))<=0)return p.kind==V::List?p[0u]:p[L"v"_k];
        return {};
    });
    return random;
}
void installBase(V root){
    root.at(L"h"_k)=formula([](Arguments a)->V{return hash(a);});
    root.at(L"sid"_k)=formula([](Arguments a)->V{return Key(a[0].text()).hash;});
    root.at(L"r"_k)=formula([](Arguments a)->V{return hash(a)/4294967296.;});
    root.at(L"rs"_k)=formula([](Arguments a)->V{return hash(a)/2147483648.-1.;});
    root.at(L"rr"_k)=formula([](Arguments a)->V{return std::lerp(a[0].number(),a[1].number(),hash(a,2)/4294967296.);});
    root.at(L"pick"_k)=formula([](Arguments a)->V{
        return a[0][unsigned(a[0].size()*(hash(a,1)/4294967296.))];
    });
    root.at(L"rng"_k)=formula([](Arguments a)->V{return randomStream(a[0].integer());});
    root.at(L"register"_k)=formula([root](Arguments a)->V{
        auto group=a[0].label();
        auto key=group==L"layout"?L"LAYOUTS"_k:group==L"enter"?L"ENTER"_k:
            group==L"hold"?L"HOLD"_k:group==L"exit"?L"EXIT"_k:group==L"decor"?L"DECOR"_k:
            group==L"treat"?L"TREAT"_k:group==L"bg"?L"BG"_k:group==L"cam"?L"CAMERA"_k:
            group==L"fx"?L"FXE"_k:L"TRANS"_k;
        auto entry=a[2];
        entry.at(L"pack"_k)=a[3];
        entry.at(L"module"_k)=root[L"module"_k];
        root[key].at(a[1])=entry;
        return entry;
    });
    auto nothing=formula([](Arguments)->V{return {};});
    root.at(L"TREAT"_k)=record({{L"none"_k,record({{L"apply"_k,nothing}})}});
    root.at(L"BG"_k)=record({{L"none"_k,record({{L"draw"_k,nothing}})}});
    auto push=formula([](Arguments a)->V{
        V env=a[0];
        double time=env[L"lt"_k].number()/std::max(.3,env[L"cut"_k][L"dur"_k].number());
        return record({{L"s"_k,1.+.03*env[L"fx"_k][L"motion"_k].number(.7)*std::clamp(time,0.,1.)}});
    });
    root.at(L"CAMERA"_k)=record({{L"push"_k,record({{L"get"_k,push}})}});
    root.at(L"TRANS"_k)=record();
    root.at(L"FXE"_k)=record();
    for(auto key:{L"chroma"_k,L"shake"_k,L"slice"_k,L"block"_k,L"invert"_k,L"flash"_k,L"zoom"_k,L"mosaic"_k})
        root[L"FXE"_k].at(key)=record({{L"builtin"_k,true}});
    root.at(L"lang"_k)=L"en"_v;
    root.at(L"pool"_k)=formula([root](Arguments a)->V{
        auto lang=root[L"lang"_k].label(),kind=a[0].label();
        if(kind==L"num")return L"0123456789"_v;
        if(lang==L"ja")return kind==L"kanji"?L"月星光世界夜空夢音"_v:L"アイウエオカキクケコサシスセソタチツテト"_v;
        if(lang==L"ko")return L"하늘구름빛나는맑은소리"_v;
        if(lang.starts_with(L"zh"))return L"月光群星夜空世界心海"_v;
        return L"ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"_v;
    });
    root.at(L"isLatinText"_k)=formula([](Arguments a)->V{
        unsigned latin=0,all=0;
        for(auto c:a[0].label()){
            if(std::iswspace(c))continue;
            ++all;
            if((c>='A'&&c<='Z')||(c>='a'&&c<='z')||(c>=0xc0&&c<0x300)||(c>=0x1e00&&c<=0x1eff))++latin;
        }
        return all&&latin>=all*.6;
    });
    installPhrasing(root);
    root.at(L"FONTS"_k)=record();
    root.at(L"faceOf"_k)=formula([](Arguments a)->V{
        auto name=a[0].label();
        return record({{L"kind"_k,name.contains(L"mincho")?L"mincho"_v:L"gothic"_v},{L"weight"_k,name.contains(L"light")?350:730}});
    });
    for(auto role:{L"gothic_black"_k,L"gothic_bold"_k,L"gothic_light"_k,L"gothic_med"_k,
        L"mincho"_k,L"mincho_black"_k,L"mincho_bold"_k,L"mincho_light"_k,L"round"_k,
        L"dela"_k,L"pop"_k,L"brush"_k,L"mono"_k,L"dot"_k,L"klee"_k,L"kiwi"_k,L"reggae"_k})
        root[L"FONTS"_k].at(role)=root[L"faceOf"_k]({V(role.text)});
    root.at(L"fontCSS"_k)=formula([](Arguments a)->V{return record({{L"face"_k,a[0]},{L"size"_k,a[1]}});});
}
}
