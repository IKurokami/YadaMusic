// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "library.h"
#include <shellapi.h>
#include <optional>
#include <stop_token>

namespace pm {
// The drop owner keeps the handle alive until the worker has read it.
Paths droppedFiles(HDROP,const std::atomic<bool>& cancelled);

// A native dialog remains modal to its owner. Its STA owns the selection,
// including slow shell extensions and path enumeration. Only paths cross
// the thread boundary. A cancelled dialog returns an empty list.
class FilePicker {
public:
    enum class Kind { Songs,Folders,Lyrics,Playlist,Photo };
    using Task=std::function<Paths(HWND,std::stop_token)>;
    using Reply=std::function<void(std::optional<Paths>)>;
    static Task choose(Kind kind,Str name={});
    static HRESULT modal(std::stop_token,const std::function<HRESULT()>& show,const Call& cancel);

    ~FilePicker(){shutdown();}
    bool active()const{return worker.joinable();}
    HANDLE completion(){return active()?worker.native_handle():nullptr;}
    void open(HWND,Task,Reply);
    bool collect(); // true if owner close was deferred
    bool cancel();
    void shutdown();
private:
    Reply reply;
    std::optional<Paths> result;
    std::jthread worker;
};
}
