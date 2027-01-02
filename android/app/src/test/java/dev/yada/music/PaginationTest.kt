package dev.yada.music

import org.junit.Assert.assertEquals
import org.junit.Test

class PaginationTest {
    private fun batch(token: String, vararg ids: String, title: String = "") =
        CatalogPage(listOf(Shelf(title, ids.map { Entry(it, it, video = true) })), more = token)

    @Test fun continuationPreservesHeaderOrderAndSkipsRepeatedSongs() {
        val initial = batch("a", "1", "2", title = "Radio").copy(headerTitle = "Seed")
        val second = initial.append(batch("b", "2", "3", "3"))
        assertEquals("Seed", second.headerTitle)
        assertEquals("Radio", second.shelves.single().title)
        assertEquals(listOf("1", "2", "3"), second.shelves.single().items.map { it.id })
        assertEquals("b", second.more)
    }

    @Test fun continuationStopsOnEmptyDuplicateOrCyclingCursor() {
        val page = batch("a", "1")
        assertEquals("", page.append(batch("b")).more)
        assertEquals("", page.append(batch("b", "1")).more)
        assertEquals("", page.append(batch("a", "2")).more)
        assertEquals("", page.append(batch("b", "2")).append(batch("a", "3")).more)
    }

    @Test fun namedSectionsRemainSeparate() {
        val page = batch("a", "1", title = "Trending")
            .append(batch("b", "2", title = "New"))
        assertEquals(listOf("Trending", "New"), page.shelves.map { it.title })
    }
}
