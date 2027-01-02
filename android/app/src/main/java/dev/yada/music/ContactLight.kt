package dev.yada.music

import android.graphics.RuntimeShader
import android.os.Build
import androidx.annotation.RequiresApi
import androidx.compose.animation.core.*
import androidx.compose.foundation.gestures.awaitEachGesture
import androidx.compose.foundation.gestures.awaitFirstDown
import androidx.compose.runtime.*
import androidx.compose.ui.Modifier
import androidx.compose.ui.MotionDurationScale
import androidx.compose.ui.draw.drawWithCache
import androidx.compose.ui.draw.drawWithContent
import androidx.compose.ui.graphics.drawscope.translate
import androidx.compose.ui.graphics.layer.drawLayer
import androidx.compose.ui.platform.LocalGraphicsContext
import androidx.compose.ui.unit.IntSize
import androidx.compose.ui.input.pointer.PointerInputChange
import kotlin.math.roundToInt
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.graphics.*
import androidx.compose.ui.input.pointer.PointerEventPass
import androidx.compose.ui.input.pointer.pointerInput
import androidx.compose.ui.input.pointer.util.VelocityTracker
import androidx.compose.ui.unit.dp
import kotlinx.coroutines.launch
import kotlin.math.abs

// Inverse displacement field of a local soft press. The centre follows the
// fingertip, the annulus around it moves outwards, and the distant material
// remains fixed. Transparent input around the silhouette lets the contour
// itself move, including on the top and bottom of a pill.
private const val ContactShader = """
    uniform shader surface;
    uniform float2 finger;
    uniform float2 shear;
    uniform float radius;
    uniform float weight;
    uniform float displacement;
    uniform float2 extent;
    uniform float pad;

    half4 main(float2 pixel) {
        float2 local = pixel - pad;
        float2 q = (local - finger) / radius;
        float d2 = dot(q, q);
        if (d2 >= 5.29) return surface.eval(pixel);
        float d = sqrt(d2);
        float cutoff = 1.0 - smoothstep(1.35, 2.3, d);
        float bell = exp(-0.68 * d2) * cutoff;
        float ring = 0.26 + 0.74 * smoothstep(0.1, 0.75, d);
        float2 spread = q * (1.9 * ring * bell);
        float2 samplePoint = local - displacement * (spread + shear * (0.10 * bell));
        if (any(lessThan(samplePoint, float2(-0.5))) ||
            any(greaterThan(samplePoint, extent + 0.5))) return half4(0);
        half4 base = surface.eval(samplePoint + pad);
        // List items deform without any tint, ripple or specular flash.
        if (weight <= 0.0 || base.a < 0.001) return base;
        float3 n = normalize(float3(q * ((1.1 * d2 - 0.87) * 2.6 * bell), 1.0));
        float3 light = normalize(float3(-0.57, -0.74, 0.83));
        float3 halfway = normalize(light + float3(0.0, 0.0, 1.0));
        float diffuse = dot(n, light) - light.z;
        float spec = pow(max(0.0, dot(n, halfway)), 24.0);
        float highlight = (0.115 * spec + 0.125 * max(diffuse, 0.0)) * cutoff;
        float shade = (0.10 * exp(-4.2 * d2) + 0.16 * max(-diffuse, 0.0)) * cutoff;
        base.rgb = mix(base.rgb * half(1.0 - shade * weight), half3(base.a), half(highlight * weight));
        return base;
    }
"""

@RequiresApi(33)
internal class ContactLight(val context: GraphicsContext) {
    val layer = context.createGraphicsLayer()
    private val shader = RuntimeShader(ContactShader)

    fun update(width: Float, height: Float, point: Offset, radius: Float, weight: Float,
               shear: Offset, displacement: Float, pad: Float) {
        shader.setFloatUniform("extent", width, height)
        shader.setFloatUniform("finger", point.x, point.y)
        shader.setFloatUniform("shear", shear.x, shear.y)
        shader.setFloatUniform("radius", radius)
        shader.setFloatUniform("weight", weight.coerceIn(0f, 1f))
        shader.setFloatUniform("displacement", displacement)
        shader.setFloatUniform("pad", pad)
        layer.renderEffect = android.graphics.RenderEffect.createRuntimeShaderEffect(shader, "surface")
            .asComposeRenderEffect()
    }

    fun dispose() = context.releaseGraphicsLayer(layer)
}

// The touch slop is for gesture arbitration, not the limit of a press.
internal fun PointerInputChange.departed(width: Int, height: Int, slop: Float): Boolean =
    position.x !in -slop..(width + slop) || position.y !in -slop..(height + slop)

internal fun contactShear(last: Offset, movement: Offset, range: Float): Offset {
    val next = movement / (range.coerceAtLeast(1f) + movement.getDistance())
    return last * .34f + next * .66f
}

