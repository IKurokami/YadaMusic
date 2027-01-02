package dev.yada.music

import android.graphics.RuntimeShader
import android.os.Build
import androidx.annotation.RequiresApi
import androidx.compose.animation.core.animateFloatAsState
import androidx.compose.animation.core.spring
import androidx.compose.foundation.focusable
import androidx.compose.foundation.gestures.awaitEachGesture
import androidx.compose.foundation.gestures.awaitFirstDown
import androidx.compose.foundation.layout.Spacer
import androidx.compose.runtime.*
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.drawWithCache
import androidx.compose.ui.geometry.CornerRadius
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.geometry.Size
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.ShaderBrush
import androidx.compose.ui.graphics.nativeCanvas
import androidx.compose.ui.graphics.StrokeCap
import androidx.compose.ui.graphics.drawscope.DrawScope
import androidx.compose.ui.graphics.drawscope.scale
import androidx.compose.ui.graphics.drawscope.translate
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.ui.hapticfeedback.HapticFeedbackType
import androidx.compose.ui.input.key.*
import androidx.compose.ui.input.pointer.pointerInput
import androidx.compose.ui.platform.LocalHapticFeedback
import androidx.compose.ui.platform.LocalLayoutDirection
import androidx.compose.ui.semantics.*
import androidx.compose.ui.unit.LayoutDirection
import androidx.compose.ui.unit.dp
import kotlin.math.abs

// Only the narrow strip containing the wave is shaded. The phase is locked
// to media time, so pausing also freezes the crest under the thumb.
@RequiresApi(33)
private class RailEffect {
    private val shader = RuntimeShader("""
        uniform float4 geometry;
        uniform float4 wave;
        uniform float4 played;
        uniform float4 remaining;
        half4 main(float2 p) {
            float w = geometry.x;
            float mid = geometry.y;
            float head = geometry.z;
            float r = geometry.w;
            float x = p.x - r;
            float end = max(0.0, head - wave.w);
            float start = min(w, head + wave.w);
            bool past = x < head;
            float sampleX = past ? clamp(x, 0.0, end) : clamp(x, start, w);
            float crest = past ? wave.x * sin(sampleX * wave.y - wave.z) : 0.0;
            float dy = p.y - mid - crest;
            float dx = x - sampleX;
            float d = sqrt(dx * dx + dy * dy);
            float alpha = 1.0 - smoothstep(r - 0.65, r + 0.65, d);
            float4 color = past ? played : remaining;
            float opacity = alpha * color.a;
            return half4(half3(color.rgb) * half(opacity), half(opacity));
        }
    """)
    private val brush = ShaderBrush(shader)

    fun render(scope: DrawScope, area: Size, radius: Float, playhead: Float, amplitude: Float, period: Float,
               phase: Float, gap: Float, active: Color, idle: Color) {
        shader.setFloatUniform("geometry", area.width - radius * 2f, area.height * .5f, playhead, radius)
        shader.setFloatUniform("wave", amplitude, period, phase, gap)
        shader.setFloatUniform("played", active.red, active.green, active.blue, active.alpha)
        shader.setFloatUniform("remaining", idle.red, idle.green, idle.blue, idle.alpha)
        scope.drawRect(brush, size = area)
    }
}

internal fun railFraction(x: Float, width: Float, inset: Float, rtl: Boolean): Float {
    val axis = if (rtl) width - x else x
    return ((axis - inset) / (width - 2f * inset).coerceAtLeast(1f)).coerceIn(0f, 1f)
}

