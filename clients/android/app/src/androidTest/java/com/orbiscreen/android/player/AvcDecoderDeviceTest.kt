package com.orbiscreen.android.player

import android.graphics.SurfaceTexture
import android.os.SystemClock
import android.view.Surface
import androidx.test.ext.junit.runners.AndroidJUnit4
import androidx.test.platform.app.InstrumentationRegistry
import org.junit.Assert.assertEquals
import org.junit.Assert.assertNotNull
import org.junit.Assert.assertTrue
import org.junit.Test
import org.junit.runner.RunWith

@RunWith(AndroidJUnit4::class)
class AvcDecoderDeviceTest {
    @Test
    fun sharedCodecConfigAndIoDecodeAnIdrOnDevice() {
        val assets = InstrumentationRegistry.getInstrumentation().context.assets
        val stream = assets.open("test_avc.h264").use { it.readBytes() }
        val (sps, pps) = H264.extractParameterSets(stream, null, null)
        assertNotNull("SPS missing from test stream", sps)
        assertNotNull("PPS missing from test stream", pps)
        val spsBody = H264.stripStartCode(sps!!)
        val ppsBody = H264.stripStartCode(pps!!)
        val texture = SurfaceTexture(0)
        val surface = Surface(texture)
        var codec: android.media.MediaCodec? = AvcCodecConfig.tryConfigure(
            320, 240, spsBody, ppsBody, surface, false, "AvcDeviceTest"
        )
        val hw = codec
        var started = hw != null && AvcCodecConfig.startCodec(hw, "hw", "AvcDeviceTest")
        if (!started) {
            codec = AvcCodecConfig.tryConfigureSoftware(
                320, 240, spsBody, ppsBody, surface, "AvcDeviceTest"
            )
            val sw = codec
            started = sw != null && AvcCodecConfig.startCodec(sw, "sw", "AvcDeviceTest")
        }
        assertNotNull("no AVC decoder on device", codec)
        assertTrue("AVC decoder did not start", started)
        val active = codec!!
        val queue = ArrayDeque<Long>()
        assertEquals(
            AvcQueueResult.Queued,
            AvcIo.queueInput(active, stream, true, 1L, 40_000L, queue)
        )
        val stats = StreamStats()
        var seen = false
        val deadline = SystemClock.elapsedRealtime() + 3_000L
        while (!seen && SystemClock.elapsedRealtime() < deadline) {
            seen = AvcIo.drainOutputs(active, queue, stats, 0L)
            if (!seen) Thread.sleep(10)
        }
        active.stop()
        active.release()
        surface.release()
        texture.release()
        assertTrue("decoder produced no frame", seen)
    }
}