// This observer never consumes touch events. The pager/slider remains the
// single owner of position and fling velocity, including on a cancelled touch.
@Composable
internal fun Modifier.grip(compression: Float = .065f, follow: Boolean = true): Modifier {
    if (LocalMotionBudget.current.light || compression <= .12f) return touchSurface(compression)
    val scope = rememberCoroutineScope()
    val motion = scope.coroutineContext[MotionDurationScale]
    if (motion?.scaleFactor == 0f) return this
    val parent = LocalMotionParent.current
    val load = remember { Animatable(0f) }
    var finger by remember { mutableStateOf(Offset.Zero) }
    var shear by remember { mutableStateOf(Offset.Zero) }
    return pointerInput(follow, parent) {
        val tracker = VelocityTracker()
        val dragRange = 64.dp.toPx()
        awaitEachGesture {
            val down = awaitFirstDown(false, PointerEventPass.Initial)
            tracker.resetTracking()
            tracker.addPosition(down.uptimeMillis, down.position)
            finger = down.position
            shear = Offset.Zero
            scope.launch { load.animateTo(1f, spring(.86f, 1050f)) }
            var cancelled = true
            try {
                while (true) {
                    val point = awaitPointerEvent(PointerEventPass.Final).changes.firstOrNull { it.id == down.id } ?: break
                    if (!point.previousPressed && point.pressed) continue
                    if (point.departed(size.width, size.height, viewConfiguration.touchSlop)) break
                    if (point.pressed && point.isConsumed) {
                        val delta = point.position - down.position
                        if (!follow || abs(delta.y) > abs(delta.x)) break
                    }
                    shear = contactShear(shear, point.position - finger, dragRange * .28f)
                    finger = point.position
                    tracker.addPosition(point.uptimeMillis, point.position)
                    if (!point.pressed) {
                        cancelled = false
                        break
                    }
                }
            } finally {
                val release = if (cancelled) 0f else {
                    val speed = tracker.calculateVelocity()
                    (Offset(speed.x, speed.y).getDistance() / dragRange).coerceAtMost(12f)
                }
                if (!cancelled) parent?.strike(.36f, if (parent.group.horizontal) shear.x * 75f else 42f)
                scope.launch {
                    val momentum = if (cancelled) 0f else 28f * (1f - load.value) - release
                    load.animateTo(0f, spring(if (cancelled) .95f else .76f, 520f), initialVelocity = momentum)
                }
            }
        }
    }.graphicsLayer {
        val force = if (motion?.scaleFactor == 0f) 0f else load.value
        val x = (finger.x / size.width.coerceAtLeast(1f) - .5f).coerceIn(-.5f, .5f)
        val y = (finger.y / size.height.coerceAtLeast(1f) - .5f).coerceIn(-.5f, .5f)
        cameraDistance = maxOf(40f * density, size.maxDimension * 2f)
        val expansion = pressRadius(compression) * density * force
        if (Build.VERSION.SDK_INT < 33) {
            scaleX = 1f + expansion / size.maxDimension.coerceAtLeast(1f)
            scaleY = scaleX
        }
        rotationZ = x * force * .5f
        rotationX = (-y * 3.5f + shear.y) * force
        rotationY = (x * 3.5f - shear.x) * force
        translationX = 2.dp.toPx() * shear.x * force
        translationY += 1.5.dp.toPx() * shear.y * force
    }.contactLight(compression, { finger }, { shear }) { load.value }
}

@Composable
internal fun Modifier.contactLight(
    softness: Float, point: () -> Offset, direction: () -> Offset, load: () -> Float
): Modifier {
    if (Build.VERSION.SDK_INT >= 33) {
        val context = LocalGraphicsContext.current
        val light = remember(context) { lazy(LazyThreadSafetyMode.NONE) { ContactLight(context) } }
        DisposableEffect(light) {
            onDispose { if (light.isInitialized()) light.value.dispose() }
        }
        return drawWithContent {
            val weight = load().coerceIn(-.36f, 1.2f)
            if (abs(weight) < .005f || size.minDimension < 1f || !drawContext.canvas.nativeCanvas.isHardwareAccelerated) {
                drawContent()
            } else {
                val material = light.value
                val radius = (size.minDimension * .81f).coerceIn(26.dp.toPx(), 66.dp.toPx())
                val pad = 12.dp.roundToPx()
                val displacement = pressRadius(softness) * density * weight
                val padded = IntSize(size.width.roundToInt() + 2 * pad, size.height.roundToInt() + 2 * pad)
                material.layer.record(size = padded) {
                    translate(pad.toFloat(), pad.toFloat()) { this@drawWithContent.drawContent() }
                }
                material.update(size.width, size.height, point(), radius, weight, direction(), displacement, pad.toFloat())
                translate(-pad.toFloat(), -pad.toFloat()) { drawLayer(material.layer) }
            }
        }
    }
    return this
}
