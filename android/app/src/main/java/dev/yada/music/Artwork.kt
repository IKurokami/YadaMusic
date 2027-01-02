@file:OptIn(ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import androidx.compose.animation.core.*
import androidx.compose.foundation.*
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.pager.*
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.runtime.saveable.rememberSaveable
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.drawWithCache
import androidx.compose.ui.graphics.drawscope.translate
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.graphics.*
import androidx.compose.ui.semantics.contentDescription
import androidx.compose.ui.semantics.semantics
import androidx.compose.ui.unit.IntOffset
import androidx.compose.ui.unit.IntSize
import androidx.compose.ui.unit.dp
import kotlin.math.*
import kotlin.random.Random

// The same visual identity is used for an untagged song at every size.
// A single path per ridge is cached. Only the sun and its reflection drift.
@Composable
internal fun Horizon(song: Song, modifier: Modifier, frame: PlaybackMotion? = null) {
    val seed = song.title.hashCode()
    val hue = song.hue()
    // Rasterize a static thumbnail once. Retain the high resolution drawing
    // commands for an animated deck or a large portrait.
    val picture = if (frame == null) modifier.graphicsLayer {
        if (size.maxDimension <= 192.dp.toPx()) compositingStrategy = CompositingStrategy.Offscreen
    } else modifier
    Spacer(picture.drawWithCache {
        val random = Random(seed)
        val w = size.width
        val h = size.height
        fun color(delta: Float, saturation: Float, brightness: Float) =
            Color.hsv((hue + delta + 360f) % 360f, saturation, brightness)
        val sun = Offset(w * (.33f + random.nextFloat() * .34f), h * .41f)
        val sky = Brush.verticalGradient(0f to color(-48f, .68f, .47f),
            .42f to color(0f, .63f, .97f), .69f to color(65f, .48f, 1f), 1f to color(-25f, .66f, .24f))
        val haze = Brush.radialGradient(listOf(Color(0x9CFFDEAA), Color.Transparent), sun, w * .5f)
        val orb = Brush.verticalGradient(listOf(Color(0xFFFFFADA), color(64f, .55f, 1f)),
            sun.y - .20f * w, sun.y + .21f * w)
        val ridges = List(4) { i ->
            val y = h * (.45f + .073f * i)
            val phase = random.nextFloat() * 6f
            val path = Path().apply {
                moveTo(0f, h)
                for (x in 0..120) {
                    val u = x / 120f
                    val rise = .046f * sin(u * 8 + phase) + .025f * sin(u * 16 + phase) +
                        .006f * sin(55 * u) + .006f * random.nextFloat()
                    lineTo(w * u, y + h * rise)
                }
                lineTo(w, h)
                close()
            }
            path to Brush.verticalGradient(listOf(color(-12f * i, .45f + .1f * i, .85f - .18f * i),
                color(38f - 12f * i, .45f, .94f - .16f * i)), y - .05f*h, y + .16f*h)
        }
        val stars = List(66) { Offset(random.nextFloat()*w, random.nextFloat()*.37f*h) }
        // Three point batches replace 66 individual draw calls per cover.
        val constellations = List(3) { group -> stars.filterIndexed { i, _ -> i % 3 == group } }
        val lake = Brush.verticalGradient(listOf(color(22f, .50f, .81f), color(-40f, .68f, .25f)),
            .75f * h, h)
        val glints = List(38) { i ->
            Offset((random.nextFloat() - .5f) * w * (.03f + i * .004f), (.753f + .006f*i) * h)
        }
        val glintLines = glints.flatMapIndexed { i, vector ->
            val start = vector + Offset(sun.x - .04f*w, 0f)
            listOf(start, start + Offset(w*(.06f + (i%5)*.011f), 0f))
        }
        val glintBrush = Brush.verticalGradient(
            listOf(Color(0xFFFFEDB7).copy(.84f), Color(0xFFFFEDB7).copy(.10f)),
            startY = .753f * h, endY = .975f * h)
        onDrawBehind {
            val drift = sin((frame?.angle ?: 0f) * .0174533f) * w * .06f
            drawRect(sky)
            drawRect(haze)
            constellations.forEachIndexed { i, points ->
                drawPoints(points, PointMode.Points, Color.White.copy(.6f),
                    w * (.0016f + .0012f * i), StrokeCap.Round)
            }
            drawCircle(orb, .19f*w, sun + Offset(drift, 0f))
            ridges.forEach { (path, brush) -> drawPath(path, brush) }
            drawRect(lake, topLeft = Offset(0f, .75f*h))
            translate(left = drift) {
                drawPoints(glintLines, PointMode.Lines, glintBrush, h * .0025f, StrokeCap.Round)
            }
        }
    })
}

// Fade the image itself so that artwork, the moving wash and controls meet
// without a solid scrim or a visible edge, even on Android 8.
private fun Modifier.dissolve(strength: () -> Float, offset: () -> Float) =
    graphicsLayer { compositingStrategy = CompositingStrategy.Offscreen }.drawWithCache {
        val vertical = Brush.verticalGradient(0f to Color.Black, .16f to Color.Transparent,
            .61f to Color.Transparent, .86f to Color.Black.copy(.48f), 1f to Color.Black)
        val left = Brush.horizontalGradient(listOf(Color.Black, Color.Transparent), endX = size.width * .8f)
        val right = Brush.horizontalGradient(listOf(Color.Transparent, Color.Black), startX = size.width * .2f)
        onDrawWithContent {
            drawContent()
            drawRect(vertical, alpha = strength().coerceIn(0f, 1f), blendMode = BlendMode.DstOut)
            val slide = offset()
            if (slide != 0f) drawRect(if (slide > 0) right else left,
                alpha = (abs(slide) * 6f).coerceAtMost(1f), blendMode = BlendMode.DstOut)
        }
    }

@Composable
internal fun AlbumDeck(model: PlayerModel, modifier: Modifier, frame: PlaybackMotion, split: Boolean, pager: PagerState) {
    val queue = model.queue
    if (queue.isEmpty()) return
    val index = model.index.coerceIn(queue.indices)
    LaunchedEffect(pager, frame, index) {
        try {
            snapshotFlow { pager.currentPage - index + pager.currentPageOffsetFraction }
                .collect { frame.drift = -it.coerceIn(-1f, 1f) }
        } finally { frame.drift = 0f }
    }
    val spatial = MaterialTheme.motionScheme.defaultSpatialSpec<Float>()
    var framed by rememberSaveable { mutableStateOf(false) }
    val expansion = LocalExpansion.current
    val bleed by animateFloatAsState(if (framed || split) 0f else 1f, tween(460), label = "Bleed")
    val play by animateFloatAsState(if (model.playing) 1f else 0f, spatial, label = "Depth")
    BoxWithConstraints(Modifier.fillMaxSize(), contentAlignment = Alignment.Center) {
        val side = minOf(maxWidth, maxHeight, 540.dp)
        val deckWidth = if (split) side else minOf(maxWidth, 540.dp)
        val ratio = if (deckWidth.value > 0) side / deckWidth else 1f
        // Put pressure around the pager, outside both its clip and the
        // recorded endpoint. A vertical drag takes over from the soft press.
        HorizontalPager(pager, Modifier.grip(.028f).then(modifier).size(deckWidth, side), beyondViewportPageCount = LocalMotionBudget.current.neighbours,
            flingBehavior = momentumPager(pager, 5),
            pageSpacing = 0.dp, verticalAlignment = Alignment.CenterVertically) { page ->
            val item = queue.getOrNull(page) ?: return@HorizontalPager
            val sleeve = rememberSleeve(item)
            val offset = { (pager.currentPage - page + pager.currentPageOffsetFraction).coerceIn(-1f, 1f) }
            val active = if (page == index) frame else null
            val image = sleeve?.bitmap
            val visible by animateFloatAsState(if (image != null) 1f else 0f, tween(540), label = "Picture")
            val fallback by remember(image) { derivedStateOf { image == null || visible < 1f } }
            Box(Modifier.fillMaxSize().pageCurl(offset).graphicsLayer {
                val slide = abs(offset())
                val f = if (android.os.Build.VERSION.SDK_INT >= 33) 1f else expansion.fraction
                val edge = bleed * f
                val zoom = 1f - (.13f - .085f * play) * (1f - edge) - slide * .095f
                scaleX = zoom * (1f - f * (1f - ratio) * (1f - edge))
                scaleY = zoom
                alpha = 1f - .78f * slide
                shape = RoundedCornerShape((.22f * (1f - f) + .063f * f * (1f - edge)).coerceAtLeast(0f) * size.width)
                clip = true
                shadowElevation = if (image?.hasAlpha() == true) 0f else 12.dp.toPx() * (1f - edge) * f
            }.dissolve({ if (android.os.Build.VERSION.SDK_INT >= 33) bleed else bleed * expansion.fraction }, offset)
                .clickable(enabled = !split, onClickLabel = if (framed) "Hòa ảnh vào nền" else "Xem trọn bìa") {
                    framed = !framed
                }) {
                if (fallback) Horizon(item, Modifier.fillMaxSize(), active)
                if (image != null) {
                    val bitmap = remember(image) { image.asImageBitmap() }
                    Canvas(Modifier.fillMaxSize().semantics { contentDescription = "Bìa ${item.title}" }.graphicsLayer {
                        val phase = (active?.angle ?: 0f) * .0174533f
                        val pan = bleed * play
                        scaleX = 1f + pan * (.105f + .035f * cos(phase)) + .09f * abs(offset()) +
                            .036f * (active?.bass ?: 0f)
                        scaleY = scaleX
                        translationX = size.width * (pan * .033f * sin(phase) + offset() * .04f)
                        translationY = size.height * pan * .028f * cos(phase)
                        alpha = visible
                    }) {
                        // Interpolate from a contained image to an edge-to-edge crop.
                        // Counter the changing deck aspect so artwork never stretches.
                        val aspect = bitmap.width.toFloat() / bitmap.height
                        val fitX = minOf(1f, aspect)
                        val fitY = minOf(1f, 1f / aspect)
                        val crop = maxOf(size.width / bitmap.width, size.height / bitmap.height)
                        val w = (size.width * fitX * (1f - bleed) + bitmap.width * crop * bleed).roundToInt()
                        val h = (size.height * fitY * (1f - bleed) + bitmap.height * crop * bleed).roundToInt()
                        drawImage(bitmap, dstOffset = IntOffset((size.width.toInt() - w) / 2, (size.height.toInt() - h) / 2),
                            dstSize = IntSize(w.coerceAtLeast(1), h.coerceAtLeast(1)))
                    }
                }
            }
        }
    }
}
