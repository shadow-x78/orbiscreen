# Orbiscreen refactor decision log — 2026-12-13

Scope: full repository. Approved additions: remove comments that only restate code (keep external-constraint/workaround comments); remove tests that cannot catch a real regression, rewrite internals-coupled tests, fix tests that fail without a real bug.

Baseline (v0.49.2):
- `node --test clients/web/*.test.js`: 33 passed.
- `scripts/check-comments.sh`, `scripts/check-versions.sh`, `cargo fmt --check`: passed.
- `npm --prefix site run build`: 35 pages, 0 warnings/errors.
- Rust workspace tests and Android tests/lint: recorded separately; the local `mpegts` integration test needs a working NVIDIA session and is skipped locally, but passes in CI with x264.

## Problems and first-principles fixes

### F1. One protocol contract for Rust, web and Android
Problems:
- `clients/web/protocol.js:8-40`, `clients/web/protocol.golden.json:2-34`, `crates/orbiscreen-transport/src/protocol.rs:1-18`, `clients/android/.../net/Protocol.kt:4-86`: the same wire types, lengths, port offsets and paths are hand-copied. The web golden test only compares JS with a hand-maintained JSON.
- `crates/orbiscreen-transport/src/protocol.rs:13,15`: `VIDEO_HEADER_LEN` and `UDP_SEAL_MAGIC` are unused because `udp_stream.rs:12-22` and `udp_crypto.rs:6` redefine them.
- `clients/android/.../player/UdpCrypto.kt:82-88`, `UdpPlayer.kt:287-290,296,315`, `UdpInbound.probeAckRecv`: literal magic/type/length values instead of constants.
- `clients/web/annexb.js` and `crates/orbiscreen-transport/src/annexb.rs` and Android `H264.kt` reimplement SPS/PPS/Exp-Golomb rules with no shared vectors.

Fix: add `protocol/contract.json` as the only source for wire constants, ports, paths and limits. `scripts/gen-protocol.mjs` generates:
- `crates/orbiscreen-transport/src/protocol_generated.rs`
- `clients/web/protocol.generated.js`
- `clients/android/.../net/ProtocolGenerated.kt`
and a shared `protocol/vectors.json` for Annex-B/IDR classification. Existing hand-written modules re-export the generated values. CI runs `--check` so drift fails. Tests consume the shared vectors instead of self-referential copies.

### F2. One video-session pipeline in the host
Problems:
- `transport/src/lib.rs:1732-1767`, `wt_stream.rs:479-615`, `udp_stream.rs:1002-1036`, `aoa.rs:604-801`: five pumps independently implement attach, keyframe gate, lag recovery, IDR dedup and teardown. Only HTTP/WT use `SessionAttachment`; UDP/AOA hand-roll it.
- `transport/src/session.rs:12-17`, `udp_stream.rs:199-204`, `aoa.rs:77-82`, `daemon/src/pipeline.rs:94-107`, `lib.rs:2307-2327`: clock/PTS normalization is copied with different units.
- `transport/src/lib.rs:889-907,1458-1543`, `daemon/src/dbus.rs:283-324`, `client_display.rs:198,367,581-582`, `main.rs:974-1018`: display-mode clamp/parse/apply and KWin fallback are reimplemented.

Fix: introduce `transport::video::VideoSession` owning attachment, keyframe gate, IDR request/dedup and teardown behind a `FrameSink`; transports supply only their carrier encoder and backpressure channel. Add `core::MediaClock` for PTS policy and `core::DisplayMode`/`DisplayPlan` for mode rules. This removes the pump copies and gives one place for session-level changes.

### F3. One stream connection and clock on Android
Problems:
- `player/UdpPlayer.kt:398-666` and `UsbPlayer.kt:432-721`: near-copied MediaCodec configure/feed/drain/release. USB has a resolution fallback UDP lacks.
- `net/HostApi.kt:214-229`, `AoaFrames.kt:71-74`, `UdpPlayer.kt:299-306`, `UsbPlayer.kt:326-341`, `PlayerHolder.kt:734-770`: four clock estimators and three latency calculations.
- `PlayerHolder.kt:254-362`, `StreamViewModel.kt:496-630`, `StreamScreen.kt:147-157,300-323`, `PlayerSurface.kt:139-177`: transport selection, lifecycle, labels and view type are split across five layers; collectors are not stored.
- `net/PinnedHostProxy.kt:39-50,110-111`: the route allowlist omits `/audio` and `/api/clock`, so LAN audio fails and the new LAN clock probe is rejected.
- `player/PlayerHolder.kt:269-272`, `UdpPlayer.kt:188-190,239-243`, `UsbPlayer.kt:207,370,384`: control flow is inferred from strings (`"Host closed session"`, `"404"`, `"503"`).

