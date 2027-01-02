package dev.yada.music

import android.content.Context
import kotlinx.coroutines.flow.MutableStateFlow
import kotlinx.coroutines.flow.StateFlow
import kotlinx.coroutines.flow.asStateFlow
import kotlinx.coroutines.sync.Mutex
import kotlinx.coroutines.sync.withLock
import org.json.JSONArray
import org.json.JSONObject
import java.io.IOException
import java.net.URL
import java.util.UUID
import java.util.concurrent.atomic.AtomicBoolean
import java.util.concurrent.atomic.AtomicLong

// Native Android replacement for google.cpp, webmusic.rs session handling,
// and music_site.cpp URL allowlist.
internal data class YtAccount(
    val profile: String,
    val accountId: String,
    val cookie: String,
    val pageId: String = "",
    val name: String = "",
    val picture: String = "",
    val visitorData: String = "",
    val language: String = "",
    val region: String = "",
    val sessionIndex: Int = 0,
    val premium: Boolean = false
) {
    val active get() = cookie.isNotEmpty()
    val displayName get() = name.ifBlank { "YouTube Music" }

    fun toJson(): JSONObject = JSONObject()
        .put("profile", profile)
        .put("accountId", accountId)
        .put("cookie", cookie)
        .put("pageId", pageId)
        .put("name", name)
        .put("picture", picture)
        .put("visitorData", visitorData)
        .put("language", language)
        .put("region", region)
        .put("sessionIndex", sessionIndex)
        .put("premium", premium)

    companion object {
        fun fromJson(o: JSONObject): YtAccount? {
            val profile = o.optString("profile")
            val cookie = o.optString("cookie")
            if (profile.isBlank() || cookie.isBlank()) return null
            return YtAccount(
                profile = profile,
                accountId = o.optString("accountId"),
                cookie = cookie,
                pageId = o.optString("pageId"),
                name = o.optString("name").take(160),
                picture = o.optString("picture"),
                visitorData = o.optString("visitorData"),
                language = o.optString("language"),
                region = o.optString("region"),
                sessionIndex = o.optInt("sessionIndex", 0),
                premium = o.optBoolean("premium", false)
            )
        }
    }
}

// Public UI snapshot — never exposes cookies or page tokens.
internal data class YtAccountPublic(
    val profile: String,
    val name: String,
    val picture: String,
    val region: String,
    val language: String,
    val sessionIndex: Int,
    val premium: Boolean
)

internal data class YtSessionSnapshot(
    val accounts: List<YtAccountPublic> = emptyList(),
    val activeIndex: Int = -1,
    val clientVersion: String = YtSessionManager.FALLBACK_VERSION,
    val hasVisitorData: Boolean = false,
    val region: String = "",
    val preferHls: Boolean = false
) {
    val active: YtAccountPublic? get() = accounts.getOrNull(activeIndex)
    val signedIn: Boolean get() = active != null
}

internal object CookieJar {
    fun parse(cookie: String): LinkedHashMap<String, String> {
        val jar = linkedMapOf<String, String>()
        cookie.split(';').forEach { part ->
            val idx = part.indexOf('=')
            if (idx > 0) {
                val k = part.substring(0, idx).trim()
                val v = part.substring(idx + 1).trim()
                if (k.isNotEmpty()) jar[k] = v
            }
        }
        return jar
    }

    fun get(cookie: String, name: String): String? {
        for (part in cookie.split(';')) {
            val trimmed = part.trim()
            if (trimmed.startsWith("$name=")) {
                return trimmed.substring(name.length + 1)
            }
        }
        return null
    }

    fun hasAuthCookie(cookie: String): Boolean {
        return !get(cookie, "SAPISID").isNullOrBlank() ||
            !get(cookie, "__Secure-1PAPISID").isNullOrBlank()
    }

