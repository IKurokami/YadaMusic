package dev.yada.music

import android.graphics.RuntimeShader
import android.os.Build
import androidx.annotation.RequiresApi
import androidx.compose.foundation.lazy.LazyListState
import androidx.compose.runtime.Composable
import androidx.compose.runtime.remember
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.drawWithCache
import androidx.compose.ui.graphics.Brush
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.asComposeRenderEffect
import androidx.compose.ui.graphics.graphicsLayer

// Sample only the soft lower edge of the portrait. The sleeve, including its
// feathered silhouette, is the artwork supplied to FLIP. Text stays separate.
private const val VeilProgram = """
    uniform shader portrait;
    uniform float2 extent;
    uniform float scroll;
    uniform float startY;
    uniform float3 paper;
    uniform float detail;

    half4 photo(float2 p) {
        return portrait.eval(clamp(p, float2(0.5), extent - 0.5));
    }

    half4 main(float2 pixel) {
        float2 uv = pixel / extent;
        float edge = startY - scroll * 0.28;
        if (uv.y < edge - 0.04) return photo(pixel);
        if (uv.y >= 0.993) return half4(paper, 1.0);
        float x = uv.x - 0.5;
        float shape = (1.0 - 4.0*x*x) * (0.026 - scroll * 0.041) + x * 0.032;
        float depth = smoothstep(edge + shape, 0.991, uv.y);
        float softness = depth * depth;
        float2 d = float2(0.014,0.019) * extent * softness;
        half4 c = photo(pixel);
        if (softness > 0.015 && depth < 0.985) {
            half4 pair = photo(pixel + d) + photo(pixel - d);
            c = c * 0.36 + pair * 0.32;
            if (detail > 0.5) {
                float2 other = float2(-d.x,d.y);
                c += (photo(pixel + other) + photo(pixel - other) - pair) * 0.16;
            }
        }
        float transmission = (1.0-depth) * (1.0-0.72*depth);
        return mix(half4(paper,1.0),c,half(transmission));
    }
"""

@RequiresApi(33)
private class PortraitMaterial(light: Boolean) {
    private val program = RuntimeShader(VeilProgram).apply { setFloatUniform("detail", if (light) 0f else 1f) }
    fun frame(width: Float, height: Float, scroll: Float, start: Float, surface: Color): androidx.compose.ui.graphics.RenderEffect {
        program.setFloatUniform("extent", width, height)
        program.setFloatUniform("scroll", scroll)
        program.setFloatUniform("startY", start)
        program.setFloatUniform("paper", surface.red, surface.green, surface.blue)
        return android.graphics.RenderEffect.createRuntimeShaderEffect(program, "portrait").asComposeRenderEffect()
    }
}

internal fun portraitFadeStart(height: Float, caption: Float): Float =
    (1f - (caption * 1.96f / height.coerceAtLeast(1f))).coerceIn(.23f, .55f)

@Composable
internal fun Modifier.artistVeil(scroll: LazyListState, surface: Color, caption: () -> Int): Modifier {
    if (Build.VERSION.SDK_INT >= 33) {
        val light = LocalMotionBudget.current.light
        val material = remember(light) { lazy(LazyThreadSafetyMode.NONE) { PortraitMaterial(light) } }
        return graphicsLayer {
            if (size.minDimension >= 1f) {
                val travel = if (scroll.firstVisibleItemIndex == 0)
                    (scroll.firstVisibleItemScrollOffset / size.height).coerceIn(0f, 1f) else 1f
                renderEffect = material.value.frame(size.width, size.height, travel,
                    portraitFadeStart(size.height, caption().toFloat()), surface)
            }
        }
    }
    return drawWithCache {
        val edge = portraitFadeStart(size.height, caption().toFloat())
        val brush = Brush.verticalGradient(edge to surface.copy(0f), .83f to surface.copy(.87f), 1f to surface)
        onDrawWithContent {
            drawContent()
            drawRect(brush)
        }
    }
}

