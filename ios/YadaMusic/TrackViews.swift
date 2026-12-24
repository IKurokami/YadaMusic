import SwiftUI
import ImageIO

actor Covers {
    static let shared = Covers()
    private let cache = NSCache<NSString, UIImage>()

    init() { cache.totalCostLimit = 12 * 1024 * 1024 }

    func image(_ url: URL, tile: Bool = false) -> UIImage? {
        let key = (url.path + (tile ? "#tile" : "")) as NSString
        if let image = cache.object(forKey: key) { return image }
        guard !Task.isCancelled else { return nil }
        let decoded: UIImage?
        if tile {
            let options: [CFString: Any] = [
                kCGImageSourceCreateThumbnailFromImageAlways: true,
                kCGImageSourceThumbnailMaxPixelSize: 480,
                kCGImageSourceShouldCacheImmediately: true
            ]
            guard let source = CGImageSourceCreateWithURL(url as CFURL, nil),
                  let thumbnail = CGImageSourceCreateThumbnailAtIndex(source, 0, options as CFDictionary)
            else { return nil }
            decoded = UIImage(cgImage: thumbnail)
        } else {
            decoded = UIImage(contentsOfFile: url.path)?.preparingForDisplay()
        }
        guard let image = decoded else { return nil }
        cache.setObject(image, forKey: key, cost: Int(image.size.width * image.size.height) * 4)
        return image
    }
}

struct Cover: View {
    let track: Track
    let size: CGFloat
    @State private var artwork: UIImage?
    @Environment(\.accessibilityReduceMotion) private var reduceMotion

    var body: some View {
        let url = track.coverURL(small: size <= 60)
        let hue = Double(track.id.uuid.0) / 255
        RoundedRectangle(cornerRadius: min(22, size * 0.14), style: .continuous)
            .fill(LinearGradient(colors: [
                Color(hue: hue, saturation: 0.50, brightness: 0.98),
                Color(hue: (hue + 0.18).truncatingRemainder(dividingBy: 1), saturation: 0.86, brightness: 0.59)
            ], startPoint: .topLeading, endPoint: .bottomTrailing))
            .frame(width: size, height: size)
            .overlay {
                if let artwork {
                    Image(uiImage: artwork).resizable().scaledToFill()
                } else {
                    Image(systemName: "music.note").font(.system(size: size * 0.4, weight: .bold))
                        .foregroundStyle(.white.opacity(0.88))
                }
            }
            .clipShape(RoundedRectangle(cornerRadius: min(22, size * 0.14), style: .continuous))
            .accessibilityHidden(true)
            .task(id: url) {
                let image = track.hasCover ? await Covers.shared.image(url, tile: size > 60 && size <= 220) : nil
                guard !Task.isCancelled else { return }
                withAnimation(reduceMotion || size <= 60 && artwork == nil ? nil : .smooth(duration: 0.24)) {
                    artwork = image
                }
            }
    }
}

struct TrackLabel: View {
    let track: Track
    var active = false

    var body: some View {
        HStack(spacing: 12) {
            Cover(track: track, size: 48)
            VStack(alignment: .leading, spacing: 3) {
                Text(track.title).foregroundStyle(active ? Color.accentColor : .primary)
                if !track.artist.isEmpty {
                    Text(track.artist).font(.subheadline).foregroundStyle(.secondary)
                }
            }
            .lineLimit(2)
            Spacer(minLength: 4)
            if active {
                Image(systemName: "waveform").foregroundStyle(.tint).accessibilityLabel("Now Playing")
            }
            if track.favorite {
                Image(systemName: "heart.fill").font(.caption).foregroundStyle(.pink)
                    .accessibilityLabel("Favorite")
            }
        }
        .contentShape(Rectangle())
        .accessibilityElement(children: .combine)
    }
}

struct TrackRows: View {
    @Environment(Player.self) private var player
    let tracks: [Track]
    var playlistID: UUID?
    @State private var deleting: Track?
    @State private var adding: Track?

    var body: some View {
        ForEach(tracks) { song in
            HStack(spacing: 0) {
                Button {
                    if let index = tracks.firstIndex(where: { $0.id == song.id }) {
                        player.start(tracks, at: index)
                    }
                } label: {
                    TrackLabel(track: song, active: song.id == player.queue.current?.trackID)
                }
                .buttonStyle(.plain)
                Menu { actions(song) } label: {
                    Label("More", systemImage: "ellipsis").labelStyle(.iconOnly)
                        .frame(width: 44, height: 44).contentShape(Rectangle())
                }
                .buttonStyle(.borderless)
            }
            .contextMenu { actions(song) }
            .swipeActions(edge: .leading) {
                Button("Play next", systemImage: "text.insert") { player.enqueue(song, next: true) }
                    .tint(.indigo)
            }
            .swipeActions {
                Button {
                    player.favorite(song)
                } label: { FavoriteLabel(track: song) }
                .tint(.pink)
            }
        }
        .confirmationDialog("Remove this song from YadaMusic?", isPresented: Binding(
            get: { deleting != nil }, set: { if !$0 { deleting = nil } }
        ), titleVisibility: .visible, presenting: deleting) { song in
            Button("Remove from library", role: .destructive) { player.remove(song) }
        } message: { song in
            Text(song.title + "\n" + String(localized: "Your original file in Files is kept."))
        }
        .sheet(item: $adding) { song in
            AddToPlaylist(track: song)
        }
    }

    @ViewBuilder private func actions(_ song: Track) -> some View {
        Button { player.favorite(song) } label: { FavoriteLabel(track: song) }
        Button("Play next", systemImage: "text.insert") { player.enqueue(song, next: true) }
        Button("Add to queue", systemImage: "text.append") { player.enqueue(song, next: false) }
        Button("Add to playlist", systemImage: "plus") { adding = song }
        if let playlistID {
            Button("Remove from playlist", systemImage: "minus.circle") {
                guard let index = player.library.playlists.firstIndex(where: { $0.id == playlistID }) else { return }
                player.library.playlists[index].tracks.removeAll { $0 == song.id }
                player.saveLibrary()
            }
        }
        YouTubeSongActions(song: song)
        ShareLink(item: song.audioURL)
        Button("Remove from library", systemImage: "trash", role: .destructive) { deleting = song }
    }
}

struct FavoriteLabel: View {
    let track: Track
    var body: some View {
        if track.favorite { Label("Unfavorite", systemImage: "heart.slash") }
        else { Label("Favorite", systemImage: "heart") }
    }
}
