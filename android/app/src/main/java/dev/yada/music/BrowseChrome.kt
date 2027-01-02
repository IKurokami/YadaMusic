@file:OptIn(androidx.compose.material3.ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import androidx.compose.animation.core.AnimationSpec
import androidx.compose.animation.core.animate
import androidx.compose.foundation.gestures.Orientation
import androidx.compose.foundation.gestures.draggable
import androidx.compose.foundation.gestures.rememberDraggableState
import androidx.compose.foundation.layout.*
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.rounded.*
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Brush
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.foundation.background
import androidx.compose.ui.unit.LayoutDirection
import androidx.compose.ui.unit.Dp
import androidx.compose.ui.draw.drawWithContent
import androidx.compose.ui.graphics.drawscope.clipRect
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.input.nestedscroll.NestedScrollConnection
import androidx.compose.ui.input.nestedscroll.NestedScrollSource
import androidx.compose.ui.layout.layout
import androidx.compose.ui.layout.onSizeChanged
import androidx.compose.ui.platform.LocalDensity
import androidx.compose.ui.unit.Velocity
import androidx.compose.ui.unit.dp
import kotlinx.coroutines.CoroutineScope
import kotlinx.coroutines.Job
import kotlinx.coroutines.launch
import kotlin.math.abs
import kotlin.math.roundToInt

// Consume only the part of the gesture used to move the app bar. Once it
// reaches an end, the list gets the remaining distance and fling velocity.
@Stable
internal class BrowseChrome(
    private var travel: Float,
    private val scope: CoroutineScope,
    private val spring: AnimationSpec<Float>,
    dockHeight: MutableIntState = mutableIntStateOf(0),
    private val hasHeader: Boolean = true
) : NestedScrollConnection {
    var dockPixels by dockHeight
    var hidden by mutableFloatStateOf(0f)
        private set
    private var settling: Job? = null

    fun measureHeader(height: Int) {
        if (height > 0) travel = height.toFloat()
    }

    fun drag(dy: Float): Float {
        if (dy == 0f) return 0f
        settling?.cancel()
        val old = hidden
        hidden = (old - dy / travel).coerceIn(0f, 1f)
        return (old - hidden) * travel
    }

    fun reveal() {
        settling?.cancel()
        settling = scope.launch {
            animate(hidden, 0f, animationSpec = spring) { value, _ -> hidden = value.coerceIn(0f, 1f) }
        }
    }

    fun settle(velocity: Float) {
        if (hidden == 0f || hidden == 1f) return
        settling?.cancel()
        val speed = (-velocity / travel).coerceIn(-5f, 5f)
        val target = if (hidden + speed * .12f > .5f) 1f else 0f
        settling = scope.launch {
            animate(hidden, target, speed, spring) { value, _ -> hidden = value.coerceIn(0f, 1f) }
        }
    }

    override fun onPreScroll(available: Offset, source: NestedScrollSource): Offset {
        if (source != NestedScrollSource.UserInput || abs(available.x) > abs(available.y)) return Offset.Zero
        if ((available.y < 0f && hidden >= 1f) || (available.y > 0f && hidden <= 0f)) return Offset.Zero
        val used = drag(available.y)
        return if (hasHeader) Offset(0f, used) else Offset.Zero
    }

    override suspend fun onPreFling(available: Velocity): Velocity {
        if (abs(available.y) >= abs(available.x)) settle(available.y)
        return Velocity.Zero
    }
}

@Composable
internal fun rememberBrowseChrome(nav: Navigation): (Screen) -> BrowseChrome {
    val scope = rememberCoroutineScope()
    val spec = MaterialTheme.motionScheme.fastSpatialSpec<Float>()
    val travel = with(LocalDensity.current) { 64.dp.toPx() }
    val dockHeight = remember { mutableIntStateOf(0) }
    // A preview needs the parent's original header height, even when the child
    // has a completely different scroll position. Both share the physical dock.
    val screens = remember(travel) { mutableMapOf<Screen, BrowseChrome>() }
    LaunchedEffect(nav.screen) { screens.keys.removeAll { !nav.retains(it) } }
    return remember(screens, travel) {
        { screen -> screens.getOrPut(screen) { BrowseChrome(travel, scope, spec, dockHeight, (screen.tab != 4 || screen.destination != null) && !screen.destination.hasProfile) } }
    }
}

internal val LocalChrome = staticCompositionLocalOf<BrowseChrome> { error("Missing scroll state") }

// Apply the drag in the layout phase, keeping controls at their normal touch size.
internal fun Modifier.retract(chrome: BrowseChrome, top: Boolean, progress: State<Float>? = null) =
    drawWithContent {
        val h = progress?.value ?: chrome.hidden
        if (h <= 0f) drawContent()
        else if (h < 1f) clipRect { this@drawWithContent.drawContent() }
    }.layout { measurable, constraints ->
        val h = progress?.value ?: chrome.hidden
        val child = measurable.measure(constraints.copy(minHeight = 0))
        val shift = (child.height * h).roundToInt()
        val height = (child.height - shift).coerceAtLeast(0)
        layout(child.width, height) {
            if (height > 0) child.placeRelative(0, if (top) -shift else 0)
        }
    }

internal fun compactProgress(hidden: Float): Float {
    val t = ((hidden - .12f) / .78f).coerceIn(0f, 1f)
    return t * t * (3f - 2f * t)
}

// Reveal the right side first. Measure at full size so the two touch targets
// never get squeezed into the disappearing space or reflow at mid-gesture.
internal fun Modifier.dockWidth(hidden: State<Float>, withPlayer: Boolean) =
    drawWithContent {
        if (compactProgress(hidden.value) >= 1f) drawContent()
        else clipRect { this@drawWithContent.drawContent() }
    }.layout { measurable, constraints ->
        val child = measurable.measure(constraints.copy(minWidth = 0, minHeight = 0))
        val t = compactProgress(hidden.value)
        val width = (child.width * t).roundToInt()
        val height = if (withPlayer) child.height else (child.height * t).roundToInt()
        layout(width, height) {
            child.placeRelativeWithLayer(width - child.width, 0) { alpha = t }
        }
    }

// A floating IME (including Gboard with a hardware keyboard) may report
// visible while occupying zero pixels. Only a docked keyboard takes space.
@Composable
internal fun keyboardTakesSpace(): Boolean {
    val density = LocalDensity.current
    val ime = WindowInsets.ime
    val nav = WindowInsets.navigationBars
    val coversDock by remember(density, ime, nav) {
        derivedStateOf { ime.getBottom(density) > nav.getBottom(density) + 48f * density.density }
    }
    return coversDock
}

@Composable
internal fun BrowseHeader(content: @Composable ColumnScope.() -> Unit) {
    val chrome = LocalChrome.current
    Column(Modifier.fillMaxWidth().retract(chrome, true)
        .windowInsetsPadding(WindowInsets.safeDrawing.only(WindowInsetsSides.Top))
        .onSizeChanged { chrome.measureHeader(it.height) }
        .draggable(
        state = rememberDraggableState { chrome.drag(it) },
        orientation = Orientation.Vertical,
        onDragStopped = { chrome.settle(it) }
    ), content = content)
}

@Composable
internal fun SourceMenu(local: Boolean, select: (Boolean) -> Unit) {
    var expanded by remember { mutableStateOf(false) }
    Box {
        TextButton({ expanded = true }, Modifier.pressMotion(), contentPadding = PaddingValues(horizontal = 6.dp)) {
            Text(if (local) "Trên máy" else "YouTube Music", maxLines = 1)
            Icon(Icons.Rounded.ArrowDropDown, null, Modifier.size(20.dp))
        }
        DropdownMenu(expanded, onDismissRequest = { expanded = false }) {
            for (device in listOf(false, true)) {
                DropdownMenuItem(
                    text = { Text(if (device) "Trên máy" else "YouTube Music") },
                    leadingIcon = { Icon(if (device) Icons.Rounded.PhoneAndroid else Icons.Rounded.Cloud, null) },
                    trailingIcon = { if (device == local) Icon(Icons.Rounded.Check, null) },
                    onClick = { expanded = false; select(device) }
                )
            }
        }
    }
}

// Keep LazyColumn padding constant while scrolling so chrome.hidden never
// forces a full list re-measure/re-layout on every scroll pixel.
@Composable
internal fun feedPadding(header: Boolean = true, edgeToEdge: Boolean = false): PaddingValues {
    val chrome = LocalChrome.current
    val density = LocalDensity.current
    val top = WindowInsets.safeDrawing
    return remember(chrome, density, top, header, edgeToEdge) {
        object : PaddingValues {
            override fun calculateLeftPadding(layoutDirection: LayoutDirection) = 0.dp
            override fun calculateRightPadding(layoutDirection: LayoutDirection) = 0.dp
            override fun calculateTopPadding(): Dp = with(density) {
                if (edgeToEdge || header) 0.dp else top.getTop(this).toDp()
            }
            override fun calculateBottomPadding(): Dp = with(density) {
                chrome.dockPixels.toDp() + 6.dp
            }
        }
    }
}

@Composable
internal fun StatusShade(chrome: BrowseChrome, scrollingHeader: Boolean) {
    val colors = MaterialTheme.colorScheme
    val top = WindowInsets.safeDrawing.only(WindowInsetsSides.Top)
    Box(Modifier.fillMaxWidth().windowInsetsTopHeight(top)) {
        Spacer(Modifier.matchParentSize().graphicsLayer {
            alpha = if (scrollingHeader) 1f - chrome.hidden else 0f
        }.background(Brush.verticalGradient(listOf(colors.primaryContainer.copy(.52f), colors.surface.copy(0f)))))
        Spacer(Modifier.matchParentSize().graphicsLayer {
            alpha = if (scrollingHeader) chrome.hidden else 1f
        }.background(Brush.verticalGradient(0f to colors.surface.copy(.92f), .60f to colors.surface.copy(.84f),
            1f to colors.surface.copy(.12f))))
    }
}
