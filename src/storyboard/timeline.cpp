// SPDX-License-Identifier: GPL-3.0-only
// C++ translation of the easing and timeline rules in osu-parse 0.2.8.
// Copyright (c) 2026 ATRI1024, MIT. See licenses/Storyboard-MIT.txt.
#include "storyboard/storyboard.h"
#include <cmath>
#include <numbers>
#include <map>
namespace pm::sb {
float ease(int id,float t){
    t=std::clamp(t,0.f,1.f);
    if(t==0||t==1)return t;
    constexpr float pi=std::numbers::pi_v<float>,c=2*pi/.3f,b=1.70158f;
    if(id==1)id=4;
    if(id==2)id=3;
    if(id>=3&&id<=14){
        int power=id/3+1;
        auto pow=[&](float x){float y=x;for(int i=1;i<power;i++)y*=x;return y;};
        if(id%3==0)return pow(t);
        if(id%3==1)return 1-pow(1-t);
        return t<.5f?.5f*pow(2*t):1-.5f*pow(2-2*t);
    }
    auto bounce=[](float v){
        constexpr float k=1/2.75f;
        if(v<k)return 7.5625f*v*v;
        if(v<2*k){v-=1.5f*k;return 7.5625f*v*v+.75f;}
        if(v<2.5f*k){v-=2.25f*k;return 7.5625f*v*v+.9375f;}
        v-=2.625f*k;return 7.5625f*v*v+.984375f;
    };
    float u=1-t;
    switch(id){
    case 15:return 1-std::cos(t*pi*.5f);
    case 16:return std::sin(t*pi*.5f);
    case 17:return .5f-.5f*std::cos(t*pi);
    case 18:return std::exp2(-10*u)-u/1024;
    case 19:return 1-std::exp2(-10*t)+t/1024;
    case 20:return t<.5f?.5f*ease(18,t*2):.5f+.5f*ease(19,t*2-1);
    case 21:return 1-std::sqrt(1-t*t);
    case 22:return std::sqrt(1-u*u);
    case 23:return t<.5f?.5f*ease(21,t*2):.5f+.5f*ease(22,t*2-1);
    case 24:return -std::exp2(-10*u)*std::sin((u-.075f)*c)+u/2048;
    case 25:case 26:case 27:{
        float f=id==25?1.f:id==26?.5f:.25f;
        return 1+std::exp2(-10*t)*std::sin((f*t-.075f)*c)-t*std::sin((f-.075f)*c)/1024;
    }
    case 28:{
        float v=std::abs(t*2-1);
        float wave=std::exp2(-10*v)*std::sin((v-.1125f)*c/1.5f)-v*std::sin(.8875f*c/1.5f)/1024;
        return t<.5f?-.5f*wave:1+.5f*wave;
    }
    case 29:return t*t*((b+1)*t-b);
    case 30:return 1-u*u*((b+1)*u-b);
    case 31:{
        float v=2*std::min(u,t),k=b*1.525f;
        float r=.5f*v*v*((k+1)*v-k);return t<.5f?r:1-r;
    }
    case 32:return 1-bounce(u);
    case 33:return bounce(t);
    case 34:return t<.5f?.5f*(1-bounce(1-2*t)):.5f*(1+bounce(2*t-1));
    case 35:return 1-std::pow(u,11.f);
    default:return t;
    }
}
float Sprite::value(Channel k,float time,float fallback)const{
    auto& v=keys[k];
    if(v.empty())return fallback;
    auto it=std::upper_bound(v.begin(),v.end(),time,[](float t,const Cue& a){return t<a.start;});
    if(it==v.begin())return k>=Add?float(v.front().start==v.front().end):v.front().a;
    auto& key=*--it;
    if(k>=Add)return key.start==key.end||time<key.end;
    if(time>=key.end)return key.b;
    float t=ease(key.ease,(time-key.start)/(key.end-key.start));
    if(k>=Red&&k<=Blue){
        auto linear=[](float x){x=std::clamp(x/255,0.f,1.f);return x<=.04045f?x/12.92f:std::pow((x+.055f)/1.055f,2.4f);};
        float intensity=std::lerp(linear(key.a),linear(key.b),std::clamp(t,0.f,1.f));
        return 255*(intensity<=.0031308f?12.92f*intensity:1.055f*std::pow(intensity,1/2.4f)-.055f);
    }
    return std::lerp(key.a,key.b,t);
}
int Sprite::frame(float time)const{
    if(!delay||time<start)return 0;
    if(delay<0)return frames-1;
    auto f=std::floor(double(time-start)/delay);
    return once?int(std::min(f,double(frames-1))):int(std::fmod(f,frames));
}
namespace {
View trim(View s){
    auto i=s.find_first_not_of(L" \t\r\n\ufeff");
    return i==View::npos?View{}:s.substr(i,s.find_last_not_of(L" \t\r\n")-i+1);
}
std::vector<View> csv(View line){
    std::vector<View> fields;
    bool quote=false;size_t start=0;
    for(size_t i=0;i<=line.size();++i){
        if(i<line.size()&&line[i]=='"')quote=!quote;
        if(i==line.size()||(!quote&&line[i]==',')){
            auto v=trim(line.substr(start,i-start));
            if(v.size()>=2&&v.front()=='"'&&v.back()=='"')v=v.substr(1,v.size()-2);
            fields.push_back(v);start=i+1;
        }
    }
    return fields;
}
float number(View s,float fallback=0){
    if(s.empty()||s.size()>48)return fallback;
    wchar_t* end{};
    Str copy(s);
    float x=std::wcstof(copy.c_str(),&end);
    return end!=copy.c_str()&&std::isfinite(x)&&std::abs(x)<1e8f?x:fallback;
}
int choice(View s,std::initializer_list<View> names){
    int i=0;for(auto name:names){if(s==name)return i;++i;}
    return std::clamp(int(number(s)),0,int(names.size())-1);
}
}
void parse(Scene& scene,View text,std::stop_token stop){
    std::map<Str,Str> vars;
    bool events=text.find(L"[Events]")==View::npos,variables=false;
    Sprite* sprite=nullptr;
    auto initial=scene.sprites.size();
    size_t total=0,expanded=0;
    struct Part {Channel channel;Cue key;};
    std::vector<Part> body;
    int depth=-1,repeat=0;
    float begin=0,duration=0;
    auto emit=[&](Channel k,Cue q){
        if(++total>1500000)throw std::runtime_error("Too many storyboard commands");
        sprite->keys[k].push_back(q);
        sprite->start=std::min(sprite->start,q.start);sprite->end=std::max(sprite->end,q.end);
    };
    auto flush=[&]{
        if(!body.empty()){
            float low=body.front().key.start,high=body.front().key.end;
            for(auto& part:body){
                low=std::min(low,part.key.start);
                high=std::max(high,part.key.end);
            }
            duration=high-low;
            if(!duration)repeat=std::min(1,repeat);
        }
        if(!body.empty())for(int i=0;i<repeat;++i)for(auto part:body){
            float offset=begin+i*duration;
            part.key.start+=offset;part.key.end+=offset;emit(part.channel,part.key);
        }
        depth=-1;body.clear();duration=0;
    };
    while(!text.empty()){
        if(stop.stop_requested())throw std::runtime_error("Cancelled");
        auto n=text.find('\n');auto line=text.substr(0,n);
        text=n==View::npos?View{}:text.substr(n+1);
        if(line.size()>65536)throw std::runtime_error("Invalid line");
        auto indent=line.find_first_not_of(L" \t_");
        if(indent==View::npos)continue;
        line=trim(line.substr(indent));
        if(line.empty()||line.starts_with(L"//"))continue;
        if(line.front()=='['){flush();sprite=nullptr;events=line==L"[Events]";variables=line==L"[Variables]";continue;}
        if(variables&&line.starts_with(L"$")){
            auto eq=line.find('=');
            if(eq!=View::npos&&vars.size()<4096)vars[Str(trim(line.substr(0,eq)))]=trim(line.substr(eq+1));
            continue;
        }
        if(!events){
            auto colon=line.find(':');if(colon==View::npos)continue;
            auto key=trim(line.substr(0,colon)),value=trim(line.substr(colon+1));
            if(key==L"Title")scene.info.title=value;
            if(key==L"Artist")scene.info.artist=value;
            if(key==L"Creator")scene.info.creator=value;
            if(key==L"BeatmapSetID")scene.info.set=int(number(value));
            if(key==L"WidescreenStoryboard")scene.wideScreen=number(value)!=0;
            continue;
        }
        Str subst;
        if(line.contains(L'$')){
            for(size_t i=0;i<line.size();){
                size_t j=i+1;
                if(line[i]=='$'){
                    while(j<line.size()&&(iswalnum(line[j])||line[j]=='_'))++j;
                    if(auto it=vars.find(Str(line.substr(i,j-i)));it!=vars.end())subst+=it->second;
                }else subst+=line[i];
                if(subst.size()>65536)throw std::runtime_error("Invalid variables");
                i=j;
            }
            expanded+=subst.size();if(expanded>32*1024*1024)throw std::runtime_error("Variable limit");
            line=subst;
        }
        if(depth>=0&&int(indent)<=depth)flush();
        auto v=csv(line);auto type=v[0];
        auto at=[&](size_t i)->View{return i<v.size()?v[i]:View{};};
        if(!indent){
            sprite=nullptr;
            bool bg=type==L"0"||type==L"Background";
            bool anim=type==L"Animation"||type==L"6";
            if(type==L"Video"||type==L"1"){++scene.skipped;continue;}
            if(!bg&&!anim&&type!=L"Sprite"&&type!=L"4")continue;
            if(v.size()<(bg?3u:6u)||at(bg?2:3).size()>1024)continue;
            if(scene.sprites.size()>=100000)throw std::runtime_error("Too many sprites");
            sprite=&scene.sprites.emplace_back();
            sprite->path=at(bg?2:3);
            std::replace(sprite->path.begin(),sprite->path.end(),L'\\',L'/');
            if(bg){sprite->cover=true;sprite->layer=-1;continue;}
            sprite->layer=choice(at(1),{L"Background",L"Fail",L"Pass",L"Foreground",L"Overlay"});
            sprite->origin=choice(at(2),{L"TopLeft",L"Centre",L"CentreLeft",L"TopRight",L"BottomCentre",L"TopCentre",L"Custom",L"CentreRight",L"BottomLeft",L"BottomRight"});
            sprite->x=number(at(4));sprite->y=number(at(5));
            if(anim){
                sprite->frames=std::clamp(int(number(at(6))),1,4096);
                sprite->delay=number(at(7),1);
                if(sprite->delay<=0)sprite->delay=-1;
                sprite->once=at(8)==L"LoopOnce"||at(8)==L"1";
            }
            continue;
        }
        if(!sprite||sprite->cover)continue;
        if(type==L"L"||type==L"T"){
            flush();depth=int(indent);begin=number(at(1));
            repeat=type==L"L"?std::clamp(int(number(at(2))),0,100000):0;
            if(type==L"T")++scene.skipped;
            continue;
        }
        if(v.size()<5||(depth>=0&&!repeat))continue;
        Channel k;int width=1;
        if(type==L"M"){k=X;width=2;}
        else if(type==L"MX")k=X;else if(type==L"MY")k=Y;
        else if(type==L"S")k=Scale;else if(type==L"V"){k=VX;width=2;}
        else if(type==L"F")k=Alpha;else if(type==L"R")k=Rotation;
        else if(type==L"C"){k=Red;width=3;}
        else if(type==L"P"&&(at(4)==L"H"||at(4)==L"V"||at(4)==L"A"))k=at(4)==L"H"?FlipH:at(4)==L"V"?FlipV:Add;
        else continue;
        float a=number(at(2)),length=std::max(0.f,number(at(3),a)-a);
        int groups=int(v.size()-4)/width;
        if(!groups)continue;
        for(int i=0;i<std::max(1,groups-1);++i)for(int j=0;j<width;j++){
            float first=number(at(4+i*width+j));
            Cue q{a+i*length,a+(i+1)*length,first,number(at(4+(i+1)*width+j),first),int(number(at(1)))};
            auto prop=Channel(int(k)+j);
            if(depth<0)emit(prop,q);
            else{
                if(body.size()>1500000)throw std::runtime_error("Loop too large");
                body.push_back({prop,q});
            }
        }
    }
    flush();
    for(size_t i=initial;i<scene.sprites.size();++i)for(auto& ch:scene.sprites[i].keys)
        if(ch.size()>1)std::stable_sort(ch.begin(),ch.end(),[](auto& a,auto& b){return a.start==b.start?a.end<b.end:a.start<b.start;});
}
}
