import SwiftUI

extension CollectionPage {
    func title(in library: Library) -> String {
        switch self {
        case .songs: return String(localized: "Songs")
        case .favorites: return String(localized: "Favorites")
        case .artist(let name), .album(let name): return name
        case .playlist(let id): return library.playlists.first { $0.id == id }?.name ?? String(localized: "Playlist")
        }
    }

    var icon: String {
        switch self {
        case .songs: return "music.note"
        case .favorites: return "heart.fill"
        case .album: return "square.stack"
        case .artist: return "music.mic"
        case .playlist: return "music.note.list"
        }
    }

    var playlistID: UUID? {
        if case .playlist(let id) = self { return id }
        return nil
    }
}

struct ListenView: View {
    @Environment(Player.self) private var player
    @ScaledMetric private var tile: CGFloat = 152
    @Environment(\.accessibilityReduceMotion) private var reduceMotion

    var body: some View {
        let library = player.library
        let recent = library.resolve(library.recentlyPlayed)
        Group {
            if library.tracks.isEmpty {
                ContentUnavailableView {
                    VStack(spacing: 22) {
                        Image("YadaMark").resizable().scaledToFit().frame(width: 112, height: 112)
                            .accessibilityHidden(true)
                        Text("Your music, offline").font(.title2.bold())
                    }
                } description: {
                    Text("Choose songs in Files to start your YadaMusic library.")
                } actions: {
                    ImportButton().buttonStyle(.borderedProminent).controlSize(.large)
                }
            } else {
                List {
                    if let feature = player.current ?? recent.first ?? library.tracks.first {
                        ListenSpotlight(song: feature)
                            .listRowSeparator(.hidden)
                    }
                    Section {
                        shelf(Array(library.tracks.prefix(12)))
                            .listRowInsets(EdgeInsets())
                            .listRowSeparator(.hidden)
                    } header: {
                        Text("Recently added").font(.title2.bold()).foregroundStyle(.primary).textCase(nil)
                    }
                    if !library.recentlyViewed.isEmpty {
                        Section("Jump back in") {
                            ScrollView(.horizontal) {
                                LazyHStack(spacing: 10) {
                                    ForEach(library.recentlyViewed, id: \.self) { page in
                                        NavigationLink(value: page) {
                                            Label(page.title(in: library), systemImage: page.icon)
                                                .lineLimit(1)
                                        }
                                        .buttonStyle(.bordered)
                                        .buttonBorderShape(.capsule)
                                        .controlSize(.large)
                                    }
                                }
                            }
                            .scrollIndicators(.hidden)
                            .contentMargins(.horizontal, 16, for: .scrollContent)
                            .listRowInsets(EdgeInsets())
                            .listRowSeparator(.hidden)
                        }
                    }
                    if !recent.isEmpty {
                        Section("Recently played") { TrackRows(tracks: recent) }
                    } else {
                        Section("Songs") { TrackRows(tracks: library.tracks) }
                    }
                }
                .listStyle(.plain)
            }
        }
        .navigationTitle("Listen")
        .toolbar {
            if !library.tracks.isEmpty {
                ToolbarItem(placement: .primaryAction) { ImportButton() }
            }
        }
    }

    private func shelf(_ tracks: [Track]) -> some View {
        ScrollView(.horizontal) {
            LazyHStack(alignment: .top, spacing: 15) {
                ForEach(tracks) { song in
                    Button {
                        if let index = tracks.firstIndex(of: song) { player.start(tracks, at: index) }
                    } label: {
                        VStack(alignment: .leading, spacing: 4) {
                            Cover(track: song, size: min(tile, 220)).padding(.bottom, 5)
                            Text(song.title).font(.headline)
                            if !song.artist.isEmpty {
                                Text(song.artist).font(.subheadline).foregroundStyle(.secondary)
                            }
                        }
                        .lineLimit(2)
                        .frame(width: min(tile, 220), alignment: .leading)
                    }
                    .buttonStyle(.plain)
                    .scrollTransition(.interactive, axis: .horizontal) { [reduceMotion] content, phase in
                        content.scaleEffect(phase.isIdentity || reduceMotion ? 1 : 0.94)
                            .opacity(phase.isIdentity ? 1 : 0.78)
                    }
                    .contextMenu {
                        Button("Play next", systemImage: "text.insert") { player.enqueue(song, next: true) }
                        Button { player.favorite(song) } label: { FavoriteLabel(track: song) }
                        YouTubeSongActions(song: song)
                    }
                }
            }
            .scrollTargetLayout()
        }
        .scrollTargetBehavior(.viewAligned)
        .scrollIndicators(.hidden)
        .contentMargins(.horizontal, 16, for: .scrollContent)
        .padding(.vertical, 10)
    }
}

struct LibraryView: View {
    @Environment(Player.self) private var player
    @State private var removing: Playlist?

