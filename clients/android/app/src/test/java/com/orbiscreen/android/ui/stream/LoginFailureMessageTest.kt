// Orbiscreen - LoginFailureMessageTest.kt (GPL-3.0-or-later)

package com.orbiscreen.android.ui.stream

import org.junit.Assert.assertTrue
import org.junit.Test
import java.net.ConnectException
import java.net.SocketTimeoutException
import javax.net.ssl.SSLHandshakeException

class LoginFailureMessageTest {
    private val host = "192.168.1.50"
    private val port = 8788

    @Test
    fun timeoutNamesTargetAndSuggestsConnectivityChecks() {
        val message = loginFailureMessage(host, port, SocketTimeoutException("failed to connect"))
        assertTrue(message.contains("192.168.1.50:8790"))
        assertTrue(message.contains("Timed out"))
        assertTrue(message.contains("Orbiscreen is running"))
    }

    @Test
    fun connectionRefusedIsDistinctFromCertificateFailure() {
        val message = loginFailureMessage(host, port, ConnectException("Connection refused"))
        assertTrue(message.contains("Could not connect to 192.168.1.50:8790"))
        assertTrue(message.contains("connection refused"))
        assertTrue(!message.contains("TLS handshake"))
    }

    @Test
    fun tlsFailureIncludesUnderlyingReason() {
        val message = loginFailureMessage(host, port, SSLHandshakeException("Handshake failed"))
        assertTrue(message.contains("TLS handshake with 192.168.1.50:8790 failed"))
        assertTrue(message.contains("Handshake failed"))
    }

    @Test
    fun unknownFailureKeepsExceptionTypeAndMessage() {
        val message = loginFailureMessage(host, port, IllegalStateException("stored credential missing"))
        assertTrue(message.contains("Login failed at 192.168.1.50:8790"))
        assertTrue(message.contains("IllegalStateException"))
        assertTrue(message.contains("stored credential missing"))
    }

    @Test
    fun prefixIsPreservedForPostForgetErrors() {
        val message = loginFailureMessage(
            host,
            port,
            SocketTimeoutException("timeout"),
            prefix = "Saved login removed. ",
        )
        assertTrue(message.startsWith("Saved login removed. Timed out"))
    }
}
