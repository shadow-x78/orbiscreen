<div align="center">

# Design Specification - Orbiscreen

[![License](https://img.shields.io/badge/license-GPL--3.0-dc2626?style=flat-square)](LICENSE)
![Rust](https://img.shields.io/badge/rust-1.92%2B-16a34a?style=flat-square&logo=rust)
![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20Android-9333ea?style=flat-square&logo=linux)

</div>

---

## Document Control

| Field | Value |
|-------|-------|
| Status | Living design document. It records intent and invariants, not just the current code. |
| Scope | The whole repository: host daemon, CLI, Qt desktop GUI, Android client, web client, website, packaging, and CI. |
| Canonical version | `[workspace.package].version` in `Cargo.toml`. This document deliberately carries no version badge. |
| Audience | Maintainers, contributors, reviewers, and coding agents that change more than one surface. |
| Detail lives in | [Architecture](docs/ARCHITECTURE.md), [Frame Transport](docs/FRAME_TRANSPORT.md), [UDP Transport](docs/UDP_TRANSPORT.md), [Desktop Environments](docs/DE_SUPPORT.md), [D-Bus](docs/DBUS_SPEC.md), [Packaging](docs/PACKAGING.md), [Security](SECURITY.md), [Contributing](CONTRIBUTING.md), [Site](site/README.md). |

This document explains **why** Orbiscreen is built the way it is and **what must stay true** when it changes. The documents listed above own the exact wire layouts, endpoint tables, and per-desktop instructions; this file owns the cross-cutting design.

---

## 1. Purpose

Orbiscreen turns an Android tablet or phone into a genuine second monitor for a Linux desktop. The host creates a virtual display, captures it, encodes it as H.264, and streams it over the LAN or USB. The tablet or browser decodes it and sends touch, stylus, pointer, and keyboard input back into the desktop.

The project is one repository with several products that must agree with each other:

- a rootless-by-default Linux daemon (`orbiscreen`)
- a Qt 6 desktop control center (`orbiscreen-gui`)
- a Material 3 Android client
- a no-install browser client
- a static documentation and marketing site
- packaging for every major Linux channel and Android

The central design problem is **latency plus correctness across surfaces**. A frame has to travel from a compositor to glass in tens of milliseconds, while input has to travel back to the exact virtual display, and every client has to agree on the same packet contract, session identity, and security model.

---

## 2. Product Design

### 2.1 Problem

Portable monitors are expensive, single-purpose, and often lower quality than the tablet already in a bag. Existing software solutions either mirror the desktop instead of extending it, require a kernel module and root, are Windows-only, or add 100–300 ms of latency. Drawing on a tablet is also poorly supported: most tools deliver a mouse, not a pressure-sensitive tablet with tilt.

Orbiscreen addresses three needs at once:

1. **A real extended display**, not a mirror, with windows movable onto it.
2. **Low latency**, so the pointer tracks and video is usable for work, not just slides.
3. **Reverse input**, including 4095-level pen pressure, tilt, hover, multi-touch, and touchpad gestures.

### 2.2 Users and scenarios

| User | Scenario | Design consequence |
|------|----------|--------------------|
| Developer | Tablet as a portrait terminal and documentation screen | Rotatable output, configurable resolution up to 8K, USB path for offline use |
| Artist | Krita, GIMP, Blender, Inkscape on a tablet | Pen events injected as a real Linux tablet through `uinput`; pressure and tilt preserved |
| Office user | Spare tablet as a chat or reference display | Zero-install browser client, QR pairing, persisted portal grants |
| Tinkerer | Sway, Hyprland, XFCE, COSMIC, GNOME, KDE | One `doctor` command explains the capture plan; each compositor has a native path |
| Chromebook owner | Android app inside ARC++ | Internal gateway probing and USB AOA instead of `adb reverse` |

### 2.3 Goals

- **Extend, do not mirror** by default. A virtual display starts empty; the user drags windows onto it.
- **Rootless where the compositor allows it.** KDE Plasma, wlroots, and the portal paths need no root and no kernel module.
- **Hardware encode by default.** NVENC first, VA-API second, x264 as the universal fallback.
- **Sub-40 ms glass-to-glass on a tuned LAN**, with transport delay in the low single digits.
- **One daemon, many clients.** Multiple tablets can be served at once, with isolated sessions where the compositor supports per-client outputs.
- **Every surface ships from this repository.** Docs, site, icons, versions, and package metadata are generated from or checked against the source.
- **Bilingual and themeable.** English and Arabic, light and dark, LTR and RTL on every client.
- **Predictable failure.** Every subsystem has a ranked fallback, and diagnostics name the missing step.

### 2.4 Non-goals

- A cloud relay, WAN streaming service, or account system. Orbiscreen is a LAN and cable product.
- WebRTC, browser-to-browser media, or an internet-facing control plane.
- A root-required design. EVDI is an opt-in administrator action, not the default path.
- A Windows or macOS host. The host is Linux; clients are Android and Chromium-class browsers.
- A general screen recorder, video editor, or remote desktop (no clipboard sync, file transfer, or arbitrary URL opening).
- Microphone over Wi-Fi. Microphone input is USB/AOA only.
- Supporting browsers without WebCodecs `VideoDecoder`.

### 2.5 Design principles

1. **Latency is the feature.** When a queue is full, drop work instead of adding delay. This is visible in `appsink` (`drop=true`, `max-buffers=1`), bounded channels, datagram semantics, and hold-until-IDR recovery.
2. **Native first, kernel second.** Prefer compositor-native virtual outputs and capture; use EVDI only when the environment requires it. The common paths must not need root.
3. **The desktop is the source of truth.** Create the output with the compositor, capture it through the compositor's own protocol, and let the compositor manage layout, scale, and hotplug.
4. **Degrade in steps, never dead-end.** Each stage has an ordered fallback: capture chain, encoder chain, transport chain, and client fallback. `doctor` reports which step is missing.
5. **One daemon, many isolated clients.** Transport is shared; sessions are not. A paired client's session is bound to that client, and resource ceilings bound the cost of abuse or bugs.
6. **The wire is a contract.** Rust `protocol.rs`, the web client's `protocol.js` plus `protocol.golden.json`, and Android's `net/Protocol.kt` change together. A packet-level change is not complete until all three agree.
7. **Trust is explicit and local.** Credentials, pairing approval, pinned certificates, and a restricted loopback token draw visible boundaries. There is no cloud dependency.
8. **One definition, one owner.** Shared behavior lives in the lowest crate that owns it. Clients keep a single authority for host syntax and protocol constants instead of parallel copies.
9. **Quiet code, loud diagnostics.** Source files carry no explanatory comments; the rationale lives in documents like this one and in `doctor`/status output.
10. **Ship from source.** Version strings, docs, the site, and installed icons are derived from one repository and checked by CI so they cannot drift silently.

### 2.6 Constraints and trade-offs

| Constraint | Effect on the design |
|------------|----------------------|
| Wayland fragmentation | The capture plan has several steps and two output families (compositor-native and EVDI) because no single protocol works everywhere. |
| EVDI is out-of-tree | The kernel path needs DKMS and Secure Boot signing; it remains opt-in after `doctor --fix`. |
| GStreamer plugin variance | Encoder selection probes the registry at runtime and falls back to x264; packages declare plugin dependencies. |
| No zero-copy in the pipeline | Each stage owns its data and copies it. This costs one copy per stage but keeps lifetimes simple and `Send` boundaries clear. |
| Android decoder variance | Decoder variants are configured and started together, with low-latency, plain, and software fallbacks. |
| Browser capabilities | The web client requires WebCodecs and its Annex-B helper; WebTransport is preferred and HTTPS `/au` is the fallback. There is no MSE/WebRTC path. |
| Cleartext LAN signaling | The HTTP port is reachable on the LAN by design; security relies on tokens, pairing, and the documented threat model rather than transport encryption on `:8788`. |
| One user session | The daemon is a per-session user service; hotplug, compositor IPC, and portals are all session-scoped. |

---

## 3. System Design

### 3.1 Context

```mermaid
flowchart LR
  subgraph Host["Linux host (one user session)"]
    DESK["Desktop / compositor"]
    CAP["orbiscreen-capture<br/>virtual output + frames"]
    ENC["orbiscreen-encode<br/>H.264 (NVENC / VA-API / x264)"]
    TR["orbiscreen-transport<br/>HTTP, UDP, WebTransport, AOA<br/>mDNS, pairing, sessions"]
    IN["orbiscreen-input<br/>uinput / XTEST / wlroots / portal"]
    DAE["orbiscreen-daemon<br/>wiring + D-Bus + CLI"]
    GUI["orbiscreen-gui<br/>Qt 6 Widgets"]
    CLI["orbiscreen CLI"]
  end

  AND["Android client<br/>MediaCodec"]
  WEB["Web client<br/>WebCodecs"]
  SITE["orbiscreen.com<br/>Astro + Cloudflare Worker"]

  DESK --> CAP --> ENC --> TR
  TR --> AND
  TR --> WEB
  AND -->|touch, pen, keys| TR
  WEB -->|pointer, keys| TR
  TR --> IN --> DESK
  GUI <-->|D-Bus| DAE
  CLI <-->|D-Bus / HTTP| DAE
  DAE --- CAP
  DAE --- ENC
  DAE --- TR
  CLI -.->|manual / diagnostics| SITE
```

### 3.2 Process and deployment model

| Process / artifact | Runs where | Responsibility |
|--------------------|------------|----------------|
| `orbiscreen start` | Host user session | The daemon: capture, encode, transport, input, D-Bus. |
| `orbiscreen-gui` | Host desktop | Qt control center over D-Bus; no capture or encode of its own. |
| `orbiscreen` CLI | Host terminal | Start/stop/status/display/devices/pair/doctor/service/gui/version/update. |
| `systemd --user` unit | Host | `Type=exec`, `After=graphical-session.target`, `NoNewPrivileges=true`, restart on failure. |
| Android app | Tablet or phone | Discovery, pairing, decode, render, input capture, updater. |
| Web client | Chromium browser | WebTransport + WebCodecs; served by the daemon from `/client`. |
| Astro site + worker | Cloudflare | `orbiscreen.com` documentation and downloads; not part of streaming. |

There is exactly **one daemon per user session**. The Qt GUI and CLI are clients of that daemon; they do not run a second pipeline. Android and the browser are remote clients of the same daemon.

### 3.3 Ports and addressing

All ports are derived from the signaling port, and the arithmetic saturates instead of wrapping.

| Port | Transport | Purpose |
|------|-----------|---------|
| `signaling_port` (default **8788**) | TCP/HTTP | Signaling, control API, web client, `/stream`, `/au`, `/idr`, input, pairing |
| `signaling_port + 1` (default **8789**) | UDP | Annex-B video datagrams, Hello/Ping/Probe/IDR/Bye |
| `signaling_port + 2` (default **8790**) | TCP + UDP | HTTPS UI and QUIC/WebTransport endpoint (path `/orbiscreen`) |
| USB AOA | Bulk endpoints | Native video, session, input, and audio over the cable; no IP port |

The signaling port must be at least 1024; values below that are sanitized back to 8788. USB streaming is not an IP path and does not use `adb reverse` or those three ports on the cable.

### 3.4 Repository map

```
Orbiscreen/
├── crates/                     # Rust workspace (the host)
│   ├── orbiscreen-core/        # shared types, config, session plan, paths, frames
│   ├── orbiscreen-display/     # EVDI kernel virtual display
│   ├── orbiscreen-capture/     # KWin/wlroots virtual outputs + portal/wlr/X11 capture
│   ├── orbiscreen-encode/      # GStreamer H.264 pipelines
│   ├── orbiscreen-input/       # uinput, XTEST, wlroots, portal injection
│   ├── orbiscreen-transport/   # HTTP, UDP, WebTransport, AOA, mDNS, pairing, audio
│   └── orbiscreen-daemon/      # binary, CLI, D-Bus, display hub, update, diagnostics
├── gui/                        # Qt 6 Widgets control center (CMake, C++17)
├── clients/
│   ├── android/                # Kotlin + Compose Material 3 client
│   └── web/                    # static browser client (WebTransport + WebCodecs)
├── site/                       # Astro site (EN at /, AR at /ar)
├── worker/                     # Cloudflare Worker (apex/www, Markdown negotiation)
├── packaging/                  # Flatpak, Nix, openSUSE notes, channel status
├── data/                       # desktop entry, metainfo, systemd unit, udev, spec, logo
├── assets/                     # logo masters, banners, screenshots
├── scripts/                    # install, packaging, version, icons, site, checks
├── docs/                       # bilingual technical documentation
└── .github/workflows/          # CI, release, Android, site, PPA, COPR, Flatpak
```

---

## 4. Host Daemon Design

### 4.1 Crate topology

| Crate | Owns | Must not own |
|-------|------|--------------|
| `orbiscreen-core` | `Config` and sanitization, session/capability detection, the capture plan, BGRA/stride conversion, frame length, frame pool, XDG paths and atomic secret writes, port arithmetic, status/doctor reports, virtual-output naming | Platform I/O, GStreamer, networking |
| `orbiscreen-display` | EVDI probe, EDID synthesis, DRM device selection, `EvdiFramePump`, framebuffer-to-BGRA conversion | Capture backends or transport |
| `orbiscreen-capture` | KWin virtual output, wlroots virtual output, portal capture, wlr-screencopy, X11 MIT-SHM/GetImage, damage pump, `CaptureSession` | Encoding, network, input injection |
| `orbiscreen-encode` | Encoder probing and selection, GStreamer pipeline, low-latency tuning, GOP/VBV policy, keyframe requests, encoded chunk channel | Capture or transport |
| `orbiscreen-input` | Event model, uinput touchscreen/tablet/keyboard, XTEST, wlroots virtual devices, portal RemoteDesktop, coordinate frames, clamping | Session ownership or HTTP |
| `orbiscreen-transport` | Client-facing surfaces, HTTP router, UDP Annex-B, WebTransport, AOA, mDNS, pairing registry, audio, per-client display hub, auth middleware, stats | Platform capture or encoder internals |
| `orbiscreen-daemon` | Wiring, startup modes, D-Bus server, CLI, `doctor`, service management, update check, shared pipeline, input dispatch, client display hub | Reusable protocol logic (it belongs in core/transport) |

Dependency direction is downward: `core` is at the bottom; `display` and `capture` depend on `core`; `encode` depends on `core`; `input` depends on `core`; `transport` depends on `core` and `input`; `daemon` depends on all of them. The Qt GUI is not a Cargo crate and talks only over D-Bus.

### 4.2 Startup profiles

There are two orchestration profiles, chosen before the pipeline is built:

| Profile | Selected when | Behavior |
|---------|---------------|----------|
| **Shared display** | Anything except KDE Wayland `auto` or `capture.preferred = "kwin-virtual"` | One virtual output or one mirrored capture feeds all clients. `SetResolution` recreates the shared output. |
| **Per-client KWin** | `auto` on KDE Wayland, or explicit `kwin-virtual` | Each `POST /api/session` opens its own `Virtual-Orbi-<key>` output, encoder, and input devices. Up to 8 live sessions. |

The split follows the platform: KWin can create, destroy, and remember virtual outputs natively, so per-tablet isolation is cheap and correct there. Other compositors expose one capture stream, so clients share it. The per-client hub also owns idle reaping and session admission.

Startup order:

1. Parse the CLI and load the TOML config (sanitize every field).
2. Detect session type and compositor from the environment.
3. Build the ordered capture plan.
4. Open the frame source (or the per-client hub).
5. Open the input injector asynchronously; failure is non-fatal.
6. Build the encoder at the **actual** captured size, not the requested size.
7. Start the transport, D-Bus service, mDNS, and USB supervisors.
8. Serve until SIGINT, D-Bus `Stop`, or a fatal transport error; then tear down outputs and injectors.

### 4.3 Virtual display and capture design

Capture is expressed as an ordered `CaptureStep` plan:

| Step | Creates a real second display? | Mechanism |
|------|-------------------------------|-----------|
| `kwin-virtual` | Yes | `zkde_screencast_unstable_v1` / KWin virtual output, PipeWire frames |
| `wlroots-virtual` | Yes | Compositor IPC (`create_output` for Sway, `hyprctl` for Hyprland), then screencopy |
| `portal` (virtual) | On GNOME 46+ / KWin | XDG Desktop Portal ScreenCast `SourceType::VIRTUAL`, PipeWire |
| `evdi` | Yes | EVDI DRM connector, kernel frame pump |
| `wlr-screencopy` | No, mirrors | `zwlr_screencopy_manager_v1`, damage-driven |
| `x11-root` | No, mirrors | MIT-SHM shared image, plain `GetImage` fallback |
| `portal` (mirror) | No, mirrors | Portal ScreenCast of an existing monitor |

The auto plan is a preference vector, not a promise that every step succeeds:

| Environment | Preferred path |
|-------------|----------------|
| KDE Plasma Wayland | KWin virtual output; portal as fallback |
| GNOME Wayland | Portal virtual output (GNOME 46+); `mirror` is an explicit preference for streaming an existing monitor |
| COSMIC | EVDI virtual output; portal capture |
| Sway / Hyprland / other wlroots | Headless output through compositor IPC, then wlr-screencopy, then portal, then EVDI |
| X11 (any desktop) | EVDI virtual output, then XShm root capture |
| Unknown | Portal if a desktop is declared; otherwise EVDI then X11 root |

Design rules:

- **An extended display starts empty.** That is the product. `mirror` is an explicit preference, not the implicit behavior.
- **The output name is the identity.** Per-client outputs use `Virtual-Orbi-<key>`, where `<key>` is a stable per-device slug (Android: the last 8 hex of `ANDROID_ID`; web: a persisted random key). KWin remembers position and scale by connector name, and virtual outputs have no EDID, so the connector name is the only durable identity.
- **Size follows the compositor.** The daemon uses the negotiated size from capture, not the requested size, for the encoder and input mapping.
- **One capture sink.** Portal and KWin paths share one PipeWire pipeline; the damage pump collapses unchanged frames and drives keyframe generation.
- **EVDI is a pump on its own thread.** The evdi handle is `!Send`: `EvdiFramePump` waits on `request_update` (250 ms timeout), converts XRGB8888/RGB565 to tight BGRA, and stops when its receiver is dropped. A 5-second stall is reported.
- **X11 has two speeds.** MIT-SHM with a pooled shared image and change hashing is the fast path; plain `GetImage` is the compatibility path.

### 4.4 Frame pipeline

```
compositor surface
      │  capture (portal / screencopy / KWin / X11 / EVDI)
      ▼
BGRA frame + width/height + PTS
      │  frame pool, stride check, change hash
      ▼
encoder input (appsrc)
      │  videoconvert / vapostproc → NV12
      ▼
H.264 access units (Annex-B)
      │  normalized PTS, is_keyframe = !DELTA_UNIT
      ▼
bounded video channel / broadcast per client
      │
      ├── HTTP MPEG-TS mux
      ├── UDP Annex-B datagrams
      ├── WebTransport control stream + QUIC datagrams
      └── USB AOA bulk frames
```

Pipeline decisions:

- **Copies over cleverness.** Each stage may copy. This keeps buffer ownership, `Send` bounds, and error paths simple. The cost is one copy per stage, which is acceptable compared with encode and network time.
- **Damage skipping happens before encode.** Frames identical to the previous frame are skipped, and the damage pump reports only changed regions. This is what keeps an idle desktop from burning bandwidth.
- **PTS is normalized.** The first encoded packet becomes time zero; later packets are relative. The transport adds a host send timestamp for latency measurement.
- **Keyframe detection is GStreamer's `!DELTA_UNIT`.** That is the same definition used by the clients' "keyframe" flag.
- **Size mismatches are errors, not silent crops.** `frame_len` uses checked arithmetic; capture samples with wrong buffer sizes are dropped with a warning.

### 4.5 Encoding design

Encoder selection is a runtime ladder, independent of the configured preference:

| Preference | Search order |
|------------|--------------|
| `auto` / `nvenc` | NVENC (`nvautogpuh264enc`, `nvcudah264enc`, `nvh264enc`) → VA-API (`vah264enc`, `vaapih264enc`) → x264 |
| `vaapi` | VA-API → NVENC → x264 |
| `x264` | x264 → NVENC → VA-API |

If a hardware encoder exists but fails to initialize, the daemon logs the failure and builds an x264 pipeline. VA-API first tries `vapostproc` for GPU color conversion, then retries with CPU `videoconvert`.

Latency policy:

- **No B-frames, no lookahead.** NVENC `p1`/ultra-low-latency; VA-API `target-usage=7`, one reference frame; x264 `zerolatency`, `ultrafast`, sliced threads.
- **CBR with a one-frame VBV/CPB.** A keyframe cannot occupy hundreds of milliseconds of wire; `one_frame_vbv_ms` and `one_frame_vbv_kb` size the buffer, with a 50 ms ceiling.
- **Periodic IDR every 120 frames by default.** `ORBISCREEN_INFINITE_GOP=1` switches to an unbounded GOP with intra-refresh, and that mode is only appropriate on reliable carriers because a forced keyframe from x264 is not an IDR.
- **Forced key units are throttled** to one per 250 ms (`min-force-key-unit-interval`).
- **Output is capped at one buffer.** `appsink` has `drop=true`, `max-buffers=1`, `sync=false`; a stalled consumer must not create latency.
- **The encoder is told the actual stream size**, not the requested size. Bitrate is CBR and defaults to 8 Mbps; per-client sessions use `max(client request, suggested bitrate)` where the suggestion scales with pixels and refresh rate.

### 4.6 Transport design

| Surface | Direction | Payload | Role |
|---------|-----------|---------|------|
| `GET /stream` | Host → client | MPEG-TS (H.264) | Universal HTTP fallback and legacy clients |
| `GET /au` | Host → client | Annex-B AUs | HTTPS Annex-B stream; web fallback when WebTransport is unavailable |
| `GET /idr` | Host → client | Annex-B keyframes | Reliable keyframe stream for UDP/HTTPS clients |
| `GET /audio` | Host → client | AAC ADTS | Optional host audio; Wi-Fi opt-in, USB |
| `POST /input`, `GET /input/ws` | Client → host | Pointer/touch/stylus/key JSON | Reverse input; WebSocket preferred, HTTP fallback |
| `POST /audio/input/ws` | Client → host | PCM microphone frames | Microphone input (USB/AOA) |
| UDP `:8789` | Both | `ORB1` sealed datagrams | Low-latency Annex-B video, Hello/Ping/Probe/IDR/Bye |
| WebTransport `:8790/orbiscreen` | Both | Length-prefixed messages + QUIC datagrams | Browser video/control |
| USB AOA bulk | Both | Length-prefixed AOA frames | Cable video, session, input, audio |
| `POST /api/session` | Client → host | name/key/size/bitrate/refresh | Open a per-client display (KDE) |
| `POST /api/control` | Client → host | `lock`, `blank`, `unblank`, `ctrl_alt_del`, `idr`, `set_resolution` | Host actions, session-scoped |
| `/api/pair/*` | Client/host | Pairing request/status/approve | Device pairing and credentials |
| `/health`, `/api/info`, `/client/config.json` | Public | Liveness, metadata, bootstrap | Discovery and web bootstrap |

Transport invariants:

- **One session layer, many carriers.** HTTP Annex-B, HTTP MPEG-TS, WebTransport, UDP, and AOA reuse the same session attachment, keyframe gate, and IDR policy.
- **Keyframes go reliable where a reliable lane exists.** WebTransport uses its control stream; USB uses the priority queue; HTTP clients use `/idr`. UDP has no reliable lane, so keyframes are fragmented like other AUs and the client's assembler uses the keyframe bit.
- **P-frames may be dropped.** Datagram loss is an erasure, never a session failure.
- **Hold until IDR.** After a hole, the client stops feeding P-frames to the decoder and keeps the last good picture. It requests an IDR; the host forces one. This avoids corrupt video and the known 2–5 fps "IDR request storm" that occurs when `lastSeq` is not reset.
- **FEC is proportional.** P-frame datagrams use systematic Cauchy Reed-Solomon over GF(256): 1–3 fragments send no parity, 4–16 add 2, 17–64 add 3, 65+ add 4. Reconstructed last shards are trimmed by a 4-byte length prefix.
- **DPLPMTUD is explicit.** Probes start at 1200 bytes (576 with the drop hook), walk to 1472 or the configured cap, and use three 250 ms timeouts per candidate. `IP_PMTUDISC_PROBE` prevents quiet IP fragmentation.
- **UDP is sealed.** Datagrams use `ORB2` AES-256-GCM with a 16-byte key id, a 12-byte counter nonce, and a 256-packet replay window. The Hello token is compared against the key id in constant time.
- **WebTransport is certificate-hash pinned.** The QUIC endpoint uses the 14-day `wt-cert.pem`; the browser receives `cert_sha256` and `wt_hosts` in `/client/config.json` and `/api/info`, connects to `/orbiscreen`, and sends Hello on a bidirectional stream.
- **HTTPS is long-lived.** The HTTPS listener uses `https-cert.pem` (10 years) so Android pairing pins remain valid across WebTransport certificate renewals.
- **Backpressure is bounded.** Broadcast lag is tolerated: a slow viewer skips to the next keyframe instead of growing memory or tearing down the stream. HTTP clients are capped (`MAX_STREAM_CLIENTS = 8`), as are UDP clients and live sessions.

Audio design:

- A dedicated "Orbiscreen Audio" PulseAudio null sink is created on demand; `/audio` captures its monitor and encodes AAC 64–128 kbps (default 128).
- Android requests 96 kbps over Wi-Fi and 128 kbps over USB. Wi-Fi audio is opt-in and reserves 96 kbps from the video budget so total network use does not grow.
- The Android audio player follows the video presentation timestamp and corrects drift above 100 ms.
- Microphone input is a separate WebSocket (`/audio/input/ws`) and is USB/AOA only.

### 4.7 Input design

Input is a first-class feature, not a mouse emulation afterthought.

```
Android/web event
      │  Pointer | Touch | Stylus | Key | RawPointer | Resize
      ▼
transport (HTTP / WebSocket / AOA)
      │  session ownership check
      ▼
daemon pipeline scale_point()
      │  map client content rect → virtual display bounds, clamp
      ▼
InputInjector
      ├── uinput touchscreen / tablet / keyboard (rootless /dev/uinput)
      ├── XTEST (X11)
      ├── wlroots virtual-pointer + virtual-keyboard (Wayland)
      └── RemoteDesktop portal (Wayland, persisted grant)
```

Rules:

- **Absolute coordinates are scaled to the actual stream size.** `scale_point` rejects non-finite values, clamps to `[0, w]`/`[0, h]`, and uses the stream dimensions, not the client canvas.
- **Touch and pen are real Linux devices.** The uinput tablet exposes pressure up to 4095, tilt, and hover. A touchscreen exposes up to 10 slots. A keyboard exposes evdev keycodes.
- **Touchpad mode is host-side.** Double-tap-drag keeps button 1 pressed until lift; the pointer is constrained to the virtual output.
- **Per-client devices are bound to their output.** The daemon names the virtual devices after the connector (`OrbiScreen-<key>`) and binds them to the KWin output, so input lands on the tablet's own screen.
- **Wheel steps are clamped** (`MAX_WHEEL_STEPS = 12`) per event; input queues are bounded and drops are counted rather than growing without limit.
- **Input failure is non-fatal.** Streaming continues without reverse control; `doctor` reports the backend.

### 4.8 Session lifecycle and resource ceilings

Per-client session lifecycle:

1. `POST /api/session` with `{name, key, width, height, bitrate_kbps, refresh_hz}`. Dimensions, bitrate, and refresh are sanitized (320×240–7680×4320, 1–120 Mbps, 30–240 Hz).
2. The hub opens a KWin output named `Virtual-Orbi-<key>`, waits up to 20 s for it, enables the mode, and builds an encoder and input devices.
3. Clients attach via `/stream`, `/au`, UDP Hello, or WebTransport. Attach counts as a viewer.
4. A session with no viewer is held for 30 s waiting for its first viewer; after the last viewer leaves it is reaped after 120 s.
5. `DELETE /api/session`, UDP Bye, `CloseScreen`, or reaping tears down output, encoder, injector, channels, and aliases.

Resource ceilings are part of the design, not incidental limits:

| Ceiling | Value | Why |
|---------|-------|-----|
| Live per-client displays | 8 | Each pins a KWin output, hardware encoder, and uinput devices |
| HTTP stream / audio clients | 8 | Bounds per-client muxing and audio pipelines |
| UDP clients | 8 (1–64 configurable) | Bounds per-datagram fan-out |
| WebTransport in-flight sessions | 16 | Bounds unauthenticated handshakes; 10 s deadline |
| Pairing clients / pending requests | 16 / 8 (2 per peer) | Bounds registry growth; requests expire after 10 min |
| AOA TCP streams | 48 | Bounds accessory proxy state; 30 s idle timeout |
| Config resolution | 320×240 … 7680×4320 | 8K ceiling, sane lower bound |
| Config refresh | 1 … 480 Hz | Display sanity |
| Config bitrate | 100 … 100 000 kbps | Encoder and network sanity |

### 4.9 Configuration and state

The daemon reads `$XDG_CONFIG_HOME/orbiscreen/orbiscreen.toml` (or `~/.config/orbiscreen/orbiscreen.toml`) unless `--config` is given.

```toml
[display]
width = 1920
height = 1080
refresh_rate_hz = 60

[capture]
preferred = "auto"        # auto, evdi, kwin-virtual, screencopy, portal, mirror, wlroots-virtual, x11

[encode]
bitrate_kbps = 8000
preferred_encoder = "auto" # auto, nvenc, vaapi, x264

[transport]
signaling_port = 8788
mdns_advertise = true
```

Every field is sanitized: out-of-range dimensions, refresh rates, and bitrates are clamped; an unknown encoder becomes `auto`; an unknown capture preference becomes `auto`; a privileged port becomes 8788.

Persistent state:

| Path | Contents | Protection |
|------|----------|------------|
| `~/.config/orbiscreen/orbiscreen.toml` | User configuration | Normal user file |
| `~/.config/orbiscreen/token` | Session token | `0600` file, `0700` parent |
| `~/.config/orbiscreen/wt-cert.pem`, `wt-key.pem` | WebTransport certificate (14 days) | `0600` |
| `~/.config/orbiscreen/https-cert.pem`, `https-key.pem` | HTTPS certificate (10 years) | `0600` |
| `$XDG_STATE_HOME/orbiscreen/portal.json` | ScreenCast/RemoteDesktop restore tokens | `0600`, atomic |
| `$XDG_STATE_HOME/orbiscreen/clients.json` | Pairing registry, credentials stored as SHA-256 | `0600`, atomic |

All secret writes use `atomic_write`: create the parent with `0700`, create a temporary file with `0600` and `O_NOFOLLOW`, write, fsync, rename. A failed write must not leave a partially written credential.

### 4.10 Failure and degradation design

| Failure | Behavior | User-visible effect |
|---------|----------|---------------------|
| A capture step is unavailable | Try the next step in the plan | Lower capture path or mirror; `doctor` shows the plan |
| No hardware encoder | Build x264 | More CPU and possibly higher latency at 1440p+ |
| Hardware encoder init fails | Log, rebuild x264 | Stream stays up |
| mDNS registration fails | Log warning, continue | Manual host entry still works |
| D-Bus is unavailable | Log warning, continue | GUI/CLI control degraded; streaming continues |
| Input backend fails | Log warning, continue | Video works; no reverse input |
| Portal grant missing | Show the share dialog once | Grant is persisted; no dialog next start |
| UDP fragment/hole | Hold P-frames, request IDR | Last good frame stays; recovery within a GOP |
| UDP send fails | Continue remaining fragments unless too big | A missing fragment is handled by FEC or IDR |
| WebTransport unavailable | Fall back to HTTPS `/au` | Same picture, no QUIC datagrams |
| USB native video handshake fails | Fall back to AOA `/au`, then MPEG-TS | Lower-latency path lost; stream continues |
| Client lags a broadcast | Skip to next keyframe | Fast-forward, no unbounded memory |
| Session idle | Reap after 30 s / 120 s | Resources released |
| Daemon restarts | New token; clients refresh | Clients re-authenticate and recover |

The daemon's rule is: **keep video alive; degrade auxiliary features.** `doctor` carries the explanation.

---

## 5. Client Design

### 5.1 Android client

**Stack:** Kotlin, Jetpack Compose, Material 3, Navigation Compose, Media3/ExoPlayer, OkHttp, Android NSD. `minSdk 26`, `targetSdk 36`, Java 17.

| Package | Responsibility |
|---------|----------------|
| `MainActivity.kt` | Compose host, theme from `PrefsStore` |
| `data/` | Preferences, recent host, encrypted host credential store (AES-GCM) |
| `net/` | NSD discovery, `/24` scanner, `HostApi`, `ClientIdentity`, `HostSpec`, `PinnedHostProxy`, USB loopback, ARC++ gateway probe |
| `player/` | Transport selection, UDP and USB players, ExoPlayer fallback, AU reassembly, FEC, H.264 helpers, stats, URL building, surface target |
| `input/` | `InputDispatcher`: WebSocket-first pointer/touch/pen/key, HTTP fallback |
| `usb/` | AOA handshake, accepted socket, permission prompt |
| `updater/` | Release check and APK install flow |
| `ui/` | Material 3 theme, navigation, discovery, stream, settings, stats overlay |

Transport selection:

1. **USB/AOA** when an accessory is attached: native length-prefixed video on the priority/video queues, HTTP over the AOA TCP proxy for session, input, and IDR. No `adb reverse`.
2. **UDP Annex-B** when `udp_port` is advertised and the host is not loopback: sealed datagrams, DPLPMTUD, FEC, `AuReorder`, hold-until-IDR.
3. **HTTPS `/au`** on the pinned proxy when native video is unavailable.
4. **MPEG-TS `/stream`** only as the USB fallback if the native handshake fails.

Key design points:

- **The LAN control plane is HTTPS with a pinned host certificate.** `HostSpec` treats `signaling_port + 2` as the TLS port for pairing; `PinnedHostProxy` validates the SHA-256 fingerprint, limits the proxied paths, injects the host credential, and exposes a loopback socket to the player. USB loopback is plain HTTP by design.
- **Pairing is host-approved and IP-bound.** A request carries a label, expires in 10 minutes, and the credential is handed only to the requesting IP. Credentials are stored hashed on the host, and revocation is immediate.
- **Token rotation is self-healing.** The client re-fetches a fresh credential on reconnect and updates input/control. A daemon restart must not leave a black screen or a 401 loop.
- **Discovery is layered.** mDNS lists hosts without credentials; the optional `/24` scanner verifies candidates via `/api/info`; manual entry always works.
- **Decoder startup is defensive.** Low-latency, plain, and software variants are configured and started together; a failed `start()` releases the codec before trying the next variant. Forced software decoding is a setting.
- **Stats measure the right clock domain.** LAN/ExoPlayer delay uses PTS without adding host clock offset; USB latency uses the 1 Hz clock frame and the best of eight one-way samples.
- **Themes and language are first-class.** Catppuccin Mocha/Latte Material 3 palettes, EN/AR strings, RTL layout, and persisted theme mode.
- **Two flavors, one package.** `github` is self-updating with effective `versionCode = 1,000,000 + base`; `store` is the Play/F-Droid build at the base code. Same application id and signing key, so migration is in-place.
- **Lifecycle is view-model owned.** `PlayerHolder` is released in `onCleared`; `InputDispatcher` is lazy; `DiscoveryService` follows the view-model scope.

### 5.2 Web client

The web client is static files served by the daemon at `/client` (also packaged into Flatpak/Nix). There is no build step and no bundler.

**Design:**

- **Transport:** WebTransport on `wt_port`, path `/orbiscreen`, with `serverCertificateHashes` from `cert_sha256`; Hello on the bidirectional stream; P-frames on QUIC datagrams capped near 1024 bytes.
- **Decode:** WebCodecs `VideoDecoder` with Annex-B chunks produced by `annexb.js`; the codec string comes from SPS.
- **Fallback:** when WebTransport is unsupported, the host does not advertise it, or the connection fails, switch to HTTPS `/au` immediately. A reconnect loop is not acceptable when a known fallback exists.
- **Bootstrap:** the page reads `#token=` first, then `/client/config.json` (loopback or authenticated), then manual entry. A `?token=` query is opt-in on the host.
- **UI:** full-screen stage, floating toolbar, input-mode switch (pointer/touch), touchpad mode, keyboard drawer with latches, fullscreen, theme, language (EN/AR with RTL), stats overlay, resync, lock/Ctrl-Alt-Del, disconnect. State is persisted in `localStorage`.
- **Protocol parity:** `protocol.js` is checked against `protocol.golden.json`; `annexb.js`, `stats.js`, and their tests are run by CI.
- **Security:** a strict CSP meta, local fonts, no external requests; the page is served over HTTPS for WebTransport.

### 5.3 Desktop GUI (Qt 6 Widgets)

The control center is a separate CMake/C++17 application. It is deliberately **not** a web view and **not** a second daemon.

**Structure:**

- `DaemonClient`: async D-Bus calls (`GetStatus`, `Stop`, `SetResolution`, `RenderQr`, pairing/screen methods), `QProcess` for `systemctl` and the CLI, token/config/autostart paths, session and USB URL builders.
- `report.{h,cpp}`: parses `StatusReport` and `DoctorReport` JSON; Rust core types remain the schema source of truth.
- `MainWindow`: compact header (logo, state pill, start/stop CTA, overflow menu), navigation, status bar, tray actions, update banner.
- `pages/`: **Connect** (QR, URL, USB, screens, pairing), **Display & Input** (resolution/FPS, encoder, touch/stylus info, autostart), **Doctor** (scan/fix, backend status).
- `uikit`: design system (`Card`, `StatusPill`, `StatTile`, `Switch`, `Badge`, `GlyphWidget`, `LogoWidget`, `PageScroll`, `ContentColumn`, `ResponsiveColumns`).
- `theme.h`: spacing, radius, metrics, font roles, colors. No page carries a magic padding or radius.
- `I18n`: EN/AR dictionaries and `~/.config/orbiscreen/gui.json`; Arabic flips the layout to RTL.
- `Theme`: light/dark palette from the system setting (`ORBISCREEN_THEME` overrides), Fusion style for consistency, vector icon set via `QIconEngine`, logo drawn on the same 64-unit grid as `data/orbiscreen.svg`.
- `TrayIcon`: uses `QSystemTrayIcon` only when a StatusNotifier host exists; otherwise closing quits instead of hiding invisibly.
- `QrView`: paints the module matrix from the daemon's `RenderQr` reply (`width:base64`), so the GUI needs no QR dependency.

Icons are rendered from SVG masters at each target size by `scripts/generate-icons.sh`, never by downscaling one large raster. The script also rebuilds Android legacy mipmaps and verifies that the master copies stay identical and square.

---

## 6. Interface Design

### 6.1 HTTP surface

The router is the single source of truth; this table is a summary.

| Area | Endpoints | Auth |
|------|-----------|------|
| Web client | `/`, `/client/*`, `/client/config.json` | Public; config bootstrap restricted by loopback/authentication |
| Video | `/stream`, `/au`, `/idr`, `/audio` | Master token, restricted token, or paired credential |
| Input | `/input`, `/input/ws`, `/audio/input/ws` | Same |
| Session | `/api/session` (POST/DELETE), `/api/udp-key` | Same; session ownership enforced |
| Control | `/api/control` | Master token for host actions; session-scoped for IDR/resize |
| Pairing | `/api/pair/request`, `/api/pair/status`, `/api/pair` | Public request/status; host approval uses master/admin credential |
| Discovery | `/health`, `/api/info` | Public by design |

Details, payloads, and status codes: [DBUS_SPEC.md](docs/DBUS_SPEC.md) and [ARCHITECTURE.md](docs/ARCHITECTURE.md).

### 6.2 D-Bus surface

- Bus: **session bus**
- Service: `org.shadow-x78.Orbiscreen` (alias `com.orbiscreen.Daemon`)
- Object: `/com/orbiscreen/Daemon`
- Interface: `com.orbiscreen.Daemon`

Methods: `GetStatus`, `SetResolution`, `Stop`, `ListClients`, `GetConfig`, `RenderQr`, `ListPairings`, `ApprovePairing`, `DenyPairing`, `RevokePairing`, `ListScreens`, `CloseScreen`. There is no `Start`: the daemon is a systemd user service, and mutating methods authorize by caller UID.

The CLI and GUI are clients of this interface. The `orbiscreen stop` command is a thin `Stop()` caller with a systemd fallback.

### 6.3 CLI

`orbiscreen` is both the daemon entry point and the operator tool:

```
start [--no-mdns] [--daemon] [--width] [--height] [--fps]
stop | status [--json]
display [set WxH@FPS]
devices [--json]
pair list | approve [id] | deny [id] | revoke <id>
doctor [--json] [--fix] [--yes]
service start|stop|restart|enable|disable|status
gui
version [--json]
update [--json]
```

The CLI prints human cards by default and JSON on request; `doctor --json` is the machine-readable diagnostic contract consumed by the GUI and CI.

### 6.4 Discovery and pairing flow

```mermaid
sequenceDiagram
  participant A as Android client
  participant H as Host (HTTP :8788)
  participant T as Host (HTTPS :8790)
  participant U as Host user

  A->>H: mDNS browse _orbiscreen._tcp (host/port only)
  A->>T: TLS connect, observe certificate fingerprint
  A->>A: compare fingerprint with host display
  A->>T: POST /api/pair/request {name}
  T-->>U: pending request (CLI or GUI)
  U->>T: approve (uid-gated D-Bus / admin token)
  A->>T: GET /api/pair/status?id=... (claim from same IP)
  T-->>A: credential (shown once)
  A->>H: /api/session + /stream or UDP with credential
```

Rules:

- mDNS advertises the instance, host, port, and version. It does **not** publish credentials.
- The pairing request is worthless without host approval and expires after 10 minutes.
- The credential is delivered only to the requesting IP and stored as a SHA-256 hash.
- Session creation binds the session to the paired client; `DELETE`, `POST /api/udp-key`, `idr`, and `set_resolution` check ownership.
- USB/AOA is a special case: the bridge dials loopback, so an unauthenticated loopback peer gets a fresh **restricted** token, never the master token. It can stream and inject input into its own session but cannot lock, blank, unblank, or send Ctrl-Alt-Del.

### 6.5 Compatibility rules

- **Wire changes touch four artifacts at once:** `crates/orbiscreen-transport/src/protocol.rs`, `clients/web/protocol.js`, `clients/web/protocol.golden.json`, and Android `net/Protocol.kt`.
- **Host:port authority changes touch one place per client:** Android `net/HostSpec.kt`; web logic uses the advertised `wt_port`/`wt_path` and the page origin.
- **Session identity is opaque.** Clients must treat IDs as strings, not integers, and must not construct one.
- **`/client/config.json` and `/api/info` are additive.** New fields may be added; existing fields keep their meaning.
- **The web client ships with the daemon.** It is served from the same build, so it may assume the matching host version. Android may not; it must handle token rotation, older hosts, and missing optional transports.

---

## 7. Security Design

The full threat model and reporting process live in [SECURITY.md](SECURITY.md). The design decisions are:

### 7.1 Trust boundaries

| Boundary | Trusted side | Untrusted side | Control |
|----------|--------------|----------------|---------|
| LAN signaling | Host user | Any device on the LAN | Per-session token, pairing credential, constant-time compare, auth-failure counter |
| Pairing TLS | Pinned host certificate | First-use network attacker | Fingerprint shown on both ends; pin stored on the device; expiry and rotation handled |
| USB/AOA | Cable + attached accessory | Any AOA device | Restricted loopback token; no host actions; session ownership; udev vendor scoping |
| D-Bus | Same uid | Other users | Caller-UID authorization on mutating methods |
| Compositor IPC | Session user | Same user | Local sockets; output names charset-validated |
| Portal grants | Host user | Any process that can read state | `0600` atomic state; deleting the file revokes |
| Site/worker | Static assets | Internet | CSP, no secrets, host redirect, Markdown negotiation |

### 7.2 Credential model

- **Master token:** 32 random bytes, base64url, regenerated at daemon start, persisted `0600`. Required for host actions (`lock`, `blank`, `unblank`, `ctrl_alt_del`) and allowed on all authenticated endpoints. Rotating on restart invalidates old clients by design.
- **Restricted loopback token:** fresh per start, never written, never advertised, only handed to loopback callers of `/client/config.json`. It can stream, inject into its own session, request IDRs, and resize, but cannot perform host actions.
- **Paired credentials:** 32 random bytes, approved out of band, stored as SHA-256 on the host, bound to the device label and IP at claim time, revocable immediately.
- **Session ownership:** a session opened by a paired client belongs to that client. A shared-token holder that is not the owner is refused. A revoked or denied owner is treated as unowned so the session can still be released.
- **Certificate pair:** the long-lived HTTPS certificate is what Android pins; the 14-day WebTransport certificate is hash-pinned per connection. Renewing the latter must never invalidate the former.
- **Cleartext stance:** the signaling port is plain HTTP on the LAN by design so any Android/browser client can connect; the token is abuse protection, not WAN-grade authentication. Pairing and the web client use HTTPS. Do not expose `:8788` to untrusted networks.
- **Filesystem:** secrets are `0600` in `0700` directories, written atomically with `O_NOFOLLOW`. Portal and pairing state are not world-readable.

### 7.3 Resource and abuse ceilings

The limits in §4.8 are security controls as much as memory controls. They bound the cost of a hostile or broken client and prevent unbounded queues, fan-out, and session creation. Authentication failures are counted and surfaced in `/health` and `GetStatus` without logging credentials.

### 7.4 Operational security

- `doctor --fix` is opt-in, prints its plan, asks for confirmation unless `--yes`, and runs only hardcoded per-distro install commands.
- The daemon never logs raw pointer coordinates, tokens, or full input payloads.
- The Android release keystore is not in the repository; CI signs with environment-provided material.
- The udev rules scope `uaccess` to Android vendor IDs and AOA products, and the daemon additionally requires an MTP/ADB interface before treating a device as an Android host.

---

## 8. Visual and Interaction Design

Orbiscreen has four visual surfaces: the Qt desktop GUI, the Android app, the web client, and the website. They share a brand and a set of tokens, not a single component library.

### 8.1 Brand and color

- **Brand mark:** the orbit/ring monogram in `data/orbiscreen.svg` and `assets/logo/`; the GUI, tray, Android launcher, site favicon, and Flathub metadata all derive from these masters.
- **Primary accent:** the signature blue (`#89b4fa` in the client Catppuccin palettes; `#2563eb` in the site's primary action color).
- **Dark and light:** every surface supports both. The desktop follows the system setting; Android offers System/Light/Dark; web persists a theme; the site is dark-first with a light token set.
- **Semantic colors:** green success, amber warning, red danger, blue info. Status is never conveyed by color alone in the GUI: pills carry text and icons.

### 8.2 Typography

| Surface | Type system |
|---------|-------------|
| Desktop GUI | Qt font roles (`Caption`, `Body`, `Label`, `SectionTitle`, `Headline`, `AppTitle`) from `theme.h`; tabular numbers for stats |
| Android | Noto Kufi Arabic family, Material 3 `Typography` (display/headline/title/body/label) |
| Web | Noto Kufi Arabic with system UI fallback; compact toolbar labels |
| Site | Inter Variable, Noto Sans Arabic, Source Code Pro; a fixed type scale from `tokens.css` |

Arabic is not a translation layer bolted on at the end: the fonts ship with the clients, the layouts flip RTL, and the GUI stores the language in `gui.json`.

### 8.3 Layout and components

**Desktop GUI:** one centered content column shared by header, update banner, navigation, and every card; `ResponsiveColumns` switches from two columns to one below 780 px; cards use the 16 px radius, controls 10 px, tiles 12 px, pills 999 px; spacing follows 4/8/12/16/20/24/32. The navigation has three pages, each a stack of task cards.

**Android:** a three-destination navigation graph (Discovery, Stream, Settings). Discovery is host cards; Stream is an immersive surface with a floating control toolbar, stats overlay, and login/fingerprint flow; Settings groups theme, decoder, scanner, audio, and paired hosts.

**Web:** two modes. Before connection, a status/entry card with token or pairing guidance; after connection, a full-bleed stage with a floating glass toolbar that can hide behind a corner FAB. Touch targets remain large; keyboard input uses an explicit drawer with latch keys.

**Site:** a dark, technical, document-forward design: sticky nav, large type scale, cards with hairline borders, code blocks with a terminal header, comparison tables, and a docs sidebar. Motion is subtle (reveal/fade) and respects reduced motion.

### 8.4 Interaction rules

- **Status is always explainable.** The GUI's state pill and Doctor page, the Android login screen, and the web overlay all name the failure and the next action; they never show a spinner without text.
- **Destructive actions are explicit.** Disconnect, revoke, stop, and close-screen are separated from primary CTAs; a held mouse button is released if input is lost.
- **Latency is visible on request, not always.** Stats overlays are opt-in; a user who does not care about milliseconds is not given a permanent graph.
- **No invisible windows.** If no StatusNotifier host exists, closing the GUI quits instead of leaving an invisible process.
- **RTL is structural.** The GUI and web client flip layout direction, not just text alignment; the Android Compose layout follows the locale.
- **Accessibility:** visible focus rings, sufficient contrast, keyboard reachability in the GUI/web, content descriptions and large touch targets in Android, and no color-only state.

---

## 9. Web Presence Design

The public site is generated from this repository so the docs, changelog, version, and icons cannot drift.

- **Generator:** Astro with static output. English at `/`, Arabic under `/ar`, with `hreflang` alternates.
- **Content pipeline:** `docs/*.md` and `docs/*_AR.md` are synced into `site/src/content/docs` with metadata from `site/src/data/docs-meta.json`; `CHANGELOG.md` drives the changelog page and RSS.
- **Generated artifacts:** sitemap and sitemap index, `llms.txt` and `llms-full.txt`, a Markdown mirror at `<path>.md` for every page, `_headers` with a hash-based CSP plus HSTS, `_redirects`, robots/security.txt/site.webmanifest, and the IndexNow key.
- **Worker:** Cloudflare Worker routes `orbiscreen.com/*` and `www.orbiscreen.com/*`; `www` gets a 301 to the apex; a request with `Accept: text/markdown` receives the mirror and every HTML response advertises the alternate with `Link` and `Vary: Accept`; everything else goes to the assets binding.
- **Gates:** `npm run build` fails on broken internal links, duplicate anchors, missing Markdown mirrors, duplicate titles/descriptions, missing `hreflang`, missing `llms.txt`, malformed sitemap/RSS, a release item the changelog page does not render, an inline script the CSP does not allow, skipped heading levels, a missing `aria-controls` target, or not exactly one `<h1>` per page.
- **Deployment:** the repository root `package.json` and `wrangler.jsonc` are the entry point; Workers Builds runs the site build and `wrangler deploy` serves `site/dist`. `workers.dev` and preview URLs are disabled so only the canonical host is indexable.

---

## 10. Build, Packaging, and Release Design

### 10.1 Toolchain

- Rust **1.92+**, edition 2021, resolver 2.
- GStreamer 1.x with `base`, `good`, `bad`, `ugly`, and `libav` where available.
- Qt 6.2+ Widgets/DBus/Network (CMake 3.21+, C++17) for the GUI.
- Node 22.23.4+ for the site.
- Android SDK 36, Java 17, Kotlin/Compose, Gradle with the checked-in wrapper.
- Linux headers: X11/XCB/Xrandr, evdev, xkbcommon, Wayland, libdrm, libinput/udev, OpenSSL, systemd, PipeWire.

### 10.2 Packaging matrix

| Target | Artifact | Channel |
|--------|----------|---------|
| Ubuntu/Debian/Mint/Pop!_OS | `.deb` | PPA + GitHub release |
| Fedora/RHEL/openSUSE | `.rpm` | COPR + GitHub release |
| Arch/Manjaro | `PKGBUILD` | AUR + GitHub release |
| Any glibc distro | `.AppImage` | GitHub release + AppImageHub |
| Any distro | `.tar.gz` | GitHub release + one-command installer |
| Flatpak | manifest + `cargo-sources.json` | Flathub (submission maintained) |
| Nix | `default.nix` | Nixpkgs (submission maintained) |
| Android | `.apk` | GitHub release (self-updating) and Play/F-Droid store flavor |

Packaging rules:

- **One release commit.** The pending `CHANGELOG.md` entry becomes a dated `## [vX.Y.Z]` block, every version home is bumped, and the tag is pushed. The release workflow gates on format, clippy, tests, and `cargo deny`, then builds, signs, and attaches artifacts with checksums.
- **Patch versions are 0–9.** After `x.y.9`, the next release is `x.(y+1).0`; `scripts/set-version.sh` and `scripts/check-versions.sh` reject `x.y.10`.
- **Version homes are checked, not remembered.** `check-versions.sh` compares Cargo, Cargo.lock, the GUI CMake project, PKGBUILD, the COPR spec, Nix, Flatpak, metainfo, Android `versionName`/`versionCode`, and documentation badges.
- **Android flavors:** `github` self-updates (`versionCode = 1,000,000 + base`), `store` is the Play/F-Droid build. Both share the application id and signing key so users can migrate in place.
- **Signing material is external.** Android uses `ORBISCREEN_KEYSTORE_PATH` plus the three password/alias variables; Linux release signing uses repository secrets. No key material is committed.
- **The Flatpak/Nix payload includes the web client**, desktop file, metainfo, icons, and udev rules, not just the binaries.

### 10.3 CI

| Job | Gate |
|-----|------|
| Workspace | web syntax + unit tests, comment policy, version consistency, `cargo fmt --check`, clippy `-D warnings`, build, `cargo test --workspace` |
| Sway headless | capture integration under a headless Sway compositor |
| GUI | CMake build and Qt tests with `QT_QPA_PLATFORM=offscreen` |
| Licenses | `cargo deny check` with the allowlist in `deny.toml` |
| Android | Gradle build/tests per flavor |
| Site | Astro build, site gates, comment check |
| Release | all of the above plus package builds, signing, and uploads |

---

## 11. Quality and Conventions

### 11.1 Testing

- **Unit tests** cover config sanitization, session detection, capture-plan selection, port arithmetic, frame math, encoder property selection, FEC, packet codecs, pairing limits, token scope, path building, and report parsing.
- **Protocol tests** keep the web client honest: `node --test clients/web/*.test.js`, with `protocol.golden.json` as the cross-language fixture.
- **Integration** includes a headless Sway capture test and an X11 capture test.
- **GUI tests** cover report parsing, URL building, and theme behavior under the offscreen platform.
- **Doctor** is the field test: it reports the detected session, plan, backend, input backend, portal state, USB state, and exact missing tools.

### 11.2 Comment policy

Source files carry **no explanatory comments**. The only tolerated comments are:

- the file-top credit banner:
  ```rust
  // Orbiscreen - <module name> (GPL-3.0-or-later)
  // https://github.com/shadow-x78/orbiscreen
  ```
- tool directives such as `@ts-`, eslint, shellcheck, and similar.

Rationale lives here, in `docs/`, or in the code's structure and names. `scripts/check-comments.sh` and the site's `check-comments.mjs` enforce the policy in CI. Shell and configuration files keep packaging context comments.

### 11.3 Unsafe code

`unsafe` is confined to FFI modules and must preserve the documented invariant for that block. The current set:

- `orbiscreen-core/src/shm.rs`: `memfd_create`, `ftruncate`, `mmap`; one owner for the descriptor, one mapping for the range, `munmap` at drop.
- `orbiscreen-transport/src/aoa.rs`: `USBDEVFS_CONTROL` / `USBDEVFS_BULK` on a live descriptor; request structs initialized, lengths matched, returned byte counts checked.
- `orbiscreen-capture/src/{wlr_screencopy,wlr_virtual_output,kwin_virtual}.rs`, `orbiscreen-input/src/wlroots.rs`: `libc::poll`, `BorrowedFd::borrow_raw`, and Wayland object lifetimes.
- `orbiscreen-transport/src/udp_stream.rs`, `orbiscreen-display/src/lib.rs`: `setsockopt` and DRM node opening; valid descriptors, sized option buffers, typed errors.

Any change to these blocks must preserve the invariant and keep `cargo test --workspace` green.

### 11.4 Error handling and observability

- Typed errors via `thiserror`; `unused_must_use = "deny"`; runtime paths do not panic. `expect` is test-only or an invariant that cannot fail at runtime.
- `tracing` is the logging facade. `INFO` is the default and must not dump coordinates, tokens, or full payloads. Verbosity is opt-in (`-v`, `-vv`).
- Status is aggregated in one `StatusReport` and one `DoctorReport`; the CLI, D-Bus, GUI, and site all consume the same schema.
- Counters (`frames_forwarded`, `active_clients`, `total_clients`, `auth_failures`, `usb_devices`) are the observability contract.

### 11.5 Dependency and version policy

- `deny.toml` allowlists permissive and GPL-compatible licenses, warns on multiple versions and wildcards, and documents the one accepted advisory (`derivative`, through evdi).
- A new dependency needs a reason: if the platform, GStreamer, Qt, Compose, or an existing crate already provides the capability, use it instead.
- Version drift is a bug. `check-versions.sh` runs in CI and on release.
- The Rust source is formatted with `rustfmt.toml` (max width 100, 4 spaces) and linted with the workspace lints in `Cargo.toml`.

---

## 12. Design Decisions

| Decision | Why | Trade-off |
|----------|-----|-----------|
| Rust workspace with seven crates, plus a separate Qt GUI | Clear ownership, parallel build/test, and a GUI that cannot destabilize the pipeline | More manifests and cross-crate coordination |
| Annex-B access units over thin carriers instead of WebRTC | Low latency, simple framing, reusable across UDP/QUIC/USB/HTTP, no browser negotiation stack | We implement our own loss, pacing, and recovery |
| Compositor-native virtual outputs first; EVDI opt-in | Rootless operation where possible; EVDI only where no native output exists | Several capture paths and two display families to maintain |
| Per-client KWin outputs, shared capture elsewhere | True per-tablet screens on KDE; avoids pretending other compositors can isolate outputs | Different behavior by desktop; GUI must explain it |
| Keyframes on the reliable lane where one exists; P-frames on datagrams | Recovery frames arrive whole; small frames stay cheap | UDP needs its own keyframe handling and IDR requests |
| Hold-until-IDR instead of retransmission | A lost P-frame is unrecoverable; retransmission adds latency and head-of-line blocking | Brief freeze until the next IDR |
| One-frame VBV and no B-frames | Prevents one keyframe from occupying the wire; keeps encode latency flat | Slightly lower compression efficiency |
| Periodic IDR every 120 frames; infinite GOP as opt-in | Bounded recovery by default; lower bitrate for users who accept intra-refresh | IDR spikes exist by default |
| Token + pairing + restricted loopback token | Practical LAN security without an account system; USB remains usable | LAN token is abuse protection, not strong authentication |
| Two certificates (10-year HTTPS, 14-day WebTransport) | Android pins survive QUIC renewal; WebTransport satisfies browser hash limits | Two files to manage and explain |
| Qt 6 Widgets GUI over D-Bus, not embedded in the daemon | The daemon can run headless under systemd; UI failures cannot kill streaming | IPC schema maintenance |
| Static site generated from repo docs | Docs, changelog, version, and icons cannot drift | Build-time gates and a Node toolchain |
| No comments in source | Forces names/structure to carry meaning and keeps diffs signal-heavy | Rationale must be written in docs |
| Vector-drawn icons and generated PNGs | Sharp at every DPR and independent of the system icon theme | A small rendering script and asset discipline |
| Two Android flavors | Self-updating direct build and store-compliant build from one codebase | Two artifact paths and version-code arithmetic |
| Patch versions limited to 0–9 | Keeps semantic version components readable and avoids `x.y.10` | A tenth patch forces a minor bump |

---

## 13. Extension Guide

### Add a capture backend

1. Add a `CaptureStep` variant and its string form in `orbiscreen-core::session`.
2. Include it in the appropriate auto chain and preference mapping.
3. Implement `CaptureSession::open_step` (or the daemon-side opener for output-creating steps).
4. Wire it into `try_capture_step` in the daemon and the `doctor` report.
5. Add tests for plan ordering and backend selection; update `docs/DE_SUPPORT.md` (+AR).

### Add an encoder

1. Add an `EncoderKind` variant, parse string, and GStreamer candidate list.
2. Add it to `detect_available` ordering and the low-latency property table.
3. Extend `EncodeConfig::sanitize` and the GUI/CLI display strings.
4. Add a registry/property test; document the plugin package in `docs/PACKAGING.md`.

### Add a transport

1. Add packet types or framing to `protocol.rs`; update `protocol.js`, `protocol.golden.json`, and Android `Protocol.kt`.
2. Reuse `SessionAttachment`, `KeyframeGate`, and the IDR debounce; do not create a second session layer.
3. Add a client path and its fallback, plus stats and limits.
4. Add a loopback/integration test and a troubleshooting entry.

### Add a client

1. Implement the host authority (host/port/scheme/loopback rules) in one place.
2. Use `protocol.js`/`protocol.golden.json` (or the Rust constants) rather than re-deriving framing.
3. Support token bootstrap, pairing, rotation, and the `/au`/MPEG-TS fallback appropriate to the platform.
4. Follow the shared visual language and ship EN/AR and light/dark.

### Add a document or site page

1. Add `docs/NAME.md` and `docs/NAME_AR.md`.
2. Add a `docs-meta.json` entry (slug, source, titles, descriptions, group).
3. Run `npm run build`; the site gates fail if the pair or metadata is missing.

### Add a configuration field

1. Add it to the owning struct in `orbiscreen-core`, with a default and a `sanitize` rule.
2. Surface it in `dump_config`, `GetConfig`, and the GUI report if it is user-visible.
3. Add a round-trip/sanitization test; update the config example in this file and the docs.

---

## 14. Glossary

| Term | Meaning |
|------|---------|
| **AU** | Access unit: one coded picture, start codes plus NAL units. |
| **NAL** | Network Abstraction Layer unit: SPS (7), PPS (8), slice (1/5), etc. |
| **IDR** | Instantaneous Decoder Refresh: an I-frame that clears the reference list. The recovery point. |
| **GOP** | Group of pictures: one IDR plus the P-frames that depend on it. |
| **SPS/PPS** | Sequence/Picture Parameter Set: decoder configuration carried with keyframes. |
| **VBV/CPB** | Video/coded picture buffer: caps how large one AU may be. |
| **FEC** | Forward error correction: Reed-Solomon parity that can reconstruct lost datagrams. |
| **DPLPMTUD** | Datagram Packetization Layer Path MTU Discovery: probes the largest datagram the path carries. |
| **AOA** | Android Open Accessory: USB accessory protocol used for cable streaming. |
| **EVDI** | Extensible Virtual Display Interface: out-of-tree DRM driver for virtual monitors. |
| **KWin / wlroots / portal** | The three native display/capture families on Wayland. |
| **PTS** | Presentation timestamp: when a picture should be presented. |
| **Glass-to-glass** | Time from a change on the host display to the same change visible on the tablet. |

---

<div align="center">

Built by <a href="https://github.com/shadow-x78">shadow-x78</a> ·
[Architecture](docs/ARCHITECTURE.md) ·
[Security](SECURITY.md) ·
[Contributing](CONTRIBUTING.md) ·
[Back to README](README.md)

<sub>&copy; 2026 Orbiscreen (shadow-x78)</sub>

</div>
