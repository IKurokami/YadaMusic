// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "audio/decoder.h"
#include "http.h"
#include <condition_variable>
#include <optional>
namespace pm {
struct TransferStats {
    std::atomic<uint64_t> bytes{},peakBytes{},requests{},retries{};
};
struct YtmReader;
std::shared_ptr<StreamCache> newStreamCache();
// A stream lease retains a Rust block cache across decoder reopenings. The host
// supplies cancellable WinHTTP, response validation and worker notifications.
class StreamWindow {
    std::shared_ptr<StreamCache> cache;
    YtmReader* reader{};
    Str url;
    StreamLease lease;
    ResolveStream resolve;
    unsigned renewals{};
    uint64_t busy{},last{};
    bool failed=false,closed=false,fetching=false,opening=false;
    MediaError error{E_FAIL};
    std::stop_source active;
    std::shared_ptr<TransferStats> stats;
    std::jthread worker;
    std::optional<std::stop_callback<std::function<void()>>> stopHook;
    bool claim();
    void release();
    void run();
    void transfer(std::stop_token stop);
public:
    // 64 KiB header, 256 KiB tail, one block behind and three including the cursor.
    static constexpr uint64_t maxBytes=65536+5*262144;
    StreamWindow(Str url,std::stop_token stop={},std::shared_ptr<TransferStats> stats={});
    StreamWindow(StreamLease initial,ResolveStream resolver,std::stop_token stop,std::shared_ptr<TransferStats> stats={});
    ~StreamWindow();
    void cancel();
    uint64_t size();
    size_t read(uint64_t pos,std::span<char> dest);
};

class HlsWindow {
    struct Impl;
    std::unique_ptr<Impl> impl;
public:
    HlsWindow(StreamLease initial,ResolveStream resolver,std::stop_token stop);
    ~HlsWindow();
    size_t segmentCount()const;
    double segmentStart(size_t index)const;
    double duration()const;
    std::vector<uint8_t> readSegment(size_t index);
};
}
