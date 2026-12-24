// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <windows.h>
#include <memory>
#include <stop_token>

namespace pm {
// Owned on the reader thread. The UI cancels its own token immediately,
// but a resolver or byte window may block inside its stop callback. Give
// each active reader its own work item so an unrelated read can still stop.
class ReadCancellation {
    struct Submit {
        PTP_WORK task;
        void operator()()const noexcept{SubmitThreadpoolWork(task);}
    };
    struct Drain {
        void operator()(PTP_WORK task)const noexcept{
            WaitForThreadpoolWorkCallbacks(task,FALSE);
            CloseThreadpoolWork(task);
        }
    };
    static PTP_WORK create(std::stop_source& source){
        auto task=CreateThreadpoolWork([](PTP_CALLBACK_INSTANCE instance,void* context,PTP_WORK){
            CallbackMayRunLong(instance);
            static_cast<std::stop_source*>(context)->request_stop();
        },&source,nullptr);
        if(!task)throw std::bad_alloc{};
        return task;
    }
    // Unregister first, then drain any submitted callback before the
    // source goes away. None of this teardown runs on the UI thread.
    std::stop_source io;
    std::unique_ptr<TP_WORK,Drain> work;
    std::stop_callback<Submit> forward;
public:
    explicit ReadCancellation(std::stop_token parent)
        :work(create(io)),forward(parent,Submit{work.get()}){}
    std::stop_token token()const noexcept{return io.get_token();}
};
}
