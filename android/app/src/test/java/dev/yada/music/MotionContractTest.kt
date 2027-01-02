package dev.yada.music

import androidx.compose.animation.core.spring
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.geometry.Rect
import androidx.compose.ui.geometry.lerp
import androidx.compose.ui.input.nestedscroll.NestedScrollSource
import kotlinx.coroutines.MainScope
import kotlinx.coroutines.cancel
import org.junit.Assert.*
import org.junit.Test

class MotionContractTest {
    @Test fun stationaryAndDisplacedNeighboursDoNotInvalidateTheContactShader() {
        val scope = MainScope()
        try {
            val group = MotionGroup(true, 4f, 2.625f, 1f, scope, null)
            val body = ElasticChain.Body(0, .18f)
            val node = MotionNode(group, body)
            group.touch()
            node.publish(1)
            assertEquals(0, node.observeTransform())
            body.offset = 2f
            node.publish(2)
            assertEquals(2, node.observeTransform())
            assertEquals(0, node.observeLight())
            assertTrue(node.lifted)
            node.hasTouch = true
            node.finger = Offset(30f, 25f)
            body.pressure = .85f
            node.publish(3)
            assertEquals(3, node.observeLight())
            body.reset()
            node.publish(4)
            assertFalse(node.lifted)
            assertEquals(Offset.Zero, node.finger)
            assertEquals(4, node.observeLight())
            node.publish(5)
            assertEquals(4, node.observeTransform())
            assertEquals(4, node.observeLight())
        } finally { scope.cancel() }
    }

    @Test fun transportAlwaysOpensBelowTheMovingArtistWithoutLeavingTheViewport() {
        val mini = Rect(63f, 756f, 238f, 792f)
        val hero = Rect(22f, 620f, 280f, 646f)
        val smallArt = Rect(14f, 734f, 54f, 774f)
        val fullArt = Rect(0f, 141f, 390f, 531f)
        for (step in 0..200) {
            val t = step / 200f
            val artist = lerp(mini, hero, t).translate(titleClearance(mini, hero, smallArt, fullArt, t, 4f))
            for (height in listOf(96f, 220f, 340f)) {
                val scale = transportScale(artist.bottom - hero.bottom, height)
                val safeBottom = hero.bottom + height
                val railTop = safeBottom - height * scale
                assertTrue(scale in 0f..1f)
                assertTrue(railTop <= safeBottom)
                assertTrue(scale == 0f || railTop >= artist.bottom - .001f)
                if (step == 200) assertEquals(1f, scale, 0f)
            }
        }
    }

    @Test fun titleAvoidsTheCoverAlongTheEntirePathInBothDirections() {
        val miniArt = Rect(14f, 734f, 54f, 774f)
        val heroArt = Rect(0f, 141f, 390f, 531f)
        val small = Rect(63f, 735f, 285f, 774f)
        val large = Rect(21f, 574f, 325f, 624f)
        for (i in 0..100) {
            val t = i / 100f
            val offset = titleClearance(small, large, miniArt, heroArt, t, 4f)
            val reversed = titleClearance(large, small, heroArt, miniArt, 1f - t, 4f)
            val text = lerp(small, large, t).translate(offset)
            val art = lerp(miniArt, heroArt, t)
            assertFalse("Title and cover overlap at $i", text.overlaps(art))
            assertEquals(offset.x, reversed.x, .001f)
            assertEquals(offset.y, reversed.y, .001f)
            if (i == 0 || i == 100) assertEquals(Offset.Zero, offset)
        }
    }

    @Test fun queuePreviewIsAPermutationAndHandlesDuplicateTracksBySlot() {
        for (size in 1..18) {
            val initial = (0 until size).toList()
            for (from in initial) for (to in initial) {
                val expected = initial.toMutableList()
                expected.add(to, expected.removeAt(from))
                assertEquals(expected, initial.map { queueIndex(it, from, to) })
            }
        }
        assertEquals(4, queueIndex(4, -1, -1))
    }

    @Test fun drawerTravelUsesMeasuredHeaderAndNoHeaderNeverTakesListMotion() {
        val scope = MainScope()
        try {
            val chrome = BrowseChrome(64f, scope, spring())
            chrome.measureHeader(124)
            assertEquals(-62f, chrome.drag(-62f), .001f)
            assertEquals(.5f, chrome.hidden, .001f)
            val studio = BrowseChrome(64f, scope, spring(), hasHeader = false)
            assertEquals(Offset.Zero, studio.onPreScroll(Offset(0f, -32f), NestedScrollSource.UserInput))
            assertEquals(.5f, studio.hidden, .001f)
        } finally { scope.cancel() }
    }

    @Test fun compactControlsAreContinuousWithNoAnimatedVisibilityThreshold() {
        var last = 0f
        for (i in 0..100) {
            val f = compactProgress(i / 100f)
            assertTrue(f >= last && f - last < .02f)
            last = f
        }
        assertEquals(1f, last, 0f)
        assertEquals(0f, compactProgress(-1f), 0f)
    }

    @Test fun playerReversesTheSamePathWithoutSnappingToAnEndpoint() {
        val state = Expansion(false)
        state.mini = Rect(12f, 712f, 52f, 752f)
        state.hero = Rect(0f, 138f, 392f, 530f)
        state.viewport = 840f
        state.fraction = .22f
        state.begin()
        state.drag(-199f)
        assertEquals(.72f, state.fraction, .0001f)
        state.drag(199f)
        assertEquals(.22f, state.fraction, .0001f)
        state.drag(9900f)
        assertEquals(0f, state.fraction, 0f)
    }
}
