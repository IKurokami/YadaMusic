package dev.yada.music

import org.json.JSONArray
import org.json.JSONObject
import java.io.IOException
import java.util.Base64

// Direct Kotlin port of backend/src/policy.rs, xtags helper in innertube.rs,
// and second_host() in stream.rs.
internal enum class StreamWant { PLAY, AAC, ECONOMY, HIGH }

internal object YtPolicy {
    private val adKeys = listOf(
        "adPlacements", "playerAds", "adSlots", "adBreaks", "adParams", "adSafetyReason"
    )
    private val protectedKeys = listOf(
        "drmFamilies", "licenseInfos", "drmTrackType", "drmParams", "drmInfo",
        "signatureCipher", "cipher",
        "requiresAuthentication", "requiresSubscription", "paidContentOverlay",
        "playbackRestriction", "paidContentMetadata", "paywall", "requiresPayment",
        "errorScreen", "liveStreamability"
    )
    private val webProtectedKeys = protectedKeys - setOf("signatureCipher", "cipher")
    private val originalAcontBytes = byteArrayOf(
        0x05, 'a'.code.toByte(), 'c'.code.toByte(), 'o'.code.toByte(), 'n'.code.toByte(), 't'.code.toByte(),
        0x12, 0x08, 'o'.code.toByte(), 'r'.code.toByte(), 'i'.code.toByte(), 'g'.code.toByte(),
        'i'.code.toByte(), 'n'.code.toByte(), 'a'.code.toByte(), 'l'.code.toByte()
    )
    private const val MAX_SIZE_BYTES = 16L * 1024L * 1024L * 1024L

    fun number(obj: JSONObject?, key: String): Long? {
        if (obj == null || !obj.has(key) || obj.isNull(key)) return null
        val raw = obj.opt(key) ?: return null
        return when (raw) {
            is Number -> raw.toLong().takeIf { it >= 0L }
            is String -> raw.trim().toLongOrNull()?.takeIf { it >= 0L }
            else -> null
        }
    }

    private fun present(obj: JSONObject?, key: String): Boolean {
        if (obj == null || !obj.has(key) || obj.isNull(key)) return false
        return when (val v = obj.opt(key)) {
            null, JSONObject.NULL -> false
            is Boolean -> v
            is JSONArray -> v.length() > 0
            is String -> v.isNotEmpty()
            else -> true
        }
    }

    fun hasAdTimeline(doc: JSONObject): Boolean {
        val scopes = listOfNotNull(doc, doc.optJSONObject("streamingData"))
        return scopes.any { p ->
            adKeys.any { present(p, it) } ||
                (p.opt("adBreakHeartbeatParams") !is String && present(p, "adBreakHeartbeatParams"))
        }
    }

    fun isProtected(obj: JSONObject?, allowCipher: Boolean = false): Boolean {
        if (obj == null) return false
        val keys = if (allowCipher) webProtectedKeys else protectedKeys
        return keys.any { present(obj, it) }
    }

    fun authorize(doc: JSONObject, videoId: String, allowCipher: Boolean = false): Long {
        val status = doc.optJSONObject("playabilityStatus")
        val details = doc.optJSONObject("videoDetails")
        val data = doc.optJSONObject("streamingData")
        val ok = status?.optString("status") == "OK" &&
            details?.optString("videoId") == videoId &&
            !hasAdTimeline(doc) &&
            !present(details, "isLive") &&
            !present(details, "isUpcoming") &&
            !isProtected(doc, allowCipher) &&
            !isProtected(details, allowCipher) &&
            !isProtected(data, allowCipher) &&
            !isProtected(status, allowCipher)
        if (!ok) {
            throw IOException("Bài hát này yêu cầu trình phát YouTube Music chính thức.")
        }
        val ttl = if (data != null && data.has("expiresInSeconds")) {
            number(data, "expiresInSeconds") ?: 0L
        } else 300L
        if (ttl < 15L) throw IOException("Luồng phát đã hết hạn.")
        return ttl.coerceAtMost(21600L)
    }

    fun bitrate(f: JSONObject): Long = number(f, "averageBitrate") ?: number(f, "bitrate") ?: 0L

