package dev.yada.music

import android.annotation.SuppressLint
import android.content.Context
import android.webkit.WebResourceRequest
import android.webkit.WebResourceResponse
import android.webkit.WebSettings
import android.webkit.WebView
import android.webkit.WebViewClient
import kotlinx.coroutines.CancellationException
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.suspendCancellableCoroutine
import kotlinx.coroutines.sync.Mutex
import kotlinx.coroutines.sync.withLock
import kotlinx.coroutines.withContext
import kotlinx.coroutines.withTimeout
import org.json.JSONObject
import org.json.JSONTokener
import java.io.ByteArrayInputStream
import java.io.File
import java.io.IOException
import kotlin.coroutines.resume
import kotlin.coroutines.resumeWithException

// Native Android replacement for backend/src/jsc.rs + QuickJS.
// Runs the exact same yt.solver.lib.min.js + yt.solver.core.min.js inside a
// strictly offline, ephemeral Android WebView sandbox (only solver.local served).
internal data class YtPlayerScript(val id: String, val sts: Int)

internal data class YtSolverStatus(
    val playerId: String = "",
    val sts: Int = 0,
    val cached: Boolean = false,
    val lastSolveMs: Long = 0,
    val lastError: String = ""
)

internal class YtJsSolver(private val context: Context, private val stats: YtStats) {
    private val ejsDir = File(context.cacheDir, "ejs")
    private val prepareMutex = Mutex()
    private val solveMutex = Mutex()

    private val solverLib by lazy {
        context.assets.open("ejs/yt.solver.lib.min.js").bufferedReader(Charsets.UTF_8).use { it.readText() }
    }
    private val solverCore by lazy {
        context.assets.open("ejs/yt.solver.core.min.js").bufferedReader(Charsets.UTF_8).use { it.readText() }
    }

    @Volatile private var cachedPlayer: Pair<YtPlayerScript, Long>? = null
    @Volatile private var failedAtMs = 0L
    @Volatile private var lastPreprocessed: Pair<String, String>? = null
    @Volatile var status = YtSolverStatus()
        private set

    fun clearCache() {
        cachedPlayer = null
        failedAtMs = 0L
        lastPreprocessed = null
        ejsDir.listFiles()?.forEach { it.delete() }
        status = YtSolverStatus()
    }

    suspend fun prepare(force: Boolean = false): YtPlayerScript = prepareMutex.withLock {
        val now = System.currentTimeMillis()
        if (!force) {
            cachedPlayer?.let { (p, at) ->
                if (now - at < PLAYER_TTL_MS) {
                    status = status.copy(playerId = p.id, sts = p.sts, cached = true, lastError = "")
                    return p
                }
            }
            if (failedAtMs > 0L && now - failedAtMs < FAIL_COOLDOWN_MS) {
                throw IOException("Bộ giải mã player vừa lỗi, thử lại sau.")
            }
        }
        return try {
            val player = prepareUncached()
            cachedPlayer = player to System.currentTimeMillis()
            failedAtMs = 0L
            player
        } catch (e: CancellationException) {
            throw e
        } catch (e: Exception) {
            failedAtMs = System.currentTimeMillis()
            status = status.copy(lastError = e.message.orEmpty())
            throw e
        }
    }

    private suspend fun prepareUncached(): YtPlayerScript {
        val started = System.currentTimeMillis()
        val iframeReply = YtHttp.get(
            "https://www.youtube.com/iframe_api",
            headers = mapOf("User-Agent" to YtHttp.DESKTOP_UA),
            limit = 512 * 1024,
            stats = stats
        )
        if (iframeReply.status != 200) {
            throw IOException("Không tải được iframe_api (HTTP ${iframeReply.status}).")
        }
        val id = parsePlayerId(iframeReply.text())
            ?: throw IOException("Không tìm thấy mã player trong iframe_api.")
        val scriptFile = File(ejsDir, "$id.js")
        val stsFile = File(ejsDir, "$id.sts")
        val cachedSts = stsFile.takeIf { it.exists() }?.readText()?.trim()?.toIntOrNull()
        if (cachedSts != null && scriptFile.exists() && scriptFile.length() > 128L) {
            val p = YtPlayerScript(id, cachedSts)
            status = YtSolverStatus(id, cachedSts, cached = true, lastSolveMs = System.currentTimeMillis() - started)
            return p
        }
        val baseUrl = "https://www.youtube.com/s/player/$id/player_ias.vflset/en_US/base.js"
        val baseReply = YtHttp.get(
            baseUrl,
            headers = mapOf("User-Agent" to YtHttp.DESKTOP_UA),
            limit = 6 * 1024 * 1024,
            stats = stats
        )
        if (baseReply.status != 200) {
            throw IOException("Không tải được player base.js (HTTP ${baseReply.status}).")
        }
        val base = baseReply.text()
        val sts = parseSignatureTimestamp(base)
            ?: throw IOException("Không tìm thấy signatureTimestamp trong player $id.")
        val preprocessed = preprocessInWebView(base)
        ejsDir.mkdirs()
        ejsDir.listFiles()?.forEach { it.delete() }
        scriptFile.writeText(preprocessed, Charsets.UTF_8)
        stsFile.writeText(sts.toString(), Charsets.UTF_8)
        lastPreprocessed = id to preprocessed
        val player = YtPlayerScript(id, sts)
        status = YtSolverStatus(id, sts, cached = false, lastSolveMs = System.currentTimeMillis() - started)
        return player
    }

