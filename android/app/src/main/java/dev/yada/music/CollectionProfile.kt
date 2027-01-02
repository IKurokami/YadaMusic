@file:OptIn(ExperimentalMaterial3ExpressiveApi::class, ExperimentalFoundationApi::class)

package dev.yada.music

import androidx.compose.animation.*
import androidx.compose.foundation.*
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.*
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.automirrored.rounded.ArrowBack
import androidx.compose.material.icons.rounded.*
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.draw.clipToBounds
import androidx.compose.ui.draw.drawBehind
import androidx.compose.ui.draw.shadow
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.graphics.Brush
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.asImageBitmap
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.ui.graphics.lerp
import androidx.compose.ui.input.nestedscroll.nestedScroll
import androidx.compose.ui.layout.ContentScale
import androidx.compose.ui.layout.onSizeChanged
import androidx.compose.ui.semantics.heading
import androidx.compose.ui.semantics.semantics
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextAlign
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.withContext

internal val Entry.hasProfile get() = !video && !isTopic
internal val Entry.isAlbum get() = hasProfile && !isArtist && !id.startsWith("VL")
internal val Destination?.hasProfile: Boolean get() = when (this) {
    is CollectionPage -> true
    is CatalogDetail -> entry.hasProfile
    else -> false
}

internal fun collectionDuration(ms: Long): String {
    val minutes = (ms + 29_999L) / 60_000L
    val h = minutes / 60L
    val m = minutes % 60L
    return when {
        ms <= 0L -> ""
        minutes == 0L -> "${(ms / 1000L).coerceAtLeast(1)} giây"
        h == 0L -> "$m phút"
        m == 0L -> "$h giờ"
        else -> "$h giờ $m phút"
    }
}

private val listMetadata = Regex(
    """(?:[0-9]{4}|[0-9., ]+\s*(?:bài hát|bài|songs?|tracks?|lượt xem|views?|phút|giờ|min|hr|hours?)(?:\s.*)?)""",
    RegexOption.IGNORE_CASE
)

internal fun profileCreator(raw: String): String {
    val pieces = raw.split('•', '·').map { it.trim() }
    return pieces.firstOrNull {
        it.isNotEmpty() && it.lowercase() !in setOf("playlist", "danh sách phát", "album", "nghệ sĩ", "artist") &&
            !listMetadata.matches(it)
    }.orEmpty()
}

internal fun collectionInfo(count: Int, duration: Long, creator: String = "") =
    listOf(creator, if (count > 0) "$count bài hát" else "", collectionDuration(duration))
        .map { it.trim() }.filter { it.isNotBlank() }.distinct().joinToString(" · ")

@Composable
internal fun ProfilePage(
    model: PlayerModel, title: String, scroll: LazyListState, remote: Entry? = null,
    label: (Int) -> String? = { null }, content: LazyListScope.() -> Unit
) {
    val chrome = LocalChrome.current
    val colors = MaterialTheme.colorScheme
    val scrolled by remember(scroll) { derivedStateOf {
        scroll.firstVisibleItemIndex > 0 || scroll.layoutInfo.visibleItemsInfo.firstOrNull()?.let {
            it.size + it.offset < scroll.layoutInfo.viewportSize.height * .13f
        } == true
    } }
    PhysicalControls {
        Box(Modifier.fillMaxSize()) {
            MusicList(Modifier.fillMaxSize(), state = scroll, label = label, contentPadding = feedPadding(edgeToEdge = true), content = content)
            // Only the buttons respect the top inset. The image continues behind
            // the status bar. The scroll gesture belongs entirely to the list.
            val bg by animateColorAsState(if (scrolled) colors.surface.copy(.97f) else Color.Transparent,
                MaterialTheme.motionScheme.fastEffectsSpec(), label = "Profile toolbar")
            val group = rememberMotionGroup(4f)
            val saved = remote != null && model.discover.saved.any { it.key == remote.key }
            val container = colors.surface.copy(.89f)
            val button = IconButtonDefaults.filledIconButtonColors(container, colors.onSurface)
            Row(Modifier.fillMaxWidth().retract(chrome, top = true).drawBehind { drawRect(bg) }
                .windowInsetsPadding(WindowInsets.safeDrawing.only(WindowInsetsSides.Top))
                .padding(horizontal = 8.dp, vertical = 3.dp).onSizeChanged { chrome.measureHeader(it.height) },
                verticalAlignment = Alignment.CenterVertically) {
                FilledIconButton(model.navigation::pop, Modifier.motionBody(group, 0, .18f), colors = button) {
                    Icon(Icons.AutoMirrored.Rounded.ArrowBack, "Quay lại")
                }
                Box(Modifier.weight(1f).padding(horizontal = 6.dp)) {
                    androidx.compose.animation.AnimatedVisibility(scrolled, enter = fadeIn(), exit = fadeOut()) {
                        Text(title, style = MaterialTheme.typography.titleMedium, fontWeight = FontWeight.Bold,
                            maxLines = 1, overflow = TextOverflow.Ellipsis)
                    }
                }
                if (remote != null) {
                    FilledIconButton({
                        model.discover.toggle(remote)
                        model.notifyUser(if (saved) "Đã bỏ lưu" else "Đã lưu trong Khám phá")
                    }, Modifier.motionBody(group, 1, .19f), colors = button) {
                        AnimatedContent(saved, label = "Saved") {
                            Icon(if (it) Icons.Rounded.Bookmark else Icons.Rounded.BookmarkBorder,
                                if (it) "Bỏ lưu" else "Lưu trên máy", tint = if (it) colors.primary else colors.onSurface)
                        }
                    }
                    FilledIconButton({ model.discover.selected = remote },
                        Modifier.motionBody(group, 2, .16f), colors = button) {
                        Icon(Icons.Rounded.MoreHoriz, "Tùy chọn")
                    }
                }
            }
        }
    }

}

