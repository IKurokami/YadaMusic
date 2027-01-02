package dev.yada.music

import android.os.Build
import androidx.annotation.RequiresApi
import androidx.compose.animation.core.animate
import androidx.compose.animation.core.spring
import androidx.compose.ui.Modifier
import androidx.compose.ui.MotionDurationScale
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.graphics.ClipOp
import androidx.compose.ui.graphics.drawscope.ContentDrawScope
import androidx.compose.ui.graphics.drawscope.clipRect
import androidx.compose.ui.graphics.drawscope.scale
import androidx.compose.ui.graphics.drawscope.translate
import androidx.compose.ui.graphics.layer.GraphicsLayer
import androidx.compose.ui.graphics.layer.drawLayer
import androidx.compose.ui.graphics.nativeCanvas
import androidx.compose.ui.input.pointer.*
import androidx.compose.ui.node.*
import androidx.compose.ui.platform.InspectorInfo
import androidx.compose.ui.platform.LocalViewConfiguration
import androidx.compose.ui.unit.IntSize
import androidx.compose.ui.unit.LayoutDirection
import androidx.compose.ui.unit.dp
import kotlinx.coroutines.Job
import kotlinx.coroutines.delay
import kotlinx.coroutines.launch
import kotlin.math.abs
import kotlin.math.ceil

internal fun Modifier.touchSurface(softness: Float, trailing: Boolean = false) =
    then(TouchElement(softness, trailing))

private data class TouchElement(val softness: Float, val trailing: Boolean) :
    ModifierNodeElement<TouchSurface>() {
    override fun create() = TouchSurface(softness, trailing)
    override fun update(node: TouchSurface) {
        node.softness = softness
        node.trailing = trailing
    }
    override fun InspectorInfo.inspectableProperties() { name = "touchSurface" }
}

// A passive, per-hit observer. Rows in a fling don't start animations, create
// render targets, or write Compose state. The parent's scroll always wins.
private class TouchSurface(var softness: Float, var trailing: Boolean) : Modifier.Node(),
    PointerInputModifierNode, DrawModifierNode, CompositionLocalConsumerModifierNode {
    private var pointer: PointerId? = null
    private var finger = Offset.Zero
    private var shear = Offset.Zero
    private var pressure = 0f
    private var job: Job? = null
    private var slop = 0f
    private var range = 1f
    private var lens: TouchLens? = null

    override fun onPointerEvent(pointerEvent: PointerEvent, pass: PointerEventPass, bounds: IntSize) {
        if (pass == PointerEventPass.Initial && pointer == null) {
            val down = pointerEvent.changes.firstOrNull { !it.previousPressed && it.pressed } ?: return
            if (coroutineScope.coroutineContext[MotionDurationScale]?.scaleFactor == 0f) return
            val density = requireDensity().density
            if (trailing) {
                val end = if (requireLayoutDirection() == LayoutDirection.Rtl) down.position.x else bounds.width - down.position.x
                if (end <= 52f * density) return
            }
            pointer = down.id
            slop = currentValueOf(LocalViewConfiguration).touchSlop
            range = 18f * density
            finger = down.position
            shear = Offset.Zero
            animatePress(true)
            return
        }
        val active = pointer ?: return
        if (pass != PointerEventPass.Final) return
        val change = pointerEvent.changes.firstOrNull { it.id == active } ?: return reset()
        if (!change.previousPressed) return
        if (change.departed(bounds.width, bounds.height, slop) || change.pressed && change.isConsumed) {
            reset()
            return
        }
        if (finger != change.position) {
            shear = contactShear(shear, change.position - finger, range)
            finger = change.position
            if (pressure > .001f) invalidateDraw()
        }
        if (!change.pressed) {
            pointer = null
            animatePress(false)
        }
    }

    private fun animatePress(held: Boolean) {
        job?.cancel()
        job = coroutineScope.launch {
            // A scroll generally claims the pointer within the first slop.
            // A quick, completed tap still delivers an impulse on release.
            if (held && softness <= .12f && pressure == 0f) delay(58)
            val impulse = if (held) 0f else 30f * (1f - pressure)
            animate(pressure, if (held) 1f else 0f, impulse,
                spring(dampingRatio = if (held) .89f else .79f, stiffness = if (held) 1150f else 580f,
                    visibilityThreshold = .004f)) { next, _ ->
                pressure = next
                invalidateDraw()
            }
            if (!held) clearLens()
        }
    }

    override fun ContentDrawScope.draw() {
        if (abs(pressure) < .005f || size.minDimension < 1f) {
            drawContent()
        } else if (Build.VERSION.SDK_INT >= 33 && drawContext.canvas.nativeCanvas.isHardwareAccelerated) {
            val target = lens ?: TouchLens(requireGraphicsContext()).also { lens = it }
            target.render(this, finger, shear, softness, pressure)
        } else {
            val amount = 1f + .018f * pressure
            scale(amount, amount, finger) { this@draw.drawContent() }
        }
    }

    private fun clearLens() {
        if (Build.VERSION.SDK_INT >= 33) lens?.dispose()
        lens = null
    }

    private fun reset() {
        job?.cancel()
        job = null
        pointer = null
        if (pressure != 0f) {
            pressure = 0f
            if (isAttached) invalidateDraw()
        }
        clearLens()
    }

    override fun onCancelPointerInput() = reset()
    override fun onDetach() = reset()
    override fun onReset() = reset()
}

