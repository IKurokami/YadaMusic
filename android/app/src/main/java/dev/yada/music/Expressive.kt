@file:OptIn(ExperimentalMaterial3ExpressiveApi::class, ExperimentalSharedTransitionApi::class)

package dev.yada.music

import androidx.compose.animation.AnimatedVisibilityScope
import androidx.compose.animation.ExperimentalSharedTransitionApi
import androidx.compose.animation.SharedTransitionScope
import androidx.compose.animation.animateColorAsState
import androidx.compose.animation.core.*
import androidx.compose.foundation.Canvas
import androidx.compose.foundation.background
import androidx.compose.foundation.selection.selectable
import androidx.compose.foundation.selection.selectableGroup
import androidx.compose.foundation.relocation.BringIntoViewRequester
import androidx.compose.foundation.relocation.bringIntoViewRequester
import androidx.compose.ui.semantics.Role
import androidx.compose.ui.graphics.TransformOrigin
import androidx.compose.foundation.horizontalScroll
import androidx.compose.foundation.interaction.MutableInteractionSource
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.draw.drawBehind
import androidx.compose.ui.geometry.CornerRadius
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.geometry.Size
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.ui.input.nestedscroll.nestedScroll
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.Dp
import androidx.compose.ui.unit.dp
import androidx.graphics.shapes.RoundedPolygon
import kotlin.math.abs

// SharedTransition providers so cards, artwork, and headers morph seamlessly across screens.
internal val LocalSharedScope = staticCompositionLocalOf<SharedTransitionScope?> { null }
internal val LocalVisibilityScope = staticCompositionLocalOf<AnimatedVisibilityScope?> { null }

@Composable
internal fun Modifier.sharedArt(key: String?): Modifier {
    if (key == null) return this
    if (android.os.Build.VERSION.SDK_INT >= 33) return flight("art:$key")
    val spatial = MaterialTheme.motionScheme.defaultSpatialSpec<androidx.compose.ui.geometry.Rect>()
    val shared = LocalSharedScope.current
    val vis = LocalVisibilityScope.current
    return if (shared != null && vis != null) {
        with(shared) {
            this@sharedArt.sharedElement(
                sharedContentState = rememberSharedContentState(key = "art:$key"),
                animatedVisibilityScope = vis,
                boundsTransform = { _, _ -> spatial }
            )
        }
    } else this
}

@Composable
internal fun Modifier.sharedTitle(key: String): Modifier {
    if (android.os.Build.VERSION.SDK_INT >= 33) return flight("title:$key")
    val scope = LocalSharedScope.current ?: return this
    val visibility = LocalVisibilityScope.current ?: return this
    val spatial = MaterialTheme.motionScheme.defaultSpatialSpec<androidx.compose.ui.geometry.Rect>()
    return with(scope) {
        this@sharedTitle.sharedBounds(rememberSharedContentState("title:$key"), visibility,
            resizeMode = SharedTransitionScope.ResizeMode.RemeasureToBounds,
            renderInOverlayDuringTransition = false, boundsTransform = { _, _ -> spatial })
    }
}

// Observe the first contact without claiming it from a nested button, scroll or pager.
// Short taps inject velocity on release so a one-frame press still has weight.
@Composable
internal fun Modifier.pressMotion(compression: Float = .115f, enabled: Boolean = true): Modifier =
    if (enabled) grip(compression, follow = false) else this

// Expressive rotating MaterialShapes badge (mirrors the signature starburst beside Home greeting).
@Composable
internal fun ExpressiveBadge(
    polygon: RoundedPolygon = MaterialShapes.Cookie9Sided,
    containerColor: Color = MaterialTheme.colorScheme.secondary,
    contentColor: Color = MaterialTheme.colorScheme.onSecondary,
    size: Dp = 36.dp,
    spin: Boolean = true,
    content: @Composable BoxScope.() -> Unit = {}
) {
    val spinNow = spin && !LocalMotionBudget.current.light
    val angle by if (spinNow) {
        val transition = rememberInfiniteTransition(label = "Badge spin")
        transition.animateFloat(
            initialValue = 0f,
            targetValue = 360f,
            animationSpec = infiniteRepeatable(tween(24_000, easing = LinearEasing)),
            label = "Angle"
        )
    } else remember { mutableFloatStateOf(0f) }
    val shape = polygon.toShape()
    Box(Modifier.size(size), contentAlignment = Alignment.Center) {
        Box(
            Modifier.fillMaxSize()
                .graphicsLayer { rotationZ = angle }
                .clip(shape)
                .background(containerColor)
        )
        CompositionLocalProvider(LocalContentColor provides contentColor) {
            Box(Modifier.fillMaxSize(), contentAlignment = Alignment.Center, content = content)
        }
    }
}