    // Mirrors backend/src/webmusic.rs updated_cookies().
    fun mergeSetCookies(
        existing: String,
        setCookies: List<String>,
        nowSeconds: Long = System.currentTimeMillis() / 1000L
    ): String? {
        if (setCookies.isEmpty()) return null
        val currentYear = 1970L + nowSeconds / 31_556_952L
        val jar = parse(existing)
        var changed = false
        for (line in setCookies) {
            val parts = line.split(';')
            val pair = parts.firstOrNull()?.trim() ?: continue
            val eq = pair.indexOf('=')
            if (eq <= 0) continue
            val name = pair.substring(0, eq).trim()
            val value = pair.substring(eq + 1)
            fun attr(key: String): String? = parts.drop(1).firstNotNullOfOrNull { a ->
                val idx = a.indexOf('=')
                if (idx > 0 && a.substring(0, idx).trim().equals(key, true))
                    a.substring(idx + 1).trim()
                else null
            }
            val domain = attr("domain")?.trimStart('.')?.lowercase().orEmpty()
            val wide = domain == "youtube.com" || domain == "music.youtube.com"
            if (!wide) continue
            val maxAge = attr("max-age")?.toLongOrNull()
            val expiresYear = attr("expires")?.let { exp ->
                Regex("\\b(\\d{4})\\b").find(exp)?.groupValues?.get(1)?.toLongOrNull()
            }
            val expired = value.isEmpty() ||
                (maxAge != null && maxAge <= 0L) ||
                (expiresYear != null && expiresYear < currentYear)
            if (expired) continue
            if (jar[name] != value) {
                jar[name] = value
                changed = true
            }
        }
        if (!changed) return null
        return jar.entries.joinToString("; ") { "${it.key}=${it.value}" }
    }
}

internal data class ParsedClientConfig(
    val version: String = "",
    val visitorData: String = "",
    val region: String = ""
)

internal object HtmlSessionParser {
    // Reads a single JSON scalar following `"key":` in HTML ytcfg blobs.
    fun configValue(html: String, key: String): String {
        val marker = "\"$key\""
        var start = 0
        while (true) {
            val idx = html.indexOf(marker, start)
            if (idx < 0) return ""
            var p = idx + marker.length
            while (p < html.length && html[p].isWhitespace()) p++
            if (p >= html.length || html[p] != ':') {
                start = idx + marker.length
                continue
            }
            p++
            while (p < html.length && html[p].isWhitespace()) p++
            if (p >= html.length) return ""
            val ch = html[p]
            if (ch == '{' || ch == '[') {
                start = idx + marker.length
                continue
            }
            if (ch == '"') {
                val sb = StringBuilder()
                p++
                var escaped = false
                while (p < html.length) {
                    val c = html[p++]
                    if (escaped) {
                        when (c) {
                            '"', '\\', '/' -> sb.append(c)
                            'b' -> sb.append('\b')
                            'f' -> sb.append('\u000C')
                            'n' -> sb.append('\n')
                            'r' -> sb.append('\r')
                            't' -> sb.append('\t')
                            'u' -> if (p + 4 <= html.length) {
                                val code = html.substring(p, p + 4).toIntOrNull(16)
                                if (code != null) { sb.append(code.toChar()); p += 4 }
                            }
                            else -> sb.append(c)
                        }
                        escaped = false
                    } else if (c == '\\') {
                        escaped = true
                    } else if (c == '"') {
                        return sb.toString()
                    } else {
                        sb.append(c)
                    }
                }
                return ""
            }
            val tokenStart = p
            while (p < html.length && (html[p].isLetterOrDigit() || html[p] in "._-")) p++
            val scalar = html.substring(tokenStart, p)
            if (scalar.isNotEmpty() && scalar != "null") return scalar
            start = p
        }
    }