@Composable
internal fun PlaybackRail(
    model: PlayerModel, position: State<Float>, moving: Boolean, active: Color, idle: Color,
    modifier: Modifier, scrub: MutableState<Float?>? = null
) {
    val full = scrub != null
    val duration = model.duration.coerceAtLeast(0L)
    val rtl = LocalLayoutDirection.current == LayoutDirection.Rtl
    val feedback = LocalHapticFeedback.current
    val pressed by remember(scrub) { derivedStateOf { scrub?.value != null } }
    val amount = animateFloatAsState(if (moving && !pressed) 1f else 0f, spring(.82f, 500f), label = "Rail amplitude")
    val squash = animateFloatAsState(if (pressed) 1f else 0f, spring(.57f, 700f), label = "Scrub thumb")
    val effect = remember { lazy(LazyThreadSafetyMode.NONE) { if (Build.VERSION.SDK_INT >= 33) RailEffect() else null } }
    val input = if (scrub == null) Modifier else Modifier.semantics {
        contentDescription = "Tua bài hát"
        progressBarRangeInfo = ProgressBarRangeInfo((scrub.value ?: model.position.toFloat())
            .coerceIn(0f, duration.toFloat()), 0f..duration.coerceAtLeast(1L).toFloat())
        if (duration == 0L) disabled()
        else setProgress { ms -> model.seek(ms.toLong().coerceIn(0L, duration)); true }
    }.onKeyEvent {
        if (it.type != KeyEventType.KeyDown || duration <= 0L) false else {
            val direction = when (it.key) {
                Key.DirectionLeft -> if (rtl) 1 else -1
                Key.DirectionRight -> if (rtl) -1 else 1
                else -> return@onKeyEvent false
            }
            model.seek((model.position + direction * 5000L).coerceIn(0L, duration))
            true
        }
    }.focusable(enabled = duration > 0L).pointerInput(duration, rtl) {
        if (duration <= 0L) return@pointerInput
        val inset = 6.dp.toPx()
        awaitEachGesture {
            val down = awaitFirstDown()
            fun value(x: Float) = railFraction(x, size.width.toFloat(), inset, rtl) * duration
            var horizontal = false
            scrub.value = value(down.position.x)
            try {
                while (true) {
                    val change = awaitPointerEvent().changes.firstOrNull { it.id == down.id } ?: break
                    if (change.isConsumed) break
                    val delta = change.position - down.position
                    if (!horizontal && delta.getDistance() > viewConfiguration.touchSlop) {
                        if (abs(delta.y) > abs(delta.x)) break
                        horizontal = true
                        feedback.performHapticFeedback(HapticFeedbackType.GestureThresholdActivate)
                    }
                    scrub.value = value(change.position.x)
                    if (!change.pressed) {
                        change.consume()
                        model.seek(value(change.position.x).toLong())
                        if (horizontal) feedback.performHapticFeedback(HapticFeedbackType.GestureEnd)
                        break
                    }
                    if (horizontal) change.consume()
                }
            } finally {
                scrub.value = null
            }
        }
    }
    Spacer(modifier.then(input).graphicsLayer().drawWithCache {
        val radius = (if (full) 2.2.dp else 1.4.dp).toPx()
        val inset = if (full) 6.dp.toPx() else radius
        val width = (size.width - 2f * inset).coerceAtLeast(1f)
        val area = Size(width + 2f * radius, minOf(size.height, 16.dp.toPx()))
        val waveHeight = (if (full) 4.8.dp else 1.3.dp).toPx()
        val frequency = 6.283185f / 25.dp.toPx()
        onDrawBehind {
            val ms = scrub?.value ?: position.value
            val travel = width * (ms / duration.coerceAtLeast(1L)).coerceIn(0f, 1f)
            val pressure = squash.value
            val thickness = (5f + 5f * pressure).dp.toPx()
            val gap = if (full) thickness * .5f + 5.dp.toPx() else 0f
            scale(if (rtl) -1f else 1f, 1f) {
                translate(inset - radius, center.y - area.height * .5f) {
                    if (Build.VERSION.SDK_INT >= 33 && drawContext.canvas.nativeCanvas.isHardwareAccelerated) {
                        effect.value?.render(this, area, radius, travel, waveHeight * amount.value,
                            frequency, (ms % 1000f) * .006283185f, gap, active, idle)
                    } else {
                        val start = Offset(radius, area.height * .5f)
                        drawLine(idle, start, start + Offset(width, 0f), radius * 2f, StrokeCap.Round)
                        if (travel > 0f) drawLine(active, start, start + Offset(travel, 0f), radius * 2f, StrokeCap.Round)
                    }
                }
                if (full) {
                    val height = minOf(size.height, (36f + pressure * 7f).dp.toPx())
                    drawRoundRect(active, Offset(inset + travel - thickness / 2f, center.y - height / 2f),
                        Size(thickness, height), CornerRadius(thickness / 2f))
                }
                if (width - travel > 10.dp.toPx()) drawCircle(active, radius, Offset(inset + width, center.y))
            }
        }
    })
}
