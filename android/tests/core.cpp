#include "order.h"
#include "backdrop.h"
#include "lyrics.h"
#include "studio.h"
#include <cassert>
#include <iostream>
#include <memory>

int main() {
    yada::Field pixels{};
    pixels.fill(int32_t(0xff989898u));
    yada::diffuse(pixels);
    for (auto pixel : pixels) assert(uint32_t(pixel) == 0xff989898u);
    pixels.fill(0x000000ff);
    pixels[16 * 32 + 16] = int32_t(0xffff0000u);
    yada::diffuse(pixels);
    assert(pixels[0] == 0);
    assert(pixels[16 * 32 + 15] == pixels[15 * 32 + 16]);
    assert((pixels[16 * 32 + 15] & 0xffffff) == 0xff0000);

    auto text = u"\ufeff[ar:Artist]\n[00:04.20][00:00.15]  Một 🌙\r\n[00:01.5]Hai\n"
                u"[00:60.1]Bad\n[00:80]Bad\n[offset:-200]";
    auto lines = yada::parseLrc(text);
    assert(lines.size() == 3);
    assert(lines[0].ms == 0 && lines[1].ms == 1300 && lines[2].ms == 4000);
    assert(yada::Text(text).substr(lines[0].start, lines[0].length) == u"Một 🌙");
    assert(lines[0].start == lines[2].start);
    assert(yada::parseLrc(u"[offset:+35]\n[00:10.002]A")[0].ms == 10037);
    assert(yada::parseLrc(u"[35999:59.999]overflow").empty());
    assert(yada::parseLrc(u"[offset:+5000]\n[35791:23.647]end")[0].ms == 2147483647);
    assert(yada::parseLrc(u"[00:05.9999]Invalid\n[00:01] \r\n[00:02").empty());

    for (int i = 0; i <= pm::studioPresetCount; ++i) {
        auto settings = yada::defaults(i);
        auto expected = pm::studioPreset(i);
        expected.eq.enabled = true;
        assert(yada::parameters(settings) == expected);
        settings[1] = 0;
        assert(yada::parameters(settings) == pm::RemixParams{});
    }
    auto fx = std::make_unique<yada::Studio>();
    fx->configure(yada::defaults(0));
    std::array<int16_t, 3000> input{};
    std::array<int16_t, 6000> output{};
    input[0] = 1234;
    input[1560] = -4567;
    fx->process(input.data(), output.data(), input.size(), 1);
    for (int i = 0; i < int(input.size()); ++i) {
        const auto original = i < int(pm::PeakLimiter::delay) ? 0 : input[i - pm::PeakLimiter::delay];
        assert(output[2*i] == original && output[2*i+1] == original);
    }
    auto preset = yada::defaults(7);
    fx->configure(preset);
    fx->process(input.data(), output.data(), input.size()/2, 2);
    assert(output[(780 + pm::PeakLimiter::delay)*2] != input[1560]);
    std::mt19937 rng(42);
    std::vector<pm::Track> songs{{L"a", L"one"}, {L"b", L"one"}, {L"b", L"two"}, {L"a", L"one"}};
    for (int i = 0; i < 100; ++i) {
        auto queue = yada::order(songs, 0, rng);
        assert(queue[0] != 0);
        for (size_t j = 1; j < queue.size(); ++j)
            assert(songs[queue[j]].artist != songs[queue[j-1]].artist);
        std::sort(queue.begin(), queue.end());
        assert((queue == std::vector<int>{0, 1, 2, 3}));
    }
    assert(yada::order({}, -1, rng).empty());
    assert(yada::spectrum.energy.load() == 0);
    yada::spectrum.active.store(true);
    fx->process(input.data(), output.data(), input.size(), 1);
    assert(yada::spectrum.energy.load() > 0);
    yada::spectrum.clear();
    assert(yada::spectrum.bass.load() == 0 && yada::spectrum.energy.load() == 0);
    std::cout << "Shuffle, Studio presets, PCM, FFT, block boundaries and LRC passed\n";
}

