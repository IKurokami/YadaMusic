package dev.yada.music

import android.graphics.RuntimeShader
import android.os.Build
import androidx.annotation.RequiresApi
import androidx.compose.animation.core.*
import androidx.compose.material3.MaterialTheme
import androidx.compose.runtime.*
import androidx.compose.ui.Modifier
import androidx.compose.ui.MotionDurationScale
import androidx.compose.ui.draw.drawWithCache
import androidx.compose.ui.focus.onFocusChanged
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.geometry.Size
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.ShaderBrush
import androidx.compose.ui.graphics.nativeCanvas
import androidx.compose.ui.graphics.drawscope.DrawScope
import androidx.compose.ui.graphics.drawscope.translate
import androidx.compose.ui.unit.dp

// Limit this shader to a thin strip so composing text, cursor, selection,
// Vietnamese combining marks and IME hit testing never change coordinates.
@RequiresApi(33)
private class KeyWave {
    private val shader = RuntimeShader("""
        uniform float2 extent;
        uniform float3 tint;
        uniform float pulse;
        uniform float wave;
        uniform float signDir;

        half4 main(float2 px) {
            float2 q = px / extent;
            float x = signDir > 0.0 ? q.x : 1.0 - q.x;
            float envelope = 4.0 * x * (1.0 - x);
            float distance = x - wave;
            float disturbance = exp(-12.0 * distance * distance);
            float y = 0.6 + sin(19.0 * distance) * pulse * disturbance * 0.29;
            float thickness = 1.0 - smoothstep(0.06, 0.23, abs(q.y - y));
            float opacity = envelope * (0.16 + 0.74 * disturbance) * thickness * pulse;
            return half4(half3(tint) * half(opacity), half(opacity));
        }
    """)
    private val brush = ShaderBrush(shader)

    fun paint(scope: DrawScope, color: Color, area: Size, phase: Float, direction: Float, amplitude: Float) {
        shader.setFloatUniform("extent", area.width, area.height)
        shader.setFloatUniform("tint", color.red, color.green, color.blue)
        shader.setFloatUniform("pulse", amplitude)
        shader.setFloatUniform("wave", phase)
        shader.setFloatUniform("signDir", direction)
        scope.drawRect(brush, size = area)
    }
}

@Composable
internal fun Modifier.typingMotion(text: String): Modifier {
    val color = MaterialTheme.colorScheme.primary
    val motion = rememberCoroutineScope().coroutineContext[MotionDurationScale]
    if (motion?.scaleFactor == 0f) return this
    var focused by remember { mutableStateOf(false) }
    val wave = remember { Animatable(1f) }
    var direction by remember { mutableFloatStateOf(1f) }
    var length by remember { mutableIntStateOf(text.length) }
    val refresh = LocalInteractionRefresh.current
    LaunchedEffect(text, focused) {
        direction = if (text.length < length) -1f else 1f
        length = text.length
        if (focused) {
            refresh?.pulse()
            wave.snapTo(0f)
            wave.animateTo(1f, tween(390, easing = LinearOutSlowInEasing))
        } else wave.snapTo(1f)
    }
    val shader = remember { lazy(LazyThreadSafetyMode.NONE) { if (Build.VERSION.SDK_INT >= 33) KeyWave() else null } }
    return onFocusChanged { focused = it.hasFocus }.drawWithCache {
        val margin = minOf(size.width * .18f, 32.dp.toPx())
        val area = Size(size.width - 2f * margin, 7.dp.toPx())
        onDrawWithContent {
            drawContent()
            val t = wave.value
            if (t < 1f && area.width >= 1f) {
                val amplitude = (1f - t * t).coerceIn(0f, 1f)
                translate(margin, size.height - area.height - 1.dp.toPx()) {
                    if (Build.VERSION.SDK_INT >= 33 && drawContext.canvas.nativeCanvas.isHardwareAccelerated) shader.value?.paint(this, color, area, t, direction, amplitude)
                    else drawLine(color, Offset(0f, area.height / 2f), Offset(area.width, area.height / 2f),
                        1.5.dp.toPx(), alpha = amplitude)
                }
            }
        }
    }
}
