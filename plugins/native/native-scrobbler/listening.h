// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>

namespace yada::scrobbler {
struct Play {
    std::string id;
    double heard{},lastTime{},lastPosition{},goal{};
    int64_t started{};
    bool sampling{},counted{},announced{},lastAnnounced{};
    // Decoder position guards against buffering. Monotonic time caps credit
    // across seeks, timer stalls and changes in playback speed.
    bool sample(double time,int64_t utc,double position,double duration,bool running,double rate){
        goal=duration>0?std::min(duration*.5,240.):240.;
        double elapsed=time-lastTime,advance=position-lastPosition;
        bool valid=running&&position>=0&&std::isfinite(position);
        if(valid&&sampling&&elapsed>0&&elapsed<5&&advance>0&&advance<=elapsed*1.6+.35){
            if(!started)started=utc-int64_t(elapsed);
            heard+=std::min(elapsed,advance/std::clamp(rate,.7,1.5));
        }
        lastTime=time;lastPosition=position;sampling=valid;
        return !counted&&heard>=goal;
    }
};
struct Listen {
    std::string title,artist,album;
    int64_t started{};
    bool local{};
    enum State {Private,Queued,Sent,Rejected} state=Private;
    State last=Private;
    double seconds{};
    bool pending()const{return state==Queued||last==Queued;}
    bool lastEligible()const{return seconds>30&&std::isfinite(seconds);}
    bool shareable(bool shareLocal)const{
        return (!local||shareLocal)&&!title.empty()&&!artist.empty()&&artist!="Unknown artist";
    }
};
}
