package dev.yada.music

import androidx.compose.ui.geometry.Rect
import org.junit.Assert.*
import org.junit.Test
import kotlin.math.abs

class MotionBoundsTest {
    @Test fun outerCornersFitAfterTiltingAndRotatingAtAllFourEdges() {
        for (angle in -4..4) for (side in -1..1) for (top in -1..1) {
            val w = 108f
            val h = 48f
            val box = motionFootprint(w + 16f, h * 1.085f, angle.toFloat(), top * 3f, side * 3f, 216f)
            assertTrue(box.width >= w && box.height >= h)
            val dx = boundedTranslation(-15f, 0f, 120f, (box.width - w) * .5f)
            val dy = boundedTranslation(-15f, 0f, 120f, (box.height - h) * .5f)
            for (cornerX in listOf(-1f, 1f)) for (cornerY in listOf(-1f, 1f)) {
                val x = cornerX * (w + 16f) * .5f
                val y = cornerY * h * 1.085f * .5f
                val a = angle * .017453293f
                val u = x * kotlin.math.cos(a) - y * kotlin.math.sin(a)
                val v = x * kotlin.math.sin(a) + y * kotlin.math.cos(a)
                val rx = top * .05235988f
                val ry = side * .05235988f
                val z = v * kotlin.math.sin(rx)
                val projection = 216f / (216f - z * kotlin.math.cos(ry) + u * kotlin.math.sin(ry))
                val right = (u * kotlin.math.cos(ry) + z * kotlin.math.sin(ry)) * projection
                val down = v * kotlin.math.cos(rx) * projection
                assertTrue(abs(right) <= w * .5f + dx + .001f)
                assertTrue(abs(down) <= h * .5f + dy + .001f)
            }
        }
    }

    @Test fun rawTouchAndPredictiveBackShareTheSameOriginOnEitherSide() {
        for (sign in listOf(-1f, 1f)) {
            val state = Expansion(true)
            state.back.offset = sign * .125f
            val before = state.fraction
            assertEquals(.875f, before, 0f)
            state.followBack(.125f)
            assertEquals(before, state.fraction, 0f)
            state.followBack(.56f)
            assertEquals(.44f, state.fraction, .0001f)
            state.followBack(.03f)
            state.endBack()
            assertEquals(.97f, state.fraction, .0001f)
            assertFalse(state.dragging)
            assertEquals(0f, state.back.offset, 0f)
        }
    }

    @Test fun centredControlUsesTheFullPhysicalImpulse() {
        assertEquals(-12f, boundedTranslation(-12f, 34f, 34f, 8f), 0f)
        assertEquals(15f, boundedTranslation(15f, 34f, 34f, 8f), 0f)
        assertEquals(0f, boundedTranslation(0f, 0f, 0f, 0f), 0f)
    }

    @Test fun everyEdgeContainsTheExpandedFootprint() {
        for (travel in -15..15) for (margin in 0..24) for (growth in 0..12) {
            val left = boundedTranslation(travel.toFloat(), margin.toFloat(), 80f, growth.toFloat())
            val right = boundedTranslation(-travel.toFloat(), 80f, margin.toFloat(), growth.toFloat())
            assertTrue("top/left edge", margin + left - growth >= 0f)
            assertTrue("bottom/right edge", margin - right - growth >= 0f)
            assertEquals(left, -right, .001f)
        }
    }

    @Test fun noAbruptResizeAtTouchOrRelease() {
        val chain = ElasticChain(3f)
        val b = ElasticChain.Body(0, .23f)
        b.measure(74f)
        chain.attach(b)
        chain.press(b)
        var old = 0f
        repeat(160) { frame ->
            if (frame == 40) chain.release(b, false)
            chain.advance(1f / 120f)
            val bulge = (b.widening * .5f).coerceAtLeast(0f)
            val shift = boundedTranslation(-b.lift, 4f, 40f, bulge)
            assertTrue(abs(shift - old) < 3f)
            assertTrue(4f + shift - bulge >= -.001f)
            old = shift
        }
        assertEquals(0f, old, .01f)
    }

    @Test fun delayedFirstMeasurePreservesFingerTravelAndReversalAtEdges() {
        val expansion = Expansion(false)
        expansion.viewport = 900f
        expansion.mini = Rect(8f, 768f, 50f, 810f)
        expansion.begin()
        expansion.drag(-54f)
        expansion.drag(-26f)
        assertEquals(0f, expansion.fraction, 0f)
        expansion.heroMeasured(Rect(0f, 189f, 400f, 589f))
        assertEquals(.2f, expansion.fraction, .00001f)
        expansion.drag(-600f)
        assertEquals(1f, expansion.fraction, 0f)
        expansion.drag(20f)
        assertEquals(.95f, expansion.fraction, .00001f)
    }

    @Test fun scrubberAndEqualizerShareExactDrawAndTouchRanges() {
        assertEquals(0f, railFraction(6f, 412f, 6f, false), 0f)
        assertEquals(.5f, railFraction(206f, 412f, 6f, false), .0001f)
        assertEquals(1f, railFraction(406f, 412f, 6f, false), 0f)
        assertEquals(1f, railFraction(-1f, 412f, 6f, true), 0f)
        assertEquals(0f, railFraction(420f, 412f, 6f, true), 0f)
        assertTrue(railFraction(10f, 0f, 6f, true).isFinite())
        for (i in 0 until 10) {
            val centre = 16f + 32f * i
            assertEquals(i, equalizerColumn(centre, 320f, false))
            assertEquals(9 - i, equalizerColumn(centre, 320f, true))
        }
    }
}
