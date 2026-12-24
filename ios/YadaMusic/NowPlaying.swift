import AVKit
import SwiftUI

struct NowPlaying: View {
    @Environment(Player.self) private var player
    @Environment(PlayerPanel.self) private var panel
    @Environment(\.dynamicTypeSize) private var typeSize
    @Environment(\.accessibilityReduceMotion) private var reduceMotion
    @State private var showingQueue = false
    @State private var showingLyrics = false
    @State private var adding: Track?
    @State private var loaded: Sleeve?
    @State private var shift: CGFloat = 0
    @State private var lastIndex: Int?
    @State private var direction: CGFloat = 1
    let song: Track
    let insets: EdgeInsets

    private var sleeve: Sleeve {
        if let loaded { return loaded }
        if let preview = panel.preview, preview.track.id == song.id { return preview }
        return Sleeve(track: song)
    }
    private var progress: CGFloat { reduceMotion ? 1 : panel.progress }

    var body: some View {
        GeometryReader { window in
            let size = window.size
            let width = size.width - insets.leading - insets.trailing
            let height = size.height - insets.top - insets.bottom
            let wide = width > height && width > 555 && !typeSize.isAccessibilitySize
            let header: CGFloat = wide ? 48 : 58
            let available = max(120, height - header)
            let side = wide ? min(460, width * 0.42, available - 10)
                            : min(460, max(90, width - 56), max(110, available - 290), available * 0.58)
            let center = CGPoint(x: insets.leading + width * (wide ? 0.25 : 0.5),
                                 y: insets.top + header + (wide ? available / 2 : (available - min(350, available - side)) / 2))
            let from = panel.source
            let global = window.frame(in: .global)
            let start = from.isEmpty ? CGPoint(x: 42, y: size.height - 96) :
                CGPoint(x: from.minX + 20 - global.minX, y: from.midY - global.minY)
            let p = progress
            ZStack(alignment: .top) {
                backdrop(size, start: start)
                HStack(spacing: 0) {
                    if wide { Spacer().frame(width: width / 2) }
                    ScrollView {
                        controls
                            .frame(maxWidth: 460)
                            .frame(maxWidth: .infinity,
                                   minHeight: wide ? available : max(0, size.height - insets.bottom - center.y - side / 2))
                    }
                    .scrollBounceBehavior(.basedOnSize)
                    .padding(.horizontal, wide ? 16 : min(34, width * 0.075))
                    .padding(.top, wide ? insets.top + header : center.y + side / 2)
                }
                .padding(.leading, insets.leading)
                .padding(.trailing, insets.trailing)
                .padding(.bottom, insets.bottom)
                .opacity(max(0, (panel.progress - 0.24) / 0.76))
                .offset(y: (1 - p) * 105)
                artwork(side: max(60, side))
                    .scaleEffect((40 / max(60, side)) * (1 - p) + p)
                    .position(x: start.x + (center.x - start.x) * p,
                              y: start.y + (center.y - start.y) * p)
                    .opacity(reduceMotion ? panel.progress : 1)
                topBar
                    .padding(.horizontal, 14)
                    .padding(.leading, insets.leading)
                    .padding(.trailing, insets.trailing)
                    .padding(.top, insets.top)
                    .opacity(panel.progress)
                    .offset(y: (1 - p) * 42)
            }
            .frame(width: size.width, height: size.height)
            .clipped()
        }
        .environment(\.colorScheme, .dark)
        .foregroundStyle(.white)
        .tint(.white)
        .accessibilityAction(.escape) { close() }
        .accessibilityAddTraits(.isModal)
        .task(id: song.id) {
            let index = player.queue.index
            let next = await Sleeve.load(song)
            guard !Task.isCancelled, song.id == player.current?.id else { return }
            direction = index < (lastIndex ?? index) ? -1 : 1
            lastIndex = index
            withAnimation(.smooth(duration: reduceMotion ? 0.16 : loaded == nil ? 0.23 : 0.54)) {
                loaded = next
            }
        }
        .sheet(isPresented: $showingQueue) { QueueView() }
        .sheet(isPresented: $showingLyrics) { LyricsView() }
        .sheet(item: $adding) { AddToPlaylist(track: $0) }
    }

    private func backdrop(_ size: CGSize, start: CGPoint) -> some View {
        let p = progress
        let originY = max(0, min(start.y, size.height))
        let height = 54 + max(0, size.height - 54) * p
        return ZStack {
            Color.black
            ArtworkWash(sleeve: sleeve, shift: shift, playing: player.playing)
                .id(sleeve.track.id)
                .transition(.opacity)
                .frame(width: size.width, height: size.height)
        }
        .frame(width: max(1, size.width - 32 * (1 - p)), height: height)
        .clipShape(RoundedRectangle(cornerRadius: (1 - p) * 34, style: .continuous))
        .position(x: size.width / 2, y: originY + (size.height / 2 - originY) * p)
        .opacity(min(1, panel.progress * 2.6))
        .allowsHitTesting(false)
    }

