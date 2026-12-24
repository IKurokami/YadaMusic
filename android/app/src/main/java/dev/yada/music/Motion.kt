@file:OptIn(ExperimentalMaterial3Api::class, ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import androidx.compose.foundation.*
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.*
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.unit.dp
import androidx.compose.animation.*
import androidx.compose.animation.core.*
import androidx.compose.foundation.gestures.Orientation
import androidx.compose.foundation.gestures.draggable
import androidx.compose.foundation.gestures.rememberDraggableState
import androidx.compose.ui.draw.drawWithCache
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.graphics.*
import androidx.compose.ui.geometry.Rect
import androidx.compose.ui.layout.boundsInRoot
import androidx.compose.ui.layout.onGloballyPositioned
import androidx.compose.ui.input.pointer.pointerInput
import androidx.compose.ui.semantics.clearAndSetSemantics
import androidx.compose.ui.unit.Dp
import androidx.compose.ui.unit.IntOffset
import androidx.compose.ui.unit.IntSize

import androidx.compose.ui.MotionDurationScale
import androidx.lifecycle.Lifecycle
import androidx.lifecycle.compose.LocalLifecycleOwner
import androidx.lifecycle.repeatOnLifecycle
import kotlin.math.cos
import kotlin.math.sin
import kotlin.math.PI
import kotlinx.coroutines.isActive
import kotlinx.coroutines.flow.collectLatest

// Mini and full screens share a single progress value. Interrupting a spring
// starts a drag at the actual visible position, including during predictive back.
@Stable
internal class Expansion(open: Boolean) {
    var fraction by mutableFloatStateOf(if (open) 1f else 0f)
    var dragging by mutableStateOf(false)
    var mini by mutableStateOf(Rect.Zero)
    var hero by mutableStateOf(Rect.Zero)
    var distance = 1f
    var velocity = 0f
    fun finish(speed: Float, nav: Navigation) {
        velocity = -speed / distance
        nav.full = fraction + velocity * .14f > if (nav.full) .68f else .32f
        dragging = false
    }
}
internal val LocalExpansion = staticCompositionLocalOf<Expansion> { error("Missing player") }

@Composable
internal fun PlayerTransition(nav: Navigation, available: Boolean,
                              content: @Composable (Boolean, Modifier) -> Unit) {
    val open = nav.full && available
    val state = remember { Expansion(open) }
    val spring = MaterialTheme.motionScheme.defaultSpatialSpec<Float>()
    LaunchedEffect(open, state.dragging) {
        if (state.dragging) return@LaunchedEffect
        val end = if (open) 1f else 0f
        val velocity = state.velocity.coerceIn(-4f, 4f)
        state.velocity = 0f
        if (state.fraction != end) animate(state.fraction, end, velocity, spring) { value, _ ->
            state.fraction = value.coerceIn(0f, 1f)
        }
        state.fraction = end
    }
    val showing by remember { derivedStateOf { state.fraction > 0f || state.dragging } }
    CompositionLocalProvider(LocalExpansion provides state) {
        Box(Modifier.fillMaxSize().onGloballyPositioned { state.distance = it.size.height * .72f }) {
            Box(Modifier.fillMaxSize().graphicsLayer {
                alpha = (1.1f - 1.34f * state.fraction).coerceIn(0f, 1f)
            }.then(if (open) Modifier.clearAndSetSemantics { } else Modifier)) {
                content(false, Modifier.onGloballyPositioned { state.mini = it.boundsInRoot() }
                    .graphicsLayer { alpha = (1f - state.fraction * 18f).coerceIn(0f, 1f) })
            }
            if (available && (open || showing)) {
                // This layer also prevents touches falling through to library rows.
                Box(Modifier.fillMaxSize().pointerInput(Unit) { awaitPointerEventScope {
                    while (true) awaitPointerEvent()
                } }) {
                    content(true, Modifier.onGloballyPositioned { state.hero = it.boundsInRoot() }
                        .graphicsLayer {
                            val f = state.fraction
                            val mini = state.mini
                            val hero = state.hero
                            if (mini.width > 0f && hero.width > 0f && f < 1f) {
                                val delta = (mini.center - hero.center) * (1f - f)
                                translationX = delta.x
                                translationY = delta.y
                                scaleX = f + (1f - f) * mini.width / hero.width
                                scaleY = f + (1f - f) * mini.height / hero.height
                            } else {
                                scaleX = 1f
                                scaleY = 1f
                                translationX = 0f
                                translationY = 0f
                            }
                            alpha = (f * 18f).coerceIn(0f, 1f)
                        })
                }
            }
        }
    }
}

@Composable
internal fun Modifier.playerChrome(top: Boolean = false): Modifier {
    val state = LocalExpansion.current
    return graphicsLayer {
        val f = state.fraction
        val start = if (top) .56f else .25f
        alpha = ((f - start) / (1f - start)).coerceIn(0f, 1f)
        translationY = size.height * (1f - f) * (if (top) -.65f else .85f)
        scaleX = .9f + .1f * f
        scaleY = scaleX
    }
}

// UI-frame sampling is independent of the playback thread. The FFT is disabled
// when paused, offscreen, in the background or when system motion is disabled.
@Stable
internal class PlaybackMotion {
    var angle by mutableFloatStateOf(0f)
    var bass by mutableFloatStateOf(0f)
    var level by mutableFloatStateOf(0f)
    var drift by mutableFloatStateOf(0f)
    val bins = FloatArray(32)
}

@Composable
internal fun rememberPlaybackMotion(playing: Boolean): PlaybackMotion {
    val frame = remember { PlaybackMotion() }
    val owner = LocalLifecycleOwner.current
    LaunchedEffect(owner, playing) {
        if (!playing) return@LaunchedEffect
        owner.lifecycle.repeatOnLifecycle(Lifecycle.State.STARTED) {
            val scale = coroutineContext[MotionDurationScale]
            snapshotFlow { scale?.scaleFactor ?: 1f }.collectLatest { speed ->
                if (speed <= 0f) return@collectLatest
                val sample = FloatArray(34)
                var previous = 0L
                var sampled = 0L
                Native.enableSpectrum(true)
                try {
                    while (isActive) {
                        val now = withFrameNanos { it }
                        // Rotate at display refresh rate, independently of JNI sampling.
                        if (previous != 0L) {
                            val elapsed = ((now - previous) / 1e9f).coerceIn(0f, .1f)
                            frame.angle = (frame.angle + elapsed * 13f / speed) % 360f
                        }
                        previous = now
                        if (sampled != 0L && now - sampled < 28_000_000L) continue
                        val seconds = ((now - sampled) / 1e9f).coerceIn(0f, .06f)
                        sampled = now
                        Native.readSpectrum(sample)
                        fun smooth(old: Float, next: Float): Float {
                            val rate = if (next > old) 18f else 6f
                            return old + (next - old) * (seconds * rate).coerceAtMost(1f)
                        }
                        for (i in frame.bins.indices) frame.bins[i] = smooth(frame.bins[i], sample[i])
                        frame.bass = smooth(frame.bass, sample[32])
                        frame.level = smooth(frame.level, sample[33])
                    }
                } finally {
                    Native.enableSpectrum(false)
                    frame.bins.fill(0f)
                    frame.bass = 0f
                    frame.level = 0f
                }
            }
        }
    }
    return frame
}

@Composable
internal fun PlayerLight(song: Song, sleeve: Sleeve?, frame: PlaybackMotion, playing: Boolean) {
    val colors = MaterialTheme.colorScheme
    val pigment = sleeve?.accent?.let { Color(it) } ?: Color.hsv(song.hue(), .68f, .95f)
    val tint by animateColorAsState(
        lerp(colors.primary, pigment, .81f),
        MaterialTheme.motionScheme.slowEffectsSpec(), label = "Album tint")
    val intensity by animateFloatAsState(if (playing) 1f else .52f,
        MaterialTheme.motionScheme.defaultEffectsSpec(), label = "Ambient light")
    // Blend a downsampled, diffused copy of the real cover beneath the lights.
    val wash = sleeve?.wash
    Crossfade(wash, Modifier.fillMaxSize(), animationSpec = tween(800), label = "Album wash") { bitmap ->
        if (bitmap != null) Image(remember(bitmap) { bitmap.asImageBitmap() }, null,
            Modifier.fillMaxSize().graphicsLayer {
                val phase = frame.angle * PI.toFloat() / 180f
                scaleX = 1.6f
                scaleY = scaleX
                translationX = size.width * (.14f * sin(phase) + .08f * frame.drift)
                translationY = size.height * .13f * cos(phase)
                rotationZ = 14f * cos(phase)
                alpha = .68f
            }, contentScale = androidx.compose.ui.layout.ContentScale.FillBounds)
    }
    // Build the light falloff once. Each frame only moves and tints the texture.
    val glow = remember {
        val layer = ImageBitmap(256, 256)
        val paint = Paint().apply {
            shader = RadialGradientShader(Offset(128f, 128f), 128f,
                listOf(Color.White, Color.White.copy(alpha = 0f)))
        }
        androidx.compose.ui.graphics.Canvas(layer).drawRect(0f, 0f, 256f, 256f, paint)
        layer.prepareToDraw()
        layer
    }
    val main = remember(tint) { ColorFilter.tint(tint) }
    val accent = remember(colors.tertiary, tint) { ColorFilter.tint(lerp(colors.tertiary, tint, .28f)) }
    Canvas(Modifier.fillMaxSize().graphicsLayer()) {
        fun light(center: Offset, radius: Float, filter: ColorFilter, opacity: Float) {
            val diameter = (2f * radius).toInt().coerceAtLeast(1)
            drawImage(glow, dstOffset = IntOffset((center.x - radius).toInt(), (center.y - radius).toInt()),
                dstSize = IntSize(diameter, diameter), colorFilter = filter, alpha = opacity * intensity)
        }
        val phase = frame.angle * PI.toFloat() / 180f
        val point = Offset(size.width * (.42f + .31f * sin(phase) + .25f * frame.drift), size.height * .36f)
        val radius = size.minDimension * (1.24f + .16f * frame.bass)
        light(point, radius, main, .61f + frame.level * .16f)
        light(Offset(size.width * (.55f - .38f * sin(phase)), size.height * (.34f + .12f * cos(phase))),
            radius * .94f, accent, .48f)
        light(Offset(size.width * (.74f - .25f * cos(phase)), size.height * .81f),
            radius * .89f, main, .43f)
    }
}

@Composable
internal fun Spectrum(frame: PlaybackMotion, color: Color, modifier: Modifier) {
    Canvas(modifier) {
        // Invalidate only the drawing layer for each new set of spectral bins.
        if (frame.level <= .001f) return@Canvas
        val step = size.width / frame.bins.size
        val opacity = (frame.level * 5f).coerceAtMost(1f)
        frame.bins.forEachIndexed { index, amplitude ->
            val x = (index + .5f) * step
            val y = center.y * amplitude
            drawLine(color.copy(alpha = opacity), Offset(x, center.y - y), Offset(x, center.y + y),
                step * .54f, StrokeCap.Round)
        }
    }
}

// Transparent masks keep the gradient beneath lyrics visible. Lists fade only
// at edges with more content, keeping the first and last item fully readable.
internal fun Modifier.fadingEdges(list: LazyListState, extent: Dp = 24.dp) =
    graphicsLayer { compositingStrategy = CompositingStrategy.Offscreen }.drawWithCache {
        val distance = minOf(extent.toPx(), size.height * .33f).coerceAtLeast(1f)
        val gradient = Brush.verticalGradient(listOf(Color.Black, Color.Transparent), endY = distance)
        val bottom = Brush.verticalGradient(listOf(Color.Transparent, Color.Black),
            startY = size.height - distance)
        onDrawWithContent {
            drawContent()
            if (list.canScrollBackward) {
                val fade = if (list.firstVisibleItemIndex > 0) 1f
                    else (list.firstVisibleItemScrollOffset / distance).coerceIn(0f, 1f)
                drawRect(gradient, alpha = fade, blendMode = BlendMode.DstOut)
            }
            if (list.canScrollForward) {
                val info = list.layoutInfo
                val last = info.visibleItemsInfo.lastOrNull()
                val fade = if (last == null || last.index < info.totalItemsCount - 1) 1f else
                    ((last.offset + last.size + info.afterContentPadding - info.viewportEndOffset) / distance)
                        .coerceIn(0f, 1f)
                drawRect(bottom, alpha = fade, blendMode = BlendMode.DstOut)
            }
        }
    }

@Composable
internal fun Modifier.playerDrag(nav: Navigation): Modifier {
    val state = LocalExpansion.current
    return draggable(rememberDraggableState { dy ->
        state.fraction = (state.fraction - dy / state.distance).coerceIn(0f, 1f)
    }, Orientation.Vertical, onDragStarted = { state.dragging = true },
        onDragStopped = { speed -> state.finish(speed, nav) })
}

@Composable
internal fun <T> TrackChange(value: T, modifier: Modifier = Modifier, artwork: Boolean = false,
                             direction: Int = 1,
                             content: @Composable (T) -> Unit) {
    val scheme = MaterialTheme.motionScheme
    AnimatedContent(value, modifier = modifier, contentAlignment = Alignment.CenterStart,
        label = "Track", transitionSpec = {
            val enter = if (artwork) slideInHorizontally(scheme.defaultSpatialSpec()) { direction * it / 3 } +
                    scaleIn(scheme.defaultSpatialSpec(), .83f)
                else slideInVertically(scheme.defaultSpatialSpec()) { direction * it / 2 }
            val exit = if (artwork) slideOutHorizontally(tween(190)) { -direction * it / 3 } + scaleOut(tween(190), .85f)
                else slideOutVertically(tween(150)) { -direction * it / 2 }
            ((enter + fadeIn(tween(240, 50))) togetherWith (exit + fadeOut(tween(170)))).using(null)
        }) { content(it) }
}
