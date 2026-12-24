import Foundation

struct ResumeState: Codable {
    var queue = PlaybackQueue()
    var position = 0.0
    var speed: Float = 1
}

struct Storage {
    let root: URL
    var libraryURL: URL { root.appendingPathComponent("library.json") }
    var resumeURL: URL { root.appendingPathComponent("playback.json") }

    func directory(_ id: UUID) -> URL {
        root.appendingPathComponent(id.uuidString, isDirectory: true)
    }

    func load<T: Decodable>(_ type: T.Type, from url: URL) throws -> T? {
        if !FileManager.default.fileExists(atPath: url.path) { return nil }
        return try JSONDecoder().decode(T.self, from: Data(contentsOf: url))
    }

    func save<T: Encodable>(_ value: T, to url: URL) throws {
        try FileManager.default.createDirectory(at: root, withIntermediateDirectories: true)
        try JSONEncoder().encode(value).write(to: url, options: .atomic)
    }
}
