package dev.yada.music

import kotlinx.coroutines.CancellationException
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.currentCoroutineContext
import kotlinx.coroutines.ensureActive
import kotlinx.coroutines.isActive
import kotlinx.coroutines.job
import kotlinx.coroutines.withContext
import org.json.JSONObject
import java.io.ByteArrayOutputStream
import java.io.IOException
import java.net.URL
import java.util.concurrent.atomic.AtomicLong
import java.util.zip.GZIPInputStream
import javax.net.ssl.HttpsURLConnection

// Native Android HTTP transport replacing curl_transport.cpp.
internal data class YtStatsSnapshot(
    val requests: Long = 0,
    val retries: Long = 0,
    val playerReplies: Long = 0,
    val audioFormats: Long = 0,
    val directFormats: Long = 0,
    val cipheredFormats: Long = 0,
    val adTimelines: Long = 0,
    val bytes: Long = 0
)

internal class YtStats {
    val requests = AtomicLong()
    val retries = AtomicLong()
    val playerReplies = AtomicLong()
    val audioFormats = AtomicLong()
    val directFormats = AtomicLong()
    val cipheredFormats = AtomicLong()
    val adTimelines = AtomicLong()
    val bytes = AtomicLong()

    fun measurePlayer(doc: JSONObject) {
        var count = 0L
        var direct = 0L
        var cipher = 0L
        val formats = doc.optJSONObject("streamingData")?.optJSONArray("adaptiveFormats")
        if (formats != null) {
            val limit = minOf(formats.length(), 256)
            for (i in 0 until limit) {
                val f = formats.optJSONObject(i) ?: continue
                if (!f.optString("mimeType").startsWith("audio/")) continue
                count++
                if (f.has("signatureCipher") || f.has("cipher")) cipher++
                else if (YtPolicy.isValidMediaOrigin(f.optString("url"))) direct++
            }
        }
        playerReplies.incrementAndGet()
        audioFormats.addAndGet(count)
        directFormats.addAndGet(direct)
        cipheredFormats.addAndGet(cipher)
        if (YtPolicy.hasAdTimeline(doc)) adTimelines.incrementAndGet()
    }

    fun snapshot() = YtStatsSnapshot(
        requests = requests.get(),
        retries = retries.get(),
        playerReplies = playerReplies.get(),
        audioFormats = audioFormats.get(),
        directFormats = directFormats.get(),
        cipheredFormats = cipheredFormats.get(),
        adTimelines = adTimelines.get(),
        bytes = bytes.get()
    )
}

internal data class YtHttpResponse(
    val status: Int,
    val contentType: String,
    val retryAfterSeconds: Long,
    val body: ByteArray,
    val setCookies: List<String>
) {
    fun text() = String(body, Charsets.UTF_8)
}

internal class YtHttpException(
    val status: Int,
    val retryAfterSeconds: Long = 0L,
    override val message: String = "YouTube Music trả về HTTP $status"
) : IOException(message)

internal object YtHttp {
    const val DESKTOP_UA =
        "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/140.0.0.0 Safari/537.36"
    const val API_LIMIT = 8 * 1024 * 1024
    const val HTML_LIMIT = 4 * 1024 * 1024
    const val IMAGE_LIMIT = 2 * 1024 * 1024

    fun isAllowedApiHost(host: String): Boolean {
        val h = host.lowercase()
        return h == "www.youtube.com" || h == "music.youtube.com" || h == "youtube.com" ||
            h == "accounts.youtube.com" || h == "manifest.googlevideo.com" ||
            (h.endsWith(".googlevideo.com") && !h.startsWith('.') && !h.contains(".."))
    }

    fun isAllowedImageHost(host: String): Boolean {
        val h = host.lowercase()
        return h.endsWith(".ytimg.com") || h.endsWith(".googleusercontent.com") ||
            h.endsWith(".ggpht.com")
    }

    suspend fun get(
        url: String,
        headers: Map<String, String> = emptyMap(),
        limit: Int = API_LIMIT,
        stats: YtStats? = null,
        image: Boolean = false
    ): YtHttpResponse = request(url, "GET", headers, null, limit, stats, image)

