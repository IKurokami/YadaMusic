import Foundation

enum PlayerMotion {
    enum Swipe { case back, next, none }

    static func fraction(_ travel: CGFloat, height: CGFloat) -> CGFloat {
        min(1, max(0, travel / max(220, height * 0.72)))
    }

    // Predicted displacement lets a short, deliberate flick finish the gesture.
    static func shouldCommit(_ travel: CGFloat, projected: CGFloat, height: CGFloat) -> Bool {
        guard travel > 8 else { return false }
        let weighted = travel * 0.55 + projected * 0.45
        return weighted > min(180, max(86, height * 0.21))
    }

    static func swipe(_ x: CGFloat, projected: CGFloat, width: CGFloat,
                      queue: PlaybackQueue) -> Swipe {
        let distance = x * 0.62 + projected * 0.38
        guard abs(x) > 12, abs(distance) > min(105, width * 0.25),
              distance * x > 0 else { return .none }
        if x < 0 && queue.canAdvance { return .next }
        if x > 0 && queue.canGoBack { return .back }
        return .none
    }
}
