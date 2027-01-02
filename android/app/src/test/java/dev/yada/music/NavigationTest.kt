package dev.yada.music

import androidx.compose.animation.core.spring
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.input.nestedscroll.NestedScrollSource
import kotlinx.coroutines.MainScope
import kotlinx.coroutines.cancel
import org.junit.Assert.assertEquals
import org.junit.Assert.assertNull
import org.junit.Test

class NavigationTest {
    @Test fun pageLiftIsReversibleAndMirrorsBothSystemEdges() {
        assertEquals(0f, plateOffset(0f, 1), .0001f)
        var last = 0f
        for (step in 1..100) {
            val fraction = step / 100f
            val x = plateOffset(fraction, 1)
            assertEquals(-x, plateOffset(fraction, -1), .0001f)
            org.junit.Assert.assertTrue(x > last)
            last = x
        }
        org.junit.Assert.assertTrue(last > 1f)
    }

    @Test fun equalizerUsesTheThumbTravelAndClampsAtBothEnds() {
        assertEquals(12, bandGain(-8f, 180f))
        assertEquals(0, bandGain(90f, 180f))
        assertEquals(-12, bandGain(186f, 180f))
    }

    @Test fun previewDoesNotPopAndStaleCommitIsIgnored() {
        val nav = Navigation()
        assertNull(nav.previous)
        nav.tab = 1
        nav.push(SavedPage)
        val origin = nav.screen
        val preview = nav.previous!!
        assertEquals(Screen(1, null, 0), preview)
        assertEquals(origin, nav.screen)
        nav.push(CatalogDetail(Entry("UC1", "Artist"), null))
        nav.back(preview)
        assertEquals(2, nav.depth)
        nav.back(nav.previous!!)
        assertEquals(origin, nav.screen)
        nav.back(preview)
        nav.back(nav.previous!!)
        assertNull(nav.previous)
    }

    @Test fun quickSearchReturnsToTheExactShelfAndKeepsItsState() {
        val nav = Navigation()
        nav.tab = 2
        nav.push(CollectionPage(Group.Liked, "Yêu thích"))
        val origin = nav.screen
        nav.openSearch(true)
        assertEquals(true, nav.retains(origin))
        nav.push(CatalogDetail(Entry("UC1", "Artist"), null))
        nav.back(nav.previous!!)
        assertEquals(3, nav.tab)
        assertEquals(origin, nav.previous)
        nav.back(origin)
        assertEquals(origin, nav.screen)
        nav.openSearch()
        nav.tab = 4
        assertEquals(false, nav.retains(origin))
        assertEquals(Screen(0, null, 0), nav.previous)
    }

    @Test fun fastScrollIsBoundedAndKeepsTheLastPageReachable() {
        assertEquals(0, seekIndex(-.1f, 50))
        assertEquals(0, seekIndex(.8f, 0))
        assertEquals(25, seekIndex(.5f, 50))
        assertEquals(50, seekIndex(1.1f, 50))
    }

    @Test fun verticalDragHandsRemainingDistanceToListAndIgnoresCarousels() {
        val scope = MainScope()
        try {
            val chrome = BrowseChrome(100f, scope, spring())
            val finger = NestedScrollSource.UserInput
            assertEquals(Offset.Zero, chrome.onPreScroll(Offset(120f, -6f), finger))
            assertEquals(Offset.Zero, chrome.onPreScroll(Offset(0f, -80f), NestedScrollSource.SideEffect))
            assertEquals(-25f, chrome.onPreScroll(Offset(0f, -25f), finger).y, .01f)
            assertEquals(.25f, chrome.hidden, .001f)
            assertEquals(-75f, chrome.drag(-150f), .01f)
            assertEquals(0f, chrome.drag(-50f), .01f)
            assertEquals(100f, chrome.drag(250f), .01f)
            assertEquals(0f, chrome.hidden, .001f)
        } finally {
            scope.cancel()
        }
    }

    @Test fun backReturnsThroughShelfToOriginTab() {
        val nav = Navigation()
        val entry = Entry("MPRE1", "Album")
        val shelf = ShelfPage(Shelf("Mới", listOf(entry)), "home:New:0")
        nav.push(shelf)
        nav.push(CatalogDetail(entry, "home:New:0:0"))
        nav.pop()
        assertEquals(shelf, nav.page)
        nav.pop()
        assertNull(nav.page)
        assertEquals(0, nav.tab)
    }

    @Test fun repeatedTapAndTabChangeDoNotLeaveHiddenPages() {
        val nav = Navigation()
        nav.tab = 3
        val artist = CatalogDetail(Entry("UC1", "Artist"), "search:top")
        repeat(2) { nav.push(artist) }
        assertEquals(1, nav.depth)
        nav.pop()
        assertEquals(3, nav.tab)
        nav.push(artist)
        nav.tab = 2
        assertNull(nav.page)
        nav.push(CollectionPage(Group.Liked, "Yêu thích"))
        nav.tab = 2
        assertEquals(0, nav.depth)
    }
}
