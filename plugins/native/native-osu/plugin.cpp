// SPDX-License-Identifier: GPL-3.0-only
#include "yada_plugin.h"
#include <cstddef>
#include <string_view>

void YadaPluginV1(const YadaEventV1* e){
    if(!e || e->abi!=1 || e->size<offsetof(YadaEventV1,background))return;
    const std::string_view event=e->event;
    if(event=="startup")e->send(e->context,"osu.enable","","",0);
    if(event=="views"){
        char page[48]{};
        e->query(e->context,"page",page,sizeof(page));
        e->send(e->context,"sidebar.add","library","osu",std::string_view(page)=="osu");
        e->send(e->context,"view.prefix","#island > label.pulse","osu  \xc2\xb7  ",0);
    }
    if(event=="activate"&&std::string_view(e->target)=="library")
        e->send(e->context,"osu.open","","",0);
}
