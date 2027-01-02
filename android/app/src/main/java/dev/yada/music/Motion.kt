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
import androidx.compose.ui.layout.positionInRoot
import androidx.compose.ui.unit.toSize
import android.os.Build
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
    val back = EdgeContact()
    private var base by mutableFloatStateOf(if (open) 1f else 0f)
    // Before Android dispatches Back, the unconsumed edge movement controls
    // the very same FLIP clock. Hand the original origin to the system so
    // the travel already visible on screen is never subtracted a second time.
    var fraction: Float
        get() = if (dragging) base else base * (1f - kotlin.math.abs(back.offset))
        set(value) { base = value.coerceIn(0f, 1f) }
    fun followBack(progress: Float) {
        if (!dragging) origin = base
        dragging = true
        velocity = 0f
        fraction = origin * (1f - progress)
    }

    fun endBack() {
        back.clear()
        dragging = false
    }

    var dragging by mutableStateOf(false)
    val covered by derivedStateOf { fraction >= .42f }
    var mini by mutableStateOf(Rect.Zero)
    var hero by mutableStateOf(Rect.Zero)
    var viewport = 1f
    var velocity = 0f
    private var origin = 0f
    private var travel = 0f
    private var pending = 0f
    val distance: Float
        get() = if (!mini.isEmpty && !hero.isEmpty)
            kotlin.math.abs(mini.center.y - hero.center.y).coerceAtLeast(viewport * .25f)
        else viewport

    fun begin() {
        origin = fraction
        base = origin
        back.clear()
        travel = 0f
        pending = 0f
        velocity = 0f
        dragging = true
    }

    fun drag(dy: Float) {
        if (hero.isEmpty && origin == 0f) {
            pending += dy
            return
        }
        val span = distance.coerceAtLeast(1f)
        travel = (travel + dy + pending).coerceIn((origin - 1f) * span, origin * span)
        pending = 0f
        fraction = (origin - travel / span).coerceIn(0f, 1f)
    }

    fun heroMeasured(rect: Rect) {
        hero = rect
        if (dragging && pending != 0f && !rect.isEmpty) drag(0f)
    }

    fun finish(speed: Float, nav: Navigation) {
        if (pending != 0f) fraction = (origin - pending / distance.coerceAtLeast(1f)).coerceIn(0f, 1f)
        pending = 0f
        velocity = -speed / distance
        nav.full = fraction + velocity * .18f > if (nav.full) .68f else .32f
        dragging = false
    }
}
internal val LocalExpansion = staticCompositionLocalOf<Expansion> { error("Missing player") }

@Composable
internal fun PlayerTransition(nav: Navigation, available: Boolean, modifier: Modifier,
                              content: @Composable (Boolean, Modifier) -> Unit) {
    val open = nav.full && available
    val state = remember { Expansion(open) }
    val spring = spring<Float>(dampingRatio = 0.90f, stiffness = 310f, visibilityThreshold = .0002f)
    LaunchedEffect(open, state.dragging) {
        if (state.dragging) return@LaunchedEffect
        val end = if (open) 1f else 0f
        val velocity = state.velocity.coerceIn(-14f, 14f)
        state.velocity = 0f
        if (state.fraction != end) animate(state.fraction, end, velocity, spring) { value, speed ->
            state.velocity = speed
            state.fraction = value.coerceIn(0f, 1f)
        }
        state.velocity = 0f
        state.fraction = end
    }
    val showing by remember { derivedStateOf { state.fraction > 0f || state.dragging } }
    CompositionLocalProvider(LocalExpansion provides state) {
        FlipHost(false, true, { state.fraction }, modifier.onGloballyPositioned {
            state.viewport = it.size.height.coerceAtLeast(1).toFloat()
        }) {
            // Once the player's opaque background covers the library, keep
            // the layout for shared geometry but skip drawing the page below.
            FlipSurface(false, Modifier.fillMaxSize().graphicsLayer {
                alpha = if (state.covered) 0f else 1f
            }.then(if (open) Modifier.clearAndSetSemantics { } else Modifier)) {
                val link = Modifier.onGloballyPositioned {
                    state.mini = Rect(it.positionInRoot(), it.size.toSize())
                }
                content(false, if (Build.VERSION.SDK_INT >= 33) link.flight("player") else
                    link.graphicsLayer { alpha = (1f - state.fraction * 18f).coerceIn(0f, 1f) })
            }
            if (available && (open || showing)) {
                // This layer also prevents touches falling through to library rows.
                FlipSurface(true, Modifier.fillMaxSize().graphicsLayer {
                    alpha = (state.fraction * 8f).coerceIn(0f, 1f)
                }.pointerInput(Unit) { awaitPointerEventScope {
                    while (true) awaitPointerEvent()
                } }) {
                    val link = Modifier.onGloballyPositioned {
                        state.heroMeasured(Rect(it.positionInRoot(), it.size.toSize()))
                    }
                    content(true, if (Build.VERSION.SDK_INT >= 33) link.flight("player") else link.graphicsLayer {
                        val f = state.fraction
                        val mini = state.mini
                        val hero = state.hero
                        if (!mini.isEmpty && !hero.isEmpty) {
                            val delta = (mini.center - hero.center) * (1f - f)
                            translationX = delta.x
                            translationY = delta.y
                            scaleX = f + (1f - f) * mini.width / hero.width
                            scaleY = f + (1f - f) * mini.height / hero.height
                        }
                        alpha = (f * 18f).coerceIn(0f, 1f)
                    })
                }
            }
        }
    }
}

@Composable
internal fun Modifier.playerChrome(top: Boolean = false, besideTitle: Boolean = false): Modifier {
    val scene = LocalFlipScene.current
    val state = LocalExpansion.current
    return graphicsLayer {
        outsets = MotionOutsets
        val f = state.fraction
        val start = if (top) .52f else .40f
        alpha = ((f - start) / (1f - start)).coerceIn(0f, 1f)
        // Start inside the safe region. Only the sleeve and the labels
        // travel the full distance from the dock, the controls unfold in place.
        val remaining = 1f - f
        scaleX = 1f - .1f * remaining
        scaleY = scaleX
        transformOrigin = TransformOrigin(.5f, if (top) 0f else 1f)
        translationY = when {
            top -> 14.dp.toPx() * remaining
            besideTitle -> scene?.playerLabelTravel(f, 4.dp.toPx()) ?: 0f
            else -> 0f
        }
    }
}

internal fun transportScale(displacement: Float, height: Float): Float =
    (1f - displacement / height.coerceAtLeast(1f)).coerceIn(0f, 1f)

// Expand upwards from the bottom safe inset. The rail begins immediately
// below the moving artist line at every intermediate fraction, in reverse too.
@Composable
internal fun Modifier.transportChrome(): Modifier {
    val state = LocalExpansion.current
    val scene = LocalFlipScene.current
    return graphicsLayer {
        outsets = MotionOutsets
        val f = state.fraction
        val shift = scene?.playerLabelTravel(f, 4.dp.toPx()) ?: 0f
        val space = transportScale(shift, size.height)
        val reveal = ((f - .34f) / .66f).coerceIn(0f, 1f)
        alpha = reveal * reveal * (3f - 2f * reveal) * (space * 2f).coerceAtMost(1f)
        transformOrigin = TransformOrigin(.5f, 1f)
        scaleX = space
        scaleY = space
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
    Canvas(modifier.graphicsLayer()) {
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
        state.drag(dy)
    }, Orientation.Vertical, onDragStarted = { state.begin() },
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