    var body: some View {
        List {
            Section {
                PageLink(page: .songs)
                PageLink(page: .favorites)
                NavigationLink(value: GroupBrowser.Kind.albums) {
                    Label("Albums", systemImage: "square.stack")
                }
                NavigationLink(value: GroupBrowser.Kind.artists) {
                    Label("Artists", systemImage: "music.mic")
                }
            }
            Section("Playlists") {
                NewPlaylistButton()
                ForEach(player.library.playlists) { list in
                    PageLink(page: .playlist(list.id))
                        .swipeActions(allowsFullSwipe: false) {
                            Button("Delete", systemImage: "trash", role: .destructive) { removing = list }
                        }
                }
            }
        }
        .navigationTitle("Library")
        .toolbar { ToolbarItem(placement: .primaryAction) { ImportButton() } }
        .confirmationDialog("Delete playlist?", isPresented: Binding(
            get: { removing != nil }, set: { if !$0 { removing = nil } }
        ), titleVisibility: .visible, presenting: removing) { list in
            Button("Delete", role: .destructive) {
                player.library.deletePlaylist(list.id)
                player.saveLibrary()
            }
        } message: { list in Text(list.name) }
    }
}

private struct PageLink: View {
    @Environment(Player.self) private var player
    let page: CollectionPage

    var body: some View {
        NavigationLink(value: page) {
            Label(page.title(in: player.library), systemImage: page.icon)
        }
    }
}

struct GroupBrowser: View {
    enum Kind: Hashable { case albums, artists }
    @Environment(Player.self) private var player
    let kind: Kind
    private var albums: Bool { kind == .albums }

    var body: some View {
        let groups = Dictionary(grouping: player.library.tracks) { albums ? $0.album : $0.artist }
        let names = groups.keys.filter { !$0.isEmpty }.sorted { $0.localizedStandardCompare($1) == .orderedAscending }
        List(names, id: \.self) { name in
            NavigationLink(value: albums ? CollectionPage.album(name) : CollectionPage.artist(name)) {
                HStack(spacing: 12) {
                    if let song = groups[name]?.first { Cover(track: song, size: 54) }
                    Text(name)
                }
            }
        }
        .listStyle(.plain)
        .navigationTitle(albums ? String(localized: "Albums") : String(localized: "Artists"))
        .overlay {
            if names.isEmpty {
                ContentUnavailableView("No metadata", systemImage: "music.note",
                                       description: Text("Imported songs with album or artist tags appear here."))
            }
        }
    }
}

struct SearchView: View {
    @Environment(Player.self) private var player
    let query: String

    var body: some View {
        let term = query.trimmingCharacters(in: .whitespacesAndNewlines)
        let library = player.library
        let songs = term.isEmpty ? library.resolve(library.recentlyPlayed) : library.tracks.filter { $0.matches(term) }
        let bookmarks = player.bookmarks.saved.filter { $0.title.localizedStandardContains(term) }
        let lists = term.isEmpty ? [] : library.playlists.filter { $0.name.localizedStandardContains(term) }
        List {
            if term.isEmpty {
                Section("Jump back in") {
                    ForEach(library.recentlyViewed, id: \.self) { PageLink(page: $0) }
                    PageLink(page: .favorites)
                    PageLink(page: .songs)
                }
            }
            if !term.isEmpty {
                Section("YouTube Music") {
                    YouTubeSearchRow(term: term)
                    ForEach(bookmarks) { BookmarkRow(item: $0) }
                }
            }
            if !lists.isEmpty {
                Section("Playlists") { ForEach(lists) { PageLink(page: .playlist($0.id)) } }
            }
            if !songs.isEmpty {
                Section {
                    TrackRows(tracks: songs)
                } header: {
                    if term.isEmpty { Text("Recently played") } else { Text("Songs") }
                }
            }
        }
        .listStyle(.plain)
        .navigationTitle("Search")
    }
}

struct CollectionView: View {
    @Environment(Player.self) private var player
    let page: CollectionPage
    @State private var editing = false

    var body: some View {
        let songs = player.library.songs(on: page)
        List {
            if !songs.isEmpty {
                HStack {
                    Button("Play", systemImage: "play.fill") { player.start(songs) }
                        .buttonStyle(.borderedProminent)
                    Button("Shuffle", systemImage: "shuffle") { player.start(songs.shuffled()) }
                        .buttonStyle(.bordered)
                }
                .controlSize(.large)
                .listRowSeparator(.hidden)
                TrackRows(tracks: songs, playlistID: page.playlistID)
            }
        }
        .overlay {
            if songs.isEmpty {
                ContentUnavailableView {
                    Label("No songs", systemImage: page.icon)
                } actions: {
                    if page == .songs { ImportButton() }
                    else if page.playlistID != nil { Button("Edit songs") { editing = true } }
                    else if page == .favorites { Text("Swipe a song to mark it as a favorite.") }
                }
            }
        }
        .listStyle(.plain)
        .navigationTitle(page.title(in: player.library))
        .toolbar {
            if page.playlistID != nil {
                ToolbarItem(placement: .primaryAction) {
                    Button("Edit songs", systemImage: "plus") { editing = true }
                }
            } else if page == .songs {
                ToolbarItem(placement: .primaryAction) { ImportButton() }
            }
        }
        .sheet(isPresented: $editing) {
            if let id = page.playlistID { PlaylistPicker(playlistID: id) }
        }
        .onAppear {
            player.library.visit(page)
            player.saveLibrary()
        }
    }
}