Fix: add `ClockSync` (one estimator chosen by transport), `H264DecoderSession` (one MediaCodec lifecycle), and `StreamConnection` (one start/stop/retry/state contract). `PlayerHolder` becomes a thin supervisor; UI consumes a transport label/state instead of nullability. Build `PinnedHostProxy` routes from the generated protocol paths. Replace string checks with typed disconnect/error values.

### F4. One version and release contract
Problems:
- `scripts/set-version.sh:44-62` blind-replaces the old version in every tracked file, including prose, and hardcodes `/tmp/kilo/debian.new`.
- `scripts/check-versions.sh:69-78` accepts any `Cargo.lock` package at the version and does not check the Flatpak tag or stale `packaging/README.md` versionCode.
- `.github/workflows/release.yml:27-84,304-329`, `ppa.yml:120-123`, `fedora.yml:109,120`, `copr.yml:47`, `packit-get-version.sh:8`, `packit-archive.sh:10`: tag/version extraction and asset names are re-derived with different fallbacks.
- `data/com.orbiscreen.host.metainfo.xml:37-44` and `packaging/flatpak/.../metainfo.xml:38-45`: duplicate release histories; only the first is checked.
- `packaging/flatpak/com.orbiscreen.host.yml:58-61`: pins v0.48.7 while the tree is 0.49.2; CI treats it as a current build gate.

Fix: add `version.toml` (version, versionCode, tag) and `scripts/version.sh` emitting VERSION/TAG/CODE. `set-version` updates declared fields through structured parsers and leaves prose/history alone. `check-versions` validates workspace package names, every install manifest, and tag agreement. Release jobs source `scripts/version.sh` and assert `orbiscreen --version` equals the tag. Generate both metainfo release sections from `CHANGELOG.md`.

### F5. One backend and capability model
Problems:
- `core/src/session.rs:198-262`, `capture/src/lib.rs:17-23`, `daemon/src/main.rs:392-403`, `ui.rs:200-208`, `main.rs:2303-2308`: backend identity is a manual list in five places; `ui.rs:203` maps `wlr-virtual` while `main.rs:400` emits `wlr-screencopy`.
- `core/src/session.rs:150-178`, `main.rs:1396-1402,923-928,2214-2219,2740-2753`: the "KWin native" condition is copied four times.
- `capture/src/lib.rs:73-81` and `x11.rs:279-311`: identical-frame hashing is duplicated; the PipeWire path depends on the X11 module.
- `capture/src/lib.rs:314-339`: open_step advertises EVdi/WlrootsVirtual only to return BackendUnavailable; the sole caller handles them.
- `core/src/session.rs:187-189`: Portal and Mirror are two names for one behavior.
- `encode/src/lib.rs:406-417`: VA-API conversion tests `params.kind == Vaapi` instead of the resolved kind, so Auto misses it.
- `encode/src/lib.rs:301-305`: GOP mode is read from env inside the encoder; `main.rs:2971` and `client_display.rs:642` call it in two layers.
- `client_display.rs:625-633`: bitrate 8000 is both default and "unset".

Fix: a `capture::Backend` catalog (id, name, parse, plan, open capability) consumed by core/daemon/UI; a `core::Capability` plan that derives auto/native/doctor; one `FrameDeduper` in core; remove unreachable open_step arms; one Portal preference. Make `EncoderKind::parse` the config source, resolve once, pass GOP/bitrate explicitly, and branch conversion on resolved kind.

### F6. Route, auth and port rules from one place
Problems:
- `transport/src/lib.rs:531-557,571-587,567-569`: credential routes are listed by hand in the router, TLS-only list and browser-redirect list; tests copy them again.
- `lib.rs:952-973,1027-1054`, `wt_stream.rs:233-291`, `udp_crypto.rs:163-172`, `pairing.rs:367-413`: auth policy is recombined per surface.
- `core/src/ports.rs:1-15` is unused; `udp_stream.rs:28-30`, `wt_stream.rs:28-30`, `ui.rs:219,282`, `aoa.rs:832`, `dbus.rs:104` recompute ports; AOA retries only when port == 8788.
- `lib.rs:370,697`, `udp_stream.rs:51-75`, `encode/src/lib.rs:302`, `main.rs:1946,3007`: env globals are read inside libraries.

Fix: route metadata (auth, TLS, browser) on one router; `core::PortPlan`; a typed `Principal`/`AccessPolicy`; parse env once at the daemon boundary into `TransportTuning`/`EncoderTuning`. Remove the 8788 special case.

