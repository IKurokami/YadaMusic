package dev.yada.music

import org.json.JSONArray
import org.json.JSONObject

// Represents YouTube Music catalog items. Tracks (video == true) can be resolved
// through YtStreamResolver into expiring googlevideo.com or HLS Media3 streams.
internal data class Entry(
    val id: String, val name: String, val sub: String = "", val art: String = "",
    val video: Boolean = false, val params: String = "",
    val artist: String = "", val album: String = "", val artistName: String = "", val albumName: String = "",
    val durationMs: Long = 0L, val setVideoId: String = "", val isSong: Boolean = false
) {
    val key get() = (if (video) "v/" else "b/") + id + "/" + params
    val isArtist get() = !video && id.startsWith("UC")
    val isTopic get() = !video && id.startsWith("FE")
    val url get() = "https://music.youtube.com/" + when {
        video -> "watch?v=" + id
        id.startsWith("VL") -> "playlist?list=" + id.drop(2)
        isArtist -> "channel/" + id
        else -> "browse/" + id
    }
    fun toSong(): Song = Song(
        id = "ytm:$id",
        title = name,
        artist = artistName.ifBlank {
            sub.split("  ·  ", " • ", " · ")
                .firstOrNull { it.isNotBlank() && it !in listOf("Song", "Bài hát", "Video") }
                ?: "YouTube Music"
        },
        album = albumName,
        length = durationMs,
        artUrl = art,
        isOnline = true,
        videoId = id
    )
    fun json() = JSONArray(
        listOf(id, name, sub, art, video, params, artist, album, artistName, albumName, durationMs, setVideoId, isSong)
    )

    companion object {
        fun restore(a: JSONArray) = Entry(
            a.getString(0), a.getString(1), a.optString(2), a.optString(3),
            a.optBoolean(4), a.optString(5), a.optString(6), a.optString(7), a.optString(8), a.optString(9),
            a.optLong(10, 0L), a.optString(11), a.optBoolean(12, false)
        )
    }
}

internal data class Shelf(val title: String, val items: List<Entry>)
internal data class WatchTabs(val lyricsId: String = "", val relatedId: String = "")
internal data class CatalogPage(
    val shelves: List<Shelf>,
    val more: String = "",
    val headerTitle: String = "",
    val headerSub: String = "",
    val headerArt: String = "",
    val usedCursors: Set<String> = emptySet()
)

internal enum class Topic(val title: String, val browse: String, val personal: Boolean = false) {
    Home("Dành cho bạn", "FEmusic_home", true),
    Discover("Nổi bật", "FEmusic_explore"),
    New("Mới phát hành", "FEmusic_new_releases"),
    Charts("Xếp hạng", "FEmusic_charts"),
    Moods("Tâm trạng", "FEmusic_moods_and_genres"),
    Likes("Đã thích", "VLLM", true),
    MyPlaylists("Playlist", "FEmusic_liked_playlists", true),
    MyAlbums("Album", "", true),
    History("Lịch sử", "FEmusic_history", true),
    Saved("Đã lưu", "")
}

// Filter values shared with the desktop catalog (backend/src/ytm.rs).
internal enum class Kind(val title: String, val param: String) {
    All("Tất cả", ""),
    Tracks("Bài hát", "EgWKAQIIAWoQEAMQBBAJEAoQBRAREBAQFQ%3D%3D"),
    Albums("Album", "EgWKAQIYAWoQEAMQBBAJEAoQBRAREBAQFQ%3D%3D"),
    Artists("Nghệ sĩ", "EgWKAQIgAWoQEAMQBBAJEAoQBRAREBAQFQ%3D%3D"),
    Playlists("Danh sách", "EgeKAQQoADgBahIQAxAEEAkQDhAKEAUQERAQEBU%3D"),
    Community("Cộng đồng", "EgeKAQQoAEABahIQAxAEEAkQDhAKEAUQERAQEBU%3D"),
    Videos("Video", "EgWKAQIQAWoQEAMQBBAJEAoQBRAREBAQFQ%3D%3D")
}

internal const val SAVED_ALBUMS_TOKEN =
    "4qmFsgIoEhRGRW11c2ljX2xpa2VkX2FsYnVtcxoQZ2dNR0tnUUlBQkFCb0FZQg%3D%3D"

