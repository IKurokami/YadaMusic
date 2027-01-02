@file:OptIn(
    ExperimentalLayoutApi::class,
    ExperimentalMaterial3Api::class,
    ExperimentalMaterial3ExpressiveApi::class,
    ExperimentalSharedTransitionApi::class
)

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
import androidx.compose.ui.input.nestedscroll.nestedScroll
import androidx.compose.ui.layout.onSizeChanged
import androidx.compose.ui.semantics.clearAndSetSemantics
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
import androidx.activity.SystemBarStyle
import androidx.compose.ui.graphics.luminance
import androidx.activity.result.contract.ActivityResultContracts.*
import androidx.compose.animation.*
import androidx.compose.animation.core.*
import androidx.compose.runtime.saveable.rememberSaveableStateHolder
import androidx.lifecycle.Lifecycle
import androidx.lifecycle.compose.LocalLifecycleOwner
import androidx.lifecycle.repeatOnLifecycle
import androidx.lifecycle.viewmodel.compose.viewModel
import kotlinx.coroutines.delay
import kotlinx.coroutines.launch

class MainActivity : ComponentActivity() {
    private val refresh by lazy(LazyThreadSafetyMode.NONE) { InteractionRefresh(window) }

    override fun dispatchTouchEvent(event: android.view.MotionEvent): Boolean {
        refresh.pulse()
        return super.dispatchTouchEvent(event)
    }

    override fun onWindowFocusChanged(hasFocus: Boolean) {
        super.onWindowFocusChanged(hasFocus)
        if (!hasFocus) refresh.stop()
    }

    override fun onTrimMemory(level: Int) {
        super.onTrimMemory(level)
        if (level >= android.content.ComponentCallbacks2.TRIM_MEMORY_UI_HIDDEN) {
            Online.trim()
            Covers.trim()
        }
    }

    override fun onPause() {
        refresh.stop()
        super.onPause()
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        val initialBudget = MotionBudget.forDevice(applicationContext)
        Online.configure(initialBudget)
        Covers.configure(initialBudget)
        YtBackend.init(applicationContext)
        enableEdgeToEdge()
        setContent {
            val model: PlayerModel = viewModel()
            val budget = remember(model.lightMotion) { MotionBudget(model.lightMotion) }
            LaunchedEffect(budget) {
                Online.configure(budget)
                Covers.configure(budget)
            }
            YadaTheme(model.themeMode, model.dynamic) {
                val dark = MaterialTheme.colorScheme.surface.luminance() < .5f
                LaunchedEffect(dark) {
                    val style = SystemBarStyle.auto(0, 0) { dark }
                    enableEdgeToEdge(statusBarStyle = style, navigationBarStyle = style)
                    if (Build.VERSION.SDK_INT >= 29) window.isNavigationBarContrastEnforced = false
                }
                CompositionLocalProvider(LocalInteractionRefresh provides refresh, LocalMotionBudget provides budget) {
                    MusicApp(model)
                }
            }
        }
    }
}

internal enum class Panel { Add, Settings, Actions, Lists, Queue, Account }
internal enum class Group { Liked, Album, Artist, Playlist }
internal sealed interface Destination
internal data object SavedPage : Destination
internal data class CollectionPage(val type: Group, val title: String) : Destination
internal data class ShelfPage(val shelf: Shelf, val source: String, val request: Request? = null) : Destination
internal data class CatalogDetail(val entry: Entry, val source: String?) : Destination
internal data class PersonalPage(val topic: Topic) : Destination
internal data class Screen(val tab: Int, val destination: Destination?, val depth: Int)