@RequiresApi(33)
private class TouchLens(private val context: androidx.compose.ui.graphics.GraphicsContext) {
    private val effect = ContactLight(context)
    private var source: GraphicsLayer? = null

    // The outer ring has zero displacement at 2.3 radii. Keep its edges
    // pixel-aligned so moving the patch never leaves a seam across the text.
    fun render(scope: ContentDrawScope, point: Offset, shear: Offset, softness: Float, pressure: Float) = with(scope) {
        val radius = (size.minDimension * .76f).coerceIn(22.dp.toPx(), 42.dp.toPx())
        val width = size.width.toInt()
        val height = size.height.toInt()
        val span = 2 * ceil(radius * 2.3f + 2f).toInt()
        val w = minOf(span, width)
        val h = minOf(span, height)
        val x = (point.x.toInt() - w / 2).coerceIn(0, width - w).toFloat()
        val y = (point.y.toInt() - h / 2).coerceIn(0, height - h).toFloat()
        val pad = 10.dp.roundToPx().toFloat()
        val padded = IntSize(w + 2 * pad.toInt(), h + 2 * pad.toInt())
        val cropped = w < width || h < height
        if (cropped) {
            val original = source ?: context.createGraphicsLayer().also { source = it }
            original.record { scope.drawContent() }
            clipRect(x, y, x + w, y + h, ClipOp.Difference) { drawLayer(original) }
            effect.layer.record(size = padded) {
                translate(pad - x, pad - y) { drawLayer(original) }
            }
        } else {
            effect.layer.record(size = padded) { translate(pad, pad) { scope.drawContent() } }
        }
        // A neutral press displaces the content only. No light or colour
        // overlay is applied to the background under a stationary finger.
        effect.update(w.toFloat(), h.toFloat(), point - Offset(x, y), radius,
            0f, shear, pressRadius(softness) * density * pressure, pad)
        val left = if (x == 0f) -pad else x
        val top = if (y == 0f) -pad else y
        val right = if (x + w >= width) width + pad else x + w
        val bottom = if (y + h >= height) height + pad else y + h
        clipRect(left, top, right, bottom) {
            translate(x - pad, y - pad) { drawLayer(effect.layer) }
        }
    }

    fun dispose() {
        effect.dispose()
        source?.let(context::releaseGraphicsLayer)
    }
}
