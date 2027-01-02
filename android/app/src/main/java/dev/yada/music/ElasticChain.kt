package dev.yada.music

import kotlin.math.abs
import kotlin.math.ceil
import kotlin.math.max
import kotlin.math.min
import kotlin.math.sqrt

// Maximum radial displacement, in dp. Used by both hit neighbours and
// the shader. Keep the same response for a button and a wide row.
internal fun pressRadius(softness: Float) =
    if (softness <= 0f) 0f else (2.3f + 26f * softness).coerceAtMost(8f)

/**
 * A short chain of masses tethered to layout slots. Units are dp and seconds.
 * Layout owns the rest positions, including during a resize or list reuse.
 * This integrator owns only residual motion, never the scroll/drag position.
 */
internal class ElasticChain(private val gap: Float) {
    class Body(val index: Int, val softness: Float) {
        var mass = 1f
            private set
        var extent = 48f
            private set
        var offset = 0f
        var speed = 0f
        var lift = 0f
        var rise = 0f
        var pressure = 0f
        var compressionRate = 0f
        var held = false
        var pull = 0f
        internal var force = 0f
        internal var start = 0f
        val strain get() = (softness * pressure).coerceIn(-.085f, .26f)
        val widening get() = 2f * pressRadius(softness) * pressure
        // A compliant mounting ring presses against its neighbour before
        // the visible surfaces would touch. Negative pressure opens a gap.
        val reach get() = (widening * .5f + pressure * 5.5f).coerceAtLeast(0f)

        fun measure(size: Float) {
            extent = size.coerceAtLeast(1f)
            mass = sqrt(extent / 64f).coerceIn(.75f, 2.1f)
        }

        internal fun reset() {
            held = false
            pressure = 0f
            compressionRate = 0f
            pull = 0f
            speed = 0f
            offset = 0f
            lift = 0f
            rise = 0f
        }
    }

    private val bodies = ArrayList<Body>()
    var moving = false
        private set
    val hasHeldBody get() = bodies.any { it.held }
    private var quiet = 0f

    fun attach(body: Body) {
        val at = bodies.indexOfFirst { it.index >= body.index }
        if (at < 0) bodies.add(body) else bodies.add(at, body)
    }

    fun detach(body: Body) {
        bodies.remove(body)
        if (body.held || body.offset != 0f) wake()
        body.reset()
    }

    fun reset() {
        for (i in bodies.indices) bodies[i].reset()
        moving = false
        quiet = 0f
    }

    private fun wake() {
        quiet = 0f
        moving = bodies.isNotEmpty()
    }

    fun press(body: Body) {
        body.held = true
        body.pull = body.offset
        body.compressionRate = max(body.compressionRate, 14f * (1f - body.pressure))
        body.rise = min(body.rise, 0f)
        wake()
    }

    fun drag(body: Body, dp: Float) {
        body.pull = dp / (1f + abs(dp) / 9f)
        wake()
    }

    fun release(body: Body, cancelled: Boolean) {
        if (!body.held) return
        body.held = false
        body.pull = 0f
        if (cancelled) {
            body.compressionRate = min(0f, body.compressionRate)
        } else {
            // Preserve the impulse of a tap shorter than a display frame.
            body.compressionRate = max(body.compressionRate, 33f * (1f - body.pressure))
            body.rise = (94f + 86f * body.pressure) / sqrt(body.mass)
        }
        wake()
    }

    fun strike(body: Body, energy: Float, along: Float = 0f) {
        if (body.held) return
        val strength = energy.coerceIn(0f, 1f)
        body.speed = (body.speed + along / body.mass).coerceIn(-220f, 220f)
        body.rise = max(body.rise, 150f * strength / sqrt(body.mass))
        body.compressionRate = max(body.compressionRate, 15f * strength)
        wake()
    }

    fun scroll(delta: Float) {
        if (abs(delta) < .005f) return
        // React to actual consumed displacement. The item under a finger
        // keeps its lock while heavier free items lag and catch up.
        for (i in bodies.indices) {
            val b = bodies[i]
            if (!b.held) {
                val impulse = -delta.coerceIn(-32f, 32f) * (2.6f + 2f * b.mass)
                b.speed = (b.speed + impulse).coerceIn(-158f, 158f)
            }
        }
        wake()
    }

