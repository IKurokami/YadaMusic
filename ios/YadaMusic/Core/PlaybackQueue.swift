import Foundation

struct QueueItem: Codable, Identifiable, Equatable {
    var id = UUID()
    let trackID: UUID
}

struct PlaybackQueue: Codable {
    enum Loop: String, Codable { case off, all, one }

    private(set) var items: [QueueItem] = []
    private(set) var index = 0
    var loop = Loop.off
    var current: QueueItem? { items.indices.contains(index) ? items[index] : nil }
    var upcoming: [QueueItem] { Array(items.dropFirst(index + 1)) }
    var canGoBack: Bool { index > 0 || (loop == .all && items.count > 1) }
    var canAdvance: Bool { index + 1 < items.count || (loop == .all && !items.isEmpty) }

    mutating func start(_ ids: [UUID], at first: Int = 0) {
        guard ids.indices.contains(first) else { return }
        items = ids.map { QueueItem(trackID: $0) }
        index = first
    }

    mutating func insert(_ id: UUID, next: Bool) {
        items.insert(QueueItem(trackID: id), at: next ? min(index + 1, items.count) : items.count)
    }

    mutating func select(_ item: QueueItem) {
        if let position = items.firstIndex(of: item) { index = position }
    }

    mutating func setUpcoming(_ tail: [QueueItem]) {
        guard current != nil else { return }
        items = Array(items.prefix(index + 1)) + tail
    }

    mutating func advance(automatic: Bool) -> Bool {
        if automatic && loop == .one { return current != nil }
        guard canAdvance else { return false }
        index = (index + 1) % items.count
        return true
    }

    mutating func previous() {
        if index > 0 { index -= 1 }
        else if loop == .all && !items.isEmpty { index = items.count - 1 }
    }

    // Keep the same occurrence when earlier copies disappear. If the current
    // song is removed, select the following song, or the final remaining one.
    mutating func remove(trackID: UUID) {
        let before = items.prefix(index).filter { $0.trackID != trackID }.count
        items.removeAll { $0.trackID == trackID }
        index = min(before, max(0, items.count - 1))
    }
}
