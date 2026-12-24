package dev.yada.music

import org.json.JSONArray
import org.json.JSONObject

// Only metadata is represented here. A catalog item can never become a
// Media3 MediaItem. Media3 accepts local tracks selected by the user.
internal data class Entry(
    val id: String, val name: String, val sub: String = "", val art: String = "",
    val video: Boolean = false, val params: String = "",
    val artist: String = "", val album: String = "", val artistName: String = "", val albumName: String = ""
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
    fun json() = JSONArray(listOf(id, name, sub, art, video, params, artist, album, artistName, albumName))

    companion object {
        fun restore(a: JSONArray) = Entry(a.getString(0), a.getString(1), a.optString(2), a.optString(3),
            a.optBoolean(4), a.optString(5), a.optString(6), a.optString(7), a.optString(8), a.optString(9))
    }
}

internal data class Shelf(val title: String, val items: List<Entry>)
internal data class CatalogPage(val shelves: List<Shelf>, val more: String = "")
internal enum class Topic(val title: String, val browse: String) {
    Discover("Nổi bật", "FEmusic_explore"), New("Mới phát hành", "FEmusic_new_releases"),
    Charts("Xếp hạng", "FEmusic_charts"), Moods("Tâm trạng", "FEmusic_moods_and_genres"),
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

internal data class Request(val topic: Topic = Topic.Discover, val search: String = "",
    val kind: Kind = Kind.All, val detail: Entry? = null) {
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
    fun body(more: String = "") = JSONObject().apply {
        when {
            more.isNotEmpty() -> put("continuation", more)
            detail != null && detail.video -> {
                put("videoId", detail.id)
                put("playlistId", "RDAMVM" + detail.id)
                put("enablePersistentPlaylistPanel", true)
            }
            detail != null -> {
                put("browseId", detail.id)
                if (detail.params.isNotEmpty()) put("params", detail.params)
            }
            search.isNotBlank() -> {
                put("query", search)
                if (kind.param.isNotBlank()) put("params", kind.param)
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
private fun JSONObject?.text() = str("simpleText").ifBlank { rows("runs").joinToString("") { it.str("text") } }
private fun JSONObject?.linked() = rows("runs").firstOrNull().obj("navigationEndpoint")
private fun JSONObject?.browse() = obj("browseEndpoint")
private val idPattern = Regex("[A-Za-z0-9_-]{2,180}")

private fun JSONObject.entry(): Entry? {
    val columns = rows("flexColumns").map { it.obj("musicResponsiveListItemFlexColumnRenderer").obj("text") }
    val title = columns.firstOrNull() ?: obj("title") ?: obj("buttonText")
    val name = title.text().trim()
    if (name.isEmpty()) return null
    val nav = obj("navigationEndpoint") ?: obj("onTap") ?: obj("clickCommand") ?: title.linked()
    val browse = nav.browse()
    val track = str("videoId").ifBlank { obj("playlistItemData").str("videoId") }
        .ifBlank { nav.obj("watchEndpoint").str("videoId") }
    val id = browse.str("browseId").ifBlank { track }
    if (!idPattern.matches(id)) return null
    val text = columns.drop(1) + listOf(obj("subtitle"), obj("longBylineText"))
    val credits = text.flatMap { it.rows("runs") }
    fun credit(prefix: String) = credits.firstOrNull {
        it.obj("navigationEndpoint").browse().str("browseId").startsWith(prefix)
    }
    val by = credit("UC")
    val record = credit("MPRE")
    val subtitle = text.firstOrNull { it.text().isNotEmpty() }.text()
    val duration = rows("fixedColumns").firstOrNull().obj("musicResponsiveListItemFixedColumnRenderer")
        .obj("text").text().ifBlank { obj("lengthText").text() }
    val thumb = obj("thumbnailRenderer") ?: obj("thumbnail")
    val images = (thumb.obj("musicThumbnailRenderer").obj("thumbnail") ?: thumb).rows("thumbnails")
    val art = (images.firstOrNull { it.optInt("width") >= 260 } ?: images.lastOrNull()).str("url")
    return Entry(id, name, listOf(subtitle, duration).filter(String::isNotBlank).joinToString("  ·  "),
        art, browse == null, browse.str("params"), by.obj("navigationEndpoint").browse().str("browseId"),
        record.obj("navigationEndpoint").browse().str("browseId"), by.str("text"), record.str("text"))
}

// Only visit presentation containers. Never interpret menu actions, playback
// endpoints, tracking data or service responses as catalog rows.
internal object CatalogParser {
    private val containers = setOf("contents", "content", "tabs", "tabRenderer", "sectionListRenderer",
        "tabbedSearchResultsRenderer", "singleColumnBrowseResultsRenderer", "twoColumnBrowseResultsRenderer",
        "secondaryContents", "singleColumnMusicWatchNextResultsRenderer", "tabbedRenderer",
        "watchNextTabbedResultsRenderer", "musicQueueRenderer", "playlistPanelRenderer",
        "continuationContents", "onResponseReceivedActions", "appendContinuationItemsAction",
        "continuationItems", "items", "itemSectionRenderer", "musicPlaylistShelfRenderer",
        "musicShelfContinuation", "musicPlaylistShelfContinuation", "gridContinuation",
        "sectionListContinuation", "playlistPanelVideoWrapperRenderer", "primaryRenderer")
    private val types = setOf("musicResponsiveListItemRenderer", "musicTwoRowItemRenderer",
        "musicNavigationButtonRenderer", "playlistPanelVideoRenderer", "musicCardShelfRenderer")
    fun parse(response: JSONObject): CatalogPage {
        val groups = linkedMapOf<String, MutableList<Entry>>()
        var token = ""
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
                            in types -> (item as? JSONObject)?.entry()?.let {
                                // Explore shortcuts are already in the pinned chips.
                                if (it.isTopic && Topic.entries.any { topic -> topic.browse == it.id }) return@let
                                groups.getOrPut(section) { mutableListOf() }.add(it)
                            }
                            "gridRenderer", "musicShelfRenderer", "musicCarouselShelfRenderer" -> {
                                val shelf = value.obj(key)
                                val header = shelf.obj("header")
                                val title = (shelf.obj("title") ?: header.obj("musicCarouselShelfBasicHeaderRenderer").obj("title")
                                    ?: header.obj("gridHeaderRenderer").obj("title")).text()
                                visit(item, title.ifBlank { section }, depth + 1)
                            }
                            "continuations" -> if (token.isEmpty()) token = value.rows(key).firstOrNull()
                                .obj("nextContinuationData").str("continuation")
                            "continuationItemRenderer" -> if (token.isEmpty()) token = value.obj(key)
                                .obj("continuationEndpoint").obj("continuationCommand").str("token")
                            in containers -> visit(item, section, depth + 1)
                        }
                    }
                }
            }
        }
        visit(response, "", 0)
        return CatalogPage(groups.map { (title, entries) -> Shelf(title, entries.distinctBy(Entry::key)) }, token)
    }

    fun suggestions(data: JSONObject) = data.rows("contents").flatMap {
        it.obj("searchSuggestionsSectionRenderer").rows("contents")
    }.map { it.obj("searchSuggestionRenderer").obj("navigationEndpoint").obj("searchEndpoint").str("query") }
        .filter(String::isNotBlank).distinct().take(5)
}
