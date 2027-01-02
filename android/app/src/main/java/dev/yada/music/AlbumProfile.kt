@file:OptIn(ExperimentalFoundationApi::class, ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import androidx.compose.animation.animateColorAsState
import androidx.compose.foundation.*
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.LazyListState
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.automirrored.rounded.KeyboardArrowRight
import androidx.compose.material.icons.rounded.MoreHoriz
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.draw.drawWithCache
import androidx.compose.ui.draw.shadow
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.graphics.Brush
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.ui.graphics.lerp
import androidx.compose.ui.platform.LocalDensity
import androidx.compose.ui.platform.LocalWindowInfo
import androidx.compose.ui.semantics.heading
import androidx.compose.ui.semantics.semantics
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextAlign
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp

private val releaseYear = Regex("""\b(?:19|20)[0-9]{2}\b""")

internal fun albumInfo(credits: String, count: Int, duration: Long): String =
    collectionInfo(count, if (count > 0) duration else 0L, releaseYear.find(credits)?.value.orEmpty())

@Composable
internal fun AlbumHeader(
    title: String, key: String?, artist: String, facts: String, accent: Color,
    scroll: LazyListState, play: (() -> Unit)?, shuffle: () -> Unit,
    openArtist: (() -> Unit)?, art: @Composable (Modifier) -> Unit
) {
    val colors = MaterialTheme.colorScheme
    val surface = colors.surface
    val tone by animateColorAsState(lerp(surface, accent, .42f),
        MaterialTheme.motionScheme.defaultEffectsSpec(), label = "Sleeve light")
    val screen = LocalWindowInfo.current.containerSize
    val cap = with(LocalDensity.current) { (screen.height.toDp() * .295f).coerceIn(148.dp, 274.dp) }
    BoxWithConstraints(Modifier.fillMaxWidth()) {
        val side = minOf(cap, maxWidth * .605f)
        Spacer(Modifier.matchParentSize().drawWithCache {
            val reflection = Brush.radialGradient(listOf(tone, surface),
                center = Offset(size.width * .49f, size.height * .2f), radius = size.height * .78f)
            onDrawBehind { drawRect(reflection) }
        })
        Column(Modifier.fillMaxWidth().windowInsetsPadding(WindowInsets.safeDrawing.only(WindowInsetsSides.Top))
            .padding(top = if (maxWidth - side < 212.dp) 54.dp else 14.dp, bottom = 10.dp),
            horizontalAlignment = Alignment.CenterHorizontally) {
            val corners = RoundedCornerShape(16.dp)
            // The sleeve recedes toward its optical centre as the track list
            // moves up. The title, artist link and play targets keep their size.
            art(Modifier.size(side).graphicsLayer {
                val distance = if (scroll.firstVisibleItemIndex > 0) 1f else
                    (scroll.firstVisibleItemScrollOffset / size.height.coerceAtLeast(1f)).coerceIn(0f, 1f)
                scaleX = 1f - distance * .13f
                scaleY = scaleX
                translationY = size.height * distance * .052f
            }.shadow(12.dp, corners, clip = false))
            Text(title, Modifier.padding(start = 16.dp, end = 16.dp, top = 16.dp)
                .semantics { heading() }.then(if (key == null) Modifier else Modifier.sharedTitle(key)),
                style = MaterialTheme.typography.headlineSmall.copy(letterSpacing = (-.65).sp),
                fontWeight = FontWeight.ExtraBold, textAlign = TextAlign.Center, maxLines = 3,
                overflow = TextOverflow.Ellipsis)
            Column(Modifier.titleCompanion(key), horizontalAlignment = Alignment.CenterHorizontally) {
                if (artist.isNotBlank()) {
                    val link = if (openArtist == null) Modifier.padding(vertical = 5.dp)
                        else Modifier.pressMotion(.085f).clip(RoundedCornerShape(16.dp))
                            .clickable(onClickLabel = "Xem nghệ sĩ", onClick = openArtist)
                            .heightIn(min = 40.dp)
                    Row(link.padding(horizontal = 16.dp), verticalAlignment = Alignment.CenterVertically) {
                        Text(artist, Modifier.weight(1f, fill = false), style = MaterialTheme.typography.titleLarge.copy(
                            fontSize = 20.sp, lineHeight = 23.sp), maxLines = 2, overflow = TextOverflow.Ellipsis,
                            color = if (openArtist == null) colors.onSurface else colors.primary,
                            textAlign = TextAlign.Center)
                        if (openArtist != null) Icon(Icons.AutoMirrored.Rounded.KeyboardArrowRight, null,
                            Modifier.size(21.dp), tint = colors.primary)
                    }
                }
                if (facts.isNotBlank()) Text(facts, Modifier.padding(horizontal = 16.dp),
                    style = MaterialTheme.typography.bodySmall, color = colors.onSurfaceVariant,
                    textAlign = TextAlign.Center)
            }
            if (play != null) ReleaseActions(play, shuffle, album = true)
        }
    }
}

@Composable
internal fun AlbumTrack(
    number: Int, title: String, duration: Long, current: Boolean, playing: Boolean,
    play: () -> Unit, more: () -> Unit
) {
    val colors = MaterialTheme.colorScheme
    Box(Modifier.fillMaxWidth().padding(start = 9.dp, end = 7.dp)) {
        Row(Modifier.fillMaxWidth().rowPull(this, more).trackPress()
            .drawWithCache {
                val x = 42.dp.toPx()
                onDrawBehind { drawLine(colors.outlineVariant.copy(.78f), Offset(x, 0f), Offset(size.width, 0f), 1f) }
            }.combinedClickable(
                interactionSource = null,
                indication = null,
                onClick = play,
                onLongClick = more
            )
            .heightIn(min = 52.dp), verticalAlignment = Alignment.CenterVertically) {
            Box(Modifier.width(42.dp), Alignment.Center) {
                if (current) PlayingBars(playing)
                else Text(number.toString(), color = colors.onSurfaceVariant, style = MaterialTheme.typography.bodyMedium)
            }
            Text(title, Modifier.weight(1f).padding(top = 8.dp, bottom = 8.dp, end = 8.dp),
                color = if (current) colors.primary else colors.onSurface,
                style = MaterialTheme.typography.titleMedium, fontWeight = if (current) FontWeight.Bold else FontWeight.Medium,
                maxLines = 2, overflow = TextOverflow.Ellipsis)
            if (duration > 0) Text(time(duration), style = MaterialTheme.typography.labelMedium,
                color = colors.onSurfaceVariant)
            Action(Icons.Rounded.MoreHoriz, "Tùy chọn $title", click = more)
        }
    }
}