internal data class Request(
    val topic: Topic = Topic.Discover,
    val search: String = "",
    val kind: Kind = Kind.All,
    val detail: Entry? = null
) {
    val title get() = when {
        detail?.video == true -> "Radio · " + detail.name
        detail != null -> detail.name
        search.isNotEmpty() -> search
        else -> topic.title
    }
    val path get() = when {
        detail?.video == true -> "next"
        search.isNotBlank() -> "search"
        else -> "browse"
    }
    val isPublicDiskCacheable get() =
        search.isBlank() && !topic.personal &&
            (detail == null || (!detail.video && (detail.id.startsWith("MPRE") || detail.isArtist)))

    fun body(more: String = "") = JSONObject().apply {
        when {
            more.isNotEmpty() -> {
                put("continuation", more)
                if (detail?.video == true) {
                    put("enablePersistentPlaylistPanel", true)
                    put("isAudioOnly", true)
                }
            }
            detail != null && detail.video -> {
                put("videoId", detail.id)
                put("playlistId", "RDAMVM" + detail.id)
                put("params", "wAEB8gECeAE%3D")
                put("enablePersistentPlaylistPanel", true)
                put("isAudioOnly", true)
                put("tunerSettingValue", "AUTOMIX_SETTING_NORMAL")
            }
            detail != null -> {
                put("browseId", detail.id)
                if (detail.params.isNotEmpty()) put("params", detail.params)
            }
            search.isNotBlank() -> {
                put("query", search)
                if (kind.param.isNotBlank()) put("params", kind.param)
            }
            topic == Topic.MyAlbums -> put("continuation", SAVED_ALBUMS_TOKEN)
            topic == Topic.History -> {
                put("browseId", topic.browse)
                put("params", "oggECgIIAQ%3D%3D")
            }
            else -> put("browseId", topic.browse)
        }
    }
}

private fun JSONObject?.obj(key: String) = this?.optJSONObject(key)
private fun JSONObject?.str(key: String) = this?.optString(key).orEmpty()
private fun JSONObject?.rows(key: String): List<JSONObject> {
    val array = this?.optJSONArray(key) ?: return emptyList()
    return (0 until array.length()).mapNotNull(array::optJSONObject)
}
private fun JSONObject?.text(): String {
    if (this == null) return ""
    val simple = str("simpleText").ifBlank { str("content") }
    return simple.ifBlank { rows("runs").joinToString("") { it.str("text") } }
}
private fun JSONObject?.linked() = rows("runs").firstOrNull().obj("navigationEndpoint")
private fun JSONObject?.browse() = obj("browseEndpoint")
private val idPattern = Regex("[A-Za-z0-9_-]{2,180}")

private fun parseDurationMs(text: String): Long {
    val trimmed = text.trim()
    val match = Regex("^(\\d+):([0-5]\\d)(?::([0-5]\\d))?$").matchEntire(trimmed) ?: return 0L
    val a = match.groupValues[1].toLongOrNull() ?: return 0L
    val b = match.groupValues[2].toLongOrNull() ?: return 0L
    val c = match.groupValues[3]
    val seconds = if (c.isEmpty()) a * 60 + b else a * 3600 + b * 60 + (c.toLongOrNull() ?: 0L)
    return seconds * 1000L
}

private fun JSONObject.bestThumb(minWidth: Int = 260): String {
    val thumb = obj("thumbnailRenderer") ?: obj("thumbnail") ?: obj("foregroundThumbnail") ?: obj("avatar")
    val inner = thumb.obj("musicThumbnailRenderer").obj("thumbnail")
        ?: thumb.obj("croppedSquareThumbnailRenderer").obj("thumbnail")
        ?: thumb.obj("thumbnail")
        ?: thumb
    val images = inner.rows("thumbnails")
    val raw = (images.firstOrNull { it.optInt("width") >= minWidth } ?: images.lastOrNull()).str("url")
    return if (raw.startsWith("//")) "https:$raw" else raw
}

