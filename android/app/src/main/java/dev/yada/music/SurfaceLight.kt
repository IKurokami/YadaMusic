package dev.yada.music

import androidx.compose.runtime.Composable
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.TransformOrigin
import androidx.compose.ui.graphics.graphicsLayer
import kotlin.math.abs

// Lightweight transform-only surface motion (no RuntimeShader allocation or extra layer).
@Composable
internal fun Modifier.lightSurface(
    direction: Int, anchor: () -> Float, height: () -> Float, behind: Boolean
): Modifier = graphicsLayer {
    val phase = height().coerceIn(-1f, 1f)
    val f = abs(phase)
    if (behind) {
        transformOrigin = TransformOrigin(.5f, anchor())
        translationX = -.035f * size.width * direction * f
        translationY = -.015f * size.height * f
        rotationZ = -1.45f * f * direction
        scaleX = 1f - .059f * f
        scaleY = scaleX
    } else {
        val pulse = 4f * f * (1f - f)
        translationX = size.width * phase * .021f * pulse
        scaleY = 1f - .012f * pulse
    }
}
