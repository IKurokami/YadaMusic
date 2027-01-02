package dev.yada.music

import android.graphics.RuntimeShader
import android.os.Build
import androidx.annotation.RequiresApi
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.BoxScope
import androidx.compose.foundation.layout.Spacer
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.runtime.*
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clipToBounds
import androidx.compose.ui.draw.drawBehind
import androidx.compose.ui.draw.drawWithContent
import androidx.compose.ui.geometry.Rect
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.graphics.asComposeRenderEffect
import androidx.compose.ui.graphics.drawscope.DrawScope
import androidx.compose.ui.graphics.drawscope.clipRect
import androidx.compose.ui.graphics.drawscope.translate
import androidx.compose.ui.graphics.layer.GraphicsLayer
import androidx.compose.ui.graphics.layer.drawLayer
import androidx.compose.ui.layout.LayoutCoordinates
import androidx.compose.ui.layout.onGloballyPositioned
import androidx.compose.ui.layout.onPlaced
import androidx.compose.ui.unit.IntSize
import androidx.compose.ui.graphics.GraphicsContext
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.ui.layout.boundsInWindow
import androidx.compose.ui.platform.LocalGraphicsContext
import kotlin.math.floor

// First + Last live in page-local pixels. Invert the interpolated box at each
// output pixel and fetch both inputs from a packed pair of retained RenderNodes.
// Text switches type metrics without stretching glyphs. Neither input is ever
// copied to a Bitmap or read back from the GPU.
private const val FlipProgram = """
    uniform shader atlas;
    uniform float4 first;
    uniform float4 last;
    uniform float4 sizes;
    uniform float phase;
    uniform float textMode;
    uniform float sleeve;
    uniform float2 clearance;

    half4 samplePanel(float2 px, float2 origin, float2 extent) {
        if (any(lessThan(px, float2(0))) || any(greaterThanEqual(px, extent))) return half4(0);
        return atlas.eval(origin + clamp(px, float2(0.5), extent - 0.5));
    }

    half4 main(float2 px) {
        float4 box = mix(first, last, phase);
        box.xy += clearance;
        float2 uv = (px - box.xy) / box.zw;
        float pulse = 4.0 * phase * (1.0 - phase);
        float blend = smoothstep(0.24, 0.76, phase);
        float2 a;
        float2 b;
        if (textMode > 0.5) {
            // Follow the optical centre, with uniform scaling for each font.
            float scale = clamp(last.w / first.w, 0.48, 2.2);
            blend = smoothstep(0.46, 0.54, phase);
            float2 anchor = float2(textMode > 1.5 ? 0.0 : 0.5, 0.5);
            float2 local = px - box.xy - anchor * box.zw;
            a = local / mix(1.0, scale, phase) + anchor * sizes.xy;
            b = local / mix(1.0 / scale, 1.0, phase) + anchor * sizes.zw;
            // Register the ink of identically shaped lines before blending.
            float aspect = first.z * last.w / (last.z * first.w);
            if (aspect > 0.82 && aspect < 1.22) {
                a = uv * sizes.xy;
                b = uv * sizes.zw;
            } else {
                // Different truncation or line breaks must never double-print.
                blend = step(0.5, phase);
            }
        } else {
            if (any(lessThan(uv, float2(0))) || any(greaterThanEqual(uv, float2(1)))) return half4(0);
            float2 q = uv - 0.5;
            float strain = pulse * (1.0 - 4.0 * q.x * q.x) * (1.0 - 4.0 * q.y * q.y);
            q *= 1.0 - 0.055 * strain;
            float ratio = box.z / box.w;
            float ra = ratio * sizes.y / sizes.x;
            float rb = ratio * sizes.w / sizes.z;
            a = (0.5 + q * min(float2(1), float2(ra, 1.0 / ra))) * sizes.xy;
            b = (0.5 + q * min(float2(1), float2(rb, 1.0 / rb))) * sizes.zw;
        }
        half4 result;
        if (blend <= 0.0) result = samplePanel(a, float2(1, 1), sizes.xy);
        else if (blend >= 1.0) result = samplePanel(b, float2(sizes.x + 3.0, 1), sizes.zw);
        else result = mix(samplePanel(a, float2(1, 1), sizes.xy),
                          samplePanel(b, float2(sizes.x + 3.0, 1), sizes.zw), half(blend));
        if (sleeve > 0.5) {
            float radius = 0.22 * min(box.z, box.w) * (1.0 - smoothstep(0.25, 0.9, phase));
            float2 edge = abs(px - box.xy - box.zw * 0.5) - box.zw * 0.5 + radius;
            float outside = length(max(edge, float2(0))) + min(max(edge.x, edge.y), 0.0) - radius;
            result *= half(clamp(0.5 - outside, 0.0, 1.0));
        }
        float rim = max(0.0, 1.0 - abs(uv.x + uv.y * 0.32 - phase * 1.7 + 0.18) * 4.0);
        result.rgb = mix(result.rgb, half3(result.a), half(0.095 * pulse * rim * max(0.0, 1.0 - textMode)));
        return result;
    }
"""