    private var topBar: some View {
        HStack {
            Button { close() } label: {
                Image(systemName: "chevron.down").frame(width: 44, height: 44)
            }
            .accessibilityLabel("Close")
            Spacer()
            VStack(spacing: 5) {
                Capsule().fill(.white.opacity(0.42)).frame(width: 38, height: 5)
                Text(song.album.isEmpty ? String(localized: "Now Playing") : song.album)
                    .font(.subheadline.weight(.semibold)).lineLimit(1)
            }
            .frame(maxWidth: .infinity, minHeight: 44)
            .contentShape(Rectangle())
            .modifier(PlayerGesture(opening: false, allowSwipe: false, width: 0, shift: $shift))
            Spacer()
            Menu {
                Button("Add to playlist", systemImage: "plus") { adding = song }
                YouTubeSongActions(song: song)
                Picker("Speed", selection: Binding(get: { player.speed }, set: player.setSpeed)) {
                    ForEach([Float(0.5), 0.75, 1, 1.25, 1.5, 2], id: \.self) { rate in
                        Text(rate.formatted() + "×").tag(rate)
                    }
                }
                .pickerStyle(.menu)
                ShareLink(item: song.audioURL)
            } label: {
                Image(systemName: "ellipsis").frame(width: 44, height: 44)
                    .background(.white.opacity(0.13), in: Circle())
            }
            .accessibilityLabel("More")
        }
        .font(.headline)
        .buttonStyle(.plain)
    }

    private func close() {
        panel.settle(open: false, reduceMotion: reduceMotion)
    }

    private func artwork(side: CGFloat) -> some View {
        let effect: AnyTransition = reduceMotion || loaded == nil ? .opacity :
            .asymmetric(insertion: .offset(x: side * 0.51 * direction).combined(with: .opacity),
                        removal: .scale(scale: 0.84).combined(with: .opacity))
        return ZStack {
            DissolvingSleeve(sleeve: sleeve, side: side, progress: progress)
                .id(sleeve.track.id)
                .transition(effect)
        }
        .scaleEffect(reduceMotion || player.playing ? 1 : 1 - 0.105 * progress)
        .animation(reduceMotion ? nil : .spring(duration: 0.48, bounce: 0.12), value: player.playing)
        .rotationEffect(.degrees(Double(shift / side) * 5))
        .offset(x: shift)
        .opacity(1 - 0.46 * abs(shift / side))
        .frame(width: side, height: side)
        .contentShape(Rectangle())
        .modifier(PlayerGesture(opening: false, allowSwipe: true, width: side, shift: $shift))
    }

    private var controls: some View {
        VStack(spacing: 14) {
            HStack {
                VStack(alignment: .leading, spacing: 3) {
                    Text(song.title).font(.title2.bold()).lineLimit(typeSize.isAccessibilitySize ? nil : 2)
                    if !song.artist.isEmpty {
                        Text(song.artist).font(.title3).foregroundStyle(.white.opacity(0.76))
                            .lineLimit(typeSize.isAccessibilitySize ? nil : 1)
                    }
                }
                .id(song.id)
                .transition(reduceMotion ? .opacity : .opacity.combined(with: .offset(y: 7)))
                .offset(x: shift * 0.09)
                Spacer()
                Button { player.favorite(song) } label: {
                    Image(systemName: song.favorite ? "heart.fill" : "heart")
                        .font(.title2).foregroundStyle(song.favorite ? Color.pink : .white)
                        .symbolEffect(.bounce, options: .nonRepeating, value: song.favorite && !reduceMotion)
                        .frame(width: 44, height: 44)
                }
                .accessibilityLabel(song.favorite ? String(localized: "Unfavorite") : String(localized: "Favorite"))
            }
            .animation(.smooth(duration: 0.32), value: song.id)
            Scrubber(track: song).id(player.queue.current?.id)
            HStack(spacing: 30) {
                Button { player.previous() } label: {
                    Image(systemName: "backward.fill").frame(width: 48, height: 52)
                }
                .accessibilityLabel("Previous")
                PlayPauseButton().font(.system(size: 44, weight: .semibold))
                    .frame(width: 62, height: 64)
                Button { player.next() } label: {
                    Image(systemName: "forward.fill").frame(width: 48, height: 52)
                }
                .accessibilityLabel("Next")
                .disabled(!player.queue.canAdvance)
                .opacity(player.queue.canAdvance ? 1 : 0.32)
            }
            .font(.system(size: 30, weight: .medium))
            .buttonStyle(.plain)
            HStack {
                Button { showingLyrics = true } label: {
                    Image(systemName: "quote.bubble").frame(width: 48, height: 48)
                }
                .accessibilityLabel("Lyrics")
                Spacer()
                RoutePicker().frame(width: 48, height: 48)
                Spacer()
                Button { showingQueue = true } label: {
                    Image(systemName: "list.bullet").frame(width: 48, height: 48)
                }
                .accessibilityLabel("Up next")
            }
            .font(.title2)
            .padding(.horizontal, 12)
        }
        .padding(.vertical, 6)
    }
}