    suspend fun post(
        url: String,
        headers: Map<String, String> = emptyMap(),
        body: ByteArray,
        limit: Int = API_LIMIT,
        stats: YtStats? = null
    ): YtHttpResponse = request(url, "POST", headers, body, limit, stats, false)

    private suspend fun request(
        rawUrl: String,
        method: String,
        headers: Map<String, String>,
        body: ByteArray?,
        limit: Int,
        stats: YtStats?,
        image: Boolean
    ): YtHttpResponse = withContext(Dispatchers.IO) {
        currentCoroutineContext().ensureActive()
        if (rawUrl.any { it == '\r' || it == '\n' || it == '\u0000' || it == ' ' }) {
            throw IOException("Invalid URL")
        }
        val url = URL(rawUrl)
        val allowed = if (image) isAllowedImageHost(url.host) else isAllowedApiHost(url.host)
        if (url.protocol != "https" || url.port !in listOf(-1, 443) || url.userInfo != null || !allowed) {
            throw IOException("Blocked host: ${url.host}")
        }
        val conn = url.openConnection() as HttpsURLConnection
        val cancelHandle = currentCoroutineContext().job.invokeOnCompletion { cause ->
            if (cause != null) runCatching { conn.disconnect() }
        }
        try {
            conn.instanceFollowRedirects = false
            conn.connectTimeout = 7000
            conn.readTimeout = 15000
            conn.requestMethod = method
            conn.useCaches = false
            var hasUa = false
            var hasAcceptEnc = false
            headers.forEach { (k, v) ->
                if (k.isNotEmpty() && v.isNotEmpty() &&
                    k.none { it == '\r' || it == '\n' || it == '\u0000' } &&
                    v.none { it == '\r' || it == '\n' || it == '\u0000' }
                ) {
                    conn.setRequestProperty(k, v)
                    if (k.equals("User-Agent", true)) hasUa = true
                    if (k.equals("Accept-Encoding", true)) hasAcceptEnc = true
                }
            }
            if (!hasUa) conn.setRequestProperty("User-Agent", DESKTOP_UA)
            if (!hasAcceptEnc && !image) conn.setRequestProperty("Accept-Encoding", "gzip")
            if (body != null) {
                conn.doOutput = true
                conn.setFixedLengthStreamingMode(body.size)
                conn.outputStream.use { it.write(body) }
            }
            stats?.requests?.incrementAndGet()
            val status = conn.responseCode
            val contentType = conn.contentType.orEmpty()
            val retryAfter = conn.getHeaderField("Retry-After")?.trim()?.toLongOrNull()
                ?.coerceIn(0L, 86400L) ?: 0L
            val setCookies = buildList {
                conn.headerFields?.forEach { (key, values) ->
                    if (key != null && key.equals("Set-Cookie", true) && values != null) {
                        values.forEach { if (!it.isNullOrBlank()) add(it) }
                    }
                }
            }
            val rawLen = conn.contentLengthLong
            if (status == 200 && rawLen > limit) {
                throw IOException("Response exceeds limit")
            }
            val encoding = conn.contentEncoding.orEmpty()
            val readLimit = if (status in 200..299) limit else minOf(limit, 64 * 1024)
            val stream = if (status in 200..299) conn.inputStream else conn.errorStream
            val data = if (stream == null) ByteArray(0) else {
                val wrapped = if (encoding.equals("gzip", true)) GZIPInputStream(stream) else stream
                wrapped.use { input ->
                    val buf = ByteArray(16384)
                    val out = ByteArrayOutputStream()
                    while (true) {
                        currentCoroutineContext().ensureActive()
                        val n = input.read(buf)
                        if (n < 0) break
                        if (out.size() + n > readLimit) {
                            if (status in 200..299) throw IOException("Response exceeds limit")
                            break
                        }
                        out.write(buf, 0, n)
                    }
                    out.toByteArray()
                }
            }
            stats?.bytes?.addAndGet(data.size.toLong())
            YtHttpResponse(status, contentType, retryAfter, data, setCookies)
        } catch (e: CancellationException) {
            throw e
        } catch (e: IOException) {
            if (!currentCoroutineContext().isActive) throw CancellationException("Cancelled", e)
            throw e
        } finally {
            cancelHandle.dispose()
            conn.disconnect()
        }
    }
}
