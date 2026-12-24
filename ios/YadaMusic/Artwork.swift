import SwiftUI

struct Sleeve {
    let track: Track
    var image: UIImage?
    var wash: UIImage?

    static func load(_ song: Track, small: Bool = false) async -> Sleeve {
        guard song.hasCover else { return Sleeve(track: song) }
        let image = await Covers.shared.image(song.coverURL(small: small))
        guard let image, !Task.isCancelled else { return Sleeve(track: song) }
        return Sleeve(track: song, image: image, wash: await Covers.shared.colors(from: image))
    }

    var palette: LinearGradient {
        let hue = Double(track.id.uuid.0) / 255
        return LinearGradient(colors: [
            Color(hue: hue, saturation: 0.56, brightness: 0.92),
            Color(hue: (hue + 0.18).truncatingRemainder(dividingBy: 1),
                  saturation: 0.85, brightness: 0.45)
        ], startPoint: .topLeading, endPoint: .bottomTrailing)
    }
}

extension Covers {
    // A tiny colour field interpolates to a soft wash without blurring the screen every frame.
    func colors(from image: UIImage) -> UIImage? {
        guard let source = image.cgImage,
              let buffer = CGContext(data: nil, width: 6, height: 6, bitsPerComponent: 8,
                                     bytesPerRow: 0, space: CGColorSpaceCreateDeviceRGB(),
                                     bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue) else { return nil }
        buffer.interpolationQuality = .high
        buffer.draw(source, in: CGRect(x: 0, y: 0, width: 6, height: 6))
        return buffer.makeImage().map { UIImage(cgImage: $0) }
    }
}

struct ArtworkWash: View {
    let sleeve: Sleeve
    var shift: CGFloat = 0
    var playing = true
    @Environment(\.accessibilityReduceMotion) private var reduceMotion
    @Environment(\.colorSchemeContrast) private var contrast

    var body: some View {
        ZStack {
            if let wash = sleeve.wash {
                Image(uiImage: wash).interpolation(.high).resizable()
                    .saturation(1.46).brightness(0.04)
            } else {
                sleeve.palette
            }
        }
        .scaleEffect(reduceMotion ? 1 : playing ? 1.28 : 1.12)
        .offset(x: reduceMotion ? 0 : shift * 0.11, y: reduceMotion || !playing ? 0 : -12)
        .animation(reduceMotion ? nil : .spring(duration: 1.2, bounce: -0.12), value: playing)
        .overlay {
            LinearGradient(stops: [
                .init(color: .black.opacity(0.39), location: 0),
                .init(color: .black.opacity(0.08), location: 0.3),
                .init(color: .black.opacity(0.59), location: 0.65),
                .init(color: .black.opacity(0.83), location: 1)
            ], startPoint: .top, endPoint: .bottom)
        }
        .overlay(.black.opacity(contrast == .increased ? 0.32 : 0))
        .clipped()
        .accessibilityHidden(true)
    }
}

struct DissolvingSleeve: View {
    let sleeve: Sleeve
    let side: CGFloat
    let progress: CGFloat

    var body: some View {
        ZStack {
            if let image = sleeve.image {
                Image(uiImage: image).resizable().scaledToFill()
            } else {
                sleeve.palette
                Image(systemName: "music.note")
                    .font(.system(size: side * 0.39, weight: .semibold, design: .rounded))
                    .foregroundStyle(.white.opacity(0.86))
            }
        }
        .frame(width: side, height: side)
        .clipShape(RoundedRectangle(cornerRadius: side * 0.067, style: .continuous))
        .mask {
            LinearGradient(stops: [
                .init(color: .white, location: 0.61),
                .init(color: .white.opacity(1 - 0.13 * progress), location: 0.76),
                .init(color: .white.opacity(1 - 0.68 * progress), location: 0.91),
                .init(color: .white.opacity(1 - progress), location: 1)
            ], startPoint: .top, endPoint: .bottom)
        }
        .accessibilityHidden(true)
    }
}