@Composable
private fun ProfileTitle(title: String, key: String?, modifier: Modifier, artist: Boolean) {
    val longName = artist && title.length > 21
    Text(title, modifier.semantics { heading() }.then(if (key == null) Modifier else Modifier.sharedTitle(key)),
        style = if (artist) MaterialTheme.typography.displaySmall.copy(
            fontSize = if (longName) 29.sp else 36.sp, lineHeight = if (longName) 32.sp else 39.sp, letterSpacing = (-1.1).sp
        ) else MaterialTheme.typography.headlineSmall.copy(letterSpacing = (-.52).sp),
        color = MaterialTheme.colorScheme.onSurface,
        fontWeight = FontWeight.ExtraBold, maxLines = 3, overflow = TextOverflow.Ellipsis,
        textAlign = if (artist) TextAlign.Start else TextAlign.Center)
}

@Composable
private fun ArtistBanner(
    title: String, key: String?, artKey: String?, scroll: LazyListState, play: (() -> Unit)?,
    art: @Composable (Modifier) -> Unit
) {
    val window = androidx.compose.ui.platform.LocalWindowInfo.current.containerSize
    val density = androidx.compose.ui.platform.LocalDensity.current
    val cap = with(density) { (window.height.toDp() * .44f).coerceIn(214.dp, 412.dp) }
    var caption by remember { mutableIntStateOf(0) }
    val colors = MaterialTheme.colorScheme
    BoxWithConstraints(Modifier.fillMaxWidth()) {
        val height = minOf(maxWidth * .81f, cap)
        Box(Modifier.fillMaxWidth().heightIn(min = height)) {
            Box(Modifier.matchParentSize().sharedArt(artKey)
                .artistVeil(scroll, colors.surface) { caption }.clipToBounds()) {
                art(Modifier.fillMaxSize().graphicsLayer {
                    if (scroll.firstVisibleItemIndex == 0) {
                        val dy = scroll.firstVisibleItemScrollOffset.toFloat()
                        translationY = dy * .29f
                        scaleX = 1f + .08f * (dy / size.height.coerceAtLeast(1f)).coerceIn(0f, 1f)
                        scaleY = scaleX
                    }
                })
            }
            Row(Modifier.align(Alignment.BottomStart).fillMaxWidth().padding(start = 17.dp, end = 14.dp, bottom = 17.dp)
                .windowInsetsPadding(WindowInsets.safeDrawing.only(WindowInsetsSides.Top)).padding(top = 57.dp)
                .onSizeChanged { caption = it.height },
                verticalAlignment = Alignment.Bottom, horizontalArrangement = Arrangement.spacedBy(12.dp)) {
                ProfileTitle(title, key, Modifier.weight(1f), true)
                if (play != null) FilledIconButton(play, Modifier.size(55.dp).pressMotion(.22f),
                    colors = IconButtonDefaults.filledIconButtonColors(colors.primary, colors.onPrimary)) {
                    Icon(Icons.Rounded.PlayArrow, "Phát nhạc của $title", Modifier.size(32.dp))
                }
            }
        }
    }
}

