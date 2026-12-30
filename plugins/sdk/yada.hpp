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
    bool valid()const{return e&&e->abi==1&&e->size>=sizeof(YadaEventV1)&&e->background;}
    std::string_view name()const{return e->event;}
    std::string_view target()const{return e->target;}
    std::string get(const char* key)const{
        char local[256]{};
        auto n=e->query(e->context,key,local,sizeof(local));
        if(!n||n>65536)return {};
        if(n<=sizeof(local))return {local,n-1};
        std::string result(n,'\0');
        if(e->query(e->context,key,result.data(),n)!=n)return {};
        result.pop_back();return result;
    }
    bool send(const char* op,const std::string& label={},const std::string& body={},double value=0)const{
        return e->send(e->context,op,label.c_str(),body.c_str(),value)!=0;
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