    fun expirySeconds(url: String, nowSeconds: Long = System.currentTimeMillis() / 1000L): Long? {
        val qIdx = url.indexOf('?')
        if (qIdx < 0) return null
        val query = url.substring(qIdx + 1)
        val end = query.split('&').firstNotNullOfOrNull {
            if (it.startsWith("expire=")) it.substring(7).toLongOrNull() else null
        } ?: return null
        return (end - nowSeconds).coerceAtLeast(0L)
    }

    fun isValidMediaOrigin(url: String): Boolean {
        if (!url.startsWith("https://")) return false
        val rest = url.substring(8)
        val sep = rest.indexOf("/videoplayback?")
        if (sep <= 0) return false
        val host = rest.substring(0, sep)
        return host.endsWith(".googlevideo.com") &&
            !host.startsWith('.') &&
            !host.contains("..") &&
            host.all { it.isLetterOrDigit() || it == '.' || it == '-' }
    }

    fun allowedAudio(
        f: JSONObject,
        nowSeconds: Long = System.currentTimeMillis() / 1000L
    ): Boolean {
        val mime = f.optString("mimeType")
        val url = f.optString("url")
        val kind = mime.substringBefore(';')
        val supported = (kind == "audio/webm" && mime.contains("opus")) ||
            (kind == "audio/mp4" && (!mime.contains("codecs=") || mime.contains("mp4a")))
        val size = number(f, "contentLength") ?: 0L
        return supported &&
            !isProtected(f, false) &&
            !f.optString("audioQuality").contains("PREMIUM") &&
            isValidMediaOrigin(url) &&
            (expirySeconds(url, nowSeconds) ?: 300L) >= 15L &&
            bitrate(f) <= 4_000_000L &&
            size in 1L..MAX_SIZE_BYTES
    }

    fun rankAudioFormats(
        formats: List<JSONObject>,
        want: StreamWant,
        nowSeconds: Long = System.currentTimeMillis() / 1000L
    ): List<Long> {
        val candidates = formats.take(256).filter { allowedAudio(it, nowSeconds) }
        val sorted = candidates.sortedBy { f ->
            val rate = bitrate(f)
            val itag = number(f, "itag") ?: 0L
            when (want) {
                StreamWant.ECONOMY -> rate
                StreamWant.HIGH -> -rate
                StreamWant.AAC -> if (itag == 140L) 0L else 1L
                StreamWant.PLAY -> when (itag) {
                    251L -> -3L
                    140L -> -2L
                    139L -> -1L
                    else -> kotlin.math.abs(rate - 128_000L)
                }
            }
        }
        return sorted.mapNotNull { number(it, "itag") }
            .filter { want != StreamWant.AAC || it == 140L || it == 139L }
    }

    fun isOriginalXtags(xtags: String): Boolean {
        if (xtags.isEmpty()) return false
        val decoded = runCatching {
            Base64.getUrlDecoder().decode(xtags.trimEnd('='))
        }.getOrNull() ?: return false
        if (decoded.size < originalAcontBytes.size) return false
        for (i in 0..(decoded.size - originalAcontBytes.size)) {
            var match = true
            for (j in originalAcontBytes.indices) {
                if (decoded[i + j] != originalAcontBytes[j]) { match = false; break }
            }
            if (match) return true
        }
        return false
    }

    fun selectAudioFormatByItag(formats: List<JSONObject>, itag: Long): JSONObject? {
        val same = formats.filter { number(it, "itag") == itag }
        return same.firstOrNull { isOriginalXtags(it.optString("xtags")) }
            ?: same.firstOrNull { it.optJSONObject("audioTrack")?.optBoolean("audioIsDefault") == true }
            ?: same.firstOrNull()
    }

