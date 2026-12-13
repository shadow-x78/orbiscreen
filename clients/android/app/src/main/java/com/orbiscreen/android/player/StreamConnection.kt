package com.orbiscreen.android.player

import kotlinx.coroutines.flow.StateFlow

internal interface StreamConnection {
    val event: StateFlow<StreamEvent>
    fun stop()
}
