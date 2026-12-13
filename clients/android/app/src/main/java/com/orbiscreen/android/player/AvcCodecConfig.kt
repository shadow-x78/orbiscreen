package com.orbiscreen.android.player

import android.media.MediaCodec
import android.media.MediaFormat
import android.os.Build
import android.util.Log
import android.view.Surface
import java.nio.ByteBuffer

internal object AvcCodecConfig {
    private const val MIME = MediaFormat.MIMETYPE_VIDEO_AVC
    private const val MAX_INPUT_SIZE = 4 * 1024 * 1024
    private const val DEFAULT_OPERATING_RATE = 60

    fun avcFormat(
        width: Int,
        height: Int,
        sps: ByteArray,
        pps: ByteArray,
        lowLatencyHints: Boolean,
    ): MediaFormat {
        val format = MediaFormat.createVideoFormat(MIME, width, height)
        format.setByteBuffer("csd-0", ByteBuffer.wrap(sps))
        format.setByteBuffer("csd-1", ByteBuffer.wrap(pps))
        format.setInteger(MediaFormat.KEY_MAX_INPUT_SIZE, MAX_INPUT_SIZE)
        if (lowLatencyHints && Build.VERSION.SDK_INT >= 30) {
            format.setInteger(MediaFormat.KEY_LOW_LATENCY, 1)
        }
        if (lowLatencyHints && Build.VERSION.SDK_INT >= 23) {
            format.setInteger(MediaFormat.KEY_PRIORITY, 0)
            format.setInteger(MediaFormat.KEY_OPERATING_RATE, DEFAULT_OPERATING_RATE)
        }
        return format
    }

    fun tryConfigure(
        width: Int,
        height: Int,
        sps: ByteArray,
        pps: ByteArray,
        surface: Surface,
        hints: Boolean,
        tag: String,
    ): MediaCodec? {
        var codec: MediaCodec? = null
        return try {
            codec = MediaCodec.createDecoderByType(MIME)
            codec.configure(avcFormat(width, height, sps, pps, hints), surface, null, 0)
            codec
        } catch (e: Exception) {
            Log.w(tag, "hw configure ${width}x$height hints=$hints failed: ${e.javaClass.simpleName}")
            try {
                codec?.release()
            } catch (_: Exception) {
            }
            null
        }
    }

    fun startCodec(codec: MediaCodec, kind: String, tag: String): Boolean =
        try {
            codec.start()
            true
        } catch (e: Exception) {
            Log.w(tag, "$kind start failed: ${e.javaClass.simpleName}: ${e.message}")
            try {
                codec.release()
            } catch (_: Exception) {
            }
            false
        }

    fun tryConfigureSoftware(
        width: Int,
        height: Int,
        sps: ByteArray,
        pps: ByteArray,
        surface: Surface,
        tag: String,
    ): MediaCodec? {
        for (name in arrayOf("c2.android.avc.decoder", "OMX.google.h264.decoder")) {
            var codec: MediaCodec? = null
            try {
                codec = MediaCodec.createByCodecName(name)
                codec.configure(avcFormat(width, height, sps, pps, false), surface, null, 0)
                codec.start()
                return codec
            } catch (e: Exception) {
                Log.w(tag, "sw configure/start $name failed: ${e.javaClass.simpleName}: ${e.message}")
                try {
                    codec?.release()
                } catch (_: Exception) {
                }
            }
        }
        return null
    }
}