@Composable
private fun PlaylistHeader(
    title: String, key: String?, byline: String, accent: Color,
    play: (() -> Unit)?, shuffle: () -> Unit, remote: Boolean = false, art: @Composable (Modifier) -> Unit
) {
    val colors = MaterialTheme.colorScheme
    val surface = colors.surface
    val tint by animateColorAsState(lerp(surface, accent, .28f),
        MaterialTheme.motionScheme.defaultEffectsSpec(), label = "Artwork tint")
    val window = androidx.compose.ui.platform.LocalWindowInfo.current.containerSize
    val cap = with(androidx.compose.ui.platform.LocalDensity.current) {
        (window.height.toDp() * .25f).coerceIn(126.dp, 228.dp)
    }
    BoxWithConstraints(Modifier.fillMaxWidth().background(Brush.verticalGradient(listOf(tint, surface)))
        .windowInsetsPadding(WindowInsets.safeDrawing.only(WindowInsetsSides.Top))) {
        val room = if (remote) 106.dp else 58.dp
        val side = minOf(maxWidth * .54f, cap, (maxWidth - room * 2).coerceAtLeast(144.dp))
        val square = RoundedCornerShape(16.dp)
        // On a narrow phone or with a large font the actions must never
        // overlap cover art. Keep a single centered column of content.
        val top = if ((maxWidth - side) * .5f >= room) 12.dp else 54.dp
        Column(Modifier.fillMaxWidth().padding(top = top, bottom = 7.dp),
            horizontalAlignment = Alignment.CenterHorizontally) {
            art(Modifier.size(side).shadow(10.dp, square, clip = false))
            ProfileTitle(title, key, Modifier.padding(start = 18.dp, end = 18.dp, top = 14.dp), false)
            if (byline.isNotBlank()) Text(byline, Modifier.titleCompanion(key).padding(start = 18.dp, end = 18.dp, top = 3.dp),
                style = MaterialTheme.typography.bodyMedium, color = colors.onSurfaceVariant,
                textAlign = TextAlign.Center, maxLines = 2, overflow = TextOverflow.Ellipsis)
            if (play != null) ReleaseActions(play, shuffle)
        }
    }
}

@Composable
internal fun ReleaseActions(play: () -> Unit, shuffle: () -> Unit, album: Boolean = false) {
    val colors = MaterialTheme.colorScheme
    val group = rememberMotionGroup(10f)
    Row(Modifier.widthIn(max = 510.dp).fillMaxWidth().padding(start = 14.dp, end = 14.dp, top = 14.dp),
        horizontalArrangement = Arrangement.spacedBy(10.dp)) {
        for (index in 0..1) {
            val first = index == 0
            FilledTonalButton(if (first) play else shuffle,
                modifier = Modifier.weight(1f).heightIn(min = 48.dp).motionBody(group, index, .18f),
                shape = RoundedCornerShape(16.dp), contentPadding = PaddingValues(horizontal = 8.dp, vertical = 8.dp),
                colors = ButtonDefaults.filledTonalButtonColors(containerColor = if (album) colors.primaryContainer.copy(.78f) else colors.surfaceContainerHighest,
                    contentColor = if (album) colors.onPrimaryContainer else colors.primary)) {
                Icon(if (first) Icons.Rounded.PlayArrow else Icons.Rounded.Shuffle, null, Modifier.size(22.dp))
                Spacer(Modifier.width(6.dp))
                Text(if (first) "Phát" else "Trộn", fontWeight = FontWeight.Bold,
                    style = MaterialTheme.typography.titleMedium)
            }
        }
    }
}

