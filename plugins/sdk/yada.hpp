// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "yada_plugin.h"
#include <string>
#include <string_view>
#include <memory>
#include <cstddef>

namespace yada {
struct Event {
    const YadaEventV1* e;
    bool valid()const{return e&&e->abi==1&&e->size>=offsetof(YadaEventV1,snapshot)&&e->background;}
    bool snapshot(uint32_t fields,YadaLiveV1& out)const{
        out={};
        return valid()&&e->size>=offsetof(YadaEventV1,shape)&&e->snapshot&&e->snapshot(e->context,fields,&out);
    }
    bool shape(uint32_t kind,float x,float y,float w,float h,float size,uint32_t color=0,uint32_t end=0)const{
        return valid()&&e->size>=offsetof(YadaEventV1,shape)+sizeof(e->shape)&&e->shape&&
            e->shape(e->context,kind,x,y,w,h,size,color,end);
    }
    std::string_view name()const{return e->event;}
    std::string_view target()const{return e->target;}
    std::string get(const char* key)const{
        char local[256]{};
        auto n=e->query(e->context,key,local,sizeof(local));
        const std::string_view name=key?key:"";
        const auto limit=name=="track.thumbnail"||name=="lyrics.lines"?3*1024*1024+1u:
            name.starts_with("file.")?262144+1u:65536u;
        if(!n||n>limit)return {};
        if(n<=sizeof(local))return {local,n-1};
        std::string result(n,'\0');
        if(e->query(e->context,key,result.data(),n)!=n)return {};
        result.pop_back();return result;
    }
    bool send(const char* op,const std::string& label={},const std::string& body={},double value=0)const{
        return e->send(e->context,op,label.c_str(),body.c_str(),value)!=0;
    }
    bool speed(double ratio)const{return send("playback.speed",{},{},ratio);}
    bool loop(double start,double end)const{return send("playback.loop",{},std::to_string(start)+","+std::to_string(end));}
    bool stopLoop()const{return send("playback.loop",{},"off");}
    bool deck(const std::string& command)const{return send("remix.deck",{},command);}
    bool controller()const{return send("controller.subscribe");}
    bool heartbeat()const{return send("heartbeat.subscribe");}
    bool roomVisualizer(const std::string& room,const std::string& setting)const{
        return send("room.visualizer",room,setting);
    }
    void button(int id,const std::string& label,bool primary=false)const{
        send("button",label,primary?"primary":"",id);
    }
    // Optional layout commands on ABI 1. Older hosts answer with an empty string.
    bool panelUI()const{return get("panel.ui")=="2";}
    bool sidebar(const std::string& key,const std::string& label,const std::string& symbol,bool selected)const{
        auto op="sidebar.symbol."+symbol;
        return send(op.c_str(),key,label,selected);
    }
    void tool(int id,const std::string& label,const std::string& symbol)const{
        send("tool",label,symbol,id);
    }
    void tab(int id,const std::string& label,bool active)const{
        send("tab",label,active?"selected":"",id);
    }
    void post(const std::string& author,const std::string& avatar,const std::string& when,
              const std::string& text,const std::string& metric,const std::string& link,int action,
              int fold=0,bool expanded=false)const{
        send("byline",author,avatar);
        send(expanded?"post.expanded":"post",when,text,fold);
        send("foot",metric,link,action);
    }
    void region(const std::string& key,int height)const{send("paint.region",key,{},height);}
    template<class F> bool work(F task)const{
        auto job=new F(std::move(task));
        auto run=[](void* p,YadaWakeV1 notify,void* context){
            std::unique_ptr<F> f(static_cast<F*>(p));
            (*f)([=]{notify(context);});
        };
        if(e->background(e->context,run,job))return true;
        delete job;
        return false;
    }
};
}
