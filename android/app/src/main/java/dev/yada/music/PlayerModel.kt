package dev.yada.music

import android.app.Application
import android.content.ComponentName
import android.content.Context
import android.net.Uri
import androidx.compose.runtime.*
import androidx.core.content.ContextCompat
import androidx.lifecycle.AndroidViewModel
import androidx.lifecycle.viewModelScope
import com.google.common.util.concurrent.ListenableFuture
import androidx.media3.common.PlaybackException
import androidx.media3.common.Player
import androidx.media3.session.MediaController
import androidx.media3.session.SessionToken
import kotlinx.coroutines.*
import kotlinx.coroutines.channels.Channel
import kotlinx.coroutines.flow.receiveAsFlow

internal class PlayerModel(private val app: Application) : AndroidViewModel(app) {
    val navigation = Navigation()
    val discover = Discovery(app)
    fun findOnline(text: String) {
        navigation.panel = null
        navigation.full = false
        navigation.searchIntent = text
        navigation.openSearch()
    }
    private val library = Library(app)
    private val session = app.getSharedPreferences("session", Context.MODE_PRIVATE)
    private val messages = Channel<String>(Channel.CONFLATED)
    val notices = messages.receiveAsFlow()
    fun notifyUser(text: String) { messages.trySend(text) }

    var catalog by mutableStateOf(SongIndex(emptyList()))
        private set
    val songs get() = catalog.songs
    val byId get() = catalog.byId
    var favorites by mutableStateOf(library.ids("favorites").toSet())
        private set
    var history by mutableStateOf(library.ids("recent"))
        private set
    var lists by mutableStateOf(library.playlists())
        private set
    var busy by mutableStateOf(true)
        private set
    var queue by mutableStateOf<List<Song>>(emptyList())
        private set
    var index by mutableIntStateOf(0)
        private set
    var direction by mutableIntStateOf(1)
        private set
    private var requestedDirection: Int? = null
    val current get() = queue.getOrNull(index)
    // Transport follows user intent through seeks and short decoder stalls.
    // Only actual playback should drive FFT sampling or update listening history.
    var playing by mutableStateOf(false)
        private set
    var rendering by mutableStateOf(false)
        private set
    var seekRevision by mutableIntStateOf(0)
        private set
    var position by mutableLongStateOf(0)
        private set
    var duration by mutableLongStateOf(0)
        private set
    var repeat by mutableIntStateOf(Player.REPEAT_MODE_OFF)
        private set
    var captions by mutableStateOf<List<Caption>>(emptyList())
        private set
    var dynamic by mutableStateOf(session.getBoolean("dynamic", false))
        private set
    var lightMotion by mutableStateOf(
        session.getBoolean("lightMotion", MotionBudget.forDevice(app).light)
    )
        private set
    var themeMode by mutableStateOf(
        ThemeMode.entries.getOrNull(session.getInt("themeMode", 0)) ?: ThemeMode.SYSTEM
    )
        private set

    private var future: ListenableFuture<MediaController>? = null
    private var pendingPlay: Pair<List<Song>, Int>? = null
    private var controller: MediaController? = null
    private var lyricJob: Job? = null

    private val listener = object : Player.Listener {
        override fun onEvents(player: Player, events: Player.Events) {
            sync(player, events.contains(Player.EVENT_TIMELINE_CHANGED))
        }

        override fun onPlayerError(error: PlaybackException) {
            val detail = error.cause?.message?.takeIf { it.isNotBlank() }?.take(120)
            notifyUser(
                if (current?.isOnline == true && detail != null) "Không phát được: $detail"
                else "Không phát được bài này. Hãy kiểm tra tệp hoặc kết nối mạng."
            )
        }
    }

    init {
        YtBackend.init(app)
        viewModelScope.launch {
            YtBackend.session.state.collect {
                discover.syncEpoch()
            }
        }
        viewModelScope.launch {
            val initial = withContext(Dispatchers.IO) {
                Studio.load(app)
                SongIndex(library.load())
            }
            catalog = initial
            busy = false
            // A new library does not need a session until the first play request.
            if (initial.songs.isNotEmpty() && library.ids("queue").isNotEmpty()) connect()
        }
    }

    private fun connect() {
        if (future != null) return
        val connection = MediaController.Builder(app,
            SessionToken(app, ComponentName(app, PlaybackService::class.java))).buildAsync()
        future = connection
        connection.addListener({
            if (future !== connection) return@addListener
            controller = runCatching { connection.get() }.getOrNull()
            if (controller == null) {
                future = null
                pendingPlay = null
                notifyUser("Không kết nối được với trình phát.")
            } else {
                attach()
                pendingPlay?.let { (items, start) -> play(items, start) }
                pendingPlay = null
            }
        }, ContextCompat.getMainExecutor(app))
    }

    private fun attach() {
        val player = controller ?: return
        if (player.mediaItemCount == 0 && pendingPlay == null) {
            val saved = library.ids("queue").mapNotNull(byId::get)
            if (saved.isNotEmpty()) {
                val start = session.getInt("index", 0).coerceIn(saved.indices)
                player.setMediaItems(saved.map(Song::mediaItem), start, session.getLong("position", 0))
            }
        }
        player.addListener(listener)
        sync(player, true)
    }