    suspend fun solve(
        player: YtPlayerScript,
        nParam: String?,
        sigCipher: String?
    ): Pair<String?, String?> = solveMutex.withLock {
        if (nParam == null && sigCipher == null) return null to null
        val started = System.currentTimeMillis()
        val pre = lastPreprocessed?.takeIf { it.first == player.id }?.second
            ?: File(ejsDir, "${player.id}.js").readText(Charsets.UTF_8).also {
                lastPreprocessed = player.id to it
            }
        val wrapped = "var _r = {n: null, sig: null};\n(function(_result){\n$pre\n})(_r);"
        val html = "<!doctype html><html><head><meta charset=\"utf-8\">" +
            "<script src=\"https://solver.local/solver.js\"></script></head><body></body></html>"
        val resources = mapOf(
            "/solve.html" to ("text/html" to html),
            "/solver.js" to ("application/javascript" to wrapped)
        )
        val nJson = if (nParam != null) JSONObject.quote(nParam) else "null"
        val sJson = if (sigCipher != null) JSONObject.quote(sigCipher) else "null"
        val js = "(function(){try{return JSON.stringify({" +
            "n:$nJson!==null?_r.n($nJson):null," +
            "sig:$sJson!==null?_r.sig($sJson):null" +
            "});}catch(e){return JSON.stringify({err:String(e)});}})()"
        val raw = runInSandbox("https://solver.local/solve.html", resources, js, SOLVE_TIMEOUT_MS)
        val out = JSONObject(raw)
        if (out.has("err")) throw IOException("JS solver lỗi: ${out.optString("err")}")
        status = status.copy(lastSolveMs = System.currentTimeMillis() - started, lastError = "")
        val resolvedN = if (nParam != null && !out.isNull("n")) out.optString("n") else null
        val resolvedSig = if (sigCipher != null && !out.isNull("sig")) out.optString("sig") else null
        resolvedN to resolvedSig
    }

    private suspend fun preprocessInWebView(baseJs: String): String {
        val inputJson = JSONObject()
            .put("type", "player")
            .put("player", baseJs)
            .put("output_preprocessed", true)
            .put("requests", org.json.JSONArray())
            .toString()
        val runner = "try{" +
            "Object.assign(globalThis, lib);" +
            "window.__yadaOut = JSON.stringify(jsc($inputJson));" +
            "}catch(e){window.__yadaErr = String(e);}"
        val html = "<!doctype html><html><head><meta charset=\"utf-8\">" +
            "<script src=\"https://solver.local/lib.js\"></script>" +
            "<script src=\"https://solver.local/core.js\"></script>" +
            "<script src=\"https://solver.local/run.js\"></script>" +
            "</head><body></body></html>"
        val resources = mapOf(
            "/preprocess.html" to ("text/html" to html),
            "/lib.js" to ("application/javascript" to solverLib),
            "/core.js" to ("application/javascript" to solverCore),
            "/run.js" to ("application/javascript" to runner)
        )
        val evalJs = "(function(){if(window.__yadaErr)return JSON.stringify({err:window.__yadaErr});" +
            "return window.__yadaOut||'';})()"
        val raw = runInSandbox("https://solver.local/preprocess.html", resources, evalJs, PREPROCESS_TIMEOUT_MS)
        if (raw.isEmpty()) throw IOException("Bộ giải mã JS không trả về kết quả.")
        val doc = JSONObject(raw)
        if (doc.has("err")) throw IOException("JS preprocess lỗi: ${doc.optString("err")}")
        return doc.optString("preprocessed_player").takeIf { it.isNotEmpty() }
            ?: throw IOException("JS solver không trả về preprocessed_player.")
    }

