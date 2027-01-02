package dev.yada.music

import android.content.Context
import android.util.LruCache
import kotlinx.coroutines.delay
import org.json.JSONObject
import java.io.File
import java.io.IOException
import java.security.MessageDigest
import java.util.TimeZone

// Singleton container wiring the native Android YouTube Music backend stack.
internal object YtBackend {
    @Volatile private var initialized = false
    lateinit var stats: YtStats
        private set
    lateinit var session: YtSessionManager
        private set
    lateinit var solver: YtJsSolver
        private set
    lateinit var resolver: YtStreamResolver
        private set
    lateinit var client: YtClient
        private set

    fun init(context: Context) {
        if (initialized) return
        synchronized(this) {
            if (initialized) return
            val app = context.applicationContext
            stats = YtStats()
            session = YtSessionManager(app, stats)
            solver = YtJsSolver(app, stats)
            resolver = YtStreamResolver(session, solver, stats)
            client = YtClient(app, session, stats)
            initialized = true
        }
    }

    fun isReady() = initialized
}

// Native Android replacement for src/innertube/innertube.cpp InnerTubeClient
// + music_services.cpp + account_library.cpp.
internal class YtClient(
    context: Context,
    private val session: YtSessionManager,
    private val stats: YtStats
) {
    private data class CachedEntry(val json: String, val expiresAtMs: Long)

    private val memoryCache = object : LruCache<String, CachedEntry>(48) {}
    private val diskDir = File(context.cacheDir, "ytm_cache")
    @Volatile private var retryAtMs = 0L

    fun clearCache() {
        memoryCache.evictAll()
        diskDir.listFiles()?.forEach { it.delete() }
        retryAtMs = 0L
    }

    suspend fun load(page: Request, more: String = "", refresh: Boolean = false): CatalogPage {
        val body = page.body(more)
        val ttlMs = when (page.path) {
            "browse" -> 600_000L
            "search" -> 120_000L
            else -> 60_000L
        }
        val publicDisk = more.isEmpty() && page.isPublicDiskCacheable && !session.isSignedIn()
        val doc = call(page.path, body, publicDisk = publicDisk, refresh = refresh, ttlMs = ttlMs)
        return CatalogParser.parse(doc)
    }

    suspend fun suggestions(query: String): List<String> {
        val doc = call(
            "music/get_search_suggestions",
            JSONObject().put("input", query),
            publicDisk = false,
            refresh = false,
            ttlMs = 25_000L
        )
        return CatalogParser.suggestions(doc)
    }

    suspend fun lyrics(videoId: String): String {
        val next = call("next", JSONObject().put("videoId", videoId), false, false, 60_000L)
        val tabs = CatalogParser.watchTabs(next)
        if (tabs.lyricsId.isEmpty()) return ""
        val browse = call("browse", JSONObject().put("browseId", tabs.lyricsId), false, false, 600_000L)
        return CatalogParser.lyricsText(browse)
    }

    suspend fun rateLike(videoId: String, like: Boolean) {
        val body = JSONObject().put("target", JSONObject().put("videoId", videoId))
        callSignedIn(if (like) "like/like" else "like/removelike", body)
    }

    suspend fun createPlaylist(title: String): String {
        val clean = title.trim().take(150)
        if (clean.isEmpty()) throw IOException("Tên danh sách không được để trống.")
        val body = JSONObject().put("title", clean).put("privacyStatus", "PRIVATE")
        val res = callSignedIn("playlist/create", body)
        return res.optString("playlistId").takeIf { it.isNotEmpty() }
            ?: throw IOException("YouTube Music chưa xác nhận tạo danh sách.")
    }

    suspend fun callSignedIn(endpoint: String, body: JSONObject): JSONObject {
        val epoch = session.epoch()
        if (!session.isSignedIn()) throw IOException("Hãy đăng nhập YouTube Music trước.")
        return perform(endpoint, body, publicDisk = false, signedWeb = true, expectedEpoch = epoch)
    }

    suspend fun call(
        endpoint: String,
        body: JSONObject,
        publicDisk: Boolean = false,
        refresh: Boolean = false,
        ttlMs: Long = 120_000L
    ): JSONObject {
        val epoch = session.epoch()
        val signedWeb = session.isSignedIn()
        val key = (if (signedWeb) "web|$epoch|" else "public|") + endpoint + "|" + body.toString()
        val now = System.currentTimeMillis()
        if (!refresh) {
            memoryCache.get(key)?.let { entry ->
                if (entry.expiresAtMs > now) return JSONObject(entry.json)
            }
            if (publicDisk && !signedWeb) {
                readDisk(key, ttlMs)?.let { raw ->
                    memoryCache.put(key, CachedEntry(raw, now + ttlMs))
                    return JSONObject(raw)
                }
            }
        }
        val fresh = perform(endpoint, body, publicDisk && !signedWeb, signedWeb, epoch)
        if (epoch != session.epoch()) throw IOException("Tài khoản đã thay đổi. Hãy tải lại.")
        val raw = fresh.toString()
        memoryCache.put(key, CachedEntry(raw, System.currentTimeMillis() + ttlMs))
        if (publicDisk && !signedWeb) writeDisk(key, raw)
        return fresh
    }

    private suspend fun perform(
        endpoint: String,
        rawBody: JSONObject,
        publicDisk: Boolean,
        signedWeb: Boolean,
        expectedEpoch: Long
    ): JSONObject {
        val version = session.clientVersion()
        var account = session.activeAccount()
        if (signedWeb && account == null) {
            throw IOException("Hãy đăng nhập YouTube Music lại.")
        }
        var rotated = false
        var attempt = 0
        while (true) {
            val now = System.currentTimeMillis()
            if (now < retryAtMs) {
                throw IOException("YouTube Music đang bận. Hãy thử lại sau.")
            }
            if (attempt > 0) {
                stats.retries.incrementAndGet()
                delay(350L shl (attempt - 1))
            }
            if (session.epoch() != expectedEpoch || (account != null) != signedWeb) {
                throw IOException("Tài khoản đã thay đổi. Hãy tải lại.")
            }
            val payload = JSONObject(rawBody.toString())
            val visitor = if (signedWeb) account?.visitorData.orEmpty() else session.visitorId()
            val country = account?.region?.ifEmpty { session.region() } ?: session.region().ifEmpty { "VN" }
            val lang = account?.language?.ifEmpty { "vi" } ?: "vi"
            val tz = TimeZone.getDefault()
            val offsetMin = tz.getOffset(now) / 60_000
            val clientObj = JSONObject()
                .put("clientName", "WEB_REMIX")
                .put("clientVersion", version)
                .put("platform", "DESKTOP")
                .put("originalUrl", ORIGIN)
                .put("hl", lang)
                .put("timeZone", tz.id)
                .put("utcOffsetMinutes", offsetMin)
            if (country.isNotEmpty()) clientObj.put("gl", country)
            if (visitor.isNotEmpty()) clientObj.put("visitorData", visitor)
            payload.put("context", JSONObject()
                .put("client", clientObj)
                .put("request", JSONObject().put("useSsl", true))
                .put("user", JSONObject().put("lockedSafetyMode", false)))

            val baseHeaders = mutableMapOf(
                "Content-Type" to "application/json; charset=UTF-8",
                "Accept" to "application/json",
                "Origin" to ORIGIN,
                "X-Origin" to ORIGIN,
                "Referer" to ORIGIN,
                "X-YouTube-Client-Name" to "67",
                "X-YouTube-Client-Version" to version
            )
            if (visitor.isNotEmpty()) baseHeaders["X-Goog-Visitor-Id"] = visitor
            val headers = if (signedWeb && account != null) {
                baseHeaders + session.signHeaders(ORIGIN, account)
            } else {
                baseHeaders["User-Agent"] = YtHttp.DESKTOP_UA
                baseHeaders["Cookie"] = YtSessionManager.GUEST_COOKIE
                baseHeaders
            }

            val reply = try {
                YtHttp.post(
                    "$ORIGIN/youtubei/v1/$endpoint?prettyPrint=false",
                    headers = headers,
                    body = payload.toString().toByteArray(Charsets.UTF_8),
                    stats = stats
                )
            } catch (e: IOException) {
                if (attempt < 2) { attempt++; continue }
                throw e
            }
            if (session.epoch() != expectedEpoch) {
                throw IOException("Tài khoản đã thay đổi. Hãy tải lại.")
            }
            if (signedWeb && reply.setCookies.isNotEmpty()) {
                session.updateCookies(reply.setCookies, expectedEpoch)
                account = session.activeAccount()
            }
            val status = reply.status
            if (status == 429 || ((status == 503 || status == 408) && reply.retryAfterSeconds > 0)) {
                retryAtMs = System.currentTimeMillis() + (if (reply.retryAfterSeconds > 0) reply.retryAfterSeconds else 30L) * 1000L
                throw YtHttpException(status, reply.retryAfterSeconds,
                    "YouTube Music yêu cầu tạm dừng (HTTP $status). Hãy thử lại sau.")
            }
            if ((status == 408 || status == 500 || status == 502 || status == 503 || status == 504) && attempt < 2) {
                attempt++; continue
            }
            // Mirrors ytm-rs: YouTube Music intermittently returns 403 and accepts a retry moments later.
            if (status == 403 && attempt < 3) {
                attempt++; continue
            }
            if (status == 403) throw YtHttpException(403, message = "YouTube Music từ chối truy cập (HTTP 403).")
            if (status == 404) throw YtHttpException(404, message = "Không tìm thấy trang này trên YouTube Music.")
            if (status != 200 && status != 401) throw YtHttpException(status)

            val doc = if (status == 200) JSONObject(reply.text()) else JSONObject()
            if (status == 401 || (signedWeb && CatalogParser.isLoggedOut(doc))) {
                if (signedWeb && !rotated && session.rotateCookies(expectedEpoch)) {
                    rotated = true
                    account = session.activeAccount()
                    attempt++
                    continue
                }
                throw IOException("Phiên đăng nhập đã hết hạn. Hãy đăng nhập YouTube Music lại.")
            }
            if (doc.has("error")) throw IOException("YouTube Music từ chối yêu cầu.")
            if (!signedWeb) {
                val vd = doc.optJSONObject("responseContext")?.optString("visitorData").orEmpty()
                if (vd.isNotEmpty()) session.rememberVisitor(vd)
            }
            if (publicDisk && !signedWeb) {
                doc.remove("responseContext")
                doc.remove("trackingParams")
            }
            return doc
        }
    }

    private fun diskFile(key: String): File {
        val digest = MessageDigest.getInstance("SHA-256").digest(key.toByteArray(Charsets.UTF_8))
        val name = digest.joinToString("") { "%02x".format(it) }
        return File(diskDir, "$name.json")
    }

    private fun readDisk(key: String, ttlMs: Long): String? = runCatching {
        val f = diskFile(key)
        if (!f.exists()) return null
        if (System.currentTimeMillis() - f.lastModified() > ttlMs) return null
        f.readText(Charsets.UTF_8)
    }.getOrNull()

    private fun writeDisk(key: String, raw: String) {
        runCatching {
            diskDir.mkdirs()
            val files = diskDir.listFiles()
            if (files != null && files.size > 60) {
                files.sortedBy { it.lastModified() }.take(files.size - 40).forEach { it.delete() }
            }
            diskFile(key).writeText(raw, Charsets.UTF_8)
        }
    }

    companion object {
        const val ORIGIN = "https://music.youtube.com"
    }
}
