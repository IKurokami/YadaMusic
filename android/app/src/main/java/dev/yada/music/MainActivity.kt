@file:OptIn(ExperimentalMaterial3Api::class, ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import androidx.compose.foundation.*
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.*
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.rounded.*
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.runtime.saveable.rememberSaveable
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.vector.ImageVector
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp

import android.Manifest
import android.os.Build
import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.*
import androidx.activity.enableEdgeToEdge
import androidx.activity.result.contract.ActivityResultContracts.*
import androidx.compose.animation.*
import androidx.compose.animation.core.*
import androidx.compose.runtime.saveable.rememberSaveableStateHolder
import androidx.lifecycle.Lifecycle
import androidx.lifecycle.compose.LocalLifecycleOwner
import androidx.lifecycle.repeatOnLifecycle
import androidx.lifecycle.viewmodel.compose.viewModel
import kotlinx.coroutines.delay

class MainActivity : ComponentActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        enableEdgeToEdge()
        setContent {
            val model: PlayerModel = viewModel()
            val dark = isSystemInDarkTheme()
            val scheme = when {
                Build.VERSION.SDK_INT >= 31 && model.dynamic ->
                    if (dark) dynamicDarkColorScheme(this) else dynamicLightColorScheme(this)
                dark -> darkColorScheme(primary = Color(0xFFD5B9FF), tertiary = Color(0xFFFFB59B),
                    surface = Color(0xFF17131D), primaryContainer = Color(0xFF53367C))
                else -> lightColorScheme(primary = Color(0xFF6940A5), tertiary = Color(0xFF954529),
                    surface = Color(0xFFFEF7FF), primaryContainer = Color(0xFFECDCFF),
                    tertiaryContainer = Color(0xFFFFDBCD), onTertiaryContainer = Color(0xFF52210F))
            }
            MaterialExpressiveTheme(colorScheme = scheme) { MusicApp(model) }
        }
    }
}

internal enum class Panel { Add, Settings, Actions, Lists, Studio, Queue }
internal enum class Group { Liked, Album, Artist, Playlist }
internal data class CollectionPage(val type: Group, val title: String)

internal class Navigation {
    var tab by mutableIntStateOf(0)
    var detail by mutableStateOf<CollectionPage?>(null)
    var full by mutableStateOf(false)
    var lyrics by mutableStateOf(false)
    var panel by mutableStateOf<Panel?>(null)
    var selected by mutableStateOf<Song?>(null)
    fun actions(song: Song) {
        selected = song
        panel = Panel.Actions
    }
}

private val destinations = listOf(
    "Nghe ngay" to Icons.Rounded.Headphones,
    "Thư viện" to Icons.Rounded.LibraryMusic,
    "Tìm kiếm" to Icons.Rounded.Search,
    "Khám phá" to Icons.Rounded.Explore
)

