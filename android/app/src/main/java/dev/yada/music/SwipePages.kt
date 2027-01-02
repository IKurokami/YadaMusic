@file:OptIn(androidx.compose.material3.ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import androidx.compose.animation.core.animate
import androidx.compose.foundation.background
import androidx.compose.foundation.gestures.detectHorizontalDragGestures
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.rounded.MoreHoriz
import androidx.compose.material3.Icon
import androidx.compose.ui.Alignment
import androidx.compose.ui.input.pointer.pointerInput
import androidx.compose.ui.input.pointer.util.VelocityTracker
import androidx.compose.ui.platform.LocalDensity
import kotlinx.coroutines.Job
import androidx.compose.foundation.pager.HorizontalPager
import androidx.compose.foundation.pager.PagerState
import androidx.compose.material3.MaterialTheme
import androidx.compose.runtime.*
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.ui.graphics.TransformOrigin
import androidx.compose.ui.hapticfeedback.HapticFeedbackType
import androidx.compose.ui.platform.LocalHapticFeedback
import androidx.compose.ui.unit.dp
import kotlinx.coroutines.launch
import kotlin.math.abs

@Composable
internal fun <T> PageTabs(pager: PagerState, items: List<T>, label: (T) -> String, modifier: Modifier = Modifier) {
    val scope = rememberCoroutineScope()
    val spring = MaterialTheme.motionScheme.defaultSpatialSpec<Float>()
    val feedback = LocalHapticFeedback.current
    LaunchedEffect(pager) {
        var last = pager.settledPage
        snapshotFlow { pager.settledPage }.collect {
            if (it != last) feedback.performHapticFeedback(HapticFeedbackType.SegmentTick)
            last = it
        }
    }
    ConnectedPillBar(items, items[pager.currentPage], label, { item ->
        scope.launch { pager.animateScrollToPage(items.indexOf(item), animationSpec = spring) }
    }, modifier, position = { pager.currentPage + pager.currentPageOffsetFraction })
}

@Composable
internal fun <T> SwipePages(
    pager: PagerState,
    items: List<T>,
    modifier: Modifier = Modifier,
    content: @Composable (T) -> Unit
) {
    HorizontalPager(pager, modifier.fillMaxSize(), pageSpacing = 4.dp, flingBehavior = momentumPager(pager)) { page ->
        Box(Modifier.fillMaxSize().pageCurl { pager.getOffsetDistanceInPages(page) }.graphicsLayer {
            // The facing edges hinge toward one another, then meet flush at rest.
            val offset = pager.getOffsetDistanceInPages(page).coerceIn(-1f, 1f)
            val distance = abs(offset)
            val hinge = 4f * distance * (1f - distance)
            transformOrigin = TransformOrigin(if (offset > 0f) 0f else 1f, .5f)
            cameraDistance = 24f * density
            rotationY = (if (offset > 0f) -1f else 1f) * 7f * hinge
            translationX = 12.dp.toPx() * offset * hinge
            scaleY = 1f - .054f * hinge
            alpha = 1f - .20f * distance
        }) { CompositionLocalProvider(LocalPageSwipe provides true) { content(items[page]) } }
    }
}

internal val LocalPageSwipe = staticCompositionLocalOf { false }

// The pager owns the horizontal axis on tabbed screens. Elsewhere a deliberate
// pull opens the same menu as the overflow button, without changing playback.
@Composable
internal fun Modifier.rowPull(container: BoxScope, open: () -> Unit): Modifier {
    if (LocalPageSwipe.current) return this
    val latest by rememberUpdatedState(open)
    val feedback = LocalHapticFeedback.current
    val threshold = with(LocalDensity.current) { 72.dp.toPx() }
    val spring = MaterialTheme.motionScheme.defaultSpatialSpec<Float>()
    val scope = rememberCoroutineScope()
    var amount by remember { mutableFloatStateOf(0f) }
    var settling by remember { mutableStateOf<Job?>(null) }
    val visible by remember { derivedStateOf { amount > .01f } }
    if (visible) {
        val background = with(container) { Modifier.align(Alignment.CenterEnd) }
        Box(background.padding(end = 8.dp).size(42.dp).graphicsLayer {
            scaleX = amount.coerceIn(0f, 1.12f)
            scaleY = scaleX
            alpha = scaleX.coerceAtMost(1f)
        }.background(MaterialTheme.colorScheme.primaryContainer, CircleShape), Alignment.Center) {
            Icon(Icons.Rounded.MoreHoriz, null, tint = MaterialTheme.colorScheme.onPrimaryContainer)
        }
    }
    return pointerInput(threshold) {
        val tracker = VelocityTracker()
        fun finish(commit: Boolean) {
            val vx = tracker.calculateVelocity().x
            if (commit && (amount >= 1f || (amount >= .45f && -vx > threshold * 4f))) latest()
            val initialVelocity = (-vx / threshold).coerceIn(-12f, 12f)
            settling = scope.launch {
                animate(amount, 0f, initialVelocity = initialVelocity, animationSpec = spring) { value, _ ->
                    amount = value.coerceAtLeast(0f)
                }
            }
        }
        detectHorizontalDragGestures(
            onDragStart = {
                settling?.cancel()
                tracker.resetTracking()
            },
            onDragCancel = { finish(false) },
            onDragEnd = { finish(true) }
        ) { change, dx ->
            change.consume()
            tracker.addPosition(change.uptimeMillis, change.position)
            val before = amount
            amount = (before - dx / threshold).coerceIn(0f, 2f)
            if (before < 1f && amount >= 1f) feedback.performHapticFeedback(HapticFeedbackType.GestureThresholdActivate)
        }
    }.graphicsLayer {
        translationX = -threshold * (amount.coerceAtMost(1f) + (amount - 1f).coerceAtLeast(0f) * .22f)
    }
}
