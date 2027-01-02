package dev.yada.music

import android.graphics.RuntimeShader
import android.os.Build
import androidx.annotation.RequiresApi
import androidx.compose.runtime.Composable
import androidx.compose.runtime.remember
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.asComposeRenderEffect
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.ui.unit.dp

// Apply the inverse rigid transform in layer pixels before sampling. The bend
// and grazing light vanish at both endpoints, including on gesture reversal.
private const val SurfaceProgram = """
    uniform shader surface;
    uniform float2 extent;
    uniform float2 translation;
    uniform float2 pivot;
    uniform float2 axis;
    uniform float2 scale;
    uniform float2 bend;
    uniform float radius;
    uniform float dim;

    half4 main(float2 px) {
        float2 v = px - pivot - translation;
        float2 local = float2(axis.x * v.x + axis.y * v.y, -axis.y * v.x + axis.x * v.y) / scale + pivot;
        float2 uv = local / extent;
        float2 q = abs(local - extent * 0.5) - extent * 0.5 + radius;
        float d = length(max(q, float2(0))) + min(max(q.x, q.y), 0.0) - radius;
        if (d > 0.5) return half4(0);
        float span = max(0.0, 4.0 * uv.x * (1.0 - uv.x));
        float curl = span * (uv.y - 0.5) * (1.0 - abs(2.0 * uv.y - 1.0));
        local.y += bend.x * curl * extent.y;
        local.x += bend.y * span * extent.x;
        half4 result = surface.eval(clamp(local, float2(0.5), extent - 0.5));
        float light = max(0.0, 1.0 - abs(uv.x - 0.5) * 1.8) * abs(bend.x);
        result.rgb = mix(result.rgb * half(1.0 - dim), half3(result.a), half(light * 0.9));
        return result * half(clamp(0.5 - d, 0.0, 1.0));
    }
"""

@RequiresApi(33)
private class SurfaceEffect {
    private val shader = RuntimeShader(SurfaceProgram)

    fun frame(width: Float, height: Float, anchor: Float, x: Float, y: Float, angle: Float,
              sx: Float, sy: Float, curl: Float, drift: Float, corner: Float, shade: Float): androidx.compose.ui.graphics.RenderEffect {
        val radians = angle * .017453293f
        shader.setFloatUniform("extent", width, height)
        shader.setFloatUniform("translation", x, y)
        shader.setFloatUniform("pivot", width * .5f, height * anchor)
        shader.setFloatUniform("axis", kotlin.math.cos(radians), kotlin.math.sin(radians))
        shader.setFloatUniform("scale", sx, sy)
        shader.setFloatUniform("bend", curl, drift)
        shader.setFloatUniform("radius", corner)
        shader.setFloatUniform("dim", shade)
        return android.graphics.RenderEffect.createRuntimeShaderEffect(shader, "surface").asComposeRenderEffect()
    }
}

@Composable
internal fun Modifier.sheetShader(
    upper: Boolean, direction: Int, anchor: () -> Float, height: () -> Float
): Modifier {
    if (LocalMotionBudget.current.light || !upper) {
        return graphicsLayer {
            val f = height().coerceIn(0f, 1f)
            val arc = 4f * f * (1f - f)
            transformOrigin = androidx.compose.ui.graphics.TransformOrigin(.5f, anchor())
            translationX = size.width * (if (upper) plateOffset(f, direction) else -.035f * direction * f)
            translationY = size.height * (if (upper) .032f * f - .014f * arc else -.012f * f)
            rotationZ = direction * f * if (upper) 3.2f else -1.2f
            scaleX = if (upper) 1f - .038f * arc else 1f - .052f * f
            scaleY = scaleX
        }
    }
    val effect = remember { lazy(LazyThreadSafetyMode.NONE) { if (Build.VERSION.SDK_INT >= 33) SurfaceEffect() else null } }
    return graphicsLayer {
        val f = height().coerceIn(0f, 1f)
        val arc = 4f * f * (1f - f)
        val angle = direction * f * 5f
        val x = size.width * plateOffset(f, direction)
        val y = size.height * (.052f * f - .024f * arc)
        val scale = 1f - .05f * arc
        if (Build.VERSION.SDK_INT >= 33) {
            renderEffect = if (f <= 0f || size.minDimension < 1f) null else
                effect.value?.frame(size.width, size.height, anchor(), x, y, angle, scale, scale,
                    .042f * arc, .008f * direction * arc,
                    26.dp.toPx() * (f * 3f).coerceAtMost(1f), 0f)
        } else {
            transformOrigin = androidx.compose.ui.graphics.TransformOrigin(.5f, anchor())
            translationX = x
            translationY = y
            rotationZ = angle
            scaleX = scale
            scaleY = scale
        }
    }
}

// A page swipe uses the retained hardware layer. The FLIP overlay shades
// only the matching artwork and labels while they travel between screens.
@Composable
internal fun Modifier.pageCurl(distance: () -> Float): Modifier = graphicsLayer {
    val offset = distance().coerceIn(-1f, 1f)
    val magnitude = kotlin.math.abs(offset)
    val arc = 4f * magnitude * (1f - magnitude)
    translationX = size.width * offset * .018f * arc
    scaleY = 1f - .014f * arc
}
