package dev.yada.music

import org.junit.Assert.assertEquals
import org.junit.Test

class InteractionRefreshTest {
    @Test fun respectsActualDisplayRatesWithoutForcingA60HzScreen() {
        assertEquals(0f, interactionRate(Float.NaN, true), 0f)
        assertEquals(0f, interactionRate(60.000004f, true), 0f)
        assertEquals(90f, interactionRate(90f, true), 0f)
        assertEquals(119.88f, interactionRate(119.88f, true), 0f)
        assertEquals(120.00001f, interactionRate(120.00001f, true), 0f)
    }

    @Test fun onlyModernWindowsCanVoteForAnIntermediateCadence() {
        assertEquals(144f, interactionRate(144f, false), 0f)
        assertEquals(120f, interactionRate(144f, true), 0f)
    }
}
