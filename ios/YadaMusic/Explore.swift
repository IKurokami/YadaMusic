import SwiftUI
import UIKit

extension MusicLink.Kind {
    var title: LocalizedStringKey {
        switch self {
        case .song: "Songs"
        case .playlist: "Playlists"
        case .artist: "Artists"
        case .album: "Albums"
        case .search: "Search"
        }
    }
    var icon: String {
        switch self {
        case .song: "music.note"
        case .playlist: "music.note.list"
        case .artist: "music.mic"
        case .album: "square.stack"
        case .search: "magnifyingglass"
        }
    }
}

struct YouTubeSongActions: View {
    let song: Track
    var body: some View {
        let query = [song.title, song.artist].filter { !$0.isEmpty }.joined(separator: " ")
        Menu("YouTube Music", systemImage: "play.circle") {
            Link("Find this song", destination: MusicLink(kind: .search, value: query).url)
            if !song.artist.isEmpty {
                Link("Find artist", destination: MusicLink(kind: .search, value: song.artist).url)
            }
            if !song.album.isEmpty {
                Link("Find album", destination: MusicLink(kind: .search, value: song.album + " " + song.artist).url)
            }
        }
    }
}

struct YouTubeSearchRow: View {
    let term: String
    var body: some View {
        let links = MusicLink.parse(term)
        if !links.isEmpty {
            ForEach(links) { link in
                BookmarkRow(item: MusicBookmark(link: link, title: link.value))
            }
        } else if !term.contains("://") {
            BookmarkRow(item: MusicBookmark(link: MusicLink(kind: .search, value: term), title: term),
                        subtitle: String(localized: "Search on YouTube Music"))
        } else {
            Text("Paste a YouTube Music or YouTube link.").foregroundStyle(.secondary)
        }
    }
}

struct BookmarkRow: View {
    @Environment(Player.self) private var player
    @Environment(CatalogSession.self) private var session
    @Environment(\.openURL) private var openURL
    let item: MusicBookmark
    var subtitle = ""
    var thumbnail: URL?
    var channel: MusicBookmark?
    @State private var renaming = false
    @State private var name = ""

    private var page: CatalogScreen? {
        guard session.enabled else { return nil }
        let query: CatalogQuery
        switch item.link.kind {
        case .search: query = .search(item.link.value, .video)
        case .playlist: query = .playlist(item.link.value)
        case .artist where item.link.value.hasPrefix("UC"): query = .artist(item.link.value)
        default: return nil
        }
        return CatalogScreen(title: item.title, query: query)
    }

    private var saved: Bool { player.bookmarks.saved.contains { $0.id == item.id } }

    var body: some View {
        HStack(spacing: 4) {
            if let page {
                NavigationLink(value: page) { label }
                    .simultaneousGesture(TapGesture().onEnded { remember() })
            } else {
                Button { open() } label: {
                    HStack {
                        label
                        Image(systemName: "arrow.up.right").font(.caption).foregroundStyle(.secondary)
                    }
                    .contentShape(Rectangle())
                }
                .buttonStyle(.plain)
            }
            Menu {
                Button("Copy link", systemImage: "doc.on.doc") {
                    UIPasteboard.general.string = item.link.url.absoluteString
                }
                if let channel, channel.id != item.id {
                    Link("View channel", destination: channel.link.url)
                }
                if saved {
                    Button("Rename", systemImage: "pencil") { name = item.title; renaming = true }
                    Button("Remove bookmark", systemImage: "bookmark.slash", role: .destructive) {
                        player.changeBookmarks { $0.saved.removeAll { $0.id == item.id } }
                    }
                } else {
                    Button("Save link", systemImage: "bookmark") {
                        player.changeBookmarks { $0.save(item) }
                    }
                }
                ShareLink(item: item.link.url)
            } label: {
                Image(systemName: saved ? "bookmark.fill" : "ellipsis")
                    .frame(width: 44, height: 44).contentShape(Rectangle())
            }
            .buttonStyle(.borderless)
            .accessibilityLabel("More")
        }
        .alert("Rename", isPresented: $renaming) {
            TextField("Name", text: $name)
            Button("Cancel", role: .cancel) {}
            Button("Save") {
                let title = name.trimmingCharacters(in: .whitespacesAndNewlines)
                guard !title.isEmpty else { return }
                player.changeBookmarks { bookmarks in
                    bookmarks.save(MusicBookmark(link: item.link, title: String(title.prefix(256))))
                    if let index = bookmarks.recent.firstIndex(where: { $0.id == item.id }) {
                        bookmarks.recent[index].title = String(title.prefix(256))
                    }
                }
            }
        }
    }