    fun parseSession(cookie: String, html: String, setCookies: List<String>, profile: String): YtAccount {
        val user = configValue(html, "USER_SESSION_ID")
        val loggedIn = configValue(html, "LOGGED_IN")
        val loggedOut = configValue(html, "loggedOut")
        if (user.isEmpty() || loggedIn == "false" || loggedOut == "true") {
            throw IOException("Hãy đăng nhập YouTube Music rồi thử lại.")
        }
        fun setting(k: String, fallback: String) =
            configValue(html, k).ifEmpty { configValue(html, fallback) }
        val sync = setting("DATASYNC_ID", "datasyncId")
        val pair = sync.split("||", limit = 2)
        val profilePart = pair.getOrElse(0) { "" }
        val ownerPart = pair.getOrElse(1) { "" }
        var pageId = configValue(html, "DELEGATED_SESSION_ID")
        if (pageId.isEmpty() && ownerPart.isNotEmpty()) pageId = profilePart
        val accountId = when {
            pageId.isNotEmpty() -> pageId
            profilePart.isNotEmpty() -> profilePart
            else -> user
        }
        val sessionIndex = configValue(html, "SESSION_INDEX").toIntOrNull() ?: 0
        val merged = CookieJar.mergeSetCookies(cookie, setCookies) ?: cookie
        if (!CookieJar.hasAuthCookie(merged)) {
            throw IOException("Phiên đăng nhập không có cookie SAPISID.")
        }
        return YtAccount(
            profile = profile,
            accountId = accountId,
            cookie = merged,
            pageId = pageId,
            name = configValue(html, "ACCOUNT_NAME").take(160),
            visitorData = configValue(html, "VISITOR_DATA"),
            language = setting("INNERTUBE_CONTEXT_HL", "HL"),
            region = setting("INNERTUBE_CONTEXT_GL", "GL"),
            sessionIndex = sessionIndex
        )
    }

    fun parseClientConfig(html: String): ParsedClientConfig {
        val version = configValue(html, "INNERTUBE_CLIENT_VERSION")
            .ifEmpty { configValue(html, "INNERTUBE_CONTEXT_CLIENT_VERSION") }
        return ParsedClientConfig(
            version = version,
            visitorData = configValue(html, "VISITOR_DATA"),
            region = configValue(html, "INNERTUBE_CONTEXT_GL")
        )
    }

    fun parseSwJsData(raw: String): ParsedClientConfig {
        val text = if (raw.startsWith(")]}'")) raw.substring(4).trimStart() else raw
        val root = runCatching { JSONArray(text) }.getOrNull() ?: return ParsedClientConfig()
        val data = root.optJSONArray(0)?.optJSONArray(2)?.optJSONArray(0)?.optJSONArray(0)
            ?: return ParsedClientConfig()
        return ParsedClientConfig(
            version = data.optString(16),
            visitorData = data.optString(13)
        )
    }

    // Mirrors backend/src/webmusic.rs music_premium_in_menu().
    fun musicPremiumInMenu(menu: JSONObject): Boolean? {
        fun collect(node: Any?, key: String, out: MutableList<Any>) {
            when (node) {
                is JSONObject -> {
                    val keys = node.keys()
                    while (keys.hasNext()) {
                        val k = keys.next()
                        val v = node.opt(k)
                        if (k == key && v != null) out.add(v)
                        collect(v, key, out)
                    }
                }
                is JSONArray -> {
                    for (i in 0 until node.length()) collect(node.opt(i), key, out)
                }
            }
        }
        fun find(key: String): List<Any> = mutableListOf<Any>().also { collect(menu, key, it) }
        if (find("multiPageMenuRenderer").isEmpty()) return null
        if (find("activeAccountHeaderRenderer").isEmpty()) return false
        val links = find("compactLinkRenderer").filterIsInstance<JSONObject>()
        fun hasIcon(name: String) = links.any {
            it.optJSONObject("icon")?.optString("iconType") == name
        }
        val browse = find("browseEndpoint").filterIsInstance<JSONObject>()
        val urls = find("url").filterIsInstance<String>()
        fun hasPage(id: String, path: String) =
            browse.any {
                it.optString("browseId") == id ||
                    it.optString("canonicalBaseUrl").startsWith(path)
            } || urls.any { it.contains(path) }
        val upgrade = hasIcon("UNLIMITED") || hasPage("SPunlimited", "/music_premium")
        val member = hasIcon("MONETIZATION_ON") || hasPage("SPmemberships", "/paid_memberships")
        return !upgrade && member
    }
}

