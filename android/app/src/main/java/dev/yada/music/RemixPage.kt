@file:OptIn(ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import androidx.compose.animation.animateColorAsState
import androidx.compose.animation.core.animateDpAsState
import androidx.compose.animation.core.animateFloatAsState
import androidx.compose.ui.hapticfeedback.HapticFeedbackType
import androidx.compose.ui.platform.LocalHapticFeedback
import androidx.compose.foundation.background
import androidx.compose.ui.input.nestedscroll.nestedScroll
import androidx.compose.foundation.clickable
import androidx.compose.foundation.horizontalScroll
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.foundation.verticalScroll
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.automirrored.rounded.ShowChart
import androidx.compose.material.icons.rounded.GraphicEq
import androidx.compose.material.icons.rounded.Refresh
import androidx.compose.material.icons.rounded.Tune
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.runtime.saveable.rememberSaveable
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.platform.LocalContext
import androidx.compose.ui.semantics.contentDescription
import androidx.compose.ui.semantics.semantics
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import kotlin.math.roundToInt

private val remixPresets = listOf(
    "Gốc", "Slowed + Reverb", "Nightcore", "8D Audio", "Underwater",
    "Vintage", "Karaoke", "Bass Club", "Lo-fi Café", "Live Hall"
)
internal val eqBands = listOf("31", "63", "125", "250", "500", "1k", "2k", "4k", "8k", "16k")
private val eqProfiles = listOf(
    "Phẳng" to intArrayOf(0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
    "Rock" to intArrayOf(4, 3, 2, 0, -1, 0, 2, 3, 4, 3),
    "Pop" to intArrayOf(-1, 1, 3, 4, 2, 0, -1, 1, 2, 3),
    "Hip-hop" to intArrayOf(5, 4, 2, 0, -1, -1, 1, 1, 2, 3),
    "Bass" to intArrayOf(6, 5, 3, 1, 0, 0, 0, 0, 1, 1),
    "Vocal" to intArrayOf(-2, -1, 0, 2, 4, 4, 3, 1, 0, -1)
)

// Dedicated full-screen Material 3 Expressive Remix Studio modeled after remix-studio.png.
@Composable
internal fun RemixStudioPage(model: PlayerModel) {
    val mix by Studio.settings.collectAsState()
    val context = LocalContext.current
    val feedback = LocalHapticFeedback.current
    var activeBand by remember { mutableIntStateOf(-1) }
    var showCurve by rememberSaveable { mutableStateOf(false) }
    val activeEqProfile = eqProfiles.firstOrNull { (_, gains) ->
        gains.indices.all { mix[5 + it] == gains[it] }
    }?.first.orEmpty()

    fun setSlot(slot: Int, value: Int) {
        val latest = Studio.settings.value
        if (latest[slot] != value) Studio.update(context, latest.clone().apply { this[slot] = value })
    }

    fun adjustBand(index: Int, gain: Int) {
        val old = Studio.settings.value[5 + index]
        if (old == gain) return
        if (gain == 0 || gain == 12 || gain == -12) feedback.performHapticFeedback(HapticFeedbackType.SegmentTick)
        setSlot(5 + index, gain)
    }

    fun applyEq(gains: IntArray) {
        val updated = mix.clone()
        for (i in 0 until 10) updated[5 + i] = gains[i]
        Studio.update(context, updated)
    }

    val scroll = rememberScrollState()
    val studio = rememberMotionGroup(gap = 4f, horizontal = false)
    Column(
        Modifier.fillMaxSize().nestedScroll(studio).verticalScroll(scroll).padding(feedPadding(header = false)),
        verticalArrangement = Arrangement.spacedBy(8.dp)
    ) {
        // Header
        Row(
            Modifier.fillMaxWidth().padding(start = 16.dp, end = 10.dp, top = 6.dp),
            verticalAlignment = Alignment.CenterVertically
        ) {
            Column(Modifier.weight(1f)) {
                Text(
                    "Remix Studio",
                    style = MaterialTheme.typography.headlineSmall,
                    fontWeight = FontWeight.ExtraBold,
                    letterSpacing = (-0.5).sp
                )
                Text(
                    "%.2f× · %s".format(mix[2] / 100f, remixPresets.getOrElse(mix[0]) { "Tùy chỉnh" }),
                    style = MaterialTheme.typography.labelMedium,
                    color = MaterialTheme.colorScheme.onSurfaceVariant
                )
            }
            ExpressiveBadge(
                polygon = MaterialShapes.SoftBurst,
                containerColor = MaterialTheme.colorScheme.secondaryContainer,
                contentColor = MaterialTheme.colorScheme.onSecondaryContainer,
                size = 34.dp
            ) {
                Icon(Icons.Rounded.GraphicEq, null, Modifier.size(18.dp))
            }
            Spacer(Modifier.width(6.dp))
            FilledTonalIconButton(
                onClick = {
                    Studio.update(context, Native.preset(0))
                },
                modifier = Modifier.size(48.dp).pressMotion(.2f)
            ) {
                Icon(Icons.Rounded.Refresh, "Đặt lại", Modifier.size(20.dp))
            }
        }

        val presetRow = rememberMotionNode(studio, 0, 0f)
        val presets = rememberMotionGroup(gap = 6f, parent = presetRow)
        Row(
            Modifier.fillMaxWidth().motionLayer(presetRow).nestedScroll(presets).horizontalScroll(rememberScrollState()).padding(horizontal = 10.dp),
            horizontalArrangement = Arrangement.spacedBy(6.dp)
        ) {
            remixPresets.forEachIndexed { i, title ->
                val chosen = mix[0] == i
                val corner by animateDpAsState(
                    if (chosen) 24.dp else 12.dp,
                    MaterialTheme.motionScheme.fastSpatialSpec(),
                    label = "Preset shape"
                )
                val bg by animateColorAsState(
                    if (chosen) MaterialTheme.colorScheme.primary else MaterialTheme.colorScheme.surfaceContainerHigh,
                    MaterialTheme.motionScheme.fastEffectsSpec(),
                    label = "Preset bg"
                )
                val fg by animateColorAsState(
                    if (chosen) MaterialTheme.colorScheme.onPrimary else MaterialTheme.colorScheme.onSurface,
                    MaterialTheme.motionScheme.fastEffectsSpec(),
                    label = "Preset fg"
                )
                Column(
                    Modifier.motionBody(presets, i, .14f).clip(RoundedCornerShape(corner))
                        .background(bg)
                        .clickable { Studio.update(context, Native.preset(i)) }
                        .padding(horizontal = 10.dp, vertical = 12.dp),
                    horizontalAlignment = Alignment.CenterHorizontally,
                    verticalArrangement = Arrangement.spacedBy(6.dp)
                ) {
                    MiniWaveGlyph(i, fg.copy(alpha = if (chosen) 0.92f else 0.65f))
                    Text(
                        title,
                        color = fg,
                        style = MaterialTheme.typography.labelLarge,
                        fontWeight = FontWeight.SemiBold,
                        maxLines = 1
                    )
                }
            }
        }

        val slot = rememberMotionNode(studio, 1, 0f)
        Column(
            Modifier.fillMaxWidth().padding(horizontal = 10.dp).motionLayer(slot),
            verticalArrangement = Arrangement.spacedBy(4.dp)
        ) {
            RemixSliderCard(
                label = "Cường độ",
                value = mix[1],
                range = 0..100,
                display = "${mix[1]}%",
                topRadius = 26.dp,
                bottomRadius = 10.dp,
                container = MaterialTheme.colorScheme.primaryContainer,
                accent = MaterialTheme.colorScheme.onPrimaryContainer
            ) { setSlot(1, it) }

            RemixSliderCard(
                label = "Tốc độ",
                value = mix[2],
                range = 70..150,
                display = "%.2f×".format(mix[2] / 100f),
                topRadius = 10.dp,
                bottomRadius = 10.dp,
                container = MaterialTheme.colorScheme.surfaceContainerHigh,
                accent = MaterialTheme.colorScheme.primary
            ) { setSlot(2, it) }

            RemixSliderCard(
                label = "Tăng bass",
                value = mix[4],
                range = 0..12,
                display = "+${mix[4]} dB",
                topRadius = 10.dp,
                bottomRadius = 10.dp,
                container = MaterialTheme.colorScheme.surfaceContainerHigh,
                accent = MaterialTheme.colorScheme.secondary
            ) { setSlot(4, it) }

            Surface(
                shape = RoundedCornerShape(topStart = 10.dp, topEnd = 10.dp, bottomStart = 26.dp, bottomEnd = 26.dp),
                color = MaterialTheme.colorScheme.surfaceContainerHigh,
                modifier = Modifier.fillMaxWidth().pressMotion(.035f).clickable { setSlot(3, if (mix[3] == 1) 0 else 1) }
            ) {
                Row(
                    Modifier.padding(horizontal = 14.dp, vertical = 8.dp),
                    verticalAlignment = Alignment.CenterVertically
                ) {
                    Column(Modifier.weight(1f)) {
                        Text("Giữ nguyên cao độ", fontWeight = FontWeight.Bold)
                        Text(
                            "Giữ giọng hát tự nhiên khi đổi tốc độ.",
                            style = MaterialTheme.typography.bodySmall,
                            color = MaterialTheme.colorScheme.onSurfaceVariant
                        )
                    }
                    Switch(mix[3] == 1, { setSlot(3, if (it) 1 else 0) })
                }
            }
        }

        val eqSlot = rememberMotionNode(studio, 2, 0f)
        Surface(
            shape = RoundedCornerShape(28.dp),
            color = MaterialTheme.colorScheme.surfaceContainerLow,
            modifier = Modifier.fillMaxWidth().padding(horizontal = 10.dp).motionLayer(eqSlot)
        ) {
            Column(Modifier.padding(14.dp), verticalArrangement = Arrangement.spacedBy(8.dp)) {
                Row(Modifier.fillMaxWidth(), verticalAlignment = Alignment.CenterVertically) {
                    Column(Modifier.weight(1f)) {
                        Text(
                            "Bộ chỉnh âm",
                            style = MaterialTheme.typography.titleMedium,
                            fontWeight = FontWeight.ExtraBold
                        )
                        Text(
                            when {
                                activeBand >= 0 -> "${eqBands[activeBand]} Hz · ${mix[5 + activeBand]} dB"
                                showCurve -> "Kéo trên đường cong để chỉnh"
                                else -> "±12 dB · Kéo từng cột để chỉnh"
                            },
                            style = MaterialTheme.typography.labelSmall,
                            color = MaterialTheme.colorScheme.onSurfaceVariant
                        )
                    }
                    FilledTonalButton(
                        onClick = { showCurve = !showCurve },
                        modifier = Modifier.pressMotion(),
                        contentPadding = PaddingValues(horizontal = 12.dp, vertical = 6.dp)
                    ) {
                        Icon(if (showCurve) Icons.Rounded.Tune else Icons.AutoMirrored.Rounded.ShowChart, null, Modifier.size(18.dp))
                        Spacer(Modifier.width(6.dp))
                        Text(if (showCurve) "Cần gạt" else "Đường cong", style = MaterialTheme.typography.labelMedium)
                    }
                }

                ConnectedPillBar(
                    items = eqProfiles.map { it.first },
                    selected = activeEqProfile,
                    label = { it },
                    onSelect = { name ->
                        eqProfiles.firstOrNull { it.first == name }?.let { applyEq(it.second) }
                    },
                    contentPadding = PaddingValues(0.dp),
                    activeContainer = MaterialTheme.colorScheme.secondary,
                    activeContent = MaterialTheme.colorScheme.onSecondary
                )

                CompositionLocalProvider(LocalMotionParent provides eqSlot) {
                    EqualizerSurface(mix, showCurve, activeBand, { activeBand = it }, ::adjustBand)
                }
            }
        }
    }
}

@Composable
private fun RemixSliderCard(
    label: String,
    value: Int,
    range: IntRange,
    display: String,
    topRadius: androidx.compose.ui.unit.Dp,
    bottomRadius: androidx.compose.ui.unit.Dp,
    container: Color,
    accent: Color,
    onChange: (Int) -> Unit
) {
    val state = remember(range) {
        SliderState(value.toFloat(), trackRange = range.first.toFloat()..range.last.toFloat())
    }
    var dragging by remember { mutableStateOf(false) }
    val shown by animateFloatAsState(
        value.toFloat(),
        if (dragging) androidx.compose.animation.core.snap() else MaterialTheme.motionScheme.fastEffectsSpec(),
        label = label
    )
    state.value = shown
    Surface(
        shape = RoundedCornerShape(topRadius, topRadius, bottomRadius, bottomRadius),
        color = container,
        modifier = Modifier.fillMaxWidth()
    ) {
        Column(Modifier.padding(horizontal = 14.dp, vertical = 6.dp)) {
            Row(Modifier.fillMaxWidth(), verticalAlignment = Alignment.CenterVertically) {
                Text(label, fontWeight = FontWeight.Bold, modifier = Modifier.weight(1f))
                Text(display, fontWeight = FontWeight.ExtraBold, color = accent)
            }
            Slider(
                state = state,
                onValueChange = { dragging = true; onChange(it.roundToInt()) },
                onValueChangeFinished = { dragging = false },
                colors = SliderDefaults.colors(
                    thumbColor = accent,
                    activeTrackColor = accent,
                    inactiveTrackColor = accent.copy(alpha = 0.16f)
                ),
                modifier = Modifier.grip(.012f).semantics { contentDescription = label }
            )
        }
    }
}

internal fun bandGain(y: Float, height: Float): Int =
    (12f - 24f * (y / height.coerceAtLeast(1f)).coerceIn(0f, 1f)).roundToInt()