@RequiresApi(33)
private class FlipEffect {
    private val shader = RuntimeShader(FlipProgram)

    fun update(first: Rect, last: Rect, a: IntSize, b: IntSize, t: Float, key: String, shift: Offset): androidx.compose.ui.graphics.RenderEffect {
        shader.setFloatUniform("first", first.left, first.top, first.width, first.height)
        shader.setFloatUniform("last", last.left, last.top, last.width, last.height)
        shader.setFloatUniform("sizes", a.width.toFloat(), a.height.toFloat(), b.width.toFloat(), b.height.toFloat())
        shader.setFloatUniform("phase", t)
        shader.setFloatUniform("clearance", shift.x, shift.y)
        shader.setFloatUniform("sleeve", if (key == "player") 1f else 0f)
        shader.setFloatUniform("textMode", if (key.startsWith("title:player")) 2f else if (key.startsWith("title:")) 1f else 0f)
        return android.graphics.RenderEffect.createRuntimeShaderEffect(shader, "atlas").asComposeRenderEffect()
    }
}

private class Endpoint(val owner: FlipPage) {
    var layer: GraphicsLayer? by mutableStateOf(null)
    var coordinates: LayoutCoordinates? = null
    var partner by mutableStateOf<FlightPair?>(null)
    var anchor by mutableStateOf<FlightAnchor?>(null)

    fun measure(window: Rect) {
        val root = owner.coordinates
        val item = coordinates
        anchor = if (root == null || item == null || !item.isAttached || !root.isAttached ||
            window.isEmpty || item.size.width <= 0 || item.size.height <= 0) null
        else {
            val full = root.localBoundingBoxOf(item, clipBounds = false)
            if (!full.overlaps(window)) null else
                flightAnchor(full, root.localBoundingBoxOf(item, clipBounds = true), window)
        }
    }
}

// A single atlas exists only for a matched, visible, travelling pair. Rows
// and shelves that are merely precomposed don't allocate an output texture.
private class FlightPair(
    val key: String, val a: Endpoint, val b: Endpoint, private val graphics: GraphicsContext
) {
    private var stage: GraphicsLayer? = null
    private var packedFrom = IntSize.Zero
    private var packedTo = IntSize.Zero
    private val effect = lazy(LazyThreadSafetyMode.NONE) { if (Build.VERSION.SDK_INT >= 33) FlipEffect() else null }
    val visible get() = a.anchor != null && b.anchor != null
    val coverKey = when {
        key.startsWith("title:player") -> "player"
        key.startsWith("title:entry:") -> "art:" + key.removePrefix("title:entry:")
        key.startsWith("title:") -> "art:" + key.removePrefix("title:")
        else -> null
    }

    fun release() {
        a.partner = null
        b.partner = null
        stage?.let(graphics::releaseGraphicsLayer)
        stage = null
        // An endpoint owns no texture outside an active match. In particular
        // scrolling a catalogue of cards never needs to record every label.
        a.layer?.let(graphics::releaseGraphicsLayer)
        b.layer?.let(graphics::releaseGraphicsLayer)
        a.layer = null
        b.layer = null
    }

    @RequiresApi(33)
    fun draw(scope: DrawScope, frame: FlightFrame, t: Float) = with(scope) {
        val source = a.layer ?: return@with
        val target = b.layer ?: return@with
        val from = source.size
        val to = target.size
        if (from.width < 1 || from.height < 1 || to.width < 1 || to.height < 1) return@with
        val first = a.anchor?.full ?: return@with
        val last = b.anchor?.full ?: return@with
        val output = stage ?: graphics.createGraphicsLayer().also { stage = it }
        if (packedFrom != from || packedTo != to) {
            val bounds = IntSize(from.width + to.width + 4, maxOf(from.height, to.height) + 4)
            output.record(size = bounds) {
                translate(1f, 1f) {
                    clipRect(0f, 0f, from.width.toFloat(), from.height.toFloat()) { drawLayer(source) }
                }
                translate(from.width + 3f, 1f) {
                    clipRect(0f, 0f, to.width.toFloat(), to.height.toFloat()) { drawLayer(target) }
                }
            }
            packedFrom = from
            packedTo = to
        }
        val aperture = frame.visible
        val left = floor(aperture.left) - 1f
        val top = floor(aperture.top) - 1f
        output.renderEffect = effect.value?.update(first.translate(-left, -top), last.translate(-left, -top),
            from, to, t, key, frame.shift)
        clipRect(aperture.left, aperture.top, aperture.right, aperture.bottom) {
            translate(left, top) { drawLayer(output) }
        }
    }
}