internal object YtLoginPolicy {
    // Mirrors src/ui/music_site.cpp MusicSite::allowed().
    fun isAllowedLoginUrl(rawUrl: String): Boolean {
        if (!rawUrl.startsWith("https://") ||
            rawUrl.any { it == ' ' || it == '\t' || it == '\n' || it == '\r' || it == '\\' || it == '\u0000' }
        ) return false
        val url = runCatching { URL(rawUrl) }.getOrNull() ?: return false
        if (url.protocol != "https" || url.userInfo != null || url.port !in listOf(-1, 443)) return false
        val host = url.host.lowercase()
        if (host.isEmpty() || host.startsWith('.') || host.endsWith('.') || host.contains("..")) return false
        if (host in setOf(
                "music.youtube.com", "www.youtube.com", "youtube.com",
                "accounts.youtube.com", "consent.youtube.com", "families.google.com"
            )
        ) return true
        return isGoogleSignInHost(host)
    }

    private fun isCountryCode(s: String) =
        s.length == 2 && s[0] in 'a'..'z' && s[1] in 'a'..'z'

    private fun isGoogleBase(domain: String): Boolean {
        if (domain == "google.com") return true
        if (!domain.startsWith("google.")) return false
        val rest = domain.substring(7)
        if (isCountryCode(rest)) return true
        if (rest.startsWith("com.") && isCountryCode(rest.substring(4))) return true
        if (rest.startsWith("co.") && isCountryCode(rest.substring(3))) return true
        return false
    }

    private fun isGoogleSignInHost(host: String): Boolean {
        for (prefix in listOf("accounts.", "consent.", "myaccount.", "gds.", "www.")) {
            if (host.startsWith(prefix) && isGoogleBase(host.substring(prefix.length))) return true
        }
        return false
    }
}

internal class YtSessionManager(context: Context, private val stats: YtStats) {
    private val vault = SessionVault(context)
    private val prefs = context.getSharedPreferences("ytm_settings", Context.MODE_PRIVATE)
    private val lock = Any()
    private val versionMutex = Mutex()
    private val rotationMutex = Mutex()

    private val accounts = mutableListOf<YtAccount>()
    private var activeIndex = -1
    private val generation = AtomicLong(1)
    private val preferHlsFlag = AtomicBoolean(prefs.getBoolean("prefer_hls", false))

    @Volatile private var cachedVersion = FALLBACK_VERSION
    @Volatile private var versionCheckAtMs = 0L
    @Volatile private var deniedUntilMs = 0L
    @Volatile private var guestVisitor = ""
    @Volatile private var guestVisitorUntilMs = 0L
    @Volatile private var guestRegion = ""
    @Volatile private var lastRotateMs = 0L

    private val _state = MutableStateFlow(YtSessionSnapshot(preferHls = preferHlsFlag.get()))
    val state: StateFlow<YtSessionSnapshot> = _state.asStateFlow()

    init {
        restore()
    }

    fun epoch(): Long = generation.get()
    fun preferHls(): Boolean = preferHlsFlag.get()

    fun setPreferHls(enabled: Boolean) {
        preferHlsFlag.set(enabled)
        prefs.edit().putBoolean("prefer_hls", enabled).apply()
        publishLocked()
    }

    fun activeAccount(): YtAccount? = synchronized(lock) { accounts.getOrNull(activeIndex) }
    fun isSignedIn(): Boolean = synchronized(lock) { activeIndex in accounts.indices }
    fun visitorId(): String = synchronized(lock) {
        if (System.currentTimeMillis() >= guestVisitorUntilMs) guestVisitor = ""
        activeAccount()?.visitorData?.ifEmpty { guestVisitor } ?: guestVisitor
    }
    fun region(): String = synchronized(lock) {
        activeAccount()?.region?.ifEmpty { guestRegion } ?: guestRegion
    }
    fun currentVersion(): String = cachedVersion