    private var label: some View {
        HStack(spacing: 12) {
            if let thumbnail {
                AsyncImage(url: thumbnail) { image in
                    image.resizable().scaledToFit()
                } placeholder: { placeholder }
                    .frame(width: 76, height: 52).clipShape(.rect(cornerRadius: 7))
            } else { placeholder }
            VStack(alignment: .leading, spacing: 3) {
                Text(item.title).foregroundStyle(.primary).lineLimit(2)
                Group {
                    if subtitle.isEmpty { Text(item.link.kind.title) } else { Text(subtitle) }
                }
                .font(.subheadline).foregroundStyle(.secondary).lineLimit(1)
            }
            Spacer(minLength: 2)
        }
        .contentShape(Rectangle())
    }

    private var placeholder: some View {
        Image(systemName: item.link.kind.icon)
            .font(.title3).foregroundStyle(.tint)
            .frame(width: 46, height: 46)
            .background(.tint.opacity(0.11), in: .rect(cornerRadius: 12))
            .accessibilityHidden(true)
    }

    private func remember() {
        player.changeBookmarks { $0.visit(item) }
    }

    private func open() {
        openURL(item.link.url) { success in
            if success { remember() }
            else { player.message = String(localized: "Can’t open this link.") }
        }
    }
}

struct ExploreView: View {
    @Environment(Player.self) private var player
    @Environment(CatalogSession.self) private var session
    @State private var query = ""
    @State private var adding = false
    @State private var configuring = false
    @State private var filter: MusicLink.Kind?
    @State private var region = Locale.current.region?.identifier ?? "VN"

    private var artistSuggestions: [Track] {
        var seen = Set<String>()
        return player.library.resolve(player.library.recentlyPlayed).filter {
            !$0.artist.isEmpty && seen.insert($0.artist.lowercased()).inserted
        }
    }

    var body: some View {
        let term = query.trimmingCharacters(in: .whitespacesAndNewlines)
        let saved = player.bookmarks.saved.filter {
            (filter == nil || $0.link.kind == filter || !term.isEmpty)
                && (term.isEmpty || $0.title.localizedStandardContains(term))
        }
        List {
            if term.isEmpty {
                Section {
                    shortcuts
                    Button("Save a YouTube Music link", systemImage: "plus.circle.fill") { adding = true }
                } header: { Text("YouTube Music").textCase(nil).font(.title2.bold()).foregroundStyle(.primary) }
                  footer: { Text("Links open in YouTube Music. Bookmarks stay on this device.") }
            } else {
                Section("YouTube Music") { YouTubeSearchRow(term: term) }
            }

            if !player.bookmarks.saved.isEmpty {
                Section {
                    ForEach(saved) { BookmarkRow(item: $0) }
                    if saved.isEmpty { Text("No results").foregroundStyle(.secondary) }
                } header: {
                    HStack {
                        Text("Saved links")
                        Spacer()
                        if term.isEmpty {
                            Menu {
                                Picker("Filter", selection: $filter) {
                                    Text("All").tag(MusicLink.Kind?.none)
                                    ForEach(MusicLink.Kind.allCases, id: \.self) { kind in
                                        Text(kind.title).tag(Optional(kind))
                                    }
                                }
                            } label: {
                                Label(filter?.title ?? "All", systemImage: "line.3.horizontal.decrease.circle")
                            }
                        }
                    }
                }
            }
            if term.isEmpty && !player.bookmarks.recent.isEmpty {
                Section {
                    ForEach(player.bookmarks.recent) { BookmarkRow(item: $0) }
                } header: {
                    HStack {
                        Text("Recently opened")
                        Spacer()
                        Button("Clear") { player.changeBookmarks { $0.recent.removeAll() } }
                    }
                }
            }
            if term.isEmpty && !artistSuggestions.isEmpty {
                Section("Artists from your library") {
                    ScrollView(.horizontal) {
                        LazyHStack(alignment: .top, spacing: 16) {
                            ForEach(artistSuggestions.prefix(10)) { artist in
                                Button {
                                    query = artist.artist
                                } label: {
                                    VStack(spacing: 8) {
                                        Cover(track: artist, size: 84).clipShape(Circle())
                                        Text(artist.artist).font(.subheadline.weight(.medium))
                                            .lineLimit(2).multilineTextAlignment(.center)
                                    }
                                    .frame(width: 94)
                                }
                                .buttonStyle(.plain)
                            }
                        }
                    }
                    .scrollIndicators(.hidden)
                }
            }
            if term.isEmpty && session.enabled {
                Section {
                    Picker("Region", selection: $region) {
                        ForEach(Array(Set(["VN", "US", "JP", "KR", "GB", region])).sorted(), id: \.self) { code in
                            Text(Locale.current.localizedString(forRegionCode: code) ?? code).tag(code)
                        }
                    }
                    NavigationLink(value: CatalogScreen(title: String(localized: "Popular music"),
                                                        query: .popular(region))) {
                        Label("Popular music", systemImage: "chart.bar.fill")
                    }
                } header: { Text("YouTube") }
            }
        }
        .navigationTitle("Explore")
        .listStyle(.insetGrouped)
        .searchable(text: $query, prompt: "Search or paste a YouTube link")
        .toolbar {
            ToolbarItem(placement: .primaryAction) {
                Button("YouTube settings", systemImage: "slider.horizontal.3") { configuring = true }
            }
        }
        .sheet(isPresented: $adding) { AddBookmark() }
        .sheet(isPresented: $configuring) { CatalogSettings() }
    }

