@file:OptIn(androidx.compose.animation.ExperimentalSharedTransitionApi::class)

package dev.yada.music

import androidx.compose.runtime.*
import androidx.compose.ui.Modifier
import androidx.compose.ui.geometry.Rect
import androidx.compose.ui.geometry.Size
import androidx.compose.ui.graphics.GraphicsLayerScope
import androidx.compose.ui.graphics.LayerOutsets
import androidx.compose.ui.layout.LayoutCoordinates
import androidx.compose.ui.layout.findRootCoordinates
import androidx.compose.ui.layout.onPlaced
import androidx.compose.ui.unit.dp
import kotlin.math.abs
import kotlin.math.cos
import kotlin.math.min
import kotlin.math.sin

// All distances in the solver are dp. A free body can move 15dp, widen by
// 8dp on either side and rotate. This extends the drawing cache, not layout.
internal val MotionOutsets = LayerOutsets(28.dp)

internal fun boundedTranslation(desired: Float, before: Float, after: Float, growth: Float): Float {
    val low = growth - before
    val high = after - growth
    return if (low <= high) desired.coerceIn(low, high) else (low + high) * .5f
}

// Bounding rectangle about the pivot. The contact shader is inside this
// transform. Include the corner brought closer to the camera by a tilted
// press, or it can be lost even when the unprojected box fits exactly.
internal fun motionFootprint(
    width: Float, height: Float, rotationZ: Float,
    rotationX: Float = 0f, rotationY: Float = 0f, camera: Float = Float.POSITIVE_INFINITY
): Size {
    if (rotationX == 0f && rotationY == 0f && rotationZ == 0f) return Size(width, height)
    val radians = .017453293f
    val c = abs(cos(rotationZ * radians))
    val s = abs(sin(rotationZ * radians))
    val w = width * c + height * s
    val h = height * c + width * s
    if (rotationX == 0f && rotationY == 0f) return Size(w, h)
    val x = abs(sin(rotationX * radians))
    val y = abs(sin(rotationY * radians))
    val spanX = maxOf(width, w)
    val spanY = maxOf(height, h)
    val depth = (spanX * y + spanY * x) * .5f
    val projection = 1f / (1f - depth / camera.coerceAtLeast(1f)).coerceAtLeast(.5f)
    val coupling = x * y * (spanX + spanY)
    return Size((w + coupling) * projection, (h + coupling) * projection)
}

internal class MotionBounds {
    var coordinates: LayoutCoordinates? = null

    // Use the pre-transform coordinates. Measuring this layer after the
    // transform feeds the spring's own movement back into the next frame.
    private fun rect(clipped: Boolean): Rect? {
        val item = coordinates ?: return null
        if (!item.isAttached || item.size.width == 0 || item.size.height == 0) return null
        return item.findRootCoordinates().localBoundingBoxOf(item, clipBounds = clipped)
    }

    fun visible(): Boolean {
        val whole = rect(false) ?: return false
        val visible = rect(true) ?: return false
        return visible.width + 1f >= whole.width && visible.height + 1f >= whole.height
    }

    fun fit(layer: GraphicsLayerScope, radial: Float = 0f) = with(layer) {
        outsets = MotionOutsets
        if (radial == 0f && translationX == 0f && translationY == 0f && scaleX == 1f && scaleY == 1f && rotationZ == 0f &&
            rotationX == 0f && rotationY == 0f) return
        val item = coordinates ?: return
        val box = rect(false) ?: return
        val viewport = item.findRootCoordinates().size
        val projected = motionFootprint(
            (box.width + 2f * radial) * scaleX, (box.height + 2f * radial) * scaleY,
            rotationZ, rotationX, rotationY, cameraDistance
        )
        // An item already leaving its scroll viewport must keep scrolling.
        // For the other axes, translate the complete silhouette away from the
        // physical edge. Scale uniformly only if it is wider/taller than the
        // entire window. Adjusting X and Y separately crops rotated corners.
        val insideX = box.left >= -.5f && box.right <= viewport.width + .5f
        val insideY = box.top >= -.5f && box.bottom <= viewport.height + .5f
        var fit = 1f
        if (insideX) fit = min(fit, viewport.width / projected.width.coerceAtLeast(1f))
        if (insideY) fit = min(fit, viewport.height / projected.height.coerceAtLeast(1f))
        scaleX *= fit
        scaleY *= fit
        if (insideX) translationX = boundedTranslation(
            translationX, box.left, viewport.width - box.right, (projected.width * fit - box.width) * .5f
        )
        if (insideY) translationY = boundedTranslation(
            translationY, box.top, viewport.height - box.bottom, (projected.height * fit - box.height) * .5f
        )
    }
}

// A moving button can cross a Surface, the header or a LazyRow clip. Let the
// root draw it once, then hand it back at rest. Never lift a cropped carousel
// item, a scrolling list, or a child of an ongoing shared transition.
@Composable
internal fun Modifier.releaseRoom(bounds: MotionBounds, moving: () -> Boolean): Modifier {
    val placed = onPlaced { bounds.coordinates = it }
    if (LocalMotionBudget.current.light) return placed
    val active by remember(moving) { derivedStateOf(moving) }
    if (!active) return placed
    val scope = LocalSharedScope.current ?: return placed
    val scene = LocalFlipScene.current
    val expansion = LocalExpansion.current
    val visibility = LocalVisibilityScope.current
    return with(scope) {
        placed.renderInSharedTransitionScopeOverlay(zIndexInOverlay = 2f) {
            !isTransitionActive && scene?.travelling != true &&
                !expansion.dragging && (expansion.fraction <= 0f || expansion.fraction >= 1f) &&
                (visibility == null || !visibility.transition.isRunning) && bounds.visible()
        }
    }
}