    private fun restore() {
        val raw = vault.load()
        if (raw.isEmpty()) {
            publish()
            return
        }
        runCatching {
            val doc = JSONObject(raw)
            val list = doc.optJSONArray("accounts") ?: JSONArray()
            val activeProfile = doc.optString("active")
            synchronized(lock) {
                accounts.clear()
                for (i in 0 until list.length()) {
                    val item = list.optJSONObject(i) ?: continue
                    val acc = YtAccount.fromJson(item) ?: continue
                    if (accounts.size < 16 && accounts.none { it.profile == acc.profile }) {
                        accounts.add(acc)
                    }
                }
                activeIndex = accounts.indexOfFirst { it.profile == activeProfile }
            }
        }
        publish()
    }

    private fun saveLocked() {
        if (accounts.isEmpty()) {
            vault.clear()
            return
        }
        val doc = JSONObject()
        if (activeIndex in accounts.indices) doc.put("active", accounts[activeIndex].profile)
        doc.put("accounts", JSONArray(accounts.map { it.toJson() }))
        vault.save(doc.toString())
    }

    private fun publish() = synchronized(lock) { publishLocked() }

    private fun publishLocked() {
        _state.value = YtSessionSnapshot(
            accounts = accounts.map {
                YtAccountPublic(
                    profile = it.profile,
                    name = it.displayName,
                    picture = it.picture,
                    region = it.region,
                    language = it.language,
                    sessionIndex = it.sessionIndex,
                    premium = it.premium
                )
            },
            activeIndex = activeIndex,
            clientVersion = cachedVersion,
            hasVisitorData = (activeAccount()?.visitorData?.isNotEmpty() == true) || guestVisitor.isNotEmpty(),
            region = activeAccount()?.region?.ifEmpty { guestRegion } ?: guestRegion,
            preferHls = preferHlsFlag.get()
        )
    }

    private fun bumpEpochAndResetClient() {
        generation.incrementAndGet()
        versionCheckAtMs = 0L
        deniedUntilMs = 0L
        lastRotateMs = 0L
        guestVisitor = ""
        guestVisitorUntilMs = 0L
        guestRegion = ""
    }

    fun rememberVisitor(id: String) {
        if (id.isEmpty() || id.length > 2048 || id.any { it.code !in 33..126 }) return
        synchronized(lock) {
            val now = System.currentTimeMillis()
            if (guestVisitor.isEmpty() || now >= guestVisitorUntilMs) {
                guestVisitor = id
                guestVisitorUntilMs = now + 6 * 3600_000L
                publishLocked()
            }
        }
    }

    fun signHeaders(origin: String, account: YtAccount): Map<String, String> {
        val auth = YtCrypto.sapisidAuthorization(account.cookie, origin)
            ?: throw IOException("Phiên đăng nhập thiếu SAPISID.")
        return buildMap {
            put("User-Agent", YtHttp.DESKTOP_UA)
            put("Cookie", account.cookie)
            put("Authorization", auth)
            put("X-Goog-AuthUser", account.sessionIndex.toString())
            if (account.pageId.isNotEmpty()) put("X-Goog-PageId", account.pageId)
        }
    }

