package com.orbiscreen.android.net

internal class ClockSync {
    private val samples = LongArray(8)
    private var sampleCount = 0
    private var sampleIndex = 0
    private var ewma = Long.MIN_VALUE
    private var offset = 0L
    private var rtt = -1

    @Synchronized
    fun reset() {
        samples.fill(0)
        sampleCount = 0
        sampleIndex = 0
        ewma = Long.MIN_VALUE
        offset = 0L
        rtt = -1
    }

    @Synchronized
    fun offsetNs(): Long = offset

    @Synchronized
    fun rttMs(): Int = rtt

    @Synchronized
    fun hasHostSamples(): Boolean = sampleCount > 0

    @Synchronized
    fun seed(offsetNs: Long) {
        offset = offsetNs
        ewma = offsetNs
    }

    @Synchronized
    fun noteHostClock(hostNs: Long, nowNs: Long): Boolean {
        val first = sampleCount == 0
        val raw = hostNs - nowNs
        samples[sampleIndex] = raw
        sampleIndex = (sampleIndex + 1) % samples.size
        if (sampleCount < samples.size) sampleCount += 1
        var best = Long.MIN_VALUE
        for (i in 0 until sampleCount) {
            if (samples[i] > best) best = samples[i]
        }
        offset = best
        return first
    }

    @Synchronized
    fun notePong(t0Ns: Long, hostNs: Long, nowNs: Long) {
        val roundTrip = nowNs - t0Ns
        rtt = (roundTrip / 1_000_000L).coerceAtLeast(0L).toInt()
        val raw = hostNs + roundTrip / 2 - nowNs
        ewma = if (ewma == Long.MIN_VALUE) raw else (ewma * 9L + raw) / 10L
        offset = ewma
    }
}
