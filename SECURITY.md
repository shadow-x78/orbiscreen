<div align="center">

# Security Policy - Orbiscreen

[![Version](https://img.shields.io/badge/version-0.49.6-2563eb?style=flat-square&logo=semver)](CHANGELOG.md)
[![License](https://img.shields.io/badge/license-GPL--3.0-dc2626?style=flat-square)](LICENSE)
![Rust](https://img.shields.io/badge/rust-1.92%2B-16a34a?style=flat-square&logo=rust)
![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20Android-9333ea?style=flat-square&logo=linux)

</div>

---

## Table of Contents

- [Supported Versions](#supported-versions)
- [Reporting a Vulnerability](#reporting)
- [Disclosure Policy](#disclosure)
- [Security Considerations](#considerations)
- [Trust Boundaries](#trust-boundaries)
- [Security Audit](#audit)
- [Hall of Fame](#hall-of-fame)

---

<a id="supported-versions"></a>
## Supported Versions

| Version | Supported |
|---------|-----------|
| 0.43.x | ✅ Active development |
| 0.42.x | ⚠️ Maintenance |
| 0.41.x | ⚠️ Maintenance |
| < 0.41  | ❌ Not supported |

Only the latest minor release receives security updates. Ensure you build from `main` before reporting.

---

<a id="reporting"></a>
## Reporting a Vulnerability

If you discover a security vulnerability in Orbiscreen, please report it **responsibly** and **privately**.

**Preferred method:**
- Open a private security advisory on GitHub:
  [Security Advisories →](https://github.com/shadow-x78/orbiscreen/security/advisories/new)

**Alternative method:**
- Email `shadow-x7@red-shadows-rs.com`, or use the GitHub security advisory above.

**What to include:**

| Field | Details |
|-------|---------|
| Description | Clear explanation of the vulnerability |
| Reproduction | Steps to reproduce - minimal PoC if possible |
| Component | Affected crate / module and version |
| Impact | Privilege escalation, input injection, data exposure, etc. |
| Fix | Suggested mitigation (optional) |

**Response timeline:**

| Phase | Timeframe |
|-------|-----------|
| Initial acknowledgment | Within 72 hours |
| Impact assessment | Within 7 days |
| Patch development | Within 30 days (critical) |
| Public disclosure | Coordinated after fix is released |

---

<a id="disclosure"></a>
## Disclosure Policy

We follow a **coordinated disclosure** model:

1. Report received and acknowledged
2. Vulnerability validated and severity assessed
3. Fix developed and tested
4. Patch released to all supported versions
5. Public disclosure with credit to reporter (if desired)

> **No premature disclosure.** Do not open public issues or pull requests for security bugs until the fix is released.

---

<a id="considerations"></a>
## Security Considerations

### Scope (v0.35.0)

Orbiscreen is a Linux host daemon plus a Material 3 Android client and a browser web client that:
- Creates compositor-native virtual displays without root: KWin's `zkde_screencast_unstable_v1` on Plasma, headless outputs via sway/Hyprland IPC on wlroots, falling back to the `evdi` kernel module or primary-desktop capture (Wayland portal or X11) when unavailable
- Captures screen contents via the evdi framebuffer, `zwlr_screencopy_manager_v1` (wlroots), Wayland portal (`ashpd` + PipeWire), KWin virtual streams, or X11 (MIT-SHM `x11rb`)
- Injects input events via wlroots-native protocols (`virtual-keyboard` / `wlr-virtual-pointer`), X11 XTEST, `ashpd` RemoteDesktop, or `evdevil` (uinput)
- Streams MPEG-TS/H.264 over HTTP (`/stream`) to Android and browser clients - WebRTC is not used
- Exposes a token-authenticated control-plane HTTP API at `/api/control` (lock, blank, unblank, ctrl-alt-del)
- Exposes public `/api/info` (display resolution, encoder, version) and `/health`
- Persists portal restore tokens (GNOME dialog-free re-grant) in `$XDG_STATE_HOME/orbiscreen/portal.json`
- Provides `orbiscreen doctor` for diagnostics and `doctor --fix` to install/load the EVDI module via the distro package manager

### Token Model and Its Limits

Since v0.11.0, `/stream`, `/input` and `/api/control` require a per-session access token (32 random bytes, base64url) presented as `Authorization: Bearer <token>` or `?token=<token>`.

Clients obtain the token in two ways:

1. **mDNS TXT record** of the advertised `_orbiscreen._tcp.` service (`token=...`)
2. **`GET /client/config.json`:** intentionally unauthenticated, so the bundled web client can bootstrap itself

**Threat model:** anyone who can reach the HTTP port can read `/client/config.json` and therefore learn the token. The token is therefore **abuse protection against casual/unintended use** (scanners, wrong-device connections, neighbors probing the port), **not** protection against a determined attacker on your LAN. It stops nothing from an attacker who already has network access to the port, and it is transmitted in cleartext.

- **TLS is planned** for a future release; until then the session token rides over plain HTTP. The USB transport (Android Open Accessory bulk) keeps the stream entirely inside the USB cable, no LAN exposure at all on that path, and the token is still required.
- The Android client's `network_security_config.xml` therefore permits cleartext HTTP globally. This is deliberate: the app only ever connects to LAN hosts the user selects (mDNS discovery or manual entry), and Android's per-domain cleartext exceptions cannot express arbitrary LAN IP addresses. All requests still require the per-session token.
- The token is regenerated on every daemon start, so restarting the daemon invalidates all previously issued tokens.
- `/health`, `/api/info`, `/client/config.json`, `/client/*` stay public by design (liveness, metadata, web-client bootstrap).

Run `orbiscreen start --no-mdns` to stop advertising the host (and the token TXT record) if discovery is not needed.

### Device Pairing

Devices that need to authenticate without the per-session token (for example after the
session token rotates) submit a pairing request to the public `/api/pair/request`
endpoint. A request carries the device label and the requester's IP, queues for up
to 10 minutes, and is worthless without host approval: the credential it yields is
handed only to the same IP that submitted the request (`/api/pair/status` doubles as
the claim endpoint).

Approval is a host-side decision and runs through two uid-gated surfaces:

- `orbiscreen pair list | approve [id] | deny [id] | revoke <client id>` on the CLI
- `POST /api/pair` with the host admin token (what the web client's host-approvals
  modal uses)

Both reach the same in-memory registry the HTTP API serves, through the daemon's
session-bus interface (`com.orbiscreen.Daemon`, owner-uid only). Credentials are
stored as SHA-256 hashes, never in the clear, and revocation flips the stored
client's status so its credential stops verifying immediately.

### Trust Boundaries

The daemon draws two boundaries, and it is worth being explicit about which side of each one a
given peer falls on.

**Loopback is trusted, but only partly.** `GET /client/config.json` hands out a token to any peer
that reaches the signaling port over `127.0.0.1` or `::1` with no credential. This exists because
the USB/AOA transport depends on it: the AOA bridge dials the signaling port from loopback on
behalf of whatever accessory is attached, and the Android client bootstraps its token through that
bridge. The bridge is a transparent byte proxy, so the host cannot tell a legitimate tablet from
any other AOA device that is plugged in.

What an unauthenticated loopback peer receives is **not** the master session token. It is a
separate, per-daemon-start **restricted** token, generated fresh on every start, never written to
disk, never printed in the banner, and never advertised over mDNS. The restricted token is refused
by `/api/control` for `lock`, `blank`, `unblank` and `ctrl_alt_del`, so it cannot lock the session,
blank the screen or force Ctrl+Alt+Del on the host. It can stream video, inject input into its own
session, request keyframes and change its own resolution, which is what the USB client needs.

The practical consequence that remains: **a malicious USB device that enumerates as an AOA
accessory can still stream the desktop and inject keyboard, pointer, touch and pen input into it.**
That is inherent to presenting a second screen over a cable to a device you do not control.
Requiring pairing approval before any USB access would remove it, but pairing is deliberately
LAN-only (`pairingUrl` rejects a loopback host), so supporting it over the accessory proxy is a
protocol change on both sides and is not implemented.

Do not attach accessories you do not trust, and do not leave a hosted machine's USB port reachable
by untrusted hardware.

**Session ownership is enforced.** A session created by a paired client is bound to that client.
`DELETE /api/session`, `POST /api/udp-key`, and the `idr` and `set_resolution` actions in
`/api/control` all check that the credential on the request belongs to the session being acted on.
A holder of the shared token that is *not* a paired client is refused when the target session has
a paired owner. A session whose owner has been revoked or denied is treated as unowned, so it can
still be released rather than being stranded until the idle reaper collects it.

**Resource ceilings.** At most `MAX_LIVE_SESSIONS` (8) per-client displays exist at once, since
each one pins a KWin virtual output, a hardware encoder and a set of uinput devices. The idle
reaper reclaims unwatched sessions, and the admission path evicts never-viewed ones before
refusing a new session. WebTransport accepts at most 16 sessions that have connected but not yet
authenticated, and each has a 10 s handshake deadline.

### Known Risk Areas

| Area | Risk | Mitigation |
|------|------|------------|
| `uinput` injection | Any process holding the virtual touchscreen can inject arbitrary input | The daemon opens the uinput device exclusively; restrict `/dev/uinput` permissions on the host |
| Screen capture | Frames contain everything rendered to the captured display | With evdi/KWin/wlroots virtual outputs capture targets a dedicated output; portal/X11 fallbacks capture the *primary* desktop (see `GetStatus.capture_backend`) |
| Cleartext HTTP `/stream` | A LAN attacker who knows the token can view the desktop stream | Binds on `0.0.0.0` by default so Android/web clients can connect on the LAN; access requires the per-session token; firewall the port on untrusted networks. USB/AOA never leaves the cable. |
| `/api/control` | A client holding the token can call lock/blank/ctrl-alt-del | Token-authenticated since v0.11.0; host tools (`loginctl`, `xset`, …) are invoked as the daemon user |
| evdi kernel module | DKMS + Secure Boot signing is distro-specific | Module loading is the host administrator's responsibility |
| mDNS advertising (`_orbiscreen._tcp.`) | Host name, port and session token are broadcast on the local network | Start with `--no-mdns` to disable advertising |
| Android / web input model | `InputDispatcher` / web client post absolute pointer / wheel / stylus / keyboard events to `/input` | `/input` requires the session token (v0.11.0); wheel steps are clamped per event on the host |
| Token readable at `/client/config.json` | Any loopback peer receives a working credential, and the AOA bridge makes an attached USB device a loopback peer | Loopback peers get a **restricted** token that cannot reach host actions; see [Trust Boundaries](#trust-boundaries). Remote peers must present the master token. |
| Compositor IPC (sway/Hyprland) | The daemon trusts `$SWAYSOCK` / the Hyprland instance socket from the session environment to create/destroy headless outputs | Sockets are local and owned by the session user; output names returned by the compositor are charset-validated before use in IPC commands; a compromised compositor already owns the session |
| Portal restore tokens | `$XDG_STATE_HOME/orbiscreen/portal.json` holds ScreenCast/RemoteDesktop grants; theft allows silent screen sharing as long as the grant lives | Written atomically with `0600` file and `0700` state directory (v0.13.0); delete the file to revoke; GNOME revokes grants marked `ExplicitlyRevoked` when the token is removed |
| `orbiscreen doctor --fix` | Runs the detected package manager (`dnf`/`apt`/`pacman`/`zypper`) and `sudo modprobe evdi` | Install commands are hardcoded per-distro (never built from file contents), the plan is printed and requires explicit confirmation unless `--yes` is given, and it only runs when the user invokes it |

### Keystore Rotation (Android)

The Android release signing key (`orbiscreen-release.keystore`) was removed from the repository in v0.11.0; it remains in git history for anyone who cloned before the removal. Consequences:

- Anyone who pulled the old keystore still holds the private key and could sign APKs that Android treats as updates to existing installations.
- Builds going forward use a new key, so APKs signed with the old key have a **mismatched signature** and cannot be upgraded in place - uninstall the old app before installing APKs signed with the new key.
- Treat any pre-removal clone of this repository as leaked key material; do not grant it trust.

### Recommendations

1. **Run the daemon as a non-root user** with explicit `/dev/uinput` + `/dev/dri/card*` permissions via `udev` rules.

2. **Do not expose the signaling port** (`8788` by default) to untrusted networks. The daemon binds to `0.0.0.0` so LAN clients can connect; firewall the port (or run the daemon inside a network namespace that only exposes `127.0.0.1`) when you do not want LAN exposure. USB tablets use AOA and do not need the port on the LAN.

3. **Build from source** from the official repository:
   ```bash
   git clone https://github.com/shadow-x78/orbiscreen.git
   ```

4. **Review the `evdi` kernel module** provenance before loading it; Secure Boot hosts must sign it.

5. **Never log raw input events** in production - `tracing` is set to `INFO` by default and does not dump pointer coordinates. The Android `InputDispatcher` similarly does not log coordinates in release builds.

6. **Restart the daemon to rotate the session token.** Every restart invalidates the previous token, forcing all clients to re-authenticate with the new one.

7. **Verify package signatures** before installing. Signed releases publish their signatures alongside the binaries on the GitHub Releases page.

---

<a id="audit"></a>
## Security Audit

Orbiscreen (v0.35.0) is written in Rust (edition 2021) plus a Kotlin Android client (Material 3 + Jetpack Compose), a small browser web client (WebTransport + WebCodecs `VideoDecoder`), and a Linux desktop GUI control center (native GTK4 + libadwaita). A running daemon performs:
 
- `open()` on `/dev/dri/card*` evdi nodes for capture
- Compositor IPC over session-local Unix sockets: sway i3-ipc (`$SWAYSOCK`) and Hyprland (`HYPRLAND_INSTANCE_SIGNATURE`) to create/destroy headless outputs
- `zwlr_screencopy_manager_v1` SHM capture on wlroots, `zkde_screencast_unstable_v1` + PipeWire on KWin, Screencast portal (Wayland) or MIT-SHM/`GetImage` (X11) as fallbacks
- Input injection via `zwp_virtual_keyboard_v1` + `zwlr_virtual_pointer_v1` (wlroots), XTEST (X11), RemoteDesktop portal, or `UinputDevice` via `evdevil`
- GStreamer pipeline construction for H.264 encoding
- `axum` HTTP listener serving `/stream`, `/input`, `/api/control` behind a per-session token, plus public `/health`, `/api/info`, `/client/config.json`, and `/client/*`
- A D-Bus session service (`org.shadow-x78.Orbiscreen` / `com.orbiscreen.Daemon`) exposing `GetStatus` / `SetResolution` / `Stop` / `ListClients` / `GetConfig` (there is no `Start` method)
- Direct USB cable streaming via Android Open Accessory (AOA) protocol over usbfs ioctl
- On explicit user request (`doctor --fix`): the distro package manager for EVDI installation and `sudo modprobe evdi`
- `NsdManager.discoverServices` on the Android client (no outbound traffic outside the LAN)

All logic is readable in plain Rust and Kotlin. If you perform an audit, please share findings via the private reporting channels above.

---

<a id="hall-of-fame"></a>
## Hall of Fame

We thank the following security researchers for responsible disclosure:

*No entries credited yet.*

---

<div align="center">

Built by <a href="https://github.com/shadow-x78">shadow-x78</a> ·
<a href="https://github.com/shadow-x78/orbiscreen">orbiscreen</a> ·
[Back to README](README.md)

<sub>&copy; 2026 Orbiscreen (shadow-x78)</sub>

</div>

