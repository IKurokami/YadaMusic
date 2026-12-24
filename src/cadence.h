#pragma once
#include "platform.h"
namespace pm {
// The swap-chain waitable object grants a buffer. Under composition or occlusion it
// can signal long before scanout. Bound submissions by the active output mode too.
class Cadence {
    Handle timer;
    HMONITOR monitor=nullptr;
    double period=1./60.,deadline=0,lastSubmit=0;
    bool armed=false,granted=false;
    HANDLE prior=nullptr;
public:
    Cadence(){
        timer.reset(CreateWaitableTimerExW(nullptr,nullptr,CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,TIMER_ALL_ACCESS));
        if(!timer.h)timer.reset(CreateWaitableTimerW(nullptr,FALSE,nullptr));
        if(!timer.h)throw std::runtime_error("Frame timer unavailable");
    }
    double frequency()const{return 1./period;}
    void reset(bool replaced=false){
        if(armed){CancelWaitableTimer(timer);armed=false;}
        deadline=lastSubmit=0;
        if(replaced){granted=false;prior=nullptr;}
    }
    void refresh(HWND hwnd,bool force=false){
        auto active=MonitorFromWindow(hwnd,MONITOR_DEFAULTTONEAREST);
        if(monitor==active&&!force)return;
        MONITORINFOEXW info{};info.cbSize=sizeof(info);
        DEVMODEW mode{};mode.dmSize=sizeof(mode);
        if(GetMonitorInfoW(active,&info)&&EnumDisplaySettingsW(info.szDevice,ENUM_CURRENT_SETTINGS,&mode)&&mode.dmDisplayFrequency>1)
            period=1./std::clamp(double(mode.dmDisplayFrequency),24.,360.);
        monitor=active;reset();
    }
    HANDLE wait(HANDLE latency,bool draw,bool animate){
        if(latency!=prior){granted=false;prior=latency;}
        if(!draw)return nullptr;
        if(latency&&!granted)return latency;
        // Coalesce high-frequency pointer events into the next display
        // frame. Interactive input can pre-empt an idle animation wait without
        // submitting multiple full scenes within the same refresh.
        if(!animate&&deadline>lastSubmit+period){
            deadline=lastSubmit+period;
            if(armed){CancelWaitableTimer(timer);armed=false;}
        }
        auto delay=deadline-now();
        if(delay<=.00015)return nullptr;
        if(!armed){
            LARGE_INTEGER due{};due.QuadPart=-std::max<LONGLONG>(1,LONGLONG(delay*1e7));
            if(!SetWaitableTimer(timer,&due,0,nullptr,nullptr,FALSE))return nullptr;
            armed=true;
        }
        return timer;
    }
    void received(HANDLE event){
        if(event==timer.h)armed=false;
        else granted=true;
    }
    void submitted(double timestamp,bool animated,double minimumPeriod=0){
        if(armed){CancelWaitableTimer(timer);armed=false;}
        granted=false;lastSubmit=timestamp;
        if(!animated){deadline=timestamp+period;return;}
        if(deadline<=0||timestamp-deadline>period*.65)deadline=timestamp;
        // Loading placeholders and progress meters need fewer frames than
        // direct manipulation. Input restores native refresh in wait().
        deadline+=std::max(period,minimumPeriod);
    }
};
}
