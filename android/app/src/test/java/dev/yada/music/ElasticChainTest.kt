package dev.yada.music

import org.junit.Assert.*
import org.junit.Test
import kotlin.math.abs

class ElasticChainTest {
    private val chain = ElasticChain(6f)
    private fun body(index: Int, size: Float = 72f) = ElasticChain.Body(index, .2f).also {
        it.measure(size)
        chain.attach(it)
    }

    @Test fun pressingTheMiddleDisplacesBothNeighboursWithoutDrifting() {
        val left = body(0)
        val middle = body(1, 150f)
        val right = body(2)
        chain.press(middle)
        repeat(120) { chain.advance(1f / 60f) }
        assertFalse("Stationary hold shouldn't keep the choreographer active", chain.moving)
        assertTrue(middle.strain > .19f)
        assertTrue(middle.widening > 12f)
        assertEquals(0f, middle.offset, .001f)
        assertTrue(right.offset > 6f)
        assertEquals(-left.offset, right.offset, .001f)
        assertTrue(right.offset + 6.01f >= middle.reach)
        chain.release(middle, false)
        var highest = 0f
        var landing = 0f
        repeat(144) {
            landing = maxOf(landing, chain.advance(1f / 60f))
            highest = maxOf(highest, middle.lift)
        }
        assertTrue(highest in 3f..12f)
        assertTrue("No impulse for the parent support", landing > .3f)
        assertFalse(chain.moving)
        for (b in listOf(left, middle, right)) {
            assertEquals(0f, b.offset, 0f)
            assertEquals(0f, b.pressure, 0f)
            assertEquals(0f, b.lift, 0f)
        }
    }

    @Test fun fastTapIsVisibleButScrollCancellationDoesNotLaunchTheControl() {
        val b = body(0)
        chain.press(b)
        chain.release(b, true)
        chain.advance(.016f)
        assertEquals(0f, b.lift, 0f)
        assertEquals(0f, b.pressure, 0f)
        chain.press(b)
        chain.release(b, false)
        chain.advance(.016f)
        assertTrue(b.pressure > .25f)
        assertTrue(b.lift > 0f)
    }

    @Test fun aGapInTheLazyListNeverTransmitsImpactToAnUnrelatedRow() {
        val a = body(0)
        val c = body(2)
        chain.strike(a, 1f, 100f)
        repeat(60) {
            chain.advance(1f / 60f)
            assertEquals(0f, c.offset, 0f)
            assertEquals(0f, c.lift, 0f)
        }
        chain.detach(a)
        assertEquals(0f, a.pressure, 0f)
    }

    @Test fun collisionTransfersMomentumAndAHeavierMassRecoilsLess() {
        val a = body(0, 48f)
        val b = body(1, 180f)
        a.offset = 5.9f
        chain.strike(a, 0f, 200f)
        chain.advance(.002f)
        assertTrue(a.offset - b.offset <= 6.0001f)
        assertTrue(b.speed > 0f)
        assertTrue(b.speed > a.speed)
        assertTrue(a.mass < b.mass)
        chain.reset()
        chain.strike(a, .8f)
        chain.strike(b, .8f)
        chain.advance(.033f)
        assertTrue(a.lift > b.lift)
    }

    @Test fun refreshRateAndAStalledFrameCannotExplodeTheSimulation() {
        val b = body(0)
        fun sample(hz: Int): Float {
            chain.reset()
            chain.press(b)
            repeat(hz / 10) { chain.advance(1f / hz) }
            return b.pressure
        }
        assertEquals(sample(60), sample(120), .025f)
        repeat(100) {
            chain.drag(b, if (it % 2 == 0) 300f else -300f)
            chain.scroll(-1000f)
            chain.advance(10f)
            assertTrue(abs(b.offset) <= 15f)
            assertTrue(b.speed.isFinite())
        }
        chain.release(b, true)
        repeat(240) { chain.advance(1f / 120f) }
        assertFalse(chain.moving)
    }

    @Test fun backTracksPixelsBeforeResistanceAndIsContinuousAtTheKnee() {
        assertEquals(.003f, backDistance(3f, 1000, .5f), .00001f)
        assertEquals(.59f, backDistance(590f, 1000, .9f), .00001f)
        assertEquals(.60f, backDistance(600f, 1000, 1f), .00001f)
        assertTrue(backDistance(601f, 1000, 1f) in .6009f.. .6011f)
        assertTrue(backDistance(1000f, 1000, 1f) < 1f)
        assertEquals(.37f, backDistance(Float.NaN, 0, .5f), .001f)
    }
}
