// SPDX-License-Identifier: GPL-3.0-only
// Resolution and selection are in backend/src/innertube.rs & webmusic.rs. Keep one
// expiring lease per active track, shared by prefetch, seek and the audio reader.
#include "innertube/rust_backend.h"
#include "audio/stream.h"
namespace pm::yt {
StreamLease StreamResolver::get(Stop stop){
    std::scoped_lock lock(mutex);
    if(stop.stop_requested())throw MediaError{E_ABORT};
    auto epoch=api->session.epoch();
    if(session==epoch&&last.expires>now()+10)return last;
    if(session==epoch&&unavailable&&now()<retryAfter)throw *unavailable;
    last={};unavailable.reset();
    try{
        unsigned flags=(!video&&progressiveRefused)?rust::PreferHls:0;
        auto selected=video?rust::resolveVideo(*api,videoId,quality,stop,flags)
                           :rust::resolve(*api,videoId,quality,stop,flags);
        if(stop.stop_requested()||epoch!=api->session.epoch())throw MediaError{E_ABORT};
        session=epoch;
        selected.buffer=newStreamCache();
        if(!video&&!selected.isHls()){
            selected.onRefused=[weak=weak_from_this()]{
                if(auto self=weak.lock())self->markRefused();
            };
        }
        last=std::move(selected);
        return last;
    }catch(const MediaError& e){
        if(!stop.stop_requested()&&(e.code==E_ACCESSDENIED||e.code==HRESULT_FROM_WIN32(ERROR_RETRY)||
                                   e.code==MF_E_UNSUPPORTED_BYTESTREAM_TYPE)){
            session=epoch;retryAfter=e.retryAt>0?e.retryAt:now()+30;unavailable=e;
        }
        throw;
    }catch(const std::exception& e){
        throw MediaError{stop.stop_requested()?E_ABORT:E_FAIL,wide(e.what())};
    }
}
void StreamResolver::markRefused(){
    std::scoped_lock lock(mutex);
    progressiveRefused=true;
    api->session.setVisionosHls(true);
    last={};
    unavailable.reset();
    retryAfter=0;
}
}
