package dev.yada.music

import android.content.Context
import android.graphics.Bitmap
import android.graphics.BitmapFactory
import android.util.LruCache
import androidx.compose.runtime.*
import kotlinx.coroutines.*
import org.json.JSONArray
import org.json.JSONObject
import java.io.ByteArrayOutputStream
import java.io.IOException
import java.net.URL
import javax.net.ssl.HttpsURLConnection

// Guest catalog only. No login state, cookies, player or audio requests.
internal object Online {
    private const val origin = "https://music.youtube.com"
    private val covers = object : LruCache<String, Bitmap>(12 * 1024 * 1024) {
        override fun sizeOf(key: String, value: Bitmap) = value.byteCount
    }
    private val downloads = Dispatchers.IO.limitedParallelism(4)
    private suspend fun request(url: URL, limit: Int, body: ByteArray? = null): ByteArray {
        val client = url.openConnection() as HttpsURLConnection
        try {
            client.instanceFollowRedirects = false
            client.connectTimeout = 7000
            client.readTimeout = 10000
            if (body != null) {
                client.requestMethod = "POST"
                client.doOutput = true
                client.setRequestProperty("Content-Type", "application/json; charset=UTF-8")
                client.outputStream.use { it.write(body) }
            }
            if (client.responseCode != 200 || client.contentLengthLong > limit) throw IOException()
            if (body == null && client.contentType?.startsWith("image/") != true) throw IOException()
            return client.inputStream.use { stream ->
                val buffer = ByteArray(16384)
                val bytes = ByteArrayOutputStream()
                while (true) {
                    currentCoroutineContext().ensureActive()
                    val n = stream.read(buffer)
                    if (n < 0) break
                    if (bytes.size() + n > limit) throw IOException()
                    bytes.write(buffer, 0, n)
                }
                bytes.toByteArray()
            }
        } finally { client.disconnect() }
    }

    private suspend fun data(path: String, body: JSONObject): JSONObject {
        val client = JSONObject().put("clientName", "WEB_REMIX").put("clientVersion", "1.20261006.10.00")
            .put("hl", "vi").put("gl", "VN")
        body.put("context", JSONObject().put("client", client))
        val response = request(URL("$origin/youtubei/v1/$path?prettyPrint=false"),
            6 * 1024 * 1024, body.toString().toByteArray())
        return JSONObject(String(response, Charsets.UTF_8))
    }

    suspend fun load(page: Request, more: String = "") = withContext(Dispatchers.IO) {
        CatalogParser.parse(data(page.path, page.body(more)))
    }
    suspend fun suggestions(query: String) = withContext(Dispatchers.IO) {
        CatalogParser.suggestions(data("music/get_search_suggestions", JSONObject().put("input", query)))
    }

    fun cached(url: String) = covers.get(url)
    suspend fun image(address: String): Bitmap? = withContext(downloads) {
        covers.get(address)?.let { return@withContext it }
        try {
            val url = URL(address)
            if (url.protocol != "https" || url.port !in listOf(-1, 443) || url.userInfo != null ||
                !(url.host.endsWith(".ytimg.com") || url.host.endsWith(".googleusercontent.com") ||
                    url.host.endsWith(".ggpht.com"))) return@withContext null
            val bytes = request(url, 2 * 1024 * 1024)
            val options = BitmapFactory.Options().apply { inJustDecodeBounds = true }
            BitmapFactory.decodeByteArray(bytes, 0, bytes.size, options)
            val edge = maxOf(options.outWidth, options.outHeight)
            if (edge !in 1..8192) return@withContext null
            options.inJustDecodeBounds = false
            options.inSampleSize = 1
            while (edge / options.inSampleSize > 640) options.inSampleSize *= 2
            BitmapFactory.decodeByteArray(bytes, 0, bytes.size, options)?.also { covers.put(address, it) }
        } catch (e: CancellationException) { throw e }
        catch (_: Exception) { null }
    }
}

internal class Discovery(context: Context) {
    private val prefs = context.getSharedPreferences("discover", Context.MODE_PRIVATE)
    private val pages = LruCache<Request, CatalogPage>(12)
    private var stack by mutableStateOf(listOf(Request()))
    val page get() = stack.last()
    val canGoBack get() = stack.size > 1
    var selected by mutableStateOf<Entry?>(null)
    var editing by mutableStateOf(false)
    var input by mutableStateOf("")
    var recent by mutableStateOf(read("recent"))
        private set
    var saved by mutableStateOf(read("saved"))
        private set
    private fun read(key: String): List<Entry> {
        val data = JSONArray(prefs.getString(key, "[]"))
        return List(data.length()) { Entry.restore(data.getJSONArray(it)) }
    }
    private fun store(key: String, values: List<Entry>) {
        prefs.edit().putString(key, JSONArray(values.map(Entry::json)).toString()).apply()
    }
    fun toggle(item: Entry) {
        saved = if (saved.any { it.key == item.key }) saved.filterNot { it.key == item.key }
            else listOf(item) + saved
        store("saved", saved)
    }
    fun clearRecent() { recent = emptyList(); store("recent", recent) }
    fun rememberItem(item: Entry) {
        if (item.isTopic) return
        recent = (listOf(item) + recent.filterNot { it.key == item.key }).take(32)
        store("recent", recent)
    }
    fun back() {
        when {
            selected != null -> selected = null
            editing -> editing = false
            canGoBack -> stack = stack.dropLast(1)
        }
    }
    fun home(topic: Topic) {
        editing = false
        stack = listOf(Request(topic))
    }
    fun open(item: Entry) {
        selected = null
        editing = false
        rememberItem(item)
        val next = Request(detail = item)
        if (page != next) stack = listOf(stack.first()) + (stack.drop(1) + next).takeLast(23)
    }
    fun search(text: String, kind: Kind = Kind.All) {
        val query = text.trim().take(140)
        input = query
        editing = query.isBlank()
        if (!editing) {
            val base = if (page.search.isNotBlank()) stack.dropLast(1) else stack
            stack = (base + Request(search = query, kind = kind)).takeLast(24)
        }
    }
    fun cached(page: Request) = pages.get(page)
    suspend fun load(page: Request, previous: CatalogPage? = null): CatalogPage {
        val data = Online.load(page, previous?.more.orEmpty())
        val combined = if (previous == null || previous.shelves.isEmpty()) data else {
            val last = previous.shelves.last()
            val entries = (last.items + data.shelves.flatMap { it.items }).distinctBy(Entry::key)
            CatalogPage(previous.shelves.dropLast(1) + Shelf(last.title, entries),
                data.more.takeUnless { it == previous.more || last.items.size == entries.size }.orEmpty())
        }
        currentCoroutineContext().ensureActive()
        pages.put(page, combined)
        return combined
    }
}