@Composable
private fun ProfileTrack(
    title: String, line: String, length: Long, current: Boolean, playing: Boolean, divider: Boolean,
    play: () -> Unit, more: () -> Unit, art: @Composable (Modifier) -> Unit
) {
    val colors = MaterialTheme.colorScheme
    val dense = androidx.compose.ui.platform.LocalDensity.current.fontScale > 1.13f
    Box(Modifier.fillMaxWidth().padding(horizontal = 12.dp)) {
        Row(Modifier.rowPull(this, more).fillMaxWidth().trackPress().drawBehind {
            if (divider) {
                val start = 58.dp.toPx()
                val y = size.height - .5f
                drawLine(colors.outlineVariant.copy(.72f), Offset(start, y), Offset(size.width, y), 1f)
            }
        }.combinedClickable(
            interactionSource = null,
            indication = null,
            onClick = play,
            onLongClick = more
        )
            .padding(vertical = 6.dp), verticalAlignment = Alignment.CenterVertically) {
            Box(Modifier.size(46.dp).clip(RoundedCornerShape(8.dp)), Alignment.Center) {
                art(Modifier.fillMaxSize())
                if (current) Box(Modifier.matchParentSize().background(Color.Black.copy(.51f)), Alignment.Center) {
                    PlayingBars(playing, color = Color.White)
                }
            }
            Column(Modifier.weight(1f).padding(horizontal = 12.dp)) {
                Text(title, maxLines = 1, overflow = TextOverflow.Ellipsis,
                    style = MaterialTheme.typography.titleMedium,
                    color = if (current) colors.primary else colors.onSurface,
                    fontWeight = if (current) FontWeight.Bold else FontWeight.Medium)
                if (line.isNotBlank()) Text(line, maxLines = 1, overflow = TextOverflow.Ellipsis,
                    style = MaterialTheme.typography.bodySmall, color = colors.onSurfaceVariant)
            }
            if (!dense && length > 0) Text(time(length), style = MaterialTheme.typography.labelMedium,
                color = colors.onSurfaceVariant)
            Action(Icons.Rounded.MoreHoriz, "Tùy chọn $title", click = more)
        }
    }
}

@Composable
private fun LocalTrack(model: PlayerModel, songs: List<Song>, i: Int, artist: Boolean, divider: Boolean) {
    val song = songs[i]
    ProfileTrack(song.title, if (artist) song.album else song.artist, song.length,
        song.id == model.current?.id, model.playing, divider,
        { model.play(songs, i) }, { model.navigation.actions(song) }) {
        Cover(song, it, edgeToEdge = true)
    }
}

@Composable
private fun OnlineTrack(model: PlayerModel, tracks: List<Entry>, i: Int, source: String, divider: Boolean) {
    val track = tracks[i]
    val subtitle = track.artistName.ifBlank {
        track.sub.split('•', '·').map { it.trim() }.firstOrNull {
            it.isNotBlank() && it.lowercase() !in setOf("song", "bài hát", "video") && !it.contains(':')
        }.orEmpty()
    }
    ProfileTrack(track.name, subtitle, track.durationMs, track.id == model.current?.videoId,
        model.playing, divider, { model.selectEntry(tracks, i, "$source:$i") }, { model.discover.selected = track }) {
        EntryArtwork(track, it.sharedArt(if (track.video) null else "$source:$i"), thumbnail = true)
    }
}

@Composable
private fun ArtistSongs(title: String, count: Int, shuffle: () -> Unit, row: @Composable (Int, Boolean) -> Unit) {
    Column {
        Row(Modifier.fillMaxWidth().padding(end = 12.dp), verticalAlignment = Alignment.CenterVertically) {
            SectionHeading(title, Modifier.weight(1f))
            Action(Icons.Rounded.Shuffle, "Trộn $title", click = shuffle)
        }
        TrackShelf(count, padding = 0.dp, spacing = 0.dp, rowGap = 0.dp, row = row)
    }
}

@Composable
private fun ArtistAlbums(model: PlayerModel, albums: List<CollectionPage>) {
    val scroll = rememberLazyListState()
    val group = rememberMotionGroup(gap = 9f)
    Column(Modifier.fillMaxWidth().padding(top = 12.dp)) {
        SectionHeading("Album")
        LazyRow(Modifier.fillMaxWidth().padding(top = 9.dp).nestedScroll(group), state = scroll,
            flingBehavior = rememberShelfFling(scroll),
            horizontalArrangement = Arrangement.spacedBy(12.dp), contentPadding = PaddingValues(horizontal = 12.dp)) {
            itemsIndexed(albums, key = { _, album -> album.artKey }) { i, album ->
                val songs = remember(album, model.songs) { album.songs(model) }
                Column(Modifier.width(144.dp).motionBody(group, i, .07f)
                    .clickable { model.navigation.push(album) }) {
                    CollectionArt(album, songs, Modifier.size(144.dp))
                    Text(album.title, Modifier.padding(top = 7.dp).sharedTitle(album.artKey),
                        style = MaterialTheme.typography.titleSmall,
                        maxLines = 1, overflow = TextOverflow.Ellipsis)
                    Text("${songs.size} bài hát", Modifier.titleCompanion(album.artKey), style = MaterialTheme.typography.bodySmall,
                        color = MaterialTheme.colorScheme.onSurfaceVariant)
                }
            }
        }
    }
}