internal class FlipScene(
    first: Any, last: Any, private val progress: State<() -> Float>, private val graphics: GraphicsContext
) {
    private var first = first
    private var last = last
    val travelling by derivedStateOf { progress.value().let { it > 0f && it < 1f } }
    private val pages = HashMap<Any, MutableMap<String, Endpoint>>()
    private val pairs = mutableStateMapOf<String, FlightPair>()
    private var window by mutableStateOf(Rect.Zero)

    // Keep registrations through interrupted transitions. Only changed
    // matches need a draw invalidation, not a recomposition of both lists.
    fun select(from: Any, to: Any) {
        if (first == from && last == to) return
        for (pair in pairs.values) pair.release()
        pairs.clear()
        first = from
        last = to
        if (from == to) return
        val a = pages[from] ?: return
        val b = pages[to] ?: return
        val fewer = if (a.size < b.size) a else b
        for (key in fewer.keys) if (key in a && key in b) match(key)
    }

    fun updateWindow(host: LayoutCoordinates) {
        val clipped = host.boundsInWindow()
        val bounds = if (clipped.isEmpty) Rect.Zero else {
            val start = host.windowToLocal(clipped.topLeft)
            val end = host.windowToLocal(clipped.bottomRight)
            Rect(start, end).intersect(Rect(0f, 0f, host.size.width.toFloat(), host.size.height.toFloat()))
        }
        if (bounds == window) return
        window = bounds
        for (pair in pairs.values) {
            pair.a.measure(bounds)
            pair.b.measure(bounds)
        }
    }

    private fun match(key: String) {
        if (first == last) return
        pairs.remove(key)?.release()
        val a = pages[first]?.get(key) ?: return
        val b = pages[last]?.get(key) ?: return
        val pair = FlightPair(key, a, b, graphics)
        a.measure(window)
        b.measure(window)
        a.partner = pair
        b.partner = pair
        pairs[key] = pair
    }

    @Composable
    fun Modifier.participant(owner: FlipPage, key: String): Modifier {
        val node = remember(owner, key) { Endpoint(owner) }
        DisposableEffect(this@FlipScene, key, node) {
            val registry = pages.getOrPut(owner.id) { HashMap() }
            registry[key] = node
            if (owner.id == first || owner.id == last) match(key)
            onDispose {
                if (registry[key] === node) {
                    registry.remove(key)
                    if (registry.isEmpty()) pages.remove(owner.id)
                    if (owner.id == first || owner.id == last) match(key)
                }
            }
        }
        // An unmatched item only keeps a handle to its coordinates. It
        // doesn't need a global position notification on every scroll.
        val geometry = if (node.partner == null) onPlaced { node.coordinates = it }
        else onGloballyPositioned { coordinates ->
            node.coordinates = coordinates
            node.measure(window)
        }
        return geometry.drawWithContent {
            val pair = node.partner
            if (pair == null || !pair.visible) {
                drawContent()
                return@drawWithContent
            }
            val flying = travelling
            val recorded = node.layer
            val layer = recorded ?: graphics.createGraphicsLayer()
            if (!flying || recorded == null || node === pair.b) {
                layer.record { this@drawWithContent.drawContent() }
                if (recorded == null) node.layer = layer
            }
            if (!flying) drawLayer(layer)
        }
    }

    private fun frame(pair: FlightPair, t: Float, gap: Float): FlightFrame? {
        val from = pair.a.anchor ?: return null
        val to = pair.b.anchor ?: return null
        val key = pair.key
        val cover = pair.coverKey?.let { pairs[it] }
        val artStart = cover?.a?.anchor?.visible
        val artEnd = cover?.b?.anchor?.visible
        val shift = if (artStart == null || artEnd == null) Offset.Zero else {
            val anchor = if (key == "title:playerArtist") pairs["title:player"] else null
            titleClearance(anchor?.a?.anchor?.visible ?: from.visible, anchor?.b?.anchor?.visible ?: to.visible,
                artStart, artEnd, t, gap, window.right)
        }
        return flightFrame(from, to, t, window, shift)
    }

    fun companionAlpha(key: String, owner: FlipPage): Float {
        val pair = pairs[key] ?: return 1f
        if (!pair.visible) return 1f
        val t = progress.value().coerceIn(0f, 1f)
        val distance = if (owner.id == first) t else 1f - t
        return companionOpacity(distance)
    }

    fun playerLabelTravel(t: Float, gap: Float): Float {
        if (t >= 1f || t <= 0f) return 0f
        val label = pairs["title:playerArtist"]?.takeIf { it.visible } ?: pairs["title:player"] ?: return 0f
        val rect = frame(label, t, gap)?.visible ?: return 0f
        return rect.bottom - (label.b.anchor?.visible?.bottom ?: return 0f)
    }

    @RequiresApi(33)
    fun render(scope: DrawScope, t: Float) {
        if (!travelling || window.isEmpty) return
        for (pair in pairs.values) {
            val path = frame(pair, t, scope.density * 4f) ?: continue
            pair.draw(scope, path, t)
        }
    }
}

