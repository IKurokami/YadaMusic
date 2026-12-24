package dev.yada.music

import android.content.ContentUris
import android.content.Context
import android.content.Intent
import android.graphics.Bitmap
import android.graphics.BitmapFactory
import android.media.MediaMetadataRetriever
import android.net.Uri
import android.provider.MediaStore
import android.provider.OpenableColumns
import android.util.LruCache
import androidx.media3.common.MediaItem
import androidx.media3.common.MediaMetadata
import java.text.Normalizer
import org.json.JSONArray
import org.json.JSONObject

internal fun searchKey(value: String) = Normalizer.normalize(value.lowercase(), Normalizer.Form.NFD)
    .filter { Character.getType(it) != Character.NON_SPACING_MARK.toInt() }
    .replace('đ', 'd')

internal data class Song(
    val id: String, val title: String, val artist: String, val album: String, val length: Long
) {
    val key by lazy { searchKey("$title $artist $album") }

    fun mediaItem(): MediaItem = MediaItem.Builder().setMediaId(id).setUri(id)
        .setMediaMetadata(MediaMetadata.Builder().setTitle(title).setArtist(artist)
            .setAlbumTitle(album).build()).build()

    fun json() = JSONArray(listOf(id, title, artist, album, length))
}

private const val UNKNOWN = "Chưa rõ nghệ sĩ"

internal class Library(private val context: Context) {
    private val resolver = context.contentResolver
    private val prefs = context.getSharedPreferences("catalog", Context.MODE_PRIVATE)

    fun load(): List<Song> {
        val list = JSONArray(prefs.getString("songs", "[]"))
        return List(list.length()) {
            val s = list.getJSONArray(it)
            Song(s.getString(0), s.getString(1), s.getString(2), s.getString(3), s.getLong(4))
        }
    }

    fun save(songs: List<Song>) {
        prefs.edit().putString("songs", JSONArray(songs.map { it.json() }).toString()).apply()
    }

    fun ids(name: String): List<String> {
        val values = JSONArray(prefs.getString(name, "[]"))
        return List(values.length()) { values.getString(it) }
    }

    fun saveIds(name: String, values: Collection<String>) {
        prefs.edit().putString(name, JSONArray(values).toString()).apply()
    }

    fun playlists(): Map<String, List<String>> {
        val lists = JSONObject(prefs.getString("lists", "{}")!!)
        return lists.keys().asSequence().associateWith { name ->
            val ids = lists.getJSONArray(name)
            List(ids.length()) { ids.getString(it) }
        }
    }

    fun saveLists(lists: Map<String, List<String>>) {
        val data = JSONObject()
        lists.forEach { (name, ids) -> data.put(name, JSONArray(ids)) }
        prefs.edit().putString("lists", data.toString()).apply()
    }

    // The document picker grants access only to the selected tracks.
    fun readDocument(uri: Uri): Song {
        val name = resolver.query(uri, arrayOf(OpenableColumns.DISPLAY_NAME), null, null, null)
            ?.use { if (it.moveToFirst()) it.getString(0) else null }
        val reader = MediaMetadataRetriever()
        try {
            reader.setDataSource(context, uri)
            fun tag(key: Int) = reader.extractMetadata(key)?.takeIf(String::isNotBlank)
            val song = Song(
                uri.toString(),
                tag(MediaMetadataRetriever.METADATA_KEY_TITLE)
                    ?: name?.substringBeforeLast('.') ?: "Không có tên",
                tag(MediaMetadataRetriever.METADATA_KEY_ARTIST) ?: UNKNOWN,
                tag(MediaMetadataRetriever.METADATA_KEY_ALBUM).orEmpty(),
                tag(MediaMetadataRetriever.METADATA_KEY_DURATION)?.toLongOrNull() ?: 0
            )
            resolver.takePersistableUriPermission(uri, Intent.FLAG_GRANT_READ_URI_PERMISSION)
            return song
        } finally {
            reader.release()
        }
    }

    fun scan(): List<Song> {
        val music = MediaStore.Audio.Media.EXTERNAL_CONTENT_URI
        val columns = arrayOf("_id", "title", "artist", "album", "duration")
        return buildList {
            resolver.query(music, columns, "is_music != 0", null, "date_added DESC")?.use { c ->
                while (c.moveToNext()) {
                    fun label(index: Int) = c.getString(index)?.takeUnless { it.isBlank() || it == "<unknown>" }
                    add(Song(ContentUris.withAppendedId(music, c.getLong(0)).toString(),
                        label(1) ?: "Không có tên", label(2) ?: UNKNOWN, label(3).orEmpty(), c.getLong(4)))
                }
            }
        }
    }