    private var shortcuts: some View {
        ViewThatFits(in: .horizontal) {
            HStack(spacing: 16) { destinations }
            VStack(alignment: .leading, spacing: 16) { destinations }
        }
        .buttonStyle(.plain)
        .font(.subheadline.weight(.medium))
        .padding(.vertical, 6)
    }

    @ViewBuilder private var destinations: some View {
        Link(destination: MusicLink.home.appending(path: "explore")) {
            Label("Discover", systemImage: "safari.fill")
        }
        Link(destination: MusicLink.home.appending(path: "library")) {
            Label("Library", systemImage: "music.note.list")
        }
        Link(destination: MusicLink.home.appending(path: "history")) {
            Label("History", systemImage: "clock.fill")
        }
    }
}

private struct AddBookmark: View {
    @Environment(Player.self) private var player
    @Environment(\.dismiss) private var dismiss
    @State private var input = ""
    @State private var name = ""
    @State private var playlist = false
    @State private var preview = ""
    private var link: MusicLink? {
        let links = MusicLink.parse(input)
        return playlist && links.count > 1 ? links.last : links.first
    }

    var body: some View {
        NavigationStack {
            Form {
                Section {
                    TextField("YouTube link", text: $input, axis: .vertical)
                        .lineLimit(1...4).textInputAutocapitalization(.never)
                        .autocorrectionDisabled().keyboardType(.URL)
                    if MusicLink.parse(input).count > 1 {
                        Toggle("Save playlist instead of song", isOn: $playlist)
                    }
                    if let link {
                        Label(link.kind.title, systemImage: link.kind.icon).foregroundStyle(.secondary)
                        TextField(preview.isEmpty ? String(localized: "Name") : preview, text: $name)
                    } else if !input.isEmpty {
                        Text("Paste a YouTube Music or YouTube link.").foregroundStyle(.secondary)
                    }
                } footer: {
                    Text("YouTube may supply a public title. You can also enter your own.")
                }
            }
            .navigationTitle("Save link")
            .navigationBarTitleDisplayMode(.inline)
            .toolbar {
                ToolbarItem(placement: .cancellationAction) { Button("Cancel") { dismiss() } }
                ToolbarItem(placement: .confirmationAction) {
                    Button("Save") {
                        guard let link else { return }
                        let text = name.trimmingCharacters(in: .whitespacesAndNewlines)
                        let title = text.isEmpty ? (preview.isEmpty ? link.value : preview) : text
                        player.changeBookmarks { $0.save(.init(link: link, title: String(title.prefix(256)))) }
                        dismiss()
                    }
                    .disabled(link == nil)
                }
            }
            .task(id: link) {
                preview = ""
                guard let link else { return }
                do { try await Task.sleep(for: .milliseconds(350)) } catch { return }
                let title = await PublicCatalog.previewTitle(link)
                if !Task.isCancelled { preview = title ?? "" }
            }
        }
        .presentationDetents([.medium, .large])
    }
}

private struct CatalogSettings: View {
    @Environment(CatalogSession.self) private var session
    @Environment(\.dismiss) private var dismiss
    @State private var key = ""

    var body: some View {
        NavigationStack {
            Form {
                Section {
                    SecureField("API key", text: $key)
                        .autocorrectionDisabled().textInputAutocapitalization(.never)
                    if session.enabled {
                        Button("Disconnect", role: .destructive) { session.key = ""; dismiss() }
                    }
                } header: { Text("YouTube Data API v3") }
                  footer: {
                      Text("Optional. Use your own API key to see public music videos, channels, playlists and charts here. The key is held in memory until you quit the app.")
                  }
            }
            .navigationTitle("YouTube settings")
            .navigationBarTitleDisplayMode(.inline)
            .toolbar {
                ToolbarItem(placement: .cancellationAction) { Button("Cancel") { dismiss() } }
                ToolbarItem(placement: .confirmationAction) {
                    Button("Connect") {
                        session.key = key.trimmingCharacters(in: .whitespacesAndNewlines)
                        dismiss()
                    }
                    .disabled(key.trimmingCharacters(in: .whitespacesAndNewlines).isEmpty)
                }
            }
        }
        .presentationDetents([.medium, .large])
    }
}