internal class Navigation {
    private var selectedTab by mutableIntStateOf(0)
    private var stack by mutableStateOf(emptyList<Destination>())
    private var searchOrigin by mutableStateOf<Pair<Int, List<Destination>>?>(null)
    var tab: Int
        get() = selectedTab
        set(value) {
            searchOrigin = null
            stack = emptyList()
            selectedTab = value
        }
    val page get() = stack.lastOrNull()
    val depth get() = stack.size
    val screen get() = Screen(tab, page, depth)
    val previous: Screen?
        get() = when {
            depth > 0 -> Screen(tab, stack.getOrNull(depth - 2), depth - 1)
            searchOrigin != null -> searchOrigin?.let { (tab, pages) -> Screen(tab, pages.lastOrNull(), pages.size) }
            tab != 0 -> Screen(0, null, 0)
            else -> null
        }
    fun openSearch(focus: Boolean = false) {
        if (tab != 3) searchOrigin = tab to stack
        selectedTab = 3
        stack = emptyList()
        focusSearch = focus
    }
    fun back(target: Screen) {
        if (target != previous) return
        val origin = searchOrigin
        when {
            depth > 0 -> pop()
            origin != null -> {
                selectedTab = origin.first
                stack = origin.second
                searchOrigin = null
            }
            else -> tab = 0
        }
    }
    fun retains(screen: Screen): Boolean {
        if (screen.depth == 0) return true
        val pages = if (screen.tab == tab) stack else searchOrigin?.takeIf { it.first == screen.tab }?.second
        return pages?.getOrNull(screen.depth - 1) == screen.destination
    }
    fun push(page: Destination) {
        if (page != this.page) stack = (stack + page).takeLast(24)
    }
    fun pop() { stack = stack.dropLast(1) }
    var full by mutableStateOf(false)
    var lyrics by mutableStateOf(false)
    var panel by mutableStateOf<Panel?>(null)
    var selected by mutableStateOf<Song?>(null)
    var focusSearch by mutableStateOf(false)
    var searchIntent by mutableStateOf<String?>(null)
    var testVideoId by mutableStateOf("")
    fun actions(song: Song) {
        selected = song
        panel = Panel.Actions
    }
}

private val destinations = listOf(
    "Trang chủ" to Icons.Rounded.Home,
    "Khám phá" to Icons.Rounded.Explore,
    "Thư viện" to Icons.Rounded.LibraryMusic,
    "Tìm kiếm" to Icons.Rounded.Search,
    "Remix" to Icons.Rounded.GraphicEq
)

// On modern devices in light mode, FLIP already draws its own GPU overlay.
// Keep lookahead for older APIs and for lifting controls past parent clips.
@Composable
private fun MotionLayout(content: @Composable (SharedTransitionScope?) -> Unit) {
    if (Build.VERSION.SDK_INT >= 33 && LocalMotionBudget.current.light) content(null)
    else SharedTransitionLayout { content(this) }
}