private fun JSONObject.entry(): Entry? {
    val columns = rows("flexColumns").map { it.obj("musicResponsiveListItemFlexColumnRenderer").obj("text") }
    val title = columns.firstOrNull() ?: obj("title") ?: obj("buttonText") ?: obj("headline")
    val name = title.text().trim()
    if (name.isEmpty()) return null
    val overlayPlay = (obj("overlay") ?: obj("thumbnailOverlay"))
        .obj("musicItemThumbnailOverlayRenderer").obj("content")
        .obj("musicPlayButtonRenderer").obj("playNavigationEndpoint")
    val nav = obj("navigationEndpoint") ?: obj("onTap") ?: obj("clickCommand") ?: title.linked() ?: overlayPlay
    val browse = nav.browse()
    val data = obj("playlistItemData")
    val watch = nav.obj("watchEndpoint")
    val track = str("videoId").ifBlank { data.str("videoId") }.ifBlank { watch.str("videoId") }
    val id = browse.str("browseId").ifBlank { track }
    if (!idPattern.matches(id)) return null
    val videoType = watch.obj("watchEndpointMusicSupportedConfigs")
        .obj("watchEndpointMusicConfig").str("musicVideoType")
    val isTrack = browse == null || (track.isNotEmpty() && browse.str("browseId").isEmpty())
    val isSong = isTrack && (videoType == "MUSIC_VIDEO_TYPE_ATV" ||
        videoType == "MUSIC_VIDEO_TYPE_PRIVATELY_OWNED_TRACK")
    val text = columns.drop(1) + listOf(obj("subtitle"), obj("longBylineText"), obj("shortBylineText"))
    val credits = text.flatMap { it.rows("runs") }
    fun credit(prefix: String) = credits.firstOrNull {
        it.obj("navigationEndpoint").browse().str("browseId").startsWith(prefix)
    }
    val by = credit("UC") ?: credit("MPLA")
    val record = credit("MPRE")
    val subtitle = text.firstOrNull { it.text().isNotEmpty() }.text()
    val durationText = rows("fixedColumns").firstOrNull().obj("musicResponsiveListItemFixedColumnRenderer")
        .obj("text").text().ifBlank { obj("lengthText").text() }
    val durationMs = parseDurationMs(durationText).takeIf { it > 0L }
        ?: credits.firstNotNullOfOrNull { parseDurationMs(it.str("text")).takeIf { ms -> ms > 0L } }
        ?: (optLong("lengthSeconds", 0L).takeIf { it in 1L..604800L }?.times(1000L) ?: 0L)
    val art = bestThumb()
    val setVideoId = data.str("playlistSetVideoId").ifBlank { str("setVideoId") }
    return Entry(
        id = id,
        name = name,
        sub = listOf(subtitle, durationText).filter(String::isNotBlank).joinToString("  ·  "),
        art = art,
        video = isTrack,
        params = browse.str("params"),
        artist = by.obj("navigationEndpoint").browse().str("browseId"),
        album = record.obj("navigationEndpoint").browse().str("browseId"),
        artistName = by.str("text"),
        albumName = record.str("text"),
        durationMs = durationMs,
        setVideoId = setVideoId,
        isSong = isSong
    )
}

internal object CatalogParser {
    private val containers = setOf(
        "contents", "content", "tabs", "tabRenderer", "sectionListRenderer",
        "tabbedSearchResultsRenderer", "singleColumnBrowseResultsRenderer", "twoColumnBrowseResultsRenderer",
        "secondaryContents", "singleColumnMusicWatchNextResultsRenderer", "tabbedRenderer",
        "watchNextTabbedResultsRenderer", "musicQueueRenderer", "playlistPanelRenderer",
        "continuationContents", "onResponseReceivedActions", "onResponseReceivedCommands",
        "onResponseReceivedEndpoints", "appendContinuationItemsAction", "reloadContinuationItemsCommand",
        "continuationItems", "items", "itemSectionRenderer", "musicPlaylistShelfRenderer",
        "musicShelfContinuation", "musicPlaylistShelfContinuation", "gridContinuation",
        "sectionListContinuation", "playlistPanelContinuation", "musicCarouselShelfContinuation",
        "playlistPanelVideoWrapperRenderer", "primaryRenderer"
    )
    private val types = setOf(
        "musicResponsiveListItemRenderer", "musicMultiRowListItemRenderer",
        "musicTwoRowItemRenderer", "musicNavigationButtonRenderer",
        "playlistPanelVideoRenderer", "musicCardShelfRenderer"
    )
    private val headerTypes = listOf(
        "musicResponsiveHeaderRenderer", "musicImmersiveHeaderRenderer",
        "musicVisualHeaderRenderer", "musicDetailHeaderRenderer", "musicHeaderRenderer"
    )

