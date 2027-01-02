package dev.yada.music

import androidx.compose.foundation.gestures.awaitEachGesture
import androidx.compose.foundation.gestures.awaitFirstDown
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.runtime.*
import androidx.compose.ui.Modifier
import androidx.compose.ui.MotionDurationScale
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.graphics.graphicsLayer
import androidx.compose.ui.input.nestedscroll.NestedScrollConnection
import androidx.compose.ui.input.nestedscroll.NestedScrollSource
import androidx.compose.ui.input.pointer.PointerEventPass
import androidx.compose.ui.input.pointer.pointerInput
import androidx.compose.ui.layout.onPlaced
import androidx.compose.ui.layout.onSizeChanged
import androidx.compose.ui.platform.LocalDensity
import androidx.compose.ui.platform.LocalLayoutDirection
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.LayoutDirection
import androidx.compose.ui.unit.Velocity
import kotlinx.coroutines.CoroutineScope
import kotlinx.coroutines.Job
import kotlinx.coroutines.launch
import kotlin.math.abs

internal val LocalMotionParent = compositionLocalOf<MotionNode?> { null }

@Stable
internal class MotionNode(val group: MotionGroup, val body: ElasticChain.Body) {
    val bounds = MotionBounds()
    var finger by mutableStateOf(Offset.Zero)
    var shear by mutableStateOf(Offset.Zero)
    var hasTouch = false
    var attached = false
    private var moving = false
    private var lit = false
    private var transformFrame by mutableIntStateOf(0)
    private var lightFrame by mutableIntStateOf(0)
    var lifted by mutableStateOf(false)
        private set

    fun observeTransform() = transformFrame
    fun observeLight() = lightFrame

    // Publish to independent draw phases. A displaced neighbour needs only
    // a transform. Redrawing every shadow, shader and root overlay on that
    // same tick would also re-record all stationary controls in a long shelf.
    fun publish(frame: Int) {
        val b = body
        val live = b.held || b.lift > 0f || abs(b.offset) > .01f || abs(b.pressure) > .001f
        if (!live && !moving) return
        transformFrame = frame
        moving = live
        if (!live) {
            finger = Offset.Zero
            shear = Offset.Zero
            hasTouch = false
        }
        lifted = live && group.contact && b.softness > 0f
        val highlight = b.softness > 0f && hasTouch && abs(b.pressure) >= .005f
        if (highlight || lit) lightFrame = frame
        lit = highlight
    }

    fun strike(energy: Float, along: Float = 0f) {
        if (attached && group.enabled) {
            group.chain.strike(body, energy, along)
            group.run()
        }
    }
}

// One frame callback for all visible masses in a group. Read the clock from
// layer/draw lambdas only. No composition or remeasurement on the physics path.
@Stable
internal class MotionGroup(
    val horizontal: Boolean,
    gap: Float,
    val density: Float,
    val sign: Float,
    private val scope: CoroutineScope,
    private val parent: MotionNode?
) : NestedScrollConnection {
    val chain = ElasticChain(gap)
    private val nodes = ArrayList<MotionNode>()
    private val scale = scope.coroutineContext[MotionDurationScale]
    val enabled get() = scale?.scaleFactor != 0f
    private var ticker: Job? = null
    var contact = false
        private set
    private var revision by mutableIntStateOf(0)
    private var frame = 0
    fun observe() = revision

    fun attach(node: MotionNode) {
        nodes.add(node)
        chain.attach(node.body)
        node.attached = true
    }

    fun detach(node: MotionNode) {
        node.attached = false
        nodes.remove(node)
        chain.detach(node.body)
        run()
    }

    fun touch() { contact = true }

    fun run() {
        if (ticker?.isActive == true || !chain.moving) return
        ticker = scope.launch {
            var last = System.nanoTime()
            while (chain.moving) {
                withFrameNanos { now ->
                    val rate = scale?.scaleFactor ?: 1f
                    if (rate <= 0f) chain.reset() else {
                        val impact = chain.advance((now - last) * 1e-9f / rate)
                        if (impact > .3f) parent?.strike(impact * .52f, impact * 68f)
                    }
                    if (!chain.moving && !chain.hasHeldBody) contact = false
                    last = now
                    revision = ++frame
                    for (i in nodes.indices) nodes[i].publish(frame)
                }
            }
        }
    }

    override fun onPostScroll(consumed: Offset, available: Offset, source: NestedScrollSource): Offset {
        // The scrolling host is already displacing every child. Sending a
        // second impulse on every delta introduces lag and changes the apparent
        // displacement when the refresh rate changes.
        if (contact && consumed != Offset.Zero) contact = false
        return Offset.Zero
    }

    override suspend fun onPreFling(available: Velocity): Velocity {
        val speed = if (horizontal) available.x else available.y
        val dp = speed / density
        if (enabled && abs(dp) > 350f) {
            val force = (abs(dp) / (abs(dp) + 1850f)).coerceAtMost(.8f)
            parent?.strike(force, (dp * .035f).coerceIn(-75f, 75f))
            // Do not inject extra scroll impulses back into child items on fling.
        }
        return Velocity.Zero
    }
}