    private fun Player.showsPause() = playWhenReady &&
        (playbackState == Player.STATE_READY || playbackState == Player.STATE_BUFFERING)

    private fun sync(player: Player, timeline: Boolean) {
        val before = current?.id
        val oldIndex = index
        if (timeline) {
            queue = List(player.mediaItemCount) { i ->
                val item = player.getMediaItemAt(i)
                val onlineId = item.mediaId.removePrefix("ytm:").takeIf { item.mediaId.startsWith("ytm:") }.orEmpty()
                byId[item.mediaId] ?: Song(
                    id = item.mediaId,
                    title = item.mediaMetadata.title?.toString().orEmpty(),
                    artist = item.mediaMetadata.artist?.toString().orEmpty(),
                    album = item.mediaMetadata.albumTitle?.toString().orEmpty(),
                    length = 0L,
                    artUrl = item.mediaMetadata.artworkUri?.toString().orEmpty(),
                    isOnline = onlineId.isNotEmpty(),
                    videoId = onlineId
                )
            }
            library.saveIds("queue", queue.filterNot { it.isOnline }.map { it.id })
        }
        index = player.currentMediaItemIndex
        playing = player.showsPause()
        rendering = player.isPlaying
        repeat = player.repeatMode
        tick()
        val id = current?.id
        if (id != before) {
            direction = requestedDirection ?: if (index < oldIndex && !timeline &&
                player.repeatMode != Player.REPEAT_MODE_ALL) -1 else 1
            requestedDirection = null
            loadLyrics(current)
        }
        if (rendering && id != null && current?.isOnline != true && history.firstOrNull() != id) {
            history = (listOf(id) + history.filterNot { it == id }).take(40)
            library.saveIds("recent", history)
        }
        if (!playing || id != before) savePosition()
    }

    fun tick() {
        controller?.let {
            position = it.currentPosition.coerceAtLeast(0)
            duration = it.duration.takeIf { d -> d > 0 } ?: current?.length ?: 0L
        }
    }

    fun savePosition() {
        if (current != null) session.edit().putInt("index", index).putLong("position", position).apply()
    }

    fun importSongs(uris: List<Uri>? = null) {
        if (busy || uris?.isEmpty() == true) return
        viewModelScope.launch {
            busy = true
            try {
                val imported = withContext(Dispatchers.IO) {
                    uris?.mapNotNull { runCatching { library.readDocument(it) }.getOrNull() }
                        ?: library.scan()
                }
                val previous = catalog
                val (updated, added) = withContext(Dispatchers.IO) {
                    val all = (imported + previous.songs).distinctBy(Song::id)
                    library.save(all)
                    SongIndex(all) to (all.size - previous.byId.size)
                }
                catalog = updated
                val failed = (uris?.size ?: imported.size) - imported.size
                notifyUser(when {
                    failed > 0 -> "Đã thêm $added bài. Không đọc được $failed tệp."
                    imported.isEmpty() -> "Không tìm thấy nhạc. Bạn có thể chọn tệp thủ công."
                    added == 0 -> "Thư viện đã cập nhật."
                    else -> "Đã thêm $added bài hát"
                })
            } catch (_: Exception) {
                notifyUser("Không đọc được thư viện. Hãy thử chọn tệp.")
            } finally {
                busy = false
            }
        }
    }

    private fun loadLyrics(song: Song?) {
        lyricJob?.cancel()
        captions = emptyList()
        if (song != null) lyricJob = viewModelScope.launch {
            captions = withContext(Dispatchers.IO) {
                val local = library.lyrics(song.id)
                if (local.isNotEmpty() || !song.isOnline || song.videoId.isEmpty()) return@withContext local
                val remote = runCatching { YtBackend.client.lyrics(song.videoId) }.getOrDefault("")
                if (remote.isBlank()) return@withContext emptyList()
                val rows = Native.lyrics(remote)
                if (rows.isNotEmpty()) {
                    val wordTime = Regex("<[0-9]+:[0-9]+[.:]?[0-9]*>")
                    List(rows.size / 3) { i ->
                        val p = 3 * i
                        val text = remote.substring(rows[p + 1], rows[p + 1] + rows[p + 2])
                        Caption(rows[p].toLong(), wordTime.replace(text, ""))
                    }
                } else {
                    remote.lineSequence().filter { it.isNotBlank() }.take(300)
                        .map { Caption(0L, it.trim()) }.toList()
                }
            }
        }
    }

    fun openEntry(entry: Entry, source: String? = null) {
        discover.selected = null
        discover.rememberItem(entry)
        navigation.push(CatalogDetail(entry, source))
    }

    fun playOnline(entries: List<Entry>, start: Int = 0) {
        val tracks = entries.filter { it.video }
        if (tracks.isEmpty()) return
        val target = entries.getOrNull(start)?.takeIf { it.video }
        val targetIdx = if (target != null) tracks.indexOfFirst { it.id == target.id }.coerceAtLeast(0) else 0
        play(tracks.map(Entry::toSong), targetIdx)
    }

