package dev.yada.music

import kotlinx.coroutines.sync.Mutex
import kotlinx.coroutines.sync.withLock

/** Share a cache miss across the card, detail page and player. Stripes
 * bound lock storage even during an endless scroll. A cancelled caller
 * releases the stripe and never owns work on behalf of the whole app.
 */
internal class ArtworkLoads {
    private val locks = Array(64) { Mutex() }

    suspend fun <T : Any> load(key: String, cached: () -> T?, read: suspend () -> T?): T? {
        cached()?.let { return it }
        val hash = key.hashCode()
        return locks[(hash xor (hash ushr 16)) and locks.lastIndex].withLock {
            cached() ?: read()
        }
    }
}

// Keep one copy of a cover per URL. A small decoded bitmap may carry its
// original encoded bytes for a later full-screen request. Only choose that
// path when the two together cost less than caching the full bitmap.
internal fun artworkSample(width: Int, height: Int, maxEdge: Int, target: Int, encodedBytes: Int): Int {
    val edge = maxOf(width, height)
    if (minOf(width, height) < 1 || edge > 8192 || maxEdge < 1) return 0
    var full = 1
    while (edge / full > maxEdge) full *= 2
    if (target <= 0) return full
    var preview = full
    val shortest = minOf(width, height)
    while (shortest / (preview * 2) >= target) preview *= 2
    if (preview == full) return full
    val pixels = width * height
    val saved = (pixels / (full * full) - pixels / (preview * preview)) * 4
    return if (encodedBytes in 1 until saved) preview else full
}