    // Semi-implicit Euler with a bounded substep. A slow frame can't introduce
    // an explosive spring impulse or a leap across the display after resume.
    fun advance(seconds: Float): Float {
        if (!moving || seconds <= 0f || !seconds.isFinite()) return 0f
        val time = min(seconds, .05f)
        val count = ceil(time * 180f).toInt().coerceAtLeast(1)
        var impact = 0f
        repeat(count) {
            if (moving) impact = max(impact, step(time / count))
        }
        return impact
    }

    private fun step(dt: Float): Float {
        var impact = 0f
        var active = false
        var holding = false
        for (i in bodies.indices) {
            val b = bodies[i]
            b.start = b.offset
            holding = holding || b.held
            val target = if (b.held) 1f else 0f
            val stiffness = if (b.held) 1500f else 620f
            val damping = if (b.held) 53f else 21f
            b.compressionRate += ((target - b.pressure) * stiffness - damping * b.compressionRate) * dt
            b.pressure = (b.pressure + dt * b.compressionRate).coerceIn(-.36f, 1.2f)
            if (b.lift > 0f || b.rise > 0f) {
                b.rise -= 1830f * dt
                b.lift += b.rise * dt
                if (b.lift <= 0f) {
                    val speed = -b.rise
                    b.lift = 0f
                    b.rise = if (speed > 95f && !b.held) speed * .16f else 0f
                    if (speed > 105f && !b.held) {
                        // A landing compresses the support and sends a small,
                        // heavily damped pulse to immediate neighbours once.
                        b.compressionRate += speed * .026f
                        impact = max(impact, speed / 210f)
                        if (i > 0) transmit(b, bodies[i - 1], -speed)
                        if (i < bodies.lastIndex) transmit(b, bodies[i + 1], speed)
                    }
                }
            }
            b.force = if (b.held) 1960f * (b.pull - b.offset) - 82f * b.speed
                      else -470f * b.offset - 32f * sqrt(b.mass) * b.speed
            if (i > 0) {
                val a = bodies[i - 1]
                if (a.index + 1 == b.index) {
                    val coupling = (b.offset - a.offset) * 90f + (b.speed - a.speed) * 10f
                    a.force += coupling
                    b.force -= coupling
                }
            }
        }
        for (i in bodies.indices) {
            val b = bodies[i]
            b.speed = (b.speed + b.force / b.mass * dt).coerceIn(-270f, 270f)
            b.offset += b.speed * dt
        }
        // Sweep both ways to avoid bias in a closely spaced row.
        for (i in 1 until bodies.size) resolve(bodies[i - 1], bodies[i])
        for (i in bodies.lastIndex downTo 1) resolve(bodies[i - 1], bodies[i])
        for (i in bodies.indices) {
            val b = bodies[i]
            b.offset = b.offset.coerceIn(-15f, 15f)
            if (abs(b.offset - b.start) > dt * .25f || b.lift > 0f || b.rise != 0f ||
                abs(b.compressionRate) > .028f || abs(b.pressure - (if (b.held) 1f else 0f)) > .002f) active = true
        }
        quiet = if (active) 0f else quiet + dt
        if (quiet >= .055f) {
            if (!holding) reset() else moving = false
        }
        return impact.coerceAtMost(1f)
    }

    private fun transmit(source: Body, target: Body, speed: Float) {
        if (target.held || abs(target.index - source.index) != 1) return
        // Damped one-way ripple that never exceeds the landing threshold to ping-pong back.
        target.speed += speed * .14f / target.mass
        target.rise = max(target.rise, abs(speed) * .12f / sqrt(target.mass))
    }

    private fun resolve(a: Body, b: Body) {
        if (a.index + 1 != b.index) return
        val overlap = a.offset - b.offset + a.reach + b.reach - gap
        if (overlap <= 0f) return
        val invA = if (a.held) 0f else 1f / a.mass
        val invB = if (b.held) 0f else 1f / b.mass
        val sum = invA + invB
        if (sum <= 0f) return
        a.offset -= overlap * invA / sum
        b.offset += overlap * invB / sum
        val closing = a.speed - b.speed
        if (closing > 0f) {
            // Heavily damped collision (e = 0.05): transfers momentum without bouncing back and forth.
            val impulse = closing * 1.05f / sum
            a.speed -= impulse * invA
            b.speed += impulse * invB
        }
    }
}