    fun importLyrics(uri: Uri, id: String) {
        val source = resolver.openInputStream(uri)!!.bufferedReader().use { reader ->
            val buffer = CharArray(1024 * 512 + 1)
            var n = 0
            while (n < buffer.size) {
                val read = reader.read(buffer, n, buffer.size - n)
                if (read < 0) break
                n += read
            }
            require(n < buffer.size)
            String(buffer, 0, n)
        }
        require(Native.lyrics(source).isNotEmpty())
        prefs.edit().putString("lrc:$id", source).apply()
    }

    fun lyrics(id: String): List<Caption> {
        val source = prefs.getString("lrc:$id", null) ?: return emptyList()
        val rows = Native.lyrics(source)
        val wordTime = Regex("<[0-9]+:[0-9]+[.:]?[0-9]*>")
        return List(rows.size / 3) { i ->
            val p = 3 * i
            val text = source.substring(rows[p + 1], rows[p + 1] + rows[p + 2])
            Caption(rows[p].toLong(), wordTime.replace(text, ""))
        }
    }
}

internal data class Caption(val time: Long, val text: String)

internal class Sleeve(val bitmap: Bitmap, val accent: Int?) {
    val wash: Bitmap = run {
        val sample = Bitmap.createScaledBitmap(bitmap, 32, 32, true)
        val grid = IntArray(32 * 32)
        sample.getPixels(grid, 0, 32, 0, 0, 32, 32)
        Native.diffuse(grid)
        Bitmap.createBitmap(grid, 32, 32, Bitmap.Config.ARGB_8888)
    }
}

internal object Covers {
    private val cache = object : LruCache<String, Sleeve>(16 * 1024 * 1024) {
        override fun sizeOf(key: String, value: Sleeve) = value.bitmap.byteCount + value.wash.byteCount
    }
    private val missing = LruCache<String, Boolean>(512)

    fun cached(id: String) = cache.get(id)

    // Use the most prevalent chromatic hue. Ignore borders, shadows and
    // white lettering. Only the IO worker touches bitmap pixels.
    private fun accent(bitmap: Bitmap): Int? {
        val weight = FloatArray(24)
        val hsv = FloatArray(3)
        for (y in 0 until 16) for (x in 0 until 16) {
            val argb = bitmap.getPixel(bitmap.width * (2*x+1) / 32, bitmap.height * (2*y+1) / 32)
            if (android.graphics.Color.alpha(argb) < 160) continue
            android.graphics.Color.colorToHSV(argb, hsv)
            if (hsv[1] < .18f || hsv[2] < .14f) continue
            weight[(hsv[0] / 15).toInt() % 24] += hsv[1] * hsv[2]
        }
        val bin = weight.indices.maxBy { weight[it] }
        if (weight[bin] < 1f) return null
        return android.graphics.Color.HSVToColor(floatArrayOf(bin * 15f + 7.5f, .68f, .93f))
    }

    fun load(context: Context, id: String): Sleeve? {
        cache.get(id)?.let { return it }
        if (missing.get(id) == true) return null
        val bitmap = runCatching {
            val reader = MediaMetadataRetriever()
            val data = try {
                reader.setDataSource(context, Uri.parse(id))
                reader.embeddedPicture
            } finally {
                reader.release()
            } ?: return@runCatching null
            val options = BitmapFactory.Options().apply { inJustDecodeBounds = true }
            BitmapFactory.decodeByteArray(data, 0, data.size, options)
            if (options.outWidth <= 0 || options.outHeight <= 0) return@runCatching null
            options.inJustDecodeBounds = false
            options.inSampleSize = 1
            while (maxOf(options.outWidth, options.outHeight) / options.inSampleSize > 960)
                options.inSampleSize *= 2
            BitmapFactory.decodeByteArray(data, 0, data.size, options)
        }.getOrNull()
        if (bitmap == null) {
            missing.put(id, true)
            return null
        }
        return Sleeve(bitmap, accent(bitmap)).also { cache.put(id, it) }
    }
}
