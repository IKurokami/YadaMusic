@file:androidx.annotation.OptIn(androidx.media3.common.util.UnstableApi::class)

package dev.yada.music

import android.app.PendingIntent
import android.content.Context
import android.content.Intent
import android.net.Uri
import android.os.Handler
import android.os.Looper
import androidx.media3.common.AudioAttributes
import androidx.media3.common.C
import androidx.media3.common.MediaItem
import androidx.media3.common.PlaybackParameters
import androidx.media3.common.Timeline
import androidx.media3.common.audio.AudioProcessor
import androidx.media3.common.audio.AudioProcessor.AudioFormat
import androidx.media3.common.audio.BaseAudioProcessor
import androidx.media3.common.audio.SonicAudioProcessor
import androidx.media3.datasource.BaseDataSource
import androidx.media3.datasource.DataSource
import androidx.media3.datasource.DataSpec
import androidx.media3.datasource.DefaultHttpDataSource
import androidx.media3.datasource.TransferListener
import androidx.media3.exoplayer.DefaultRenderersFactory
import androidx.media3.exoplayer.ExoPlayer
import androidx.media3.exoplayer.audio.AudioSink
import androidx.media3.exoplayer.audio.DefaultAudioSink
import androidx.media3.exoplayer.drm.DrmSessionManagerProvider
import androidx.media3.exoplayer.hls.HlsMediaSource
import androidx.media3.exoplayer.source.CompositeMediaSource
import androidx.media3.exoplayer.source.DefaultMediaSourceFactory
import androidx.media3.exoplayer.source.MediaPeriod
import androidx.media3.exoplayer.source.MediaSource
import androidx.media3.exoplayer.source.ProgressiveMediaSource
import androidx.media3.exoplayer.upstream.Allocator
import androidx.media3.exoplayer.upstream.LoadErrorHandlingPolicy
import androidx.media3.session.MediaSession
import androidx.media3.session.MediaSessionService
import java.io.IOException
import java.io.InputStream
import java.net.URL
import java.nio.ByteBuffer
import javax.net.ssl.HttpsURLConnection
import kotlin.math.pow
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

