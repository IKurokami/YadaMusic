#pragma once
#include "audio/dsp.h"
#include "audio/visualizer.h"
#include <cstdint>

namespace yada {
// Media3 has one playback thread. The UI reads only AudioScope's atomics.
inline pm::AudioScope spectrum;
using Settings = std::array<int, 15>; // preset, intensity, speed, keep pitch, bass, 10 EQ bands

inline Settings defaults(int id) {
    id = std::clamp(id, 0, pm::studioPresetCount);
    auto p = pm::studioPreset(id);
    Settings result{id, 100, p.speed, p.keep, p.bass};
    for (int k = 0; k < 10; ++k) result[5+k] = int(p.eq.bands[k]);
    return result;
}

inline pm::RemixParams parameters(const Settings& settings) {
    auto p = pm::studioPreset(std::clamp(settings[0], 0, pm::studioPresetCount));
    p.intensity = std::clamp(settings[1], 0, 100);
    p.speed = std::clamp(settings[2], 70, 150);
    p.keep = settings[3] != 0;
    p.bass = std::clamp(settings[4], 0, 12);
    p.eq.enabled = true;
    for (int k = 0; k < 10; ++k) p.eq.bands[k] = float(std::clamp(settings[5+k], -12, 12));
    return p.rendered();
}

// One instance per Media3 processor, owned exclusively by its playback thread.
// No JNI arrays, allocations or locks in the sample loop.
class Studio {
    pm::RemixProcessor remix;
    pm::PeakLimiter limiter;
    pm::RemixParams mix;
    static constexpr unsigned block = 1024;
    std::array<float, 2 * block> samples{};
public:
    void configure(const Settings& settings) { mix = parameters(settings); }

    void process(const int16_t* input, int16_t* output, unsigned frames, int channels) {
        while (frames) {
            auto n = std::min(block, frames);
            for (unsigned i = 0; i < n; ++i) {
                samples[2*i] = input[0] / 32768.f;
                samples[2*i+1] = input[channels-1] / 32768.f;
                input += channels;
            }
            bool active = remix.process(samples.data(), n, mix, channels == 1);
            limiter.process(samples.data(), n, active);
            spectrum.push(samples.data(), n);
            for (unsigned i = 0; i < n*2; ++i) {
                *output++ = int16_t(std::clamp(std::lrint(samples[i] * 32768.f), -32768L, 32767L));
            }
            frames -= n;
        }
    }
};
}
