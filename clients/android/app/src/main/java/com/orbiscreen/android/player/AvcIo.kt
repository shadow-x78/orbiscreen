package com.orbiscreen.android.player

import android.media.MediaCodec

internal enum class AvcQueueResult {
    Queued,
    Full,
    TooSmall,
    Retry,
}

internal object AvcIo {
    fun queueInput(
        codec: MediaCodec,
        au: ByteArray,
        key: Boolean,
        sentNs: Long,
        secondWaitUs: Long,
        sentQueue: ArrayDeque<Long>,
    ): AvcQueueResult {
        var inIx = codec.dequeueInputBuffer(8_000)
        if (inIx < 0) inIx = codec.dequeueInputBuffer(secondWaitUs)
        if (inIx < 0) return AvcQueueResult.Full
        val input = codec.getInputBuffer(inIx)
        if (input == null) {
            codec.queueInputBuffer(inIx, 0, 0, 0, 0)
            return AvcQueueResult.Retry
        }
        if (input.remaining() < au.size) {
            codec.queueInputBuffer(inIx, 0, 0, 0, 0)
            return AvcQueueResult.TooSmall
        }
        input.clear()
        input.put(au)
        val flags = if (key) MediaCodec.BUFFER_FLAG_KEY_FRAME else 0
        if (sentNs > 0L) synchronized(sentQueue) {
            sentQueue.addLast(sentNs)
            while (sentQueue.size > 120) sentQueue.removeFirst()
        }
        codec.queueInputBuffer(inIx, 0, au.size, System.nanoTime() / 1000L, flags)
        return AvcQueueResult.Queued
    }

    fun drainOutputs(
        codec: MediaCodec,
        sentQueue: ArrayDeque<Long>,
        stats: StreamStats,
        fallbackSentNs: Long,
    ): Boolean {
        val info = MediaCodec.BufferInfo()
        var outputSeen = false
        var outIx = codec.dequeueOutputBuffer(info, 0)
        while (outIx >= 0) {
            outputSeen = true
            releaseOne(codec, outIx, info, sentQueue, stats, fallbackSentNs)
            outIx = codec.dequeueOutputBuffer(info, 0)
        }
        return outputSeen
    }

    fun releaseOne(
        codec: MediaCodec,
        index: Int,
        info: MediaCodec.BufferInfo,
        sentQueue: ArrayDeque<Long>,
        stats: StreamStats,
        fallbackSentNs: Long?,
    ) {
        val presented = synchronized(sentQueue) { sentQueue.removeFirstOrNull() }
        if (presented != null) {
            stats.notePresented(presented)
        } else if (fallbackSentNs != null) {
            stats.notePresented(fallbackSentNs)
        }
        codec.releaseOutputBuffer(index, true)
    }
}
