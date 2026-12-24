import SwiftUI

struct ListenSpotlight: View {
    @Environment(Player.self) private var player
    @Environment(PlayerPanel.self) private var panel
    @Environment(\.accessibilityReduceMotion) private var reduceMotion
    @Environment(\.dynamicTypeSize) private var typeSize
    @State private var sleeve: Sleeve?
    let song: Track

    var body: some View {
        let art = sleeve ?? Sleeve(track: song)
        let active = song.id == player.current?.id
        let action: LocalizedStringKey = active ? (player.playing ? "Now Playing" : "Continue listening") : "Play"
        Button {
            if !active, let index = player.library.tracks.firstIndex(where: { $0.id == song.id }) {
                player.start(player.library.tracks, at: index)
            } else if !player.playing { player.play() }
            panel.present()
        } label: {
            VStack(alignment: .leading, spacing: 6) {
                Label(action,
                      systemImage: player.playing && active ? "waveform" : "play.fill")
                    .font(.subheadline.weight(.semibold))
                Spacer(minLength: 42)
                Text(song.title).font(.title2.bold()).lineLimit(2)
                if !song.artist.isEmpty {
                    Text(song.artist).font(.headline).foregroundStyle(.white.opacity(0.8)).lineLimit(2)
                }
            }
            .foregroundStyle(.white)
            .multilineTextAlignment(.leading)
            .frame(maxWidth: .infinity, minHeight: 148, alignment: .leading)
            .padding(20)
            .background {
                GeometryReader { proxy in
                    let side = min(proxy.size.width * 0.72, proxy.size.height * 1.24)
                    ZStack(alignment: .trailing) {
                        ArtworkWash(sleeve: art)
                        DissolvingSleeve(sleeve: art, side: side, progress: 1)
                            .mask(LinearGradient(colors: [.clear, .white, .white],
                                                 startPoint: .leading, endPoint: .trailing))
                            .offset(x: side * 0.08)
                    }
                    .frame(width: proxy.size.width, height: proxy.size.height)
                    .overlay {
                        LinearGradient(colors: [.black.opacity(0.67), .black.opacity(0.05)],
                                       startPoint: .leading, endPoint: .trailing)
                    }
                    .overlay {
                        LinearGradient(colors: [.clear, .black.opacity(typeSize.isAccessibilitySize ? 0.86 : 0.61)],
                                       startPoint: .center, endPoint: .bottom)
                    }
                    .id(art.track.id)
                    .transition(.opacity)
                }
            }
            .clipShape(.rect(cornerRadius: 26, style: .continuous))
            .contentShape(.rect(cornerRadius: 26))
        }
        .buttonStyle(.plain)
        .task(id: song.id) {
            let next = await Sleeve.load(song)
            guard !Task.isCancelled else { return }
            withAnimation(.smooth(duration: reduceMotion ? 0.15 : 0.52)) { sleeve = next }
        }
    }
}