    @SuppressLint("SetJavaScriptEnabled")
    private suspend fun runInSandbox(
        entryUrl: String,
        resources: Map<String, Pair<String, String>>,
        evalJs: String,
        timeoutMs: Long
    ): String = withTimeout(timeoutMs) {
        withContext(Dispatchers.Main.immediate) {
            val webView = WebView(context)
            try {
                suspendCancellableCoroutine { cont ->
                    webView.settings.apply {
                        javaScriptEnabled = true
                        blockNetworkLoads = true
                        allowFileAccess = false
                        allowContentAccess = false
                        cacheMode = WebSettings.LOAD_NO_CACHE
                        domStorageEnabled = false
                    }
                    var completed = false
                    webView.webViewClient = object : WebViewClient() {
                        override fun shouldOverrideUrlLoading(
                            view: WebView?,
                            request: WebResourceRequest?
                        ): Boolean = true

                        override fun shouldInterceptRequest(
                            view: WebView?,
                            request: WebResourceRequest?
                        ): WebResourceResponse {
                            val u = request?.url
                            val match = if (u?.scheme == "https" && u.host == "solver.local") {
                                resources[u.path]
                            } else null
                            return if (match != null) {
                                WebResourceResponse(
                                    match.first,
                                    "UTF-8",
                                    ByteArrayInputStream(match.second.toByteArray(Charsets.UTF_8))
                                )
                            } else {
                                WebResourceResponse(
                                    "text/plain",
                                    "UTF-8",
                                    403,
                                    "Blocked",
                                    emptyMap(),
                                    ByteArrayInputStream(ByteArray(0))
                                )
                            }
                        }

                        override fun onPageFinished(view: WebView?, url: String?) {
                            if (completed || !cont.isActive) return
                            completed = true
                            webView.evaluateJavascript(evalJs) { result ->
                                if (!cont.isActive) return@evaluateJavascript
                                if (result == null || result == "null") {
                                    cont.resumeWithException(IOException("JS evaluateJavascript trả về null."))
                                } else {
                                    val decoded = runCatching {
                                        JSONTokener(result).nextValue()?.toString().orEmpty()
                                    }.getOrDefault(result)
                                    cont.resume(decoded)
                                }
                            }
                        }
                    }
                    cont.invokeOnCancellation {
                        webView.post {
                            webView.stopLoading()
                            webView.destroy()
                        }
                    }
                    webView.loadUrl(entryUrl)
                }
            } finally {
                webView.stopLoading()
                webView.destroy()
            }
        }
    }

    companion object {
        private const val PLAYER_TTL_MS = 3600_000L
        private const val FAIL_COOLDOWN_MS = 600_000L
        private const val PREPROCESS_TIMEOUT_MS = 30_000L
        private const val SOLVE_TIMEOUT_MS = 12_000L

        internal fun parsePlayerId(iframe: String): String? {
            var idx = 0
            while (true) {
                val at = iframe.indexOf("player", idx)
                if (at < 0) return null
                var p = at + 6
                while (p < iframe.length && (iframe[p] == '\\' || iframe[p] == '/')) p++
                if (p + 9 <= iframe.length) {
                    val id = iframe.substring(p, p + 8)
                    val next = iframe[p + 8]
                    if (id.all { it in '0'..'9' || it in 'a'..'f' || it in 'A'..'F' } &&
                        (next == '\\' || next == '/')
                    ) return id
                }
                idx = at + 6
            }
        }

        internal fun parseSignatureTimestamp(base: String): Int? {
            for (key in listOf("signatureTimestamp", "sts")) {
                var idx = 0
                while (true) {
                    val at = base.indexOf(key, idx)
                    if (at < 0) break
                    var p = at + key.length
                    if (p < base.length && base[p] == '"') p++
                    while (p < base.length && base[p].isWhitespace()) p++
                    if (p < base.length && base[p] == ':') {
                        p++
                        while (p < base.length && base[p].isWhitespace()) p++
                        val start = p
                        while (p < base.length && base[p].isDigit()) p++
                        if (p - start == 5) {
                            return base.substring(start, p).toIntOrNull()
                        }
                    }
                    idx = at + key.length
                }
            }
            return null
        }
    }
}
