// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "platform.h"

namespace pm {
class MusicSite {
public:
    enum class Event { Opening, Ready, Closed, Cleared, Error, SignedIn };
    using Notify=std::function<void(Event,View)>;
    MusicSite(HWND owner,fs::path root,Notify notify);
    ~MusicSite();
    MusicSite(const MusicSite&)=delete;
    void show(Str url,bool visible=true,Str profile={});
    void signIn(bool visible=true);
    const Str& profile()const;
    bool clearing()const;
    bool activate();
    void setDark(bool dark);
    void clear(Str profile={});
    void close();
    static bool allowed(View url,bool initial=false);
private:
    struct State;
    std::shared_ptr<State> state;
};
}
