#pragma once

namespace pm {
// Windows can turn the display back on at the lock screen. A notification
// from one source must never cancel the other source's suspension.
struct DisplayActivity {
    bool locked{},off{};
    bool asleep()const{return locked||off;}
    bool change(bool lockEvent,bool value){
        const bool before=asleep();
        (lockEvent?locked:off)=value;
        return before!=asleep();
    }
    bool progressTimer(bool playing,bool reduced,bool visible)const{
        return playing&&reduced&&visible&&!asleep();
    }
};
}
