@file:OptIn(ExperimentalMaterial3Api::class, ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import android.content.ClipData
import android.content.ClipboardManager
import android.content.Intent
import androidx.compose.foundation.*
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.pager.rememberPagerState
import androidx.activity.compose.PredictiveBackHandler
import androidx.compose.foundation.lazy.*
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.automirrored.rounded.PlaylistPlay
import androidx.compose.material.icons.automirrored.rounded.QueueMusic
import androidx.compose.material.icons.rounded.*
import androidx.compose.material3.*
import androidx.compose.ui.input.nestedscroll.nestedScroll
import androidx.compose.material3.carousel.HorizontalMultiBrowseCarousel
import androidx.compose.material3.carousel.rememberCarouselState
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.draw.drawWithCache
import androidx.compose.ui.graphics.Brush
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.ui.platform.LocalContext
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.text.style.TextAlign
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import kotlinx.coroutines.CancellationException
import kotlinx.coroutines.launch

@Composable
internal fun Discover(model: PlayerModel, backEnabled: Boolean) {
    val state = model.discover
    val topics = listOf(Topic.Discover, Topic.New, Topic.Charts, Topic.Moods)
    val pager = rememberPagerState(topics.indexOf(state.page.topic).coerceAtLeast(0)) { topics.size }
    val spring = MaterialTheme.motionScheme.defaultSpatialSpec<Float>()
    val scope = rememberCoroutineScope()

    LaunchedEffect(state.page) {
        val target = topics.indexOf(state.page.topic)
        if (target >= 0 && target != pager.settledPage) pager.animateScrollToPage(target, animationSpec = spring)
    }
    LaunchedEffect(pager) {
        snapshotFlow { pager.settledPage }.collect { state.home(topics[it]) }
    }
    PredictiveBackHandler(backEnabled && pager.settledPage > 0) { events ->
        val from = pager.settledPage
        var committed = false
        try {
            pager.scroll {
                events.collect { event ->
                    val position = from - event.progress.coerceIn(0f, 1f)
                    val remaining = position - pager.currentPage - pager.currentPageOffsetFraction
                    scrollBy(remaining * (pager.layoutInfo.pageSize + pager.layoutInfo.pageSpacing))
                }
                committed = true
            }
        } finally {
            val target = if (committed) (from - 1).coerceAtLeast(0) else from
            scope.launch { pager.animateScrollToPage(target, animationSpec = spring) }
        }
    }
    Column(Modifier.fillMaxSize()) {
        BrowseHeader {
            Row(Modifier.fillMaxWidth().padding(end = 4.dp), verticalAlignment = Alignment.CenterVertically) {
                PageTabs(pager, topics, { it.title }, Modifier.weight(1f))
                Action(Icons.Rounded.BookmarkBorder, "Đã lưu") { model.navigation.push(SavedPage) }
            }
        }
        SwipePages(pager, topics, Modifier.weight(1f)) { CatalogResults(Request(it), model) }
    }
}

@Composable
internal fun SavedScreen(model: PlayerModel) {
    Column(Modifier.fillMaxSize()) {
        DetailBar(model, "Đã lưu")
        CatalogResults(Request(Topic.Saved), model)
    }
}

@Composable
internal fun CatalogDetailPage(model: PlayerModel, detail: CatalogDetail) {
    val request = Request(detail = detail.entry)
    if (detail.hasProfile) {
        CatalogResults(request, model, detail.source)
        return
    }
    val category = when {
        detail.entry.isTopic -> detail.entry.name
        else -> "Radio"
    }
    Column(Modifier.fillMaxSize()) {
        DetailBar(model, category)
        CatalogResults(request, model, detail.source)
    }
}

@Composable
private fun CatalogResults(request: Request, model: PlayerModel, source: String? = null) {
    val state = model.discover
    val columns = coverColumns()
    val bookmarks = request.topic == Topic.Saved
    var content by remember(request) { mutableStateOf(state.cached(request)) }
    var loading by remember(request) { mutableStateOf(!bookmarks && content == null) }
    var errorMsg by remember(request) { mutableStateOf<String?>(null) }
    var version by remember(request) { mutableIntStateOf(0) }
    fun refresh() { version++ }
    LaunchedEffect(request, version) {
        if (bookmarks || (version == 0 && content != null)) return@LaunchedEffect
        loading = true
        errorMsg = null
        try { content = state.load(request, refresh = version > 0) }
        catch (e: CancellationException) { throw e }
        catch (e: Exception) { errorMsg = e.message ?: "Không tải được YouTube Music." }
        finally { loading = false }
    }

    val data = if (bookmarks) {
        listOf(Shelf("Đã lưu trên máy", state.saved), Shelf("Đã xem gần đây", state.recent))
            .filter { it.items.isNotEmpty() }
    } else content?.shelves.orEmpty()

    val scroll = rememberLazyListState()
    val detail = request.detail
    val next = rememberNextPage(state, request, content, scroll,
        !bookmarks && !loading && errorMsg == null) { content = it }
    val feed = detail == null && request.search.isBlank() && !bookmarks

    if (detail != null && detail.hasProfile) {
        OnlineProfile(model, request, detail, source, content, scroll) {
            pageIndicator(next)
            if (loading || errorMsg != null || data.isEmpty()) item(key = "profile_status") {
                Column(Modifier.fillMaxWidth().padding(12.dp), horizontalAlignment = Alignment.CenterHorizontally) {
                    if (loading) ContainedLoadingIndicator(Modifier.size(44.dp))
                    else {
                        Hint(errorMsg ?: "Chưa có bài hát để hiển thị.")
                        TextButton({ refresh() }, Modifier.pressMotion()) { Text("Thử lại") }
                    }
                }
            }
        }
        return
    }

    MusicList(
        Modifier.fillMaxSize(),
        state = scroll,
        contentPadding = feedPadding(),
        verticalArrangement = Arrangement.spacedBy(4.dp)
    ) {
        if (detail?.video == true) {
            item(key = "radio_header") {
                val tracks = remember(data) { data.flatMap { it.items }.filter { it.video } }
                RadioHeader(detail, source, tracks, model)
            }
        }

        val sections = when {
            request.topic == Topic.Discover && detail == null && request.search.isBlank() ->
                data.sortedBy { it.items.firstOrNull()?.isTopic == true }
            detail?.video == true -> listOf(Shelf("", data.flatMap { it.items }.filterNot { it.id == detail.id }))
            else -> data
        }

        sections.forEachIndexed { idx, shelf ->
            val entries = shelf.items
            if (entries.isEmpty()) return@forEachIndexed

            if (entries.first().isTopic) {
                item(key = "moods:$idx") {
                    Column(verticalArrangement = Arrangement.spacedBy(8.dp)) {
                        if (shelf.title.isNotBlank()) SectionHeading(shelf.title)
                        MoodShelf(entries, model)
                    }
                }
            } else if (feed && idx == 0) {
                item(key = "explore_hero:$idx") {
                    Column(verticalArrangement = Arrangement.spacedBy(5.dp)) {
                        if (shelf.title.isNotBlank()) SectionHeading(shelf.title)
                        val carouselState = rememberCarouselState { entries.size }
                        val group = rememberMotionGroup(gap = 6f)
                        HorizontalMultiBrowseCarousel(
                            state = carouselState,
                            flingBehavior = androidx.compose.material3.carousel.CarouselDefaults.multiBrowseFlingBehavior(
                                state = carouselState,
                                decayAnimationSpec = remember { androidx.compose.animation.core.exponentialDecay(frictionMultiplier = 0.58f) },
                                snapAnimationSpec = androidx.compose.animation.core.spring(dampingRatio = 0.90f, stiffness = 260f)
                            ),
                            preferredItemWidth = 206.dp,
                            itemSpacing = 10.dp,
                            contentPadding = PaddingValues(horizontal = 10.dp),
                            modifier = Modifier.fillMaxWidth().nestedScroll(group).height(178.dp)
                        ) { i ->
                            val entry = entries[i]
                            Box(
                                Modifier.fillMaxSize()
                                    .motionBody(group, i, .065f).maskClip(RoundedCornerShape(28.dp))
                                    .combinedClickable(
                                        interactionSource = remember { androidx.compose.foundation.interaction.MutableInteractionSource() },
                                        indication = null,
                                        onClick = { if (entry.video) model.playOnline(entries, i) else model.openEntry(entry, "explore:${request.topic}:$idx:$i") },
                                        onLongClick = { state.selected = entry }
                                    )
                            ) {
                                EntryArtwork(entry, Modifier.fillMaxSize().sharedArt("explore:${request.topic}:$idx:$i"))
                                // The carousel changes its mask on every drag frame. Only
                                // invalidate the gradient and two label layers.
                                val mask = carouselItemDrawInfo
                                val labelAlpha = {
                                    val span = (mask.maxSize - mask.minSize).coerceAtLeast(1f)
                                    ((mask.size - mask.minSize - .52f * span) / (.48f * span)).coerceIn(0f, 1f)
                                }
                                Spacer(Modifier.fillMaxSize().drawWithCache {
                                    val gradient = Brush.verticalGradient(.5f to Color.Transparent,
                                        1f to Color(0xE00E0C08))
                                    onDrawBehind { drawRect(gradient, alpha = labelAlpha()) }
                                })
                                if (request.topic == Topic.Charts) {
                                    Surface(
                                        Modifier.padding(12.dp).align(Alignment.TopStart)
                                            .graphicsLayer { alpha = labelAlpha() },
                                        shape = CircleShape,
                                        color = MaterialTheme.colorScheme.primary
                                    ) {
                                        Text(
                                            if (i < 9) "0${i + 1}" else (i + 1).toString(),
                                            Modifier.padding(horizontal = 10.dp, vertical = 4.dp),
                                            color = MaterialTheme.colorScheme.onPrimary,
                                            style = MaterialTheme.typography.labelMedium,
                                            fontWeight = FontWeight.ExtraBold
                                        )
                                    }
                                }
                                Column(
                                    Modifier.align(Alignment.BottomStart).padding(14.dp)
                                        .graphicsLayer { alpha = labelAlpha() }
                                ) {
                                    Text(
                                        entry.name,
                                        color = Color.White,
                                        style = MaterialTheme.typography.titleMedium,
                                        fontWeight = FontWeight.ExtraBold,
                                        maxLines = 2,
                                        overflow = TextOverflow.Ellipsis
                                    )
                                    if (entry.sub.isNotBlank()) Text(
                                        entry.sub,
                                        color = Color.White.copy(0.8f),
                                        style = MaterialTheme.typography.labelSmall,
                                        maxLines = 1,
                                        overflow = TextOverflow.Ellipsis
                                    )
                                }
                            }
                        }
                    }
                }
            } else {
                val rowSource = "catalog:${request.hashCode()}:$idx"
                if (shelf.title.isNotBlank()) {
                    item(key = "heading:$idx") {
                        Row(Modifier.fillMaxWidth().padding(top = 10.dp, end = 12.dp),
                            verticalAlignment = Alignment.CenterVertically) {
                            SectionHeading(shelf.title, Modifier.weight(1f))
                            if (bookmarks && shelf.title == "Đã xem gần đây") {
                                TextButton(state::clearRecent, Modifier.pressMotion()) { Text("Xóa lịch sử") }
                            }
                        }
                    }
                }
                if (feed && entries.count { it.video } >= 4 && request.topic != Topic.Charts) {
                    item(key = "tracks:$rowSource", contentType = "three-tracks") { HorizontalTrackRows(entries, model, rowSource) }
                } else if (entries.size > 1 && request.topic != Topic.Charts && entries.none { it.video }) {
                    coverRows(entries, model, rowSource, columns)
                } else {
                    entryRows(entries, model, rowSource, showRank = request.topic == Topic.Charts)
                }
            }
        }

        pageIndicator(next)
        if (content?.more.isNullOrBlank() || errorMsg != null) item {
            Column(Modifier.fillMaxWidth().padding(6.dp), horizontalAlignment = Alignment.CenterHorizontally) {
                when {
                    loading -> ContainedLoadingIndicator(Modifier.size(56.dp))
                    errorMsg != null -> {
                        Hint(errorMsg.orEmpty())
                        FilledTonalButton({ refresh() }, Modifier.pressMotion()) { Text("Thử lại") }
                    }
                    bookmarks && data.isEmpty() -> {
                        ExpressiveBadge(
                            polygon = MaterialShapes.Cookie12Sided,
                            containerColor = MaterialTheme.colorScheme.surfaceContainerHigh,
                            contentColor = MaterialTheme.colorScheme.primary,
                            size = 78.dp
                        ) { Icon(Icons.Rounded.BookmarkBorder, null, Modifier.size(34.dp)) }
                        Hint("Lưu bài hát, nghệ sĩ, album hoặc danh sách phát từ menu của từng mục.")
                    }
                    data.isEmpty() -> {
                        Hint("Chưa có kết quả cho mục này.")
                        TextButton({ refresh() }, Modifier.pressMotion()) { Text("Tải lại") }
                    }
                    !bookmarks && !next.loading && !next.failed -> TextButton({ refresh() }, Modifier.pressMotion()) {
                        Icon(Icons.Rounded.Refresh, null, Modifier.size(18.dp))
                        Spacer(Modifier.width(6.dp))
                        Text("Làm mới")
                    }
                }
            }
        }
    }
}

@Composable
private fun RadioHeader(seed: Entry, source: String?, tracks: List<Entry>, model: PlayerModel) {
    val colors = MaterialTheme.colorScheme
    Row(Modifier.fillMaxWidth().padding(horizontal = 10.dp, vertical = 3.dp)
        .clip(RoundedCornerShape(20.dp)).background(colors.secondaryContainer)
        .padding(start = 8.dp, top = 8.dp, bottom = 8.dp, end = 2.dp),
        verticalAlignment = Alignment.CenterVertically) {
        EntryArtwork(seed, Modifier.size(60.dp).sharedArt(source).clip(RoundedCornerShape(14.dp)))
        Column(Modifier.weight(1f).padding(horizontal = 10.dp)) {
            Text(seed.name, color = colors.onSecondaryContainer, maxLines = 2,
                overflow = TextOverflow.Ellipsis, style = MaterialTheme.typography.titleSmall,
                fontWeight = FontWeight.Bold)
            if (seed.sub.isNotBlank()) Text(seed.sub, color = colors.onSecondaryContainer.copy(.76f),
                maxLines = 1, overflow = TextOverflow.Ellipsis, style = MaterialTheme.typography.bodySmall)
        }
        FilledIconButton({ model.playOnline(listOf(seed) + tracks.filterNot { it.id == seed.id }) }, Modifier.pressMotion(.12f)) {
            Icon(Icons.Rounded.PlayArrow, "Phát radio")
        }
        Action(Icons.Rounded.MoreVert, "Tùy chọn radio", tint = colors.onSecondaryContainer) {
            model.discover.selected = seed
        }
    }
}

@Composable
internal fun EntryActionsSheet(item: Entry, model: PlayerModel) {
    val context = LocalContext.current
    val state = model.discover
    val scope = rememberCoroutineScope()
    val saved = state.saved.any { it.key == item.key }
    val signedIn = YtBackend.session.isSignedIn()
    fun dismiss() { state.selected = null }
    fun shareLink() {
        val intent = Intent.createChooser(
            Intent(Intent.ACTION_SEND).setType("text/plain").putExtra(Intent.EXTRA_TEXT, item.url),
            "Chia sẻ"
        )
        runCatching { context.startActivity(intent) }
            .onFailure { model.notifyUser("Không có ứng dụng phù hợp để mở liên kết.") }
        dismiss()
    }
    ModalBottomSheet(
        onDismissRequest = ::dismiss,
        sheetState = rememberBottomSheetState(SheetValue.Hidden, setOf(SheetValue.Hidden, SheetValue.Expanded)),
        containerColor = MaterialTheme.colorScheme.surfaceContainerLow
    ) {
        Column(Modifier.verticalScroll(rememberScrollState()).padding(bottom = 18.dp)) {
            Row(Modifier.padding(horizontal = 20.dp), verticalAlignment = Alignment.CenterVertically) {
                EntryArtwork(
                    item,
                    Modifier.size(72.dp).clip(if (item.isArtist) CircleShape else RoundedCornerShape(18.dp))
                )
                Column(Modifier.padding(start = 14.dp).weight(1f)) {
                    Text(item.name, maxLines = 2, overflow = TextOverflow.Ellipsis, fontWeight = FontWeight.ExtraBold)
                    if (item.sub.isNotBlank()) Text(
                        item.sub,
                        maxLines = 2,
                        overflow = TextOverflow.Ellipsis,
                        style = MaterialTheme.typography.bodySmall,
                        color = MaterialTheme.colorScheme.onSurfaceVariant
                    )
                }
            }
            if (item.video) {
                Button(
                    onClick = { model.playOnline(listOf(item)); dismiss() },
                    modifier = Modifier.padding(start = 16.dp, end = 16.dp, top = 14.dp)
                        .fillMaxWidth().heightIn(min = 52.dp).pressMotion(),
                    colors = ButtonDefaults.buttonColors(
                        containerColor = MaterialTheme.colorScheme.secondary,
                        contentColor = MaterialTheme.colorScheme.onSecondary
                    )
                ) {
                    Icon(Icons.Rounded.PlayArrow, null)
                    Spacer(Modifier.width(8.dp))
                    Text("Phát ngay", fontWeight = FontWeight.Bold)
                }
                Option(Icons.AutoMirrored.Rounded.PlaylistPlay, "Phát tiếp theo") {
                    model.enqueueOnline(item, true); dismiss()
                }
                Option(Icons.AutoMirrored.Rounded.QueueMusic, "Thêm vào hàng đợi") {
                    model.enqueueOnline(item, false); dismiss()
                }
                if (signedIn) Option(Icons.Rounded.Favorite, "Thích trên YouTube Music") {
                    dismiss()
                    scope.launch {
                        runCatching { YtBackend.client.rateLike(item.id, true) }
                            .onSuccess { model.notifyUser("Đã thích trên YouTube Music") }
                            .onFailure { model.notifyUser(it.message ?: "Không thích được bài này.") }
                    }
                }
            }
            if (item != (model.navigation.page as? CatalogDetail)?.entry) {
                Option(
                    if (item.video) Icons.Rounded.Radio else Icons.Rounded.Explore,
                    if (item.video) "Radio theo bài hát" else "Xem chi tiết"
                ) {
                    model.openEntry(item)
                }
            }
            Option(
                if (saved) Icons.Rounded.Bookmark else Icons.Rounded.BookmarkBorder,
                if (saved) "Bỏ lưu trên máy" else "Lưu trên máy"
            ) {
                state.toggle(item)
                dismiss()
                model.notifyUser(if (saved) "Đã bỏ lưu" else "Đã lưu trong Khám phá")
            }
            if (item.artist.isNotEmpty()) Option(Icons.Rounded.Person, "Xem nghệ sĩ", item.artistName) {
                model.openEntry(Entry(item.artist, item.artistName))
            }
            if (item.album.isNotEmpty()) Option(Icons.Rounded.Album, "Xem album", item.albumName) {
                model.openEntry(Entry(item.album, item.albumName, art = item.art))
            }
            Option(Icons.Rounded.ContentCopy, "Sao chép liên kết") {
                val clipboard = context.getSystemService(ClipboardManager::class.java)
                if (clipboard != null) {
                    clipboard.setPrimaryClip(ClipData.newPlainText(item.name, item.url))
                    if (android.os.Build.VERSION.SDK_INT < 33) model.notifyUser("Đã sao chép liên kết")
                    dismiss()
                } else model.notifyUser("Không thể sao chép liên kết")
            }
            Option(Icons.Rounded.Share, "Chia sẻ liên kết") { shareLink() }
        }
    }
}