@Composable
internal fun LocalProfile(model: PlayerModel, page: CollectionPage, songs: List<Song>) {
    val scroll = rememberLazyListState()
    val artist = page.type == Group.Artist
    val album = page.type == Group.Album
    val albums = remember(songs, artist) {
        if (artist) songs.asSequence().map { it.album }.filter { it.isNotBlank() }
            .distinct().map { CollectionPage(Group.Album, it) }.toList() else emptyList()
    }
    val duration = remember(songs) { songs.sumOf { it.length.coerceAtLeast(0L) } }
    val play: (() -> Unit)? = if (songs.isEmpty()) null else ({ model.play(songs) })
    val shuffle = { model.shuffle(songs) }
    ProfilePage(model, page.title, scroll, label = { if (artist) null else songs.getOrNull(it - 1)?.title }) {
        item(key = "profile") {
            if (album) {
                val performer = songs.firstOrNull()?.artist.orEmpty()
                val credit = if (performer.isNotBlank() && songs.all { it.artist == performer }) performer
                    else if (songs.isNotEmpty()) "Nhiều nghệ sĩ" else ""
                val color = rememberSleeve(songs.firstOrNull())?.accent?.let { Color(it) }
                    ?: songs.firstOrNull()?.let { Color.hsv(it.hue(), .52f, .76f) } ?: MaterialTheme.colorScheme.primary
                AlbumHeader(page.title, page.artKey, credit, collectionInfo(songs.size, duration), color, scroll, play,
                    shuffle, if (credit == performer && performer.isNotBlank()) ({
                        model.navigation.push(CollectionPage(Group.Artist, performer))
                    }) else null) { CollectionArt(page, songs, it, expanded = true) }
            } else if (artist) {
                ArtistBanner(page.title, page.artKey, page.artKey, scroll, play) { mod ->
                    Cover(songs.firstOrNull(), mod, edgeToEdge = true)
                }
            } else {
                val color = rememberSleeve(songs.firstOrNull())?.accent?.let { Color(it) } ?: MaterialTheme.colorScheme.primary
                PlaylistHeader(page.title, page.artKey, collectionInfo(songs.size, duration), color, play, shuffle) {
                    CollectionArt(page, songs, it, expanded = true)
                }
            }
        }
        when {
            songs.isEmpty() -> item {
                Hint(if (page.type == Group.Liked) "Nhấn vào trái tim trên trình phát để lưu bài hát yêu thích."
                     else "Danh sách chưa có bài hát.")
            }
            artist -> {
                item { ArtistSongs("Bài hát", songs.size, shuffle) { i, line -> LocalTrack(model, songs, i, true, line) } }
                if (albums.isNotEmpty()) item { ArtistAlbums(model, albums) }
            }
            album -> itemsIndexed(songs, key = { i, song -> "$i:${song.id}" }, contentType = { _, _ -> "album-song" }) { i, song ->
                AlbumTrack(i + 1, song.title, song.length, model.current?.id == song.id, model.playing,
                    { model.play(songs, i) }, { model.navigation.actions(song) })
            }
            else -> itemsIndexed(songs, key = { i, song -> "$i:${song.id}" }, contentType = { _, _ -> "playlist-song" }) { i, _ ->
                LocalTrack(model, songs, i, false, i < songs.lastIndex)
            }
        }
    }
}