@Composable
private fun MusicApp(model: PlayerModel) {
    val nav = model.navigation
    val snackbar = remember { SnackbarHostState() }
    val owner = LocalLifecycleOwner.current
    val states = rememberSaveableStateHolder()
    var lyricId by rememberSaveable { mutableStateOf<String?>(null) }
    val pickMusic = rememberLauncherForActivityResult(OpenMultipleDocuments()) {
        if (it.isNotEmpty()) model.importSongs(it)
    }
    val pickLyrics = rememberLauncherForActivityResult(OpenDocument()) { uri ->
        if (uri != null) lyricId?.let { model.importLyrics(uri, it) }
    }
    val permission = rememberLauncherForActivityResult(RequestPermission()) {
        if (it) model.importSongs() else model.notifyUser("Bạn vẫn có thể chọn từng tệp nhạc.")
    }
    LaunchedEffect(owner, model) {
        owner.lifecycle.repeatOnLifecycle(Lifecycle.State.STARTED) {
            try {
                while (true) {
                    model.tick()
                    delay(if (model.playing) 300 else 1000)
                }
            } finally { model.savePosition() }
        }
    }
    LaunchedEffect(model) {
        model.notices.collect {
            snackbar.currentSnackbarData?.dismiss()
            snackbar.showSnackbar(it)
        }
    }
    BackHandler(nav.full || nav.tab != 0) {
        when {
            nav.full && nav.lyrics -> nav.lyrics = false
            nav.full -> nav.full = false
            nav.tab == 1 && nav.detail != null -> nav.detail = null
            nav.tab == 3 && (model.discover.editing || model.discover.canGoBack) -> model.discover.back()
            nav.tab == 3 && model.discover.page.topic != Topic.Discover -> model.discover.home(Topic.Discover)
            else -> nav.tab = 0
        }
    }
    fun changeTab(i: Int) {
        if (nav.tab == i && i == 1) nav.detail = null
        if (nav.tab == i && i == 3) model.discover.home(Topic.Discover)
        nav.tab = i
    }
    Surface(Modifier.fillMaxSize()) {
        BoxWithConstraints(Modifier.fillMaxSize()) {
            val wide = maxWidth >= 600.dp
            PlayerTransition(nav, model.current != null) { full, artwork ->
                if (full) {
                    NowPlaying(model, artwork) {
                        lyricId = model.current?.id
                        pickLyrics.launch(arrayOf("*/*"))
                    }
                } else Row(Modifier.fillMaxSize().windowInsetsPadding(WindowInsets.safeDrawing)) {
                    if (wide) NavigationRail(windowInsets = WindowInsets(0)) {
                        destinations.forEachIndexed { i, (title, icon) ->
                            NavigationRailItem(nav.tab == i, { changeTab(i) },
                                { Icon(icon, null) }, label = { Text(title) })
                        }
                    }
                    Column(Modifier.weight(1f)) {
                        Box(Modifier.fillMaxWidth().weight(1f), contentAlignment = Alignment.TopCenter) {
                            Box(Modifier.widthIn(max = 760.dp).fillMaxSize()) {
                                val page = nav.detail.takeIf { nav.tab == 1 }
                                val motion = MaterialTheme.motionScheme
                                AnimatedContent(nav.tab to page, label = "Navigation",
                                    transitionSpec = {
                                        val forward = if (initialState.first == targetState.first)
                                            targetState.second != null else targetState.first > initialState.first
                                        val sign = if (forward) 1 else -1
                                        (slideInHorizontally(motion.defaultSpatialSpec()) { sign * it / 5 } +
                                            fadeIn(tween(220, 45))) togetherWith
                                            (slideOutHorizontally(tween(175)) { -sign * it / 6 } + fadeOut(tween(155)))
                                    }) { (tab, detail) ->
                                    states.SaveableStateProvider(detail?.let { "detail:${it.type}:${it.title}" } ?: tab) {
                                        when {
                                            detail != null -> Collection(model, detail)
                                            tab == 0 -> Home(model)
                                            tab == 1 -> LibraryPage(model)
                                            tab == 2 -> Search(model)
                                            else -> Discover(model)
                                        }
                                    }
                                }
                            }
                        }
                        val spring = MaterialTheme.motionScheme
                        AnimatedVisibility(model.current != null,
                            enter = expandVertically(spring.defaultSpatialSpec()) + fadeIn(tween(240)),
                            exit = shrinkVertically(spring.fastSpatialSpec()) + fadeOut(tween(150))) {
                            model.current?.let { MiniPlayer(model, it, artwork) }
                        }
                        if (!wide) NavigationBar(windowInsets = WindowInsets(0)) {
                            destinations.forEachIndexed { i, (title, icon) ->
                                NavigationBarItem(nav.tab == i, { changeTab(i) },
                                    { Icon(icon, null) }, label = { Text(title) })
                            }
                        }
                    }
                }
            }
            SnackbarHost(snackbar, Modifier.align(Alignment.BottomCenter).windowInsetsPadding(WindowInsets.safeDrawing))
        }
    }

    var presented by remember { mutableStateOf(nav.panel) }
    val sheet = rememberBottomSheetState(SheetValue.Hidden, setOf(SheetValue.Hidden, SheetValue.Expanded))
    LaunchedEffect(nav.panel) {
        if (nav.panel == null && presented != null) sheet.hide()
        presented = nav.panel
        if (presented != null && sheet.targetValue == SheetValue.Hidden && sheet.isVisible) sheet.expand()
    }
    val panel = presented ?: return
    ModalBottomSheet(onDismissRequest = { nav.panel = null }, sheetState = sheet) {
        AnimatedContent(panel, label = "Player tools", transitionSpec = {
            (fadeIn(tween(230)) + slideInVertically { it / 10 }) togetherWith fadeOut(tween(140))
        }) { tool ->
            Column {
                when (tool) {
                    Panel.Add -> AddSheet(
                        files = {
                            nav.panel = null
                            pickMusic.launch(arrayOf("audio/*"))
                        }, scan = {
                            nav.panel = null
                            permission.launch(if (Build.VERSION.SDK_INT >= 33) Manifest.permission.READ_MEDIA_AUDIO
                                else Manifest.permission.READ_EXTERNAL_STORAGE)
                        })
                    Panel.Settings -> Settings(model)
                    Panel.Actions -> nav.selected?.let { SongActions(model, it) }
                    Panel.Lists -> nav.selected?.let { PlaylistPicker(model, it) }
                    Panel.Queue -> Queue(model)
                    Panel.Studio -> StudioSheet()
                }
                Spacer(Modifier.height(16.dp))
            }
        }
    }
}

@Composable
internal fun Header(model: PlayerModel) {
    Row(Modifier.fillMaxWidth().padding(start = 20.dp, end = 8.dp).heightIn(min = 68.dp),
        verticalAlignment = Alignment.CenterVertically) {
        Brand(Modifier.size(33.dp))
        Spacer(Modifier.width(8.dp))
        Text("YadaMusic", fontSize = 23.sp, fontWeight = FontWeight.ExtraBold,
            letterSpacing = (-0.9).sp, modifier = Modifier.weight(1f))
        if (model.busy) LoadingIndicator(Modifier.size(40.dp))
        else if (model.songs.isNotEmpty()) Action(Icons.Rounded.Add, "Thêm nhạc") {
            model.navigation.panel = Panel.Add
        }
        Action(Icons.Rounded.Settings, "Cài đặt") { model.navigation.panel = Panel.Settings }
    }
}

@Composable
internal fun Action(icon: ImageVector, label: String, enabled: Boolean = true,
                    tint: Color = LocalContentColor.current, click: () -> Unit) {
    IconButton(onClick = click, enabled = enabled) {
        Icon(icon, label, tint = if (enabled) tint else tint.copy(alpha = .32f))
    }
}

@Composable
internal fun Label(text: String, modifier: Modifier = Modifier) {
    Text(text, modifier, style = MaterialTheme.typography.titleLarge,
        fontWeight = FontWeight.Bold, maxLines = 2, overflow = TextOverflow.Ellipsis)
}
