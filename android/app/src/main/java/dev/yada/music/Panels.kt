@file:OptIn(ExperimentalMaterial3Api::class, ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import androidx.compose.foundation.*
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.*
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.rounded.*
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.runtime.saveable.rememberSaveable
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.graphics.Brush
import androidx.compose.ui.graphics.Path
import androidx.compose.ui.graphics.drawscope.Stroke
import androidx.compose.ui.graphics.vector.ImageVector
import androidx.compose.ui.platform.LocalContext
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.dp

import androidx.compose.material.icons.automirrored.rounded.PlaylistAdd
import androidx.compose.material.icons.automirrored.rounded.PlaylistPlay
import androidx.compose.material.icons.automirrored.rounded.QueueMusic
import androidx.compose.animation.*
import androidx.compose.animation.core.*
import android.os.Build
import androidx.compose.ui.semantics.contentDescription
import androidx.compose.ui.semantics.semantics
import kotlin.math.roundToInt

@Composable
private fun SheetTitle(title: String) = Label(title, Modifier.padding(start = 22.dp, bottom = 14.dp))

@Composable
internal fun Option(icon: ImageVector, title: String, detail: String? = null, run: () -> Unit) {
    Row(Modifier.fillMaxWidth().clickable(onClick = run).padding(horizontal = 22.dp, vertical = 14.dp),
        verticalAlignment = Alignment.CenterVertically) {
        Icon(icon, null, tint = MaterialTheme.colorScheme.primary)
        Spacer(Modifier.width(20.dp))
        Column {
            Text(title, style = MaterialTheme.typography.titleMedium)
            if (detail != null) Text(detail, style = MaterialTheme.typography.bodyMedium,
                color = MaterialTheme.colorScheme.onSurfaceVariant)
        }
    }
}

@Composable
internal fun AddSheet(files: () -> Unit, scan: () -> Unit) {
    Column(Modifier.verticalScroll(rememberScrollState())) {
        SheetTitle("Thêm nhạc")
        Option(Icons.Rounded.FolderOpen, "Chọn tệp", "Chọn một hoặc nhiều bài hát.", files)
        Option(Icons.Rounded.LibraryMusic, "Quét nhạc trên máy", "Cho phép YadaMusic đọc thư viện âm thanh.", scan)
    }
}

@Composable
internal fun Settings(model: PlayerModel) {
    Column(Modifier.verticalScroll(rememberScrollState())) {
        SheetTitle("Cài đặt")
        if (Build.VERSION.SDK_INT >= 31) ListItem(
            content = { Text("Màu theo hình nền") },
            supportingContent = { Text("Tắt để dùng màu của YadaMusic.") },
            leadingContent = { Icon(Icons.Rounded.Palette, null) },
            trailingContent = { Switch(model.dynamic, { model.toggleDynamic() }) },
            modifier = Modifier.clickable { model.toggleDynamic() }
        )
        Option(Icons.Rounded.Tune, "Remix Studio", "Chỉnh âm thanh cho tất cả bài hát.") {
            model.navigation.panel = Panel.Studio
        }
        Option(Icons.Rounded.Add, "Thêm nhạc") { model.navigation.panel = Panel.Add }
        Hint("YadaMusic 0.2.0 · Android\nThư viện và các mục đã lưu ở trên thiết bị. Khám phá gửi yêu cầu đến YouTube Music khi bạn mở trang hoặc tìm kiếm trực tuyến.")
    }
}

@Composable
internal fun SongActions(model: PlayerModel, song: Song) {
    val nav = model.navigation
    val liked = song.id in model.favorites
    Column(Modifier.verticalScroll(rememberScrollState())) {
        Row(Modifier.padding(horizontal = 20.dp, vertical = 8.dp), verticalAlignment = Alignment.CenterVertically) {
            Cover(song, Modifier.size(60.dp))
            SongInfo(song, Modifier.padding(start = 14.dp).weight(1f))
        }
        Option(if (liked) Icons.Rounded.Favorite else Icons.Rounded.FavoriteBorder,
            if (liked) "Bỏ yêu thích" else "Yêu thích") {
            model.toggleFavorite(song)
            nav.panel = null
        }
        Option(Icons.AutoMirrored.Rounded.PlaylistPlay, "Phát tiếp theo") {
            nav.panel = null
            model.enqueue(song, true)
        }
        Option(Icons.AutoMirrored.Rounded.QueueMusic, "Thêm vào hàng đợi") {
            nav.panel = null
            model.enqueue(song, false)
        }
        Option(Icons.AutoMirrored.Rounded.PlaylistAdd, "Thêm vào danh sách phát") { nav.panel = Panel.Lists }
        nav.detail?.takeIf { nav.tab == 1 && !nav.full && it.type == Group.Playlist }?.let {
            Option(Icons.Rounded.RemoveCircleOutline, "Gỡ khỏi ${it.title}") {
                model.removeFromList(it.title, song)
                nav.panel = null
            }
        }
        Option(Icons.Rounded.TravelExplore, "Tìm trên YouTube Music") {
            model.findOnline(listOf(song.title, song.artist.takeUnless { it == "Chưa rõ nghệ sĩ" })
                .filterNotNull().joinToString(" "))
        }
        Option(Icons.Rounded.Person, "Xem nghệ sĩ", song.artist) {
            nav.full = false
            nav.tab = 1
            nav.detail = CollectionPage(Group.Artist, song.artist)
            nav.panel = null
        }
    }
}

@Composable
internal fun PlaylistPicker(model: PlayerModel, song: Song) {
    var input by rememberSaveable { mutableStateOf("") }
    fun save(name: String) {
        model.addToList(name, song)
        model.navigation.panel = null
    }
    LazyColumn(Modifier.imePadding()) {
        item {
            SheetTitle("Thêm vào danh sách")
            Row(Modifier.padding(horizontal = 16.dp), verticalAlignment = Alignment.CenterVertically) {
                OutlinedTextField(input, { input = it.take(70) }, Modifier.weight(1f), singleLine = true,
                    label = { Text("Danh sách mới") }, shape = RoundedCornerShape(20.dp))
                Spacer(Modifier.width(8.dp))
                FilledIconButton({ save(input.trim()) }, enabled = input.isNotBlank()) {
                    Icon(Icons.Rounded.Check, "Lưu")
                }
            }
            Spacer(Modifier.height(12.dp))
        }
        items(model.lists.keys.sorted()) {
            Option(Icons.AutoMirrored.Rounded.PlaylistAdd, it) { save(it) }
        }
    }
}

@Composable
internal fun Queue(model: PlayerModel) {
    val scroll = rememberLazyListState((model.index - 1).coerceAtLeast(0))
    SheetTitle("Hàng đợi · ${model.queue.size}")
    val keys = remember(model.queue) {
        val count = mutableMapOf<String, Int>()
        model.queue.map { song ->
            val n = count.getOrDefault(song.id, 0)
            count[song.id] = n + 1
            "$n/${song.id}"
        }
    }
    LazyColumn(Modifier.fadingEdges(scroll), state = scroll, contentPadding = PaddingValues(horizontal = 12.dp)) {
        itemsIndexed(model.queue, key = { i, _ -> keys[i] }) { i, song ->
            val current = i == model.index
            val surface by animateColorAsState(
                if (current) MaterialTheme.colorScheme.primaryContainer else Color.Transparent,
                MaterialTheme.motionScheme.defaultEffectsSpec(), label = "Current item")
            Row(Modifier.animateItem().fillMaxWidth().clip(RoundedCornerShape(22.dp))
                .background(surface)
                .clickable { model.select(i) }.padding(vertical = 10.dp, horizontal = 6.dp),
                verticalAlignment = Alignment.CenterVertically) {
                Cover(song, Modifier.size(44.dp))
                SongInfo(song, Modifier.weight(1f).padding(horizontal = 10.dp), current)
                if (current) FilledIconButton(model::toggle) { PlayIcon(model.playing) }
                else {
                    Action(Icons.Rounded.KeyboardArrowUp, "Lên", i > 0) { model.move(i, i - 1) }
                    Action(Icons.Rounded.KeyboardArrowDown, "Xuống", i < model.queue.lastIndex) { model.move(i, i + 1) }
                    Action(Icons.Rounded.Close, "Gỡ bài") { model.remove(i) }
                }
            }
        }
    }
}

private val presets = listOf("Gốc", "Slowed + Reverb", "Nightcore", "8D Audio", "Underwater",
    "Vintage", "Karaoke", "Bass Club", "Lo-fi Café", "Live Hall")
private val bands = listOf("31 Hz", "63 Hz", "125 Hz", "250 Hz", "500 Hz", "1 kHz", "2 kHz", "4 kHz", "8 kHz", "16 kHz")

@Composable
internal fun StudioSheet() {
    val mix by Studio.settings.collectAsState()
    val context = LocalContext.current
    var eq by rememberSaveable { mutableStateOf(false) }
    fun set(slot: Int, value: Int) {
        if (mix[slot] != value) Studio.update(context, mix.clone().apply { this[slot] = value })
    }
    val scroll = rememberLazyListState()
    LaunchedEffect(eq) {
        if (eq) scroll.animateScrollToItem(1)
    }
    LazyColumn(Modifier.fillMaxWidth().padding(horizontal = 20.dp).fadingEdges(scroll), state = scroll,
        contentPadding = PaddingValues(bottom = 18.dp)) {
        item {
            Row(Modifier.fillMaxWidth(), verticalAlignment = Alignment.CenterVertically) {
                Label("Remix Studio", Modifier.weight(1f))
                TextButton({ Studio.update(context, Native.preset(0)) }) { Text("Đặt lại") }
            }
            Text("Tất cả bài hát", color = MaterialTheme.colorScheme.onSurfaceVariant)
            Spacer(Modifier.height(12.dp))
            EqualizerCurve(mix)
            Spacer(Modifier.height(8.dp))
            FlowRow(horizontalArrangement = Arrangement.spacedBy(6.dp)) {
                presets.forEachIndexed { i, title ->
                    val chosen = mix[0] == i
                    val corner by animateDpAsState(if (chosen) 22.dp else 10.dp,
                        MaterialTheme.motionScheme.fastSpatialSpec(), label = "Preset shape")
                    FilterChip(chosen, { Studio.update(context, Native.preset(i)) }, { Text(title) },
                        shape = RoundedCornerShape(corner),
                        colors = FilterChipDefaults.filterChipColors(
                            selectedContainerColor = MaterialTheme.colorScheme.primary,
                            selectedLabelColor = MaterialTheme.colorScheme.onPrimary))
                }
            }
            Spacer(Modifier.height(12.dp))
            Level("Cường độ", mix[1], 0..100, "%") { set(1, it) }
            Level("Tốc độ", mix[2], 70..150, "%") { set(2, it) }
            Row(Modifier.fillMaxWidth(), verticalAlignment = Alignment.CenterVertically) {
                Text("Giữ cao độ", Modifier.weight(1f))
                Switch(mix[3] == 1, { set(3, if (it) 1 else 0) })
            }
            Level("Tăng bass", mix[4], 0..12, " dB") { set(4, it) }
        }
        item {
            FilledTonalButton({ eq = !eq }, Modifier.fillMaxWidth()) {
                Icon(Icons.Rounded.GraphicEq, null)
                Spacer(Modifier.width(10.dp))
                Crossfade(eq, label = "Equalizer") { Text(if (it) "Thu gọn EQ" else "EQ 10 băng tần") }
            }
        }
        if (eq) itemsIndexed(bands, key = { _, title -> title }) { i, title ->
            Column(Modifier.animateItem()) {
                Level(title, mix[5 + i], -12..12, " dB") { set(5 + i, it) }
            }
        }
    }
}

@Composable
private fun EqualizerCurve(mix: IntArray) {
    val motion = MaterialTheme.motionScheme
    val values = bands.indices.map { i ->
        animateFloatAsState(mix[5 + i].toFloat(), motion.fastSpatialSpec(), label = bands[i])
    }
    val colors = MaterialTheme.colorScheme
    val description = bands.mapIndexed { i, label -> "$label ${mix[5 + i]} dB" }.joinToString()
    Canvas(Modifier.fillMaxWidth().height(78.dp).clip(RoundedCornerShape(24.dp))
        .background(colors.surfaceContainerHighest).semantics { contentDescription = description }
        .padding(horizontal = 18.dp, vertical = 8.dp)) {
        val step = size.width / (values.size - 1)
        fun height(i: Int) = center.y * (1f - values[i].value.coerceIn(-12f, 12f) / 12f)
        drawLine(colors.onSurface.copy(.16f), Offset(0f, center.y), Offset(size.width, center.y), 1.dp.toPx())
        val curve = Path().apply {
            moveTo(0f, height(0))
            for (i in 1..values.lastIndex) {
                val middle = (i - .5f) * step
                cubicTo(middle, height(i-1), middle, height(i), i * step, height(i))
            }
        }
        drawPath(curve, colors.primary, style = Stroke(2.5.dp.toPx()))
        curve.lineTo(size.width, size.height)
        curve.lineTo(0f, size.height)
        curve.close()
        drawPath(curve, Brush.verticalGradient(listOf(colors.primary.copy(.38f), Color.Transparent)))
        values.indices.forEach { drawCircle(colors.primary, 3.dp.toPx(), Offset(step * it, height(it))) }
    }
}

@Composable
private fun Level(name: String, value: Int, range: IntRange, unit: String, onChange: (Int) -> Unit) {
    Row(Modifier.fillMaxWidth().padding(top = 10.dp), horizontalArrangement = Arrangement.SpaceBetween) {
        Text(name, fontWeight = FontWeight.SemiBold)
        Text("$value$unit", color = MaterialTheme.colorScheme.primary)
    }
    val state = remember(range) {
        SliderState(value.toFloat(), trackRange = range.first.toFloat()..range.last.toFloat())
    }
    var dragging by remember { mutableStateOf(false) }
    val displayed by animateFloatAsState(value.toFloat(),
        if (dragging) snap() else MaterialTheme.motionScheme.fastEffectsSpec(), label = name)
    state.value = displayed
    Slider(state = state, onValueChange = { dragging = true; onChange(it.roundToInt()) },
        onValueChangeFinished = { dragging = false },
        modifier = Modifier.semantics { contentDescription = name })
}
