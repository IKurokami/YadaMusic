package dev.yada.music

import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.geometry.Rect
import androidx.compose.ui.geometry.lerp
import org.junit.Assert.*
import org.junit.Test

class FlightWindowTest {
    private val window = Rect(14f, 52f, 382f, 779f)
    private fun endpoint(full: Rect) = flightAnchor(full, full, window)!!

    @Test fun fullyOffscreenAndInvalidItemsNeverAcquireAFlight() {
        listOf(Rect(382f, 51f, 550f, 244f), Rect(13f, 779f, 142f, 907f),
            Rect(-19f, 30f, 12f, 129f), Rect(10f, -25f, 370f, 52f), Rect.Zero,
            Rect(0f, 0f, Float.NaN, 480f)).forEach {
            assertNull(flightAnchor(it, it, window))
        }
        assertNull(flightAnchor(window, Rect.Zero, window))
        assertNull(flightAnchor(window, window, Rect.Zero))
    }

    @Test fun croppedShelvesPreserveTheirActualFirstAndLastPixelsInEitherDirection() {
        val from = flightAnchor(Rect(-18f, 6f, 98f, 145f), Rect(-18f, 75f, 90f, 145f), window)!!
        val to = endpoint(Rect(340f, 735f, 510f, 854f))
        assertEquals(Rect(14f, 75f, 90f, 145f), from.visible)
        assertEquals(Rect(340f, 735f, 382f, 779f), to.visible)
        for (i in 0..120) {
            val t = i / 120f
            val path = flightFrame(from, to, t, window, Offset.Zero)!!.visible
            val reverse = flightFrame(to, from, 1f - t, window, Offset.Zero)!!.visible
            assertTrue(window.intersect(path) == path)
            assertEquals(path.left, reverse.left, .001f)
            assertEquals(path.bottom, reverse.bottom, .001f)
            if (i == 0) assertEquals(from.visible, path)
            if (i == 120) assertEquals(to.visible, path)
        }
    }

    @Test fun veryLongTitlesTakeTheCornerEarlyAndStayInTheWindow() {
        val artFrom = Rect(16f, 699f, 58f, 741f)
        val artTo = Rect(16f, 80f, 368f, 432f)
        val first = endpoint(Rect(62f, 703f, 359f, 731f))
        val last = endpoint(Rect(20f, 473f, 365f, 520f))
        for (i in 0..400) {
            val t = i / 400f
            val detour = titleClearance(first.full, last.full, artFrom, artTo, t, 4f, window.right)
            val label = flightFrame(first, last, t, window, detour)!!.visible
            assertTrue(label.right <= window.right && label.left >= window.left)
            assertFalse("overlap at $i", label.overlaps(lerp(artFrom, artTo, t)))
        }
    }

    @Test fun windowResizeClampsEveryDetourAndKeepsItsSize() {
        val a = endpoint(Rect(90f, 202f, 175f, 270f))
        val b = endpoint(Rect(170f, 294f, 311f, 342f))
        val small = Rect(112f, 240f, 300f, 365f)
        for (i in 0..80) for (x in listOf(-400f, 0f, 400f)) for (y in listOf(-250f, 0f, 250f)) {
            val t = i / 80f
            val frame = flightFrame(a, b, t, small, Offset(x,y))!!
            val desired = lerp(a.visible, b.visible, t)
            assertEquals(frame.visible, frame.visible.intersect(small))
            assertEquals(desired.width, frame.visible.width, .001f)
            assertEquals(desired.height, frame.visible.height, .001f)
        }
        assertNull(flightFrame(a, b, Float.NaN, window, Offset.Zero))
        assertNull(flightFrame(a, b, .4f, window, Offset.Unspecified))
    }

    @Test fun rowCaptionIsInvisibleWhileTitleCrossesItOnTheReturnTrip() {
        assertEquals(1f, companionOpacity(0f), .001f)
        assertEquals(0f, companionOpacity(.10f), .001f)
        var previous = 1f
        for (i in 0..100) {
            val opacity = companionOpacity(i / 100f)
            assertTrue(opacity in 0f..previous)
            previous = opacity
        }
    }

    @Test fun continuousShearTracksReversalsAndStopsAtRest() {
        val right = contactShear(Offset.Zero, Offset(71f, 0f), 18f)
        val reverse = contactShear(right, Offset(-95f, 0f), 18f)
        assertTrue(right.x in .01f..1f && reverse.x in -1f..-.01f)
        var rest = reverse
        repeat(20) { rest = contactShear(rest, Offset.Zero, 18f) }
        assertTrue(rest.getDistance() < .001f)
    }
}
