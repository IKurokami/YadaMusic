@file:OptIn(ExperimentalMaterial3Api::class, ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import android.annotation.SuppressLint
import android.content.Intent
import android.graphics.Bitmap
import android.net.Uri
import android.webkit.CookieManager
import android.webkit.WebChromeClient
import android.webkit.WebResourceRequest
import android.webkit.WebStorage
import android.webkit.WebView
import android.webkit.WebViewClient
import androidx.activity.compose.BackHandler
import androidx.compose.foundation.Image
import androidx.compose.foundation.background
import androidx.compose.foundation.clickable
import androidx.compose.foundation.horizontalScroll
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.foundation.verticalScroll
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.automirrored.rounded.ArrowBack
import androidx.compose.material.icons.automirrored.rounded.Login
import androidx.compose.material.icons.rounded.*
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.graphics.asImageBitmap
import androidx.compose.ui.layout.ContentScale
import androidx.compose.ui.platform.LocalContext
import androidx.compose.ui.text.font.FontFamily
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.dp
import androidx.compose.ui.viewinterop.AndroidView
import androidx.compose.ui.window.Dialog
import androidx.compose.ui.window.DialogProperties
import kotlinx.coroutines.launch
import java.net.URL

private const val LOGIN_START_URL =
    "https://accounts.google.com/ServiceLogin?service=youtube&continue=https%3A%2F%2Fmusic.youtube.com%2F"

@SuppressLint("SetJavaScriptEnabled")
@Composable
internal fun YtWebSignInDialog(
    onCookieCaptured: (String) -> Unit,
    onDismiss: () -> Unit,
    onError: (String) -> Unit
) {
    val context = LocalContext.current
    var webViewRef by remember { mutableStateOf<WebView?>(null) }
    var currentHost by remember { mutableStateOf("accounts.google.com") }
    var progress by remember { mutableIntStateOf(0) }
    var canGoBack by remember { mutableStateOf(false) }
    var captured by remember { mutableStateOf(false) }
    var banner by remember { mutableStateOf("Đăng nhập tài khoản Google để lấy phiên YouTube Music.") }

    fun checkCookies(url: String?, forceReport: Boolean = false) {
        if (captured) return
        val host = runCatching { URL(url.orEmpty()).host.lowercase() }.getOrDefault("")
        if (host.isNotEmpty()) currentHost = host
        val cookieMgr = CookieManager.getInstance()
        val onMusic = host == "music.youtube.com"
        if (onMusic || forceReport) {
            val cookie = cookieMgr.getCookie("https://music.youtube.com/").orEmpty()
            if (CookieJar.hasAuthCookie(cookie)) {
                captured = true
                cookieMgr.flush()
                onCookieCaptured(cookie)
            } else if (forceReport) {
                banner = "Chưa thấy cookie SAPISID. Hãy hoàn tất đăng nhập rồi quay lại music.youtube.com."
            }
        }
    }

    Dialog(
        onDismissRequest = onDismiss,
        properties = DialogProperties(usePlatformDefaultWidth = false, dismissOnBackPress = false)
    ) {
        BackHandler {
            val wv = webViewRef
            if (wv != null && wv.canGoBack()) wv.goBack() else onDismiss()
        }
        Surface(Modifier.fillMaxSize(), color = MaterialTheme.colorScheme.surface) {
            Column(Modifier.fillMaxSize().windowInsetsPadding(WindowInsets.safeDrawing)) {
                Row(
                    Modifier.fillMaxWidth().padding(horizontal = 6.dp, vertical = 6.dp),
                    verticalAlignment = Alignment.CenterVertically
                ) {
                    Action(Icons.Rounded.Close, "Đóng", click = onDismiss)
                    if (canGoBack) {
                        Action(Icons.AutoMirrored.Rounded.ArrowBack, "Quay lại") {
                            webViewRef?.goBack()
                        }
                    }
                    Column(Modifier.weight(1f).padding(horizontal = 6.dp)) {
                        Text(
                            "Đăng nhập YouTube Music",
                            style = MaterialTheme.typography.titleMedium,
                            fontWeight = FontWeight.Bold,
                            maxLines = 1,
                            overflow = TextOverflow.Ellipsis
                        )
                        Text(
                            currentHost,
                            style = MaterialTheme.typography.labelSmall,
                            color = MaterialTheme.colorScheme.onSurfaceVariant,
                            maxLines = 1,
                            overflow = TextOverflow.Ellipsis
                        )
                    }
                    Action(Icons.Rounded.Refresh, "Tải lại") { webViewRef?.reload() }
                    Action(Icons.Rounded.OpenInBrowser, "Mở trình duyệt") {
                        runCatching {
                            context.startActivity(Intent(Intent.ACTION_VIEW, Uri.parse(LOGIN_START_URL)))
                        }.onFailure { onError("Không có trình duyệt phù hợp.") }
                    }
                }
                if (progress in 1..99) {
                    LinearProgressIndicator(
                        progress = { progress / 100f },
                        modifier = Modifier.fillMaxWidth()
                    )
                }
                AndroidView(
                    modifier = Modifier.weight(1f).fillMaxWidth(),
                    factory = { ctx ->
                        WebView(ctx).apply {
                            val cookieMgr = CookieManager.getInstance()
                            cookieMgr.setAcceptCookie(true)
                            cookieMgr.setAcceptThirdPartyCookies(this, true)
                            settings.apply {
                                javaScriptEnabled = true
                                domStorageEnabled = true
                                @Suppress("DEPRECATION")
                                databaseEnabled = true
                                @Suppress("DEPRECATION")
                                savePassword = false
                                setSupportZoom(true)
                                builtInZoomControls = true
                                displayZoomControls = false
                                useWideViewPort = true
                                loadWithOverviewMode = true
                                // Remove the WebView `wv` token so Google Sign-In doesn't block WebView.
                                userAgentString = userAgentString
                                    .replace("; wv", "")
                                    .replace(Regex("Version/\\d+(\\.\\d+)* "), "")
                            }
                            webChromeClient = object : WebChromeClient() {
                                override fun onProgressChanged(view: WebView?, newProgress: Int) {
                                    progress = newProgress
                                }
                            }
                            webViewClient = object : WebViewClient() {
                                override fun shouldOverrideUrlLoading(
                                    view: WebView?,
                                    request: WebResourceRequest?
                                ): Boolean {
                                    val target = request?.url?.toString().orEmpty()
                                    if (YtLoginPolicy.isAllowedLoginUrl(target)) {
                                        currentHost = request?.url?.host.orEmpty()
                                        return false
                                    }
                                    banner = "Đã chặn chuyển hướng ngoài Google/YouTube."
                                    return true
                                }

                                override fun onPageStarted(view: WebView?, url: String?, favicon: Bitmap?) {
                                    canGoBack = view?.canGoBack() == true
                                    val host = runCatching { URL(url.orEmpty()).host.lowercase() }.getOrDefault("")
                                    if (host.isNotEmpty()) currentHost = host
                                }

                                override fun doUpdateVisitedHistory(
                                    view: WebView?,
                                    url: String?,
                                    isReload: Boolean
                                ) {
                                    canGoBack = view?.canGoBack() == true
                                    checkCookies(url)
                                }

                                override fun onPageFinished(view: WebView?, url: String?) {
                                    canGoBack = view?.canGoBack() == true
                                    checkCookies(url)
                                }
                            }
                            webViewRef = this
                            loadUrl(LOGIN_START_URL)
                        }
                    },
                    onRelease = { wv ->
                        wv.stopLoading()
                        wv.destroy()
                        if (webViewRef === wv) webViewRef = null
                    }
                )
                Surface(
                    color = MaterialTheme.colorScheme.surfaceContainerHigh,
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Row(
                        Modifier.fillMaxWidth().padding(horizontal = 14.dp, vertical = 10.dp),
                        verticalAlignment = Alignment.CenterVertically,
                        horizontalArrangement = Arrangement.spacedBy(8.dp)
                    ) {
                        Text(
                            banner,
                            Modifier.weight(1f),
                            style = MaterialTheme.typography.bodySmall,
                            maxLines = 2,
                            overflow = TextOverflow.Ellipsis
                        )
                        FilledTonalButton(
                            onClick = { checkCookies(webViewRef?.url, forceReport = true) },
                            modifier = Modifier.pressMotion(),
                            contentPadding = PaddingValues(horizontal = 12.dp, vertical = 6.dp)
                        ) {
                            Text("Kiểm tra", style = MaterialTheme.typography.labelMedium)
                        }
                    }
                }
            }
        }
    }
}

internal fun clearWebViewSession() {
    val mgr = CookieManager.getInstance()
    mgr.removeAllCookies(null)
    mgr.flush()
    WebStorage.getInstance().deleteAllData()
}

@Composable
internal fun YtAccountPanel(
    model: PlayerModel,
    initialVideoId: String = "",
    onOpenLogin: () -> Unit,
    onClose: () -> Unit
) {
    val scope = rememberCoroutineScope()
    val snap by YtBackend.session.state.collectAsState()
    var busyAction by remember { mutableStateOf<String?>(null) }
    var statusMessage by remember { mutableStateOf("") }
    var catalogSummary by remember { mutableStateOf("") }
    var loadedTracks by remember { mutableStateOf<List<Entry>>(emptyList()) }
    var searchText by remember { mutableStateOf("Sơn Tùng") }
    var videoIdInput by remember(initialVideoId) {
        mutableStateOf(initialVideoId.ifBlank { "dQw4w9WgXcQ" })
    }
    var resolveMode by remember { mutableStateOf(YtResolveMode.AUTO) }
    var streamReport by remember { mutableStateOf("") }
    var resolvedLease by remember { mutableStateOf<YtStreamLease?>(null) }
    var stats by remember { mutableStateOf(YtBackend.stats.snapshot()) }

    fun refreshStats() {
        stats = YtBackend.stats.snapshot()
    }

    fun runLoadTest(label: String, req: Request) {
        if (busyAction != null) return
        scope.launch {
            busyAction = label
            catalogSummary = "Đang tải $label..."
            val t0 = System.currentTimeMillis()
            try {
                val page = YtBackend.client.load(req, refresh = true)
                val tracks = page.shelves.flatMap { it.items }.filter { it.video }.distinctBy { it.id }
                val totalItems = page.shelves.sumOf { it.items.size }
                val elapsed = System.currentTimeMillis() - t0
                loadedTracks = tracks.take(10)
                if (tracks.isNotEmpty() && videoIdInput.isBlank()) videoIdInput = tracks.first().id
                catalogSummary = "$label: ${page.shelves.size} mục · $totalItems kết quả (${tracks.size} bài phát được) · ${elapsed}ms"
            } catch (e: Exception) {
                catalogSummary = "Lỗi $label: ${e.message ?: "Không xác định"}"
            } finally {
                busyAction = null
                refreshStats()
            }
        }
    }

    fun runStreamTest(autoPlay: Boolean = false) {
        val id = videoIdInput.trim()
        if (busyAction != null || id.isEmpty()) return
        scope.launch {
            busyAction = "stream"
            streamReport = "Đang resolve $id (${resolveMode.label})..."
            val t0 = System.currentTimeMillis()
            try {
                val lease = YtBackend.resolver.resolve(id, mode = resolveMode, forceRefresh = true)
                val elapsed = System.currentTimeMillis() - t0
                val solverSt = YtBackend.solver.status
                val ttl = ((lease.expiresAtMs - System.currentTimeMillis()) / 1000L).coerceAtLeast(0L)
                val sizeMb = if (lease.contentLength > 0) "%.2f MB".format(lease.contentLength / 1048576.0) else "HLS"
                resolvedLease = lease
                streamReport = buildString {
                    appendLine("Nguồn: ${lease.source} · itag ${lease.itag}")
                    appendLine("MIME: ${lease.mimeType} · ${lease.bitrate / 1000} kbps · $sizeMb")
                    appendLine("Độ dài: ${time(lease.durationMs)} · Gain: %.1f dB · TTL: ${ttl}s · ${elapsed}ms".format(lease.gainDb))
                    if (solverSt.playerId.isNotEmpty()) {
                        append("JS Solver: ${solverSt.playerId} (sts=${solverSt.sts}, cached=${solverSt.cached}, ${solverSt.lastSolveMs}ms)")
                    } else {
                        append("JS Solver: chưa cần gọi (URL trực tiếp)")
                    }
                }
                if (autoPlay) {
                    val match = loadedTracks.firstOrNull { it.id == id }
                    val song = match?.toSong() ?: Song(
                        id = "ytm:$id",
                        title = "Stream $id",
                        artist = lease.source,
                        album = "YouTube Music",
                        length = lease.durationMs,
                        isOnline = true,
                        videoId = id
                    )
                    model.play(listOf(song))
                    onClose()
                }
            } catch (e: Exception) {
                resolvedLease = null
                streamReport = "Lỗi resolve: ${e.message ?: "Không xác định"}"
            } finally {
                busyAction = null
                refreshStats()
            }
        }
    }

    Column(
        Modifier.fillMaxWidth().verticalScroll(rememberScrollState()).padding(horizontal = 20.dp),
        verticalArrangement = Arrangement.spacedBy(12.dp)
    ) {
        Row(Modifier.fillMaxWidth(), verticalAlignment = Alignment.CenterVertically) {
            Label("YouTube Music", Modifier.weight(1f))
            if (busyAction != null) LoadingIndicator(Modifier.size(28.dp))
        }

        // Account status card
        Surface(
            shape = RoundedCornerShape(24.dp),
            color = MaterialTheme.colorScheme.surfaceContainerHigh,
            modifier = Modifier.fillMaxWidth()
        ) {
            Column(Modifier.padding(16.dp), verticalArrangement = Arrangement.spacedBy(10.dp)) {
                val active = snap.active
                Row(verticalAlignment = Alignment.CenterVertically, horizontalArrangement = Arrangement.spacedBy(12.dp)) {
                    AccountAvatarBadge(active, 52.dp)
                    Column(Modifier.weight(1f)) {
                        Text(
                            active?.name ?: "Chế độ khách",
                            style = MaterialTheme.typography.titleMedium,
                            fontWeight = FontWeight.Bold,
                            maxLines = 1,
                            overflow = TextOverflow.Ellipsis
                        )
                        Text(
                            when {
                                active == null -> "Đăng nhập để xem thư viện và đề xuất riêng."
                                active.premium -> "YouTube Music Premium"
                                else -> "Tài khoản thường"
                            },
                            style = MaterialTheme.typography.bodySmall,
                            color = MaterialTheme.colorScheme.onSurfaceVariant
                        )
                    }
                }
                if (snap.accounts.size > 1) {
                    Row(
                        Modifier.horizontalScroll(rememberScrollState()),
                        horizontalArrangement = Arrangement.spacedBy(6.dp)
                    ) {
                        snap.accounts.forEachIndexed { idx, acc ->
                            FilterChip(
                                selected = idx == snap.activeIndex,
                                onClick = {
                                    YtBackend.session.switchAccount(acc.profile)
                                    YtBackend.client.clearCache()
                                    YtBackend.resolver.clearCache()
                                    statusMessage = "Đã chuyển sang ${acc.name}"
                                },
                                label = { Text(acc.name, maxLines = 1) }
                            )
                        }
                    }
                }
                Row(
                    Modifier.horizontalScroll(rememberScrollState()),
                    horizontalArrangement = Arrangement.spacedBy(8.dp)
                ) {
                    Button(modifier = Modifier.pressMotion(), onClick = { onClose(); onOpenLogin() }) {
                        Icon(Icons.AutoMirrored.Rounded.Login, null, Modifier.size(18.dp))
                        Spacer(Modifier.width(6.dp))
                        Text(if (snap.signedIn) "Thêm tài khoản" else "Đăng nhập Google")
                    }
                    if (snap.signedIn) {
                        FilledTonalButton(modifier = Modifier.pressMotion(), onClick = {
                            scope.launch {
                                busyAction = "rotate"
                                val ok = YtBackend.session.rotateCookies(YtBackend.session.epoch())
                                statusMessage = if (ok) "Xoay vòng cookie thành công." else "RotateCookies thất bại."
                                busyAction = null
                                refreshStats()
                            }
                        }) { Text("Xoay cookie") }
                        FilledTonalButton(modifier = Modifier.pressMotion(), onClick = {
                            scope.launch {
                                busyAction = "premium"
                                val p = runCatching { YtBackend.session.refreshPremium() }
                                statusMessage = p.fold(
                                    onSuccess = { if (it) "Tài khoản có YouTube Music Premium." else "Tài khoản thường (không Premium)." },
                                    onFailure = { "Lỗi kiểm tra Premium: ${it.message}" }
                                )
                                busyAction = null
                                refreshStats()
                            }
                        }) { Text("Premium?") }
                        OutlinedButton(modifier = Modifier.pressMotion(), onClick = {
                            YtBackend.session.useGuest()
                            YtBackend.client.clearCache()
                            YtBackend.resolver.clearCache()
                            statusMessage = "Đã chuyển sang chế độ Khách."
                        }) { Text("Khách") }
                        OutlinedButton(modifier = Modifier.pressMotion(), onClick = {
                            YtBackend.session.signOutActive()
                            YtBackend.client.clearCache()
                            YtBackend.resolver.clearCache()
                            clearWebViewSession()
                            statusMessage = "Đã đăng xuất và xóa cookie WebView."
                        }) { Text("Đăng xuất") }
                    }
                }
                Row(
                    Modifier.fillMaxWidth().pressMotion(.035f).clickable {
                        YtBackend.session.setPreferHls(!snap.preferHls)
                    },
                    verticalAlignment = Alignment.CenterVertically
                ) {
                    Column(Modifier.weight(1f)) {
                        Text("Ưu tiên phát qua HLS", style = MaterialTheme.typography.bodyMedium, fontWeight = FontWeight.SemiBold)
                        Text("Thử bật nếu bài hát không phát được.", style = MaterialTheme.typography.bodySmall, color = MaterialTheme.colorScheme.onSurfaceVariant)
                    }
                    Switch(snap.preferHls, { YtBackend.session.setPreferHls(it) })
                }
                if (statusMessage.isNotEmpty()) {
                    Text(statusMessage, style = MaterialTheme.typography.bodySmall, color = MaterialTheme.colorScheme.primary)
                }
            }
        }

        var diagnostics by remember { mutableStateOf(initialVideoId.isNotBlank()) }
        TextButton({ diagnostics = !diagnostics }, Modifier.fillMaxWidth().pressMotion(.05f)) {
            Text("Công cụ chẩn đoán")
            Icon(if (diagnostics) Icons.Rounded.ExpandLess else Icons.Rounded.ExpandMore, null)
        }
        androidx.compose.animation.AnimatedVisibility(diagnostics) {
            Column(verticalArrangement = Arrangement.spacedBy(12.dp)) {
                // Catalog load tests
                Surface(
                    shape = RoundedCornerShape(24.dp),
                    color = MaterialTheme.colorScheme.surfaceContainerHigh,
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Column(Modifier.padding(16.dp), verticalArrangement = Arrangement.spacedBy(8.dp)) {
                        Text("Test tải danh mục & nhạc", style = MaterialTheme.typography.titleSmall, fontWeight = FontWeight.Bold)
                        Row(
                            Modifier.horizontalScroll(rememberScrollState()),
                            horizontalArrangement = Arrangement.spacedBy(8.dp)
                        ) {
                            FilledTonalButton(modifier = Modifier.pressMotion(), onClick = {
                                val t = if (snap.signedIn) Topic.Home else Topic.Discover
                                runLoadTest(t.title, Request(t))
                            }) { Text(if (snap.signedIn) "Home" else "Explore") }
                            FilledTonalButton(modifier = Modifier.pressMotion(), onClick = { runLoadTest("Đã thích", Request(Topic.Likes)) }) { Text("Likes (VLLM)") }
                            FilledTonalButton(modifier = Modifier.pressMotion(), onClick = { runLoadTest("Playlist", Request(Topic.MyPlaylists)) }) { Text("Playlists") }
                            FilledTonalButton(modifier = Modifier.pressMotion(), onClick = { runLoadTest("Lịch sử", Request(Topic.History)) }) { Text("History") }
                            FilledTonalButton(modifier = Modifier.pressMotion(), onClick = { runLoadTest("Xếp hạng", Request(Topic.Charts)) }) { Text("Charts") }
                        }
                        Row(verticalAlignment = Alignment.CenterVertically, horizontalArrangement = Arrangement.spacedBy(8.dp)) {
                            OutlinedTextField(
                                value = searchText,
                                onValueChange = { searchText = it.take(120) },
                                modifier = Modifier.weight(1f).typingMotion(searchText),
                                singleLine = true,
                                label = { Text("Tìm thử") },
                                shape = RoundedCornerShape(16.dp)
                            )
                            FilledIconButton(
                                modifier = Modifier.pressMotion(.18f, searchText.isNotBlank() && busyAction == null),
                                enabled = searchText.isNotBlank() && busyAction == null,
                                onClick = { runLoadTest("Tìm", Request(search = searchText.trim(), kind = Kind.Tracks)) }
                            ) {
                                Icon(Icons.Rounded.Search, "Tìm thử")
                            }
                        }
                        if (catalogSummary.isNotEmpty()) {
                            Text(
                                catalogSummary,
                                style = MaterialTheme.typography.bodySmall,
                                fontFamily = FontFamily.Monospace,
                                color = MaterialTheme.colorScheme.onSurfaceVariant
                            )
                        }
                        loadedTracks.forEach { entry ->
                            Row(
                                Modifier.fillMaxWidth().pressMotion(.035f)
                                    .clip(RoundedCornerShape(14.dp))
                                    .background(MaterialTheme.colorScheme.surface)
                                    .clickable {
                                        model.playOnline(loadedTracks, loadedTracks.indexOf(entry))
                                        onClose()
                                    }
                                    .padding(horizontal = 10.dp, vertical = 8.dp),
                                verticalAlignment = Alignment.CenterVertically
                            ) {
                                Column(Modifier.weight(1f)) {
                                    Text(entry.name, maxLines = 1, overflow = TextOverflow.Ellipsis, fontWeight = FontWeight.SemiBold)
                                    Text(
                                        "${entry.id} · ${entry.sub}",
                                        maxLines = 1,
                                        overflow = TextOverflow.Ellipsis,
                                        style = MaterialTheme.typography.labelSmall,
                                        color = MaterialTheme.colorScheme.onSurfaceVariant
                                    )
                                }
                                Action(Icons.Rounded.Science, "Chọn test stream") {
                                    videoIdInput = entry.id
                                }
                                Action(Icons.Rounded.PlayArrow, "Phát") {
                                    model.playOnline(loadedTracks, loadedTracks.indexOf(entry))
                                    onClose()
                                }
                            }
                        }
                    }
                }

                // Stream resolver & JS solver tester
                Surface(
                    shape = RoundedCornerShape(24.dp),
                    color = MaterialTheme.colorScheme.surfaceContainerHigh,
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Column(Modifier.padding(16.dp), verticalArrangement = Arrangement.spacedBy(8.dp)) {
                        Text("Test Resolve Stream & WebView JS Solver", style = MaterialTheme.typography.titleSmall, fontWeight = FontWeight.Bold)
                        OutlinedTextField(
                            value = videoIdInput,
                            onValueChange = { videoIdInput = it.take(16) },
                            modifier = Modifier.fillMaxWidth().typingMotion(videoIdInput),
                            singleLine = true,
                            label = { Text("YouTube videoId (11 ký tự)") },
                            shape = RoundedCornerShape(16.dp)
                        )
                        Row(
                            Modifier.horizontalScroll(rememberScrollState()),
                            horizontalArrangement = Arrangement.spacedBy(6.dp)
                        ) {
                            YtResolveMode.entries.forEach { m ->
                                FilterChip(
                                    selected = resolveMode == m,
                                    modifier = Modifier.pressMotion(),
                                    onClick = { resolveMode = m },
                                    label = { Text(m.label) }
                                )
                            }
                        }
                        Row(horizontalArrangement = Arrangement.spacedBy(8.dp)) {
                            FilledTonalButton(
                                modifier = Modifier.pressMotion(enabled = busyAction == null && videoIdInput.isNotBlank()),
                                enabled = busyAction == null && videoIdInput.isNotBlank(),
                                onClick = { runStreamTest(autoPlay = false) }
                            ) { Text("Resolve stream") }
                            Button(
                                modifier = Modifier.pressMotion(enabled = busyAction == null && videoIdInput.isNotBlank()),
                                enabled = busyAction == null && videoIdInput.isNotBlank(),
                                onClick = { runStreamTest(autoPlay = true) }
                            ) {
                                Icon(Icons.Rounded.PlayArrow, null, Modifier.size(18.dp))
                                Spacer(Modifier.width(4.dp))
                                Text("Phát thử")
                            }
                        }
                        if (streamReport.isNotEmpty()) {
                            Text(
                                streamReport,
                                style = MaterialTheme.typography.bodySmall,
                                fontFamily = FontFamily.Monospace,
                                color = if (resolvedLease != null) MaterialTheme.colorScheme.onSurface
                                else MaterialTheme.colorScheme.error
                            )
                        }
                    }
                }

                // HTTP Stats & Cache
                Surface(
                    shape = RoundedCornerShape(24.dp),
                    color = MaterialTheme.colorScheme.surfaceContainerHigh,
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Row(
                        Modifier.fillMaxWidth().padding(14.dp),
                        verticalAlignment = Alignment.CenterVertically
                    ) {
                        Text(
                            "HTTP=${stats.requests} retry=${stats.retries} player=${stats.playerReplies} " +
                                "direct=${stats.directFormats} cipher=${stats.cipheredFormats} ads=${stats.adTimelines} " +
                                "data=${stats.bytes / 1024}KB",
                            Modifier.weight(1f),
                            style = MaterialTheme.typography.labelSmall,
                            fontFamily = FontFamily.Monospace
                        )
                        TextButton(modifier = Modifier.pressMotion(), onClick = {
                            YtBackend.client.clearCache()
                            YtBackend.resolver.clearCache()
                            YtBackend.solver.clearCache()
                            model.discover.clearCache()
                            refreshStats()
                            statusMessage = "Đã xóa toàn bộ bộ nhớ đệm API, stream và JS solver."
                        }) { Text("Xóa cache") }
                    }
                }
            }
        }
        Spacer(Modifier.height(8.dp))
    }
}
