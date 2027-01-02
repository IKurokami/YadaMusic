package dev.yada.music

import androidx.compose.animation.core.animate
import androidx.compose.animation.core.animateFloatAsState
import androidx.compose.animation.core.spring
import androidx.compose.foundation.background
import androidx.compose.foundation.gestures.detectDragGesturesAfterLongPress
import androidx.compose.foundation.gestures.scrollBy
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.LazyColumn
import androidx.compose.foundation.lazy.LazyListState
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.runtime.*
import androidx.compose.material3.MaterialTheme
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.ui.hapticfeedback.HapticFeedbackType
import androidx.compose.ui.input.nestedscroll.nestedScroll
import androidx.compose.ui.input.pointer.pointerInput
import androidx.compose.ui.platform.LocalDensity
import androidx.compose.ui.platform.LocalHapticFeedback
import androidx.compose.ui.semantics.clearAndSetSemantics
import androidx.compose.ui.unit.dp
import kotlinx.coroutines.isActive
import kotlin.math.abs

// Map a visual slot back to its original Media3 index, without mutating the
// real queue or copying the whole list on every pointer move.
internal fun queueIndex(slot: Int, from: Int, to: Int): Int = when {
    from < 0 || to < 0 -> slot
    slot == to -> from
    slot >= from && slot < to -> slot + 1
    slot > to && slot <= from -> slot - 1
    else -> slot
}

private class Pickup {
    var source by mutableIntStateOf(-1)
    var target by mutableIntStateOf(-1)
    var top by mutableFloatStateOf(0f)
    var lateral by mutableFloatStateOf(0f)
    var height = 0
    var dropping by mutableStateOf(false)
    var commit = false

    fun reset() {
        source = -1
        target = -1
        lateral = 0f
        commit = false
        dropping = false
    }
}

@Composable
internal fun ReorderQueue(
    keys: List<String>, scroll: LazyListState, move: (Int, Int) -> Unit,
    row: @Composable (Int) -> Unit
) {
    val pickup = remember(keys) { Pickup() }
    val haptics = LocalHapticFeedback.current
    val density = LocalDensity.current.density
    val group = rememberMotionGroup(horizontal = false)
    val isHolding = pickup.source >= 0 && !pickup.dropping
    val raised by animateFloatAsState(if (isHolding) 1f else 0f, spring(.72f, 560f), label = "Queue grip")

    fun updateSlot() {
        val items = scroll.layoutInfo.visibleItemsInfo
        if (items.isEmpty()) return
        val middle = pickup.top + pickup.height * .5f
        val slot = items.minByOrNull { abs(it.offset + it.size * .5f - middle) }?.index ?: return
        if (slot != pickup.target && slot in keys.indices) {
            // Don't let lazy key anchoring pull the viewport after the lifted song.
            if (minOf(pickup.target, slot) <= scroll.firstVisibleItemIndex) {
                scroll.requestScrollToItem(scroll.firstVisibleItemIndex, scroll.firstVisibleItemScrollOffset)
            }
            pickup.target = slot
            haptics.performHapticFeedback(HapticFeedbackType.SegmentTick)
        }
    }

    LaunchedEffect(pickup, isHolding, pickup.dropping) {
        if (isHolding) {
            var previous = withFrameNanos { it }
            while (isActive) {
                val now = withFrameNanos { it }
                val dt = ((now - previous) * 1e-9f).coerceIn(0f, .04f)
                previous = now
                val viewport = scroll.layoutInfo.viewportSize.height
                val border = minOf(60f * density, viewport * .2f)
                val speed = when {
                    pickup.top < border -> pickup.top - border
                    pickup.top + pickup.height > viewport - border -> pickup.top + pickup.height - viewport + border
                    else -> 0f
                }
                if (speed != 0f && scroll.scrollBy(speed * 8f * dt) != 0f) updateSlot()
            }
        } else if (pickup.dropping && pickup.source in keys.indices) {
            val from = pickup.source
            val to = if (pickup.commit) pickup.target else from
            pickup.target = to
            val start = pickup.top
            val side = pickup.lateral
            withFrameNanos { }
            val destination = scroll.layoutInfo.visibleItemsInfo.firstOrNull { it.index == to }?.offset?.toFloat()
            if (destination != null) animate(0f, 1f, animationSpec = spring(.82f, 620f)) { t, _ ->
                pickup.top = start + (destination - start) * t
                pickup.lateral = side * (1f - t)
            }
            if (from != to && pickup.commit) move(from, to)
            pickup.reset()
        }
    }

    Box(Modifier.fillMaxWidth().pointerInput(pickup) {
        if (keys.size < 2) return@pointerInput
        detectDragGesturesAfterLongPress(
            onDragStart = { point ->
                val item = scroll.layoutInfo.visibleItemsInfo.firstOrNull {
                    point.y >= it.offset && point.y < it.offset + it.size
                }
                if (item != null && pickup.source < 0) {
                    pickup.source = item.index
                    pickup.target = item.index
                    pickup.height = item.size
                    pickup.top = item.offset.toFloat()
                    haptics.performHapticFeedback(HapticFeedbackType.LongPress)
                }
            },
            onDrag = { change, delta ->
                if (pickup.source >= 0 && !pickup.dropping) {
                    change.consume()
                    pickup.top = (pickup.top + delta.y).coerceIn(0f, (size.height - pickup.height).coerceAtLeast(0).toFloat())
                    val limit = 12.dp.toPx()
                    pickup.lateral = (pickup.lateral + delta.x * .22f).coerceIn(-limit, limit)
                    updateSlot()
                }
            },
            onDragCancel = {
                if (pickup.source >= 0) {
                    pickup.commit = false
                    pickup.dropping = true
                }
            },
            onDragEnd = {
                if (pickup.source >= 0) {
                    pickup.commit = true
                    pickup.dropping = true
                    haptics.performHapticFeedback(HapticFeedbackType.GestureEnd)
                }
            }
        )
    }) {
        val from = pickup.source
        val to = pickup.target
        LazyColumn(Modifier.nestedScroll(group), state = scroll, contentPadding = PaddingValues(horizontal = 12.dp)) {
            items(keys.size, key = { keys[queueIndex(it, from, to)] }) { slot ->
                val index = queueIndex(slot, from, to)
                val local = if (index == from) Modifier.graphicsLayer { alpha = 0f }.clearAndSetSemantics { }
                    else Modifier.animateItem(placementSpec = spring(.78f, 490f))
                MotionSlot(group, slot, local) { row(index) }
            }
        }
        if (from in keys.indices) {
            val shape = RoundedCornerShape(22.dp)
            Box(Modifier.fillMaxWidth().padding(horizontal = 12.dp)
                .graphicsLayer {
                    translationY = pickup.top
                    translationX = pickup.lateral
                    rotationZ = pickup.lateral / density * .17f
                    scaleX = 1f + raised * .018f
                    scaleY = 1f + raised * .035f
                    shadowElevation = 12.dp.toPx() * raised.coerceAtLeast(0f)
                    this.shape = shape
                }.pageCurl { raised * .22f }
                .background(MaterialTheme.colorScheme.surfaceContainerHighest, shape)
                .clearAndSetSemantics { }) {
                row(from)
            }
        }
    }
}
