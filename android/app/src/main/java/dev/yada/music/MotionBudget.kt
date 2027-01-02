package dev.yada.music

import android.app.ActivityManager
import android.content.Context
import androidx.compose.runtime.staticCompositionLocalOf

internal fun needsLightLayers(lowRam: Boolean, heapMiB: Int, ramMiB: Long): Boolean =
    lowRam || heapMiB in 1..192 || ramMiB in 1L..4096L

/** The frame rate and input sampling stay independent of this budget.
 * Constrain texture size, intermediate surfaces and speculative work only.
 */
internal class MotionBudget(val light: Boolean) {
    val coverBytes = (if (light) 8 else 16) * 1024 * 1024
    val localCoverEdge = if (light) 512 else 960
    val onlineCoverEdge = if (light) 448 else 640
    val neighbours = if (light) 0 else 1

    companion object {
        fun forDevice(context: Context): MotionBudget {
            val manager = context.getSystemService(ActivityManager::class.java) ?: return MotionBudget(false)
            val memory = ActivityManager.MemoryInfo()
            manager.getMemoryInfo(memory)
            return MotionBudget(needsLightLayers(manager.isLowRamDevice,
                manager.memoryClass, memory.totalMem / (1024L * 1024L)))
        }
    }
}

internal val LocalMotionBudget = staticCompositionLocalOf { MotionBudget(false) }

