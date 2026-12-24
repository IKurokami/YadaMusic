import SwiftUI

@MainActor @Observable
final class PlayerPanel {
    var source = CGRect.zero
    var preview: Sleeve?
    var height: CGFloat = 800
    private(set) var progress: CGFloat = 0
    private(set) var mounted = false
    private(set) var expanded = false
    private var pendingOpen = false
    private var dragging = false

    func present() {
        guard !mounted else { return }
        pendingOpen = true
        mounted = true
    }

    func appear(reduceMotion: Bool) {
        if pendingOpen { settle(open: true, reduceMotion: reduceMotion) }
    }

    func move(_ translation: CGFloat, opening: Bool) {
        let distance = opening ? -translation : translation
        guard opening != expanded, distance > 0 || dragging else { return }
        dragging = true
        pendingOpen = false
        mounted = true
        let fraction = PlayerMotion.fraction(distance, height: height)
        progress = opening ? fraction : 1 - fraction
    }

    func finish(_ value: DragGesture.Value, opening: Bool, reduceMotion: Bool) {
        guard dragging else { return }
        let sign: CGFloat = opening ? -1 : 1
        let commit = PlayerMotion.shouldCommit(sign * value.translation.height,
                                               projected: sign * value.predictedEndTranslation.height,
                                               height: height)
        settle(open: opening == commit, reduceMotion: reduceMotion)
    }

    func cancel(reduceMotion: Bool) {
        if dragging { settle(open: expanded, reduceMotion: reduceMotion) }
    }

    func settle(open: Bool, reduceMotion: Bool) {
        dragging = false
        pendingOpen = false
        expanded = open
        let motion: Animation = reduceMotion ? .linear(duration: 0.16)
            : .spring(duration: open ? 0.56 : 0.44, bounce: -0.06)
        withAnimation(motion, completionCriteria: .removed) {
            progress = open ? 1 : 0
        } completion: {
            if self.progress == 0 && !self.dragging && !self.pendingOpen { self.mounted = false }
        }
    }
}

// The same axis lock handles a small player in the tab bar and the large sleeve.
// A cancelled gesture (e.g. an incoming call) must not strand a half-open panel.
struct PlayerGesture: ViewModifier {
    @Environment(PlayerPanel.self) private var panel
    @Environment(Player.self) private var player
    @Environment(\.accessibilityReduceMotion) private var reduceMotion
    @GestureState private var touching = false
    @State private var horizontal: Bool?
    let opening: Bool
    let allowSwipe: Bool
    let width: CGFloat
    @Binding var shift: CGFloat

    func body(content: Content) -> some View {
        content.simultaneousGesture(
            DragGesture(minimumDistance: 9, coordinateSpace: .global)
                .updating($touching) { _, state, _ in state = true }
                .onChanged { value in
                    let t = value.translation
                    if horizontal == nil { horizontal = abs(t.width) > abs(t.height) }
                    if horizontal == true {
                        guard allowSwipe, !reduceMotion else { return }
                        let enabled = t.width < 0 ? player.queue.canAdvance : player.queue.canGoBack
                        shift = max(-width, min(width, t.width)) * (enabled ? 0.84 : 0.13)
                    } else {
                        panel.move(t.height, opening: opening)
                    }
                }
                .onEnded { value in
                    if horizontal == true && allowSwipe {
                        switch PlayerMotion.swipe(value.translation.width,
                                                  projected: value.predictedEndTranslation.width,
                                                  width: width, queue: player.queue) {
                        case .next: player.next()
                        case .back: player.previous(forceSkip: true)
                        case .none: break
                        }
                    } else if horizontal == false {
                        panel.finish(value, opening: opening, reduceMotion: reduceMotion)
                    }
                    reset()
                }
        )
        .onChange(of: touching) { _, down in
            if !down && horizontal != nil { panel.cancel(reduceMotion: reduceMotion); reset() }
        }
    }

    private func reset() {
        horizontal = nil
        withAnimation(reduceMotion ? nil : .spring(duration: 0.38, bounce: 0.08)) { shift = 0 }
    }
}
