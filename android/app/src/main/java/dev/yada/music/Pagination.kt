package dev.yada.music

import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.LazyListScope
import androidx.compose.foundation.lazy.LazyListState
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.unit.dp
import kotlinx.coroutines.CancellationException
import kotlinx.coroutines.flow.first

// A continuation may carry new sections or just a nameless continuation of
// the last section. Never re-use a cursor or erase the original album header.
internal fun CatalogPage.append(next: CatalogPage): CatalogPage {
    val merged = shelves.toMutableList()
    val existing = HashSet<String>(shelves.sumOf { it.items.size } * 4 / 3 + 1)
    for (shelf in shelves) for (item in shelf.items) existing.add(item.key)
    var added = false
    for (section in next.shelves) {
        val fresh = section.items.filter { existing.add(it.key) }
        if (fresh.isEmpty()) continue
        added = true
        val index = if (section.title.isBlank()) merged.lastIndex
            else merged.indexOfLast { it.title == section.title }
        if (index < 0) merged.add(section.copy(items = fresh))
        else merged[index] = merged[index].copy(items = merged[index].items + fresh)
    }
    val consumed = usedCursors + more
    return copy(
        shelves = merged,
        more = next.more.takeIf { added && it !in consumed }.orEmpty(),
        headerTitle = headerTitle.ifBlank { next.headerTitle },
        headerSub = headerSub.ifBlank { next.headerSub },
        headerArt = headerArt.ifBlank { next.headerArt },
        usedCursors = consumed
    )
}

@Stable
internal class NextPage {
    var loading by mutableStateOf(false)
    var failed by mutableStateOf(false)
    var retry by mutableIntStateOf(0)
}

@Composable
internal fun rememberNextPage(
    discovery: Discovery, request: Request, page: CatalogPage?, list: LazyListState,
    enabled: Boolean = true, onLoaded: (CatalogPage) -> Unit
): NextPage {
    val state = remember(request, page?.more) { NextPage() }
    val accept by rememberUpdatedState(onLoaded)
    LaunchedEffect(state, enabled, list, state.retry) {
        if (!enabled || page == null || page.more.isBlank()) return@LaunchedEffect
        state.failed = false
        // Wait for this page's layout, not the previous frame's item count.
        withFrameNanos { }
        snapshotFlow {
            val info = list.layoutInfo
            val last = info.visibleItemsInfo.lastOrNull()?.index ?: -1
            last >= 0 && last >= info.totalItemsCount - 4
        }.first { it }
        state.loading = true
        try {
            accept(discovery.load(request, page, refresh = state.retry > 0))
        } catch (e: CancellationException) {
            throw e
        } catch (_: Exception) {
            state.failed = true
        } finally {
            state.loading = false
        }
    }
    return state
}

internal fun LazyListScope.pageIndicator(next: NextPage) {
    if (!next.loading && !next.failed) return
    item(key = "continuation") {
        Row(Modifier.fillMaxWidth().heightIn(min = 48.dp), horizontalArrangement = Arrangement.Center,
            verticalAlignment = Alignment.CenterVertically) {
            if (next.failed) {
                Text("Chưa tải được phần tiếp theo.", style = MaterialTheme.typography.bodySmall)
                TextButton({ next.retry++ }) { Text("Thử lại") }
            } else {
                CircularProgressIndicator(Modifier.size(24.dp), strokeWidth = 3.dp)
            }
        }
    }
}