// Material 3 Expressive connected segmented pill bar (no wireframe FilterChip boxes).
@Composable
internal fun <T> ConnectedPillBar(
    items: List<T>,
    selected: T,
    label: (T) -> String,
    onSelect: (T) -> Unit,
    modifier: Modifier = Modifier,
    scrollable: Boolean = true,
    contentPadding: PaddingValues = PaddingValues(horizontal = 10.dp),
    activeContainer: Color = MaterialTheme.colorScheme.primary,
    activeContent: Color = MaterialTheme.colorScheme.onPrimary,
    inactiveContainer: Color = MaterialTheme.colorScheme.surfaceContainerHigh,
    inactiveContent: Color = MaterialTheme.colorScheme.onSurfaceVariant,
    position: (() -> Float)? = null
) {
    val motion = MaterialTheme.motionScheme
    val group = rememberMotionGroup()
    val rowMod = if (scrollable) {
        modifier.fillMaxWidth().nestedScroll(group).horizontalScroll(rememberScrollState()).padding(contentPadding)
    } else {
        modifier.fillMaxWidth().padding(contentPadding)
    }
    Row(
        modifier = rowMod.selectableGroup(),
        horizontalArrangement = Arrangement.spacedBy(3.dp),
        verticalAlignment = Alignment.CenterVertically
    ) {
        items.forEachIndexed { index, item ->
            val isSelected = item == selected
            val requester = remember { BringIntoViewRequester() }
            LaunchedEffect(isSelected, scrollable) {
                if (isSelected && scrollable) requester.bringIntoView()
            }
            val isFirst = index == 0
            val isLast = index == items.lastIndex
            val startCorner by animateDpAsState(
                targetValue = when {
                    isSelected || isFirst -> 22.dp
                    else -> 8.dp
                },
                animationSpec = motion.fastSpatialSpec(),
                label = "Pill start"
            )
            val endCorner by animateDpAsState(
                targetValue = when {
                    isSelected || isLast -> 22.dp
                    else -> 8.dp
                },
                animationSpec = motion.fastSpatialSpec(),
                label = "Pill end"
            )
            val bg by animateColorAsState(
                targetValue = if (isSelected) activeContainer else inactiveContainer,
                animationSpec = motion.fastEffectsSpec(),
                label = "Pill bg"
            )
            val fg by animateColorAsState(
                targetValue = if (isSelected) activeContent else inactiveContent,
                animationSpec = motion.fastEffectsSpec(),
                label = "Pill fg"
            )
            val interaction = remember { MutableInteractionSource() }
            val horizPad = 12.dp
            val itemMod = (if (!scrollable) Modifier.weight(1f) else Modifier)
                .motionBody(group, index, .135f)
                .bringIntoViewRequester(requester).heightIn(min = 48.dp).padding(vertical = 6.dp)
                .clip(RoundedCornerShape(startCorner, endCorner, endCorner, startCorner))
                .then(if (position == null) Modifier.background(bg) else Modifier.drawBehind {
                    val fraction = 1f - abs(position() - index).coerceAtMost(1f)
                    drawRect(androidx.compose.ui.graphics.lerp(inactiveContainer, activeContainer, fraction))
                })
                .selectable(isSelected, role = Role.Tab, interactionSource = interaction, indication = null) {
                    onSelect(item)
                }
                .padding(horizontal = horizPad, vertical = 7.dp)
            Box(itemMod, contentAlignment = Alignment.Center) {
                Text(
                    label(item),
                    color = fg,
                    style = MaterialTheme.typography.labelLarge,
                    fontWeight = FontWeight.SemiBold,
                    maxLines = 1,
                    overflow = TextOverflow.Ellipsis
                )
            }
        }
    }
}