@Composable
internal fun rememberMotionGroup(
    gap: Float = 3f, horizontal: Boolean = true, parent: MotionNode? = LocalMotionParent.current
): MotionGroup {
    val scope = rememberCoroutineScope()
    val density = LocalDensity.current.density
    val sign = if (horizontal && LocalLayoutDirection.current == LayoutDirection.Rtl) -1f else 1f
    return remember(gap, horizontal, density, sign, parent) {
        MotionGroup(horizontal, gap, density, sign, scope, parent)
    }
}

@Composable
internal fun rememberMotionNode(group: MotionGroup, index: Int, compression: Float): MotionNode {
    val node = remember(group, index, compression) { MotionNode(group, ElasticChain.Body(index, compression)) }
    DisposableEffect(node) {
        group.attach(node)
        onDispose { group.detach(node) }
    }
    return node
}

/** A passive slot handles movement of a whole shelf. A child can strike that
 * shelf, which then reacts against the shelves above and below it. */
@Composable
internal fun MotionSlot(group: MotionGroup, index: Int, modifier: Modifier = Modifier, content: @Composable () -> Unit) {
    val node = rememberMotionNode(group, index, 0f)
    Column(modifier.fillMaxWidth().motionLayer(node)) {
        CompositionLocalProvider(LocalMotionParent provides node, content = content)
    }
}

internal fun Modifier.motionLayer(node: MotionNode, interactive: Boolean = false): Modifier {
    val group = node.group
    val b = node.body
    val placed = if (interactive) this else onPlaced { node.bounds.coordinates = it }
    return placed.onSizeChanged {
        b.measure((if (group.horizontal) it.width else it.height) / group.density)
    }.graphicsLayer {
        node.observeTransform()
        val side = if (group.horizontal) b.offset * group.sign else 0f
        // Translate along the chain. Gravity is always vertical, independent
        // of reading direction. Passive slots don't stretch text or artwork.
        translationX = side * density
        translationY = ((if (group.horizontal) 0f else b.offset) - b.lift) * density
        val expansion = b.widening * .5f * density
        if (android.os.Build.VERSION.SDK_INT < 33) {
            scaleX = 1f + expansion / size.maxDimension.coerceAtLeast(1f)
            scaleY = scaleX
        }
        val contact = (node.finger.x / size.width.coerceAtLeast(1f) - .5f).coerceIn(-.5f, .5f)
        rotationZ = side * .145f + contact * b.strain * 14f
        // A shelf can itself be lifted by a pressed child. During inertial
        // scroll the viewport deliberately crops departing items.
        if (interactive || b.lift > 0f) node.bounds.fit(this, expansion.coerceAtLeast(0f))
    }
}

@Composable
internal fun Modifier.motionBody(
    group: MotionGroup, index: Int, compression: Float = .165f, enabled: Boolean = true
): Modifier {
    if (!group.enabled) return this
    if (LocalMotionBudget.current.light || compression <= .12f) {
        return if (enabled) touchSurface(compression) else this
    }
    val node = rememberMotionNode(group, index, compression)
    val b = node.body
    val observer = if (!enabled) Modifier else Modifier.pointerInput(node) {
        awaitEachGesture {
            val down = awaitFirstDown(false, PointerEventPass.Initial)
            val chain = group.chain
            node.hasTouch = true
            node.finger = down.position
            node.shear = Offset.Zero
            group.touch()
            chain.press(b)
            group.run()
            var cancelled = true
            try {
                while (true) {
                    val change = awaitPointerEvent(PointerEventPass.Final).changes.firstOrNull { it.id == down.id } ?: break
                    if (!change.previousPressed && change.pressed) continue
                    if (change.departed(size.width, size.height, viewConfiguration.touchSlop)) break
                    if (change.pressed && change.isConsumed) break
                    val delta = change.position - down.position
                    node.shear = contactShear(node.shear, change.position - node.finger, 18.dp.toPx())
                    node.finger = change.position
                    if (!change.pressed) {
                        cancelled = false
                        break
                    }
                    val along = if (group.horizontal) delta.x * group.sign else delta.y
                    chain.drag(b, along / density)
                    group.run()
                }
            } finally {
                chain.release(b, cancelled)
                group.run()
            }
        }
    }
    val surface = then(observer).releaseRoom(node.bounds) { node.lifted }
    return surface.motionLayer(node, interactive = true).contactLight(b.softness, { node.finger }, { node.shear }) {
        node.observeLight()
        if (b.softness > 0f && node.hasTouch) b.pressure else 0f
    }
}
