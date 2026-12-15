// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "platform.h"

namespace pm {
class MusicSite {
public:
    enum class Event { Opening, Ready, Closed, Cleared, Error, Photo, SignedIn };
    using Notify=std::function<void(Event,View)>;
    MusicSite(HWND owner,fs::path root,Notify notify);
    ~MusicSite();
    MusicSite(const MusicSite&)=delete;
    void show(Str url,bool visible=true);
    void signIn(bool visible=true);
    bool activate();
    void setDark(bool dark);
    void clear();
    void close();
    static bool allowed(View url,bool initial=false);
private:
    struct State;
    std::shared_ptr<State> state;
};
}
