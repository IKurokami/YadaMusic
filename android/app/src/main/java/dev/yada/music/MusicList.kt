@file:OptIn(androidx.compose.material3.ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import androidx.compose.animation.*
import androidx.compose.animation.core.animateFloatAsState
import androidx.compose.foundation.gestures.awaitEachGesture
import androidx.compose.foundation.gestures.awaitFirstDown
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.*
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.rounded.UnfoldMore
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.drawBehind
import androidx.compose.ui.geometry.CornerRadius
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.geometry.Size
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.ui.hapticfeedback.HapticFeedbackType
import androidx.compose.ui.input.pointer.PointerEventPass
import androidx.compose.ui.input.pointer.pointerInput
import androidx.compose.ui.layout.LayoutCoordinates
import androidx.compose.ui.layout.onPlaced
import androidx.compose.ui.platform.LocalHapticFeedback
import androidx.compose.ui.semantics.*
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.IntOffset
import androidx.compose.ui.unit.LayoutDirection
import androidx.compose.ui.unit.dp
import kotlinx.coroutines.delay
import kotlin.math.abs
import kotlin.math.roundToInt

internal fun seekIndex(position: Float, last: Int): Int =
    (position.coerceIn(0f, 1f) * last.coerceAtLeast(0)).roundToInt()

// A tap over the handle still belongs to the underlying song or action.
// Claim only vertical movement initiated at the visible handle.
private class ListGrip(val list: LazyListState) {
    var host: LayoutCoordinates? = null
    var thumb: LayoutCoordinates? = null
    var visible by mutableStateOf(false)
    var dragging by mutableStateOf(false)
    var progress by mutableFloatStateOf(0f)
    var travel = 1
    var range = 0
    var total = 0

    fun hit(point: Offset): Boolean {
        if (!visible) return false
        val parent = host?.takeIf { it.isAttached } ?: return false
        val handle = thumb?.takeIf { it.isAttached } ?: return false
        return parent.localBoundingBoxOf(handle).contains(point)
    }

    fun last(): Int {
        val info = list.layoutInfo
        return (info.totalItemsCount - info.visibleItemsInfo.size + 1).coerceAtLeast(1)
    }

    fun position(): Float {
        if (!list.canScrollBackward) return 0f
        if (!list.canScrollForward) return 1f
        val size = list.layoutInfo.visibleItemsInfo.firstOrNull()?.size?.coerceAtLeast(1) ?: 1
        return ((list.firstVisibleItemIndex + list.firstVisibleItemScrollOffset.toFloat() / size) / last()).coerceIn(0f, 1f)
    }
}

@Composable
private fun Modifier.grabList(grip: ListGrip): Modifier {
    val feedback = LocalHapticFeedback.current
    return onPlaced { grip.host = it }.pointerInput(grip, feedback) {
        awaitEachGesture {
            val down = awaitFirstDown(false, PointerEventPass.Initial)
            if (!grip.hit(down.position)) return@awaitEachGesture
            val slop = viewConfiguration.touchSlop
            val start = grip.position()
            val travel = grip.travel
            try {
                while (true) {
                    val event = awaitPointerEvent(PointerEventPass.Initial)
                    val change = event.changes.firstOrNull { it.id == down.id } ?: break
                    if (change.isConsumed || event.changes.size != 1) break
                    if (!change.pressed) {
                        if (grip.dragging) change.consume()
                        break
                    }
                    val delta = change.position - down.position
                    if (!grip.dragging) {
                        if (abs(delta.x) > slop && abs(delta.x) >= abs(delta.y)) break
                        if (abs(delta.y) <= slop) continue
                        grip.total = grip.list.layoutInfo.totalItemsCount
                        grip.range = grip.last()
                        grip.progress = start
                        grip.dragging = true
                        feedback.performHapticFeedback(HapticFeedbackType.GestureThresholdActivate)
                    }
                    change.consume()
                    val old = seekIndex(grip.progress, grip.range)
                    grip.progress = (start + delta.y / travel).coerceIn(0f, 1f)
                    val item = seekIndex(grip.progress, grip.range)
                    if (item != old) {
                        grip.list.requestScrollToItem(if (grip.progress == 1f) grip.total - 1 else item)
                        feedback.performHapticFeedback(HapticFeedbackType.SegmentFrequentTick)
                    }
                }
            } finally {
                grip.dragging = false
            }
        }
    }
}

@Composable
internal fun MusicList(
    modifier: Modifier = Modifier,
    state: LazyListState = rememberLazyListState(),
    contentPadding: PaddingValues = feedPadding(),
    verticalArrangement: Arrangement.Vertical = Arrangement.Top,
    label: (Int) -> String? = { null },
    content: LazyListScope.() -> Unit
) {
    val grip = remember(state) { ListGrip(state) }
    val enough by remember(state) { derivedStateOf {
        val info = state.layoutInfo
        info.totalItemsCount > info.visibleItemsInfo.size + 2 && info.visibleItemsInfo.isNotEmpty()
    } }
    Box(if (enough) modifier.grabList(grip) else modifier) {
        PhysicalControls {
            LazyColumn(Modifier.fillMaxSize(), state = state, contentPadding = contentPadding,
                verticalArrangement = verticalArrangement, content = content)
        }
        if (enough) {
            // Only the grip respects the top cutout. The scrolling content is edge to edge.
            Box(Modifier.matchParentSize().padding(contentPadding).recalculateWindowInsets()
                .windowInsetsPadding(WindowInsets.safeDrawing.only(WindowInsetsSides.Top))
                .padding(vertical = 6.dp), contentAlignment = Alignment.TopEnd) {
                ListHandle(grip, label)
            }
        }
    }
}

@Composable
private fun ListHandle(grip: ListGrip, label: (Int) -> String?) {
    val scrolling = grip.list.isScrollInProgress
    val dragging = grip.dragging
    LaunchedEffect(grip, scrolling, dragging) {
        if (scrolling || dragging) grip.visible = true
        else if (grip.visible) {
            delay(950)
            grip.visible = false
        }
    }
    val colors = MaterialTheme.colorScheme
    AnimatedVisibility(grip.visible, enter = fadeIn(), exit = fadeOut()) {
        BoxWithConstraints(Modifier.fillMaxHeight()) {
            val travel = (constraints.maxHeight - with(androidx.compose.ui.platform.LocalDensity.current) {
                48.dp.roundToPx()
            }).coerceAtLeast(1)
            SideEffect { grip.travel = travel }
            Row(Modifier.offset {
                IntOffset(0, ((if (dragging) grip.progress else grip.position()) * travel).roundToInt())
            }, verticalAlignment = Alignment.CenterVertically) {
                if (dragging) {
                    val item = seekIndex(grip.progress, grip.range)
                    Surface(shape = CircleShape, color = colors.inverseSurface, contentColor = colors.inverseOnSurface) {
                        Text(label(item)?.takeIf { it.isNotBlank() } ?: "${item + 1} / ${grip.total}",
                            Modifier.widthIn(max = 200.dp).padding(horizontal = 14.dp, vertical = 8.dp),
                            style = MaterialTheme.typography.labelLarge, maxLines = 1, overflow = TextOverflow.Ellipsis)
                    }
                }
                val open by animateFloatAsState(if (dragging) 1f else 0f,
                    MaterialTheme.motionScheme.fastSpatialSpec(), label = "Grip")
                Box(Modifier.size(48.dp).onPlaced { grip.thumb = it }.semantics {
                    contentDescription = "Cuộn nhanh"
                    progressBarRangeInfo = ProgressBarRangeInfo(grip.position(), 0f..1f)
                    setProgress { grip.list.requestScrollToItem(seekIndex(it, grip.last())); true }
                }.drawBehind {
                    val t = open.coerceIn(0f, 1f)
                    val w = (5f + 33f * t).dp.toPx()
                    val h = (37f + 7f * t).dp.toPx()
                    val inset = (2f + 3f * t).dp.toPx()
                    val x = if (layoutDirection == LayoutDirection.Ltr) size.width - inset - w else inset
                    drawRoundRect(colors.primary, Offset(x, (size.height - h) * .5f), Size(w, h),
                        CornerRadius(w * .5f), alpha = .7f + .3f * t)
                }, contentAlignment = Alignment.Center) {
                    Icon(Icons.Rounded.UnfoldMore, null, Modifier.size(18.dp).graphicsLayer {
                        alpha = ((open - .58f) / .42f).coerceIn(0f, 1f)
                    }, tint = colors.onPrimary)
                }
            }
        }
    }
}
