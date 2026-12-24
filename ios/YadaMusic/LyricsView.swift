import SwiftUI
import UniformTypeIdentifiers

struct LyricsView: View {
    @Environment(Player.self) private var player
    @Environment(\.dismiss) private var dismiss
    @State private var lyrics: Lyrics?
    @State private var choosing = false
    @State private var target: Track?
    @State private var failure: String?
    @State private var loading = true

    var body: some View {
        NavigationStack {
            if let track = player.current {
                Group {
                    if loading {
                        ProgressView()
                    } else if let lyrics {
                        SyncedLines(lyrics: lyrics, adjustment: track.lyricsOffset).id(track.id)
                    } else {
                        ContentUnavailableView {
                            Label("No lyrics", systemImage: "quote.bubble")
                        } description: {
                            Text("Choose a timed LRC file for this song.")
                        } actions: {
                            Button("Import lyrics") { target = track; choosing = true }
                                .buttonStyle(.borderedProminent)
                        }
                    }
                }
                .navigationTitle(track.title)
                .navigationBarTitleDisplayMode(.inline)
                .safeAreaInset(edge: .bottom) {
                    HStack(spacing: 20) {
                        PlayPauseButton().font(.title2).buttonStyle(.plain)
                        if lyrics != nil {
                            Stepper(value: offset(for: track), in: -10000...10000, step: 50) {
                                Text(String(format: "%+d ms", track.lyricsOffset))
                                    .monospacedDigit()
                            }
                            .accessibilityLabel("Lyrics timing")
                        }
                    }
                    .frame(maxWidth: 420)
                    .padding()
                    .background(.bar)
                }
                .toolbar {
                    ToolbarItem(placement: .cancellationAction) { Button("Done") { dismiss() } }
                    ToolbarItem(placement: .primaryAction) {
                        Menu {
                            Button("Import lyrics", systemImage: "square.and.arrow.down") {
                                target = track
                                choosing = true
                            }
                            if track.lyricsOffset != 0 {
                                Button("Reset timing", systemImage: "arrow.counterclockwise") {
                                    offset(for: track).wrappedValue = 0
                                }
                            }
                        } label: { Label("More", systemImage: "ellipsis") }
                    }
                }
                .task(id: track.id) { await read(track) }
            }
        }
        .fileImporter(isPresented: $choosing, allowedContentTypes: [
            UTType(filenameExtension: "lrc") ?? .data, .plainText
        ]) { result in
            guard let target else { return }
            switch result {
            case .success(let file): Task { await read(target, file: file) }
            case .failure(let error): failure = error.localizedDescription
            }
        }
        .alert("Lyrics", isPresented: Binding(
            get: { failure != nil }, set: { if !$0 { failure = nil } }
        )) { Button("OK") {} } message: { Text(failure ?? "") }
    }

    private func read(_ song: Track, file: URL? = nil) async {
        if file == nil { loading = true; lyrics = nil }
        defer { if player.current?.id == song.id { loading = false } }
        do {
            let result = try await MediaFiles.shared.lyrics(for: song, importing: file)
            if !Task.isCancelled && player.current?.id == song.id { lyrics = result }
        } catch { failure = error.localizedDescription }
    }

    private func offset(for song: Track) -> Binding<Int> {
        Binding(get: { song.lyricsOffset }, set: { value in
            guard let index = player.library.tracks.firstIndex(where: { $0.id == song.id }) else { return }
            player.library.tracks[index].lyricsOffset = value
            player.saveLibrary()
        })
    }
}

private struct SyncedLines: View {
    @Environment(Player.self) private var player
    @Environment(\.accessibilityReduceMotion) private var reduceMotion
    let lyrics: Lyrics
    let adjustment: Int
    @State private var follow = true

    var body: some View {
        TimelineView(.animation(minimumInterval: 0.15, paused: !player.playing)) { _ in
            let active = lyrics.current(at: player.elapsed, adjustment: adjustment)
            ScrollViewReader { proxy in
                ScrollView {
                    LazyVStack(alignment: .leading, spacing: 12) {
                        ForEach(lyrics.lines) { line in
                            Button {
                                player.seek(line.time - Double(adjustment) / 1000)
                                follow = true
                            } label: {
                                Text(line.text.isEmpty ? "•••" : line.text)
                                    .font(.title2.bold())
                                    .multilineTextAlignment(.leading)
                                    .foregroundStyle(active == line.id ? Color.accentColor : .secondary)
                                    .frame(maxWidth: .infinity, minHeight: 44, alignment: .leading)
                                    .contentShape(Rectangle())
                            }
                            .buttonStyle(.plain)
                            .accessibilityAddTraits(active == line.id ? .isSelected : [])
                            .id(line.id)
                        }
                    }
                    .padding(24)
                }
                .onScrollPhaseChange { _, phase in
                    if phase == .interacting { follow = false }
                }
                .onChange(of: active, initial: true) { _, line in
                    guard follow, let line else { return }
                    withAnimation(reduceMotion ? nil : .smooth(duration: 0.32)) {
                        proxy.scrollTo(line, anchor: .center)
                    }
                }
                .overlay(alignment: .bottom) {
                    if !follow {
                        Button("Follow lyrics", systemImage: "scope") {
                            follow = true
                            proxy.scrollTo(active ?? 0, anchor: .center)
                        }
                        .buttonStyle(.borderedProminent)
                        .buttonBorderShape(.capsule)
                    }
                }
            }
        }
    }
}
