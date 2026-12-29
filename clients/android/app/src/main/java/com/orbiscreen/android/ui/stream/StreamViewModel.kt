package com.orbiscreen.android.ui.stream

import android.Manifest
import android.content.Context
import android.content.pm.PackageManager
import androidx.core.content.ContextCompat
import androidx.lifecycle.ViewModel
import androidx.lifecycle.viewModelScope
import com.orbiscreen.android.audio.MicStreamer
import com.orbiscreen.android.data.PrefsStore
import com.orbiscreen.android.input.InputDispatcher
import com.orbiscreen.android.net.HostApi
import com.orbiscreen.android.net.HostSpec
import com.orbiscreen.android.player.DisconnectKind
import com.orbiscreen.android.player.IdrRequester
import com.orbiscreen.android.player.PlayerHolder
import com.orbiscreen.android.player.StreamEvent
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.delay
import kotlinx.coroutines.isActive
import kotlinx.coroutines.flow.MutableStateFlow
import kotlinx.coroutines.flow.StateFlow
import kotlinx.coroutines.flow.asStateFlow
import kotlinx.coroutines.flow.flatMapLatest
import kotlinx.coroutines.flow.stateIn
import kotlinx.coroutines.flow.SharingStarted
import kotlinx.coroutines.launch
import kotlinx.coroutines.selects.select
import kotlinx.coroutines.withContext
import java.net.ConnectException
import java.net.NoRouteToHostException
import java.net.SocketTimeoutException
import java.net.UnknownHostException
import javax.net.ssl.SSLException

private const val TOKEN_REFRESH_INTERVAL_MS = 30_000L


private const val GEOMETRY_POLL_INTERVAL_MS = 5_000L
private const val IDR_RETRY_INTERVAL_MS = 1_000L

enum class LoginStage { Checking, ConfirmFingerprint, Pending, Failed, Ready }

data class LoginState(
    val stage: LoginStage = LoginStage.Checking,
    val fingerprint: String = "",
    val message: String = "Connecting securely to host…",
    val saved: Boolean = false,
    val changed: Boolean = false,
)

enum class PairedLoginStep { Connect, Expired, Reconfirm }

internal fun pairedLoginStep(savedFingerprint: String, live: HostApi.ObservedCertificate): PairedLoginStep = when {
    !live.validNow -> PairedLoginStep.Expired
    live.fingerprint != savedFingerprint -> PairedLoginStep.Reconfirm
    else -> PairedLoginStep.Connect
}

internal const val HOST_CERT_EXPIRED_MESSAGE =
    "The host's certificate is not valid on this device. Check the tablet date and time, or restart Orbiscreen on the host to issue a new certificate, then retry."

internal fun loginFailureMessage(
    host: String,
    port: Int,
    error: Throwable,
    prefix: String = "",
): String {
    val tlsPort = if (port in 1..65533) port + HostSpec.TLS_PORT_OFFSET else port
    val target = "$host:$tlsPort"
    val reason = error.message?.lineSequence()?.firstOrNull()?.trim().orEmpty()
    val detail = when (error) {
        is SocketTimeoutException ->
            "Timed out connecting to $target. Check that the host is awake, Orbiscreen is running, and the tablet is on the same network."
        is ConnectException ->
            "Could not connect to $target (connection refused). Start or restart Orbiscreen on the host, then retry."
        is UnknownHostException, is NoRouteToHostException ->
            "Could not reach $target${if (reason.isNotEmpty()) ": $reason" else ""}."
        is SSLException ->
            "TLS handshake with $target failed${if (reason.isNotEmpty()) ": $reason" else ""}."
        else ->
            "Login failed at $target: ${error.javaClass.simpleName}${if (reason.isNotEmpty()) " ($reason)" else ""}."
    }
    return prefix + detail
}

internal fun resolveSelectedResolution(
    preset: String,
    nativeW: Int,
    nativeH: Int,
    hostW: Int = 0,
    hostH: Int = 0,
): Pair<Int, Int> {
    val (w, h) = when {
        preset == "host" || preset.isEmpty() ->
            if (hostW > 0 && hostH > 0) hostW to hostH else nativeW to nativeH
        preset == "720p" -> 1280 to 720
        preset == "1080p" -> 1920 to 1080
        preset == "1440p" -> 2560 to 1440
        preset == "2k" -> 2560 to 1600
        preset.startsWith("custom_") -> {
            val parts = preset.removePrefix("custom_").split("x")
            if (parts.size == 2) {
                (parts[0].toIntOrNull() ?: nativeW) to (parts[1].toIntOrNull() ?: nativeH)
            } else {
                nativeW to nativeH
            }
        }
        else -> nativeW to nativeH
    }
    if (w <= 0 || h <= 0) {
        return if (nativeW > 0 && nativeH > 0) {
            maxOf(nativeW, nativeH) to minOf(nativeW, nativeH)
        } else {
            DEFAULT_STREAM_W to DEFAULT_STREAM_H
        }
    }
    return maxOf(w, h) to minOf(w, h)
}