    fun parse(response: JSONObject): CatalogPage {
        val groups = linkedMapOf<String, MutableList<Entry>>()
        var token = ""
        var headerTitle = ""
        var headerSub = ""
        var headerArt = ""

        fun readHeader(node: JSONObject) {
            // Artist photography and playlist covers are displayed well
            // above thumbnail size. The list can keep its smaller images.
            if (headerTitle.isBlank()) headerTitle = node.obj("title").text()
            if (headerSub.isBlank()) headerSub = node.obj("straplineTextOne").text().ifBlank {
                node.obj("subtitle").text()
            }
            if (headerArt.isBlank()) headerArt = node.bestThumb(820)
        }
        val rootHeader = response.obj("header")
        val editableInner = rootHeader.obj("musicEditablePlaylistDetailHeaderRenderer").obj("header")
        headerTypes.firstNotNullOfOrNull { editableInner.obj(it) ?: rootHeader.obj(it) }?.let(::readHeader)

        fun extractToken(node: JSONObject?) {
            if (token.isNotEmpty() || node == null) return
            val data = node.obj("nextContinuationData")
                ?: node.obj("nextRadioContinuationData")
                ?: node.obj("reloadContinuationData")
            val t = data.str("continuation")
                .ifBlank { node.obj("continuationEndpoint").obj("continuationCommand").str("token") }
            if (t.isNotEmpty() && t.length <= 16384) token = t
        }

        fun visit(value: Any?, section: String, depth: Int) {
            if (depth > 36) return
            when (value) {
                is JSONArray -> for (i in 0 until value.length()) visit(value.opt(i), section, depth + 1)
                is JSONObject -> {
                    val keys = value.keys()
                    while (keys.hasNext()) {
                        val key = keys.next()
                        val item = value.opt(key)
                        when (key) {
                            "musicResponsiveHeaderRenderer", "musicImmersiveHeaderRenderer",
                            "musicVisualHeaderRenderer", "musicDetailHeaderRenderer" ->
                                (item as? JSONObject)?.let(::readHeader)
                            in types -> (item as? JSONObject)?.entry()?.let {
                                // Explore shortcuts are already in the pinned chips.
                                if (it.isTopic && Topic.entries.any { topic -> topic.browse == it.id }) return@let
                                groups.getOrPut(section) { mutableListOf() }.add(it)
                            }
                            "gridRenderer", "musicShelfRenderer", "musicCarouselShelfRenderer" -> {
                                val shelf = value.obj(key)
                                val header = shelf.obj("header")
                                val title = (shelf.obj("title")
                                    ?: header.obj("musicCarouselShelfBasicHeaderRenderer").obj("title")
                                    ?: header.obj("gridHeaderRenderer").obj("title")
                                    ?: header.obj("musicShelfHeaderRenderer").obj("title")
                                    ?: header.obj("musicCardShelfHeaderBasicRenderer").obj("title")).text()
                                visit(item, title.ifBlank { section }, depth + 1)
                            }
                            "continuations" -> value.rows(key).firstOrNull()?.let(::extractToken)
                            "continuationItemRenderer" -> extractToken(value.obj(key))
                            in containers -> visit(item, section, depth + 1)
                        }
                    }
                }
            }
        }
        visit(response, "", 0)
        return CatalogPage(
            shelves = groups.map { (title, entries) -> Shelf(title, entries.distinctBy(Entry::key)) },
            more = token,
            headerTitle = headerTitle,
            headerSub = headerSub,
            headerArt = headerArt
        )
    }

