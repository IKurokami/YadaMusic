package dev.yada.music

import org.junit.Assert.*
import org.junit.Test
import kotlin.math.abs

class MomentumTest {
    @Test fun smallMemoryBudgetDoesNotCapTouchRate() {
        assertTrue(needsLightLayers(true, 384, 8192))
        assertTrue(needsLightLayers(false, 192, 8192))
        assertTrue(needsLightLayers(false, 256, 3900))
        assertFalse(needsLightLayers(false, 384, 7680))
        assertEquals(120f, interactionRate(120f, true), 0f)
        assertTrue(MotionBudget(true).coverBytes < MotionBudget(false).coverBytes)
    }

    @Test fun trackTimeHandlesShortAndLongDurations() {
        assertEquals("0:03", time(3_990))
        assertEquals("3:40", time(220_000))
        assertEquals("61:02", time(3_662_000))
    }

    @Test fun dragSettlesAtNearestColumnWhenFingerStops() {
        assertEquals(-36f, coastDistance(36f, 280f, 50f, 12f), 0f)
        assertEquals(60f, coastDistance(220f, 280f, -10f, -3f), 0f)
    }

    @Test fun fastThrowCanCrossSeveralColumnsInEitherDirection() {
        assertEquals(250f, coastDistance(30f, 280f, 660f, 80f), 0f)
        assertEquals(1090f, coastDistance(30f, 280f, 3600f, 1100f), 0f)
        assertEquals(-1090f, coastDistance(250f, 280f, -3600f, -1100f), 0f)
        assertTrue(coastDistance(260f, 280f, -580f, -36f) < 0f)
        assertTrue(coastDistance(0f, 280f, -570f, -80f) < 0f)
    }

    @Test fun everyFastFlickFollowsOnePathWithoutReversingOrCorrectingAtTheEnd() {
        for (sign in listOf(-1f, 1f)) for (density in listOf(1f, 2.625f, 4f)) {
            val pitch = 330f * density
            for (offset in listOf(0f, 30f, 155f, 310f)) for (speed in listOf(300f, 975f, 2520f, 4540f)) {
                val velocity = sign * speed * density
                val goal = coastDistance(offset * density, pitch, velocity / density, velocity / 2.436f)
                val glide = ShelfGlide(goal, pitch, velocity)
                assertEquals(0f, glide.position(0f), .001f)
                assertEquals(velocity, glide.speed(0f), .005f * abs(velocity))
                assertTrue(glide.durationMillis in 1..1280)
                for (hz in listOf(60, 90, 120, 144)) {
                    var previous = 0f
                    for (i in 1..(glide.durationMillis * hz / 1000 + 1)) {
                        val t = (i * 1000f / (hz * glide.durationMillis)).coerceAtMost(1f)
                        val current = glide.position(t)
                        assertTrue(sign * (current - previous) >= -.001f)
                        assertTrue(sign * glide.speed(t) >= -.001f)
                        previous = current
                    }
                    assertEquals(goal, previous, .001f)
                }
                assertEquals(0f, glide.speed(1f), .001f)
            }
        }
    }

    @Test fun projectionIsDensityIndependentAndRejectsInvalidLayouts() {
        val normal = coastDistance(36f, 290f, 1760f, 532f)
        assertEquals(3f * normal, coastDistance(108f, 870f, 1760f, 1596f), .1f)
        assertEquals(0f, coastDistance(1f, 0f, 1760f, 592f), 0f)
        assertEquals(0f, coastDistance(1f, 12f, Float.NaN, 592f), 0f)
    }
}
