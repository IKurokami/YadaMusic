// SPDX-License-Identifier: GPL-3.0-only
#include "../../sdk/yada.hpp"
#include <cmath>
#include <cstdlib>

void YadaPluginV1(const YadaEventV1* event){
    yada::Event e{event};
    if(!e.valid())return;
    const bool muted=e.get("muted")=="1";
    if(e.name()=="views"){
        e.send(e.get("setting.side")=="Left"?"titlebar.left":"titlebar.right",
               "volume",muted?"Unmute":"Mute",108);
        if(e.get("layout")=="apple"){
            e.send("view.text","#sidebar > button.home","Listen now");
            e.send("view.radius","#sidebar > button.home","",7);
        }
    }else if(e.target()=="volume"){
        if(e.name()=="activate")e.send("mute");
        if(e.name()=="paint"){
            auto level=std::lround(std::strtod(e.get("volume").c_str(),nullptr)*100);
            auto label=muted?std::string("Mute · Off"):std::string("Vol · ")+std::to_string(level)+"%";
            auto inset=1.5f*event->press;
            event->draw(event->context,nullptr,inset,inset,event->width-2*inset,event->height-2*inset,
                        10,event->hover>.5f?0x40007aff:0x26007aff);
            event->draw(event->context,label.c_str(),0,0,event->width,event->height,13,
                        e.get("dark")=="1"?0xfff6f6f6:0xff242424);
        }
    }
}