    fun suggestions(data: JSONObject): List<String> = data.rows("contents").flatMap {
        it.obj("searchSuggestionsSectionRenderer").rows("contents")
    }.map {
        val r = it.obj("searchSuggestionRenderer") ?: it.obj("historySuggestionRenderer")
        r.obj("navigationEndpoint").obj("searchEndpoint").str("query")
            .ifBlank { r.obj("suggestion").text() }
    }.filter(String::isNotBlank).distinct().take(8)

    // Mirrors src/innertube/innertube.cpp detail::isLoggedOut().
    fun isLoggedOut(response: JSONObject): Boolean {
        val ctx = response.obj("responseContext") ?: return false
        if (ctx.obj("mainAppWebResponseContext")?.optBoolean("loggedOut") == true) return true
        if (ctx.optBoolean("loggedOut")) return true
        for (service in ctx.rows("serviceTrackingParams")) {
            for (param in service.rows("params")) {
                if (param.str("key") != "logged_in") continue
                val v = param.opt("value") ?: continue
                if (v == "0" || v == 0 || v == false || v == "false") return true
            }
        }
        return false
    }

    // Mirrors src/innertube/music_parser.cpp detail::accountHeader().
    fun accountHeader(response: JSONObject): Pair<String, String> {
        for (action in response.rows("actions")) {
            val header = action.obj("openPopupAction").obj("popup")
                .obj("multiPageMenuRenderer").obj("header").obj("activeAccountHeaderRenderer")
                ?: continue
            val name = header.obj("accountName").text().take(160)
            val photo = header.obj("accountPhoto").rows("thumbnails")
                .mapNotNull { it.str("url").takeIf { u -> u.startsWith("https://") } }
                .lastOrNull().orEmpty()
            if (name.isNotEmpty()) return name to photo
        }
        return "" to ""
    }

    // Mirrors src/innertube/music_parser.cpp detail::watchTabs().
    fun watchTabs(root: JSONObject): WatchTabs {
        var lyrics = ""
        var related = ""
        val target = root.obj("contents") ?: root
        val tabs = target.obj("singleColumnMusicWatchNextResultsRenderer")
            .obj("tabbedRenderer").obj("watchNextTabbedResultsRenderer").rows("tabs")
        for (t in tabs) {
            val tab = t.obj("tabRenderer") ?: continue
            val browse = tab.obj("endpoint").browse() ?: continue
            val pageType = browse.obj("browseEndpointContextSupportedConfigs")
                .obj("browseEndpointContextMusicConfig").str("pageType")
            val id = browse.str("browseId")
            if (id.isEmpty() || id.length > 2048) continue
            if (pageType.endsWith("_LYRICS") || id.startsWith("MPLY")) lyrics = id
            else if (pageType.endsWith("_RELATED") || id.startsWith("MPTR") || tab.str("title") == "Related") related = id
        }
        return WatchTabs(lyrics, related)
    }

    // Mirrors src/innertube/music_parser.cpp detail::lyricsText().
    fun lyricsText(root: JSONObject): String {
        val contents = root.obj("contents") ?: return ""
        val timed = contents.obj("elementRenderer").obj("newElement").obj("type")
            .obj("componentType").obj("model").obj("timedLyricsModel").obj("lyricsData")
            .rows("timedLyricsData")
        if (timed.isNotEmpty()) {
            val sb = StringBuilder()
            var hasWords = false
            for (line in timed.take(5000)) {
                val cue = line.obj("cueRange") ?: continue
                if (!cue.has("startTimeMilliseconds")) continue
                val ms = YtPolicy.number(cue, "startTimeMilliseconds") ?: continue
                if (ms >= 360_000_000L || sb.length > 512 * 1024) break
                val words = line.str("lyricLine").take(1024)
                if (words.any { it !in " \r\n\t♪♫♬♩…・.·—-" }) hasWords = true
                val mins = ms / 60000
                val secs = (ms / 1000) % 60
                val millis = ms % 1000
                sb.append("[%02d:%02d.%03d]%s\n".format(mins, secs, millis, words))
            }
            if (hasWords) return sb.toString()
        }
        for (raw in contents.obj("sectionListRenderer").rows("contents")) {
            val desc = raw.obj("musicDescriptionShelfRenderer").obj("description").text()
            if (desc.isNotBlank()) return desc.take(512 * 1024)
        }
        return ""
    }
}