// Native Android replacement for backend/src/stream.rs + src/audio/stream.cpp.
// Uses googlevideo `&range=` chunking (64 KB first chunk, 256 KB after),
// secondHost failover, and automatic lease refresh on HTTP 401/403.
private class YtGooglevideoDataSource(
    @Volatile private var lease: YtStreamLease
) : BaseDataSource(true) {
    private var dataSpec: DataSpec? = null
    private var conn: HttpsURLConnection? = null
    private var input: InputStream? = null
    private var pos = 0L
    private var endInclusive = -1L
    private var chunkEnd = -1L
    private var firstChunk = true
    private var usedSecondHost = false
    private var renewals = 0
    private var opened = false
    private var activeUrl = lease.url

    override fun open(dataSpec: DataSpec): Long {
        this.dataSpec = dataSpec
        transferInitializing(dataSpec)
        pos = dataSpec.position
        val total = lease.contentLength
        if (total <= 0L) throw IOException("Luồng phát thiếu kích thước tệp.")
        if (pos >= total) {
            opened = true
            transferStarted(dataSpec)
            return 0L
        }
        endInclusive = if (dataSpec.length != C.LENGTH_UNSET.toLong()) {
            minOf(total - 1L, pos + dataSpec.length - 1L)
        } else {
            total - 1L
        }
        firstChunk = pos == 0L
        activeUrl = lease.url
        openNextChunk()
        opened = true
        transferStarted(dataSpec)
        return (endInclusive - pos + 1L).coerceAtLeast(0L)
    }

    private fun openNextChunk() {
        closeConnection()
        val chunkSize = if (firstChunk) 64L * 1024L else 256L * 1024L
        firstChunk = false
        val targetEnd = minOf(endInclusive, pos + chunkSize - 1L)
        var lastError: IOException? = null
        repeat(3) {
            if (lease.expiresAtMs <= System.currentTimeMillis() + 5_000L && renewals < 2) {
                if (!tryRefreshLease()) throw IOException("Luồng phát đã hết hạn.")
            }
            val chunkUrl = "$activeUrl&range=$pos-$targetEnd"
            var candidate: HttpsURLConnection? = null
            try {
                val u = URL(chunkUrl)
                if (u.protocol != "https" || !YtPolicy.isValidMediaOrigin(activeUrl)) {
                    throw IOException("Nguồn phát không hợp lệ.")
                }
                candidate = (u.openConnection() as HttpsURLConnection).apply {
                    instanceFollowRedirects = false
                    connectTimeout = 7000
                    readTimeout = 15000
                    requestMethod = "GET"
                    setRequestProperty("User-Agent", lease.userAgent)
                    setRequestProperty("Accept-Encoding", "identity")
                }
                val code = candidate.responseCode
                if (code == 200 || code == 206) {
                    conn = candidate
                    input = candidate.inputStream
                    chunkEnd = targetEnd
                    return
                }
                candidate.disconnect()
                if (code == 401 || code == 403) {
                    if (renewals < 2 && tryRefreshLease()) return@repeat
                    YtBackend.resolver.markRefused(lease.videoId)
                    throw IOException("Máy chủ từ chối luồng phát (HTTP $code).")
                }
                throw IOException("Máy chủ phát nhạc trả về HTTP $code.")
            } catch (e: IOException) {
                candidate?.disconnect()
                lastError = e
                if (!usedSecondHost) {
                    val alt = YtPolicy.secondHost(activeUrl)
                    if (alt != null) {
                        usedSecondHost = true
                        activeUrl = alt
                        return@repeat
                    }
                }
                throw e
            }
        }
        throw lastError ?: IOException("Không tải được dữ liệu âm thanh.")
    }

    private fun tryRefreshLease(): Boolean {
        val fresh = runCatching {
            runBlocking {
                YtBackend.resolver.resolve(lease.videoId, forceRefresh = true)
            }
        }.getOrNull() ?: return false
        if (fresh.isHls || fresh.itag != lease.itag || fresh.contentLength != lease.contentLength) {
            return false
        }
        renewals++
        lease = fresh
        activeUrl = fresh.url
        usedSecondHost = false
        return true
    }

    override fun read(buffer: ByteArray, offset: Int, length: Int): Int {
        if (length == 0) return 0
        if (pos > endInclusive) return C.RESULT_END_OF_INPUT
        while (pos <= endInclusive) {
            if (input == null || pos > chunkEnd) {
                openNextChunk()
            }
            val remainingInChunk = (chunkEnd - pos + 1L).toInt()
            val toRead = minOf(length, remainingInChunk)
            val n = input!!.read(buffer, offset, toRead)
            if (n < 0) {
                if (pos <= chunkEnd) throw IOException("Kết nối luồng phát bị ngắt sớm.")
                closeConnection()
                continue
            }
            pos += n
            bytesTransferred(n)
            return n
        }
        return C.RESULT_END_OF_INPUT
    }

    override fun getUri(): Uri? = dataSpec?.uri

    private fun closeConnection() {
        runCatching { input?.close() }
        runCatching { conn?.disconnect() }
        input = null
        conn = null
    }

    override fun close() {
        closeConnection()
        dataSpec = null
        if (opened) {
            opened = false
            transferEnded()
        }
    }
}

private val activeGainDb = MutableStateFlow(0f)

