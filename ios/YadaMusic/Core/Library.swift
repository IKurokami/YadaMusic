import Foundation

struct Track: Codable, Identifiable, Equatable {
    var id = UUID()
    var filename: String
    var digest: String
    var title: String
    var artist: String
    var album: String
    var duration: Double
    var hasCover = false
    var favorite = false
    var lyricsOffset = 0

    func matches(_ query: String) -> Bool {
        [title, artist, album].contains { $0.localizedStandardContains(query) }
    }
}

struct Playlist: Codable, Identifiable, Equatable {
    var id = UUID()
    var name: String
    var tracks: [UUID] = []
}

enum CollectionPage: Codable, Hashable {
    case songs, favorites, album(String), artist(String), playlist(UUID)
}

struct Library: Codable {
    var tracks: [Track] = []
    var playlists: [Playlist] = []
    var recentlyPlayed: [UUID] = []
    var recentlyViewed: [CollectionPage] = []
    var youtube: MusicBookmarks? // Optional so libraries from 0.1 still decode.

    func songs(on page: CollectionPage) -> [Track] {
        switch page {
        case .songs: return tracks
        case .favorites: return tracks.filter(\.favorite)
        case .album(let album): return tracks.filter { $0.album == album }
        case .artist(let artist): return tracks.filter { $0.artist == artist }
        case .playlist(let id):
            guard let list = playlists.first(where: { $0.id == id }) else { return [] }
            return resolve(list.tracks)
        }
    }

    func resolve(_ ids: [UUID]) -> [Track] {
        let lookup = Dictionary(uniqueKeysWithValues: tracks.map { ($0.id, $0) })
        return ids.compactMap { lookup[$0] }
    }

    mutating func visit(_ page: CollectionPage) {
        switch page {
        case .songs, .favorites: return
        default: break
        }
        recentlyViewed.removeAll { $0 == page }
        recentlyViewed.insert(page, at: 0)
        recentlyViewed = Array(recentlyViewed.prefix(8))
    }

    mutating func heard(_ id: UUID) {
        recentlyPlayed.removeAll { $0 == id }
        recentlyPlayed.insert(id, at: 0)
        recentlyPlayed = Array(recentlyPlayed.prefix(24))
    }

    mutating func deletePlaylist(_ id: UUID) {
        playlists.removeAll { $0.id == id }
        recentlyViewed.removeAll { $0 == .playlist(id) }
    }

    mutating func remove(_ track: Track) {
        tracks.removeAll { $0.id == track.id }
        recentlyPlayed.removeAll { $0 == track.id }
        for index in playlists.indices {
            playlists[index].tracks.removeAll { $0 == track.id }
        }
        if !tracks.contains(where: { $0.album == track.album }) {
            recentlyViewed.removeAll { $0 == .album(track.album) }
        }
        if !tracks.contains(where: { $0.artist == track.artist }) {
            recentlyViewed.removeAll { $0 == .artist(track.artist) }
        }
    }
}
