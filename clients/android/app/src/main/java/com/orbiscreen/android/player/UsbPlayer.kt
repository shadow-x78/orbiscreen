
package com.orbiscreen.android.player

import android.media.MediaCodec
import android.media.MediaCodecList
import android.media.MediaFormat
import android.net.Uri
import android.os.Build
import android.util.Log
import android.view.Surface
import com.orbiscreen.android.usb.UsbAccessoryManager
import kotlinx.coroutines.CoroutineScope
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.Job
import kotlinx.coroutines.SupervisorJob
import kotlinx.coroutines.delay
import kotlinx.coroutines.flow.MutableStateFlow
import kotlinx.coroutines.flow.StateFlow
import kotlinx.coroutines.launch
import okhttp3.HttpUrl.Companion.toHttpUrl
import okhttp3.OkHttpClient
import okhttp3.Request
import java.nio.ByteBuffer
import java.util.concurrent.ArrayBlockingQueue
import java.util.concurrent.CountDownLatch
import java.util.concurrent.TimeUnit
import java.util.concurrent.atomic.AtomicBoolean
import java.util.concurrent.atomic.AtomicLong

private const val TAG = "Orbi.Usb"
private const val OPEN_ACK_MS = 10_000L

class UsbPlayer(
    val stats: StreamStats = StreamStats(),
    private val onIdr: () -> Unit = {},
) : SurfaceTarget, UsbAccessoryManager.AoaVideoSink {
    private val scope = CoroutineScope(SupervisorJob() + Dispatchers.IO)
    private val _event = MutableStateFlow<StreamEvent>(StreamEvent.Idle)
    val event: StateFlow<StreamEvent> get() = _event
    private val _latencyMs = MutableStateFlow(-1)
    val latencyMs: StateFlow<Int> get() = _latencyMs

    @Volatile private var codec: MediaCodec? = null
    @Volatile private var drainThread: Thread? = null
    @Volatile private var surface: Surface? = null
    private val running = AtomicBoolean(false)
    private var configured = false
    private var codecKind = "hw"
    var forceSoftware = false
    private var configureFailures = 0
    @Volatile var codecState: String = "idle"
        private set
    var onResolutionFallback: ((Int, Int) -> Unit)? = null
    private var resolutionFallbackRequested = false
    private var pendingWidth = 0
    private var pendingHeight = 0
    private var oversizedKeyframes = 0

    init {
        stats.decoderState = codecState
    }
    private var waitKey = true
    private var waitKeySinceMs = 0L
    private var idrAskedWhileWaiting = false
    private var sps: ByteArray? = null
    private var pps: ByteArray? = null
    private var width: Int = 1920
    private var height: Int = 1080
    private var clockOffsetNs: Long = 0
    private val clockSamples = LongArray(8)
    private var clockSampleCount = 0
    private var clockSampleIndex = 0
    private val idrRequester = IdrRequester()
    private val sentQueue = ArrayDeque<Long>()
    private val payloads = ArrayBlockingQueue<ByteArray>(256)

    private val openAck = AtomicLong(Long.MIN_VALUE)
    @Volatile private var openLatch: CountDownLatch? = null
    private var pumpJob: Job? = null
    private var watchdogJob: Job? = null
    @Volatile private var lastPayloadAtMs = 0L
    private val reader = AoaFrames.VideoReader()
    private var aoaMode = false
    val usesAoa: Boolean get() = aoaMode

    var overLan = false
    private var httpCall: okhttp3.Call? = null

    override fun attachSurface(s: Surface) {
        val same = surface == s && configured && codec != null
        surface = s
        if (same) return
        configured = false
        enterWaitKey()
    }

    @Synchronized
    override fun detachSurface() {
        surface = null
        releaseCodec()
        synchronized(sentQueue) { sentQueue.clear() }
    }

    fun start(sessionId: String?, width: Int, height: Int, seededOffsetNs: Long? = null): Boolean {
        prepareStart(width, height)
        aoaMode = true
        val latch = CountDownLatch(1)
        openLatch = latch
        running.set(true)
        _event.value = StreamEvent.Connecting(Uri.parse("aoa://usb/video"))
        UsbAccessoryManager.videoSink = this
        val t0 = System.currentTimeMillis() * 1_000_000L
        UsbAccessoryManager.sendVideoOpen(sessionId.orEmpty())
        val acked = latch.await(OPEN_ACK_MS, TimeUnit.MILLISECONDS)
        openLatch = null
        if (!acked || !running.get()) {
            Log.w(TAG, "no native AOA video ack")
            stop()
            return false
        }
        if (seededOffsetNs != null) {
            clockOffsetNs = seededOffsetNs
            stats.clockOffsetNs = seededOffsetNs
        }
        val hostNs = openAck.get()
        if (hostNs != Long.MIN_VALUE) {
            val now = System.currentTimeMillis() * 1_000_000L
            synchronized(this) {
                if (clockSampleCount == 0 && seededOffsetNs == null) {
                    clockOffsetNs = AoaFrames.clockOffsetNs(hostNs, t0, now)
                    stats.clockOffsetNs = clockOffsetNs
                }
            }
        }
        pumpJob = scope.launch { pumpLoop() }
        startStallWatchdog()
        _event.value = StreamEvent.Buffering
        Log.i(TAG, "AOA Annex-B video up ${width}x${height} offsetNs=$clockOffsetNs")
        requestIdr()
        return true
    }

    fun startHttp(
        host: String,
        port: Int,
        token: String,
        session: String?,
        width: Int,
        height: Int,
        seededOffsetNs: Long? = null,
    ): Boolean {
        prepareStart(width, height)
        if (seededOffsetNs != null) {
            clockOffsetNs = seededOffsetNs
            stats.clockOffsetNs = seededOffsetNs
        }
        aoaMode = false
        running.set(true)
        val url = StringBuilder("http://$host:$port/au")
        val q = ArrayList<String>()
        if (token.isNotBlank()) q.add("token=$token")
        if (!session.isNullOrBlank()) q.add("session=$session")
        if (q.isNotEmpty()) url.append('?').append(q.joinToString("&"))
        _event.value = StreamEvent.Connecting(
            Uri.parse(com.orbiscreen.android.player.StreamUrl.redact(Uri.parse(url.toString())))
        )
        val opened = CountDownLatch(1)
        val httpOk = AtomicBoolean(false)
        pumpJob = scope.launch {
            val client = streamHttp
            val req = Request.Builder()
                .url(url.toString().toHttpUrl())
                .apply { if (token.isNotBlank()) header("Authorization", "Bearer $token") }
                .get()
                .build()
            val call = client.newCall(req)
            httpCall = call
            try {
                call.execute().use { resp ->
                    if (!resp.isSuccessful) {
                        Log.w(TAG, "GET /au HTTP ${resp.code}")
                        opened.countDown()
                        return@launch
                    }
                    val src = resp.body?.byteStream() ?: run {
                        opened.countDown()
                        return@launch
                    }
                    httpOk.set(true)
                    opened.countDown()
                    _event.value = StreamEvent.Buffering
                    Log.i(TAG, "HTTP /au Annex-B video up ${width}x${height}")
                    requestIdr()
                    startStallWatchdog()
                    val tmp = ByteArray(8192)
                    while (running.get()) {
                        val n = src.read(tmp)
                        if (n < 0) break
                        if (n == 0) continue
                        lastPayloadAtMs = android.os.SystemClock.elapsedRealtime()
                        stats.noteBytes(n.toLong())
                        val frames = reader.pushPayload(tmp.copyOf(n))
                        for (v in frames) emit(v)
                    }
                    if (running.get()) {
                        running.set(false)
                        _event.value = StreamEvent.Disconnected("Host stopped or the stream ended")
                    }
                }
            } catch (e: Exception) {
                if (running.get()) Log.w(TAG, "GET /au: ${e.message}")
                opened.countDown()
            }
        }
        val reached = opened.await(3, TimeUnit.SECONDS)
        if (!reached || !httpOk.get() || !running.get()) {
            stop()
            return false
        }
        return true
    }

    private fun prepareStart(width: Int, height: Int) {
        stop()
        this.width = width
        this.height = height
        stats.reset()
        codecState = "waiting-key"
        stats.decoderState = codecState
        configureFailures = 0
        resolutionFallbackRequested = false
        oversizedKeyframes = 0
        codecKind = "hw"
        waitKey = true
        idrAskedWhileWaiting = false
        waitKeySinceMs = 0L
        configured = false
        sps = null
        pps = null
        reader.reset()
        payloads.clear()
        openAck.set(Long.MIN_VALUE)
        clockOffsetNs = 0
        clockSamples.fill(0)
        clockSampleCount = 0
        clockSampleIndex = 0
        stats.clockOffsetNs = 0
    }

    fun stop() {
        val was = running.getAndSet(false)
        if (aoaMode) {
            UsbAccessoryManager.videoSink = null
            if (was) {
                UsbAccessoryManager.sendVideoClose()
            }
        }
        httpCall?.cancel()
        httpCall = null
        pumpJob?.cancel()
        pumpJob = null
        watchdogJob?.cancel()
        watchdogJob = null
        lastPayloadAtMs = 0L
        payloads.clear()
        openLatch?.countDown()
        openLatch = null
        resetStreamState()
        aoaMode = false
        if (was) {
            _event.value = StreamEvent.Idle
        }
    }

    @Synchronized
    private fun resetStreamState() {
        releaseCodec()
        synchronized(sentQueue) { sentQueue.clear() }
    }

    fun requestIdr() {
        idrRequester.request(onIdr)
    }

    private fun requestIdrWhileStarved(nowMs: Long = System.currentTimeMillis()): Boolean {
        if (idrAskedWhileWaiting && nowMs - waitKeySinceMs < STARVED_IDR_RETRY_MS) return false
        idrAskedWhileWaiting = true
        waitKeySinceMs = nowMs
        requestIdr()
        return true
    }

    private fun enterWaitKey() {
        waitKey = true
        payloads.clear()
        requestIdrWhileStarved()
    }

    private fun requestDownscale() {
        if (resolutionFallbackRequested) return
        val w = ((width * 3 / 4) / 16) * 16
        val h = ((height * 3 / 4) / 16) * 16
        if (w < 64 || h < 64) return
        resolutionFallbackRequested = true
        pendingWidth = w
        pendingHeight = h
        Log.w(TAG, "keyframes exceed the decoder input buffer at ${width}x$height; requesting ${w}x$h")
        onResolutionFallback?.invoke(w, h)
    }

    override fun onVideoPayload(payload: ByteArray) {
        if (!running.get()) return
        lastPayloadAtMs = android.os.SystemClock.elapsedRealtime()
        stats.noteBytes(payload.size.toLong())
        if (!payloads.offer(payload)) {
            enterWaitKey()
        }
    }

    override fun onVideoOpenAck(hostNs: Long) {
        openAck.set(hostNs)
        openLatch?.countDown()
        reconfigureOnNextKeyframe()
    }

    @Synchronized
    override fun onHostClock(hostNs: Long) {
        val now = System.currentTimeMillis() * 1_000_000L
        val raw = hostNs - now
        val firstSample = clockSampleCount == 0
        clockSamples[clockSampleIndex] = raw
        clockSampleIndex = (clockSampleIndex + 1) % clockSamples.size
        if (clockSampleCount < clockSamples.size) clockSampleCount++
        var best = Long.MIN_VALUE
        for (i in 0 until clockSampleCount) {
            if (clockSamples[i] > best) best = clockSamples[i]
        }
        clockOffsetNs = best
        stats.clockOffsetNs = best
        if (firstSample) Log.i(TAG, "AOA clock synced offsetNs=$best")
    }

    @Synchronized
    private fun reconfigureOnNextKeyframe() {
        if (!running.get()) return
        if (pendingWidth > 0 && pendingHeight > 0) {
            width = pendingWidth
            height = pendingHeight
            pendingWidth = 0
            pendingHeight = 0
        }
        releaseCodec()
        sps = null
        pps = null
        reader.reset()
        payloads.clear()
        waitKey = true
        idrAskedWhileWaiting = false
        waitKeySinceMs = 0L
        resolutionFallbackRequested = false
        oversizedKeyframes = 0
        requestIdrWhileStarved()
    }

    override fun onVideoClose() {
        Log.w(TAG, "host closed native video")
        running.set(false)
        openLatch?.countDown()
        if (_event.value is StreamEvent.Playing || _event.value is StreamEvent.Buffering) {
            _event.value = StreamEvent.Disconnected("Host closed the USB video stream")
        }
    }

    private fun startStallWatchdog() {
        watchdogJob?.cancel()
        watchdogJob = scope.launch {
            while (running.get()) {
                delay(STALL_CHECK_MS)
                val last = lastPayloadAtMs
                if (last == 0L) continue
                if (android.os.SystemClock.elapsedRealtime() - last > STALL_TIMEOUT_MS) {
                    Log.w(TAG, "no video for ${STALL_TIMEOUT_MS}ms; treating as host disconnect")
                    running.set(false)
                    _event.value = StreamEvent.Disconnected("Host stopped or the stream stalled")
                    return@launch
                }
            }
        }
    }

    private fun pumpLoop() {
        while (running.get()) {
            val chunk = try {
                payloads.poll(50, TimeUnit.MILLISECONDS)
            } catch (_: InterruptedException) {
                break
            } ?: continue
            val frames = reader.pushPayload(chunk)
            for (v in frames) {
                emit(v)
            }
        }
    }

    @Synchronized
    private fun emit(v: IdrFrames.Video) {
        val now = System.currentTimeMillis() * 1_000_000L
        val glass = ((now + clockOffsetNs - v.sentNs) / 1_000_000L).toInt()
        if (glass in 0..5_000) {
            _latencyMs.value = glass
            stats.noteDelay(glass)
        }
        stats.noteFrame(H264.classifyAccessUnit(v.au))
        if (!v.key && payloads.size > STALE_PAYLOAD_WATERMARK) {
            enterWaitKey()
            return
        }
        if (waitKey && !v.key) {
            stats.noteDropped()
            requestIdrWhileStarved()
            return
        }
        if (v.key) {
            extractSpsPps(v.au)
            waitKey = false
            idrAskedWhileWaiting = false
            if (_event.value !is StreamEvent.Playing) _event.value = StreamEvent.Playing
        }
        feedCodec(v.au, v.key, v.sentNs)
    }

    private fun extractSpsPps(au: ByteArray) {
        var i = 0
        while (i + 4 < au.size) {
            val sc = startCodeLen(au, i) ?: break
            val nalStart = i + sc
            var next = nalStart
            while (next < au.size) {
                val n = startCodeLen(au, next)
                if (n != null && next > nalStart) break
                next++
            }
            val nal = au.copyOfRange(nalStart, next.coerceAtMost(au.size))
            if (nal.isNotEmpty()) {
                when (nal[0].toInt() and 0x1F) {
                    7 -> sps = withStartCode(nal)
                    8 -> pps = withStartCode(nal)
                }
            }
            i = next
        }
    }

    @Synchronized
    private fun feedCodec(au: ByteArray, key: Boolean, sentNs: Long) {
        val surf = surface ?: return
        val sps0 = sps
        val pps0 = pps
        if (!configured) {
            if (sps0 == null || pps0 == null) {
                requestIdr()
                return
            }
            try {
                releaseCodec()
                val c = createConfiguredCodec(sps0, pps0, surf)
                codec = c
                startDrainThread(c)
                configured = true
                configureFailures = 0
                codecState = "decoding/$codecKind"
                stats.decoderState = codecState
                Log.i(TAG, "MediaCodec configured ${width}x${height} kind=$codecKind")
            } catch (e: Exception) {
                Log.w(TAG, "codec configure/start: ${e.javaClass.simpleName}: ${e.message}")
                configureFailures++
                codecState = "codec-failed(${e.javaClass.simpleName})x$configureFailures"
                stats.decoderState = codecState
                requestIdr()
                return
            }
        }
        val c = codec ?: return
        if (waitKey && !key) {
            stats.noteDropped()
            requestIdrWhileStarved()
            return
        }
        try {
            var inIx = c.dequeueInputBuffer(8_000)
            if (inIx < 0) inIx = c.dequeueInputBuffer(INPUT_WAIT_US)
            if (inIx < 0) {
                Log.w(TAG, "codec input full; hold until IDR")
                stats.noteDropped()
                enterWaitKey()
                return
            }
            val inBuf = c.getInputBuffer(inIx) ?: return
            if (inBuf.remaining() < au.size) {
                c.queueInputBuffer(inIx, 0, 0, 0, 0)
                stats.noteDropped()
                Log.w(TAG, "AU ${au.size}B exceeds input buffer ${inBuf.capacity()}B key=$key")
                if (key) {
                    oversizedKeyframes++
                    if (oversizedKeyframes >= 2) {
                        requestDownscale()
                    }
                }
                enterWaitKey()
                return
            }
            inBuf.clear()
            inBuf.put(au)
            val flags = if (key) MediaCodec.BUFFER_FLAG_KEY_FRAME else 0
            if (key) {
                oversizedKeyframes = 0
            }
            val ptsUs = System.nanoTime() / 1000L
            if (sentNs > 0L) synchronized(sentQueue) {
                sentQueue.addLast(sentNs)
                while (sentQueue.size > 120) sentQueue.removeFirst()
            }
            c.queueInputBuffer(inIx, 0, au.size, ptsUs, flags)
        } catch (e: Exception) {
            Log.w(TAG, "codec feed: ${e.message}")
            stats.noteDropped()
            configured = false
            if (codecKind != "sw") {
                codecKind = "sw"
            }
            enterWaitKey()
        }
    }

    private fun createConfiguredCodec(sps0: ByteArray, pps0: ByteArray, surf: Surface): MediaCodec {
        logAvcCapabilities()
        val spsNo = stripStartCode(sps0)
        val ppsNo = stripStartCode(pps0)
        val variants: List<Triple<String, Pair<ByteArray, ByteArray>, Boolean>> = listOf(
            Triple("hw", sps0 to pps0, true),
            Triple("hw-plain", sps0 to pps0, false),
            Triple("hw-nostart", spsNo to ppsNo, false),
        )

        var hardwareConfigured = false
        if (codecKind != "sw" && !forceSoftware) {
            for ((kind, csd, hints) in variants) {
                val c = tryConfigure(width, height, csd.first, csd.second, surf, hints) ?: continue
                hardwareConfigured = true
                if (startCodec(c, kind)) {
                    codecKind = kind
                    return c
                }
            }
        }

        if (!hardwareConfigured && codecKind != "sw" && !forceSoftware && !resolutionFallbackRequested) {
            val candidates = listOf(
                (width * 3 / 4) to (height * 3 / 4),
                (width * 2 / 3) to (height * 2 / 3),
                (width / 2) to (height / 2),
            )
            for ((rawW, rawH) in candidates) {
                val w = (rawW / 16) * 16
                val h = (rawH / 16) * 16
                if (w < 64 || h < 64) continue
                val c = tryConfigure(w, h, sps0, pps0, surf, false)
                if (c != null) {
                    c.release()
                    resolutionFallbackRequested = true
                    pendingWidth = w
                    pendingHeight = h
                    Log.w(TAG, "decoder rejected ${width}x$height; requesting ${w}x$h")
                    onResolutionFallback?.invoke(w, h)
                    break
                }
            }
        }

        return tryConfigureSoftware(sps0, pps0, surf)
            ?: throw IllegalStateException("no AVC decoder available")
    }

    private fun tryConfigure(
        w: Int,
        h: Int,
        sps: ByteArray,
        pps: ByteArray,
        surf: Surface,
        hints: Boolean,
    ): MediaCodec? {
        var c: MediaCodec? = null
        return try {
            c = MediaCodec.createDecoderByType(MediaFormat.MIMETYPE_VIDEO_AVC)
            c.configure(avcFormat(w, h, sps, pps, hints), surf, null, 0)
            c
        } catch (e: Exception) {
            Log.w(TAG, "hw configure ${w}x$h hints=$hints failed: ${e.javaClass.simpleName}")
            try {
                c?.release()
            } catch (_: Exception) {
            }
            null
        }
    }

    private fun startCodec(c: MediaCodec, kind: String): Boolean =
        try {
            c.start()
            true
        } catch (e: Exception) {
            Log.w(TAG, "$kind start failed: ${e.javaClass.simpleName}: ${e.message}")
            try {
                c.release()
            } catch (_: Exception) {
            }
            false
        }

    private fun tryConfigureSoftware(sps: ByteArray, pps: ByteArray, surf: Surface): MediaCodec? {
        for (name in arrayOf("c2.android.avc.decoder", "OMX.google.h264.decoder")) {
            var c: MediaCodec? = null
            try {
                c = MediaCodec.createByCodecName(name)
                c.configure(avcFormat(width, height, sps, pps, false), surf, null, 0)
                c.start()
                codecKind = "sw"
                return c
            } catch (e: Exception) {
                Log.w(TAG, "sw configure/start $name failed: ${e.javaClass.simpleName}: ${e.message}")
                try {
                    c?.release()
                } catch (_: Exception) {
                }
            }
        }
        return null
    }

    private fun logAvcCapabilities() {
        try {
            val list = MediaCodecList(MediaCodecList.REGULAR_CODECS)
            for (info in list.codecInfos) {
                if (info.isEncoder || !info.supportedTypes.any { it.equals("video/avc", true) }) continue
                val caps = info.getCapabilitiesForType("video/avc")
                val video = caps.videoCapabilities ?: continue
                val levels = caps.profileLevels.joinToString(",") { "${it.profile}/${it.level}" }
                Log.i(
                    TAG,
                    "avc decoder ${info.name} hw=${!info.name.startsWith("c2.android") && !info.name.startsWith("OMX.google")} " +
                        "w=${video.supportedWidths} h=${video.supportedHeights} size2560x1600=${video.isSizeSupported(2560, 1600)} " +
                        "levels=[$levels]",
                )
            }
        } catch (e: Exception) {
            Log.w(TAG, "capabilities query failed: ${e.message}")
        }
    }

    private fun stripStartCode(nal: ByteArray): ByteArray {
        var i = 0
        if (nal.size >= 4 &&
            nal[0] == 0.toByte() && nal[1] == 0.toByte() &&
            nal[2] == 0.toByte() && nal[3] == 1.toByte()
        ) {
            i = 4
        } else if (nal.size >= 3 &&
            nal[0] == 0.toByte() && nal[1] == 0.toByte() && nal[2] == 1.toByte()
        ) {
            i = 3
        }
        return if (i == 0) nal else nal.copyOfRange(i, nal.size)
    }

    private fun avcFormat(
        w: Int,
        h: Int,
        sps0: ByteArray,
        pps0: ByteArray,
        lowLatencyHints: Boolean,
    ): MediaFormat {
        val format = MediaFormat.createVideoFormat(MediaFormat.MIMETYPE_VIDEO_AVC, w, h)
        format.setByteBuffer("csd-0", ByteBuffer.wrap(sps0))
        format.setByteBuffer("csd-1", ByteBuffer.wrap(pps0))
        format.setInteger(MediaFormat.KEY_MAX_INPUT_SIZE, MAX_INPUT_SIZE)
        if (lowLatencyHints) {
            if (Build.VERSION.SDK_INT >= 30) {
                format.setInteger(MediaFormat.KEY_LOW_LATENCY, 1)
            }
            if (Build.VERSION.SDK_INT >= 23) {
                format.setInteger(MediaFormat.KEY_PRIORITY, 0)
                format.setInteger(MediaFormat.KEY_OPERATING_RATE, DEFAULT_OPERATING_RATE)
            }
        }
        return format
    }

    private fun startDrainThread(c: MediaCodec) {
        drainThread = Thread({
            val info = MediaCodec.BufferInfo()
            while (codec === c) {
                val outIx = try {
                    c.dequeueOutputBuffer(info, 10_000)
                } catch (_: IllegalStateException) {
                    break
                }
                if (outIx < 0) continue
                val presentedSent = synchronized(sentQueue) { sentQueue.removeFirstOrNull() }
                if (presentedSent != null) stats.notePresented(presentedSent)
                try {
                    c.releaseOutputBuffer(outIx, true)
                } catch (_: IllegalStateException) {
                    break
                }
            }
        }, "OrbiDecodeDrain").apply {
            isDaemon = true
            priority = Thread.MAX_PRIORITY
            start()
        }
    }

    @Synchronized
    private fun releaseCodec() {
        val c = codec
        codec = null
        configured = false
        drainThread?.let { if (it !== Thread.currentThread()) it.join(100) }
        drainThread = null
        try { c?.stop() } catch (_: Exception) {}
        try { c?.release() } catch (_: Exception) {}
    }

    private fun startCodeLen(au: ByteArray, i: Int): Int? {
        if (i + 3 < au.size && au[i] == 0.toByte() && au[i + 1] == 0.toByte() && au[i + 2] == 1.toByte()) {
            return 3
        }
        if (i + 4 < au.size &&
            au[i] == 0.toByte() && au[i + 1] == 0.toByte() &&
            au[i + 2] == 0.toByte() && au[i + 3] == 1.toByte()
        ) {
            return 4
        }
        return null
    }

    private fun withStartCode(nal: ByteArray): ByteArray {
        val out = ByteArray(4 + nal.size)
        out[3] = 1
        System.arraycopy(nal, 0, out, 4, nal.size)
        return out
    }

    private companion object {
        const val STALE_PAYLOAD_WATERMARK = 6
        const val INPUT_WAIT_US = 40_000L
        const val STARVED_IDR_RETRY_MS = 500L
        const val STALL_CHECK_MS = 1_000L
        const val STALL_TIMEOUT_MS = 3_000L
        const val MAX_INPUT_SIZE = 4 * 1024 * 1024
        const val DEFAULT_OPERATING_RATE = 60

        val streamHttp: OkHttpClient = OkHttpClient.Builder()
            .connectTimeout(3, TimeUnit.SECONDS)
            .readTimeout(0, TimeUnit.MILLISECONDS)
            .build()
    }
}
