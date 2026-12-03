package com.orbiscreen.android.audio

import android.Manifest
import android.content.Context
import android.content.pm.PackageManager
import android.media.AudioFormat
import android.media.AudioRecord
import android.media.MediaRecorder
import androidx.core.content.ContextCompat
import kotlinx.coroutines.CoroutineScope
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.Job
import kotlinx.coroutines.SupervisorJob
import kotlinx.coroutines.delay
import kotlinx.coroutines.launch
import okhttp3.OkHttpClient
import okhttp3.Request
import okhttp3.WebSocket
import okhttp3.WebSocketListener
import okio.ByteString
import java.net.URLEncoder
import java.util.concurrent.TimeUnit

class MicStreamer(private val context: Context) {
    private val scope = CoroutineScope(SupervisorJob() + Dispatchers.IO)
    private val client = OkHttpClient.Builder()
        .connectTimeout(5, TimeUnit.SECONDS)
        .readTimeout(0, TimeUnit.MILLISECONDS)
        .pingInterval(15, TimeUnit.SECONDS)
        .build()
    private var job: Job? = null
    private var socket: WebSocket? = null
    private var record: AudioRecord? = null
    @Volatile
    private var running = false

    fun start(host: String, port: Int, token: String, session: String?, identityKey: String?) {
        if (ContextCompat.checkSelfPermission(context, Manifest.permission.RECORD_AUDIO) !=
            PackageManager.PERMISSION_GRANTED
        ) {
            return
        }
        stop()
        running = true
        job = scope.launch {
            while (running) {
                streamOnce(host, port, token, session, identityKey)
                if (!running) break
                delay(2_000)
            }
        }
    }

    private suspend fun streamOnce(
        host: String,
        port: Int,
        token: String,
        session: String?,
        identityKey: String?,
    ) {
        if (ContextCompat.checkSelfPermission(context, Manifest.permission.RECORD_AUDIO) !=
            PackageManager.PERMISSION_GRANTED
        ) {
            return
        }
        val encodedToken = URLEncoder.encode(token, "UTF-8")
        val url = "ws://$host:$port/audio/input/ws?token=$encodedToken"
        val builder = Request.Builder().url(url)
        if (!session.isNullOrBlank()) {
            builder.header("X-Orbiscreen-Session", session)
        }
        if (!identityKey.isNullOrBlank()) {
            builder.header("X-Orbiscreen-Client-Key", identityKey)
        }
        val ws = client.newWebSocket(builder.build(), object : WebSocketListener() {
            override fun onFailure(webSocket: WebSocket, t: Throwable, response: okhttp3.Response?) {}
            override fun onClosed(webSocket: WebSocket, code: Int, reason: String) {}
        })
        socket = ws

        val min = AudioRecord.getMinBufferSize(
            48_000,
            AudioFormat.CHANNEL_IN_MONO,
            AudioFormat.ENCODING_PCM_16BIT,
        )
        val bufferSize = maxOf(min, 48_000)
        val rec = try {
            AudioRecord(
                MediaRecorder.AudioSource.VOICE_COMMUNICATION,
                48_000,
                AudioFormat.CHANNEL_IN_MONO,
                AudioFormat.ENCODING_PCM_16BIT,
                bufferSize,
            )
        } catch (_: Exception) {
            null
        }
        if (rec == null || rec.state != AudioRecord.STATE_INITIALIZED) {
            rec?.release()
            ws.close(1000, "microphone unavailable")
            if (socket === ws) socket = null
            return
        }
        record = rec
        rec.startRecording()
        val buf = ByteArray(960 * 2)
        try {
            while (running) {
                val n = rec.read(buf, 0, buf.size)
                if (n > 0) {
                    if (!ws.send(ByteString.of(*buf.copyOf(n)))) break
                } else if (n < 0) {
                    break
                }
            }
        } finally {
            runCatching { rec.stop() }
            runCatching { rec.release() }
            record = null
            ws.close(1000, "microphone stopped")
            if (socket === ws) socket = null
        }
    }

    fun stop() {
        running = false
        job?.cancel()
        job = null
        record?.let {
            runCatching { it.stop() }
            runCatching { it.release() }
        }
        record = null
        socket?.close(1000, "microphone stopped")
        socket = null
    }
}
