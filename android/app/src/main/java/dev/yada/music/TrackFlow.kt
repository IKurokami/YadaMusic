@file:OptIn(androidx.compose.material3.ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import androidx.compose.animation.core.*
import androidx.compose.foundation.interaction.DragInteraction
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.pager.PagerState
import androidx.compose.foundation.pager.rememberPagerState
import androidx.compose.material3.MaterialTheme
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.MotionDurationScale
import androidx.compose.ui.draw.drawWithContent
import androidx.compose.ui.graphics.drawscope.clipRect
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.ui.platform.LocalLayoutDirection
import androidx.compose.ui.semantics.clearAndSetSemantics
import androidx.compose.ui.unit.LayoutDirection
import kotlin.math.abs
import kotlinx.coroutines.flow.first
import kotlinx.coroutines.flow.collectLatest

/** The pager, captions and light share one continuous page coordinate. Only
 * the settling of a real drag may write a new position to Media3. */
@Composable
internal fun rememberTrackPager(model: PlayerModel): PagerState {
    val list = model.queue
    val index = model.index.coerceIn(0, list.lastIndex.coerceAtLeast(0))
    val pager = rememberPagerState(initialPage = index) { list.size }
    val spec = MaterialTheme.motionScheme.defaultSpatialSpec<Float>()
    var lastId by remember { mutableStateOf(model.current?.id) }
    LaunchedEffect(index, list) {
        if (list.isEmpty()) return@LaunchedEffect
        val sameSong = lastId == model.current?.id
        lastId = model.current?.id
        if (index == pager.currentPage && pager.currentPageOffsetFraction == 0f) return@LaunchedEffect
        if (sameSong || abs(index - pager.currentPage) > 1) pager.scrollToPage(index)
        else pager.animateScrollToPage(index, animationSpec = spec)
    }
    LaunchedEffect(pager, index, list) {
        pager.interactionSource.interactions.collectLatest { event ->
            if (event is DragInteraction.Stop) {
                withFrameNanos { }
                snapshotFlow { pager.isScrollInProgress }.first { !it }
                if (model.index == index && model.queue == list) model.swipeTo(pager.settledPage)
            }
        }
    }
    return pager
}

@Composable
internal fun TrackCaption(
    pager: PagerState, model: PlayerModel, modifier: Modifier = Modifier, center: Boolean = false,
    content: @Composable (Song, Boolean) -> Unit
) {
    val current = pager.currentPage
    val items = model.queue
    val sign = if (LocalLayoutDirection.current == LayoutDirection.Rtl) -1f else 1f
    val alignment = if (center) Alignment.Center else Alignment.CenterStart
    // Keep long titles away from the neighbouring button, but allow ink
    // above and below the baseline while changing tracks.
    Box(modifier.drawWithContent {
        val room = size.height * .2f
        clipRect(top = -room, bottom = size.height + room) { this@drawWithContent.drawContent() }
    }, contentAlignment = alignment) {
        for (i in maxOf(0, current - 1)..minOf(items.lastIndex, current + 1)) key(i) {
            val distance = { pager.getOffsetDistanceInPages(i).coerceIn(-1f, 1f) }
            Box(Modifier.fillMaxWidth().then(if (i == current) Modifier else Modifier.clearAndSetSemantics { })
                .graphicsLayer {
                    val delta = distance()
                    val progress = abs(delta)
                    translationX = sign * size.width * delta * if (center) .31f else .16f
                    translationY = size.height * delta * if (center) 0f else .16f
                    val t = ((progress - .28f) / .44f).coerceIn(0f, 1f)
                    alpha = 1f - t * t * (3f - 2f * t)
                    scaleX = 1f - .1f * progress
                    scaleY = scaleX
                }.pageCurl(distance), contentAlignment = alignment) {
                TrackChange(items[i], direction = model.direction) { song -> content(song, i == model.index && song.id == model.current?.id) }
            }
        }
    }
}

// Reconcile small decoder ticks smoothly. Seeks, pauses and source changes
// take effect in the same frame. No visual clock runs while playback stalls.
@Composable
internal fun rememberPlayhead(model: PlayerModel, active: Boolean): State<Float> {
    val duration = model.duration.coerceAtLeast(1).toFloat()
    val scale = rememberCoroutineScope().coroutineContext[MotionDurationScale]
    val enabled = active && model.rendering && (scale?.scaleFactor ?: 1f) > 0f
    // At release scrub.value disappears in the same snapshot as the seek.
    // Rebase now, so there is no frame drawn at the stale decoder position.
    val position = remember(model.current?.id, model.seekRevision) { Animatable(model.position.toFloat()) }
    val mix by Studio.settings.collectAsState()
    val speed = mix[2] / 100f
    // Observe decoder ticks inside the clock so the pager, captions and
    // buttons aren't recomposed every time Media3 reports a new position.
    LaunchedEffect(model, position, duration, enabled, speed) {
        snapshotFlow { model.position }.collectLatest { ms ->
            val anchor = ms.toFloat()
            if (!enabled || abs(anchor - position.value) > 600f) {
                position.snapTo(anchor.coerceIn(0f, duration))
            }
            if (enabled) {
                val target = (anchor + 350f * speed).coerceIn(0f, duration)
                position.animateTo(target, tween(350, easing = LinearEasing))
            }
        }
    }
    return position.asState()
}
