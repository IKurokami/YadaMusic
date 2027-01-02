package dev.yada.music

import android.content.Context
import android.graphics.Bitmap
import android.graphics.BitmapFactory
import android.util.LruCache
import androidx.compose.runtime.*
import kotlinx.coroutines.*
import kotlinx.coroutines.sync.Semaphore
import kotlinx.coroutines.sync.withPermit
import org.json.JSONArray

internal class CachedArt(val bitmap: Bitmap, val encoded: ByteArray? = null) {
    fun fits(target: Int): Boolean =
        encoded == null || (target > 0 && minOf(bitmap.width, bitmap.height) >= target)
}

// Image cache + catalog facade delegating API requests to YtBackend.client.
internal object Online {
    private val covers = object : LruCache<String, CachedArt>(16 * 1024 * 1024) {
        override fun sizeOf(key: String, value: CachedArt) =
            value.bitmap.allocationByteCount + (value.encoded?.size ?: 0)
    }
    private val downloads = Semaphore(3)
    private val decoders = Dispatchers.IO.limitedParallelism(2)
    private val reads = ArtworkLoads()
    @Volatile private var maxEdge = 640
    fun configure(budget: MotionBudget) {
        covers.resize(budget.coverBytes)
        maxEdge = budget.onlineCoverEdge
    }
    fun trim() = covers.trimToSize(covers.maxSize() / 4)

    suspend fun load(page: Request, more: String = "", refresh: Boolean = false) =
        withContext(Dispatchers.IO) {
            YtBackend.client.load(page, more, refresh)
        }

    suspend fun suggestions(query: String) = withContext(Dispatchers.IO) {
        YtBackend.client.suggestions(query)
    }

    fun cached(url: String, target: Int = 0) = covers.get(url)?.takeIf { it.fits(target) }?.bitmap

    suspend fun image(address: String, target: Int = 0): Bitmap? {
        if (address.isBlank()) return null
        return reads.load(address, { cached(address, target) }) {
            try {
                val bytes = covers.get(address)?.encoded ?: downloads.withPermit {
                    val reply = YtHttp.get(address, limit = YtHttp.IMAGE_LIMIT, image = true)
                    if (reply.status != 200 || !reply.contentType.startsWith("image/")) return@load null
                    reply.body
                }
                withContext(decoders) {
                    val options = BitmapFactory.Options().apply { inJustDecodeBounds = true }
                    BitmapFactory.decodeByteArray(bytes, 0, bytes.size, options)
                    val edge = maxEdge
                    val sample = artworkSample(options.outWidth, options.outHeight, edge, target, bytes.size)
                    if (sample == 0) return@withContext null
                    val reduced = target > 0 && sample > artworkSample(options.outWidth, options.outHeight, edge, 0, bytes.size)
                    options.inJustDecodeBounds = false
                    options.inSampleSize = sample
                    val image = BitmapFactory.decodeByteArray(bytes, 0, bytes.size, options) ?: return@withContext null
                    ensureActive()
                    image.prepareToDraw()
                    covers.put(address, CachedArt(image, if (reduced) bytes else null))
                    image
                }
            } catch (e: CancellationException) {
                throw e
            } catch (_: Exception) {
                null
            }
        }
    }
}

internal class Discovery(context: Context) {
    private val prefs = context.getSharedPreferences("discover", Context.MODE_PRIVATE)
    private val pages = LruCache<Request, CatalogPage>(16)
    private var lastEpoch = if (YtBackend.isReady()) YtBackend.session.epoch() else 0L
    var page by mutableStateOf(Request(Topic.Discover))
        private set
    var selected by mutableStateOf<Entry?>(null)
    var recent by mutableStateOf(read("recent"))
        private set
    var saved by mutableStateOf(read("saved"))
        private set


    fun syncEpoch() {
        if (!YtBackend.isReady()) return
        val epoch = YtBackend.session.epoch()
        if (epoch != lastEpoch) {
            lastEpoch = epoch
            pages.evictAll()
            page = Request(Topic.Discover)
        }
    }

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
    fun home(topic: Topic) { page = Request(topic) }
    fun clearCache() {
        pages.evictAll()
    }
    fun cached(page: Request) = pages.get(page)
    suspend fun load(page: Request, previous: CatalogPage? = null, refresh: Boolean = false): CatalogPage {
        val data = Online.load(page, previous?.more.orEmpty(), refresh)
        // Pagination may merge thousands of entries as the user flings.
        val combined = if (previous == null) data else withContext(Dispatchers.Default) {
            previous.append(data)
        }
        currentCoroutineContext().ensureActive()
        pages.put(page, combined)
        return combined
    }
}