### F7. Packaging and site single sources
Problems:
- Web asset list copied in release.yml, package-deb/appimage, install.sh, Flatpak, Nix, PKGBUILD, debian/rules, local spec.
- systemd unit duplicated as heredocs in five packagers; install.sh already diverges.
- Debian has two definitions (`debian/control` vs package-deb.sh) with different deps.
- RPM has two specs; COPR runs tests with `|| true`.
- `worker/index.mjs:19-23` mirror path reimplemented in Astro/check; `worker/index.mjs:31-40` caches a failed CSP as empty forever.
- `site/src/components/InstallBody.astro:66` says seven methods while data has six; platform facts copied across five files.
- `clients/web/app.js:1590-1613` reconnect policy split across three places.
- `gui/src/daemonclient.cpp:238-251,515-542` parses daemon files and copies default ports.

Fix: one asset manifest used by all packagers; one systemd template; one Debian source (run dpkg-buildpackage); one RPM spec; a shared `mirrorPath`; cache only successful CSP with expiry; one platform/install dataset consumed by site; one reconnect supervisor; daemon exposes typed status/config so GUI parses no files.

### F8. Surplus, dead code and special cases
- `Transport::new`, `DisplayCtl::acquire`, `PairingRegistry::request`/`owned_sessions`, `ServiceDescriptor.token`, unused protocol constants, `fec::recover` production-unused, `VideoPumpEvent::BroadcastClosed`, `advance_datagram_seq`/`video_carrier` one-liners.
- Android `AoaFrames.encode/parse/VideoReader`, `IdrFrames.split`, `HostWatch`, `videoPtsNs`, unused `Protocol` constants, `CONNECT_TIMEOUT_MS`, `setScaleMode`, `isAccessoryConnected`, `InputDispatcher.button`, B-frame counters.
- Web `protocol.httpsUrl` test-only, `DEFAULT_DATAGRAM` unused, duplicate reconnect guard; site duplicate ternary/empty block; `bundle_qt_libraries` wrapper; dead `fix-doc-anchors.py`.
- Retry/sleep policies: KWin 3x400ms, kscreen 5x300ms, permission 5x500ms, damage 30x100ms, different handshake deadlines. Replace with one `RetryPolicy` per backend.
- `capture/src/lib.rs:35-36,386-391`: Parked is an error; `is_ended` swallows lock contention. Return an explicit `NextFrame` outcome.
- `client_display.rs:28-43,101-147,536-550`: idle policy encoded three times and the reaper ignores `ever_attached`.

Fix: delete confirmed dead code; make parking an outcome; one idle policy; one retry policy; typed status/encoder ids; remove stringly control flow.

## Execution order
1. F1 protocol contract + generated constants/vectors.
2. F4 version/release contract + packaging manifests.
3. F5 backend/encoder model and frame/deduper.
4. F2 video session + MediaClock + DisplayMode.
5. F3 Android StreamConnection/ClockSync/H264DecoderSession.
6. F6 route/auth/port/env.
7. F7 packaging/site/worker.
8. F8 dead code/special cases, comments, tests.
9. Final baseline verification and report.

Each step is committed separately with tests. Deferred items must be recorded with a reason; no known behavior regression is acceptable.

## Progress 2026-12-13

Completed and committed:
- F1: `protocol/contract.json` is the wire/path/port source; `scripts/gen-protocol.mjs` generates Rust, web and Kotlin constants and `--check` runs in CI. The web golden file is gone, the web test reads the contract, and Rust route paths use the generated constants.
- F2 (partial): `session::VideoPump` owns keyframe admission, Annex-B preparation and lag reset for HTTP `/au`, WebTransport and AOA; `session::IdrCoalescer` is shared by `SessionControl` and AOA. MPEG-TS keeps its own gate because it normalizes PTS and does not inject parameter sets.
- F3 (partial): one Android `ClockSync` now serves AOA, UDP PONG and HTTP RTT; the pinned proxy allows the public `/api/clock`, `/api/health` and `/api/info` paths anonymously, which fixes the LAN/AOA clock probe. `H264` owns start-code and parameter-set helpers, `AvcCodecConfig` owns codec construction/fallback, `AoaFrames.parse` is now the production parser, disconnect reasons are typed, host liveness is one `HostApi.isAlive`, USB participates in audio sync, and the session reset clears clock/decoder state.
- F4 (partial): `version.json` and `scripts/version.sh` are the release source; check-versions validates Cargo, Android, Cargo.lock and the tag; release/PPA/Fedora/COPR/Packit and package scripts read it; release dispatch checks out the requested tag and verifies it against `version.json`; `set-version` updates it. The release gate falls back to Cargo.toml for tags that predate `version.json`.
- F5 (partial): `EncoderKind` lives in core and config parsing is shared; GOP calculation is one helper and the env read moved to the daemon; frame hashing and unchanged-frame checks live in `capture::dedup`; display/bitrate limits come from core constants; backend labels cover wlr-screencopy, wayland-portal and evdi.
- F6 (partial): route auth/TLS/browser policy is a `Route` table used to build the router and redirects; AOA retries are uniform; DBus uses the shared default port.
- F7 (partial): `clients/web/assets.txt` and `scripts/stage-web-client.sh` feed the release bundle, Debian, AppImage and installer, replacing four hand-maintained lists.
- F8 (partial): removed the unreachable AOA proxy arm, hand-built AOA frames now use `encode_aoa_frame`, AOA bridge errors are awaited and logged, the token loader reuses a valid persisted token in both startup modes while re-tightening `0600`/`0700` permissions, the test-only web `httpsUrl`/unused constants and one weak test are gone, and AOA frames are parsed through the shared production codec.