@Composable
internal fun OnlineProfile(
    model: PlayerModel, request: Request, entry: Entry, source: String?, page: CatalogPage?,
    scroll: LazyListState, footer: LazyListScope.() -> Unit
) {
    val title = page?.headerTitle.orEmpty().ifBlank { entry.name }
    val artist = entry.isArtist
    val album = entry.isAlbum
    val shelves = page?.shelves.orEmpty()
    val tracks = remember(shelves) { shelves.flatMap { it.items }.filter { it.video } }
    val duration = remember(tracks) {
        if (tracks.any { it.durationMs <= 0L }) 0L else tracks.sumOf { it.durationMs }
    }
    val primary = page?.headerArt.orEmpty().ifBlank { entry.art }
    val preview = remember(tracks) { tracks.firstOrNull { it.art.isNotBlank() }?.art.orEmpty() }
    val coverUrl = primary.ifBlank { preview }
    val play: (() -> Unit)? = if (tracks.isEmpty()) null else ({ model.playOnline(tracks) })
    val shuffle = { model.playOnline(tracks.shuffled()) }
    ProfilePage(model, title, scroll, remote = entry,
        label = { if (artist) null else tracks.getOrNull(it - 1)?.name }) {
        item(key = "profile") {
            val key = source?.let { "entry:$it" }
            val fallback = remember(entry, coverUrl) { if (coverUrl.isBlank()) null else Online.cached(entry.art, 1) }
            val image by produceState(Online.cached(coverUrl) ?: fallback, coverUrl) {
                if (coverUrl.isNotEmpty()) value = Online.cached(coverUrl) ?: Online.image(coverUrl) ?: fallback
            }
            val art: @Composable (Modifier) -> Unit = { modifier ->
                val corners = if (artist) Modifier else Modifier.clip(RoundedCornerShape(16.dp))
                Box((if (artist) modifier else modifier.sharedArt(source)).then(corners).background(MaterialTheme.colorScheme.surfaceContainerHigh)) {
                    val bitmap = image
                    if (bitmap != null) {
                        Image(remember(bitmap) { bitmap.asImageBitmap() }, null, Modifier.fillMaxSize(),
                            contentScale = ContentScale.Crop,
                            alignment = if (artist) Alignment.TopCenter else Alignment.Center)
                    } else Horizon(remember(entry) { entry.toSong() }, Modifier.fillMaxSize())
                }
            }
            if (artist) ArtistBanner(title, key, source, scroll, play, art)
            else {
                val accent by produceState<Int?>(null, image) {
                    val bitmap = image
                    if (bitmap != null) value = withContext(Dispatchers.Default) { Covers.accent(bitmap) }
                }
                val creator = page?.headerSub.orEmpty().ifBlank { entry.sub }
                val tint = accent?.let { Color(it) } ?: MaterialTheme.colorScheme.primary
                if (album) {
                    val lead = tracks.firstOrNull { it.artist.isNotBlank() }
                    val performer = entry.artistName.ifBlank { profileCreator(creator) }
                        .ifBlank { lead?.artistName.orEmpty() }
                    val artistId = entry.artist.ifBlank { lead?.artist.orEmpty() }
                    val facts = albumInfo(creator, if (page?.more.isNullOrBlank()) tracks.size else 0, duration)
                    AlbumHeader(title, key, performer, facts, tint, scroll, play, shuffle,
                        if (artistId.isNotBlank() && performer.isNotBlank()) ({
                            model.openEntry(Entry(artistId, performer))
                        }) else null, art)
                } else {
                    val byline = if (page?.more.isNullOrBlank() && tracks.isNotEmpty())
                        collectionInfo(tracks.size, duration, profileCreator(creator)) else creator
                    PlaylistHeader(title, key, byline, tint, play, shuffle, remote = true, art = art)
                }
            }
        }
        shelves.forEachIndexed { idx, shelf ->
            val entries = shelf.items
            if (entries.isEmpty()) return@forEachIndexed
            val id = "catalog:${request.hashCode()}:$idx"
            when {
                entries.first().isTopic -> item(key = "moods:$idx") { MoodShelf(entries, model) }
                entries.all { it.video } && artist -> item(key = "songs:$idx") {
                    ArtistSongs(shelf.title.ifBlank { "Bài hát" }, entries.size, { model.playOnline(entries.shuffled()) }) { i, line ->
                        OnlineTrack(model, entries, i, id, line)
                    }
                }
                entries.all { it.video } -> {
                    if (idx > 0 && shelf.title.isNotBlank()) item(key = "heading:$idx") {
                        SectionHeading(shelf.title, Modifier.padding(top = 12.dp, bottom = 6.dp))
                    }
                    itemsIndexed(entries, key = { i, item -> "$id:$i:${item.key}" }, contentType = { _, _ -> "playlist-song" }) { i, _ ->
                        val track = entries[i]
                        if (album) AlbumTrack(i + 1, track.name, track.durationMs,
                            model.current?.videoId == track.id, model.playing,
                            { model.playOnline(entries, i) }, { model.discover.selected = track })
                        else OnlineTrack(model, entries, i, id, i < entries.lastIndex)
                    }
                }
                entries.none { it.video } -> item(key = "albums:$idx") {
                    Box(Modifier.padding(top = 6.dp)) { AlbumShelf(model, shelf, id, request) }
                }
                else -> {
                    if (shelf.title.isNotBlank()) item { SectionHeading(shelf.title) }
                    entryRows(entries, model, id)
                }
            }
        }
        footer()
    }
}

