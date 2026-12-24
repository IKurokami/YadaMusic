import AVFoundation
import CryptoKit
import ImageIO
import UIKit

extension Storage {
    static let local = Storage(root: URL.applicationSupportDirectory.appending(path: "YadaMusic"))
}

extension Track {
    var folder: URL { Storage.local.directory(id) }
    var audioURL: URL { folder.appendingPathComponent(filename) }
    var lyricsURL: URL { folder.appending(path: "lyrics.lrc") }
    func coverURL(small: Bool) -> URL { folder.appending(path: small ? "thumb.jpg" : "cover.jpg") }
}

enum MediaError: LocalizedError {
    case invalidAudio, invalidLyrics, inaccessible

    var errorDescription: String? {
        switch self {
        case .invalidAudio: return String(localized: "This audio format can’t be played.")
        case .invalidLyrics: return String(localized: "Choose a UTF-8 LRC file with timed lines.")
        case .inaccessible: return String(localized: "The file is unavailable. Download it in Files and try again.")
        }
    }
}

actor MediaFiles {
    static let shared = MediaFiles()

    // File providers may need to download an iCloud item before lending us the URL.
    private func read<T>(_ url: URL, perform: (URL) throws -> T) throws -> T {
        let access = url.startAccessingSecurityScopedResource()
        defer { if access { url.stopAccessingSecurityScopedResource() } }
        var error: NSError?
        var result: Result<T, Error>?
        NSFileCoordinator().coordinate(readingItemAt: url, options: [], error: &error) { local in
            result = Result { try perform(local) }
        }
        if let error { throw error }
        guard let result else { throw MediaError.inaccessible }
        return try result.get()
    }

    func importAudio(_ source: URL, existing: Set<String>) async throws -> Track? {
        var track = Track(filename: source.lastPathComponent, digest: "",
                          title: source.deletingPathExtension().lastPathComponent,
                          artist: "", album: "", duration: 0)
        let manager = FileManager.default
        try manager.createDirectory(at: track.folder, withIntermediateDirectories: true)
        var keep = false
        defer { if !keep { try? manager.removeItem(at: track.folder) } }
        try read(source) { try manager.copyItem(at: $0, to: track.audioURL) }
        track.digest = try checksum(track.audioURL)
        guard !existing.contains(track.digest) else { return nil }

        let asset = AVURLAsset(url: track.audioURL)
        let duration = try await asset.load(.duration).seconds
        guard duration.isFinite, duration > 0, (try? AVAudioPlayer(contentsOf: track.audioURL)) != nil
        else { throw MediaError.invalidAudio }
        track.duration = duration
        let metadata = (try? await asset.load(.commonMetadata)) ?? []
        for entry in metadata {
            switch entry.commonKey {
            case .commonKeyTitle:
                if let title = try? await entry.load(.stringValue), !title.isEmpty { track.title = title }
            case .commonKeyArtist:
                track.artist = (try? await entry.load(.stringValue)) ?? ""
            case .commonKeyAlbumName:
                track.album = (try? await entry.load(.stringValue)) ?? ""
            case .commonKeyArtwork:
                if let data = try? await entry.load(.dataValue) {
                    track.hasCover = saveCover(data, for: track)
                }
            default: break
            }
        }
        keep = true
        return track
    }

    private func checksum(_ url: URL) throws -> String {
        let file = try FileHandle(forReadingFrom: url)
        defer { try? file.close() }
        var hash = SHA256()
        while let bytes = try file.read(upToCount: 256 * 1024), !bytes.isEmpty {
            hash.update(data: bytes)
        }
        return Data(hash.finalize()).base64EncodedString()
    }

    private func saveCover(_ data: Data, for track: Track) -> Bool {
        guard let source = CGImageSourceCreateWithData(data as CFData, nil) else { return false }
        for size in [160, 1024] {
            let options: [CFString: Any] = [
                kCGImageSourceCreateThumbnailFromImageAlways: true,
                kCGImageSourceCreateThumbnailWithTransform: true,
                kCGImageSourceThumbnailMaxPixelSize: size
            ]
            guard let image = CGImageSourceCreateThumbnailAtIndex(source, 0, options as CFDictionary),
                  let jpeg = UIImage(cgImage: image).jpegData(compressionQuality: 0.88)
            else { return false }
            do { try jpeg.write(to: track.coverURL(small: size == 160), options: .atomic) }
            catch { return false }
        }
        return true
    }

    func lyrics(for track: Track, importing url: URL? = nil) throws -> Lyrics? {
        if url == nil && !FileManager.default.fileExists(atPath: track.lyricsURL.path) { return nil }
        let raw = try read(url ?? track.lyricsURL) { file -> String in
            let handle = try FileHandle(forReadingFrom: file)
            defer { try? handle.close() }
            let limit = 2 * 1024 * 1024
            guard let data = try handle.read(upToCount: limit + 1), data.count <= limit,
                  let text = String(data: data, encoding: .utf8) else { throw MediaError.invalidLyrics }
            return text
        }
        let lyrics = Lyrics(raw)
        guard lyrics.lines.contains(where: { !$0.text.isEmpty }) else {
            throw MediaError.invalidLyrics
        }
        if url != nil { try raw.write(to: track.lyricsURL, atomically: true, encoding: .utf8) }
        return lyrics
    }
}