Remaining (deferred with a reason, not silently dropped):
- F3: the MediaCodec feed/drain *class* is still two implementations, although codec construction, parameter sets, frame parsing, clocking and input/output I/O are now shared (`AvcCodecConfig`, `H264`, `AoaFrames`, `AvcIo`, `ClockSync`). The remaining wait/fallback policy differences are small and are high-risk to merge without a physical Android device.
- F3: PlayerHolder/StreamViewModel still supervise transports in more than one place. The event collector is now owned/cancelled, audio sync is transport-neutral and host probes are shared; a full `StreamConnection` supervisor needs device testing of reconnect/background transitions.
- F4: the two AppStream release histories are now one source (`data` → generated Flatpak copy); generating release entries from CHANGELOG instead of the canonical metainfo is a release-process change, not a code deduplication. The Flatpak manifest tag/commit remains manual by Flathub policy and must not be edited by an AI agent.
- F5: a full backend catalog/display-mode plan across core/capture/daemon/UI. Backend labels are now in `core::report`; capture parking is already an explicit `SourceOutcome::Parked` at the pump boundary. The remaining catalog would mostly rename stable code.
- F7: the Flatpak manifest and Nix systemd/metadata remain explicit by policy/platform conventions; Nix now uses the shared web-asset stager but could not be parsed locally because `nix-instantiate` is unavailable. RPM specs and Debian rules now use the shared stager and service file.
- F8: remaining low-value dead code and retry-policy constants; no production code depends on them.

Completed in this continuation:
- `pipeline::run_capture_pump` now owns the capture-to-encoder loop, keepalive/PTS/pacing, Parked/Retryable/Ended handling and probe for both desktop and per-client capture; `FrameSource` and `KwinSource` implement one `CaptureSource`.
- Android AVC setup/parsing/I/O is centralized (`AvcCodecConfig`, `H264`, `AoaFrames.parse`, `AvcIo`); PlayerHolder owns/cancels its event collector; audio sync and host liveness are transport-neutral.
- Packaging uses `clients/web/assets.txt`, `data/orbiscreen.service`, `scripts/gen-metainfo.mjs` (Flatpak metainfo generated from `data`), the worker caches only successful CSP with expiry and no longer has the duplicate mirror `if`, and the site derives the install-method count from data. Nix/RPM/Debian paths use the shared stager/service; RPM spec parsing succeeds locally.
Verification at the end of this pass:
- Rust workspace tests pass (the local `mpegts` integration test is skipped because this machine's NVIDIA user libraries and kernel module disagree; CI runs it with x264), `cargo clippy --workspace --all-targets -- -D warnings` and `cargo fmt --check` pass.
- Android `testGithubDebugUnitTest` and `lintGithubDebug` pass.
- Web tests pass (32), `gen-protocol --check`, `check-versions`, `check-comments` and `check-release-tag v0.49.2` pass.
- Site build: 35 pages, 0 warnings, 0 errors.
- The repository comment policy already rejects comments in code; no restating comments were left to remove. Tests added for ClockSync, VideoPump/IdrCoalescer, H264 helpers and token permissions; the test-only `httpsUrl` test and implementation were removed.

## CVE scan and final E2E — 2026-12-13

- CVE MCP 0.2.0: no known vulnerabilities in 1 root npm package, 11 site packages, 23 direct Rust crates or the Android Maven set. Full `cargo audit`: no vulnerabilities; only the allowed unmaintained `derivative` warning and yanked `serde` 1.0.229. Details in `cve-scan.md`.
- Full host→app stream was tested with the connected PPA-LX2 (Android 10): mDNS found the host, pairing was approved, and the device displayed the host desktop.
- The host was then rebuilt from the current source and restarted as v0.49.2. The PPA-LX2 connected over UDP, the host created a KWin virtual output at 1920x1080, NVENC encoded it, MediaCodec configured hardware decoding, and the device displayed the stream. Host logs show the UDP client join, PMTU confirmation, IDR, and non-black capture frames.
- The on-device instrumentation test decodes an H.264 IDR through `AvcCodecConfig` and `AvcIo`; `StreamConnection` is implemented by both players and PlayerHolder has one active connection/stop path.
- Remaining: Flatpak manifest tag/commit is manual by Flathub policy. The host should be rebuilt and restarted from the current source for a final host-side E2E before a Flathub submission.
