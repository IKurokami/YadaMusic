@file:OptIn(ExperimentalMaterial3Api::class, ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import androidx.compose.animation.*
import androidx.compose.animation.core.tween
import androidx.compose.foundation.*
import androidx.compose.foundation.interaction.MutableInteractionSource
import androidx.compose.ui.semantics.contentDescription
import androidx.compose.ui.semantics.semantics
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.*
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.automirrored.rounded.ArrowForward
import androidx.compose.material.icons.rounded.*
import androidx.compose.material3.*
import androidx.compose.ui.input.nestedscroll.nestedScroll
import androidx.compose.material3.carousel.HorizontalMultiBrowseCarousel
import androidx.compose.material3.carousel.rememberCarouselState
import androidx.compose.runtime.*
import androidx.compose.runtime.saveable.rememberSaveable
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.graphics.Brush
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.asImageBitmap
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.ui.graphics.vector.ImageVector
import androidx.compose.ui.layout.ContentScale
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import kotlinx.coroutines.CancellationException
import java.util.Calendar

private fun greetingForHour(): String = when (Calendar.getInstance().get(Calendar.HOUR_OF_DAY)) {
    in 5..10 -> "Chào buổi sáng"
    in 11..13 -> "Chào buổi trưa"
    in 14..17 -> "Chào buổi chiều"
    else -> "Chào buổi tối"
}

@Composable
internal fun HomeScreen(model: PlayerModel) {
    val ytSession by YtBackend.session.state.collectAsState()
    var local by rememberSaveable { mutableStateOf(false) }
    Column(Modifier.fillMaxSize()) {
        BrowseHeader {
            Row(Modifier.fillMaxWidth().padding(start = 12.dp, end = 4.dp),
                verticalAlignment = Alignment.CenterVertically) {
                Text(greetingForHour(), Modifier.weight(1f), style = MaterialTheme.typography.titleLarge,
                    fontWeight = FontWeight.ExtraBold, letterSpacing = (-.6).sp,
                    maxLines = 1, overflow = TextOverflow.Ellipsis)
                SourceMenu(local) { local = it }
                IconButton({ model.navigation.panel = Panel.Settings },
                    Modifier.pressMotion(.1f).semantics { contentDescription = "Cài đặt và tài khoản" }) {
                    AccountAvatarBadge(ytSession.active, 32.dp)
                }
            }
        }
        val motion = MaterialTheme.motionScheme
        AnimatedContent(local, Modifier.weight(1f), label = "Home source", transitionSpec = {
            val sign = if (targetState) 1 else -1
            (slideInHorizontally(motion.defaultSpatialSpec()) { sign * it / 5 } + fadeIn()) togetherWith
                (slideOutHorizontally(motion.fastSpatialSpec()) { -sign * it / 6 } + fadeOut())
        }) { onDevice ->
            if (onDevice) DeviceHomeFeed(model)
            else key(ytSession.active?.profile) {
                OnlineHomeFeed(model, if (ytSession.signedIn) Topic.Home else Topic.New)
            }
        }
    }
}

@Composable
internal fun AccountAvatarBadge(account: YtAccountPublic?, size: androidx.compose.ui.unit.Dp = 30.dp) {
    val pic = account?.picture.orEmpty()
    val bitmap by key(pic) {
        produceState(Online.cached(pic)) {
            if (value == null && pic.isNotEmpty()) value = Online.image(pic)
        }
    }
    Box(
        Modifier.size(size).clip(CircleShape).background(MaterialTheme.colorScheme.primaryContainer),
        contentAlignment = Alignment.Center
    ) {
        if (bitmap != null) {
            Image(
                remember(bitmap) { bitmap!!.asImageBitmap() },
                null,
                Modifier.fillMaxSize(),
                contentScale = ContentScale.Crop
            )
        } else {
            Icon(
                if (account != null) Icons.Rounded.Person else Icons.Rounded.PersonOutline,
                null,
                Modifier.size(size * 0.6f),
                tint = MaterialTheme.colorScheme.onPrimaryContainer
            )
        }
    }
}

@Composable
private fun OnlineHomeFeed(
    model: PlayerModel,
    topic: Topic
) {
    val state = model.discover
    val request = remember(topic) { Request(topic) }
    var page by remember(request) { mutableStateOf(state.cached(request)) }
    var loading by remember(request) { mutableStateOf(page == null) }
    var errorMsg by remember(request) { mutableStateOf<String?>(null) }
    var refreshCount by remember(request) { mutableIntStateOf(0) }

    LaunchedEffect(request, refreshCount) {
        if (refreshCount == 0 && page != null) return@LaunchedEffect
        loading = true
        errorMsg = null
        try {
            page = state.load(request, null, refresh = refreshCount > 0)
        } catch (e: CancellationException) {
            throw e
        } catch (e: Exception) {
            errorMsg = "Chưa tải được nhạc. Hãy kiểm tra kết nối mạng."
        } finally {
            loading = false
        }
    }

    val shelves = remember(page) { page?.shelves.orEmpty().filter { it.items.isNotEmpty() } }
    val scroll = rememberLazyListState()
    var horizontalOnly by remember(request, refreshCount) { mutableStateOf(false) }
    val next = rememberNextPage(state, request, page, scroll,
        !loading && errorMsg == null && !horizontalOnly) { updated ->
        horizontalOnly = updated.shelves.size == page?.shelves?.size
        page = updated
    }

    MusicList(
        Modifier.fillMaxSize(),
        state = scroll,
        label = { shelves.getOrNull(it)?.title },
        contentPadding = feedPadding(),
        verticalArrangement = Arrangement.spacedBy(6.dp)
    ) {
        if (loading && shelves.isEmpty()) {
            item {
                Box(Modifier.fillMaxWidth().height(260.dp), contentAlignment = Alignment.Center) {
                    ContainedLoadingIndicator(Modifier.size(64.dp))
                }
            }
            return@MusicList
        }
        if (errorMsg != null && shelves.isEmpty()) {
            item {
                Surface(
                    Modifier.fillMaxWidth().padding(horizontal = 10.dp),
                    shape = RoundedCornerShape(28.dp),
                    color = MaterialTheme.colorScheme.surfaceContainerHigh
                ) {
                    Column(
                        Modifier.padding(24.dp),
                        horizontalAlignment = Alignment.CenterHorizontally,
                        verticalArrangement = Arrangement.spacedBy(10.dp)
                    ) {
                        Text(errorMsg.orEmpty(), color = MaterialTheme.colorScheme.onSurfaceVariant)
                        FilledTonalButton({ refreshCount++ }) { Text("Thử lại") }
                    }
                }
            }
            return@MusicList
        }

        shelves.forEachIndexed { idx, shelf ->
            val entries = shelf.items
            val source = "home:$topic:$idx"
            val continuation = request.takeIf { idx == shelves.lastIndex }
            if (idx == 0 && !entries.first().isTopic) {
                item(key = "hero:$source", contentType = "spotlight") {
                    Column {
                        ShelfHeading(model, shelf, source, continuation)
                        SpotlightDeck(model, shelf.items, source)
                    }
                }
            } else if (entries.first().isTopic) {
                item(key = "topics:$source", contentType = "topics") {
                    Column(verticalArrangement = Arrangement.spacedBy(8.dp)) {
                        if (shelf.title.isNotBlank()) SectionHeading(shelf.title)
                        MoodShelf(entries, model)
                    }
                }
            } else if (entries.count { it.video } >= 3 && idx in 1..3) {
                item(key = "list:${shelf.title}:$idx", contentType = "three-tracks") {
                    Column(verticalArrangement = Arrangement.spacedBy(2.dp)) {
                        ShelfHeading(model, shelf, source, continuation)
                        HorizontalTrackRows(entries, model, source)
                    }
                }
            } else {
                item(key = source, contentType = "albums") { AlbumShelf(model, shelf, source, continuation) }
            }
        }
        pageIndicator(next)
        if (shelves.isEmpty()) item { Hint("Chưa có đề xuất cho mục này.") }

        item {
            Box(Modifier.fillMaxWidth().padding(vertical = 8.dp), contentAlignment = Alignment.Center) {
                if (loading) LoadingIndicator(Modifier.size(36.dp))
                else TextButton({ refreshCount++ }) {
                    Icon(Icons.Rounded.Refresh, null, Modifier.size(18.dp))
                    Spacer(Modifier.width(6.dp))
                    Text("Làm mới")
                }
            }
        }
    }

}

@Composable
private fun DeviceHomeFeed(model: PlayerModel) {
    val songs = model.songs
    val nav = model.navigation
    if (songs.isEmpty()) {
        Welcome(model)
        return
    }
    val current = model.current?.takeUnless { it.isOnline }
    val pick = current ?: songs.first()
    val sleeve = rememberSleeve(pick)
    val recents = remember(model.history, model.catalog) { model.history.mapNotNull(model.byId::get) }
    val scroll = rememberLazyListState()
    MusicList(
        Modifier.fillMaxSize(),
        state = scroll,
        contentPadding = feedPadding(),
        verticalArrangement = Arrangement.spacedBy(3.dp)
    ) {
        item {
            val accent by animateColorAsState(
                sleeve?.accent?.let { Color(it) } ?: MaterialTheme.colorScheme.primary,
                tween(620),
                label = "Sleeve spotlight"
            )
            val base = androidx.compose.ui.graphics.lerp(Color(0xFF17130E), accent, 0.30f)
            Surface(
                Modifier.fillMaxWidth().padding(horizontal = 10.dp),
                shape = RoundedCornerShape(32.dp),
                color = base,
                contentColor = Color.White
            ) {
                Box(Modifier.fillMaxWidth().pressMotion(.025f).clickable {
                    if (current == null) model.play(songs)
                    nav.full = true
                }) {
                    Crossfade(pick, Modifier.matchParentSize(), tween(600), label = "Spotlight") { item ->
                        val cover = rememberSleeve(item)?.bitmap
                        Box(Modifier.fillMaxSize(), contentAlignment = Alignment.CenterEnd) {
                            if (cover != null) Image(
                                remember(cover) { cover.asImageBitmap() },
                                null,
                                Modifier.fillMaxWidth(0.68f).fillMaxHeight(),
                                contentScale = ContentScale.Crop
                            ) else Horizon(item, Modifier.fillMaxWidth(0.68f).fillMaxHeight())
                        }
                    }
                    Spacer(
                        Modifier.matchParentSize().background(
                            Brush.horizontalGradient(
                                0f to base, 0.35f to base, 0.62f to base.copy(0.75f), 1f to Color.Transparent
                            )
                        )
                    )
                    Column(
                        Modifier.fillMaxWidth(0.70f).heightIn(min = 178.dp).padding(20.dp),
                        verticalArrangement = Arrangement.Center
                    ) {
                        Text(
                            if (model.playing) "Đang phát" else if (current == null) "Nhạc trên máy" else "Nghe tiếp",
                            style = MaterialTheme.typography.labelLarge,
                            color = Color.White.copy(0.82f)
                        )
                        Spacer(Modifier.height(6.dp))
                        TrackChange(pick, direction = model.direction) { track ->
                            Column {
                                Label(track.title)
                                Text(track.artist, maxLines = 1, overflow = TextOverflow.Ellipsis, color = Color.White.copy(0.78f))
                            }
                        }
                        Spacer(Modifier.height(14.dp))
                        FilledIconButton(
                            onClick = { if (current == null) model.play(songs) else model.toggle() },
                            modifier = Modifier.size(52.dp).pressMotion(.21f),
                            colors = IconButtonDefaults.filledIconButtonColors(
                                containerColor = MaterialTheme.colorScheme.secondary,
                                contentColor = MaterialTheme.colorScheme.onSecondary
                            )
                        ) { PlayIcon(model.playing) }
                    }
                }
            }
        }
        item {
            Row(
                Modifier.fillMaxWidth().padding(horizontal = 10.dp, vertical = 10.dp),
                horizontalArrangement = Arrangement.spacedBy(10.dp)
            ) {
                QuickMixCard(
                    "Trộn tất cả", "${songs.size} bài hát", Icons.Rounded.Shuffle,
                    MaterialTheme.colorScheme.secondaryContainer,
                    MaterialTheme.colorScheme.onSecondaryContainer,
                    Modifier.weight(1f)
                ) { model.shuffle(songs) }
                QuickMixCard(
                    "Yêu thích", "${model.favorites.size} bài hát", Icons.Rounded.Favorite,
                    MaterialTheme.colorScheme.primaryContainer,
                    MaterialTheme.colorScheme.onPrimaryContainer,
                    Modifier.weight(1f)
                ) {
                    nav.push(CollectionPage(Group.Liked, "Yêu thích"))
                }
            }
        }
        if (recents.isNotEmpty()) {
            item {
                Column(verticalArrangement = Arrangement.spacedBy(10.dp)) {
                    SectionHeading("Nghe gần đây")
                    val recentScroll = rememberLazyListState()
                    val group = rememberMotionGroup(gap = 7f)
                    LazyRow(Modifier.nestedScroll(group),
                        state = recentScroll,
                        flingBehavior = rememberShelfFling(recentScroll),
                        contentPadding = PaddingValues(horizontal = 10.dp),
                        horizontalArrangement = Arrangement.spacedBy(12.dp)
                    ) {
                        itemsIndexed(recents, key = { _, s -> s.id }) { i, song ->
                            Column(
                                Modifier.width(126.dp).motionBody(group, i, .075f).shelfMotion(recentScroll, i)
                                    .combinedClickable(
                                        interactionSource = remember { MutableInteractionSource() },
                                        indication = null,
                                        onClick = { model.play(recents, i) },
                                        onLongClick = { nav.actions(song) }
                                    )
                            ) {
                                Cover(song, Modifier.size(126.dp))
                                Text(
                                    song.title,
                                    Modifier.padding(top = 8.dp),
                                    fontWeight = FontWeight.Bold,
                                    maxLines = 1,
                                    overflow = TextOverflow.Ellipsis
                                )
                                Text(
                                    song.artist,
                                    style = MaterialTheme.typography.labelSmall,
                                    maxLines = 1,
                                    overflow = TextOverflow.Ellipsis,
                                    color = MaterialTheme.colorScheme.onSurfaceVariant
                                )
                            }
                        }
                    }
                }
            }
        }
        item { SectionHeading("Mới thêm") }
        songRows(songs.take(12), model)
    }
}

@Composable
internal fun SectionHeading(
    title: String,
    modifier: Modifier = Modifier,
    sharedKey: String? = null,
    onAction: (() -> Unit)? = null
) {
    Row(
        modifier.fillMaxWidth().padding(start = 12.dp, end = 4.dp),
        horizontalArrangement = Arrangement.SpaceBetween,
        verticalAlignment = Alignment.CenterVertically
    ) {
        Text(
            title,
            style = MaterialTheme.typography.titleLarge.copy(fontSize = 20.sp, lineHeight = 24.sp,
                lineBreak = androidx.compose.ui.text.style.LineBreak.Heading,
                letterSpacing = (-.45).sp
            ),
            fontWeight = FontWeight.ExtraBold,
            maxLines = 2,
            overflow = TextOverflow.Ellipsis,
            modifier = Modifier.weight(1f, fill = false).then(
                if (sharedKey == null) Modifier else Modifier.sharedTitle(sharedKey)
            )
        )
        if (onAction != null) {
            IconButton(onClick = onAction, modifier = Modifier.pressMotion(.14f)) {
                Icon(Icons.AutoMirrored.Rounded.ArrowForward, "Xem tất cả $title", Modifier.size(22.dp))
            }
        }
    }
}

@Composable
internal fun QuickMixCard(
    title: String,
    subtitle: String,
    icon: ImageVector,
    container: Color,
    content: Color,
    modifier: Modifier = Modifier,
    onClick: () -> Unit
) {
    val interaction = remember { MutableInteractionSource() }
    Surface(
        modifier.pressMotion()
            .clip(RoundedCornerShape(24.dp))
            .clickable(interactionSource = interaction, indication = null, onClick = onClick),
        color = container,
        contentColor = content
    ) {
        Row(
            Modifier.padding(horizontal = 12.dp, vertical = 12.dp),
            verticalAlignment = Alignment.CenterVertically,
            horizontalArrangement = Arrangement.spacedBy(10.dp)
        ) {
            Box(
                Modifier.size(38.dp).clip(MaterialShapes.Cookie9Sided.toShape())
                    .background(content.copy(alpha = 0.14f)),
                contentAlignment = Alignment.Center
            ) { Icon(icon, null, Modifier.size(20.dp)) }
            Column(Modifier.weight(1f)) {
                Text(
                    title,
                    style = MaterialTheme.typography.titleSmall,
                    fontWeight = FontWeight.ExtraBold,
                    maxLines = 1,
                    overflow = TextOverflow.Ellipsis
                )
                Text(
                    subtitle,
                    style = MaterialTheme.typography.labelSmall,
                    color = content.copy(alpha = 0.78f),
                    maxLines = 1,
                    overflow = TextOverflow.Ellipsis
                )
            }
        }
    }
}

@Composable
internal fun MoodShelf(entries: List<Entry>, model: PlayerModel) {
    val rows = if (entries.size > 4) 3 else 2
    TrackShelf(entries.size, rows, fraction = if (entries.size > rows * 2) .45f else .48f,
        maxWidth = 212.dp, spacing = 8.dp, rowGap = 6.dp) { i, _ ->
        val item = entries[i]
        MoodTile(item, Modifier.fillMaxWidth()) { model.openEntry(item) }
    }
}

@Composable
private fun MoodTile(mood: Entry, modifier: Modifier = Modifier, onClick: () -> Unit) {
    val hue = ((mood.name.hashCode() ushr 2) % 360).toFloat()
    val tint = Color.hsv(hue, 0.56f, 0.88f)
    val interaction = remember { MutableInteractionSource() }
    val shape = when (mood.name.hashCode().and(3)) {
        0 -> MaterialShapes.Cookie9Sided.toShape()
        1 -> MaterialShapes.SoftBurst.toShape()
        2 -> MaterialShapes.Clover4Leaf.toShape()
        else -> MaterialShapes.Sunny.toShape()
    }
    Surface(
        modifier.height(60.dp)
            .trackPress(trailingAction = false).clip(RoundedCornerShape(18.dp))
            .clickable(interactionSource = interaction, indication = null, onClick = onClick),
        color = MaterialTheme.colorScheme.surfaceContainerHigh
    ) {
        Box(Modifier.fillMaxSize().background(Brush.horizontalGradient(listOf(tint.copy(0.28f), tint.copy(0.08f))))) {
            Box(
                Modifier.size(50.dp)
                    .align(Alignment.CenterEnd)
                    .offset(x = 18.dp, y = 8.dp)
                    .clip(shape)
                    .background(tint.copy(0.32f))
            )
            Text(
                mood.name,
                Modifier.align(Alignment.CenterStart).padding(start = 12.dp, end = 32.dp),
                style = MaterialTheme.typography.titleSmall,
                fontWeight = FontWeight.ExtraBold,
                maxLines = 2,
                overflow = TextOverflow.Ellipsis
            )
        }
    }
}

@Composable
internal fun EntryArtwork(entry: Entry, modifier: Modifier, thumbnail: Boolean = false) {
    val colors = MaterialTheme.colorScheme
    val url = entry.art
    val light = LocalMotionBudget.current.light
    val target = if (thumbnail) with(androidx.compose.ui.platform.LocalDensity.current) { 48.dp.roundToPx() } else 0
    key(url, target) {
        // Empty slots and cache hits require no coroutine or animation clock.
        val hit = remember { if (url.isBlank()) null else Online.cached(url, target) }
        val image = if (hit != null || url.isBlank()) hit
            else produceState<android.graphics.Bitmap?>(null) { value = Online.image(url, target) }.value
        val base = if (image == null || image.hasAlpha()) modifier.background(colors.surfaceContainerHighest) else modifier
        if (image == null) {
            Box(base, contentAlignment = Alignment.Center) {
                Icon(if (entry.isArtist) Icons.Rounded.Person else Icons.Rounded.MusicNote,
                    null, Modifier.size(28.dp), tint = colors.primary)
            }
        } else {
            val reveal = if (hit != null || light) Modifier else {
                val appear = remember(image) { androidx.compose.animation.core.Animatable(0f) }
                LaunchedEffect(image) { appear.animateTo(1f, tween(140)) }
                Modifier.graphicsLayer { alpha = appear.value }
            }
            Image(remember(image) { image.asImageBitmap() }, null, base.then(reveal),
                contentScale = ContentScale.Crop)
        }
    }
}

@Composable
private fun ShelfHeading(model: PlayerModel, shelf: Shelf, source: String, request: Request?) {
    val title = shelf.title.ifBlank { "Tuyển tập bài hát" }.removeSuffix(" dành cho bạn")
    SectionHeading(title, sharedKey = source) {
        model.navigation.push(ShelfPage(shelf.copy(title = title), source, request))
    }
}

@Composable
internal fun AlbumShelf(model: PlayerModel, shelf: Shelf, source: String, request: Request?) {
    val size = 136.dp
    Column {
        ShelfHeading(model, shelf, source, request)
        val state = rememberCarouselState { shelf.items.size }
        HorizontalMultiBrowseCarousel(
            state = state,
            flingBehavior = androidx.compose.material3.carousel.CarouselDefaults.multiBrowseFlingBehavior(
                state = state,
                decayAnimationSpec = remember { androidx.compose.animation.core.exponentialDecay(frictionMultiplier = 0.58f) },
                snapAnimationSpec = androidx.compose.animation.core.spring(dampingRatio = 0.90f, stiffness = 260f)
            ),
            preferredItemWidth = size, itemSpacing = 8.dp,
            contentPadding = PaddingValues(horizontal = 10.dp),
            modifier = Modifier.fillMaxWidth().height(size + 48.dp)
        ) { i ->
            val entry = shelf.items[i]
            val art = "$source:$i"
            val shape = if (entry.isArtist) CircleShape else RoundedCornerShape(18.dp)
            val info = carouselItemDrawInfo
            // Read the mask in the draw phase. A drag does not recompose text or refetch art.
            val fade = Modifier.graphicsLayer {
                val visible = info.size / info.maxSize.coerceAtLeast(1f)
                alpha = ((visible - .60f) / .35f).coerceIn(0f, 1f)
                translationY = (1f - alpha) * 8.dp.toPx()
            }
            Column(Modifier.fillMaxSize().touchSurface(.07f)
                .combinedClickable(interactionSource = null, indication = null,
                    onClick = { model.selectEntry(shelf.items, i, art) },
                    onLongClick = { model.discover.selected = entry })
            ) {
                Box(Modifier.fillMaxWidth().weight(1f).maskClip(shape)) {
                    EntryArtwork(entry, Modifier.fillMaxSize().sharedArt(art).clip(shape))
                    if (entry.video) {
                        Box(Modifier.align(Alignment.BottomEnd).then(fade).padding(8.dp).size(32.dp)
                            .background(Color.Black.copy(.62f), CircleShape), contentAlignment = Alignment.Center) {
                            if (model.current?.videoId == entry.id) PlayingBars(model.playing, color = Color.White)
                            else Icon(Icons.Rounded.PlayArrow, null, tint = Color.White)
                        }
                    }
                }
                Column(Modifier.fillMaxWidth().then(fade).padding(top = 5.dp)) {
                    Text(entry.name, Modifier.sharedTitle("entry:$art"), fontWeight = FontWeight.Bold,
                        style = MaterialTheme.typography.titleSmall, maxLines = 1, overflow = TextOverflow.Ellipsis)
                    Text(entry.sub, Modifier.titleCompanion("entry:$art"), style = MaterialTheme.typography.bodySmall, maxLines = 1,
                        overflow = TextOverflow.Ellipsis, color = MaterialTheme.colorScheme.onSurfaceVariant)
                }
            }
        }
    }
}

private fun Modifier.shelfMotion(state: LazyListState, index: Int) = graphicsLayer {
    val info = state.layoutInfo
    val item = info.visibleItemsInfo.firstOrNull { it.index == index }
    val width = (item?.size ?: 1).coerceAtLeast(1)
    val start = item?.offset ?: 0
    val clipped = maxOf(-start, start + width - info.viewportEndOffset, 0)
    val fraction = (clipped.toFloat() / width).coerceIn(0f, 1f)
    scaleX = 1f - .09f * fraction
    scaleY = scaleX
    alpha = 1f - .35f * fraction
}

internal fun PlayerModel.selectEntry(entries: List<Entry>, i: Int, source: String) {
    val entry = entries[i]
    if (entry.video) playOnline(entries, i) else openEntry(entry, source)
}

@Composable
internal fun HorizontalTrackRows(entries: List<Entry>, model: PlayerModel, source: String) {
    TrackShelf(entries.size) { globalIndex, _ ->
        val entry = entries[globalIndex]
        val isCurrent = entry.video && model.current?.videoId == entry.id
        val bg = if (isCurrent) MaterialTheme.colorScheme.primaryContainer
            else MaterialTheme.colorScheme.surfaceContainerLow
        Row(
            Modifier.fillMaxWidth().trackPress()
                .background(bg, RoundedCornerShape(18.dp))
                .combinedClickable(
                    interactionSource = null,
                    indication = null,
                    onClick = { model.selectEntry(entries, globalIndex, "$source:$globalIndex") },
                    onLongClick = { model.discover.selected = entry }
                )
                .padding(start = 8.dp, end = 2.dp, top = 7.dp, bottom = 7.dp),
            verticalAlignment = Alignment.CenterVertically
        ) {
            EntryArtwork(
                entry,
                Modifier.size(48.dp).sharedArt(if (entry.video) null else "$source:$globalIndex")
                    .clip(if (entry.isArtist) CircleShape else RoundedCornerShape(12.dp)),
                thumbnail = true
            )
            Column(Modifier.weight(1f).padding(horizontal = 10.dp)) {
                Text(
                    entry.name,
                    style = MaterialTheme.typography.titleSmall,
                    fontWeight = FontWeight.Bold,
                    maxLines = 1,
                    overflow = TextOverflow.Ellipsis,
                    color = if (isCurrent) MaterialTheme.colorScheme.primary
                    else MaterialTheme.colorScheme.onSurface
                )
                if (entry.sub.isNotBlank()) Text(
                    entry.sub,
                    style = MaterialTheme.typography.labelSmall,
                    maxLines = 1,
                    overflow = TextOverflow.Ellipsis,
                    color = MaterialTheme.colorScheme.onSurfaceVariant
                )
            }
            if (isCurrent) {
                PlayingBars(model.playing, Modifier.size(16.dp))
                Spacer(Modifier.width(4.dp))
            }
            Action(Icons.Rounded.MoreVert, "Tùy chọn ${entry.name}") {
                model.discover.selected = entry
            }
        }
    }
}

@Composable
internal fun coverColumns(): Int {
    val window = androidx.compose.ui.platform.LocalWindowInfo.current.containerSize.width
    val width = with(androidx.compose.ui.platform.LocalDensity.current) { window.toDp() }
    val content = if (width >= 600.dp) width - 80.dp else width
    return (content / 156.dp).toInt().coerceIn(2, 6)
}

// Album and playlist covers are the navigation targets. Keep rows in the
// surrounding lazy list so the existing continuation and fast scroll still work.
internal fun LazyListScope.coverRows(entries: List<Entry>, model: PlayerModel, source: String, columns: Int) {
    items((entries.size + columns - 1) / columns, key = { "$source:covers:$it" }, contentType = { "covers" }) { row ->
        Row(Modifier.fillMaxWidth().padding(horizontal = 10.dp, vertical = 4.dp),
            horizontalArrangement = Arrangement.spacedBy(10.dp)) {
            repeat(columns) { column ->
                val index = row * columns + column
                val entry = entries.getOrNull(index)
                if (entry == null) Spacer(Modifier.weight(1f))
                else {
                    val key = "$source:$index"
                    Column(Modifier.weight(1f).grip(follow = false).clip(RoundedCornerShape(16.dp))
                        .combinedClickable(
                            interactionSource = remember { MutableInteractionSource() },
                            indication = null,
                            onClick = { model.selectEntry(entries, index, key) },
                            onLongClick = { model.discover.selected = entry }
                        )) {
                        EntryArtwork(entry, Modifier.fillMaxWidth().aspectRatio(1f).sharedArt(key)
                            .clip(if (entry.isArtist) CircleShape else RoundedCornerShape(18.dp)))
                        Text(entry.name, Modifier.padding(top = 6.dp).sharedTitle("entry:$key"),
                            style = MaterialTheme.typography.titleSmall, fontWeight = FontWeight.Bold,
                            maxLines = 1, overflow = TextOverflow.Ellipsis)
                        if (entry.sub.isNotBlank()) Text(entry.sub, style = MaterialTheme.typography.bodySmall,
                            maxLines = 1, overflow = TextOverflow.Ellipsis, color = MaterialTheme.colorScheme.onSurfaceVariant)
                    }
                }
            }
        }
    }
}

internal fun LazyListScope.entryRows(entries: List<Entry>, model: PlayerModel, source: String, showRank: Boolean = false) {
    itemsIndexed(entries, key = { i, entry -> "$source:$i:${entry.key}" }, contentType = { _, _ -> "entry" }) { i, entry ->
        Box(Modifier.padding(horizontal = 10.dp)) {
            val topR = if (i == 0) 24.dp else 8.dp
            val botR = if (i == entries.lastIndex) 24.dp else 8.dp
            val isCurrent = entry.video && model.current?.videoId == entry.id
            val bg = if (isCurrent) MaterialTheme.colorScheme.primaryContainer
                else MaterialTheme.colorScheme.surfaceContainerLow
            Row(
                Modifier.rowPull(this) { model.discover.selected = entry }.fillMaxWidth().trackPress()
                    .background(bg, RoundedCornerShape(topR, topR, botR, botR))
                    .combinedClickable(
                        interactionSource = null,
                        indication = null,
                        onClick = { model.selectEntry(entries, i, "$source:$i") },
                        onLongClick = { model.discover.selected = entry }
                    )
                    .padding(start = 8.dp, end = 2.dp, top = 5.dp, bottom = 5.dp),
                verticalAlignment = Alignment.CenterVertically
            ) {
                if (showRank) {
                    Text(
                        if (i < 9) "0${i + 1}" else (i + 1).toString(),
                        Modifier.width(34.dp),
                        fontWeight = FontWeight.ExtraBold,
                        color = if (i < 3) MaterialTheme.colorScheme.primary
                        else MaterialTheme.colorScheme.onSurfaceVariant
                    )
                }
                if (entry.art.isNotBlank()) {
                    EntryArtwork(
                        entry,
                        Modifier.size(42.dp).sharedArt(if (entry.video) null else "$source:$i")
                            .clip(if (entry.isArtist) CircleShape else RoundedCornerShape(14.dp)),
                        thumbnail = true
                    )
                }
                Column(Modifier.weight(1f).padding(horizontal = 12.dp)) {
                    Text(
                        entry.name,
                        modifier = if (entry.video) Modifier else Modifier.sharedTitle("entry:$source:$i"),
                        style = MaterialTheme.typography.titleSmall,
                        fontWeight = FontWeight.Bold,
                        maxLines = 1,
                        overflow = TextOverflow.Ellipsis,
                        color = if (isCurrent) MaterialTheme.colorScheme.primary else MaterialTheme.colorScheme.onSurface
                    )
                    if (entry.sub.isNotBlank()) Text(
                        entry.sub,
                        style = MaterialTheme.typography.bodySmall,
                        maxLines = 1,
                        overflow = TextOverflow.Ellipsis,
                        color = MaterialTheme.colorScheme.onSurfaceVariant
                    )
                }
                if (isCurrent) {
                    PlayingBars(model.playing)
                    Spacer(Modifier.width(6.dp))
                }
                Action(Icons.Rounded.MoreVert, "Tùy chọn ${entry.name}") {
                    model.discover.selected = entry
                }
            }
        }
    }
}

internal fun LazyListScope.songRows(songs: List<Song>, model: PlayerModel) {
    itemsIndexed(songs, key = { i, song -> "$i:${song.id}" }, contentType = { _, _ -> "song" }) { i, song ->
        Box(Modifier.padding(horizontal = 10.dp)) {
            val topR = if (i == 0) 24.dp else 8.dp
            val botR = if (i == songs.lastIndex) 24.dp else 8.dp
            val selected = song.id == model.current?.id
            val bg = if (selected) MaterialTheme.colorScheme.primaryContainer
                else MaterialTheme.colorScheme.surfaceContainerLow
            Row(
                Modifier.rowPull(this) { model.navigation.actions(song) }.fillMaxWidth().trackPress()
                    .background(bg, RoundedCornerShape(topR, topR, botR, botR))
                    .combinedClickable(
                        interactionSource = null,
                        indication = null,
                        onClick = { model.play(songs, i) },
                        onLongClick = { model.navigation.actions(song) }
                    )
                    .padding(start = 8.dp, end = 2.dp, top = 5.dp, bottom = 5.dp),
                verticalAlignment = Alignment.CenterVertically
            ) {
                Cover(song, Modifier.size(46.dp))
                SongInfo(song, Modifier.weight(1f).padding(horizontal = 12.dp), selected)
                if (selected) {
                    PlayingBars(model.playing)
                    Spacer(Modifier.width(6.dp))
                } else if (song.length > 0) {
                    Text(
                        time(song.length),
                        style = MaterialTheme.typography.labelMedium,
                        color = MaterialTheme.colorScheme.onSurfaceVariant
                    )
                }
                Action(Icons.Rounded.MoreVert, "Tùy chọn ${song.title}") {
                    model.navigation.actions(song)
                }
            }
        }
    }
}
