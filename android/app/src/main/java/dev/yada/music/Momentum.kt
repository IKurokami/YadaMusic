package dev.yada.music

import androidx.compose.animation.core.AnimationState
import androidx.compose.animation.core.DecayAnimationSpec
import androidx.compose.animation.core.LinearEasing
import androidx.compose.animation.core.tween
import androidx.compose.animation.core.animateTo
import androidx.compose.animation.core.exponentialDecay
import androidx.compose.animation.core.calculateTargetValue
import androidx.compose.animation.core.spring
import androidx.compose.foundation.gestures.FlingBehavior
import androidx.compose.foundation.gestures.ScrollScope
import androidx.compose.foundation.lazy.LazyListState
import androidx.compose.foundation.pager.PagerDefaults
import androidx.compose.foundation.pager.PagerSnapDistance
import androidx.compose.foundation.pager.PagerState
import androidx.compose.runtime.Composable
import androidx.compose.runtime.remember
import androidx.compose.ui.platform.LocalDensity
import kotlin.math.abs
import kotlin.math.roundToInt
import kotlin.math.sqrt

private const val FLICK_DP = 220f

// Work in distances from the release point, not catalogue coordinates.
// A tiny reposition settles to the nearest slot. Give a deliberate flick
// enough runway to reach the next slot even on a very wide phone.
internal fun coastDistance(offset: Float, pitch: Float, velocity: Float, prediction: Float): Float {
    if (pitch <= 0f || !pitch.isFinite() || !offset.isFinite() ||
        !velocity.isFinite() || !prediction.isFinite()) return 0f
    val coasting = abs(velocity) > FLICK_DP
    val travel = if (coasting) prediction else 0f
    var slot = ((offset + travel) / pitch).roundToInt()
    if (coasting && velocity > 0f) slot = maxOf(1, slot)
    if (coasting && velocity < 0f) slot = minOf(if (offset < .5f) -1 else 0, slot)
    return slot * pitch - offset
}

// Solve a single trajectory at release. The initial slope is finger velocity
// and the final slope is zero. Limiting the slope to three keeps the cubic
// monotone even when the nearest anchor is just a few pixels away.
internal class ShelfGlide(val distance: Float, pitch: Float, velocity: Float) {
    private val travelTime = abs(distance / velocity)
    private val slots = abs(distance / pitch)
    private val seconds = minOf(3f * travelTime, .54f + .18f * sqrt(slots), 1.28f)
    val durationMillis = (seconds * 1000f).roundToInt().coerceAtLeast(1)
    private val slope = (durationMillis / (1000f * travelTime)).coerceIn(0f, 3f)

    fun position(fraction: Float): Float {
        val remaining = 1f - fraction
        return distance * (1f - remaining * remaining * (1f + (2f - slope) * fraction))
    }

    fun speed(fraction: Float): Float =
        distance * (1f - fraction) * (slope + 3f * (2f - slope) * fraction) * 1000f / durationMillis
}

// Predict with the physical decay spec once. A dropped frame cannot change
// the chosen column or start another acceleration near the end of the fling.
private class ShelfFling(
    private val list: LazyListState,
    private val decay: DecayAnimationSpec<Float>,
    private val density: Float
) : FlingBehavior {
    override suspend fun ScrollScope.performFling(initialVelocity: Float): Float {
        val info = list.layoutInfo
        val first = info.visibleItemsInfo.firstOrNull() ?: return initialVelocity
        val pitch = (first.size + info.mainAxisItemSpacing).toFloat()
        if (pitch < 1f || !initialVelocity.isFinite()) return 0f

        val speedDp = initialVelocity / density
        val flick = abs(speedDp) > FLICK_DP
        val prediction = if (flick) decay.calculateTargetValue(0f, initialVelocity) else 0f
        val target = coastDistance(list.firstVisibleItemScrollOffset.toFloat(), pitch, speedDp, prediction)
        if (abs(target) < .5f) return 0f

        var consumed = 0f
        var carry = initialVelocity
        var atEnd = false
        fun step(position: Float): Boolean {
            val delta = position - consumed
            val moved = scrollBy(delta)
            consumed += moved
            atEnd = abs(delta - moved) > .5f
            return !atEnd
        }

        if (flick) {
            val glide = ShelfGlide(target, pitch, initialVelocity)
            AnimationState(0f).animateTo(1f, tween(glide.durationMillis, easing = LinearEasing)) {
                if (!step(glide.position(value))) {
                    carry = glide.speed(value)
                    cancelAnimation()
                }
            }
        } else {
            // A short drag may deliberately reverse direction on release.
            val snap = spring(dampingRatio = .96f, stiffness = 245f, visibilityThreshold = .45f)
            AnimationState(0f, initialVelocity).animateTo(target, snap) {
                if (!step(value)) {
                    carry = velocity
                    cancelAnimation()
                }
            }
        }
        return if (atEnd) carry else 0f
    }
}

@Composable
internal fun rememberShelfFling(list: LazyListState): FlingBehavior {
    val decay = remember { exponentialDecay<Float>(frictionMultiplier = 0.58f, absVelocityThreshold = 1f) }
    val density = LocalDensity.current.density
    return remember(list, decay, density) { ShelfFling(list, decay, density) }
}

@Composable
internal fun momentumPager(state: PagerState, pages: Int = 6) =
    PagerDefaults.flingBehavior(
        state = state,
        pagerSnapDistance = remember(pages) { PagerSnapDistance.atMost(pages) },
        decayAnimationSpec = remember { exponentialDecay(frictionMultiplier = 0.60f, absVelocityThreshold = 1f) },
        snapAnimationSpec = spring(dampingRatio = 0.90f, stiffness = 260f)
    )
