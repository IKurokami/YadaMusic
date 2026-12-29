@file:OptIn(ExperimentalMaterial3Api::class, ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import android.content.Intent
import android.content.ClipData
import android.content.ClipboardManager
import androidx.compose.animation.*
import androidx.compose.animation.core.*
import androidx.compose.foundation.*
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.*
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
import androidx.compose.ui.focus.FocusRequester
import androidx.compose.ui.focus.focusRequester
import androidx.compose.ui.graphics.*
import androidx.compose.ui.layout.ContentScale
import androidx.compose.ui.platform.LocalContext
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.input.ImeAction
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import kotlinx.coroutines.*

@Composable
private fun Thumbnail(item: Entry, modifier: Modifier) {
    val colors = MaterialTheme.colorScheme
    Box(modifier.clip(if (item.isArtist) CircleShape else RoundedCornerShape(18.dp))
        .background(colors.surfaceContainerHigh), Alignment.Center) {
        key(item.art) {
            val image by produceState(Online.cached(item.art)) {
                if (value == null && item.art.isNotEmpty()) value = Online.image(item.art)
            }
            Crossfade(image, animationSpec = tween(430), label = "Thumbnail") { art ->
                if (art == null) Icon(if (item.isArtist) Icons.Rounded.Person else Icons.Rounded.MusicNote,
                    null, Modifier.size(28.dp), tint = colors.primary)
                else Image(remember(art) { art.asImageBitmap() }, null, Modifier.fillMaxSize(),
                    contentScale = ContentScale.Crop)
            }
        }
    }
}

@Composable
internal fun Discover(model: PlayerModel) {
    val state = model.discover
    val page = state.page
    val keyboard = remember { FocusRequester() }
    Column(Modifier.fillMaxSize().imePadding()) {
        AnimatedContent(state.editing, label = "Online search") { editing ->
            if (editing) {
                val submit = { state.search(state.input) }
                TextField(state.input, { state.input = it.take(140) },
                    Modifier.padding(horizontal = 16.dp, vertical = 8.dp).fillMaxWidth()
                        .focusRequester(keyboard), shape = CircleShape, singleLine = true,
                    placeholder = { Text("Tìm trên YouTube Music", maxLines = 1) },
                    leadingIcon = { Action(Icons.AutoMirrored.Rounded.ArrowBack, "Quay lại") { state.editing = false } },
                    trailingIcon = { Action(Icons.Rounded.Search, "Tìm", state.input.isNotBlank(), click = submit) },
                    keyboardOptions = KeyboardOptions(imeAction = ImeAction.Search),
                    keyboardActions = KeyboardActions(onSearch = { submit() }),
                    colors = TextFieldDefaults.colors(focusedIndicatorColor = Color.Transparent,
                        unfocusedIndicatorColor = Color.Transparent))
                LaunchedEffect(Unit) { keyboard.requestFocus() }
            } else Row(Modifier.fillMaxWidth().heightIn(min = 68.dp).padding(start = 8.dp, end = 6.dp),
                verticalAlignment = Alignment.CenterVertically) {
                if (state.canGoBack) Action(Icons.AutoMirrored.Rounded.ArrowBack, "Quay lại", click = state::back)
                else Icon(Icons.Rounded.Explore, null, Modifier.padding(horizontal = 10.dp).size(32.dp),
                    tint = MaterialTheme.colorScheme.primary)
                Column(Modifier.weight(1f)) {
                    Text(if (state.canGoBack) page.title else "Khám phá", maxLines = 1,
                        style = MaterialTheme.typography.titleLarge, fontWeight = FontWeight.ExtraBold,
                        overflow = TextOverflow.Ellipsis)
                    Text("YouTube Music", style = MaterialTheme.typography.labelMedium,
                        color = MaterialTheme.colorScheme.onSurfaceVariant)
                }
                val item = page.detail
                if (item != null && !item.isTopic) Action(Icons.Rounded.MoreVert, "Tùy chọn") { state.selected = item }
                else FilledTonalIconToggleButton(page.topic == Topic.Saved,
                    { state.home(if (it) Topic.Saved else Topic.Discover) }) {
                    Icon(if (page.topic == Topic.Saved) Icons.Rounded.Bookmark else Icons.Rounded.BookmarkBorder,
                        "Đã lưu trên máy")
                }
                FilledIconButton({ state.input = page.search; state.editing = true }) {
                    Icon(Icons.Rounded.Search, "Tìm trên YouTube Music")
                }
            }
        }
        if (state.editing) Suggestions(state)
        else {
            if (page.detail == null && page.topic != Topic.Saved) {
                Row(Modifier.horizontalScroll(rememberScrollState()).padding(horizontal = 16.dp),
                    horizontalArrangement = Arrangement.spacedBy(8.dp)) {
                    if (page.search.isBlank()) Topic.entries.filterNot { it == Topic.Saved }.forEach { choice ->
                        FilterChip(page.topic == choice, { state.home(choice) }, { Text(choice.title) })
                    } else Kind.entries.forEach { choice ->
                        FilterChip(page.kind == choice, { state.search(page.search, choice) }, { Text(choice.title) })
                    }
                }
            }
            AnimatedContent(page, Modifier.weight(1f), label = "Browse catalog", transitionSpec = {
                ((fadeIn(tween(230, 80)) + slideInHorizontally { it / 8 }) togetherWith
                    (fadeOut(tween(150)) + scaleOut(tween(175), .96f))).using(null)
            }) { request -> CatalogResults(request, state) }
        }
    }
    state.selected?.let { item -> EntryActions(item, model) }
}

@Composable
private fun Suggestions(state: Discovery) {
    val query = state.input.trim()
    val prompts by produceState<List<String>>(emptyList(), query) {
        value = emptyList()
        if (query.length >= 2) {
            delay(350)
            try { value = Online.suggestions(query) }
            catch (e: CancellationException) { throw e }
            catch (_: Exception) { /* The explicit submit action stays available. */ }
        }
    }
    LazyColumn {
        if (query.isBlank()) item { Hint("Nhập tên bài hát, album, danh sách phát hoặc nghệ sĩ.") }
        else items((listOf(query) + prompts).distinct()) { term ->
            ListItem(content = { Text(term, maxLines = 1, overflow = TextOverflow.Ellipsis) },
                leadingContent = { Icon(Icons.Rounded.Search, null) },
                modifier = Modifier.clickable { state.search(term) })
        }
    }
}

@Composable
private fun CatalogResults(request: Request, state: Discovery) {
    val bookmarks = request.topic == Topic.Saved
    var content by remember(request) { mutableStateOf(state.cached(request)) }
    var loading by remember(request) { mutableStateOf(!bookmarks && content == null) }
    var error by remember(request) { mutableStateOf(false) }
    var version by remember(request) { mutableIntStateOf(0) }
    var append by remember(request) { mutableStateOf(false) }
    fun refresh(next: Boolean = false) {
        append = next
        version++
    }
    LaunchedEffect(request, version) {
        if (bookmarks || (version == 0 && content != null)) return@LaunchedEffect
        loading = true
        error = false
        try { content = state.load(request, if (append) content else null) }
        catch (e: CancellationException) { throw e }
        catch (_: Exception) { error = true }
        finally { loading = false }
    }
    val data = if (bookmarks) listOf(Shelf("Đã lưu trên máy", state.saved), Shelf("Đã xem gần đây", state.recent))
        .filter { it.items.isNotEmpty() } else content?.shelves.orEmpty()
    val scroll = rememberLazyListState()
    val feed = request.detail == null && request.search.isBlank() && !bookmarks
    LazyColumn(Modifier.fillMaxSize().fadingEdges(scroll), state = scroll,
        contentPadding = PaddingValues(bottom = 24.dp)) {
        val detail = request.detail
        if (detail != null && !detail.isTopic) item {
            val colors = MaterialTheme.colorScheme
            Row(Modifier.padding(horizontal = 16.dp, vertical = 8.dp).fillMaxWidth().clip(RoundedCornerShape(26.dp))
                .background(Brush.horizontalGradient(listOf(colors.secondaryContainer, colors.surfaceContainer)))
                .clickable { state.selected = detail }.padding(12.dp),
                verticalAlignment = Alignment.CenterVertically) {
                Thumbnail(detail, Modifier.size(94.dp))
                Column(Modifier.weight(1f).padding(start = 16.dp)) {
                    Label(detail.name)
                    if (detail.sub.isNotBlank()) Text(detail.sub, maxLines = 2,
                        overflow = TextOverflow.Ellipsis, style = MaterialTheme.typography.bodyMedium)
                }
            }
        }
        val sections = when {
            request == Request() -> data.sortedBy { it.items.firstOrNull()?.isTopic == true }
            detail?.video == true -> data.map { shelf ->
                Shelf("Gợi ý cùng bài", shelf.items.filterNot { it.id == detail.id })
            }
            else -> data
        }
        sections.forEachIndexed { index, shelf ->
            val entries = shelf.items
            if (entries.isEmpty()) return@forEachIndexed
            if (shelf.title.isNotBlank() || (bookmarks && index == 0)) item {
                Row(Modifier.padding(start = 18.dp, end = 12.dp, top = 12.dp, bottom = 10.dp),
                    verticalAlignment = Alignment.CenterVertically) {
                    Label(shelf.title, Modifier.weight(1f))
                    if (bookmarks && shelf.title == "Đã xem gần đây")
                        TextButton(state::clearRecent) { Text("Xóa lịch sử") }
                }
            }
            when {
                entries.first().isTopic -> items(entries.chunked(2)) { pair ->
                    Row(Modifier.fillMaxWidth().padding(horizontal = 16.dp, vertical = 4.dp),
                        horizontalArrangement = Arrangement.spacedBy(8.dp)) {
                        pair.forEach { topic ->
                            val accent = Color.hsv((topic.name.hashCode().ushr(2) % 360).toFloat(), .62f, .96f)
                            Surface(Modifier.weight(1f).clip(RoundedCornerShape(20.dp)).clickable { state.open(topic) },
                                color = MaterialTheme.colorScheme.surfaceContainerHigh) {
                                Row(Modifier.background(Brush.horizontalGradient(listOf(accent.copy(.4f),
                                    Color.Transparent))).padding(horizontal = 14.dp, vertical = 18.dp)) {
                                    Text(topic.name, maxLines = 2, fontWeight = FontWeight.Bold)
                                }
                            }
                        }
                        if (pair.size == 1) Spacer(Modifier.weight(1f))
                    }
                }
                feed && (request.topic == Topic.Discover || sections.size > 1 && index == 0) -> item {
                    LazyRow(contentPadding = PaddingValues(horizontal = 16.dp),
                        horizontalArrangement = Arrangement.spacedBy(14.dp)) {
                        itemsIndexed(entries, key = { _, it -> it.key }) { i, entry ->
                            val width = if (index == 0) 248.dp else 164.dp
                            Column(Modifier.width(width).clip(RoundedCornerShape(18.dp))
                                .combinedClickable(onClick = { if (entry.video) state.selected = entry else state.open(entry) },
                                    onLongClick = { state.selected = entry })) {
                                Box {
                                    Thumbnail(entry, Modifier.width(width).height(if (index == 0) 155.dp else 140.dp))
                                    if (index == 0 && request.topic == Topic.Discover)
                                        Surface(Modifier.padding(10.dp), CircleShape, color = MaterialTheme.colorScheme.primaryContainer) {
                                            Text((i + 1).toString().padStart(2, '0'),
                                                Modifier.padding(horizontal = 12.dp, vertical = 5.dp), fontWeight = FontWeight.Bold)
                                        }
                                }
                                Text(entry.name, Modifier.padding(top = 8.dp), maxLines = 2, overflow = TextOverflow.Ellipsis,
                                    fontWeight = FontWeight.Bold, lineHeight = 20.sp)
                                Text(entry.sub, style = MaterialTheme.typography.bodySmall, maxLines = 1,
                                    overflow = TextOverflow.Ellipsis, color = MaterialTheme.colorScheme.onSurfaceVariant)
                            }
                        }
                    }
                }
                else -> itemsIndexed(entries, key = { _, it -> "$index/${it.key}" }) { i, item ->
                    Row(Modifier.animateItem().fillMaxWidth().combinedClickable(
                        onClick = { if (item.video) state.selected = item else state.open(item) },
                        onLongClick = { state.selected = item }).padding(start = 16.dp, end = 6.dp, top = 7.dp, bottom = 7.dp),
                        verticalAlignment = Alignment.CenterVertically) {
                        if (request.topic == Topic.Charts && item.art.isNotBlank())
                            Text("${i+1}", Modifier.width(32.dp), fontWeight = FontWeight.Bold)
                        if (item.art.isNotBlank()) Thumbnail(item, Modifier.size(56.dp))
                        else Text("${i+1}", Modifier.width(32.dp), color = MaterialTheme.colorScheme.primary)
                        Column(Modifier.weight(1f).padding(horizontal = 12.dp)) {
                            Text(item.name, maxLines = 2, overflow = TextOverflow.Ellipsis,
                                fontWeight = FontWeight.Bold, lineHeight = 20.sp)
                            if (item.sub.isNotEmpty()) Text(item.sub, maxLines = 1, overflow = TextOverflow.Ellipsis,
                                color = MaterialTheme.colorScheme.onSurfaceVariant, style = MaterialTheme.typography.bodySmall)
                        }
                        Action(Icons.Rounded.MoreVert, "Tùy chọn ${item.name}") { state.selected = item }
                    }
                }
            }
        }
        item {
            Column(Modifier.fillMaxWidth().padding(16.dp), horizontalAlignment = Alignment.CenterHorizontally) {
                when {
                    loading -> LoadingIndicator(Modifier.size(54.dp))
                    error -> {
                        Hint("Không tải được YouTube Music. Hãy kiểm tra kết nối hoặc thử lại sau.")
                        FilledTonalButton({ refresh(append) }) { Text("Thử lại") }
                    }
                    bookmarks && data.isEmpty() -> Hint("Bạn có thể lưu bài hát, nghệ sĩ, album và danh sách từ menu của từng mục.")
                    data.isEmpty() -> {
                        Hint("Chưa có kết quả cho mục này.")
                        TextButton({ refresh() }) { Text("Tải lại") }
                    }
                    content?.more?.isNotBlank() == true -> FilledTonalButton({ refresh(true) }) { Text("Xem thêm") }
                    !bookmarks -> TextButton({ refresh() }) { Text("Làm mới") }
                }
            }
        }
    }
}

@Composable
private fun EntryActions(item: Entry, model: PlayerModel) {
    val context = LocalContext.current
    val state = model.discover
    val saved = state.saved.any { it.key == item.key }
    fun dismiss() { state.selected = null }
    fun shareLink() {
        val intent = Intent.createChooser(Intent(Intent.ACTION_SEND)
            .setType("text/plain").putExtra(Intent.EXTRA_TEXT, item.url), "Chia sẻ")
        try {
            context.startActivity(intent)
        } catch (_: android.content.ActivityNotFoundException) {
            model.notifyUser("Không có ứng dụng phù hợp để mở liên kết.")
        }
        dismiss()
    }
    ModalBottomSheet(onDismissRequest = ::dismiss, sheetState = rememberBottomSheetState(
        SheetValue.Hidden, setOf(SheetValue.Hidden, SheetValue.Expanded))) {
        Column(Modifier.verticalScroll(rememberScrollState()).padding(bottom = 18.dp)) {
            Row(Modifier.padding(horizontal = 20.dp), verticalAlignment = Alignment.CenterVertically) {
                Thumbnail(item, Modifier.size(76.dp))
                Column(Modifier.padding(start = 14.dp).weight(1f)) {
                    Text(item.name, maxLines = 3, overflow = TextOverflow.Ellipsis, fontWeight = FontWeight.Bold)
                    Text(item.sub, maxLines = 2, overflow = TextOverflow.Ellipsis, style = MaterialTheme.typography.bodySmall)
                }
            }
            Button({
                val clipboard = context.getSystemService(ClipboardManager::class.java)
                if (clipboard != null) {
                    clipboard.setPrimaryClip(ClipData.newPlainText(item.name, item.url))
                    if (android.os.Build.VERSION.SDK_INT < 33) model.notifyUser("Đã sao chép liên kết")
                    dismiss()
                } else model.notifyUser("Không thể sao chép liên kết")
            }, Modifier.padding(16.dp).fillMaxWidth().heightIn(min = 52.dp)) {
                Icon(Icons.Rounded.ContentCopy, null)
                Spacer(Modifier.width(10.dp))
                Text("Sao chép liên kết")
            }
            if (item != state.page.detail)
                Option(if (item.video) Icons.Rounded.Radio else Icons.Rounded.Explore,
                    if (item.video) "Radio theo bài hát" else "Xem chi tiết") { state.open(item) }
            Option(if (saved) Icons.Rounded.Bookmark else Icons.Rounded.BookmarkBorder,
                if (saved) "Bỏ lưu trên máy" else "Lưu trên máy") {
                state.toggle(item)
                dismiss()
                model.notifyUser(if (saved) "Đã bỏ lưu" else "Đã lưu trong Khám phá")
            }
            if (item.artist.isNotEmpty()) Option(Icons.Rounded.Person, "Xem nghệ sĩ", item.artistName) {
                state.open(Entry(item.artist, item.artistName))
            }
            if (item.album.isNotEmpty()) Option(Icons.Rounded.Album, "Xem album", item.albumName) {
                state.open(Entry(item.album, item.albumName, art = item.art))
            }
            Option(Icons.Rounded.Share, "Chia sẻ liên kết") { shareLink() }
        }
    }
}
