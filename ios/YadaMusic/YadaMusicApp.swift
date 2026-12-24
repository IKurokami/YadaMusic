import SwiftUI
import UniformTypeIdentifiers

@main
struct YadaMusicApp: App {
    @State private var player = Player()
    @Environment(\.scenePhase) private var phase

    var body: some Scene {
        WindowGroup {
            Group {
                if player.loaded {
                    MusicTabs()
                } else if let error = player.loadError {
                    ContentUnavailableView {
                        Label("Can’t open library", systemImage: "exclamationmark.triangle")
                    } description: { Text(error) } actions: {
                        Button("Retry") { Task { await player.load() } }
                    }
                } else {
                    ProgressView().task { await player.load() }
                }
            }
            .environment(player)
        }
        .onChange(of: phase) { _, new in
            if new == .background { player.checkpoint() }
        }
    }
}

private struct MusicTabs: View {
    @Environment(Player.self) private var player
    @Environment(\.accessibilityReduceMotion) private var reduceMotion
    @State private var query = ""
    @State private var home = NavigationPath()
    @State private var library = NavigationPath()
    @State private var search = NavigationPath()
    @State private var panel = PlayerPanel()
    @State private var discover = NavigationPath()
    @State private var catalog = CatalogSession()

    var body: some View {
        GeometryReader { window in
            tabsWithPlayback
                .tabViewStyle(.sidebarAdaptable)
                .accessibilityHidden(panel.mounted)
                .allowsHitTesting(!panel.expanded)
                .overlay {
                    if panel.mounted, let song = player.current {
                        NowPlaying(song: song, insets: window.safeAreaInsets)
                            .ignoresSafeArea()
                            .transition(.identity)
                            .task {
                                // Mount at the mini player's frame before committing a tap transition.
                                do { try await Task.sleep(for: .milliseconds(16)) } catch { return }
                                panel.appear(reduceMotion: reduceMotion)
                            }
                    }
                }
                .onChange(of: window.size.height, initial: true) { _, height in panel.height = height }
        }
        .environment(panel)
        .environment(catalog)
        .onChange(of: panel.mounted) { _, mounted in
            if mounted {
                UIApplication.shared.sendAction(#selector(UIResponder.resignFirstResponder),
                                                to: nil, from: nil, for: nil)
            }
        }
        .onChange(of: player.current == nil) { _, empty in
            if empty { panel.settle(open: false, reduceMotion: true) }
        }
        .alert("YadaMusic", isPresented: Binding(
            get: { player.message != nil }, set: { if !$0 { player.message = nil } }
        )) { Button("OK") {} } message: { Text(player.message ?? "") }
    }

    @ViewBuilder private var tabsWithPlayback: some View {
        if #available(iOS 26.1, *) {
            tabs.tabBarMinimizeBehavior(.onScrollDown)
                .tabViewBottomAccessory(isEnabled: player.current != nil) {
                    PlayerAccessory()
                }
        } else {
            tabs
        }
    }

    private var tabs: some View {
        TabView {
            Tab("Listen", systemImage: "play.circle") {
                stack($home) { ListenView() }
            }
            Tab("Explore", systemImage: "safari") {
                stack($discover) { ExploreView() }
            }
            Tab("Library", systemImage: "music.note.house") {
                stack($library) { LibraryView() }
            }
            Tab(role: .search) {
                stack($search) { SearchView(query: query) }
                    .searchable(text: $query, prompt: "Songs, artists, albums, playlists")
            }
        }
    }

    private func stack<Root: View>(_ path: Binding<NavigationPath>,
                                   @ViewBuilder root: () -> Root) -> some View {
        NavigationStack(path: path) {
            root()
                .navigationDestination(for: CatalogScreen.self) { page in
                    CatalogView(page: page)
                }
                .navigationDestination(for: CollectionPage.self) { page in
                    CollectionView(page: page)
                }
                .navigationDestination(for: GroupBrowser.Kind.self) { kind in
                    GroupBrowser(kind: kind)
                }
        }
        .safeAreaInset(edge: .bottom, spacing: 0) {
            if #available(iOS 26.1, *) {
                EmptyView()
            } else if player.current != nil {
                MiniPlayer(inline: false)
                    .padding(.horizontal)
                    .padding(.vertical, 5)
                    .background(.regularMaterial)
            }
        }
    }
}

@available(iOS 26.1, *)
private struct PlayerAccessory: View {
    @Environment(\.tabViewBottomAccessoryPlacement) private var placement

    var body: some View {
        MiniPlayer(inline: placement == .inline)
    }
}

private struct MiniPlayer: View {
    @Environment(Player.self) private var player
    @Environment(\.dynamicTypeSize) private var typeSize
    @Environment(PlayerPanel.self) private var panel
    @Environment(\.accessibilityReduceMotion) private var reduceMotion
    @State private var shift: CGFloat = 0
    let inline: Bool

    var body: some View {
        if let song = player.current {
            HStack(spacing: 4) {
                Button { panel.present() } label: {
                    HStack(spacing: 10) {
                        if !inline { Cover(track: song, size: 40) }
                        VStack(alignment: .leading, spacing: 1) {
                            Text(song.title).font(.subheadline.weight(.semibold))
                            if !inline && !song.artist.isEmpty && !typeSize.isAccessibilitySize {
                                Text(song.artist).font(.caption).foregroundStyle(.secondary)
                            }
                        }
                        .lineLimit(1)
                        Spacer(minLength: 0)
                    }
                    .offset(x: shift * 0.16)
                    .animation(reduceMotion ? nil : .smooth(duration: 0.3), value: song.id)
                    .frame(minHeight: 44)
                    .contentShape(Rectangle())
                }
                .accessibilityHint("Open Now Playing")
                .onGeometryChange(for: CGRect.self) { $0.frame(in: .global) } action: { frame in
                    if frame.width > 0 { panel.source = frame }
                }
                .modifier(PlayerGesture(opening: true, allowSwipe: true, width: 230, shift: $shift))
                PlayPauseButton()
                if !inline && !typeSize.isAccessibilitySize {
                    Button { player.next() } label: {
                        Image(systemName: "forward.end.fill")
                            .frame(width: 44, height: 44).contentShape(Rectangle())
                    }
                    .accessibilityLabel("Next")
                    .disabled(!player.queue.canAdvance)
                }
            }
            .font(.title3)
            .buttonStyle(.plain)
            .opacity(max(0, 1 - panel.progress * 4))
            .task(id: song.id) {
                let preview = await Sleeve.load(song, small: true)
                if !Task.isCancelled { panel.preview = preview }
            }
        }
    }
}

struct ImportButton: View {
    @Environment(Player.self) private var player
    @State private var choosing = false

    var body: some View {
        if let status = player.importProgress {
            ProgressView(value: Double(status.done), total: Double(max(1, status.total)))
                .progressViewStyle(.circular)
                .accessibilityLabel("Importing")
        } else {
            Button("Import music", systemImage: "square.and.arrow.down") { choosing = true }
                .fileImporter(isPresented: $choosing, allowedContentTypes: [.audio],
                              allowsMultipleSelection: true) { result in
                    switch result {
                    case .success(let files): Task { await player.importAudio(files) }
                    case .failure(let error): player.message = error.localizedDescription
                    }
                }
        }
    }
}
