@file:OptIn(ExperimentalMaterial3Api::class, ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import androidx.compose.foundation.*
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.*
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.rounded.*
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.runtime.saveable.rememberSaveable
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.platform.LocalContext
import androidx.compose.ui.platform.LocalResources
import androidx.compose.ui.graphics.CompositingStrategy
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp

import androidx.compose.material.icons.automirrored.rounded.ArrowBack
import androidx.compose.animation.*
import androidx.compose.animation.core.*
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.ui.graphics.Brush
import androidx.compose.ui.graphics.asImageBitmap
import androidx.compose.ui.graphics.drawscope.Stroke
import androidx.compose.ui.graphics.drawscope.rotate
import androidx.compose.ui.layout.ContentScale
import android.graphics.BitmapFactory
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.withContext

// Keep the full-resolution launcher resource out of the UI render path.
@Composable
internal fun Brand(modifier: Modifier) {
    val resources = LocalResources.current
    val mark = remember(resources) {
        BitmapFactory.decodeResource(resources, R.drawable.yada,
            BitmapFactory.Options().apply { inSampleSize = 8 }).asImageBitmap()
    }
    Image(mark, null, modifier)
}

@Composable
internal fun rememberSleeve(song: Song?): Sleeve? = key(song?.id) {
    val context = LocalContext.current
    val sleeve by produceState(song?.let { Covers.cached(it.id) }) {
        if (value == null && song != null) {
            value = withContext(Dispatchers.IO) { Covers.load(context, song.id) }
        }
    }
    sleeve
}

internal fun Song.hue(): Float {
    val hash = title.hashCode() * 0x9E3779B9.toInt()
    return ((hash ushr 8) % 360).toFloat()
}

@Composable
internal fun Cover(song: Song?, modifier: Modifier, hero: Boolean = false,
                   sleeve: Sleeve? = rememberSleeve(song)) {
    val colors = MaterialTheme.colorScheme
    val image = sleeve?.bitmap
    val reveal by animateFloatAsState(if (image == null) 0f else 1f,
        MaterialTheme.motionScheme.defaultEffectsSpec(), label = "Embedded artwork")
    Box(modifier, contentAlignment = Alignment.Center) {
        if (image == null || reveal < 1f) {
            if (song != null) {
                Horizon(song, Modifier.fillMaxSize().clip(RoundedCornerShape(if (hero) 14 else 24)))
            } else Canvas(Modifier.fillMaxSize().clip(MaterialShapes.Cookie12Sided.toShape())) {
                val r = size.minDimension / 2
                val primary = colors.primary
                val highlight = colors.tertiaryContainer
                drawRect(Brush.linearGradient(listOf(primary, highlight, primary)))
                drawCircle(Color(0xFF21162C), r * .84f)
                rotate(-32f) {
                    repeat(12) { i ->
                        drawCircle(Color.White.copy(alpha = if (i % 3 == 0) .17f else .07f),
                            r * (.42f + i * .035f), style = Stroke(r * .008f))
                    }
                    repeat(2) {
                        drawArc(Color.White.copy(.09f), it * 180f, 32f, true,
                            topLeft = center * .16f, size = size * .84f)
                    }
                }
                drawCircle(Brush.linearGradient(listOf(highlight, primary)), .39f * r)
                drawCircle(Color(0xFFFFF4EC), r * .29f)
            }
            if (song == null) Brand(Modifier.fillMaxSize(.2f))
        }
        if (image != null) Image(image.asImageBitmap(), null,
            Modifier.fillMaxSize().clip(RoundedCornerShape(if (hero) 14 else 24))
                .graphicsLayer { alpha = reveal.coerceIn(0f, 1f) },
            contentScale = ContentScale.Crop)
    }
}

@Composable
private fun Welcome(model: PlayerModel) {
    val entrance = remember { MutableTransitionState(false).apply { targetState = true } }
    val motion = MaterialTheme.motionScheme
    Column(Modifier.fillMaxSize().verticalScroll(rememberScrollState())
        .padding(horizontal = 22.dp, vertical = 14.dp), horizontalAlignment = Alignment.CenterHorizontally) {
        Surface(shape = RoundedCornerShape(40.dp), color = MaterialTheme.colorScheme.surfaceContainerHigh) {
            Column(Modifier.fillMaxWidth().padding(26.dp), horizontalAlignment = Alignment.CenterHorizontally) {
                AnimatedVisibility(entrance, enter = fadeIn(tween(380)) +
                    scaleIn(motion.slowSpatialSpec(), .66f) + slideInVertically { it / 8 }) {
                    Cover(null, Modifier.widthIn(max = 260.dp).fillMaxWidth(.9f).aspectRatio(1f), true)
                }
                Spacer(Modifier.height(28.dp))
                Text("Nhạc trên máy", style = MaterialTheme.typography.headlineMedium, fontWeight = FontWeight.Bold)
                Spacer(Modifier.height(10.dp))
                Text("Chọn bài hát hoặc quét thư viện để bắt đầu nghe.",
                    color = MaterialTheme.colorScheme.onSurfaceVariant,
                    textAlign = androidx.compose.ui.text.style.TextAlign.Center)
                Spacer(Modifier.height(24.dp))
                Button({ model.navigation.panel = Panel.Add }, Modifier.heightIn(min = 56.dp).fillMaxWidth(),
                    enabled = !model.busy) {
                    Icon(Icons.Rounded.Add, null)
                    Spacer(Modifier.width(8.dp))
                    Text("Thêm nhạc", fontSize = 17.sp)
                }
                TextButton({ model.navigation.tab = 3 }, Modifier.padding(top = 6.dp)) {
                    Icon(Icons.Rounded.Explore, null)
                    Spacer(Modifier.width(8.dp))
                    Text("Khám phá YouTube Music")
                }
            }
        }
    }
}

@Composable
internal fun Home(model: PlayerModel) {
    val nav = model.navigation
    val songs = model.songs
    Column {
        Header(model)
        if (songs.isEmpty()) return@Column Welcome(model)
        val current = model.current
        val pick = current ?: songs.first()
        val sleeve = rememberSleeve(pick)
        val recents = model.history.mapNotNull(model.byId::get)
        val scrolling = rememberLazyListState()
        LazyColumn(Modifier.fadingEdges(scrolling), state = scrolling, contentPadding = PaddingValues(bottom = 16.dp)) {
            item {
                val accent by animateColorAsState(sleeve?.accent?.let { Color(it) } ?: Color.hsv(pick.hue(), .58f, .95f),
                    tween(620), label = "Sleeve light")
                val base = androidx.compose.ui.graphics.lerp(Color(0xFF141221), accent, .28f)
                Surface(Modifier.fillMaxWidth().padding(horizontal = 16.dp, vertical = 10.dp),
                    shape = RoundedCornerShape(32.dp), color = base, contentColor = Color.White) {
                    Box(Modifier.fillMaxWidth().clickable {
                        if (current == null) model.play(songs)
                        nav.full = true
                    }) {
                        Crossfade(pick, Modifier.matchParentSize(), animationSpec = tween(650), label = "Spotlight") { item ->
                            val cover = rememberSleeve(item)?.bitmap
                            val depth by animateFloatAsState(if (model.playing) 1.10f else 1f,
                                tween(900), label = "Listen")
                            Box(Modifier.fillMaxSize(), contentAlignment = Alignment.CenterEnd) {
                                val image = Modifier.fillMaxWidth(.70f).fillMaxHeight().graphicsLayer {
                                    scaleX = depth
                                    scaleY = depth
                                }
                                if (cover != null) Image(remember(cover) { cover.asImageBitmap() }, null,
                                    image, contentScale = ContentScale.Crop)
                                else Horizon(item, image)
                            }
                        }
                        Spacer(Modifier.matchParentSize().background(Brush.horizontalGradient(
                            0f to base, .31f to base, .55f to base.copy(.78f), 1f to Color.Transparent)))
                        Column(Modifier.fillMaxWidth(.68f).heightIn(min = 182.dp).padding(20.dp),
                            verticalArrangement = Arrangement.Center) {
                            Crossfade(when {
                                current == null -> "Bắt đầu nghe"
                                model.playing -> "Đang phát"
                                else -> "Nghe tiếp"
                            }, label = "Listening state") { Text(it, style = MaterialTheme.typography.labelLarge) }
                            Spacer(Modifier.height(8.dp))
                            TrackChange(pick, direction = model.direction) { track ->
                                Column {
                                    Label(track.title)
                                    Text(track.artist, maxLines = 1, overflow = TextOverflow.Ellipsis,
                                        color = Color.White.copy(.82f))
                                }
                            }
                            Spacer(Modifier.height(12.dp))
                            FilledIconButton({
                                if (current == null) model.play(songs) else model.toggle()
                            }, Modifier.size(52.dp), colors = IconButtonDefaults.filledIconButtonColors(
                                containerColor = Color.White, contentColor = base)) { PlayIcon(model.playing) }
                        }
                    }
                }
            }
            item {
                Row(Modifier.padding(horizontal = 16.dp), horizontalArrangement = Arrangement.spacedBy(8.dp)) {
                    FilledTonalButton({ model.shuffle(songs) }, Modifier.weight(1f).heightIn(min = 52.dp),
                        contentPadding = PaddingValues(8.dp)) {
                        Icon(Icons.Rounded.Shuffle, null)
                        Spacer(Modifier.width(8.dp))
                        Text("Trộn bài")
                    }
                    FilledTonalButton({
                        nav.tab = 1
                        nav.detail = CollectionPage(Group.Liked, "Yêu thích")
                    }, Modifier.weight(1f).heightIn(min = 52.dp), contentPadding = PaddingValues(8.dp)) {
                        Icon(Icons.Rounded.Favorite, null)
                        Spacer(Modifier.width(8.dp))
                        Text("Yêu thích")
                    }
                }
            }
            if (recents.isNotEmpty()) item {
                Label("Nghe gần đây", Modifier.padding(start = 20.dp, top = 20.dp, bottom = 12.dp))
                LazyRow(contentPadding = PaddingValues(horizontal = 18.dp),
                    horizontalArrangement = Arrangement.spacedBy(14.dp)) {
                    itemsIndexed(recents, key = { _, song -> song.id }) { i, song ->
                        Column(Modifier.animateItem().width(112.dp).clip(RoundedCornerShape(16.dp)).combinedClickable(
                            onClick = { model.play(recents, i) }, onLongClick = { nav.actions(song) })) {
                            Cover(song, Modifier.size(112.dp))
                            Text(song.title, Modifier.padding(top = 8.dp), fontWeight = FontWeight.Bold,
                                maxLines = 1, overflow = TextOverflow.Ellipsis)
                            Text(song.artist, style = MaterialTheme.typography.bodySmall, maxLines = 1,
                                overflow = TextOverflow.Ellipsis, color = MaterialTheme.colorScheme.onSurfaceVariant)
                        }
                    }
                }
            }
            item { Label("Mới thêm", Modifier.padding(start = 20.dp, top = 24.dp, bottom = 10.dp)) }
            songRows(model, songs.take(12))
        }
    }
}

@Composable
internal fun LibraryPage(model: PlayerModel) {
    var filter by rememberSaveable { mutableIntStateOf(0) }
    val songs = model.songs
    val nav = model.navigation
    Column {
        Header(model)
        if (songs.isEmpty()) return@Column Welcome(model)
        Row(Modifier.horizontalScroll(rememberScrollState()).padding(horizontal = 16.dp),
            horizontalArrangement = Arrangement.spacedBy(8.dp)) {
            listOf("Bài hát", "Album", "Nghệ sĩ", "Danh sách").forEachIndexed { i, text ->
                FilterChip(filter == i, { filter = i }, { Text(text) })
            }
        }
        AnimatedContent(filter, label = "Library", transitionSpec = {
            (fadeIn(tween(210)) + slideInVertically { it / 10 }) togetherWith fadeOut(tween(135))
        }) { activeFilter ->
            val pages = remember(activeFilter, songs, model.lists, model.favorites) {
                when (activeFilter) {
                    1 -> songs.map { it.album }.filter { it.isNotBlank() }.distinct().sorted()
                        .map { CollectionPage(Group.Album, it) }
                    2 -> songs.map { it.artist }.distinct().sorted().map { CollectionPage(Group.Artist, it) }
                    3 -> listOf(CollectionPage(Group.Liked, "Yêu thích")) +
                        model.lists.keys.sorted().map { CollectionPage(Group.Playlist, it) }
                    else -> emptyList()
                }
            }
            val scrolling = rememberLazyListState()
            LazyColumn(Modifier.fadingEdges(scrolling), state = scrolling, contentPadding = PaddingValues(bottom = 16.dp)) {
                if (activeFilter == 0) {
                    item { PlayRow(model, songs) }
                    songRows(model, songs)
                } else {
                    items(pages, key = { "${it.type}:${it.title}" }) { page ->
                        val entries = page.songs(model)
                        ListItem(
                            content = { Text(page.title, fontWeight = FontWeight.Bold) },
                            supportingContent = { Text("${entries.size} bài hát") },
                            leadingContent = { Cover(entries.firstOrNull(), Modifier.size(52.dp)) },
                            trailingContent = { Icon(Icons.Rounded.ChevronRight, null) },
                            modifier = Modifier.animateItem().clickable { nav.detail = page }
                        )
                    }
                    if (pages.isEmpty()) item { Hint("Chưa có thông tin album.") }
                    if (activeFilter == 3 && model.lists.isEmpty()) item {
                        Hint("Mở menu của một bài hát để tạo danh sách phát.")
                    }
                }
            }
        }
    }
}

private fun CollectionPage.songs(model: PlayerModel) = when (type) {
    Group.Liked -> model.favorites.mapNotNull(model.byId::get)
    Group.Album -> model.songs.filter { it.album == title }
    Group.Artist -> model.songs.filter { it.artist == title }
    Group.Playlist -> model.lists[title].orEmpty().mapNotNull(model.byId::get)
}

@Composable
internal fun Collection(model: PlayerModel, page: CollectionPage) {
    val songs = page.songs(model)
    Column {
        Row(Modifier.padding(8.dp), verticalAlignment = Alignment.CenterVertically) {
            Action(Icons.AutoMirrored.Rounded.ArrowBack, "Quay lại") { model.navigation.detail = null }
            Label(page.title, Modifier.padding(start = 8.dp))
        }
        if (songs.isEmpty()) Hint("Chưa có bài hát nào ở đây.")
        else {
            val scrolling = rememberLazyListState()
            LazyColumn(Modifier.fadingEdges(scrolling), state = scrolling) {
                item { PlayRow(model, songs) }
                songRows(model, songs)
            }
        }
    }
}

@Composable
private fun PlayRow(model: PlayerModel, songs: List<Song>) {
    Row(Modifier.fillMaxWidth().padding(horizontal = 18.dp, vertical = 8.dp),
        verticalAlignment = Alignment.CenterVertically) {
        Text("${songs.size} bài hát", Modifier.weight(1f), fontWeight = FontWeight.Bold)
        FilledTonalIconButton({ model.shuffle(songs) }) { Icon(Icons.Rounded.Shuffle, "Trộn bài") }
        FilledIconButton({ model.play(songs) }) { Icon(Icons.Rounded.PlayArrow, "Phát tất cả") }
    }
}

@Composable
internal fun Search(model: PlayerModel) {
    var query by rememberSaveable { mutableStateOf("") }
    val result = remember(query, model.songs, model.history) {
        if (query.isBlank()) model.history.mapNotNull(model.byId::get)
        else {
            val parts = searchKey(query.trim()).split(' ')
            model.songs.filter { song -> parts.all { it in song.key } }
        }
    }
    Column {
        TextField(query, { query = it }, Modifier.fillMaxWidth().padding(16.dp), singleLine = true,
            shape = CircleShape, placeholder = { Text("Bài hát, nghệ sĩ, album") },
            leadingIcon = { Icon(Icons.Rounded.Search, null) },
            trailingIcon = { if (query.isNotEmpty()) Action(Icons.Rounded.Close, "Xóa") { query = "" } },
            colors = TextFieldDefaults.colors(focusedIndicatorColor = Color.Transparent,
                unfocusedIndicatorColor = Color.Transparent))
        FilledTonalButton({ model.findOnline(query) }, Modifier.padding(horizontal = 16.dp).fillMaxWidth()) {
            Icon(Icons.Rounded.TravelExplore, null)
            Spacer(Modifier.width(10.dp))
            Text("Tìm trên YouTube Music")
        }
        Spacer(Modifier.height(10.dp))
        if (model.songs.isEmpty()) return@Column Welcome(model)
        TrackChange(if (query.isBlank()) "Nghe gần đây" else "${result.size} kết quả",
            Modifier.padding(start = 20.dp, bottom = 12.dp)) { Label(it) }
        if (result.isEmpty()) Hint(if (query.isBlank()) "Chưa có lịch sử nghe." else "Thử tên bài hát hoặc nghệ sĩ khác.")
        val scroll = rememberLazyListState()
        LaunchedEffect(query) { scroll.scrollToItem(0) }
        LazyColumn(Modifier.fadingEdges(scroll), state = scroll) { songRows(model, result) }
    }
}

@Composable
internal fun Hint(text: String) {
    Text(text, Modifier.padding(horizontal = 22.dp, vertical = 16.dp),
        color = MaterialTheme.colorScheme.onSurfaceVariant)
}

private fun LazyListScope.songRows(model: PlayerModel, songs: List<Song>) {
    itemsIndexed(songs, key = { _, song -> song.id }) { i, song ->
        val selected = song.id == model.current?.id
        Row(Modifier.animateItem().fillMaxWidth().combinedClickable(
            onClick = { model.play(songs, i) },
            onLongClick = { model.navigation.actions(song) }
        ).padding(start = 18.dp, end = 6.dp, top = 7.dp, bottom = 7.dp),
            verticalAlignment = Alignment.CenterVertically) {
            Cover(song, Modifier.size(54.dp))
            SongInfo(song, Modifier.weight(1f).padding(horizontal = 14.dp), selected)
            Crossfade(selected && model.playing, label = "Now playing indicator") {
                if (it) Icon(Icons.Rounded.GraphicEq, "Đang phát", tint = MaterialTheme.colorScheme.primary)
                else if (song.length > 0) Text(time(song.length), style = MaterialTheme.typography.labelMedium,
                    color = MaterialTheme.colorScheme.onSurfaceVariant)
            }
            Action(Icons.Rounded.MoreVert, "Tùy chọn ${song.title}") { model.navigation.actions(song) }
        }
    }
}

@Composable
internal fun SongInfo(song: Song, modifier: Modifier, selected: Boolean = false) {
    val tint by animateColorAsState(if (selected) MaterialTheme.colorScheme.primary else LocalContentColor.current,
        MaterialTheme.motionScheme.defaultEffectsSpec(), label = "Selected song")
    Column(modifier) {
        Text(song.title, style = MaterialTheme.typography.titleMedium, fontWeight = FontWeight.Bold,
            maxLines = 1, overflow = TextOverflow.Ellipsis,
            color = tint)
        Text(song.artist, style = MaterialTheme.typography.bodyMedium, maxLines = 1,
            color = LocalContentColor.current.copy(.72f), overflow = TextOverflow.Ellipsis)
    }
}
