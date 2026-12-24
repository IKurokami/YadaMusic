import Foundation

// Only canonical, user-opened destinations. Drop referrers, timestamps and share tokens.
struct MusicLink: Codable, Hashable, Identifiable {
    enum Kind: String, Codable, CaseIterable { case song, playlist, artist, album, search }
    let kind: Kind
    let value: String
    var id: String { kind.rawValue + ":" + value }
    static let home = URL(string: "https://music.youtube.com/")!

    var url: URL {
        switch kind {
        case .song: return Self.home.appending(path: "watch").appending(queryItems: [.init(name: "v", value: value)])
        case .playlist: return Self.home.appending(path: "playlist").appending(queryItems: [.init(name: "list", value: value)])
        case .artist: return Self.home.appending(path: value.hasPrefix("@") ? value : "channel/" + value)
        case .album: return Self.home.appending(path: "browse/" + value)
        case .search: return Self.home.appending(path: "search").appending(queryItems: [.init(name: "q", value: value)])
        }
    }

    static func checked(_ kind: Kind, _ raw: String?) -> Self? {
        guard let raw, !raw.isEmpty, raw.utf8.count <= 256 else { return nil }
        if kind == .search { return Self(kind: kind, value: raw) }
        let handle = kind == .artist && raw.hasPrefix("@")
        let allowed = CharacterSet(charactersIn: "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_")
        let chars = handle ? raw.dropFirst() : raw[...]
        guard !chars.isEmpty, chars.unicodeScalars.allSatisfy({ allowed.contains($0) || (handle && $0 == ".") }),
              kind != .song || raw.count == 11 else { return nil }
        return Self(kind: kind, value: raw)
    }

    static func parse(_ text: String) -> [Self] {
        let raw = text.trimmingCharacters(in: .whitespacesAndNewlines)
        guard raw.utf8.count < 4096, let parts = URLComponents(string: raw),
              parts.scheme?.lowercased() == "https", let host = parts.host?.lowercased(),
              parts.user == nil, parts.password == nil, parts.port == nil,
              ["youtu.be","youtube.com","www.youtube.com","m.youtube.com","music.youtube.com"].contains(host)
        else { return [] }
        let path = parts.path.split(separator: "/").map(String.init)
        func query(_ name: String) -> String? {
            parts.queryItems?.first(where: { $0.name == name })?.value
        }
        var links: [Self] = []
        if host == "youtu.be" {
            guard path.count == 1 else { return [] }
            if let link = checked(.song, path.first) { links.append(link) }
        } else if path == ["watch"] {
            if let link = checked(.song, query("v")) { links.append(link) }
        } else if path == ["search"], let link = checked(.search, query("q")) {
            return [link]
        } else if path.count == 2 && ["shorts","live"].contains(path[0]) {
            if let link = checked(.song, path[1]) { links.append(link) }
        } else if path.count == 2 && ["channel","browse"].contains(path[0]) {
            let kind: Kind = path[0] == "channel" || path[1].hasPrefix("UC") ? .artist : .album
            if let link = checked(kind, path[1]) { links.append(link) }
        } else if path.count == 1 && path[0].hasPrefix("@") {
            if let link = checked(.artist, path.first) { links.append(link) }
        } else if path != ["playlist"] { return [] }
        if let link = checked(.playlist, query("list")) { links.append(link) }
        return links
    }
}

struct MusicBookmark: Codable, Hashable, Identifiable {
    let link: MusicLink
    var title: String
    var id: String { link.id }
}

struct MusicBookmarks: Codable {
    var saved: [MusicBookmark] = []
    var recent: [MusicBookmark] = []

    mutating func save(_ item: MusicBookmark) {
        saved.removeAll { $0.id == item.id }
        saved.insert(item, at: 0)
    }

    mutating func visit(_ item: MusicBookmark) {
        recent.removeAll { $0.id == item.id }
        recent.insert(item, at: 0)
        recent = Array(recent.prefix(12))
    }
}

enum CatalogQuery: Hashable {
    enum Filter: String, CaseIterable { case video, playlist, channel }
    case popular(String)
    case search(String, Filter)
    case playlist(String)
    case artist(String)

    func endpoint(page: String? = nil) -> URL {
        let method: String
        var query: [String: String] = ["part": "snippet", "maxResults": "20", "pageToken": page ?? ""]
        if page == nil { query["pageToken"] = nil }
        switch self {
        case .popular(let region):
            method = "videos"
            query["regionCode"] = region
            query["chart"] = "mostPopular"
            query["videoCategoryId"] = "10"
        case let .search(term, filter):
            method = "search"
            query["q"] = term
            query["type"] = filter.rawValue
            if filter == .video { query["videoCategoryId"] = "10" }
        case .playlist(let id):
            method = "playlistItems"
            query["playlistId"] = id
        case .artist(let id):
            method = "search"
            query["channelId"] = id
            query["type"] = "video"
            query["order"] = "date"
        }
        return URL(string: "https://youtube.googleapis.com/youtube/v3/")!
            .appending(path: method).appending(queryItems: query.map { URLQueryItem(name: $0.key, value: $0.value) })
    }
}

struct CatalogPage: Decodable {
    struct Row: Identifiable {
        let id: String
        let bookmark: MusicBookmark
        let byline: String
        let thumbnail: URL?
        let channel: MusicBookmark?
    }
    let rows: [Row]
    let nextPageToken: String?

    private struct Response: Decodable {
        let items: [Item]
        let nextPageToken: String?
    }
    private struct Resource: Decodable {
        let videoId: String?
        let playlistId: String?
        let channelId: String?
        var link: MusicLink? {
            MusicLink.checked(.song, videoId) ?? MusicLink.checked(.playlist, playlistId)
                ?? MusicLink.checked(.artist, channelId)
        }
    }
    private struct Snippet: Decodable {
        struct Thumbnail: Decodable { let url: URL? }
        let title: String
        let channelTitle: String?
        let channelId: String?
        let videoOwnerChannelTitle: String?
        let videoOwnerChannelId: String?
        let resourceId: Resource?
        let thumbnails: [String: Thumbnail]?
    }
    private struct Item: Decodable {
        enum Keys: String, CodingKey { case id, snippet }
        let id: String?
        let resource: Resource?
        let snippet: Snippet?
        init(from decoder: Decoder) throws {
            let container = try decoder.container(keyedBy: Keys.self)
            id = try? container.decode(String.self, forKey: .id)
            resource = try? container.decode(Resource.self, forKey: .id)
            snippet = try container.decodeIfPresent(Snippet.self, forKey: .snippet)
        }
    }

    init(from decoder: Decoder) throws {
        let response = try Response(from: decoder)
        nextPageToken = response.nextPageToken
        rows = response.items.compactMap { item in
            guard let info = item.snippet,
                  let link = info.resourceId?.link ?? item.resource?.link ?? MusicLink.checked(.song, item.id)
            else { return nil }
            let image = info.thumbnails?["medium"]?.url ?? info.thumbnails?["default"]?.url
            let artist = info.videoOwnerChannelTitle ?? info.channelTitle ?? ""
            let channel = MusicLink.checked(.artist, info.videoOwnerChannelId ?? info.channelId)
            let name = info.title.replacingOccurrences(of: "&#39;", with: "'")
                .replacingOccurrences(of: "&quot;", with: "\"")
                .replacingOccurrences(of: "&amp;", with: "&")
            return Row(id: item.id ?? link.id, bookmark: MusicBookmark(link: link, title: name),
                       byline: artist, thumbnail: image?.scheme == "https" ? image : nil,
                       channel: channel.map { MusicBookmark(link: $0, title: artist) })
        }
    }
}
