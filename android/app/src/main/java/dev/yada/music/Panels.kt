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
import androidx.compose.ui.graphics.vector.ImageVector
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.dp

import androidx.compose.material.icons.automirrored.rounded.PlaylistAdd
import androidx.compose.material.icons.automirrored.rounded.PlaylistPlay
import androidx.compose.material.icons.automirrored.rounded.QueueMusic
import androidx.compose.animation.*
import androidx.compose.animation.core.*
import android.os.Build

@Composable
private fun SheetTitle(title: String) = Label(title, Modifier.padding(start = 22.dp, bottom = 14.dp))

@Composable
internal fun Option(icon: ImageVector, title: String, detail: String? = null, run: () -> Unit) {
    Row(Modifier.fillMaxWidth().pressMotion(.025f).clickable(onClick = run).padding(horizontal = 22.dp, vertical = 14.dp),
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
    Column(Modifier.verticalScroll(rememberScrollState()), verticalArrangement = Arrangement.spacedBy(8.dp)) {
        val session by YtBackend.session.state.collectAsState()
        SheetTitle("Cài đặt")
        Option(Icons.Rounded.AccountCircle, session.active?.name ?: "YouTube Music",
            "Quản lý tài khoản và tùy chọn phát nhạc") { model.navigation.panel = Panel.Account }
        Text(
            "Giao diện",
            Modifier.padding(horizontal = 22.dp),
            style = MaterialTheme.typography.labelLarge,
            color = MaterialTheme.colorScheme.primary,
            fontWeight = FontWeight.Bold
        )
        ConnectedPillBar(
            items = ThemeMode.entries,
            selected = model.themeMode,
            label = { it.label },
            onSelect = { model.changeTheme(it) },
            scrollable = false,
            contentPadding = PaddingValues(horizontal = 16.dp)
        )
        if (Build.VERSION.SDK_INT >= 31) ListItem(
            content = { Text("Màu theo hình nền (Material You)") },
            supportingContent = { Text("Tắt để dùng bảng màu ấm mặc định của YadaMusic.") },
            leadingContent = { Icon(Icons.Rounded.Palette, null) },
            trailingContent = { Switch(model.dynamic, { model.toggleDynamic() }) },
            modifier = Modifier.pressMotion(.04f).clickable { model.toggleDynamic() }
        )
        ListItem(
            content = { Text("Chế độ mượt (Chuyển động nhẹ)") },
            supportingContent = { Text("Tắt hiệu ứng shader nặng, giảm cỡ ảnh đệm để cuộn mượt hơn.") },
            leadingContent = { Icon(Icons.Rounded.Speed, null) },
            trailingContent = { Switch(model.lightMotion, { model.toggleLightMotion() }) },
            modifier = Modifier.pressMotion(.04f).clickable { model.toggleLightMotion() }
        )
        Option(Icons.Rounded.Tune, "Remix Studio", "Tốc độ, hiệu ứng và bộ chỉnh âm 10 băng tần.") {
            model.navigation.panel = null
            model.navigation.full = false
            model.navigation.tab = 4
        }
        Option(Icons.Rounded.Add, "Thêm nhạc") { model.navigation.panel = Panel.Add }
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
        (nav.page as? CollectionPage)?.takeIf { !nav.full && it.type == Group.Playlist }?.let {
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
            if (song.isOnline) model.findOnline(song.artist)
            else nav.push(CollectionPage(Group.Artist, song.artist))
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
                OutlinedTextField(input, { input = it.take(70) }, Modifier.weight(1f).typingMotion(input), singleLine = true,
                    label = { Text("Danh sách mới") }, shape = RoundedCornerShape(20.dp))
                Spacer(Modifier.width(8.dp))
                FilledIconButton({ save(input.trim()) }, Modifier.pressMotion(.18f, input.isNotBlank()), enabled = input.isNotBlank()) {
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
    ReorderQueue(keys, scroll, model::move) { i ->
        val song = model.queue[i]
        val current = i == model.index
        val surface by animateColorAsState(
            if (current) MaterialTheme.colorScheme.primaryContainer else Color.Transparent,
            MaterialTheme.motionScheme.defaultEffectsSpec(), label = "Current item")
        Row(Modifier.fillMaxWidth().pressMotion(.04f).clip(RoundedCornerShape(22.dp))
            .background(surface)
            .clickable { model.select(i) }.padding(vertical = 10.dp, horizontal = 6.dp),
            verticalAlignment = Alignment.CenterVertically) {
            Cover(song, Modifier.size(44.dp))
            SongInfo(song, Modifier.weight(1f).padding(horizontal = 10.dp), current)
            if (current) FilledIconButton(model::toggle, Modifier.pressMotion(.18f)) { PlayIcon(model.playing) }
            else {
                var options by remember { mutableStateOf(false) }
                Box {
                    Action(Icons.Rounded.MoreVert, "Tùy chọn ${song.title}") { options = true }
                    DropdownMenu(options, { options = false }) {
                        DropdownMenuItem(text = { Text("Di chuyển lên") }, enabled = i > 0,
                            leadingIcon = { Icon(Icons.Rounded.KeyboardArrowUp, null) },
                            onClick = { options = false; model.move(i, i - 1) })
                        DropdownMenuItem(text = { Text("Di chuyển xuống") }, enabled = i < model.queue.lastIndex,
                            leadingIcon = { Icon(Icons.Rounded.KeyboardArrowDown, null) },
                            onClick = { options = false; model.move(i, i + 1) })
                        DropdownMenuItem(text = { Text("Gỡ khỏi hàng đợi") },
                            leadingIcon = { Icon(Icons.Rounded.RemoveCircleOutline, null) },
                            onClick = { options = false; model.remove(i) })
                    }
                }
            }
        }
    }
}