    suspend fun signInFromCookie(rawCookie: String): YtAccount {
        val cleaned = rawCookie.trim()
        if (cleaned.isEmpty() || cleaned.contains('\r') || cleaned.contains('\n')) {
            throw IOException("Cookie đăng nhập không hợp lệ.")
        }
        if (!CookieJar.hasAuthCookie(cleaned)) {
            throw IOException("Chưa thấy cookie SAPISID từ YouTube Music.")
        }
        val profile = "ym_${UUID.randomUUID()}"
        val reply = YtHttp.get(
            "https://music.youtube.com/",
            headers = mapOf("User-Agent" to YtHttp.DESKTOP_UA, "Cookie" to cleaned),
            limit = YtHttp.HTML_LIMIT,
            stats = stats
        )
        if (reply.status != 200) {
            throw YtHttpException(reply.status, reply.retryAfterSeconds,
                "Không xác minh được phiên YouTube Music (HTTP ${reply.status}).")
        }
        val html = reply.text()
        val parsed = HtmlSessionParser.parseSession(cleaned, html, reply.setCookies, profile)
        val cfg = HtmlSessionParser.parseClientConfig(html)
        if (isValidVersion(cfg.version)) {
            cachedVersion = cfg.version
            versionCheckAtMs = System.currentTimeMillis() + 6 * 3600_000L
        }
        val premium = runCatching { checkPremiumFor(parsed) }.getOrDefault(false)
        var saved = parsed.copy(premium = premium)
        // Best-effort profile name & photo from account_menu.
        runCatching {
            val header = fetchAccountHeader(saved)
            if (header.first.isNotEmpty()) {
                saved = saved.copy(name = header.first.take(160), picture = header.second)
            }
        }
        synchronized(lock) {
            val existing = accounts.indexOfFirst { it.accountId == saved.accountId }
            if (existing >= 0) {
                accounts[existing] = saved
                activeIndex = existing
            } else {
                if (accounts.size >= 16) accounts.removeAt(0)
                accounts.add(saved)
                activeIndex = accounts.lastIndex
            }
            bumpEpochAndResetClient()
            saveLocked()
            publishLocked()
        }
        return saved
    }

    fun switchAccount(profile: String) {
        synchronized(lock) {
            val idx = accounts.indexOfFirst { it.profile == profile }
            if (idx < 0) return
            activeIndex = idx
            bumpEpochAndResetClient()
            saveLocked()
            publishLocked()
        }
    }

    fun useGuest() {
        synchronized(lock) {
            activeIndex = -1
            bumpEpochAndResetClient()
            saveLocked()
            publishLocked()
        }
    }

    fun signOutActive() {
        synchronized(lock) {
            if (activeIndex in accounts.indices) {
                accounts.removeAt(activeIndex)
                activeIndex = if (accounts.isEmpty()) -1 else 0
                bumpEpochAndResetClient()
                saveLocked()
                publishLocked()
            }
        }
    }

    fun clearAllAccounts() {
        synchronized(lock) {
            accounts.clear()
            activeIndex = -1
            bumpEpochAndResetClient()
            saveLocked()
            publishLocked()
        }
    }

    fun updateCookies(setCookies: List<String>, expectedEpoch: Long) {
        if (setCookies.isEmpty()) return
        synchronized(lock) {
            if (expectedEpoch != epoch() || activeIndex !in accounts.indices) return
            val current = accounts[activeIndex]
            val merged = CookieJar.mergeSetCookies(current.cookie, setCookies) ?: return
            accounts[activeIndex] = current.copy(cookie = merged)
            saveLocked()
        }
    }

    fun updateIdentity(name: String, picture: String, expectedEpoch: Long) {
        if (name.isBlank()) return
        synchronized(lock) {
            if (expectedEpoch != epoch() || activeIndex !in accounts.indices) return
            val current = accounts[activeIndex]
            val trimmed = name.take(160)
            if (current.name == trimmed && current.picture == picture) return
            accounts[activeIndex] = current.copy(name = trimmed, picture = picture)
            saveLocked()
            publishLocked()
        }
    }

    suspend fun rotateCookies(expectedEpoch: Long): Boolean = rotationMutex.withLock {
        val cookie = synchronized(lock) {
            if (expectedEpoch != epoch() || activeIndex !in accounts.indices) return false
            val now = System.currentTimeMillis()
            if (lastRotateMs > 0L && now - lastRotateMs < 60_000L) return true
            lastRotateMs = now
            accounts[activeIndex].cookie
        }
        val reply = runCatching {
            YtHttp.post(
                "https://accounts.youtube.com/RotateCookies",
                headers = mapOf(
                    "Origin" to "https://accounts.youtube.com",
                    "Content-Type" to "application/json",
                    "Cookie" to cookie
                ),
                body = """[000,"-0000000000000000000"]""".toByteArray(Charsets.UTF_8),
                limit = 256 * 1024,
                stats = stats
            )
        }.getOrNull() ?: return false
        if (reply.status != 200) return false
        updateCookies(reply.setCookies, expectedEpoch)
        return expectedEpoch == epoch()
    }

