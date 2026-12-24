import SwiftUI

extension Player {
    var bookmarks: MusicBookmarks { library.youtube ?? MusicBookmarks() }

    func changeBookmarks(_ edit: (inout MusicBookmarks) -> Void) {
        var updated = bookmarks
        edit(&updated)
        library.youtube = updated
        saveLibrary()
    }
}

@MainActor @Observable
final class CatalogSession {
    // Deliberately session-only. A user can browse and save links without configuring a key.
    var key = ""
    var enabled: Bool { !key.isEmpty }
}

struct CatalogScreen: Hashable {
    let title: String
    let query: CatalogQuery
}

private final class NoRedirects: NSObject, URLSessionTaskDelegate {
    func urlSession(_ session: URLSession, task: URLSessionTask,
                    willPerformHTTPRedirection response: HTTPURLResponse, newRequest request: URLRequest,
                    completionHandler: @escaping (URLRequest?) -> Void) { completionHandler(nil) }
}

enum PublicCatalog {
    // Fetch only public metadata. Never connect to an audio or video stream.
    static func page(_ query: CatalogQuery, token: String?, key: String) async throws -> CatalogPage {
        guard !key.isEmpty else { throw URLError(.userAuthenticationRequired) }
        var request = URLRequest(url: query.endpoint(page: token), cachePolicy: .reloadIgnoringLocalCacheData,
                                 timeoutInterval: 15)
        request.setValue(key, forHTTPHeaderField: "X-Goog-Api-Key")
        request.setValue(Bundle.main.bundleIdentifier, forHTTPHeaderField: "X-Ios-Bundle-Identifier")
        let session = URLSession(configuration: .ephemeral)
        defer { session.finishTasksAndInvalidate() }
        let (data, response) = try await session.data(for: request, delegate: NoRedirects())
        guard let http = response as? HTTPURLResponse else { throw URLError(.badServerResponse) }
        guard http.statusCode == 200 else {
            throw URLError([400, 401, 403].contains(http.statusCode) ? .userAuthenticationRequired : .badServerResponse)
        }
        return try JSONDecoder().decode(CatalogPage.self, from: data)
    }

    static func previewTitle(_ link: MusicLink) async -> String? {
        guard link.kind == .song || link.kind == .playlist else { return nil }
        struct Preview: Decodable { let title: String }
        let canonical = link.url.absoluteString.replacingOccurrences(of: "music.youtube.com", with: "www.youtube.com")
        let endpoint = URL(string: "https://www.youtube.com/oembed")!.appending(queryItems: [
            .init(name: "url", value: canonical), .init(name: "format", value: "json")
        ])
        let request = URLRequest(url: endpoint, timeoutInterval: 6)
        guard let (data, response) = try? await URLSession.shared.data(for: request, delegate: NoRedirects()),
              (response as? HTTPURLResponse)?.statusCode == 200 else { return nil }
        return try? JSONDecoder().decode(Preview.self, from: data).title
    }
}

struct CatalogView: View {
    let page: CatalogScreen
    @Environment(CatalogSession.self) private var session
    @State private var filter = CatalogQuery.Filter.video

    private var query: CatalogQuery {
        if case .search(let term, _) = page.query { return .search(term, filter) }
        return page.query
    }

    var body: some View {
        List {
            if case .search(let term, _) = query {
                Picker("Filter", selection: $filter) {
                    Text("Music videos").tag(CatalogQuery.Filter.video)
                    Text("Channels").tag(CatalogQuery.Filter.channel)
                    Text("Playlists").tag(CatalogQuery.Filter.playlist)
                }
                .pickerStyle(.segmented)
                Link("Search on YouTube Music", destination: MusicLink(kind: .search, value: term).url)
            }
            if session.enabled {
                CatalogResults(query: query).id(query)
            }
        }
        .listStyle(.plain)
        .navigationTitle(page.title)
        .navigationBarTitleDisplayMode(.inline)
    }
}

struct CatalogResults: View {
    let query: CatalogQuery
    @Environment(CatalogSession.self) private var session
    @State private var rows: [CatalogPage.Row] = []
    @State private var next: String?
    @State private var page = 0
    @State private var completedPage: Int?
    @State private var loading = true
    @State private var error: String?

    var body: some View {
        Section("YouTube") {
            ForEach(rows) { row in
                BookmarkRow(item: row.bookmark, subtitle: row.byline,
                            thumbnail: row.thumbnail, channel: row.channel)
            }
            if loading {
                ProgressView().frame(maxWidth: .infinity)
            } else if let error {
                Text(error).foregroundStyle(.secondary)
                Button("Retry") { page += 1 }
            } else if next != nil {
                Button("Load more") { page += 1 }
            } else if rows.isEmpty {
                Text("No results").foregroundStyle(.secondary)
            }
        }
        .task(id: page) {
            guard completedPage != page else { return }
            loading = true
            error = nil
            do {
                let result = try await PublicCatalog.page(query, token: next, key: session.key)
                guard !Task.isCancelled else { return }
                var known = Set(rows.map(\.id))
                rows += result.rows.filter { known.insert($0.id).inserted }
                next = result.nextPageToken
            } catch {
                guard !Task.isCancelled else { return }
                self.error = (error as? URLError)?.code == .userAuthenticationRequired
                    ? String(localized: "Check API access, quota or playlist visibility.")
                    : String(localized: "Can’t load YouTube results. Check your connection.")
            }
            completedPage = page
            loading = false
        }
    }
}
