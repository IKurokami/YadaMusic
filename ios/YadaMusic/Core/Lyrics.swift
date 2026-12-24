import Foundation

struct LyricLine: Identifiable, Equatable {
    let id: Int
    let time: Double
    let text: String
}

struct Lyrics: Equatable {
    let lines: [LyricLine]

    init(_ source: String) {
        var offset = 0
        var cues: [(Double, String)] = []
        for raw in source.split(whereSeparator: \.isNewline) {
            var rest = raw[...].drop(while: { $0.isWhitespace || $0 == "\u{feff}" })
            var times: [Double] = []
            while rest.first == "[", let close = rest.firstIndex(of: "]") {
                let tag = rest[rest.index(after: rest.startIndex)..<close]
                rest = rest[rest.index(after: close)...]
                if tag.lowercased().hasPrefix("offset:") {
                    offset = Int(tag.dropFirst(7).trimmingCharacters(in: .whitespaces)) ?? 0
                } else if let time = Self.timestamp(tag) {
                    times.append(time)
                }
            }
            guard !times.isEmpty else { continue }
            // Enhanced LRC can include word marks within the line.
            let text = String(rest).replacingOccurrences(
                of: #"<\d+:\d{1,2}(?:\.\d+)?>"#, with: "", options: .regularExpression
            ).trimmingCharacters(in: .whitespaces)
            guard times.count <= 20000 - cues.count else { lines = []; return }
            for time in times { cues.append((time, text)) }
        }

        lines = cues.sorted { $0.0 < $1.0 }.enumerated().map { index, cue in
            LyricLine(id: index, time: cue.0 - Double(offset) / 1000, text: cue.1)
        }
    }

    private static func timestamp(_ tag: Substring) -> Double? {
        let parts = tag.split(separator: ":", omittingEmptySubsequences: false)
        guard parts.count == 2, let minutes = Int(parts[0]), minutes >= 0,
              let seconds = Double(parts[1]), (0..<60).contains(seconds) else { return nil }
        return 60 * Double(minutes) + seconds
    }

    func current(at time: Double, adjustment: Int) -> Int? {
        let position = time + Double(adjustment) / 1000
        var low = 0, high = lines.count
        while low < high {
            let middle = (low + high) / 2
            if lines[middle].time <= position { low = middle + 1 }
            else { high = middle }
        }
        return low == 0 ? nil : low - 1
    }
}
