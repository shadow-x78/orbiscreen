package com.orbiscreen.android.ui.stream

import androidx.activity.compose.BackHandler
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.navigationBarsPadding
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.layout.statusBarsPadding
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.text.selection.SelectionContainer
import androidx.compose.foundation.verticalScroll
import androidx.compose.material3.AlertDialog
import androidx.compose.material3.Button
import androidx.compose.material3.CircularProgressIndicator
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Surface
import androidx.compose.material3.Text
import androidx.compose.material3.TextButton
import androidx.compose.runtime.Composable
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.setValue
import androidx.compose.ui.Modifier
import androidx.compose.ui.text.font.FontFamily
import androidx.compose.ui.unit.dp

@Composable
fun LanLoginScreen(viewModel: StreamViewModel, login: LoginState, onBack: () -> Unit) {
    val cancel = { viewModel.disconnect(); onBack() }
    var confirmForget by remember { mutableStateOf(false) }
    BackHandler(onBack = cancel)
    if (confirmForget) {
        AlertDialog(
            onDismissRequest = { confirmForget = false },
            title = { Text("Forget saved login?") },
            text = {
                Text("This removes the saved credential and pinned certificate from this device. You will need to verify the host fingerprint and approve the device on the host again. It does not revoke the old credential on the host.")
            },
            confirmButton = {
                TextButton(onClick = {
                    confirmForget = false
                    viewModel.forgetLogin()
                }) { Text("Forget and verify") }
            },
            dismissButton = {
                TextButton(onClick = { confirmForget = false }) { Text("Cancel") }
            },
        )
    }
    Surface(modifier = Modifier.fillMaxSize()) {
        Column(
            modifier = Modifier
                .fillMaxSize()
                .statusBarsPadding()
                .navigationBarsPadding()
                .verticalScroll(rememberScrollState())
                .padding(24.dp),
            verticalArrangement = Arrangement.spacedBy(16.dp),
        ) {
            Text("Host login", style = MaterialTheme.typography.headlineMedium)
            Text("${viewModel.host}:${viewModel.port}")
            when (login.stage) {
                LoginStage.Checking, LoginStage.Pending -> {
                    CircularProgressIndicator()
                    Text(login.message)
                    if (login.stage == LoginStage.Pending) {
                        Text("Keep this screen open. Approval expires after a few minutes. Login and streaming use encrypted HTTPS; USB loopback is unchanged.")
                    }
                }
                LoginStage.ConfirmFingerprint -> {
                    if (login.changed) {
                        Text("The host certificate changed", style = MaterialTheme.typography.titleLarge)
                        Text("This host now presents a different certificate from the one saved on this device. That is expected once after Orbiscreen on the host was updated (it now keeps a long-lived certificate for logins), reinstalled, or had its certificate files removed. Compare this SHA-256 fingerprint with the one the host logs at startup (journalctl --user -u orbiscreen). Do not continue unless every character matches.")
                    } else {
                        Text("Verify the host certificate", style = MaterialTheme.typography.titleLarge)
                        Text("Compare this SHA-256 fingerprint with the fingerprint shown locally on your host. Do not approve unless every character matches. This explicitly trusts this certificate for this host address, including its hostname identity.")
                    }
                    SelectionContainer {
                        Text(login.fingerprint.chunked(2).joinToString(":"), fontFamily = FontFamily.Monospace)
                    }
                    if (login.changed) {
                        Text("If it matches, your saved login is kept and no new approval is needed on the host. If the host no longer accepts it, a normal pairing request follows.")
                        Button(onClick = viewModel::confirmFingerprint, modifier = Modifier.fillMaxWidth()) {
                            Text("Fingerprint matches — keep saved login")
                        }
                        TextButton(onClick = { confirmForget = true }) { Text("Forget saved login and pair again") }
                    } else {
                        Button(onClick = viewModel::confirmFingerprint, modifier = Modifier.fillMaxWidth()) {
                            Text("Fingerprint matches — request approval")
                        }
                    }
                }
                LoginStage.Failed -> {
                    Text(login.message, color = MaterialTheme.colorScheme.error)
                    Button(onClick = viewModel::beginLogin) { Text("Retry secure login") }
                    if (login.saved) {
                        TextButton(onClick = { confirmForget = true }) { Text("Forget saved login and verify again") }
                        Text("Forgetting removes this device's saved credential and pinned certificate. It does not revoke a credential on the host; use the host's paired-client controls for revocation.")
                    }
                }
                LoginStage.Ready -> Unit
            }
            TextButton(onClick = cancel) { Text("Cancel and return to hosts") }
        }
    }
}
