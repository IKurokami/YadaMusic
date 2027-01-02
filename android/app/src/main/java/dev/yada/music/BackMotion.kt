package dev.yada.music

import androidx.activity.BackEventCompat
import androidx.activity.compose.PredictiveBackHandler
import androidx.compose.animation.*
import androidx.compose.animation.core.*
import androidx.compose.runtime.*
import androidx.compose.ui.MotionDurationScale
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.drawWithContent
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.unit.dp
import androidx.compose.foundation.gestures.awaitEachGesture
import androidx.compose.foundation.gestures.awaitFirstDown
import androidx.compose.foundation.layout.WindowInsets
import androidx.compose.foundation.layout.systemGestures
import androidx.compose.ui.input.pointer.PointerEventPass
import androidx.compose.ui.input.pointer.pointerInput
import androidx.compose.ui.platform.LocalLayoutDirection
import androidx.compose.ui.layout.onSizeChanged
import kotlinx.coroutines.Job
import kotlinx.coroutines.flow.conflate
import kotlinx.coroutines.launch
import kotlin.math.abs

// Before the system claims an edge gesture we only deform the surface. This
// observer never consumes touch, excludes a gesture region, or pops a screen.
@Stable
internal class EdgeContact {
    var width = 0
    var origin = 0f
    var side by mutableIntStateOf(0)
    var anchorY by mutableFloatStateOf(.66f)
    var offset by mutableFloatStateOf(0f)
    var native = false
    var phase: (Any) -> Float = { 0f }
    private var lastX = Float.NaN
    var rebound: Job? = null

    fun follow(event: BackEventCompat): Float {
        val sign = if (event.swipeEdge == BackEventCompat.EDGE_RIGHT) -1 else 1
        if (!native) {
            lastX = Float.NaN
            native = true
            rebound?.cancel()
            if (side != sign) origin = if (sign < 0) width.toFloat() else 0f
            side = sign
        }
        val x = event.touchX
        val travel = (x - origin) * sign
        val fraction = when {
            !x.isFinite() || width <= 0 -> backDistance(Float.NaN, width, event.progress)
            // Some dispatchers report no X. A genuine reversal to the exact
            // first pixel must instead return all the way to zero.
            x == 0f && !lastX.isFinite() && sign > 0 -> maxOf(abs(offset), .74f * event.progress)
            else -> backDistance(travel, width, 0f)
        }
        if (x.isFinite() && x != 0f) lastX = x
        offset = sign * fraction
        return fraction
    }

    fun clear() {
        rebound?.cancel()
        offset = 0f
        lastX = Float.NaN
        side = 0
        native = false
    }
}

internal fun backDistance(travel: Float, width: Int, progress: Float): Float {
    // Buttons and older dispatchers don't always have a physical touch point.
    if (!travel.isFinite() || width <= 0 || travel <= 0f) return .74f * progress.coerceIn(0f, 1f)
    val x = (travel / width).coerceIn(0f, 1f)
    // Follow the finger 1:1, then add resistance before the last third.
    return if (x <= .6f) x else .6f + (x - .6f) / (1f + (x - .6f) * 3f)
}

@Composable
internal fun Modifier.edgeContact(edge: EdgeContact, enabled: Boolean): Modifier {
    val insets = WindowInsets.systemGestures
    val direction = LocalLayoutDirection.current
    val scope = rememberCoroutineScope()
    val scale = scope.coroutineContext[MotionDurationScale]
    return onSizeChanged { edge.width = it.width }.pointerInput(edge, enabled, direction) {
        if (!enabled) return@pointerInput
        awaitEachGesture {
            val down = awaitFirstDown(requireUnconsumed = false, pass = PointerEventPass.Initial)
            if (edge.native || scale?.scaleFactor == 0f || size.width <= 0) return@awaitEachGesture
            val side = when {
                down.position.x < insets.getLeft(this@pointerInput, direction) -> 1
                down.position.x > size.width - insets.getRight(this@pointerInput, direction) -> -1
                else -> return@awaitEachGesture
            }
            edge.rebound?.cancel()
            edge.side = side
            edge.origin = down.position.x
            edge.anchorY = (down.position.y / size.height.coerceAtLeast(1)).coerceIn(.18f, .82f)
            val contact = 2.dp.toPx()
            edge.offset = 0f
            try {
                while (!edge.native) {
                    val event = awaitPointerEvent(PointerEventPass.Initial)
                    val point = event.changes.singleOrNull() ?: break
                    if (!point.pressed || point.id != down.id) break
                    val delta = point.position - down.position
                    val dx = side * delta.x
                    if (abs(delta.y) > maxOf(contact, dx) || dx < -contact) break
                    edge.offset = side * backDistance(dx.coerceAtLeast(0f), size.width, 0f)
                }
            } finally {
                if (!edge.native) {
                    edge.rebound = scope.launch {
                        animate(edge.offset, 0f, animationSpec = spring(.9f, 750f)) { x, _ -> edge.offset = x }
                        edge.side = 0
                    }
                }
            }
        }
    }
}

