@file:OptIn(androidx.compose.material3.ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import android.graphics.RuntimeShader
import android.os.Build
import androidx.annotation.RequiresApi
import androidx.compose.animation.core.animateFloatAsState
import androidx.compose.animation.core.snap
import androidx.compose.foundation.Canvas
import androidx.compose.foundation.gestures.awaitEachGesture
import androidx.compose.foundation.gestures.awaitFirstDown
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.ShaderBrush
import androidx.compose.ui.graphics.nativeCanvas
import androidx.compose.ui.graphics.drawscope.DrawScope
import androidx.compose.ui.graphics.drawscope.scale
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.ui.input.pointer.pointerInput
import androidx.compose.ui.platform.LocalLayoutDirection
import androidx.compose.ui.semantics.*
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.LayoutDirection
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import kotlin.math.roundToInt

// The slider and the curve use the same ten centres and endpoints. Each
// pixel samples the nearest band and one neighbour. Only the visual rim is
// displaced by the springs, never the gain sent to the audio engine.
private const val EqProgram = """
    uniform float2 extent;
    uniform float density;
    uniform float morph;
    uniform float3 faded;
    uniform float3 positive;
    uniform float3 negative;
    uniform float3 handle;
    uniform float3 band[10];

    float3 readBand(float index) {
        float3 value = band[0];
        for (int i = 1; i < 10; ++i) {
            if (index > float(i) - 0.5) value = band[i];
        }
        return value;
    }

    float mask(float distance) {
        return 1.0 - smoothstep(-0.6, 0.6, distance);
    }

    half4 main(float2 px) {
        float pitch = extent.x * 0.1;
        float u = px.x / pitch - 0.5;
        float index = floor(u + 0.5);
        float3 b = readBand(index);
        float x = (u - index) * pitch;
        float radius = min(9.0 * density, pitch * 0.33);
        float inset = 12.0 * density;
        float bottom = extent.y - inset;
        float y = mix(bottom, inset, b.x);
        float other = readBand(index + (x > 0.0 ? 1.0 : -1.0)).x;
        float theta = abs(x) / pitch;
        float t = theta * theta * (3.0 - 2.0 * theta);
        float curve = mix(y, mix(bottom, inset, other), t);
        float slope = abs(other - b.x) * (bottom - inset) * 6.0 * theta * (1.0 - theta) / pitch;
        float curveDistance = (px.y - curve) * inversesqrt(1.0 + slope * slope);
        float width = mix(radius, 0.75 * density, morph);
        float slot = mask(length(float2(x, px.y - clamp(px.y, inset, bottom))) - width);
        float fill = mask(length(float2(x, px.y - clamp(px.y, y, bottom))) - width);
        float line = mask(abs(curveDistance) - 1.65 * density);
        float shade = smoothstep(-1.0, 1.0, curveDistance) * (1.0 - px.y / extent.y);
        float3 pigment = mix(negative, positive, smoothstep(0.46, 0.5, b.x));
        float3 ink = mix(faded, pigment, fill);
        float a = slot * (1.0 - 0.86 * morph);
        float path = morph * max(line, 0.44 * shade);
        ink = mix(ink * a, positive, path);
        a = mix(a, 1.0, path);

        float pressure = clamp(b.y, -0.4, 1.2);
        float2 local = float2(x, px.y - y);
        local /= 1.0 + pressure * 0.17;
        float size = mix(radius, 4.7 * density, morph) + 1.6 * density * max(pressure, 0.0);
        float d = length(local);
        float halo = mask(d - size - density * (1.2 + b.z * 0.45 + 3.0 * max(pressure, 0.0)));
        float rim = mask(d - size);
        float dotMask = mask(d - size + density * mix(2.6, 1.1, morph));
        float light = max(0.0, 1.0 - length(local / max(size, 1.0) + 0.28) * 1.5);
        ink = mix(ink, pigment, halo * 0.23);
        a = mix(a, 1.0, halo * 0.23);
        ink = mix(ink, handle, rim);
        a = mix(a, 1.0, rim);
        ink = mix(ink, mix(pigment, handle, light * 0.28), dotMask);
        return half4(half3(ink), half(a));
    }
"""

@RequiresApi(33)
private class EqMaterial(val faded: Color, val positive: Color, val negative: Color, val surface: Color) {
    private val shader = RuntimeShader(EqProgram)
    private val brush = ShaderBrush(shader)
    init {
        shader.setFloatUniform("faded", faded.red, faded.green, faded.blue)
        shader.setFloatUniform("positive", positive.red, positive.green, positive.blue)
        shader.setFloatUniform("negative", negative.red, negative.green, negative.blue)
        shader.setFloatUniform("handle", surface.red, surface.green, surface.blue)
    }

    fun draw(scope: DrawScope, data: FloatArray, phase: Float) {
        shader.setFloatUniform("extent", scope.size.width, scope.size.height)
        shader.setFloatUniform("density", scope.density)
        shader.setFloatUniform("morph", phase)
        shader.setFloatUniform("band", data)
        scope.drawRect(brush)
    }
}

internal fun equalizerColumn(x: Float, width: Float, rtl: Boolean): Int {
    val index = (x * 10f / width.coerceAtLeast(1f)).toInt().coerceIn(0, 9)
    return if (rtl) 9 - index else index
}

@Composable
internal fun EqualizerSurface(
    mix: IntArray, curve: Boolean, active: Int, select: (Int) -> Unit, adjust: (Int, Int) -> Unit
) {
    val colors = MaterialTheme.colorScheme
    val motion = MaterialTheme.motionScheme
    val change by rememberUpdatedState(adjust)
    val rtl = LocalLayoutDirection.current == LayoutDirection.Rtl
    val group = rememberMotionGroup(gap = 1f)
    val nodes = eqBands.indices.map { i -> rememberMotionNode(group, i, .2f) }
    val phase = animateFloatAsState(if (curve) 1f else 0f, motion.defaultEffectsSpec(), label = "Equalizer surface")
    val data = remember { FloatArray(30) }
    val gains = eqBands.indices.map { i ->
        animateFloatAsState((mix[5 + i] + 12f) / 24f,
            if (active == i) snap() else motion.fastSpatialSpec(), label = eqBands[i])
    }
    val material = remember(colors) { lazy(LazyThreadSafetyMode.NONE) {
        if (Build.VERSION.SDK_INT >= 33) EqMaterial(colors.surfaceContainerHighest, colors.primary,
            colors.secondary, colors.surface) else null
    } }
    Column(verticalArrangement = Arrangement.spacedBy(4.dp)) {
        Row(Modifier.fillMaxWidth()) {
            eqBands.indices.forEach { i ->
                val gain = mix[5 + i]
                Box(Modifier.weight(1f).graphicsLayer {
                    group.observe()
                    val b = nodes[i].body
                    translationX = b.offset * density * .52f * group.sign
                    translationY = -b.lift * density * .52f
                    scaleX = 1f + b.strain * .42f
                    scaleY = scaleX
                }, Alignment.Center) {
                    Surface(shape = CircleShape, color = when {
                        active == i -> colors.primaryContainer
                        gain != 0 -> colors.tertiaryContainer
                        else -> colors.surfaceContainerHighest
                    }) {
                        Text(if (gain > 0) "+$gain" else "$gain", Modifier.padding(horizontal = 4.dp, vertical = 2.dp),
                            maxLines = 1, fontSize = 10.sp, fontWeight = FontWeight.Bold)
                    }
                }
            }
        }
        Box(Modifier.fillMaxWidth().height(135.dp).pointerInput(group, curve) {
            val inset = 12.dp.toPx()
            awaitEachGesture {
                val down = awaitFirstDown()
                val first = equalizerColumn(down.position.x, size.width.toFloat(), rtl)
                var index = -1
                var previous = 0
                var cancel = true
                fun update(p: Offset) {
                    val column = if (curve) equalizerColumn(p.x, size.width.toFloat(), rtl) else first
                    val gain = bandGain(p.y - inset, size.height - inset * 2f)
                    if (column != index) {
                        if (index >= 0) {
                            if (group.enabled) group.chain.release(nodes[index].body, false)
                            // Interpolate skipped bands on a fast horizontal stroke.
                            val step = if (column > index) 1 else -1
                            var i = index + step
                            while (i != column) {
                                change(i, (previous + (gain - previous) * (i - index).toFloat() / (column - index)).roundToInt())
                                i += step
                            }
                        }
                        index = column
                        select(index)
                        if (group.enabled) {
                            group.chain.press(nodes[index].body)
                            group.run()
                        }
                    }
                    change(column, gain)
                    previous = gain
                }
                try {
                    down.consume()
                    update(down.position)
                    while (true) {
                        val point = awaitPointerEvent().changes.firstOrNull { it.id == down.id } ?: break
                        if (point.isConsumed) break
                        point.consume()
                        update(point.position)
                        if (!point.pressed) {
                            cancel = false
                            break
                        }
                    }
                } finally {
                    if (index >= 0) {
                        group.chain.release(nodes[index].body, cancel)
                        group.run()
                    }
                    select(-1)
                }
            }
        }) {
            Canvas(Modifier.matchParentSize().graphicsLayer()) {
                group.observe()
                for (i in nodes.indices) {
                    val b = nodes[i].body
                    b.measure(size.width * .1f / density)
                    data[3 * i] = gains[i].value.coerceIn(0f, 1f)
                    data[3 * i + 1] = b.pressure
                    data[3 * i + 2] = b.lift
                }
                scale(if (rtl) -1f else 1f, 1f) {
                    if (Build.VERSION.SDK_INT >= 33 && drawContext.canvas.nativeCanvas.isHardwareAccelerated) material.value?.draw(this, data, phase.value)
                    else {
                        val inset = 12.dp.toPx()
                        var previous = Offset.Zero
                        for (i in nodes.indices) {
                            val x = (i + .5f) * size.width / 10f
                            val point = Offset(x, size.height - inset - data[3 * i] * (size.height - 2f * inset))
                            if (!curve) {
                                drawLine(colors.surfaceContainerHighest, Offset(x, inset), Offset(x, size.height - inset),
                                    14.dp.toPx(), androidx.compose.ui.graphics.StrokeCap.Round)
                                drawLine(colors.primary, point, Offset(x, size.height - inset), 14.dp.toPx(),
                                    androidx.compose.ui.graphics.StrokeCap.Round)
                            } else if (i > 0) drawLine(colors.primary, previous, point, 3.dp.toPx())
                            drawCircle(colors.primary, 6.dp.toPx(), point)
                            previous = point
                        }
                    }
                }
            }
            Row(Modifier.matchParentSize()) {
                eqBands.forEachIndexed { i, frequency ->
                    val gain = mix[5 + i]
                    Spacer(Modifier.weight(1f).fillMaxHeight().semantics {
                        contentDescription = "$frequency Hz"
                        stateDescription = "$gain dB"
                        progressBarRangeInfo = ProgressBarRangeInfo(gain.toFloat(), -12f..12f, 23)
                        setProgress { change(i, it.roundToInt().coerceIn(-12, 12)); true }
                    })
                }
            }
        }
        Row(Modifier.fillMaxWidth()) {
            eqBands.forEach { frequency ->
                Box(Modifier.weight(1f), Alignment.Center) {
                    Text(frequency, fontSize = 10.sp, color = colors.onSurfaceVariant, maxLines = 1, overflow = TextOverflow.Clip)
                }
            }
        }
    }
}