// Lazily resolves `ytm://<videoId>` to either a progressive googlevideo DataSource
// or an HLS MediaSource (itag 234) right when ExoPlayer prepares the track.
private class YtLazyMediaSource(
    private val originalItem: MediaItem,
    private val videoId: String
) : CompositeMediaSource<Unit>() {
    private val mainHandler = Handler(Looper.getMainLooper())
    private val scope = CoroutineScope(SupervisorJob() + Dispatchers.IO)
    private var resolveJob: Job? = null
    private var resolveError: IOException? = null
    private var activeChild: MediaSource? = null
    private var released = false

    override fun getMediaItem(): MediaItem = originalItem

    override fun prepareSourceInternal(mediaTransferListener: TransferListener?) {
        super.prepareSourceInternal(mediaTransferListener)
        released = false
        resolveError = null
        activeChild = null
        resolveJob?.cancel()
        resolveJob = scope.launch {
            try {
                val lease = YtBackend.resolver.resolve(videoId)
                mainHandler.post {
                    if (released || activeChild != null) return@post
                    activeGainDb.value = lease.gainDb
                    val resolvedItem = originalItem.buildUpon().setUri(lease.url).build()
                    val child: MediaSource = if (lease.isHls) {
                        val httpFactory = DefaultHttpDataSource.Factory()
                            .setUserAgent(lease.userAgent)
                            .setAllowCrossProtocolRedirects(false)
                            .setConnectTimeoutMs(7000)
                            .setReadTimeoutMs(15000)
                        HlsMediaSource.Factory(httpFactory).createMediaSource(resolvedItem)
                    } else {
                        val factory = DataSource.Factory { YtGooglevideoDataSource(lease) }
                        ProgressiveMediaSource.Factory(factory).createMediaSource(resolvedItem)
                    }
                    activeChild = child
                    prepareChildSource(Unit, child)
                }
            } catch (e: CancellationException) {
                throw e
            } catch (e: Exception) {
                val ioErr = (e as? IOException) ?: IOException(e.message ?: "Không tải được luồng nhạc.", e)
                mainHandler.post {
                    if (!released) resolveError = ioErr
                }
            }
        }
    }

    override fun maybeThrowSourceInfoRefreshError() {
        resolveError?.let { throw it }
        super.maybeThrowSourceInfoRefreshError()
    }

    override fun onChildSourceInfoRefreshed(
        childSourceId: Unit,
        mediaSource: MediaSource,
        timeline: Timeline
    ) {
        refreshSourceInfo(timeline)
    }

    override fun createPeriod(
        id: MediaSource.MediaPeriodId,
        allocator: Allocator,
        startPositionUs: Long
    ): MediaPeriod {
        val child = activeChild ?: throw (resolveError ?: IOException("Luồng phát chưa sẵn sàng."))
        return child.createPeriod(id, allocator, startPositionUs)
    }

    override fun releasePeriod(mediaPeriod: MediaPeriod) {
        activeChild?.releasePeriod(mediaPeriod)
    }

    override fun releaseSourceInternal() {
        released = true
        resolveJob?.cancel()
        resolveJob = null
        activeChild = null
        super.releaseSourceInternal()
    }
}

private class YtMediaSourceFactory(context: Context) : MediaSource.Factory {
    private val delegate = DefaultMediaSourceFactory(context)

    override fun setDrmSessionManagerProvider(drmSessionManagerProvider: DrmSessionManagerProvider): MediaSource.Factory {
        delegate.setDrmSessionManagerProvider(drmSessionManagerProvider)
        return this
    }

    override fun setLoadErrorHandlingPolicy(loadErrorHandlingPolicy: LoadErrorHandlingPolicy): MediaSource.Factory {
        delegate.setLoadErrorHandlingPolicy(loadErrorHandlingPolicy)
        return this
    }

    override fun getSupportedTypes(): IntArray = intArrayOf(C.CONTENT_TYPE_OTHER, C.CONTENT_TYPE_HLS)

    override fun createMediaSource(mediaItem: MediaItem): MediaSource {
        val uri = mediaItem.localConfiguration?.uri
        if (uri?.scheme == "ytm") {
            val videoId = uri.host?.takeIf { it.isNotEmpty() }
                ?: uri.schemeSpecificPart.removePrefix("//")
            return YtLazyMediaSource(mediaItem, videoId)
        }
        return delegate.createMediaSource(mediaItem)
    }
}

class PlaybackService : MediaSessionService() {
    private val scope = CoroutineScope(SupervisorJob() + Dispatchers.Main.immediate)
    private lateinit var session: MediaSession

    override fun onCreate() {
        super.onCreate()
        YtBackend.init(applicationContext)
        Studio.load(this)
        val factory = object : DefaultRenderersFactory(this) {
            override fun buildAudioSink(
                context: Context, enableFloatOutput: Boolean, enableAudioTrackPlaybackParams: Boolean
            ): AudioSink = DefaultAudioSink.Builder(context)
                .setAudioProcessors(arrayOf(MixRate(), StudioProcessor()))
                .build()
        }
        val player = ExoPlayer.Builder(this, factory)
            .setMediaSourceFactory(YtMediaSourceFactory(this))
            .setAudioAttributes(AudioAttributes.DEFAULT, true)
            .setHandleAudioBecomingNoisy(true)
            .setWakeMode(C.WAKE_MODE_NETWORK)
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
        scope.launch {
            activeGainDb.collect { gainDb ->
                val linear = if (gainDb < 0f) 10f.pow(gainDb / 20f).coerceIn(0.05f, 1f) else 1f
                player.volume = linear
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
