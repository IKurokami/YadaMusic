@file:OptIn(ExperimentalLayoutApi::class, ExperimentalMaterial3Api::class, ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import android.graphics.BitmapFactory
import androidx.compose.animation.*
import androidx.compose.animation.animateColorAsState
import androidx.compose.animation.core.tween
import androidx.compose.foundation.*
import androidx.compose.foundation.interaction.MutableInteractionSource
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.*
import androidx.compose.foundation.pager.rememberPagerState
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.foundation.text.KeyboardActions
import androidx.compose.foundation.text.KeyboardOptions
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.automirrored.rounded.ArrowBack
import androidx.compose.material.icons.rounded.*
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.runtime.saveable.rememberSaveable
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.graphics.Brush
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.asImageBitmap
import androidx.compose.ui.graphics.drawscope.Stroke
import androidx.compose.ui.graphics.drawscope.rotate
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.ui.layout.ContentScale
import androidx.compose.ui.platform.LocalContext
import androidx.compose.ui.input.key.*
import androidx.compose.ui.focus.FocusRequester
import androidx.compose.ui.focus.focusRequester
import androidx.compose.ui.platform.LocalFocusManager
import androidx.compose.ui.platform.LocalSoftwareKeyboardController
import androidx.compose.ui.semantics.*
import androidx.compose.ui.platform.LocalResources
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.input.ImeAction
import androidx.compose.ui.text.style.TextAlign
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import kotlinx.coroutines.CancellationException
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.delay
import kotlinx.coroutines.withContext

@Composable
internal fun Brand(modifier: Modifier) {
    val resources = LocalResources.current
    val mark = remember(resources) {
        BitmapFactory.decodeResource(
            resources, R.drawable.yada,
            BitmapFactory.Options().apply { inSampleSize = 8 }
        ).asImageBitmap()
    }
    Image(mark, null, modifier)
}

@Composable
internal fun rememberSleeve(song: Song?): Sleeve? {
    if (song == null) return null
    return key(song.id, song.artUrl) {
        val context = LocalContext.current.applicationContext
        val initial = remember { Covers.cached(song.id) }
        if (initial != null || (!song.isOnline && Covers.absent(song.id))) initial
        else produceState<Sleeve?>(null) { value = Covers.loadSong(context, song) }.value
    }
}

internal fun Song.hue(): Float {
    val hash = title.hashCode() * 0x9E3779B9.toInt()
    return ((hash ushr 8) % 360).toFloat()
}

@Composable
internal fun Cover(
    song: Song?,
    modifier: Modifier,
    hero: Boolean = false,
    sleeve: Sleeve? = rememberSleeve(song),
    contentLayer: Modifier = Modifier,
    edgeToEdge: Boolean = false
) {
    val colors = MaterialTheme.colorScheme
    val image = sleeve?.bitmap
    val reveal by androidx.compose.animation.core.animateFloatAsState(
        if (image == null) 0f else 1f,
        MaterialTheme.motionScheme.defaultEffectsSpec(),
        label = "Embedded artwork"
    )
    val showingFallback by remember(image) { derivedStateOf { image == null || reveal < 1f } }
    val shape = RoundedCornerShape(percent = if (hero) 14 else 22)
    // The mini player records a square input. The outer clip is used at
    // rest only. During a flight AGSL owns the single interpolated outline.
    val frame = if (song == null || edgeToEdge) Modifier else Modifier.clip(shape)
    Box(modifier.then(frame).then(contentLayer), contentAlignment = Alignment.Center) {
        if (showingFallback) {
            if (song != null) {
                Horizon(song, Modifier.fillMaxSize())
            } else Canvas(Modifier.fillMaxSize().clip(MaterialShapes.Cookie12Sided.toShape())) {
                val r = size.minDimension / 2
                val primary = colors.primary
                val highlight = colors.tertiaryContainer
                drawRect(Brush.linearGradient(listOf(primary, highlight, primary)))
                drawCircle(Color(0xFF1F160E), r * 0.84f)
                rotate(-32f) {
                    repeat(12) { i ->
                        drawCircle(
                            Color.White.copy(alpha = if (i % 3 == 0) 0.17f else 0.07f),
                            r * (0.42f + i * 0.035f),
                            style = Stroke(r * 0.008f)
                        )
                    }
                    repeat(2) {
                        drawArc(
                            Color.White.copy(0.09f), it * 180f, 32f, true,
                            topLeft = center * 0.16f, size = size * 0.84f
                        )
                    }
                }
                drawCircle(Brush.linearGradient(listOf(highlight, primary)), 0.39f * r)
                drawCircle(Color(0xFFFFF4EC), r * 0.29f)
            }
            if (song == null) Brand(Modifier.fillMaxSize(0.22f))
        }
        if (image != null) Image(
            remember(image) { image.asImageBitmap() },
            null,
            Modifier.fillMaxSize().graphicsLayer { alpha = reveal.coerceIn(0f, 1f) },
            contentScale = ContentScale.Crop
        )
    }
}

@Composable
internal fun Welcome(model: PlayerModel) {
    val entrance = remember { androidx.compose.animation.core.MutableTransitionState(false).apply { targetState = true } }
    val motion = MaterialTheme.motionScheme
    Column(
        Modifier.fillMaxSize().verticalScroll(rememberScrollState()).padding(feedPadding()).padding(horizontal = 12.dp, vertical = 8.dp),
        horizontalAlignment = Alignment.CenterHorizontally
    ) {
        Surface(
            shape = RoundedCornerShape(36.dp),
            color = MaterialTheme.colorScheme.surfaceContainerHigh,
            modifier = Modifier.fillMaxWidth()
        ) {
            Column(
                Modifier.fillMaxWidth().padding(24.dp),
                horizontalAlignment = Alignment.CenterHorizontally,
                verticalArrangement = Arrangement.spacedBy(12.dp)
            ) {
                AnimatedVisibility(
                    entrance,
                    enter = fadeIn(tween(380)) + scaleIn(motion.slowSpatialSpec(), 0.7f) + slideInVertically { it / 8 }
                ) {
                    Cover(null, Modifier.size(188.dp), true)
                }
                Text(
                    "Thư viện trên máy",
                    style = MaterialTheme.typography.headlineSmall,
                    fontWeight = FontWeight.ExtraBold
                )
                Text(
                    "Chọn tệp nhạc hoặc quét thư viện trên thiết bị để phát ngoại tuyến.",
                    color = MaterialTheme.colorScheme.onSurfaceVariant,
                    textAlign = TextAlign.Center,
                    style = MaterialTheme.typography.bodyMedium
                )
                Spacer(Modifier.height(4.dp))
                Button(
                    onClick = { model.navigation.panel = Panel.Add },
                    modifier = Modifier.heightIn(min = 52.dp).fillMaxWidth().then(if (!model.busy) Modifier.pressMotion() else Modifier),
                    enabled = !model.busy
                ) {
                    Icon(Icons.Rounded.Add, null)
                    Spacer(Modifier.width(8.dp))
                    Text("Thêm nhạc", fontWeight = FontWeight.Bold)
                }
                FilledTonalButton(
                    onClick = { model.navigation.tab = 1 },
                    modifier = Modifier.heightIn(min = 48.dp).fillMaxWidth().pressMotion()
                ) {
                    Icon(Icons.Rounded.Explore, null)
                    Spacer(Modifier.width(8.dp))
                    Text("Khám phá YouTube Music")
                }
            }
        }
    }
}

private enum class LibSource(val label: String) { YOUTUBE("YouTube Music"), DEVICE("Trên máy") }
private enum class LibFilter(val label: String) { SONGS("Bài hát"), ALBUMS("Album"), ARTISTS("Nghệ sĩ"), LISTS("Danh sách") }
private enum class YtLibTab(val label: String, val topic: Topic) {
    LIKES("Đã thích", Topic.Likes),
    PLAYLISTS("Playlist", Topic.MyPlaylists),
    ALBUMS("Album", Topic.MyAlbums),
    HISTORY("Lịch sử", Topic.History)
}

@Composable
internal fun LibraryPage(model: PlayerModel) {
    val ytSession by YtBackend.session.state.collectAsState()
    var source by rememberSaveable {
        mutableStateOf(if (ytSession.signedIn) LibSource.YOUTUBE else LibSource.DEVICE)
    }
    LaunchedEffect(ytSession.signedIn) {
        if (!ytSession.signedIn && source == LibSource.YOUTUBE) source = LibSource.DEVICE
    }
    val device = rememberPagerState { LibFilter.entries.size }
    val online = rememberPagerState { YtLibTab.entries.size }
    val songs = model.songs
    val nav = model.navigation

    Column(Modifier.fillMaxSize()) {
        BrowseHeader {
            Row(Modifier.fillMaxWidth().padding(start = 12.dp, end = 4.dp),
                verticalAlignment = Alignment.CenterVertically) {
                Text("Thư viện", style = MaterialTheme.typography.titleLarge, fontWeight = FontWeight.ExtraBold,
                    modifier = Modifier.weight(1f), maxLines = 1, overflow = TextOverflow.Ellipsis)
                if (ytSession.signedIn) SourceMenu(source == LibSource.DEVICE) {
                    source = if (it) LibSource.DEVICE else LibSource.YOUTUBE
                }
                if (model.busy) LoadingIndicator(Modifier.size(32.dp))
                else Action(Icons.Rounded.Add, "Thêm nhạc") { nav.panel = Panel.Add }
            }
            if (source == LibSource.YOUTUBE && ytSession.signedIn) {
                PageTabs(online, YtLibTab.entries, { it.label })
            } else if (songs.isNotEmpty()) {
                PageTabs(device, LibFilter.entries, { it.label })
            }
        }

        AnimatedContent(
            targetState = source,
            modifier = Modifier.weight(1f),
            transitionSpec = {
                fadeIn(tween(200)) togetherWith fadeOut(tween(140))
            },
            label = "Library source"
        ) { src ->
            if (src == LibSource.YOUTUBE && ytSession.signedIn) {
                SwipePages(online, YtLibTab.entries) { YouTubeLibraryFeed(model, it.topic) }
            } else {
                Column(Modifier.fillMaxSize()) {
                    if (songs.isEmpty()) {
                        Welcome(model)
                    } else {
                        SwipePages(device, LibFilter.entries, Modifier.weight(1f)) { active ->
                            val pages = remember(active, songs, model.lists, model.favorites) {
                                when (active) {
                                    LibFilter.ALBUMS -> model.catalog.albumPages
                                    LibFilter.ARTISTS -> model.catalog.artistPages
                                    LibFilter.LISTS -> listOf(CollectionPage(Group.Liked, "Yêu thích")) +
                                        model.lists.keys.sorted().map { CollectionPage(Group.Playlist, it) }
                                    LibFilter.SONGS -> emptyList()
                                }
                            }
                            val scrolling = rememberLazyListState()
                            MusicList(
                                Modifier.fillMaxSize(),
                                state = scrolling,
                                contentPadding = feedPadding(),
                                verticalArrangement = Arrangement.spacedBy(3.dp)
                            ) {
                                if (active == LibFilter.SONGS) {
                                    item { PlayRow(model, songs) }
                                    songRows(songs, model)
                                } else {
                                    itemsIndexed(pages, key = { _, page -> page.artKey }) { idx, page ->
                                        val entries = remember(page, songs, model.lists, model.favorites) { page.songs(model) }
                                        val top = if (idx == 0) 26.dp else 6.dp
                                        val end = if (idx == pages.lastIndex) 26.dp else 6.dp
                                        Row(Modifier.fillMaxWidth().padding(horizontal = 10.dp).pressMotion(.03f)
                                            .clip(RoundedCornerShape(top, top, end, end))
                                            .background(MaterialTheme.colorScheme.surfaceContainerLow)
                                            .clickable { nav.push(page) }.padding(12.dp),
                                            verticalAlignment = Alignment.CenterVertically) {
                                            CollectionArt(page, entries, Modifier.size(58.dp))
                                            Column(Modifier.weight(1f).padding(horizontal = 14.dp)) {
                                                Text(page.title, Modifier.sharedTitle(page.artKey),
                                                    fontWeight = FontWeight.Bold, maxLines = 1, overflow = TextOverflow.Ellipsis)
                                                Text("${entries.size} bài hát", Modifier.titleCompanion(page.artKey), style = MaterialTheme.typography.bodySmall,
                                                    color = MaterialTheme.colorScheme.onSurfaceVariant)
                                            }
                                            Icon(Icons.Rounded.ChevronRight, null, tint = MaterialTheme.colorScheme.onSurfaceVariant)
                                        }
                                    }
                                    if (pages.isEmpty()) item { Hint("Chưa có thông tin album.") }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

@Composable
internal fun PersonalLibrary(model: PlayerModel, topic: Topic) {
    Column(Modifier.fillMaxSize()) {
        DetailBar(model, topic.title)
        YouTubeLibraryFeed(model, topic)
    }
}

@Composable
private fun YouTubeLibraryFeed(model: PlayerModel, topic: Topic) {
    val state = model.discover
    val request = remember(topic) { Request(topic) }
    var page by remember(request) { mutableStateOf(state.cached(request)) }
    var loading by remember(request) { mutableStateOf(page == null) }
    var errorMsg by remember(request) { mutableStateOf<String?>(null) }
    var version by remember(request) { mutableIntStateOf(0) }

    LaunchedEffect(request, version) {
        if (version == 0 && page != null) return@LaunchedEffect
        loading = true
        errorMsg = null
        try { page = state.load(request, refresh = version > 0) }
        catch (e: CancellationException) { throw e }
        catch (e: Exception) { errorMsg = e.message ?: "Không tải được mục này." }
        finally { loading = false }
    }

    val entries = remember(page) { page?.shelves.orEmpty().flatMap { it.items }.distinctBy { it.key } }
    val tracks = remember(entries) { entries.filter { it.video } }
    val columns = if (topic == Topic.MyAlbums || topic == Topic.MyPlaylists) coverColumns() else 1
    val scroll = rememberLazyListState()
    val next = rememberNextPage(state, request, page, scroll, !loading && errorMsg == null) { page = it }

    MusicList(
        Modifier.fillMaxSize(),
        state = scroll,
        label = { entries.getOrNull((it - if (tracks.isEmpty()) 0 else 1) * columns)?.name },
        contentPadding = feedPadding(),
        verticalArrangement = Arrangement.spacedBy(3.dp)
    ) {
        if (tracks.isNotEmpty()) {
            item {
                Row(
                    Modifier.fillMaxWidth().padding(horizontal = 10.dp),
                    verticalAlignment = Alignment.CenterVertically,
                    horizontalArrangement = Arrangement.spacedBy(8.dp)
                ) {
                    Text(
                        "${tracks.size} bài hát",
                        Modifier.weight(1f),
                        style = MaterialTheme.typography.titleMedium,
                        fontWeight = FontWeight.Bold
                    )
                    val group = rememberMotionGroup()
                    FilledTonalIconButton({ model.playOnline(tracks.shuffled()) }, Modifier.motionBody(group, 0)) {
                        Icon(Icons.Rounded.Shuffle, "Trộn bài")
                    }
                    FilledIconButton({ model.playOnline(tracks) }, Modifier.motionBody(group, 1)) {
                        Icon(Icons.Rounded.PlayArrow, "Phát tất cả")
                    }
                }
            }
        }
        if (columns > 1) coverRows(entries, model, "library:$topic", columns)
        else entryRows(entries, model, "library:$topic")
        pageIndicator(next)
        if (page?.more.isNullOrBlank() || errorMsg != null) item {
            Column(Modifier.fillMaxWidth().padding(12.dp), horizontalAlignment = Alignment.CenterHorizontally) {
                when {
                    loading -> ContainedLoadingIndicator(Modifier.size(54.dp))
                    errorMsg != null -> {
                        Hint(errorMsg.orEmpty())
                        FilledTonalButton({ version++ }, Modifier.pressMotion()) { Text("Thử lại") }
                    }
                    entries.isEmpty() -> {
                        Hint("Chưa có dữ liệu trong ${topic.title}.")
                        TextButton({ version++ }, Modifier.pressMotion()) { Text("Tải lại") }
                    }
                    else -> TextButton({ version++ }, Modifier.pressMotion()) {
                        Icon(Icons.Rounded.Refresh, null, Modifier.size(18.dp))
                        Spacer(Modifier.width(6.dp))
                        Text("Làm mới")
                    }
                }
            }
        }
    }
}

internal fun CollectionPage.songs(model: PlayerModel) = when (type) {
    Group.Liked -> model.favorites.mapNotNull(model.byId::get)
    Group.Album -> model.catalog.album(title)
    Group.Artist -> model.catalog.artist(title)
    Group.Playlist -> model.lists[title].orEmpty().mapNotNull(model.byId::get)
}

internal val CollectionPage.artKey get() = "local:$type:$title"

@Composable
internal fun CollectionArt(page: CollectionPage, songs: List<Song>, modifier: Modifier, expanded: Boolean = false) {
    val colors = MaterialTheme.colorScheme
    val shape = when {
        page.type == Group.Artist -> CircleShape
        expanded -> RoundedCornerShape(16.dp)
        else -> RoundedCornerShape(20)
    }
    val collage = remember(page, songs) {
        if (page.type == Group.Playlist && songs.size >= 4)
            songs.asSequence().distinctBy { it.album.ifBlank { it.id } }.take(4).toList()
                .let { distinct -> if (distinct.size == 4) distinct else songs.take(4) }
        else emptyList()
    }
    Box(modifier.sharedArt(page.artKey).clip(shape).background(colors.tertiaryContainer), Alignment.Center) {
        when {
            page.type == Group.Liked -> {
                Spacer(Modifier.matchParentSize().background(Brush.linearGradient(
                    listOf(colors.primary, colors.tertiary))))
                Icon(Icons.Rounded.Favorite, null, Modifier.fillMaxSize(.52f), tint = colors.onPrimary)
            }
            collage.size == 4 -> Column(Modifier.fillMaxSize()) {
                for (row in 0..1) Row(Modifier.fillMaxWidth().weight(1f)) {
                    for (col in 0..1) Cover(collage[row * 2 + col], Modifier.weight(1f).fillMaxHeight(), edgeToEdge = true)
                }
            }
            else -> Cover(songs.firstOrNull(), Modifier.fillMaxSize(), edgeToEdge = true)
        }
    }
}

@Composable
internal fun DetailBar(model: PlayerModel, title: String, source: String? = null) {
    BrowseHeader {
        Row(Modifier.fillMaxWidth().padding(end = 12.dp),
            verticalAlignment = Alignment.CenterVertically, horizontalArrangement = Arrangement.spacedBy(4.dp)) {
            Action(Icons.AutoMirrored.Rounded.ArrowBack, "Quay lại", click = model.navigation::pop)
            Label(title, if (source == null) Modifier else Modifier.sharedTitle(source))
        }
    }
}

@Composable
internal fun ShelfScreen(model: PlayerModel, page: ShelfPage) {
    val request = page.request
    val list = rememberLazyListState()
    var catalog by remember(page) { mutableStateOf(request?.let(model.discover::cached)) }
    val entries = catalog?.shelves?.firstOrNull { it.items.firstOrNull()?.key == page.shelf.items.firstOrNull()?.key }
        ?.items ?: page.shelf.items
    val next = rememberNextPage(model.discover, request ?: Request(), catalog, list,
        request != null && entries === catalog?.shelves?.lastOrNull()?.items) { catalog = it }
    val tracks = remember(entries) { entries.filter(Entry::video) }
    val columns = if (tracks.isEmpty()) coverColumns() else 1
    Column {
        DetailBar(model, page.shelf.title, page.source)
        MusicList(Modifier.fillMaxSize(), state = list, label = { entries.getOrNull((it - if (tracks.isEmpty()) 0 else 1) * columns)?.name },
            verticalArrangement = Arrangement.spacedBy(3.dp),
            contentPadding = feedPadding()) {
            if (tracks.isNotEmpty()) item {
                val joint = rememberClasp()
                val pair = rememberMotionGroup()
                Row(Modifier.fillMaxWidth().padding(horizontal = 10.dp, vertical = 4.dp),
                    horizontalArrangement = Arrangement.spacedBy(4.dp)) {
                    Button({ model.playOnline(tracks) }, Modifier.weight(1f).heightIn(min = 52.dp).clasp(joint, true).motionBody(pair, 0, .15f),
                        shape = RoundedCornerShape(28.dp, 8.dp, 8.dp, 28.dp)) {
                        Icon(Icons.Rounded.PlayArrow, null)
                        Text("Phát tất cả")
                    }
                    FilledTonalButton({ model.playOnline(tracks.shuffled()) }, Modifier.weight(1f).heightIn(min = 52.dp).clasp(joint, false).motionBody(pair, 1, .15f),
                        shape = RoundedCornerShape(8.dp, 28.dp, 28.dp, 8.dp)) {
                        Icon(Icons.Rounded.Shuffle, null)
                        Text(" Trộn bài")
                    }
                }
            }
            if (columns > 1) coverRows(entries, model, "shelf:" + page.source, columns)
            else entryRows(entries, model, "shelf:" + page.source)
            pageIndicator(next)
        }
    }
}

@Composable
internal fun Collection(model: PlayerModel, page: CollectionPage) {
    val songs = remember(page, model.songs, model.lists, model.favorites) { page.songs(model) }
    LocalProfile(model, page, songs)
}

@Composable
private fun PlayRow(model: PlayerModel, songs: List<Song>) {
    Row(
        Modifier.fillMaxWidth().padding(horizontal = 10.dp),
        verticalAlignment = Alignment.CenterVertically,
        horizontalArrangement = Arrangement.spacedBy(8.dp)
    ) {
        Text("${songs.size} bài hát", Modifier.weight(1f), fontWeight = FontWeight.Bold)
        val group = rememberMotionGroup()
        FilledTonalIconButton({ model.shuffle(songs) }, Modifier.motionBody(group, 0)) { Icon(Icons.Rounded.Shuffle, "Trộn bài") }
        FilledIconButton(
            { model.play(songs) }, Modifier.motionBody(group, 1),
            colors = IconButtonDefaults.filledIconButtonColors(
                containerColor = MaterialTheme.colorScheme.secondary,
                contentColor = MaterialTheme.colorScheme.onSecondary
            )
        ) { Icon(Icons.Rounded.PlayArrow, "Phát tất cả") }
    }
}

private enum class SearchMode(val label: String) { YOUTUBE("YouTube Music"), DEVICE("Trên máy") }

@Composable
internal fun Search(model: PlayerModel) {
    var mode by rememberSaveable { mutableStateOf(SearchMode.YOUTUBE) }
    var query by rememberSaveable { mutableStateOf("") }
    var submitted by rememberSaveable { mutableStateOf("") }
    val kinds = rememberPagerState { Kind.entries.size }
    val focus = LocalFocusManager.current
    val keyboard = LocalSoftwareKeyboardController.current
    var searchAction by remember { mutableIntStateOf(0) }
    LaunchedEffect(searchAction) {
        if (searchAction > 0) {
            withFrameNanos { }
            focus.clearFocus(force = true)
            keyboard?.hide()
        }
    }
    val typing = keyboardTakesSpace()
    val searchBox = remember { FocusRequester() }
    LaunchedEffect(model.navigation.focusSearch) {
        if (model.navigation.focusSearch) {
            withFrameNanos { }
            searchBox.requestFocus()
            keyboard?.show()
            model.navigation.focusSearch = false
        }
    }
    LaunchedEffect(model.navigation.searchIntent) {
        model.navigation.searchIntent?.let {
            mode = SearchMode.YOUTUBE
            kinds.requestScrollToPage(0)
            query = it
            submitted = it
            model.navigation.searchIntent = null
        }
    }
    var suggestions by remember { mutableStateOf<List<String>>(emptyList()) }

    fun submit(text: String) {
        searchAction++
        if (mode == SearchMode.YOUTUBE && text.isNotBlank()) {
            query = text.trim()
            if (submitted != query) kinds.requestScrollToPage(0)
            submitted = query
            suggestions = emptyList()
        }
    }

    LaunchedEffect(query, mode, submitted) {
        if (mode != SearchMode.YOUTUBE || query.trim().length < 2 || query.trim() == submitted) {
            suggestions = emptyList()
            return@LaunchedEffect
        }
        delay(280)
        suggestions = try { Online.suggestions(query.trim()) }
        catch (e: CancellationException) { throw e }
        catch (_: Exception) { emptyList() }
    }

    val songs = model.songs
    val history = model.history
    val localResult by produceState(emptyList<Song>(), mode, query, songs, history) {
        if (mode == SearchMode.DEVICE) {
            val typed = query.trim()
            value = if (typed.isBlank()) history.mapNotNull(model.byId::get)
            else withContext(Dispatchers.Default) {
                val parts = searchKey(typed).split(' ')
                songs.filter { song -> parts.all { it in song.key } }
            }
        }
    }
    val online = mode == SearchMode.YOUTUBE
    val results = online && submitted.isNotBlank() && query.trim() == submitted

    Column(Modifier.fillMaxSize().imePadding()) {
        BrowseHeader {
            TextField(
                query,
                { query = it.take(140); if (query.isBlank()) submitted = "" },
                Modifier.fillMaxWidth().padding(horizontal = 10.dp, vertical = 3.dp)
                    .typingMotion(query).focusRequester(searchBox)
                    .onPreviewKeyEvent { event ->
                        if (event.key != Key.Enter && event.key != Key.NumPadEnter) false
                        else {
                            if (event.type == KeyEventType.KeyUp) submit(query)
                            true
                        }
                    },
                singleLine = true,
                shape = CircleShape,
                placeholder = { Text(if (mode == SearchMode.YOUTUBE) "Tìm trên YouTube Music" else "Tìm nhạc trên máy", maxLines = 1, overflow = TextOverflow.Ellipsis) },
                leadingIcon = { Action(Icons.Rounded.Search, "Tìm", query.isNotBlank(), MaterialTheme.colorScheme.primary) { submit(query) } },
                trailingIcon = {
                    Row(verticalAlignment = Alignment.CenterVertically) {
                        AnimatedVisibility(query.isNotEmpty(), enter = expandHorizontally() + fadeIn(),
                            exit = shrinkHorizontally() + fadeOut()) {
                            Action(Icons.Rounded.Close, "Xóa") {
                                query = ""
                                submitted = ""
                            }
                        }
                        val local = mode == SearchMode.DEVICE
                        IconToggleButton(local, {
                            mode = if (it) SearchMode.DEVICE else SearchMode.YOUTUBE
                        }, Modifier.pressMotion(.18f)) {
                            Crossfade(local, label = "Search source") { onDevice ->
                                Icon(if (onDevice) Icons.Rounded.PhoneAndroid else Icons.Rounded.Cloud,
                                    if (onDevice) "Tìm trên YouTube Music" else "Tìm trên máy")
                            }
                        }
                    }
                },
                keyboardOptions = KeyboardOptions(imeAction = ImeAction.Search),
                keyboardActions = KeyboardActions(onSearch = { submit(query) }),
                colors = TextFieldDefaults.colors(
                    focusedIndicatorColor = Color.Transparent,
                    unfocusedIndicatorColor = Color.Transparent,
                    focusedContainerColor = MaterialTheme.colorScheme.surfaceContainerHigh,
                    unfocusedContainerColor = MaterialTheme.colorScheme.surfaceContainerHigh
                )
            )
            AnimatedVisibility(results && !typing, enter = expandVertically() + fadeIn(), exit = shrinkVertically() + fadeOut()) {
                PageTabs(kinds, Kind.entries, { it.title })
            }
        }

        val panel = if (!online) null else if (results) submitted else ""
        AnimatedContent(panel, modifier = Modifier.weight(1f).fillMaxWidth(), label = "Search panel",
            transitionSpec = {
                (fadeIn(tween(200, 55)) + slideInVertically(tween(230)) { it / 18 } togetherWith
                    fadeOut(tween(110))).using(null)
            }) { search ->
            if (!search.isNullOrEmpty()) {
                SwipePages(kinds, Kind.entries, Modifier.fillMaxSize()) { kind ->
                    ResultsPage(model, search, kind)
                }
            } else if (search != null) {
                MusicList(
                    Modifier.fillMaxSize(),
                    contentPadding = feedPadding(),
                    verticalArrangement = Arrangement.spacedBy(3.dp)
                ) {
                    if (query.trim() != submitted) {
                        val terms = (listOf(query.trim()) + suggestions).distinctBy { it.lowercase() }
                        itemsIndexed(terms, key = { i, term -> if (i == 0) "typed" else "suggest:$term" }) { idx, term ->
                            val topR = if (idx == 0) 24.dp else 8.dp
                            val botR = if (idx == terms.lastIndex) 24.dp else 8.dp
                            Row(
                                Modifier.fillMaxWidth().padding(horizontal = 10.dp).pressMotion(.055f)
                                    .clip(RoundedCornerShape(topR, topR, botR, botR))
                                    .background(MaterialTheme.colorScheme.surfaceContainerLow)
                                    .clickable { submit(term) }
                                    .padding(horizontal = 10.dp, vertical = 12.dp),
                                verticalAlignment = Alignment.CenterVertically,
                                horizontalArrangement = Arrangement.spacedBy(12.dp)
                            ) {
                                Icon(Icons.Rounded.Search, null, tint = MaterialTheme.colorScheme.primary)
                                Text(term, maxLines = 1, overflow = TextOverflow.Ellipsis)
                            }
                        }
                    } else {
                        val recentEntries = model.discover.recent.take(3)
                        if (recentEntries.isNotEmpty()) {
                            item { SectionHeading("Đã xem gần đây") }
                            entryRows(recentEntries, model, "recent")
                        }
                        item(key = "search_moods") {
                            val moodsReq = remember { Request(Topic.Moods) }
                            var moodsPage by remember { mutableStateOf(model.discover.cached(moodsReq)) }
                            LaunchedEffect(Unit) {
                                if (moodsPage == null) {
                                    moodsPage = runCatching { model.discover.load(moodsReq) }.getOrNull()
                                }
                            }
                            val shelves = moodsPage?.shelves.orEmpty()
                            if (shelves.isEmpty()) {
                                Hint("Nhập tên bài hát, nghệ sĩ hoặc album rồi nhấn tìm trên bàn phím.")
                            } else {
                                Column(verticalArrangement = Arrangement.spacedBy(8.dp)) {
                                    shelves.forEach { shelf ->
                                        val moods = shelf.items.filter { it.isTopic }
                                        if (moods.isNotEmpty()) {
                                            SectionHeading(shelf.title.ifBlank { "Tâm trạng & thể loại" })
                                            MoodShelf(moods, model)
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                if (model.songs.isEmpty()) {
                    Welcome(model)
                } else {
                    val scroll = rememberLazyListState()
                    MusicList(
                        Modifier.fillMaxSize(),
                        state = scroll,
                        contentPadding = feedPadding()
                    ) {
                        item { SectionHeading(if (query.isBlank()) "Nghe gần đây" else "${localResult.size} kết quả") }
                        if (localResult.isEmpty()) item { Hint("Thử tên bài hát hoặc nghệ sĩ khác.") }
                        songRows(localResult, model)
                    }
                }
            }
        }
    }
}

@Composable
private fun ResultsPage(model: PlayerModel, submitted: String, kind: Kind) {
    val request = Request(search = submitted, kind = kind)
    val columns = coverColumns()
    var results by remember(request) { mutableStateOf(model.discover.cached(request).takeIf { submitted.isNotBlank() }) }
    var retry by remember { mutableIntStateOf(0) }
    var searching by remember { mutableStateOf(false) }
    var searchError by remember(request) { mutableStateOf<String?>(null) }

    LaunchedEffect(submitted, kind, retry) {
        if (results != null) return@LaunchedEffect
        searching = true
        searchError = null
        try {
            results = model.discover.load(request)
        } catch (e: CancellationException) {
            throw e
        } catch (e: Exception) {
            searchError = e.message ?: "Không tìm được kết quả."
        } finally {
            searching = false
        }
    }

    val scroll = rememberLazyListState()
    val next = rememberNextPage(model.discover, request, results, scroll, !searching) { results = it }
    MusicList(
        Modifier.fillMaxSize(),
        state = scroll,
        contentPadding = feedPadding(),
        verticalArrangement = Arrangement.spacedBy(4.dp)
    ) {
        if (searching) {
            item {
                Box(Modifier.fillMaxWidth().height(88.dp), contentAlignment = Alignment.Center) {
                    ContainedLoadingIndicator(Modifier.size(38.dp))
                }
            }
        } else if (searchError != null) {
            item { Hint(searchError.orEmpty()); TextButton({ retry++ }, Modifier.padding(start = 16.dp).pressMotion()) { Text("Thử lại") } }
        } else if (results != null) {
            val shelves = results?.shelves.orEmpty().filter { it.items.isNotEmpty() }
            shelves.forEachIndexed { idx, shelf ->
                val topResult = idx == 0 && kind == Kind.All && !shelf.items.first().video
                if (!topResult && shelf.title.isNotBlank()) item { SectionHeading(shelf.title, Modifier.padding(top = 4.dp)) }
                if (topResult) {
                    item {
                        val top = shelf.items.first()
                        Surface(
                            Modifier.fillMaxWidth().padding(horizontal = 10.dp)
                                .pressMotion(.04f).clickable {
                                    model.openEntry(top, "search:top")
                                },
                            shape = RoundedCornerShape(18.dp),
                            color = MaterialTheme.colorScheme.surfaceContainerHigh
                        ) {
                            Row(
                                Modifier.padding(horizontal = 10.dp, vertical = 7.dp),
                                verticalAlignment = Alignment.CenterVertically,
                                horizontalArrangement = Arrangement.spacedBy(10.dp)
                            ) {
                                EntryArtwork(
                                    top,
                                    Modifier.size(54.dp).sharedArt("search:top")
                                        .clip(if (top.isArtist) CircleShape else RoundedCornerShape(20.dp))
                                )
                                Column(Modifier.weight(1f)) {
                                    Text(top.name, Modifier.sharedTitle("entry:search:top"), style = MaterialTheme.typography.titleMedium, fontWeight = FontWeight.ExtraBold, maxLines = 1, overflow = TextOverflow.Ellipsis)
                                    if (top.sub.isNotBlank()) Text(top.sub, style = MaterialTheme.typography.bodySmall, color = MaterialTheme.colorScheme.onSurfaceVariant, maxLines = 1, overflow = TextOverflow.Ellipsis)
                                }
                                Icon(Icons.Rounded.ChevronRight, null)
                            }
                        }
                    }
                }
                val source = "search:$kind:$idx"
                when (kind) {
                    Kind.Albums, Kind.Playlists, Kind.Community, Kind.Artists ->
                        coverRows(shelf.items, model, source, columns)
                    else -> entryRows(if (topResult) shelf.items.drop(1) else shelf.items, model, source)
                }
            }
            pageIndicator(next)
            if (shelves.isEmpty()) item { Hint("Không tìm thấy kết quả cho \"$submitted\".") }
        }
    }
}

@Composable
internal fun Hint(text: String) {
    Text(
        text,
        Modifier.padding(horizontal = 22.dp, vertical = 14.dp),
        color = MaterialTheme.colorScheme.onSurfaceVariant,
        style = MaterialTheme.typography.bodyMedium
    )
}

@Composable
internal fun SongInfo(song: Song, modifier: Modifier, selected: Boolean = false, shared: Boolean = false) {
    val tint by animateColorAsState(
        if (selected) MaterialTheme.colorScheme.primary else LocalContentColor.current,
        MaterialTheme.motionScheme.defaultEffectsSpec(),
        label = "Selected song"
    )
    Column(modifier) {
        Text(
            song.title,
            modifier = if (shared) Modifier.flight("title:player") else Modifier,
            style = MaterialTheme.typography.titleMedium,
            fontWeight = FontWeight.Bold,
            maxLines = 1,
            overflow = TextOverflow.Ellipsis,
            color = tint
        )
        Text(
            song.artist,
            modifier = if (shared) Modifier.flight("title:playerArtist") else Modifier,
            style = MaterialTheme.typography.bodySmall,
            maxLines = 1,
            color = LocalContentColor.current.copy(0.72f),
            overflow = TextOverflow.Ellipsis
        )
    }
}
