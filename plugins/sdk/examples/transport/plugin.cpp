// SPDX-License-Identifier: GPL-3.0-only
#include "yada_plugin.h"
#include <cstddef>
#include <string_view>

void YadaPluginV1(const YadaEventV1* e){
    if(!e||e->abi!=1||e->size<offsetof(YadaEventV1,background))return;
    std::string_view event=e->event;
    if(event=="views"){
        char side[16]{};
        e->query(e->context,"setting.side",side,sizeof(side));
        e->send(e->context,side[0]=='L'?"titlebar.left":"titlebar.right","transport","Play or pause",90);
    }else if(std::string_view(e->target)=="transport"){
        if(event=="activate")e->send(e->context,"play","","",0);
        if(event=="paint"){
            char state[8]{};
            e->query(e->context,"playing",state,sizeof(state));
            e->draw(e->context,nullptr,0,2,e->width,e->height-4,9,e->hover>.5f?0xff005dc0:0xff007aff);
            e->draw(e->context,state[0]=='1'?"Pause":"Play",0,0,e->width,e->height,13,0xffffffff);
        }
    }
}
