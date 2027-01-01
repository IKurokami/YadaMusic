// SPDX-License-Identifier: GPL-3.0-only
#include "../../sdk/yada_plugin.h"
#include "../../sdk/yada_providers.h"
#include "mix.h"

void YadaPluginV1(const YadaEventV1*){}

extern "C" __declspec(dllexport) int YadaMixV1(const YadaMixRuleV1* rules,uint32_t count,
        int any,int order,int limit,YadaSelectionV1* out){
    using namespace pm::smartMix;
    if(!out||!rules||!count||count>maxRules)return 0;
    try{
        Spec spec{1,L"Selection",any!=0,order,limit};
        for(uint32_t i=0;i<count;++i){
            if(!rules[i].value)return 0;
            spec.rules.push_back({rules[i].kind,rules[i].value});
        }
        if(!spec.valid())return 0;
        *out={new Selection(spec),
            [](void* ctx,const YadaMixSongV1* track,int64_t now,uint64_t index)->int{
                try{static_cast<Selection*>(ctx)->consider(*track,*track,now,index);return 1;}
                catch(...){return 0;}
            },
            [](void* ctx,uint64_t* ids,uint32_t capacity)->uint32_t{
                auto& best=static_cast<Selection*>(ctx)->best;
                if(best.size()>capacity)return 0;
                uint32_t n=0;
                for(auto& item:best)ids[n++]=std::get<2>(item);
                return n;
            },
            [](void* ctx){delete static_cast<Selection*>(ctx);}
        };
        return 1;
    }catch(...){return 0;}
}
