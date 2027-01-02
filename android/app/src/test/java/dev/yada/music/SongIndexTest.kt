package dev.yada.music

import org.junit.Assert.*
import org.junit.Test

class SongIndexTest {
    @Test fun titleLookupReusesRowsAndKeepsTheOriginalPlaybackOrder() {
        val first = Song("a", "One", "Z", "B", 2000)
        val third = Song("c", "Three", "K", "B", 7000)
        val index = SongIndex(listOf(first, Song("b", "Two", "Z", "A", 3000), third,
            Song("d", "Four", "K", "", 1500)))
        assertEquals(listOf("A", "B"), index.albumPages.map { it.title })
        assertEquals(listOf("K", "Z"), index.artistPages.map { it.title })
        assertEquals(listOf(first, third), index.album("B"))
        assertSame(index.album("B"), index.album("B"))
        assertSame(first, index.artist("Z").first())
        assertSame(third, index.byId["c"])
        assertTrue(index.album("Deleted album").isEmpty())
        assertTrue(index.artist("Deleted artist").isEmpty())
    }
}