    fun enqueueOnline(entry: Entry, next: Boolean) {
        if (!entry.video) return
        enqueue(entry.toSong(), next)
    }

    fun importLyrics(uri: Uri, id: String) = viewModelScope.launch {
        try {
            withContext(Dispatchers.IO) { library.importLyrics(uri, id) }
            if (current?.id == id) loadLyrics(current)
            notifyUser("Đã lưu lời bài hát")
        } catch (_: Exception) {
            notifyUser("Cần tệp LRC có mốc thời gian, mã hóa UTF-8.")
        }
    }

    fun toggleFavorite(song: Song) {
        favorites = if (song.id in favorites) favorites - song.id else favorites + song.id
        library.saveIds("favorites", favorites)
    }

    fun addToList(name: String, song: Song) {
        val ids = lists[name].orEmpty()
        if (song.id in ids) return notifyUser("Bài hát đã có trong danh sách.")
        lists = lists + (name to (ids + song.id))
        library.saveLists(lists)
        notifyUser("Đã thêm vào $name")
    }

    fun removeFromList(name: String, song: Song) {
        val ids = lists[name].orEmpty() - song.id
        lists = if (ids.isEmpty()) lists - name else lists + (name to ids)
        library.saveLists(lists)
    }

    fun toggleDynamic() {
        dynamic = !dynamic
        session.edit().putBoolean("dynamic", dynamic).apply()
    }

    fun toggleLightMotion() {
        lightMotion = !lightMotion
        session.edit().putBoolean("lightMotion", lightMotion).apply()
    }

    fun changeTheme(mode: ThemeMode) {
        themeMode = mode
        session.edit().putInt("themeMode", mode.ordinal).apply()
    }

    fun shuffle(songs: List<Song>) {
        val previous = songs.indexOfFirst { it.id == current?.id }
        viewModelScope.launch {
            val shuffled = withContext(Dispatchers.Default) {
                Native.shuffle(
                    Array(songs.size) { songs[it].artist.trim().lowercase() },
                    Array(songs.size) { songs[it].album.trim().lowercase() },
                    previous
                ).map(songs::get)
            }
            play(shuffled)
        }
    }

    fun play(items: List<Song>, start: Int = 0) {
        if (start !in items.indices) return
        val player = controller
        if (player == null) {
            pendingPlay = items to start
            connect()
            return
        }
        requestedDirection = null
        player.setMediaItems(items.map(Song::mediaItem), start, 0L)
        player.prepare()
        player.play()
    }

    fun toggle() {
        val player = controller ?: return
        if (player.showsPause()) player.pause()
        else {
            if (player.playbackState == Player.STATE_ENDED) player.seekToDefaultPosition(0)
            if (player.playbackState == Player.STATE_IDLE) player.prepare()
            player.play()
        }
    }

    fun select(i: Int) {
        val player = controller ?: return
        if (i !in queue.indices) return
        requestedDirection = if (queue[i].id == current?.id) null else if (i < index) -1 else 1
        player.seekToDefaultPosition(i)
        if (player.playbackState == Player.STATE_IDLE) player.prepare()
        player.play()
    }

    fun seek(ms: Long) {
        position = ms.coerceIn(0, duration.coerceAtLeast(0L))
        seekRevision++
        controller?.seekTo(position)
    }

    fun swipeTo(at: Int) {
        if (at !in queue.indices || at == index) return
        requestedDirection = if (queue[at].id == current?.id) null else if (at > index) 1 else -1
        controller?.seekToDefaultPosition(at)
    }

    fun previous() {
        val player = controller ?: return
        if (player.hasPreviousMediaItem()) {
            requestedDirection = -1
            player.seekToPreviousMediaItem()
        } else seek(0)
    }
    fun next() {
        val player = controller ?: return
        if (player.hasNextMediaItem()) {
            requestedDirection = 1
            player.seekToNextMediaItem()
        }
    }
    fun cycleRepeat() {
        controller?.repeatMode = when (repeat) {
            Player.REPEAT_MODE_OFF -> Player.REPEAT_MODE_ALL
            Player.REPEAT_MODE_ALL -> Player.REPEAT_MODE_ONE
            else -> Player.REPEAT_MODE_OFF
        }
    }

    fun enqueue(song: Song, next: Boolean) {
        if (queue.isEmpty()) return play(listOf(song))
        val player = controller ?: return
        player.addMediaItem(if (next) index + 1 else queue.size, song.mediaItem())
        notifyUser(if (next) "Sẽ phát tiếp theo" else "Đã thêm vào hàng đợi")
    }

    fun move(from: Int, to: Int) {
        if (from in queue.indices && to in queue.indices) controller?.moveMediaItem(from, to)
    }

    fun remove(at: Int) {
        if (at in queue.indices && at != index) controller?.removeMediaItem(at)
    }

    override fun onCleared() {
        savePosition()
        controller?.removeListener(listener)
        future?.let(MediaController::releaseFuture)
        future = null
    }
}
