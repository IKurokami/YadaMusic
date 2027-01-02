package dev.yada.music

import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.geometry.Rect
import androidx.compose.ui.geometry.lerp

// Layout geometry lives in the page's resting coordinates. A page being
// translated by predictive back must not translate the shared items twice.
internal data class FlightAnchor(val full: Rect, val visible: Rect)

internal fun flightAnchor(full: Rect, clipped: Rect, window: Rect): FlightAnchor? {
    if (!full.isFinite || full.isEmpty || !clipped.isFinite || !window.isFinite) return null
    val visible = full.intersect(clipped).intersect(window)
    if (visible.width < 1f || visible.height < 1f) return null
    return FlightAnchor(full, visible)
}

internal data class FlightFrame(val visible: Rect, val shift: Offset)

// Interpolate the aperture independently from the texture mapping. A sleeve
// half hidden by a carousel starts with exactly those pixels still showing.
// The intersection of two rectangular viewports is convex. With both ends
// inside it only the extra detour around an adjacent cover needs constraining.
internal fun flightFrame(
    from: FlightAnchor, to: FlightAnchor, phase: Float, window: Rect, detour: Offset
): FlightFrame? {
    if (!phase.isFinite() || window.isEmpty || !window.isFinite) return null
    val t = phase.coerceIn(0f, 1f)
    val visible = lerp(from.visible, to.visible, t)
    if (visible.isEmpty || !visible.isFinite || !detour.x.isFinite() || !detour.y.isFinite()) return null
    val dx = if (visible.width >= window.width) 0f else
        detour.x.coerceIn(window.left - visible.left, maxOf(window.left - visible.left, window.right - visible.right))
    val dy = if (visible.height >= window.height) 0f else
        detour.y.coerceIn(window.top - visible.top, maxOf(window.top - visible.top, window.bottom - visible.bottom))
    val shift = Offset(dx, dy)
    val frame = visible.translate(shift).intersect(window)
    if (frame.width < 1f || frame.height < 1f) return null
    return FlightFrame(frame, shift)
}

