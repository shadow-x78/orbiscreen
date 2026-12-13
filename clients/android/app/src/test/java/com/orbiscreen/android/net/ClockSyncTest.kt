package com.orbiscreen.android.net

import org.junit.Assert.assertEquals
import org.junit.Assert.assertTrue
import org.junit.Test

class ClockSyncTest {
    @Test
    fun pongUsesTheRoundTripAndSmoothsTheOffset() {
        val clock = ClockSync()
        clock.notePong(1_000_000_000L, 5_000_000_000L, 1_004_000_000L)
        assertEquals(3_998_000_000L, clock.offsetNs())
        assertEquals(4, clock.rttMs())
    }

    @Test
    fun hostClockUsesTheBestOfEightSamples() {
        val clock = ClockSync()
        clock.noteHostClock(5_000_000_000L, 1_000_000_000L)
        clock.noteHostClock(5_000_000_000L, 1_000_100_000L)
        clock.noteHostClock(5_000_000_000L, 1_000_050_000L)
        assertEquals(4_000_000_000L, clock.offsetNs())
        assertTrue(clock.hasHostSamples())
    }

    @Test
    fun resetClearsSamplesAndOffset() {
        val clock = ClockSync()
        clock.noteHostClock(5_000_000_000L, 1_000_000_000L)
        clock.reset()
        assertEquals(0L, clock.offsetNs())
        assertEquals(-1, clock.rttMs())
        assertTrue(!clock.hasHostSamples())
    }
}