    // Mirrors backend/src/webmusic.rs pick_format().
    fun selectWebAudioFormat(formats: List<JSONObject>, want: StreamWant): JSONObject? {
        val itags = when (want) {
            StreamWant.AAC -> listOf(141L, 140L, 139L)
            StreamWant.ECONOMY -> listOf(139L, 140L, 251L)
            StreamWant.PLAY, StreamWant.HIGH -> listOf(774L, 141L, 251L, 140L, 139L)
        }
        return itags.firstNotNullOfOrNull { itag ->
            val f = selectAudioFormatByItag(formats, itag) ?: return@firstNotNullOfOrNull null
            if (f.optString("audioQuality").contains("PREMIUM") && itag != 774L && itag != 141L) {
                return@firstNotNullOfOrNull null
            }
            if (isProtected(f, allowCipher = true)) return@firstNotNullOfOrNull null
            if (!f.has("url") && !f.has("signatureCipher")) return@firstNotNullOfOrNull null
            f
        }
    }

    // Returns dB gain to apply (negated relative to YouTube's -14 LUFS loudnessDb, clamped -24..12).
    fun loudnessGainDb(resp: JSONObject, format: JSONObject?): Float {
        val loudness = if (format != null && format.has("loudnessDb") && !format.isNull("loudnessDb")) {
            format.optDouble("loudnessDb", Double.NaN).toFloat()
        } else {
            val a = resp.optJSONObject("playerConfig")?.optJSONObject("audioConfig")
            val track = when {
                a == null -> Double.NaN
                a.has("trackAbsoluteLoudnessLkfs") -> a.optDouble("trackAbsoluteLoudnessLkfs", Double.NaN)
                else -> a.optDouble("perceptualLoudnessDb", Double.NaN)
            }
            if (track.isNaN()) Float.NaN
            else (track - (a?.optDouble("loudnessTargetLkfs", -14.0) ?: -14.0)).toFloat()
        }
        return if (loudness.isFinite()) (-loudness).coerceIn(-24f, 12f) else 0f
    }

    // Mirrors backend/src/stream.rs second_host().
    fun secondHost(url: String): String? {
        val sep = url.indexOf("://")
        if (sep < 0) return null
        val rest = url.substring(sep + 3)
        val hostEnd = rest.indexOfFirst { it == '/' || it == ':' || it == '?' }.takeIf { it >= 0 } ?: rest.length
        val host = rest.substring(0, hostEnd)
        if (!host.endsWith(".googlevideo.com")) return null
        fun param(name: String): String? {
            val qIdx = url.indexOf('?')
            val path = if (qIdx >= 0) url.substring(0, qIdx) else url
            val query = if (qIdx >= 0) url.substring(qIdx + 1) else ""
            query.split('&').firstNotNullOfOrNull { p ->
                if (p.startsWith("$name=")) p.substring(name.length + 1) else null
            }?.let { return it }
            val parts = path.split('/')
            val idx = parts.indexOf(name)
            return if (idx >= 0 && idx + 1 < parts.size) parts[idx + 1] else null
        }
        val mn = param("mn")?.replace("%2C", ",")?.replace("%2c", ",") ?: return null
        val cluster = mn.split(',').getOrNull(1) ?: return null
        val server = param("fvip") ?: return null
        if (!cluster.startsWith("sn-") ||
            !cluster.all { it.isLetterOrDigit() || it == '-' } ||
            server.isEmpty() || !server.all { it.isDigit() }
        ) return null
        val next = "rr$server---$cluster.googlevideo.com"
        if (next == host) return null
        return url.replaceFirst("//$host", "//$next")
    }

    // Mirrors backend/src/innertube.rs hls_audio_playlist().
    fun parseHlsAudioPlaylist(master: String, group: String = "234", trackId: String? = null): String? {
        val groupTag = "GROUP-ID=\"$group\""
        val renditions = master.lineSequence().filter { l ->
            l.startsWith("#EXT-X-MEDIA:") &&
                l.contains("TYPE=AUDIO") &&
                l.contains(groupTag) &&
                l.contains("URI=\"")
        }.toList()
        if (renditions.isEmpty()) return null
        val chosen = trackId?.let { t ->
            val wanted = "YT-EXT-AUDIO-CONTENT-ID=\"$t\""
            renditions.firstOrNull { it.contains(wanted) }
        } ?: renditions.first()
        val uriIdx = chosen.indexOf("URI=\"")
        if (uriIdx < 0) return null
        val start = uriIdx + 5
        val end = chosen.indexOf('"', start)
        if (end <= start) return null
        val uri = chosen.substring(start, end)
        return uri.takeIf { it.startsWith("https://") }
    }
}