    suspend fun clientVersion(forceRefresh: Boolean = false): String = versionMutex.withLock {
        val now = System.currentTimeMillis()
        if (now < deniedUntilMs) {
            throw IOException("YouTube Music tạm từ chối phiên này. Hãy thử lại sau.")
        }
        if (!forceRefresh && now < versionCheckAtMs) return cachedVersion
        val prevEpoch = epoch()
        val account = activeAccount()
        val cookieHeader = account?.cookie ?: GUEST_COOKIE
        val reply = runCatching {
            YtHttp.get(
                "https://music.youtube.com/",
                headers = mapOf("Cookie" to cookieHeader, "User-Agent" to YtHttp.DESKTOP_UA),
                limit = YtHttp.HTML_LIMIT,
                stats = stats
            )
        }.getOrNull()
        if (prevEpoch != epoch()) throw IOException("Tài khoản đã thay đổi. Hãy tải lại.")
        if (reply != null) {
            val code = reply.status
            if (account != null && code == 401) {
                throw IOException("Phiên YouTube Music hết hạn. Hãy đăng nhập lại.")
            }
            if (code == 401 || code == 403 || code == 429 ||
                ((code == 503 || code == 408) && reply.retryAfterSeconds > 0)
            ) {
                deniedUntilMs = System.currentTimeMillis() + maxOf(60L, reply.retryAfterSeconds) * 1000L
                throw YtHttpException(code, reply.retryAfterSeconds,
                    "YouTube Music tạm chặn yêu cầu (HTTP $code). Hãy thử lại sau.")
            }
        }
        var cfg = ParsedClientConfig()
        if (reply != null && reply.status == 200) {
            val html = reply.text()
            cfg = HtmlSessionParser.parseClientConfig(html)
            if (account != null) {
                runCatching {
                    val refreshed = HtmlSessionParser.parseSession(
                        account.cookie, html, reply.setCookies, account.profile
                    )
                    synchronized(lock) {
                        if (prevEpoch == epoch() && activeIndex in accounts.indices) {
                            val cur = accounts[activeIndex]
                            if (cur.accountId == refreshed.accountId) {
                                accounts[activeIndex] = cur.copy(
                                    cookie = refreshed.cookie,
                                    pageId = refreshed.pageId,
                                    visitorData = refreshed.visitorData.ifEmpty { cur.visitorData },
                                    language = refreshed.language.ifEmpty { cur.language },
                                    region = refreshed.region.ifEmpty { cur.region },
                                    sessionIndex = refreshed.sessionIndex,
                                    name = refreshed.name.ifEmpty { cur.name }
                                )
                                saveLocked()
                            }
                        }
                    }
                }
            } else if (cfg.version.isEmpty() || cfg.visitorData.isEmpty()) {
                val sw = runCatching {
                    YtHttp.get(
                        "https://music.youtube.com/sw.js_data",
                        headers = mapOf("Cookie" to GUEST_COOKIE, "User-Agent" to YtHttp.DESKTOP_UA),
                        limit = 256 * 1024,
                        stats = stats
                    )
                }.getOrNull()
                if (sw != null && sw.status == 200) {
                    val parsed = HtmlSessionParser.parseSwJsData(sw.text())
                    cfg = ParsedClientConfig(
                        version = cfg.version.ifEmpty { parsed.version },
                        visitorData = cfg.visitorData.ifEmpty { parsed.visitorData },
                        region = cfg.region
                    )
                }
            }
        }
        if (account == null) rememberVisitor(cfg.visitorData)
        synchronized(lock) {
            if (prevEpoch == epoch()) {
                versionCheckAtMs = System.currentTimeMillis() + 60_000L
                if (isValidVersion(cfg.version)) {
                    cachedVersion = cfg.version
                    versionCheckAtMs = System.currentTimeMillis() + 6 * 3600_000L
                }
                if (cfg.region.length == 2 && cfg.region.all { it in 'A'..'Z' }) {
                    guestRegion = cfg.region
                }
                publishLocked()
            }
        }
        return cachedVersion
    }

