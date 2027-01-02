package dev.yada.music

import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.LazyRow
import androidx.compose.foundation.lazy.rememberLazyListState
import androidx.compose.runtime.*
import androidx.compose.ui.Modifier
import androidx.compose.ui.unit.Dp
import androidx.compose.ui.unit.dp

// There is only one horizontal owner. Each column has a stable key and fixed
// footprint with zero inter-row physics coupling or neighbour oscillation.
@Composable
internal fun TrackShelf(
    count: Int, rows: Int = 3, fraction: Float = if (count > rows) .88f else 1f,
    maxWidth: Dp = 420.dp, padding: Dp = 10.dp, spacing: Dp = 10.dp,
    rowGap: Dp = 3.dp, row: @Composable (Int, Boolean) -> Unit
) {
    val scroll = rememberLazyListState()
    val columns = (count + rows - 1) / rows
    PhysicalControls {
        CompositionLocalProvider(LocalPageSwipe provides true) {
            LazyRow(
                Modifier.fillMaxWidth(),
                state = scroll,
                flingBehavior = rememberShelfFling(scroll),
                contentPadding = PaddingValues(horizontal = padding),
                horizontalArrangement = Arrangement.spacedBy(spacing)
            ) {
                items(columns, key = { it }, contentType = { "tracks" }) { column ->
                    Column(
                        Modifier.widthIn(max = maxWidth).fillParentMaxWidth(fraction),
                        verticalArrangement = Arrangement.spacedBy(rowGap)
                    ) {
                        val start = column * rows
                        val end = minOf(count, start + rows)
                        for (i in start until end) row(i, i + 1 < end)
                    }
                }
            }
        }
    }
}

internal fun Modifier.trackPress(trailingAction: Boolean = true): Modifier =
    touchSurface(.035f, trailingAction)