@Composable
internal fun MusicApp(model: PlayerModel) {
    val nav = model.navigation
    val refresh = LocalInteractionRefresh.current
    LaunchedEffect(nav.screen, nav.full, nav.panel) { refresh?.pulse() }
    val snackbar = remember { SnackbarHostState() }
    val owner = LocalLifecycleOwner.current
    val states = rememberSaveableStateHolder()
    val scope = rememberCoroutineScope()
    var lyricId by rememberSaveable { mutableStateOf<String?>(null) }
    var showYtLogin by remember { mutableStateOf(false) }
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
    fun changeTab(i: Int) {
        nav.focusSearch = false
        if (nav.tab == i && i == 1) model.discover.home(Topic.Discover)
        nav.tab = i
    }
    Surface(if (refresh == null) Modifier.fillMaxSize() else Modifier.fillMaxSize().nestedScroll(refresh)) {
        MotionLayout { shared ->
            CompositionLocalProvider(LocalSharedScope provides shared) {
                BoxWithConstraints(Modifier.fillMaxSize()) {
                    val wide = maxWidth >= 600.dp
                    val compactRail = maxHeight < 450.dp
                    val showTabLabels = maxWidth / destinations.size >=
                        68.dp * androidx.compose.ui.platform.LocalDensity.current.fontScale
                    val editing = WindowInsets.isImeVisible && !nav.full && nav.panel == null
                    val typing = keyboardTakesSpace() && editing
                    val screen = nav.screen
                    val nestedTopic = screen.tab == 1 && screen.depth == 0 && model.discover.page.topic != Topic.Discover
                    val browsing = !nav.full && nav.panel == null && model.discover.selected == null && !showYtLogin
                    val edge = remember { EdgeContact() }
                    var backDirection by remember { mutableIntStateOf(0) }
                    val navigation = rememberBackMotion(screen, nav.previous, browsing && !nestedTopic && !editing, "Navigation", edge = edge,
                        onEdge = { backDirection = it }, onCommit = nav::back)
                    LaunchedEffect(navigation.currentState, navigation.targetState) {
                        if (navigation.currentState == navigation.targetState) backDirection = 0
                    }
                    val chromeFor = rememberBrowseChrome(nav)
                    val chrome = chromeFor(screen)
                    LaunchedEffect(editing, chrome) {
                        if (editing || nav.focusSearch) chrome.reveal()
                    }
                    PlayerTransition(nav, model.current != null, Modifier.edgeContact(edge,
                        browsing && !editing && !nestedTopic && nav.previous != null)) { full, artwork ->
                        if (full) {
                            PhysicalControls {
                                NowPlaying(model, artwork) {
                                    lyricId = model.current?.id
                                    pickLyrics.launch(arrayOf("*/*"))
                                }
                            }
                        } else Row(Modifier.fillMaxSize().imePadding()
                            .windowInsetsPadding(WindowInsets.safeDrawing.only(WindowInsetsSides.Horizontal))) {
                            val primaryNav = rememberMotionGroup(gap = 2f, horizontal = !wide)
                            if (wide) NavigationRail(
                                modifier = Modifier.windowInsetsPadding(WindowInsets.safeDrawing.only(WindowInsetsSides.Vertical)),
                                containerColor = MaterialTheme.colorScheme.surfaceContainerLow,
                                windowInsets = WindowInsets(0)
                            ) {
                                if (!compactRail) {
                                    Spacer(Modifier.height(10.dp))
                                    Brand(Modifier.size(34.dp))
                                    Spacer(Modifier.height(14.dp))
                                }
                                destinations.forEachIndexed { i, (title, icon) ->
                                    NavigationRailItem(
                                        modifier = Modifier.motionBody(primaryNav, i, .135f),
                                        selected = nav.tab == i,
                                        onClick = { changeTab(i) },
                                        icon = { Icon(icon, if (compactRail) title else null) },
                                        label = if (compactRail) null else { { Text(title, maxLines = 1) } }
                                    )
                                }
                            }
                            Box(Modifier.weight(1f).fillMaxHeight()) {
                                Box(Modifier.fillMaxSize(), contentAlignment = Alignment.TopCenter) {
                                    val from = navigation.currentState
                                    val to = navigation.targetState
                                    FlipHost(from, to, { edge.phase(to) }, Modifier.fillMaxSize().nestedScroll(chrome)) {
                                        val motion = MaterialTheme.motionScheme
                                        navigation.AnimatedContent(
                                            transitionSpec = {
                                                val sign = if (targetState.tab >= initialState.tab) 1 else -1
                                                if (backDirection != 0 || initialState.depth != targetState.depth) {
                                                    (EnterTransition.None togetherWith ExitTransition.KeepUntilTransitionsFinished).apply {
                                                        targetContentZIndex = if (backDirection != 0 && initialState.tab != targetState.tab) -1f
                                                            else targetState.depth.toFloat()
                                                    }
                                                } else {
                                                    (slideInHorizontally(motion.defaultSpatialSpec()) { sign * it / 6 } +
                                                        fadeIn(motion.defaultEffectsSpec())) togetherWith
                                                        (slideOutHorizontally(motion.fastSpatialSpec()) { -sign * it / 8 } +
                                                            fadeOut(motion.fastEffectsSpec()))
                                                }
                                            }
                                        ) { page ->
                                            val (tab, detail, depth) = page
                                            val pageChrome = remember(page, chromeFor) { chromeFor(page) }
                                            CompositionLocalProvider(LocalVisibilityScope provides this, LocalChrome provides pageChrome) {
                                                val key = remember(page) { "tab:$tab:$depth:${detail?.hashCode()}" }
                                                DisposableEffect(key) {
                                                    onDispose { if (!nav.retains(page)) states.removeState(key) }
                                                }
                                                states.SaveableStateProvider(key) {
                                                    val surface = MaterialTheme.colorScheme.surface
                                                    val layer = if (from != to && (backDirection != 0 || from.depth != to.depth)) {
                                                        val returning = backDirection != 0 || from.depth > to.depth
                                                        Modifier.stackLayer(this, surface, page == (if (returning) from else to),
                                                            if (backDirection < 0) -1 else 1, edge, returning, to)
                                                    } else if (from != to) {
                                                        val sign = if (to.tab >= from.tab) 1f else -1f
                                                        Modifier.pageCurl {
                                                            (if (page == to) 1f - edge.phase(to) else -edge.phase(to)) * sign
                                                        }.background(surface)
                                                    } else Modifier.edgeLift(edge).background(surface)
                                                    FlipSurface(page, Modifier.fillMaxSize().then(layer)
                                                        .then(if (page == screen) Modifier else Modifier.clearAndSetSemantics { })) {
                                                        when {
                                                            detail is CatalogDetail -> CatalogDetailPage(model, detail)
                                                            detail is ShelfPage -> ShelfScreen(model, detail)
                                                            detail is CollectionPage -> Collection(model, detail)
                                                            detail is PersonalPage -> PersonalLibrary(model, detail.topic)
                                                            detail == SavedPage -> SavedScreen(model)
                                                            tab == 0 -> HomeScreen(model)
                                                            tab == 1 -> Discover(model, browsing && nestedTopic)
                                                            tab == 2 -> LibraryPage(model)
                                                            tab == 3 -> Search(model)
                                                            else -> RemixStudioPage(model)
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                val startPage = navigation.currentState
                                val endPage = navigation.targetState
                                val sourceChrome = remember(startPage, chromeFor) { chromeFor(startPage) }
                                val targetChrome = remember(endPage, chromeFor) { chromeFor(endPage) }
                                val hidden = remember(sourceChrome, targetChrome, endPage) {
                                    derivedStateOf {
                                        val start = sourceChrome.hidden
                                        if (sourceChrome === targetChrome) start else
                                            start + (targetChrome.hidden - start) * edge.phase(endPage).coerceIn(0f, 1f)
                                    }
                                }
                                StatusShade(chrome, nav.tab != 4 || nav.page != null)
                                val spring = MaterialTheme.motionScheme
                                val surface = MaterialTheme.colorScheme.surface
                                PhysicalControls {
                                    Column(Modifier.align(Alignment.BottomCenter).fillMaxWidth()
                                        .onSizeChanged { chrome.dockPixels = it.height }
                                        // Insets move the controls only. Leave the gesture strip and the
                                        // gaps around the mini player transparent to the scrolling feed.
                                        .windowInsetsPadding(WindowInsets.navigationBars.only(WindowInsetsSides.Bottom))) {
                                        val dock = rememberMotionGroup()
                                        val compact by remember(hidden) { derivedStateOf { compactProgress(hidden.value) > 0f } }
                                        AnimatedVisibility(
                                            !typing && (model.current != null || !wide),
                                            enter = expandVertically(spring.defaultSpatialSpec(), clip = false) + fadeIn(tween(240)),
                                            exit = shrinkVertically(spring.fastSpatialSpec(), clip = false) + fadeOut(tween(150))
                                        ) {
                                            Row(Modifier.fillMaxWidth(), verticalAlignment = Alignment.CenterVertically) {
                                                if (model.current != null) {
                                                    Box(Modifier.weight(1f).heightIn(min = 56.dp), contentAlignment = Alignment.Center) {
                                                        MiniPlayer(model, artwork, dock)
                                                    }
                                                } else Spacer(Modifier.weight(1f))
                                                if (!wide && compact) {
                                                    Box(Modifier.dockWidth(hidden, model.current != null)) {
                                                        CompactActions(nav, chrome, hidden, dock, ::changeTab)
                                                    }
                                                }
                                            }
                                        }
                                        AnimatedVisibility(!wide && !typing,
                                            enter = expandVertically(spring.defaultSpatialSpec(), clip = false) + fadeIn(),
                                            exit = shrinkVertically(spring.fastSpatialSpec(), clip = false) + fadeOut()
                                        ) {
                                            ShortNavigationBar(
                                                modifier = Modifier.retract(chrome, top = false, progress = hidden),
                                                containerColor = surface,
                                                windowInsets = WindowInsets(0)
                                            ) {
                                                destinations.forEachIndexed { i, (title, icon) ->
                                                    ShortNavigationBarItem(
                                                        modifier = Modifier.motionBody(primaryNav, i, .135f),
                                                        selected = nav.tab == i,
                                                        onClick = { changeTab(i) },
                                                        icon = { Icon(icon, if (showTabLabels) null else title) },
                                                        label = if (showTabLabels) ({ Text(title, maxLines = 1) }) else null,
                                                        colors = ShortNavigationBarItemDefaults.colors(
                                                            selectedIconColor = MaterialTheme.colorScheme.onPrimaryContainer,
                                                            selectedTextColorTopIconPosition = MaterialTheme.colorScheme.primary,
                                                            selectedIndicatorColor = MaterialTheme.colorScheme.primaryContainer
                                                        )
                                                    )
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    val safe = WindowInsets.safeDrawing
                    val full = nav.full
                    SnackbarHost(snackbar, Modifier.align(Alignment.BottomCenter)
                        .windowInsetsPadding(safe.only(WindowInsetsSides.Horizontal))
                        .offset {
                            val bottom = if (full || editing) safe.getBottom(this)
                                else maxOf(chrome.dockPixels, safe.getBottom(this))
                            androidx.compose.ui.unit.IntOffset(0, -bottom)
                        })
                }
            }
        }
    }

    model.discover.selected?.let { EntryActionsSheet(it, model) }
    if (showYtLogin) {
        YtWebSignInDialog(
            onCookieCaptured = { cookie ->
                showYtLogin = false
                scope.launch {
                    model.notifyUser("Đang xác minh tài khoản YouTube Music...")
                    runCatching { YtBackend.session.signInFromCookie(cookie) }
                        .onSuccess { acc ->
                            YtBackend.client.clearCache()
                            YtBackend.resolver.clearCache()
                            model.discover.syncEpoch()
                            model.notifyUser(
                                "Đã đăng nhập: ${acc.displayName}" +
                                    if (acc.premium) " (Premium)" else ""
                            )
                            nav.panel = Panel.Account
                        }
                        .onFailure { err ->
                            model.notifyUser(err.message ?: "Không xác minh được phiên đăng nhập.")
                        }
                }
            },
            onDismiss = { showYtLogin = false },
            onError = { model.notifyUser(it) }
        )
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
                    Panel.Account -> YtAccountPanel(
                        model = model,
                        initialVideoId = nav.testVideoId,
                        onOpenLogin = { showYtLogin = true },
                        onClose = { nav.panel = null }
                    )
                }
                Spacer(Modifier.height(16.dp))
            }
        }
    }
}

@Composable
private fun CompactActions(nav: Navigation, chrome: BrowseChrome, hidden: State<Float>, dock: MotionGroup, changeTab: (Int) -> Unit) {
    val joint = remember(hidden) { derivedStateOf { 1f - compactProgress(hidden.value) } }
    var expanded by remember { mutableStateOf(false) }
    Row(Modifier.padding(end = 8.dp, top = 4.dp, bottom = 4.dp),
        horizontalArrangement = Arrangement.spacedBy(3.dp), verticalAlignment = Alignment.CenterVertically) {
        Box {
            FilledTonalIconButton({ expanded = true }, Modifier.size(48.dp).clasp(joint, true).motionBody(dock, 3, .21f),
                shape = androidx.compose.foundation.shape.RoundedCornerShape(24.dp, 8.dp, 8.dp, 24.dp)) {
                Icon(Icons.Rounded.Menu, "Điều hướng")
            }
            DropdownMenu(expanded, { expanded = false }) {
                destinations.forEachIndexed { i, (label, icon) ->
                    if (i != 3) DropdownMenuItem(
                        text = { Text(label) }, leadingIcon = { Icon(icon, null) },
                        onClick = {
                            expanded = false
                            chrome.reveal()
                            changeTab(i)
                        })
                }
            }
        }
        FilledIconButton({
            if (nav.tab == 3 && nav.page == null) chrome.reveal()
            nav.openSearch(focus = true)
        }, Modifier.size(48.dp).clasp(joint, false).motionBody(dock, 4, .21f),
            shape = androidx.compose.foundation.shape.RoundedCornerShape(8.dp, 24.dp, 24.dp, 8.dp)) {
            Icon(Icons.Rounded.Search, "Tìm kiếm")
        }
    }
}

@Composable
internal fun Action(icon: ImageVector, label: String, enabled: Boolean = true,
                    tint: Color = LocalContentColor.current, click: () -> Unit) {
    PhysicalControls {
        IconButton(onClick = click, enabled = enabled, modifier = if (enabled) Modifier.touchSurface(.21f) else Modifier) {
            Icon(icon, label, tint = if (enabled) tint else tint.copy(alpha = .32f))
        }
    }

}

@Composable
internal fun Label(text: String, modifier: Modifier = Modifier) {
    Text(text, modifier, style = MaterialTheme.typography.titleLarge,
        fontWeight = FontWeight.Bold, maxLines = 2, overflow = TextOverflow.Ellipsis)
}
