package dev.yada.music

import org.json.JSONObject
import java.io.IOException
import java.net.URLDecoder
import java.net.URLEncoder
import java.util.concurrent.ConcurrentHashMap

// Native Android replacement for backend/src/innertube.rs, webmusic.rs stream
// resolution, and src/innertube/stream_resolver.cpp.
internal enum class YtResolveMode(val label: String) {
    AUTO("Tự động"),
    FORCE_WEBMUSIC("WEB_REMIX + JS"),
    PREFER_HLS("VISIONOS HLS"),
    FORCE_IOS_PRODUCER("IOS_PRODUCER")
}

internal data class YtStreamLease(
    val videoId: String,
    val url: String,
    val userAgent: String,
    val source: String,
    val mimeType: String,
    val itag: Long,
    val contentLength: Long,
    val durationMs: Long,
    val bitrate: Long,
    val gainDb: Float,
    val expiresAtMs: Long,
    val isHls: Boolean = false
)

internal class YtRefusedException(
    val status: String,
    val reason: String
) : IOException("$status: $reason") {
    val needsAccount get() = status == "LOGIN_REQUIRED" || status == "AGE_CHECK_REQUIRED"
}

private data class YtPlayerClient(
    val name: String,
    val id: String,
    val version: String,
    val ua: String,
    val model: String,
    val os: String,
    val osVersion: String
)

