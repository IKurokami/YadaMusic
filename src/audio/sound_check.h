// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <atomic>
#include <memory>
#include <string>

namespace pm {
// Independent, local-only preview. The device worker owns the decoder and
// WASAPI lifetime. The UI only publishes gain/cancellation and reads status.
struct SoundCheck {
    enum State { Loading, Playing, Done, Failed, Cancelled };
    std::atomic<State> state{Loading};
    std::atomic<float> volume{};
    void start(const std::wstring& id);
    void close(){stream.reset();}
private:
    struct Stream;
    std::shared_ptr<Stream> stream;
};
}