struct PlayPauseButton: View {
    @Environment(Player.self) private var player

    var body: some View {
        Button { player.toggle() } label: {
            Image(systemName: player.playing ? "pause.fill" : "play.fill")
                .contentTransition(.symbolEffect(.replace))
                .frame(minWidth: 44, minHeight: 44)
                .contentShape(Rectangle())
        }
        .accessibilityLabel(player.playing ? String(localized: "Pause") : String(localized: "Play"))
    }
}

private struct RoutePicker: UIViewRepresentable {
    func makeUIView(context: Context) -> AVRoutePickerView {
        let picker = AVRoutePickerView()
        picker.tintColor = .white
        picker.prioritizesVideoDevices = false
        return picker
    }
    func updateUIView(_ view: AVRoutePickerView, context: Context) {}
}

private struct Scrubber: View {
    @Environment(Player.self) private var player
    let track: Track
    @State private var preview: Double?
    @State private var dragging = false

    var body: some View {
        TimelineView(.animation(minimumInterval: 0.25, paused: !player.playing || dragging)) { _ in
            let seconds = min(track.duration, preview ?? player.elapsed)
            VStack(spacing: 0) {
                Slider(value: Binding(
                    get: { preview ?? seconds },
                    set: { value in
                        if dragging { preview = value } else { player.seek(value) }
                    }
                ), in: 0...track.duration, onEditingChanged: { editing in
                    dragging = editing
                    if !editing, let value = preview { player.seek(value); preview = nil }
                })
                .accessibilityLabel("Position")
                .accessibilityValue(clock(seconds))
                HStack {
                    Text(clock(seconds))
                    Spacer()
                    Text("−" + clock(track.duration - seconds))
                }
                .font(.caption.monospacedDigit())
                .foregroundStyle(.secondary)
            }
        }
    }

    private func clock(_ seconds: Double) -> String {
        let time = max(0, Int(seconds))
        return String(format: "%d:%02d", time / 60, time % 60)
    }
}

private struct QueueView: View {
    @Environment(Player.self) private var player
    @Environment(\.dismiss) private var dismiss

    var body: some View {
        let upcoming = player.queue.upcoming
        let tracks = Dictionary(uniqueKeysWithValues: player.library.tracks.map { ($0.id, $0) })
        NavigationStack {
            List {
                if let current = player.current {
                    Section("Now Playing") {
                        HStack {
                            TrackLabel(track: current, active: true)
                            PlayPauseButton().buttonStyle(.plain)
                        }
                    }
                }
                Section {
                    Picker("Repeat", selection: Binding(
                        get: { player.queue.loop },
                        set: { player.queue.loop = $0; player.queueChanged() }
                    )) {
                        Text("Off").tag(PlaybackQueue.Loop.off)
                        Text("All").tag(PlaybackQueue.Loop.all)
                        Text("One").tag(PlaybackQueue.Loop.one)
                    }
                    Button("Shuffle upcoming", systemImage: "shuffle") {
                        update(upcoming.shuffled())
                    }
                    .disabled(upcoming.count < 2)
                }
                Section("Up next") {
                    if upcoming.isEmpty { Text("End of queue").foregroundStyle(.secondary) }
                    ForEach(upcoming) { item in
                        if let song = tracks[item.trackID] {
                            Button { player.jump(to: item) } label: { TrackLabel(track: song) }
                                .buttonStyle(.plain)
                        }
                    }
                    .onDelete { offsets in
                        var remaining = upcoming
                        remaining.remove(atOffsets: offsets)
                        update(remaining)
                    }
                    .onMove { source, destination in
                        var remaining = upcoming
                        remaining.move(fromOffsets: source, toOffset: destination)
                        update(remaining)
                    }
                }
            }
            .navigationTitle("Up next")
            .navigationBarTitleDisplayMode(.inline)
            .toolbar {
                ToolbarItem(placement: .cancellationAction) { Button("Close") { dismiss() } }
                ToolbarItem(placement: .primaryAction) { EditButton() }
            }
        }
        .presentationDetents([.medium, .large])
    }

    private func update(_ tail: [QueueItem]) {
        player.queue.setUpcoming(tail)
        player.queueChanged()
    }
}