// This first response is a layer property. It doesn't wait for the previous
// screen, its lazy list, or a shared element to be composed and measured.
@Composable
internal fun Modifier.edgeLift(edge: EdgeContact): Modifier =
    sheetShader(true, if (edge.side < 0) -1 else 1, { edge.anchorY }, { abs(edge.offset) })

// Only a completed system gesture changes the stack. Seeking the same transition
// also keeps shared artwork and scroll state alive while the user reverses it.
@Composable
internal fun <T : Any> rememberBackMotion(
    current: T,
    previous: T?,
    enabled: Boolean,
    label: String,
    edge: EdgeContact? = null,
    onEdge: (Int) -> Unit = {},
    onCommit: (T) -> Unit
): Transition<T> {
    val state = remember { SeekableTransitionState(current) }
    val transition = rememberTransition(state, label)
    val latest by rememberUpdatedState(current)
    val canReturn by rememberUpdatedState(enabled && previous != null)
    var preview by remember { mutableStateOf(false) }
    val scale = rememberCoroutineScope().coroutineContext[MotionDurationScale]

    SideEffect {
        edge?.phase = { to ->
            when {
                state.currentState == to -> 1f
                edge.native -> abs(edge.offset)
                state.targetState == to -> state.fraction
                else -> 0f
            }
        }
    }

    PredictiveBackHandler(enabled = canReturn) { events ->
        val origin = current
        val target = previous
        try {
            events.conflate().collect { event ->
                if (canReturn && origin == latest && target != null && scale?.scaleFactor != 0f) {
                    if (!preview) onEdge(if (event.swipeEdge == BackEventCompat.EDGE_RIGHT) -1 else 1)
                    preview = true
                    val fraction = edge?.follow(event) ?: event.progress.coerceIn(0f, 1f)
                    state.seekTo(fraction, target)
                }
            }
            if (canReturn && origin == latest && target != null) onCommit(target)
        } finally {
            edge?.clear()
            preview = false
        }
    }

    LaunchedEffect(current, preview) {
        if (preview) return@LaunchedEffect
        if (state.currentState != current) {
            if (edge == null) state.animateTo(current) else {
                // Establish the destination layout before starting the clock.
                // A cold lazy list can otherwise use up the whole first part
                // of the duration while measuring. A gesture is already sought.
                if (state.targetState != current && state.currentState == state.targetState &&
                    scale?.scaleFactor != 0f) {
                    state.seekTo(0f, current)
                }
                val remaining = if (state.targetState == current) 1f - state.fraction else 1f
                val duration = (405f * remaining).toInt().coerceIn(90, 405)
                val curve = if (remaining < 1f) LinearOutSlowInEasing else CubicBezierEasing(.18f, .78f, .16f, 1f)
                state.animateTo(current, tween(duration, easing = curve))
            }
        } else if (state.targetState != current) {
            // The gesture was cancelled. Run the exact same frames backwards.
            val start = state.fraction
            val duration = 210_000_000f * start * (scale?.scaleFactor ?: 1f)
            if (duration > 0f) {
                val first = withFrameNanos { it }
                do {
                    val t = ((withFrameNanos { it } - first) / duration).coerceAtMost(1f)
                    state.seekTo(start * (1f - LinearOutSlowInEasing.transform(t)))
                } while (t < 1f)
            }
            state.snapTo(current)
        }
    }
    return transition
}

// Signed horizontal displacement in page widths. Near the rest position the
// plate follows the hand. The last portion clears the far corner on release.
internal fun plateOffset(lift: Float, direction: Int): Float =
    direction * (lift + .21f * ((lift - .72f) / .28f).coerceAtLeast(0f).let { it * it })

@Composable
internal fun Modifier.stackLayer(
    visibility: AnimatedVisibilityScope, surface: Color, upper: Boolean, direction: Int,
    edge: EdgeContact, returning: Boolean, target: Any
): Modifier {
    // Both plates and every shared element sample one reversible clock.
    // Keep the outgoing page alive while SeekableTransitionState is seeking.
    val visibilityHeight by visibility.transition.animateFloat(
        transitionSpec = { tween(405, easing = LinearEasing) }, label = "Page lift"
    ) { if (it == EnterExitState.Visible) 0f else 1f }
    return sheetShader(upper, direction, { if (returning) edge.anchorY else .74f }) {
        val phase = edge.phase(target)
        if (!phase.isFinite()) visibilityHeight else if (upper == returning) phase else 1f - phase
    }.drawWithContent {
        drawRect(surface)
        drawContent()
    }
}
