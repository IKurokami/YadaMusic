import Foundation

// Run without booting a simulator. See README.md.
@main
enum CoreTests {
    static func main() throws {
        let a = Track(filename: "a.m4a", digest: "a", title: "Nắng", artist: "An", album: "AM", duration: 90)
        let b = Track(filename: "b.mp3", digest: "b", title: "Sea", artist: "Minh", album: "PM", duration: 15)
        var library = Library(tracks: [a, b])
        let list = Playlist(name: "Trip", tracks: [b.id, a.id])
        library.playlists.append(list)
        precondition(library.songs(on: .playlist(list.id)) == [b, a])
        precondition(library.songs(on: .album("AM")) == [a])
        precondition(library.songs(on: .artist("Minh")) == [b])
        precondition(a.matches("nắng") && b.matches("MINH"))
        library.tracks[0].favorite = true
        precondition(library.songs(on: .favorites).map(\.id) == [a.id])
        library.heard(a.id)
        library.heard(b.id)
        library.heard(a.id)
        precondition(library.recentlyPlayed == [a.id, b.id])
        library.visit(.album("AM"))
        library.visit(.playlist(list.id))
        library.visit(.album("AM"))
        precondition(library.recentlyViewed == [.album("AM"), .playlist(list.id)])
        library.remove(a)
        precondition(library.recentlyPlayed == [b.id])
        precondition(library.songs(on: .playlist(list.id)) == [b])
        precondition(library.recentlyViewed == [.playlist(list.id)])
        library.deletePlaylist(list.id)
        precondition(library.recentlyViewed.isEmpty)
        print("PASS library, playlists, history and deletion")

        var queue = PlaybackQueue()
        precondition(!queue.advance(automatic: true))
        queue.start([a.id, b.id, a.id])
        let last = queue.items[2]
        precondition(last.id != queue.items[0].id)
        queue.insert(b.id, next: true)
        precondition(queue.upcoming.map(\.trackID) == [b.id, b.id, a.id])
        queue.setUpcoming(queue.upcoming.reversed())
        precondition(queue.advance(automatic: true) && queue.current == last)
        queue.loop = .one
        precondition(queue.advance(automatic: true) && queue.current == last)
        precondition(queue.advance(automatic: false) && queue.index == 2)
        let selected = queue.current
        queue.remove(trackID: a.id)
        precondition(queue.index == 0 && queue.current == selected)
        queue.loop = .off
        precondition(queue.advance(automatic: true) && !queue.advance(automatic: true))
        queue.loop = .all
        precondition(queue.advance(automatic: true) && queue.index == 0)
        queue.previous()
        precondition(queue.index == 1)
        queue.remove(trackID: b.id)
        precondition(queue.items.isEmpty && queue.current == nil)
        queue.insert(b.id, next: true)
        precondition(queue.current?.trackID == b.id)
        print("PASS repeated queue entries, editing and repeat modes")

        queue.loop = .off
        queue.start([a.id, b.id])
        precondition(PlayerMotion.fraction(-30, height: 800) == 0)
        precondition(PlayerMotion.fraction(580, height: 800) == 1)
        precondition(!PlayerMotion.shouldCommit(12, projected: 18, height: 800))
        precondition(PlayerMotion.shouldCommit(78, projected: 390, height: 800))
        precondition(!PlayerMotion.shouldCommit(105, projected: -230, height: 800))
        precondition(PlayerMotion.swipe(140, projected: 180, width: 320, queue: queue) == .none)
        precondition(PlayerMotion.swipe(-100, projected: -130, width: 320, queue: queue) == .next)
        precondition(PlayerMotion.swipe(-100, projected: 200, width: 320, queue: queue) == .none)
        precondition(queue.advance(automatic: false))
        precondition(PlayerMotion.swipe(98, projected: 135, width: 320, queue: queue) == .back)
        precondition(PlayerMotion.swipe(-120, projected: -180, width: 320, queue: queue) == .none)
        print("PASS interactive player bounds, flicks, cancellation and queue edges")

        let previousLibrary = try JSONDecoder().decode(Library.self, from: JSONEncoder().encode(library))
        precondition(previousLibrary.youtube == nil && previousLibrary.tracks == [b])
        let link = "https://music.youtube.com/watch?v=ab_12345-ZZ&si=private&list=PL123_4"
        let both = MusicLink.parse(link)
        precondition(both.map(\.kind) == [.song, .playlist])
        precondition(!both[0].url.absoluteString.contains("si="))
        precondition(MusicLink.parse("https://youtu.be/ab_12345-ZZ?t=2") == [both[0]])
        precondition(MusicLink.parse("https://www.youtube.com/@singer").first?.kind == .artist)
        precondition(MusicLink.parse("https://music.youtube.com/browse/MPREabc").first?.kind == .album)
        for bad in ["https://music.youtube.com.fake/watch?v=ab_12345-ZZ",
                    "http://youtu.be/ab_12345-ZZ", "https://youtube.com@fake.org/playlist?list=PL123",
                    "https://www.youtube.com/watch?v=short", "https://music.youtube.com/playlist?list=a%2Fb"] {
            precondition(MusicLink.parse(bad).isEmpty)
        }
        let term = "Mưa & Nắng #1"
        for destination in both + [MusicLink(kind: .search, value: term), .init(kind: .artist, value: "UC123")] {
            precondition(MusicLink.parse(destination.url.absoluteString) == [destination])
        }
        var bookmarks = MusicBookmarks()
        for i in 1...15 {
            let item = MusicBookmark(link: .init(kind: .search, value: String(i)), title: String(i))
            bookmarks.visit(item)
            bookmarks.save(item)
            bookmarks.save(item)
        }
        precondition(bookmarks.saved.count == 15 && bookmarks.recent.count == 12)
        precondition(bookmarks.recent.first?.title == "15")
        library.youtube = bookmarks
        print("PASS old library, canonical music links, duplicate bookmarks and recents")

        let feed = #"{"items":[{"id":{"videoId":"ab_12345-ZZ"},"snippet":{"title":"A &amp; B","channelTitle":"An","channelId":"UC123"}},{"id":{"channelId":"UC123"},"snippet":{"title":"An"}},{"id":{"playlistId":"PL12"},"snippet":{"title":"Mix"}},{"id":"ab_12345-ZZ","snippet":{"title":"Chart"}},{"id":"entry","snippet":{"title":"Track","resourceId":{"videoId":"ab_12345-ZZ"},"videoOwnerChannelTitle":"Artist"}},{"id":"invalid","snippet":{"title":"Deleted"}}],"nextPageToken":"next"}"#
        let result = try JSONDecoder().decode(CatalogPage.self, from: Data(feed.utf8))
        precondition(result.rows.map(\.bookmark.link.kind) == [.song, .artist, .playlist, .song, .song])
        precondition(result.rows.first?.bookmark.title == "A & B")
        precondition(result.rows.first?.channel?.link.value == "UC123")
        precondition(result.rows.last?.byline == "Artist" && result.nextPageToken == "next")
        let endpoint = CatalogQuery.search(term, .video).endpoint(page: result.nextPageToken)
        let params = URLComponents(url: endpoint, resolvingAgainstBaseURL: false)?.queryItems ?? []
        precondition(endpoint.host == "youtube.googleapis.com" && endpoint.lastPathComponent == "search")
        precondition(params.contains(.init(name: "q", value: term)) && params.contains(.init(name: "pageToken", value: "next")))
        precondition(params.contains(.init(name: "videoCategoryId", value: "10")))
        precondition(CatalogQuery.playlist("PL12").endpoint().lastPathComponent == "playlistItems")
        precondition(CatalogQuery.popular("VN").endpoint().lastPathComponent == "videos")
        print("PASS YouTube metadata, discovery, filters and pagination")

        let lrc = Lyrics("\u{feff}[00:03.000][00:01.00]Hi\r\n[00:02.5]<00:02.5>Chào\n[00:60.1]bad\n[offset:+250]")
        precondition(lrc.lines.map(\.text) == ["Hi", "Chào", "Hi"])
        precondition(lrc.current(at: 0.74, adjustment: 0) == nil)
        precondition(lrc.current(at: 0.75, adjustment: 0) == 0)
        precondition(lrc.current(at: 2.2, adjustment: 50) == 1)
        precondition(lrc.current(at: 3, adjustment: 0) == 2)
        precondition(Lyrics("bad").lines.isEmpty)
        precondition(Lyrics(String(repeating: "[00:01]", count: 20001) + "a").lines.isEmpty)
        print("PASS LRC ordering, CRLF, word marks and offsets")

        let folder = FileManager.default.temporaryDirectory.appendingPathComponent(UUID().uuidString)
        defer { try? FileManager.default.removeItem(at: folder) }
        let disk = Storage(root: folder)
        let empty = try disk.load(Library.self, from: disk.libraryURL)
        precondition(empty == nil)
        try disk.save(library, to: disk.libraryURL)
        try disk.save(ResumeState(queue: queue, position: 4.25, speed: 1.25), to: disk.resumeURL)
        let saved = try disk.load(Library.self, from: disk.libraryURL)
        let state = try disk.load(ResumeState.self, from: disk.resumeURL)
        precondition(saved?.tracks == [b] && saved?.youtube?.saved == bookmarks.saved)
        precondition(state?.queue.current == queue.current && state?.position == 4.25 && state?.speed == 1.25)
        try Data("broken".utf8).write(to: disk.libraryURL)
        do {
            _ = try disk.load(Library.self, from: disk.libraryURL)
            fatalError("Expected corrupted data to throw")
        } catch is DecodingError {}
        print("PASS storage round trip and invalid data")
    }
}
