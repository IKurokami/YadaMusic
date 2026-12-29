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