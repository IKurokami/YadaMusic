package dev.yada.music

import androidx.compose.foundation.Canvas
import androidx.compose.foundation.background
import androidx.compose.foundation.combinedClickable
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.pager.HorizontalPager
import androidx.compose.foundation.pager.PageSize
import androidx.compose.foundation.pager.rememberPagerState
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.rounded.PlayArrow
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.geometry.CornerRadius
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.geometry.Size
import androidx.compose.ui.graphics.Brush
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.dp
import kotlin.math.abs

@Composable
internal fun SpotlightDeck(model: PlayerModel, entries: List<Entry>, source: String) {
    val pager = rememberPagerState { entries.size }
    BoxWithConstraints(Modifier.fillMaxWidth()) {
        val width = (maxWidth - if (entries.size > 1) 54.dp else 20.dp).coerceIn(1.dp, 414.dp)
        val height = (width * .54f).coerceIn(154.dp, 200.dp)
        HorizontalPager(pager, Modifier.fillMaxWidth().height(height), pageSize = PageSize.Fixed(width),
            flingBehavior = momentumPager(pager, 6),
            pageSpacing = 9.dp, contentPadding = PaddingValues(start = 10.dp, end = (maxWidth - width - 10.dp).coerceAtLeast(0.dp))) { i ->
            val entry = entries[i]
            val art = "$source:$i"
            val shape = RoundedCornerShape(26.dp)
            val distance = { pager.getOffsetDistanceInPages(i).coerceIn(-1f, 1f) }
            // The picture travels more slowly than its frame, including on a reversed drag.
            Box(Modifier.fillMaxSize().grip(.038f, follow = false).pageCurl(distance).graphicsLayer {
                scaleY = 1f - .1f * abs(distance())
                rotationY = -6f * distance()
                cameraDistance = 18f * density
            }.clip(shape).background(MaterialTheme.colorScheme.surfaceContainerHighest)
                .combinedClickable(
                    interactionSource = remember { androidx.compose.foundation.interaction.MutableInteractionSource() },
                    indication = null,
                    onClick = { model.selectEntry(entries, i, art) },
                    onLongClick = { model.discover.selected = entry }
                )) {
                EntryArtwork(entry, Modifier.matchParentSize().sharedArt(art).graphicsLayer {
                    scaleX = 1.14f
                    scaleY = scaleX
                    translationX = -size.width * .064f * distance()
                })
                Spacer(Modifier.matchParentSize().background(Brush.verticalGradient(
                    .08f to Color.Transparent, .52f to Color.Black.copy(.60f), 1f to Color.Black.copy(.92f))))
                Row(Modifier.align(Alignment.BottomStart).fillMaxWidth().padding(15.dp)
                    .graphicsLayer { translationX = 14.dp.toPx() * distance() },
                    verticalAlignment = Alignment.CenterVertically,
                    horizontalArrangement = Arrangement.spacedBy(10.dp)) {
                    Column(Modifier.weight(1f)) {
                        Text(entry.name, modifier = if (entry.video) Modifier else Modifier.sharedTitle("entry:$art"),
                            color = Color.White, style = MaterialTheme.typography.titleMedium, fontWeight = FontWeight.Bold,
                            maxLines = 2, overflow = TextOverflow.Ellipsis)
                        if (entry.sub.isNotBlank()) Text(entry.sub, color = Color.White.copy(.88f),
                            style = MaterialTheme.typography.bodyMedium, maxLines = 1, overflow = TextOverflow.Ellipsis)
                    }
                    if (entry.video) Box(Modifier.size(46.dp).background(Color.White, CircleShape), Alignment.Center) {
                        if (model.current?.videoId == entry.id && model.playing) PlayingBars(true, Modifier.size(22.dp), Color.Black)
                        else Icon(Icons.Rounded.PlayArrow, null, Modifier.size(30.dp), tint = Color.Black)
                    }
                }
            }
        }
        if (entries.size > 1) Canvas(Modifier.align(Alignment.BottomCenter).padding(bottom = 6.dp)
            .width(64.dp).height(3.dp)) {
            val position = (pager.currentPage + pager.currentPageOffsetFraction) / entries.lastIndex.coerceAtLeast(1)
            val thumb = size.width / entries.size.coerceAtMost(6)
            drawRoundRect(Color.White.copy(.35f), cornerRadius = CornerRadius(size.height))
            drawRoundRect(Color.White, Offset(position * (size.width - thumb), 0f), Size(thumb, size.height),
                CornerRadius(size.height))
        }
    }
}
