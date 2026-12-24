#pragma once
#include <algorithm>
#include <limits>
#include <string_view>
#include <vector>

namespace yada {
using Text = std::u16string_view;
struct Line { int ms, start, length; };

inline int number(Text s) {
    if (s.empty() || s.size() > 8) return -1;
    int result = 0;
    for (auto c : s) {
        if (c < u'0' || c > u'9') return -1;
        result = result * 10 + c - u'0';
    }
    return result;
}

inline int timestamp(Text tag) {
    auto colon = tag.find(u':');
    if (colon == Text::npos) return -1;
    int minutes = number(tag.substr(0, colon));
    tag.remove_prefix(colon + 1);
    auto dot = tag.find_first_of(u".:");
    int seconds = number(tag.substr(0, dot));
    if (minutes < 0 || minutes >= 36000 || seconds < 0 || seconds >= 60) return -1;
    int ms = 0;
    if (dot != Text::npos) {
        tag.remove_prefix(dot + 1);
        ms = number(tag);
        if (ms < 0 || tag.size() > 3) return -1;
        ms *= tag.size() == 1 ? 100 : tag.size() == 2 ? 10 : 1;
    }
    const auto time = (minutes * 60LL + seconds) * 1000 + ms;
    return time > std::numeric_limits<int>::max() ? -1 : int(time);
}

// Offsets index the original UTF-16 string, including supplementary characters.
// A single caption may have several time tags. Offset applies to the whole file.
inline std::vector<Line> parseLrc(Text file) {
    std::vector<Line> lines;
    std::vector<int> times;
    int offset = 0;
    for (Text rest = file; !rest.empty();) {
        auto end = rest.find(u'\n');
        auto row = rest.substr(0, end);
        rest.remove_prefix(end == Text::npos ? rest.size() : end + 1);
        times.clear();
        while (!row.empty()) {
            auto start = row.find_first_not_of(u" \t\ufeff");
            if (start == Text::npos) { row = {}; break; }
            row.remove_prefix(start);
            if (!row.starts_with(u'[')) break;
            auto close = row.find(u']');
            if (close == Text::npos) break;
            auto tag = row.substr(1, close - 1);
            if (tag.starts_with(u"offset:")) {
                auto delta = tag.substr(7);
                bool negative = delta.starts_with(u'-');
                if (negative || delta.starts_with(u'+')) delta.remove_prefix(1);
                int ms = number(delta);
                if (ms >= 0) offset = negative ? -ms : ms;
            } else if (auto ms = timestamp(tag); ms >= 0) {
                times.push_back(ms);
            } else if (!times.empty()) break;
            row.remove_prefix(close + 1);
        }
        while (!row.empty() && (row.back() == u'\r' || row.back() == u' ' || row.back() == u'\t'))
            row.remove_suffix(1);
        if (row.empty()) continue;
        for (int ms : times) lines.push_back({ms, int(row.data()-file.data()), int(row.size())});
    }
    for (auto& line : lines)
        line.ms = int(std::clamp<long long>(0LL + line.ms + offset, 0, std::numeric_limits<int>::max()));
    std::stable_sort(lines.begin(), lines.end(), [](auto a, auto b) { return a.ms < b.ms; });
    return lines;
}
}
