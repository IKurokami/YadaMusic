package dev.yada.music

import android.os.Build
import android.os.SystemClock
import android.view.Window
import androidx.compose.runtime.staticCompositionLocalOf
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.input.nestedscroll.NestedScrollConnection
import androidx.compose.ui.input.nestedscroll.NestedScrollSource

internal val LocalInteractionRefresh = staticCompositionLocalOf<InteractionRefresh?> { null }

// Request only a refresh rate, never a resolution switch. Keep a 119.88 Hz
// mode intact and allow a 90 Hz panel to use its native cadence.
internal fun interactionRate(peak: Float, arbitraryRates: Boolean): Float = when {
    !peak.isFinite() || peak <= 60.5f -> 0f
    arbitraryRates && peak > 120.5f -> 120f
    else -> peak
}

/** A single window vote for a burst of touches, flings and transitions.
 * Moving the pointer extends the deadline without posting another callback
 * or changing LayoutParams. A stationary press doesn't keep the vote alive.
 */
internal class InteractionRefresh(private val window: Window) : NestedScrollConnection, Runnable {
    private val root get() = window.decorView
    private var requested = 0f
    private var prior = 0f
    private var until = 0L
    private var target = -1f

    fun pulse() {
        val view = root
        if (!view.isAttachedToWindow || !view.hasWindowFocus()) return
        until = SystemClock.uptimeMillis() + ACTIVE_MS
        if (requested != 0f) return
        if (target < 0f) {
            val display = view.display ?: return
            val current = display.mode
            val peak = display.supportedModes.asSequence()
                .filter { it.physicalWidth == current.physicalWidth && it.physicalHeight == current.physicalHeight }
                .maxOfOrNull { it.refreshRate } ?: return
            target = interactionRate(peak, Build.VERSION.SDK_INT >= 34)
        }
        if (target == 0f) return
        val params = window.attributes
        if (params.preferredDisplayModeId != 0 || params.preferredRefreshRate >= target) return
        prior = params.preferredRefreshRate
        requested = target
        params.preferredRefreshRate = requested
        window.attributes = params
        view.postDelayed(this, ACTIVE_MS)
    }

    override fun run() {
        val wait = until - SystemClock.uptimeMillis()
        if (wait > 0L) root.postDelayed(this, wait) else restore()
    }

    fun stop() {
        target = -1f
        root.removeCallbacks(this)
        restore()
    }

    private fun restore() {
        if (requested == 0f) return
        val params = window.attributes
        if (params.preferredRefreshRate == requested) {
            params.preferredRefreshRate = prior
            window.attributes = params
        }
        requested = 0f
    }

    override fun onPostScroll(consumed: Offset, available: Offset, source: NestedScrollSource): Offset {
        if (consumed != Offset.Zero) pulse()
        return Offset.Zero
    }

    private companion object { const val ACTIVE_MS = 900L }
}