// Animated 3-bar playing equalizer for active rows.
@Composable
internal fun PlayingBars(
    playing: Boolean,
    modifier: Modifier = Modifier,
    color: Color = MaterialTheme.colorScheme.primary
) {
    if (!playing || LocalExpansion.current.covered) {
        EqualizerBars(modifier.size(18.dp), color, { .32f }, { .56f }, { .32f })
        return
    }
    val transition = rememberInfiniteTransition(label = "EQ bars")
    val p1 by transition.animateFloat(
        0.25f, 0.95f,
        infiniteRepeatable(tween(420, easing = FastOutSlowInEasing), RepeatMode.Reverse),
        label = "b1"
    )
    val p2 by transition.animateFloat(
        0.92f, 0.30f,
        infiniteRepeatable(tween(340, easing = FastOutSlowInEasing), RepeatMode.Reverse),
        label = "b2"
    )
    val p3 by transition.animateFloat(
        0.38f, 0.85f,
        infiniteRepeatable(tween(510, easing = FastOutSlowInEasing), RepeatMode.Reverse),
        label = "b3"
    )
    // Only this 18 dp canvas needs to re-record when the meters change.
    EqualizerBars(modifier.size(18.dp).graphicsLayer(), color, { p1 }, { p2 }, { p3 })
}

@Composable
private fun EqualizerBars(modifier: Modifier, color: Color, a: () -> Float, b: () -> Float, c: () -> Float) {
    Canvas(modifier) {
        val barW = size.width * 0.22f
        val gap = (size.width - barW * 3f) / 2f
        repeat(3) { i ->
            val h = when (i) { 0 -> a(); 1 -> b(); else -> c() }
            val bh = (size.height * h).coerceAtLeast(barW)
            drawRoundRect(
                color = color,
                topLeft = Offset(i * (barW + gap), size.height - bh),
                size = Size(barW, bh),
                cornerRadius = CornerRadius(barW / 2f, barW / 2f)
            )
        }
    }
}

// Compact waveform glyph for Remix Studio preset pills.
@Composable
internal fun MiniWaveGlyph(
    seed: Int,
    color: Color,
    modifier: Modifier = Modifier
) {
    Canvas(modifier.size(36.dp, 16.dp)) {
        val count = 11
        val step = size.width / count
        val barW = step * 0.56f
        for (i in 0 until count) {
            val h = 0.28f + 0.72f * abs(kotlin.math.sin((i * 0.85f) + seed * 1.37f))
            val bh = size.height * h
            drawRoundRect(
                color = color,
                topLeft = Offset(i * step + (step - barW) / 2f, (size.height - bh) / 2f),
                size = Size(barW, bh),
                cornerRadius = CornerRadius(barW / 2f, barW / 2f)
            )
        }
    }
}

// The two halves rotate about their inner edges. Damping lets them make contact
// once and settle without changing layout or shrinking either hit target.
@Composable
internal fun rememberClasp(closed: Boolean = true): State<Float> {
    val gap = remember { Animatable(1f) }
    LaunchedEffect(closed) {
        gap.animateTo(if (closed) 0f else 1f,
            if (closed) spring(.68f, 420f) else spring(1f, 740f))
    }
    return gap.asState()
}

internal fun Modifier.clasp(gap: State<Float>, leading: Boolean) = graphicsLayer {
    outsets = MotionOutsets
    val amount = gap.value.coerceIn(-.055f, 1f)
    val side = if (leading) -1f else 1f
    transformOrigin = TransformOrigin(if (leading) 1f else 0f, .5f)
    translationX = side * 22.dp.toPx() * amount
    translationY = 7.dp.toPx() * amount
    rotationZ = side * 6f * amount
    scaleY = 1f - .15f * amount
    alpha = (1f - amount).coerceIn(0f, 1f)
}
