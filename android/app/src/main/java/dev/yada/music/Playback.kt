@file:androidx.annotation.OptIn(androidx.media3.common.util.UnstableApi::class)

package dev.yada.music

import android.app.PendingIntent
import android.content.Context
import android.content.Intent
import androidx.media3.common.AudioAttributes
import androidx.media3.common.C
import androidx.media3.common.PlaybackParameters
import androidx.media3.common.audio.AudioProcessor
import androidx.media3.common.audio.AudioProcessor.AudioFormat
import androidx.media3.common.audio.BaseAudioProcessor
import androidx.media3.common.audio.SonicAudioProcessor
import androidx.media3.exoplayer.DefaultRenderersFactory
import androidx.media3.exoplayer.ExoPlayer
import androidx.media3.exoplayer.audio.AudioSink
import androidx.media3.exoplayer.audio.DefaultAudioSink
import androidx.media3.session.MediaSession
import androidx.media3.session.MediaSessionService
import java.nio.ByteBuffer
import kotlinx.coroutines.*
import kotlinx.coroutines.flow.MutableStateFlow

internal object Native {
    init { System.loadLibrary("yada") }

    external fun shuffle(artists: Array<String>, albums: Array<String>, previous: Int): IntArray
    external fun diffuse(pixels: IntArray)
    external fun preset(id: Int): IntArray
    external fun speed(settings: IntArray): Int
    external fun create(): Long
    external fun destroy(handle: Long)
    external fun enableSpectrum(active: Boolean)
    external fun readSpectrum(output: FloatArray)
    external fun configure(handle: Long, settings: IntArray)
    external fun render(handle: Long, input: ByteBuffer, offset: Int, output: ByteBuffer, frames: Int, channels: Int)
    external fun lyrics(source: String): IntArray
}

internal object Studio {
    val settings = MutableStateFlow(Native.preset(0))

    fun load(context: Context) {
        val saved = context.getSharedPreferences("studio", Context.MODE_PRIVATE)
            .getString("mix", null)?.split(',')?.mapNotNull { it.toIntOrNull() }
        if (saved?.size == 15 && saved.first() in 0..9) settings.value = saved.toIntArray()
    }

    fun update(context: Context, mix: IntArray) {
        settings.value = mix
        context.getSharedPreferences("studio", Context.MODE_PRIVATE)
            .edit().putString("mix", mix.joinToString(",")).apply()
    }
}

// Studio uses a 48 kHz clock. Sonic forgets the requested rate on reset.
private class MixRate(private val sonic: SonicAudioProcessor = SonicAudioProcessor()) :
    AudioProcessor by sonic {
    override fun configure(inputAudioFormat: AudioFormat): AudioFormat {
        sonic.setOutputSampleRateHz(48000)
        return sonic.configure(inputAudioFormat)
    }
}

private class StudioProcessor : BaseAudioProcessor() {
    private var handle = 0L
    private var last: IntArray? = null

    override fun onConfigure(inputAudioFormat: AudioFormat): AudioFormat {
        if (inputAudioFormat.channelCount !in 1..2) return AudioFormat.NOT_SET
        if (inputAudioFormat.encoding != C.ENCODING_PCM_16BIT || inputAudioFormat.sampleRate != 48000)
            throw AudioProcessor.UnhandledAudioFormatException(inputAudioFormat)
        return AudioFormat(48000, 2, C.ENCODING_PCM_16BIT)
    }

    override fun onFlush() {
        Native.destroy(handle)
        handle = 0L
        last = null
    }

    override fun queueInput(inputBuffer: ByteBuffer) {
        val frames = inputBuffer.remaining() / inputAudioFormat.bytesPerFrame
        if (frames == 0) return
        if (handle == 0L) handle = Native.create()
        val settings = Studio.settings.value
        if (settings !== last) {
            Native.configure(handle, settings)
            last = settings
        }
        val output = replaceOutputBuffer(frames * 4)
        Native.render(handle, inputBuffer, inputBuffer.position(), output, frames, inputAudioFormat.channelCount)
        inputBuffer.position(inputBuffer.position() + frames * inputAudioFormat.bytesPerFrame)
        output.limit(frames * 4)
    }
}

class PlaybackService : MediaSessionService() {
    private val scope = CoroutineScope(SupervisorJob() + Dispatchers.Main.immediate)
    private lateinit var session: MediaSession

    override fun onCreate() {
        super.onCreate()
        Studio.load(this)
        val factory = object : DefaultRenderersFactory(this) {
            override fun buildAudioSink(
                context: Context, enableFloatOutput: Boolean, enableAudioTrackPlaybackParams: Boolean
            ): AudioSink = DefaultAudioSink.Builder(context)
                .setAudioProcessors(arrayOf(MixRate(), StudioProcessor()))
                .build()
        }
        val player = ExoPlayer.Builder(this, factory)
            .setAudioAttributes(AudioAttributes.DEFAULT, true)
            .setHandleAudioBecomingNoisy(true)
            .setWakeMode(C.WAKE_MODE_LOCAL)
            .build()
        val open = PendingIntent.getActivity(this, 0, Intent(this, MainActivity::class.java),
            PendingIntent.FLAG_IMMUTABLE or PendingIntent.FLAG_UPDATE_CURRENT)
        session = MediaSession.Builder(this, player).setSessionActivity(open).build()
        scope.launch {
            Studio.settings.collect {
                val speed = Native.speed(it) / 100f
                player.playbackParameters = PlaybackParameters(speed, if (it[3] == 1) 1f else speed)
            }
        }
    }

    override fun onGetSession(controllerInfo: MediaSession.ControllerInfo) = session

    override fun onDestroy() {
        scope.cancel()
        session.player.release()
        session.release()
        super.onDestroy()
    }
}
