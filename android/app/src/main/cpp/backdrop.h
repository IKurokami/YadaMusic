#pragma once
#include <algorithm>
#include <array>
#include <cstdint>

namespace yada {
// Blur only a thumbnail, once on the decoding worker. Premultiplied channels
// keep transparent borders from bleeding black into the backdrop.
constexpr int side = 32;
using Field = std::array<int32_t, side * side>;

inline void diffuse(Field& pixels) {
    using Color = std::array<float, 4>;
    std::array<Color, side * side> source{}, temp{};
    for (size_t i = 0; i < pixels.size(); ++i) {
        const auto pixel = uint32_t(pixels[i]);
        const auto alpha = float(pixel >> 24);
        source[i][3] = alpha;
        for (int k = 0; k < 3; ++k) source[i][k] = float((pixel >> (k * 8)) & 255) * alpha;
    }
    // Separable box passes approximate a Gaussian. Transpose each pass.
    for (int pass = 0; pass < 6; ++pass) {
        for (int y = 0; y < side; ++y) for (int x = 0; x < side; ++x) {
            Color sum{};
            for (int j = -4; j <= 4; ++j) {
                auto& value = source[y * side + std::clamp(x+j, 0, side-1)];
                for (int c = 0; c < 4; ++c) sum[c] += value[c];
            }
            for (int c = 0; c < 4; ++c) temp[x * side + y][c] = sum[c] / 9.f;
        }
        source.swap(temp);
    }
    for (size_t i = 0; i < pixels.size(); ++i) {
        const auto& rgb = source[i];
        if (rgb[3] < 0.5f) { pixels[i] = 0; continue; }
        const auto grey = .11f * rgb[0] + .59f * rgb[1] + .30f * rgb[2];
        uint32_t result = uint32_t(rgb[3] + .5f) << 24;
        for (int k = 0; k < 3; ++k) {
            const auto vivid = (grey + (rgb[k] - grey) * 1.55f) / rgb[3];
            result |= uint32_t(std::clamp(vivid + .5f, 0.f, 255.f)) << (8*k);
        }
        pixels[i] = int32_t(result);
    }
}
}
