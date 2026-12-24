@file:OptIn(ExperimentalMaterial3Api::class, ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import androidx.compose.foundation.*
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.*
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.rounded.*
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.dp

import androidx.compose.animation.*
import androidx.compose.animation.core.*
import androidx.activity.compose.PredictiveBackHandler
import androidx.compose.foundation.interaction.collectIsDraggedAsState
import androidx.compose.ui.MotionDurationScale
import kotlinx.coroutines.delay
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.lerp
import androidx.compose.ui.graphics.luminance
import androidx.compose.ui.graphics.TransformOrigin
import androidx.compose.ui.semantics.contentDescription
import androidx.compose.ui.semantics.semantics
import androidx.compose.material.icons.automirrored.rounded.QueueMusic
import androidx.media3.common.Player

internal fun time(ms: Long) = "%d:%02d".format(ms / 60000, ms / 1000 % 60)

@Composable
internal fun PlayIcon(playing: Boolean, modifier: Modifier = Modifier) {
    val motion = MaterialTheme.motionScheme
    AnimatedContent(playing, label = "Play state", contentAlignment = Alignment.Center,
        transitionSpec = {
            (scaleIn(motion.fastSpatialSpec(), .38f) + fadeIn(tween(140, 45))) togetherWith
                (scaleOut(tween(100), .55f) + fadeOut(tween(95)))
        }) {
        if (it) Icon(Icons.Rounded.Pause, "Tạm dừng", modifier)
        else Icon(Icons.Rounded.PlayArrow, "Phát", modifier)
    }
}

@Composable
internal fun MiniPlayer(model: PlayerModel, song: Song, modifier: Modifier) {
    val moving = model.playing && motionEnabled()
    val amplitude by animateFloatAsState(if (moving) .65f else 0f,
        MaterialTheme.motionScheme.defaultEffectsSpec(), label = "Mini wave")
    Surface(Modifier.fillMaxWidth().playerDrag(model.navigation)
        .padding(start = 10.dp, end = 10.dp, top = 4.dp),
        shape = RoundedCornerShape(24.dp), color = MaterialTheme.colorScheme.secondaryContainer) {
        Column(Modifier.clickable { model.navigation.full = true }) {
            Row(Modifier.padding(start = 10.dp, end = 6.dp, top = 8.dp, bottom = 2.dp),
                verticalAlignment = Alignment.CenterVertically) {
                TrackChange(song, modifier.size(46.dp), true, model.direction) { Cover(it, Modifier.fillMaxSize()) }
                TrackChange(song, Modifier.weight(1f).padding(horizontal = 10.dp), direction = model.direction) {
                    SongInfo(it, Modifier.fillMaxWidth())
                }
                FilledIconButton(model::toggle) { PlayIcon(model.playing) }
                Action(Icons.Rounded.SkipNext, "Bài tiếp theo", model.canNext()) { model.next() }
            }
            LinearWavyProgressIndicator(
                progress = { model.position.toFloat() / model.duration.coerceAtLeast(1) },
                modifier = Modifier.padding(horizontal = 18.dp).fillMaxWidth().height(12.dp),
                amplitude = { amplitude },
                waveSpeed = if (moving) 18.dp else 0.dp,
                trackColor = MaterialTheme.colorScheme.onSecondaryContainer.copy(.15f)
            )
        }
    }
}

private fun PlayerModel.canNext() = index < queue.lastIndex || repeat == Player.REPEAT_MODE_ALL

@Composable
private fun motionEnabled() = (rememberCoroutineScope().coroutineContext[MotionDurationScale]?.scaleFactor ?: 1f) > 0f

@Composable
internal fun NowPlaying(model: PlayerModel, modifier: Modifier, pickLyrics: () -> Unit) {
    val song = model.current ?: return
    val nav = model.navigation
    val sleeve = rememberSleeve(song)
    val frame = rememberPlaybackMotion(model.rendering && !nav.lyrics && nav.panel == null && nav.full)
    val motion = MaterialTheme.motionScheme
    val expansion = LocalExpansion.current
    val colors = MaterialTheme.colorScheme
    PredictiveBackHandler(nav.full && !nav.lyrics && nav.panel == null) { events ->
        try {
            events.collect {
                expansion.dragging = true
                expansion.fraction = 1f - it.progress
            }
            nav.full = false
        } finally {
            expansion.dragging = false
        }
    }
    Box(Modifier.fillMaxSize()) {
        Box(Modifier.fillMaxSize().graphicsLayer { alpha = expansion.fraction }.background(colors.surface)) {
            PlayerLight(song, sleeve, frame, model.playing)
            Spacer(Modifier.fillMaxSize().background(androidx.compose.ui.graphics.Brush.verticalGradient(
                0f to colors.surface.copy(.68f), .30f to colors.surface.copy(.15f),
                .69f to colors.surface.copy(if (nav.lyrics) .78f else .57f), 1f to colors.surface.copy(.83f))))
        }
        Column(Modifier.fillMaxSize().windowInsetsPadding(WindowInsets.safeDrawing)
            .then(if (nav.lyrics) Modifier else Modifier.playerDrag(nav))) {
            Row(Modifier.fillMaxWidth().playerChrome(top = true)
                .then(if (nav.lyrics) Modifier.playerDrag(nav) else Modifier)
                .padding(horizontal = 10.dp, vertical = 4.dp),
                verticalAlignment = Alignment.CenterVertically) {
                Action(Icons.Rounded.KeyboardArrowDown, "Thu gọn") { nav.full = false }
                Column(Modifier.weight(1f), horizontalAlignment = Alignment.CenterHorizontally) {
                    Crossfade(nav.lyrics, label = "Player mode") {
                        Text(if (it) "Lời bài hát" else "Đang phát",
                            style = MaterialTheme.typography.titleMedium, fontWeight = FontWeight.Bold)
                    }
                    TrackChange(song.album, direction = model.direction) { album ->
                        if (album.isNotBlank()) Text(album, style = MaterialTheme.typography.labelMedium,
                            maxLines = 1, overflow = TextOverflow.Ellipsis)
                    }
                }
                Action(Icons.Rounded.MoreVert, "Tùy chọn") { nav.actions(song) }
            }
            BoxWithConstraints(Modifier.fillMaxWidth().weight(1f),
                contentAlignment = Alignment.Center) {
                val split = maxWidth >= 550.dp && maxWidth > maxHeight
                val artwork: @Composable () -> Unit = {
                    AnimatedContent(nav.lyrics, Modifier.fillMaxSize(), label = "Lyrics",
                        contentAlignment = Alignment.Center,
                        transitionSpec = {
                            (fadeIn(tween(240, 80)) + scaleIn(motion.defaultSpatialSpec(), .88f)) togetherWith
                                (fadeOut(tween(190)) + scaleOut(tween(190), 1.1f))
                        }) { showLyrics ->
                        if (showLyrics) Box(Modifier.fillMaxSize().playerChrome().padding(horizontal = 22.dp)) {
                            Lyrics(model, pickLyrics)
                        } else AlbumDeck(model, modifier, frame, split)
                    }
                }
                if (split) Row(Modifier.fillMaxSize(), verticalAlignment = Alignment.CenterVertically) {
                    Box(Modifier.weight(.9f).fillMaxHeight().padding(end = 18.dp), Alignment.Center) { artwork() }
                    Column(Modifier.weight(1f).playerChrome().padding(end = 24.dp).verticalScroll(rememberScrollState())) { Controls(model, song, frame) }
                } else {
                    Column(Modifier.widthIn(max = 530.dp).fillMaxSize(), horizontalAlignment = Alignment.CenterHorizontally) {
                        Box(Modifier.weight(1f).fillMaxWidth(), Alignment.Center) { artwork() }
                        Column(Modifier.heightIn(max = this@BoxWithConstraints.maxHeight * .77f).playerChrome().padding(horizontal = 24.dp).verticalScroll(rememberScrollState())) {
                            Controls(model, song, frame)
                        }
                    }
                }
            }
        }
    }
}

@Composable
private fun Controls(model: PlayerModel, song: Song, frame: PlaybackMotion) {
    val nav = model.navigation
    val liked = song.id in model.favorites
    val colors = MaterialTheme.colorScheme
    val motion = MaterialTheme.motionScheme
    val tint = rememberSleeve(song)?.accent?.let { Color(it) } ?: Color.hsv(song.hue(), .66f, .95f)
    val dark = colors.surface.luminance() < .4f
    val accent by animateColorAsState(lerp(tint, if (dark) Color.White else Color.Black,
        if (dark) .58f else .53f), tween(560), label = "Album controls")
    val tonal = IconButtonDefaults.filledTonalIconButtonColors(
        containerColor = accent.copy(alpha = .15f), contentColor = colors.onSurface)
    Row(Modifier.fillMaxWidth(), verticalAlignment = Alignment.CenterVertically) {
        TrackChange(song, Modifier.weight(1f), direction = model.direction) { track ->
            Column {
                Text(track.title, style = MaterialTheme.typography.headlineMedium, fontWeight = FontWeight.Bold,
                    maxLines = 2, overflow = TextOverflow.Ellipsis)
                Text(track.artist, style = MaterialTheme.typography.titleMedium, color = colors.onSurfaceVariant,
                    maxLines = 1, overflow = TextOverflow.Ellipsis)
            }
        }
        IconToggleButton(liked, { model.toggleFavorite(song) }) {
            AnimatedContent(liked, label = "Liked", transitionSpec = {
                (scaleIn(motion.fastSpatialSpec(), .25f) + fadeIn(tween(120))) togetherWith
                    (scaleOut(tween(100), .55f) + fadeOut(tween(80)))
            }) {
                if (it) Icon(Icons.Rounded.Favorite, "Bỏ yêu thích", tint = accent)
                else Icon(Icons.Rounded.FavoriteBorder, "Yêu thích", tint = accent)
            }
        }
    }
    key(song.id) { Timeline(model, frame, accent) }
    val radius by animateDpAsState(if (model.playing) 26.dp else 42.dp,
        MaterialTheme.motionScheme.defaultSpatialSpec(), label = "Play shape")
    val weight by animateFloatAsState(if (model.playing) 1.55f else 1.24f,
        MaterialTheme.motionScheme.defaultSpatialSpec(), label = "Play width")
    Row(Modifier.fillMaxWidth().padding(vertical = 16.dp), horizontalArrangement = Arrangement.Center,
        verticalAlignment = Alignment.CenterVertically) {
        FilledTonalIconButton(model::previous, Modifier.weight(1f).height(68.dp),
            colors = tonal, shape = RoundedCornerShape(36.dp, 12.dp, 12.dp, 36.dp)) {
            Icon(Icons.Rounded.SkipPrevious, "Bài trước", Modifier.size(32.dp))
        }
        Spacer(Modifier.width(6.dp))
        FilledIconButton(model::toggle,
            shapes = IconButtonDefaults.shapes(
                shape = RoundedCornerShape(radius),
                pressedShape = RoundedCornerShape(16.dp)),
            colors = IconButtonDefaults.filledIconButtonColors(containerColor = accent,
                contentColor = if (dark) Color.Black else Color.White),
            modifier = Modifier.weight(weight).height(84.dp)) {
            PlayIcon(model.playing, Modifier.size(44.dp))
        }
        Spacer(Modifier.width(6.dp))
        FilledTonalIconButton(model::next, Modifier.weight(1f).height(68.dp), enabled = model.canNext(),
            colors = tonal, shape = RoundedCornerShape(12.dp, 36.dp, 36.dp, 12.dp)) {
            Icon(Icons.Rounded.SkipNext, "Bài tiếp theo", Modifier.size(32.dp))
        }
    }
    Box(Modifier.fillMaxWidth().padding(bottom = 14.dp), Alignment.Center) {
        HorizontalFloatingToolbar(expanded = true, contentPadding = PaddingValues(horizontal = 8.dp)) {
            IconToggleButton(nav.lyrics, { nav.lyrics = it }) { Icon(Icons.Rounded.Lyrics, "Lời bài hát") }
            Action(Icons.Rounded.Tune, "Remix Studio") { nav.panel = Panel.Studio }
            val repeat = model.repeat
            val repeatTint by animateColorAsState(
                if (repeat == Player.REPEAT_MODE_OFF) colors.onSurfaceVariant else colors.primary,
                label = "Repeat color")
            IconButton(model::cycleRepeat) {
                AnimatedContent(repeat, transitionSpec = {
                    (scaleIn(motion.fastSpatialSpec(), .5f) + fadeIn(tween(140))) togetherWith
                        (scaleOut(tween(110), .6f) + fadeOut(tween(90)))
                }, label = "Repeat") { mode ->
                    Icon(if (mode == Player.REPEAT_MODE_ONE) Icons.Rounded.RepeatOne else Icons.Rounded.Repeat,
                        when (mode) {
                            Player.REPEAT_MODE_OFF -> "Bật lặp tất cả"
                            Player.REPEAT_MODE_ALL -> "Lặp một bài"
                            else -> "Tắt lặp"
                        }, tint = repeatTint)
                }
            }
            Action(Icons.AutoMirrored.Rounded.QueueMusic, "Hàng đợi") { nav.panel = Panel.Queue }
        }
    }
}

@Composable
private fun Timeline(model: PlayerModel, frame: PlaybackMotion, accent: Color) {
    val colors = MaterialTheme.colorScheme
    var scrub by remember { mutableStateOf<Float?>(null) }
    val length = model.duration.coerceAtLeast(1).toFloat()
    val progress = scrub ?: model.position.toFloat().coerceIn(0f, length)
    val timeline = remember(length) { SliderState(progress, trackRange = 0f..length) }
    timeline.value = progress
    val moving = model.playing && scrub == null && motionEnabled()
    val amplitude by animateFloatAsState(if (moving) 1f else 0f,
        MaterialTheme.motionScheme.defaultEffectsSpec(), label = "Scrub wave")
    Slider(state = timeline, onValueChange = { scrub = it },
        colors = SliderDefaults.colors(thumbColor = accent),
        track = {
            LinearWavyProgressIndicator(progress = { (timeline.value / length).coerceIn(0f, 1f) },
                modifier = Modifier.fillMaxWidth().height(18.dp), color = accent,
                trackColor = colors.onSurface.copy(.15f),
                amplitude = { amplitude }, wavelength = 25.dp, waveSpeed = if (moving) 24.dp else 0.dp)
        }, enabled = model.duration > 0,
        onValueChangeFinished = { scrub?.let { model.seek(it.toLong()) }; scrub = null },
        modifier = Modifier.fillMaxWidth().semantics { contentDescription = "Tua bài hát" })
    Box(Modifier.fillMaxWidth(), contentAlignment = Alignment.Center) {
        Text(time(progress.toLong()), Modifier.align(Alignment.CenterStart), style = MaterialTheme.typography.labelMedium)
        Crossfade(scrub != null, label = "Scrubbing") { seeking ->
            if (seeking) Text("−" + time((length - progress).toLong()),
                color = colors.primary, style = MaterialTheme.typography.labelLarge)
            else Spectrum(frame, colors.primary, Modifier.size(92.dp, 16.dp))
        }
        Text(time(model.duration), Modifier.align(Alignment.CenterEnd), style = MaterialTheme.typography.labelMedium)
    }
}

@Composable
private fun Lyrics(model: PlayerModel, pick: () -> Unit) {
    val lines = model.captions
    val state = rememberLazyListState()
    val active = lines.binarySearchBy(model.position) { it.time }.let { if (it >= 0) it else -it - 2 }
    val dragged by state.interactionSource.collectIsDraggedAsState()
    var browsing by remember(lines) { mutableStateOf(false) }
    LaunchedEffect(dragged) {
        if (dragged) browsing = true
        else if (browsing) {
            delay(3500)
            browsing = false
        }
    }
    LaunchedEffect(active, lines, browsing) {
        if (!browsing) state.animateScrollToItem(active.coerceAtLeast(0))
    }
    BoxWithConstraints(Modifier.fillMaxSize()) {
        val pad = if (lines.isEmpty()) 0.dp else maxHeight * .36f
        LazyColumn(Modifier.fillMaxSize().fadingEdges(state, minOf(68.dp, maxHeight * .21f)), state,
            contentPadding = PaddingValues(top = pad, bottom = pad),
            horizontalAlignment = Alignment.CenterHorizontally,
            verticalArrangement = if (lines.isEmpty()) Arrangement.Center else Arrangement.Top) {
            if (lines.isEmpty()) item { Hint("Chọn tệp .lrc có mốc thời gian cho bài này.") }
            itemsIndexed(lines) { i, line ->
                val focus = i == active
                val motion = MaterialTheme.motionScheme
                val size by animateFloatAsState(if (focus) 1f else .86f, motion.defaultSpatialSpec(), label = "Lyric size")
                val color by animateColorAsState(if (focus) MaterialTheme.colorScheme.primary
                    else MaterialTheme.colorScheme.onSurface.copy(if (i < active) .40f else .62f),
                    motion.defaultEffectsSpec(), label = "Lyric focus")
                Text(line.text, Modifier.fillMaxWidth().clickable { browsing = false; model.seek(line.time) }
                    .graphicsLayer {
                        transformOrigin = TransformOrigin(0f, .5f)
                        scaleX = size
                        scaleY = size
                    }.padding(vertical = 9.dp),
                    color = color, style = MaterialTheme.typography.headlineSmall, fontWeight = FontWeight.Bold)
            }
            item { FilledTonalButton(pick, Modifier.padding(vertical = 12.dp)) {
                Text(if (lines.isEmpty()) "Chọn lời bài hát" else "Thay tệp lời")
            } }
        }
    }
}