// The title travels around the lower-right corner when its anchor switches
// between a row and a centred cover. The same path is used in reverse.
internal fun titleClearance(
    first: Rect, last: Rect, artFirst: Rect, artLast: Rect, t: Float, gap: Float, right: Float = Float.POSITIVE_INFINITY
): Offset {
    val forward = first.left >= artFirst.right - 1f && last.top >= artLast.bottom - 1f
    val reverse = last.left >= artLast.right - 1f && first.top >= artFirst.bottom - 1f
    if ((!forward && !reverse) || t <= 0f || t >= 1f) return Offset.Zero
    val s = if (forward) t else 1f - t
    fun ease(u: Float) = u.coerceIn(0f, 1f).let { it * it * (3f - 2f * it) }
    val art = androidx.compose.ui.geometry.lerp(artFirst, artLast, t)
    val label = androidx.compose.ui.geometry.lerp(first, last, t)
    val margin = gap * 4f * t * (1f - t)
    val side = (art.right + margin - label.left).coerceAtLeast(0f)
    val below = (art.bottom + margin - label.top).coerceAtLeast(0f)
    // Long titles have less space to the right. Move below the cover
    // earlier so that crossing the corner never sends ink out of the window.
    val initial = if (forward) artFirst.right + first.width else artLast.right + last.width
    val final = if (forward) artLast.right + last.width else artFirst.right + first.width
    val clearance = ((right - initial) / (final - initial + 4f * gap).coerceAtLeast(1f)).coerceIn(.001f, .19f)
    return Offset(side * (1f - ease((s - clearance) / .27f)), below * ease(s / clearance))
}

// Supporting text stays in its slot. Do not let a travelling title cross
// it when the label's route turns the corner around the artwork.
internal fun companionOpacity(distance: Float): Float {
    val rest = (1f - distance * 16f).coerceIn(0f, 1f)
    return rest * rest * (3f - 2f * rest)
}

@Composable
internal fun Modifier.titleCompanion(key: String?): Modifier {
    if (key == null) return this
    val scene = LocalFlipScene.current ?: return this
    val owner = LocalFlipPage.current ?: return this
    val id = "title:$key"
    return graphicsLayer { alpha = scene.companionAlpha(id, owner) }
}

internal class FlipPage(val id: Any) {
    var coordinates: LayoutCoordinates? = null
}

internal val LocalFlipScene = compositionLocalOf<FlipScene?> { null }
private val LocalFlipPage = compositionLocalOf<FlipPage?> { null }

@Composable
internal fun FlipHost(
    first: Any, last: Any, progress: () -> Float, modifier: Modifier = Modifier,
    content: @Composable BoxScope.() -> Unit
) {
    val clock = rememberUpdatedState(progress)
    val graphics = LocalGraphicsContext.current
    val scene = remember(graphics) {
        if (Build.VERSION.SDK_INT < 33) null else FlipScene(first, last, clock, graphics)
    }
    if (scene != null) SideEffect { scene.select(first, last) }
    val host = if (scene == null) modifier else modifier.onGloballyPositioned(scene::updateWindow)
    Box(host.fillMaxSize().clipToBounds()) {
        CompositionLocalProvider(LocalFlipScene provides scene) { content() }
        if (scene != null && Build.VERSION.SDK_INT >= 33) {
            Spacer(Modifier.matchParentSize().graphicsLayer().drawBehind {
                if (scene.travelling) scene.render(this, clock.value().coerceIn(0f, 1f))
            })
        }
    }
}

@Composable
internal fun FlipSurface(id: Any, modifier: Modifier, content: @Composable BoxScope.() -> Unit) {
    val page = remember(id) { FlipPage(id) }
    Box(modifier.onPlaced { page.coordinates = it }) {
        CompositionLocalProvider(LocalFlipPage provides page) { content() }
    }
}

@Composable
internal fun Modifier.flight(key: String): Modifier {
    val scene = LocalFlipScene.current ?: return this
    val page = LocalFlipPage.current ?: return this
    return with(scene) { this@flight.participant(page, key) }
}