internal class YtStreamResolver(
    private val session: YtSessionManager,
    private val solver: YtJsSolver,
    private val stats: YtStats
) {
    private val leases = ConcurrentHashMap<String, Pair<Long, YtStreamLease>>()
    private val refusedProgressive = ConcurrentHashMap.newKeySet<String>()
    private val videoIdPattern = Regex("[A-Za-z0-9_-]{11}")

    fun clearCache() {
        leases.clear()
        refusedProgressive.clear()
    }

    fun markRefused(videoId: String) {
        refusedProgressive.add(videoId)
        session.setPreferHls(true)
        leases.remove(videoId)
    }

    suspend fun resolve(
        videoId: String,
        want: StreamWant = StreamWant.PLAY,
        mode: YtResolveMode = YtResolveMode.AUTO,
        forceRefresh: Boolean = false
    ): YtStreamLease {
        if (!videoIdPattern.matches(videoId)) {
            throw IOException("Mã bài hát không hợp lệ: $videoId")
        }
        val epoch = session.epoch()
        if (!forceRefresh && mode == YtResolveMode.AUTO) {
            leases[videoId]?.let { (cachedEpoch, lease) ->
                if (cachedEpoch == epoch && lease.expiresAtMs > System.currentTimeMillis() + 10_000L) {
                    return lease
                }
            }
        }
        runCatching { session.clientVersion() }
        val account = session.activeAccount()
        val visitor = account?.visitorData?.ifEmpty { session.visitorId() } ?: session.visitorId()
        val preferHls = mode == YtResolveMode.PREFER_HLS ||
            (mode == YtResolveMode.AUTO && (session.preferHls() || refusedProgressive.contains(videoId)))

        val lease = when (mode) {
            YtResolveMode.FORCE_IOS_PRODUCER -> resolveIosProducer(videoId, visitor)
            YtResolveMode.FORCE_WEBMUSIC -> {
                val acc = account ?: throw IOException("Hãy đăng nhập YouTube Music để dùng WEB_REMIX + JS.")
                resolveWebMusic(acc, visitor, videoId, want)
            }
            YtResolveMode.PREFER_HLS -> resolveHlsWithFallback(account, visitor, videoId, want)
            YtResolveMode.AUTO -> resolveAuto(account, visitor, videoId, want, preferHls)
        }
        if (epoch != session.epoch()) {
            throw IOException("Tài khoản đã thay đổi khi đang lấy luồng phát.")
        }
        leases[videoId] = epoch to lease
        return lease
    }

    private suspend fun resolveAuto(
        account: YtAccount?,
        visitor: String,
        videoId: String,
        want: StreamWant,
        preferHls: Boolean
    ): YtStreamLease {
        if (account != null && account.premium && !preferHls) {
            runCatching { return resolveWebMusic(account, visitor, videoId, want) }
        }
        if (preferHls) {
            return resolveHlsWithFallback(account, visitor, videoId, want)
        }
        var firstError: Exception? = null
        try {
            return resolveVisionOs(videoId, visitor, want)
        } catch (e: Exception) {
            firstError = e
            if (e is YtRefusedException && e.needsAccount && account != null) {
                runCatching { return resolveWebMusic(account, visitor, videoId, want) }
            }
        }
        runCatching { return resolveVisionOsHls(videoId, visitor) }
        runCatching { return resolveIosProducer(videoId, visitor) }
        throw firstError ?: IOException("Không tìm thấy luồng âm thanh phù hợp.")
    }

    private suspend fun resolveHlsWithFallback(
        account: YtAccount?,
        visitor: String,
        videoId: String,
        want: StreamWant
    ): YtStreamLease {
        var hlsErr: Exception? = null
        try {
            return resolveVisionOsHls(videoId, visitor)
        } catch (e: Exception) {
            hlsErr = e
        }
        runCatching { return resolveIosProducer(videoId, visitor) }
        if (account != null && account.premium) {
            runCatching { return resolveWebMusic(account, visitor, videoId, want) }
        }
        throw hlsErr ?: IOException("Không tìm thấy luồng HLS.")
    }

    private suspend fun resolveVisionOs(videoId: String, visitor: String, want: StreamWant): YtStreamLease {
        val resp = fetchPlayer(videoId, visitor, VISIONOS)
        return pickProgressiveAudio(resp, videoId, want, "VISIONOS", VISIONOS.ua)
    }

    private suspend fun resolveIosProducer(videoId: String, visitor: String): YtStreamLease {
        val resp = fetchPlayer(videoId, visitor, IOS_PRODUCER)
        return pickProgressiveAudio(resp, videoId, StreamWant.AAC, "IOS_PRODUCER", IOS_PRODUCER.ua)
    }

    private suspend fun resolveVisionOsHls(videoId: String, visitor: String): YtStreamLease {
        val resp = fetchPlayer(videoId, visitor, VISIONOS)
        val ttl = YtPolicy.authorize(resp, videoId)
        val masterUrl = resp.optJSONObject("streamingData")?.optString("hlsManifestUrl").orEmpty()
        if (!masterUrl.startsWith("https://")) {
            throw IOException("Phản hồi VISIONOS không có hlsManifestUrl.")
        }
        val formats = formatsOf(resp)
        val aac = YtPolicy.selectAudioFormatByItag(formats, 140L)
        val trackId = aac?.optJSONObject("audioTrack")?.optString("id")?.takeIf { it.isNotEmpty() }
        val master = YtHttp.get(
            masterUrl,
            headers = mapOf("User-Agent" to VISIONOS.ua),
            limit = 1024 * 1024,
            stats = stats
        )
        if (master.status != 200) throw IOException("Không tải được HLS manifest (HTTP ${master.status}).")
        val mediaPlaylistUrl = YtPolicy.parseHlsAudioPlaylist(master.text(), "234", trackId)
            ?: throw IOException("Không tìm thấy luồng âm thanh AAC (234) trong HLS manifest.")
        val durationMs = YtPolicy.number(aac, "approxDurationMs") ?: 0L
        return YtStreamLease(
            videoId = videoId,
            url = mediaPlaylistUrl,
            userAgent = VISIONOS.ua,
            source = "VISIONOS_HLS",
            mimeType = "application/x-mpegURL",
            itag = 234L,
            contentLength = 0L,
            durationMs = durationMs,
            bitrate = 128_000L,
            gainDb = YtPolicy.loudnessGainDb(resp, aac),
            expiresAtMs = System.currentTimeMillis() + ttl * 1000L,
            isHls = true
        )
    }

    private suspend fun resolveWebMusic(
        account: YtAccount,
        visitor: String,
        videoId: String,
        want: StreamWant
    ): YtStreamLease {
        val player = solver.prepare()
        val version = session.currentVersion()
        val client = JSONObject()
            .put("clientName", "WEB_REMIX")
            .put("clientVersion", version)
            .put("hl", "en")
            .put("gl", "US")
        if (visitor.isNotEmpty()) client.put("visitorData", visitor)
        val body = JSONObject()
            .put("context", JSONObject().put("client", client))
            .put("videoId", videoId)
            .put("playbackContext", JSONObject().put("contentPlaybackContext", JSONObject()
                .put("html5Preference", "HTML5_PREF_WANTS")
                .put("signatureTimestamp", player.sts)))
            .put("contentCheckOk", true)
            .put("racyCheckOk", true)
        val origin = "https://music.youtube.com"
        val headers = session.signHeaders(origin, account) + buildMap {
            put("Content-Type", "application/json; charset=UTF-8")
            put("Accept", "application/json")
            put("X-YouTube-Client-Name", "67")
            put("X-YouTube-Client-Version", version)
            put("Origin", origin)
            put("X-Origin", origin)
            put("Referer", origin)
            if (visitor.isNotEmpty()) put("X-Goog-Visitor-Id", visitor)
        }
        val reply = YtHttp.post(
            "$origin/youtubei/v1/player?prettyPrint=false",
            headers = headers,
            body = body.toString().toByteArray(Charsets.UTF_8),
            stats = stats
        )
        if (reply.setCookies.isNotEmpty()) session.updateCookies(reply.setCookies, session.epoch())
        if (reply.status != 200) throw YtHttpException(reply.status, reply.retryAfterSeconds)
        val resp = JSONObject(reply.text())
        stats.measurePlayer(resp)
        checkPlayability(resp)
        val ttl = YtPolicy.authorize(resp, videoId, allowCipher = true)
        val f = YtPolicy.selectWebAudioFormat(formatsOf(resp), want)
            ?: throw IOException("Không có luồng âm thanh trong phản hồi WEB_REMIX.")
        val finalUrl = solveFormatUrl(player, f)
        val effectiveTtl = minOf(ttl, YtPolicy.expirySeconds(finalUrl) ?: ttl)
        val mime = f.optString("mimeType")
        val opus = mime.startsWith("audio/webm") && mime.contains("opus")
        return YtStreamLease(
            videoId = videoId,
            url = finalUrl,
            userAgent = YtHttp.DESKTOP_UA,
            source = if (opus) "WEBMUSIC_OPUS" else "WEBMUSIC_AAC",
            mimeType = mime.substringBefore(';'),
            itag = YtPolicy.number(f, "itag") ?: 0L,
            contentLength = YtPolicy.number(f, "contentLength") ?: 0L,
            durationMs = YtPolicy.number(f, "approxDurationMs") ?: 0L,
            bitrate = YtPolicy.bitrate(f),
            gainDb = YtPolicy.loudnessGainDb(resp, f),
            expiresAtMs = System.currentTimeMillis() + effectiveTtl * 1000L
        )
    }

    private suspend fun solveFormatUrl(player: YtPlayerScript, format: JSONObject): String {
        val direct = format.optString("url")
        val rawUrl: String
        val sigPair: Pair<String, String>?
        if (direct.isNotEmpty()) {
            rawUrl = direct
            sigPair = null
        } else {
            val cipher = format.optString("signatureCipher").ifEmpty { format.optString("cipher") }
            if (cipher.isEmpty()) throw IOException("Định dạng âm thanh không có URL hoặc cipher.")
            val map = parseQuery(cipher)
            rawUrl = map.firstOrNull { it.first == "url" }?.second
                ?: throw IOException("signatureCipher thiếu url.")
            val s = map.firstOrNull { it.first == "s" }?.second
                ?: throw IOException("signatureCipher thiếu s.")
            val sp = map.firstOrNull { it.first == "sp" }?.second ?: "signature"
            sigPair = s to sp
        }
        val qIdx = rawUrl.indexOf('?')
        if (qIdx < 0) throw IOException("URL luồng phát thiếu query string.")
        val base = rawUrl.substring(0, qIdx)
        val pairs = parseQuery(rawUrl.substring(qIdx + 1)).toMutableList()
        val nVal = pairs.firstOrNull { it.first == "n" }?.second
        val (nOut, sigOut) = solver.solve(player, nVal, sigPair?.first)
        if (nOut != null) {
            for (i in pairs.indices) {
                if (pairs[i].first == "n") pairs[i] = "n" to nOut
            }
        }
        if (sigOut != null && sigPair != null) {
            pairs.add(sigPair.second to sigOut)
        }
        val finalUrl = base + "?" + pairs.joinToString("&") { (k, v) ->
            "${URLEncoder.encode(k, "UTF-8")}=${URLEncoder.encode(v, "UTF-8")}"
        }
        if (!YtPolicy.isValidMediaOrigin(finalUrl)) {
            throw IOException("Nguồn phát không hợp lệ sau khi giải mã.")
        }
        return finalUrl
    }

    private suspend fun fetchPlayer(
        videoId: String,
        visitor: String,
        client: YtPlayerClient
    ): JSONObject {
        val body = JSONObject()
            .put("context", JSONObject().put("client", JSONObject()
                .put("clientName", client.name)
                .put("clientVersion", client.version)
                .put("deviceMake", "Apple")
                .put("deviceModel", client.model)
                .put("userAgent", client.ua)
                .put("osName", client.os)
                .put("osVersion", client.osVersion)
                .put("hl", "en")
                .put("gl", "US")
                .apply { if (visitor.isNotEmpty()) put("visitorData", visitor) }))
            .put("videoId", videoId)
            .put("contentCheckOk", true)
            .put("racyCheckOk", true)
        val headers = buildMap {
            put("Content-Type", "application/json; charset=UTF-8")
            put("Accept", "application/json")
            put("User-Agent", client.ua)
            put("X-YouTube-Client-Name", client.id)
            put("X-YouTube-Client-Version", client.version)
            put("Origin", "https://www.youtube.com")
            if (visitor.isNotEmpty()) put("X-Goog-Visitor-Id", visitor)
        }
        val reply = YtHttp.post(
            "https://www.youtube.com/youtubei/v1/player?prettyPrint=false",
            headers = headers,
            body = body.toString().toByteArray(Charsets.UTF_8),
            stats = stats
        )
        if (reply.status != 200) throw YtHttpException(reply.status, reply.retryAfterSeconds)
        val resp = JSONObject(reply.text())
        stats.measurePlayer(resp)
        checkPlayability(resp)
        return resp
    }

    private fun checkPlayability(resp: JSONObject) {
        val status = resp.optJSONObject("playabilityStatus") ?: return
        val code = status.optString("status")
        if (code != "OK") {
            throw YtRefusedException(
                code.ifEmpty { "UNPLAYABLE" },
                status.optString("reason", "Không rõ lý do")
            )
        }
    }

    private fun pickProgressiveAudio(
        resp: JSONObject,
        videoId: String,
        want: StreamWant,
        label: String,
        userAgent: String
    ): YtStreamLease {
        val ttl = YtPolicy.authorize(resp, videoId)
        val formats = formatsOf(resp)
        val itags = YtPolicy.rankAudioFormats(formats, want)
        val chosen = itags.firstNotNullOfOrNull { itag ->
            val f = YtPolicy.selectAudioFormatByItag(formats, itag) ?: return@firstNotNullOfOrNull null
            if (!YtPolicy.allowedAudio(f)) return@firstNotNullOfOrNull null
            itag to f
        } ?: throw IOException("Không có luồng âm thanh trong phản hồi $label.")
        val (itag, f) = chosen
        val url = f.optString("url")
        val mime = f.optString("mimeType")
        val opus = mime.startsWith("audio/webm")
        val effectiveTtl = minOf(ttl, YtPolicy.expirySeconds(url) ?: ttl)
        return YtStreamLease(
            videoId = videoId,
            url = url,
            userAgent = userAgent,
            source = "${label}_${if (opus) "OPUS" else "AAC"}",
            mimeType = mime.substringBefore(';'),
            itag = itag,
            contentLength = YtPolicy.number(f, "contentLength") ?: 0L,
            durationMs = YtPolicy.number(f, "approxDurationMs") ?: 0L,
            bitrate = YtPolicy.bitrate(f),
            gainDb = YtPolicy.loudnessGainDb(resp, f),
            expiresAtMs = System.currentTimeMillis() + effectiveTtl * 1000L
        )
    }

    private fun formatsOf(resp: JSONObject): List<JSONObject> {
        val arr = resp.optJSONObject("streamingData")?.optJSONArray("adaptiveFormats") ?: return emptyList()
        return (0 until arr.length()).mapNotNull { arr.optJSONObject(it) }
    }

    private fun parseQuery(query: String): List<Pair<String, String>> =
        query.split('&').mapNotNull { part ->
            if (part.isEmpty()) return@mapNotNull null
            val idx = part.indexOf('=')
            if (idx < 0) URLDecoder.decode(part, "UTF-8") to ""
            else URLDecoder.decode(part.substring(0, idx), "UTF-8") to
                URLDecoder.decode(part.substring(idx + 1), "UTF-8")
        }

    companion object {
        private val VISIONOS = YtPlayerClient(
            name = "VISIONOS",
            id = "101",
            version = "1.02",
            ua = "Mozilla/5.0 (Macintosh; Intel Mac OS X 15_7_3) AppleWebKit/605.1.15 (KHTML, like Gecko) Version/26.0 Safari/605.1.15",
            model = "RealityDevice17,1",
            os = "visionOS",
            osVersion = "26.5.23O471"
        )
        private val IOS_PRODUCER = YtPlayerClient(
            name = "IOS_PRODUCER",
            id = "92",
            version = "0.147.945",
            ua = "com.google.ios.youtubeproducer/0.147.945 (iPhone16,2; U; CPU iOS 18_3_2 like Mac OS X;)",
            model = "iPhone16,2",
            os = "iPhone",
            osVersion = "18.3.2.22D82"
        )
    }
}
