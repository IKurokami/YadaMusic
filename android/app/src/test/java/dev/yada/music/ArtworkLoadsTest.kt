package dev.yada.music

import kotlinx.coroutines.*
import org.junit.Assert.*
import org.junit.Test

class ArtworkLoadsTest {
    @Test fun rowImagesAreSampledWithoutUpscalingTheShortSide() {
        assertEquals(4, artworkSample(512, 512, 448, 126, 15_000))
        assertEquals(2, artworkSample(512, 512, 448, 0, 15_000))
        assertEquals(2, artworkSample(640, 360, 640, 126, 11_000))
        assertEquals(1, artworkSample(640, 215, 640, 126, 11_000))
        assertEquals(1, artworkSample(240, 240, 448, 126, 11_000))
    }

    @Test fun keepingEncodedArtNeverRaisesTheMemoryBudget() {
        assertEquals(2, artworkSample(512, 512, 448, 126, 260_000))
        assertEquals(0, artworkSample(0, 0, 448, 126, 42))
        assertEquals(0, artworkSample(8400, 1200, 448, 126, 42))
        for (edge in listOf(96, 128, 260, 384, 512, 600, 800, 1024, 4096)) {
            for (bytes in listOf(2800, 65000, 540000)) {
                val full = artworkSample(edge, edge, 448, 0, bytes)
                val row = artworkSample(edge, edge, 448, 126, bytes)
                assertTrue(row >= full)
                if (row > full) {
                    assertTrue(edge / row >= 126)
                    assertTrue(4 * (edge / row) * (edge / row) + bytes < 4 * (edge / full) * (edge / full))
                }
            }
        }
    }

    @Test fun sameCoverGetsDecodedOnceEvenWhenTwoPagesAndPlayerAsk() = runBlocking {
        var image: Any? = null
        var calls = 0
        val loads = ArtworkLoads()
        val results = List(12) {
            async {
                loads.load("art", { image }) {
                    calls++
                    yield()
                    Any().also { image = it }
                }
            }
        }.awaitAll()
        assertEquals(1, calls)
        assertNotNull(image)
        results.forEach { assertSame(image, it) }
    }

    @Test fun cancelledImageDoesNotStrandNextRequest() = runBlocking {
        val loads = ArtworkLoads()
        val first = launch(start = CoroutineStart.UNDISPATCHED) {
            loads.load<String>("cover", { null }) { awaitCancellation() }
        }
        first.cancelAndJoin()
        val second = withTimeout(1_000L) { loads.load("cover", { null }) { "done" } }
        assertEquals("done", second)
    }
}