internal fun hasLocalResolutionChoice(preset: String): Boolean =
    preset.isNotEmpty() && preset != "host"

internal const val DEFAULT_STREAM_W = 1920
internal const val DEFAULT_STREAM_H = 1080

data class ProfileOption(val id: String, val name: String, val mode: String)

data class StreamState(
    val host: String,
    val port: Int,
    val event: StreamEvent = StreamEvent.Idle,
    val displayWidth: Int = 1920,
    val displayHeight: Int = 1080,
    val keyboardVisible: Boolean = false,
    val scaleMode: Int = 0,
    val resolutionLabel: String = "1920x1080",
    val notice: String? = null,
    val profiles: List<ProfileOption> = emptyList(),
    val activeProfileId: String? = null,
    val activeProfileMode: String? = null,
    val hostSleeping: Boolean = false,
    val hostSleepReason: String? = null,
)

@OptIn(kotlinx.coroutines.ExperimentalCoroutinesApi::class)
class StreamViewModel(
    private val context: Context,
    private val prefs: PrefsStore,
    val host: String,
    val port: Int,
) : ViewModel() {

    private val hostApi = HostApi()
    private val credentialStore = com.orbiscreen.android.data.HostCredentialStore(context)
    private val isLan = !com.orbiscreen.android.net.HostSpec.isLoopback(host)
    private val _login = MutableStateFlow(LoginState())
    val login: StateFlow<LoginState> = _login.asStateFlow()
    private var loginJob: kotlinx.coroutines.Job? = null
    private var proxy: com.orbiscreen.android.net.PinnedHostProxy? = null
    private var transportHost = if (isLan) "127.0.0.1" else host
    private var transportPort = if (isLan) 0 else port
    private val holders = MutableStateFlow(PlayerHolder(context, prefs))
    private val playerHolder get() = holders.value
    private var inputDispatcher: InputDispatcher? = null
    private var micStreamer: MicStreamer? = null
    private val _inputGeneration = MutableStateFlow(0)

    val inputGeneration: StateFlow<Int> = _inputGeneration.asStateFlow()
    private var sessionToken: String? = null
    private var displaySessionId: String? = null
    private var hostDisplayWidth = 0
    private var hostDisplayHeight = 0
    private val idrRequester = IdrRequester()
    private var waitingForKeyframe = false

    private suspend fun startMicIfEnabled() {
        if (!prefs.audioInputEnabled) return
        if (!com.orbiscreen.android.usb.UsbAccessoryManager.isAoaActive) return
        if (ContextCompat.checkSelfPermission(context, Manifest.permission.RECORD_AUDIO) !=
            PackageManager.PERMISSION_GRANTED
        ) {
            return
        }
        val streamer = micStreamer ?: MicStreamer(context).also { micStreamer = it }
        val token = freshToken()
        val identityKey = try {
            com.orbiscreen.android.net.ClientIdentity.from(context).key
        } catch (_: Exception) {
            null
        }
        streamer.start(transportHost, transportPort, token, displaySessionId, identityKey)
    }

    private fun stopMic() {
        micStreamer?.stop()
        micStreamer = null
    }

    private fun scaleModeFromPref(pref: String): Int = when (pref) {
        "fill" -> 3
        else -> 0
    }

    private val _state = MutableStateFlow(
        StreamState(
            host = host,
            port = port,
            event = StreamEvent.Connecting(android.net.Uri.parse("http://$host:$port/stream")),
            scaleMode = scaleModeFromPref(prefs.scaleMode),
        )
    )
    val state: StateFlow<StreamState> = _state.asStateFlow()

    @OptIn(kotlinx.coroutines.ExperimentalCoroutinesApi::class)
    val player = holders.flatMapLatest { it.player }.stateIn(viewModelScope, SharingStarted.Eagerly, null)
    @OptIn(kotlinx.coroutines.ExperimentalCoroutinesApi::class)
    val udpPlayer = holders.flatMapLatest { it.udpPlayer }.stateIn(viewModelScope, SharingStarted.Eagerly, null)
    @OptIn(kotlinx.coroutines.ExperimentalCoroutinesApi::class)
    val usbPlayer = holders.flatMapLatest { it.usbPlayer }.stateIn(viewModelScope, SharingStarted.Eagerly, null)
    val streamStats get() = playerHolder.stats

    fun detectNativeDisplay(): Triple<Int, Int, Int> {
        val windowManager = context.getSystemService(Context.WINDOW_SERVICE) as? android.view.WindowManager
        val display = if (android.os.Build.VERSION.SDK_INT >= android.os.Build.VERSION_CODES.R) {
            try {
                context.display ?: windowManager?.defaultDisplay
            } catch (_: Exception) {
                windowManager?.defaultDisplay
            }
        } else {
            @Suppress("DEPRECATION")
            windowManager?.defaultDisplay
        }
        val mode = display?.mode
        val physW = mode?.physicalWidth ?: context.resources.displayMetrics.widthPixels
        val physH = mode?.physicalHeight ?: context.resources.displayMetrics.heightPixels
        val nativeW = maxOf(physW, physH)
        val nativeH = minOf(physW, physH)
        val refreshRate = run {
            val hz = display?.supportedModes
                ?.maxOfOrNull { it.refreshRate }
                ?: mode?.refreshRate
                ?: 60f
            Math.round(hz).coerceIn(30, 240)
        }
        return Triple(nativeW, nativeH, refreshRate)
    }

    private suspend fun refreshHostGeometry() {
        val info = withContext(Dispatchers.IO) {
            runCatching { hostApi.info(transportHost, transportPort) }.getOrNull()
        } ?: return
        val hw = info.width
        val hh = info.height
        if (hw <= 0 || hh <= 0) return
        hostDisplayWidth = hw
        hostDisplayHeight = hh
        if (hasLocalResolutionChoice(prefs.resolutionPreset)) return
        if (displaySessionId != null) return
        val longEdge = maxOf(hw, hh)
        val shortEdge = minOf(hw, hh)
        val current = _state.value
        if (current.displayWidth == longEdge && current.displayHeight == shortEdge) return
        _state.value = current.copy(
            displayWidth = longEdge,
            displayHeight = shortEdge,
            resolutionLabel = "${longEdge}x$shortEdge",
        )
    }

    private fun clampToPanel(w: Int, h: Int): Pair<Int, Int> {
        val (nativeW, nativeH, _) = detectNativeDisplay()
        if (nativeW <= 0 || nativeH <= 0 || w <= 0 || h <= 0) return w to h
        val longEdge = minOf(maxOf(w, h), nativeW)
        val shortEdge = minOf(minOf(w, h), nativeH)
        return maxOf(longEdge, shortEdge) to minOf(longEdge, shortEdge)
    }

    private fun selectedResolution(): Pair<Int, Int> {
        val (nativeW, nativeH, _) = detectNativeDisplay()
        val (w, h) = resolveSelectedResolution(
            prefs.resolutionPreset,
            nativeW,
            nativeH,
            hostDisplayWidth,
            hostDisplayHeight,
        )
        return clampToPanel(w, h)
    }

    private suspend fun waitForAoaProxy() {
        if (!com.orbiscreen.android.net.HostSpec.isLoopback(host)) return
        if (com.orbiscreen.android.usb.UsbAccessoryManager.isAoaActive) return
        com.orbiscreen.android.usb.UsbAccessoryManager.init(context)
        val deadline = android.os.SystemClock.elapsedRealtime() + 2_000L
        while (!com.orbiscreen.android.usb.UsbAccessoryManager.isAoaActive &&
            android.os.SystemClock.elapsedRealtime() < deadline
        ) {
            delay(50)
        }
    }

    private suspend fun freshToken(forceRefresh: Boolean = false): String {
        if (isLan) return proxy?.localToken.orEmpty()
        return withContext(Dispatchers.IO) {
            val current = sessionToken
            if (!forceRefresh && !current.isNullOrBlank()) {
                return@withContext current
            }
            val h = transportHost
            val p = transportPort
            for (attempt in 1..6) {
                val t = hostApi.token(h, p)
                if (!t.isNullOrBlank()) {
                    sessionToken = t
                    inputDispatcher?.updateToken(t)
                    return@withContext t
                }
                if (attempt < 6) delay(250)
            }
            sessionToken.orEmpty()
        }
    }

    init {
        prefs.migrateResolutionPreset()
        viewModelScope.launch {
            holders.flatMapLatest { it.event }.collect { ev ->
                _state.value = _state.value.copy(event = ev)
                when (ev) {
                    is StreamEvent.Playing -> {
                        waitingForKeyframe = false
                        startMicIfEnabled()
                    }
                    is StreamEvent.Error -> {
                        waitingForKeyframe = true
                        stopMic()
                        requestIdr()
                    }
                    is StreamEvent.Connecting, is StreamEvent.Buffering ->
                        waitingForKeyframe = true
                    is StreamEvent.Disconnected, is StreamEvent.Idle -> {
                        waitingForKeyframe = false
                        stopMic()
                    }
                    else -> {}
                }
            }
        }
        viewModelScope.launch {
            while (isActive) {
                delay(IDR_RETRY_INTERVAL_MS)
                if (waitingForKeyframe &&
                    playerHolder.udpPlayer.value == null &&
                    playerHolder.usbPlayer.value == null
                ) {
                    requestIdr()
                }
            }
        }
        beginLogin()
        viewModelScope.launch {
            _state.collect { s ->
                inputDispatcher?.resize(s.displayWidth, s.displayHeight)
            }
        }
        viewModelScope.launch {
            launch {
                while (isActive) {
                    delay(GEOMETRY_POLL_INTERVAL_MS)
                    refreshHostGeometry()
                }
            }
            while (isActive && !isLan) {
                delay(TOKEN_REFRESH_INTERVAL_MS)
                freshToken(forceRefresh = true)
            }
        }
        viewModelScope.launch {
            holders.flatMapLatest { it.event }.collect { ev ->
                if (ev is StreamEvent.Playing && isLan) {
                    prefs.recentHost = com.orbiscreen.android.data.RecentHost(host = host, port = port)
                }
            }
        }
        viewModelScope.launch {
            var healthFailures = 0
            while (isActive) {
                delay(2000)
                if (_state.value.hostSleeping && prefs.dimOnHostSleep) {
                    healthFailures = 0
                    continue
                }
                if (_state.value.event !is StreamEvent.Playing || transportPort <= 0) {
                    healthFailures = 0
                    continue
                }
                val usbVideoActive = holders.value.usbPlayer.value != null
                val alive = checkHostAlive(transportHost, transportPort)
                healthFailures = if (alive) 0 else healthFailures + 1
                if (HostWatch.shouldDisconnect(usbVideoActive, healthFailures)) {
                    android.util.Log.w("StreamVM", "host unreachable while playing; triggering disconnect")
                    healthFailures = 0
                    playerHolder.release()
                    _state.value = _state.value.copy(
                        event = StreamEvent.Disconnected(DisconnectKind.DaemonStopped, "Host daemon stopped or disconnected")
                    )
                }
            }
        }
        viewModelScope.launch {
            while (isActive) {
                delay(750)
                val sessionId = displaySessionId
                if (sessionId.isNullOrBlank() || transportPort <= 0) continue
                val token = freshToken()
                if (token.isBlank()) continue
                val clientKey = try {
                    com.orbiscreen.android.net.ClientIdentity.from(context).key
                } catch (_: Exception) {
                    ""
                }
                val hostState = withContext(Dispatchers.IO) {
                    hostApi.hostState(
                        transportHost,
                        transportPort,
                        token,
                        clientKey,
                        sessionId,
                    )
                } ?: continue
                val sleeping = !hostState.active
                val wasSleeping = _state.value.hostSleeping
                _state.value = _state.value.copy(
                    hostSleeping = sleeping,
                    hostSleepReason = if (sleeping) hostState.state else null,
                )
                if (!wasSleeping && sleeping) {
                    stopMic()
                }
                if (wasSleeping && !sleeping) {
                    resumeFromHostSleep()
                }
            }
        }
    }

    private fun resumeFromHostSleep() {
        val event = _state.value.event
        if (event is StreamEvent.Disconnected || event is StreamEvent.Error || event is StreamEvent.Idle) {
            retry()
        } else {
            requestIdr()
        }
    }

    fun beginLogin() {
        loginJob?.cancel()
        loginJob = viewModelScope.launch {
            _login.value = LoginState()
            runLogin()
        }
    }

    private suspend fun runLogin(afterForgetting: Boolean = false) {
        val prefix = if (afterForgetting) "Saved login removed. " else ""
        try {
            if (!isLan) {
                _login.value = LoginState(LoginStage.Ready)
                connectStream()
                return
            }
            val saved = try {
                withContext(Dispatchers.IO) { credentialStore.load(host, port) }
            } catch (e: kotlinx.coroutines.CancellationException) {
                throw e
            } catch (e: Exception) {
                android.util.Log.w("OrbiLogin", "saved credential could not be read", e)
                _login.value = LoginState(
                    LoginStage.Failed,
                    saved = true,
                    message = "Saved login could not be read on this device. Forget it and verify the host fingerprint again.",
                )
                return
            }
            if (saved != null) {
                _login.value = LoginState(saved = true)
                val live = hostApi.observeCertificate(host, port)
                when (pairedLoginStep(saved.fingerprint, live)) {
                    PairedLoginStep.Connect -> connectPaired(saved)
                    PairedLoginStep.Expired -> _login.value = LoginState(
                        LoginStage.Failed,
                        saved = true,
                        message = HOST_CERT_EXPIRED_MESSAGE,
                    )
                    PairedLoginStep.Reconfirm -> _login.value =
                        LoginState(LoginStage.ConfirmFingerprint, live.fingerprint, saved = true, changed = true)
                }
            } else {
                val live = hostApi.observeCertificate(host, port)
                _login.value = if (live.validNow) {
                    LoginState(LoginStage.ConfirmFingerprint, live.fingerprint)
                } else {
                    LoginState(LoginStage.Failed, message = HOST_CERT_EXPIRED_MESSAGE)
                }
            }
        } catch (e: kotlinx.coroutines.CancellationException) {
            throw e
        } catch (e: Exception) {
            android.util.Log.w("OrbiLogin", "login failed for $host:$port", e)
            _login.value = _login.value.copy(
                stage = LoginStage.Failed,
                message = loginFailureMessage(host, port, e, prefix),
            )
        }
    }

    fun confirmFingerprint() {
        val confirming = _login.value.takeIf { it.stage == LoginStage.ConfirmFingerprint } ?: return
        val pin = confirming.fingerprint
        loginJob?.cancel()
        loginJob = viewModelScope.launch {
            if (confirming.changed) {
                _login.value = LoginState(LoginStage.Pending, pin, "Checking the saved login against the new certificate…", saved = true)
                try {
                    val saved = withContext(Dispatchers.IO) { credentialStore.load(host, port) }
                    if (saved != null && hostApi.credentialAccepted(host, port, pin, saved.credential)) {
                        val updated = saved.copy(fingerprint = pin)
                        withContext(Dispatchers.IO) { credentialStore.save(host, port, updated) }
                        connectPaired(updated)
                        return@launch
                    }
                    withContext(Dispatchers.IO) { credentialStore.forget(host, port) }
                } catch (e: kotlinx.coroutines.CancellationException) {
                    throw e
                } catch (e: Exception) {
                    android.util.Log.w("OrbiLogin", "saved login check failed: ${e.message}", e)
                    _login.value = LoginState(LoginStage.Failed, pin, saved = true,
                        message = "Could not check the saved login against the host's new certificate. Retry, or forget the saved login and pair again.")
                    return@launch
                }
            }
            _login.value = LoginState(LoginStage.Pending, pin, "Approve this device on the host.")
            try {
                val name = com.orbiscreen.android.net.ClientIdentity.from(context).name
                val id = hostApi.requestPairing(host, port, pin, name)
                repeat(150) {
                    delay(2000)
                    val status = hostApi.pairingStatus(host, port, pin, id)
                    when (status.status) {
                        "approved" -> {
                            val saved = com.orbiscreen.android.data.HostCredential(pin, requireNotNull(status.credential))
                            withContext(Dispatchers.IO) { credentialStore.save(host, port, saved) }
                            _login.value = _login.value.copy(saved = true)
                            connectPaired(saved)
                            return@launch
                        }
                        "unknown" -> error("Pairing expired or denied")
                    }
                }
                error("Pairing timed out")
            } catch (e: kotlinx.coroutines.CancellationException) {
                throw e
            } catch (e: Exception) {
                android.util.Log.w("OrbiLogin", "pairing failed: ${e.message}", e)
                _login.value = _login.value.copy(stage = LoginStage.Failed,
                    message = "Pairing failed, expired, or was denied. Retry and approve on the host. If approval was already claimed, request pairing again.")
            }
        }
    }

    fun forgetLogin() {
        loginJob?.cancel()
        loginJob = viewModelScope.launch {
            _login.value = LoginState(
                LoginStage.Checking,
                message = "Removing saved login…",
                saved = true,
            )
            try {
                withContext(Dispatchers.IO) { credentialStore.forget(host, port) }
            } catch (e: kotlinx.coroutines.CancellationException) {
                throw e
            } catch (e: Exception) {
                android.util.Log.w("OrbiLogin", "forget saved login failed", e)
                _login.value = LoginState(
                    LoginStage.Failed,
                    saved = true,
                    message = "Could not remove saved login: ${e.message ?: e.javaClass.simpleName}",
                )
                return@launch
            }
            resetTransport()
            _login.value = LoginState(
                LoginStage.Checking,
                message = "Saved login removed. Checking the host certificate…",
            )
            runLogin(afterForgetting = true)
        }
    }

    private suspend fun connectPaired(saved: com.orbiscreen.android.data.HostCredential) {
        resetTransport()
        proxy = withContext(Dispatchers.IO) {
            com.orbiscreen.android.net.PinnedHostProxy(host, port, saved.fingerprint, saved.credential) {
                viewModelScope.launch {
                    resetTransport()
                    _login.value = LoginState(LoginStage.Failed, saved = true,
                        message = "Host rejected this login. Forget the saved login and request approval again.")
                }
            }
        }
        transportPort = requireNotNull(proxy).port
        sessionToken = requireNotNull(proxy).localToken
        connectStream()
        _login.value = LoginState(LoginStage.Ready, saved = true)
    }

    private fun resetTransport() {
        stopMic()
        playerHolder.release()
        holders.value = PlayerHolder(context, prefs)
        waitingForKeyframe = false
        inputDispatcher?.release()
        inputDispatcher = null
        _inputGeneration.value += 1
        proxy?.close()
        proxy = null
        sessionToken = null
        displaySessionId = null
    }

    private suspend fun connectStream() {
            if (!isLan) {
                waitForAoaProxy()
                if (com.orbiscreen.android.usb.UsbAccessoryManager.isAoaActive) {
                    val p = com.orbiscreen.android.usb.UsbAccessoryManager.localProxyPort
                    if (p in 1..65535) {
                        transportHost = "127.0.0.1"
                        transportPort = p
                    }
                }
            }
            val info = withContext(Dispatchers.IO) {
                var t: String? = null
                var retries = 0
                while (t.isNullOrBlank() && retries < 6) {
                    t = freshToken()
                    if (!t.isNullOrBlank()) break
                    delay(250)
                    retries++
                }
                val i = hostApi.info(transportHost, transportPort)
                t to i
            }
            sessionToken = info.first
            info.first?.let { inputDispatcher?.updateToken(it) }
            val token = info.first.orEmpty()
            val hostInfo = info.second
            if (hostInfo != null && hostInfo.width > 0 && hostInfo.height > 0) {
                hostDisplayWidth = hostInfo.width
                hostDisplayHeight = hostInfo.height
            }
            val (requestedW, requestedH) = selectedResolution()
            val identity = identityForSession(requestedW, requestedH)
            val session = if (token.isNotBlank()) {
                hostApi.openSession(
                    transportHost,
                    transportPort,
                    token,
                    identity,
                    prefs.profileId.takeIf { it.isNotBlank() },
                )
            } else {
                null
            }
            if (isLan && session == null) {
                android.util.Log.w(
                    "OrbiLogin",
                    "no per-client display session from host; using the default display",
                )
            }
            displaySessionId = session?.id
            inputDispatcher?.sessionId = session?.id
            if (session != null) refreshProfiles()
            if (!isLan && session == null) {
                _state.value = _state.value.copy(
                    event = StreamEvent.Error(-4, "USB session failed"),
                )
                return
            }
            val (targetW, targetH) = selectedResolution()
            val hostW = hostInfo?.width?.takeIf { it > 0 }
            val hostH = hostInfo?.height?.takeIf { it > 0 }
            val fallbackHost = if (session == null && hostW != null && hostH != null) {
                val longEdge = maxOf(hostW, hostH)
                val shortEdge = minOf(hostW, hostH)
                if (hasLocalResolutionChoice(prefs.resolutionPreset) &&
                    (longEdge != targetW || shortEdge != targetH)
                ) {
                    prefs.resolutionPreset = "host"
                }
                longEdge to shortEdge
            } else {
                null
            }
            val w = session?.width?.takeIf { it > 0 }
                ?: fallbackHost?.first
                ?: targetW.takeIf { it > 0 }
                ?: identity.width
            val h = session?.height?.takeIf { it > 0 }
                ?: fallbackHost?.second
                ?: targetH.takeIf { it > 0 }
                ?: identity.height
            _state.value = _state.value.copy(
                displayWidth = w,
                displayHeight = h,
                resolutionLabel = "${w}x${h}",
            )
            inputDispatcher?.resize(
                _state.value.displayWidth,
                _state.value.displayHeight,
            )
            playerHolder.refreshSession = { reopenDisplaySession() }
            playerHolder.onResolutionFallback = { w, h -> updateDimensions(w, h) }
            playerHolder.udpKeyIssuer = { opened ->
                if (!isLan) {
                    null
                } else {
                    val fresh = freshToken()
                    val issued = withContext(Dispatchers.IO) {
                        hostApi.issueUdpKey(transportHost, transportPort, fresh, opened.id)
                    }
                    if (issued == null) {
                        android.util.Log.w("StreamVM", "UDP key was not issued on session refresh")
                        null
                    } else {
                        com.orbiscreen.android.player.UdpVideoTarget(
                            host = host,
                            port = issued.udpPort,
                            keyId = issued.keyId,
                            secret = issued.secret,
                            sessionId = opened.id,
                            httpHost = transportHost,
                            httpPort = transportPort,
                        )
                    }
                }
            }
            val udpTarget = if (isLan && session != null && token.isNotBlank()) {
                val issued = withContext(Dispatchers.IO) {
                    hostApi.issueUdpKey(transportHost, transportPort, token, session.id)
                }
                if (issued == null) {
                    android.util.Log.w("StreamVM", "UDP key was not issued; using MPEG-TS")
                    null
                } else {
                    com.orbiscreen.android.player.UdpVideoTarget(
                        host = host,
                        port = issued.udpPort,
                        keyId = issued.keyId,
                        secret = issued.secret,
                        sessionId = session.id,
                        httpHost = transportHost,
                        httpPort = transportPort,
                    )
                }
            } else {
                null
            }
            playerHolder.build(
                transportHost,
                transportPort,
                session,
                tokenProvider = { freshToken() },
                udp = udpTarget,
            )
    }

    private fun requestIdr() {
        if (isLan && (proxy == null || displaySessionId == null)) return
        waitingForKeyframe = true
        val udp = playerHolder.udpPlayer.value
        if (udp != null) {
            udp.requestIdr()
            return
        }
        val usb = playerHolder.usbPlayer.value
        if (usb != null) {
            usb.requestIdr()
            return
        }
        idrRequester.request { ensureInput().control("idr") }
    }

    fun ensureInput(): InputDispatcher {
        val dispatcher = inputDispatcher ?: InputDispatcher(
            host = transportHost,
            port = transportPort,
            displayWidth = state.value.displayWidth,
            displayHeight = state.value.displayHeight,
            token = sessionToken ?: "",
            tokenProvider = { sessionToken ?: "" },
            sessionIdProvider = { displaySessionId },
        ).also {
            it.pointerSpeed = prefs.pointerSpeed
            it.onUnauthorized = {
                viewModelScope.launch { freshToken(forceRefresh = true) }
            }
            inputDispatcher = it
        }
        
        dispatcher.sessionId = displaySessionId
        sessionToken?.let { dispatcher.updateToken(it) }
        dispatcher.resize(state.value.displayWidth, state.value.displayHeight)
        return dispatcher
    }

    val pointerSpeed: Float
        get() = prefs.pointerSpeed

    fun setPointerSpeed(speed: Float) {
        prefs.pointerSpeed = speed
        inputDispatcher?.pointerSpeed = speed
    }

    fun disconnect() {
        loginJob?.cancel()
        val id = displaySessionId
        val token = sessionToken
        val closingProxy = proxy
        proxy = null
        displaySessionId = null
        sessionToken = null
        waitingForKeyframe = false
        inputDispatcher?.release()
        inputDispatcher = null
        playerHolder.release()
        val closingHost = transportHost
        val closingPort = transportPort
        viewModelScope.launch {
            try {
                if (!id.isNullOrBlank() && !token.isNullOrBlank()) {
                    hostApi.closeSession(closingHost, closingPort, token, id)
                }
            } finally {
                closingProxy?.close()
            }
        }
    }

    private fun identityForSession(width: Int, height: Int): com.orbiscreen.android.net.ClientIdentity {
        val identity = com.orbiscreen.android.net.ClientIdentity.from(context, width, height)
        val reserveAudio = isLan && prefs.audioOutputEnabled && prefs.audioOverWifi
        return if (reserveAudio) {
            identity.copy(bitrateKbps = (identity.bitrateKbps - 96).coerceAtLeast(1_000))
        } else {
            identity
        }
    }

    private suspend fun reopenDisplaySession(): com.orbiscreen.android.net.HostApi.SessionInfo? {
        val token = freshToken(forceRefresh = true)
        val (requestedW, requestedH) = selectedResolution()
        val identity = identityForSession(requestedW, requestedH)
        val session = if (token.isNotBlank()) {
            hostApi.openSession(
                transportHost,
                transportPort,
                token,
                identity,
                prefs.profileId.takeIf { it.isNotBlank() },
            )
        } else {
            null
        }
        displaySessionId = session?.id
        inputDispatcher?.sessionId = session?.id
        if (session != null) refreshProfiles()
        if (session != null) {
            _state.value = _state.value.copy(
                displayWidth = session.width,
                displayHeight = session.height,
                resolutionLabel = "${session.width}x${session.height}",
            )
            inputDispatcher?.resize(session.width, session.height)
        }
        return session
    }

    fun retry() = playerHolder.retry(transportHost, transportPort) { freshToken(forceRefresh = true) }

    fun toggleKeyboard() {
        _state.value = _state.value.copy(keyboardVisible = !_state.value.keyboardVisible)
    }

    fun lock() {
        ensureInput().control("lock") { ok ->
            if (!ok) {
                _state.value = _state.value.copy(
                    notice = "The host refused the lock request. Over USB, host desktop actions " +
                        "need the session token from the host's start banner."
                )
            }
        }
    }

    fun dismissNotice() {
        _state.value = _state.value.copy(notice = null)
    }

    fun setScaleModeByKey(key: String) {
        prefs.scaleMode = key
        _state.value = _state.value.copy(scaleMode = scaleModeFromPref(key))
    }

    fun setResolutionPreset(preset: String, w: Int, h: Int) {
        val previousPreset = prefs.resolutionPreset
        prefs.resolutionPreset = preset
        val (targetW, targetH) = selectedResolution()
        val label = when (preset) {
            "host" -> "Host ${targetW}x$targetH"
            "native" -> "Native ${targetW}x$targetH"
            else -> "${targetW}x$targetH"
        }
        updateDimensions(
            targetW,
            targetH,
            label,
            keepPreset = true,
            previousPreset = previousPreset,
            syncHost = displaySessionId != null || preset != "host",
        )
    }

    private fun restoreRejectedResolution(
        previousPreset: String,
        previousWidth: Int,
        previousHeight: Int,
        previousLabel: String,
        requestedLabel: String,
    ) {
        val restorePreset = previousPreset.ifEmpty { "host" }
        prefs.resolutionPreset = restorePreset
        val hostW = hostDisplayWidth
        val hostH = hostDisplayHeight
        val (w, h) = if (restorePreset == "host" && hostW > 0 && hostH > 0) {
            maxOf(hostW, hostH) to minOf(hostW, hostH)
        } else {
            previousWidth to previousHeight
        }
        val label = when (restorePreset) {
            "host" -> "Host ${w}x$h"
            "native" -> "Native ${w}x$h"
            else -> previousLabel.takeIf { restorePreset.startsWith("custom_") } ?: "${w}x$h"
        }
        inputDispatcher?.resize(w, h)
        _state.value = _state.value.copy(
            displayWidth = w,
            displayHeight = h,
            resolutionLabel = label,
            notice = "Host could not switch to $requestedLabel; using ${w}x$h.",
        )
        prefs.profileId = ""
        refreshProfiles()
    }

    fun updateDimensions(
        w: Int,
        h: Int,
        label: String = "${w}x$h",
        fps: Int = detectNativeDisplay().third,
        keepPreset: Boolean = false,
        previousPreset: String? = null,
        syncHost: Boolean = true,
    ) {
        if (w > 0 && h > 0) {
            val (clampedW, clampedH) = clampToPanel(w, h)
            val requested = maxOf(w, h) to minOf(w, h)
            val finalLabel =
                if (clampedW to clampedH == requested) label else "${clampedW}x${clampedH}"
            val beforePreset = previousPreset ?: prefs.resolutionPreset
            val before = _state.value
            if (!keepPreset) prefs.resolutionPreset = "custom_${clampedW}x$clampedH"
            _state.value = before.copy(
                displayWidth = clampedW,
                displayHeight = clampedH,
                resolutionLabel = finalLabel,
            )
            inputDispatcher?.resize(clampedW, clampedH)
            if (syncHost) {
                ensureInput().control("set_resolution", org.json.JSONObject().apply {
                    put("width", clampedW)
                    put("height", clampedH)
                    put("fps", fps)
                    displaySessionId?.let { put("session", it) }
                }) { ok ->
                    if (!ok) {
                        viewModelScope.launch {
                            restoreRejectedResolution(
                                beforePreset,
                                before.displayWidth,
                                before.displayHeight,
                                before.resolutionLabel,
                                finalLabel,
                            )
                        }
                    }
                }
            }
            prefs.profileId = ""
            refreshProfiles()
        }
    }

    fun refreshProfiles() {
        val sessionId = displaySessionId ?: return
        viewModelScope.launch {
            val token = freshToken()
            if (token.isBlank()) return@launch
            val clientKey = try {
                com.orbiscreen.android.net.ClientIdentity.from(context).key
            } catch (_: Exception) {
                ""
            }
            val json = withContext(Dispatchers.IO) {
                hostApi.listProfiles(transportHost, transportPort, token, clientKey, sessionId)
            } ?: return@launch
            if (!json.optBoolean("ok", false) || !json.optBoolean("supported", false)) {
                _state.value = _state.value.copy(
                    profiles = emptyList(),
                    activeProfileId = null,
                    activeProfileMode = null,
                )
                return@launch
            }
            val list = mutableListOf<ProfileOption>()
            json.optJSONArray("profiles")?.let { array ->
                for (i in 0 until array.length()) {
                    val item = array.optJSONObject(i) ?: continue
                    val id = item.optString("id")
                    if (id.isBlank()) continue
                    list += ProfileOption(
                        id = id,
                        name = item.optString("name", id),
                        mode = item.optString("mode", "extended"),
                    )
                }
            }
            var activeId: String? = null
            var activeMode: String? = null
            json.optJSONArray("active")?.let { array ->
                for (i in 0 until array.length()) {
                    val item = array.optJSONObject(i) ?: continue
                    if (item.optString("session_id") != sessionId && activeId == null) {
                        activeId = item.optString("profile_id").takeIf { it.isNotBlank() }
                        activeMode = item.optString("profile_mode").takeIf { it.isNotBlank() }
                    }
                    if (item.optString("session_id") == sessionId) {
                        activeId = item.optString("profile_id").takeIf { it.isNotBlank() }
                        activeMode = item.optString("profile_mode").takeIf { it.isNotBlank() }
                        break
                    }
                }
            }
            _state.value = _state.value.copy(
                profiles = list,
                activeProfileId = activeId,
                activeProfileMode = activeMode,
            )
        }
    }

    fun applyProfile(profileId: String?) {
        val sessionId = displaySessionId ?: return
        viewModelScope.launch {
            val token = freshToken()
            if (token.isBlank()) return@launch
            val selected = if (profileId.isNullOrBlank()) "default" else profileId
            val json = withContext(Dispatchers.IO) {
                hostApi.setProfile(transportHost, transportPort, token, sessionId, selected)
            }
            if (json == null || !json.optBoolean("ok", false)) {
                val error = json?.optString("error")?.takeIf { it.isNotBlank() }
                    ?: "Could not apply profile"
                _state.value = _state.value.copy(notice = error)
                return@launch
            }
            prefs.profileId = profileId.orEmpty()
            val width = json.optInt("width", _state.value.displayWidth)
            val height = json.optInt("height", _state.value.displayHeight)
            if (width > 0 && height > 0) {
                inputDispatcher?.resize(width, height)
                _state.value = _state.value.copy(
                    displayWidth = width,
                    displayHeight = height,
                    resolutionLabel = "${width}x$height",
                )
            }
            refreshProfiles()
            ensureInput().control("idr", org.json.JSONObject().apply {
                put("session", sessionId)
            })
        }
    }

    fun onPause() {
        playerHolder.onAppBackgrounded()
    }

    fun onResume() {
        playerHolder.onAppForegrounded()
    }

    fun ctrlAltDel() {
        ensureInput().control("ctrl_alt_del")
    }

    private suspend fun checkHostAlive(targetHost: String, targetPort: Int): Boolean =
        hostApi.isAlive(targetHost, targetPort)

    override fun onCleared() {
        stopMic()
        disconnect()
        inputDispatcher?.release()
        Thread({ runCatching { hostApi.evictConnections() } }, "OrbiHealthRelease")
            .apply { isDaemon = true }.start()
        super.onCleared()
    }
}
