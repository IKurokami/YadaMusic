@file:OptIn(ExperimentalMaterial3Api::class, ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import androidx.activity.compose.PredictiveBackHandler
import androidx.compose.animation.*
import androidx.compose.animation.core.*
import androidx.compose.foundation.*
import androidx.compose.foundation.pager.HorizontalPager
import androidx.compose.foundation.pager.PagerState
import kotlinx.coroutines.flow.conflate
import androidx.compose.foundation.interaction.collectIsDraggedAsState
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.*
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.automirrored.rounded.QueueMusic
import androidx.compose.material.icons.rounded.*
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.MotionDurationScale
import androidx.compose.ui.draw.clip
import androidx.compose.ui.graphics.Brush
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.TransformOrigin
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.ui.graphics.lerp
import androidx.compose.ui.graphics.luminance
import androidx.compose.ui.semantics.contentDescription
import androidx.compose.ui.semantics.semantics
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.dp
import androidx.media3.common.Player
import kotlinx.coroutines.delay

internal fun time(ms: Long): String {
    val seconds = ms.coerceAtLeast(0L) / 1000L
    val remainder = seconds % 60
    return if (remainder < 10) "${seconds / 60}:0$remainder" else "${seconds / 60}:$remainder"
}

@Composable
internal fun PlayIcon(playing: Boolean, modifier: Modifier = Modifier) {
    val motion = MaterialTheme.motionScheme
    AnimatedContent(
        playing,
        label = "Play state",
        contentAlignment = Alignment.Center,
        transitionSpec = {
            (scaleIn(motion.fastSpatialSpec(), 0.38f) + fadeIn(tween(140, 45))) togetherWith
                (scaleOut(tween(100), 0.55f) + fadeOut(tween(95)))
        }
    ) {
        if (it) Icon(Icons.Rounded.Pause, "Tạm dừng", modifier)
        else Icon(Icons.Rounded.PlayArrow, "Phát", modifier)
    }
}

@Composable
internal fun MiniPlayer(model: PlayerModel, modifier: Modifier, dock: MotionGroup) {
    val moving = model.rendering && motionEnabled() && !model.navigation.full
    val queue = model.queue
    val index = model.index
    val pager = rememberTrackPager(model)
    val motion = MaterialTheme.motionScheme
    val playhead = rememberPlayhead(model, !model.navigation.full)
    CompositionLocalProvider(LocalContentColor provides MaterialTheme.colorScheme.onSurface) {
        Box(Modifier.fillMaxWidth().playerDrag(model.navigation).padding(horizontal = 8.dp, vertical = 3.dp)
            .background(MaterialTheme.colorScheme.surfaceContainerHighest, RoundedCornerShape(20.dp))) {
            Row(Modifier.fillMaxWidth().padding(end = 5.dp, bottom = 4.dp),
                verticalAlignment = Alignment.CenterVertically) {
                HorizontalPager(pager, Modifier.weight(1f).motionLayer(rememberMotionNode(dock, 0, 0f)),
                    flingBehavior = momentumPager(pager, 5), key = { it }) { page ->
                    val track = queue.getOrNull(page) ?: return@HorizontalPager
                    Row(Modifier.fillMaxWidth().pageCurl { pager.getOffsetDistanceInPages(page) }.clickable(onClickLabel = "Mở trình phát") {
                        model.navigation.full = true
                    }.padding(start = 7.dp, end = 8.dp, top = 6.dp, bottom = 3.dp),
                        verticalAlignment = Alignment.CenterVertically) {
                        Cover(track, Modifier.size(42.dp), contentLayer = if (page == index) modifier else Modifier)
                        TrackChange(track, Modifier.weight(1f).padding(start = 10.dp), direction = model.direction) {
                            SongInfo(it, Modifier.fillMaxWidth(), shared = page == index && it.id == track.id)
                        }
                    }
                }
                val playShape by animateDpAsState(if (model.playing) 14.dp else 24.dp,
                    motion.fastSpatialSpec(), label = "Mini play shape")
                FilledIconButton(model::toggle, Modifier.motionBody(dock, 1, .23f), shape = RoundedCornerShape(playShape),
                    colors = IconButtonDefaults.filledIconButtonColors(
                        containerColor = MaterialTheme.colorScheme.secondary,
                        contentColor = MaterialTheme.colorScheme.onSecondary
                    )) { PlayIcon(model.playing) }
                IconButton(model::next, Modifier.motionBody(dock, 2, .18f, model.canNext()), enabled = model.canNext()) {
                    Icon(Icons.Rounded.SkipNext, "Bài tiếp theo")
                }
            }
            PlaybackRail(model, playhead, moving, MaterialTheme.colorScheme.primary,
                MaterialTheme.colorScheme.onSurface.copy(.14f),
                Modifier.align(Alignment.BottomCenter).padding(horizontal = 15.dp)
                    .fillMaxWidth().height(6.dp))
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
    val pager = rememberTrackPager(model)
    val frame = rememberPlaybackMotion(model.rendering && !nav.lyrics && nav.panel == null && nav.full)
    val motion = MaterialTheme.motionScheme
    val expansion = LocalExpansion.current
    val colors = MaterialTheme.colorScheme

    val lyrics = rememberBackMotion(nav.lyrics, false, nav.full && nav.lyrics && nav.panel == null, "Lyrics") {
        nav.lyrics = it
    }
    val canCollapse = nav.full && !nav.lyrics && nav.panel == null
    val animateBack = motionEnabled()
    PredictiveBackHandler(canCollapse) { events ->
        try {
            events.conflate().collect { event ->
                if (animateBack) expansion.followBack(expansion.back.follow(event))
            }
            nav.full = false
        } finally {
            expansion.endBack()
        }
    }

    Box(Modifier.fillMaxSize().edgeContact(expansion.back, canCollapse && animateBack)) {
        Box(Modifier.fillMaxSize().graphicsLayer {
            val t = (expansion.fraction / .42f).coerceIn(0f, 1f)
            alpha = t * t * (3f - 2f * t)
        }.background(colors.surface)) {
            PlayerLight(song, sleeve, frame, model.playing)
            Spacer(
                Modifier.fillMaxSize().background(
                    Brush.verticalGradient(
                        0f to colors.surface.copy(0.68f),
                        0.28f to colors.surface.copy(0.14f),
                        0.68f to colors.surface.copy(if (nav.lyrics) 0.80f else 0.58f),
                        1f to colors.surface.copy(0.86f)
                    )
                )
            )
        }

        Column(
            Modifier.fillMaxSize().windowInsetsPadding(WindowInsets.safeDrawing)
                .then(if (nav.lyrics) Modifier else Modifier.playerDrag(nav))
        ) {
            Row(
                Modifier.fillMaxWidth().playerChrome(top = true)
                    .then(if (nav.lyrics) Modifier.playerDrag(nav) else Modifier)
                    .padding(horizontal = 12.dp, vertical = 6.dp),
                verticalAlignment = Alignment.CenterVertically
            ) {
                FilledTonalIconButton(
                    onClick = { nav.full = false },
                    modifier = Modifier.pressMotion(.2f),
                    colors = IconButtonDefaults.filledTonalIconButtonColors(
                        containerColor = colors.surface.copy(alpha = 0.36f)
                    )
                ) { Icon(Icons.Rounded.KeyboardArrowDown, "Thu gọn") }
                Column(Modifier.weight(1f).padding(horizontal = 8.dp), horizontalAlignment = Alignment.CenterHorizontally) {
                    Crossfade(nav.lyrics, label = "Player mode") {
                        Text(
                            if (it) "Lời bài hát" else "Đang phát",
                            style = MaterialTheme.typography.titleMedium,
                            fontWeight = FontWeight.Bold
                        )
                    }
                    TrackCaption(pager, model, Modifier.fillMaxWidth(), center = true) { track, _ ->
                        Text(
                            track.album,
                            style = MaterialTheme.typography.labelMedium,
                            maxLines = 1,
                            overflow = TextOverflow.Ellipsis,
                            color = colors.onSurfaceVariant
                        )
                    }
                }
                FilledTonalIconButton(
                    onClick = { nav.actions(song) },
                    modifier = Modifier.pressMotion(.2f),
                    colors = IconButtonDefaults.filledTonalIconButtonColors(
                        containerColor = colors.surface.copy(alpha = 0.36f)
                    )
                ) { Icon(Icons.Rounded.MoreVert, "Tùy chọn") }
            }

            BoxWithConstraints(Modifier.fillMaxWidth().weight(1f), contentAlignment = Alignment.Center) {
                val split = maxWidth >= 550.dp && maxWidth > maxHeight
                val artwork: @Composable () -> Unit = {
                    lyrics.AnimatedContent(
                        modifier = Modifier.fillMaxSize(),
                        contentAlignment = Alignment.Center,
                        transitionSpec = {
                            (fadeIn(tween(240, 80)) + scaleIn(motion.defaultSpatialSpec(), 0.88f)) togetherWith
                                (fadeOut(tween(190)) + scaleOut(tween(190), 1.1f))
                        }
                    ) { showLyrics ->
                        if (showLyrics) Box(Modifier.fillMaxSize().playerChrome().padding(horizontal = 22.dp)) {
                            Lyrics(model, pickLyrics)
                        } else AlbumDeck(model, modifier, frame, split, pager)
                    }
                }
                if (split) Row(Modifier.fillMaxSize(), verticalAlignment = Alignment.CenterVertically) {
                    Box(Modifier.weight(0.92f).fillMaxHeight().padding(end = 18.dp), Alignment.Center) { artwork() }
                    Column(
                        Modifier.weight(1f).padding(end = 24.dp).verticalScroll(rememberScrollState())
                    ) { Controls(model, song, frame, pager) }
                } else {
                    Column(
                        Modifier.widthIn(max = 530.dp).fillMaxSize(),
                        horizontalAlignment = Alignment.CenterHorizontally
                    ) {
                        Box(Modifier.weight(1f).fillMaxWidth(), Alignment.Center) { artwork() }
                        Column(
                            Modifier.heightIn(max = this@BoxWithConstraints.maxHeight * 0.78f)
                                .padding(horizontal = 22.dp)
                                .verticalScroll(rememberScrollState())
                        ) { Controls(model, song, frame, pager) }
                    }
                }
            }
        }
    }
}

@Composable
private fun Controls(model: PlayerModel, song: Song, frame: PlaybackMotion, pager: PagerState) {
    val nav = model.navigation
    val liked = song.id in model.favorites
    val colors = MaterialTheme.colorScheme
    val motion = MaterialTheme.motionScheme
    val tint = rememberSleeve(song)?.accent?.let { Color(it) } ?: colors.primary
    val dark = colors.surface.luminance() < 0.45f
    val accent by animateColorAsState(
        lerp(tint, if (dark) Color(0xFFFFE1A0) else Color(0xFF3E2C05), 0.42f),
        tween(560),
        label = "Album controls"
    )
    val playContainer by animateColorAsState(
        if (model.playing) colors.secondary else accent,
        tween(320),
        label = "Play tint"
    )
    val playContent = if (model.playing) colors.onSecondary else (if (dark) Color(0xFF1A140A) else Color.White)
    val tonal = IconButtonDefaults.filledTonalIconButtonColors(
        containerColor = accent.copy(alpha = 0.22f),
        contentColor = colors.onSurface
    )

    Row(Modifier.fillMaxWidth(), verticalAlignment = Alignment.CenterVertically) {
        val title = if (android.os.Build.VERSION.SDK_INT >= 33) Modifier else Modifier.playerChrome()
        TrackCaption(pager, model, Modifier.weight(1f).then(title)) { track, active ->
            Column {
                Text(
                    track.title,
                    modifier = if (active) Modifier.flight("title:player")
                        .basicMarquee(iterations = 2, initialDelayMillis = 1450) else Modifier,
                    style = MaterialTheme.typography.headlineMedium,
                    fontWeight = FontWeight.ExtraBold,
                    maxLines = 1,
                    overflow = TextOverflow.Ellipsis
                )
                Text(
                    track.artist,
                    modifier = if (active) Modifier.flight("title:playerArtist") else Modifier,
                    style = MaterialTheme.typography.titleMedium,
                    color = colors.onSurfaceVariant,
                    maxLines = 1,
                    overflow = TextOverflow.Ellipsis
                )
            }
        }
        IconToggleButton(liked, { model.toggleFavorite(song) }, Modifier.playerChrome(besideTitle = true).pressMotion(.18f)) {
            AnimatedContent(
                liked,
                label = "Liked",
                transitionSpec = {
                    (scaleIn(motion.fastSpatialSpec(), 0.25f) + fadeIn(tween(120))) togetherWith
                        (scaleOut(tween(100), 0.55f) + fadeOut(tween(80)))
                }
            ) {
                if (it) Icon(Icons.Rounded.Favorite, "Bỏ yêu thích", tint = accent)
                else Icon(Icons.Rounded.FavoriteBorder, "Yêu thích", tint = accent)
            }
        }
    }

    Column(Modifier.fillMaxWidth().transportChrome()) {
        key(song.id) { Timeline(model, frame, accent) }

        val controls = rememberMotionGroup(gap = 4f, horizontal = false)
        val transportRow = rememberMotionNode(controls, 0, 0f)
        val toolsRow = rememberMotionNode(controls, 1, 0f)
        var previousSong by remember { mutableStateOf(song.id) }
        LaunchedEffect(song.id) {
            if (previousSong != song.id) transportRow.strike(.78f, 55f)
            previousSong = song.id
        }
        val transport = rememberMotionGroup(gap = 6f, parent = transportRow)
        val tools = rememberMotionGroup(parent = toolsRow)
        val radius by animateDpAsState(
            if (model.playing) 28.dp else 44.dp,
            MaterialTheme.motionScheme.defaultSpatialSpec(),
            label = "Play shape"
        )
        val weight by animateFloatAsState(
            if (model.playing) 1.56f else 1.24f,
            MaterialTheme.motionScheme.defaultSpatialSpec(),
            label = "Play width"
        )
        Row(
            Modifier.fillMaxWidth().motionLayer(transportRow).padding(vertical = 9.dp),
            horizontalArrangement = Arrangement.spacedBy(6.dp),
            verticalAlignment = Alignment.CenterVertically
        ) {
            FilledTonalIconButton(
                model::previous,
                Modifier.weight(1f).height(68.dp).motionBody(transport, 0, .18f),
                colors = tonal,
                shape = RoundedCornerShape(34.dp, 14.dp, 14.dp, 34.dp)
            ) { Icon(Icons.Rounded.SkipPrevious, "Bài trước", Modifier.size(32.dp)) }

            FilledIconButton(
                model::toggle,
                shapes = IconButtonDefaults.shapes(
                    shape = RoundedCornerShape(radius),
                    pressedShape = RoundedCornerShape(18.dp)
                ),
                colors = IconButtonDefaults.filledIconButtonColors(
                    containerColor = playContainer,
                    contentColor = playContent
                ),
                modifier = Modifier.weight(weight).height(80.dp).motionBody(transport, 1, .225f).clip(RoundedCornerShape(radius))
            ) { PlayIcon(model.playing, Modifier.size(40.dp)) }

            FilledTonalIconButton(
                model::next,
                Modifier.weight(1f).height(68.dp).motionBody(transport, 2, .18f, model.canNext()),
                enabled = model.canNext(),
                colors = tonal,
                shape = RoundedCornerShape(14.dp, 34.dp, 34.dp, 14.dp)
            ) { Icon(Icons.Rounded.SkipNext, "Bài tiếp theo", Modifier.size(32.dp)) }
        }

        Box(Modifier.fillMaxWidth().motionLayer(toolsRow).padding(bottom = 6.dp)
            .background(colors.surface.copy(alpha = .42f), RoundedCornerShape(24.dp))) {
            Row(
                Modifier.fillMaxWidth().padding(horizontal = 6.dp, vertical = 4.dp),
                horizontalArrangement = Arrangement.SpaceEvenly,
                verticalAlignment = Alignment.CenterVertically
            ) {
                val repeat = model.repeat
                val repeatTint by animateColorAsState(
                    if (repeat == Player.REPEAT_MODE_OFF) colors.onSurfaceVariant else accent,
                    label = "Repeat color"
                )
                IconButton(model::cycleRepeat, Modifier.motionBody(tools, 0)) {
                    Icon(
                        if (repeat == Player.REPEAT_MODE_ONE) Icons.Rounded.RepeatOne else Icons.Rounded.Repeat,
                        when (repeat) {
                            Player.REPEAT_MODE_OFF -> "Bật lặp tất cả"
                            Player.REPEAT_MODE_ALL -> "Lặp một bài"
                            else -> "Tắt lặp"
                        },
                        tint = repeatTint
                    )
                }
                IconToggleButton(nav.lyrics, { nav.lyrics = it }, Modifier.motionBody(tools, 1)) {
                    Icon(
                        Icons.Rounded.Lyrics,
                        "Lời bài hát",
                        tint = if (nav.lyrics) accent else colors.onSurfaceVariant
                    )
                }
                IconButton({
                    nav.full = false
                    nav.tab = 4
                }, Modifier.motionBody(tools, 2)) { Icon(Icons.Rounded.Tune, "Remix Studio", tint = colors.onSurfaceVariant) }
                if (song.isOnline) {
                    IconButton({
                        nav.full = false
                        model.openEntry(Entry(song.videoId, song.title, song.artist, song.artUrl, video = true))
                    }, Modifier.motionBody(tools, 3)) { Icon(Icons.Rounded.Radio, "Radio theo bài", tint = colors.onSurfaceVariant) }
                }
                IconButton({ nav.panel = Panel.Queue }, Modifier.motionBody(tools, if (song.isOnline) 4 else 3)) {
                    Icon(Icons.AutoMirrored.Rounded.QueueMusic, "Hàng đợi", tint = colors.onSurfaceVariant)
                }
            }
        }
    }
}

@Composable
private fun Timeline(model: PlayerModel, frame: PlaybackMotion, accent: Color) {
    val colors = MaterialTheme.colorScheme
    val scrub = remember { mutableStateOf<Float?>(null) }
    val seeking by remember { derivedStateOf { scrub.value != null } }
    val length = model.duration.coerceAtLeast(1).toFloat()
    val playhead = rememberPlayhead(model, !seeking)
    val elapsed by remember(playhead, length) {
        derivedStateOf { (scrub.value ?: playhead.value).coerceIn(0f, length).toLong() / 1000L }
    }
    val remaining by remember(playhead, length) {
        derivedStateOf { (length - (scrub.value ?: playhead.value)).coerceAtLeast(0f).toLong() / 1000L }
    }
    PlaybackRail(model, playhead, model.rendering && motionEnabled(), accent,
        colors.onSurface.copy(.18f), Modifier.fillMaxWidth().height(48.dp), scrub)
    val mix by Studio.settings.collectAsState()
    Box(Modifier.fillMaxWidth(), contentAlignment = Alignment.Center) {
        Text(time(elapsed * 1000L), Modifier.align(Alignment.CenterStart), style = MaterialTheme.typography.labelMedium)
        Crossfade(seeking, label = "Scrubbing") { held ->
            if (held) Text(
                "−" + time(remaining * 1000L),
                color = accent,
                style = MaterialTheme.typography.labelLarge,
                fontWeight = FontWeight.Bold
            ) else if (remember(frame) { derivedStateOf { frame.level > .01f } }.value) {
                Spectrum(frame, accent, Modifier.size(92.dp, 16.dp))
            } else {
                Surface(
                    shape = CircleShape,
                    color = colors.surface.copy(alpha = 0.35f)
                ) {
                    Text(
                        "%.2f× · %s".format(mix[2] / 100f, if (model.current?.isOnline == true) "YTM" else "Trên máy"),
                        Modifier.padding(horizontal = 10.dp, vertical = 2.dp),
                        style = MaterialTheme.typography.labelSmall,
                        color = colors.onSurfaceVariant
                    )
                }
            }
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
        val pad = if (lines.isEmpty()) 0.dp else maxHeight * 0.36f
        LazyColumn(
            Modifier.fillMaxSize().fadingEdges(state, minOf(68.dp, maxHeight * 0.21f)),
            state,
            contentPadding = PaddingValues(top = pad, bottom = pad),
            horizontalAlignment = Alignment.CenterHorizontally,
            verticalArrangement = if (lines.isEmpty()) Arrangement.Center else Arrangement.Top
        ) {
            if (lines.isEmpty()) item { Hint("Chọn tệp .lrc có mốc thời gian cho bài này.") }
            itemsIndexed(lines) { i, line ->
                val focus = i == active
                val motion = MaterialTheme.motionScheme
                val size by animateFloatAsState(if (focus) 1f else 0.86f, motion.defaultSpatialSpec(), label = "Lyric size")
                val color by animateColorAsState(
                    if (focus) MaterialTheme.colorScheme.primary
                    else MaterialTheme.colorScheme.onSurface.copy(if (i < active) 0.40f else 0.62f),
                    motion.defaultEffectsSpec(),
                    label = "Lyric focus"
                )
                Text(
                    line.text,
                    Modifier.fillMaxWidth().pressMotion(.04f).clickable { browsing = false; model.seek(line.time) }
                        .graphicsLayer {
                            transformOrigin = TransformOrigin(0f, 0.5f)
                            scaleX = size
                            scaleY = size
                        }.padding(vertical = 9.dp),
                    color = color,
                    style = MaterialTheme.typography.headlineSmall,
                    fontWeight = FontWeight.Bold
                )
            }
            item {
                FilledTonalButton(pick, Modifier.padding(vertical = 12.dp).pressMotion()) {
                    Text(if (lines.isEmpty()) "Chọn lời bài hát" else "Thay tệp lời")
                }
            }
        }
    }
}
