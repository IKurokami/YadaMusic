// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "audio/audio.h"
#include "models/catalog.h"
#include <atomic>
#include <functional>
#include <memory>
#include <stop_token>
#include <vector>

namespace pm {

// Decodes muted H.264 MP4 video streams for YouTube Music tracks on a
// dedicated worker thread, syncing frames to the live audio playback clock.
// No Media Foundation types or stream URLs escape into the UI layer.
class VideoPlayer {
public:
    using Probe = std::function<yt::VideoInfo(View videoId, std::stop_token)>;
    using Resolve = std::function<ResolveStream(View videoId, yt::Quality)>;
    using Notify = std::function<void()>;

    struct Snapshot {
        Id trackId{};
        bool checking{};
        bool available{};
        bool loading{};
        bool hasFrame{};
        bool failed{};
        UINT width{};
        UINT height{};
        float aspect{1.f};
        uint64_t serial{};
        double firstFrameAt{};
    };

    VideoPlayer(Probe probe, Resolve resolve, Notify notify);
    ~VideoPlayer();
    VideoPlayer(const VideoPlayer&) = delete;
    VideoPlayer& operator=(const VideoPlayer&) = delete;

    void setTrack(Id trackId, Str videoId, yt::Quality quality);
    void setQuality(yt::Quality quality);
    void sync(double audioPosition, bool playing, double rate, bool wantVideo, UINT maxWidth = 1280);
    void stop();

    Snapshot status() const;
    bool consumePendingFrame(const std::function<void(const uint8_t* bgra, UINT width, UINT height, UINT stride, uint64_t serial)>& upload);

private:
    struct Impl;
    std::unique_ptr<Impl> impl;
};

}