    suspend fun refreshPremium(): Boolean {
        val prevEpoch = epoch()
        val account = activeAccount() ?: return false
        val premium = checkPremiumFor(account)
        synchronized(lock) {
            if (prevEpoch == epoch() && activeIndex in accounts.indices) {
                accounts[activeIndex] = accounts[activeIndex].copy(premium = premium)
                saveLocked()
                publishLocked()
            }
        }
        return premium
    }

    private suspend fun checkPremiumFor(account: YtAccount): Boolean {
        val yt = runCatching { checkYouTubePremium(account) }.getOrDefault(false)
        if (yt) return true
        return checkMusicPremium(account)
    }

    private suspend fun checkYouTubePremium(account: YtAccount): Boolean {
        val origin = "https://www.youtube.com"
        val body = JSONObject()
            .put("context", JSONObject().put("client", JSONObject()
                .put("clientName", "WEB")
                .put("clientVersion", WEB_VERSION)
                .put("hl", "en")
                .put("gl", "US")))
            .put("browseId", "FEwhat_to_watch")
        val headers = signHeaders(origin, account) + mapOf(
            "Content-Type" to "application/json; charset=UTF-8",
            "Accept" to "application/json",
            "X-YouTube-Client-Name" to "1",
            "X-YouTube-Client-Version" to WEB_VERSION,
            "Origin" to origin,
            "X-Origin" to origin
        )
        val reply = YtHttp.post(
            "$origin/youtubei/v1/browse?prettyPrint=false",
            headers = headers,
            body = body.toString().toByteArray(Charsets.UTF_8),
            stats = stats
        )
        if (reply.status != 200) return false
        val doc = JSONObject(reply.text())
        val logo = doc.optJSONObject("topbar")
            ?.optJSONObject("desktopTopbarRenderer")
            ?.optJSONObject("logo")
            ?.optJSONObject("topbarLogoRenderer") ?: return false
        return logo.optJSONObject("iconImage")?.optString("iconType") == "YOUTUBE_PREMIUM_LOGO" ||
            logo.opt("tooltipText")?.toString()?.lowercase()?.contains("premium") == true
    }

    private suspend fun checkMusicPremium(account: YtAccount): Boolean {
        val doc = fetchAccountMenuRaw(account) ?: return false
        return HtmlSessionParser.musicPremiumInMenu(doc) ?: false
    }

    private suspend fun fetchAccountHeader(account: YtAccount): Pair<String, String> {
        val doc = fetchAccountMenuRaw(account) ?: return "" to ""
        return CatalogParser.accountHeader(doc)
    }

    private suspend fun fetchAccountMenuRaw(account: YtAccount): JSONObject? {
        val origin = "https://music.youtube.com"
        val ver = cachedVersion.ifEmpty { FALLBACK_VERSION }
        val body = JSONObject().put("context", JSONObject().put("client", JSONObject()
            .put("clientName", "WEB_REMIX")
            .put("clientVersion", ver)
            .put("hl", "en")
            .put("gl", "US")))
        val headers = signHeaders(origin, account) + mapOf(
            "Content-Type" to "application/json; charset=UTF-8",
            "Accept" to "application/json",
            "X-YouTube-Client-Name" to "67",
            "X-YouTube-Client-Version" to ver,
            "Origin" to origin,
            "X-Origin" to origin
        )
        val reply = YtHttp.post(
            "$origin/youtubei/v1/account/account_menu?prettyPrint=false",
            headers = headers,
            body = body.toString().toByteArray(Charsets.UTF_8),
            stats = stats
        )
        if (reply.status != 200) return null
        return JSONObject(reply.text())
    }

    private fun isValidVersion(v: String) =
        v.length in 12..31 && v.startsWith("1.") && v.all { it.isDigit() || it == '.' }

    companion object {
        const val FALLBACK_VERSION = "1.20261006.10.00"
        const val WEB_VERSION = "2.20260708.00.00"
        const val GUEST_COOKIE = "SOCS=CAISAiAD"
    }
}
