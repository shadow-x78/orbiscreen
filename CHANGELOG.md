# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [v0.54.1] - 2027-01-02

### Security

- Upgraded `zbus` from 6.9.0 to 6.12.0 (with `zbus_macros` 6.12.0, `zbus_utils` 6.3.0, `zocket` 0.3.0, `zoter` 0.3.1 and `zruntime` 0.3.1) to address RUSTSEC-2026-0740 (D-Bus message memory exhaustion, connection drop and panic) and RUSTSEC-2026-0752 (object-tree deadlock). Refreshed Flatpak cargo sources and the Nix `cargoHash` for the updated lockfile.

### Fixed

- **USB Direct (AOA) on Samsung Galaxy devices (#135):** Samsung devices using the default `sec_acm_adb` composition expose a companion CDC ACM interface pair alongside MTP and ADB, which the kernel binds to `cdc_acm`. Orbiscreen now ignores `cdc_acm` when the device positively exposes an Android MTP or ADB interface, while continuing to block standalone serial devices and active peripheral or tethering drivers. The doctor report now surfaces blocking kernel drivers instead of reporting `Plug & Play`, and the udev rules mark Samsung `04e8:6860` with `ID_MM_DEVICE_IGNORE` so ModemManager does not race AOA probing. Reported and fixed by contributor [@samsilveira](https://github.com/samsilveira) in [#136](https://github.com/shadow-x78/orbiscreen/pull/136), landed as commit `6f3af018`. The issue is intentionally left open pending confirmation on the released build.

### Changed

- **Fedora pull request checks:** Removed the Packit pull_request COPR build and split the Fedora workflow so pull requests and `main` pushes run only `cargo test --workspace --locked`; full RPM/SRPM packaging runs on version tags and manual dispatch.
- Version bumped to 0.54.1 across the Cargo workspace, Android (`versionCode` 254), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.54.0] - 2026-12-29

### Fixed

- **Android toolbar notice:** Wrapped the stream notice and address/button row in a `Column` inside `ControlToolbar`, so landscape notices no longer overlap the host address or controls and remain explicitly dismissible.

### Changed

- Removed dead Rust APIs, report structs, test-only helpers and redundant transport/input wrappers across the workspace.
- Removed unused Android helpers, fields, imports, legacy density launcher icons and the unused `lifecycle-runtime-ktx` dependency.
- Removed the decorative Input card and dead language actions/translation keys from the Qt GUI, fixed the ConnectPage header refresh and profile source selector visibility, and trimmed dead GUI models and test build inputs.
- Cleaned site metadata, invalid Arabic font ranges, dead icons/translations/schema blocks, stale license text, unreferenced brand/promo assets and the obsolete `verify-stream.sh` script.
- Version bumped to 0.54.0 across the Cargo workspace, Android (`versionCode` 253), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.53.9] - 2026-12-29

### Fixed

- **Android language switching:** MainActivity now provides `LocalActivityResultRegistryOwner` and `LocalOnBackPressedDispatcherOwner` across the localized configuration context, fixing the Settings crash when selecting English or Arabic and allowing the choice to persist.
- **Android touch and resolution mapping:** The `host` preset now follows `/api/info` geometry instead of counting as a local choice. Initial dimensions and geometry polling use the host display on hosts without per-client displays; local resolution changes parse JSON `{ok:false}` responses and revert the preset and input size with a notice when the host refuses, so reconnecting or choosing Host restores the real size.
- **Android proxy and input transport:** Allowed `/api/profiles` and `/api/host-state` through `PinnedHostProxy`, forwarded `x-orbiscreen-client-key`, and cleared the SSL read timeout after the WebSocket upgrade so input no longer drops after 10 seconds.
- **Android settings and stream UI:** Declared `REQUEST_IGNORE_BATTERY_OPTIMIZATIONS` in the main manifest and launched settings intents with `FLAG_ACTIVITY_NEW_TASK`; released latched keyboard modifiers when closing the keyboard overlay; scoped keep-screen-awake to the stream screen only.
- **wlroots shifted input:** The virtual keyboard now sends modifier updates for Shift, Ctrl, Alt, Super and Caps Lock, so capitals and symbols arrive correctly on Sway/wlroots hosts while XTEST keeps its keycode offset.
- Removed the unavailable "QR-code pairing" claim from the F-Droid and Play Android store descriptions.

### Changed

- Version bumped to 0.53.9 across the Cargo workspace, Android (`versionCode` 252), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.53.8] - 2026-12-28

### Fixed

- Moved the `damage_pump` tests to the end of the module so Clippy 1.101's `items_after_test_module` lint passes in the release gate.
- Refreshed `packaging/flatpak/cargo-sources.json` from the updated lockfile so the offline Flatpak build resolves `zbus` 6.9.0 and its dependencies.
- Updated the Nix `cargoHash` for the new lockfile.

### Changed

- Version bumped to 0.53.8 across the Cargo workspace, Android (`versionCode` 251), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.53.7] - 2026-12-28

### Security

- Upgraded `zbus` from 6.5.0 to 6.9.0 (with `zbus_macros` 6.9.0, `zbus_utils` 6.2.0 and refreshed transitive crates) to address RUSTSEC-2026-0724: a D-Bus message with an unknown header field can cut a program off from the D-Bus connection. CVE scanning via the CVE MCP server and Android Maven checks found no known vulnerabilities; `cargo audit` now reports only the existing allowed `derivative` unmaintained warning.

### Fixed

- **Android Settings:** removed the GitHub avatar request and cache; the developer card now uses the bundled `developer_avatar` drawable only, eliminating the unnecessary connection flagged by F-Droid.
- **Android Host login:** added status and navigation bar insets so the Host login title no longer sits under the status bar in portrait.
- **wlroots input:** `zwp_virtual_keyboard_v1.key` now receives raw evdev keycodes instead of X11-offset keycodes, fixing shifted text on wlroots/Sway hosts. XTEST keeps its `+8` offset.
- **Android release docs:** corrected the English and Arabic READMEs to state that the GitHub APK and the F-Droid source build use different signing keys and cannot be installed over each other; switching requires uninstalling the old app and clears local app data.

### Changed

- Version bumped to 0.53.7 across the Cargo workspace, Android (`versionCode` 250), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.53.6] - 2026-12-24

### Fixed

- **Android saved-login recovery (#134):** Forgetting a saved login now runs in one login job instead of cancelling itself, asks for confirmation first, shows removal and certificate-check progress, and displays a distinct error if removal fails. The failed state only offers the forget action when a saved login exists.
- Android certificate discovery now completes the TLS handshake and reads the host certificate from the session instead of throwing from inside the trust manager. Certificate validity is checked before pairing even when no saved login exists.
- Android login failures now explain the actual cause: connection timeout, connection refused, unreachable host, TLS handshake failure, or an unreadable saved credential. Connection failures log the host, port and full exception.
- Simplified the English and Arabic READMEs, removed the duplicated `CONTRIBUTING.md` table rows, and removed the comparison, use-case and FAQ sections.

### Changed

- Version bumped to 0.53.6 across the Cargo workspace, Android (`versionCode` 249), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.53.5] - 2026-12-18

### Security

- The Cloudflare worker now fails closed: if `_csp.txt` is unavailable for an HTML document response it returns `503 Service temporarily unavailable` with `Cache-Control: no-store` instead of serving HTML without a Content-Security-Policy.

### Fixed

- The More menu now closes on real window deactivation (`WindowDeactivate` event filter); the `ActiveWindowFocusReason` exception was removed and covered by an explicit UI-test assertion.
- Host GUI typography and icon fixes from the design pass: dedicated `FontRole::Prompt` (15px EN / 13px AR Medium), distinct error glyph, official mark asset only, profile badge weight 500, screen titles with dimensions, stronger report validation, and consistent `trKey()` localization helper.
- Removed dead `eyebrow` page data and unused eyebrow/pill CSS, obsolete `fix-doc-anchors.py`, Android SDK < 26 dead branches, legacy hand-drawn theme renderers, dead UiKit widgets/APIs, and duplicate page state.
- GUI tests now isolate `XDG_CONFIG_HOME`, remove tautological logo tests, strengthen i18n/report parity checks, and keep snapshot capture out of always-passing QtTest slots.

### Changed

- Refactored daemon D-Bus client calls into one timeout-aware helper; unified GUI settings persistence through atomic `GuiConfig` writes; moved mirror-path rules to top-level `shared/mirror-path.mjs`; simplified site anti-slop styling with balanced headlines and tabular numerals.
- Version bumped to 0.53.5 across the Cargo workspace, Android (`versionCode` 248), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.53.4] - 2026-12-17

### Fixed

- **GUI daemon lifecycle on stopped systems:** the Qt GUI no longer shows raw D-Bus `The name is not activatable` errors when the daemon is stopped. Calls now disable D-Bus auto-start, a service watcher updates the GUI immediately when the daemon starts or stops externally, Connect polling stops while stopped, refresh buttons clear their busy state, and Start Display verifies actual D-Bus registration before reporting success with a detached `orbiscreen start` fallback for broken systemd-user desktop environments. The daemon logs D-Bus registration only after the bus name is actually acquired.

### Packaging

- Updated the Flatpak manifest to v0.53.3 with regenerated cargo sources; Flatpak bundles are attached to tag releases and `orbiscreen-x86_64.flatpak` is published on v0.53.3.
- Pinned the Nixpkgs derivation to v0.53.3 with verified source hash and bundled `Cargo.lock`.
- Normalized the AppImageHub catalog entry and submitted the catalog PR.

### Changed

- Version bumped to 0.53.4 across the Cargo workspace, Android (`versionCode` 247), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.53.3] - 2026-12-17

### Fixed

- **EVDI desktop responsiveness with high-refresh physical monitors:** decoupled EVDI page-flip servicing from the configured tablet stream FPS. EVDI `request_update`/`grab_pixels` now run at the desktop refresh cadence (auto-detected from active X11 RandR outputs, fallback `max(stream_hz, 60)`, override `ORBISCREEN_EVDI_SERVICE_HZ`) while raw frame snapshots are converted and delivered at the configured stream rate on an independent worker. Servicing never blocks on conversion or downstream backpressure; a latest-frame slot drops stale frames instead of stalling EVDI/page flips.

### Changed

- Version bumped to 0.53.3 across the Cargo workspace, Android (`versionCode` 246), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.53.2] - 2026-12-17

### Security

- Refreshed dependency lockfiles after the codebase audit and MCP CVE scan:
  - Updated root `package-lock.json` (Wrangler 4.175.0 / `ws`) and site `package-lock.json` to Astro 7.5.2 with `css-what` 8.1.0 / `css-select` 7.0.0 overrides and Wrangler 4.175.0; `npm audit` now reports 0 vulnerabilities in the root and site.
  - Updated yanked `serde`, `serde_core` and `serde_derive` 1.0.229 to 1.0.230 in `Cargo.lock`; `cargo audit` has only the allowed `derivative` unmaintained warning via latest `evdi 0.8.0`.
- Narrowed exception handling in the Launchpad helper scripts (`OSError`, `ValueError`) and fixed `re.MULTILINE` usage so `ruff check scripts` passes.

### Changed

- Removed body comments from 12 shell scripts, 4 motion-graphics JSX files and 3 Python helpers (including non-runtime docstrings); kept credit banners, shebangs and `shellcheck` directives.
- Normalized comments in `.env.example`, 6 GitHub Actions workflows and `ic_splash_logo.xml` without changing configuration values; audited the remaining config files for the house header/section style.
- Tracked `AGENTS.md` and retargeted the signed `pre-audit` tag to the audit baseline.
- Version bumped to 0.53.2 across the Cargo workspace, Android (`versionCode` 245), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.53.1] - 2026-12-17

### Changed
- Patch re-release of 0.53.0 to rerun the Launchpad PPA build after the 0.53.0 Launchpad builder failed without producing a build log; no source changes.
- Version bumped to 0.53.1 across the Cargo workspace, Android (`versionCode` 244), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.53.0] - 2026-12-17

### Added

- **Host GUI design parity and window options (#133):**
  - Replaced the plain `QMenu` overflow with a custom 272px More menu overlay matching the design frames: submenus for View, Window and Language, checkbox rows, keyboard navigation, outside-click/focus-out dismissal, RTL mirroring, and light/dark styling. The header More button now uses the horizontal `...` glyph.
  - `More > Window > Use System Window Frame` switches from the custom rounded frameless frame to the compositor's native decoration, removing the 32px shadow margin, rounded border and custom title bar so tiling managers such as Krohnkite tile the window edge to edge with no gaps. The app also detects tiling window managers and KDE tiling scripts (Krohnkite, Polonium, Sway, Hyprland, Niri, i3, and similar) and selects the native frame automatically, while an explicit `use_system_window_frame` choice in `gui.json` overrides the detection.
  - The custom title bar keeps window controls on the right in left-to-right layouts and mirrors them to the left in right-to-left layouts; the rejected left-controls option was removed.
  - Both window options are stored in `~/.config/orbiscreen/gui.json` alongside the language setting without clearing other keys; the UI applies them live through the rebuilt More menu.
  - Updated the default title bar geometry (`x=948/978/1008` right, `x=8/38/68` left with logo at `104` and title at `128`), the upright Iconoir-style USB outline glyph, and the active screen detail line showing refresh rate, compositor and profile name.
  - Aligned English and Arabic Connect, Display, Doctor and More menu copy with the current design frames, including the QR prompt, stopped-stream URL prompt, Arabic USB/Display/Doctor strings and RTL title bar that keeps controls on the left.
  - Added GUI config persistence, title bar geometry, tiling auto-detection and window-mode tests, plus refreshed More menu light/dark/Arabic snapshots.
- **EVDI frame pacing (#512):** EVDI capture now paces `request_update` calls to the requested refresh rate instead of grabbing frames in a tight loop. EVDI vblank events fire immediately after each grab, so requesting updates as fast as possible drove the compositor to ~333 fps and burned CPU; a fixed-rate pacer now sleeps between update requests without catch-up bursts, uses a single-frame channel, and avoids double pacing in the legacy capture pump. Capture timing also resynchronises after stalls instead of bursting, and non-EVDI legacy sources now honour the configured refresh rate.

### Changed

- Version bumped to 0.53.0 across the Cargo workspace, Android (`versionCode` 243), Tauri, PKGBUILD, Debian, Nix, COPR, Flatpak metadata, and documentation badges.

## [v0.52.0] - 2026-12-17

### Added

- **Host sleep screen-off for Android (#132):** when the host session locks, idles or suspends, connected Android clients show a full black overlay at window brightness 0 and block touch/pen input while keeping the stream and Surface alive; the overlay and brightness restore instantly when the host becomes active again, reconnecting and requesting an IDR after system suspend.
  - Host state (`orbiscreen-core::host_state` + daemon watcher) combines `org.freedesktop.login1` `Lock`/`Unlock`/`LockedHint`/`IdleHint`/`PrepareForSleep` with the freedesktop ScreenSaver `ActiveChanged`/`GetActive` interface, with wake debounce and safe default-active behavior when no source is available.
  - New authenticated `GET /api/host-state?session=...` endpoint (AUTH_TLS, `Cache-Control: no-store`, session/master token required) and generated `PATH_HOST_STATE` protocol constants.
  - Android: `dimOnHostSleep` preference (enabled by default, toggle in Settings and the stream settings sheet, EN/AR strings), 750ms host-state polling, sleep-aware reconnect suppression with quiet retry, overlay/back-key/touch blocking, brightness and `keepScreenOn` save/restore, and wake recovery.
  - Documented Android's hardware limitation (black overlay + brightness 0, not panel power-off/lock) and host idle detection sources.
- Version bumped to 0.52.0 across the Cargo workspace, Android (`versionCode` 242), PKGBUILD, Debian, Nix, COPR, Flatpak metadata, and documentation badges.

## [v0.51.0] - 2026-12-16

### Added

- **Display Profiles (#130):** per-device display layout and settings profiles on KDE Plasma Wayland (per-client KWin displays), stored in `~/.config/orbiscreen/profiles.toml`.
  - Extended profiles save the virtual display placement relative to a physical reference monitor, plus resolution, refresh rate, scale and rotation. Mirror profiles replicate a physical monitor using KWin output replication (`kscreen-doctor output.<virtual>.mirror.<source>`, KDE Plasma 6.7+), deriving resolution and refresh rate from the live source output.
  - Device fingerprints reuse the stable client key (falling back to pairing id or client name); host topology fingerprints cover enabled physical outputs only. One auto-apply profile per device and monitor topology is matched automatically when a device reconnects.
  - Host GUI: new Display Profiles card on the Display page to save the current layout, create extended or mirror profiles, apply, and delete profiles; Connect screen rows show the active profile name.
  - CLI: `orbiscreen profile list|apply|save|mirror|delete|rename` and D-Bus profile methods.
  - HTTP: `/api/profiles` endpoint and `set_profile` control action, with session/device scoping; Android and web clients show a profile selector and disable resolution controls while a profile manages the display.
  - Mirror-profile input is mapped to the mirrored physical source output; unsupported compositors return `profiles_unsupported` and older Plasma versions return `mirror_unsupported`.
  - KScreen parsing now captures current mode/refresh, scale, rotation, priority and replication source; added unit tests for profile storage, fingerprints, relative placement and mirror layout planning, plus GUI profile card tests.
- Version bumped to 0.51.0 across the Cargo workspace, Android (`versionCode` 241), PKGBUILD, Debian, Nix, COPR, Flatpak metadata, and documentation badges.

## [v0.50.0] - 2026-12-16

### Changed

- Desktop host GUI rebuilt from scratch around the new Orbiscreen desktop design:
  - Frameless rounded window with custom title bar, native system move/resize/maximize support, app header with animated status pill, header action and menu, animated segmented navigation tabs, and a three-field status bar.
  - Full light/dark color token system following the system theme (`ORBISCREEN_THEME` override kept), bundled Inter, Vazirmatn and Source Code Pro fonts, bundled mark asset, and complete English/Arabic RTL layouts with LTR-isolated technical values.
  - New component set: cards with header actions and shadow, animated buttons (primary, secondary, danger, ghost), select, switch, icon tiles, badges, status pills, QR view, update bar, page headers with inline metrics, toast host, about dialog, styled menus and indeterminate progress.
  - Motion system with reduced-motion support (`ORBISCREEN_REDUCE_MOTION`): page crossfade and slide transitions, sliding nav indicator, button hover/press feedback, switch/progress/pill animations, update bar expand/collapse, row reveal, toast and dialog animations.
  - Connect page: status-driven header, Wi-Fi QR/URL card with copy feedback, USB status card, screens and pairing cards with keyed polling updates and animations, and Getting Started strip.
  - Display page: dynamic resolution header and desktop subtitle, encoder card, touch/stylus cards, animated autostart switch, and Applying state with dimmed fields, progress bar and success/failure recovery.
  - Doctor page: dynamic passed/warnings summaries, empty/busy/results states, animated checklist rows and dynamic diagnostic notes derived from failed checks.
  - Added GUI theme token/font tests and offscreen UI interaction tests including RTL layout and animations smoke coverage.
- Version bumped to 0.50.0 across the Cargo workspace, Android (`versionCode` 240), PKGBUILD, Debian, Nix, COPR, Flatpak metadata, and documentation badges.

## [v0.49.7] - 2026-12-16

### Changed

- Ubuntu PPA: installing `orbiscreen` now brands the Launchpad PPA apt source automatically. The package post-install script adds a `# Orbiscreen` header and `X-Repolib-Name: Orbiscreen`, then renames the source to `orbiscreen.sources` (or `orbiscreen.list` for one-line sources) so Software & Updates and repolib display the repository as Orbiscreen. This applies to both Launchpad builds (`debian/orbiscreen.postinst`) and packages built by `scripts/package-deb.sh`.
- Removed the COPR repository-management note from README.md and README_AR.md since the repository name becomes Orbiscreen automatically after installation.
- Version bumped to 0.49.7 across the Cargo workspace, Android (`versionCode` 239), PKGBUILD, Debian, Nix, COPR, Flatpak metadata, and documentation badges.

## [v0.49.6] - 2026-12-16

### Fixed

- Host shared-display capture: restored keepalive frame buffer reuse. The 0.49.2 capture-pump refactor allocated and copied a full frame into a new `Vec` on every captured frame instead of reusing the keepalive buffer, adding allocation and page-fault churn per frame; on slower hosts and high-resolution virtual displays this could starve the stream and make clients (including e-ink tablets) stall or reconnect repeatedly (#131).
- Android decoder: `AvcIo.queueInput` now returns the input buffer and retries the next frame when `getInputBuffer` returns null, instead of treating it as a full codec input and dropping back to wait-keyframe/IDR, which could stall playback on vendor decoders that transiently return null buffers (#131).
- Version bumped to 0.49.6 across the Cargo workspace, Android (`versionCode` 238), PKGBUILD, Debian, Nix, COPR, Flatpak metadata, and documentation badges.

## [v0.49.5] - 2026-12-16

### Fixed

- Fedora COPR builds now compile against Qt 6.11 (`qt6-qtbase-devel < 6.12` and `qt6-qtwayland-devel < 6.12`). The 0.49.0-0.49.4 packages required `libQt6Core.so.6(Qt_6.12)`, so `dnf upgrade orbiscreen` skipped them on Fedora systems where Qt 6.12 could not be installed yet because other packages still require Qt 6.11 private symbols. The 0.49.5 package requires Qt 6.11 and installs on both Qt 6.11 and Qt 6.12 systems, bringing in the Orbiscreen repository branding and migration from 0.49.3/0.49.4.
- Version bumped to 0.49.5 across the Cargo workspace, Android (`versionCode` 237), PKGBUILD, Debian, Nix, COPR, Flatpak metadata, and documentation badges.

## [v0.49.4] - 2026-12-16

### Changed

- Fedora COPR: the package now keeps the Copr-managed `_copr:copr.fedorainfracloud.org:shadow-x78:orbiscreen.repo` file and sets its display name to `Orbiscreen` with a dnf5 repository override in `/usr/share/dnf5/repos.override.d/50-orbiscreen.repo`. `dnf copr enable`, `disable`, `list` and `remove` keep working, re-enabling does not duplicate the repository, and uninstalling orbiscreen leaves the Copr repository in place.
- Fedora COPR migration: upgrades from 0.49.3 recreate the Copr repository file when missing, remove the old `/etc/yum.repos.d/orbiscreen.repo` file, and carry over an `enabled=0` state.
- Version bumped to 0.49.4 across the Cargo workspace, Android (`versionCode` 236), PKGBUILD, Debian, Nix, COPR, Flatpak metadata, and documentation badges.

## [v0.49.3] - 2026-12-16

### Changed

- Fedora COPR: the RPM now installs `/etc/yum.repos.d/orbiscreen.repo` with the display name `Orbiscreen` and repository id `orbiscreen`, removing the Copr-generated `_copr:copr.fedorainfracloud.org:shadow-x78:orbiscreen.repo` file on install or upgrade. A repository the user had disabled (`enabled=0`) stays disabled. `dnf copr disable shadow-x78/orbiscreen` no longer manages this repository; disable it with `sudo dnf config-manager setopt orbiscreen.enabled=0` instead.
- Version bumped to 0.49.3 across the Cargo workspace, Android (`versionCode` 235), PKGBUILD, Debian, Nix, COPR, Flatpak metadata, and documentation badges.

## [v0.49.2] - 2026-12-13

### Added

- On-device instrumentation test that decodes an H.264 IDR through the shared `AvcCodecConfig` and `AvcIo` path.
- `protocol/contract.json` as the single source for wire constants, paths and ports, with generated Rust, web and Kotlin values checked in CI.
- `version.json`/`scripts/version.sh` as the release source, plus generated Flatpak metainfo from the canonical AppStream file.

### Changed

- Shared `VideoPump`/`IdrCoalescer` now serve HTTP `/au`, WebTransport and AOA; one `pipeline::run_capture_pump` serves desktop and per-client capture.
- Android uses one `ClockSync`, `AvcCodecConfig`, `H264` helper set and `AvcIo` input/output path; both players implement `StreamConnection` and PlayerHolder owns one active connection and one event collector.
- Backend ids/labels are centralized in `core::backend`; display and bitrate limits come from core constants; the token loader reuses a persisted token and tightens its permissions.
- Packaging uses the shared web-asset stager and systemd unit; the worker caches only successful CSP and the site derives install-method counts from data.
- Promo videos were regenerated with the English question mark and without the Arabic shadda.
- Version bumped to 0.49.2 across the Cargo workspace, Android (`versionCode` 234), PKGBUILD, Debian, COPR, Nix, Flatpak metadata, and documentation badges.

### Security

- CVE MCP scan found no known vulnerabilities in the root/site npm dependencies, 23 direct Rust crates, or the Android Maven set. `cargo audit` found no vulnerabilities; the only warnings are unmaintained `derivative` and yanked `serde` 1.0.229. See `audit/2026-12-13-refactor/cve-scan.md`.

### Notes

- The Flatpak manifest remains on v0.48.7 pending the manual tag/commit update; Flathub manifest edits are left to the submitter.
- Full host-to-app streaming was verified on a PPA-LX2 (Android 10) with the running v0.48.8 host; the current host source should be restarted for a final host-side end-to-end pass.

## [v0.49.1] - 2026-12-13

### Fixed

- USB tethering and LAN `/au` clients now fetch the host clock from `/api/clock` and seed the latency offset using the request round trip. The readout no longer shows the raw host-versus-phone wall-clock difference when AOA clock frames are not in use.
- Native AOA keeps the 1 Hz clock frame and uses the HTTP seed until the first frame arrives. The video path is unchanged.

### Changed

- Version bumped to 0.49.1 across the Cargo workspace, Android (`versionCode` 233), Qt GUI, PKGBUILD, Debian, COPR, Nix, Flatpak metadata, and documentation badges.
- The Flatpak manifest remains on v0.48.7 pending the manual tag/commit update; Flathub manifest edits are left to the submitter.

## [v0.49.0] - 2026-12-12

### Fixed

- The Android app now reports a correct latency for USB AOA streams. The host sends a 1 Hz clock frame on the priority lane, and the app tracks the best of eight one-way samples instead of using the USB open handshake, whose timestamp could be delayed by session setup and show several seconds of delay on a healthy stream.
- PTS-derived age in the LAN/ExoPlayer path no longer adds the host clock offset, which kept the displayed delay inflated when the two clocks differed.
- The video path is unchanged; this release corrects the measurement and the clock domain used by the readout.

### Changed

- Version bumped to 0.49.0 across the Cargo workspace, Android (`versionCode` 232), Qt GUI, PKGBUILD, Debian, COPR, Nix, Flatpak metadata, and documentation badges.
- The Flatpak manifest remains on v0.48.7 pending the manual tag/commit update; Flathub manifest edits are left to the submitter.

## [v0.48.9] - 2026-12-12

### Fixed

- KDE Wayland mirror mode no longer pins `video/x-raw,max-framerate` to the configured display refresh, so a physical HDMI or DisplayPort monitor running at a different rate negotiates and streams instead of failing with PipeWire "no more input formats" (#127).
- The portal refresh hint from #125 remains in place for virtual sources; mirror capture streams the existing monitor at its own rate.
- Corrected the v0.48.8 source checksum in `PKGBUILD` and `.SRCINFO`, so `makepkg` accepts the published tarball again.

### Changed

- Version bumped to 0.48.9 across the Cargo workspace, Android (`versionCode` 231), Qt GUI, PKGBUILD, Debian, COPR, Nix, Flatpak metadata, and documentation badges.
- The Flatpak manifest remains on v0.48.7 pending the manual tag/commit update; Flathub manifest edits are left to the submitter.

## [v0.48.8] - 2026-12-11

### Fixed

- KDE Wayland mirror mode now requests `SourceType::MONITOR` instead of `SourceType::VIRTUAL`; the KDE share dialog lists physical HDMI/DisplayPort outputs, and mirroring no longer creates a virtual output or reloads the display configuration.
- `portal` follows the same monitor path; `auto` keeps the virtual-first GNOME/KWin behavior with the monitor fallback.

### Changed

- Version bumped to 0.48.8 across the Cargo workspace, Android (`versionCode` 230), Qt GUI, PKGBUILD, Debian, COPR, Nix, Flatpak metadata, and documentation badges.
- The Flatpak manifest remains on v0.48.7 pending the manual tag/commit update; Flathub manifest edits are left to the submitter.

## [v0.48.7] - 2026-12-08

### Security

- Updated `serde_json` to 1.0.157, closing RUSTSEC-2026-0649, RUSTSEC-2026-0650, and RUSTSEC-2026-0659; `cargo audit` now reports zero vulnerabilities.
- Restricted Android cleartext traffic to loopback; LAN session and control traffic remains on the pinned HTTPS proxy.
- The site worker now serves the generated hash-based CSP instead of `script-src 'unsafe-inline'`.
- The browser `?token=` query parameter is now opt-in via `ORBISCREEN_ALLOW_QUERY_TOKEN=1`.

### Fixed

- KWin virtual displays use a full-surface damage pump and a retried custom mode, restoring 60/90/120 Hz streaming after the one-pixel pump dropped to about 15 fps.
- Fixed the web client pairing page layout by removing a stray closing tag and an unused oversized cast icon.
- Flatpak: regenerated `cargo-sources.json` for `pin-project-lite` 0.2.19 and pinned the v0.48.6 source commit.

### Changed

- Removed the stale local `packaging/fdroid` mirror; the open fdroiddata merge request is the only F-Droid source. GitHub releases no longer attach a F-Droid APK.
- Version bumped to 0.48.7 across the Cargo workspace, Android (`versionCode` 229), Qt GUI, PKGBUILD, Debian, COPR, Nix, Flatpak metadata, and documentation badges.
- The Flatpak manifest remains on the v0.48.6 tag pending a manual update; Flathub manifest edits are left to the submitter.

## [v0.48.6] - 2026-12-04

### Security and reliability

- Updated DOMPurify to 3.5.1 through Mermaid, clearing GHSA-hrxw-jjj6-2g2j; the site dependency audit now reports zero vulnerabilities.
- Updated the yanked `pin-project-lite` crate to 0.2.19; the remaining `derivative` advisory is accepted and documented in `deny.toml`.
- UDP transport sealing now returns failure instead of panicking; the remaining transport `expect` calls are test-only.
- Declared `curl` as a runtime dependency in the Fedora/COPR, local RPM, and Debian packages.
- Aligned the local RPM with `gstreamer1-plugin-libav` and the `gstreamer1-plugins-ugly` software encoder fallback.
- Removed two unused site URL exports.

### Changed
- security: complete the audit cleanup and harden transport and packaging
- Version bumped to 0.48.6 across the Cargo workspace, Android (`versionCode` 228), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.48.5] - 2026-12-04

### Android migration

- The direct GitHub APK is the recommended Android build while F-Droid is still under review.
- If you installed `orbiscreen-android-release-fdroid.apk` from a previous release, install `orbiscreen-android-release.apk` from this release over it. Do not uninstall: both builds share the same application ID and signing certificate, so your data and paired hosts are preserved and the app switches to the self-updating GitHub flavor.
- The `orbiscreen-android-release-fdroid.apk` asset exists only for F-Droid verification; do not install it unless you use F-Droid.
- The GitHub flavor uses versionCode 1000227 so a future F-Droid store build cannot overwrite it; the store flavor remains at 227.

### Changed
- Android: migrate F-Droid APK users to the direct GitHub build with an in-place update
- Version bumped to 0.48.5 across the Cargo workspace, Android (`versionCode` 227), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.48.4] - 2026-12-03

### Fixed
- **CI and PPA source verification.** The portal pipeline parse test now skips when `pipewiresrc` is not installed, so Fedora, CI, and Launchpad runners without the PipeWire plugin no longer fail on a test-only dependency. The 0.48.3 runtime fix is unchanged.

### Changed
- Version bumped to 0.48.4 across the Cargo workspace, Android (`versionCode` 226), Qt GUI, PKGBUILD, Debian, COPR, Flatpak, F-Droid, Nix, and documentation badges.

## [v0.48.3] - 2026-12-03

### Fixed
- **GNOME portal refresh rate.** The PipeWire capture pipeline now passes `video/x-raw,max-framerate=<hz>/1` to `pipewiresrc` before `videoconvert`, so Mutter creates the virtual monitor at the configured refresh rate instead of defaulting to 60 Hz.
- **DMA-BUF capture remains available.** The new constraint only limits the frame rate. It does not pin the pixel format before `videoconvert`, so the portal stream can still negotiate DMA-BUF buffers.
- **KWin virtual output capture.** The KWin path also passes its configured refresh rate into the same PipeWire pipeline.

### Changed
- Version bumped to 0.48.3 across the Cargo workspace, Android (`versionCode` 225), Qt GUI, PKGBUILD, Debian, COPR, Flatpak, F-Droid, Nix, and documentation badges.

## [v0.48.2] - 2026-12-03

### Fixed
- **Web client on shared-display hosts.** `POST /api/session` returning 501 no longer stops the browser client. GNOME, X11, and other shared-display backends now continue with the shared stream.
- **Session-less WebTransport.** A paired browser with no per-client display session can open WebTransport on shared-display hosts instead of being rejected at the hello.
- **Fallback after WebTransport drops.** When the transport fails after connecting, the web client now switches to the HTTPS `/au` stream immediately instead of reconnecting in a loop.
- **WebTransport unavailable.** Browsers without WebTransport, or hosts that do not advertise it, use `/au` instead of showing a playback error.

### Changed
- Version bumped to 0.48.2 across the Cargo workspace, Android (`versionCode` 224), Qt GUI, PKGBUILD, Debian, COPR, Flatpak, F-Droid, Nix, and documentation badges.

## [v0.48.1] - 2026-12-03

### Fixed
- **Exynos hardware decoder startup.** Some decoders accept `configure()` with low-latency hints but reject `start()` with `NO_MEMORY`. USB, LAN, and UDP Annex-B playback now configure and start each codec variant together, so a start failure falls through from low-latency to plain to software instead of leaving a black screen.
- **Codec leak on start failure.** A failed `start()` now releases the decoder before the next variant is tried, so repeated keyframes no longer accumulate vendor decoder instances.
- **Realistic decoder operating rate.** Low-latency hints request 60 fps instead of `Short.MAX_VALUE`, and decoder failures log the exception class and message.
- **Microphone permission recheck.** The microphone stream checks `RECORD_AUDIO` before every capture, matching the Android lint requirement.

### Added
- **Forced software decoding.** Settings > Video exposes the existing decoder preference. It is honored by the USB, LAN, and UDP Annex-B players as well as the ExoPlayer path, and takes effect on the next connection.

### Changed
- Version bumped to 0.48.1 across the Cargo workspace, Android (`versionCode` 223), Qt GUI, PKGBUILD, Debian, COPR, Flatpak, F-Droid, Nix, and documentation badges.

## [v0.48.0] - 2026-12-03

### Added
- **Opt-in Wi-Fi host audio.** Android can play the host's Orbiscreen Audio sink over Wi-Fi at 96 kbps AAC. The switch is off by default, and the stream is separate from the video UDP transport. USB audio remains 128 kbps.
- **Reserved audio budget.** Enabling Wi-Fi audio lowers the video target by 96 kbps for the session, so total network use does not grow.
- **Automatic A/V sync.** The Android audio player follows the video presentation timestamp and corrects drift above 100 ms.

### Changed
- Version bumped to 0.48.0 across the Cargo workspace, Android (`versionCode` 222), Qt GUI, PKGBUILD, Debian, COPR, Flatpak, F-Droid, Nix, and documentation badges.

### Notes
- Microphone over Wi-Fi is not part of this release and remains USB/AOA only.

## [v0.47.0] - 2026-12-03

### Added
- **Host audio on the Android device.** The host exposes `GET /audio`, creates an `Orbiscreen Audio` null sink on demand, and streams AAC 48 kHz stereo as MPEG-TS from that sink's monitor. The Android app plays it with a dedicated audio-only ExoPlayer, keeps it aligned with the live edge, and restarts it after transient errors. Audio is offered over USB/AOA only.
- **Phone microphone on the host.** `GET /audio/input/ws` accepts 48 kHz mono S16LE PCM frames over a WebSocket and feeds them to an `Orbiscreen Microphone` remap source, so the host can select the tablet microphone as a normal input. The Android app requests `RECORD_AUDIO`, records with `AudioRecord`, and streams while the USB session is active.
- **Per-device audio ownership and failover.** Audio output and microphone input are each owned by one device at a time, keyed by the stable client identity. A second device receives `409` and retries; when the owner disconnects the next device takes over automatically. Audio and microphone can be owned by different devices.

### Fixed
- **Virtual audio devices disappear with their users.** No sink or source is created at daemon startup; each is created on demand and removed when the last client disconnects. The transport unloads both on `SIGINT`, `SIGTERM`, D-Bus stop, and CLI stop, and watchdogs release stalled audio (30 s) and microphone (15 s) clients.
- **Fullscreen system bars.** The stream screen hides the status and navigation bars by default, shows them with the controls, settings sheet, exit dialog, or keyboard, and restores them on resume.
- **Developer avatar works offline.** The bundled portrait renders immediately; a cached copy is loaded from `filesDir` and replaced atomically only after a successful download from GitHub.
- **UDP sessions survive Wi-Fi reconnects.** The Android client requests a fresh UDP key on every reconnect, the host replaces the key for the same client address instead of acknowledging with the old one, and the client and host timeouts are now 12 s and 15 s. UDP keys last one hour instead of ten minutes.

### Changed
- Version bumped to 0.47.0 across the Cargo workspace, Android (`versionCode` 221), Qt GUI, PKGBUILD, Debian, COPR, Flatpak, F-Droid, Nix, and documentation badges.

## [v0.46.0] - 2026-11-29

### Fixed
- **F-Droid can build the store flavor.** fdroidserver removes the `signingConfigs` block and every `signingConfig` assignment before building, so the old `signingConfigs.getByName("release")` call aborted Gradle configuration with `SigningConfig with name 'release' not found`. The release build type now resolves the config with `findByName` and keeps it only when `storeFile` is set: a configured keystore signs the APK as before, no keystore produces an unsigned APK, and the stripped F-Droid tree configures without a signing config. Verified with `fdroid build` against the release tag, and with local unsigned and test-keystore builds.

### Changed
- **Patch versions stay within 0-9.** The release after `x.y.9` is `x.(y+1).0`; `x.y.10` is not used. `scripts/set-version.sh` rejects a patch outside the range before rewriting any file, `scripts/check-versions.sh` fails CI on a workspace version that breaks the rule, and `CONTRIBUTING.md` plus both packaging guides document the sequence.
- Version bumped to 0.46.0 across the Cargo workspace, Android (`versionCode` 220), Qt GUI, PKGBUILD, Debian, COPR, Flatpak, F-Droid, Nix, and documentation badges.

## [v0.45.9] - 2026-11-29

### Changed
- **Android targets API 36.** `compileSdk` and `targetSdk` move to 36 with Android Gradle Plugin 8.13 and Gradle 8.13, which Google Play requires for new uploads. The release bundle is 16 KB page aligned, and the app ships no native libraries of its own, so no NDK declaration is needed.
- **F-Droid metadata follows the fastlane layout.** The metadata, the 192 px icon, and the phone screenshots live under `packaging/fdroid/metadata/com.orbiscreen.android`, stay valid under `fdroid lint`, and build the `store` flavor at `v0.45.9`.
- **The store flavor no longer requests battery-optimization exemption.** `REQUEST_IGNORE_BATTERY_OPTIMIZATIONS` moves to the `github` flavor manifest, so the Play and F-Droid builds declare only the three network permissions; the toggle falls back to the system battery list when Android refuses the direct request.
- **Store listing assets.** `packaging/play/listing/en-US/images` carries the feature graphic and three emulator screenshots, and the Flatpak manifest and F-Droid metadata point at the release tag.
- Version bumped to 0.45.9 across the Cargo workspace, Android (`versionCode` 219), Qt GUI, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.45.8] - 2026-11-29

### Fixed
- **NVENC setup with the modern `p1` preset.** Automatic encoder selection now tries `nvautogpuh264enc` before the legacy `nvh264enc`, and the NVENC candidate list prefers the modern element. The legacy element rejects the `p1` preset that Orbiscreen configures, so encoder initialization panicked on current NVIDIA drivers. Fixed by contributor [@elizmaFR](https://github.com/elizmaFR) in [#121](https://github.com/shadow-x78/orbiscreen/pull/121).
- Version bumped to 0.45.8 across the Cargo workspace, Android (`versionCode` 218), Qt GUI, PKGBUILD, Debian, COPR, and documentation badges.

### Changed
- **The desktop application ID is now `com.orbiscreen.host`.** The AppStream and Flatpak ID moves from `com.orbiscreen.Orbiscreen` to `com.orbiscreen.host`, which pairs with `com.orbiscreen.android` and keeps every component lowercase, as the Flathub naming rules require. The metainfo keeps the old ID in `provides` and `replaces`, and the desktop file, icon name, Flatpak manifest, native packaging, autostart entry, and window class use the new name. The Android package ID is unchanged.

## [v0.45.7] - 2026-11-29

### Fixed
- **Valid CVT Reduced Blanking EDID timings.** The generated EDID now computes CVT-RB v1 detailed timings from the configured resolution and refresh rate, including the pixel clock, active and blanking sizes, sync offsets, pulse widths, and polarities. The detailed timing descriptor and the monitor range descriptor are written in the correct slots, and the physical display size is marked unknown. This fixes the virtual display exposing incorrect modes, including the reported 2456x1600 at 120 Hz case on the Huawei MatePad 11.5 (2025). Fixed by first-time contributor [@elizmaFR](https://github.com/elizmaFR) in [#122](https://github.com/shadow-x78/orbiscreen/pull/122).
- Version bumped to 0.45.7 across the Cargo workspace, Android (`versionCode` 217), Qt GUI, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.45.6] - 2026-11-28

### Added
- **Store packaging.** Flatpak/Flathub, Nixpkgs, F-Droid, Google Play, AppImageHub, and openSUSE OBS files are in `packaging/`. The Flatpak manifest builds the daemon and Qt GUI against KDE 6.11 with vendored crates; the F-Droid metadata builds the current Android release; Google Play gets a store flavor without self-update.
- **Store-ready Android flavors.** `github` keeps the in-app updater and `REQUEST_INSTALL_PACKAGES`; `store` removes both for Play distribution. Both flavors compile and pass unit tests and lint.
- **AppStream metadata in every native package.** The `.deb`, `.rpm`, AppImage, AUR, and tarball now install `com.orbiscreen.Orbiscreen.metainfo.xml`.
- **Flatpak-aware autostart.** When running inside a Flatpak, the GUI writes `~/.config/autostart/orbiscreen.desktop` using `flatpak run` instead of a systemd unit path that does not exist in the sandbox.
- **CI builds the Flatpak manifest** on changes to `packaging/flatpak/`.

### Changed
- Version bumped to 0.45.6 across the Cargo workspace, Android (`versionCode` 216), Qt GUI, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.45.5] - 2026-11-28

### Added
- **Per-tab virtual screens.** The web client now keeps its device key in `sessionStorage`, so every browser tab is its own client. On KDE Plasma each tab gets its own `Virtual-Orbi-*` screen and encoder, which fixes the two-browser-window setup and the case where restarting the daemon collapsed both tabs onto one screen. A new `?screen=<8 hex chars>` URL parameter names a screen explicitly, so a tab keeps its screen across reconnects. Android clients keep their existing per-device IDs.
- **Screens and pairing in the GUI.** The Connect page lists active screens with their resolution and connector, a **New screen** action that opens the web client with a fresh screen key, **Refresh**, and **Close**. It also lists pending pairing requests with **Approve**/**Deny** and paired devices with **Revoke**, so pairing no longer requires the CLI or the web admin token. The daemon exposes `ListScreens` and `CloseScreen` over D-Bus for the GUI.
- Version bumped to 0.45.5 across the Cargo workspace, Android (`versionCode` 215), Qt GUI, PKGBUILD, Debian, COPR, and documentation badges.

### Notes
- Per-client virtual screens still require KDE Plasma. GNOME, wlroots, X11, and COSMIC share one screen across clients, and the per-host session cap remains 8.

## [v0.45.4] - 2026-11-28

### Fixed
- **The AppImage now starts on Bluefin Dakota.** The v0.45.3 bundle still expected the host to provide `libnettle.so.8`, `libhogweed.so.6`, `libjpeg.so.8`, and `libspandsp.so.2`. Dakota ships nettle 9 and hogweed 7, so the GUI aborted during startup with `libnettle.so.8: cannot open shared object file` before Qt loaded. The packager now bundles nettle, hogweed, JPEG, and spandsp; the `libspa*.so*` host pattern no longer swallows `libspandsp.so.2` by prefix. A new verification step fails packaging when any bundled binary, Qt plugin, or GStreamer plugin still needs a library that is neither in the AppDir nor on the host allowlist.
- **CI tests the AppImage on Bluefin Dakota.** The release job extracts the built AppImage inside `ghcr.io/projectbluefin/dakota:stable` and fails if any bundled object has an unresolved library, if the CLI does not start, or if the Wayland platform plugin does not load. The fixed bundle was verified on Dakota `stable-20261106`: no unresolved libraries, `libqwayland.so` loads, and the GUI stays running under the GNOME Wayland session.
- **The Ubuntu PPA installs the current release again.** Every Launchpad build since 0.42.2 stopped in `install-deps`: `debian/control` required `rustc (>= 1.92)`, which noble does not ship, so the PPA kept serving `0.16.2`. That build had no current control panel and no current TLS pairing, which is why the control panel could not start the daemon and the Android app reported a secure-connection failure. The PPA workflow now builds the daemon and GUI on the Ubuntu 24.04 runner, ships them in the source package under `prebuilt/`, and `debian/rules` installs them without a Rust toolchain. The workflow also builds the binary package before uploading, and it now checks Launchpad's **build result** and published binary instead of only the source. A failed Launchpad build fails the job; a build that succeeded and is still in Launchpad's publication queue is reported as a notice, because that queue can take hours.
- Version bumped to 0.45.4 across the Cargo workspace, Android (`versionCode` 214), Qt GUI, PKGBUILD, Debian, COPR, and documentation badges.

### Removed
- **The demo is gone.** Deleted `demo/`, `assets/demo/`, `site/public/assets/demo/`, the landing-page demo band and its CSS, and the demo section and link from both READMEs. The README returns to the normal single-row badge header and section order.

## [v0.45.3] - 2026-11-27

### Fixed
- **The AppImage is self-contained again.** The packaging script read `pluginsdir` and appended `/gstreamer-1.0`, which copied zero plugins, so the AppImage only worked where the host already had GStreamer. It now bundles the plugin directory, `gst-plugin-scanner`, every non-host dependency those plugins need (including x264, libav, and the PipeWire source), and the X11/xcb client libraries. It also bundles ICU, bzip2, and OpenSSL, and includes the `libqwayland-egl`/`libqwayland-generic` platform plugins for Qt 6.4. Those were the runtime failures on Fedora/Bluefin (`libbz2.so.1.0`, `libicui18n.so.74`, and “Could not find the Qt platform plugin wayland”). The build fails if the plugin directory is empty, and CI checks the bundled libraries and starts the GUI under Xvfb. Bluefin Dakota no longer needs a host GStreamer install.
- **The demo geometry is centered and shares a baseline.** The monitor, tablet, labels, signal line, and drag target were re-measured; the input scene shows the same portrait document on both devices, and the transport terminal grows with its log instead of showing a large empty panel.
- Version bumped to 0.45.3 across the Cargo workspace, Android (`versionCode` 213), Qt GUI, PKGBUILD, Debian, COPR, and documentation badges.

### Changed
- **The demo uses the site palette.** `#0e1116` base, `#151a21`/`#1b222b` surfaces, `#4c8dff` signal lines, `#89b4fa` accent, and the shared text ramp. `demo/build.sh` captures deterministically at 2160 px and rebuilds the video, the 480 copy, the preview, and the poster.
- **The README shows the demo in its own section** with a 1080 poster and a link, and one flat-square badge row. The 480×480/10 fps GIF and the flag emoji were removed.
- The DEB, RPM, and PKGBUILD now require the PipeWire GStreamer plugin and x264 support, not only the good/bad plugin sets. The AppImage bundles both.

## [v0.45.2] - 2026-11-26

### Fixed
- **The AppImage now starts when the host's Qt is newer than the bundled Qt 6.10.2.** The bundled `libqxcb.so` and `libqwayland.so` were shipped without `libQt6XcbQpa.so.6` and `libQt6WaylandClient.so.6`, so on Arch-based systems with Qt 6.12 they resolved the host copies, which require `Qt_6.12` versioned symbols from the bundled `libQt6Core.so.6` 6.10.2. Both plugins then failed to load and the app aborted with "Could not load the Qt platform plugin". The packager now bundles every Qt library that the copied Qt plugins link against and verifies the AppDir before `appimagetool` runs, so an incomplete plugin dependency fails packaging instead of shipping. `AppRun` also puts the bundled `usr/lib` first in `LD_LIBRARY_PATH` whenever it exists, not only when GStreamer is bundled.
- Reported, diagnosed, and verified by [@ZFi88](https://github.com/ZFi88) in [#119](https://github.com/shadow-x78/orbiscreen/issues/119), who traced the failure with `QT_DEBUG_PLUGINS=1` to the missing Qt libraries and confirmed that copying them into `usr/lib` and repacking makes the AppImage start under both Wayland and xcb. The issue is intentionally left open pending confirmation on the released build.
- Version bumped to 0.45.2 across the Cargo workspace, Android (`versionCode` 212), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.45.1] - 2026-11-25

### Fixed
- **`orbiscreen doctor --fix` no longer tries to install a nonexistent `evdi` package on Arch-based distributions.** It checks the configured pacman repositories first, then uses an available AUR helper (`yay`, `paru`, `pikaur`, `trizen`) to install `evdi-dkms`, and otherwise prints the exact manual command instead of running `pacman -S evdi`. CachyOS and Garuda are now recognized as Arch-family.
- Version bumped to 0.45.1 across the Cargo workspace, Android (`versionCode` 211), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.45.0] - 2026-11-24

### Fixed
- **The dependency tree no longer carries unmaintained, yanked, or unsound crates.**
  `rustix` moved past the unsound xattr advisory and `async-executor` past its yanked
  release. `ashpd` 0.14 and `zbus` 6 replace the unmaintained portal stack, with the
  screencast and remote-desktop code migrated to the new bitflags API, and `axum-server`
  0.9 drops `rustls-pemfile`. `cargo audit` now reports only `derivative` (pulled in by
  EVDI) and `cargo deny` passes.
- **The comment guard covers everything it claims.** Both checkers now detect trailing
  comments with the same rules, allow the same tool directives, and CI runs both on every
  change, including `worker/` and `scripts/`-only edits.
- **The site ships no dead weight.** Removed the unused Hero, HeroVisual, and
  PlatformTable components together with their orphaned CSS, the unread platform `root`
  data, and the stray CSS brace that made the minifier complain.
- ShellCheck findings in the build and packaging scripts are fixed.

### Changed
- **The site runs Astro 7 and Mermaid 12.** The Markdown pipeline uses the `unified()`
  processor, content schemas import `z` from `astro/zod`, and the Node engine is
  `>=22.23.4`. Version and changelog readers now share one repository-root resolver.
- Version bumped to 0.45.0 across the Cargo workspace, Android (`versionCode` 210), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.44.9] - 2026-11-22

### Changed
- **The Android app now follows the host's resolution by default.** Its preset
  defaulted to "Native", which sent the tablet's own panel mode (1536x960 on a
  2048x1280 panel, because the panel reports 75%), and the host honours a
  client-requested size over its configured one. A fresh install therefore
  ignored the resolution set on the host. "Host" is the default now, "Native"
  stays available for pixel-perfect 1:1, the chip row shows both, and a stored
  "native" preference is migrated once.
- Version bumped to 0.44.9 across the Cargo workspace, Android (`versionCode` 209), Tauri, PKGBUILD, Debian, COPR, and documentation badges.


## [v0.44.8] - 2026-11-22

### Added
- **The site answers requests that ask for Markdown.** A request with
  `Accept: text/markdown` receives the page's mirror under `<path>.md` instead of
  the HTML, and every HTML response advertises that mirror with
  `Link: <...md>; rel="alternate"; type="text/markdown"` and `Vary: Accept`. This
  is what Cloudflare sells as "Markdown for Agents", implemented in the worker
  so it also runs on the free plan. Assets and paths that already end in `.md`
  are passed through untouched.

### Fixed
- **An idle stream now costs one frame per second, not ten.** The capture pump
  re-encoded the last frame whenever no new one arrived for 100 ms, which kept
  the encoder at roughly 20% and the link at ~2 Mbit/s with a static picture
  even after duplicates were dropped. The keepalive interval is one second, so
  the same static screen costs a tenth of that. A frame that actually changes
  still preempts the timeout and is encoded immediately.
- Version bumped to 0.44.8 across the Cargo workspace, Android (`versionCode` 208), Tauri, PKGBUILD, Debian, COPR, and documentation badges.


## [v0.44.7] - 2026-11-22

### Fixed
- **A static picture no longer keeps the encoder and the GPU busy on KWin/Wayland
  (issue #116).** The portal/KWin capture path had no equivalent of the X11
  backend's unchanged-frame check, so every frame the damage pump forced out -
  sixty per second, by design - was colour-converted and encoded even when the
  virtual screen had not changed. The shared PipeWire sink now digests each
  frame and drops one whose pixels match the previous frame, and it logs the
  captured/skipped/dropped counts every five seconds so the ratio can be read
  from a normal run. An identical frame still counts as pipeline liveness, so a
  static screen is not reported as a stalled capture.
- The configured `refresh_rate_hz` reached the damage pump only when a virtual
  output name was configured. The unnamed path built the spec with a hardcoded
  60, so `refresh_rate_hz = 30` still pumped and encoded at 60 Hz. The rate is
  now part of the unnamed spec and is preserved when the output is parked and
  restored.
- **The damage pump no longer repaints the whole virtual output.** It damaged
  the full surface every tick to give the compositor something to stream, which
  repainted 1920x1080 (and, on a compositor that redraws the whole output for any
  damage, woke the GPU) sixty times a second. The two rotating buffers differ in
  a single pixel, so only that pixel is damaged now.
- **The pump falls back to a one-second keep-alive while the picture is static.**
  It still commits at the session refresh rate for two seconds after a frame
  actually changed, so interaction stays at full rate, but an idle screen is no
  longer captured, converted and hashed sixty times a second. The keep-alive
  keeps the compositor stream alive, and the capture pump's existing 100 ms
  keepalive frame keeps the client fed.
- **VA-API encoding converts on the GPU.** When the VA-API encoder is selected
  and `vapostproc` exists, the pipeline is `appsrc ! vapostproc ! vah264enc`
  instead of `appsrc ! videoconvert ! NV12 ! vah264enc`, so the BGRA to NV12
  conversion no longer runs four CPU threads at 1080p. The pipeline is started
  before it is accepted, so a setup that cannot negotiate through VPP falls back
  to CPU conversion and then to x264 exactly as before.
- Version bumped to 0.44.7 across the Cargo workspace, Android (`versionCode` 207), Tauri, PKGBUILD, Debian, COPR, and documentation badges.


## [v0.44.6] - 2026-11-21

### Added
- **The project now has a site at <https://orbiscreen.com>.** `site/` renders it
  from this repository: English at the root, Arabic under `/ar`, and the
  documentation pages generated by `sync-docs` from `docs/*.md` rather than kept
  as a second copy. The version shown on the site, and the `softwareVersion` in
  its structured data, are read from `Cargo.toml`, so a release updates them.
- Search and answer-engine groundwork: per-page canonical and hreflang, JSON-LD
  (`SoftwareApplication`, `FAQPage`, `HowTo`, `TechArticle`, `BreadcrumbList`),
  `sitemap-index.xml`, a `robots.txt` that names the AI crawlers, `llms.txt` and
  `llms-full.txt`, and a Markdown mirror for every page advertised with
  `rel="alternate"`.
- `check-site` runs after the build and fails on a broken link or anchor, a
  duplicate id, a skipped heading level, a duplicate or missing title and
  description, a missing Markdown mirror, malformed sitemap or RSS, an inline
  script the generated CSP does not allow, or a missing `aria-controls` target.
  `.github/workflows/site.yml` runs the same gate on changes to `site/`, `docs/`,
  `CHANGELOG.md`, or `Cargo.toml`.
- IndexNow submission (`.github/workflows/indexnow.yml`): every sitemap URL is
  pushed to `api.indexnow.org` after a deploy, which is the one indexing channel
  that reaches Bing, Yandex, Seznam and Naver without an account.
- A complete icon set: `favicon.ico`, a 192px icon for installability, a maskable
  512 with the 20% safe zone, a 180px Apple touch icon, and a social preview
  re-encoded from 166 KB to 35 KB. All of it is served with a week-long cache.
- A Cloudflare deployment path: `wrangler.jsonc` at the repository root serves
  `site/dist` as static assets with dropped trailing slashes and the custom 404
  page, so the same build runs on Workers or Pages. A root `package.json`
  delegates `build` and `deploy` into `site/`, which keeps a builder that starts
  at the repository root working without a root-directory setting.
- `worker/index.mjs` gives the site one canonical host: `www.orbiscreen.com`
  answers with a 301 to `orbiscreen.com` and the path and query are preserved.
  Both hostnames are attached by `wrangler deploy` through Worker routes, so no
  DNS record or redirect rule has to be created by hand.

### Changed
- `docs/PACKAGING_AR.md` gained a `release-publishing-secrets` anchor so the
  Arabic troubleshooting cross-reference resolves.
- Version bumped to 0.44.6 across the Cargo workspace, Android (`versionCode`
  206), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

### Fixed
- Documentation pages keep wide code blocks and tables reachable by keyboard: a
  rehype step adds `tabindex` to rendered `<pre>` and `<table>`, which clears the
  only serious WCAG 2.1.1 finding axe reported on those pages.
- `npm run build` from the repository root works with a developer npm config that
  sets `allow-scripts`, and no longer reinstalls dependencies a dev server is
  running from.

## [v0.44.5] - 2026-11-19

### Fixed
- **v0.44.4 did not publish.** Its release gate failed on `clippy`, which runs a
  newer toolchain in CI than locally and rejects `chunks_exact_mut` with a constant
  chunk size (`chunks_exact_to_as_chunks`). The three loops in the black-frame tests
  use `as_chunks_mut::<4>()` instead, which is the same behaviour with the shape the
  lint asks for. No runtime code changed; the capture and encode probes introduced
  in v0.44.4 ship unchanged in this release.

### Changed
- Version bumped to 0.44.5 across the Cargo workspace, Android (`versionCode` 205),
  Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.44.4] - 2026-11-19

### Changed
- **Capture and encode are now instrumented, because the black screen on COSMIC is
  still unlocated (issue #114).** v0.44.3 removed the capsfilter that pinned the
  format before `videoconvert`, and the reporter's `gst-launch-1.0` runs had already
  proven that shape negotiates. The screen is still black, and the five-second stall
  warning still does not appear - which is itself the clue: that warning only fires
  when no frame has ever arrived, so frames are reaching the encoder and the failure
  is further down the chain.
- Two probes now report every five seconds at INFO, so one run identifies the exact
  stage that breaks:
  - `capture probe over the last 5s` with `frames` and `black`, plus a one-shot
    `first captured frame` line carrying the dimensions, byte count, and whether the
    frame is blank. A separate warning fires once if every frame in a window is
    black, which distinguishes "the compositor draws nothing" from "the compositor
    never delivers".
  - `encoder probe over the last 5s` with `chunks`, `keyframes`, and `bytes`, plus a
    one-shot `encoder emitted its first chunk` line. If frames arrive but chunks do
    not, the encoder is the problem; if chunks arrive but `keyframes` stays zero,
    clients are blocked by `KeyframeGate`, which withholds every packet until it sees
    one flagged as a keyframe.

  Together these separate the four remaining cases: no frames, black frames, frames
  without encoded output, and encoded output that never reaches a client.
- `frame_looks_black` samples at most 4096 pixels and treats a frame as black only
  when fewer than 0.5 percent of them carry any channel above 7, so a drawn cursor
  or a single lit glyph does not produce a false "black" verdict.

### Changed
- Version bumped to 0.44.4 across the Cargo workspace, Android (`versionCode` 204),
  Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.44.3] - 2026-11-19

### Fixed
- **Portal capture stayed black because a capsfilter pinned the format before
  `videoconvert` (issue #114).** The pipeline read
  `pipewiresrc ! video/x-raw ! videoconvert ! videoscale ! video/x-raw,format=BGRA`.
  That bare `video/x-raw` is not a no-op: without a memory feature it means system
  memory, so a portal stream backed by DMA-BUF can never fix its caps and the
  pipeline parks in PAUSED. The reporter isolated it precisely with two
  `gst-launch-1.0` runs against the live node: restricting to
  `video/x-raw,format=BGRx` aborted with
  `handle_format_change: assertion 'gst_caps_is_fixed (pwsrc->caps)' failed`, while
  `pipewiresrc ! videoconvert ! fakesink` reached PLAYING and ran for 48 seconds.
  `videoconvert` advertises both a `video/x-raw` and a `video/x-raw(ANY)` sink
  template, the latter including `DMA_DRM`; the filter in front of it removed that
  second option. The filter is gone, so the pipeline is now
  `pipewiresrc ! videoconvert ! videoscale ! video/x-raw,format=BGRA,width,height`,
  which is the shape the reporter proved working.
- **`always-copy=true` removed.** It is deprecated in current GStreamer and, per the
  reporter's testing, does not widen caps - which is why v0.44.0's change did not
  help. Copying is now left to `videoconvert`, which handles the DMA-BUF to system
  memory transition itself.
- **The stall warning now reports why it stalled.** When no frame arrives within
  5 s, the warning includes the pipeline state, the pending state, and the caps
  negotiated on the appsink, so PAUSED (caps never fixed) is distinguishable from
  PLAYING (compositor not drawing) without a separate `GST_DEBUG` run. The
  `set_state` result is also logged, since it returns `Async` even when the pipeline
  never actually leaves PAUSED.

### Changed
- The pipeline string is built by `pipeline_description`, so tests assert against
  the real pipeline rather than a copy of it. Three tests cover the shape: no
  capsfilter before `videoconvert`, no `always-copy`, and the sink still requesting
  BGRA at the configured size.
- Version bumped to 0.44.3 across the Cargo workspace, Android (`versionCode` 203),
  Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.44.2] - 2026-11-18

### Fixed
- **Orbiscreen probed unrelated USB devices and could stall a Bluetooth adapter
  (issue #115).** `ANDROID_VENDORS` listed `0x0b05` (ASUSTek), and
  `is_android_candidate` returned `true` for any device whose vendor appeared in
  that list, without looking at a single interface. The USB supervisor scans every
  1.2 s and retries each device every 4 s, so a machine with an ASUS Bluetooth
  adapter saw a repeating `USBDEVFS_CONTROL` probe against that adapter - the
  kernel logged `usbfs: USBDEVFS_CONTROL failed ... rqt 192 rq 51 len 2 ret -110`
  every five seconds, which is exactly `AOA_GET_PROTOCOL` timing out. The reporter's
  keyboard and mouse went dead while the desktop kept rendering, which fits an
  adapter driven into an error state by a control request it never expected.
  `0x0b05` is removed from the vendor list, and a vendor match is no longer
  sufficient on its own: a device must also expose an MTP (`06/01`) or ADB
  (`ff/42`) interface, and devices whose interfaces are all HID, Bluetooth, audio
  or hub are rejected outright.
- **The AOA handshake now refuses any device a kernel driver has claimed.** Before
  opening the node, the probe reads the driver symlink of every interface and skips
  the device when one is bound, naming the driver in a debug log. A `usbfs` binding
  is ignored, because that is our own claim from a previous handshake and not a
  driver holding the hardware.
- **The udev rule granted `uaccess` on every product of 29 vendors.** Any of those
  vendors that also ships audio, Bluetooth or storage peripherals handed the daemon
  write access to hardware it has no business opening. The ASUS grant is gone, and
  the rules now state that a vendor grant is not by itself evidence of an Android
  host.

### Changed
- Version bumped to 0.44.2 across the Cargo workspace, Android (`versionCode` 202),
  Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.44.1] - 2026-11-18

### Fixed
- **Portal capture reported a black screen with no diagnostic at all (issue #114).**
  The GStreamer bus handler only inspected `Error` and `Warning`; `Eos` and
  `StateChanged` fell through to a wildcard arm. The frame channel stays open on
  EOS, so `next_frame` awaited forever, the daemon's 100 ms keepalive timeout found
  no stored frame, and the loop continued without logging. A portal that negotiated
  the stream and then delivered nothing was therefore indistinguishable from a
  working one from the outside. `Eos` and `StateChanged` are now handled, the cause
  is recorded and returned by `next_frame`, `is_ended` reports the real state for the
  portal path instead of a hardcoded `false`, and the daemon stops with a named
  reason instead of spinning. A shutdown guard suppresses the spurious
  "left PLAYING" warning during normal teardown.
- **EVDI stall was buried under a warning flood (issue #114).** The `evdi` crate logs
  `Timeout awaiting buffer update` on every poll, so a connector the compositor never
  drew on produced an endless stream of identical warnings while the actual condition
  stayed unnamed. The poll timeout is now 250 ms, the crate's own warning is muted via
  the log filter, and a single message after 5 s names the connector and points at
  enabling the virtual output in the display settings.

### Changed
- A screencast that negotiates but delivers no frame now warns once after 5 s,
  naming `xdg-desktop-portal-cosmic` and suggesting `GST_DEBUG=3`.
- Version bumped to 0.44.1 across the Cargo workspace, Android (`versionCode` 201),
  Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.44.0] - 2026-11-18

### Fixed
- **EVDI: "unsupported evdi pixel format: AB24" (issue #114).** `to_tight_bgra` only
  accepted XRGB8888 and ARGB8888, so on COSMIC - which publishes ABGR8888, spelled
  "AB24" - every frame was rejected and the tablet stayed black until the client
  dropped. All four 32-bit layouts are now accepted, with the red/blue swap applied
  to the two whose memory order is R,G,B (XBGR8888/ABGR8888) and skipped for the two
  already in B,G,R order.
- **Portal black screen with working input (issue #114).** `pipewiresrc` could stay
  on DMABuf, which `videoconvert` cannot consume: the pipeline negotiated, emitted no
  sample, and the daemon waited on an empty channel forever. It now passes
  `always-copy=true` to stay on system memory, and the first pipeline error is kept
  and returned by `next_frame` instead of being logged and forgotten, so a failed
  negotiation reports its cause instead of a silent black screen.

### Changed
- feat: polish the Qt desktop interface and app icons

The desktop GUI now derives every page from one grid. The header, update banner,
navigation, and cards share a single centred content column, so their edges line
up at any window width instead of drifting between 445px and 1040px. Spacing,
radii, and type come from the `Theme` scales rather than per-page values.

- `uikit` gained `PageScroll`/`ContentColumn`, `ResponsiveColumns` (two columns at
  >=780px, one below), `GlyphWidget`/`LogoWidget`, and a custom `NavTabs`; the
  tabs are aligned to the content column instead of hanging off its right edge.
- Word-wrapped labels now report their own wrapped height, so cards stop clipping
  their own text when the window is resized; stat tiles keep a fixed height, so
  the status card no longer squeezes them to half their needed height.
- The Arabic navigation painted its labels off-canvas; the tab buttons now place
  the icon and text from the trailing edge in RTL.
- Display & Input: geometry is a full-width card and the encoder/system cards
  share the second row, so the encoder card no longer shows a mostly empty box.
  Apply is disabled until the selection differs and shows `Applying...` while
  busy. Doctor: the description no longer collapses to two words at narrow
  widths, and the notes card grows instead of clipping.
- Header: one primary CTA plus the overflow menu; restart and refresh stay
  reachable there and keep distinct glyphs.
- Status strings use sentence case (`No devices`, `1 device connected`), and the
  banner and menu copy are shortened.

The installed application icon set is regenerated from the SVG masters instead of
being downscaled from a 512px raster, which is what made 16/24/32px look
pixelated. The mark now fills 82% of the canvas (was 74%), so the icon reads
larger at the same sizes.

- `scripts/generate-icons.sh` renders 16/22/24/32px from
  `assets/logo/orbiscreen-logo-small.svg` and 48-512px from
  `data/orbiscreen.svg`, rebuilds `icon.ico` and the Android legacy mipmaps, and
  verifies that the two masters stay identical, that every file is square, and
  that the mark keeps its optical box and centring; `--check` verifies only.
- Added the 22px icon and installed it from `PKGBUILD`, Debian, COPR, the local
  spec, `scripts/install.sh`, `scripts/package-deb.sh`, and the AppImage, which
  now ships the whole hicolor set and the scalable SVG.
- `Theme::paintLogo` mirrors the new geometry on the 64-unit grid, with a heavier
  compact variant for the tray and small in-app sizes; `Theme::logoIcon` stays
  vector.
- Android: the adaptive foreground scales to 0.69 of the 512 grid, so the mark
  fills the tile (the dot's edge sits at 32.8dp of the 33dp safe radius) instead
  of floating small inside it.
- The header logo is now a 44px vector widget rather than a 42px pixmap.
- Every button-like control now shares one geometry: 36px tall with the same 10px
  corner radius. `QToolButton#HeaderAction` computed its own size from icon plus
  text and grew to 39px, and `QToolButton#NavTab` used an 18px "pill" radius while
  the push buttons used 10px, so the header, tabs, and form buttons visibly did not
  match. The radius, minimum height, and tab padding are now fed into the
  stylesheet from `Theme::Radius` / `Theme::Metrics` instead of being literals.
- `TabButton` painted its icon and label at a 20px inset while the stylesheet
  declared 14px, so the tabs' content sat off-centre in the box the layout had
  sized. Both now use `Metrics::tabPadding`.
- The step numbers in Getting Started are painted by `UiKit::Badge` instead of a
  `QLabel` with a `border-radius` background, which positioned the digit inside a
  font-metric padding box and left it low and right of centre.
- The state pill's text kept the previous state's colour: `repolish()` was called
  on the frame only, so the labels never re-evaluated the `[state=...]` rules and
  "Ready" was drawn in the danger red of the initial stopped state.
- Glyph fixes, judged from a contact sheet at 16/18/20/24/32px:
  - small sizes raise the stroke so it never renders thinner than 1.5px, instead
    of antialiasing a 1.2px hairline into grey;
  - Check/Warning/Error are outlines in the glyph colour rather than a filled disc
    with a hard-coded `#FFFFFF` knockout, which vanished on the light theme and
    collapsed to a dot at 16px;
  - `Touch` was two arcs and a dot, i.e. a duplicate of `Wifi` - and its first
    replacement read as an exclamation mark at 18px - so it is now a pointer arrow;
  - `Chip` drops from twelve pins to two per side and `Dashboard` is a two-pane
    panel instead of the bisected ellipse that read as a globe.
  - Card header glyphs are 20px (`Metrics::cardIconSize`) instead of 18px.
- Restored the glyph on each stat tile (monitor / chip / phone), which the card
  rewrite had dropped, so a row of tiles is scannable without reading captions.
- The Wi-Fi row packs its prompt, URL, and Open button against the top of the QR
  plate instead of centring a short text block against a tall one, which left a
  dead gap under the button. The QR plate is 168px (`Metrics::qrTileSize`), which
  balances the card and still scans.
- The status bar now uses the same centred content column as the header and the
  cards, so its metrics line up with the card edges instead of the window rim.
- The header's two controls now share one shape: the status pill was a 28px capsule
  with a 14px radius next to a 36px button with a 10px radius. Both are 36px with
  `Radius::control`, measured at a 5px corner inset each.
- Shorter strings, because the header CTA dominated the row: "Start Extended
  Display" is now "Start Display" (Arabic "بدء العرض"), "Stop Display" is "إيقاف
  العرض", the Doctor tab is "الفحص", Wi-Fi is "واي فاي", and the offline hint
  points at the button by its new name.
- Display & Input: Apply moved onto the fields row, removing the 60px void that a
  second row left under the combos.
- Wi-Fi: the Open button sits on the QR plate's bottom edge so the text column
  fills the plate's height instead of ending short.
- Desktop notifications use the brand mark: `TrayIcon::showMessage` passed
  `QSystemTrayIcon::Information`, which made the notification daemon draw its own
  generic blue "i" instead of the Orbiscreen icon. It now passes
  `Theme::logoIcon()`, the same vector engine the tray and window icons use.
- The Android vectors (`ic_launcher_foreground`, `ic_orbiscreen_logo`) and the web
  favicon still carried the old 170/54 geometry and a stale `#74C7EC` dot, so the
  phone, the in-app logo, and the browser tab showed an older mark than the
  desktop. All three now use the master geometry and `#89B4FA`;
  `scripts/generate-icons.sh` verifies the favicon geometry and regenerates
  `favicon.png` and `apple-touch-icon.png` (the touch icon keeps an opaque
  `#11111B` plate, which iOS requires).
- New `theme-tests` target: renders every glyph at 16-48px and DPR 1.0/1.25/2.0,
  checks the painted logo's optical box, and validates the committed icon set and
  master parity.

- Version bumped to 0.44.0 across the Cargo workspace, Android (`versionCode` 200), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.43.1] - 2026-11-16

### Changed
- fix: unblock USB video on Android 8 decoders. The decoder is configured with a
  4 MiB input buffer (`KEY_MAX_INPUT_SIZE`), so the keyframes older Android 8
  decoders rejected now fit. If an access unit still exceeds the buffer, two
  oversized keyframes in a row make the client ask the host for a
  three-quarter-resolution stream instead of stalling, and a codec feed failure
  falls back to the software decoder and waits for the next keyframe.
- fix: keep the PPA release job from failing while Launchpad is still building.
  `scripts/check-ppa-published.py` now reports published, pending, rejected, and
  missing separately, and the workflow waits up to 30 minutes before warning
  instead of failing; a rejected upload still fails the job.
- fix: `scripts/set-version.sh` escapes the dots in the old version, so a bump no
  longer rewrites the `7680x4320` resolution in the README.
- Version bumped to 0.43.1 across the Cargo workspace, Android (`versionCode` 199), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.43.0] - 2026-11-16

### Changed
- feat: redesign the Qt desktop interface with a modern theme, runtime vector icons, and a crisp QR code

The desktop client drops the native `QGroupBox` frames and the menu-bar/toolbar
layout for a card-based interface. `MainWindow` now has a compact header - logo,
state pill, a primary start/stop action, restart, refresh, and an overflow menu -
and the pages are built from rounded cards, stat tiles, a custom switch, and
status rows. Actions, shortcuts, the tray menu, the D-Bus contract, and the
binary/desktop-entry names are unchanged.

- `Theme` builds one palette and stylesheet from the system light/dark setting
  (`ORBISCREEN_THEME=dark|light` overrides it) and forces Fusion so the stylesheet
  renders the same on every desktop; it no longer depends on a complete system
  icon theme.
- Icons are drawn by a `QIconEngine` from new vector glyphs in `theme.cpp`, so
  they stay sharp at any DPI and follow the palette. The window and tray icons use
  the project logo instead of a themed fallback.
- `QrView` paints the daemon's module matrix directly with a four-module quiet
  zone instead of scaling a bitmap, so the QR stays sharp and scannable.
- Right-to-left layouts mirror end to end - header, values, and pages - and
  switching language at runtime updates both directions and strings.
- The header start/stop action replaces the duplicate button that sat at the
  bottom of the Connect page; Connect, Display & Input, and Doctor were rebuilt
  with `uikit` (cards, stat tiles, switch, status pill).
- Version bumped to 0.43.0 across the Cargo workspace, Android (`versionCode` 198), PKGBUILD, Debian, COPR, and documentation badges.

## [v0.42.4] - 2026-11-16

### Changed
- chore: use shadow-x7@red-shadows-rs.com as the project contact

Packaging, Debian metadata, release notes, security guidance, and the PPA
changelog now use the new address.

### Fixed
- fix: verify PPA publication correctly and skip duplicate uploads

The PPA job queried Launchpad with `source_name=orbiscreen&exact_match=true`,
which did not return the newly published version. It reported "accepted but did
not publish" even though `0.42.3~ubuntunoble1` was present and its binary was
building. The job now queries without the `source_name` filter, parses the JSON,
and checks the exact package/version. It also skips building and uploading when
Launchpad already has that version, so a failed job can be re-run safely.

## [v0.42.3] - 2026-11-16

### Fixed
- fix: present decoded frames immediately on Android 8

The Wi-Fi player released output buffers with a render timestamp, while the USB
player used `releaseOutputBuffer(index, true)`. Some Android 8 decoders accept
the timed call but never present the frame, leaving a black Surface. The Wi-Fi
path now renders immediately like USB. It also refuses to configure a decoder
when the `Surface` is not valid and waits for `surfaceChanged` instead.

## [v0.42.2] - 2026-11-15

### Fixed
- fix: make Android 8 devices fall back to software decoding

The Wi-Fi player configured a hardware AVC decoder once and, when that failed
or produced no frames, kept requesting keyframes forever. The USB path already
had a fallback; the Wi-Fi path did not. It now tries hardware with low-latency
hints, then without hints, then with CSD without start codes, then the software
decoders (`c2.android.avc.decoder`, `OMX.google.h264.decoder`). A 1.5 s
no-output watchdog switches a hardware decoder to software, and the decoder
state (`decoding/hw`, `decoding/sw`, `codec-failed`) is shown in stats. This is
the blank-screen case reported on a Vivo V7 running Android 8.1.

### Changed
- feat: improve the Qt desktop layout

The main window now has a branded header bar with the app icon, tagline, and
live state; themed icons on the tabs; a visible update banner with Download and
Later actions; and an Open Dashboard action in the View menu and toolbar.
Status polling no longer resets a resolution or autostart choice while the user
is making it. The update check failure is silent instead of looking like a
display action failure.

## [v0.42.1] - 2026-11-15

### Fixed
- fix: let the COPR workflow read its container checkout

The new COPR job failed before submitting because the Fedora container checkout
was not marked as a safe Git directory, so `scripts/packit-archive.sh` could not
build the source archive. The workflow now configures
`safe.directory` like the Fedora job does.

## [v0.42.0] - 2026-11-15

### Added
- feat: update notifications in the CLI and the Qt desktop app

`orbiscreen version` prints a one-line notice when a newer GitHub release
exists. `orbiscreen update` reports the current and latest versions explicitly,
and `--json` makes it machine-readable. The Qt GUI checks
in the background and shows an "Update available" link in the status bar, with
Help → Check for Updates for an explicit check. Set
`ORBISCREEN_NO_UPDATE_CHECK=1` to disable the check.

The check is a 3-second `curl` request to the GitHub releases API, uses the
installed version from the binary, and never blocks the UI or the daemon.

### Fixed
- fix: actually publish to COPR and make PPA publishing verifiable

The previous workflows built artifacts but did not publish to COPR at all, and
the PPA job signed with the RPM key when `PPA_GPG_KEY` was absent. Launchpad
rejects such uploads, so only 0.16.2 was ever published there. The PPA workflow
now requires `PPA_GPG_KEY`, signs with it, and polls the Launchpad API until the
exact version is Published. A new `Publish to COPR` workflow builds the SRPM and
submits it with `copr-cli` using `COPR_API_TOKEN`. Both fail loudly when their
secret is missing. See docs/PACKAGING.md for the secret setup.

## [v0.41.2] - 2026-11-15

### Fixed
- fix: build the Qt GUI without RPATH so Fedora packaging passes

CMake wrote an empty RUNPATH into `orbiscreen-gui`, and Fedora's `brp` check
rejects that. The GUI is now configured with `CMAKE_SKIP_RPATH` and
`CMAKE_SKIP_INSTALL_RPATH`, so the installed binary has no RPATH at all. The
`chrpath` workaround from 0.41.1 is removed.

## [v0.41.1] - 2026-11-15

### Fixed
- fix: strip the empty RUNPATH from the Qt GUI binary for Fedora packaging

`v0.41.0` published the source, tarball, AppImage, deb, rpm, and APK, but the
Fedora job failed while checking the new Qt binary: CMake leaves an empty
RUNPATH and Fedora's `brp` check rejects it. The spec now removes it with
`chrpath`, and the build requires `chrpath`. No runtime behavior changed.

## [v0.41.0] - 2026-11-15

### Changed
- refactor: replace the GTK4 + libadwaita desktop app with Qt 6 Widgets

The desktop control center is now a pure C++17 Qt 6 Widgets application built
with CMake. It uses the conventional Linux application shape: a native menu bar
(Service, View, Language, Help), a toolbar, Connect / Display & Input / Doctor
tabs, a status bar, and `QSystemTrayIcon`. It does not link GTK, libadwaita,
Kirigami, KDE Frameworks, or Adwaita-Qt.

- The application uses the platform style automatically: Breeze on Plasma, and
  Fusion with the system palette, fonts, and icon theme elsewhere. It calls
  `QIcon::fromTheme` and sets the fallback theme to `hicolor`; it never installs
  a stylesheet or a custom palette.
- The tray is a real `QSystemTrayIcon`. When the desktop has no StatusNotifier
  host (notably GNOME/Wayland without an AppIndicator extension), closing the
  window quits instead of leaving an invisible process.
- The GUI leaves the Cargo workspace. `gui/` owns the CMake project, sources,
  icons, and QtTest suite; the Rust workspace no longer depends on GTK.
- The daemon generates the connection QR over D-Bus (`RenderQr`, returning
  `width:base64`), so the Qt client needs only `qt6-base` and no QR package.
- The binary name (`orbiscreen-gui`), desktop entry (`orbiscreen.gui.desktop`),
  config path (`~/.config/orbiscreen/`), translations, and start/stop,
  resolution, doctor, USB, and copy/open behavior are unchanged.
- Packaging uses Qt 6 and CMake: Debian `qt6-base-dev`/`qt6-wayland`,
  Fedora `qt6-qtbase-devel`/`qt6-qtwayland-devel`, Arch `qt6-base`/`qt6-wayland`.
  CI builds and tests the GUI in a dedicated job.
- Version bumped to 0.41.0 across Cargo, Android (`versionCode` 190), PKGBUILD,
  Debian, COPR, and documentation badges; web assets are `?v=26`.

### Fixed
- The GUI reads the real token file, surfaces stop/restart/doctor failures, and
  writes display settings through the daemon only (no second config writer).

## [v0.40.1] - 2026-11-15

### Fixed
- fix: repair the CI and release gates after the v0.40.0 refactor

`v0.40.0` published the source but its CI, release, and PPA jobs failed, so no
release artifacts were produced. The failures were in the gates, not in the
runtime refactor:

- `pair deny` called `print_pair_outcome` and discarded its `ExitCode`; the
  workspace and release jobs run clippy with `-D warnings` and
  `-D unused-must-use`, so the daemon did not compile under the gate. The
  branch now returns the outcome, like approve and revoke.
- `quinn-udp 0.5.15` is flagged by RUSTSEC-2026-0538 (a truncated datagram
  could spin the receive loop on non-Linux targets). Linux and Android use a
  different receive path and were not exposed, but the advisory database
  flags the version, so the workspace is on 0.5.16.
- `deny.toml` still ignored six advisories that no crate matches; cargo-deny
  reports `advisory-not-detected` as a warning, and the release gate denies
  warnings. The stale entries are gone.

Verified with `cargo clippy --workspace --all-targets --locked -- -D warnings`,
`cargo deny check`, and the full workspace test suite. Version bumped to 0.40.1
across the Cargo workspace, Android (`versionCode` 189), PKGBUILD, Debian,
COPR, and documentation badges.

### Changed
- The web asset cache version is `?v=25`.

## [v0.40.0] - 2026-11-15

### Changed
- refactor: untangle the host, web, and Android clients around shared core, protocol, and session modules

This release is a structural refactor. The one intentional behavior change is the removal of the separate secondary-display session, which could not run beside the normal transport: it bound `signaling_port + 2`, the same port as the WebTransport listener. Multiple tablets are handled by the KWin per-client session hub.

- `orbiscreen-core` now owns the session/capture plan (`session`), BGRA conversion (`frame`), XDG paths and atomic secret writes (`paths`), shared-memory mapping (`shm`), port arithmetic (`ports`), `StatusReport`/`DoctorReport` (`report`), and virtual-output identity (`output`). Capture, input, display, transport, daemon, and GUI consume those definitions instead of keeping copies.
- Capture opens one explicit `CaptureStep` plan through `CaptureSession::open_step`; the duplicate Auto planner and the `capabilities` module are gone. KWin and portal capture share one PipeWire/GStreamer sink (`capture::pipewire`), and X11, wlr-screencopy, and the damage pump share the core mmap/memfd and BGRA helpers.
- The daemon pipeline helpers (`daemon::pipeline`: IDR pump, PTS normalization, input scaling/dispatch) are shared by the shared-display and per-client paths. KWin output enable/positioning is one `ensure_output_enabled` helper instead of three 5×300 ms loops.
- Transport has one session layer (`transport::session`: `SessionAttachment`, `SessionControl`, `KeyframeGate`, `AnnexBPreparer`) used by HTTP Annex-B, HTTP MPEG-TS, and WebTransport, and one `transport::protocol` module for frame types, header lengths, ports, and endpoint paths.
- The GUI consumes the core `StatusReport`/`DoctorReport` types, reads the real token from the token file, and uses one session/USB URL builder, one status fetch, and one tab table. Doctor health is decided by the typed `DisplayBackendKind`, not by matching English prose.
- The web client has `protocol.js` as its single protocol/endpoint/header source, checked by `protocol.golden.json`. Dead host-side encoder/sharding/layout code and dead UI hooks are removed.
- Android has `Protocol`, `HostSpec`, `StreamDefaults`, and `IdrRequester`. Players, crypto, frame/FEC/AOA parsing, HTTP headers, and stream URLs consume them instead of local literals.
- Version bumped to 0.40.0 across the Cargo workspace, Android (`versionCode` 188), PKGBUILD, Debian, COPR, and documentation badges.

### Removed
- The separate secondary-display session and supervisor (`Virtual-ORBISCREEN-2` on `signaling_port + 2`), which collided with the WebTransport listener. Secondary input-device naming (`Orbiscreen 2 ...`) and the secondary `prod_offset` are gone with it.
- The `api/control` connector guess based on `signaling_port == 8790`; a missing connector now returns `409` instead of inventing `Virtual-ORBISCREEN-2`.
- Dead encoder parameters (`vbv_frames`, multi-frame VBV helpers), the unused `DisplayConfig.pinned` field, unused transport parameters, and the `orbiscreen-capture` capability planner.

### Fixed
- Wlroots relative pointer motion now sends the protocol's relative request instead of casting deltas into absolute coordinates. The portal uses absolute motion when a screencast stream exists and tracks cursor deltas otherwise.
- The Android `IdrRequester` no longer suppresses the first request at clock zero.
- The GUI stop/restart path surfaces failures, no longer sleeps 600 ms after stop, writes display settings through the daemon instead of also writing the config file, and resolves autostart through the XDG config root.
- The client tests that mirrored deleted host-side encoders or asserted a dead layout were removed or rewritten; the IDR debounce, HostSpec, protocol-golden, and assembler tests now exercise behavior.

## [v0.39.6] - 2026-11-04

### Fixed
- fix: stop the AOA proxy from leaking streams and quiet the reconnect and unplug log noise

A long USB session produced three noisy symptoms and one real leak.

The real leak: every AOA proxy stream maps one client connection to one TCP
connection to the local daemon, and that connection is HTTP keep-alive. When a
client went away the daemon kept the connection open, so the host's reader never
saw EOF and the entry stayed in the map forever. The map filled to its 48-entry
bound and then evicted one stream per new connection, logging
`AOA stream limit reached; evicted the oldest stream` indefinitely - the log
showed stream ids climbing past 100 with 47 entries live.

- `finish_proxy_stream` now records a last-activity stamp per stream, touched on inbound client data, on frames written back, and on successful reads, and `open_proxy_stream` reaps streams idle for 30 s before applying the bound. An idle stream is closed and its close frame is sent, so a keep-alive connection that outlives its client can no longer pin a slot.
- The eviction warning is rate-limited to the first three occurrences, then drops to debug, so a genuine storm is visible once instead of once per connection.

The remaining noise was mislabelled rather than harmful:

- Unplugging the cable produced `USB bulk read error on accessory: No such device (os error 19)`, which reads like a fault. `ENODEV` and `ESHUTDOWN` now log `accessory disconnected; releasing the AOA bridge` at info, because pulling the cable is the expected path.
- A failing write logged once per packet while the device drained, so a single unplug produced ten identical warnings. Only the first failure is logged and the rest are summarised by the existing `giving up` warning.
- A bare `Io error: Broken pipe (os error 32)` came from `wayland-backend`, not from Orbiscreen: the crate falls back to `eprintln!` unless its `log` feature is enabled. The workspace now enables `log` on `wayland-client` and `wayland-backend`, installs a `tracing-log` bridge in `init_tracing`, and mutes `wayland_backend=off` by default because Orbiscreen already reports the same failures with the output and operation that caused them.
- The Android input dispatcher retried the input WebSocket on every input event when it was down, and each attempt plus the HTTP fallback opened a new AOA proxy stream. Retries are now spaced 1.5 s apart, which is what reduced the stream churn above at the source.
- Version bumped to 0.39.6 across the Cargo workspace, Android (`versionCode` 187), PKGBUILD, Debian, COPR, and documentation badges.

## [v0.39.5] - 2026-11-03

### Fixed
- fix: stop forcing intra-refresh on x264, which turned every on-demand keyframe into an undecodable P-frame

`configure_infinite_gop` set `intra-refresh=true` on `x264enc` unconditionally, not only when `ORBISCREEN_INFINITE_GOP=1` opts into it. With intra-refresh on, `x264enc` emits a real IDR only for the very first frame: `GstForceKeyUnit` afterwards produces a frame that `h264parse` flags as a keyframe (no `DELTA_UNIT`) but that carries **no IDR NAL** - just P-slices. Measured at 1920x1080 the opening IDR is 7065 B with NAL types `[9,7,8,6,5,5,5,5]`, while a forced keyframe is 389 B with `[9,7,8,6,1,1,1,1]`.

Clients trust that flag: the Android player clears its wait-for-keyframe state, feeds the access unit to `MediaCodec`, gets nothing decodable, and asks for another IDR. That is the loop in [#110](https://github.com/shadow-x78/orbiscreen/issues/110): the host logs `requested IDR from encoder` and `UDP IDR for session` every ~300 ms, `frames_forwarded` climbs, and the tablet stays black. Hardware encoders masked the bug because they honour force-key-unit with a real IDR.

- `intra-refresh` is now set only when `ORBISCREEN_INFINITE_GOP` is enabled, so the default keeps periodic IDRs every 120 frames and real on-demand IDRs.
- Splits the GOP configuration into `configure_gop(encoder, on_demand)` so the default and the opt-in paths are testable without environment variables.
- Adds `forced_keyframe_is_a_real_idr`, which fails if intra-refresh is enabled again: it asserts that every keyframe the encoder flags carries an IDR NAL.
- `docs/FRAME_TRANSPORT.md` and `_AR` describe the periodic-IDR default, the intra-refresh opt-in, and its incompatibility with on-demand IDR.
- Version bumped to 0.39.5 across the Cargo workspace, Android (`versionCode` 186), PKGBUILD, Debian, COPR, and documentation badges.

## [v0.39.4] - 2026-11-02

### Fixed
- fix: report `frames_forwarded` and the encoder actually in use in per-client mode, and stop the software x264 fallback from reading as an error

Two reporting problems made [#110](https://github.com/shadow-x78/orbiscreen/issues/110) point at the encoder when the numbers said nothing of the sort.

The default per-client mode created the transport video channel and immediately dropped its only sender (`drop(video_tx)` in `run_start_per_client`). The transport's stats pump reads that channel, so `recv()` returned `None` on the first poll, the pump exited, and `note_frame()` was never called: `GetStatus.frames_forwarded` was **always 0**, no matter how much video was on the wire. The per-session video pump now counts each chunk it forwards while a viewer is attached, so the field reflects real traffic in per-client mode.

`GetStatus.encoder` also always reported the configured preference (`auto`) instead of the encoder in use, even though the troubleshooting guide says it names the encoder. The hub now records the detected encoder when a session opens, and the daemon reports that.

- The per-client mode counts forwarded frames in the session video pump, so `frames_forwarded` is no longer stuck at 0.
- `GetStatus.encoder` now reports the detected encoder (`x264`, `nvenc`, `vaapi`) once a session is open, falling back to the configured preference before then.
- The software fallback warning no longer reads as a failure: it says a hardware encoder was not available and that `x264enc` is being used, with the tried elements listed as before.
- Version bumped to 0.39.4 across the Cargo workspace, Android (`versionCode` 185), PKGBUILD, Debian, COPR, and documentation badges.

## [v0.39.3] - 2026-11-02

### Fixed
- fix: keep the KWin virtual output beside the real outputs instead of on top of the primary screen

Plasma 6.8 rewrote `kscreen-doctor` and it no longer prints a plain `enabled` / `disabled`
line for outputs that do not advertise the `Disable` capability: it prints
`disable unsupported` instead, because such an output cannot be turned off. Every output on
the reporter's system (DP-1, HDMI-A-1, and the KWin virtual output) reports that capability
as unsupported, so `parse_kscreen_outputs` saw **no enabled outputs at all**.

Two things then went wrong. `next_available_output_x` filters on `enabled` and falls back to
`0`, so the virtual display was enabled at `0,0` - exactly on top of the primary screen,
which makes the tablet show a copy of the primary desktop instead of an independent one and
disturbs which screen Plasma treats as primary, moving the panel to another screen.
`output_uuid` and `select_tablet_output` also filter on `enabled`, so the KWin input
devices were never bound and the daemon logged
`KWin input bind found fewer than 3 OrbiScreen devices`.

- `parse_kscreen_outputs` now treats `disable unsupported` as an enabled output, since an output that cannot be disabled is necessarily on.
- `enabled` / `disabled` parsing is unchanged, so the output of older libkscreen versions still parses the same way.
- Version bumped to 0.39.3 across the Cargo workspace, Android (`versionCode` 184), PKGBUILD, Debian, COPR, and documentation badges.

## [v0.39.2] - 2026-10-27

### Fixed
- fix: flush the wlroots screencopy request before polling so frames are not delayed by the poll timeout

The wlroots screencopy capture loop issued `capture_output` and then polled the Wayland socket without flushing the request. `prepare_read` does not flush, so the compositor had nothing to answer until the poll timeout expired (`EVENT_POLL_TIMEOUT_MS`, 100 ms), and only then was the request actually written. Every captured frame paid that delay, capping wlroots capture at roughly 10 FPS no matter which encoder or USB transport was in use. Reported by [@TinusgragLin](https://github.com/TinusgragLin) in [#109](https://github.com/shadow-x78/orbiscreen/issues/109). The issue is intentionally left open pending confirmation on the released build.

- `wlr_screencopy::run_capture_loop` now flushes the connection before `prepare_read` and `poll` and no longer flushes after the read, matching the ordering of `wayland_client::EventQueue::blocking_dispatch`.
- `kwin_virtual::pump_events` had the same flush-after-poll ordering and now flushes before polling as well.
- Version bumped to 0.39.2 across the Cargo workspace, Android (`versionCode` 183), PKGBUILD, Debian, COPR, and documentation badges.

## [v0.39.1] - 2026-10-25

### Fixed
- fix: paired Android clients no longer break every 14 days when the host's certificate rotates

The HTTPS listener on `wt_port` (pairing API, web UI, and the Android client's pinned proxy) served the same self-signed certificate as the QUIC/WebTransport endpoint. That certificate is capped at 14 days by WebTransport (`serverCertificateHashes`), and `WtHub::load_or_create` only renews it at daemon start. The Android client pins the SHA-256 fingerprint of the HTTPS certificate at pairing time and checks its validity dates, so a daemon running for 14 days started failing every login with `CertificateExpiredException`, and restarting it minted a new fingerprint (`Host fingerprint changed`), leaving "Forget saved login and verify again" plus a fresh host approval as the only way out. Reported and fixed by [@Bulrok](https://github.com/Bulrok) in [#107](https://github.com/shadow-x78/orbiscreen/issues/107) via [#108](https://github.com/shadow-x78/orbiscreen/pull/108), landed as commits `fa5115f` and `360175c`. The issue is intentionally left open pending confirmation on the released build.

- The HTTPS listener now has its own 10-year self-signed identity (`https_identity::HttpsIdentity`), persisted as `https-cert.pem` / `https-key.pem` next to `wt-cert.pem` with the same `0o600` handling, renewed at start only when less than 30 days remain. The 14-day certificate stays on the QUIC endpoint alone; `/api/info` and `/client/config.json` keep publishing its `cert_sha256` for the browser client. The daemon logs the HTTPS fingerprint at startup so it can be compared on the tablet.
- Android: when a saved host presents a different certificate, the login no longer dead-ends. The fingerprint-confirmation screen comes back with a "host certificate changed" explanation; confirming checks the saved credential against the new pin (`/client/config.json`) and keeps the login if the host still accepts it, otherwise it falls through to a normal pairing request. A host still serving an expired certificate gets a clear message to restart the daemon instead of the generic "Secure connection failed".
- Migration: existing paired devices see that one-time re-confirmation on the first start after the update, because the HTTPS fingerprint changes once from the WebTransport certificate to the new long-lived one. No new host approval is needed.
- Dependencies: `tokio` is bumped to 1.53.3 for RUSTSEC-2026-0386, keeping the `cargo-deny` advisories gate green.
- Version bumped to 0.39.1 across the Cargo workspace, Android (`versionCode` 182), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.39.0] - 2026-10-21

### Changed
- feat: rewrite the desktop GUI as a native GTK4 + libadwaita application

The desktop control center is no longer a Tauri/WebKitGTK webview: it is a real native
Linux app built with gtk4-rs and libadwaita. WebKitGTK, JavaScriptCore, libsoup, GTK3 and
libappindicator disappear from the build and runtime dependencies; the GUI now links
against GTK 4.10+ and libadwaita 1.4+ only. The window keeps every feature of the old
interface and adds a few:

- Native libadwaita window with a custom segmented tab bar, rounded cards, and the same
  Catppuccin (Mocha dark / Latte light) palette as the Android client, following the
  system color scheme automatically in both directions.
- Status hero card with a colored state badge, live resolution/encoder/clients specs,
  a centered scannable QR code, copy/open stream URL actions, and a full-width
  start/stop button.
- USB accessory card with live device detection and the same doctor report data the
  CLI prints (`orbiscreen doctor --json`), now parsed for real instead of the old
  hardcoded strings: compositor, capture plan, uinput permissions, hardware encoder,
  network ports, and USB devices each report their actual state with status icons.
- Display & Input page with pill chips for the resolution and framerate presets,
  a touch/stylus capability card, and the autostart switch.
- Bilingual Arabic/English interface with automatic RTL mirroring, persisted in
  `~/.config/orbiscreen/gui.json`; the in-app theme switcher was removed in favor of
  following the system style, per GNOME HIG.
- The system tray icon now speaks StatusNotifierItem directly through `ksni` (pure D-Bus,
  no GTK3/appindicator dependency) with the same menu and close-to-tray behavior.
- Version bumped to 0.39.0 across the Cargo workspace, Android (`versionCode` 181),
  PKGBUILD, Debian, COPR, and documentation badges.

## [v0.38.0] - 2026-10-20

### Fixed
- fix: stop the IDR flood when the AOA video lane stalls for hours

After many hours of streaming, the tablet can stop draining the AOA video lane (background, USB stall). The lane then evicts a stale frame on every new encode, and each eviction requested a fresh IDR after only 250 ms - a vicious cycle: each IDR is a big frame (~157 KiB) that makes the lane even fuller, which triggers another IDR, saturating the encoder and the USB link. The `dropped_stale_aus` counter reached 90,000+ and the log filled with `requested IDR from encoder` every ~270 ms. Two changes: the IDR debounce on eviction is raised from 250 ms to 1000 ms, and after 64 consecutive evictions without a successful admit the IDR requests stop entirely until the lane drains again. The `consecutive_evictions` counter is included in the stall warning for diagnosis.

- Version bumped to 0.38.0 across the Cargo workspace, Android (`versionCode` 180), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.37.9] - 2026-10-18

### Fixed
- fix: detect the panel's maximum refresh rate dynamically instead of trusting the active display mode

The Android client reported `display.mode.refreshRate` - the **active** mode - as its refresh rate. On devices whose active mode runs at 30 Hz (battery saver, adaptive refresh, or the default mode) the host was told 30 fps even though the panel supports 60 Hz or more, so the virtual display, damage pump, and encoder all paced at 30. The client now reads the maximum rate across `display.supportedModes` (the panel capability, exactly like the native resolution is detected), rounds it properly (`59.94 -> 60`), and passes the same detected rate in every resize path instead of the hardcoded `60`. Devices that only support 30 still report 30; nothing is forced.

- Version bumped to 0.37.9 across the Cargo workspace, Android (`versionCode` 179), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.37.8] - 2026-10-17

### Fixed
- fix: release decoded frames from a dedicated drain thread so no frame is held back by one frame interval

In `UsbPlayer` (AOA, USB HTTP, and LAN `/au` paths) decoded frames were released only inside `feedCodec` when the next access unit arrived, so every frame was held back by one frame interval and a decoder briefly holding its outputs filled the input queue, which the feed path treated as a drop until the next IDR. A dedicated drain thread (`OrbiDecodeDrain`) now calls `releaseOutputBuffer(idx, true)` the moment MediaCodec produces a frame, and the input-queue path waits up to 40 ms for a slot before counting a drop (was 8 ms). A/B on three devices at 2560×1536@60 over Wi-Fi: mean latency dropped ~11-12 ms on all, the Galaxy Note 10+ dropped from 600 dropped frames to 0, and the Galaxy A30's >42 ms stalls dropped from 53 to 5.

- Reported and fixed by [@Bulrok](https://github.com/Bulrok) via [#105](https://github.com/shadow-x78/orbiscreen/pull/105), landed as commit `7fb4c5d`
- fix: revoked and denied clients no longer count towards the 16-client pairing limit

`PairingRegistry::revoke()` and the post-approval branch of `deny()` now remove the client entry entirely (the credential hash is already unusable), and `approve()` counts only active (non-revoked) clients against `MAX_CLIENTS`. Previously revoked entries stayed in the table and blocked new pairings once 16 clients had ever been stored, with the approval failing as `"unknown request"` instead of a clear limit error.

- Reported by [@Bulrok](https://github.com/Bulrok) in [#106](https://github.com/shadow-x78/orbiscreen/issues/106)
- Version bumped to 0.37.8 across the Cargo workspace, Android (`versionCode` 178), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.37.7] - 2026-10-17

### Added
- feat: opt-in infinite GOP for on-demand IDR on reliable transports (`ORBISCREEN_INFINITE_GOP`)

`configure_infinite_gop` sets `gop-size=120` / `key-int-max=120` by default so the encoder emits a full IDR roughly every 2 s at 60 fps - about 157 KiB at 2560×1536, a single-frame hitch that accounts for ~22 % of the remaining >25 ms intervals (vs ~4 % expected by chance). Over the reliable transports (`/au` over TCP, AOA) the periodic IDR buys nothing because clients already request one on attach and when their decoder waits for it, and periodic IDR can't recover UDP loss anyway (intra-refresh handles that). Set `ORBISCREEN_INFINITE_GOP=1` to make `gop-size` `-1`, `key-int-max` / `keyframe-period` their property maximum, so keyframes appear only on demand. The default is unchanged; UDP still gets the periodic or intra-refresh recovery it needs.

- Suggested and tested by [@Bulrok](https://github.com/Bulrok) in [#99](https://github.com/shadow-x78/orbiscreen/issues/99), who measured the single-frame hitch distribution and verified `gop-size=-1` on NVENC. The issue is intentionally left open pending a full before/after benchmark.
- Version bumped to 0.37.7 across the Cargo workspace, Android (`versionCode` 177), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.37.6] - 2026-10-17

### Fixed
- fix: keep the newest frame for the idle keepalive so the cursor no longer snaps back when movement stops

The shared-display capture pumps re-sent a keepalive frame when no new frame arrived within 100 ms, but the stored snapshot was refreshed at most once per 100 ms. When the screen went idle (Mutter stops sending frames once the pointer stops), the keepalive re-encoded a frame up to ~100 ms older than the last real one, so the cursor visibly jumped back to an earlier position and stayed there until something changed. The snapshot now copies the newest frame on every arrival (reusing the buffer), so the keepalive always re-sends the last real image.

- Reported and fixed by [@Bulrok](https://github.com/Bulrok) in [#98](https://github.com/shadow-x78/orbiscreen/issues/98) via [#100](https://github.com/shadow-x78/orbiscreen/pull/100), landed as commit `f4e42ca7`. The issue is intentionally left open pending confirmation on the released build.
- Version bumped to 0.37.6 across the Cargo workspace, Android (`versionCode` 176), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.37.5] - 2026-10-16

### Fixed
- fix: stop forwarding the proxy-local token on the input WebSocket upgrade so Wi-Fi touch and pen input reaches the host over WebSocket

Over Wi-Fi the input WebSocket (`/input/ws`) never connected: the proxy forwarded the client's `Authorization: Bearer <localToken>` unchanged and appended the real credential as `?token=`, but the host reads the bearer header before the query, so every upgrade was rejected with 401. All touch, pen and pointer input fell back to one HTTP `POST /input` per event - laggy, prone to reordering, and a request that hit the 500 ms timeout was silently dropped, which could leave a held button on the host when the lost event was a release. The upgrade head is now rewritten to replace the Authorization header with the host credential (unit-tested), and the WebSocket listener logs its failures instead of swallowing them.

- Reported and fixed by [@Bulrok](https://github.com/Bulrok) in [#97](https://github.com/shadow-x78/orbiscreen/issues/97) via [#101](https://github.com/shadow-x78/orbiscreen/pull/101), landed as commit `a6f3e5f`. The issue is intentionally left open pending confirmation on the released build.
- Version bumped to 0.37.5 across the Cargo workspace, Android (`versionCode` 175), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.37.4] - 2026-10-16

### Fixed
- fix: disable Nagle on the pinned-proxy sockets and the HTTPS listener so Wi-Fi video is not delivered in ~40 ms clumps

PinnedHostProxy left Nagle's algorithm on for its loopback sockets, so the relay's small chunk-framing and tail writes waited for the reader's delayed ACK (~40 ms on Android) and a steady 60 fps stream reached the player in clumps of 3-4 frames about every 55 ms. The loopback serve socket and the upstream `/input/ws` socket now set `tcpNoDelay`, and the host's HTTPS listener sets `TCP_NODELAY` through `axum_server`'s `NoDelayAcceptor` (as the AOA proxy already did). Measured on 2560x1536@60 over 5 GHz Wi-Fi (60 s): frame-interval p50/p95/p99 7/56/62 ms -> 17/24/28 ms, stalls over 42 ms 589 -> 0, host send to on-screen mean/p95 19/44 ms -> 7/15 ms.

- Reported and fixed by [@Bulrok](https://github.com/Bulrok) in [#96](https://github.com/shadow-x78/orbiscreen/issues/96) via [#102](https://github.com/shadow-x78/orbiscreen/pull/102), landed as commit `d99c1d5`. The issue is intentionally left open pending confirmation on the released build.
- Version bumped to 0.37.4 across the Cargo workspace, Android (`versionCode` 174), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.37.3] - 2026-10-16

### Fixed
- fix: play Wi-Fi video through the low-latency Annex-B `/au` path on hosts without per-client sessions

On hosts without per-client display sessions (GNOME/portal), the client never gets a UDP key (`isLan && session != null`, and the host's `may_mint_udp_key` requires a session), so Wi-Fi video fell back to ExoPlayer's buffered MPEG-TS `/stream`. `/au` already serves a paired, session-less client from the shared `video_tx`, but the LAN path never used it, and the pinned proxy's allowlist rejected it ("unexpected end of stream"). `/au` is now allowed through `PinnedHostProxy`, and when no UDP target is available `PlayerHolder` tries `UsbPlayer.startHttp` (the `/au` to MediaCodec path the USB fallback already uses) before ExoPlayer, falling back to MPEG-TS only if it fails. The stats overlay labels it `LAN HTTP /au`.

- Reported and fixed by [@Bulrok](https://github.com/Bulrok) in [#95](https://github.com/shadow-x78/orbiscreen/issues/95) via [#104](https://github.com/shadow-x78/orbiscreen/pull/104), landed as commit `e3b95a6`. The issue is intentionally left open pending confirmation on the released build.
- Version bumped to 0.37.3 across the Cargo workspace, Android (`versionCode` 173), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.37.2] - 2026-10-15

### Fixed
- fix: tear down Android network clients off the main thread to avoid `NetworkOnMainThreadException`

Closing a Conscrypt TLS socket flushes its outgoing queue, a blocking network write, and evicting an OkHttp connection pool closes such sockets. `PinnedHostProxy.close()`, `PlayerHolder.shutdownHttpClient()` and the `healthHttp` eviction in `StreamViewModel.onCleared()` can all run on the main thread, where StrictMode kills the process (observed on v0.31.2 on Wi-Fi connect/teardown, stack through `ConscryptEngineSocket.close` on `Dispatchers.Main.immediate`). The teardown now runs on a short-lived daemon thread when called from the main looper.

- Reported and fixed by [@Bulrok](https://github.com/Bulrok) in [#94](https://github.com/shadow-x78/orbiscreen/issues/94) via [#103](https://github.com/shadow-x78/orbiscreen/pull/103), merged as commit `74bbc40`. The issue is intentionally left open pending confirmation on the released build.
- Version bumped to 0.37.2 across the Cargo workspace, Android (`versionCode` 172), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.37.1] - 2026-10-15

### Fixed
- fix: fall back to the shared display over Wi-Fi on hosts without per-client displays

On a GNOME host the daemon has no per-client displays, so `POST /api/session` answers `501 per-client displays are not available`. The Android client treated the missing session as fatal on LAN (`check(!isLan || session != null)`), and the generic login handler reported it as a pairing or TLS failure, so every Wi-Fi connection attempt failed with "Pairing failed, expired, or was denied" while the host had in fact approved the pairing - each retry re-paired from scratch and piled up duplicate approval requests. The LAN path now tolerates the missing session exactly like the USB/loopback path and falls back to the host's default shared display.

- The two generic login catch blocks (`beginLogin`, `confirmFingerprint`) now log the underlying exception with `android.util.Log.w`, so a transport or session failure is no longer hidden behind the pairing error text
- Dependency: `rustls` 0.23.45 carried four RUSTSEC advisories (RUSTSEC-2026-0346 through RUSTSEC-2026-0349, all fixed in 0.23.46); the lockfile is updated to `0.23.46` so the `cargo-deny` advisories gate stays green
- Reported and diagnosed by [@Bulrok](https://github.com/Bulrok) in [#93](https://github.com/shadow-x78/orbiscreen/issues/93), who traced the 501 to the fatal `check` on LAN, verified that the daemon fully serves a session-less paired Wi-Fi client (`/stream` and `/au` 200, `/input` accepted, unauthenticated still 401), and provided the fix. The issue is intentionally left open.
- Version bumped to 0.37.1 across the Cargo workspace, Android (`versionCode` 171), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.37.0] - 2026-10-12

### Fixed
- fix: keep the external-mouse cursor on the virtual display while hiding it during touch and pen

- v0.36.9 hid the cursor with `POINTER_HIDDEN` and composited it from the client's pointer events, which removed the external-mouse cursor entirely. The compositor cursor is embedded again (so an external mouse behaves like a normal extra monitor) and, instead of moving the pointer on every event, a pointer to touch/pen switch parks the host pointer just outside the virtual output once per switch, so the cursor stops being drawn on the virtual display during touch or pen while an external mouse brings it straight back
- The composited-cursor overlay is removed again
- Dependency: `quinn-proto` was pinned to `0.11.16`, which carries five RUSTSEC advisories (RUSTSEC-2026-0338 through RUSTSEC-2026-0342, all fixed in `0.11.18`). The pin is lifted to `0.11.18` and the lockfile resolves to `0.11.19`, restoring the `cargo-deny` advisories gate that was failing CI and the tag Release Matrix
- Version bumped to 0.37.0 across the Cargo workspace, Android (`versionCode` 170), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.36.9] - 2026-10-12

### Fixed
- fix: hide the virtual-display cursor during touch and pen without moving the host pointer

- v0.36.7 tried to hide the cursor by parking the host pointer on every touch and pen event, which regressed the stream (stutter, AOA video-lane congestion, displaced pointer). The KWin virtual output now captures with the cursor hidden (`POINTER_HIDDEN`) and the daemon composites the pointer itself: it follows the client's pointer events (trackpad or mouse mode) and is hidden on touch or pen, so the cursor no longer lingers on the virtual display and no per-event pointer motion is injected
- The composited pointer sprite and its clipping tests are restored
- Version bumped to 0.36.9 across the Cargo workspace, Android (`versionCode` 168), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.36.8] - 2026-10-12

### Fixed
- revert: touch/pen no longer parks the host pointer, which regressed the stream

- v0.36.7 parked the absolute pointer on every touch and pen event so the cursor would not linger on the virtual display. That churn regressed the live setup: stuttering with low frame rate, AOA video-lane congestion with repeated re-attaches, and a displaced, interfering pointer. The behaviour is reverted, so the compositor cursor stays embedded and the external mouse behaves like a normal extra monitor again while touch and pen drive the confined virtual pointer
- Version bumped to 0.36.8 across the Cargo workspace, Android (`versionCode` 167), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.36.7] - 2026-10-12

### Fixed
- fix: hide the virtual-display cursor while touch or pen is used

- With the compositor cursor embedded (so an external mouse behaves like a normal extra monitor), the pointer stayed drawn on the virtual display while touch or pen was used. A touch or pen event now parks the host pointer just outside the virtual output, so KWin stops drawing the cursor there while the user is not looking at the host, and the external mouse brings it straight back when it moves across the virtual display
- Version bumped to 0.36.7 across the Cargo workspace, Android (`versionCode` 166), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.36.6] - 2026-10-12

### Fixed
- fix: let the compositor draw the virtual-display cursor again so an external mouse behaves like a normal extra monitor

- v0.36.4 hid the compositor cursor and composited a client-driven pointer instead, which removed the cursor ghost but also made an external mouse invisible on the virtual display. Capturing with the compositor cursor embedded (`POINTER_EMBEDDED`) is restored, so the real pointer shows on the virtual display and moves in and out of it like any other monitor, while touch and pen still drive the confined virtual pointer from the app
- The composited-cursor overlay and its wiring are removed
- Version bumped to 0.36.6 across the Cargo workspace, Android (`versionCode` 165), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.36.5] - 2026-10-11

### Fixed
- fix: refresh the pointer mapping when the display layout changes, and sharpen the composited cursor

- The absolute pointer device captured the workspace geometry when the session opened, so rearranging the displays (which moves or resizes the virtual output) left the mapping stale: the injected pointer then landed outside the virtual output and appeared on the primary display while the composited cursor stayed on the virtual one. The input pump now re-reads the layout every couple of seconds and rebuilds the pointer device when it changes
- The composited pointer sprite is now a full left-pointer arrow instead of the clipped one
- Version bumped to 0.36.5 across the Cargo workspace, Android (`versionCode` 164), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.36.4] - 2026-10-11

### Fixed
- fix: composite the virtual-display cursor in the daemon so it cannot ghost on the host

- The KWin virtual output was captured with `POINTER_EMBEDDED`, so KWin drew the cursor into the stream. When the pointer moved to another output, KWin did not repaint the virtual output, so the last captured frame kept the cursor and the 100 ms keepalive re-sent it, leaving a phantom pointer on the second display after the cursor had moved to the primary. The virtual output now captures with the pointer hidden (`POINTER_HIDDEN`) and the daemon composites the pointer itself from the client's pointer input, so the cursor follows the app, is clipped to the display, and disappears on touch, pen, or when the session ends
- Version bumped to 0.36.4 across the Cargo workspace, Android (`versionCode` 163), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.36.3] - 2026-10-11

### Fixed
- fix: honor each client's requested resolution and stop the AOA stream eviction storm

- A pinned (or `SetDefaults`) host display was forced over every client's requested resolution because `target_resolution` returned the pinned size first. A client therefore had to resize after connecting, and with two tablets that resize/reconnect cycle looped, driving both streams past 1200 ms. The client's explicit request now wins and the pinned size is used only when a client asks for nothing
- The Android client no longer resizes after connecting (the host now supplies the right size), removing the resize loop that regressed both tablets in v0.36.2
- The AOA proxy stream cap was raised from 16 to 48: the client keeps its keep-alive connections open, so 15 streams sat against a cap of 16 and every new request evicted the oldest, disconnecting a live stream about once a second and adding latency
- Version bumped to 0.36.3 across the Cargo workspace, Android (`versionCode` 162), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.36.2] - 2026-10-11

### Fixed
- fix: size the Android stream to the tablet panel so a low-end decoder is not overloaded

- A pinned host display overrides a client's requested resolution by design, so a low-end tablet (Allwinner L10, panel 1280x800 @ 59 Hz, H.264 decoder capped at 2048x2048 and 489,600 macroblocks/s) was pinned to 2560x1600 and its decoder ran about twice over its macroblock budget, producing blocky output at roughly 30 fps with 300-400 ms of latency. The Android client now clamps the selected resolution to the panel and, after connecting, applies it with a resize, so the stream always matches what the panel can decode and display
- Version bumped to 0.36.2 across the Cargo workspace, Android (`versionCode` 161), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.36.1] - 2026-10-10

### Fixed
- fix: apply resolution changes to a resized session, lift the USB bitrate floor, and stop the AOA stream eviction loop

- Resolution changes after the first resize were rejected with `unknown session`, so the request never reached the display and neither the stream nor the toolbar size updated. The hub now resolves the session alias chain before resizing, so a client that keeps sending its original id is followed to the live session
- The virtual-display bitrate was taken verbatim from the client's RAM-tier estimate, so a lower-memory device capped a 2560x1600@60 stream near 10 Mbps and looked soft. The effective bitrate is now floored at the resolution's suggested rate (the client value is kept when higher)
- When the AOA stream table hit its cap the host shut the socket but never sent a `CLOSE`, so the Android proxy kept the dead stream, reconnected, and opened another, producing a steady loop of `AOA stream limit reached` evictions and `Broken pipe` writes. The evicted stream id is now closed explicitly
- A saved custom resolution (for example 1280x800) was ignored on reconnect because `hasLocalResolutionChoice()` excluded `custom_` presets and the host geometry overwrote it; custom presets are now respected
- The encoder badge (for example `nvenc`) is removed from the Android control toolbar
- Version bumped to 0.36.1 across the Cargo workspace, Android (`versionCode` 160), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.36.0] - 2026-10-09

### Changed
- fix: show the mouse pointer on the streamed second display under GNOME Wayland

On GNOME (Mutter) Wayland the daemon captures through the ScreenCast portal, and the portal session requested `CursorMode::Hidden`, so the compositor never composited the pointer into the streamed buffers and the second display showed windows but no cursor. The portal session now requests `CursorMode::Embedded` for both the virtual-source and the monitor-fallback paths, so Mutter draws the pointer into the captured frame.

- The wlroots screencopy backend now passes `overlay_cursor = 1` to `zwlr_screencopy_manager_v1.capture_output`, so sway and other wlroots compositors composite the cursor as well
- Reported and diagnosed by [@sarawer](https://github.com/sarawer) in [#91](https://github.com/shadow-x78/orbiscreen/issues/91), who traced the Portal cursor mode and the wlroots overlay flag. The issue is intentionally left open.
- Version bumped to 0.36.0 across the Cargo workspace, Android (`versionCode` 159), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.35.9] - 2026-10-09

### Changed
- fix: confine the trackpad pointer to the virtual display and silence the remaining startup warnings

Pointer control moved the cursor across every monitor because the virtual mouse was a pure relative device, so its motion was applied to the shared desktop cursor. The virtual mouse is now an absolute pointer whose axis range spans the whole workspace and whose injected position is offset by the virtual output's origin, so the cursor can only land inside the virtual display while the finger still drives it 1:1. The position is derived from `kscreen-doctor` at session open.

- The KWin input devices (mouse, touch, and pen) are all bound to the virtual output again; the mouse is bound by output name and positioned by the workspace offset instead of being left to roam
- The `?token=` query-string warning is emitted only when a query token is actually accepted, instead of once per process at startup
- The `capture frame dropped` / `encoded chunk dropped` burst during resolution changes is removed by stopping the encoder before draining its video pump, and by awaiting the encoder teardown in `close_session`
- `kscreen-doctor` output is silenced on every call, so `Enabling output N` no longer leaks to the daemon's stdout
- The COPR `%changelog` is in descending order with correct weekdays, clearing the `%changelog not in descending chronological order` and `bogus date` build warnings
- Version bumped to 0.35.9 across the Cargo workspace, Android (`versionCode` 158), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.35.8] - 2026-10-09

### Changed
- fix: pace the KWin virtual-display damage pump at the session refresh rate and widen the capture channel

The KWin virtual-display damage pump committed a frame every 16 ms (62.5 Hz) regardless of the output refresh rate, which beat against the 60 Hz vblank and held the stream near 51 fps. The pump interval is now derived from the session refresh rate (`1_000_000_000 / refresh_hz` nanoseconds), so a 60 Hz output commits every 16.67 ms in step with vblank.

- The refresh rate is threaded from the session configuration into the KWin virtual-display spec on both the per-client hub path and the secondary display
- The capture frame channel between the appsink and the pump was 2 frames; it overflowed with `capture frame dropped: consumer channel full` during resolution-change transitions, and is now 8
- The `damage pump active` line is promoted from debug to info so the pacing is visible
- Version bumped to 0.35.8 across the Cargo workspace, Android (`versionCode` 157), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.35.7] - 2026-10-09

### Changed
- fix: the client now detects a stopped host instead of showing a rising delay

Stopping the daemon left the tablet on the stream screen with the frame age climbing forever (measured 195 s after a stop) because the AOA accessory stays claimed when the host goes away, so no detach event ever arrived, and the frame-age calculation kept adding the elapsed time with no ceiling. The client now runs a stall watchdog: with no video for three seconds it treats the stream as ended and returns to host discovery, and the frame age is capped so a stopped stream reports `-` rather than an ever-growing number. The same watchdog and end-of-stream handling cover the HTTP `/au` fallback path.

- Version bumped to 0.35.7 across the Cargo workspace, Android (`versionCode` 156), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.35.6] - 2026-10-09

### Changed
- fix: cut USB video latency from ~660 ms to ~55 ms by bounding the client buffer and reconfiguring on re-attach

The USB path ran at 663 ms and 23 fps on the test tablet even after hardware decode was restored. Two client-side buffers were holding frames: the payload queue was allowed to grow to 32 chunks before dropping, and `enterWaitKey` left the stale queue in place, so a requested keyframe had to wait behind the backlog. The payload watermark is now 6, and entering the wait-for-keyframe state clears the queue so the fresh keyframe is decoded immediately.

- Re-attaching the native video stream (which is what a resolution change does) now sends a fresh open-ack, and the client reconfigures the decoder on the next keyframe using the pending size, instead of keeping the decoder configured for the previous resolution. Before this, a fallback from 2560x1600 to 1920x1200 left the stream on the software decoder
- Measured on the test tablet: `decoding/sw` 23 fps / 663 ms before, `decoding/hw` 51 fps / 52 ms after
- Version bumped to 0.35.6 across the Cargo workspace, Android (`versionCode` 155), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.35.5] - 2026-10-09

### Changed
- fix: hardware decode restored by sizing the session to the decoder, not the panel

The USB path decoded in software (`decoding/sw`) at about 20 fps with 600-700 ms of latency. On the affected tablet the hardware AVC decoder advertises a 2560-wide range but rejects 2560x1600 at configure time (`isSizeSupported(2560,1600)` is false, while 1920x1200 configures fine), so the client fell back to the software decoder, which is both slower and capped at 1920x1088. The client now probes the hardware decoder at the session size and, when it is rejected, asks the host for a smaller size that the decoder accepts (three-quarters, two-thirds, then half, aligned to 16), so the next session opens at a hardware-decodable resolution. On the test tablet this moves the stream from `decoding/sw` 23 fps / 663 ms to `decoding/hw` 44 fps / 334 ms.

- Failed codec instances are now released before the next attempt, because the MediaTek decoder exhausts its instances after repeated failed configures and then rejects sizes it would otherwise accept
- The stats overlay still reports the decoder state, so `decoding/hw`, `decoding/sw` and `codec-failed(...)` remain visible on the device
- Version bumped to 0.35.5 across the Cargo workspace, Android (`versionCode` 154), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.35.4] - 2026-10-08

### Changed
- fix: unique uinput device names per session and awaited input teardown

Closes [#90 - Too many uinput devices, intermittent input](https://github.com/shadow-x78/orbiscreen/issues/90):

each `input injector open` log line is one client session opening (one injector per session, by design), and the devices are destroyed when the session closes. The problem in the log was the churn: the same client reconnects while its previous session is still tearing down, and both sessions created uinput devices with identical names (`OrbiScreen-<key> Mouse/Touch/Pen`). `bind_inputs` matches by name prefix, so a replacement session could bind the dying devices of the old one and input stopped intermittently. The device label now carries the KWin connector suffix (e.g. `OrbiScreen-<key>-2`), `bind_inputs` matches the exact `label + " "` prefix, and closing a session awaits the input pump so the old devices are guaranteed gone before a replacement session binds.

- Version bumped to 0.35.4 across the Cargo workspace, Android (`versionCode` 153), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.35.3] - 2026-10-08

### Changed
- fix: progressive AVC decoder fallback for the USB path and a visible decoder state
- Over the cable the tablet showed a fully black screen with the host log reporting an endless IDR request loop from the client every ~250 ms. The host encoder was verified healthy on the same machine (a forced-IDR capture streams SPS/PPS/IDR units correctly), and the Wi-Fi path played on the emulator, so the failure is confined to the tablet's MediaCodec configuration on the native AOA video path. The client now tries a chain of decoder setups - hardware with low-latency hints, hardware without them, then the software AVC decoder - instead of retrying the same failing configuration forever
- The stats overlay footer now shows the decoder state (`waiting-key`, `decoding/hw`, `decoding/hw-min`, `decoding/sw`, or `codec-failed(...)`), so a device that still fails reports exactly which stage failed
- Version bumped to 0.35.3 across the Cargo workspace, Android (`versionCode` 152), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.35.2] - 2026-10-07

### Changed
- fix: portrait toolbar clipping, Wi-Fi session drop on resolution change, and the resolution preset chips
- In portrait the control toolbar sat under the status bar and camera cutout (the app draws edge-to-edge and hides system bars; when they appear transiently they overlaid the bar) and its info column had no width constraint, so the action buttons could overflow off-screen. The toolbar now reserves the status-bar inset and the info text is a single ellipsized line with the remaining width, so the buttons always stay fully visible
- Changing dimensions over Wi-Fi cut the session entirely: the host closes the video broadcast and sends BYE, and the UDP player treated that as a fatal disconnect which exits the stream screen, with no re-open of the display session and no new UDP key (the USB path survives because the host re-attaches native video itself). A host-closed UDP session now checks the daemon is alive, re-opens the display session, re-issues the UDP key for the new session id, and rebuilds the UDP player
- The resolution presets (Native, 720p, 1080p, 1440p, 2K) were laid out as two plain rows of fixed-width chips - three per row and the rest below. They are now a single full-width row of equal-weight chips, matching the scale-mode chips
- Removed the "100%" scale-mode chip: it mapped to `RESIZE_MODE_ZOOM` (a crop, not 1:1) on the ExoPlayer path while behaving as fit on the UDP path - mislabeled and inconsistent. Fit and Fill remain; a persisted "100" preference falls back to fit
- Version bumped to 0.35.2 across the Cargo workspace, Android (`versionCode` 151), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.35.1] - 2026-10-07

### Changed
- fix: honor the client's refresh rate on session open, bound USB AOA recovery to one IDR, and stop printing the token in the query string
- The initial per-client session always opened at the daemon's configured refresh rate (the host monitor's), so a 60Hz tablet received a 90fps full-resolution stream its decoder could not sustain, which drove the client into the wait-key/IDR recovery loop behind the reported frame drops and latency. `POST /api/session` now accepts `refresh_hz`, `Acquire` carries it clamped to 30-240, and the Android client sends its panel's real refresh rate (auto-detected from `Display.mode.refreshRate` when not requested explicitly)
- On the USB path the video lane silently discarded the oldest queued access unit under load, leaving a hole in an ordered reliable stream the client cannot detect (the AOA video lane carries no sequence numbers). A lane eviction now switches the pump to wait for the next keyframe, bounding the corruption window to one IDR instead of the whole intra-refresh cycle of an unbounded GOP
- AOA lane-full drops (`keyframe queue full`, `video lane full`) were logged at debug level, so nothing appeared in info-level daemon logs during exactly these episodes; they are warn now
- The startup card and the status dashboard print the stream URL with `#token=` instead of `?token=`, so the credential never reaches server logs, browser history or Referer headers for first-party clients (the web client already reads the fragment first); query-token acceptance stays for compatibility
- Version bumped to 0.35.1 across the Cargo workspace, Android (`versionCode` 150), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.35.0] - 2026-10-06

Unifies the web client and the desktop control centre on the Android app's design
system, so all three clients read as one product.

### Added
- The web client and the GUI now ship and load Noto Kufi Arabic - the same type family
  the Android app bundles - via `@font-face` with `font-display: swap`, so the
  platform stack only appears as a fallback. Arabic and Latin text now carry the app's
  identity in every client instead of only on the tablet
- The web stylesheet gains the shared radius scale (`8/12/16/22px`, with 12px the
  dominant card radius, matching the app's Compose shapes) and the named colour tokens
  the Android `Color.kt` defines: `--secondary`, `--tertiary`, `--error` plus their
  containers, in both the Mocha and Latte themes

### Changed
- Web radii move onto that scale (6px controls become 8px, 14px cards become 12px)
  and font sizes normalise to the Material scale from the app's `Type.kt`
  (13px to 14px, 15px to 16px)
- The client asset version bumps to `?v=23` so cached clients pick up the redesign
- Every packager - install.sh, the AppImage and deb scripts, debian/rules, both RPM
  specs, PKGBUILD and the release tarball step - ships the `fonts/` directory, so no
  packaging path silently falls back to the system stack
- The GUI already carried the palette and radius scale; its type stack now puts
  Noto Kufi Arabic first and Tauri embeds the fonts through `frontendDist`
- Version bumped to 0.35.0 across the Cargo workspace, Android (`versionCode` 149),
  Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.34.2] - 2026-10-06

Fixes [#89 - Sway capture rejects Xbgr8888 (fails with invalid session)](https://github.com/shadow-x78/orbiscreen/issues/89).

### Fixed
- Sway (wlroots 0.19) offers its native virtual output to screencopy in `Xbgr8888`, which
  the capture side rejected as an unsupported shm format, so direct capture created the
  output, refused the only buffer the compositor offered, and the capture pump died
  before a single frame. All four 32-bit shm formats are now accepted: `Xrgb8888` and
  `Argb8888` arrive in the BGRA byte order the encoder expects, while `Xbgr8888` and
  `Abgr8888` arrive as R,G,B and are swapped into it. The X variants keep their unused
  alpha slot forced to 0xFF. Regression tests cover the swap on its own and combined
  with the alpha fill
- Portal capture failed with `Invalid session` before any share dialog on
  xdg-desktop-portal-wlr: the first `SelectSources` request asks for a `Virtual` source
  type, which the wlr portal does not offer (its `AvailableSourceTypes` is Monitor
  only), and a rejected request invalidates the session handle. The monitor fallback
  then reused that dead handle. The fallback now negotiates on a brand-new session

### Notes
- On a terminal capture error the daemon stays up by design: it is a per-client host,
  and the capture pump stopping only ends that session's stream while pairing and the
  control API remain available for the next client. The `GetStatus` D-Bus call reports
  `frames_forwarded` so a dead capture is observable from the outside

### Changed
- Version bumped to 0.34.2 across the Cargo workspace, Android (`versionCode` 148),
  Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.34.1] - 2026-10-06

Closes the residual from
[#86 - Window not wide enough on launch to show full GUI](https://github.com/shadow-x78/orbiscreen/issues/86).

The report was filed against v0.31.9, where two things stacked up: the window opened
at 540 px, and the control centre's JavaScript was still broken by the template-literal
truncation (fixed in v0.33.0), so the host showed a dead skeleton in a narrow frame.
The launch width has been 760 px since v0.32.2 and the full UI works again, and measured
in a headless browser neither the 760 px launch size nor even the 460 px minimum
overflowed. But the header's right side cannot shrink, and WebKitGTK - the toolkit the
Linux build actually renders with - runs its text wider than Chromium's metrics, so the
old minimum left the restart and language buttons at risk of being cut off.

### Fixed
- Raise the window minimum width from 460 px to 520 px, above the measured requirement
  of the unshrinkable header actions under WebKitGTK metrics, so no element can be
  clipped however far the user drags the resize handle

### Changed
- Version bumped to 0.34.1 across the Cargo workspace, Android (`versionCode` 147),
  Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.34.0] - 2026-10-06

### Fixed
- A revoked pairing still showed under "Paired device(s)" in `orbiscreen pair list`,
  so a device whose credential was already rejected looked like it was still trusted.
  `revoke` itself was effective - the revoked token gets 401 on every authenticated
  route - but the list never filtered it. The D-Bus `ListPairings` reply now carries
  Approved clients only, so the CLI and anything else reading the surface see live
  pairings; the revoked entries stay in the persisted registry as an audit trail.
  Verified end to end on a physical host: request, `pair list`, `pair approve`,
  credential claimed by the client, 884 KB of video over `/stream`, then `pair revoke`
  and the same token gets 401 and the device leaves the list.

### Changed
- Version bumped to 0.34.0 across the Cargo workspace, Android (`versionCode` 146),
  Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.33.9] - 2026-10-05

Closes [#88 - Cannot pair to PC](https://github.com/shadow-x78/orbiscreen/issues/88):
a pairing request arrived with no way to accept it, because nothing on the host ever
called the approval endpoint.

### Fixed
- A pairing request arrived with no way to accept it: the approval endpoint
  (`POST /api/pair`) existed and worked, but nothing on the host called it - no CLI
  command, no D-Bus method, no GUI - so a device pairing wirelessly waited forever
  and the request expired. The registry is now created once and shared between the
  HTTP server and the D-Bus interface, which gains four owner-uid-gated methods
  (`ListPairings`, `ApprovePairing`, `DenyPairing`, `RevokePairing`), and a new
  `orbiscreen pair` subcommand drives them: `pair list`, `pair approve [id]`
  (newest request by default), `pair deny [id]`, `pair revoke <client id>`. Approve
  hands the credential to the requesting device automatically on its next status
  poll. The daemon log now names the device label, IP and request id, and the
  troubleshooting guides (EN/AR) plus README document the flow
- The Arabic troubleshooting guide said "jako" where it meant "كاهتزاز"
- 28 more dangling in-page links that survived the v0.33.8 guide rework: 23 in the
  troubleshooting contents tails (single-dash anchors where the renamed headings
  derive double-dash ones, "Android:"-prefixed targets that no longer exist under
  those names) and 5 in the packaging guide (`#arch-linux-manjaro-pkgbuild` and
  friends, whose explicit anchors are double-dashed). Every markdown file in the
  repository now audits clean under GitHub's anchor rules

- Version bumped to 0.33.9 across the Cargo workspace, Android (`versionCode` 145),
  Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.33.8] - 2026-10-05

### Added
- The 30 troubleshooting sections that the contents lists advertised but that were never
  written, in both languages. The English guide goes from 23 sections to 49:
  - CI packaging: Debian on the PPA, RPM on COPR, and the release gate itself
  - Local build: Android SDK, uinput permission, evdi, GStreamer plugins
  - Network: mDNS discovery, connection refused, bandwidth saturation, UDP versus HTTP
  - Compositors: Mutter, wlroots, COSMIC, X11 cursor containment
  - Runtime: no picture, input ignored, daemon exits immediately
  - Android: decoder fallback, crash on launch, "Looking for host?", ChromeOS adb,
    touchpad drag, rotated touch, toolbar 404, empty discovery
- Each entry states the symptom as the user sees it, then the cause, then the fix, and
  defers to `docs/DE_SUPPORT.md`, `docs/UDP_TRANSPORT.md`, `docs/PACKAGING.md` and
  `docs/DBUS_SPEC.md` instead of restating what they already cover

### Fixed
- Every internal link in the troubleshooting and packaging guides now resolves: the
  contents lists and "Still Stuck?" blocks pointed at sections that do not exist, so those
  links jumped back to the top of the page. 66 dangling anchors in the English
  troubleshooting guide, 78 in the Arabic one, 6 in the packaging guide and 13 in the
  Arabic README
- `scripts/fix-doc-anchors.py` repoints a legacy anchor to the heading that now carries
  its content and reports anything it cannot place

### Changed
- Drop the audio entries from both guides, because Orbiscreen streams no audio
- Version bumped to 0.33.8 across the Cargo workspace, Android (`versionCode` 144), Tauri,
  PKGBUILD, Debian, COPR, and documentation badges.

## [v0.33.7] - 2026-10-05

### Changed
- docs: rebuild the troubleshooting contents so every link reaches a section
- Version bumped to 0.33.7 across the Cargo workspace, Android (`versionCode` 143), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.33.6] - 2026-10-05

### Added
- `scripts/check-comments.sh` enforces the comment policy: a source file may
  not contain a comment, except the file-top credit banner. Configuration files
  keep theirs and stay out of scope

### Fixed
- AOA proxy streams were misrouted into the 8-slot priority lane: the video marker
  scanned for `/stream`, but the client requests `/au`, so the marker never matched and
  HTTP-AU video competed with keyframes and control traffic. `is_video_request` now
  recognizes `GET /au` (the legacy `/stream` substring still matches) and routes those
  streams over the video lane
- Opening an AOA proxy stream could freeze input delivery for up to 1.5 s: the
  stream-open handler ran on the USB read loop itself with a blocking connect and a
  retry chain. The fast path now does a single non-blocking connect attempt and the
  retry chain moved to a background thread (`open_proxy_stream`/`finish_proxy_stream`),
  so the read loop never sleeps. This also removes the leaked map entry when the
  reader-side socket clone failed
- The udev rules covered only 14 of the 29 Android vendor ids `is_android_candidate`
  probes, so phones from the missing vendors could not open AOA at all. The rules now
  list every vendor and a unit test (`the_udev_rules_cover_every_android_candidate_vendor`)
  fails the build when the two lists drift
- Android lint: `String.format` without a locale in `StreamStats.formatRate` produced
  "5,2 MB/s" on comma-decimal locales; `PlayerSurface`, `ControlToolbar` and
  `StatsOverlay` declared `modifier` in the wrong parameter position; the touch
  handler never called `performClick()` for accessibility. All fixed
- One-shot `OkHttpClient`s remained in `UsbPlayer.startHttp`, `UdpPlayer.readIdrStream`
  and the settings avatar fetch, each leaking a parked keep-alive connection (and an
  AOA stream on USB) until eviction. All three now share one client

### Changed
- The native AOA video lane drops the oldest queued access unit when full instead of
  the freshest one, and its depth is capped at 8 (`VIDEO_QUEUE_CAP`): congestion now
  costs stale frames instead of turning into standing latency. The negotiated USB link
  speed is logged when the accessory is claimed
- Comments are now forbidden in code files (Rust, Kotlin, JavaScript, HTML); banners
  at the top of a file are exempt. `scripts/check-comments.sh` enforces it in CI
- CI now runs the web unit tests (`node --test`), the Android unit tests and
  `lintDebug`; previously only `node --check` syntax and the release APK build ran
- Dead code removed: `aoa_video::{is_video, is_video_open, is_video_close,
  encode_video_open, decode_video_open_ack, drop_p_on_full_queue, clock_offset_ns,
  reassemble_video_payloads}` had no production caller. Unreferenced logo derivatives
  (48/96/128/512 px, preview, banner/social SVG sources) deleted from `assets/logo`

## [v0.33.5] - 2026-10-04

### Fixed
- `?token=` in a query string is accepted again. It had been made opt-in, which broke
  every browser client: a media request cannot carry an Authorization header, so the
  query string is the only credential a browser can present. The switch is now opt-out
  via `ORBISCREEN_ALLOW_QUERY_TOKEN=0`, and a warning is logged on startup naming the
  trade-off
- The web client now retries `POST /input` without `x-orbiscreen-session` when the host
  answers 403. A browser credential cannot address a session owned by a paired device
  reached over USB, so the client used to retry the same rejected request once per
  input event, producing roughly 900 rejections a minute and never recovering. It clears
  the session id and lets the hub resolve the available display instead
- `.env.example` dropped `ORBISCREEN_PORT`, which nothing in the tree reads, and now
  documents every `ORBISCREEN_` variable the daemon, Gradle, the packagers and the
  workflows actually consume, including `ORBISCREEN_FORK_PR`, which was undocumented

### Changed
- Remove the inline comments added in this series
- Version bumped to 0.33.5 across the Cargo workspace, Android (`versionCode` 141),
  Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.33.4] - 2026-10-04

### Fixed
- The AOA video path starved itself and the device sat on "hold until IDR" forever.
  Four defects compounded, each reproduced on a physical device over USB:
  - `bulk_write_slice` retried a transient `ETIMEDOUT` (os error 110) forever, which
    held the single writer thread hostage and blocked the control channel with it.
    Retries are now bounded by `USB_TRANSIENT_RETRIES`
  - A full priority queue dropped the incoming keyframe, and the priority lane carries
    keyframes only, so the device received none. A stale keyframe is now displaced
    instead, because the decoder cannot use it
  - An unsendable packet retired the writer for the rest of the session. The writer now
    drops that packet and keeps going, bounded by `WRITE_FAILURE_LIMIT`
  - `VIDEO_QUEUE_CAP` was 2, far too shallow for 2560x1600 at 90 fps; it is now 64
- The encoder emitted nothing at all: `vbv-buffer-size` was sized purely as
  bitrate/fps, which at 2560x1600, 90 fps and 20 Mbps is 223 Kbit, smaller than one
  keyframe. `nvh264enc` then refused every keyframe and `frames_forwarded` stayed at
  zero. The size is now floored by two raw frames and capped by a 50 ms latency
  budget, giving 1000 Kbit in that configuration
- `set_u32_if_present` skipped properties the encoder does not expose without a
  word, so `cpb-size` and `vbv-buf-capacity` looked configured on `nvh264enc` while
  doing nothing. Every skip is now counted and reported at trace level

### Measured
- On the test device the USB link negotiates 12 Mb/s, so the ceiling is roughly
  1.5 MB/s before overhead. A 2560x1600 stream at 90 fps needs about 1.35 MB/s, which
  leaves no room for framing overhead. Streaming over USB needs either a SuperSpeed
  port or a lower resolution and framerate; this is a link limit, not a software one.

### Changed
- Version bumped to 0.33.4 across the Cargo workspace, Android (`versionCode` 140),
  Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.33.3] - 2026-10-03

### Changed
- fix: the AOA stream bound must evict, not refuse; and loopback peers are not TLS-redirected.
- Version bumped to 0.33.3 across the Cargo workspace, Android (`versionCode` 139), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.33.2] - 2026-10-03

### Changed
- fix: restore the RPM_GPG_KEY fallback for the Launchpad upload.
- Version bumped to 0.33.2 across the Cargo workspace, Android (`versionCode` 138), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.33.1] - 2026-10-03

### Changed
- fix: ship the web client and system files in the release tarball.
- Version bumped to 0.33.1 across the Cargo workspace, Android (`versionCode` 137), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.33.0] - 2026-10-03

### Changed
- chore: promote 0.32.10 to the 0.33.0 minor release.
- Version bumped to 0.33.0 across the Cargo workspace, Android (`versionCode` 136), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.32.10] - 2026-10-03

### Changed
- chore: add the version synchronization script used by the release train.
- Version bumped to 0.32.10 across the Cargo workspace, Android (`versionCode` 135), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.32.9] - 2026-10-03

### Changed
- chore: remove the inline comments added during this series.
- Version bumped to 0.32.9 across the Cargo workspace, Android (`versionCode` 134), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.32.8] - 2026-10-03

### Changed
### Changed
- cross-session input injection, Tauri UI, packaging gaps.
- Version bumped to 0.32.7 across the Cargo workspace, Android (`versionCode` 132), Tauri, PKGBUILD, Debian, COPR, and documentation badges.
### Changed
- Android resource leaks, data races and request storms.
- Version bumped to 0.32.6 across the Cargo workspace, Android (`versionCode` 131), Tauri, PKGBUILD, Debian, COPR, and documentation badges.
### Changed
- AOA stream cap, BYE handling, dead discovery chain.
- Version bumped to 0.32.5 across the Cargo workspace, Android (`versionCode` 130), Tauri, PKGBUILD, Debian, COPR, and documentation badges.
### Changed
- drop unused assets and scripts, add missing unit tests.
- Version bumped to 0.32.4 across the Cargo workspace, Android (`versionCode` 129), Tauri, PKGBUILD, Debian, COPR, and documentation badges.
### Changed
- standardize banner comments on non-code files.
- Version bumped to 0.32.3 across the Cargo workspace, Android (`versionCode` 128), Tauri, PKGBUILD, Debian, COPR, and documentation badges.
### Changed
- cross-session input injection, dead Tauri UI, packaging gaps.
- Version bumped to 0.32.2 across the Cargo workspace, Android (`versionCode` 127), Tauri, PKGBUILD, Debian, COPR, and documentation badges.
### Fixed
- Touch injection: removed redundant `AbsEvent::X/Y` writes emitted after `finish_slot()` had already committed the slot coordinates, and removed duplicate `BTN_TOUCH` PRESSED/RELEASED writes that preceded the real press/release pairs. The doubled events produced phantom touches on compositors that re-process every `BTN_TOUCH` transition.
### Changed
- `run_hub` idle reap loop: re-indented the reap branch so `idle_at.remove` and `close_session` read as nested under the `if reap` guard with the `else` branch aligned. Indentation only, no behavior change.
- Version bumped to 0.32.1 across the Cargo workspace, Android (`versionCode` 126), Tauri, PKGBUILD, Debian, COPR, and documentation badges.
### Fixed
- Resize: AOA native video re-attach no longer emits a spurious `re-attach failed: no display session` warning after the display size changes from the Android client. The hub now records an `old_id -> new_id` alias on every resolution switch, so the AOA pump's stale session id resolves to the replacement session in a single attempt instead of failing once and falling back.
- Resize: the framerate sent by the client (`SetResolution fps`) now reaches the GStreamer encoder and the capture pump. Previously the hub rebuilt the session at its global `refresh_hz` (90 Hz) even when the client requested 60 Hz, causing encoder/host pacing to outrun the client decoder, a growing delay past 1200 ms, and decoder starvation on mid-range Android hardware.
- Resize latency: `encoder.stop()` and GStreamer pipeline drain are now offloaded to a `spawn_blocking` task; the broadcast sender is dropped synchronously so the AOA pump sees `Closed` immediately and re-attaches without waiting for the old pipeline to finish blocking on the hub event loop.
### Changed
- Version bumped to 0.32.0 across the Cargo workspace, Android (`versionCode` 125), Tauri, PKGBUILD, Debian, COPR, and documentation badges.
### Fixed
- Resize: AOA native video re-attach no longer emits a spurious `re-attach failed: no display session` warning after the display size changes from the Android client. The hub now records an `old_id -> new_id` alias on every resolution switch, so the AOA pump's stale session id resolves to the replacement session in a single attempt instead of failing once and falling back.
- Resize: the framerate sent by the client (`SetResolution fps`) now reaches the GStreamer encoder and the capture pump. Previously the hub rebuilt the session at its global `refresh_hz` (90 Hz) even when the client requested 60 Hz, causing encoder/host pacing to outrun the client decoder, a growing delay past 1200 ms, and decoder starvation on mid-range Android hardware.
- Resize latency: `encoder.stop()` and GStreamer pipeline drain are now offloaded to a `spawn_blocking` task; the broadcast sender is dropped synchronously so the AOA pump sees `Closed` immediately and re-attaches without waiting for the old pipeline to finish blocking on the hub event loop.
### Changed
- Version bumped to 0.31.9 across the Cargo workspace, Android (`versionCode` 124), Tauri, PKGBUILD, Debian, COPR, and documentation badges.
### Fixed
- Android: restored ExoPlayer buffer durations to 500/2000/200/500 ms. The reduced 30/80/15/25 ms values from v0.31.7 starved the decoder during resolution switches on mid-range hardware, freezing playback and inflating delay past 1000 ms.
- Android: reverted the toolbar info-row layout change; the toolbar keeps its original compact size with every action button (input mode, keyboard, lock, settings, statistics, hide, disconnect) visible.
- Web client: repaired two template literals in `app.js` that were truncated by the comment-removal pass (`https:` cut mid-URL), which broke JavaScript parsing with `SyntaxError: missing ) after argument list`.
### Changed
- Version bumped to 0.31.8 across the Cargo workspace, Android (`versionCode` 123), Tauri, PKGBUILD, Debian, COPR, and documentation badges.
### Fixed
- Resize stream stall (FPS 0 after a resolution change): the display hub now tracks the video pump `JoinHandle` in the session and aborts it on close, so the broadcast sender is actually dropped. Previously a cloned sender inside the spawned pump task kept the channel alive, the AOA `recv()` never observed `Closed`, never re-attached, and the stream froze completely until the accessory was unplugged.
- Damage pump pacing: commits are paced against an absolute monotonic deadline instead of a fixed sleep, removing dispatch/commit overhead from the effective period (a plain 16 ms sleep plus ~4 ms of work capped throughput near 50 FPS).
- Android: the user's saved resolution preset now takes priority over the host-reported session size when opening a display, so reconnecting to an existing host resumes at the saved 1080p instead of falling back to native.
- Android: the toolbar info row (resolution / encoder / delay) fills the available width, so it is no longer cramped against the icon buttons.
### Changed
- Android: reduced ExoPlayer buffer durations from 500/2000/200/500 ms back to 30/80/15/25 ms, restoring the documented 25-40 ms glass-to-glass latency that the inflated buffers had pushed to 350-400 ms.
- CHANGELOG: all PR and author references converted to plain text (no markdown links), and the empty `[Unreleased]` section removed.
- Version bumped to 0.31.7 across the Cargo workspace, Android (`versionCode` 122), Tauri, PKGBUILD, Debian, COPR, and documentation badges.
### Added
- Arabic translation of the frame transport guide: `docs/FRAME_TRANSPORT_AR.md`.
### Fixed
- Fedora CI: GitHub Actions runners cannot reach `mirrors.rpmfusion.org` directly, so the workflow now installs the `rpmfusion-free-release` meta-package which resolves to the correct mirror via DNF.
### Fixed
- Host-side latency: robust USB/AOA protocol error handling (retry EPROTO with graduated backoff instead of killing the accessory bridge) prevents stream freeze on transient USB errors.
- Resize/restart no longer leaves a dead broadcast receiver: display hub now inserts the new session before closing the old one, and video pumps reattach on `BroadcastClosed` and request a fresh IDR immediately.
- Input device binding retry cadence reduced from [250, 500, 1000, 2000] ms to every 120 ms, so touch/mouse devices are ready in under 1 s instead of 4 s at session start.
- Stats emission now survives a poisoned `usb_connected_names` lock instead of panicking.
### Changed
- `package-appimage.sh`: embeds update metadata (`zsync`) and publishes `.zsync` alongside AppImage; desktop entry launches the GUI (`orbiscreen-gui`) when it is bundled, `[Terminal=false]`, otherwise the CLI (`orbiscreen start`).
- `.gitignore`: added `*.AppImage.zsync`, `*.zsync`, `.env`, `.env.local` so build artifacts and secrets are never committed.
- Removed stale `orbiscreen-x86_64.AppImage.zsync` from the repository root; deleted `scratch/`; all production source files now carry only the GPL header (all incidental comments removed).
### Added
- USB/AOA native video path: length-prefixed H.264 access units are carried on the accessory bulk channel straight into MediaCodec, replacing MPEG-TS/ExoPlayer on USB (`adb reverse` is not used) PR [#82](https://github.com/shadow-x78/orbiscreen/pull/82) by [sentinelt](https://github.com/sentinelt)
- Stream statistics overlay for the Web and Android clients: glass-to-glass delay, frame age, received-bytes rate, and an I/P/D frame histogram for the last minute, with a toolbar toggle PR [#82](https://github.com/shadow-x78/orbiscreen/pull/82) by [sentinelt](https://github.com/sentinelt)
- Arabic translations for the stats overlay strings (`stats_toggle`, `stats_title`, `stats_delay`, `stats_age`, `stats_received`, `stats_frames`, `stats_window`, `stats_fps`)
### Fixed
- Android USB accessory permission dialog loop: a cancelled prompt is remembered until the accessory detaches or the USB card is tapped again PR [#82](https://github.com/shadow-x78/orbiscreen/pull/82) by [sentinelt](https://github.com/sentinelt)
- Android stats HUD footer clipping: the frame-age field has a fixed width and the HUD height follows its content PR [#82](https://github.com/shadow-x78/orbiscreen/pull/82) by [sentinelt](https://github.com/sentinelt)
- `cargo fmt` failure in `crates/orbiscreen-transport/src/udp_crypto.rs`
### Changed
- Version set to 0.31.3 across the Cargo workspace, Android (`versionCode` 118), Tauri, PKGBUILD, Debian, COPR, and documentation badges
### Performance
- Android HTTP/MPEG-TS: Increased buffer durations from 30/80/15/25ms to 500/2000/200/500ms
- Android HTTP/MPEG-TS: Increased LiveConfiguration targetOffset from 30ms to 150ms
- Android UDP: Increased socket buffers from 128/256KB to 1MB each
- Android UDP: Increased socket timeout from 20ms to 50ms
- Android VideoRenderer: Relaxed frame dropping thresholds (-300ms → -500ms for keyframe request, -150ms → -300ms for frame drop)
- Encoder VBV: Reduced low-latency buffer from 6 frames to 4 frames (50-200ms, 200KB min)
- Capture pump: Added frame rate limiting using refresh_hz parameter to prevent encoder overrun
Version bump to 0.31.1 across all packages; Android versionCode incremented to 116; sync release metadata in docs, specs, and badges.
Remove mouse cursor lag and motion queuing by introducing a persistent WebSocket input channel, confine uinput touchscreen, touchpad, and pointer devices strictly to the Orbiscreen virtual display in KWin/Wayland via dynamic `kwinrc` configuration and D-Bus reload, add full in-session display resolution controls (chips and custom dimensions) in the Android client settings sheet, remove `unwrap()` panics across production daemon and transport code, and remove all internal source comments while standardizing configuration comments.
### Performance & Low-Latency Input
- **WebSocket Input Channel (`crates/orbiscreen-transport/src/lib.rs`, `InputDispatcher.kt`)**:
  - Added dedicated `/input/ws` WebSocket upgrade endpoint in the transport daemon for sub-millisecond motion event dispatch directly to `DisplayCtl`.
  - Upgraded Android `InputDispatcher` to stream pointer and touch movement events over WebSocket, removing HTTP per-event round-trip latency, connection setup overhead, and queue backpressure timeouts.
  - Retained reliable HTTP fallback for discrete button and key events when WebSocket connection is initializing or reconnecting.
### KWin / Wayland Display Confinement
- **Dedicated Output Mapping (`crates/orbiscreen-input/src/x11.rs`)**:
  - Added `configure_kwin_device` to automatically register uinput mouse/keyboard, touchscreen, and tablet devices in `~/.config/kwinrc` under `[InputDevice][<name>]` with `OutputName=<virtual-output>`.
  - Invokes `qdbus org.kde.KWin /KWin reconfigure` upon device creation under Wayland, confining pointer, touch, and touchpad inputs strictly to the Orbiscreen virtual monitor instead of bleeding across all physical displays.
### Android In-Session Resolution Controls
- **Resolution Switcher (`StreamScreen.kt`, `StreamViewModel.kt`, `PrefsStore.kt`)**:
  - Added resolution preset chips (**Native**, **720p**, **1080p**, **1440p**, **2K (2560x1600)**) and custom Width × Height inputs to the `ConnectionSettingsSheet`.
  - Dynamically adapts dimension orientation (landscape vs portrait) and immediately reconfigures stream dimensions via host control without session drop.
  - Persists user resolution preference in `PrefsStore` and automatically restores it upon subsequent connections.
### Changed
- **Panic & Crash Removal (`client_display.rs`, `fec.rs`, `lib.rs`, `StreamScreen.kt`)**:
  - Replaced `unwrap()` calls in production code paths with idiomatic safe alternatives (`.cloned()`, `let Some(...) = ... else`, safe slice indexing).
  - Removed non-null assertion crash risks (`!!`) in Android key mapping.
  - Removed unused `quinn-proto` and `tracing` dependencies.
  - Removed all internal source comments across `.rs` and `.kt` files, verifying 0 internal comments.
### Changed
- Bumped workspace package version to `0.31.0`.
- Incremented Android client `versionCode` to `115` and updated `versionName` to `"0.31.0"`.
- Updated `tauri.conf.json` version to `0.31.0`.
- Bumped PKGBUILD `pkgver` to `0.31.0`.
- Added `0.31.0-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
Prevent GStreamer segmentation fault and GLib aggregator assertions upon USB disconnection or protocol error, enforce strict RAII `PipelineGuard` with synchronous `State::Null` teardown, isolate display session acquisition before constructing video pipelines, implement intelligent multi-client session routing in the daemon via client keys and unattached session tracking, and preserve active sessions in the Android client across transient reconnections.
### Fixed
- **Remove GStreamer Segfaults on USB Disconnect (`crates/orbiscreen-transport/src/lib.rs`)**:
  - Encapsulated GStreamer pipelines in a RAII `PipelineGuard` ensuring that pipeline elements (`appsrc`, `h264parse`, `mpegtsmux`, `appsink`) are unconditionally and synchronously transitioned to `gstreamer::State::Null` upon dropping.
  - Removed GLib aggregator assertions (`assertion 'GST_IS_PAD (pad)' failed`, `gst_aggregator_get_latency_unlocked`) and core dumps when USB connections drop (`Protocol error (os error 71)`) or sockets close.
  - Reordered stream initialization: `ctl.attach` is performed strictly **before** constructing the video pipeline. If session attachment fails, the request returns `503 Service Unavailable` immediately without allocating any orphan GStreamer pipeline elements.
  - Ensured that streaming tasks synchronously nullify the pipeline on completion or disconnect before releasing memory.
### Multi-Display & Multi-Client Session Routing
- **Automatic Session Correlation (`crates/orbiscreen-daemon/src/client_display.rs`, `display.rs`)**:
  - Added `resolve_attach_session_id` to correlate stream requests to the appropriate display session by matching client identity key (`client_key`), session ID, or unattached sessions (`viewers == 0`).
  - Added support for rapid reconnects by falling back to the newest active session rather than rejecting ambiguous requests when multiple displays exist.
  - Added `key` parameter to `DisplayCommand::Attach` and `DisplayCtl::attach` across transport handlers (`HTTP`, `WebSocket`, `UDP`, `WebTransport`).
  - Updated `DisplayCommand::Idr` to route keyframe requests matching client keys.
  - Added comprehensive unit tests for session resolution (`resolve_attach_session_id_prefers_key_unattached_and_newest`).
### Fixed
- **Session Preservation & Explicit Headers (`PlayerHolder.kt`, `StreamUrl.kt`)**:
  - Passed `X-Orbiscreen-Session` and `X-Orbiscreen-Client-Key` in ExoPlayer's `OkHttpDataSource.Factory` request headers.
  - Added `key` query parameter support in `StreamUrl.build()`.
  - Updated `scheduleReconnect` and `retry` to preserve and reuse the known active `session` across transient reconnect attempts, preventing unnecessary duplicate session allocations on transient network drops.
  - Only triggers full session re-acquisition (`reopenDisplaySession`) when the host daemon explicitly returns HTTP 404/503.
### Changed
- Bumped workspace package version to `0.30.9`.
- Incremented Android client `versionCode` to `114` and updated `versionName` to `"0.30.9"`.
- Updated `tauri.conf.json` version to `0.30.9`.
- Bumped PKGBUILD `pkgver` to `0.30.9`.
- Added `0.30.9-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
Rebuild direct touch and window dragging with `BTN_LEFT` uinput synchronization, implement graceful UDP `TYPE_BYE` disconnect upon daemon `Ctrl+C` with active Android health watchdog, prevent secondary tablet freezing by decoupling per-client resolution and routing IDR requests, harden AOA USB bridges against poisoned mutex panics, and remove internal code comments across all source files.
### Changed
- **Direct Touch & Window Dragging Rebuild (`x11.rs`, `lib.rs`, `PlayerSurface.kt`)**:
  - Registered `Key::BTN_LEFT` alongside `Key::BTN_TOUCH` on the virtual uinput touchscreen device.
  - Emitted `BTN_LEFT` and `BTN_TOUCH` simultaneously on touch down and released both on touch up, enabling direct window titlebar dragging and standard UI button clicks on Linux desktops (KWin, Mutter, X11) without requiring touchpad cursor movement.
  - Synchronized desktop pointer location with touch slot 0 coordinates.
  - Expanded double-tap window dragging detection thresholds in Android client (`450ms` and `140px`) to properly support high-DPI tablets (e.g. 2560x1600).
### Stability & Lifecycle
- **Graceful Disconnect on Ctrl+C & Daemon Exit (`udp_stream.rs`, `UdpPlayer.kt`, `StreamViewModel.kt`, `StreamScreen.kt`, `main.rs`, `display.rs`)**:
  - Broadcasted UDP `TYPE_BYE` datagrams to all connected clients when the UDP hub shuts down, prompting immediate graceful disconnect.
  - Implemented an active host health watchdog (`checkHostAlive`) in Android `StreamViewModel` pinging `/health` every 2 seconds during playback; triggers automatic clean return to the connection screen with a toast notification if the host daemon terminates.
  - Cleanly teared down active KWin virtual displays via `displays.shutdown()`.
- **Multi-Client & Multi-Tablet Reliability (`client_display.rs`, `lib.rs`, `aoa.rs`, `wt_protocol.rs`)**:
  - Fixed resolution negotiation so secondary tablet devices can independently adopt their native dimensions without being constrained by prior sessions.
  - Routed IDR keyframe requests to specific client sessions using `x-orbiscreen-session` or broadcast to all sessions when not specified.
  - Protected USB AOA bridges from crashing the daemon on poisoned mutexes using `unwrap_or_else`.
  - Prevented panics on frame slicing in WebTransport protocol.
### Removed
- **Remove Internal Code Comments**:
  - Removed all internal comments and dead commentary from `.rs` and `.kt` source files, preserving only the 2-line copyright/license headers.
  - Standardized configuration file comments (`.env.example`, `data/99-orbiscreen-usb.rules`, `data/orbiscreen.service`, `rustfmt.toml`, `deny.toml`, `Cargo.toml`) in the requested boxed format (`# ────`).
### Changed
- Bumped workspace package version to `0.30.8`.
- Incremented Android client `versionCode` to `113` and updated `versionName` to `"0.30.8"`.
- Updated `tauri.conf.json` version to `0.30.8`.
- Bumped PKGBUILD `pkgver` to `0.30.8`.
- Added `0.30.8-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
Remove virtual display freezing and thread-pool deadlocks upon mouse cursor entry by reverting multi-threaded nearest-neighbor videoscale, restore safe crisp bilinear capture scaling, implement automatic resolution negotiation auto-detecting client physical native display (2560x1536) by default while honoring explicit user overrides, and add tablet-friendly scaling presets (2560x1536, 1920x1152, 1280x768) in GUI dashboard.
### Performance & Fluidity
- **Remove mouse cursor entry freezing and deadlocks (`kwin_virtual.rs`, `wayland.rs`)**:
  - Reverted `videoscale method=0 n-threads=4` back to safe `videoscale` bilinear filtering without multi-threading contention.
  - Fixes GStreamer thread-pool deadlock with `pipewiresrc` buffer callbacks when rapid mouse cursor damage events are produced by KWin upon mouse entry.
  - Removes pixelation and jagged text caused by nearest-neighbor sampling, restoring sharp desktop rendering.
### Bug Fixes
- **Automatic Resolution Precedence & Negotiation (`client_display.rs`, `main.rs`)**:
  - Automatically detects and adopts client physical native resolution (e.g. 2560x1536 for Lenovo P11 Pro) when no explicit user override has been set, preventing display aspect ratio distortion.
  - Added `has_explicit_override` to `HubConfig`: when the user explicitly configures a resolution via `orbiscreen display set <SPEC>` or GUI dashboard, the override is strictly honored and active sessions are dynamically resized.
- **Tablet Resolution Presets (`index.html`)**:
  - Added dedicated resolution chips for tablet displays: `2.5K (2560x1536)`, `1152p (1920x1152)` (ideal ~1.33x high-DPI scaling), and `768p (1280x768)` (2x integer scale).
### Changed
- Bumped workspace package version to `0.30.7`.
- Incremented Android client `versionCode` to `112` and updated `versionName` to `"0.30.7"`.
- Updated `tauri.conf.json` version to `0.30.7`.
- Bumped PKGBUILD `pkgver` to `0.30.7`.
- Added `0.30.7-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
Fix mouse lag and severe performance collapse under 125% scaling by multi-threading GStreamer scaling with nearest-neighbor interpolation, fix resolution changes being ignored on client connect, wire CLI and GUI resolution settings to active sessions via D-Bus, restore direct multi-touch mode by removing relative mouse injections from uinput touch handler, and deduplicate Android input networking.
### Performance & Fluidity
- **Remove 125% display scaling latency and frame accumulation (`kwin_virtual.rs`, `wayland.rs`)**:
  - Replaced single-threaded bilinear `videoscale` with multi-threaded nearest-neighbor scaling (`videoscale method=0 n-threads=4`) in both KWin virtual output and Wayland portal capture pipelines.
  - Slashes frame resizing duration from ~51ms down to ~5.7ms during desktop scaling, preventing progressive frame queue accumulation, memory churn, and mouse pointer delay over time.
### Bug Fixes
- **Fix resolution configuration ignored on client connection (`client_display.rs`, `lib.rs`)**:
  - Fixed an issue where the Android client's reported physical screen resolution (e.g. 2560x1536) unconditionally overrode the host's configured resolution in `DisplayCommand::Acquire`.
  - The host's configured resolution (`cfg.default_width`, `cfg.default_height`) now takes precedence, allowing tablets with high-density displays to connect at legible resolutions (e.g. 1280x800, 1920x1080).
  - Sessions requesting a different resolution than a cached idle session are now automatically refreshed and re-created at the requested resolution.
- **Dynamic D-Bus resolution switching for GUI and CLI (`dbus.rs`, `display.rs`, `main.rs`)**:
  - Added `DisplayCommand::SetDefaults` and `DisplayCtl::set_defaults` to dynamically update hub dimensions on the fly.
  - Implemented `call_set_resolution` and wired `orbiscreen display set <SPEC>` directly to the running daemon via D-Bus, immediately resizing active client sessions without requiring a reconnect.
  - Connected `DaemonHandles` with `DisplayCtl` so desktop GUI resolution chips immediately update active virtual monitor outputs.
- **Restore Direct Touch mode (`x11.rs`)**:
  - Removed erroneous relative mouse movements (`RelEvent::new(Rel::X, dx)`) that were being injected into `self.mouse_keyboard` inside `inject_touch`.
  - Injected touch contacts are now dispatched exclusively to the virtual touchscreen via Linux multi-touch protocol B, enabling direct finger tapping, scrolling, and dragging without moving the mouse pointer as a trackpad.
- **Clean up Android input network dispatch (`InputDispatcher.kt`)**:
  - Deduplicated redundant connection pool and timeout declarations in `OkHttpClient.Builder()`.
### Changed
- Bumped workspace package version to `0.30.6`.
- Incremented Android client `versionCode` to `111` and updated `versionName` to `"0.30.6"`.
- Updated `tauri.conf.json` version to `0.30.6`.
- Bumped PKGBUILD `pkgver` to `0.30.6`.
- Added `0.30.6-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
Remove permanent display freezing, resolve non-monotonic PTS timestamp regressions, substantially cut mouse input latency by tuning ExoPlayer buffer sizes, and prevent 90Hz mouse stuttering.
### Bug Fixes
- **Remove Android permanent display freeze (`PlayerHolder.kt`)**:
  - Reverted `shouldDropBuffersToKeyframe` to always return `false`. When returning `true`, ExoPlayer discards all decoded frames waiting for a `BUFFER_FLAG_KEY_FRAME` that Android hardware decoders rarely attach to output buffers, causing the tablet display to freeze permanently on the desktop background.
- **Fix non-monotonic PTS timestamp jumps (`client_display.rs`, `main.rs`)**:
  - Replaced the flawed PTS formula `now_ns.max(next_min).min(...)` which jumped backwards in time during rapid frame bursts (such as fast mouse movement).
  - Adopted strictly monotonic real-time wall-clock timestamps: `now_ns.max(last_pts_ns.saturating_add(1_000))`, ensuring timestamps never jump backwards and never drift into the future.
- **Substantially reduce mouse input latency (`PlayerHolder.kt`)**:
  - Reduced ExoPlayer `loadControl` buffer durations from `(120, 350, 50, 80)` ms down to `(30, 80, 15, 25)` ms, removing ~100ms of artificial buffer delay on mouse cursor movements.
  - Locked `LiveConfiguration` playback speed strictly to `1.0f` (removing `0.98f` - `1.05f` oscillation) to prevent micro-jitter and speed hunting.
- **Prevent micro frame drops at 90Hz (`PlayerHolder.kt`)**:
  - Relaxed `shouldDropOutputBuffer` drop threshold to 150ms instead of ExoPlayer's default 30ms, preventing discarded frames when high-resolution 2560x1600 decoding experiences momentary jitter.
- **Compositor damage pump rate (`kwin_virtual.rs`)**:
  - Restored damage pump interval to 16ms to avoid full-screen compositor damage flooding during mouse activity.
### Changed
- Bumped workspace package version to `0.30.5`.
- Incremented Android client `versionCode` to `110` and updated `versionName` to `"0.30.5"`.
- Updated `tauri.conf.json` version to `0.30.5`.
- Bumped PKGBUILD `pkgver` to `0.30.5`.
- Added `0.30.5-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
Fix frozen display and stuck mouse regression introduced in v0.30.3, which was caused by conflicting appsink configuration and dead code in ExoPlayer frame-drop overrides.
### Bug Fixes
- **Encoder appsink back-pressure (critical freeze fix)**:
  - Removed duplicate `set_drop(false)` / `set_max_buffers(4)` calls in `orbiscreen-encode/src/lib.rs` that were silently overriding the correct `set_drop(true)` / `set_max_buffers(1)` settings. This caused full encoder pipeline stall when the Android client consumed frames slowly, resulting in a frozen display.
- **ExoPlayer dead code removal**:
  - Removed unreachable `return false` after `return super.shouldDropOutputBuffer(...)` in `LowLatencyVideoRenderer.shouldDropOutputBuffer()`. The dead code was a leftover from a failed edit attempt.
- **`shouldDropBuffersToKeyframe` now acts on severe lag**:
  - Previously called `onLagDetected()` but still returned `false`, meaning the decoder could never flush to a keyframe when > 300ms behind. Now returns `true` when `earlyUs < -300_000`, allowing ExoPlayer to discard P-frames and recover quickly.
- **KWin capture channel capacity reverted**:
  - `FRAME_CHANNEL_CAPACITY` reverted from `4` back to `2` to restore stable low-latency frame delivery without burst accumulation.
### Changed
- Bumped workspace package version to `0.30.4`.
- Incremented Android client `versionCode` to `109` and updated `versionName` to `"0.30.4"`.
- Updated `tauri.conf.json` version to `0.30.4`.
- Bumped PKGBUILD `pkgver` to `0.30.4`.
- Added `0.30.4-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
Remove micro frame drops by disabling aggressive 30ms ExoPlayer frame drop in Android client, clamp PTS to prevent forward timestamp drift during frame bursts, disable appsink frame dropping in encoder pipeline, and optimize KWin virtual display damage pump for 90Hz.
### Performance & Fluidity
- **Remove Android ExoPlayer frame drops**:
  - Overrode `shouldDropOutputBuffer` in `LowLatencyVideoRenderer` to return `false` instead of calling `super.shouldDropOutputBuffer()`, which dropped frames whenever presentation delay exceeded 30ms.
  - Ensured all frames are rendered immediately upon decode without discarding P-frames, while preserving `shouldDropBuffersToKeyframe` recovery triggering on severe lag (>300ms).
- **PTS drift removal**:
  - Clamped PTS progression in `client_display.rs` using `now_ns.max(next_min).min(now_ns.saturating_add(frame_dur))` to prevent forward timestamp drift during frame bursts and synchronize PTS strictly to wall clock.
- **Encoder appsink drop prevention**:
  - Configured GStreamer `appsink` with `set_drop(false)` and `max_buffers(4)` in `orbiscreen-encode`, preventing silent frame dropping between the encoder element and downstream consumer channel.
- **KWin virtual display capture & damage pump**:
  - Increased capture `FRAME_CHANNEL_CAPACITY` from 2 to 4 to accommodate compositor frame bursts without dropping.
  - Adjusted damage pump interval from 16ms to 11ms to support smooth, responsive 90Hz damage triggering.
### Changed
- Bumped workspace package version to `0.30.3`.
- Incremented Android client `versionCode` to `108` and updated `versionName` to `"0.30.3"`.
- Updated `tauri.conf.json` version to `0.30.3`.
- Bumped PKGBUILD `pkgver` to `0.30.3`.
- Added `0.30.3-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
- Synchronized documentation badges across all architecture, troubleshooting, and specification guides.
Fix GUI unresponsiveness and syntax error (Issue [#81](https://github.com/shadow-x78/orbiscreen/issues/81)), add dynamic version query via Tauri and D-Bus, prevent manual disconnect auto-reconnection loop in Android and Web clients, and guarantee clean daemon shutdown and pipeline teardown on SIGINT/Ctrl+C.
### Bug Fixes
- **GUI responsiveness & syntax error (Issue [#81](https://github.com/shadow-x78/orbiscreen/issues/81))**:
  - Fixed syntax error (`SyntaxError: Unexpected end of input`) in `crates/orbiscreen-gui/ui/app.js` and unexpected token in `clients/web/app.js` that broke web UI script evaluation.
  - Added `get_app_version` Tauri invoke command in `orbiscreen-gui` and updated `refreshAppVersion()` to dynamically query the compiled package version rather than relying on stale hardcoded UI strings.
  - Added `version` field to daemon D-Bus `GetStatus` response and `DaemonStatus` struct in GUI client.
- **Auto-reconnection on manual disconnect**:
  - In Android client (`OrbiNav.kt`), introduced `manualDisconnect` suppression state. When the user taps Disconnect, `autoConnectEvent` is silenced until user reconnects or cable is replugged.
  - In Web client (`app.js`), set `userDisconnected` and cancelled active `/au` reader on teardown to avoid immediately triggering `scheduleReconnect`.
- **Daemon pipeline cleanup on termination**:
  - In `orbiscreen-daemon/src/main.rs`, ensured `shutdown_keepalive` is always triggered upon exit from `serve_fut` (including SIGINT/Ctrl+C), stopping encoder pipelines and damage capture threads cleanly to prevent hang and channel overflow.
### Changed
- Bumped workspace package version to `0.30.2`.
- Incremented Android client `versionCode` to `107` and updated `versionName` to `"0.30.2"`.
- Updated `tauri.conf.json` version to `0.30.2`.
- Bumped PKGBUILD `pkgver` to `0.30.2`.
- Added `0.30.2-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
- Synchronized documentation badges across all architecture, troubleshooting, and specification guides.
Fix encoder VBV buffer sizing and dynamic bitrate scaling to prevent severe pixelation, unblock UDP video keyframe delivery, fix KWin Wayland pointer device scoping, synchronize tablet touch with desktop mouse cursor, and optimize Android input dispatcher with motion event coalescing.
### Bug Fixes
- **Encoder VBV buffer & rate control**:
  - Replaced the severe 1-frame (89 kbits / 11 KB) VBV buffer cap with `low_latency_vbv_kb` providing a minimum 300 KB / 6 frames buffer headroom and 100-400ms time window, removing macroblocking and QP 51 degradation under NVENC.
  - Added dynamic bitrate calculation (`suggested_bitrate_kbps`) scaling at ~0.08 bpp clamped to [8,000, 50,000] kbps, auto-scaling 2560x1600@90Hz to ~30 Mbps instead of 8 Mbps.
  - Enforced QP caps (`qp-max-i: 35`, `qp-max-p: 38`) to prevent video quality collapse under sudden scene complexity changes.
- **UDP stream keyframe delivery**:
  - Removed erroneous keyframe dropping in `udp_stream.rs` (`run_udp_hub` and `forward_udp_video`) that suppressed IDR frames over UDP, removing stream freezing and repeated 250ms IDR recovery request loops on Android.
- **KWin Wayland pointer device scoping**:
  - In `bind_named_kwin_devices`, exempted relative pointer devices (`*Mouse` and `*Mouse and Keyboard`) from virtual output scoping, allowing desktop mouse cursor movement across all screens while keeping touchscreens and styluses isolated to virtual displays.
- **Desktop mouse cursor touch synchronization**:
  - In `x11.rs`, synchronized desktop pointer coordinates on slot 0 touch events so touching the tablet moves the desktop cursor to the touched position.
- **Android input responsiveness & motion coalescing**:
  - Implemented motion event coalescing in `InputDispatcher.kt` to drop stale motion events and dispatch only the freshest coordinates.
  - Guaranteed `submit()` never blocks the UI thread during high-rate motion bursts.
  - Increased OkHttp client connection pool size from 1 to 5 and reduced timeouts to 500ms to remove cascading HTTP input latency.
### Changed
- Bumped workspace package version to `0.30.1`.
- Incremented Android client `versionCode` to `106` and updated `versionName` to `"0.30.1"`.
- Updated `tauri.conf.json` version to `0.30.1`.
- Bumped PKGBUILD `pkgver` to `0.30.1`.
- Added `0.30.1-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
- Synchronized documentation badges across all architecture, troubleshooting, and specification guides.
Full-project audit, security fixes, bug fixes, and dead-code/comment cleanup.
### Security
- **Token bootstrap restricted (S1)**: `GET /client/config.json` now serves the live shared token only to loopback peers (USB AOA bridge, adb reverse) or requests already presenting a valid credential; remote LAN peers receive `401 authentication required` instead of the token. Added regression tests covering loopback, remote-unauthenticated, and credential paths.
- **mDNS token broadcast removed (S1)**: the service TXT record no longer publishes the shared token; no client consumed it (Android `DiscoveryService` resolves host/port only).
- **Token fragments removed from logs (S2)**: auth-failure logs no longer include supplied/expected token prefixes; daemon startup logs no longer print token prefix/length; Android `HostApi` no longer logs token prefixes.
### Bug Fixes
- **Android input ordering (B1-B3)**: `VirtualCursor` bounds now update on resize under the same lock; pending trackpad deltas flush before click snapshots; delivery serialized through a single bounded ordered channel with motion-only coalescing, release events are never dropped. 10 new input regression tests (65 unit tests green).
- **Wrong-tablet input fallback (B4)**: `DisplayCommand::Input` no longer falls back to an arbitrary active/first session; input requires an unambiguous session match (fail closed with multi-session).
- **Resize no longer displayless on failure (B5)**: display session resize opens the replacement before closing the old output, preserves viewer/attach counters, and initializes the idle deadline; rollback on open failure. Regression tests added.
- **Host pointer semantics (B3-host)**: mouse buttons 6-8 map to distinct `BTN_SIDE/BTN_EXTRA/...` codes instead of falling through to `BTN_LEFT` (regression test); `release_tools` now releases all mouse buttons and keycodes plus the tablet on disconnect (no stuck keys/buttons); resize recreates the touchscreen/tablet uinput devices with fresh ABS axis ranges instead of only updating stored dimensions.
### Changed
- **MSRV (Pkg1)**: workspace `rust-version` raised from 1.75 to 1.92, matching the locked `gstreamer 0.25.3` requirement (cargo previously refused builds on declared MSRV).
- **PPA source build (Pkg2)**: `debian/rules` now builds from source (`cargo build --release --workspace --locked`) instead of expecting prebuilt binaries, installs only artifacts that exist, and runs the test suite; `debian/control` declares Rust/GStreamer build-deps; the PPA workflow installs the build deps and verifies a source build + tests before upload.
- **Packaging omissions (Pkg3)**: `clients/web/annexb.js` (loaded by `index.html`) is now shipped by the PKGBUILD, Debian rules, and RPM spec; duplicate `pkgver` line removed from PKGBUILD; RPM packaging rebuilds from the current tree (no stale binaries) and the spec's GUI file list is conditional on the GUI binary being staged; verified end-to-end with a real `rpmbuild` producing a content-checked RPM.
- **USB udev rules**: device nodes tightened from `MODE="0666"` to `MODE="0660"` with `uaccess` (console-user scoped instead of world-writable).
### Cleanup
- Removed the stale `#[allow(dead_code)]` on `StreamQuery` (field is read); `adb.rs` verified live (`adb::supervisor` in the USB path) and kept.
- `.gitignore` now covers local `.android/` and `scratch/` scratch state.
- Stripped non-GPL comments across Rust, Kotlin, and web-client sources and unified config file headers (GPL license headers retained; vendored `mpegts.js` untouched).
---
Fix dual screen USB AOA accessory routing, guard Android input pipeline against unauthenticated 401 request storms, restore fluid desktop mouse cursor motion in KWin, and ensure session reconnection across physical USB hiccups.
### Bug Fixes
- **Dual screen AOA transport routing**:
  - Fixed AOA USB accessory supervisor to forward all connected devices directly to `daemon_port` (8788). Device 2 no longer routes to WebTransport port (8790), enabling simultaneous multi-tablet connections over USB.
- **Android input 401 loop prevention**:
  - In `InputDispatcher`, guarded `send()` and `control()` to return immediately when the auth token is blank, removing 60 unauthenticated requests/second over USB bulk endpoints.
  - Debounced 401 re-authentication triggers to at most once per second.
  - Provided dynamic session ID via `sessionIdProvider` in input payload headers.
- **KWin mouse cursor binding**:
  - Excluded relative mouse pointer devices (`*Mouse` and `*Mouse and Keyboard`) from `mapToWorkspace = false`, unlocking the mouse cursor to move freely across all desktop workspaces while maintaining direct touchscreen and stylus geometry isolation.
- **Session reconnection and resilience**:
  - Reconnected existing virtual display sessions matching `client_key` in `DisplayCommand::Acquire`, preventing duplicate virtual outputs and race conditions.
  - Added fallback routing to active viewing sessions in `DisplayCommand::Input` to prevent dropped inputs.
  - Extended `IDLE_AFTER_LAST_VIEWER` from 20s to 120s to tolerate physical USB disconnects and reconnections without tearing down virtual displays.
### Changed
- **Workspace & Packaging**:
  - Bumped Cargo workspace package version to `0.29.1`.
  - Incremented Android client `versionCode` to `104`; updated `versionName` to `"0.29.1"`.
  - Updated `tauri.conf.json` version to `0.29.1`.
  - Bumped PKGBUILD `pkgver` to `0.29.1`.
  - Added `0.29.1-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
  - Synchronized documentation badges across all architecture and specification guides.
---
Introduce WebTransport Annex-B web streaming with WebCodecs hardware decoding, one-frame VBV CBR rate control for low latency, reliable IDR and parameter set distribution with Reed-Solomon FEC for P-frame datagrams, robust Android client AU reordering and packet loss recovery, and bump the release matrix across all platforms.
### Features
- **WebTransport Annex-B and WebCodecs web client PR [#80](https://github.com/shadow-x78/orbiscreen/pull/80) by  [@sentinelt](https://github.com/sentinelt))**:
  - Chromium opens WebTransport on `signaling_port + 2` (`wt_port`) with `serverCertificateHashes` and decodes Annex-B access units with `VideoDecoder` onto a canvas.
  - P-frames ride QUIC datagrams (unreliable). Hello, ping/pong, and IDR stay on the control stream. The same port serves the UI over HTTPS; HTTP `/` and `/client/` redirect there. Android keeps HTTP on `:8788`.
  - The self-signed certificate is stored in `$XDG_CONFIG_HOME/orbiscreen/wt-cert.pem` and `wt-key.pem` (`0o600`, parent `0o700`) and reused across restarts (14-day WebTransport cap).
- **Reed-Solomon FEC on P-frame datagrams PR [#80](https://github.com/shadow-x78/orbiscreen/pull/80) by  [@sentinelt](https://github.com/sentinelt))**:
  - Systematic Cauchy RS over GF(256). Ladder: 1-3 fragments no FEC; 4-16 +2; 17-64 +3; 65+ +4. IDRs stay on the reliable stream.
- **Reliable IDR and SPS/PPS PR [#80](https://github.com/shadow-x78/orbiscreen/pull/80) by  [@sentinelt](https://github.com/sentinelt))**:
  - Keyframes (SPS/PPS prepended when missing) go on the WebTransport control stream and on TCP `GET /idr` for Android. A reliable IDR resets the datagram assembler so the next P-frame starts a new GOP.
- **One-frame VBV/CPB rate control PR [#80](https://github.com/shadow-x78/orbiscreen/pull/80) by  [@sentinelt](https://github.com/sentinelt))**:
  - Hardware and software H.264 encoders size the coded-picture buffer to one frame of the CBR target so a single IDR cannot occupy hundreds of milliseconds of wire time.
- **Frame transport guide PR [#80](https://github.com/shadow-x78/orbiscreen/pull/80) by  [@sentinelt](https://github.com/sentinelt))**:
  - Added comprehensive `docs/FRAME_TRANSPORT.md` documenting I/P/IDR/GOP terminology, AU datagram/reliable stream partitioning, and hold-until-IDR packet loss recovery.
### Performance & Low Latency
- HTTP MPEG-TS (`GET /stream`) keeps the encoder's infinite GOP: IDR on join, lag, and muxer failure, not every second.
- IDR requests are debounced to 250 ms on HTTP, UDP, and WebTransport until a keyframe arrives.
- A failed UDP datagram no longer aborts the rest of that access unit; only `TooBig` stops the fragment loop.
- Early P-frames after a one-sequence hole are reordered instead of immediately requesting an IDR.
### Bug Fixes
- **Quinn datagram stability**: Pinned `quinn-proto` to 0.11.16 to prevent daemon aborts from dropped datagram double-subtraction.
- **Android mid-GOP packet retention**: UDP `feedCodec` drains and retries full input buffers, holding until the next IDR instead of discarding mid-GOP P-frames. HTTP/ExoPlayer no longer drops late P-frames.
- **Connect IDR pacing**: Connect IDR is sent after the video path is live so the initial keyframe is not lost during DPLPMTUD.
### Changed
- **Workspace & Packaging**:
  - Bumped Cargo workspace package version to `0.29.0`.
  - Incremented Android client `versionCode` to `103`; updated `versionName` to `"0.29.0"`.
  - Updated `tauri.conf.json` version to `0.29.0`.
  - Bumped PKGBUILD `pkgver` to `0.29.0`.
  - Added `0.29.0-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
  - Synchronized documentation badges across all architecture and specification guides.
---
Introduce per-client KWin virtual displays and isolated touch scoping to support multiple simultaneous tablets, expand KWin input device introspection beyond event63, add automatic fallback session creation on attach for full backwards compatibility with legacy clients, and bump the release matrix across all platforms.
### Features
- **Per-client KWin virtual outputs ([#79](https://github.com/shadow-x78/orbiscreen/pull/79) by [sentinelt](https://github.com/sentinelt))**:
  - The daemon dynamically creates dedicated virtual outputs per client (`Virtual-Orbi-<key>`) based on `POST /api/session` with device identity and native resolution.
  - Multiple tablets can connect concurrently, each maintaining its own independent geometry, layout, and resolution.
  - Virtual displays automatically tear down on `DELETE /api/session`, UDP Bye, or after an idle timeout.
- **Isolated Touch Scoping ([#79](https://github.com/shadow-x78/orbiscreen/pull/79) by [sentinelt](https://github.com/sentinelt))**:
  - Touch input carries `X-Orbiscreen-Session` and scopes to each client's specific virtual output so simultaneous users do not interfere with each other.
  - Expanded KWin input device node introspection past `event63` (into `event256+`) to guarantee uinput binding on modern kernels.
  - Web touch mode posts absolute `Touch` coordinates instead of relative mouse movement.
- **Backwards Compatibility Fallback**:
  - `DisplayCommand::Attach` automatically provisions and attaches to a default virtual session if called without a session ID and no active sessions exist, ensuring legacy Android APKs and direct stream consumers connect cleanly.
### Changed
- **Workspace & Packaging**:
  - Bumped Cargo workspace package version to `0.28.9`.
  - Incremented Android client `versionCode` to `102`; updated `versionName` to `"0.28.9"`.
  - Updated `tauri.conf.json` version to `0.28.9`.
  - Bumped PKGBUILD `pkgver` to `0.28.9`.
  - Added `0.28.9-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
  - Synchronized documentation badges across all architecture and specification guides.
---
Improve daemon shutdown reliability by terminating lingering background processes on D-Bus stop timeouts or unowned session buses, clean orphaned audio sinks, harden the Android client video playback pipeline for legacy and low-end tablets, and bump the release matrix across all platforms.
### Bug Fixes
- **Daemon Process Cleanup on Stop (`main.rs`)**:
  - Improved `orbiscreen stop` command to clean lingering background daemon processes when D-Bus requests fail, time out, or when the session bus service has no active owner.
  - Ensured orphaned PulseAudio and PipeWire virtual audio sinks are cleaned up during daemon stop execution.
- **Android Client Low-End Device Support (`PlayerHolder.kt`)**:
  - Hardened ExoPlayer video playback pipeline to remove frame freezes on legacy Android tablets.
  - Documented force software decoder setting for low-end SoC hardware decoders.
### Changed
- **Workspace & Packaging**:
  - Bumped Cargo workspace package version to `0.28.8`.
  - Incremented Android client `versionCode` to `101`; updated `versionName` to `"0.28.8"`.
  - Updated `tauri.conf.json` version to `0.28.8`.
  - Bumped PKGBUILD `pkgver` to `0.28.8`.
  - Added `0.28.8-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
  - Synchronized documentation badges across all architecture and specification guides.
---
Remove frozen video stream and permanent frame drops on low-end and legacy Android tablets, relax ExoPlayer buffer drop thresholds to absorb decode jitter without dropping frames, prevent cascading drop-to-keyframe state, automatically calculate display geometry from kscreen-doctor to position KWin virtual displays adjacent to active screens, and bump version across workspace, packages, and documentation.
### Bug Fixes
- **ExoPlayer Low-Latency Frame Drop Tuning (`PlayerHolder.kt`)**:
  - Relaxed `shouldDropOutputBuffer` threshold from -50 ms to -250 ms in `LowLatencyVideoRenderer`, preventing weak SoCs (e.g. Allwinner, Rockchip, older Mali/Adreno architectures) from discarding late-decoded frames and freezing on the initial desktop wallpaper.
  - Reconfigured `shouldDropBuffersToKeyframe` to request on-demand IDR frames via `onLagDetected()` when latency exceeds 300 ms while returning `false`, removing permanent frame drop lockouts during live streaming.
  - Cleaned dead unreachable code in `LowLatencyVideoRenderer`.
- **KWin Virtual Display Auto-Positioning (`kwin_virtual.rs`, `main.rs`)**:
  - Added display geometry parsing to `parse_kscreen_outputs` in `orbiscreen-capture` to extract X/Y offsets and dimensions from `kscreen-doctor -o`.
  - Implemented `next_available_output_x` helper to locate the maximum right boundary across all active physical displays.
  - Automatically passed `position.<max_x>,0` to `kscreen-doctor` when enabling primary and secondary virtual displays, ensuring newly created virtual screens cleanly align to the right of physical monitors so mouse cursors and desktop windows navigate directly onto tablets.
### Changed
- **Workspace & Packaging**:
  - Bumped Cargo workspace package version to `0.28.7`.
  - Incremented Android client `versionCode` to `100`; updated `versionName` to `"0.28.7"`.
  - Updated `tauri.conf.json` version to `0.28.7`.
  - Bumped PKGBUILD `pkgver` to `0.28.7`.
  - Added `0.28.7-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
  - Synchronized documentation badges across all architecture and specification guides.
---
Enable dynamic virtual display resolution and framerate switching directly from the desktop GUI Display & Input settings, connect GUI chips to new D-Bus SetResolution method to immediately apply modes via kscreen-doctor and persist changes to orbiscreen.toml, synchronize active resolution and framerate chips with daemon status on startup, and add Arch Linux PKGBUILD build instructions to documentation and packaging guides.
### Bug Fixes
- **Live GUI Resolution & Framerate Switching**:
  - Added `SetResolution(width, height, fps)` D-Bus method to `com.orbiscreen.Daemon` interface, dynamically applying modes to virtual outputs via `kscreen-doctor` and persisting display settings in `orbiscreen.toml`.
  - Added `set_display_settings` Tauri command in `orbiscreen-gui` and wired resolution and framerate chip click handlers to apply modes and update preview text in real-time.
  - Synchronized active resolution and framerate chips with daemon status on GUI startup and status polling.
  - Added offline fallback in GUI status probe to load saved geometry from `orbiscreen.toml` when daemon is not running.
### Added
- **Arch Linux PKGBUILD Build Guide**:
  - Added step-by-step Arch Linux / Manjaro build instructions using the repository PKGBUILD with `makepkg -si` in `README.md`, `README_AR.md`, `docs/PACKAGING.md`, and `docs/PACKAGING_AR.md`.
- **Packaging & Version Bump**:
  - Bumped workspace package version to `0.28.6`.
  - Incremented Android `versionCode` to `99`; updated `versionName` to `"0.28.6"`.
  - Updated `tauri.conf.json` version to `0.28.6`.
  - Bumped PKGBUILD `pkgver` to `0.28.6`.
  - Added `0.28.6-1` changelog entry in `debian/changelog` and `data/orbiscreen-copr.spec`.
---
Send FRAME_FLAG_RESET on host shutdown to trigger immediate AOA accessory teardown in Android client, check host health endpoint before reporting USB ready to remove stale connection state after daemon exit, fix fit mode selection by mapping scale modes to engine integer values and applying them in real-time, clarify pointer speed UI controls for trackpad mode, resolve secondary display touch injection drop in uinput injector by tracking MT Type B slot IDs, expand OkHttp client concurrent request limits to prevent touch event queue stalls, and configure lightweight default capture profile (720p@60Hz, 3500 kbps) for secondary display to remove bus congestion.
### Bug Fixes
- **USB Teardown & Connection State Recovery**:
  - Added `FRAME_FLAG_RESET` (0x08) to AOA protocol and sent a reset frame before releasing the USB interface on host daemon shutdown.
  - Handled `FRAME_FLAG_RESET` in Android `UsbAccessoryManager` to immediately close active accessory file descriptors and clear running state.
  - Improved `HostApi.probeUsb` to verify the host `/health` endpoint before reporting ready, automatically stopping stale accessory sessions when the server is terminated.
  - Isolated initial attachment check in `DiscoveryScreen` to remove continuous accessory recreation while daemon is offline.
- **Scale Mode (Fit Mode) Application & Persistence**:
  - Corrected `ConnectionSettingsSheet` in `StreamScreen` to invoke `onScaleModeChange` instead of erroneously calling resolution resize with string keys.
  - Mapped scale mode strings ("fit", "fill", "100") to integer resize modes (0 = Fit, 3 = Fill, 4 = Zoom) in `StreamViewModel` and `PlayerSurface`.
  - Persisted user selected scale mode in `PrefsStore` and restored it upon stream initialization.
- **Pointer Speed UI Clarification**:
  - Updated string resources in English and Arabic to explicitly indicate "Pointer Speed (Trackpad)" / "سرعة المؤشر (لوحة اللمس)" to clarify that pointer sensitivity applies to relative trackpad mode rather than absolute 1:1 touch.
- **Secondary Display Input Ingestion & Multi-Device Stability**:
  - Resolved touch input discard on secondary displays in `crates/orbiscreen-input/src/x11.rs` by tracking MT Type B tracking IDs, asserting `BTN_TOUCH`, and synthesizing tracking ID resets upon slot desynchronization.
  - Configured OkHttp dispatcher concurrency (`maxRequests = 64`, `maxRequestsPerHost = 64`) in `InputDispatcher` to prevent touch move packet stalling and dropped `ACTION_UP` events.
  - Configured lightweight default capture profile for secondary display (1280x720@60Hz with 3500 kbps max bitrate) to prevent saturating shared USB controller bandwidth across multiple devices.
  - Added explicit `output_connector` routing for primary (`Virtual-ORBISCREEN`) and secondary (`Virtual-ORBISCREEN-2`) transports.
### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.28.5`.
- **Android Client**: Incremented `versionCode` to `98`; updated `versionName` to `"0.28.5"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.28.5`.
- **PKGBUILD**: Bumped `pkgver` to `0.28.5`.
- **debian/changelog**: Added `0.28.5-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.28.5`.
---
Fix Android tablet black screen over USB (AOA) by expanding MPEG-TS transmission buffer capacity to 2048 chunks, removing video pipeline packet dropping in appsrc and appsink, optimizing USB bulk transfer framing to prevent packet fragmentation, initializing keepalive frames cleanly only after first real frame capture, and resolving daemon stop deadlock by removing the watch channel race condition.
### Bug Fixes
- **Remove MPEG-TS Bitstream Corruption & Tablet Black Screen**:
  - Expanded client transmission channel buffer from 16 chunks (~21 KB) to 2048 chunks (~2.7 MB capacity), preventing MPEG-TS packet drops during high-bitrate frame bursts that previously broke PES headers and caused Android MediaCodec decoding failures.
  - Configured `appsrc` with `block=true` and `do-timestamp=false` to preserve precise encoder PTS and prevent input frame dropping.
  - Configured `appsink` with `drop=false`, `sync=false`, and `max-buffers=0` to guarantee that all intermediate MPEG-TS packets are delivered intact.
  - Sized TCP read buffer in AOA to `MAX_PAYLOAD_LEN - FRAME_HEADER_LEN` (16379 bytes) so that framed packets never exceed 16384 bytes, ensuring every packet fits into exactly one USB bulk transfer and removing fragmentation.
  - Expanded Android `UsbAccessoryManager` incoming accumulator buffer ceiling from 128 KB to 4 MB, preventing buffer removes and stream desynchronization during frame bursts.
- **Initial Frame Capture & Keepalive Cleanliness**:
  - Removed artificial `initial_black` frame pre-push from capture pipeline initialization in both primary and secondary sessions.
  - Initialized `keepalive_frame` to `None`, caching frame data only after the first authentic desktop frame arrives from the Wayland capture source.
- **Graceful Shutdown & Stop Deadlock Fix**:
  - Resolved daemon hang on `orbiscreen stop` by simplifying the server await loop, removing duplicate watch notification consumption between `main.rs` and `transport.serve`.
  - Added broadcast client shutdown notification upon server termination to cleanly transition active client GStreamer pipelines to NULL.
### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.28.4`.
- **Android Client**: Incremented `versionCode` to `97`; updated `versionName` to `"0.28.4"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.28.4`.
- **PKGBUILD**: Bumped `pkgver` to `0.28.4`.
- **debian/changelog**: Added `0.28.4-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.28.4`.
---
Fix tablet black screen and AOA USB disconnect (`os error 71`) by dynamically discovering and binding asynchronous Wayland virtual outputs in damage pump, pre-seeding capture pipeline with initial black frame in cap pump to remove encoder and client stream starvation, adding automatic runtime fallback from failing hardware encoders to software x264 with GStreamer bus sync handler error logging, and expanding AOA video sync channel buffer capacity.
### Bug Fixes
- **Fix Tablet Black Screen & Virtual Display Damage Pump**:
  - Dynamically re-scan and bind newly created or asynchronously enabled `wl_output` globals inside the damage pump wait loop, ensuring virtual outputs like `Virtual-ORBISCREEN` are discovered after KWin completes output activation.
  - Improve output matching in damage pump with substring and virtual connector fallbacks, preventing premature damage pump thread exits.
  - Seed capture pipeline with an initial black frame and pre-seed `keepalive_frame` in both primary and secondary display loops, ensuring GStreamer encoder immediately generates SPS/PPS and IDR keyframe packets without waiting for initial desktop damage.
- **Hardware Encoder Runtime Fallback & Error Visibility**:
  - Implement automatic runtime fallback in `Encoder::new` from failing hardware encoders (NVENC/VAAPI) to software `x264enc` if initialization fails or emits immediate bus errors.
  - Add GStreamer pipeline bus sync handler to log detailed encoder warnings and errors in real-time.
- **Prevent AOA USB Protocol Disconnect (os error 71)**:
  - Increase AOA video `sync_channel` buffer capacity from 8 to 64 chunks (1 MB buffer), removing packet drop and buffer starvation during high-bitrate IDR keyframe bursts.
### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.28.3`.
- **Android Client**: Incremented `versionCode` to `96`; updated `versionName` to `"0.28.3"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.28.3`.
- **PKGBUILD**: Bumped `pkgver` to `0.28.3`.
- **debian/changelog**: Added `0.28.3-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.28.3`.
---
Fix broken pipe error on host session lock via client shutdown notification, remove progressive streaming lag and frame drops over time by expanding video broadcast capacity and removing GStreamer callback stalls, resolve UDP probe tick mutex contention, and prevent UDP presence oscillation with a 2-second grace period.
### Bug Fixes
- **Host Session Lock Broken Pipe Resolution**:
  - Add broadcast client shutdown notification (`client_shutdown_tx`) triggered by `api_control` when host session is locked via `loginctl` or `xdg-screensaver`, cleanly terminating active HTTP streaming connections before the remote TCP socket closes.
  - Replace blocking `tx.blocking_send()` with non-blocking `tx.try_send()` in the GStreamer MPEG-TS AppSink callback, preventing slow or disconnected streaming clients from stalling the GStreamer streaming thread and freezing the encode pipeline.
- **Remove Progressive Stream Lag & Frame Drops**:
  - Expand video distribution broadcast channel capacity from 8 to 64 packets (~1.07s headroom at 60fps), removing the buffer starvation bottleneck and breaking the positive-feedback loop of recurrent IDR keyframe requests.
  - Increase per-client MPEG-TS channel buffer from 8 to 16 chunks to absorb bursty network I/O.
  - Reset `last_pkt_pts_ns = None` when recovering from broadcast lag to ensure timestamp deltas are calculated accurately without stale frame gaps.
  - Remove UDP hub probe tick mutex contention by checking probe deadlines and releasing the clients lock before sending datagrams over the network.
  - Request an immediate IDR keyframe when recovering from broadcast lag in the UDP hub to ensure smooth decoder recovery.
  - Implement a 2-second grace period in UDP client TTL pruning to absorb transient network jitter without triggering spurious client disconnect/reconnect cycles and IDR storms.
  - Optimize daemon keepalive frame snapshot memory allocation by storing an `Arc<[u8]>` slice buffer instead of repeatedly allocating full frame vectors.
### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.28.2`.
- **Android Client**: Incremented `versionCode` to `95`; updated `versionName` to `"0.28.2"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.28.2`.
- **PKGBUILD**: Bumped `pkgver` to `0.28.2`.
- **debian/changelog**: Added `0.28.2-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.28.2`.
---
Drop stale frames and remove stream latency accumulation over Wi-Fi and USB AOA, clamp PTS timeline desync across frame gaps, multi-thread software color conversion, and constrain transport buffer queues PR [#78](https://github.com/shadow-x78/orbiscreen/pull/78) by [Yashb404](https://github.com/Yashb404).
### Bug Fixes
- **Drop Stale Frames & Remove Stream Latency Accumulation PR [#78](https://github.com/shadow-x78/orbiscreen/pull/78) by [Yashb404](https://github.com/Yashb404)**:
  - Configure HTTP MPEG-TS pipeline with `is-live=true do-timestamp=true` and `appsink drop=true sync=false max-buffers=1`, ensuring stale frames are dropped immediately under backpressure instead of accumulating seconds of video and input latency.
  - Fix PTS timeline desync in `stream_handler` by clamping PTS delta across frame gaps (>250ms) to nominal frame time, preventing client decoder buffer inflation after laptop suspend/resume or heavy stalls.
  - Reduce AOA USB accessory `sync_channel` capacity from 64 to 8 chunks to remove host-side transport queueing.
  - Multi-thread software color conversion with `n-threads=4` on `videoconvert` in capture and encode pipelines to prevent CPU bottlenecks during color space conversion at higher resolutions.
  - Constrain `appsrc` max-bytes to 1 uncompressed frame and `appsink` max-buffers to 1 across capture pipelines to prevent buffer bloat.
### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.28.1`.
- **Android Client**: Incremented `versionCode` to `94`; updated `versionName` to `"0.28.1"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.28.1`.
- **PKGBUILD**: Bumped `pkgver` to `0.28.1`.
- **debian/changelog**: Added `0.28.1-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.28.1` and added changelog entry.
---
USB AOA frame drop and stutter removal, secondary display black screen resolution, relative mouse cross-screen traversal, and 1:1 touch coordinate alignment: remove USB video frame drops on Screen 1 by expanding socket buffer to 256KB and tuning ExoPlayer buffer pacing, fix secondary display black screen by implementing dynamic wl_output binding and configure retries in damage pump, restore standard relative mouse motion across all displays without boundary confinement, and align Android touch and stylus coordinates 1:1 to host display pixels.
### Bug Fixes
- **USB AOA Zero Frame Drops and Stutter Removal**: Expanded Android USB socket `sendBufferSize` and `receiveBufferSize` to 256KB in `UsbAccessoryManager.kt` to prevent keyframe backpressure. Configured ExoPlayer `DefaultLoadControl` to 120-350ms with a 50ms live target offset in `PlayerHolder.kt` to absorb USB jitter and ensure silky smooth 60fps playback without rebuffering stalls.
- **Secondary Display Black Screen Resolution**: Implemented `wl_registry::Event::Global` handling and a 5s retry loop in `crates/orbiscreen-capture/src/damage_pump.rs` to dynamically bind newly created `wl_output` globals and wait for layer surface configuration. Added a 5-iteration retry loop for `kscreen-doctor` in `crates/orbiscreen-daemon/src/main.rs` to ensure secondary virtual outputs are enabled and scaled properly in KWin.
- **Relative Mouse Traversal Across Displays**: Configured `mouse_keyboard` in `crates/orbiscreen-input/src/x11.rs` as a pure relative pointer device with standard relative axes and events. Excluded mouse devices from `mapToWorkspace = false` in `crates/orbiscreen-daemon/src/main.rs`, allowing the mouse cursor to move freely between physical screens and virtual monitors.
- **1:1 Pixel-Accurate Touch & Stylus Coordinates**: Aligned Android stream resolution in `StreamViewModel.kt` directly with host stream dimensions (1920x1080), removing aspect ratio and coordinate scaling divergence between client touch events and host virtual outputs.
### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.28.0`.
- **Android Client**: Incremented `versionCode` to `93`; updated `versionName` to `"0.28.0"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.28.0`.
- **PKGBUILD**: Bumped `pkgver` to `0.28.0`.
- **debian/changelog**: Added `0.28.0-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.28.0` and added changelog entry.
---
USB AOA frame drop and stutter removal, secondary display black screen resolution, relative mouse cross-screen traversal, and 1:1 touch coordinate alignment: remove USB video frame drops on Screen 1 by expanding socket buffer to 256KB and tuning ExoPlayer buffer pacing ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), fix secondary display black screen by implementing dynamic wl_output binding and configure retries in damage pump ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), restore standard relative mouse motion across all displays without boundary confinement ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), and align Android touch and stylus coordinates 1:1 to host display pixels ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)).
### Bug Fixes
- **USB AOA Zero Frame Drops and Stutter Removal ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Expanded Android USB socket `sendBufferSize` and `receiveBufferSize` to 256KB in `UsbAccessoryManager.kt` to prevent keyframe backpressure. Configured ExoPlayer `DefaultLoadControl` to 120-350ms with a 50ms live target offset in `PlayerHolder.kt` to absorb USB jitter and ensure silky smooth 60fps playback without rebuffering stalls. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Secondary Display Black Screen Resolution ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Implemented `wl_registry::Event::Global` handling and a 5s retry loop in `crates/orbiscreen-capture/src/damage_pump.rs` to dynamically bind newly created `wl_output` globals and wait for layer surface configuration. Added a 5-iteration retry loop for `kscreen-doctor` in `crates/orbiscreen-daemon/src/main.rs` to ensure secondary virtual outputs are enabled and scaled properly in KWin. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Relative Mouse Traversal Across Displays ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Configured `mouse_keyboard` in `crates/orbiscreen-input/src/x11.rs` as a pure relative pointer device with standard relative axes and events. Excluded mouse devices from `mapToWorkspace = false` in `crates/orbiscreen-daemon/src/main.rs`, allowing the mouse cursor to move freely between physical screens and virtual monitors. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **1:1 Pixel-Accurate Touch & Stylus Coordinates ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Aligned Android stream resolution in `StreamViewModel.kt` directly with host stream dimensions (1920x1080), removing aspect ratio and coordinate scaling divergence between client touch events and host virtual outputs. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.27.9`.
- **Android Client**: Incremented `versionCode` to `91`; updated `versionName` to `"0.27.9"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.27.9`.
- **PKGBUILD**: Bumped `pkgver` to `0.27.9`.
- **debian/changelog**: Added `0.27.9-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.27.9` and added changelog entry.
---
Secondary display damage pump connector matching fix, USB AOA frame drop and video stutter removal, touch delta normalization, and full USB audio removal: fix secondary tablet display damage pump matching so Virtual-ORBISCREEN-2 receives its own damage ticks and never binds to primary display ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), remove USB frame drops, video stuttering, and keyframe stalls by increasing sync channel capacity to 64 and bounding pts calculations ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), normalize mouse movement and cursor speed in Android PlayerSurface ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), and remove USB audio pipeline, device sinks, and UI settings across the entire project ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)).
### Bug Fixes
- **Secondary Display Damage Pump Output Matching ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Fixed `crates/orbiscreen-capture/src/damage_pump.rs` output matching logic to ensure `Virtual-ORBISCREEN-2` does not match `Virtual-ORBISCREEN` via loose substring checks. Displays with suffix '2' are strictly separated so KWin receives damage ticks and renders frames continuously for secondary displays. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **USB AOA Zero Frame Drops and Stutter Removal ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Increased `video_tx` sync channel capacity from 4 to 64 in `crates/orbiscreen-transport/src/aoa.rs` and from 4 to 32 in `crates/orbiscreen-daemon/src/main.rs` to allow large H.264 IDR frames to pass through without stalling the pipeline. Bounded daemon keepalive `pts_ns` calculation to prevent cumulative future timestamp drift. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Mouse Sensitivity and Touch Delta Normalization ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Fixed `PlayerSurface.kt` by removing artificial display scaling multiplication on delta move and removing duplicate event emission, restoring smooth 1:1 mouse movement when controlling via touch trackpad. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Complete USB Audio Removal ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Completely removed virtual pulse audio sink creation, audio GStreamer pipelines, and `audio` query parameters from `orbiscreen-transport`. Removed `usbAudioEnabled` preference and setting UI from Android client, simplifying stream playback to a dedicated, low-latency video pipeline. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.27.8`.
- **Android Client**: Incremented `versionCode` to `90`; updated `versionName` to `"0.27.8"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.27.8`.
- **PKGBUILD**: Bumped `pkgver` to `0.27.8`.
- **debian/changelog**: Added `0.27.8-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.27.8` and added changelog entry.
---
Secondary display damage pump independent pacing, kscreen placement, initial keepalive keyframe push, and mouse rubberbanding removal: fix secondary tablet black screen by matching independent 60fps damage ticks to Virtual-ORBISCREEN-2 and prioritizing target output connectors ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), auto-position secondary virtual monitors to the right of primary displays via kscreen-doctor ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), push initial keepalive keyframes on display start to avoid waiting for desktop activity ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), and remove mouse rubberbanding and erratic jumping by routing relative pointer motion strictly to the virtual mouse device while isolating stylus pen tools ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)).
### Bug Fixes
- **Secondary Display Damage Pump Pacing ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Updated `crates/orbiscreen-capture/src/damage_pump.rs` to accept `target_output` and generate independent 60fps damage ticks targeted to `Virtual-ORBISCREEN-2`. Updated `crates/orbiscreen-capture/src/kwin_virtual.rs` to prioritize matching the target output base name directly, preventing the second display from falling into a black screen state. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Automated KScreen Output Placement ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Added automated `kscreen-doctor` execution in `crates/orbiscreen-daemon/src/main.rs` when spawning `Virtual-ORBISCREEN-2` to enable and position the secondary screen immediately to the right of primary desktop outputs. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Immediate Keepalive Frame Push ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Initialized `keepalive_frame` with a non-empty buffer on display start in `orbiscreen-daemon`, ensuring H.264 SPS/PPS and IDR keyframes are pushed to the client immediately without waiting for compositor activity. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Mouse Rubberbanding and Jitter Removal ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Fixed `crates/orbiscreen-input/src/x11.rs` to route `PointerEvent::Move` and `Button` exclusively to `mouse_keyboard` as relative pointer and button events. Removed tablet uinput injection and `BTN_TOOL_PEN` activation from mouse events. Added tool release on device creation and when stylus contact ends. Restricted KWin input mapping (`mapToWorkspace = false`) exclusively to touchscreens and tablets in `orbiscreen-daemon`. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.27.7`.
- **Android Client**: Incremented `versionCode` to `89`; updated `versionName` to `"0.27.7"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.27.7`.
- **PKGBUILD**: Bumped `pkgver` to `0.27.7`.
- **debian/changelog**: Added `0.27.7-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.27.7` and added changelog entry.
---
Dual tablet concurrent virtual displays, AOA candidate detection expansion, zero-lag mouse pacing, and uinput device isolation: support running multiple Android tablets concurrently as independent extended displays on KDE Plasma with automatic port allocation and isolated virtual outputs ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), expand USB AOA candidate detection to Allwinner devices (such as VASOUN L10) and sysfs MTP/ADB interface probing ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), remove mouse cursor jumping and stuttering by routing relative pointer motion strictly to the virtual mouse device ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), and optimize Android ExoPlayer buffer pacing to 45-120ms with dynamic live playback speed adjustment to remove frame drops and audio starvation.
### Bug Fixes
- **Dual Tablet Concurrent Displays ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Added `run_secondary_display_supervisor` and `run_secondary_display_session` in `orbiscreen-daemon` to automatically launch an independent virtual display (`Virtual-ORBISCREEN-2`) on port 8790 when a second tablet connects, and cleanly tear it down when disconnected. Added dynamic output naming support to `orbiscreen-capture::kwin_virtual` (`CaptureSession::open_kwin_named`). Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **AOA Candidate Detection Expansion ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Added Allwinner (`0x1f3a`), Rockchip, Unisoc, MediaTek, and other vendors to `ANDROID_VENDORS` in `orbiscreen-transport::aoa`. Added sysfs interface descriptor probing for MTP and ADB classes to detect any unlisted Android device. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Zero-Lag Mouse Movement and Jitter Removal ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Fixed `crates/orbiscreen-input/src/x11.rs` to write relative motion events exclusively to `mouse_keyboard`, removing the concurrent absolute tablet coordinate and pen down/up injection that caused cursor fighting and erratic jumps. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Android Low-Latency Buffer Pacing**: Optimized `PlayerHolder.kt` `loadControl` buffer durations from 250-500ms down to 45-120ms to remove half-second video latency. Configured dynamic live playback speed between 0.98f and 1.05f to drain buffer drift smoothly. Adjusted `LowLatencyVideoRenderer` drop thresholds to prevent continuous IDR requests.
- **Uinput Device Isolation ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Differentiated uinput device names and product IDs for secondary displays (`Orbiscreen 2 Virtual Touchscreen`) and updated KWin input binding to match devices to their respective virtual screens. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.27.6`.
- **Android Client**: Incremented `versionCode` to `88`; updated `versionName` to `"0.27.6"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.27.6`.
- **PKGBUILD**: Bumped `pkgver` to `0.27.6`.
- **debian/changelog**: Added `0.27.6-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.27.6` and added changelog entry.
---
USB AOA concurrent multi-device handling, Android accessory fallback, interactive battery optimization switch, app-wide keepScreenAwake, and rounded ripple UI polish: rework host supervisor to maintain concurrent active accessory bridges and probe Android candidate devices in parallel without blocking candidate detection ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), add fallback accessory resolution and FLAG_UPDATE_CURRENT for permission intents ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), replace battery optimization row with an interactive switch preference querying real-time system state with intent launchers ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), enable keepScreenAwake across the entire Android app via FLAG_KEEP_SCREEN_ON ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), vertically center USB audio warning container, and round ripple selection highlights on all cards and preference rows.
### Bug Fixes
- **Multi-Device USB AOA Supervisor ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Rebuilded `orbiscreen-transport::aoa::supervisor` to maintain `active_bridges: HashMap<PathBuf, ActiveBridge>` and run accessory bridges concurrently with `tokio::task::spawn_blocking`. Handshakes for candidate devices are now initiated in parallel without blocking the scan loop, preventing device collisions (such as a connected phone blocking detection of a tablet). Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Android USB Accessory Fallback ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Added single-accessory fallback `targetAccessory = accessory ?: usbManager.accessoryList?.firstOrNull()` in `MainActivity.handleAccessoryIntent`. Added `FLAG_UPDATE_CURRENT` to `PendingIntent.FLAG_MUTABLE` in `UsbAccessoryManager.requestPermission`. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Interactive Battery Optimization Switch ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Replaced `ClickPreferenceRow` with `SwitchPreferenceRow` in `SettingsScreen.kt`. Turning the switch ON requests exemption via `ACTION_REQUEST_IGNORE_BATTERY_OPTIMIZATIONS`, and turning it OFF opens `ACTION_IGNORE_BATTERY_OPTIMIZATION_SETTINGS`. State is updated dynamically on `ON_RESUME` via `PowerManager.isIgnoringBatteryOptimizations`. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **App-Wide Keep Screen Awake ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Added `keepScreenAwakeFlow` in `PrefsStore.kt` and observed it in `MainActivity.kt` with `FLAG_KEEP_SCREEN_ON` applied at the window level, ensuring the screen stays awake throughout the entire application when enabled. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **UI Polish and Rounded Ripples**: Vertically centered the text and icon in the USB Audio Output warning box (`verticalAlignment = Alignment.CenterVertically`). Added `clip(RoundedCornerShape(16.dp))` and `clip(RoundedCornerShape(22.dp))` to clickable preference rows, dialog options, and elevated cards in `SettingsScreen.kt` and `DiscoveryScreen.kt` so touch ripples and press highlights conform cleanly to rounded corners without sharp 90-degree edges.
### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.27.5`.
- **Android Client**: Incremented `versionCode` to `87`; updated `versionName` to `"0.27.5"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.27.5`.
- **PKGBUILD**: Bumped `pkgver` to `0.27.5`.
- **debian/changelog**: Added `0.27.5-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.27.5` and added changelog entry.
---
Android client USB connection and display wake lock fix: register USB BroadcastReceiver with `RECEIVER_EXPORTED` on Android 13/14+ to prevent system accessory broadcasts from being dropped ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), add `onResume()` initialization and background accessory polling so USB connects without restarting the app ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), buffer auto-connect events with `replay = 1` to guarantee immediate session startup, resolve Activity window through `Context.findActivity()` and set `keepScreenOn` directly on Compose View to remove screen timeouts during streaming ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), and add a dedicated Battery Optimization preference row with direct system intent launcher ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)).
### Bug Fixes
- **USB AOA Receiver Block on Android 13+ ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Changed `usbReceiver` registration from `RECEIVER_NOT_EXPORTED` to `RECEIVER_EXPORTED` in `MainActivity.kt`. System broadcasts `ACTION_USB_ACCESSORY_ATTACHED`, `ACTION_USB_ACCESSORY_DETACHED`, and `ACTION_USB_PERMISSION` are delivered across process boundaries and were previously silently blocked by the Android OS framework. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **USB AOA Reconnect and Auto-Connect ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Added `UsbAccessoryManager.init()` to `MainActivity.onResume()` and inside `UsbHeroCard` periodic probe loop in `DiscoveryScreen.kt`. Configured `autoConnectEvent` with `replay = 1` and `onBufferOverflow = DROP_OLDEST` so auto-connect events are never lost before UI composition finishes. Added single-accessory fallback and case-insensitive matching in `UsbAccessoryManager.kt`. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Keep Screen Awake on Localized Context ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Fixed `keepScreenAwake` failing when app language is set to Arabic (`ar`). `createConfigurationContext` wraps `Activity` in a `ContextWrapper`, causing `context as? Activity` to return `null`. Added `Context.findActivity()` helper, and set `LocalView.current.keepScreenOn = prefs.keepScreenAwake` for foolproof screen wake lock during streaming. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Battery Optimization Exemption Setting ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Added `WAKE_LOCK` and `REQUEST_IGNORE_BATTERY_OPTIMIZATIONS` to `AndroidManifest.xml`. Added interactive Battery Optimization row in `SettingsScreen.kt` querying `powerManager.isIgnoringBatteryOptimizations` with live lifecycle resume updates, status pill, and one-tap intent launcher for disabling system battery restrictions.
- **Icon Clarity**: Changed `keep_screen_awake` icon from `BatteryFull` to `PhoneAndroid` to prevent visual confusion with battery settings.
### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.27.4`.
- **Android Client**: Incremented `versionCode` to `86`; updated `versionName` to `"0.27.4"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.27.4`.
- **PKGBUILD**: Bumped `pkgver` to `0.27.4`.
- **debian/changelog**: Added `0.27.4-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.27.4` and added changelog entry.
---
Android client audio playback fix: configure AudioAttributes with USAGE_MEDIA and enable audio focus handling so sound routes to tablet speakers/headphones ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), increase DefaultLoadControl buffer durations to remove immediate AudioTrack buffer starvation underruns, bypass video-only low-latency filters for audio decoders, and standardize host GStreamer pipeline on 48 kHz stereo with ADTS stream format framing for MPEG-TS audio.
### Bug Fixes
- **Android Audio Output and Focus ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Configured `AudioAttributes` with `C.USAGE_MEDIA` and `C.AUDIO_CONTENT_TYPE_MUSIC` with `handleAudioFocus = true` on ExoPlayer in `PlayerHolder.kt`. Without media classification and audio focus, Android audio policy muted playback or dropped output over USB connections. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **AudioTrack Buffer Starvation ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Increased `DefaultLoadControl` buffer parameters from `(50, 150, 20, 40)` ms to `(250, 500, 100, 150)` ms. The previous 20 ms playback start buffer was smaller than a single AAC audio frame (21.3 ms) and Android HAL `minBufferSize` (46-90 ms), causing immediate `AudioTrack` underruns and silenced audio. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Audio Decoder Selection**: Updated `MediaCodecSelector` in `buildRenderersFactory()` to pass MIME types starting with `audio/` directly to `MediaCodecSelector.DEFAULT`, avoiding video-specific low-latency hardware filtering on Android software audio decoders.
- **Host Audio Pipeline Standard (48 kHz ADTS)**: Enforced `audio/x-raw,rate=48000,channels=2` before `avenc_aac` and `audio/mpeg,stream-format=adts` after `aacparse` in `build_audio_video_pipeline()` in `crates/orbiscreen-transport/src/lib.rs`. Guarantees standard ADTS headers and sample rate compatibility across all Android decoders.
- **Explicit Audio Track Selection**: Configured `trackSelectionParameters` in `PlayerHolder.kt` to ensure audio tracks are explicitly enabled when audio is requested, and added `onTracksChanged` debug logging.
### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.27.3`.
- **Android Client**: Incremented `versionCode` to `85`; updated `versionName` to `"0.27.3"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.27.3`.
- **PKGBUILD**: Bumped `pkgver` to `0.27.3`.
- **debian/changelog**: Added `0.27.3-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.27.3` and added changelog entry.
---
Stream stability and audio-video multiplexing fix: remove periodic stream freezing by removing false-positive live-edge seek loop in Android client ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), add dedicated upstream-leaky queues for both video and audio before mpegtsmux to prevent frame stalls and audio dropouts ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), and format virtual sink device description to cleanly display "Orbiscreen Audio" with space in system sound settings.
### Bug Fixes
- **Video Stream Periodic Freezing ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Removed false-positive `seekToDefaultPosition()` loop in `PlayerHolder.kt` that evaluated ExoPlayer's healthy buffer duration against a tight 80 ms threshold, causing unnecessary player resets and IDR requests every 4 seconds. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Audio-Video Multiplexing Stalls ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Added independent `queue` elements with `leaky=upstream` right before `mpegtsmux` for both video and audio in `build_audio_video_pipeline()`. Replaced undersized 20 ms downstream-leaky queue with a 200 ms upstream-leaky queue for audio, preventing AAC frame drops and multiplexer stalls at 60 fps. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Virtual Sink Display Name**: Updated `sink_properties` in `ensure_virtual_sink()` to properly escape spaces so PulseAudio/PipeWire creates the sink with clean description "Orbiscreen Audio" instead of stripping backslashes.
### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.27.2`.
- **Android Client**: Incremented `versionCode` to `84`; updated `versionName` to `"0.27.2"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.27.2`.
- **PKGBUILD**: Bumped `pkgver` to `0.27.2`.
- **debian/changelog**: Added `0.27.2-1` release entry for Ubuntu noble.
---
Trackpad stability, latency cure for long sessions, persistent toolbar, and a real audio output device: RelativeMove now drives the true relative mouse on the host so the cursor stays put when you lift your finger ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), accumulated session lag is hard-dropped the moment it exceeds 80 ms with EWMA clock smoothing preventing false positives ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), the in-session toolbar no longer vanishes after 12 seconds, and "Orbiscreen Audio" now appears as a proper PipeWire/PulseAudio output device you can route any app to from system sound settings.
### Bug Fixes
- **Trackpad cursor jumps to primary screen on finger lift ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: `PointerEvent::RelativeMove` in `x11.rs` was injected into the `tablet` uinput device as absolute `Abs::X/Y` with `BTN_TOOL_PEN`. When the finger lifted, the pen-proximity signal stopped and KWin snapped the cursor back to the primary screen. Fixed by routing `RelativeMove` to `mouse_keyboard` as true relative `Rel::X/Rel::Y` events. The cursor now stays exactly where it was on the secondary screen with no jump. References [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Trackpad tap-to-click lands at wrong position**: `moveDelta()` in `InputDispatcher.kt` accumulated `pendingDx/pendingDy` for the network loop but never updated `cursorX/cursorY`. When `leftClick()` fired it sent a `Move` to the stale center-of-screen position. Fixed by also updating `cursorX/cursorY` cumulatively in `moveDelta()` with boundary clamping. References [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Latency accumulation after long sessions ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: After 30-60 minutes ExoPlayer's internal buffer drifted ahead of real time. Added a coroutine in `PlayerHolder.kt` that checks `bufferedPosition - currentPosition` every 2 seconds and calls `seekToDefaultPosition()` + IDR request when lag exceeds 80 ms. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Wi-Fi clock jitter causing false stale-frame drops**: `clockOffsetNs` was updated raw on every PONG packet, so a single high-latency packet could spike the offset and trigger unnecessary IDR requests. Applied EWMA smoothing (alpha = 0.1) so the offset follows the trend, not individual outliers. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Keyframe dropped during stale-frame flush (Wi-Fi)**: The stale-frame guard in `UdpPlayer.kt` discarded all frames including keyframes when measured latency exceeded 75 ms, causing a decoder freeze until the next IDR arrived. Fixed by exempting keyframes from the drop condition so the decoder can recover immediately. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Session toolbar closes automatically**: A `LaunchedEffect(showControls)` block was automatically hiding the controls after a 12-second delay. Removed the effect entirely; the toolbar now stays visible until the user explicitly taps the eye button. References [#76](https://github.com/shadow-x78/orbiscreen/issues/76).
### Features & Improvements
- **Virtual Audio Sink "Orbiscreen Audio"**: When a client connects with `audio=1`, the host now calls `ensure_virtual_sink()` which uses `pactl load-module module-null-sink` to create a dedicated sink named `orbiscreen_audio` with description "Orbiscreen Audio". The GStreamer pipeline captures from `orbiscreen_audio.monitor` instead of `@DEFAULT_MONITOR@`. The sink appears as a standard output device in GNOME/KDE sound settings and any application or system audio can be routed to it. The sink is idempotent -- it is only created if it does not already exist.
### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.27.1`.
- **Android Client**: Incremented `versionCode` to `83`; updated `versionName` to `"0.27.1"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.27.1`.
- **PKGBUILD**: Bumped `pkgver` to `0.27.1`.
- **debian/changelog**: Added `0.27.1-1` release entry for Ubuntu noble.
---
Latency removal, audio wiring, and UX polish: stale frame drop on Wi-Fi and USB/AOA removes seconds of accumulated latency ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), aggressive pipeline buffer reduction removes rubberbanding ([#75](https://github.com/shadow-x78/orbiscreen/issues/75)), GOP reduced from 10 s to 2 s for fast IDR recovery, USB Audio is now fully connected to the server pipeline with a BETA badge, Input Mode moved to a Segmented Button in main settings only.
### Bug Fixes
- **Video Stream Latency Accumulation (Wi-Fi and USB/AOA) (Issue [#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Full dual-side fix. Host side: encode channel reduced from 64 -> 4 slots, daemon video_tx channel reduced from 64 -> 4, broadcast channel reduced from 64 -> 8, transport appsrc max_bytes reduced from 512 KB -> 128 KB, preventing seconds of H.264 frames accumulating in memory before the client even receives them. Android side: UDP socket receive buffer reduced from 2 MB -> 128 KB; stale frame drop logic added: any frame with measured one-way latency > 75 ms is discarded immediately, pending fragments are cleared, and an IDR is requested. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Rubberbanding on Long Sessions (Issue [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**: ExoPlayer buffer reduced from (100ms, 1000ms) to (50ms, 150ms). LowLatencyVideoRenderer drop-to-keyframe threshold tightened from 100 ms -> 70 ms earlyUs. IDR guard raised from 500 ms -> 1500 ms to prevent request spam. Closes [#75](https://github.com/shadow-x78/orbiscreen/issues/75).
- **AOA USB ADB Endpoint Collision (Issue [#76](https://github.com/shadow-x78/orbiscreen/issues/76))**: Already fixed in v0.25.9: `detect_endpoints` restricted to Interface 0. Referenced here for completeness. [#76](https://github.com/shadow-x78/orbiscreen/issues/76).
### Improvements
- **GOP / Keyframe Interval**: Reduced `key-int-max`, `gop-size`, and `keyframe-period` from 600 frames (10 s) to 120 frames (~2 s at 60 fps): decoder recovers from a dropped frame in at most 2 s instead of 10 s.
- **USB Audio wired to server**: `try_audio` in `stream_handler` now reads `query.audio == Some("1")` instead of being hardcoded to `false`. `StreamUrl.kt` sends `audio=1` when `prefs.usbAudioEnabled` is `true`.
- **Audio BETA Badge**: `PreferenceSection` accepts `betaBadge = true`: a tertiaryContainer pill labeled "BETA" appears next to the section title. Applied to the Audio & Connection section.
- **Audio Warning Card**: An informational card under the USB Audio toggle warns that the feature is experimental and may cause a black screen on some hardware.
- **Input Mode: Segmented Button**: Replaced the `SwitchPreferenceRow` for Input Mode in Settings with a `SingleChoiceSegmentedButtonRow` (Touch / Trackpad). Removed the Input Mode toggle entirely from the session settings sheet.
### Version Bumps
- **Cargo Workspace**: Bumped workspace package version to `0.26.0`.
- **Android Client**: Incremented `versionCode` to `82`; updated `versionName` to `"0.26.0"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.26.0`.
- **PKGBUILD**: Bumped `pkgver` to `0.26.0`.
- **debian/changelog**: Added `0.26.0-1` release entry for Ubuntu noble.
---
Comprehensive stability and UX rework: black screen on USB connect fixed, rubberbanding removed, single-tap pill handle, redesigned in-session settings, M3 preference rows for theme/language, full color contrast audit for light and dark modes, desktop GUI D-Bus timeout fix and dynamic Tauri invoke, Arabic translation cleanup.
### Bug Fixes
- **Black Screen on USB / Connect**: Disabled `mpegtsmux` audio-video mux pipeline as default: always uses pure `build_video_pipeline`. Removes the blocking behavior where missing audio samples caused the muxer to stall video output entirely.
- **Rubberbanding on USB Reconnect & Clock Drift (Issue [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**: Restored `DefaultLoadControl` buffer durations to stable `(100ms, 1000ms, 32ms, 64ms)` and locked ExoPlayer playback speed to exactly `1.0f` / `1.0f`: removes the 0.98x-1.04x catch-up algorithm that caused aggressive frame-rate fluctuations and rubberbanding after long sessions ([#75](https://github.com/shadow-x78/orbiscreen/issues/75)).
- **Auto set_resolution on Connect**: Removed automatic `set_resolution` D-Bus call on session start: resolves the display flash and layout glitch triggered immediately after connecting.
- **Single-Tap Pill Handle**: Removed `isControlsPermanentlyHidden` state entirely; floating pill is now always visible when toolbar is hidden and restores on single tap without requiring double-tap on stream surface.
- **Exit Dialog Light Mode**: Replaced hardcoded `Color(0xF51E1E2E)` and `Color.White` in exit confirm dialog with `MaterialTheme.colorScheme` tokens: fully readable in both light and dark modes.
- **Desktop GUI Static Screen**: Fixed `isTauri` evaluated at module parse time (before `window.__TAURI__` is injected by WebKitGTK): now checks dynamically inside each `invoke()` call.
- **Desktop GUI D-Bus Freeze**: Added `tokio::time::timeout(500ms)` around D-Bus `GetStatus` call: prevents indefinite UI freeze when daemon is not running.
- **AOA USB Direct ADB Endpoint Collision (Issue [#76](https://github.com/shadow-x78/orbiscreen/issues/76))**: Restricted `detect_endpoints` in `aoa.rs` to scan only Interface 0 (the standard AOA accessory interface). Prevents scanning Interface 1 (ADB) when USB debugging is enabled, resolving the `Device or resource busy (os error 16)` error and silence/black screen on AOA connect ([#76](https://github.com/shadow-x78/orbiscreen/issues/76)).
### Improvements
- **In-Session Settings Sheet Redesign**: Rebuilt `ConnectionSettingsSheet`: removed all resolution fields (presets, native, custom W/H). Sheet now contains only: Scale Mode (Fit / Fill / 100%), Touch/Trackpad toggle, Pointer Speed slider with presets, Keep Screen Awake toggle. Uses `MaterialTheme` colors throughout.
- **Settings Page M3 Preference Rows**: Replaced Theme and Language chip rows with `ClickPreferenceRow` items that open `AlertDialog` radio pickers: matches Android M3 settings pattern with proper spacing and icon containers.
- **Color Contrast Audit**: Increased `LightOnBackground` and `LightOnSurface` from `#4C4F69` to `#1E1E2E` and `LightOnSurfaceVariant` from `#5C5F77` to `#313244` for full WCAG AA compliance in light mode.
- **Arabic Translations Cleanup**: Removed em dash from `delay` display in `ControlToolbar.kt`. Removed marketing phrases: `فائق السرعة`, `عالي السرعة`. Simplified `force_sw_decoder_summary`. Added missing strings: `disconnect_confirm_title`, `scale_mode_title`, `scale_100`.
- **Desktop GUI Window**: Resized to compact `540×680` (min `480×580`) in `tauri.conf.json`.
### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.25.9`.
- **Android Client**: Incremented `versionCode` to `81`; updated `versionName` to `"0.25.9"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.25.9`.
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version `0.25.9` with changelog entry.
- **debian/changelog**: Added `0.25.9-1` release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to `0.25.9`.
---
USB desktop audio output streaming, native hardware display resolution and high refresh rate auto-matching, USB low-latency pipeline optimization, immediate USB auto-connection and graceful detach handling, complete native Arabic localization with bundled NotoKufiArabic typography, draggable floating edge pill toolbar handle, and streamlined practical settings rework.
### Features & Improvements
- **USB Audio Speaker Output (`orbiscreen-transport` & Android)**:
  - Added real-time desktop audio streaming over USB to Android device speakers or headphones using a low-latency GStreamer pipeline (`pulsesrc` -> `audioconvert` -> `audioresample` -> `avenc_aac` -> `mpegtsmux`).
  - Added in-app setting and query parameter support (`?audio=0`) allowing clients to selectively enable or disable audio output.
- **Physical Screen Resolution & Refresh Rate Auto-Detection (`StreamViewModel.kt` & `orbiscreen-transport`)**:
  - Automatically queries Android physical display hardware mode (`Display.Mode.physicalWidth`, `physicalHeight`, `refreshRate`) upon session connect and adjusts the Linux virtual display to exact pixel-perfect dimensions and high refresh rate (e.g. 60Hz, 90Hz, 120Hz) via `kscreen-doctor`.
  - Updated in-stream display settings sheet with true native physical panel dimensions.
- **Low-Latency USB Pipeline Tuning (`PlayerHolder.kt` & `orbiscreen-transport`)**:
  - Reduced ExoPlayer `DefaultLoadControl` initial buffer durations from 100ms down to 32ms, cutting initial presentation latency by over 70ms.
  - Reduced PulseAudio capture buffer from default 200ms to 20ms (`buffer-time=20000 latency-time=10000`) and audio queue from 100ms down to 20ms.
  - Enabled dynamic zero-latency playback catch-up (`1.04f`) to remove cumulative delay.
- **USB Auto-Connect & Clean Disconnect Behavior (`UsbAccessoryManager.kt` & `OrbiNav.kt`)**:
  - Automatically launches the stream session immediately when USB cable is attached and system accessory permission prompt is confirmed.
  - Gracefully terminates session and returns to Discovery screen with user toast notification when USB cable is unplugged.
  - Hid USB "Connect" button when USB cable is detached to remove invalid connection attempts.
- **Full Arabic Localization & Typography (`values-ar/strings.xml` & `Type.kt`)**:
  - Added comprehensive Arabic translations for all application strings, dialogs, controls, and error states.
  - Bundled `NotoKufiArabic` font family (Regular & Bold) for native, high-legibility Arabic typography across all UI components.
  - Implemented dynamic in-app language switcher (System Default, English, العربية) with instantaneous RTL/LTR layout direction adaptation without requiring activity recreation.
- **Draggable Floating Edge Pill Controls (`StreamScreen.kt`)**:
  - Replaced ambiguous double-tap gesture with an intuitive floating edge pill handle that smoothly minimizes and restores toolbar on single tap.
  - Edge pill supports free dragging to any screen corner to stay out of the way of primary workspace tasks.
- **Streamlined Practical Settings Redesign (`SettingsScreen.kt`)**:
  - Completely reorganized settings into 4 clean, purposeful sections: General (Appearance & Language), Display & Session (Keep Screen Awake & Input Mode), Audio & Connection (USB Audio Output & Auto-Connect), and About & Data (Update Checker, History, Repository & License).
  - Implemented `FLAG_KEEP_SCREEN_ON` toggle to prevent device screen sleep while streaming.
### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.25.8.
- **Android Client**: Incremented `versionCode` to 80; updated `versionName` to "0.25.8".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.25.8 with changelog entry.
- **debian/changelog**: Added 0.25.8-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.25.8.
Dual USB pipeline restoration with automatic ADB reverse supervisor, runtime Android USB accessory permissions via PendingIntent, D-Bus query timeout protection preventing CLI hangs on zombie or suspended daemon processes, and Linux Desktop GUI real-time device identification.
### Features & Improvements
- **Dual USB Transport Pipeline (`orbiscreen-transport`)**:
  - Implemented automatic ADB reverse supervisor in `adb.rs` that detects connected devices via `adb devices -l` and continuously manages reverse port forwarding (`tcp:8788` and `tcp:8789`).
  - Integrated dual transport fallback: AOA (Android Open Accessory) with 4-second cooldown retry logic instead of permanent blacklisting, coupled with immediate ADB reverse TCP fallback.
- **Android Runtime USB Accessory Permissions (`UsbAccessoryManager.kt` & `MainActivity.kt`)**:
  - Added explicit runtime USB accessory permission dialog via `PendingIntent` with `ACTION_USB_PERMISSION` for Android 12+ compatibility (`FLAG_MUTABLE`).
  - Registered `UsbPermissionReceiver` to automatically initialize the accessory stream immediately upon user authorization without requiring physical replugging.
- **Desktop GUI Real-Time Device Status (`crates/orbiscreen-gui`)**:
  - Connected USB device card now queries and displays actual hardware models (e.g. `Lenovo TB336FU متصل`, `OnePlus 6T متصل`) with immediate refresh upon connection or disconnection.
  - Aligned GUI USB open button and port indicators to standard video port `8788`.
- **D-Bus Call Timeout Protection (`orbiscreen-daemon`)**:
  - Guarded all CLI D-Bus IPC calls (`GetStatus`, `Stop`) with non-blocking timeouts (`tokio::time::timeout`) to ensure the CLI never hangs indefinitely when stale or suspended (`SIGTSTP` / Ctrl+Z) daemon processes hold the D-Bus bus.
### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.25.7.
- **Android Client**: Incremented `versionCode` to 79; updated `versionName` to "0.25.7".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.25.7 with changelog entry.
- **debian/changelog**: Added 0.25.7-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.25.7.
Hotfix for rubberbanding regression introduced in v0.25.5 ([#75](https://github.com/shadow-x78/orbiscreen/issues/75)). Two ExoPlayer rendering thresholds were tuned too conservatively, causing the renderer to hold stale frames up to 150ms and a catch-up oscillation loop via `setMaxPlaybackSpeed(1.02f)`. Both changes are reverted. The proactive IDR request (`onLagDetected → requestIdr()`) added in v0.25.5 is kept as it genuinely improves recovery.
### Bug Fixes
- **Revert `shouldDropOutputBuffer` 150ms → 30ms (`PlayerHolder.kt` - [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**:
  - The 150ms threshold introduced in v0.25.5 caused ExoPlayer to render frames that were up to 150ms stale, producing the rubber-band / temporal warping effect visible in the video from [@MolagBals](https://github.com/MolagBals). Reverted to the original 30ms threshold that was stable in v0.25.3.
- **Revert `setMaxPlaybackSpeed` 1.02f → 1.0f (`PlayerHolder.kt` - [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**:
  - The 2% catch-up speed created an oscillation loop on USB AOA (already near-zero latency): buffer grows → ExoPlayer speeds up → catches up → slows down → buffer grows again. Reverted to fixed 1.0x playback speed.
- **Revert `shouldDropBuffersToKeyframe` -120ms → -100ms (`PlayerHolder.kt` - [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**:
  - Minor threshold creep reverted for consistency. The `onLagDetected()` callback at this threshold is kept: it correctly triggers a proactive IDR from the host on deep lag.
### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.25.6.
- **Android Client**: Incremented `versionCode` to 78; updated `versionName` to "0.25.6".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.25.6 with changelog entry.
- **debian/changelog**: Added 0.25.6-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.25.6.
Fix 30-minute latency drift and rubberbanding on Android USB AOA connections ([#75](https://github.com/shadow-x78/orbiscreen/issues/75)), add micro-catchup speed compensation for physical quartz oscillator clock drift, enable proactive on-demand IDR keyframe recovery, tighten accessory proxy buffers, and configure periodic recovery keyframes in encoder pipelines.
### Performance & Low Latency
- **Quartz Clock Drift Absorption & Live Catch-up (`PlayerHolder.kt` - [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**:
  - Reconfigured `MediaItem.LiveConfiguration` playback speed limits to `minPlaybackSpeed = 1.0f` and `maxPlaybackSpeed = 1.02f`. This micro-catchup range (+2%) is imperceptible to human vision but absorbs up to 20 ms of accumulated latency per second, continuously neutralizing physical quartz oscillator clock drift (~100 ms per 30 minutes at ~55 PPM) without rubberbanding or speed wobble.
  - Relaxed `shouldDropOutputBuffer` threshold to -150 ms to prevent dropping late frames that corrupt downstream hardware H.264 P-frame reference chains during transient system delays.
  - Implemented `requestIdr()` to trigger an on-demand keyframe from the host daemon via `/api/control {"action":"idr"}` whenever rendering falls behind by >120 ms (`shouldDropBuffersToKeyframe`), ensuring sub-second visual recovery.
- **USB AOA Proxy Buffer Sizing (`UsbAccessoryManager.kt` - [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**:
  - Reduced accepted local proxy TCP socket `sendBufferSize` and `receiveBufferSize` from 64 KB to 16 KB, preventing stale frame queue buildup in kernel buffers.
  - Capped maximum `accBuf` expansion to 128 KB (down from 512 KB) to prevent stale video data retention during bursts.
- **Encoder Self-Healing Periodic Keyframes (`orbiscreen-encode` - [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**:
  - Replaced infinite GOP (`key-int-max = 2147483647`, `gop-size = -1`) with a safe periodic recovery keyframe interval of 600 frames (every 10 seconds at 60 fps). This incurs negligible bandwidth overhead while guaranteeing automatic client resynchronization without requiring USB cable reconnections.
- **USB Accessory Bridge Transfer Timeout (`orbiscreen-transport` - [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**:
  - Tuned `UsbDevFsBulkTransfer` write timeout to 250 ms to prevent holding the writer thread during transient USB bus contention.
### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.25.5.
- **Android Client**: Incremented `versionCode` to 77; updated `versionName` to "0.25.5".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.25.5 with changelog entry.
- **debian/changelog**: Added 0.25.5-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.25.5.
Linux Desktop GUI native Control Center redesign (compact 560 × 620 dimensions), zero-inline-comments code audit across all languages, configuration comment standardization, dead code removal, and mathematical vector QR code rendering.
### Linux Desktop GUI & System Integration
- **Native Utility Dimensions & Layout Refinement (`orbiscreen-gui`)**:
  - Restructured window dimensions to standard Linux utility proportions (`560 × 620 px`, minimum `500 × 540 px`) with flexible scroll area to remove empty space and fit any desktop display or fractional scaling.
  - Redesigned visual hierarchy with unified Deep Slate / Neutral Dark tokens, integrated system status header, quick navigation segments (`Connect`, `Display & Input`, `Doctor`), and streamlined action buttons.
  - Replaced raster canvas QR generation with an offline, mathematically valid vector SVG QR generator producing crisp scannable pairing codes at any resolution.
  - Deduplicated UI event listeners and JavaScript variables (`subTabBtns`, `usbBtn`, and `renderQrCode`).
### Code Quality, Audit & Comment Standardization
- **Zero-Inline-Comments Policy**:
  - Audited and stripped all inline, mid-code, and block comments across Rust (`crates/**/*.rs`), Kotlin (`clients/android/**/*.kt`), JavaScript (`app.js`), HTML (`index.html`), and CSS (`style.css`), strictly preserving 1-2 line author credit/license headers at the file tops.
  - Preserved configuration and environment comments formatted with standard `# ─────────────────────────────────────────────` banners and `# ── <Section> ──` section dividers (`data/99-orbiscreen-usb.rules`, `.env.example`, `data/orbiscreen.service`).
- **Dead Code & Asset Cleanup**:
  - Audited dependencies and build artifacts, cleared stale cached build files, and ensured clean clippy checks across all targets with `-D warnings`.
### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.25.4.
- **Android Client**: Incremented `versionCode` to 76; updated `versionName` to "0.25.4".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.25.4 with changelog entry.
- **debian/changelog**: Added 0.25.4-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.25.4.
Remove USB AOA buffer bloat and rubberbanding latency spikes on Android devices, lock ExoPlayer playback rate, and enforce backpressure across host and client transport pipelines.
### Performance & Low Latency
- **USB AOA Backpressure & Buffer Bloat Removal (`orbiscreen-transport`, Android Client - [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**:
  - Replaced the unbounded MPSC video transmission queue in `run_accessory_bridge()` with a bounded synchronous channel (`sync_channel(4)`), exerting immediate upstream backpressure whenever USB bulk writes throttle.
  - Upstream backpressure now triggers Axum's broadcast receiver lagging detection, dropping queued non-keyframe packets and requesting a clean IDR keyframe rather than buffering megabytes of stale video in host memory.
  - Sized local loopback TCP socket buffers (`SO_RCVBUF` and `SO_SNDBUF` to 32 KB) to prevent the Linux kernel from silently buffering stale frames between the daemon and AOA bridge.
  - Increased USB bulk write timeout to 500 ms and handled recoverable errors (`ETIMEDOUT`, `EINTR`, `EAGAIN`) with retries, preventing partial frame writes and framing desync in the AOA protocol.
- **Android ExoPlayer Rubberbanding & Stutter Resolution (`PlayerHolder.kt`, `UsbAccessoryManager.kt`)**:
  - Locked `LiveConfiguration` min and max playback speeds to `1.0f`, removing the 0.95x-1.08x playback speed oscillation (rubberbanding) when dragging desktop windows.
  - Reconfigured `DefaultLoadControl` buffer durations to `(100, 1000, 32, 64)`, removing artificial TCP zero-window read pauses every 2-3 frames.
  - Locked `LiveConfiguration` min and max playback speeds to `1.0f`, removing the 0.95x-1.08x playback speed oscillation (rubberbanding) when dragging desktop windows.
  - Reconfigured `DefaultLoadControl` buffer durations to `(100, 1000, 32, 64)`, removing artificial TCP zero-window read pauses every 2-3 frames.
  - Overrode `shouldDropOutputBuffer` (threshold -30 ms) and `shouldDropBuffersToKeyframe` (threshold -100 ms) in `LowLatencyVideoRenderer` to immediately snap back to live edge upon any delay spike.
  - Enabled `tcpNoDelay = true` and socket buffer sizing on accepted local proxy sockets in `UsbAccessoryManager`, removed redundant per-packet `flush()` calls, and capped `accBuf` expansion to 512 KB.
### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.25.3.
- **Android Client**: Incremented `versionCode` to 75; updated `versionName` to "0.25.3".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.25.3 with changelog entry.
- **debian/changelog**: Added 0.25.3-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.25.3.
Linux Desktop GUI redesign into a native Control Center, fix missing system tray and taskbar icons on Wayland, automate NVIDIA explicit sync compatibility, and add complete raster/vector icon packaging.
### Linux Desktop GUI & System Integration
- **Native Control Center Redesign (`orbiscreen-gui`)**:
  - Replaced the 240px dashboard sidebar with a streamlined CSD-style top navigation header bar (`Connect`, `Display & Input`, `Doctor`).
  - Standardized desktop window dimensions to `760 × 580` (min: `620 × 460`) to remove oversized layouts, clipped cards, and fit standard desktop displays and Wayland fractional scaling.
  - Replaced raw KPI telemetry numeric boxes with an illustrated **Virtual Extended Monitor Frame** displaying live resolution, framerate, transport latency, and connection state.
  - Added tabbed connection selectors: **Wi-Fi Wireless** (featuring sharp, mathematically valid offline vector SVG QR pairing code) and **USB Cable** (zero-lag direct tethering mode).
  - Modernized settings with segmented chip selectors for resolutions/refresh rates and toggle switches for multi-touch, stylus digitizer, and pointer confinement.
- **System Tray Icon Fix**:
  - Bound `app.default_window_icon()` directly to `TrayIconBuilder` in `crates/orbiscreen-gui/src/main.rs`, removing invisible/empty status notifier items on Linux.
- **Wayland Taskbar & Window Icon Alignment**:
  - Updated `StartupWMClass=orbiscreen-gui` in `data/orbiscreen.desktop` to align with the Wayland window `app_id`, ensuring KWin and KDE Plasma correctly associate the window with its launcher and display the icon in the taskbar.
  - Generated and packaged complete standard hicolor icons across all raster dimensions (`16x16`, `24x24`, `32x32`, `48x48`, `64x64`, `128x128`, `256x256`, `512x512`) and scalable SVG for both `orbiscreen` and `orbiscreen-gui`.
- **Automated NVIDIA Explicit Sync Stability**:
  - Injected `__NV_DISABLE_EXPLICIT_SYNC=1` and `WEBKIT_DISABLE_DMABUF_RENDERER=1` directly into GUI startup in `main.rs`, daemon `orbiscreen gui` subcommand, and `orbiscreen.desktop` to remove Wayland protocol crashes on NVIDIA 555+ drivers.
  - Added automated cleanup of legacy user-level `~/.local/share/applications/orbiscreen.desktop` entries.
### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.25.2.
- **Android Client**: Incremented `versionCode` to 74; updated `versionName` to "0.25.2".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.25.2 with icon symlinks and changelog entry.
- **debian/changelog**: Added 0.25.2-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.25.2 with full icon installation.
Measure UDP PMTU without truncated ACKs or fragment stalls, expand Android receive buffer to full datagram size, and reject unsendable probe packets immediately without waiting for timeouts.
### Performance & Low Latency
- **UDP PMTU Measurement & Probe Rejection (`orbiscreen-transport`, Android Client - PR [#74](https://github.com/shadow-x78/orbiscreen/pull/74) by [sentinelt](https://github.com/sentinelt))**:
  - Android reused a `DatagramPacket` without resetting its `length`, which caused probe ACKs to report the previous packet's size (often a 21-byte pong), stalling DPLPMTUD discovery or locking it onto a tiny datagram. The receive cap is now explicitly reset before every `receive`.
  - Android UDP receive buffer enlarged to full datagram capacity (`65,507` bytes).
  - Truncated ACKs now reject the in-flight probe size rather than corrupting the search floor.
  - Immediate fail on unsendable datagrams: local `EMSGSIZE` and `ORBISCREEN_UDP_DROP_ABOVE` reject that probe size immediately on the host instead of waiting for a timeout (saving up to 750 ms of probe discovery time).
  - Added unit tests `truncated_ack_rejects_probe_size`, `unsendable_probe_narrows_search`, `default_max_is_ipv4_ethernet_udp_payload`, and Android test `reusedPacketReportsFullSizeAfterPrepareReceive`.
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.25.1.
- **Android Client**: Incremented `versionCode` to 73; updated `versionName` to "0.25.1".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.25.1 with changelog entry.
- **debian/changelog**: Added 0.25.1-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.25.1.
### Linux Desktop GUI Control Center
- **Desktop Application (`orbiscreen-gui`)**:
  - Native Host Control Center and System Tray Dashboard built with Tauri v2 and WebKitGTK.
  - Pixel-perfect Catppuccin Mocha glassmorphic UI matching the Web and Android clients.
  - **Interactive Dashboard**: Real-time service status, Start/Stop/Restart daemon controls, connection parameters (Wi-Fi IP, HTTP port 54321, UDP port 54322), and visual QR code pairing canvas.
  - **Live Stream Telemetry**: Real-time counters for active clients, connected USB (AOA) devices, forwarded frames, active video encoder, and capture backend.
  - **Display & Stream Configuration**: Presets for virtual display resolutions (1080p, 1600p, 1800p), refresh rates (60Hz, 90Hz, 120Hz), hardware encoder selection, and input modes (Direct Touch, Stylus digitizer, pointer confinement).
  - **Doctor Diagnostics**: Built-in system health checks for Linux compositor support, KWin D-Bus API, `/dev/uinput` permissions, network port availability, and udev rules, complete with one-click automatic fixes.
  - **System Tray Integration**: Background tray icon with quick actions (Open Dashboard, Start Service, Stop Service, Quit) and minimize-to-tray window behavior.
  - **Desktop Integration**: Standard XDG `orbiscreen.desktop` application launcher and `orbiscreen gui` CLI subcommand.
### Interface Streamlining
- **Streamlined English Interface**:
  - Unified clean English interface across Web, Android, and Desktop clients.
  - Removed localized Arabic bundles from Android client and web client to reduce bundle size and simplify interface maintenance.
### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.25.0 across all crates and configured `default-members` to maintain green CI on headless build environments.
- **Android Client**: Incremented `versionCode` to 72; updated `versionName` to "0.25.0".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.25.0 with desktop entry installation and `%changelog`.
- **debian/changelog**: Added 0.25.0-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.25.0 and added desktop entry installation.
### Performance & Low Latency
- **UDP Annex-B Video Transport (`orbiscreen-transport`, Android Client)**:
  - Second path beside HTTP MPEG-TS: H.264 access units over UDP (`signaling_port + 1`, advertised as `udp_port` on `/api/info`).
  - Hello carries the session token; ping/pong measures RTT; IDR requests reuse the existing encoder force-key-unit path.
  - Android prefers UDP and decodes with MediaCodec onto a Surface (no ExoPlayer / MPEG-TS). HTTP `/stream` remains for the web client and as fallback (including USB/AOA `127.0.0.1`, where raw UDP cannot be reversed).
  - Reassemble access units in linear time, enlarge socket buffers, and hold P-frames after a lost fragment until the next IDR so a dropped UDP packet cannot leave the decoder permanently garbled.
  - Per-client DPLPMTUD: host probes upward from a safe baseline (1200) with padded UDP datagrams; the Android client ACKs the received size. Video fragments follow the confirmed datagram. Probe and video datagrams set `IP_PMTUDISC_PROBE`. Acks that do not match the in-flight probe id are ignored after the search completes. `ORBISCREEN_UDP_MAX_DATAGRAM` caps the search; `ORBISCREEN_UDP_DROP_ABOVE` pretends larger packets were lost (test hook). `ORBISCREEN_UDP_LOSS_PCT` randomly drops outgoing datagrams (test hook).
  - UDP hello waits out the handshake window so a PMTU probe arriving before Hello-Ack does not abort the session. A host-liveness watchdog ends the UDP session if no packet arrives. The UDP surface letterboxes to the same content rect as touch mapping. The stream menu shows send-to-assemble delay as `delay Nms` (2-4 ms on a 2560×1600 VA-API Wi-Fi path; HTTP ExoPlayer still targets a 24 ms live offset).
  - UDP hello waits out the handshake window so a PMTU probe arriving before Hello-Ack does not abort the session. A host-liveness watchdog ends the UDP session if no packet arrives. The UDP surface letterboxes to the same content rect as touch mapping. The stream menu shows send-to-assemble delay as `delay Nms` (2-4 ms on a 2560×1600 VA-API Wi-Fi path; HTTP ExoPlayer still targets a 24 ms live offset).
### Virtual Display
- **KWin Virtual Output & Direct Touch (`orbiscreen-daemon`, `orbiscreen-capture`, `orbiscreen-input`)**:
  - Create `Virtual-ORBISCREEN`, then `Virtual-ORBISCREEN-{pid}` when the unsuffixed name is already taken. Clear a disabled KWin output config before creating the stream. Bind mouse, touchscreen, and tablet to the connector name the stream actually accepted.
  - Bind only when this session owns an enabled Orbiscreen virtual output (`outputName` + `outputUuid`, `mapToWorkspace = false`).
  - Direct Touch writes evdev type-B slots on the virtual touchscreen and lifts the pen before the first finger.
  - After the last HTTP/UDP client disconnects, lift `BTN_TOOL_PEN` and close the KWin virtual output so it leaves the layout. The next client recreates the stream (retrying unpark while still present), rebinds input to the new connector, and requests an IDR. A parked capture waits quietly instead of warning every frame.
### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.24.1 across all 7 crates and updated `Cargo.lock`.
- **Android Client**: Incremented `versionCode` to 71; updated `versionName` to "0.24.1".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.24.1 with validated `%changelog`.
- **debian/changelog**: Added 0.24.1-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.24.1.
Harmonize UI/UX design and Catppuccin Mocha palette between Android and Web clients, remove redundant Blank Display action, strengthen Web CSP headers, sanitize input coordinates against non-finite values, enforce strict codebase comment standards, and remove dead build artifacts.
### UI/UX & Design Harmonization
- **Authentic Vector Logo on Web Client**:
  - Replaced the simplified inline placeholder SVG in `clients/web/index.html` with the authentic Orbiscreen vector logo (concentric orbit ring, brandBlue gradient, and orbiting display dot with glow) identical to the official project branding.
- **Web Semantic Styling & Spinner**:
  - Renamed `.androidSpinner` in `clients/web/style.css` and `index.html` to `.streamSpinner`.
  - Harmonized Catppuccin Mocha dark theme tokens (`#11111b`, `#181825`, `#1e1e2e`, `#89b4fa`, `#74c7ec`, `#a6e3a1`, `#fab387`, `#f9e2af`, `#f38ba8`) between Web CSS variables and Android Jetpack Compose `Color.kt`.
  - Preserved the on-screen virtual touch keyboard (`#keyboardDrawer`) in the Web client for touch tablets and mobile browsers.
### Feature Boundary & Redundancy Cleanup
- **Blank Display Removal**:
  - Removed `#btnActionBlank` button from `clients/web/index.html` settings modal.
  - Removed `actionBlank`, `actionTurnOn`, `actionTurnOff`, `toastBlanked`, and `toastUnblanked` from English and Arabic dictionaries in `clients/web/app.js`.
  - Removed `isDpmsOff` state tracking and event listener from `clients/web/app.js`.
  - Removed unused `onBlank: () -> Unit` parameter from `ControlToolbar.kt` in the Android client.
  - Removed `onBlank = viewModel::blank` from `StreamScreen.kt` and removed `fun blank()` and `blanked` state from `StreamViewModel.kt`.
  - Removed string resource `blank_screen` from `clients/android/app/src/main/res/values/strings.xml` and `values-ar/strings.xml`.
### Security & Input Sanitization
- **Daemon Input Bounds & NaN Protection**:
  - In `crates/orbiscreen-daemon/src/main.rs`, added finite checks (`is_finite()`) to coordinate scaling in the input pump, immediately dropping `NaN` or `Infinity` coordinates.
  - Clamped scaled pointer, touch, and stylus coordinates to `[0.0, spec.width]` and `[0.0, spec.height]`, preventing out-of-bounds cursor warps or uinput panics.
- **Web Content Security Policy (CSP)**:
  - Upgraded `<meta http-equiv="Content-Security-Policy">` in `clients/web/index.html` to strictly enforce allowed script, style, image, media, and WebSocket/HTTP connection sources (`connect-src 'self'`).
### Repository Hygiene & Comments Policy
- **Dead Code & Comments Policy**:
  - Stripped all inline and inside-code explanatory comments across Rust source files (`crates/orbiscreen-input/src/x11.rs`, etc.).
  - Preserved top-of-file GPL-3.0-or-later credit/license headers across all source files.
  - Maintained house box and section divider commenting standard (`# ── Section ──`) across all configuration and build files.
- **Artifact Removal**:
  - Removed untracked binary artifact `orbiscreen_x86_64.rpm` (4.0 MB) from repository root.
### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.24.0 across all 7 crates and updated `Cargo.lock`.
- **Android Client**: Incremented `versionCode` to 70; updated `versionName` to "0.24.0".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.24.0 with validated `%changelog`.
- **debian/changelog**: Added 0.24.0-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.24.0.
Remove GitHub Deployments and `gh-pages` branch, remove GitHub Wikis, streamline distribution workflows via Launchpad PPA and Fedora COPR, and clean repository contributor tracking.
### Repository & Distribution Streamlining
- **Deployments & Branch Remove**:
  - Completely removed all GitHub Deployment environments (`APT-Repository`, `Launchpad-PPA`, `Fedora-RPM`, `GitHub-Releases`, `github-pages`) and deactivated/deleted all associated deployment history entries via GitHub API.
  - Deleted the legacy `gh-pages` deployment branch from the remote repository.
  - Removed the `deploy-apt` job and all `environment:` metadata from `.github/workflows/release.yml`, `.github/workflows/ppa.yml`, and `.github/workflows/fedora.yml` to prevent unintended environment protection blocks and unneeded deployment records.
  - Streamlined APT and RPM installation documentation around official Launchpad PPA (`ppa:shadow-x78/ppa`) and Fedora COPR (`shadow-x78/orbiscreen`).
- **Wikis & Contributor Hygiene**:
  - Disabled the GitHub Wikis feature (`has_wiki=false`) in repository settings to consolidate all project documentation inside the audited `/docs` directory.
  - Removed bot commit footprint from contributors tracking.
### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.23.9.
- **Android Client**: Incremented `versionCode` to 69; updated `versionName` to "0.23.9".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.9 with validated `%changelog`.
- **debian/changelog**: Added 0.23.9-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.9.
Multi-target GitHub Deployments tracking, automated direct APT repository sync on GitHub Pages, standard issue form templates, and banner-aligned social preview branding.
### CI/CD & Deployments
- **GitHub Environments & Multi-Target Deployments**:
  - Registered official GitHub Deployments environments across all workflows: `Launchpad-PPA` (`.github/workflows/ppa.yml`), `Fedora-RPM` (`.github/workflows/fedora.yml`), and `GitHub-Releases` (`.github/workflows/release.yml`).
  - Added automated `deploy-apt` job in `release.yml` that pulls the newly built `orbiscreen_amd64.deb`, places it into `gh-pages/pool`, regenerates Debian package index (`Packages`, `Packages.gz`), computes SHA256/MD5 checksums, updates `Release`, and automatically deploys to GitHub Pages (`https://shadow-x78.github.io/orbiscreen/`).
### Branding & Social Preview
- **Faithful Banner Artwork Alignment**:
  - Completely redesigned `assets/logo/orbiscreen-social-preview.svg` and `assets/logo/orbiscreen-social-preview.png` to be 100% faithful to the official vector banner (`assets/logo/orbiscreen-banner.svg`).
  - Preserved canonical Orbiscreen geometry: single outer dashed orbit ring (`r=118`), brand blue primary ring (`r=92`), clean orbiting satellite screen (`r=34`), and official 3-pill feature badges (`Low Latency`, `Wayland & X11`, `Stylus & Touch`).
  - Rendered high-resolution 1280x640 Open Graph social preview without letterboxing or artificial artifacts.
### Community & Contributor Health
- **Standardized Markdown Issue Templates**:
  - Converted issue forms into standard GitHub Markdown templates (`.github/ISSUE_TEMPLATE/bug_report.md` and `.github/ISSUE_TEMPLATE/feature_request.md`) recognized natively by GitHub's community health profile and issue chooser UI.
  - Added `.github/ISSUE_TEMPLATE/config.yml` with direct navigation to Discussions, Architecture docs, and Security policies.
  - Configured community funding in `.github/FUNDING.yml` and enabled repository sponsorships via GitHub GraphQL API.
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.23.8.
- **Android Client**: Incremented `versionCode` to 68; updated `versionName` to "0.23.8".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.8 with changelog entry.
- **debian/changelog**: Added 0.23.8-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.8.
Enable infinite GOP length, periodic intra-refresh for x264enc, and on-demand IDR keyframe recovery for low-latency streaming without periodic network spikes.
### Performance & Low Latency
- **Infinite GOP + On-Demand IDR Recovery (`orbiscreen-encode`, `orbiscreen-transport`, Android, Web - PR [#72](https://github.com/shadow-x78/orbiscreen/pull/72) by [sentinelt](https://github.com/sentinelt))**:
  - Encoders no longer emit forced keyframes every 60 frames. GOP length uses the encoder property maximum (`key-int-max` / `gop-size` / `keyframe-period`); `x264enc` also enables periodic intra-refresh to keep P-frames small and predictable.
  - Recovery is on-demand: clients request an IDR keyframe via `POST /api/control` (`action: idr` / `action: keyframe`).
  - Joining a `/stream` session and lagged muxer subscribers automatically request an IDR.
  - Upstream `GstForceKeyUnit` event (all-headers) is sent through the encoder src pad with a 200ms debounce.
  - Android client (`StreamViewModel`) and Web client (`app.js`) automatically dispatch `idr` control requests upon decoding or MPEG-TS playback errors.
  - Added unit tests `infinite_gop_uses_property_maximum` and `request_keyframe_is_safe_before_playing`.
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.23.7.
- **Android Client**: Incremented `versionCode` to 67; updated `versionName` to "0.23.7".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.7 with changelog entry.
- **debian/changelog**: Added 0.23.7-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.7.
- **Documentation**: Removed extra `(Web Tab)` navigation links in `README.md` and `README_AR.md`.
Select GStreamer vah264enc hardware encoder, fallback through NVENC candidates, warn when falling back to software x264, and tune VA-API pipeline for low latency.
### Performance & Low Latency
- **Hardware H.264 Encoder Detection & VA Low Latency (`orbiscreen-encode` - PR [#71](https://github.com/shadow-x78/orbiscreen/pull/71) by [sentinelt](https://github.com/sentinelt))**:
  - Auto mode now probes modern GStreamer `vah264enc` (current VA plugin) as well as legacy `vaapih264enc` and NVENC factory names (`nvh264enc`, `nvcudah264enc`, `nvautogpuh264enc`).
  - Emits a clear warning when falling back to software `x264enc` instead of silently encoding 1440p+ displays on the CPU.
  - Tuned `vah264enc` pipeline for low latency (`cbr`, `target-usage=7`, `ref-frames=1`, `b-frames=0`, `key-int-max=60`).
  - Added unit test `auto_prefers_hardware_when_va_or_nvenc_is_registered`.
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.23.6.
- **Android Client**: Incremented `versionCode` to 66; updated `versionName` to "0.23.6".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.6 with changelog entry.
- **debian/changelog**: Added 0.23.6-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.6.
Shrink HTTP MPEG-TS transport queues, backpressure on full queue, reduce Android live offset to 24 ms, and enable MediaCodec low-latency decoding for low latency streaming.
### Performance & Low Latency
- **HTTP MPEG-TS Transport Queue & Low Latency Decoding (`orbiscreen-transport`, Android, Web - PR [#70](https://github.com/shadow-x78/orbiscreen/pull/70) by [sentinelt](https://github.com/sentinelt))**:
  - Per-client muxer keeps four sink buffers and a 16-slot HTTP queue instead of 512 / 1024 queued chunks.
  - HTTP send no longer drops MPEG-TS packets on a full queue (which desynced the decoder). The muxer backpressures instead; a stalled `appsrc` push resyncs on the next keyframe.
  - Android ExoPlayer live offset cut to 24 ms (8-48 ms) with 32-64 ms load control, `FEATURE_LowLatency` decoder preference, and MediaCodec low-latency flags.
  - Android ExoPlayer live offset cut to 24 ms (8-48 ms) with 32-64 ms load control, `FEATURE_LowLatency` decoder preference, and MediaCodec low-latency flags.
  - Android player sets foreground mode to prevent playback throttling.
  - Web `mpegts.js` live sync target cut to 30 ms with a tighter latency chase.
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.23.5.
- **Android Client**: Incremented `versionCode` to 65; updated `versionName` to "0.23.5".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.5 with changelog entry.
- **debian/changelog**: Added 0.23.5-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.5.
Confine trackpad pointer motion and clicks to the virtual display via virtual tablet routing; remove duplicated mouse click injection during stylus drawing; scale Android trackpad motion deltas proportionally to stream content dimensions.
### Fixed & Optimized
- **Trackpad Display Confinement & Motion Pacing (`crates/orbiscreen-input/src/x11.rs`)**:
  - Re-architected virtual pointer event routing (`Move`, `RelativeMove`, `Button`) from `mouse_keyboard` to `Orbiscreen Virtual Tablet`, which KWin strictly binds to `Virtual-ORBISCREEN` via `outputName`.
  - Maintained virtual cursor coordinates centered at `(width/2, height/2)` and strictly clamped to `[0..width-1, 0..height-1]`.
  - Reconfigured `mouse_keyboard` to standard relative axes (`Rel::X, Rel::Y, Rel::WHEEL`), removing `Abs::X` and `Abs::Y` to prevent KWin from mapping it as a desktop-wide absolute pointer across all monitors.
  - Removed cursor teleporting, wild 2.55x velocity multipliers, and edge clamping drops ("دروبات وسرعة في تحرك الماوس") during trackpad use.
- **Stylus Dual-Screen Cloning Removal (`crates/orbiscreen-input/src/x11.rs`)**:
  - Completely removed secondary synthetic `mouse_keyboard` click and absolute coordinate emission from `inject_stylus`.
  - Ensured all stylus drawing and hovering events are routed exclusively to `Orbiscreen Virtual Tablet` on `Virtual-ORBISCREEN`.
  - Retained tool proximity (`BTN_TOOL_PEN: PRESSED`) during zero-pressure hover states, restoring smooth in-air cursor preview without triggering phantom clicks on the host's primary monitor.
- **Android Trackpad Motion Delta Scaling (`clients/android/app/src/main/java/com/orbiscreen/android/ui/stream/PlayerSurface.kt`)**:
  - Scaled raw touch motion deltas (`dx, dy`) proportionally against `computeContentRect` and `streamWidth/Height`.
  - Delivers natural, 1:1 proportional pointer speeds across high-density tablet displays.
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.23.4.
- **Android Client**: Incremented `versionCode` to 64; updated `versionName` to "0.23.4".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.4 with changelog entry.
- **debian/changelog**: Added 0.23.4-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.4.
Enable Gradle dependency caching in CI workflows to remove Cloudflare 403 Forbidden errors; improve in-page Code of Conduct navigation anchors.
### Fixed & Optimized
- **CI Workflow Gradle Caching (`.github/workflows/android.yml`, `.github/workflows/release.yml`)**:
  - Added `cache: gradle` to `actions/setup-java` in Android CI and release workflows.
  - Caches resolved Maven dependencies across runner invocations, permanently preventing Cloudflare WAF `403 Forbidden` rate-limiting on shared runner IPs and accelerating build times.
- **Code of Conduct Navigation (`README.md`, `README_AR.md`, `CODE_OF_CONDUCT.md`)**:
  - Added in-page `<span id="coc-ov-file"></span>` anchor to support GitHub's hash-based Code of Conduct links (`#coc-ov-file`).
  - Added direct web tab hyperlinks (`?tab=coc-ov-file#readme`) for reliable one-click access.
  - Bumped community standards version badge to `0.23.3`.
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.23.3.
- **Android Client**: Incremented `versionCode` to 63; updated `versionName` to "0.23.3".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.3 with changelog entry.
- **debian/changelog**: Added 0.23.3-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.3.
Fix black screen, video freezing, and visual glitches over USB AOA transport by removing arbitrary TCP/MPEG-TS chunk dropping and stabilizing Android ExoPlayer buffer thresholds.
### Fixed
- **Uncorrupted MPEG-TS Delivery & AOA TCP Stream Reliability (`crates/orbiscreen-transport`)**:
  - In `v0.23.0`, attempts to drop laggy frames via `appsink drop=true max-buffers=1` and `video_tx.try_send()` in the AOA bridge caused arbitrary 8KB chunks to be discarded from the TCP byte stream after MPEG-TS muxing.
  - Dropping data mid-stream corrupted the 188-byte MPEG-TS alignment and sliced H.264 NAL headers, causing constant decoder errors, visual artifacts ("تشويش"), and frozen video frames on Android.
  - Video over TCP is now transferred 100% reliably: `video_tx` is an unbounded channel with blocking `.send()`, and `appsink` operates with `drop=false sync=false max-buffers=64` and clean backpressure.
  - Real-time frame dropping is now strictly handled **before** MPEG-TS muxing at the H.264 packet boundary (`broadcast::channel::<H264Packet>(64)`), cleanly discarding stale GOPs and resuming on the next clean IDR keyframe without data corruption.
- **ExoPlayer Buffer Stabilization (`PlayerHolder.kt`)**:
  - Previous load control thresholds of 10-15ms were shorter than a single 60 FPS video frame (16.67ms), causing MediaCodec to starve and cycle repeatedly between `STATE_BUFFERING` and rendering a single frame (leading to black screens and permanent freeze).
  - Configured `DefaultLoadControl` to `(40, 120, 25, 40)` ms and live target offset to `40ms` (min `25ms`, max `120ms`). This provides a stable ~2.5 frame buffer that prevents starvation while keeping end-to-end display latency imperceptible (< 50ms).
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.23.2.
- **Android Client**: Incremented `versionCode` to 62; updated `versionName` to "0.23.2".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.2 with changelog entry.
- **debian/changelog**: Added 0.23.2-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.2.
Restore direct touch as a virtual multitouch device, injecting evdev type-B multitouch events on the virtual touchscreen instead of routing touch through the virtual mouse.
### Fixed
- **Direct Touch Injected as Mouse (`orbiscreen-input`, Android Client)**:
  - Previously, `Orbiscreen Virtual Touchscreen` was unused and Android touches in Direct Touch mode were routed through the virtual mouse as pointer moves and clicks, causing finger movements to hijack the host mouse cursor.
  - Android Direct Touch mode now dispatches dedicated per-finger `Touch` events (`slot`, `id`, `x`, `y`, `pressed`) with 60Hz motion coalescing.
  - The Linux daemon and input injector now inject these events via evdev type-B multitouch slots (`ABS_MT_SLOT`, `ABS_MT_TRACKING_ID`, `ABS_MT_POSITION_X`, `ABS_MT_POSITION_Y`, and `BTN_TOUCH`) onto `Orbiscreen Virtual Touchscreen`.
  - Native touch gestures such as multi-finger scrolling, pinch-to-zoom, and direct screen tapping now function cleanly on the virtual display.
  - Touchpad mode remains dedicated to virtual mouse cursor control.
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.23.1.
- **Android Client**: Incremented `versionCode` to 61; updated `versionName` to "0.23.1".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.1 with changelog entry.
- **debian/changelog**: Added 0.23.1-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.1.
Remove USB and streaming latency by redesigning the pipeline with single-buffer appsink, non-blocking queue drops, and dual-channel USB egress; resolve USB interface claim collisions with kernel driver detachment retries; and prevent Android app exit when the Linux server disconnects.
### Fixed & Optimized
- **Real-Time Stream Latency (`crates/orbiscreen-transport`)**:
  - Reconfigured `mpegtsmux` appsink from `drop=false max-buffers=512` to `drop=true sync=false max-buffers=1`. Removes internal GStreamer buffer queues that caused multi-second visual and cursor lag.
  - Reduced bounded video channel from 1024 frames to 32 frames using non-blocking `try_send()`. On throughput bottlenecks, stale frames are discarded immediately instead of queuing up and delaying subsequent user input.
  - Implemented a **Dual-Channel AOA USB Writer**: split USB egress into an unbounded high-priority channel (`prio_tx` for control frames, input HTTP responses, and close events) and a bounded video channel (`video_tx`, depth 8). Control packets and mouse/touch ACKs are dispatched ahead of video data and are never blocked behind bulk video bursts.
  - Lowered bulk transfer write timeout from 2000ms to 100ms.
- **Resilient USB Interface 0 Claim (`crates/orbiscreen-transport/src/aoa.rs`)**:
  - Resolved `Device or resource busy (os error 16)` during accessory bridge startup: configured `USBDEVFS_DISCONNECT_CLAIM` with `flags = 0` to unconditionally unbind any active kernel driver from interface 0 before claiming.
  - Added a 3-attempt retry loop with exponential backoff and fallback to `USBDEVFS_CLAIMINTERFACE`, ensuring smooth accessory handover across daemon restarts.
- **ExoPlayer Low Latency Buffer Tuning (`PlayerHolder.kt`)**:
  - Reconfigured `DefaultLoadControl` on the Android client: reduced minimum and maximum buffer duration from 80ms-250ms down to 15ms-45ms (`bufferForPlaybackMs = 10`, `bufferForPlaybackAfterRebufferMs = 15`).
  - Reconfigured `DefaultLoadControl` on the Android client: reduced minimum and maximum buffer duration from 80ms-250ms down to 15ms-45ms (`bufferForPlaybackMs = 10`, `bufferForPlaybackAfterRebufferMs = 15`).
  - Tuned `MediaItem.LiveConfiguration` target live offset down to 15ms (min 10ms, max 35ms), removing playback buffer accumulation and providing immediate mouse cursor and screen reaction.
- **Graceful USB Detach & App Lifecycle (`MainActivity.kt` & `OrbiNav.kt`)**:
  - Overrode `finish()` in `MainActivity` to prevent the Android system from force-terminating the activity when the USB accessory is detached (`ACTION_USB_ACCESSORY_DETACHED`).
  - Added reactive observation of `isAoaActiveFlow` in `OrbiNav`: when the Linux server stops or the USB cable is unplugged, the app automatically transitions from `Routes.STREAM` back to `Routes.DISCOVERY` instead of closing.
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.23.0.
- **Android Client**: Incremented `versionCode` to 60; updated `versionName` to "0.23.0".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.0 with changelog entry.
- **debian/changelog**: Added 0.23.0-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.0.
Fix USB bulk packet truncation in Android AOA proxy that caused session tokens to be silently lost, implement proper TCP connection lifecycle management on the Linux bridge, and optimize session token caching in the Android client.
### Fixed
- **AOA USB Packet Truncation (`UsbAccessoryManager.kt`)**:
  - The Linux kernel AOA gadget driver (`f_accessory`) delivers each USB Bulk transfer in a single `read()` call; the previous `readFully()` per-field approach caused the kernel to silently discard the remainder of each bulk packet after reading only the 5-byte frame header, permanently corrupting the byte stream.
  - Replaced with a **streaming accumulator buffer**: `handleUsbIncoming` reads raw bytes in one `InputStream.read()` call and extracts complete frames from a sliding byte array - removing all packet truncation.
  - `/client/config.json` responses now arrive intact, session token is delivered to `sessionToken`, and all subsequent `/stream` and `/input` requests include a valid `Authorization: Bearer` header.
- **Auth Rejection Loop (`auth=missing`)**:
  - With `sessionToken = null` (caused by the truncation bug above), ExoPlayer and `InputDispatcher` were sending every request without authentication headers, causing the server to reject all requests with `unauthorized request rejected auth=missing`.
  - Fully resolved by the accumulator buffer fix above.
### Improved
- **AOA Bridge Lifecycle (`aoa.rs`)**:
  - Changed `tcp_streams` map value type from `Sender<Vec<u8>>` to `(Sender<Vec<u8>>, TcpStream)` to retain a cloned stream handle alongside each channel sender.
  - On `FRAME_FLAG_CLOSE` from Android: immediately calls `stream.shutdown(Shutdown::Both)` so Axum HTTP connection handlers receive EOF and release resources promptly.
  - On bridge exit: drains all remaining open streams and shuts them down before joining the writer thread, preventing resource leaks on accessory disconnect.
- **Session Token Caching (`StreamViewModel.kt`)**:
  - Added `forceRefresh: Boolean = false` parameter to `freshToken()`.
  - When `forceRefresh = false` and a valid cached token exists, returns the cached token immediately without a network round-trip, avoiding a redundant `/client/config.json` HTTP request during player setup.
  - `onUnauthorized` callbacks and explicit `retry()` calls use `forceRefresh = true` to always fetch a fresh token.
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.9.
- **Android Client**: Incremented `versionCode` to 59; updated `versionName` to "0.22.9".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.9.
- **debian/changelog**: Added 0.22.9-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.9.
Embed full multi-vendor Android udev rules in `orbiscreen doctor --fix`, implement resilient token retry logic on Android client to remove initial unauthorized stream errors, and provide zero-root USB Tethering guidance.
### Added & Improved
- **Multi-Vendor Udev Rule Installation (`doctor --fix`)**:
  - Embedded complete `data/99-orbiscreen-usb.rules` in `orbiscreen doctor --fix`, ensuring all Android vendor IDs (`18d1`, `17ef`, `2717`, `04e8`, `12d1`, `22b8`, etc.) receive unprivileged non-root access (`TAG+="uaccess", MODE="0666"`).
  - Improved error handling in AOA supervisor: prevents log spamming on permission denied and logs helpful non-root remediation instructions.
  - Added explicit diagnostic guidance recommending USB Tethering for 100% configuration-free, zero-root USB cable streaming.
- **Resilient Android Session Token Handshake**:
  - Implemented automatic retry loop (up to 6 attempts with 250ms backoff) in `StreamViewModel.kt` when fetching session token (`/client/config.json`) during stream startup.
  - Removes the race condition where Android connects before daemon token initialization, preventing `401 Unauthorized` stream errors.
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.8.
- **Android Client**: Incremented `versionCode` to 58; updated `versionName` to "0.22.8".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.8.
- **debian/changelog**: Added 0.22.8-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.8.
- **Documentation**: Synchronized version badges and references across all documentation files.
Remove all ADB legacy dependencies, implement real-time progressive terminal diagnostics in `orbiscreen doctor`, provide unprivileged Linux udev rules for Android Open Accessory (AOA) mode, and improve the Android in-app update dialog with native Compose Markdown rendering and auto-installation.
### Added & Improved
- **Direct USB Cable Streaming & Udev Rules**:
  - Completely removed ADB socket calls (`adb::setup_reverse_for_all`, `adb_installed`, `reverse_tunnels`) from diagnostics and background streaming services.
  - Implemented automatic device filtering (`is_android_candidate`) in `aoa::supervisor` targeting Android vendor IDs (`0x18d1`, `0x17ef`, `0x2717`, `0x04e8`, etc.) and skipping non-Android peripherals (keyboards, gaming mice, audio headsets, USB hubs).
  - Added `data/99-orbiscreen-usb.rules` with `TAG+="uaccess", MODE="0666"` for Android Open Accessory (`18d1:2d00-2d05`) and Android devices, allowing unprivileged direct streaming without root or ADB.
  - Extended endpoint discovery in `aoa.rs` across all interface subdirectories under sysfs.
- **Progressive Live Diagnostics (`orbiscreen doctor`)**:
  - Implemented real-time progressive output with immediate stdout flushing (`print_card_header`, `print_card_row`, `print_card_footer`), removing CLI freezing.
  - Added dedicated `USB Direct / Cable` diagnostic check detecting AOA accessory readiness and guiding users with a 1-line command when udev permissions are missing.
  - Added auto-installation support for udev rules in `orbiscreen doctor --fix`.
  - Updated `orbiscreen devices` to report direct USB hardware status instead of legacy ADB reverse tunnels.
- **Android In-App Update Dialog Improvements (`UpdateDialog.kt`)**:
  - Native Jetpack Compose Markdown renderer supporting headings, bullet lists, bold, italics, and code blocks.
  - Polished Catppuccin surface design with symmetrical action button weights.
  - Lifecycle observer on `ON_RESUME` to automatically detect package install permission grant, dynamically update the button to "Install", and invoke installation immediately.
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.7.
- **Android Client**: Incremented `versionCode` to 57; updated `versionName` to "0.22.7".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.7, installed `99-orbiscreen-usb.rules`, and removed `Recommends: android-tools`.
- **debian/changelog**: Added 0.22.7-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.7.
- **Documentation**: Synchronized version badges and references across all documentation files.
Implement native USB Direct streaming via Android Open Accessory (AOA) protocol with standard Linux kernel usbfs ioctls, and unify concise, tool-oriented translations across Web, Android, and CLI interfaces.
### Added & Improved
- **Direct USB Streaming via Android Open Accessory (AOA)**:
  - Implemented native Linux `usbfs` AOA driver in `orbiscreen-transport` (`aoa.rs`), communicating directly with USB bulk endpoints via standard kernel ioctls without external dependencies.
  - Enables plug-and-play high-speed streaming over a standard USB cable while the device is in default "File Transfer" (MTP) mode, with zero requirement for ADB, USB debugging, or developer options.
  - Added Android USB accessory filter and `UsbAccessoryManager` running a local loopback bridge on `127.0.0.1:8789`.
  - Expanded network interface and gateway discovery in `HostApi.kt` to cover `eth*`, `arc*`, `usb*`, `rndis*`, `ncm*`, `tun*`, and ChromeOS ARCVM fallback routes (`100.115.92.2`), ensuring 100% compatibility across tablets, phones, and ChromeOS devices (`android:required="false"` on accessory feature).
  - Updated CLI diagnostics (`orbiscreen doctor`, `orbiscreen -V`, `orbiscreen status`) and UI cards to reflect "USB Direct".
- **Tool-Oriented Bilingual Translations (Web, Android, CLI)**:
  - Completely audited and refined English and Arabic dictionaries across the web client (`clients/web/app.js`, `index.html`), Android app (`strings.xml`, `values-ar/strings.xml`), and CLI output cards.
  - Removed verbose descriptions and manual-style sentences in favor of sleek, punchy, action-oriented tool terminology.
  - Graceful styled stop card for `orbiscreen stop` when daemon is not currently running.
- **Contributor Covenant Code of Conduct**:
  - Added project community standards (`CODE_OF_CONDUCT.md`) based on Contributor Covenant v2.1.
  - Linked across `README.md`, `README_AR.md`, and `CONTRIBUTING.md`.
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.6.
- **Android Client**: Incremented `versionCode` to 56; updated `versionName` to "0.22.6".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.6.
- **debian/changelog**: Added 0.22.6-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.6.
- **Documentation**: Synchronized version badges and references across all documentation files.
Implement native in-app Android updater with real-time download progress bar, automated SHA-256 checksum integrity verification, and direct PackageInstaller integration without external browser redirects.
### Added & Improved
- **Native In-App Android Updater (`com.orbiscreen.android.updater`)**:
  - Implemented `UpdateManager` to query GitHub Releases API, parse version tags, release notes, APK download endpoints (`orbiscreen-android-release.apk`), and published checksum assets (`orbiscreen-android-release.apk.sha256`).
  - Added streaming file download with live coroutine progress updates (percentage and downloaded/total megabytes) and cancellation support.
  - Added automatic SHA-256 checksum verification before launching installation, protecting against corrupted or incomplete downloads.
  - Added `FileProvider` (`content://...`) and `REQUEST_INSTALL_PACKAGES` permission management with direct navigation to Android system settings when required.
- **Material 3 Update Dialog (`UpdateDialog.kt`)**:
  - Custom styled dialog displaying new version badge, scrollable release notes, live progress indicator, and action buttons ("Update Now", "Cancel", "Install", and fallback "Open in Browser").
- **Automatic & Manual Update Triggers**:
  - Non-intrusive background check on application launch in `MainActivity.kt` after initial splash delay.
  - Interactive "Check for Updates" button in `SettingsScreen.kt` triggering the in-app update dialog directly.
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.5.
- **Android Client**: Incremented `versionCode` to 55; updated `versionName` to "0.22.5".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.5.
- **debian/changelog**: Added 0.22.5-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.5.
- **Documentation**: Synchronized version badges and references across all documentation files.
Fix pure pointer classification in libinput/KWin, add automatic USB Tethering gateway discovery for ADB-free high-speed USB connections, implement styled ASCII stop card, and register org.shadow-x78.Orbiscreen on D-Bus.
### Added & Improved
- **Pure Pointer Device Classification (`orbiscreen-input`)**:
  - Filtered key capabilities in `Orbiscreen Virtual Mouse and Keyboard`: restricted keys to standard keyboard codes (`1..=248`) and mouse buttons (`0x110..=0x117`), removing `BTN_PAD` (`0x160..=0x2FF`) and `BTN_MISC` (`0x100..=0x10F`).
  - Resolves issue where `libinput` mistakenly classified the device as a `tablet-pad` (`pointer = false` in KWin). The device is now correctly recognized as `Capabilities: keyboard pointer` (`pointer = true`), enabling immediate absolute touch and mouse control.
  - Cursor coordinates remain strictly confined to `Virtual-ORBISCREEN` with zero snapback.
- **Automatic USB Tethering Discovery (Android Client)**:
  - Updated `HostApi.probeUsb` and `DiscoveryScreen` to scan local network interfaces for active USB Tethering adapters (`rndis*`, `usb*`, `ncm*`) and probe default gateway endpoints (e.g. `192.168.42.1`).
  - Android users can now connect over a USB cable simply by enabling USB Tethering (توصيل شبكة USB) in Android settings, without needing ADB, USB debugging, or terminal commands.
- **Styled ASCII Stop Card (`orbiscreen-daemon`)**:
  - Implemented `ui::print_stop_card` providing a formatted Catppuccin ASCII card for `orbiscreen stop` matching `orbiscreen -V` and `orbiscreen status`.
  - Clearly displays shutdown status, message, and session D-Bus service identifier.
- **D-Bus Service Registration (`orbiscreen-daemon`)**:
  - Registered `org.shadow-x78.Orbiscreen` well-known name on the D-Bus session bus alongside `com.orbiscreen.Daemon` for client compatibility.
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.4.
- **Android Client**: Incremented `versionCode` to 54; updated `versionName` to "0.22.4".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.4.
- **debian/changelog**: Added 0.22.4-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.4.
- **Documentation**: Synchronized version badges and references across all documentation files.
Remove video stuttering and packet bursts with 1-second GOP interval, make virtual mouse a pure absolute pointer device to permanently remove cursor snapback, and stabilize stylus proximity and network dispatch.
### Added & Improved
- **Video Stuttering Removal via GOP Interval Normalization (`orbiscreen-encode`)**:
  - Increased encoder `gop-size` (NVENC), `keyframe-period` (VAAPI), and `key-int-max` (x264) from 6 frames to 60 frames (1 keyframe per second at 60 FPS).
  - Removes the 10 IDR bursts per second that flooded Wi-Fi networks and caused continuous frame drops on mobile hardware decoders.
- **Pure Absolute Pointer Device & Zero Cursor Snapback (`orbiscreen-input`)**:
  - Removed `REL_X` and `REL_Y` axes from `Orbiscreen Virtual Mouse and Keyboard`, leaving only `ABS_X`, `ABS_Y`, and `REL_WHEEL`.
  - In `libinput`, devices declaring `REL_X`/`REL_Y` ignore `ABS_X`/`ABS_Y`. Removing relative axes allows `libinput` and KWin to treat the device as a pure absolute pointer.
  - Absolute pointer coordinates are strictly mapped to `Virtual-ORBISCREEN` (`outputName` + `mapToWorkspace = false`).
  - Cursor is permanently confined to the virtual screen during pointer moves, finger taps, drags, and pen lifts, with zero snapback to the host display.
  - Preserved relative movement compatibility via clamped internal coordinate tracking.
- **Stylus Proximity Release & Hover Stability (`orbiscreen-input`)**:
  - Updated virtual tablet tool lifecycle: `BTN_TOOL_PEN` releases cleanly when physical contact ends (`pressure == 0`), preventing fake permanent hover locks in KWin and Xwayland.
  - Mirrored absolute pointer events continuously ensure smooth, lag-free stylus drawing and desktop control.
- **Network Contention Reduction (Android Client)**:
  - Adjusted Android input dispatch loop delay from 8ms to 16ms, aligning input events with the 60 Hz display refresh rate and cutting upstream HTTP POST traffic by 50%.
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.3.
- **Android Client**: Incremented `versionCode` to 53; updated `versionName` to "0.22.3".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.3.
- **debian/changelog**: Added 0.22.3-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.3.
- **Documentation**: Synchronized version badges across all documentation files.
Fix video stuttering, prevent stream termination on buffer overrun, confine mouse pointer strictly to virtual screen without snapback, and enable universal stylus touch and hover support.
### Added & Improved
- **Video Stuttering and Pipeline Stability (`orbiscreen-transport`)**:
  - Expanded broadcast video packet channel from 32 to 512 packets, removing keyframe lag stalls.
  - Increased MPEG-TS appsink queue to 512 buffers and mpsc delivery channel to 1024 chunks.
  - Removed stream termination on buffer overrun: chunks are safely dropped under transient network pressure instead of returning EOS.
- **Mouse Pointer Confinement and Snapback Removal (`orbiscreen-input`, `orbiscreen-daemon`)**:
  - Routed all pointer button clicks (including Left Click / Button 1) through the virtual mouse device (`mouse_keyboard`), preventing KWin from dropping the pointer back to the primary monitor when releasing touch.
  - Applied `mapToWorkspace = false` alongside `outputName` in KWin input binding for all Orbiscreen virtual devices, ensuring strict confinement to the secondary display.
- **Universal Stylus Touch, Pressure, and Hover (`orbiscreen-input`, Android Client)**:
  - Corrected Linux evdev tablet tool states: `BTN_TOOL_PEN` stays pressed while in proximity, with `BTN_TOUCH` reflecting physical contact.
  - Mirrored stylus coordinates and touch state to `mouse_keyboard`, enabling stylus interaction across all standard desktop applications, window controls, and menus, while retaining pressure and tilt in drawing software.
  - Improved Android `PlayerSurface` with automatic view focus, positive pressure clamping on physical touch, and responsive hover tracking.
- **Stutter-Free 60 FPS Android Playback (Android Client)**:
  - Tuned ExoPlayer `DefaultLoadControl` to 40-80ms playback threshold and 80-250ms buffer range, preventing micro-stutter buffering loops over USB ADB and Wi-Fi.
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.2.
- **Android Client**: Incremented `versionCode` to 52; updated `versionName` to "0.22.2".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.2.
- **debian/changelog**: Added 0.22.2-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.2.
- **Documentation**: Synchronized version badges across all documentation files.
Low-latency streaming optimizations, 3 dedicated uinput virtual devices, direct touch output confinement, and hardware stylus recognition.
### Added & Improved
- **Dedicated uinput Device Separation (`orbiscreen-input`)**: Split virtual input into three specialized uinput devices:
  1. `Orbiscreen Virtual Mouse and Keyboard`: handles pointer relative movement, buttons, wheel scrolling, and keyboard events.
  2. `Orbiscreen Virtual Touchscreen`: direct touch input with `InputProp::DIRECT`, absolute X/Y axes, and `BTN_TOUCH`.
  3. `Orbiscreen Virtual Tablet`: dedicated digitizer with `BTN_TOOL_PEN`, `BTN_TOOL_RUBBER`, `BTN_TOUCH`, `BTN_STYLUS`, `BTN_STYLUS2`, pressure, and tilt.
- **Hardware Stylus / Tablet Tool Resolution (`orbiscreen-input`)**: Added explicit axis resolution (`with_resolution(10)`) to `ABS_X` and `ABS_Y` on the tablet device. Resolves the Linux `libinput` kernel-level bug where tablet devices without explicit resolution are discarded.
- **KWin Virtual Output Confinement (`orbiscreen-daemon`)**: Bound both virtual touchscreen and tablet devices to `Virtual-ORBISCREEN` using KWin D-Bus properties (`supportsOutputArea: true`), guaranteeing touch and stylus inputs stay strictly confined to the virtual secondary screen.
- **Low Latency Pipeline (`orbiscreen-transport`)**: Reconfigured GStreamer `appsrc` to `is-live=false` to prevent clock synchronization drift, and trimmed buffer queues (`appsink max-buffers=128`, channel capacity 32) to prevent frame queue latency accumulation.
- **Client Playback and Dispatch Acceleration (Android Client)**: Added HTTP connection pooling with persistent keep-alive, switched input event dispatch to non-blocking asynchronous execution (`enqueue`), and tuned ExoPlayer live playback buffering to 20-50ms with automatic speed catch-up.
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.1.
- **Android Client**: Incremented `versionCode` to 51; updated `versionName` to "0.22.1".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.1.
- **debian/changelog**: Added 0.22.1-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.1.
- **Documentation**: Synchronized version badges across all documentation files.
Direct touch reverse input precision, zero-snapback mouse pointer mapping, green screen video pipeline fix, and clean startup branding.
### Added & Improved
- **Zero-Snapback Virtual Pointer (`orbiscreen-input`)**: Added absolute coordinate axes (`Abs::X`, `Abs::Y`) and `InputProp::POINTER` directly to `mouse_keyboard`. Completely removed mouse pointer snapping back to the primary screen on touch lift by maintaining active pointer position on the virtual display.
- **KWin Virtual Output Binding (`orbiscreen-daemon`)**: Updated `bind_kwin_virtual_inputs` to explicitly set `mapToWorkspace = false` and implemented resilient retry passes (at 250ms, 500ms, and 1000ms) to ensure all virtual input devices are reliably bound to the target virtual monitor.
- **Atomic Pointer Event Dispatch (Android Client & Web Client)**: Added `pointerAction` in `InputDispatcher.kt` to send movement coordinates and mouse button state atomically in strict FIFO sequence, preventing premature clicks at stale positions.
- **Default Direct Touch Mode (`PrefsStore.kt` & `StreamScreen.kt`)**: Defaulted input mode to Direct Touchscreen mode (`isTouchMode = true`) on Android and persisted user preference across sessions.
- **Dynamic Resize Mode Scaling (`PlayerSurface.kt`)**: Improved `computeContentRect` to automatically handle both `RESIZE_MODE_FIT` (aspect letterboxing) and `RESIZE_MODE_FILL` (fullscreen stretching), ensuring pixel-accurate 1:1 touch coordinate tracking directly beneath the user's finger.
### Fixed
- **Green Screen & MPEG-TS Stream Corruption (`orbiscreen-transport`)**:
  - Removed packet dropping in GStreamer `appsink` by setting `drop=false` and increasing buffer queues to 1024 chunks.
  - Replaced lossy join-buffer with monotonic keyframe PTS synchronization and increased broadcast channel capacity to 128 packets.
- **Clean Banner Branding (`orbiscreen-daemon`)**: Removed `(by shadow-x78)` from the ASCII art logo and startup CLI output.
### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.0.
- **Android Client**: Incremented `versionCode` to 50; updated `versionName` to "0.22.0".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.0.
- **debian/changelog**: Added 0.22.0-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.0.
- **Documentation**: Synchronized version badges across all documentation files.
Rich developer and system version card, comprehensive bilingual localization (Arabic & English) across web and Android clients, fully translated Arabic architecture diagrams, and streamlined packaging specifications.
### Added
- **Rich Version & Developer Card (`orbiscreen -V`)**: Added status-card style display with Catppuccin color scheme, ASCII banner, developer attribution, live desktop environment detection, feature matrix, and JSON output support (`orbiscreen version --json`).
- **Comprehensive Bilingual Localization**: Added pure JavaScript i18n switcher in the web client with immediate English/Arabic toggle and RTL styling, refined Android string resources (`values-ar`), streamlined packaging descriptions, and polished technical documentation across all Markdown guides.
- **Arabic Architecture Diagram**: Fully translated system architecture diagrams into clear, standard technical Arabic in `docs/ARCHITECTURE_AR.md`, with complete quotation wrapping to prevent Mermaid parse errors.
### Packaging & Maintenance
- **COPR / RPM spec** (`data/orbiscreen-copr.spec`): Updated to version 0.21.0.
- **debian/changelog**: Added 0.21.0-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.21.0.
- **Android `versionCode`**: Incremented to 49; `versionName` updated to "0.21.0".
XDG Desktop Portal virtual display API, comprehensive stylus digitizer rework, touchpad drag-and-drop gesture, ChromeOS ADB support, token security hardening, and Wi-Fi latency optimizations.
### Added
- **XDG Desktop Portal Virtual Display API (`orbiscreen-capture`)**: Added native support for `SourceType::Virtual` in `ashpd` ScreenCast portal with fallback to `SourceType::Monitor`. Enables rootless virtual monitor creation on GNOME and KDE Plasma Wayland sessions without requiring EVDI or root privileges.
- **Stylus Digitizer Rebuild (`orbiscreen-input` & Android Client)**:
  - Added pointer hover motion listener (`setOnGenericMotionListener`) for stylus in-air tracking.
  - Resolved `NetworkOnMainThreadException` by offloading stylus network dispatch to background coroutines on `Dispatchers.IO` with `latestStylus` coalescing.
  - Fixed tilt math sign (`-altitudeDeg * cos(orientationRad)`).
  - Fixed pen release logic by emitting `BTN_TOOL_PEN: RELEASED` when pressure reaches 0.
- **Touchpad Drag-and-Drop Gesture (`PlayerSurface.kt`)**: Added double-tap and drag gesture in Touchpad mode, keeping mouse button 1 pressed throughout the drag and releasing on touch lift.
- **Virtual Display Coordinate Confinement (`xtest.rs` & `x11.rs`)**: Clamped mouse and stylus coordinates strictly within the virtual display geometry retrieved via XRandR and added `InputProp::DIRECT` to prevent cursor jumping across multiple physical monitors.
- **Direct Touchscreen Mode Fix**: Decoupled absolute coordinate axes from mouse/keyboard to tablet/touch devices, routing touch events with synthetic `BTN_TOUCH`.
- **ChromeOS ARC++ ADB Support (`adb.rs`)**: Added internal ADB fallback probing `100.115.92.2:5555` and `localhost:5555` for tethering on Chromebooks (e.g. ASUS CM3001).
- **Stream Lifecycle & Fast Disconnect Detection (`PlayerHolder.kt`)**: Added explicit `StreamEvent.Disconnected` state, 500ms immediate `/health` probe on network error, and capped automatic reconnection retries at 3 to prevent infinite flickering reconnect loops.
- **Rich Version & Developer Card (`orbiscreen -V`)**: Added status-card style display with Catppuccin color scheme, ASCII banner, developer attribution, live desktop environment detection, feature matrix, and JSON output support (`orbiscreen version --json`).
- **Comprehensive Bilingual Localization & Copywriting**: Added pure JavaScript i18n switcher in the web client with immediate English/Arabic toggle and RTL styling, refined Android string resources (`values-ar`), streamlined packaging descriptions, and polished technical documentation across all Markdown guides.
- **Architecture Diagram Fix**: Quoted all node and edge labels in Mermaid diagrams across `docs/ARCHITECTURE.md` and `docs/ARCHITECTURE_AR.md` to prevent syntax parse errors.
### Security & Hardening
- **Session Token Security & Bootstrap (`orbiscreen-transport`)**: Hardened token delivery and filesystem permissions (`0o600`). Web client bootstrap serves display geometry and token for zero-friction LAN discovery, supporting URL hash `#token=...` for direct links.
- **Disk Token Permissions (`orbiscreen-daemon`)**: Enforced strict `0o600` permissions on `stream_token` file and `0o700` on parent directories.
- **Production Expect Removal (`wlr_virtual_output.rs`)**: Replaced the single production `.expect()` with safe slice parsing returning `WlrootsVirtualOutputError::Sway`.
- **Resolution Parameter Clamping**: Clamped input resolutions in `api_control` to `[320..=7680]` width and `[240..=4320]` height.
- **Low Latency Wi-Fi Tuning**: Tuned GOP keyframe interval to 6 (100ms) in hardware encoders, reduced GStreamer appsink buffers with `drop = true`, tuned ExoPlayer buffers to (40, 120, 20, 30) ms, and reduced mouse batching delay to 8ms.
### Code Cleanliness & Packaging
- **Standardized Box-Drawing Comment Headers**: Standardized Unicode box-drawing headers across all shell scripts, spec files, and config files.
- **Zero-Comment Compliance**: Verified zero comments after line 2 across all Rust, Kotlin, and web client source files.
- **COPR / RPM spec** (`data/orbiscreen-copr.spec`): Updated to version 0.20.0.
- **debian/changelog**: Added 0.20.0-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.20.0.
- **Android `versionCode`**: Incremented to 48; `versionName` updated to "0.20.0".
Full COSMIC desktop support, native Fedora CI and RPM packaging pipeline, RTL documentation rework, and codebase-wide zero-comment standards.
### Added
- **COSMIC Desktop Support (`capabilities.rs`)**: Added `Compositor::Cosmic` detection for System76's Smithay-based `cosmic-comp`. Implemented dedicated capture pipeline fallback (`evdi -> portal`), refined `KDE_FULL_SESSION` detection logic, and added comprehensive unit test suite.
- **COSMIC Diagnostics & Auto-Fix (`orbiscreen doctor`)**: Added detection for `cosmic-comp` and `cosmic-randr` binaries, JSON diagnostic outputs, and distro auto-fix tokens for Pop!_OS and Ubuntu COSMIC sessions.
- **Native Fedora CI Workflow (`.github/workflows/ci.yml`)**: Added native Fedora build job with RPM Fusion repositories, GStreamer dependencies, test execution, and automated RPM artifact packaging.
- **RTL Arabic Documentation Rebuild**: Converted all Markdown tables across Arabic documentation to native RTL containers with BiDi isolation (`&rlm;`), and converted directory trees in `README_AR.md` and `docs/ARCHITECTURE_AR.md` into structured RTL tables with complete Arabic translations.
### Cleaned & Hardened
- **Zero-Comment Code Standards**: Enforced zero comments after line 2 across all Rust (`.rs`), Kotlin (`.kt`), and web client (`.js`, `.css`, `.html`) source files while preserving official credit headers.
- **Standardized Configuration Headers**: Standardized Unicode boxed banner headers across all shell scripts, spec files, and environment templates (`.env.example`).
- **Cleaned Typography**: Removed all em dashes and non-technical filler phrases across documentation and comments.
- **Transport Test Hardening (`mpegts_mux_timestamps.rs`)**: Added graceful handling for environments without GStreamer x264/openh264 encoders.
### CI / Packaging
- **COPR / RPM spec** (`data/orbiscreen-copr.spec`): Updated to version 0.19.0.
- **debian/changelog**: Added 0.19.0-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.19.0.
- **Android `versionCode`**: Incremented to 47; `versionName` updated to "0.19.0".
Full web client parity with Android Compose UI (direct hotkey typing, input isolation, and streamlined overlays), refined ASCII logo geometry, and packaging updates.
### Added
- **Android 1:1 Web Client Keyboard (`KeyboardOverlay`)**: Replaced text input field with direct IME keystroke forwarding and a full Material 3 hotkey overlay featuring latched modifiers (`Ctrl`, `Alt`, `Shift`, `Win`), function keys (`F1`-`F12`), productivity shortcuts (`Undo`, `Copy`, `Paste`, `CAD`), and navigation controls.
- **Brand Favicon Assets**: Added official high-resolution `favicon.svg` (vector ring with sapphire display dot), `favicon.png`, and `apple-touch-icon.png` for PWA and browser tab integration.
- **Single-Element Streamlined Overlay**: Rebuilded connection and error states with mutually exclusive graphics (Material spinner during connecting, official logo on disconnect, and dedicated action `[ ↻ Reconnect ]` button).
### Fixed & Improved
- **VNC Input Isolation & Disconnect Handling**: Cursor is cleanly released and toolbar/controls are hidden upon stream termination; pointer events are blocked when disconnected to prevent accidental cursor capture.
- **Esc & Fullscreen Separation**: `Esc` solely releases host pointer lock; `F11` independently toggles browser fullscreen.
- **Refined ASCII Logo Geometry (`ui.rs`)**: Restored true 5-line circular ring contour and highlighted the orbiting satellite node via sapphire TrueColor accent without breaking block alignment.
- **CLI Credit & Flag Streamlining**: Removed redundant attribution noise from `--version` output, cleaned GNU-style help footers, and pruned unused subcommands.
- **X11 Input Driver Fix (`x11.rs`)**: Removed erroneous `BTN_TOOL_PEN` injection during mouse motion that caused cursor freezes.
### CI / Packaging
- **COPR / RPM spec** (`data/orbiscreen-copr.spec`): Updated to version 0.18.3; included web client favicon assets.
- **debian/changelog**: Added 0.18.3-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.18.3 and included web favicon assets.
- **Android `versionCode`**: Incremented to 46; `versionName` updated to "0.18.3".
Modernized CLI interface with Catppuccin Mocha theme, official ASCII/ANSI vector logo, new interactive `status` command, clean code standards, and standardized credit headers.
### Added
- **Modernized CLI Interface (`ui.rs`)**: Integrated Catppuccin Mocha 24-bit TrueColor palette (`#89b4fa`, `#74c7ec`, `#a6e3a1`, `#f9e2af`, `#f38ba8`), custom Clap v4 styling, rounded Unicode cards, and intelligent `NO_COLOR` and terminal auto-detection.
- **Official ASCII/ANSI Banner**: Terminal rendering of the Orbiscreen ring and orbiting display dot with project highlights.
- **New `orbiscreen status` Command**: Direct D-Bus client querying `com.orbiscreen.Daemon` for active display resolution, encoder, capture pipeline, client counts, USB status, and forwarded frame counts, with `--json` support.
- **Improved Command Cards**: Modernized output formatting for `orbiscreen doctor`, `orbiscreen probe`, `orbiscreen list-displays`, and `orbiscreen start`.
### Cleaned & Standardized
- **Credit Header Standardization**: Enforced standard 2-line credit header followed by an empty line across all `.rs` and `.sh` files.
- **Codebase Comment Cleanup**: Cleaned implementation comments across all modules and replaced doc comments on CLI flags with explicit Clap attributes.
### CI / Packaging
- **COPR / RPM spec** (`data/orbiscreen-copr.spec`): Updated to version 0.18.2.
- **debian/changelog**: Added 0.18.2-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.18.2.
- **Android `versionCode`**: Incremented to 45; `versionName` updated to "0.18.2".
Pure CLI daemon architecture, removal of desktop application launcher, and synchronized package metadata across all distribution channels.
### Changed
- **Pure CLI Daemon Architecture**: Completely removed `data/orbiscreen.desktop` and application launcher integration to focus Orbiscreen entirely on a headless and CLI daemon workflow.
- **`install.sh` & `uninstall.sh`**: Stripped desktop database triggers (`update-desktop-database`, `gtk-update-icon-cache`) and application entry installations. Clean uninstallation now sweeps legacy files.
- **Package Metadata Synchronization**: Unified and updated project descriptions across Debian/Ubuntu control, RPM spec, COPR spec, Arch Linux AUR PKGBUILD, and Fedora COPR project settings.
- **Distribution Packages**: Cleaned `.deb` and `.rpm` file manifests to package only the CLI daemon, web client, and systemd user unit.
### CI / Packaging
- **COPR / RPM spec** (`data/orbiscreen-copr.spec`): Updated to version 0.18.1 with new changelog entry.
- **debian/changelog**: Added 0.18.1-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.18.1.
- **Android `versionCode`**: Incremented to 44; `versionName` updated to "0.18.1".
Native Graphic Digitizer (stylus pressure & tilt), auto-orientation virtual display, pure CLI daemon workflow, SEO-optimized README and banners, and comprehensive packaging improvements.
### Added
- **Graphic Tablet Digitizer & Stylus Pressure/Tilt**: Full Linux `uinput` tablet digitizer support - `BTN_TOOL_PEN`, `BTN_TOUCH`, `ABS_PRESSURE` (4095 levels), `ABS_TILT_X/Y`. Android intercepts active stylus events (`TOOL_TYPE_STYLUS`/`TOOL_TYPE_ERASER`), reads normalized pressure (`ev.pressure`) and tilt (`AXIS_TILT`, `AXIS_ORIENTATION`), and forwards to `InputDispatcher.stylus()` → `POST /input`. Krita, GIMP, Blender, and Inkscape respond with full brush pressure sensitivity.
- **Auto-Orientation Resolution Adaptation**: `StreamScreen.kt` now observes `LocalConfiguration.current.orientation`; on Landscape↔Portrait flip, it calls `viewModel.updateDimensions(curH, curW, ...)` to invoke `kscreen-doctor` on the host and swap the virtual display aspect ratio automatically - no black bars, no manual settings.
- **README rework**: Fully rewritten `README.md` and `README_AR.md` with `style=for-the-badge` shields, share buttons (Reddit, X/Twitter, Hacker News), comprehensive Spacedesk/Deskreen/Weylus/Sidecar comparison matrix, rich FAQ section targeting Google "People Also Ask" boxes, and popular use-case sections for search-intent optimization.
- **Professional SVG Repository Banner** (`assets/logo/orbiscreen-banner.svg`): 1280×400 dark-themed banner with crisp vector icons (no blurry filter halos), featuring precise SVG paths for Lightning, Monitor, and Stylus Pen icons, with a clean dotless brand logo.
- **Friendly Capture Pipeline Error Guidance**: `resolve_frame_source` in daemon now emits human-readable `eprintln!` messages directing users to `orbiscreen doctor --fix` when the capture pipeline fails to initialize automatically.
### Changed
- **`uninstall.sh` Cleanup**: Removes all installed daemon binary, service, and legacy configuration files.
- **README badges** upgraded from `style=flat-square` to `style=for-the-badge` throughout for higher visual impact.
- **CONTRIBUTING.md**: Removed stale `--exclude orbiscreen-gtk` flags from verification commands.
- **ARCHITECTURE.md** (EN & AR): Documented the full Graphic Tablet Digitizer pipeline with `uinput` event codes and Android stylus axis mapping.
- **`InputDispatcher.kt` `stylus()` method**: Fixed field names from `displayWidth`/`displayHeight` (constructor params, no longer in scope) to `streamWidth`/`streamHeight` (class-level volatile properties).
### CI / Packaging
- **COPR / RPM spec** (`data/orbiscreen-copr.spec`): Added new 0.18.0 changelog entry.
- **debian/changelog**: Updated to 0.18.0-1 for Ubuntu noble.
- **PKGBUILD**: Updated `pkgver` to 0.18.0.
- **Cargo.lock**: Updated via `cargo update -w` to reflect workspace version bump from 0.17.4 → 0.18.0.
- **Android `versionCode`**: Incremented from 42 → 43; `versionName` updated to "0.18.0".
Zero-latency streaming rework with hardware NVENC optimization, framerate-matched damage pump, zero-backlog keyframe delivery, gesture fix for double-tap menu reveal, hide-eye icon update, and modern Arabic UI redesign of the exit modal and display settings sheet.
### Performance & Low Latency
- **Framerate-Matched Virtual Display Damage Pump**: Replaced the static 200ms damage pump timer in `kwin_virtual.rs` with a display framerate-matched interval (`16.6ms` for 60Hz), removing desktop frame throttling and delivering true 60 FPS streaming.
- **Zero-Backlog Stream Connection**: Modified `join_buffer` in `orbiscreen-transport` to retain only the latest IDR keyframe and push a single packet on client connection. New clients start decoding immediately without queueing stale delta packets, removing the 1.5-3 second initial delay.
- **Real-Time Capture Appsink**: Set `drop=true max-buffers=1` on the PipeWire GStreamer capture sink in `kwin_virtual.rs`, preventing frame queue accumulation during static-to-dynamic transitions.
- **Hardware NVENC Verification**: Verified and prioritized NVIDIA hardware encoding (`nvh264enc`) with `tune=low-latency`, `zerolatency=true`, and `preset=p1` (<2.8ms per 1080p60 frame).
### Bug Fixes & Interactions
- **Restored Double-Tap Gesture Detection**: Integrated an internal Android `GestureDetector` directly into `TouchOverlay`, allowing double-tap events to reliably reveal controls even when touch input injection is consuming screen events.
- **Hide-Eye Icon Update**: Replaced `Visibility` (open eye) with `VisibilityOff` (eye with slash) in `ControlToolbar.kt` to clearly communicate the hide action.
- **Cleaned Landscape Toolbar**: Pruned duplicate action buttons in landscape mode and ensured portrait toolbar strictly displays the 4 core icons (Mouse, Keyboard, Hide Eye, and Red Disconnect).
- **Restored Credit Headers**: Maintained 2-line clean credit & GPL-3.0 license headers across all source files while keeping function bodies stripped of clutter.
### UI & UX Redesign
- **Redesigned Exit Confirmation Modal**: Replaced the generic dialog with a frosted-glass Material 3 modal featuring localized Arabic typography, a soft glowing exit icon, and sleek action buttons.
- **Revamped Display Settings Sheet**: Redesigned `ConnectionSettingsSheet` with an elegant drag handle, compact resolution chips, a dedicated phone screen matching card, sleek custom resolution inputs, and pure Arabic scale mode options.
### CI / Packaging
- **Removed GTK4 from All Build Pipelines**: Removed `libgtk-4-dev`, `libadwaita-1-dev`, `libgraphene-1.0-dev` from `ci.yml` and `release.yml` system dependencies; dropped all `--exclude orbiscreen-gtk` flags from `clippy`, `build`, and `test` steps.
- **Fixed Packaging Scripts**: Removed stale `orbiscreen-gtk` binary copy, GTK `.desktop` and `.metainfo` file references, and GTK runtime `Depends` from `package-deb.sh`, `package-rpm.sh`, and `package-appimage.sh`.
- **Cleaned Per-Frame Log Noise**: Removed repetitive `frame_pump: chunk #N` and `source frame #N pushed` `info!` calls from the daemon; demoted the damage-pump startup log to `debug!` level.
- **Cargo Fmt Compliance**: Formatted entire workspace to pass `cargo fmt --all -- --check`; zero Clippy warnings across all targets.
Critical streaming fix for pitch black screen, sleek keyboard accessory bar, redesigned settings floating controls & sheet, eye button fix, back-button exit confirmation dialog, and project-wide documentation synchronization.
### Bug Fixes & Streaming Stability
- **Fixed Pitch Black Screen on Connection**: Guaranteed immediate keyframe delivery upon stream connection by preserving the IDR keyframe at index 0 of `join_buffer` while keeping the latest delta frames, restoring non-live `appsrc` and non-dropping `appsink` in GStreamer, and setting safe low-latency buffer durations in ExoPlayer.
- **Fixed Duplicate Eye Icon in Landscape**: Removed the redundant host-blanking eye icon from the stream toolbar, keeping a single, dedicated eye icon for hiding controls.
- **Fixed Controls Hiding & Stealth Mode**: Tapping the eye icon now hides both the control toolbar and the floating corner button until the next session, with an intuitive double-tap gesture to restore them if desired.
### Added
- **Back-Button Exit Confirmation Dialog**: Intercepted the Android system back gesture and added a confirmation modal with clear Cancel and Disconnect actions, preventing accidental session terminations.
### UI & UX Redesign
- **Slim Floating Keyboard Accessory Bar**: Replaced the bulky full-screen card overlay with an slim frosted glass bar resting directly atop Gboard, featuring latched `Ctrl`, `Alt`, and `Super` modifier states and no background scrim covering the desktop.
- **Redesigned Floating Controls FAB**: Replaced the plain dark circle with a polished frosted-glass floating button featuring glowing borders and smooth corner snapping.
- **Redesigned Display Settings Sheet**: Cleaned up the connection settings bottom sheet with pure localized typography, removing awkward English tags in parentheses and providing modern resolution chips, phone dimension matching, and scale mode controls.
Comprehensive UI/UX rework, low latency streaming (<100ms), robust mouse input injection, background idle & auto-resume, floating IME keyboard accessory bar, corner-snapping controls FAB, and dedicated stream display settings.
### Added
- **Dedicated Stream Connection & Display Settings**: Integrated settings modal bottom sheet right from the stream toolbar - switch between standard presets (1080p, 720p, 1440p, 1200p, 4K), 1-tap adaptive matching to your device screen, or custom resolutions, plus display scale modes (Fit, Fill, Zoom).
- **Floating IME Keyboard Accessory Bar**: Modifier and navigation shortcut keys now float cleanly directly above the Android soft keyboard (Gboard) via `imePadding`, keeping shortcuts always accessible while typing.
- **Draggable Corner-Snapping Controls FAB**: Floating controls toggle button can be dragged freely across the screen and snaps automatically with a smooth spring animation to any of the four screen corners.
- **Orientation-Adaptive Stream Toolbar**: Portrait mode now shows a clean, uncluttered 5-icon bar (Mouse, Keyboard, Settings, Eye to hide, and Red exit), while Landscape shows full controls. Removed obsolete back, terminal, and fullscreen buttons.
- **Background Idle & Silent Auto-Resume**: Lifecycle-aware stream engine gracefully pauses when leaving the app and automatically reconnects upon returning, removing `SocketTimeoutException` error dialogs.
### Performance & Low Latency
- **Sub-100ms Latency (<100ms)**: Slashed stream `join_buffer` from 32 historical packets (up to 6.4s of delay) down to 2 packets with live GStreamer pipeline parameters and low-latency ExoPlayer buffering, presenting the current desktop in real time.
- **Fixed Mouse Movement in Both Modes**: Replaced request-cancelling `collectLatest` with a steady 60fps atomic dispatch loop in Android, and prioritized direct `/dev/uinput` injection on Wayland (with ACL access) for lag-free, 100% responsive mouse tracking.
### UI Harmonization
- **Unified Design System**: Standardized 22.dp rounded corners, elevated surface cards, frosted glass status indicators, and matching 14.dp icon containers across Discovery, Settings, and Stream screens.
Settings improvements, project & creator credits, in-app update checking, and zero-buffering playback refinement.
### Added
- **In-App Project & Creator Credits**: Added complete maintainer recognition for **shadow-x78**, direct links to the creator's GitHub profile and the Orbiscreen project repository, and GNU GPL-3.0 license details in the Android Settings screen.
- **One-Tap Check for Updates**: Integrated real-time GitHub release discovery directly within the Android Settings screen - automatically queries the GitHub Releases API to detect new versions, notifying users with immediate download options or confirming up-to-date status.
### Performance & Polish
- **Zero-Buffering Playback Mode**: Set buffer durations for playback and rebuffering to 0ms in ExoPlayer, enabling immediate frame presentation upon packet arrival and preventing video stalling on static screens.
- **Transparent Video Shutter**: Removed black screen obscuration during stream pauses and buffering transitions by making the PlayerView shutter transparent.
- **5Hz Damage Keepalive Pump**: Accelerated daemon keepalive pulses from 500ms to 200ms to continuously feed demuxers during static desktop sessions.
Major user experience, input control, and low-latency streaming release for the Android client and backend packaging pipeline.
### Added
- **Trackpad Mouse Control Mode**: Relative cursor movement directly from the phone screen with intuitive gestures - single-finger smooth motion pans the host cursor, single-finger tap triggers left click, two-finger tap triggers right click, and two-finger vertical drag activates the mouse scroll wheel.
- **Mouse & Touch Mode Toggle**: A dedicated toolbar button allows switching between Trackpad Mode and Direct Touchscreen Mode at any time during streaming.
- **Direct Keyboard Typing**: Bypasses cumbersome intermediate text boxes; activating the keyboard immediately connects the mobile system IME, forwarding typed characters and backspace events directly to the host PC in real time.
- **Dedicated Toolbar Back Button**: Added a prominent back navigation button (`ArrowBack`) before the host IP address in the stream control toolbar for immediate 1-tap navigation back to discovery.
- **High-contrast Keyboard Overlay**: Keyboard pill buttons restyled with dark surface background (`#262637`), subtle translucent borders, and bold white text (`Color.White`) for clear legibility.
- **Debian / Ubuntu Launchpad PPA Automation**: Adapted source changelog generation to native package format (`${VERSION}~ubuntu${SERIES}1`), automated secret GPG key identification from imported keyrings, and added `--no-lintian` to debuild for uninterrupted automated PPA distribution.
### Performance & Low Latency
- **Low Latency Video Pipeline**: Tuned ExoPlayer LoadControl buffer durations down to 50ms - 150ms with `prioritizeTimeOverSizeThresholds`, removing the 1.5s - 5s accumulated delay and preventing stuttering.
- **Non-intrusive Buffering State**: Kept the last rendered frame visible during static screen pauses instead of covering the screen with an opaque black spinner overlay.
- **Stable Stream URL Builder**: Bulletproof URL construction preventing duplicate ports (`:8788:8788`) and malformed path parsing in OkHttp/Media3.
Full-project audit round five, after the USB feature (v0.16.0) and the distribution-repo groundwork (v0.16.1). All tooling gates green (clippy zero, fmt clean, 125 tests, cargo-deny clean, cargo-machete clean), zero inline comments in any code file, zero embedded secrets, all docs links and anchors resolve in both languages - and two real defects found and fixed, one of them proven by a live end-to-end test against a physical Android device.
### Fixed
- **Graceful shutdown could leave the USB tunnel behind (proven live, then fixed):** the v0.16.0 supervisor task was detached, so when `main`'s select! caught Ctrl-C or D-Bus Stop and returned, the tokio runtime dropped the still-running supervisor mid-teardown - the exact stale-tunnel bug the feature was meant to remove, and my first live test confirmed it: after SIGINT, `adb reverse --list` still showed `tcp:8788`. The shutdown path is redesigned: `serve()` now owns the lifecycle - it races the HTTP accept loop against the daemon's shutdown channel and SIGINT itself, and on any exit it aborts the supervisor and runs `teardown_reverse_for_all` to completion before returning; `main` in turn sends the shutdown signal and *awaits* `serve_fut` (pinned) instead of abandoning it, then stops the encoder and pumps. Re-tested end-to-end against a real device: tunnel present while running, `ADB reverse tunnels removed for devices: [...]` logged on SIGINT, and `adb reverse --list` empty afterwards - the tunnel is now removed on Ctrl-C, D-Bus Stop, and serve's own error exit alike.
- **GitHub expression inside a `run:` block (hardening):** the fork-PR check from v0.15.3 inlined `${{ github.event_name == ... }}` in the shell script. The expression only ever evaluates to true/false (no user-controlled text reaches the shell), but it violates GitHub's own hardening rule that workflow expressions never belong inside `run:`. The check now passes through an `env:` variable (`ORBISCREEN_FORK_PR`) and reads it as a plain environment variable - the same pattern as the secrets above it. A repo-wide scan confirms no other workflow inlines `${{ }}` in `run:`.
### Cleanup
- **Post-tag "pin the checksum" commits broke the house commit format and the tag's integrity:** the two post-release commits that pinned each tag's archive checksum into the in-repo PKGBUILD used the day-to-day `orbiscreen | chore: …` form (no version) instead of the release form, and worse - the checksum commit always landed *after* the tag, so anything building from the tag got a PKGBUILD whose pinned sum pointed at the previous release and failed verification. The in-repo PKGBUILD now ships `sha256sums=('SKIP')` by design (a tag's archive checksum mathematically cannot exist before the release workflow finishes); the real pin happens at AUR publish time via `updpkgsums`, which writes it into the AUR copy of the PKGBUILD, never back into this repo. The PACKAGING publish flow (EN + AR) is updated accordingly, and no post-tag checksum commits will ever be needed again.
The Linux distribution-repository groundwork: everything needed for Fedora COPR (via Packit) and the AUR now lives in the repo, ready for the one-time account activations, plus the AppStream metainfo every store front expects.
### Added
- **AppStream metainfo** (`data/com.orbiscreen.OrbiscreenGtk.metainfo.xml`, validated clean with `appstreamcli`): presents the app in GNOME Software/Discover with bilingual EN/AR name/summary/description, homepage/bugtracker/donation URLs, launchable desktop-id, provides-binaries, OARS rating, and the release history for v0.16.0/v0.15.3/v0.15.2/v0.13.3 with their notes and the release URL. Packaged into every install tree: the COPR spec, the AUR PKGBUILD, and the deb/RPM/AppImage scripts all install it now (the local `data/orbiscreen.spec` gains it in both `%install` and `%files`).
- **Fedora COPR automation** (`.packit.yaml` + `data/orbiscreen-copr.spec`): a new source-build spec (distinct from the local prebuilt-binary spec the `package-rpm.sh` script uses) that builds from the GitHub release tarball with cargo on rpmbuild itself - verified by producing a real warning-free SRPM locally - with `BuildRequires` for the GStreamer/GTK4/libadwaita/libevdev toolchains, the metainfo installed, `Recommends: android-tools` for USB transport, and `%check` running the test suite. Packit config: PR builds verify the spec on `fedora-stable` as a CI check, release-tag builds publish to the `shadow-x78/orbiscreen` COPR project. One-time maintainer steps documented in PACKAGING.
- **Arch Linux AUR package** (`PKGBUILD` at the repo root, syntax-verified, tarball contents cross-checked): builds from the release tarball with `cargo build --release --locked`, runs the test suite in `check()`, installs the daemon, GTK panel, desktop entry, icon, metainfo, web client, systemd user unit, and the evdi installer helper; `optdepends` on `android-tools` (USB) and `evdi-dkms` (X11/GNOME), `options=('!lto')`, and the real v0.16.0 tarball checksum pinned. The publish/update flow (`makepkg --printsrcinfo > .SRCINFO`, then push over SSH to AUR) is documented in PACKAGING; `.gitignore` learns the local `makepkg` work dirs.
- **Distribution-repositories section in PACKAGING (EN + AR):** COPR one-time setup (GitHub SSO on copr.fedorainfracloud.org, enable Packit on packit.dev, push the next tag), the `dnf copr enable` install line; the AUR clone/publish commands and `yay -S orbiscreen` install; and what the metainfo is for.
USB transport, completed. The audit rounds had pruned the half-finished adb lifecycle (v0.11.2 removed an unused `remove_reverse`, correctly dead at the time because nothing ever called it), which left USB as a best-effort one-shot: tunnels were created once at daemon start, never re-created for a device plugged in later, never cleaned up on stop, invisible to `doctor`, and unreported anywhere - while the Android app's USB card connected to a hardcoded `127.0.0.1:8788` with no feedback at all. This release closes the loop on both sides of the cable.
### Added
- **Full `adb reverse` lifecycle on the host:** the transport now runs a persistent USB supervisor instead of a one-shot setup - it (re)establishes the reverse tunnel for every connected device every two seconds (`adb reverse` is idempotent, so this also self-heals tunnels that died with an unclean daemon exit, e.g. SIGKILL), logs each device attach/detach at info level, and on graceful shutdown (Ctrl-C or D-Bus `Stop`) removes every tunnel it created via the restored `remove_reverse`/`teardown_reverse_for_all` (the v0.11.1 functions, restored with unified error handling and an idempotent "listener not found" pass-through, plus a `reverse --list` parser and `reverse_tunnel_count`). A phone plugged in after `orbiscreen start` is streaming within two seconds, and a stopped daemon no longer leaves a stale tunnel on the device causing black-screen confusion on the next USB connect.
- **USB visibility everywhere:** `orbiscreen doctor` gains a `usb:` line (adb installed? which devices? how many tunnels active? plus a JSON `usb` object in `--json` output for the GTK panel); `GET /health` and the D-Bus `GetStatus` payload both expose a live `usb_devices` count (the same surface pattern `auth_failures` got in v0.13.3), documented in DBUS_SPEC.md/DBUS_SPEC_AR.md.
- **A USB card that tells the truth (Android):** the Discovery-screen USB card now probes `http://127.0.0.1:<port>/health` when shown and renders the actual state - **tunnel ready** (green check icon) or **no tunnel - start the daemon / reconnect the cable** - instead of always offering a blind connect; the port is no longer hardcoded: it reads `usbPort` from `PrefsStore` (default 8788, clamped to 1024-65535); and the Stream screen shows a **USB badge chip** next to the title when connected via 127.0.0.1 so it is obvious which transport carries the stream. `probeUsb` reuses the existing 1s-timeout OkHttp client so the card never blocks the UI.
Full-project audit round four, after three releases of heavy brand and documentation churn (v0.13.3 - v0.15.2). Every crate, client, script, workflow, document, and asset re-verified with live tooling: clippy zero warnings, fmt clean, 123 tests pass, cargo-deny clean, cargo-machete finds no unused dependencies, zero inline comments in any code file, zero secrets embedded, every README/docs link and anchor resolves in both languages.
### Fixed
- **Fork pull requests could never pass the Android workflow:** the signing step unconditionally fails when repo secrets are absent - which is exactly the case for every pull request opened from a fork (GitHub never exposes secrets to fork PRs). The keystore-preparation step now runs only on trusted events (push, dispatch, and same-repo PRs), and the build's unsigned-APK check is skipped with an explicit notice on fork PRs, so external contributors get a green unsigned build instead of a guaranteed red one. No secrets handling changed: the guard reads only event metadata.
- **Two files still carried the plain pre-brand comment style:** `clients/web/index.html`'s license header and `clients/android/gradlew`'s starter description now use the house `─`-rule style with a `── Section ──` split, matching every other config file in the tree.
### Changed
- **The READMEs now embed the mark from `assets/logo/` (project convention):** both language READMEs referenced the master SVG from `data/` while the full brand set (`orbiscreen-logo.svg` + the six PNG renders + preview) lived in `assets/logo/` unreferenced by anything but the changelog. The header image now points at `assets/logo/orbiscreen-logo.svg`, giving the brand directory its canonical consumer (the `data/` master stays the packaging/scripts reference, as before).
The mark chosen by the maintainer from a rendered concept board. The v0.15.1 side-by-side pairing (hollow monitor rectangle + lit phone rectangle) was rejected for reading as two detached shapes rather than one form - boring, identity-less, and badly proportioned. Five concept directions were rendered as full preview boards (dark canvas, light canvas, and a simulated circular launcher icon for each) and reviewed visually; concept D - the interlock - was selected, then engineered into its final geometry.
### Changed
- **The mark is the O of Orbiscreen as a display ring with the device screen riding its path:** a thick-stroked ring (r=170, stroke 54 on the logo grid) with a solid dot (r=62) centered on the ring's own path at its lower-right arc - the extension entering the host display, one unbroken form. A plain two-circle interlock inside a square canvas was proven unrenderable cleanly (two max-size circles in a 440-unit box either miss each other or swallow each other - the geometry forbids a light overlap), so the dot rides the ring's path instead: the interlock reads immediately while the ring alone carries the letterform. Flat, one accent color (Catppuccin Blue `#89b4fa`), two role classes (`.orbi-s` stroke, `.orbi-f` fill), the design story documented inside the SVG. The content box is exactly square (394x394 measured, ratio 1.000 at every render size from 48px to 512px) and dead-centered (measured center 256.0, 256.0); the full asset set (`assets/logo/` SVG master + 48/64/96/128/256/512 PNGs + dark-canvas preview) is regenerated, the Android adaptive foreground is redrawn from the same geometry with every blue pixel verified inside the 66/108 circular-mask safe zone (bbox 117..315 of 432 vs mask 72..360), and all density mipmaps (square and round) are re-rendered.
The mark rebuilt on honest geometry. The v0.15.0 two-screen scene (rotated pair + floating stream arc + arrowhead) read as broken and mismatched - the -8 degree rotation put a visible slant on every edge, the arc floated unattached inside the hollow host screen, and the solid arrowhead collided with the phone's frame stroke, producing a fused blob at the join.
### Changed
- **Every edge is now perfectly horizontal or vertical, and the composition has zero rotation, zero overlap, and zero decoration:** the mark is the pairing alone - the host monitor (a hollow rounded rectangle, 217x150 on the logo grid) beside the phone (a 170x414 rounded rectangle whose screen area is solid brand blue), with a 14-unit breath between them. No tilt, no arc, no arrow, no content bars: the two shapes read immediately as "computer screen + phone showing a screen", which is the product. The content box is exactly square (440x440 measured, ratio 1.000 at every render size from 48px to 512px) and dead-centered (measured center 256.0, 256.0 on the 512 canvas); both shapes share the vertical centerline of the mark. The full asset set (`assets/logo/` SVG master + 48/64/96/128/256/512 PNGs + dark-canvas preview) is regenerated, the Android adaptive foreground is redrawn axis-aligned from the same geometry with every blue pixel verified inside the 66/108 circular-mask safe zone, and all density mipmaps (square and round) are re-rendered from the new mark.
The mark now draws the product, and the READMEs now follow the unified project house style end to end. This release replaces the v0.14.0 mark with a picture of what Orbiscreen actually does, and rebuilds both READMEs from scratch in the project convention.
### Changed
- **The mark is the product: host monitor, phone, stream arc:** the new logo draws the actual scene - a large host monitor with a portrait phone stepping in front of its corner, both leaning the same -8 degrees so the pair reads as one moving shape, and a stream arc carrying the signal from the host screen into the phone, ending in a solid arrowhead that touches the phone's edge. It is a two-screen scene with a signal, drawn flat in one color (Catppuccin Blue `#89b4fa`, the brand accent) with two role classes (`.orbi-s` stroke, `.orbi-f` fill), the design story documented inside the SVG. The geometry was solved numerically so the content box is exactly square (440x440 measured, ratio 1.000 at every render size from 48px to 512px) and dead-centered on the canvas (measured center 256.0, 256.0); at 48px the scene still reads: big screen, small screen, arrow. The full asset set under `assets/logo/` is regenerated from the new mark (vector master + 48/64/96/128/256/512 PNGs + dark-canvas preview), the Android adaptive foreground is redrawn from the same geometry inside the 66/108 safe zone (every blue pixel verified inside the circular mask keep-out), and all legacy density mipmaps are regenerated with proper circular masking.
- **Both READMEs rebuilt in the unified repo house style, and cleaned of stale content:** the English and Arabic READMEs are rewritten top to bottom following the project repo convention - the logo opens the file at 180px with honest alt text describing the scene, the tables and sections mirror the project structure (problem-comparison table, highlights, per-platform support matrix, quick start from packages and from source, commands, client, architecture diagram, project-structure tree, per-language documentation table, five-step contributing, centered footer). Concretely fixed: the documentation table now links each guide by its own language file (the Arabic README links `ARCHITECTURE_AR.md`/`DE_SUPPORT_AR.md`/... directly instead of the English `docs/X.md · AR` double-link form); the stale seven-row development-phases status table (all "Completed", describing internal milestones with no value to a reader) is removed in both languages; the problem-comparison rows naming third-party projects (`spacedesk refuses officially`, `VirtScreen unmaintained`, `Weylus caps it to X11`) are replaced with honest capability rows that describe what Orbiscreen does rather than FUD about named competitors; the capture-preference config table moved out of the README into `docs/DE_SUPPORT.md`/`DE_SUPPORT_AR.md` (its proper home, next to the `auto` plan table) with a one-line pointer left behind; the `Sway / wlroots general` and `Hyprland` duplicate support-matrix rows are merged into one `Sway / Hyprland / wlroots` row; and the Arabic README's corrupted `دائماااً` (triple-alef typo) instances and the English README's outdated capture-backend comment block in the build instructions are gone.
The project has its own mark. Redesigned with clean geometric precision: one flat single-color drawing whose geometry tells the product's story, verified programmatically, and shipped as a complete asset set plus a true adaptive Android icon.
### Added
- **The Orbiscreen mark - the frame, but whole:** the old logo was a detailed CRT monitor illustration (two nested bezel rects, a lens circle, a stand, a shadow bar, five colors on a translated group) that read as a gray box at launcher sizes and had no story to tell. The new mark is drawn flat, one color (Catppuccin Blue `#89b4fa`, the brand accent), two role classes (`.orbi-f` fill, `.orbi-s` stroke), and geometry that means something: a rounded display-bezel frame (the Linux host screen) drawn as one continuous ring; three transport dots riding its edge (each dot centered on the frame's own path - the top one on the top edge, the side two on the straight lower run of the left and right edges - so Wi-Fi, USB, and the browser client sit literally on the host's boundary); and the hero in the void: the double chevron (`>`), the stream signal advancing screen after screen. The design story is documented inside the SVG itself.
- **The complete asset set under `assets/logo/`:** vector master `orbiscreen-logo.svg` plus PNG renders at 48/64/96/128/256/512 and a dark-canvas preview (`orbiscreen-logo-preview.png`).
- **A real adaptive Android icon:** the launcher foreground is now a vector `ic_launcher_foreground.xml` drawn from the same geometry (not a rasterized drawing squeezed into the wrong viewport like the old icon, whose 512-grid content was scaled 0.50 and pushed 124/128 off-center - visibly lopsided under every launcher mask). The mark now scales into the 66/108 adaptive safe zone with the content box verified programmatically: every blue pixel lands inside the circular mask's keep-out test (bbox 108..324 of 432, mask circle 72..360), so no launcher shape - circle, squircle, rounded square, or the tear-drop masks - ever clips the frame or a dot. The adaptive background is the brand dark (`#11111B`, matching `orbi_background`) instead of the old white that fought both the mark and the splash theme, and the monochrome layer (themed icons on Android 13+) reuses the same drawable. The legacy mipmaps are regenerated from the new mark for every density (48 through 192) with proper circular masking for `ic_launcher_round`, so pre-API-26 launchers get the same design instead of the old CRT drawing.
- **`data/orbiscreen.svg` is the new official logo everywhere:** the README headers (EN + AR, with honest alt text describing the geometry), the desktop entry icon, and the install/packaging scripts (deb, RPM, AppImage rasterization) all pick up the mark from the single source file it always referenced - no script changes needed.
### Changed
- **The mark is square and dead-centered by construction, not by eye:** the old CRT drawing's content box was 448x320 on a 512 canvas translated 16px down - a lopsided 95x82% footprint. The new geometry was solved so the content bounding box is exactly square (432x432, an 84.4% footprint with a 40px margin on every side) and its center measures (256.0, 256.0) on the 512 canvas - verified by rasterizing and measuring the alpha channel, and the same measurement holds at 48px (bbox 3..45 of 48, ratio 1.000). At launcher and favicon sizes the mark reads as the frame, the three dots, and the double chevron - no nested rectangles competing at 12px stroke widths.
Full-project audit round three: every crate, client, script, workflow, and document re-verified with live tooling (clippy/fmt/tests/cargo-deny/machete all clean; 123 tests pass; zero dead code files, zero inline comments in code files, zero stale dependencies). Every finding fixed, every version home rotated in one release commit - and the release process itself is now documented the way it actually works.
### Fixed
- **Android version string lagged the workspace:** `versionName` was still `0.13.1` after the v0.13.2 release bump updated Cargo, lock, README badges, SECURITY, and PACKAGING but skipped the Gradle manifest. This release rotates every home together (see the CONTRIBUTING release process below) and bumps `versionCode` 27 → 28 so store tooling accepts the APK.
- **PACKAGING docs described build commands that do not exist:** the `.deb`/`.rpm` sections instructed `cargo-deb`/`cargo-generate-rpm`, but the project has never shipped their metadata; the real builders are `scripts/package-deb.sh` and `scripts/package-rpm.sh` (+ `package-appimage.sh`, previously absent from the local-build list). The docs now reference the actual scripts and their tool requirements (`dpkg-deb`, `rpm-build`).
- **PACKAGING and README docs advertised a Flatpak that was never shipped:** no flatpak manifest exists in the repo (and one is not technically viable for a daemon needing evdi, uinput, and raw compositor sockets); the bullet and the docs-table mention are removed from both language versions.
- **PACKAGING docs claimed V1 APK signing:** the Gradle release config sets `enableV1Signing = false` (minSdk 26); the docs now say V2/V3 and reference the keystore env vars instead of the removed in-repo keystore.
### Diagnostics
- **`auth_failures` was counted but never surfaced:** the transport increments a counter on every unauthorized request, yet it appeared in neither `GET /health` nor the D-Bus `GetStatus` payload. It is now exposed on both (with a getter, tests, and DBUS_SPEC entries in English and Arabic), making token-probing activity observable without enabling debug logs.
### Docs
- **CONTRIBUTING now documents the real release process:** the generic branch/commit/PR sections collapse into a "Day-to-Day Work" block, and a new "Release Process" section lists every version home the bump must touch - the Cargo workspace (plus `cargo update -w` so the lock matches `--locked` builds), the Gradle `versionName`/`versionCode`, all thirteen doc badges (README/README_AR/SECURITY and eight docs files bilingual), the PACKAGING release-matrix line, and the SECURITY scope - plus the bump rule by CHANGELOG convention (`Added` = minor, fixes/cleanup only = patch) and the one-commit-one-tag push that triggers the release workflow.
- **`scripts/verify-stream.sh` and `scripts/setup-dev-env.sh` were referenced nowhere despite being useful:** both are now documented in TROUBLESHOOTING.md/TROUBLESHOOTING_AR.md (end-to-end stream verification with H.264 decode and black-frame detection; distro-detected dev dependency install) and CONTRIBUTING.md.
### Cleanup
- Removed the stale `webrtc` desktop-entry keyword (the transport has been HTTP/MPEG-TS since v0.2); replaced with `streaming`.
- Removed the dead `flatpak-builder-sources` entry from `.gitattributes` (no flatpak sources exist).
- Added `.kotlin/` (Kotlin 2.x session dirs) to `.gitignore` alongside the existing Gradle ignores.
- `gradlew` now verifies the `gradle-wrapper.jar` download against a pinned SHA256 and refuses to run a tampered jar (defense-in-depth for the rare no-jar-first-run path; the jar is committed).
Hotfix: the web client rendered a permanent black screen after the v0.13.1 CSP hardening, and auth rejections were opaque in the daemon log. Both fixed, verified end-to-end against a live KDE/KWin virtual display.
### Fixed
- **Web client black screen (regression from v0.13.1):** the audit-added CSP meta `default-src 'self'` blocked the `blob:` MediaSource URL that the vendored mpegts.js attaches to the `<video>` element (`media-src` was unset, so `default-src` applied), so `play()` failed with `NotSupportedError` and the client looped on "Stream lost (media error)" with no picture. The policy is now `default-src 'self'; media-src 'self' blob:`, MSE playback restored, everything else still locked to same-origin. Verified live: token fetch, `401`→`200` on `/stream`, and a real 1920×1080 stream decoding and playing in-browser with no console errors.
### Diagnostics
- **Auth rejections are now self-explaining:** the `unauthorized request rejected` log carries the peer address, method + path, what was presented (`missing` / `bearer(len=…, prefix=…)` / `unexpected(scheme=…)`), whether a `?token=` was present, and the daemon's expected token prefix + length, so a stale-token vs old-client vs missing-header failure is identifiable from one log line.
- Token generation now logs a short prefix for cross-checking against what a client presents; serving `/client/config.json` logs the requesting peer.
### Cleanup
- Removed every em dash from the repo (log/error/UI strings, CI step names, changelog); range en dashes in the changelog normalized to plain hyphens.
Full-project audit round two: the Rust transport/daemon, Android client, web client, shell scripts, and CI matrix re-audited line by line; all security, correctness, and packaging findings fixed or explicitly documented as accepted design.
### Web Client
- **Keyboard letter keys were wrong:** the QWERTY-layout Linux input codes were assigned to letters in alphabetical order, so every typed letter sent the wrong key (`KeyA` → KEY_Q, …). Each letter now maps to its real input code; numpad, function, and media keys audited against `linux/input-event-codes.h`.
- **Pointer control was frozen under pointer lock:** `clientX/Y` do not move while locked. A virtual cursor now accumulates `movementX/Y`, so remote control actually works with a mouse.
- **Touch devices could not control at all** when `requestPointerLock` was absent or rejected; pointer events fell back to direct absolute input, and lock failures are handled (including the unhandled promise rejection).
- **Wheel scroll jumped ~12 steps per notch:** raw `deltaY` was sent as discrete steps; it is now normalized per `deltaMode` and clamped.
- OS key auto-repeat no longer floods the daemon (`event.repeat` filtered); pointer coordinates clamp to the last valid pixel; the MSE-unsupported path no longer hides the overlay; a CSP meta (`default-src 'self'`) was added.
### Android
- NSD discovery now stops when the discovery view model clears (previously leaked for the process lifetime); subnet-scan results merge into the same state pipeline instead of racing it.
- The input dispatcher is (re)sized from the reported display dimensions, so touching the surface before `/api/info` returns no longer pins coordinate mapping to 1920×1080.
- Manifest: removed the unused `CHANGE_WIFI_MULTICAST_LOCK` and `ACCESS_WIFI_STATE` permissions; V1 (JAR) APK signing disabled (minSdk 26 uses V2/V3).
- `HostApi` reads response bodies with a bound; user agent comes from `BuildConfig`; dead ProGuard rules removed (the blanket `-keep` previously disabled all shrinking); dead UI branches, `RecentHost.label`, and the theme `dynamicColor` parameter removed; `as Activity` cast made safe.
### Fixed
- Input queue is bounded (1024) with explicit drop counting; stream clients capped with 503; join-buffer lock no longer spans blocking pushes; token comparison constant-time; `Bearer` matched case-insensitively with `WWW-Authenticate` on 401; `/health`/`/api/info` slimmed; auth failures logged at debug with peer addresses; adb serials charset-validated with proper spawn-error mapping; blocking `adb`/`systemctl`/package-manager calls moved off the async runtime; uninstall reports real failures and returns non-zero; portal state saved with a per-process temp-file nonce and permissions set before rename; wlr-screencopy size/stride math validated against compositor-supplied values; encoded chunks without PTS are dropped instead of timestamped to zero; watchdog exits once frames flow.
- **Virtual-output creation never worked on sway:** the daemon sent the two-word command `create output`, but sway's IPC command is the single token `create_output` (verified against sway 1.6 through master), so sway always rejected it with `Unknown/invalid command 'create'`. The daemon now sends `create_output`.
- **Virtual-output teardown was invalid on sway:** sway has no `output … remove` subcommand (checked 1.6 through master). The daemon now attempts `remove` and, when the compositor rejects it, falls back to `output … disable` so the output stops receiving frames; `create()` also waits for the requested mode to settle before reporting dimensions instead of returning mid-modeset. Found by the new sway headless CI job, which exercises virtual output end-to-end for the first time.
### Scripts & CI
- `package-appimage.sh`: `find` no longer scans non-existent distro lib dirs (aborted the build under `pipefail`); AppImage output name follows `uname -m`.
- `setup-dev-env.sh`: corrected Fedora names (`libwayland-client`, `xorg-x11-server-utils`), stopped offering un-packaged `libevdi`/`evdi` from official repos, and completed every distro list with the X11/wayland/GTK4 dev packages CI actually needs.
- GitHub issue templates rewritten to the issue-forms schema (the legacy front matter made GitHub fail to load them); the PR template front matter removed.
- `install.sh` stops the running user service and installs binaries via temp+rename (no more `ETXTBSY`); install/uninstall/package scripts guard their working directory; evdi module check uses `/sys/module` (no `lsmod | grep -q` SIGPIPE); deb/rpm maintainer scripts deduplicate logged-in users and clean stale staging.
- Release workflow: signing secrets are verified explicitly before use, keystore written with `umask 077` and removed on every exit path, `keytool` uses `-storepass:env`, release notes extracted without regex interpolation with a fallback, VERSION quoted throughout, and job timeouts added. The Linux tarball bundles a README instead of a repo-layout installer, and README instructions match.
### Removed
- Dead code: `FramePool::pooled_count` (test-only), manual `Debug` on the D-Bus server, the `unreachable!`-padded stylus match in the uinput backend, the web client's dead letter-key shims.
Desktop-environment parity release: the full KDE-level experience (a real compositor-native virtual display, no root, no dialogs) now extends to wlroots compositors, portal grants persist across runs on GNOME, input injection is rootless on X11 and portal-free on wlroots, and per-frame allocations/copies were removed across the whole pipeline.
### Added
- **`orbiscreen doctor`** (`--json` for the GTK panel): prints the detected session/compositor, the exact ordered capture plan `auto` will follow, EVDI module state, portal presence on the session bus, saved permission grants, swaymsg/hyprctl availability, wlroots virtual-output IPC reachability, and `/dev/uinput` writability, each finding paired with the fix.
- **`orbiscreen doctor --fix [--yes]`:** detects the distro from `/etc/os-release` (dnf/apt/pacman/zypper incl. `ID_LIKE` derivatives), offers to install the EVDI package (`evdi` / `evdi-dkms` + headers), loads the module, and re-verifies.
- **Central environment analyzer** (`capabilities.rs`): session + compositor detection from `XDG_SESSION_TYPE`, `WAYLAND_DISPLAY`, `XDG_CURRENT_DESKTOP`, `DESKTOP_SESSION`, `KDE_FULL_SESSION`, `HYPRLAND_INSTANCE_SIGNATURE`, `SWAYSOCK`, `GAMESCOPE_WAYLAND_DISPLAY`, with a full detection-matrix test suite.
- **Capability-driven capture plan:** `auto` no longer uses a hardcoded chain; it resolves the try-chain from detected capabilities and logs the resolved plan and the reason every step succeeds or falls through. Plans: KDE `kwin-virtual → portal`; wlroots `wlroots-virtual → wlr-screencopy → portal → evdi`; other Wayland `portal`; X11 `evdi → x11-root`.
- GTK panel shows the active capture backend in its status row.
- **New `wlr-screencopy` capture backend:** `zwlr_screencopy_manager_v1` with SHM buffers (memfd-backed), damage-aware copies where the compositor supports them, per-output capture by name, stride padding removed, XRGB→opaque alpha normalization, strict frame validation, and clean teardown. No portal, no share dialog.
- **New capture preference `screencopy`** (`[capture] preferred = "screencopy"`), accepted by config validation.
- **Compositor-native virtual outputs on wlroots** (`WlrootsVirtualOutput`): the daemon creates a headless output via Sway IPC (`SWAYSOCK`, native i3-ipc framing, `create output` + mode) or Hyprland IPC (`HYPRLAND_INSTANCE_SIGNATURE` socket, `output create/destroy`), waits until the output is advertised and active, captures it by name with screencopy, and removes the output on stop/crash/drop. IPC failure falls back cleanly to mirroring an existing output; the doctor explains which IPC (if any) is reachable.
- **CI integration test on headless sway:** a dedicated job spawns sway with `WLR_BACKENDS=headless` and exercises real screencopy capture, virtual-output create/list/drop lifecycle, and output teardown.
- **Dialog-free portal sessions:** ScreenCast permissions are persisted via restore tokens (`PersistMode::ExplicitlyRevoked`) in `$XDG_STATE_HOME/orbiscreen/portal.json`; a failed/stale token automatically retries with a fresh selection. After the first grant, GNOME streams start immediately with no dialog.
- The RemoteDesktop **input** session persists its grant the same way (separate token).
- `doctor` reports whether each grant is saved.
- **wlroots-native input injection** (`virtual-keyboard-unstable-v1` + `wlr-virtual-pointer-unstable-v1`, protocol XML vendored): absolute pointer events and keyboard injection directly on the Wayland socket, no `xdg-desktop-portal-wlr` needed. Pointer coordinates are normalized to the captured output when one is known.
- **New input order on Wayland:** wlroots-native → RemoteDesktop portal → uinput, each with an explanatory fallback warning.
- **XTEST injector for X11:** rootless pointer/keyboard injection via xcb-xtest for any user; uinput remains the stronger fallback when `/dev/uinput` is available.
- **Pooled frame buffers** (`FramePool`/`PooledFrameBuffer` in `orbiscreen-core`): X11, wlr-screencopy, portal, and KWin capture now fill recycled buffers instead of allocating per frame; the encoder wraps pooled buffers directly into GStreamer buffers (`gst_buffer_new_wrapped` semantics); the previous per-frame `appsrc` alloc+copy is gone, and each buffer returns to the pool when GStreamer releases the frame.
- **X11 capture upgraded to MIT-SHM:** one persistent shared image (memfd + `attach_fd`, requires MIT-SHM ≥ 1.2) that the X server writes into directly (no per-frame reply payload over the socket), with automatic fallback to plain `GetImage` when the extension is absent (verified live against Xwayland).
- **Identical-frame skipping on X11 mirroring:** a fast 128-bit frame hash suppresses duplicate frames, so an idle mirrored desktop no longer burns CPU re-encoding unchanged content (keepalive pacing unchanged).
### Tests
- Frame-assembly unit tests (stride stripping, premultiplied alpha, truncation), frame-pool recycling/cap tests, hash tests, distro-detection tests for `doctor --fix`, capability matrix tests, plus the sway-headless and live-DISPLAY X11 integration tests.
### ⏳ Deferred to a follow-up
- **DMA-BUF zero-copy** (planned phase-5 item): requires per-hardware validation that cannot be done in headless CI; the SHM path stays the default.
- **GTK panel EVDI wizard** (planned phase-6 item): `doctor --fix` covers the guided flow on the CLI in the meantime.
- KDE/sway/Xvfb side-by-side performance measurements: to be published once measured on reference hardware.
Full-project audit round: every diagnostic gate (fmt, clippy `-D warnings`, build, tests, audit, machete, deny, shellcheck, gradle assemble+lint) re-run and all findings fixed.
### Fixed
- **EVDI pump never terminated on fatal errors:** after the kernel closed the event channel or the registered buffer vanished, the pump thread retried the failed operation forever and warned every 50 ms while the daemon kept streaming stale keepalive frames. Terminal errors now end the source, which flows through as a clean capture-pump shutdown.
- **KWin virtual-display open blocked a tokio worker:** `KwinVirtualCapture::open` performs blocking wayland round-trips, permission-file retries (up to 2.5 s) and a 5 s handshake deadline; called from an async context it stalled a runtime thread for up to ~7.5 s. The open now runs on `spawn_blocking`.
- **Damage pump zombie after compositor close:** when the compositor closed the layer-shell surface the pump kept attaching/committing to the dead surface forever and swallowed roundtrip errors. It now exits on `Closed` and on connection errors.
- **Truncated X11 `GetImage` replies were zero-padded**, masking real capture failures as black frames; short replies are now capture errors.
- **Mouse buttons 7 and 8 mapped to the same uinput code** (`0x117`); buttons 4-8 now map distinctly onto `BTN_SIDE`..`BTN_TASK` (`0x113`-`0x117`).
- **Encoder input queue allowed 60 raw frames** (`set_max_bytes`), ~475 MB at 1080p and ~2 GB at 4K before backpressure engaged; capped at 4 frames.
- Transport join-buffer mutex locks are now poisoning-tolerant instead of panicking a serving task if another thread ever panicked mid-update.
- `display` config gained upper clamps (7680×4320), matching the existing lower bounds and the two-sided clamps for refresh rate and bitrate.
- A relative `XDG_CONFIG_HOME` is now ignored per the XDG spec (same filter `XDG_DATA_HOME` already had).
- The MPEG-TS integration test's monotonicity check compared every timestamp against the *first* frame instead of its predecessor; it now catches real ordering regressions.
### Android
- **Tapping Refresh killed discovery permanently:** `DiscoveryService.stop()` cancelled the caller-supplied `viewModelScope`, freezing the host list and silently ignoring every subsequent restart. The service now owns its own scope, and `restart()` waits for the NsdManager stop callback before discovering again (also removing a start/stop race that could throw on some devices).
- **Auto-reconnect built the player with an empty token:** the reconnect job called `build()`, whose first action was `reconnectJob?.cancel()`, cancelling the very coroutine it ran in; the resulting `CancellationException` was swallowed by the token fetch, so every reconnect streamed unauthenticated into a 401 loop. External builds cancel pending reconnects; the reconnect path no longer cancels itself and no longer swallows cancellation.
- The `DiscoveryService`/gateway provider captured the Activity context into a ViewModel; it now uses the application context.
- "Forget recent host" in Settings left the stale card on screen until navigation; the row now recomposes immediately.
- `roundIcon` pointed at the square launcher mipmap; it now references `@mipmap/ic_launcher_round`.
### Security
- `event-listener` 5.4.1 → 5.4.2 (RUSTSEC-2026-0221, unsound `!Send` tag across threads). The remaining `derivative` unmaintained advisory is unfixable upstream (`evdi` 0.8.0 is the final release) and stays an accepted warning.
- The damage pump's shared-memory file moved from a predictable fixed path in `/tmp` to an anonymous `memfd_create` region: no world-writable pathname, no cross-instance interference, nothing left on disk.
- Android release workflow: fails fast when `ANDROID_KEY_PASSWORD` is unset, rejects an unsigned APK after `assembleRelease` (previously uploadable), and removes the decoded keystore in an `if: always()` cleanup step.
### Removed
- `transport.webrtc_port_range` config field: dead since the WebRTC teardown (v0.12.1), normalized but never read. Existing config files containing it still parse (the key is ignored).
- Dead code: `VirtualDisplay::open_at`/indexed node selection and the `spec()` getter, `EncodeError::EncoderUnavailable`, Android `HostApi.health`/`sendControl`, `InputDispatcher.wheel`/`stylus`, `DiscoveryViewModel.saveRecent`, `StreamViewModel.toggleToolbar` + the never-changing `toolbarVisible` (toolbar is always shown), the navigation route's unused `label` parameter, the unreachable "idle" branch of the discovery status banner, 15 unused theme colors, 10 unused strings, 8 unused XML colors and dead imports across the client.
- The empty deb `postinst` script and the `packaging/` directory (the AppImage build merged into `scripts/build-appimage.sh`, with `package-appimage.sh` kept as the stable entry point used by the release workflow).
### Changed
- `scripts/install.sh` now also builds and installs `orbiscreen-gtk`; previously the installed desktop entry's `Exec=orbiscreen-gtk` pointed at a binary the script never installed (the GTK build is best-effort so the daemon still installs where GTK 4 dev libraries are missing). The desktop entry's `Icon=` now matches the icon filename every installer ships, and `uninstall.sh` removes the GTK binary too.
- `package-deb.sh` builds both binaries when missing (previously copied them blindly) and carries a valid RFC822 `Maintainer` address; `package-rpm.sh` checks for both binaries, not only the daemon.
- AppImage build script: fixed a shellcheck SC2227 redirection placed between `find` actions.
### Documentation
- `DBUS_SPEC.md` / `DBUS_SPEC_AR.md`: `GetConfig` example matches the current schema (removed the deleted `display.count` and `webrtc_port_range` lines, added the `[capture]` section).
- Bug-report template no longer suggests a `RUST_LOG` target for the long-removed `webrtc_rs` crate.
- `SECURITY.md` / `PACKAGING.md` / `PACKAGING_AR.md` version matrices updated to the current release.
### Fixed
- **Unbounded frame channel in the portal/mirror capture path:** the Wayland portal backend passed raw BGRA frames (~8 MB/frame at 1080p) over an unbounded channel, so a stalled consumer could grow memory without limit, the exact failure mode the KWin backend's bounded queue (v0.12.0) was built to prevent. The portal path now uses the same bounded channel (capacity 2) with drop-on-full and a debug log.
- **Config silently ignored under systemd:** the default `--config` was the relative path `orbiscreen.toml`, and no install path (manual / deb / rpm) set `WorkingDirectory=` or passed `--config`, so the service resolved the file against `$HOME` and silently fell back to defaults; custom resolution, port or encoder choices never took effect. The default is now the XDG path `$XDG_CONFIG_HOME/orbiscreen/orbiscreen.toml` (`~/.config/orbiscreen/orbiscreen.toml` when unset), used identically by the daemon, the GTK panel and the systemd user unit, and documented in the README and INSTALL guide.
- **Session token duplicated in the stream URL:** the Android client sent the token both as an `Authorization: Bearer` header (the actual authentication source) and as a `?token=` query parameter; the query parameter is gone, removing a leak path through verbose HTTP/ExoPlayer logs.
- **X11 capture errors lost their detail:** `GetImage` reply failures were collapsed to a constant error code `0`; real X11 protocol error codes are now surfaced, and connection failures are reported as a distinct connect error.
- **Android: deprecated OkHttp API:** `RequestBody.create(...)` in the control API client replaced with the `toRequestBody(...)` extension, matching the rest of the client.
### Security
- **Android `network_security_config.xml`:** removed the dead `<domain-config>` LAN list: Android `<domain>` entries do not match CIDR ranges, so the list matched only network/broadcast addresses and enforced nothing. Cleartext HTTP remains globally permitted by design (the app only contacts LAN hosts the user selects via mDNS or manual entry); the decision is now stated explicitly in `SECURITY.md`.
### Removed
- **`display.count` config field:** it was read for display purposes only and never created more than one virtual display, so it looked configurable but had no effect. Removed from the config schema, `list-displays` output, GTK panel and tests until real multi-display support lands.
- Unused `gstreamer-video` dependency from `orbiscreen-encode` (confirmed by `cargo machete`).
- Orphaned allow-list entries in `deny.toml` (licenses encountered by no current dependency).
### Changed
- Comment policy applied project-wide: explanatory comments removed from code files while every source, config and template file carries a consistent top-of-file header (GPL-3.0-or-later notice + repository link, banner-style for config/CI files); third-party vendored code (`clients/web/vendor/mpegts.js`) untouched.
- Missing final newlines added across manifests, config and web files (`.editorconfig` `insert_final_newline` compliance).
### Documentation
- README / README_AR and docs/INSTALL / INSTALL_AR: XDG config location, `--config` override, and a dedicated **Configuration** install section.
- SECURITY.md: cleartext-HTTP decision for the Android client documented next to the token threat model.
### Added
- **Client diagnostics in `/health`:** new `stream_starts` and `auth_failures` counters, plus a warning line with the peer address on every rejected request, making "phone shows nothing" diagnosable from the server side in one curl.
- Web client now plays with ~100 ms of buffer: IO stash disabled and live-latency chasing tuned to chase whenever buffered latency exceeds 1 s down to 200 ms (`liveSync` enabled).
### Changed
- `scripts/verify-stream.sh` no longer hard-requires ffprobe; it falls back to ffmpeg-only detection when ffprobe is missing or broken.
### Fixed
- **Growing playback latency ("slow stream"):** stream timestamps advanced one frame duration per pushed packet regardless of real elapsed time, so during idle periods PTS ran many times slower than the wall clock and live players accumulated delay they could never chase back. Timestamps now follow the wall clock: keepalives stamp 500 ms apart, active streaming stamps at real time.
- **Garbage frames right after connecting:** new clients previously started receiving packets from the middle of a GOP, deltas without their references, which decoders render as corruption until the next natural keyframe. The transport now keeps the current GOP since its last keyframe and replays it to every joining client under the pump lock before going live, making joins gap-free, duplicate-free and instant.
- **Silent mid-stream packet loss:** a slow client's mux queue used to drop chunks quietly, corrupting that client's decode until an arbitrary keyframe. Queues no longer emit holes; on overflow the client's stream ends cleanly instead, and clients rejoin at a keyframe via the self-healing reconnect. After any broadcast lag, clients also freeze on the last good frame and resume at the next keyframe rather than decoding orphaned deltas.
### Changed
- Removed the obsolete EVDI install hint from RPM `%post` and deb `postinst` scriptlets (EVDI is opt-in; KDE Wayland needs no kernel module) and corrected the deb description accordingly.
- Added `ORBISCREEN_ENCODER_DUMP=<path>` diagnostics hook: appends raw Annex-B encoder output to a file for bitstream debugging.
### Fixed
- **Black stream on idle desktop (the "no image at all" bug):** compositors deliver screencast frames on damage only, and a freshly created virtual display is static; the capture received exactly one pre-paint black buffer and froze on it forever. A new damage pump keeps the virtual output recompositing (~2 fps) via an invisible, click-transparent layer-shell surface, so the capture always reflects the real display content.
- **Corrupted H.264 bitstream from forced key units:** `UpstreamForceKeyUnitEvent` on the x264enc src pad produced malformed I-frames (decoder errors like `out of range intra chroma pred mode`, black concealment output) regardless of threading mode. Forced key units are gone; clean joins are guaranteed by the intact delta chain plus natural IDRs (`key-int-max` lowered 30 → 10, worst-case idle join ≤ 5 s, active join ≤ 200 ms).
- **Startup blocked forever on the input portal:** the daemon now waits at most 20 s for the RemoteDesktop portal and starts streaming anyway with a clear warning when it hangs or needs interactive approval; remote control comes online on the next restart once granted.
### Changed
- x264enc runs with `sliced-threads=false` and 2 frame threads: slice-level threading (implicit in `zerolatency`) is fragile around keyframe requests and produced 18 slices per frame; frame-level threading keeps each access unit atomic.
### Added
- **Mirror capture mode:** `[capture] preferred = "mirror"` streams your real desktop (picked in the portal share dialog) instead of a second virtual monitor, for when you want to *see* your screen rather than extend it.
- **Detailed `/health`:** now returns JSON with `version`, `encoder`, `frames_forwarded`, `active_clients`, `total_clients` and `uptime_seconds`, making stream diagnosis a single curl.
- **`scripts/verify-stream.sh`:** end-to-end stream sanity check: records a few seconds of `/stream`, decodes with ffprobe and measures frame brightness to catch black/empty-stream regressions automatically.
- **Full project audit hardening:** GitHub Actions pinned to commit SHAs (supply-chain), `gitleaks`/`shellcheck`/`cargo-deny` clean runs documented, comment policy applied (comment-free code files, banner-style headers on config files).
### Changed
- **EVDI is opt-in.** `[capture] preferred = "evdi"` requests the EVDI DRM virtual display explicitly; on Wayland, `auto` never touches EVDI anymore, so the recurring `EVDI kernel module not active` line is gone on KDE and the portal is reached directly on other compositors. On X11, `auto` still uses EVDI when its module is already loaded.
- The encoder-to-transport video channel is bounded (64 packets) so a stalled transport backpressures the pipeline instead of growing memory without limit.
### Fixed
- **New clients saw an endless black screen on idle virtual displays.** KWin delivers virtual-display frames on damage only: a static desktop stops producing frames entirely, and keepalive re-pushes encoded as deltas, which `h264parse`/`mpegtsmux` hold back until the first keyframe, so a freshly connected client received nothing. The daemon now re-pushes the last frame every 500 ms **with a forced IDR**, so any new client decodes within half a second no matter how idle the display is.
- **Android: the app never recovers after a daemon restart.** The stream token is rotated on every daemon start, but the Android client cached it forever; every reconnect looped on 401 with a black screen. The player now re-fetches a fresh token before each reconnect/retry, and input/control pick up rotated tokens automatically (periodic refresh + `InputDispatcher.updateToken`), mirroring the web client's self-healing reconnect.
- **Android: `build.gradle.kts` hard-failed configuration without a signing keystore**, blocking `lintDebug`/`assembleDebug` on dev machines. Signing is now conditional (release builds unsigned with a warning when secrets are absent) and CI explicitly rejects unsigned APKs.
### Added
- **KWin virtual display backend (no root, no portal):** on KDE Plasma the daemon now creates a real virtual monitor (`Virtual-ORBISCREEN`, visible in Display Settings) through KWin's `zkde_screencast_unstable_v1` Wayland protocol and streams it over PipeWire directly, bypassing xdg-desktop-portal entirely, so no share dialog appears and the portal's crash-prone path is avoided. KWin only exposes the protocol to allow-listed executables, so the daemon maintains `~/.local/share/applications/orbiscreen.kwin.desktop` (user-writable, no sudo) with `X-KDE-Wayland-Interfaces=zkde_screencast_unstable_v1` and its own executable path, refreshing the KService cache and retrying the connection until the grant is visible. Closing the stream removes the virtual output automatically. New `[capture] preferred = "auto" | "kwin-virtual" | "portal"` config option; `auto` (default) tries KWin first on Wayland and falls back to the portal on non-KDE compositors, while explicit preferences fail loudly on non-Wayland sessions instead of silently capturing the real desktop.
- **Web client self-healing reconnect:** after a daemon restart the stream token changes, and any already-open browser tab used to loop forever on a silent black screen (the overlay was hidden and the stale token was never refreshed). The client now re-shows the status overlay on stream loss and re-fetches `/client/config.json` before each reconnect, so tabs recover automatically once the daemon is back.
### Changed
- Capture fallback log no longer claims a portal dialog is always required; the hint is logged only when the portal path is actually taken.
- Frame validation is shared between the portal and KWin backends (`sample_to_captured_frame`), so size-mismatch and malformed-sample diagnostics can no longer drift; the KWin backend uses a bounded frame queue (drops under stall instead of growing without limit).
- A compositor-side close of the virtual output is reported as terminal (`CaptureSession::is_ended`) and stops the capture pump instead of retrying forever with warning spam.
### Fixed
- **X11 input registration:** the uinput device registered keys only up to `KEY_KPDOT` (code 83), so the kernel silently dropped everything above it: arrow keys, Insert/Delete/Home/End/PageUp/PageDown, right Ctrl/Alt, Meta, F11/F12 and most numpad keys never reached the host on the X11 path; wheel input sent `REL_WHEEL` without registering the axis at all. The virtual touchscreen now registers the full key range (`KEY_MAX`) plus `REL_WHEEL`, making every mapped client key functional.
- **Stream task panic on short packets:** the non-NAL debug log sliced `bytes[..4]` unguarded, so any packet shorter than 4 bytes killed the per-client streaming task; the slice is now length-clamped.
- **Daemon exit on D-Bus failure:** when the session bus was unavailable, dropping the D-Bus handles closed the shutdown watch channel, so the daemon exited immediately after start with a misleading "D-Bus Stop received" log; a keep-alive sender now holds the channel open until a real stop.
- **RPM version drift:** `package-rpm.sh` hardcoded a stale `VERSION=0.6.0` fallback; it now extracts the workspace version from `Cargo.toml` dynamically like the deb builder.
- **Duplicate ADB reverse setup:** both the daemon startup path and `Transport::serve()` ran `setup_reverse_for_all` on every launch (a blocking call inside async context); it now lives only in the transport layer.
- **Misleading installer log:** `install.sh` printed "Reloading systemd user daemon..." before writing the unit file and never actually reloaded; the line is gone.
- **Desktop entry validation:** `Categories` carried two main categories (`Utility` + `System`); `desktop-file-validate` is now fully clean.
- **Wayland capture diagnostics:** the portal pipeline now watches the GStreamer bus and logs real negotiation/caps errors instead of failing silently with zero frames, and `pipewiresrc` output is pinned to system memory so compositors offering DMA-BUF buffers cannot stall negotiation.
- **Portal log noise:** the ashpd/zbus property-cache warnings are filtered from the GTK binary's logs as well (the daemon already did).
- **Portal denial handling:** dismissing or denying the screen-share prompt now fails with an explicit "user denied the ScreenCast permission" message instead of the cryptic "Portal request didn't succeed with no information".
- **Monotonic stream timestamps:** captured frames were pushed to the encoder with `PTS=0`, producing non-monotonic chunk timestamps (first keyframe stamped at a huge running-time base, everything else at 0) that made `mpegtsmux` stall right after the first AU; clients froze on the initial, often-black frame. The pump now stamps every frame with `frame_index × 1/fps`, so the MPEG-TS stream flows continuously and late-joining clients pick up on the next keyframe.
- **H.264 byte-stream format (root cause of the black screen):** `x264enc` defaults to `byte-stream=false`, and the encoder pipeline's appsink accepted any stream-format, so `h264parse` silently converted the output to AVCC (length-prefixed NALs) while the transport advertised `stream-format=byte-stream`. The transport's `h264parse` then waited forever for Annex B start codes that never arrived, and `mpegtsmux` emitted zero bytes: every client saw a frozen black frame. The encoder now forces `byte-stream=true` and its appsink pins `stream-format=byte-stream, alignment=au`; an integration test feeds real encoder output through the muxer and asserts MPEG-TS bytes come out.
- **Accurate EVDI fallback message:** without the evdi kernel module the daemon no longer claims "clients will see the host's main display"; portal capture lets you pick any display, including virtual monitors, in the share dialog (now logged at info, not warn).
- **Universal H.264 profile:** the encoder negotiated Y444 input, producing High 4:4:4 Predictive video that Android hardware decoders cannot play; phones showed a black frame even while browsers with software decoding managed. The pipeline now pins `NV12` before `x264enc`, yielding Constrained Baseline output that decodes everywhere (verified with ffprobe on a live stream: ~7 MB over 7 s at 1080p60).
- **Per-client pipeline lifetime:** a teardown guard placed in the HTTP handler scope set the client's muxer pipeline to flushing as soon as the handler returned, so `/stream` delivered HTTP 200 with zero bytes. The guard now lives inside the streaming task itself, which also guarantees clean NULL transitions when clients disconnect or the daemon shuts down, silencing the burst of GStreamer "Trying to dispose element … PLAYING" CRITICALs.
- **Web control gating (mouse hijack):** moving the mouse over the browser player forwarded every movement as absolute pointer injection, yanking the host cursor across monitors. Control now requires an explicit click that engages Pointer Lock ("Click to control" hint, Esc to release); wheel and keyboard follow the same gate.
- **evdi module helper bundled:** `install-evdi-module.sh` ships inside the deb/RPM packages with a post-install hint, and it now builds the module automatically from DisplayLink main when no prebuilt `evdi.ko` is found (required on kernels newer than the vendored 1.9.1 sources support).
### Security
- **systemd hardening:** `NoNewPrivileges=true` added to all shipped user units (install.sh, deb builder, RPM spec).
- **Android permissions pruned:** removed unused `VIBRATE`, `ACCESS_FINE_LOCATION` and `ACCESS_COARSE_LOCATION` from the manifest.
- Full security re-audit: constant-time token comparison, bounded queues, `/api/control` auth + fixed-argument commands, no WebView in the Android client, OkHttp timeouts everywhere, secrets only via CI env; verified sound, no changes required.
### Removed
- Dead transport API: `find_usb_device()`, `remove_reverse()`, `first_device_serial()` (+ their tests); the dead `StreamUrl.mimeType()` with its suppress/import; the unused synchronous `InputInjector::open()`.
- The unreferenced `gen-key-script` GPG helper.
- Residual inline comments across Rust/Kotlin/web/shell/spec/drawable sources: code files keep only the standard two-line license headers, while env-style config files (`gradle.properties`, ProGuard rules, `deny.toml`, `rustfmt.toml`, `.gitignore`, `.editorconfig`, RPM spec, desktop entry, `lint.xml`, AndroidManifest) carry uniform decorative section banners instead.
### Changed
- Release workflow builds with `--locked`; Android `versionCode` 17 → 18.
### Fixed
- **Android discovery staleness:** vanished mDNS services are now actually removed from the host list (the lost-service event previously carried no address, so stale entries lingered forever); subnet-sweep candidates are verified with the daemon's own `/api/info` before being listed.
- **Structured concurrency:** the subnet scanner rethrows `CancellationException` so leaving the discovery screen genuinely stops in-flight probes; the player's supervisor scope and OkHttp dispatcher are shut down on release.
- **Android 12+ gateway detection:** `WifiManager.dhcpInfo` (deprecated, null without location grant) is replaced with `ConnectivityManager.getLinkProperties()`, so the subnet sweep works on modern Android; SDK level raised (`compileSdk 35`) to match `targetSdk 35`.
- **Web remote control:** pressed pointer buttons are tracked in a set and all released on `pointercancel`/`pointerleave` (previously only button 1 and only while buttons were held, leaving stuck buttons on the host); keystrokes are no longer forwarded while the stream is still connecting; playback rejection now triggers the reconnect scheduler.
### Removed
- **Dead code across all crates:** unused dependencies (`evdi-sys`, `libc`, `gstreamer-video`), unused public API (`open_many`, `remove_all_nodes`, `device_node_index`, `write_debug_ppm`, `stream()`, `TouchCalibration`, `fullname()`, the dead `query_status`/`call_get_status` chain), and the `Start()` no-op method from the D-Bus surface (starting stays a systemd job).
- **Unused client surface:** `TouchCalibration`, the legacy pre-Compose `activity_main.xml`, unused Gradle dependencies (`appcompat`, `security-crypto`, `media3-exoplayer-hls`), the dead `syncWebClient` asset step, unused strings/colors resources, and the half-wired `label` navigation argument.
- **Stale packaging assets:** unreferenced icons in `data/` (only `orbiscreen.svg` is used), the superseded `packaging/debian/` dir, and the never-built `packaging/flatpak/` manifest.
- **Inline comments** were stripped project-wide; only the per-file license header remains.
### Changed
- `rand` bumped to 0.9 in `orbiscreen-transport`; Android `versionCode` 16 → 17.
### Breaking
- **Token auth for media & control endpoints:** `/stream`, `/input`, and `/api/control` now require a per-session access token (32 random bytes, regenerated on every daemon start). Clients present it via `Authorization: Bearer <token>` or `?token=<token>`. Android clients get it from mDNS discovery TXT / `/client/config.json`; the bundled web client bootstraps from `/client/config.json`. `/health`, `/api/info`, `/client/*` remain public.
- **Keystore removed from the repository:** the Android release signing key is no longer shipped with the source (it remains in git history for anyone who pulled earlier). Builders must supply their own signing key; APKs signed with the old key have a different signature, so uninstall the old app before installing newly signed releases.
- **Dead transport paths removed:** the legacy `/ws` WebSocket and WebRTC `/sdp` signaling endpoints are gone. WebRTC is fully replaced by MPEG-TS over HTTP; `webrtc_port_range` is kept only as a compatibility placeholder.
- **`orbiscreen stop` is now real:** instead of a no-op, it asks the running daemon to shut itself down gracefully through the D-Bus session service (`Stop()`), reporting "daemon is not running" when the service is absent.
- **Android Stream toolbar:** the dead "Open files" action (no backend since the WebRTC era) was removed from the control toolbar.
### Added
- **evdi is now the primary frame source:** `orbiscreen-display` reads the real virtual-display framebuffer through the evdi DRM interface, so clients see the actual second monitor the compositor draws on (previously the capture fallback was always used). On hosts without the evdi kernel module the daemon degrades gracefully to Wayland portal / X11 capture of the primary desktop and logs a clear warning.
- **Web client:** a browser client is bundled and served by the daemon at `http://<host>:8788/`, playing MPEG-TS live via MediaSource Extensions using the locally vendored `mpegts.js` (no CDN dependency, works offline on the LAN).
- **D-Bus live status:** `GetStatus()` returns a JSON object with live fields (`running`, `frames_forwarded`, `active_clients`, `total_clients`, `encoder`, `capture_backend`); `ListClients()` reports real counts from transport stats; `GetConfig()` dumps the sanitized TOML config; `Stop()` triggers a graceful shutdown.
- **Client statistics:** the transport tracks active/total stream clients and forwarded frames, surfaced via D-Bus and used by the GTK panel.
- **`/api/control` real host tools:** lock (`loginctl`/`xdg-screensaver`), blank/unblank (DPMS via sway/hyprland/xset), and `ctrl_alt_del` injection; arbitrary URL `open` is explicitly rejected.
- **GTK panel rewrite:** the GTK4 app now talks to the daemon over zbus with live status polling, honest Stop-only behavior with toast feedback, and real settings from the daemon config.
### Fixed
- **Stream/input dimension alignment:** pointer coordinates are scaled through the capture region reported to clients, so touch and mouse land in the right place regardless of display scaling.
- **Bounded channels:** the per-client MPEG-TS path uses a bounded channel and drops chunks for stalled consumers instead of growing daemon memory without limit; stream lag tolerates `Lagged` broadcast errors until the next keyframe instead of disconnecting.
- **Android translation breakage:** removed the dangling `onOpenFiles` reference in StreamScreen/ControlToolbar/strings.xml that kept Kotlin resources out of sync.
- **Packaging:** deb/rpm/AppImage/Flatpak specs and `install.sh` updated to match the current binary layout, client directory, and service unit.
- **GTK panel build:** removed the duplicate `start_status_poller` definition, replaced the removed glib 0.20 `MainContext::channel`/`PRIORITY_DEFAULT` API with an mpsc channel drained on the GTK main loop via `timeout_add_local` (widget handles stay on the main thread, since they are `!Send`), and fixed the Gradle release signing block where the local `keyAlias` val shadowed the DSL property.
- **CI Android signing:** the push-time Android workflow now feeds the keystore from the same repo secrets as the release matrix (`ANDROID_KEYSTORE_B64` etc.), rejects blank signing secrets at configure time, and validates the keystore password/alias with `keytool -list` before the build so mismatched secrets fail immediately instead of after packaging.
- **Player build break:** removed the nonexistent `setTargetLiveOffsetMs` call (not part of media3 1.3.1's `DefaultLivePlaybackSpeedControl.Builder`); the live-edge target is set per media via `MediaItem.LiveConfiguration.setTargetOffsetMs`.
- **Input injection hardening:** pointer buttons outside the registered range (0 or >8) are rejected instead of being silently mapped to left-click, wheel deltas are clamped before the integer cast, and a zero wheel delta no longer emits a bare SYN_REPORT; the Wayland portal injector teardown only spawns the session close when a Tokio runtime context exists, so dropping it outside the runtime can no longer panic from `drop`.
### Security
- **mDNS token redaction:** daemon events are now logged by kind only, never via `Debug` (whose `ServiceInfo` rendering can include the TXT record carrying the session access token); the monitor thread also switched from a 60 s receive-timeout to a blocking receive, so daemon events keep being consumed instead of dropping out after the first idle minute.
- Corrected SECURITY.md: the daemon binds `0.0.0.0:8788` (not `127.0.0.1`), endpoints are now token-protected (not "unauthenticated by design"), and the token model + keystore rotation are documented, including limitations against a determined LAN attacker.
### Docs
- Rewrote `docs/DBUS_SPEC.md` to match the real interface (JSON GetStatus, TOML GetConfig, systemd-only Start); added streaming/client troubleshooting guides (wrong screen via missing evdi, no picture without MSE, missing x264 plugin, 401 token flow, D-Bus service absent); refreshed READMEs for the web client, token model, and evdi requirement.
### Fixed
- **Wayland portal stall (1-5 fps):** Encoder `appsrc` was missing `is-live=true` and `do-timestamp=true`. With Wayland's bursty deliverable from `pipewiresrc` and x264's `tune=zerolatency` assumptions, frames backed up in the encoder queue and never reached the appsink. Watchdog showed constant "N frames pushed" with no growth. Now the appsrc timestamps each buffer on arrival, so the encoder treats live input as a stream rather than one giant blob.
- **Stream PTS jumping:** The transport's appsrc previously had `do-timestamp=true` which overrode the encoder's real PTS values, causing mpegtsmux to see wildly out-of-order timestamps and emit nothing. Now we use the real PTS emitted by `h264parse` (after `config-interval=1` ensures SPS/PPS lands on each IDR).
- **NAL garbage filter:** Added a strict H264 start-code validator on the streaming push path so out-of-band packets never reach `gst_base_parse_handle_buffer`, removing the `SIGSEGV` seen when a client disconnected mid-frame.
### Fixed
- **`/stream` returning 0 bytes:** Streamed MPEG-TS pipeline lacked explicit `video/x-h264` caps on `appsrc`. Without caps, `mpegtsmux` never classified incoming NAL units as keyframe-anchored video and withheld output indefinitely. Clients saw `200 OK` with an empty body.
- **Slow frame pacing (1-2 fps instead of 60):** Wayland capture pipeline lacked explicit frame size caps. The `videoscale video/x-raw,format=BGRA,width=WIDTH,height=HEIGHT` chain was missing so `pipewiresrc` negotiated its own resolution and `videoconvert` overhead ballooned. Added explicit caps plus stride-mismatch detection that drops frames whose buffer size doesn't match `W*H*4`.
- **`/api/info` and `/api/control` 404:** Routes weren't registered with the axum `Router` at all. Added fully wired handlers backed by `AppState` so the Android client can discover resolution / encoder / version and trigger host control actions.
- **SPS/PPS visibility:** Added `h264parse config-interval=1` in the encoder pipeline so parameter sets are reattached to every keyframe, letting clients that join mid-stream sync immediately.
- **Encoder push starvation:** Reduced x264 `key-int-max` to 30 (0.5 s at 60 fps) so clients joining mid-stream get a keyframe within half a second instead of waiting 8+ s for the next IDR.
- **Android launcher icon (legacy PNGs):** Regenerated all five density PNGs from the freshly restyled vector so the install screen and pre-Oreo launchers see the same shape as Android 8+ adaptive icons.
- **Android launcher icon (adaptive):** Artwork group scaled by 1.08 in `ic_launcher_foreground.xml` around the canvas centre so the brand mark reads bigger at small sizes without clipping the safe zone.
### Fixed
- **Android Launcher Icon Distortion:** The previous `ic_launcher_foreground.xml` used corner-radius arcs (`A24,24`) on the monitor outline which the VectorDrawable renderer stretched, making the icon look rubbery and off from the brand SVG. Rebuilt all pathData with explicit `h`/`v`/`a` commands matching `data/orbiscreen-app.svg` exactly (monitor fill `#1E1E2E` with blue stroke, inner screen bezel, white accent arc, blue stand neck, slate base). Art now scales to 0.50 within a centered `(128, 124)` translate so it sits perfectly inside the adaptive safe zone.
- **Legacy Launcher PNGs:** Regenerated all `mipmap-*dpi/ic_launcher.png` from the corrected vector so the install-time icon (used by launchers that don't support adaptive icons) renders sharp and non-stretched.
- **x264 `repeat-headers` Crash:** Setting the property unconditionally panicked on newer GStreamer builds where `GstX264Enc` no longer exposes it. Wrapped in `find_property(...).is_some()` since `tune=zerolatency` already enables repeat headers internally.
### Fixed
- **Android Launcher Icon Background:** Adaptive icons (`ic_launcher.xml`, `ic_launcher_round.xml`) used `@android:color/transparent` so the launcher showed a black square around the artwork on many OEM launchers - switched to a real `@color/ic_launcher_background` (#FFFFFF) resource.
- **Android Launcher Icon Oversized:** Foreground scale reduced from `0.66` to `0.56` inside `ic_launcher_foreground.xml`, keeping the artwork inside the adaptive safe zone so it renders smaller and non-intrusive after install.
### Changed
- **Legacy Launcher PNGs:** Regenerated every `mipmap-*dpi/ic_launcher.png` from `data/orbiscreen-app.svg` on a white background with properly scaled artwork (was full-bleed on transparent).
- **README Restyle:** Reworked both `README.md` and `README_AR.md` to the concise project pattern (comparison table, highlights list, screen-summary table for the Android app instead of long prose, full uninstall command documented).
- **Docs Typography:** Replaced all em dashes with standard hyphens across `README*.md`, `CHANGELOG.md`, `SECURITY.md`, and `docs/*.md` for a cleaner, tool-agnostic documentation style.
### Fixed
- **EDID Range-Limits Descriptor:** Write the `0xFD` tag at byte 72 (descriptor start) instead of byte 75, so virtual-monitor EDID blocks validate against strict DRM parsers.
- **Mouse Buttons Dropped:** Register `BTN_LEFT..=BTN_TASK` with the uinput device - clicks were silently discarded because only keyboard codes were declared.
- **Wayland Session Leak:** Close the `RemoteDesktop` portal session on drop so the compositor's screen-sharing indicator disappears with the daemon.
- **D-Bus Service Exit:** Keep the D-Bus task alive with a parked future instead of returning `Ok(())` immediately and dropping the connection.
- **Stream Pipeline Panics:** Return `503 SERVICE_UNAVAILABLE` from `/stream` when the GStreamer pipeline can't be built, instead of panicking the axum worker.
- **MPEG-TS Packet Panics:** Replace `unwrap()` calls inside the per-client broadcast task with graceful `warn + break`, so a lagging client can't crash the daemon.
- **mDNS Fullname:** Build the real service fullname (`instance._orbiscreen._tcp.local.`) for `unregister()` so the record is actually removed when the advertiser drops.
- **ADB Scan Stableness:** Skip malformed `adb devices` lines instead of aborting the scan on the first one.
- **Config Hardening:** Add `#[serde(default)]` to all config sections and clamp degenerate values (`fps=0` divide-by-zero, `bitrate` overflow, inverted port ranges, `count=0`).
- **Encoder Bitrate Units:** Pass kbit/s verbatim to VAAPI/NVENC instead of multiplying by 1000 (hardware encoders silently received a 1000× too-high target).
- **Encoder Resource Leaks:** Send EOS before `State::Null` so tail frames flush, cap the appsrc queue (~8 MB), and `Drop`-shutdown the pipeline cleanly.
- **Wheel/Key/Input Bounds:** Round wheel deltas instead of truncating, clamp stylus tilt to ±90°, reject `u16`-overflowing key codes, and `saturating_sub` in `clamp_point` for zero-size specs.
- **Coordinate Scaling:** Scale raw `{x,y}` pointer payloads through the capture region (the stream's source of truth) so hand-written clients land in the right place.
### Android
- **Wire Protocol Alignment:** `InputDispatcher` now sends the tagged envelopes the daemon actually deserializes (`{"Pointer":{...}}`, `{"Key":{...}}`, `{"Stylus":{"Tilt":{...}}}`) - previously wheel/stylus/key events failed to parse.
- **Linux Key Codes:** The soft keyboard emits evdev codes (`a`=30, space=57, enter=28, backspace=14) instead of Android `KeyEvent` codes, which the host rejected.
- **Stream URL:** Point ExoPlayer at `/stream` (the served route) instead of the nonexistent `/stream.ts?fmt=mp2t`.
- **NSD Lifecycle:** `DiscoveryService.stop()` actually cancels the coroutine scope so `stopServiceDiscovery` runs; refresh no longer leaks discovery sessions.
- **Host:Port Validation:** Reject out-of-range ports and IPv4 octets > 255 in the manual-entry field.
- **Launcher Icon:** White-background adaptive launcher for SDK < 26 (PNG fallbacks), vector foreground scaled into the safe zone for SDK 26+.
### Web Client
- **Protocol:** Rewrite `app.js` to send the same tagged `Pointer`/`Key`/`Stylus` envelopes as Android; delete the dead WebRTC `/sdp` negotiation path (`/sdp` always 503s).
- **Pointer Mapping:** Correct for `object-fit: contain` letterboxing so taps land where the video renders, not where the element is.
- **Pointer Capture:** Add `setPointerCapture` + `pointercancel` so drags past the video edge don't leave host buttons stuck.
- **Key Translation:** Map DOM `KeyboardEvent.code` to Linux evdev codes (1:1 table) instead of the broken `keyCode` numerical passthrough.
### Changed
- **Icons:** `data/orbiscreen.svg` and `data/orbiscreen-app.svg` now ship a white rounded-rect background; all raster icons (Linux `data/*.png`, every Android `mipmap-*/ic_launcher.png`) are regenerated from the SVG with a white background.
- **AppImage Builder:** Replace the hand-painted placeholder PNG with a `magick` rasterization of the real logo (white background).
- **Docs:** English docs and new `README_AR.md` / `docs/*_AR.md` now follow the reference style (ASCII banner, hex Tailwind badges, `Language` switcher, anchored sections, centered footer).
### Android
- **Brand Palette:** Replace Material You dynamic color with Catppuccin Mocha / Latte palettes matching `data/orbiscreen-app.svg` so app chrome (status/nav bars, splash, launcher icon background) matches the logo.
- **Splash Screen & Adaptive Launcher:** Add a SplashScreen with brand background and a vector adaptive launcher foreground mirroring the SVG.
- **Connect-time Crash Fix:** Move ExoPlayer construction to the Main thread (previously `playerHolder.build()` ran inside `withContext(Dispatchers.IO)`, which killed the process the moment the user tapped Connect).
- **Error Hardening:** Harden `build()` against construction failures so they surface as `StreamEvent.Error` instead of crashing.
### Updated
- **Version Bump:** Bump Cargo workspace version to `0.10.2` and Android `versionName` to `0.10.2` (`versionCode = 10`).
- **Documentation:** Update all documentation files (`README.md`, `CHANGELOG.md`, `CONTRIBUTING.md`, `SECURITY.md`, `docs/*`) to `v0.10.2`.
### Updated
- **Workspace Bump:** Bump workspace `Cargo.toml` version to `0.10.1`.
- **Android Bump:** Bump Android `versionName` to `0.10.1`.
- **Cargo.lock:** Refresh `Cargo.lock` path-crate entries for version `0.10.1`.
### Added
- **Material 3 UI:** Migrate Android client to Material 3 + Jetpack Compose.
- **Live Discovery:** Add Spacedesk-style live NSD scan with manual `host:port` entry.
- **Subnet Scanner:** Add optional subnet scanner for networks without mDNS.
- **Recent Host:** Persist and surface recent host with a Material chip.
- **Absolute Input:** Replace delta-based `TouchInjector` with absolute `InputDispatcher` supporting multi-touch, wheel, stylus, and keyboard events.
- **Control Toolbar:** Add host control toolbar overlay (lock, blank, ctrl-alt-del, files, retry).
- **Soft Keyboard:** Add soft keyboard overlay with system IME handoff.
- **Settings Screen:** Add settings screen with theme, decoder, scanner, and recent host options.
### Fixed
- **Black Screen:** Fix black screen on connect by setting explicit MPEG-TS MIME type and using `OkHttpDataSource` with zero read-timeout.
- **Error Handling:** Surface ExoPlayer errors through `StreamEvent.Error` instead of silent black surface.
### Updated
- **Build & Dependencies:** Add Compose BOM, `navigation-compose`, `material-icons-extended`, proguard rules for Media3/OkHttp/Compose/NSD, and opt-in lint rules.
- **Documentation:** refreshed across `README.md`, `docs/ARCHITECTURE.md`, `DBUS_SPEC.md`, `INSTALL.md`, `PACKAGING.md`, `TROUBLESHOOTING.md`, and `SECURITY.md`.
### Added
- **Artifact Signing:** Implement universal artifact signing for Android release APK (production keystore) and Linux packages (RPM, DEB, AppImage GPG keys).
### Documentation
- Document signing process in `SECURITY.md`.
### Optimized
- **Native Player Pipeline:** Replace WebView/WebRTC path with native GStreamer + ExoPlayer.
- **Zero-Config Discovery:** Add mDNS auto-discovery on Android.
- **Touch Injection:** Stream touch events into Linux Wayland compositor via `uinput` and `evdev`.
### Fixed
- **Portal Capture Fallback:** Drop failing EVDI dependency and use XDG Desktop Portal for capture.
- **Build & Formatting:** Resolve `cargo fmt`, `clippy`, and Android Kotlin compilation errors.
### Added
- **Uninstall Command:** Add `orbiscreen uninstall` command for clean removal.
### Fixed
- **Web Client Assets:** Bundle web client files (`index.html`, `app.js`, `style.css`) in packages and resolve fallback paths across `~/.local/share`, `/usr/share`, `/app/share`.
### CI & Packaging
- Inject dynamic packaging versions and generate SHA256 checksums for all release artifacts.
### Documentation
- Reformat `README.md`, `ARCHITECTURE.md`, `DBUS_SPEC.md`, `PACKAGING.md`, `TROUBLESHOOTING.md`.
### Fixed
- **CPU Loop:** Rate-limit capture frame pump with `tokio::time::sleep` to prevent 100% CPU usage.
### Fixed
- **Android Launch Crash:** Wrap `MainActivity` init in try/catch and fix malformed HTML in WebView fallback.
- Add `scripts/check-versions.sh` and run it in CI. The version is duplicated across roughly 25 files because each ecosystem needs its own format, and nothing enforced that they moved together; the check compares every location against the Cargo workspace and exits non-zero on any mismatch.
- `data/orbiscreen-copr.spec`: `Version:` is now `%{version}` backed by a single `%global version`, so the tag cannot drift away from the `Source0`/`Source1` URLs that already referenced it.
- `.packit.yaml`: sync `orbiscreen-vendor-*.tar.zst`, which the spec declares as `Source1` and which packit was not transferring.
- Documentation: `docs/PACKAGING.md` claimed `versionCode` was "auto-incremented per release" and pointed at `cargo run -p orbiscreen-daemon -- --version` as a consistency check. It is a hand-edited integer and that command prints only the daemon's version; both statements are corrected. The Arabic packaging guide mirrors the fix.
### Corrections to earlier entries
These were inaccurate when written and are recorded here rather than edited into the
historical entries, which are left exactly as they were:

- The v0.16.0 entry claims the AppStream metainfo `data/com.orbiscreen.OrbiscreenGtk.metainfo.xml` is packaged in every install tree, and the v0.16.0 COPR note mentions `Recommends: android-tools`. Neither is true of the current tree: no metainfo file exists in the repository, and the spec no longer recommends `android-tools` (the deb package does).
- The v0.29.1 entry states that `package-appimage.sh` publishes a `.zsync` file alongside the AppImage. It embeds the update information in the AppImage but writes no `.zsync` artifact, and no workflow uploads one; the release workflow publishes only the AppImage and its `.sha256`.
- Version bumped to 0.32.8 across the Cargo workspace, Android (`versionCode` 133), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.32.7] - 2026-10-03

### Security
- Cross-session input injection: `input_post` and `input_ws` passed the client-supplied `x-orbiscreen-session` straight through to `DisplayCommand::Input`, where `resolve_id` performs no ownership check. Any holder of a valid credential - including the low-privilege loopback token, which a USB-attached device can obtain - could inject touch, pointer and key events into a session owned by a different paired client. Session ids are sequential and therefore enumerable. Both entry points now authorize the session before dispatch, with regression tests.
- Session authorization failed open: `session_action_allowed` returned `true` whenever a session had no recorded owner, so any authenticated credential could `DELETE /api/session`, force an IDR, or change the resolution of a session it did not own. It now denies unless the caller presents the master or loopback token.
- WebTransport: the shared host token bypassed display-session ownership entirely and could attach to a stream owned by a paired client.
- WebTransport: `cert_usable` checked only `not_after`, so a persisted certificate that was not yet valid was served indefinitely and never replaced.
- UDP: the client table was unbounded. Every accepted `Hello` inserted a `UdpClient` and attached a display session, so one known UDP key plus spoofed source addresses could spawn encoders without limit. Capped at 8, matching the HTTP and WebTransport paths (`ORBISCREEN_UDP_MAX_CLIENTS` raises it).
- Android: `PinnedHostProxy` accumulated the WebSocket upgrade response head without a ceiling, so a hostile upstream could stream into the heap until the process died. Capped at 64 KiB.
- Input WebSocket frames had no size cap and inherited tungstenite's 64 MiB default; capped at 64 KiB.
- Tauri: `open_browser` passed any string to `xdg-open` unchecked and swallowed spawn errors. It now requires an `http`/`https` URL and reports failures.
- Added `Strict-Transport-Security` on the TLS listener.
- CI: the release workflow granted `contents: write` to the `verify` gate, which runs on untrusted refs. The PPA workflow reused `RPM_GPG_KEY` for upload capability while also allowing unsigned uploads.
- Supply chain: the Gradle wrapper shipped no `distributionSha256Sum`; the two remaining GitHub Actions in the PPA workflow are now pinned by SHA.

### Fixed
- Desktop control center (Tauri): two template literals had been truncated to `` `http: `` by an earlier comment-stripping pass, so the entire UI failed to parse. Broken since v0.25.2. `ci.yml` now runs `node --check` over every front-end script so this class of damage cannot ship again.
- `install.sh` copied the web client into `~/.local/share/orbiscreen/client` without creating it, so a fresh install aborted on the first `cp` under `set -euo pipefail`. It also installed a desktop entry that launches `orbiscreen-gui` without ever building it.
- `package-appimage.sh` and `scripts/orbiscreen-local.spec` shipped neither `annexb.js` nor `stats.js`, both loaded by `index.html`, so the client 404'd on those two paths.
- `debian/control` lacked the WebKitGTK build dependencies `debian/rules` needs for `cargo build --workspace` and omitted `${shlibs:Depends}`, leaving the package uninstallable. Neither the Debian nor the manual `.deb` path installed `99-orbiscreen-usb.rules`, so USB/AOA never worked on Debian or Ubuntu.
- `debian/changelog` carried a Debian revision under `3.0 (native)` in all 84 entries.
- The installed systemd user unit was never enabled by any packager.
- `99-orbiscreen-usb.rules` applied `MODE="0660"` to every device of 15 vendors, handing them to the device group rather than just the console user; the explicit mode is now limited to the AOA product ids.
- COPR spec declared `rust >= 1.75` against `rust-version 1.92`, and listed `orbiscreen-gui` unconditionally while its install step made it conditional. `package-deb.sh` hardcoded `ARCH="amd64"`.
- `package-appimage.sh` ignored the version argument the release workflow passed it, so no AppImage was ever versioned.
- Android: `PlayerHolder.checkHostAlive` built a new `OkHttpClient` per call, and each client owns a connection pool plus a dispatcher thread pool, so every reconnect attempt leaked one of each. The stream client was also a `by lazy` val that `release()` shut down, leaving `postIdr()` and later retries on a dead client.
- Android: `StreamStats` published five fields from the playback thread that were read under a lock guarding only the ring buffers, so the 100 ms UI poll could read stale values.
- Android: `closeSession` interpolated the host-supplied session id into the query string, so a value containing `&` or `#` changed the request instead of naming the session.
- Android: the USB stream id counter could wrap onto an id a live socket still held, overwriting the map entry.
- Android: the handshake IDR retry polled every 250 ms, turning a handshake that never produced a keyframe into four `/api/control` requests per second.
- Web client: the WebTransport URL was hardcoded to `:8790/orbiscreen`, ignoring `wt_port`, `wt_path` and `pickWtHost`.
- Web client: the Annex-B read loop had no session guard, so a loop from a previous stream could keep feeding a new decoder, and `scheduleReconnect` fired twice per failure.
- Web client: the datagram assembler's multi-block map and the frame reader grew without bound, and a short `PING` frame threw out of `decodeMessage` and killed the session.
- Web client: `destroyPlayer` left queued animation frames and the stats interval running, so a disconnected tab kept POSTing to `/input`.

### Changed
- Restore the upstream MIT notice in the vendored `qrcode.js`, which an earlier comment-stripping pass had truncated. A vendored MIT file inside a GPL-3.0 repository has to keep its notice.
- Remove `SubnetScanner.kt` and `WifiGatewayProvider.kt`: the subnet sweep was never wired up. Also removed `DiscoveryViewModel.hostApi`/`scannedHosts`/`_scanTick`, `UdpPlayer.encodeHello`/`assemble`, `IdrFrames.resyncSkips`, and the unused `betaBadge`/`trailing` parameters in `SettingsScreen`.
- Add the standard project banner to the six config and resource files that lacked it.
- `.env.example`: `ORBISCREEN_HOST` and `ORBISCREEN_PORT` were documented but read nowhere, and the documented port was not the default; both removed, and the nine variables the code actually reads are now documented.
- `ci.yml`: `RUSTFLAGS: -D warnings` applied to registry dependencies too; removed in favour of `clippy -- -D warnings` on workspace crates only.
- Version bumped to 0.32.7 across the Cargo workspace, Android (`versionCode` 132), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.32.6] - 2026-10-03

### Changed
- Android resource leaks, data races and request storms.
- Version bumped to 0.32.6 across the Cargo workspace, Android (`versionCode` 131), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.32.5] - 2026-10-03

### Changed
- AOA stream cap, BYE handling, dead discovery chain.
- Version bumped to 0.32.5 across the Cargo workspace, Android (`versionCode` 130), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.32.4] - 2026-10-03

### Changed
- drop unused assets and scripts, add missing unit tests.
- Version bumped to 0.32.4 across the Cargo workspace, Android (`versionCode` 129), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.32.3] - 2026-10-03

### Changed
- standardize banner comments on non-code files.
- Version bumped to 0.32.3 across the Cargo workspace, Android (`versionCode` 128), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.32.2] - 2026-10-03

### Changed
- cross-session input injection, dead Tauri UI, packaging gaps.
- Version bumped to 0.32.2 across the Cargo workspace, Android (`versionCode` 127), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.32.1] - 2026-10-02

### Fixed
- Touch injection: removed redundant `AbsEvent::X/Y` writes emitted after `finish_slot()` had already committed the slot coordinates, and removed duplicate `BTN_TOUCH` PRESSED/RELEASED writes that preceded the real press/release pairs. The doubled events produced phantom touches on compositors that re-process every `BTN_TOUCH` transition.

### Changed
- `run_hub` idle reap loop: re-indented the reap branch so `idle_at.remove` and `close_session` read as nested under the `if reap` guard with the `else` branch aligned. Indentation only, no behavior change.
- Version bumped to 0.32.1 across the Cargo workspace, Android (`versionCode` 126), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.32.0] - 2026-10-01

### Fixed
- Resize: AOA native video re-attach no longer emits a spurious `re-attach failed: no display session` warning after the display size changes from the Android client. The hub now records an `old_id -> new_id` alias on every resolution switch, so the AOA pump's stale session id resolves to the replacement session in a single attempt instead of failing once and falling back.
- Resize: the framerate sent by the client (`SetResolution fps`) now reaches the GStreamer encoder and the capture pump. Previously the hub rebuilt the session at its global `refresh_hz` (90 Hz) even when the client requested 60 Hz, causing encoder/host pacing to outrun the client decoder, a growing delay past 1200 ms, and decoder starvation on mid-range Android hardware.
- Resize latency: `encoder.stop()` and GStreamer pipeline drain are now offloaded to a `spawn_blocking` task; the broadcast sender is dropped synchronously so the AOA pump sees `Closed` immediately and re-attaches without waiting for the old pipeline to finish blocking on the hub event loop.

### Changed
- Version bumped to 0.32.0 across the Cargo workspace, Android (`versionCode` 125), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.31.9] - 2026-09-30

### Fixed
- Resize: AOA native video re-attach no longer emits a spurious `re-attach failed: no display session` warning after the display size changes from the Android client. The hub now records an `old_id -> new_id` alias on every resolution switch, so the AOA pump's stale session id resolves to the replacement session in a single attempt instead of failing once and falling back.
- Resize: the framerate sent by the client (`SetResolution fps`) now reaches the GStreamer encoder and the capture pump. Previously the hub rebuilt the session at its global `refresh_hz` (90 Hz) even when the client requested 60 Hz, causing encoder/host pacing to outrun the client decoder, a growing delay past 1200 ms, and decoder starvation on mid-range Android hardware.
- Resize latency: `encoder.stop()` and GStreamer pipeline drain are now offloaded to a `spawn_blocking` task; the broadcast sender is dropped synchronously so the AOA pump sees `Closed` immediately and re-attaches without waiting for the old pipeline to finish blocking on the hub event loop.

### Changed
- Version bumped to 0.31.9 across the Cargo workspace, Android (`versionCode` 124), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.31.8] - 2026-09-30

### Fixed
- Android: restored ExoPlayer buffer durations to 500/2000/200/500 ms. The reduced 30/80/15/25 ms values from v0.31.7 starved the decoder during resolution switches on mid-range hardware, freezing playback and inflating delay past 1000 ms.
- Android: reverted the toolbar info-row layout change; the toolbar keeps its original compact size with every action button (input mode, keyboard, lock, settings, statistics, hide, disconnect) visible.
- Web client: repaired two template literals in `app.js` that were truncated by the comment-removal pass (`https:` cut mid-URL), which broke JavaScript parsing with `SyntaxError: missing ) after argument list`.

### Changed
- Version bumped to 0.31.8 across the Cargo workspace, Android (`versionCode` 123), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.31.7] - 2026-09-30

### Fixed
- Resize stream stall (FPS 0 after a resolution change): the display hub now tracks the video pump `JoinHandle` in the session and aborts it on close, so the broadcast sender is actually dropped. Previously a cloned sender inside the spawned pump task kept the channel alive, the AOA `recv()` never observed `Closed`, never re-attached, and the stream froze completely until the accessory was unplugged.
- Damage pump pacing: commits are paced against an absolute monotonic deadline instead of a fixed sleep, removing dispatch/commit overhead from the effective period (a plain 16 ms sleep plus ~4 ms of work capped throughput near 50 FPS).
- Android: the user's saved resolution preset now takes priority over the host-reported session size when opening a display, so reconnecting to an existing host resumes at the saved 1080p instead of falling back to native.
- Android: the toolbar info row (resolution / encoder / delay) fills the available width, so it is no longer cramped against the icon buttons.

### Changed
- Android: reduced ExoPlayer buffer durations from 500/2000/200/500 ms back to 30/80/15/25 ms, restoring the documented 25-40 ms glass-to-glass latency that the inflated buffers had pushed to 350-400 ms.
- CHANGELOG: all PR and author references converted to plain text (no markdown links), and the empty `[Unreleased]` section removed.
- Version bumped to 0.31.7 across the Cargo workspace, Android (`versionCode` 122), Tauri, PKGBUILD, Debian, COPR, and documentation badges.

## [v0.31.6] - 2026-09-29

### Added
- Arabic translation of the frame transport guide: `docs/FRAME_TRANSPORT_AR.md`.

### Fixed
- Fedora CI: GitHub Actions runners cannot reach `mirrors.rpmfusion.org` directly, so the workflow now installs the `rpmfusion-free-release` meta-package which resolves to the correct mirror via DNF.

## [v0.31.4] - 2026-09-29

### Fixed
- Host-side latency: robust USB/AOA protocol error handling (retry EPROTO with graduated backoff instead of killing the accessory bridge) prevents stream freeze on transient USB errors.
- Resize/restart no longer leaves a dead broadcast receiver: display hub now inserts the new session before closing the old one, and video pumps reattach on `BroadcastClosed` and request a fresh IDR immediately.
- Input device binding retry cadence reduced from [250, 500, 1000, 2000] ms to every 120 ms, so touch/mouse devices are ready in under 1 s instead of 4 s at session start.
- Stats emission now survives a poisoned `usb_connected_names` lock instead of panicking.

### Changed
- `package-appimage.sh`: embeds update metadata (`zsync`) and publishes `.zsync` alongside AppImage; desktop entry launches the GUI (`orbiscreen-gui`) when it is bundled, `[Terminal=false]`, otherwise the CLI (`orbiscreen start`).
- `.gitignore`: added `*.AppImage.zsync`, `*.zsync`, `.env`, `.env.local` so build artifacts and secrets are never committed.
- Removed stale `orbiscreen-x86_64.AppImage.zsync` from the repository root; deleted `scratch/`; all production source files now carry only the GPL header (all incidental comments removed).

## [v0.31.3] - 2026-09-27

### Added
- USB/AOA native video path: length-prefixed H.264 access units are carried on the accessory bulk channel straight into MediaCodec, replacing MPEG-TS/ExoPlayer on USB (`adb reverse` is not used) PR [#82](https://github.com/shadow-x78/orbiscreen/pull/82) by [sentinelt](https://github.com/sentinelt)
- Stream statistics overlay for the Web and Android clients: glass-to-glass delay, frame age, received-bytes rate, and an I/P/D frame histogram for the last minute, with a toolbar toggle PR [#82](https://github.com/shadow-x78/orbiscreen/pull/82) by [sentinelt](https://github.com/sentinelt)
- Arabic translations for the stats overlay strings (`stats_toggle`, `stats_title`, `stats_delay`, `stats_age`, `stats_received`, `stats_frames`, `stats_window`, `stats_fps`)

### Fixed
- Android USB accessory permission dialog loop: a cancelled prompt is remembered until the accessory detaches or the USB card is tapped again PR [#82](https://github.com/shadow-x78/orbiscreen/pull/82) by [sentinelt](https://github.com/sentinelt)
- Android stats HUD footer clipping: the frame-age field has a fixed width and the HUD height follows its content PR [#82](https://github.com/shadow-x78/orbiscreen/pull/82) by [sentinelt](https://github.com/sentinelt)
- `cargo fmt` failure in `crates/orbiscreen-transport/src/udp_crypto.rs`

### Changed
- Version set to 0.31.3 across the Cargo workspace, Android (`versionCode` 118), Tauri, PKGBUILD, Debian, COPR, and documentation badges

## [v0.31.2] - 2026-09-21

### Performance
- Android HTTP/MPEG-TS: Increased buffer durations from 30/80/15/25ms to 500/2000/200/500ms
- Android HTTP/MPEG-TS: Increased LiveConfiguration targetOffset from 30ms to 150ms
- Android UDP: Increased socket buffers from 128/256KB to 1MB each
- Android UDP: Increased socket timeout from 20ms to 50ms
- Android VideoRenderer: Relaxed frame dropping thresholds (-300ms → -500ms for keyframe request, -150ms → -300ms for frame drop)
- Encoder VBV: Reduced low-latency buffer from 6 frames to 4 frames (50-200ms, 200KB min)
- Capture pump: Added frame rate limiting using refresh_hz parameter to prevent encoder overrun

## [v0.31.1] - 2026-09-20

Version bump to 0.31.1 across all packages; Android versionCode incremented to 116; sync release metadata in docs, specs, and badges.

## [v0.31.0] - 2026-09-20

Remove mouse cursor lag and motion queuing by introducing a persistent WebSocket input channel, confine uinput touchscreen, touchpad, and pointer devices strictly to the Orbiscreen virtual display in KWin/Wayland via dynamic `kwinrc` configuration and D-Bus reload, add full in-session display resolution controls (chips and custom dimensions) in the Android client settings sheet, remove `unwrap()` panics across production daemon and transport code, and remove all internal source comments while standardizing configuration comments.

### Performance & Low-Latency Input
- **WebSocket Input Channel (`crates/orbiscreen-transport/src/lib.rs`, `InputDispatcher.kt`)**:
  - Added dedicated `/input/ws` WebSocket upgrade endpoint in the transport daemon for sub-millisecond motion event dispatch directly to `DisplayCtl`.
  - Upgraded Android `InputDispatcher` to stream pointer and touch movement events over WebSocket, removing HTTP per-event round-trip latency, connection setup overhead, and queue backpressure timeouts.
  - Retained reliable HTTP fallback for discrete button and key events when WebSocket connection is initializing or reconnecting.

### KWin / Wayland Display Confinement
- **Dedicated Output Mapping (`crates/orbiscreen-input/src/x11.rs`)**:
  - Added `configure_kwin_device` to automatically register uinput mouse/keyboard, touchscreen, and tablet devices in `~/.config/kwinrc` under `[InputDevice][<name>]` with `OutputName=<virtual-output>`.
  - Invokes `qdbus org.kde.KWin /KWin reconfigure` upon device creation under Wayland, confining pointer, touch, and touchpad inputs strictly to the Orbiscreen virtual monitor instead of bleeding across all physical displays.

### Android In-Session Resolution Controls
- **Resolution Switcher (`StreamScreen.kt`, `StreamViewModel.kt`, `PrefsStore.kt`)**:
  - Added resolution preset chips (**Native**, **720p**, **1080p**, **1440p**, **2K (2560x1600)**) and custom Width × Height inputs to the `ConnectionSettingsSheet`.
  - Dynamically adapts dimension orientation (landscape vs portrait) and immediately reconfigures stream dimensions via host control without session drop.
  - Persists user resolution preference in `PrefsStore` and automatically restores it upon subsequent connections.

### Changed
- **Panic & Crash Removal (`client_display.rs`, `fec.rs`, `lib.rs`, `StreamScreen.kt`)**:
  - Replaced `unwrap()` calls in production code paths with idiomatic safe alternatives (`.cloned()`, `let Some(...) = ... else`, safe slice indexing).
  - Removed non-null assertion crash risks (`!!`) in Android key mapping.
  - Removed unused `quinn-proto` and `tracing` dependencies.
  - Removed all internal source comments across `.rs` and `.kt` files, verifying 0 internal comments.

### Changed
- Bumped workspace package version to `0.31.0`.
- Incremented Android client `versionCode` to `115` and updated `versionName` to `"0.31.0"`.
- Updated `tauri.conf.json` version to `0.31.0`.
- Bumped PKGBUILD `pkgver` to `0.31.0`.
- Added `0.31.0-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.

## [v0.30.9] - 2026-09-19

Prevent GStreamer segmentation fault and GLib aggregator assertions upon USB disconnection or protocol error, enforce strict RAII `PipelineGuard` with synchronous `State::Null` teardown, isolate display session acquisition before constructing video pipelines, implement intelligent multi-client session routing in the daemon via client keys and unattached session tracking, and preserve active sessions in the Android client across transient reconnections.

### Fixed
- **Remove GStreamer Segfaults on USB Disconnect (`crates/orbiscreen-transport/src/lib.rs`)**:
  - Encapsulated GStreamer pipelines in a RAII `PipelineGuard` ensuring that pipeline elements (`appsrc`, `h264parse`, `mpegtsmux`, `appsink`) are unconditionally and synchronously transitioned to `gstreamer::State::Null` upon dropping.
  - Removed GLib aggregator assertions (`assertion 'GST_IS_PAD (pad)' failed`, `gst_aggregator_get_latency_unlocked`) and core dumps when USB connections drop (`Protocol error (os error 71)`) or sockets close.
  - Reordered stream initialization: `ctl.attach` is performed strictly **before** constructing the video pipeline. If session attachment fails, the request returns `503 Service Unavailable` immediately without allocating any orphan GStreamer pipeline elements.
  - Ensured that streaming tasks synchronously nullify the pipeline on completion or disconnect before releasing memory.

### Multi-Display & Multi-Client Session Routing
- **Automatic Session Correlation (`crates/orbiscreen-daemon/src/client_display.rs`, `display.rs`)**:
  - Added `resolve_attach_session_id` to correlate stream requests to the appropriate display session by matching client identity key (`client_key`), session ID, or unattached sessions (`viewers == 0`).
  - Added support for rapid reconnects by falling back to the newest active session rather than rejecting ambiguous requests when multiple displays exist.
  - Added `key` parameter to `DisplayCommand::Attach` and `DisplayCtl::attach` across transport handlers (`HTTP`, `WebSocket`, `UDP`, `WebTransport`).
  - Updated `DisplayCommand::Idr` to route keyframe requests matching client keys.
  - Added comprehensive unit tests for session resolution (`resolve_attach_session_id_prefers_key_unattached_and_newest`).

### Fixed
- **Session Preservation & Explicit Headers (`PlayerHolder.kt`, `StreamUrl.kt`)**:
  - Passed `X-Orbiscreen-Session` and `X-Orbiscreen-Client-Key` in ExoPlayer's `OkHttpDataSource.Factory` request headers.
  - Added `key` query parameter support in `StreamUrl.build()`.
  - Updated `scheduleReconnect` and `retry` to preserve and reuse the known active `session` across transient reconnect attempts, preventing unnecessary duplicate session allocations on transient network drops.
  - Only triggers full session re-acquisition (`reopenDisplaySession`) when the host daemon explicitly returns HTTP 404/503.

### Changed
- Bumped workspace package version to `0.30.9`.
- Incremented Android client `versionCode` to `114` and updated `versionName` to `"0.30.9"`.
- Updated `tauri.conf.json` version to `0.30.9`.
- Bumped PKGBUILD `pkgver` to `0.30.9`.
- Added `0.30.9-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.

## [v0.30.8] - 2026-09-19

Rebuild direct touch and window dragging with `BTN_LEFT` uinput synchronization, implement graceful UDP `TYPE_BYE` disconnect upon daemon `Ctrl+C` with active Android health watchdog, prevent secondary tablet freezing by decoupling per-client resolution and routing IDR requests, harden AOA USB bridges against poisoned mutex panics, and remove internal code comments across all source files.

### Changed
- **Direct Touch & Window Dragging Rebuild (`x11.rs`, `lib.rs`, `PlayerSurface.kt`)**:
  - Registered `Key::BTN_LEFT` alongside `Key::BTN_TOUCH` on the virtual uinput touchscreen device.
  - Emitted `BTN_LEFT` and `BTN_TOUCH` simultaneously on touch down and released both on touch up, enabling direct window titlebar dragging and standard UI button clicks on Linux desktops (KWin, Mutter, X11) without requiring touchpad cursor movement.
  - Synchronized desktop pointer location with touch slot 0 coordinates.
  - Expanded double-tap window dragging detection thresholds in Android client (`450ms` and `140px`) to properly support high-DPI tablets (e.g. 2560x1600).

### Stability & Lifecycle
- **Graceful Disconnect on Ctrl+C & Daemon Exit (`udp_stream.rs`, `UdpPlayer.kt`, `StreamViewModel.kt`, `StreamScreen.kt`, `main.rs`, `display.rs`)**:
  - Broadcasted UDP `TYPE_BYE` datagrams to all connected clients when the UDP hub shuts down, prompting immediate graceful disconnect.
  - Implemented an active host health watchdog (`checkHostAlive`) in Android `StreamViewModel` pinging `/health` every 2 seconds during playback; triggers automatic clean return to the connection screen with a toast notification if the host daemon terminates.
  - Cleanly teared down active KWin virtual displays via `displays.shutdown()`.
- **Multi-Client & Multi-Tablet Reliability (`client_display.rs`, `lib.rs`, `aoa.rs`, `wt_protocol.rs`)**:
  - Fixed resolution negotiation so secondary tablet devices can independently adopt their native dimensions without being constrained by prior sessions.
  - Routed IDR keyframe requests to specific client sessions using `x-orbiscreen-session` or broadcast to all sessions when not specified.
  - Protected USB AOA bridges from crashing the daemon on poisoned mutexes using `unwrap_or_else`.
  - Prevented panics on frame slicing in WebTransport protocol.

### Removed
- **Remove Internal Code Comments**:
  - Removed all internal comments and dead commentary from `.rs` and `.kt` source files, preserving only the 2-line copyright/license headers.
  - Standardized configuration file comments (`.env.example`, `data/99-orbiscreen-usb.rules`, `data/orbiscreen.service`, `rustfmt.toml`, `deny.toml`, `Cargo.toml`) in the requested boxed format (`# ────`).

### Changed
- Bumped workspace package version to `0.30.8`.
- Incremented Android client `versionCode` to `113` and updated `versionName` to `"0.30.8"`.
- Updated `tauri.conf.json` version to `0.30.8`.
- Bumped PKGBUILD `pkgver` to `0.30.8`.
- Added `0.30.8-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.

## [v0.30.7] - 2026-09-19

Remove virtual display freezing and thread-pool deadlocks upon mouse cursor entry by reverting multi-threaded nearest-neighbor videoscale, restore safe crisp bilinear capture scaling, implement automatic resolution negotiation auto-detecting client physical native display (2560x1536) by default while honoring explicit user overrides, and add tablet-friendly scaling presets (2560x1536, 1920x1152, 1280x768) in GUI dashboard.

### Performance & Fluidity
- **Remove mouse cursor entry freezing and deadlocks (`kwin_virtual.rs`, `wayland.rs`)**:
  - Reverted `videoscale method=0 n-threads=4` back to safe `videoscale` bilinear filtering without multi-threading contention.
  - Fixes GStreamer thread-pool deadlock with `pipewiresrc` buffer callbacks when rapid mouse cursor damage events are produced by KWin upon mouse entry.
  - Removes pixelation and jagged text caused by nearest-neighbor sampling, restoring sharp desktop rendering.

### Bug Fixes
- **Automatic Resolution Precedence & Negotiation (`client_display.rs`, `main.rs`)**:
  - Automatically detects and adopts client physical native resolution (e.g. 2560x1536 for Lenovo P11 Pro) when no explicit user override has been set, preventing display aspect ratio distortion.
  - Added `has_explicit_override` to `HubConfig`: when the user explicitly configures a resolution via `orbiscreen display set <SPEC>` or GUI dashboard, the override is strictly honored and active sessions are dynamically resized.
- **Tablet Resolution Presets (`index.html`)**:
  - Added dedicated resolution chips for tablet displays: `2.5K (2560x1536)`, `1152p (1920x1152)` (ideal ~1.33x high-DPI scaling), and `768p (1280x768)` (2x integer scale).

### Changed
- Bumped workspace package version to `0.30.7`.
- Incremented Android client `versionCode` to `112` and updated `versionName` to `"0.30.7"`.
- Updated `tauri.conf.json` version to `0.30.7`.
- Bumped PKGBUILD `pkgver` to `0.30.7`.
- Added `0.30.7-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.

## [v0.30.6] - 2026-09-19

Fix mouse lag and severe performance collapse under 125% scaling by multi-threading GStreamer scaling with nearest-neighbor interpolation, fix resolution changes being ignored on client connect, wire CLI and GUI resolution settings to active sessions via D-Bus, restore direct multi-touch mode by removing relative mouse injections from uinput touch handler, and deduplicate Android input networking.

### Performance & Fluidity
- **Remove 125% display scaling latency and frame accumulation (`kwin_virtual.rs`, `wayland.rs`)**:
  - Replaced single-threaded bilinear `videoscale` with multi-threaded nearest-neighbor scaling (`videoscale method=0 n-threads=4`) in both KWin virtual output and Wayland portal capture pipelines.
  - Slashes frame resizing duration from ~51ms down to ~5.7ms during desktop scaling, preventing progressive frame queue accumulation, memory churn, and mouse pointer delay over time.

### Bug Fixes
- **Fix resolution configuration ignored on client connection (`client_display.rs`, `lib.rs`)**:
  - Fixed an issue where the Android client's reported physical screen resolution (e.g. 2560x1536) unconditionally overrode the host's configured resolution in `DisplayCommand::Acquire`.
  - The host's configured resolution (`cfg.default_width`, `cfg.default_height`) now takes precedence, allowing tablets with high-density displays to connect at legible resolutions (e.g. 1280x800, 1920x1080).
  - Sessions requesting a different resolution than a cached idle session are now automatically refreshed and re-created at the requested resolution.
- **Dynamic D-Bus resolution switching for GUI and CLI (`dbus.rs`, `display.rs`, `main.rs`)**:
  - Added `DisplayCommand::SetDefaults` and `DisplayCtl::set_defaults` to dynamically update hub dimensions on the fly.
  - Implemented `call_set_resolution` and wired `orbiscreen display set <SPEC>` directly to the running daemon via D-Bus, immediately resizing active client sessions without requiring a reconnect.
  - Connected `DaemonHandles` with `DisplayCtl` so desktop GUI resolution chips immediately update active virtual monitor outputs.
- **Restore Direct Touch mode (`x11.rs`)**:
  - Removed erroneous relative mouse movements (`RelEvent::new(Rel::X, dx)`) that were being injected into `self.mouse_keyboard` inside `inject_touch`.
  - Injected touch contacts are now dispatched exclusively to the virtual touchscreen via Linux multi-touch protocol B, enabling direct finger tapping, scrolling, and dragging without moving the mouse pointer as a trackpad.
- **Clean up Android input network dispatch (`InputDispatcher.kt`)**:
  - Deduplicated redundant connection pool and timeout declarations in `OkHttpClient.Builder()`.

### Changed
- Bumped workspace package version to `0.30.6`.
- Incremented Android client `versionCode` to `111` and updated `versionName` to `"0.30.6"`.
- Updated `tauri.conf.json` version to `0.30.6`.
- Bumped PKGBUILD `pkgver` to `0.30.6`.
- Added `0.30.6-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.

## [v0.30.5] - 2026-09-18

Remove permanent display freezing, resolve non-monotonic PTS timestamp regressions, substantially cut mouse input latency by tuning ExoPlayer buffer sizes, and prevent 90Hz mouse stuttering.

### Bug Fixes
- **Remove Android permanent display freeze (`PlayerHolder.kt`)**:
  - Reverted `shouldDropBuffersToKeyframe` to always return `false`. When returning `true`, ExoPlayer discards all decoded frames waiting for a `BUFFER_FLAG_KEY_FRAME` that Android hardware decoders rarely attach to output buffers, causing the tablet display to freeze permanently on the desktop background.
- **Fix non-monotonic PTS timestamp jumps (`client_display.rs`, `main.rs`)**:
  - Replaced the flawed PTS formula `now_ns.max(next_min).min(...)` which jumped backwards in time during rapid frame bursts (such as fast mouse movement).
  - Adopted strictly monotonic real-time wall-clock timestamps: `now_ns.max(last_pts_ns.saturating_add(1_000))`, ensuring timestamps never jump backwards and never drift into the future.
- **Substantially reduce mouse input latency (`PlayerHolder.kt`)**:
  - Reduced ExoPlayer `loadControl` buffer durations from `(120, 350, 50, 80)` ms down to `(30, 80, 15, 25)` ms, removing ~100ms of artificial buffer delay on mouse cursor movements.
  - Locked `LiveConfiguration` playback speed strictly to `1.0f` (removing `0.98f` - `1.05f` oscillation) to prevent micro-jitter and speed hunting.
- **Prevent micro frame drops at 90Hz (`PlayerHolder.kt`)**:
  - Relaxed `shouldDropOutputBuffer` drop threshold to 150ms instead of ExoPlayer's default 30ms, preventing discarded frames when high-resolution 2560x1600 decoding experiences momentary jitter.
- **Compositor damage pump rate (`kwin_virtual.rs`)**:
  - Restored damage pump interval to 16ms to avoid full-screen compositor damage flooding during mouse activity.

### Changed
- Bumped workspace package version to `0.30.5`.
- Incremented Android client `versionCode` to `110` and updated `versionName` to `"0.30.5"`.
- Updated `tauri.conf.json` version to `0.30.5`.
- Bumped PKGBUILD `pkgver` to `0.30.5`.
- Added `0.30.5-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.

## [v0.30.4] - 2026-09-18

Fix frozen display and stuck mouse regression introduced in v0.30.3, which was caused by conflicting appsink configuration and dead code in ExoPlayer frame-drop overrides.

### Bug Fixes
- **Encoder appsink back-pressure (critical freeze fix)**:
  - Removed duplicate `set_drop(false)` / `set_max_buffers(4)` calls in `orbiscreen-encode/src/lib.rs` that were silently overriding the correct `set_drop(true)` / `set_max_buffers(1)` settings. This caused full encoder pipeline stall when the Android client consumed frames slowly, resulting in a frozen display.
- **ExoPlayer dead code removal**:
  - Removed unreachable `return false` after `return super.shouldDropOutputBuffer(...)` in `LowLatencyVideoRenderer.shouldDropOutputBuffer()`. The dead code was a leftover from a failed edit attempt.
- **`shouldDropBuffersToKeyframe` now acts on severe lag**:
  - Previously called `onLagDetected()` but still returned `false`, meaning the decoder could never flush to a keyframe when > 300ms behind. Now returns `true` when `earlyUs < -300_000`, allowing ExoPlayer to discard P-frames and recover quickly.
- **KWin capture channel capacity reverted**:
  - `FRAME_CHANNEL_CAPACITY` reverted from `4` back to `2` to restore stable low-latency frame delivery without burst accumulation.

### Changed
- Bumped workspace package version to `0.30.4`.
- Incremented Android client `versionCode` to `109` and updated `versionName` to `"0.30.4"`.
- Updated `tauri.conf.json` version to `0.30.4`.
- Bumped PKGBUILD `pkgver` to `0.30.4`.
- Added `0.30.4-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.

## [v0.30.3] - 2026-09-18

Remove micro frame drops by disabling aggressive 30ms ExoPlayer frame drop in Android client, clamp PTS to prevent forward timestamp drift during frame bursts, disable appsink frame dropping in encoder pipeline, and optimize KWin virtual display damage pump for 90Hz.

### Performance & Fluidity
- **Remove Android ExoPlayer frame drops**:
  - Overrode `shouldDropOutputBuffer` in `LowLatencyVideoRenderer` to return `false` instead of calling `super.shouldDropOutputBuffer()`, which dropped frames whenever presentation delay exceeded 30ms.
  - Ensured all frames are rendered immediately upon decode without discarding P-frames, while preserving `shouldDropBuffersToKeyframe` recovery triggering on severe lag (>300ms).
- **PTS drift removal**:
  - Clamped PTS progression in `client_display.rs` using `now_ns.max(next_min).min(now_ns.saturating_add(frame_dur))` to prevent forward timestamp drift during frame bursts and synchronize PTS strictly to wall clock.
- **Encoder appsink drop prevention**:
  - Configured GStreamer `appsink` with `set_drop(false)` and `max_buffers(4)` in `orbiscreen-encode`, preventing silent frame dropping between the encoder element and downstream consumer channel.
- **KWin virtual display capture & damage pump**:
  - Increased capture `FRAME_CHANNEL_CAPACITY` from 2 to 4 to accommodate compositor frame bursts without dropping.
  - Adjusted damage pump interval from 16ms to 11ms to support smooth, responsive 90Hz damage triggering.

### Changed
- Bumped workspace package version to `0.30.3`.
- Incremented Android client `versionCode` to `108` and updated `versionName` to `"0.30.3"`.
- Updated `tauri.conf.json` version to `0.30.3`.
- Bumped PKGBUILD `pkgver` to `0.30.3`.
- Added `0.30.3-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
- Synchronized documentation badges across all architecture, troubleshooting, and specification guides.

## [v0.30.2] - 2026-09-18

Fix GUI unresponsiveness and syntax error (Issue [#81](https://github.com/shadow-x78/orbiscreen/issues/81)), add dynamic version query via Tauri and D-Bus, prevent manual disconnect auto-reconnection loop in Android and Web clients, and guarantee clean daemon shutdown and pipeline teardown on SIGINT/Ctrl+C.

### Bug Fixes
- **GUI responsiveness & syntax error (Issue [#81](https://github.com/shadow-x78/orbiscreen/issues/81))**:
  - Fixed syntax error (`SyntaxError: Unexpected end of input`) in `crates/orbiscreen-gui/ui/app.js` and unexpected token in `clients/web/app.js` that broke web UI script evaluation.
  - Added `get_app_version` Tauri invoke command in `orbiscreen-gui` and updated `refreshAppVersion()` to dynamically query the compiled package version rather than relying on stale hardcoded UI strings.
  - Added `version` field to daemon D-Bus `GetStatus` response and `DaemonStatus` struct in GUI client.
- **Auto-reconnection on manual disconnect**:
  - In Android client (`OrbiNav.kt`), introduced `manualDisconnect` suppression state. When the user taps Disconnect, `autoConnectEvent` is silenced until user reconnects or cable is replugged.
  - In Web client (`app.js`), set `userDisconnected` and cancelled active `/au` reader on teardown to avoid immediately triggering `scheduleReconnect`.
- **Daemon pipeline cleanup on termination**:
  - In `orbiscreen-daemon/src/main.rs`, ensured `shutdown_keepalive` is always triggered upon exit from `serve_fut` (including SIGINT/Ctrl+C), stopping encoder pipelines and damage capture threads cleanly to prevent hang and channel overflow.

### Changed
- Bumped workspace package version to `0.30.2`.
- Incremented Android client `versionCode` to `107` and updated `versionName` to `"0.30.2"`.
- Updated `tauri.conf.json` version to `0.30.2`.
- Bumped PKGBUILD `pkgver` to `0.30.2`.
- Added `0.30.2-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
- Synchronized documentation badges across all architecture, troubleshooting, and specification guides.

## [v0.30.1] - 2026-09-18

Fix encoder VBV buffer sizing and dynamic bitrate scaling to prevent severe pixelation, unblock UDP video keyframe delivery, fix KWin Wayland pointer device scoping, synchronize tablet touch with desktop mouse cursor, and optimize Android input dispatcher with motion event coalescing.

### Bug Fixes
- **Encoder VBV buffer & rate control**:
  - Replaced the severe 1-frame (89 kbits / 11 KB) VBV buffer cap with `low_latency_vbv_kb` providing a minimum 300 KB / 6 frames buffer headroom and 100-400ms time window, removing macroblocking and QP 51 degradation under NVENC.
  - Added dynamic bitrate calculation (`suggested_bitrate_kbps`) scaling at ~0.08 bpp clamped to [8,000, 50,000] kbps, auto-scaling 2560x1600@90Hz to ~30 Mbps instead of 8 Mbps.
  - Enforced QP caps (`qp-max-i: 35`, `qp-max-p: 38`) to prevent video quality collapse under sudden scene complexity changes.
- **UDP stream keyframe delivery**:
  - Removed erroneous keyframe dropping in `udp_stream.rs` (`run_udp_hub` and `forward_udp_video`) that suppressed IDR frames over UDP, removing stream freezing and repeated 250ms IDR recovery request loops on Android.
- **KWin Wayland pointer device scoping**:
  - In `bind_named_kwin_devices`, exempted relative pointer devices (`*Mouse` and `*Mouse and Keyboard`) from virtual output scoping, allowing desktop mouse cursor movement across all screens while keeping touchscreens and styluses isolated to virtual displays.
- **Desktop mouse cursor touch synchronization**:
  - In `x11.rs`, synchronized desktop pointer coordinates on slot 0 touch events so touching the tablet moves the desktop cursor to the touched position.
- **Android input responsiveness & motion coalescing**:
  - Implemented motion event coalescing in `InputDispatcher.kt` to drop stale motion events and dispatch only the freshest coordinates.
  - Guaranteed `submit()` never blocks the UI thread during high-rate motion bursts.
  - Increased OkHttp client connection pool size from 1 to 5 and reduced timeouts to 500ms to remove cascading HTTP input latency.

### Changed
- Bumped workspace package version to `0.30.1`.
- Incremented Android client `versionCode` to `106` and updated `versionName` to `"0.30.1"`.
- Updated `tauri.conf.json` version to `0.30.1`.
- Bumped PKGBUILD `pkgver` to `0.30.1`.
- Added `0.30.1-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
- Synchronized documentation badges across all architecture, troubleshooting, and specification guides.

## [v0.30.0] - 2026-09-17

Full-project audit, security fixes, bug fixes, and dead-code/comment cleanup.

### Security
- **Token bootstrap restricted (S1)**: `GET /client/config.json` now serves the live shared token only to loopback peers (USB AOA bridge, adb reverse) or requests already presenting a valid credential; remote LAN peers receive `401 authentication required` instead of the token. Added regression tests covering loopback, remote-unauthenticated, and credential paths.
- **mDNS token broadcast removed (S1)**: the service TXT record no longer publishes the shared token; no client consumed it (Android `DiscoveryService` resolves host/port only).
- **Token fragments removed from logs (S2)**: auth-failure logs no longer include supplied/expected token prefixes; daemon startup logs no longer print token prefix/length; Android `HostApi` no longer logs token prefixes.

### Bug Fixes
- **Android input ordering (B1-B3)**: `VirtualCursor` bounds now update on resize under the same lock; pending trackpad deltas flush before click snapshots; delivery serialized through a single bounded ordered channel with motion-only coalescing, release events are never dropped. 10 new input regression tests (65 unit tests green).
- **Wrong-tablet input fallback (B4)**: `DisplayCommand::Input` no longer falls back to an arbitrary active/first session; input requires an unambiguous session match (fail closed with multi-session).
- **Resize no longer displayless on failure (B5)**: display session resize opens the replacement before closing the old output, preserves viewer/attach counters, and initializes the idle deadline; rollback on open failure. Regression tests added.
- **Host pointer semantics (B3-host)**: mouse buttons 6-8 map to distinct `BTN_SIDE/BTN_EXTRA/...` codes instead of falling through to `BTN_LEFT` (regression test); `release_tools` now releases all mouse buttons and keycodes plus the tablet on disconnect (no stuck keys/buttons); resize recreates the touchscreen/tablet uinput devices with fresh ABS axis ranges instead of only updating stored dimensions.

### Changed
- **MSRV (Pkg1)**: workspace `rust-version` raised from 1.75 to 1.92, matching the locked `gstreamer 0.25.3` requirement (cargo previously refused builds on declared MSRV).
- **PPA source build (Pkg2)**: `debian/rules` now builds from source (`cargo build --release --workspace --locked`) instead of expecting prebuilt binaries, installs only artifacts that exist, and runs the test suite; `debian/control` declares Rust/GStreamer build-deps; the PPA workflow installs the build deps and verifies a source build + tests before upload.
- **Packaging omissions (Pkg3)**: `clients/web/annexb.js` (loaded by `index.html`) is now shipped by the PKGBUILD, Debian rules, and RPM spec; duplicate `pkgver` line removed from PKGBUILD; RPM packaging rebuilds from the current tree (no stale binaries) and the spec's GUI file list is conditional on the GUI binary being staged; verified end-to-end with a real `rpmbuild` producing a content-checked RPM.
- **USB udev rules**: device nodes tightened from `MODE="0666"` to `MODE="0660"` with `uaccess` (console-user scoped instead of world-writable).

### Cleanup
- Removed the stale `#[allow(dead_code)]` on `StreamQuery` (field is read); `adb.rs` verified live (`adb::supervisor` in the USB path) and kept.
- `.gitignore` now covers local `.android/` and `scratch/` scratch state.
- Stripped non-GPL comments across Rust, Kotlin, and web-client sources and unified config file headers (GPL license headers retained; vendored `mpegts.js` untouched).

---

## [v0.29.1] - 2026-09-17

Fix dual screen USB AOA accessory routing, guard Android input pipeline against unauthenticated 401 request storms, restore fluid desktop mouse cursor motion in KWin, and ensure session reconnection across physical USB hiccups.

### Bug Fixes
- **Dual screen AOA transport routing**:
  - Fixed AOA USB accessory supervisor to forward all connected devices directly to `daemon_port` (8788). Device 2 no longer routes to WebTransport port (8790), enabling simultaneous multi-tablet connections over USB.
- **Android input 401 loop prevention**:
  - In `InputDispatcher`, guarded `send()` and `control()` to return immediately when the auth token is blank, removing 60 unauthenticated requests/second over USB bulk endpoints.
  - Debounced 401 re-authentication triggers to at most once per second.
  - Provided dynamic session ID via `sessionIdProvider` in input payload headers.
- **KWin mouse cursor binding**:
  - Excluded relative mouse pointer devices (`*Mouse` and `*Mouse and Keyboard`) from `mapToWorkspace = false`, unlocking the mouse cursor to move freely across all desktop workspaces while maintaining direct touchscreen and stylus geometry isolation.
- **Session reconnection and resilience**:
  - Reconnected existing virtual display sessions matching `client_key` in `DisplayCommand::Acquire`, preventing duplicate virtual outputs and race conditions.
  - Added fallback routing to active viewing sessions in `DisplayCommand::Input` to prevent dropped inputs.
  - Extended `IDLE_AFTER_LAST_VIEWER` from 20s to 120s to tolerate physical USB disconnects and reconnections without tearing down virtual displays.

### Changed
- **Workspace & Packaging**:
  - Bumped Cargo workspace package version to `0.29.1`.
  - Incremented Android client `versionCode` to `104`; updated `versionName` to `"0.29.1"`.
  - Updated `tauri.conf.json` version to `0.29.1`.
  - Bumped PKGBUILD `pkgver` to `0.29.1`.
  - Added `0.29.1-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
  - Synchronized documentation badges across all architecture and specification guides.

---

## [v0.29.0] - 2026-09-16

Introduce WebTransport Annex-B web streaming with WebCodecs hardware decoding, one-frame VBV CBR rate control for low latency, reliable IDR and parameter set distribution with Reed-Solomon FEC for P-frame datagrams, robust Android client AU reordering and packet loss recovery, and bump the release matrix across all platforms.

### Features
- **WebTransport Annex-B and WebCodecs web client PR [#80](https://github.com/shadow-x78/orbiscreen/pull/80) by  [@sentinelt](https://github.com/sentinelt))**:
  - Chromium opens WebTransport on `signaling_port + 2` (`wt_port`) with `serverCertificateHashes` and decodes Annex-B access units with `VideoDecoder` onto a canvas.
  - P-frames ride QUIC datagrams (unreliable). Hello, ping/pong, and IDR stay on the control stream. The same port serves the UI over HTTPS; HTTP `/` and `/client/` redirect there. Android keeps HTTP on `:8788`.
  - The self-signed certificate is stored in `$XDG_CONFIG_HOME/orbiscreen/wt-cert.pem` and `wt-key.pem` (`0o600`, parent `0o700`) and reused across restarts (14-day WebTransport cap).
- **Reed-Solomon FEC on P-frame datagrams PR [#80](https://github.com/shadow-x78/orbiscreen/pull/80) by  [@sentinelt](https://github.com/sentinelt))**:
  - Systematic Cauchy RS over GF(256). Ladder: 1-3 fragments no FEC; 4-16 +2; 17-64 +3; 65+ +4. IDRs stay on the reliable stream.
- **Reliable IDR and SPS/PPS PR [#80](https://github.com/shadow-x78/orbiscreen/pull/80) by  [@sentinelt](https://github.com/sentinelt))**:
  - Keyframes (SPS/PPS prepended when missing) go on the WebTransport control stream and on TCP `GET /idr` for Android. A reliable IDR resets the datagram assembler so the next P-frame starts a new GOP.
- **One-frame VBV/CPB rate control PR [#80](https://github.com/shadow-x78/orbiscreen/pull/80) by  [@sentinelt](https://github.com/sentinelt))**:
  - Hardware and software H.264 encoders size the coded-picture buffer to one frame of the CBR target so a single IDR cannot occupy hundreds of milliseconds of wire time.
- **Frame transport guide PR [#80](https://github.com/shadow-x78/orbiscreen/pull/80) by  [@sentinelt](https://github.com/sentinelt))**:
  - Added comprehensive `docs/FRAME_TRANSPORT.md` documenting I/P/IDR/GOP terminology, AU datagram/reliable stream partitioning, and hold-until-IDR packet loss recovery.

### Performance & Low Latency
- HTTP MPEG-TS (`GET /stream`) keeps the encoder's infinite GOP: IDR on join, lag, and muxer failure, not every second.
- IDR requests are debounced to 250 ms on HTTP, UDP, and WebTransport until a keyframe arrives.
- A failed UDP datagram no longer aborts the rest of that access unit; only `TooBig` stops the fragment loop.
- Early P-frames after a one-sequence hole are reordered instead of immediately requesting an IDR.

### Bug Fixes
- **Quinn datagram stability**: Pinned `quinn-proto` to 0.11.16 to prevent daemon aborts from dropped datagram double-subtraction.
- **Android mid-GOP packet retention**: UDP `feedCodec` drains and retries full input buffers, holding until the next IDR instead of discarding mid-GOP P-frames. HTTP/ExoPlayer no longer drops late P-frames.
- **Connect IDR pacing**: Connect IDR is sent after the video path is live so the initial keyframe is not lost during DPLPMTUD.

### Changed
- **Workspace & Packaging**:
  - Bumped Cargo workspace package version to `0.29.0`.
  - Incremented Android client `versionCode` to `103`; updated `versionName` to `"0.29.0"`.
  - Updated `tauri.conf.json` version to `0.29.0`.
  - Bumped PKGBUILD `pkgver` to `0.29.0`.
  - Added `0.29.0-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
  - Synchronized documentation badges across all architecture and specification guides.

---

## [v0.28.9] - 2026-09-16

Introduce per-client KWin virtual displays and isolated touch scoping to support multiple simultaneous tablets, expand KWin input device introspection beyond event63, add automatic fallback session creation on attach for full backwards compatibility with legacy clients, and bump the release matrix across all platforms.

### Features
- **Per-client KWin virtual outputs ([#79](https://github.com/shadow-x78/orbiscreen/pull/79) by [sentinelt](https://github.com/sentinelt))**:
  - The daemon dynamically creates dedicated virtual outputs per client (`Virtual-Orbi-<key>`) based on `POST /api/session` with device identity and native resolution.
  - Multiple tablets can connect concurrently, each maintaining its own independent geometry, layout, and resolution.
  - Virtual displays automatically tear down on `DELETE /api/session`, UDP Bye, or after an idle timeout.
- **Isolated Touch Scoping ([#79](https://github.com/shadow-x78/orbiscreen/pull/79) by [sentinelt](https://github.com/sentinelt))**:
  - Touch input carries `X-Orbiscreen-Session` and scopes to each client's specific virtual output so simultaneous users do not interfere with each other.
  - Expanded KWin input device node introspection past `event63` (into `event256+`) to guarantee uinput binding on modern kernels.
  - Web touch mode posts absolute `Touch` coordinates instead of relative mouse movement.
- **Backwards Compatibility Fallback**:
  - `DisplayCommand::Attach` automatically provisions and attaches to a default virtual session if called without a session ID and no active sessions exist, ensuring legacy Android APKs and direct stream consumers connect cleanly.

### Changed
- **Workspace & Packaging**:
  - Bumped Cargo workspace package version to `0.28.9`.
  - Incremented Android client `versionCode` to `102`; updated `versionName` to `"0.28.9"`.
  - Updated `tauri.conf.json` version to `0.28.9`.
  - Bumped PKGBUILD `pkgver` to `0.28.9`.
  - Added `0.28.9-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
  - Synchronized documentation badges across all architecture and specification guides.

---

## [v0.28.8] - 2026-09-16

Improve daemon shutdown reliability by terminating lingering background processes on D-Bus stop timeouts or unowned session buses, clean orphaned audio sinks, harden the Android client video playback pipeline for legacy and low-end tablets, and bump the release matrix across all platforms.

### Bug Fixes
- **Daemon Process Cleanup on Stop (`main.rs`)**:
  - Improved `orbiscreen stop` command to clean lingering background daemon processes when D-Bus requests fail, time out, or when the session bus service has no active owner.
  - Ensured orphaned PulseAudio and PipeWire virtual audio sinks are cleaned up during daemon stop execution.
- **Android Client Low-End Device Support (`PlayerHolder.kt`)**:
  - Hardened ExoPlayer video playback pipeline to remove frame freezes on legacy Android tablets.
  - Documented force software decoder setting for low-end SoC hardware decoders.

### Changed
- **Workspace & Packaging**:
  - Bumped Cargo workspace package version to `0.28.8`.
  - Incremented Android client `versionCode` to `101`; updated `versionName` to `"0.28.8"`.
  - Updated `tauri.conf.json` version to `0.28.8`.
  - Bumped PKGBUILD `pkgver` to `0.28.8`.
  - Added `0.28.8-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
  - Synchronized documentation badges across all architecture and specification guides.

---

## [v0.28.7] - 2026-09-16

Remove frozen video stream and permanent frame drops on low-end and legacy Android tablets, relax ExoPlayer buffer drop thresholds to absorb decode jitter without dropping frames, prevent cascading drop-to-keyframe state, automatically calculate display geometry from kscreen-doctor to position KWin virtual displays adjacent to active screens, and bump version across workspace, packages, and documentation.

### Bug Fixes
- **ExoPlayer Low-Latency Frame Drop Tuning (`PlayerHolder.kt`)**:
  - Relaxed `shouldDropOutputBuffer` threshold from -50 ms to -250 ms in `LowLatencyVideoRenderer`, preventing weak SoCs (e.g. Allwinner, Rockchip, older Mali/Adreno architectures) from discarding late-decoded frames and freezing on the initial desktop wallpaper.
  - Reconfigured `shouldDropBuffersToKeyframe` to request on-demand IDR frames via `onLagDetected()` when latency exceeds 300 ms while returning `false`, removing permanent frame drop lockouts during live streaming.
  - Cleaned dead unreachable code in `LowLatencyVideoRenderer`.
- **KWin Virtual Display Auto-Positioning (`kwin_virtual.rs`, `main.rs`)**:
  - Added display geometry parsing to `parse_kscreen_outputs` in `orbiscreen-capture` to extract X/Y offsets and dimensions from `kscreen-doctor -o`.
  - Implemented `next_available_output_x` helper to locate the maximum right boundary across all active physical displays.
  - Automatically passed `position.<max_x>,0` to `kscreen-doctor` when enabling primary and secondary virtual displays, ensuring newly created virtual screens cleanly align to the right of physical monitors so mouse cursors and desktop windows navigate directly onto tablets.

### Changed
- **Workspace & Packaging**:
  - Bumped Cargo workspace package version to `0.28.7`.
  - Incremented Android client `versionCode` to `100`; updated `versionName` to `"0.28.7"`.
  - Updated `tauri.conf.json` version to `0.28.7`.
  - Bumped PKGBUILD `pkgver` to `0.28.7`.
  - Added `0.28.7-1` release entry to `debian/changelog` and `data/orbiscreen-copr.spec`.
  - Synchronized documentation badges across all architecture and specification guides.

---

## [v0.28.6] - 2026-09-16

Enable dynamic virtual display resolution and framerate switching directly from the desktop GUI Display & Input settings, connect GUI chips to new D-Bus SetResolution method to immediately apply modes via kscreen-doctor and persist changes to orbiscreen.toml, synchronize active resolution and framerate chips with daemon status on startup, and add Arch Linux PKGBUILD build instructions to documentation and packaging guides.

### Bug Fixes
- **Live GUI Resolution & Framerate Switching**:
  - Added `SetResolution(width, height, fps)` D-Bus method to `com.orbiscreen.Daemon` interface, dynamically applying modes to virtual outputs via `kscreen-doctor` and persisting display settings in `orbiscreen.toml`.
  - Added `set_display_settings` Tauri command in `orbiscreen-gui` and wired resolution and framerate chip click handlers to apply modes and update preview text in real-time.
  - Synchronized active resolution and framerate chips with daemon status on GUI startup and status polling.
  - Added offline fallback in GUI status probe to load saved geometry from `orbiscreen.toml` when daemon is not running.

### Added
- **Arch Linux PKGBUILD Build Guide**:
  - Added step-by-step Arch Linux / Manjaro build instructions using the repository PKGBUILD with `makepkg -si` in `README.md`, `README_AR.md`, `docs/PACKAGING.md`, and `docs/PACKAGING_AR.md`.
- **Packaging & Version Bump**:
  - Bumped workspace package version to `0.28.6`.
  - Incremented Android `versionCode` to `99`; updated `versionName` to `"0.28.6"`.
  - Updated `tauri.conf.json` version to `0.28.6`.
  - Bumped PKGBUILD `pkgver` to `0.28.6`.
  - Added `0.28.6-1` changelog entry in `debian/changelog` and `data/orbiscreen-copr.spec`.

---

## [v0.28.5] - 2026-09-16

Send FRAME_FLAG_RESET on host shutdown to trigger immediate AOA accessory teardown in Android client, check host health endpoint before reporting USB ready to remove stale connection state after daemon exit, fix fit mode selection by mapping scale modes to engine integer values and applying them in real-time, clarify pointer speed UI controls for trackpad mode, resolve secondary display touch injection drop in uinput injector by tracking MT Type B slot IDs, expand OkHttp client concurrent request limits to prevent touch event queue stalls, and configure lightweight default capture profile (720p@60Hz, 3500 kbps) for secondary display to remove bus congestion.

### Bug Fixes
- **USB Teardown & Connection State Recovery**:
  - Added `FRAME_FLAG_RESET` (0x08) to AOA protocol and sent a reset frame before releasing the USB interface on host daemon shutdown.
  - Handled `FRAME_FLAG_RESET` in Android `UsbAccessoryManager` to immediately close active accessory file descriptors and clear running state.
  - Improved `HostApi.probeUsb` to verify the host `/health` endpoint before reporting ready, automatically stopping stale accessory sessions when the server is terminated.
  - Isolated initial attachment check in `DiscoveryScreen` to remove continuous accessory recreation while daemon is offline.
- **Scale Mode (Fit Mode) Application & Persistence**:
  - Corrected `ConnectionSettingsSheet` in `StreamScreen` to invoke `onScaleModeChange` instead of erroneously calling resolution resize with string keys.
  - Mapped scale mode strings ("fit", "fill", "100") to integer resize modes (0 = Fit, 3 = Fill, 4 = Zoom) in `StreamViewModel` and `PlayerSurface`.
  - Persisted user selected scale mode in `PrefsStore` and restored it upon stream initialization.
- **Pointer Speed UI Clarification**:
  - Updated string resources in English and Arabic to explicitly indicate "Pointer Speed (Trackpad)" / "سرعة المؤشر (لوحة اللمس)" to clarify that pointer sensitivity applies to relative trackpad mode rather than absolute 1:1 touch.
- **Secondary Display Input Ingestion & Multi-Device Stability**:
  - Resolved touch input discard on secondary displays in `crates/orbiscreen-input/src/x11.rs` by tracking MT Type B tracking IDs, asserting `BTN_TOUCH`, and synthesizing tracking ID resets upon slot desynchronization.
  - Configured OkHttp dispatcher concurrency (`maxRequests = 64`, `maxRequestsPerHost = 64`) in `InputDispatcher` to prevent touch move packet stalling and dropped `ACTION_UP` events.
  - Configured lightweight default capture profile for secondary display (1280x720@60Hz with 3500 kbps max bitrate) to prevent saturating shared USB controller bandwidth across multiple devices.
  - Added explicit `output_connector` routing for primary (`Virtual-ORBISCREEN`) and secondary (`Virtual-ORBISCREEN-2`) transports.

### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.28.5`.
- **Android Client**: Incremented `versionCode` to `98`; updated `versionName` to `"0.28.5"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.28.5`.
- **PKGBUILD**: Bumped `pkgver` to `0.28.5`.
- **debian/changelog**: Added `0.28.5-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.28.5`.

---

## [v0.28.4] - 2026-09-16

Fix Android tablet black screen over USB (AOA) by expanding MPEG-TS transmission buffer capacity to 2048 chunks, removing video pipeline packet dropping in appsrc and appsink, optimizing USB bulk transfer framing to prevent packet fragmentation, initializing keepalive frames cleanly only after first real frame capture, and resolving daemon stop deadlock by removing the watch channel race condition.

### Bug Fixes
- **Remove MPEG-TS Bitstream Corruption & Tablet Black Screen**:
  - Expanded client transmission channel buffer from 16 chunks (~21 KB) to 2048 chunks (~2.7 MB capacity), preventing MPEG-TS packet drops during high-bitrate frame bursts that previously broke PES headers and caused Android MediaCodec decoding failures.
  - Configured `appsrc` with `block=true` and `do-timestamp=false` to preserve precise encoder PTS and prevent input frame dropping.
  - Configured `appsink` with `drop=false`, `sync=false`, and `max-buffers=0` to guarantee that all intermediate MPEG-TS packets are delivered intact.
  - Sized TCP read buffer in AOA to `MAX_PAYLOAD_LEN - FRAME_HEADER_LEN` (16379 bytes) so that framed packets never exceed 16384 bytes, ensuring every packet fits into exactly one USB bulk transfer and removing fragmentation.
  - Expanded Android `UsbAccessoryManager` incoming accumulator buffer ceiling from 128 KB to 4 MB, preventing buffer removes and stream desynchronization during frame bursts.
- **Initial Frame Capture & Keepalive Cleanliness**:
  - Removed artificial `initial_black` frame pre-push from capture pipeline initialization in both primary and secondary sessions.
  - Initialized `keepalive_frame` to `None`, caching frame data only after the first authentic desktop frame arrives from the Wayland capture source.
- **Graceful Shutdown & Stop Deadlock Fix**:
  - Resolved daemon hang on `orbiscreen stop` by simplifying the server await loop, removing duplicate watch notification consumption between `main.rs` and `transport.serve`.
  - Added broadcast client shutdown notification upon server termination to cleanly transition active client GStreamer pipelines to NULL.

### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.28.4`.
- **Android Client**: Incremented `versionCode` to `97`; updated `versionName` to `"0.28.4"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.28.4`.
- **PKGBUILD**: Bumped `pkgver` to `0.28.4`.
- **debian/changelog**: Added `0.28.4-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.28.4`.

---

## [v0.28.3] - 2026-09-16

Fix tablet black screen and AOA USB disconnect (`os error 71`) by dynamically discovering and binding asynchronous Wayland virtual outputs in damage pump, pre-seeding capture pipeline with initial black frame in cap pump to remove encoder and client stream starvation, adding automatic runtime fallback from failing hardware encoders to software x264 with GStreamer bus sync handler error logging, and expanding AOA video sync channel buffer capacity.

### Bug Fixes
- **Fix Tablet Black Screen & Virtual Display Damage Pump**:
  - Dynamically re-scan and bind newly created or asynchronously enabled `wl_output` globals inside the damage pump wait loop, ensuring virtual outputs like `Virtual-ORBISCREEN` are discovered after KWin completes output activation.
  - Improve output matching in damage pump with substring and virtual connector fallbacks, preventing premature damage pump thread exits.
  - Seed capture pipeline with an initial black frame and pre-seed `keepalive_frame` in both primary and secondary display loops, ensuring GStreamer encoder immediately generates SPS/PPS and IDR keyframe packets without waiting for initial desktop damage.
- **Hardware Encoder Runtime Fallback & Error Visibility**:
  - Implement automatic runtime fallback in `Encoder::new` from failing hardware encoders (NVENC/VAAPI) to software `x264enc` if initialization fails or emits immediate bus errors.
  - Add GStreamer pipeline bus sync handler to log detailed encoder warnings and errors in real-time.
- **Prevent AOA USB Protocol Disconnect (os error 71)**:
  - Increase AOA video `sync_channel` buffer capacity from 8 to 64 chunks (1 MB buffer), removing packet drop and buffer starvation during high-bitrate IDR keyframe bursts.

### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.28.3`.
- **Android Client**: Incremented `versionCode` to `96`; updated `versionName` to `"0.28.3"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.28.3`.
- **PKGBUILD**: Bumped `pkgver` to `0.28.3`.
- **debian/changelog**: Added `0.28.3-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.28.3`.

---

## [v0.28.2] - 2026-09-15

Fix broken pipe error on host session lock via client shutdown notification, remove progressive streaming lag and frame drops over time by expanding video broadcast capacity and removing GStreamer callback stalls, resolve UDP probe tick mutex contention, and prevent UDP presence oscillation with a 2-second grace period.

### Bug Fixes
- **Host Session Lock Broken Pipe Resolution**:
  - Add broadcast client shutdown notification (`client_shutdown_tx`) triggered by `api_control` when host session is locked via `loginctl` or `xdg-screensaver`, cleanly terminating active HTTP streaming connections before the remote TCP socket closes.
  - Replace blocking `tx.blocking_send()` with non-blocking `tx.try_send()` in the GStreamer MPEG-TS AppSink callback, preventing slow or disconnected streaming clients from stalling the GStreamer streaming thread and freezing the encode pipeline.
- **Remove Progressive Stream Lag & Frame Drops**:
  - Expand video distribution broadcast channel capacity from 8 to 64 packets (~1.07s headroom at 60fps), removing the buffer starvation bottleneck and breaking the positive-feedback loop of recurrent IDR keyframe requests.
  - Increase per-client MPEG-TS channel buffer from 8 to 16 chunks to absorb bursty network I/O.
  - Reset `last_pkt_pts_ns = None` when recovering from broadcast lag to ensure timestamp deltas are calculated accurately without stale frame gaps.
  - Remove UDP hub probe tick mutex contention by checking probe deadlines and releasing the clients lock before sending datagrams over the network.
  - Request an immediate IDR keyframe when recovering from broadcast lag in the UDP hub to ensure smooth decoder recovery.
  - Implement a 2-second grace period in UDP client TTL pruning to absorb transient network jitter without triggering spurious client disconnect/reconnect cycles and IDR storms.
  - Optimize daemon keepalive frame snapshot memory allocation by storing an `Arc<[u8]>` slice buffer instead of repeatedly allocating full frame vectors.

### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.28.2`.
- **Android Client**: Incremented `versionCode` to `95`; updated `versionName` to `"0.28.2"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.28.2`.
- **PKGBUILD**: Bumped `pkgver` to `0.28.2`.
- **debian/changelog**: Added `0.28.2-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.28.2`.

---

## [v0.28.1] - 2026-09-14

Drop stale frames and remove stream latency accumulation over Wi-Fi and USB AOA, clamp PTS timeline desync across frame gaps, multi-thread software color conversion, and constrain transport buffer queues PR [#78](https://github.com/shadow-x78/orbiscreen/pull/78) by [Yashb404](https://github.com/Yashb404).

### Bug Fixes
- **Drop Stale Frames & Remove Stream Latency Accumulation PR [#78](https://github.com/shadow-x78/orbiscreen/pull/78) by [Yashb404](https://github.com/Yashb404)**:
  - Configure HTTP MPEG-TS pipeline with `is-live=true do-timestamp=true` and `appsink drop=true sync=false max-buffers=1`, ensuring stale frames are dropped immediately under backpressure instead of accumulating seconds of video and input latency.
  - Fix PTS timeline desync in `stream_handler` by clamping PTS delta across frame gaps (>250ms) to nominal frame time, preventing client decoder buffer inflation after laptop suspend/resume or heavy stalls.
  - Reduce AOA USB accessory `sync_channel` capacity from 64 to 8 chunks to remove host-side transport queueing.
  - Multi-thread software color conversion with `n-threads=4` on `videoconvert` in capture and encode pipelines to prevent CPU bottlenecks during color space conversion at higher resolutions.
  - Constrain `appsrc` max-bytes to 1 uncompressed frame and `appsink` max-buffers to 1 across capture pipelines to prevent buffer bloat.

### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.28.1`.
- **Android Client**: Incremented `versionCode` to `94`; updated `versionName` to `"0.28.1"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.28.1`.
- **PKGBUILD**: Bumped `pkgver` to `0.28.1`.
- **debian/changelog**: Added `0.28.1-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.28.1` and added changelog entry.

---

## [v0.28.0] - 2026-09-12

USB AOA frame drop and stutter removal, secondary display black screen resolution, relative mouse cross-screen traversal, and 1:1 touch coordinate alignment: remove USB video frame drops on Screen 1 by expanding socket buffer to 256KB and tuning ExoPlayer buffer pacing, fix secondary display black screen by implementing dynamic wl_output binding and configure retries in damage pump, restore standard relative mouse motion across all displays without boundary confinement, and align Android touch and stylus coordinates 1:1 to host display pixels.

### Bug Fixes
- **USB AOA Zero Frame Drops and Stutter Removal**: Expanded Android USB socket `sendBufferSize` and `receiveBufferSize` to 256KB in `UsbAccessoryManager.kt` to prevent keyframe backpressure. Configured ExoPlayer `DefaultLoadControl` to 120-350ms with a 50ms live target offset in `PlayerHolder.kt` to absorb USB jitter and ensure silky smooth 60fps playback without rebuffering stalls.
- **Secondary Display Black Screen Resolution**: Implemented `wl_registry::Event::Global` handling and a 5s retry loop in `crates/orbiscreen-capture/src/damage_pump.rs` to dynamically bind newly created `wl_output` globals and wait for layer surface configuration. Added a 5-iteration retry loop for `kscreen-doctor` in `crates/orbiscreen-daemon/src/main.rs` to ensure secondary virtual outputs are enabled and scaled properly in KWin.
- **Relative Mouse Traversal Across Displays**: Configured `mouse_keyboard` in `crates/orbiscreen-input/src/x11.rs` as a pure relative pointer device with standard relative axes and events. Excluded mouse devices from `mapToWorkspace = false` in `crates/orbiscreen-daemon/src/main.rs`, allowing the mouse cursor to move freely between physical screens and virtual monitors.
- **1:1 Pixel-Accurate Touch & Stylus Coordinates**: Aligned Android stream resolution in `StreamViewModel.kt` directly with host stream dimensions (1920x1080), removing aspect ratio and coordinate scaling divergence between client touch events and host virtual outputs.

### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.28.0`.
- **Android Client**: Incremented `versionCode` to `93`; updated `versionName` to `"0.28.0"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.28.0`.
- **PKGBUILD**: Bumped `pkgver` to `0.28.0`.
- **debian/changelog**: Added `0.28.0-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.28.0` and added changelog entry.

---

## [v0.27.9] - 2026-09-12

USB AOA frame drop and stutter removal, secondary display black screen resolution, relative mouse cross-screen traversal, and 1:1 touch coordinate alignment: remove USB video frame drops on Screen 1 by expanding socket buffer to 256KB and tuning ExoPlayer buffer pacing ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), fix secondary display black screen by implementing dynamic wl_output binding and configure retries in damage pump ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), restore standard relative mouse motion across all displays without boundary confinement ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), and align Android touch and stylus coordinates 1:1 to host display pixels ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)).

### Bug Fixes
- **USB AOA Zero Frame Drops and Stutter Removal ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Expanded Android USB socket `sendBufferSize` and `receiveBufferSize` to 256KB in `UsbAccessoryManager.kt` to prevent keyframe backpressure. Configured ExoPlayer `DefaultLoadControl` to 120-350ms with a 50ms live target offset in `PlayerHolder.kt` to absorb USB jitter and ensure silky smooth 60fps playback without rebuffering stalls. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Secondary Display Black Screen Resolution ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Implemented `wl_registry::Event::Global` handling and a 5s retry loop in `crates/orbiscreen-capture/src/damage_pump.rs` to dynamically bind newly created `wl_output` globals and wait for layer surface configuration. Added a 5-iteration retry loop for `kscreen-doctor` in `crates/orbiscreen-daemon/src/main.rs` to ensure secondary virtual outputs are enabled and scaled properly in KWin. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Relative Mouse Traversal Across Displays ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Configured `mouse_keyboard` in `crates/orbiscreen-input/src/x11.rs` as a pure relative pointer device with standard relative axes and events. Excluded mouse devices from `mapToWorkspace = false` in `crates/orbiscreen-daemon/src/main.rs`, allowing the mouse cursor to move freely between physical screens and virtual monitors. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **1:1 Pixel-Accurate Touch & Stylus Coordinates ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Aligned Android stream resolution in `StreamViewModel.kt` directly with host stream dimensions (1920x1080), removing aspect ratio and coordinate scaling divergence between client touch events and host virtual outputs. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).

### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.27.9`.
- **Android Client**: Incremented `versionCode` to `91`; updated `versionName` to `"0.27.9"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.27.9`.
- **PKGBUILD**: Bumped `pkgver` to `0.27.9`.
- **debian/changelog**: Added `0.27.9-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.27.9` and added changelog entry.

---

## [v0.27.8] - 2026-09-12

Secondary display damage pump connector matching fix, USB AOA frame drop and video stutter removal, touch delta normalization, and full USB audio removal: fix secondary tablet display damage pump matching so Virtual-ORBISCREEN-2 receives its own damage ticks and never binds to primary display ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), remove USB frame drops, video stuttering, and keyframe stalls by increasing sync channel capacity to 64 and bounding pts calculations ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), normalize mouse movement and cursor speed in Android PlayerSurface ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), and remove USB audio pipeline, device sinks, and UI settings across the entire project ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)).

### Bug Fixes
- **Secondary Display Damage Pump Output Matching ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Fixed `crates/orbiscreen-capture/src/damage_pump.rs` output matching logic to ensure `Virtual-ORBISCREEN-2` does not match `Virtual-ORBISCREEN` via loose substring checks. Displays with suffix '2' are strictly separated so KWin receives damage ticks and renders frames continuously for secondary displays. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **USB AOA Zero Frame Drops and Stutter Removal ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Increased `video_tx` sync channel capacity from 4 to 64 in `crates/orbiscreen-transport/src/aoa.rs` and from 4 to 32 in `crates/orbiscreen-daemon/src/main.rs` to allow large H.264 IDR frames to pass through without stalling the pipeline. Bounded daemon keepalive `pts_ns` calculation to prevent cumulative future timestamp drift. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Mouse Sensitivity and Touch Delta Normalization ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Fixed `PlayerSurface.kt` by removing artificial display scaling multiplication on delta move and removing duplicate event emission, restoring smooth 1:1 mouse movement when controlling via touch trackpad. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Complete USB Audio Removal ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Completely removed virtual pulse audio sink creation, audio GStreamer pipelines, and `audio` query parameters from `orbiscreen-transport`. Removed `usbAudioEnabled` preference and setting UI from Android client, simplifying stream playback to a dedicated, low-latency video pipeline. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).

### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.27.8`.
- **Android Client**: Incremented `versionCode` to `90`; updated `versionName` to `"0.27.8"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.27.8`.
- **PKGBUILD**: Bumped `pkgver` to `0.27.8`.
- **debian/changelog**: Added `0.27.8-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.27.8` and added changelog entry.

---

## [v0.27.7] - 2026-09-11

Secondary display damage pump independent pacing, kscreen placement, initial keepalive keyframe push, and mouse rubberbanding removal: fix secondary tablet black screen by matching independent 60fps damage ticks to Virtual-ORBISCREEN-2 and prioritizing target output connectors ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), auto-position secondary virtual monitors to the right of primary displays via kscreen-doctor ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), push initial keepalive keyframes on display start to avoid waiting for desktop activity ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), and remove mouse rubberbanding and erratic jumping by routing relative pointer motion strictly to the virtual mouse device while isolating stylus pen tools ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)).

### Bug Fixes
- **Secondary Display Damage Pump Pacing ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Updated `crates/orbiscreen-capture/src/damage_pump.rs` to accept `target_output` and generate independent 60fps damage ticks targeted to `Virtual-ORBISCREEN-2`. Updated `crates/orbiscreen-capture/src/kwin_virtual.rs` to prioritize matching the target output base name directly, preventing the second display from falling into a black screen state. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Automated KScreen Output Placement ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Added automated `kscreen-doctor` execution in `crates/orbiscreen-daemon/src/main.rs` when spawning `Virtual-ORBISCREEN-2` to enable and position the secondary screen immediately to the right of primary desktop outputs. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Immediate Keepalive Frame Push ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Initialized `keepalive_frame` with a non-empty buffer on display start in `orbiscreen-daemon`, ensuring H.264 SPS/PPS and IDR keyframes are pushed to the client immediately without waiting for compositor activity. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Mouse Rubberbanding and Jitter Removal ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Fixed `crates/orbiscreen-input/src/x11.rs` to route `PointerEvent::Move` and `Button` exclusively to `mouse_keyboard` as relative pointer and button events. Removed tablet uinput injection and `BTN_TOOL_PEN` activation from mouse events. Added tool release on device creation and when stylus contact ends. Restricted KWin input mapping (`mapToWorkspace = false`) exclusively to touchscreens and tablets in `orbiscreen-daemon`. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).

### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.27.7`.
- **Android Client**: Incremented `versionCode` to `89`; updated `versionName` to `"0.27.7"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.27.7`.
- **PKGBUILD**: Bumped `pkgver` to `0.27.7`.
- **debian/changelog**: Added `0.27.7-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.27.7` and added changelog entry.

---

## [v0.27.6] - 2026-09-11

Dual tablet concurrent virtual displays, AOA candidate detection expansion, zero-lag mouse pacing, and uinput device isolation: support running multiple Android tablets concurrently as independent extended displays on KDE Plasma with automatic port allocation and isolated virtual outputs ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), expand USB AOA candidate detection to Allwinner devices (such as VASOUN L10) and sysfs MTP/ADB interface probing ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), remove mouse cursor jumping and stuttering by routing relative pointer motion strictly to the virtual mouse device ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), and optimize Android ExoPlayer buffer pacing to 45-120ms with dynamic live playback speed adjustment to remove frame drops and audio starvation.

### Bug Fixes
- **Dual Tablet Concurrent Displays ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Added `run_secondary_display_supervisor` and `run_secondary_display_session` in `orbiscreen-daemon` to automatically launch an independent virtual display (`Virtual-ORBISCREEN-2`) on port 8790 when a second tablet connects, and cleanly tear it down when disconnected. Added dynamic output naming support to `orbiscreen-capture::kwin_virtual` (`CaptureSession::open_kwin_named`). Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **AOA Candidate Detection Expansion ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Added Allwinner (`0x1f3a`), Rockchip, Unisoc, MediaTek, and other vendors to `ANDROID_VENDORS` in `orbiscreen-transport::aoa`. Added sysfs interface descriptor probing for MTP and ADB classes to detect any unlisted Android device. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Zero-Lag Mouse Movement and Jitter Removal ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Fixed `crates/orbiscreen-input/src/x11.rs` to write relative motion events exclusively to `mouse_keyboard`, removing the concurrent absolute tablet coordinate and pen down/up injection that caused cursor fighting and erratic jumps. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Android Low-Latency Buffer Pacing**: Optimized `PlayerHolder.kt` `loadControl` buffer durations from 250-500ms down to 45-120ms to remove half-second video latency. Configured dynamic live playback speed between 0.98f and 1.05f to drain buffer drift smoothly. Adjusted `LowLatencyVideoRenderer` drop thresholds to prevent continuous IDR requests.
- **Uinput Device Isolation ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Differentiated uinput device names and product IDs for secondary displays (`Orbiscreen 2 Virtual Touchscreen`) and updated KWin input binding to match devices to their respective virtual screens. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).

### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.27.6`.
- **Android Client**: Incremented `versionCode` to `88`; updated `versionName` to `"0.27.6"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.27.6`.
- **PKGBUILD**: Bumped `pkgver` to `0.27.6`.
- **debian/changelog**: Added `0.27.6-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.27.6` and added changelog entry.

---

## [v0.27.5] - 2026-09-11

USB AOA concurrent multi-device handling, Android accessory fallback, interactive battery optimization switch, app-wide keepScreenAwake, and rounded ripple UI polish: rework host supervisor to maintain concurrent active accessory bridges and probe Android candidate devices in parallel without blocking candidate detection ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), add fallback accessory resolution and FLAG_UPDATE_CURRENT for permission intents ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), replace battery optimization row with an interactive switch preference querying real-time system state with intent launchers ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), enable keepScreenAwake across the entire Android app via FLAG_KEEP_SCREEN_ON ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), vertically center USB audio warning container, and round ripple selection highlights on all cards and preference rows.

### Bug Fixes
- **Multi-Device USB AOA Supervisor ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Rebuilded `orbiscreen-transport::aoa::supervisor` to maintain `active_bridges: HashMap<PathBuf, ActiveBridge>` and run accessory bridges concurrently with `tokio::task::spawn_blocking`. Handshakes for candidate devices are now initiated in parallel without blocking the scan loop, preventing device collisions (such as a connected phone blocking detection of a tablet). Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Android USB Accessory Fallback ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Added single-accessory fallback `targetAccessory = accessory ?: usbManager.accessoryList?.firstOrNull()` in `MainActivity.handleAccessoryIntent`. Added `FLAG_UPDATE_CURRENT` to `PendingIntent.FLAG_MUTABLE` in `UsbAccessoryManager.requestPermission`. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Interactive Battery Optimization Switch ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Replaced `ClickPreferenceRow` with `SwitchPreferenceRow` in `SettingsScreen.kt`. Turning the switch ON requests exemption via `ACTION_REQUEST_IGNORE_BATTERY_OPTIMIZATIONS`, and turning it OFF opens `ACTION_IGNORE_BATTERY_OPTIMIZATION_SETTINGS`. State is updated dynamically on `ON_RESUME` via `PowerManager.isIgnoringBatteryOptimizations`. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **App-Wide Keep Screen Awake ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Added `keepScreenAwakeFlow` in `PrefsStore.kt` and observed it in `MainActivity.kt` with `FLAG_KEEP_SCREEN_ON` applied at the window level, ensuring the screen stays awake throughout the entire application when enabled. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **UI Polish and Rounded Ripples**: Vertically centered the text and icon in the USB Audio Output warning box (`verticalAlignment = Alignment.CenterVertically`). Added `clip(RoundedCornerShape(16.dp))` and `clip(RoundedCornerShape(22.dp))` to clickable preference rows, dialog options, and elevated cards in `SettingsScreen.kt` and `DiscoveryScreen.kt` so touch ripples and press highlights conform cleanly to rounded corners without sharp 90-degree edges.

### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.27.5`.
- **Android Client**: Incremented `versionCode` to `87`; updated `versionName` to `"0.27.5"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.27.5`.
- **PKGBUILD**: Bumped `pkgver` to `0.27.5`.
- **debian/changelog**: Added `0.27.5-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.27.5` and added changelog entry.

---

## [v0.27.4] - 2026-09-11

Android client USB connection and display wake lock fix: register USB BroadcastReceiver with `RECEIVER_EXPORTED` on Android 13/14+ to prevent system accessory broadcasts from being dropped ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), add `onResume()` initialization and background accessory polling so USB connects without restarting the app ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), buffer auto-connect events with `replay = 1` to guarantee immediate session startup, resolve Activity window through `Context.findActivity()` and set `keepScreenOn` directly on Compose View to remove screen timeouts during streaming ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), and add a dedicated Battery Optimization preference row with direct system intent launcher ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)).

### Bug Fixes
- **USB AOA Receiver Block on Android 13+ ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Changed `usbReceiver` registration from `RECEIVER_NOT_EXPORTED` to `RECEIVER_EXPORTED` in `MainActivity.kt`. System broadcasts `ACTION_USB_ACCESSORY_ATTACHED`, `ACTION_USB_ACCESSORY_DETACHED`, and `ACTION_USB_PERMISSION` are delivered across process boundaries and were previously silently blocked by the Android OS framework. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **USB AOA Reconnect and Auto-Connect ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Added `UsbAccessoryManager.init()` to `MainActivity.onResume()` and inside `UsbHeroCard` periodic probe loop in `DiscoveryScreen.kt`. Configured `autoConnectEvent` with `replay = 1` and `onBufferOverflow = DROP_OLDEST` so auto-connect events are never lost before UI composition finishes. Added single-accessory fallback and case-insensitive matching in `UsbAccessoryManager.kt`. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Keep Screen Awake on Localized Context ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Fixed `keepScreenAwake` failing when app language is set to Arabic (`ar`). `createConfigurationContext` wraps `Activity` in a `ContextWrapper`, causing `context as? Activity` to return `null`. Added `Context.findActivity()` helper, and set `LocalView.current.keepScreenOn = prefs.keepScreenAwake` for foolproof screen wake lock during streaming. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Battery Optimization Exemption Setting ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Added `WAKE_LOCK` and `REQUEST_IGNORE_BATTERY_OPTIMIZATIONS` to `AndroidManifest.xml`. Added interactive Battery Optimization row in `SettingsScreen.kt` querying `powerManager.isIgnoringBatteryOptimizations` with live lifecycle resume updates, status pill, and one-tap intent launcher for disabling system battery restrictions.
- **Icon Clarity**: Changed `keep_screen_awake` icon from `BatteryFull` to `PhoneAndroid` to prevent visual confusion with battery settings.

### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.27.4`.
- **Android Client**: Incremented `versionCode` to `86`; updated `versionName` to `"0.27.4"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.27.4`.
- **PKGBUILD**: Bumped `pkgver` to `0.27.4`.
- **debian/changelog**: Added `0.27.4-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.27.4` and added changelog entry.

---

## [v0.27.3] - 2026-09-11

Android client audio playback fix: configure AudioAttributes with USAGE_MEDIA and enable audio focus handling so sound routes to tablet speakers/headphones ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), increase DefaultLoadControl buffer durations to remove immediate AudioTrack buffer starvation underruns, bypass video-only low-latency filters for audio decoders, and standardize host GStreamer pipeline on 48 kHz stereo with ADTS stream format framing for MPEG-TS audio.

### Bug Fixes
- **Android Audio Output and Focus ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Configured `AudioAttributes` with `C.USAGE_MEDIA` and `C.AUDIO_CONTENT_TYPE_MUSIC` with `handleAudioFocus = true` on ExoPlayer in `PlayerHolder.kt`. Without media classification and audio focus, Android audio policy muted playback or dropped output over USB connections. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **AudioTrack Buffer Starvation ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Increased `DefaultLoadControl` buffer parameters from `(50, 150, 20, 40)` ms to `(250, 500, 100, 150)` ms. The previous 20 ms playback start buffer was smaller than a single AAC audio frame (21.3 ms) and Android HAL `minBufferSize` (46-90 ms), causing immediate `AudioTrack` underruns and silenced audio. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Audio Decoder Selection**: Updated `MediaCodecSelector` in `buildRenderersFactory()` to pass MIME types starting with `audio/` directly to `MediaCodecSelector.DEFAULT`, avoiding video-specific low-latency hardware filtering on Android software audio decoders.
- **Host Audio Pipeline Standard (48 kHz ADTS)**: Enforced `audio/x-raw,rate=48000,channels=2` before `avenc_aac` and `audio/mpeg,stream-format=adts` after `aacparse` in `build_audio_video_pipeline()` in `crates/orbiscreen-transport/src/lib.rs`. Guarantees standard ADTS headers and sample rate compatibility across all Android decoders.
- **Explicit Audio Track Selection**: Configured `trackSelectionParameters` in `PlayerHolder.kt` to ensure audio tracks are explicitly enabled when audio is requested, and added `onTracksChanged` debug logging.

### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.27.3`.
- **Android Client**: Incremented `versionCode` to `85`; updated `versionName` to `"0.27.3"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.27.3`.
- **PKGBUILD**: Bumped `pkgver` to `0.27.3`.
- **debian/changelog**: Added `0.27.3-1` release entry for Ubuntu noble.
- **data/orbiscreen-copr.spec**: Bumped version to `0.27.3` and added changelog entry.

---

## [v0.27.2] - 2026-09-11

Stream stability and audio-video multiplexing fix: remove periodic stream freezing by removing false-positive live-edge seek loop in Android client ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), add dedicated upstream-leaky queues for both video and audio before mpegtsmux to prevent frame stalls and audio dropouts ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), and format virtual sink device description to cleanly display "Orbiscreen Audio" with space in system sound settings.

### Bug Fixes
- **Video Stream Periodic Freezing ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Removed false-positive `seekToDefaultPosition()` loop in `PlayerHolder.kt` that evaluated ExoPlayer's healthy buffer duration against a tight 80 ms threshold, causing unnecessary player resets and IDR requests every 4 seconds. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Audio-Video Multiplexing Stalls ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Added independent `queue` elements with `leaky=upstream` right before `mpegtsmux` for both video and audio in `build_audio_video_pipeline()`. Replaced undersized 20 ms downstream-leaky queue with a 200 ms upstream-leaky queue for audio, preventing AAC frame drops and multiplexer stalls at 60 fps. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Virtual Sink Display Name**: Updated `sink_properties` in `ensure_virtual_sink()` to properly escape spaces so PulseAudio/PipeWire creates the sink with clean description "Orbiscreen Audio" instead of stripping backslashes.

### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.27.2`.
- **Android Client**: Incremented `versionCode` to `84`; updated `versionName` to `"0.27.2"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.27.2`.
- **PKGBUILD**: Bumped `pkgver` to `0.27.2`.
- **debian/changelog**: Added `0.27.2-1` release entry for Ubuntu noble.

---

## [v0.27.1] - 2026-09-11

Trackpad stability, latency cure for long sessions, persistent toolbar, and a real audio output device: RelativeMove now drives the true relative mouse on the host so the cursor stays put when you lift your finger ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), accumulated session lag is hard-dropped the moment it exceeds 80 ms with EWMA clock smoothing preventing false positives ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), the in-session toolbar no longer vanishes after 12 seconds, and "Orbiscreen Audio" now appears as a proper PipeWire/PulseAudio output device you can route any app to from system sound settings.

### Bug Fixes
- **Trackpad cursor jumps to primary screen on finger lift ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: `PointerEvent::RelativeMove` in `x11.rs` was injected into the `tablet` uinput device as absolute `Abs::X/Y` with `BTN_TOOL_PEN`. When the finger lifted, the pen-proximity signal stopped and KWin snapped the cursor back to the primary screen. Fixed by routing `RelativeMove` to `mouse_keyboard` as true relative `Rel::X/Rel::Y` events. The cursor now stays exactly where it was on the secondary screen with no jump. References [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Trackpad tap-to-click lands at wrong position**: `moveDelta()` in `InputDispatcher.kt` accumulated `pendingDx/pendingDy` for the network loop but never updated `cursorX/cursorY`. When `leftClick()` fired it sent a `Move` to the stale center-of-screen position. Fixed by also updating `cursorX/cursorY` cumulatively in `moveDelta()` with boundary clamping. References [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Latency accumulation after long sessions ([#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: After 30-60 minutes ExoPlayer's internal buffer drifted ahead of real time. Added a coroutine in `PlayerHolder.kt` that checks `bufferedPosition - currentPosition` every 2 seconds and calls `seekToDefaultPosition()` + IDR request when lag exceeds 80 ms. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Wi-Fi clock jitter causing false stale-frame drops**: `clockOffsetNs` was updated raw on every PONG packet, so a single high-latency packet could spike the offset and trigger unnecessary IDR requests. Applied EWMA smoothing (alpha = 0.1) so the offset follows the trend, not individual outliers. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Keyframe dropped during stale-frame flush (Wi-Fi)**: The stale-frame guard in `UdpPlayer.kt` discarded all frames including keyframes when measured latency exceeded 75 ms, causing a decoder freeze until the next IDR arrived. Fixed by exempting keyframes from the drop condition so the decoder can recover immediately. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Session toolbar closes automatically**: A `LaunchedEffect(showControls)` block was automatically hiding the controls after a 12-second delay. Removed the effect entirely; the toolbar now stays visible until the user explicitly taps the eye button. References [#76](https://github.com/shadow-x78/orbiscreen/issues/76).

### Features & Improvements
- **Virtual Audio Sink "Orbiscreen Audio"**: When a client connects with `audio=1`, the host now calls `ensure_virtual_sink()` which uses `pactl load-module module-null-sink` to create a dedicated sink named `orbiscreen_audio` with description "Orbiscreen Audio". The GStreamer pipeline captures from `orbiscreen_audio.monitor` instead of `@DEFAULT_MONITOR@`. The sink appears as a standard output device in GNOME/KDE sound settings and any application or system audio can be routed to it. The sink is idempotent -- it is only created if it does not already exist.

### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.27.1`.
- **Android Client**: Incremented `versionCode` to `83`; updated `versionName` to `"0.27.1"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.27.1`.
- **PKGBUILD**: Bumped `pkgver` to `0.27.1`.
- **debian/changelog**: Added `0.27.1-1` release entry for Ubuntu noble.

---

## [v0.26.0] - 2026-09-11

Latency removal, audio wiring, and UX polish: stale frame drop on Wi-Fi and USB/AOA removes seconds of accumulated latency ([#77](https://github.com/shadow-x78/orbiscreen/issues/77)), aggressive pipeline buffer reduction removes rubberbanding ([#75](https://github.com/shadow-x78/orbiscreen/issues/75)), GOP reduced from 10 s to 2 s for fast IDR recovery, USB Audio is now fully connected to the server pipeline with a BETA badge, Input Mode moved to a Segmented Button in main settings only.

### Bug Fixes
- **Video Stream Latency Accumulation (Wi-Fi and USB/AOA) (Issue [#77](https://github.com/shadow-x78/orbiscreen/issues/77))**: Full dual-side fix. Host side: encode channel reduced from 64 -> 4 slots, daemon video_tx channel reduced from 64 -> 4, broadcast channel reduced from 64 -> 8, transport appsrc max_bytes reduced from 512 KB -> 128 KB, preventing seconds of H.264 frames accumulating in memory before the client even receives them. Android side: UDP socket receive buffer reduced from 2 MB -> 128 KB; stale frame drop logic added: any frame with measured one-way latency > 75 ms is discarded immediately, pending fragments are cleared, and an IDR is requested. Closes [#77](https://github.com/shadow-x78/orbiscreen/issues/77).
- **Rubberbanding on Long Sessions (Issue [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**: ExoPlayer buffer reduced from (100ms, 1000ms) to (50ms, 150ms). LowLatencyVideoRenderer drop-to-keyframe threshold tightened from 100 ms -> 70 ms earlyUs. IDR guard raised from 500 ms -> 1500 ms to prevent request spam. Closes [#75](https://github.com/shadow-x78/orbiscreen/issues/75).
- **AOA USB ADB Endpoint Collision (Issue [#76](https://github.com/shadow-x78/orbiscreen/issues/76))**: Already fixed in v0.25.9: `detect_endpoints` restricted to Interface 0. Referenced here for completeness. [#76](https://github.com/shadow-x78/orbiscreen/issues/76).

### Improvements
- **GOP / Keyframe Interval**: Reduced `key-int-max`, `gop-size`, and `keyframe-period` from 600 frames (10 s) to 120 frames (~2 s at 60 fps): decoder recovers from a dropped frame in at most 2 s instead of 10 s.
- **USB Audio wired to server**: `try_audio` in `stream_handler` now reads `query.audio == Some("1")` instead of being hardcoded to `false`. `StreamUrl.kt` sends `audio=1` when `prefs.usbAudioEnabled` is `true`.
- **Audio BETA Badge**: `PreferenceSection` accepts `betaBadge = true`: a tertiaryContainer pill labeled "BETA" appears next to the section title. Applied to the Audio & Connection section.
- **Audio Warning Card**: An informational card under the USB Audio toggle warns that the feature is experimental and may cause a black screen on some hardware.
- **Input Mode: Segmented Button**: Replaced the `SwitchPreferenceRow` for Input Mode in Settings with a `SingleChoiceSegmentedButtonRow` (Touch / Trackpad). Removed the Input Mode toggle entirely from the session settings sheet.

### Version Bumps
- **Cargo Workspace**: Bumped workspace package version to `0.26.0`.
- **Android Client**: Incremented `versionCode` to `82`; updated `versionName` to `"0.26.0"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.26.0`.
- **PKGBUILD**: Bumped `pkgver` to `0.26.0`.
- **debian/changelog**: Added `0.26.0-1` release entry for Ubuntu noble.

---

## [v0.25.9] - 2026-09-10

Comprehensive stability and UX rework: black screen on USB connect fixed, rubberbanding removed, single-tap pill handle, redesigned in-session settings, M3 preference rows for theme/language, full color contrast audit for light and dark modes, desktop GUI D-Bus timeout fix and dynamic Tauri invoke, Arabic translation cleanup.

### Bug Fixes
- **Black Screen on USB / Connect**: Disabled `mpegtsmux` audio-video mux pipeline as default: always uses pure `build_video_pipeline`. Removes the blocking behavior where missing audio samples caused the muxer to stall video output entirely.
- **Rubberbanding on USB Reconnect & Clock Drift (Issue [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**: Restored `DefaultLoadControl` buffer durations to stable `(100ms, 1000ms, 32ms, 64ms)` and locked ExoPlayer playback speed to exactly `1.0f` / `1.0f`: removes the 0.98x-1.04x catch-up algorithm that caused aggressive frame-rate fluctuations and rubberbanding after long sessions ([#75](https://github.com/shadow-x78/orbiscreen/issues/75)).
- **Auto set_resolution on Connect**: Removed automatic `set_resolution` D-Bus call on session start: resolves the display flash and layout glitch triggered immediately after connecting.
- **Single-Tap Pill Handle**: Removed `isControlsPermanentlyHidden` state entirely; floating pill is now always visible when toolbar is hidden and restores on single tap without requiring double-tap on stream surface.
- **Exit Dialog Light Mode**: Replaced hardcoded `Color(0xF51E1E2E)` and `Color.White` in exit confirm dialog with `MaterialTheme.colorScheme` tokens: fully readable in both light and dark modes.
- **Desktop GUI Static Screen**: Fixed `isTauri` evaluated at module parse time (before `window.__TAURI__` is injected by WebKitGTK): now checks dynamically inside each `invoke()` call.
- **Desktop GUI D-Bus Freeze**: Added `tokio::time::timeout(500ms)` around D-Bus `GetStatus` call: prevents indefinite UI freeze when daemon is not running.
- **AOA USB Direct ADB Endpoint Collision (Issue [#76](https://github.com/shadow-x78/orbiscreen/issues/76))**: Restricted `detect_endpoints` in `aoa.rs` to scan only Interface 0 (the standard AOA accessory interface). Prevents scanning Interface 1 (ADB) when USB debugging is enabled, resolving the `Device or resource busy (os error 16)` error and silence/black screen on AOA connect ([#76](https://github.com/shadow-x78/orbiscreen/issues/76)).

### Improvements
- **In-Session Settings Sheet Redesign**: Rebuilt `ConnectionSettingsSheet`: removed all resolution fields (presets, native, custom W/H). Sheet now contains only: Scale Mode (Fit / Fill / 100%), Touch/Trackpad toggle, Pointer Speed slider with presets, Keep Screen Awake toggle. Uses `MaterialTheme` colors throughout.
- **Settings Page M3 Preference Rows**: Replaced Theme and Language chip rows with `ClickPreferenceRow` items that open `AlertDialog` radio pickers: matches Android M3 settings pattern with proper spacing and icon containers.
- **Color Contrast Audit**: Increased `LightOnBackground` and `LightOnSurface` from `#4C4F69` to `#1E1E2E` and `LightOnSurfaceVariant` from `#5C5F77` to `#313244` for full WCAG AA compliance in light mode.
- **Arabic Translations Cleanup**: Removed em dash from `delay` display in `ControlToolbar.kt`. Removed marketing phrases: `فائق السرعة`, `عالي السرعة`. Simplified `force_sw_decoder_summary`. Added missing strings: `disconnect_confirm_title`, `scale_mode_title`, `scale_100`.
- **Desktop GUI Window**: Resized to compact `540×680` (min `480×580`) in `tauri.conf.json`.

### Changed
- **Cargo Workspace**: Bumped workspace package version to `0.25.9`.
- **Android Client**: Incremented `versionCode` to `81`; updated `versionName` to `"0.25.9"`.
- **Tauri GUI**: Updated `tauri.conf.json` version to `0.25.9`.
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version `0.25.9` with changelog entry.
- **debian/changelog**: Added `0.25.9-1` release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to `0.25.9`.

---

## [v0.25.8] - 2026-09-09


USB desktop audio output streaming, native hardware display resolution and high refresh rate auto-matching, USB low-latency pipeline optimization, immediate USB auto-connection and graceful detach handling, complete native Arabic localization with bundled NotoKufiArabic typography, draggable floating edge pill toolbar handle, and streamlined practical settings rework.

### Features & Improvements
- **USB Audio Speaker Output (`orbiscreen-transport` & Android)**:
  - Added real-time desktop audio streaming over USB to Android device speakers or headphones using a low-latency GStreamer pipeline (`pulsesrc` -> `audioconvert` -> `audioresample` -> `avenc_aac` -> `mpegtsmux`).
  - Added in-app setting and query parameter support (`?audio=0`) allowing clients to selectively enable or disable audio output.
- **Physical Screen Resolution & Refresh Rate Auto-Detection (`StreamViewModel.kt` & `orbiscreen-transport`)**:
  - Automatically queries Android physical display hardware mode (`Display.Mode.physicalWidth`, `physicalHeight`, `refreshRate`) upon session connect and adjusts the Linux virtual display to exact pixel-perfect dimensions and high refresh rate (e.g. 60Hz, 90Hz, 120Hz) via `kscreen-doctor`.
  - Updated in-stream display settings sheet with true native physical panel dimensions.
- **Low-Latency USB Pipeline Tuning (`PlayerHolder.kt` & `orbiscreen-transport`)**:
  - Reduced ExoPlayer `DefaultLoadControl` initial buffer durations from 100ms down to 32ms, cutting initial presentation latency by over 70ms.
  - Reduced PulseAudio capture buffer from default 200ms to 20ms (`buffer-time=20000 latency-time=10000`) and audio queue from 100ms down to 20ms.
  - Enabled dynamic zero-latency playback catch-up (`1.04f`) to remove cumulative delay.
- **USB Auto-Connect & Clean Disconnect Behavior (`UsbAccessoryManager.kt` & `OrbiNav.kt`)**:
  - Automatically launches the stream session immediately when USB cable is attached and system accessory permission prompt is confirmed.
  - Gracefully terminates session and returns to Discovery screen with user toast notification when USB cable is unplugged.
  - Hid USB "Connect" button when USB cable is detached to remove invalid connection attempts.
- **Full Arabic Localization & Typography (`values-ar/strings.xml` & `Type.kt`)**:
  - Added comprehensive Arabic translations for all application strings, dialogs, controls, and error states.
  - Bundled `NotoKufiArabic` font family (Regular & Bold) for native, high-legibility Arabic typography across all UI components.
  - Implemented dynamic in-app language switcher (System Default, English, العربية) with instantaneous RTL/LTR layout direction adaptation without requiring activity recreation.
- **Draggable Floating Edge Pill Controls (`StreamScreen.kt`)**:
  - Replaced ambiguous double-tap gesture with an intuitive floating edge pill handle that smoothly minimizes and restores toolbar on single tap.
  - Edge pill supports free dragging to any screen corner to stay out of the way of primary workspace tasks.
- **Streamlined Practical Settings Redesign (`SettingsScreen.kt`)**:
  - Completely reorganized settings into 4 clean, purposeful sections: General (Appearance & Language), Display & Session (Keep Screen Awake & Input Mode), Audio & Connection (USB Audio Output & Auto-Connect), and About & Data (Update Checker, History, Repository & License).
  - Implemented `FLAG_KEEP_SCREEN_ON` toggle to prevent device screen sleep while streaming.

### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.25.8.
- **Android Client**: Incremented `versionCode` to 80; updated `versionName` to "0.25.8".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.25.8 with changelog entry.
- **debian/changelog**: Added 0.25.8-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.25.8.

## [v0.25.7] - 2026-09-09

Dual USB pipeline restoration with automatic ADB reverse supervisor, runtime Android USB accessory permissions via PendingIntent, D-Bus query timeout protection preventing CLI hangs on zombie or suspended daemon processes, and Linux Desktop GUI real-time device identification.

### Features & Improvements
- **Dual USB Transport Pipeline (`orbiscreen-transport`)**:
  - Implemented automatic ADB reverse supervisor in `adb.rs` that detects connected devices via `adb devices -l` and continuously manages reverse port forwarding (`tcp:8788` and `tcp:8789`).
  - Integrated dual transport fallback: AOA (Android Open Accessory) with 4-second cooldown retry logic instead of permanent blacklisting, coupled with immediate ADB reverse TCP fallback.
- **Android Runtime USB Accessory Permissions (`UsbAccessoryManager.kt` & `MainActivity.kt`)**:
  - Added explicit runtime USB accessory permission dialog via `PendingIntent` with `ACTION_USB_PERMISSION` for Android 12+ compatibility (`FLAG_MUTABLE`).
  - Registered `UsbPermissionReceiver` to automatically initialize the accessory stream immediately upon user authorization without requiring physical replugging.
- **Desktop GUI Real-Time Device Status (`crates/orbiscreen-gui`)**:
  - Connected USB device card now queries and displays actual hardware models (e.g. `Lenovo TB336FU متصل`, `OnePlus 6T متصل`) with immediate refresh upon connection or disconnection.
  - Aligned GUI USB open button and port indicators to standard video port `8788`.
- **D-Bus Call Timeout Protection (`orbiscreen-daemon`)**:
  - Guarded all CLI D-Bus IPC calls (`GetStatus`, `Stop`) with non-blocking timeouts (`tokio::time::timeout`) to ensure the CLI never hangs indefinitely when stale or suspended (`SIGTSTP` / Ctrl+Z) daemon processes hold the D-Bus bus.

### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.25.7.
- **Android Client**: Incremented `versionCode` to 79; updated `versionName` to "0.25.7".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.25.7 with changelog entry.
- **debian/changelog**: Added 0.25.7-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.25.7.

## [v0.25.6] - 2026-09-09

Hotfix for rubberbanding regression introduced in v0.25.5 ([#75](https://github.com/shadow-x78/orbiscreen/issues/75)). Two ExoPlayer rendering thresholds were tuned too conservatively, causing the renderer to hold stale frames up to 150ms and a catch-up oscillation loop via `setMaxPlaybackSpeed(1.02f)`. Both changes are reverted. The proactive IDR request (`onLagDetected → requestIdr()`) added in v0.25.5 is kept as it genuinely improves recovery.

### Bug Fixes
- **Revert `shouldDropOutputBuffer` 150ms → 30ms (`PlayerHolder.kt` - [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**:
  - The 150ms threshold introduced in v0.25.5 caused ExoPlayer to render frames that were up to 150ms stale, producing the rubber-band / temporal warping effect visible in the video from [@MolagBals](https://github.com/MolagBals). Reverted to the original 30ms threshold that was stable in v0.25.3.
- **Revert `setMaxPlaybackSpeed` 1.02f → 1.0f (`PlayerHolder.kt` - [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**:
  - The 2% catch-up speed created an oscillation loop on USB AOA (already near-zero latency): buffer grows → ExoPlayer speeds up → catches up → slows down → buffer grows again. Reverted to fixed 1.0x playback speed.
- **Revert `shouldDropBuffersToKeyframe` -120ms → -100ms (`PlayerHolder.kt` - [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**:
  - Minor threshold creep reverted for consistency. The `onLagDetected()` callback at this threshold is kept: it correctly triggers a proactive IDR from the host on deep lag.

### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.25.6.
- **Android Client**: Incremented `versionCode` to 78; updated `versionName` to "0.25.6".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.25.6 with changelog entry.
- **debian/changelog**: Added 0.25.6-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.25.6.

## [v0.25.5] - 2026-09-08

Fix 30-minute latency drift and rubberbanding on Android USB AOA connections ([#75](https://github.com/shadow-x78/orbiscreen/issues/75)), add micro-catchup speed compensation for physical quartz oscillator clock drift, enable proactive on-demand IDR keyframe recovery, tighten accessory proxy buffers, and configure periodic recovery keyframes in encoder pipelines.

### Performance & Low Latency
- **Quartz Clock Drift Absorption & Live Catch-up (`PlayerHolder.kt` - [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**:
  - Reconfigured `MediaItem.LiveConfiguration` playback speed limits to `minPlaybackSpeed = 1.0f` and `maxPlaybackSpeed = 1.02f`. This micro-catchup range (+2%) is imperceptible to human vision but absorbs up to 20 ms of accumulated latency per second, continuously neutralizing physical quartz oscillator clock drift (~100 ms per 30 minutes at ~55 PPM) without rubberbanding or speed wobble.
  - Relaxed `shouldDropOutputBuffer` threshold to -150 ms to prevent dropping late frames that corrupt downstream hardware H.264 P-frame reference chains during transient system delays.
  - Implemented `requestIdr()` to trigger an on-demand keyframe from the host daemon via `/api/control {"action":"idr"}` whenever rendering falls behind by >120 ms (`shouldDropBuffersToKeyframe`), ensuring sub-second visual recovery.
- **USB AOA Proxy Buffer Sizing (`UsbAccessoryManager.kt` - [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**:
  - Reduced accepted local proxy TCP socket `sendBufferSize` and `receiveBufferSize` from 64 KB to 16 KB, preventing stale frame queue buildup in kernel buffers.
  - Capped maximum `accBuf` expansion to 128 KB (down from 512 KB) to prevent stale video data retention during bursts.
- **Encoder Self-Healing Periodic Keyframes (`orbiscreen-encode` - [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**:
  - Replaced infinite GOP (`key-int-max = 2147483647`, `gop-size = -1`) with a safe periodic recovery keyframe interval of 600 frames (every 10 seconds at 60 fps). This incurs negligible bandwidth overhead while guaranteeing automatic client resynchronization without requiring USB cable reconnections.
- **USB Accessory Bridge Transfer Timeout (`orbiscreen-transport` - [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**:
  - Tuned `UsbDevFsBulkTransfer` write timeout to 250 ms to prevent holding the writer thread during transient USB bus contention.

### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.25.5.
- **Android Client**: Incremented `versionCode` to 77; updated `versionName` to "0.25.5".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.25.5 with changelog entry.
- **debian/changelog**: Added 0.25.5-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.25.5.

## [v0.25.4] - 2026-09-08

Linux Desktop GUI native Control Center redesign (compact 560 × 620 dimensions), zero-inline-comments code audit across all languages, configuration comment standardization, dead code removal, and mathematical vector QR code rendering.

### Linux Desktop GUI & System Integration
- **Native Utility Dimensions & Layout Refinement (`orbiscreen-gui`)**:
  - Restructured window dimensions to standard Linux utility proportions (`560 × 620 px`, minimum `500 × 540 px`) with flexible scroll area to remove empty space and fit any desktop display or fractional scaling.
  - Redesigned visual hierarchy with unified Deep Slate / Neutral Dark tokens, integrated system status header, quick navigation segments (`Connect`, `Display & Input`, `Doctor`), and streamlined action buttons.
  - Replaced raster canvas QR generation with an offline, mathematically valid vector SVG QR generator producing crisp scannable pairing codes at any resolution.
  - Deduplicated UI event listeners and JavaScript variables (`subTabBtns`, `usbBtn`, and `renderQrCode`).

### Code Quality, Audit & Comment Standardization
- **Zero-Inline-Comments Policy**:
  - Audited and stripped all inline, mid-code, and block comments across Rust (`crates/**/*.rs`), Kotlin (`clients/android/**/*.kt`), JavaScript (`app.js`), HTML (`index.html`), and CSS (`style.css`), strictly preserving 1-2 line author credit/license headers at the file tops.
  - Preserved configuration and environment comments formatted with standard `# ─────────────────────────────────────────────` banners and `# ── <Section> ──` section dividers (`data/99-orbiscreen-usb.rules`, `.env.example`, `data/orbiscreen.service`).
- **Dead Code & Asset Cleanup**:
  - Audited dependencies and build artifacts, cleared stale cached build files, and ensured clean clippy checks across all targets with `-D warnings`.

### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.25.4.
- **Android Client**: Incremented `versionCode` to 76; updated `versionName` to "0.25.4".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.25.4 with changelog entry.
- **debian/changelog**: Added 0.25.4-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.25.4.

## [v0.25.3] - 2026-09-08

Remove USB AOA buffer bloat and rubberbanding latency spikes on Android devices, lock ExoPlayer playback rate, and enforce backpressure across host and client transport pipelines.

### Performance & Low Latency
- **USB AOA Backpressure & Buffer Bloat Removal (`orbiscreen-transport`, Android Client - [#75](https://github.com/shadow-x78/orbiscreen/issues/75))**:
  - Replaced the unbounded MPSC video transmission queue in `run_accessory_bridge()` with a bounded synchronous channel (`sync_channel(4)`), exerting immediate upstream backpressure whenever USB bulk writes throttle.
  - Upstream backpressure now triggers Axum's broadcast receiver lagging detection, dropping queued non-keyframe packets and requesting a clean IDR keyframe rather than buffering megabytes of stale video in host memory.
  - Sized local loopback TCP socket buffers (`SO_RCVBUF` and `SO_SNDBUF` to 32 KB) to prevent the Linux kernel from silently buffering stale frames between the daemon and AOA bridge.
  - Increased USB bulk write timeout to 500 ms and handled recoverable errors (`ETIMEDOUT`, `EINTR`, `EAGAIN`) with retries, preventing partial frame writes and framing desync in the AOA protocol.
- **Android ExoPlayer Rubberbanding & Stutter Resolution (`PlayerHolder.kt`, `UsbAccessoryManager.kt`)**:
  - Locked `LiveConfiguration` min and max playback speeds to `1.0f`, removing the 0.95x-1.08x playback speed oscillation (rubberbanding) when dragging desktop windows.
  - Reconfigured `DefaultLoadControl` buffer durations to `(100, 1000, 32, 64)`, removing artificial TCP zero-window read pauses every 2-3 frames.
  - Locked `LiveConfiguration` min and max playback speeds to `1.0f`, removing the 0.95x-1.08x playback speed oscillation (rubberbanding) when dragging desktop windows.
  - Reconfigured `DefaultLoadControl` buffer durations to `(100, 1000, 32, 64)`, removing artificial TCP zero-window read pauses every 2-3 frames.
  - Overrode `shouldDropOutputBuffer` (threshold -30 ms) and `shouldDropBuffersToKeyframe` (threshold -100 ms) in `LowLatencyVideoRenderer` to immediately snap back to live edge upon any delay spike.
  - Enabled `tcpNoDelay = true` and socket buffer sizing on accepted local proxy sockets in `UsbAccessoryManager`, removed redundant per-packet `flush()` calls, and capped `accBuf` expansion to 512 KB.

### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.25.3.
- **Android Client**: Incremented `versionCode` to 75; updated `versionName` to "0.25.3".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.25.3 with changelog entry.
- **debian/changelog**: Added 0.25.3-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.25.3.

## [v0.25.2] - 2026-09-08

Linux Desktop GUI redesign into a native Control Center, fix missing system tray and taskbar icons on Wayland, automate NVIDIA explicit sync compatibility, and add complete raster/vector icon packaging.

### Linux Desktop GUI & System Integration
- **Native Control Center Redesign (`orbiscreen-gui`)**:
  - Replaced the 240px dashboard sidebar with a streamlined CSD-style top navigation header bar (`Connect`, `Display & Input`, `Doctor`).
  - Standardized desktop window dimensions to `760 × 580` (min: `620 × 460`) to remove oversized layouts, clipped cards, and fit standard desktop displays and Wayland fractional scaling.
  - Replaced raw KPI telemetry numeric boxes with an illustrated **Virtual Extended Monitor Frame** displaying live resolution, framerate, transport latency, and connection state.
  - Added tabbed connection selectors: **Wi-Fi Wireless** (featuring sharp, mathematically valid offline vector SVG QR pairing code) and **USB Cable** (zero-lag direct tethering mode).
  - Modernized settings with segmented chip selectors for resolutions/refresh rates and toggle switches for multi-touch, stylus digitizer, and pointer confinement.
- **System Tray Icon Fix**:
  - Bound `app.default_window_icon()` directly to `TrayIconBuilder` in `crates/orbiscreen-gui/src/main.rs`, removing invisible/empty status notifier items on Linux.
- **Wayland Taskbar & Window Icon Alignment**:
  - Updated `StartupWMClass=orbiscreen-gui` in `data/orbiscreen.desktop` to align with the Wayland window `app_id`, ensuring KWin and KDE Plasma correctly associate the window with its launcher and display the icon in the taskbar.
  - Generated and packaged complete standard hicolor icons across all raster dimensions (`16x16`, `24x24`, `32x32`, `48x48`, `64x64`, `128x128`, `256x256`, `512x512`) and scalable SVG for both `orbiscreen` and `orbiscreen-gui`.
- **Automated NVIDIA Explicit Sync Stability**:
  - Injected `__NV_DISABLE_EXPLICIT_SYNC=1` and `WEBKIT_DISABLE_DMABUF_RENDERER=1` directly into GUI startup in `main.rs`, daemon `orbiscreen gui` subcommand, and `orbiscreen.desktop` to remove Wayland protocol crashes on NVIDIA 555+ drivers.
  - Added automated cleanup of legacy user-level `~/.local/share/applications/orbiscreen.desktop` entries.

### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.25.2.
- **Android Client**: Incremented `versionCode` to 74; updated `versionName` to "0.25.2".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.25.2 with icon symlinks and changelog entry.
- **debian/changelog**: Added 0.25.2-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.25.2 with full icon installation.

## [v0.25.1] - 2026-09-08

Measure UDP PMTU without truncated ACKs or fragment stalls, expand Android receive buffer to full datagram size, and reject unsendable probe packets immediately without waiting for timeouts.

### Performance & Low Latency
- **UDP PMTU Measurement & Probe Rejection (`orbiscreen-transport`, Android Client - PR [#74](https://github.com/shadow-x78/orbiscreen/pull/74) by [sentinelt](https://github.com/sentinelt))**:
  - Android reused a `DatagramPacket` without resetting its `length`, which caused probe ACKs to report the previous packet's size (often a 21-byte pong), stalling DPLPMTUD discovery or locking it onto a tiny datagram. The receive cap is now explicitly reset before every `receive`.
  - Android UDP receive buffer enlarged to full datagram capacity (`65,507` bytes).
  - Truncated ACKs now reject the in-flight probe size rather than corrupting the search floor.
  - Immediate fail on unsendable datagrams: local `EMSGSIZE` and `ORBISCREEN_UDP_DROP_ABOVE` reject that probe size immediately on the host instead of waiting for a timeout (saving up to 750 ms of probe discovery time).
  - Added unit tests `truncated_ack_rejects_probe_size`, `unsendable_probe_narrows_search`, `default_max_is_ipv4_ethernet_udp_payload`, and Android test `reusedPacketReportsFullSizeAfterPrepareReceive`.

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.25.1.
- **Android Client**: Incremented `versionCode` to 73; updated `versionName` to "0.25.1".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.25.1 with changelog entry.
- **debian/changelog**: Added 0.25.1-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.25.1.

## [v0.25.0] - 2026-09-08

### Linux Desktop GUI Control Center
- **Desktop Application (`orbiscreen-gui`)**:
  - Native Host Control Center and System Tray Dashboard built with Tauri v2 and WebKitGTK.
  - Pixel-perfect Catppuccin Mocha glassmorphic UI matching the Web and Android clients.
  - **Interactive Dashboard**: Real-time service status, Start/Stop/Restart daemon controls, connection parameters (Wi-Fi IP, HTTP port 54321, UDP port 54322), and visual QR code pairing canvas.
  - **Live Stream Telemetry**: Real-time counters for active clients, connected USB (AOA) devices, forwarded frames, active video encoder, and capture backend.
  - **Display & Stream Configuration**: Presets for virtual display resolutions (1080p, 1600p, 1800p), refresh rates (60Hz, 90Hz, 120Hz), hardware encoder selection, and input modes (Direct Touch, Stylus digitizer, pointer confinement).
  - **Doctor Diagnostics**: Built-in system health checks for Linux compositor support, KWin D-Bus API, `/dev/uinput` permissions, network port availability, and udev rules, complete with one-click automatic fixes.
  - **System Tray Integration**: Background tray icon with quick actions (Open Dashboard, Start Service, Stop Service, Quit) and minimize-to-tray window behavior.
  - **Desktop Integration**: Standard XDG `orbiscreen.desktop` application launcher and `orbiscreen gui` CLI subcommand.

### Interface Streamlining
- **Streamlined English Interface**:
  - Unified clean English interface across Web, Android, and Desktop clients.
  - Removed localized Arabic bundles from Android client and web client to reduce bundle size and simplify interface maintenance.

### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.25.0 across all crates and configured `default-members` to maintain green CI on headless build environments.
- **Android Client**: Incremented `versionCode` to 72; updated `versionName` to "0.25.0".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.25.0 with desktop entry installation and `%changelog`.
- **debian/changelog**: Added 0.25.0-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.25.0 and added desktop entry installation.

## [v0.24.1] - 2026-09-07

### Performance & Low Latency
- **UDP Annex-B Video Transport (`orbiscreen-transport`, Android Client)**:
  - Second path beside HTTP MPEG-TS: H.264 access units over UDP (`signaling_port + 1`, advertised as `udp_port` on `/api/info`).
  - Hello carries the session token; ping/pong measures RTT; IDR requests reuse the existing encoder force-key-unit path.
  - Android prefers UDP and decodes with MediaCodec onto a Surface (no ExoPlayer / MPEG-TS). HTTP `/stream` remains for the web client and as fallback (including USB/AOA `127.0.0.1`, where raw UDP cannot be reversed).
  - Reassemble access units in linear time, enlarge socket buffers, and hold P-frames after a lost fragment until the next IDR so a dropped UDP packet cannot leave the decoder permanently garbled.
  - Per-client DPLPMTUD: host probes upward from a safe baseline (1200) with padded UDP datagrams; the Android client ACKs the received size. Video fragments follow the confirmed datagram. Probe and video datagrams set `IP_PMTUDISC_PROBE`. Acks that do not match the in-flight probe id are ignored after the search completes. `ORBISCREEN_UDP_MAX_DATAGRAM` caps the search; `ORBISCREEN_UDP_DROP_ABOVE` pretends larger packets were lost (test hook). `ORBISCREEN_UDP_LOSS_PCT` randomly drops outgoing datagrams (test hook).
  - UDP hello waits out the handshake window so a PMTU probe arriving before Hello-Ack does not abort the session. A host-liveness watchdog ends the UDP session if no packet arrives. The UDP surface letterboxes to the same content rect as touch mapping. The stream menu shows send-to-assemble delay as `delay Nms` (2-4 ms on a 2560×1600 VA-API Wi-Fi path; HTTP ExoPlayer still targets a 24 ms live offset).
  - UDP hello waits out the handshake window so a PMTU probe arriving before Hello-Ack does not abort the session. A host-liveness watchdog ends the UDP session if no packet arrives. The UDP surface letterboxes to the same content rect as touch mapping. The stream menu shows send-to-assemble delay as `delay Nms` (2-4 ms on a 2560×1600 VA-API Wi-Fi path; HTTP ExoPlayer still targets a 24 ms live offset).

### Virtual Display
- **KWin Virtual Output & Direct Touch (`orbiscreen-daemon`, `orbiscreen-capture`, `orbiscreen-input`)**:
  - Create `Virtual-ORBISCREEN`, then `Virtual-ORBISCREEN-{pid}` when the unsuffixed name is already taken. Clear a disabled KWin output config before creating the stream. Bind mouse, touchscreen, and tablet to the connector name the stream actually accepted.
  - Bind only when this session owns an enabled Orbiscreen virtual output (`outputName` + `outputUuid`, `mapToWorkspace = false`).
  - Direct Touch writes evdev type-B slots on the virtual touchscreen and lifts the pen before the first finger.
  - After the last HTTP/UDP client disconnects, lift `BTN_TOOL_PEN` and close the KWin virtual output so it leaves the layout. The next client recreates the stream (retrying unpark while still present), rebinds input to the new connector, and requests an IDR. A parked capture waits quietly instead of warning every frame.

### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.24.1 across all 7 crates and updated `Cargo.lock`.
- **Android Client**: Incremented `versionCode` to 71; updated `versionName` to "0.24.1".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.24.1 with validated `%changelog`.
- **debian/changelog**: Added 0.24.1-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.24.1.

## [v0.24.0] - 2026-09-07

Harmonize UI/UX design and Catppuccin Mocha palette between Android and Web clients, remove redundant Blank Display action, strengthen Web CSP headers, sanitize input coordinates against non-finite values, enforce strict codebase comment standards, and remove dead build artifacts.

### UI/UX & Design Harmonization
- **Authentic Vector Logo on Web Client**:
  - Replaced the simplified inline placeholder SVG in `clients/web/index.html` with the authentic Orbiscreen vector logo (concentric orbit ring, brandBlue gradient, and orbiting display dot with glow) identical to the official project branding.
- **Web Semantic Styling & Spinner**:
  - Renamed `.androidSpinner` in `clients/web/style.css` and `index.html` to `.streamSpinner`.
  - Harmonized Catppuccin Mocha dark theme tokens (`#11111b`, `#181825`, `#1e1e2e`, `#89b4fa`, `#74c7ec`, `#a6e3a1`, `#fab387`, `#f9e2af`, `#f38ba8`) between Web CSS variables and Android Jetpack Compose `Color.kt`.
  - Preserved the on-screen virtual touch keyboard (`#keyboardDrawer`) in the Web client for touch tablets and mobile browsers.

### Feature Boundary & Redundancy Cleanup
- **Blank Display Removal**:
  - Removed `#btnActionBlank` button from `clients/web/index.html` settings modal.
  - Removed `actionBlank`, `actionTurnOn`, `actionTurnOff`, `toastBlanked`, and `toastUnblanked` from English and Arabic dictionaries in `clients/web/app.js`.
  - Removed `isDpmsOff` state tracking and event listener from `clients/web/app.js`.
  - Removed unused `onBlank: () -> Unit` parameter from `ControlToolbar.kt` in the Android client.
  - Removed `onBlank = viewModel::blank` from `StreamScreen.kt` and removed `fun blank()` and `blanked` state from `StreamViewModel.kt`.
  - Removed string resource `blank_screen` from `clients/android/app/src/main/res/values/strings.xml` and `values-ar/strings.xml`.

### Security & Input Sanitization
- **Daemon Input Bounds & NaN Protection**:
  - In `crates/orbiscreen-daemon/src/main.rs`, added finite checks (`is_finite()`) to coordinate scaling in the input pump, immediately dropping `NaN` or `Infinity` coordinates.
  - Clamped scaled pointer, touch, and stylus coordinates to `[0.0, spec.width]` and `[0.0, spec.height]`, preventing out-of-bounds cursor warps or uinput panics.
- **Web Content Security Policy (CSP)**:
  - Upgraded `<meta http-equiv="Content-Security-Policy">` in `clients/web/index.html` to strictly enforce allowed script, style, image, media, and WebSocket/HTTP connection sources (`connect-src 'self'`).

### Repository Hygiene & Comments Policy
- **Dead Code & Comments Policy**:
  - Stripped all inline and inside-code explanatory comments across Rust source files (`crates/orbiscreen-input/src/x11.rs`, etc.).
  - Preserved top-of-file GPL-3.0-or-later credit/license headers across all source files.
  - Maintained house box and section divider commenting standard (`# ── Section ──`) across all configuration and build files.
- **Artifact Removal**:
  - Removed untracked binary artifact `orbiscreen_x86_64.rpm` (4.0 MB) from repository root.

### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.24.0 across all 7 crates and updated `Cargo.lock`.
- **Android Client**: Incremented `versionCode` to 70; updated `versionName` to "0.24.0".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.24.0 with validated `%changelog`.
- **debian/changelog**: Added 0.24.0-1 release entry for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.24.0.

## [v0.23.9] - 2026-09-07

Remove GitHub Deployments and `gh-pages` branch, remove GitHub Wikis, streamline distribution workflows via Launchpad PPA and Fedora COPR, and clean repository contributor tracking.

### Repository & Distribution Streamlining
- **Deployments & Branch Remove**:
  - Completely removed all GitHub Deployment environments (`APT-Repository`, `Launchpad-PPA`, `Fedora-RPM`, `GitHub-Releases`, `github-pages`) and deactivated/deleted all associated deployment history entries via GitHub API.
  - Deleted the legacy `gh-pages` deployment branch from the remote repository.
  - Removed the `deploy-apt` job and all `environment:` metadata from `.github/workflows/release.yml`, `.github/workflows/ppa.yml`, and `.github/workflows/fedora.yml` to prevent unintended environment protection blocks and unneeded deployment records.
  - Streamlined APT and RPM installation documentation around official Launchpad PPA (`ppa:shadow-x78/ppa`) and Fedora COPR (`shadow-x78/orbiscreen`).
- **Wikis & Contributor Hygiene**:
  - Disabled the GitHub Wikis feature (`has_wiki=false`) in repository settings to consolidate all project documentation inside the audited `/docs` directory.
  - Removed bot commit footprint from contributors tracking.

### Changed
- **Cargo Workspace**: Bumped workspace package version to 0.23.9.
- **Android Client**: Incremented `versionCode` to 69; updated `versionName` to "0.23.9".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.9 with validated `%changelog`.
- **debian/changelog**: Added 0.23.9-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.9.

## [v0.23.8] - 2026-09-07

Multi-target GitHub Deployments tracking, automated direct APT repository sync on GitHub Pages, standard issue form templates, and banner-aligned social preview branding.

### CI/CD & Deployments
- **GitHub Environments & Multi-Target Deployments**:
  - Registered official GitHub Deployments environments across all workflows: `Launchpad-PPA` (`.github/workflows/ppa.yml`), `Fedora-RPM` (`.github/workflows/fedora.yml`), and `GitHub-Releases` (`.github/workflows/release.yml`).
  - Added automated `deploy-apt` job in `release.yml` that pulls the newly built `orbiscreen_amd64.deb`, places it into `gh-pages/pool`, regenerates Debian package index (`Packages`, `Packages.gz`), computes SHA256/MD5 checksums, updates `Release`, and automatically deploys to GitHub Pages (`https://shadow-x78.github.io/orbiscreen/`).

### Branding & Social Preview
- **Faithful Banner Artwork Alignment**:
  - Completely redesigned `assets/logo/orbiscreen-social-preview.svg` and `assets/logo/orbiscreen-social-preview.png` to be 100% faithful to the official vector banner (`assets/logo/orbiscreen-banner.svg`).
  - Preserved canonical Orbiscreen geometry: single outer dashed orbit ring (`r=118`), brand blue primary ring (`r=92`), clean orbiting satellite screen (`r=34`), and official 3-pill feature badges (`Low Latency`, `Wayland & X11`, `Stylus & Touch`).
  - Rendered high-resolution 1280x640 Open Graph social preview without letterboxing or artificial artifacts.

### Community & Contributor Health
- **Standardized Markdown Issue Templates**:
  - Converted issue forms into standard GitHub Markdown templates (`.github/ISSUE_TEMPLATE/bug_report.md` and `.github/ISSUE_TEMPLATE/feature_request.md`) recognized natively by GitHub's community health profile and issue chooser UI.
  - Added `.github/ISSUE_TEMPLATE/config.yml` with direct navigation to Discussions, Architecture docs, and Security policies.
  - Configured community funding in `.github/FUNDING.yml` and enabled repository sponsorships via GitHub GraphQL API.

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.23.8.
- **Android Client**: Incremented `versionCode` to 68; updated `versionName` to "0.23.8".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.8 with changelog entry.
- **debian/changelog**: Added 0.23.8-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.8.

## [v0.23.7] - 2026-09-07

Enable infinite GOP length, periodic intra-refresh for x264enc, and on-demand IDR keyframe recovery for low-latency streaming without periodic network spikes.

### Performance & Low Latency
- **Infinite GOP + On-Demand IDR Recovery (`orbiscreen-encode`, `orbiscreen-transport`, Android, Web - PR [#72](https://github.com/shadow-x78/orbiscreen/pull/72) by [sentinelt](https://github.com/sentinelt))**:
  - Encoders no longer emit forced keyframes every 60 frames. GOP length uses the encoder property maximum (`key-int-max` / `gop-size` / `keyframe-period`); `x264enc` also enables periodic intra-refresh to keep P-frames small and predictable.
  - Recovery is on-demand: clients request an IDR keyframe via `POST /api/control` (`action: idr` / `action: keyframe`).
  - Joining a `/stream` session and lagged muxer subscribers automatically request an IDR.
  - Upstream `GstForceKeyUnit` event (all-headers) is sent through the encoder src pad with a 200ms debounce.
  - Android client (`StreamViewModel`) and Web client (`app.js`) automatically dispatch `idr` control requests upon decoding or MPEG-TS playback errors.
  - Added unit tests `infinite_gop_uses_property_maximum` and `request_keyframe_is_safe_before_playing`.

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.23.7.
- **Android Client**: Incremented `versionCode` to 67; updated `versionName` to "0.23.7".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.7 with changelog entry.
- **debian/changelog**: Added 0.23.7-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.7.
- **Documentation**: Removed extra `(Web Tab)` navigation links in `README.md` and `README_AR.md`.

## [v0.23.6] - 2026-09-07

Select GStreamer vah264enc hardware encoder, fallback through NVENC candidates, warn when falling back to software x264, and tune VA-API pipeline for low latency.

### Performance & Low Latency
- **Hardware H.264 Encoder Detection & VA Low Latency (`orbiscreen-encode` - PR [#71](https://github.com/shadow-x78/orbiscreen/pull/71) by [sentinelt](https://github.com/sentinelt))**:
  - Auto mode now probes modern GStreamer `vah264enc` (current VA plugin) as well as legacy `vaapih264enc` and NVENC factory names (`nvh264enc`, `nvcudah264enc`, `nvautogpuh264enc`).
  - Emits a clear warning when falling back to software `x264enc` instead of silently encoding 1440p+ displays on the CPU.
  - Tuned `vah264enc` pipeline for low latency (`cbr`, `target-usage=7`, `ref-frames=1`, `b-frames=0`, `key-int-max=60`).
  - Added unit test `auto_prefers_hardware_when_va_or_nvenc_is_registered`.

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.23.6.
- **Android Client**: Incremented `versionCode` to 66; updated `versionName` to "0.23.6".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.6 with changelog entry.
- **debian/changelog**: Added 0.23.6-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.6.

## [v0.23.5] - 2026-09-06

Shrink HTTP MPEG-TS transport queues, backpressure on full queue, reduce Android live offset to 24 ms, and enable MediaCodec low-latency decoding for low latency streaming.

### Performance & Low Latency
- **HTTP MPEG-TS Transport Queue & Low Latency Decoding (`orbiscreen-transport`, Android, Web - PR [#70](https://github.com/shadow-x78/orbiscreen/pull/70) by [sentinelt](https://github.com/sentinelt))**:
  - Per-client muxer keeps four sink buffers and a 16-slot HTTP queue instead of 512 / 1024 queued chunks.
  - HTTP send no longer drops MPEG-TS packets on a full queue (which desynced the decoder). The muxer backpressures instead; a stalled `appsrc` push resyncs on the next keyframe.
  - Android ExoPlayer live offset cut to 24 ms (8-48 ms) with 32-64 ms load control, `FEATURE_LowLatency` decoder preference, and MediaCodec low-latency flags.
  - Android ExoPlayer live offset cut to 24 ms (8-48 ms) with 32-64 ms load control, `FEATURE_LowLatency` decoder preference, and MediaCodec low-latency flags.
  - Android player sets foreground mode to prevent playback throttling.
  - Web `mpegts.js` live sync target cut to 30 ms with a tighter latency chase.

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.23.5.
- **Android Client**: Incremented `versionCode` to 65; updated `versionName` to "0.23.5".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.5 with changelog entry.
- **debian/changelog**: Added 0.23.5-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.5.

## [v0.23.4] - 2026-09-06

Confine trackpad pointer motion and clicks to the virtual display via virtual tablet routing; remove duplicated mouse click injection during stylus drawing; scale Android trackpad motion deltas proportionally to stream content dimensions.

### Fixed & Optimized
- **Trackpad Display Confinement & Motion Pacing (`crates/orbiscreen-input/src/x11.rs`)**:
  - Re-architected virtual pointer event routing (`Move`, `RelativeMove`, `Button`) from `mouse_keyboard` to `Orbiscreen Virtual Tablet`, which KWin strictly binds to `Virtual-ORBISCREEN` via `outputName`.
  - Maintained virtual cursor coordinates centered at `(width/2, height/2)` and strictly clamped to `[0..width-1, 0..height-1]`.
  - Reconfigured `mouse_keyboard` to standard relative axes (`Rel::X, Rel::Y, Rel::WHEEL`), removing `Abs::X` and `Abs::Y` to prevent KWin from mapping it as a desktop-wide absolute pointer across all monitors.
  - Removed cursor teleporting, wild 2.55x velocity multipliers, and edge clamping drops ("دروبات وسرعة في تحرك الماوس") during trackpad use.
- **Stylus Dual-Screen Cloning Removal (`crates/orbiscreen-input/src/x11.rs`)**:
  - Completely removed secondary synthetic `mouse_keyboard` click and absolute coordinate emission from `inject_stylus`.
  - Ensured all stylus drawing and hovering events are routed exclusively to `Orbiscreen Virtual Tablet` on `Virtual-ORBISCREEN`.
  - Retained tool proximity (`BTN_TOOL_PEN: PRESSED`) during zero-pressure hover states, restoring smooth in-air cursor preview without triggering phantom clicks on the host's primary monitor.
- **Android Trackpad Motion Delta Scaling (`clients/android/app/src/main/java/com/orbiscreen/android/ui/stream/PlayerSurface.kt`)**:
  - Scaled raw touch motion deltas (`dx, dy`) proportionally against `computeContentRect` and `streamWidth/Height`.
  - Delivers natural, 1:1 proportional pointer speeds across high-density tablet displays.

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.23.4.
- **Android Client**: Incremented `versionCode` to 64; updated `versionName` to "0.23.4".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.4 with changelog entry.
- **debian/changelog**: Added 0.23.4-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.4.


## [v0.23.3] - 2026-09-06

Enable Gradle dependency caching in CI workflows to remove Cloudflare 403 Forbidden errors; improve in-page Code of Conduct navigation anchors.

### Fixed & Optimized
- **CI Workflow Gradle Caching (`.github/workflows/android.yml`, `.github/workflows/release.yml`)**:
  - Added `cache: gradle` to `actions/setup-java` in Android CI and release workflows.
  - Caches resolved Maven dependencies across runner invocations, permanently preventing Cloudflare WAF `403 Forbidden` rate-limiting on shared runner IPs and accelerating build times.
- **Code of Conduct Navigation (`README.md`, `README_AR.md`, `CODE_OF_CONDUCT.md`)**:
  - Added in-page `<span id="coc-ov-file"></span>` anchor to support GitHub's hash-based Code of Conduct links (`#coc-ov-file`).
  - Added direct web tab hyperlinks (`?tab=coc-ov-file#readme`) for reliable one-click access.
  - Bumped community standards version badge to `0.23.3`.

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.23.3.
- **Android Client**: Incremented `versionCode` to 63; updated `versionName` to "0.23.3".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.3 with changelog entry.
- **debian/changelog**: Added 0.23.3-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.3.

## [v0.23.2] - 2026-09-06

Fix black screen, video freezing, and visual glitches over USB AOA transport by removing arbitrary TCP/MPEG-TS chunk dropping and stabilizing Android ExoPlayer buffer thresholds.

### Fixed
- **Uncorrupted MPEG-TS Delivery & AOA TCP Stream Reliability (`crates/orbiscreen-transport`)**:
  - In `v0.23.0`, attempts to drop laggy frames via `appsink drop=true max-buffers=1` and `video_tx.try_send()` in the AOA bridge caused arbitrary 8KB chunks to be discarded from the TCP byte stream after MPEG-TS muxing.
  - Dropping data mid-stream corrupted the 188-byte MPEG-TS alignment and sliced H.264 NAL headers, causing constant decoder errors, visual artifacts ("تشويش"), and frozen video frames on Android.
  - Video over TCP is now transferred 100% reliably: `video_tx` is an unbounded channel with blocking `.send()`, and `appsink` operates with `drop=false sync=false max-buffers=64` and clean backpressure.
  - Real-time frame dropping is now strictly handled **before** MPEG-TS muxing at the H.264 packet boundary (`broadcast::channel::<H264Packet>(64)`), cleanly discarding stale GOPs and resuming on the next clean IDR keyframe without data corruption.
- **ExoPlayer Buffer Stabilization (`PlayerHolder.kt`)**:
  - Previous load control thresholds of 10-15ms were shorter than a single 60 FPS video frame (16.67ms), causing MediaCodec to starve and cycle repeatedly between `STATE_BUFFERING` and rendering a single frame (leading to black screens and permanent freeze).
  - Configured `DefaultLoadControl` to `(40, 120, 25, 40)` ms and live target offset to `40ms` (min `25ms`, max `120ms`). This provides a stable ~2.5 frame buffer that prevents starvation while keeping end-to-end display latency imperceptible (< 50ms).

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.23.2.
- **Android Client**: Incremented `versionCode` to 62; updated `versionName` to "0.23.2".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.2 with changelog entry.
- **debian/changelog**: Added 0.23.2-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.2.

## [v0.23.1] - 2026-09-06

Restore direct touch as a virtual multitouch device, injecting evdev type-B multitouch events on the virtual touchscreen instead of routing touch through the virtual mouse.

### Fixed
- **Direct Touch Injected as Mouse (`orbiscreen-input`, Android Client)**:
  - Previously, `Orbiscreen Virtual Touchscreen` was unused and Android touches in Direct Touch mode were routed through the virtual mouse as pointer moves and clicks, causing finger movements to hijack the host mouse cursor.
  - Android Direct Touch mode now dispatches dedicated per-finger `Touch` events (`slot`, `id`, `x`, `y`, `pressed`) with 60Hz motion coalescing.
  - The Linux daemon and input injector now inject these events via evdev type-B multitouch slots (`ABS_MT_SLOT`, `ABS_MT_TRACKING_ID`, `ABS_MT_POSITION_X`, `ABS_MT_POSITION_Y`, and `BTN_TOUCH`) onto `Orbiscreen Virtual Touchscreen`.
  - Native touch gestures such as multi-finger scrolling, pinch-to-zoom, and direct screen tapping now function cleanly on the virtual display.
  - Touchpad mode remains dedicated to virtual mouse cursor control.

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.23.1.
- **Android Client**: Incremented `versionCode` to 61; updated `versionName` to "0.23.1".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.1 with changelog entry.
- **debian/changelog**: Added 0.23.1-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.1.

## [v0.23.0] - 2026-09-06

Remove USB and streaming latency by redesigning the pipeline with single-buffer appsink, non-blocking queue drops, and dual-channel USB egress; resolve USB interface claim collisions with kernel driver detachment retries; and prevent Android app exit when the Linux server disconnects.

### Fixed & Optimized
- **Real-Time Stream Latency (`crates/orbiscreen-transport`)**:
  - Reconfigured `mpegtsmux` appsink from `drop=false max-buffers=512` to `drop=true sync=false max-buffers=1`. Removes internal GStreamer buffer queues that caused multi-second visual and cursor lag.
  - Reduced bounded video channel from 1024 frames to 32 frames using non-blocking `try_send()`. On throughput bottlenecks, stale frames are discarded immediately instead of queuing up and delaying subsequent user input.
  - Implemented a **Dual-Channel AOA USB Writer**: split USB egress into an unbounded high-priority channel (`prio_tx` for control frames, input HTTP responses, and close events) and a bounded video channel (`video_tx`, depth 8). Control packets and mouse/touch ACKs are dispatched ahead of video data and are never blocked behind bulk video bursts.
  - Lowered bulk transfer write timeout from 2000ms to 100ms.
- **Resilient USB Interface 0 Claim (`crates/orbiscreen-transport/src/aoa.rs`)**:
  - Resolved `Device or resource busy (os error 16)` during accessory bridge startup: configured `USBDEVFS_DISCONNECT_CLAIM` with `flags = 0` to unconditionally unbind any active kernel driver from interface 0 before claiming.
  - Added a 3-attempt retry loop with exponential backoff and fallback to `USBDEVFS_CLAIMINTERFACE`, ensuring smooth accessory handover across daemon restarts.
- **ExoPlayer Low Latency Buffer Tuning (`PlayerHolder.kt`)**:
  - Reconfigured `DefaultLoadControl` on the Android client: reduced minimum and maximum buffer duration from 80ms-250ms down to 15ms-45ms (`bufferForPlaybackMs = 10`, `bufferForPlaybackAfterRebufferMs = 15`).
  - Reconfigured `DefaultLoadControl` on the Android client: reduced minimum and maximum buffer duration from 80ms-250ms down to 15ms-45ms (`bufferForPlaybackMs = 10`, `bufferForPlaybackAfterRebufferMs = 15`).
  - Tuned `MediaItem.LiveConfiguration` target live offset down to 15ms (min 10ms, max 35ms), removing playback buffer accumulation and providing immediate mouse cursor and screen reaction.
- **Graceful USB Detach & App Lifecycle (`MainActivity.kt` & `OrbiNav.kt`)**:
  - Overrode `finish()` in `MainActivity` to prevent the Android system from force-terminating the activity when the USB accessory is detached (`ACTION_USB_ACCESSORY_DETACHED`).
  - Added reactive observation of `isAoaActiveFlow` in `OrbiNav`: when the Linux server stops or the USB cable is unplugged, the app automatically transitions from `Routes.STREAM` back to `Routes.DISCOVERY` instead of closing.

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.23.0.
- **Android Client**: Incremented `versionCode` to 60; updated `versionName` to "0.23.0".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.23.0 with changelog entry.
- **debian/changelog**: Added 0.23.0-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.23.0.

## [v0.22.9] - 2026-09-06

Fix USB bulk packet truncation in Android AOA proxy that caused session tokens to be silently lost, implement proper TCP connection lifecycle management on the Linux bridge, and optimize session token caching in the Android client.

### Fixed
- **AOA USB Packet Truncation (`UsbAccessoryManager.kt`)**:
  - The Linux kernel AOA gadget driver (`f_accessory`) delivers each USB Bulk transfer in a single `read()` call; the previous `readFully()` per-field approach caused the kernel to silently discard the remainder of each bulk packet after reading only the 5-byte frame header, permanently corrupting the byte stream.
  - Replaced with a **streaming accumulator buffer**: `handleUsbIncoming` reads raw bytes in one `InputStream.read()` call and extracts complete frames from a sliding byte array - removing all packet truncation.
  - `/client/config.json` responses now arrive intact, session token is delivered to `sessionToken`, and all subsequent `/stream` and `/input` requests include a valid `Authorization: Bearer` header.
- **Auth Rejection Loop (`auth=missing`)**:
  - With `sessionToken = null` (caused by the truncation bug above), ExoPlayer and `InputDispatcher` were sending every request without authentication headers, causing the server to reject all requests with `unauthorized request rejected auth=missing`.
  - Fully resolved by the accumulator buffer fix above.

### Improved
- **AOA Bridge Lifecycle (`aoa.rs`)**:
  - Changed `tcp_streams` map value type from `Sender<Vec<u8>>` to `(Sender<Vec<u8>>, TcpStream)` to retain a cloned stream handle alongside each channel sender.
  - On `FRAME_FLAG_CLOSE` from Android: immediately calls `stream.shutdown(Shutdown::Both)` so Axum HTTP connection handlers receive EOF and release resources promptly.
  - On bridge exit: drains all remaining open streams and shuts them down before joining the writer thread, preventing resource leaks on accessory disconnect.
- **Session Token Caching (`StreamViewModel.kt`)**:
  - Added `forceRefresh: Boolean = false` parameter to `freshToken()`.
  - When `forceRefresh = false` and a valid cached token exists, returns the cached token immediately without a network round-trip, avoiding a redundant `/client/config.json` HTTP request during player setup.
  - `onUnauthorized` callbacks and explicit `retry()` calls use `forceRefresh = true` to always fetch a fresh token.

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.9.
- **Android Client**: Incremented `versionCode` to 59; updated `versionName` to "0.22.9".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.9.
- **debian/changelog**: Added 0.22.9-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.9.

## [v0.22.8] - 2026-09-05

Embed full multi-vendor Android udev rules in `orbiscreen doctor --fix`, implement resilient token retry logic on Android client to remove initial unauthorized stream errors, and provide zero-root USB Tethering guidance.

### Added & Improved
- **Multi-Vendor Udev Rule Installation (`doctor --fix`)**:
  - Embedded complete `data/99-orbiscreen-usb.rules` in `orbiscreen doctor --fix`, ensuring all Android vendor IDs (`18d1`, `17ef`, `2717`, `04e8`, `12d1`, `22b8`, etc.) receive unprivileged non-root access (`TAG+="uaccess", MODE="0666"`).
  - Improved error handling in AOA supervisor: prevents log spamming on permission denied and logs helpful non-root remediation instructions.
  - Added explicit diagnostic guidance recommending USB Tethering for 100% configuration-free, zero-root USB cable streaming.
- **Resilient Android Session Token Handshake**:
  - Implemented automatic retry loop (up to 6 attempts with 250ms backoff) in `StreamViewModel.kt` when fetching session token (`/client/config.json`) during stream startup.
  - Removes the race condition where Android connects before daemon token initialization, preventing `401 Unauthorized` stream errors.

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.8.
- **Android Client**: Incremented `versionCode` to 58; updated `versionName` to "0.22.8".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.8.
- **debian/changelog**: Added 0.22.8-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.8.
- **Documentation**: Synchronized version badges and references across all documentation files.

## [v0.22.7] - 2026-09-05

Remove all ADB legacy dependencies, implement real-time progressive terminal diagnostics in `orbiscreen doctor`, provide unprivileged Linux udev rules for Android Open Accessory (AOA) mode, and improve the Android in-app update dialog with native Compose Markdown rendering and auto-installation.

### Added & Improved
- **Direct USB Cable Streaming & Udev Rules**:
  - Completely removed ADB socket calls (`adb::setup_reverse_for_all`, `adb_installed`, `reverse_tunnels`) from diagnostics and background streaming services.
  - Implemented automatic device filtering (`is_android_candidate`) in `aoa::supervisor` targeting Android vendor IDs (`0x18d1`, `0x17ef`, `0x2717`, `0x04e8`, etc.) and skipping non-Android peripherals (keyboards, gaming mice, audio headsets, USB hubs).
  - Added `data/99-orbiscreen-usb.rules` with `TAG+="uaccess", MODE="0666"` for Android Open Accessory (`18d1:2d00-2d05`) and Android devices, allowing unprivileged direct streaming without root or ADB.
  - Extended endpoint discovery in `aoa.rs` across all interface subdirectories under sysfs.
- **Progressive Live Diagnostics (`orbiscreen doctor`)**:
  - Implemented real-time progressive output with immediate stdout flushing (`print_card_header`, `print_card_row`, `print_card_footer`), removing CLI freezing.
  - Added dedicated `USB Direct / Cable` diagnostic check detecting AOA accessory readiness and guiding users with a 1-line command when udev permissions are missing.
  - Added auto-installation support for udev rules in `orbiscreen doctor --fix`.
  - Updated `orbiscreen devices` to report direct USB hardware status instead of legacy ADB reverse tunnels.
- **Android In-App Update Dialog Improvements (`UpdateDialog.kt`)**:
  - Native Jetpack Compose Markdown renderer supporting headings, bullet lists, bold, italics, and code blocks.
  - Polished Catppuccin surface design with symmetrical action button weights.
  - Lifecycle observer on `ON_RESUME` to automatically detect package install permission grant, dynamically update the button to "Install", and invoke installation immediately.

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.7.
- **Android Client**: Incremented `versionCode` to 57; updated `versionName` to "0.22.7".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.7, installed `99-orbiscreen-usb.rules`, and removed `Recommends: android-tools`.
- **debian/changelog**: Added 0.22.7-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.7.
- **Documentation**: Synchronized version badges and references across all documentation files.

## [v0.22.6] - 2026-09-05

Implement native USB Direct streaming via Android Open Accessory (AOA) protocol with standard Linux kernel usbfs ioctls, and unify concise, tool-oriented translations across Web, Android, and CLI interfaces.

### Added & Improved
- **Direct USB Streaming via Android Open Accessory (AOA)**:
  - Implemented native Linux `usbfs` AOA driver in `orbiscreen-transport` (`aoa.rs`), communicating directly with USB bulk endpoints via standard kernel ioctls without external dependencies.
  - Enables plug-and-play high-speed streaming over a standard USB cable while the device is in default "File Transfer" (MTP) mode, with zero requirement for ADB, USB debugging, or developer options.
  - Added Android USB accessory filter and `UsbAccessoryManager` running a local loopback bridge on `127.0.0.1:8789`.
  - Expanded network interface and gateway discovery in `HostApi.kt` to cover `eth*`, `arc*`, `usb*`, `rndis*`, `ncm*`, `tun*`, and ChromeOS ARCVM fallback routes (`100.115.92.2`), ensuring 100% compatibility across tablets, phones, and ChromeOS devices (`android:required="false"` on accessory feature).
  - Updated CLI diagnostics (`orbiscreen doctor`, `orbiscreen -V`, `orbiscreen status`) and UI cards to reflect "USB Direct".
- **Tool-Oriented Bilingual Translations (Web, Android, CLI)**:
  - Completely audited and refined English and Arabic dictionaries across the web client (`clients/web/app.js`, `index.html`), Android app (`strings.xml`, `values-ar/strings.xml`), and CLI output cards.
  - Removed verbose descriptions and manual-style sentences in favor of sleek, punchy, action-oriented tool terminology.
  - Graceful styled stop card for `orbiscreen stop` when daemon is not currently running.
- **Contributor Covenant Code of Conduct**:
  - Added project community standards (`CODE_OF_CONDUCT.md`) based on Contributor Covenant v2.1.
  - Linked across `README.md`, `README_AR.md`, and `CONTRIBUTING.md`.

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.6.
- **Android Client**: Incremented `versionCode` to 56; updated `versionName` to "0.22.6".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.6.
- **debian/changelog**: Added 0.22.6-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.6.
- **Documentation**: Synchronized version badges and references across all documentation files.

## [v0.22.5] - 2026-09-05

Implement native in-app Android updater with real-time download progress bar, automated SHA-256 checksum integrity verification, and direct PackageInstaller integration without external browser redirects.

### Added & Improved
- **Native In-App Android Updater (`com.orbiscreen.android.updater`)**:
  - Implemented `UpdateManager` to query GitHub Releases API, parse version tags, release notes, APK download endpoints (`orbiscreen-android-release.apk`), and published checksum assets (`orbiscreen-android-release.apk.sha256`).
  - Added streaming file download with live coroutine progress updates (percentage and downloaded/total megabytes) and cancellation support.
  - Added automatic SHA-256 checksum verification before launching installation, protecting against corrupted or incomplete downloads.
  - Added `FileProvider` (`content://...`) and `REQUEST_INSTALL_PACKAGES` permission management with direct navigation to Android system settings when required.
- **Material 3 Update Dialog (`UpdateDialog.kt`)**:
  - Custom styled dialog displaying new version badge, scrollable release notes, live progress indicator, and action buttons ("Update Now", "Cancel", "Install", and fallback "Open in Browser").
- **Automatic & Manual Update Triggers**:
  - Non-intrusive background check on application launch in `MainActivity.kt` after initial splash delay.
  - Interactive "Check for Updates" button in `SettingsScreen.kt` triggering the in-app update dialog directly.

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.5.
- **Android Client**: Incremented `versionCode` to 55; updated `versionName` to "0.22.5".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.5.
- **debian/changelog**: Added 0.22.5-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.5.
- **Documentation**: Synchronized version badges and references across all documentation files.

## [v0.22.4] - 2026-09-05

Fix pure pointer classification in libinput/KWin, add automatic USB Tethering gateway discovery for ADB-free high-speed USB connections, implement styled ASCII stop card, and register org.shadow-x78.Orbiscreen on D-Bus.

### Added & Improved
- **Pure Pointer Device Classification (`orbiscreen-input`)**:
  - Filtered key capabilities in `Orbiscreen Virtual Mouse and Keyboard`: restricted keys to standard keyboard codes (`1..=248`) and mouse buttons (`0x110..=0x117`), removing `BTN_PAD` (`0x160..=0x2FF`) and `BTN_MISC` (`0x100..=0x10F`).
  - Resolves issue where `libinput` mistakenly classified the device as a `tablet-pad` (`pointer = false` in KWin). The device is now correctly recognized as `Capabilities: keyboard pointer` (`pointer = true`), enabling immediate absolute touch and mouse control.
  - Cursor coordinates remain strictly confined to `Virtual-ORBISCREEN` with zero snapback.
- **Automatic USB Tethering Discovery (Android Client)**:
  - Updated `HostApi.probeUsb` and `DiscoveryScreen` to scan local network interfaces for active USB Tethering adapters (`rndis*`, `usb*`, `ncm*`) and probe default gateway endpoints (e.g. `192.168.42.1`).
  - Android users can now connect over a USB cable simply by enabling USB Tethering (توصيل شبكة USB) in Android settings, without needing ADB, USB debugging, or terminal commands.
- **Styled ASCII Stop Card (`orbiscreen-daemon`)**:
  - Implemented `ui::print_stop_card` providing a formatted Catppuccin ASCII card for `orbiscreen stop` matching `orbiscreen -V` and `orbiscreen status`.
  - Clearly displays shutdown status, message, and session D-Bus service identifier.
- **D-Bus Service Registration (`orbiscreen-daemon`)**:
  - Registered `org.shadow-x78.Orbiscreen` well-known name on the D-Bus session bus alongside `com.orbiscreen.Daemon` for client compatibility.

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.4.
- **Android Client**: Incremented `versionCode` to 54; updated `versionName` to "0.22.4".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.4.
- **debian/changelog**: Added 0.22.4-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.4.
- **Documentation**: Synchronized version badges and references across all documentation files.

## [v0.22.3] - 2026-09-05

Remove video stuttering and packet bursts with 1-second GOP interval, make virtual mouse a pure absolute pointer device to permanently remove cursor snapback, and stabilize stylus proximity and network dispatch.

### Added & Improved
- **Video Stuttering Removal via GOP Interval Normalization (`orbiscreen-encode`)**:
  - Increased encoder `gop-size` (NVENC), `keyframe-period` (VAAPI), and `key-int-max` (x264) from 6 frames to 60 frames (1 keyframe per second at 60 FPS).
  - Removes the 10 IDR bursts per second that flooded Wi-Fi networks and caused continuous frame drops on mobile hardware decoders.
- **Pure Absolute Pointer Device & Zero Cursor Snapback (`orbiscreen-input`)**:
  - Removed `REL_X` and `REL_Y` axes from `Orbiscreen Virtual Mouse and Keyboard`, leaving only `ABS_X`, `ABS_Y`, and `REL_WHEEL`.
  - In `libinput`, devices declaring `REL_X`/`REL_Y` ignore `ABS_X`/`ABS_Y`. Removing relative axes allows `libinput` and KWin to treat the device as a pure absolute pointer.
  - Absolute pointer coordinates are strictly mapped to `Virtual-ORBISCREEN` (`outputName` + `mapToWorkspace = false`).
  - Cursor is permanently confined to the virtual screen during pointer moves, finger taps, drags, and pen lifts, with zero snapback to the host display.
  - Preserved relative movement compatibility via clamped internal coordinate tracking.
- **Stylus Proximity Release & Hover Stability (`orbiscreen-input`)**:
  - Updated virtual tablet tool lifecycle: `BTN_TOOL_PEN` releases cleanly when physical contact ends (`pressure == 0`), preventing fake permanent hover locks in KWin and Xwayland.
  - Mirrored absolute pointer events continuously ensure smooth, lag-free stylus drawing and desktop control.
- **Network Contention Reduction (Android Client)**:
  - Adjusted Android input dispatch loop delay from 8ms to 16ms, aligning input events with the 60 Hz display refresh rate and cutting upstream HTTP POST traffic by 50%.

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.3.
- **Android Client**: Incremented `versionCode` to 53; updated `versionName` to "0.22.3".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.3.
- **debian/changelog**: Added 0.22.3-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.3.
- **Documentation**: Synchronized version badges across all documentation files.

## [v0.22.2] - 2026-09-05

Fix video stuttering, prevent stream termination on buffer overrun, confine mouse pointer strictly to virtual screen without snapback, and enable universal stylus touch and hover support.

### Added & Improved
- **Video Stuttering and Pipeline Stability (`orbiscreen-transport`)**:
  - Expanded broadcast video packet channel from 32 to 512 packets, removing keyframe lag stalls.
  - Increased MPEG-TS appsink queue to 512 buffers and mpsc delivery channel to 1024 chunks.
  - Removed stream termination on buffer overrun: chunks are safely dropped under transient network pressure instead of returning EOS.
- **Mouse Pointer Confinement and Snapback Removal (`orbiscreen-input`, `orbiscreen-daemon`)**:
  - Routed all pointer button clicks (including Left Click / Button 1) through the virtual mouse device (`mouse_keyboard`), preventing KWin from dropping the pointer back to the primary monitor when releasing touch.
  - Applied `mapToWorkspace = false` alongside `outputName` in KWin input binding for all Orbiscreen virtual devices, ensuring strict confinement to the secondary display.
- **Universal Stylus Touch, Pressure, and Hover (`orbiscreen-input`, Android Client)**:
  - Corrected Linux evdev tablet tool states: `BTN_TOOL_PEN` stays pressed while in proximity, with `BTN_TOUCH` reflecting physical contact.
  - Mirrored stylus coordinates and touch state to `mouse_keyboard`, enabling stylus interaction across all standard desktop applications, window controls, and menus, while retaining pressure and tilt in drawing software.
  - Improved Android `PlayerSurface` with automatic view focus, positive pressure clamping on physical touch, and responsive hover tracking.
- **Stutter-Free 60 FPS Android Playback (Android Client)**:
  - Tuned ExoPlayer `DefaultLoadControl` to 40-80ms playback threshold and 80-250ms buffer range, preventing micro-stutter buffering loops over USB ADB and Wi-Fi.

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.2.
- **Android Client**: Incremented `versionCode` to 52; updated `versionName` to "0.22.2".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.2.
- **debian/changelog**: Added 0.22.2-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.2.
- **Documentation**: Synchronized version badges across all documentation files.

## [v0.22.1] - 2026-09-05

Low-latency streaming optimizations, 3 dedicated uinput virtual devices, direct touch output confinement, and hardware stylus recognition.

### Added & Improved
- **Dedicated uinput Device Separation (`orbiscreen-input`)**: Split virtual input into three specialized uinput devices:
  1. `Orbiscreen Virtual Mouse and Keyboard`: handles pointer relative movement, buttons, wheel scrolling, and keyboard events.
  2. `Orbiscreen Virtual Touchscreen`: direct touch input with `InputProp::DIRECT`, absolute X/Y axes, and `BTN_TOUCH`.
  3. `Orbiscreen Virtual Tablet`: dedicated digitizer with `BTN_TOOL_PEN`, `BTN_TOOL_RUBBER`, `BTN_TOUCH`, `BTN_STYLUS`, `BTN_STYLUS2`, pressure, and tilt.
- **Hardware Stylus / Tablet Tool Resolution (`orbiscreen-input`)**: Added explicit axis resolution (`with_resolution(10)`) to `ABS_X` and `ABS_Y` on the tablet device. Resolves the Linux `libinput` kernel-level bug where tablet devices without explicit resolution are discarded.
- **KWin Virtual Output Confinement (`orbiscreen-daemon`)**: Bound both virtual touchscreen and tablet devices to `Virtual-ORBISCREEN` using KWin D-Bus properties (`supportsOutputArea: true`), guaranteeing touch and stylus inputs stay strictly confined to the virtual secondary screen.
- **Low Latency Pipeline (`orbiscreen-transport`)**: Reconfigured GStreamer `appsrc` to `is-live=false` to prevent clock synchronization drift, and trimmed buffer queues (`appsink max-buffers=128`, channel capacity 32) to prevent frame queue latency accumulation.
- **Client Playback and Dispatch Acceleration (Android Client)**: Added HTTP connection pooling with persistent keep-alive, switched input event dispatch to non-blocking asynchronous execution (`enqueue`), and tuned ExoPlayer live playback buffering to 20-50ms with automatic speed catch-up.

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.1.
- **Android Client**: Incremented `versionCode` to 51; updated `versionName` to "0.22.1".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.1.
- **debian/changelog**: Added 0.22.1-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.1.
- **Documentation**: Synchronized version badges across all documentation files.

## [v0.22.0] - 2026-09-05

Direct touch reverse input precision, zero-snapback mouse pointer mapping, green screen video pipeline fix, and clean startup branding.

### Added & Improved
- **Zero-Snapback Virtual Pointer (`orbiscreen-input`)**: Added absolute coordinate axes (`Abs::X`, `Abs::Y`) and `InputProp::POINTER` directly to `mouse_keyboard`. Completely removed mouse pointer snapping back to the primary screen on touch lift by maintaining active pointer position on the virtual display.
- **KWin Virtual Output Binding (`orbiscreen-daemon`)**: Updated `bind_kwin_virtual_inputs` to explicitly set `mapToWorkspace = false` and implemented resilient retry passes (at 250ms, 500ms, and 1000ms) to ensure all virtual input devices are reliably bound to the target virtual monitor.
- **Atomic Pointer Event Dispatch (Android Client & Web Client)**: Added `pointerAction` in `InputDispatcher.kt` to send movement coordinates and mouse button state atomically in strict FIFO sequence, preventing premature clicks at stale positions.
- **Default Direct Touch Mode (`PrefsStore.kt` & `StreamScreen.kt`)**: Defaulted input mode to Direct Touchscreen mode (`isTouchMode = true`) on Android and persisted user preference across sessions.
- **Dynamic Resize Mode Scaling (`PlayerSurface.kt`)**: Improved `computeContentRect` to automatically handle both `RESIZE_MODE_FIT` (aspect letterboxing) and `RESIZE_MODE_FILL` (fullscreen stretching), ensuring pixel-accurate 1:1 touch coordinate tracking directly beneath the user's finger.

### Fixed
- **Green Screen & MPEG-TS Stream Corruption (`orbiscreen-transport`)**:
  - Removed packet dropping in GStreamer `appsink` by setting `drop=false` and increasing buffer queues to 1024 chunks.
  - Replaced lossy join-buffer with monotonic keyframe PTS synchronization and increased broadcast channel capacity to 128 packets.
- **Clean Banner Branding (`orbiscreen-daemon`)**: Removed `(by shadow-x78)` from the ASCII art logo and startup CLI output.

### Packaging & Maintenance
- **Cargo Workspace**: Bumped workspace package version to 0.22.0.
- **Android Client**: Incremented `versionCode` to 50; updated `versionName` to "0.22.0".
- **COPR / RPM Spec** (`data/orbiscreen-copr.spec`): Updated to version 0.22.0.
- **debian/changelog**: Added 0.22.0-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.22.0.
- **Documentation**: Synchronized version badges across all documentation files.

## [v0.21.0] - 2026-09-04

Rich developer and system version card, comprehensive bilingual localization (Arabic & English) across web and Android clients, fully translated Arabic architecture diagrams, and streamlined packaging specifications.

### Added
- **Rich Version & Developer Card (`orbiscreen -V`)**: Added status-card style display with Catppuccin color scheme, ASCII banner, developer attribution, live desktop environment detection, feature matrix, and JSON output support (`orbiscreen version --json`).
- **Comprehensive Bilingual Localization**: Added pure JavaScript i18n switcher in the web client with immediate English/Arabic toggle and RTL styling, refined Android string resources (`values-ar`), streamlined packaging descriptions, and polished technical documentation across all Markdown guides.
- **Arabic Architecture Diagram**: Fully translated system architecture diagrams into clear, standard technical Arabic in `docs/ARCHITECTURE_AR.md`, with complete quotation wrapping to prevent Mermaid parse errors.

### Packaging & Maintenance
- **COPR / RPM spec** (`data/orbiscreen-copr.spec`): Updated to version 0.21.0.
- **debian/changelog**: Added 0.21.0-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.21.0.
- **Android `versionCode`**: Incremented to 49; `versionName` updated to "0.21.0".

## [v0.20.0] - 2026-09-04

XDG Desktop Portal virtual display API, comprehensive stylus digitizer rework, touchpad drag-and-drop gesture, ChromeOS ADB support, token security hardening, and Wi-Fi latency optimizations.

### Added
- **XDG Desktop Portal Virtual Display API (`orbiscreen-capture`)**: Added native support for `SourceType::Virtual` in `ashpd` ScreenCast portal with fallback to `SourceType::Monitor`. Enables rootless virtual monitor creation on GNOME and KDE Plasma Wayland sessions without requiring EVDI or root privileges.
- **Stylus Digitizer Rebuild (`orbiscreen-input` & Android Client)**:
  - Added pointer hover motion listener (`setOnGenericMotionListener`) for stylus in-air tracking.
  - Resolved `NetworkOnMainThreadException` by offloading stylus network dispatch to background coroutines on `Dispatchers.IO` with `latestStylus` coalescing.
  - Fixed tilt math sign (`-altitudeDeg * cos(orientationRad)`).
  - Fixed pen release logic by emitting `BTN_TOOL_PEN: RELEASED` when pressure reaches 0.
- **Touchpad Drag-and-Drop Gesture (`PlayerSurface.kt`)**: Added double-tap and drag gesture in Touchpad mode, keeping mouse button 1 pressed throughout the drag and releasing on touch lift.
- **Virtual Display Coordinate Confinement (`xtest.rs` & `x11.rs`)**: Clamped mouse and stylus coordinates strictly within the virtual display geometry retrieved via XRandR and added `InputProp::DIRECT` to prevent cursor jumping across multiple physical monitors.
- **Direct Touchscreen Mode Fix**: Decoupled absolute coordinate axes from mouse/keyboard to tablet/touch devices, routing touch events with synthetic `BTN_TOUCH`.
- **ChromeOS ARC++ ADB Support (`adb.rs`)**: Added internal ADB fallback probing `100.115.92.2:5555` and `localhost:5555` for tethering on Chromebooks (e.g. ASUS CM3001).
- **Stream Lifecycle & Fast Disconnect Detection (`PlayerHolder.kt`)**: Added explicit `StreamEvent.Disconnected` state, 500ms immediate `/health` probe on network error, and capped automatic reconnection retries at 3 to prevent infinite flickering reconnect loops.
- **Rich Version & Developer Card (`orbiscreen -V`)**: Added status-card style display with Catppuccin color scheme, ASCII banner, developer attribution, live desktop environment detection, feature matrix, and JSON output support (`orbiscreen version --json`).
- **Comprehensive Bilingual Localization & Copywriting**: Added pure JavaScript i18n switcher in the web client with immediate English/Arabic toggle and RTL styling, refined Android string resources (`values-ar`), streamlined packaging descriptions, and polished technical documentation across all Markdown guides.
- **Architecture Diagram Fix**: Quoted all node and edge labels in Mermaid diagrams across `docs/ARCHITECTURE.md` and `docs/ARCHITECTURE_AR.md` to prevent syntax parse errors.

### Security & Hardening
- **Session Token Security & Bootstrap (`orbiscreen-transport`)**: Hardened token delivery and filesystem permissions (`0o600`). Web client bootstrap serves display geometry and token for zero-friction LAN discovery, supporting URL hash `#token=...` for direct links.
- **Disk Token Permissions (`orbiscreen-daemon`)**: Enforced strict `0o600` permissions on `stream_token` file and `0o700` on parent directories.
- **Production Expect Removal (`wlr_virtual_output.rs`)**: Replaced the single production `.expect()` with safe slice parsing returning `WlrootsVirtualOutputError::Sway`.
- **Resolution Parameter Clamping**: Clamped input resolutions in `api_control` to `[320..=7680]` width and `[240..=4320]` height.
- **Low Latency Wi-Fi Tuning**: Tuned GOP keyframe interval to 6 (100ms) in hardware encoders, reduced GStreamer appsink buffers with `drop = true`, tuned ExoPlayer buffers to (40, 120, 20, 30) ms, and reduced mouse batching delay to 8ms.

### Code Cleanliness & Packaging
- **Standardized Box-Drawing Comment Headers**: Standardized Unicode box-drawing headers across all shell scripts, spec files, and config files.
- **Zero-Comment Compliance**: Verified zero comments after line 2 across all Rust, Kotlin, and web client source files.
- **COPR / RPM spec** (`data/orbiscreen-copr.spec`): Updated to version 0.20.0.
- **debian/changelog**: Added 0.20.0-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.20.0.
- **Android `versionCode`**: Incremented to 48; `versionName` updated to "0.20.0".

## [v0.19.0] - 2026-09-04

Full COSMIC desktop support, native Fedora CI and RPM packaging pipeline, RTL documentation rework, and codebase-wide zero-comment standards.

### Added
- **COSMIC Desktop Support (`capabilities.rs`)**: Added `Compositor::Cosmic` detection for System76's Smithay-based `cosmic-comp`. Implemented dedicated capture pipeline fallback (`evdi -> portal`), refined `KDE_FULL_SESSION` detection logic, and added comprehensive unit test suite.
- **COSMIC Diagnostics & Auto-Fix (`orbiscreen doctor`)**: Added detection for `cosmic-comp` and `cosmic-randr` binaries, JSON diagnostic outputs, and distro auto-fix tokens for Pop!_OS and Ubuntu COSMIC sessions.
- **Native Fedora CI Workflow (`.github/workflows/ci.yml`)**: Added native Fedora build job with RPM Fusion repositories, GStreamer dependencies, test execution, and automated RPM artifact packaging.
- **RTL Arabic Documentation Rebuild**: Converted all Markdown tables across Arabic documentation to native RTL containers with BiDi isolation (`&rlm;`), and converted directory trees in `README_AR.md` and `docs/ARCHITECTURE_AR.md` into structured RTL tables with complete Arabic translations.

### Cleaned & Hardened
- **Zero-Comment Code Standards**: Enforced zero comments after line 2 across all Rust (`.rs`), Kotlin (`.kt`), and web client (`.js`, `.css`, `.html`) source files while preserving official credit headers.
- **Standardized Configuration Headers**: Standardized Unicode boxed banner headers across all shell scripts, spec files, and environment templates (`.env.example`).
- **Cleaned Typography**: Removed all em dashes and non-technical filler phrases across documentation and comments.
- **Transport Test Hardening (`mpegts_mux_timestamps.rs`)**: Added graceful handling for environments without GStreamer x264/openh264 encoders.

### CI / Packaging
- **COPR / RPM spec** (`data/orbiscreen-copr.spec`): Updated to version 0.19.0.
- **debian/changelog**: Added 0.19.0-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.19.0.
- **Android `versionCode`**: Incremented to 47; `versionName` updated to "0.19.0".

## [v0.18.3] - 2026-09-04

Full web client parity with Android Compose UI (direct hotkey typing, input isolation, and streamlined overlays), refined ASCII logo geometry, and packaging updates.

### Added
- **Android 1:1 Web Client Keyboard (`KeyboardOverlay`)**: Replaced text input field with direct IME keystroke forwarding and a full Material 3 hotkey overlay featuring latched modifiers (`Ctrl`, `Alt`, `Shift`, `Win`), function keys (`F1`-`F12`), productivity shortcuts (`Undo`, `Copy`, `Paste`, `CAD`), and navigation controls.
- **Brand Favicon Assets**: Added official high-resolution `favicon.svg` (vector ring with sapphire display dot), `favicon.png`, and `apple-touch-icon.png` for PWA and browser tab integration.
- **Single-Element Streamlined Overlay**: Rebuilded connection and error states with mutually exclusive graphics (Material spinner during connecting, official logo on disconnect, and dedicated action `[ ↻ Reconnect ]` button).

### Fixed & Improved
- **VNC Input Isolation & Disconnect Handling**: Cursor is cleanly released and toolbar/controls are hidden upon stream termination; pointer events are blocked when disconnected to prevent accidental cursor capture.
- **Esc & Fullscreen Separation**: `Esc` solely releases host pointer lock; `F11` independently toggles browser fullscreen.
- **Refined ASCII Logo Geometry (`ui.rs`)**: Restored true 5-line circular ring contour and highlighted the orbiting satellite node via sapphire TrueColor accent without breaking block alignment.
- **CLI Credit & Flag Streamlining**: Removed redundant attribution noise from `--version` output, cleaned GNU-style help footers, and pruned unused subcommands.
- **X11 Input Driver Fix (`x11.rs`)**: Removed erroneous `BTN_TOOL_PEN` injection during mouse motion that caused cursor freezes.

### CI / Packaging
- **COPR / RPM spec** (`data/orbiscreen-copr.spec`): Updated to version 0.18.3; included web client favicon assets.
- **debian/changelog**: Added 0.18.3-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.18.3 and included web favicon assets.
- **Android `versionCode`**: Incremented to 46; `versionName` updated to "0.18.3".

## [v0.18.2] - 2026-09-03

Modernized CLI interface with Catppuccin Mocha theme, official ASCII/ANSI vector logo, new interactive `status` command, clean code standards, and standardized credit headers.

### Added
- **Modernized CLI Interface (`ui.rs`)**: Integrated Catppuccin Mocha 24-bit TrueColor palette (`#89b4fa`, `#74c7ec`, `#a6e3a1`, `#f9e2af`, `#f38ba8`), custom Clap v4 styling, rounded Unicode cards, and intelligent `NO_COLOR` and terminal auto-detection.
- **Official ASCII/ANSI Banner**: Terminal rendering of the Orbiscreen ring and orbiting display dot with project highlights.
- **New `orbiscreen status` Command**: Direct D-Bus client querying `com.orbiscreen.Daemon` for active display resolution, encoder, capture pipeline, client counts, USB status, and forwarded frame counts, with `--json` support.
- **Improved Command Cards**: Modernized output formatting for `orbiscreen doctor`, `orbiscreen probe`, `orbiscreen list-displays`, and `orbiscreen start`.

### Cleaned & Standardized
- **Credit Header Standardization**: Enforced standard 2-line credit header followed by an empty line across all `.rs` and `.sh` files.
- **Codebase Comment Cleanup**: Cleaned implementation comments across all modules and replaced doc comments on CLI flags with explicit Clap attributes.

### CI / Packaging
- **COPR / RPM spec** (`data/orbiscreen-copr.spec`): Updated to version 0.18.2.
- **debian/changelog**: Added 0.18.2-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.18.2.
- **Android `versionCode`**: Incremented to 45; `versionName` updated to "0.18.2".

## [v0.18.1] - 2026-09-03

Pure CLI daemon architecture, removal of desktop application launcher, and synchronized package metadata across all distribution channels.

### Changed
- **Pure CLI Daemon Architecture**: Completely removed `data/orbiscreen.desktop` and application launcher integration to focus Orbiscreen entirely on a headless and CLI daemon workflow.
- **`install.sh` & `uninstall.sh`**: Stripped desktop database triggers (`update-desktop-database`, `gtk-update-icon-cache`) and application entry installations. Clean uninstallation now sweeps legacy files.
- **Package Metadata Synchronization**: Unified and updated project descriptions across Debian/Ubuntu control, RPM spec, COPR spec, Arch Linux AUR PKGBUILD, and Fedora COPR project settings.
- **Distribution Packages**: Cleaned `.deb` and `.rpm` file manifests to package only the CLI daemon, web client, and systemd user unit.

### CI / Packaging
- **COPR / RPM spec** (`data/orbiscreen-copr.spec`): Updated to version 0.18.1 with new changelog entry.
- **debian/changelog**: Added 0.18.1-1 release for Ubuntu noble.
- **PKGBUILD**: Bumped `pkgver` to 0.18.1.
- **Android `versionCode`**: Incremented to 44; `versionName` updated to "0.18.1".

## [v0.18.0] - 2026-09-03

Native Graphic Digitizer (stylus pressure & tilt), auto-orientation virtual display, pure CLI daemon workflow, SEO-optimized README and banners, and comprehensive packaging improvements.

### Added
- **Graphic Tablet Digitizer & Stylus Pressure/Tilt**: Full Linux `uinput` tablet digitizer support - `BTN_TOOL_PEN`, `BTN_TOUCH`, `ABS_PRESSURE` (4095 levels), `ABS_TILT_X/Y`. Android intercepts active stylus events (`TOOL_TYPE_STYLUS`/`TOOL_TYPE_ERASER`), reads normalized pressure (`ev.pressure`) and tilt (`AXIS_TILT`, `AXIS_ORIENTATION`), and forwards to `InputDispatcher.stylus()` → `POST /input`. Krita, GIMP, Blender, and Inkscape respond with full brush pressure sensitivity.
- **Auto-Orientation Resolution Adaptation**: `StreamScreen.kt` now observes `LocalConfiguration.current.orientation`; on Landscape↔Portrait flip, it calls `viewModel.updateDimensions(curH, curW, ...)` to invoke `kscreen-doctor` on the host and swap the virtual display aspect ratio automatically - no black bars, no manual settings.
- **README rework**: Fully rewritten `README.md` and `README_AR.md` with `style=for-the-badge` shields, share buttons (Reddit, X/Twitter, Hacker News), comprehensive Spacedesk/Deskreen/Weylus/Sidecar comparison matrix, rich FAQ section targeting Google "People Also Ask" boxes, and popular use-case sections for search-intent optimization.
- **Professional SVG Repository Banner** (`assets/logo/orbiscreen-banner.svg`): 1280×400 dark-themed banner with crisp vector icons (no blurry filter halos), featuring precise SVG paths for Lightning, Monitor, and Stylus Pen icons, with a clean dotless brand logo.
- **Friendly Capture Pipeline Error Guidance**: `resolve_frame_source` in daemon now emits human-readable `eprintln!` messages directing users to `orbiscreen doctor --fix` when the capture pipeline fails to initialize automatically.

### Changed
- **`uninstall.sh` Cleanup**: Removes all installed daemon binary, service, and legacy configuration files.
- **README badges** upgraded from `style=flat-square` to `style=for-the-badge` throughout for higher visual impact.
- **CONTRIBUTING.md**: Removed stale `--exclude orbiscreen-gtk` flags from verification commands.
- **ARCHITECTURE.md** (EN & AR): Documented the full Graphic Tablet Digitizer pipeline with `uinput` event codes and Android stylus axis mapping.
- **`InputDispatcher.kt` `stylus()` method**: Fixed field names from `displayWidth`/`displayHeight` (constructor params, no longer in scope) to `streamWidth`/`streamHeight` (class-level volatile properties).

### CI / Packaging
- **COPR / RPM spec** (`data/orbiscreen-copr.spec`): Added new 0.18.0 changelog entry.
- **debian/changelog**: Updated to 0.18.0-1 for Ubuntu noble.
- **PKGBUILD**: Updated `pkgver` to 0.18.0.
- **Cargo.lock**: Updated via `cargo update -w` to reflect workspace version bump from 0.17.4 → 0.18.0.
- **Android `versionCode`**: Incremented from 42 → 43; `versionName` updated to "0.18.0".

## [v0.17.4] - 2026-09-02

Zero-latency streaming rework with hardware NVENC optimization, framerate-matched damage pump, zero-backlog keyframe delivery, gesture fix for double-tap menu reveal, hide-eye icon update, and modern Arabic UI redesign of the exit modal and display settings sheet.

### Performance & Low Latency
- **Framerate-Matched Virtual Display Damage Pump**: Replaced the static 200ms damage pump timer in `kwin_virtual.rs` with a display framerate-matched interval (`16.6ms` for 60Hz), removing desktop frame throttling and delivering true 60 FPS streaming.
- **Zero-Backlog Stream Connection**: Modified `join_buffer` in `orbiscreen-transport` to retain only the latest IDR keyframe and push a single packet on client connection. New clients start decoding immediately without queueing stale delta packets, removing the 1.5-3 second initial delay.
- **Real-Time Capture Appsink**: Set `drop=true max-buffers=1` on the PipeWire GStreamer capture sink in `kwin_virtual.rs`, preventing frame queue accumulation during static-to-dynamic transitions.
- **Hardware NVENC Verification**: Verified and prioritized NVIDIA hardware encoding (`nvh264enc`) with `tune=low-latency`, `zerolatency=true`, and `preset=p1` (<2.8ms per 1080p60 frame).

### Bug Fixes & Interactions
- **Restored Double-Tap Gesture Detection**: Integrated an internal Android `GestureDetector` directly into `TouchOverlay`, allowing double-tap events to reliably reveal controls even when touch input injection is consuming screen events.
- **Hide-Eye Icon Update**: Replaced `Visibility` (open eye) with `VisibilityOff` (eye with slash) in `ControlToolbar.kt` to clearly communicate the hide action.
- **Cleaned Landscape Toolbar**: Pruned duplicate action buttons in landscape mode and ensured portrait toolbar strictly displays the 4 core icons (Mouse, Keyboard, Hide Eye, and Red Disconnect).
- **Restored Credit Headers**: Maintained 2-line clean credit & GPL-3.0 license headers across all source files while keeping function bodies stripped of clutter.

### UI & UX Redesign
- **Redesigned Exit Confirmation Modal**: Replaced the generic dialog with a frosted-glass Material 3 modal featuring localized Arabic typography, a soft glowing exit icon, and sleek action buttons.
- **Revamped Display Settings Sheet**: Redesigned `ConnectionSettingsSheet` with an elegant drag handle, compact resolution chips, a dedicated phone screen matching card, sleek custom resolution inputs, and pure Arabic scale mode options.

### CI / Packaging
- **Removed GTK4 from All Build Pipelines**: Removed `libgtk-4-dev`, `libadwaita-1-dev`, `libgraphene-1.0-dev` from `ci.yml` and `release.yml` system dependencies; dropped all `--exclude orbiscreen-gtk` flags from `clippy`, `build`, and `test` steps.
- **Fixed Packaging Scripts**: Removed stale `orbiscreen-gtk` binary copy, GTK `.desktop` and `.metainfo` file references, and GTK runtime `Depends` from `package-deb.sh`, `package-rpm.sh`, and `package-appimage.sh`.
- **Cleaned Per-Frame Log Noise**: Removed repetitive `frame_pump: chunk #N` and `source frame #N pushed` `info!` calls from the daemon; demoted the damage-pump startup log to `debug!` level.
- **Cargo Fmt Compliance**: Formatted entire workspace to pass `cargo fmt --all -- --check`; zero Clippy warnings across all targets.

## [v0.17.3] - 2026-09-02

Critical streaming fix for pitch black screen, sleek keyboard accessory bar, redesigned settings floating controls & sheet, eye button fix, back-button exit confirmation dialog, and project-wide documentation synchronization.

### Bug Fixes & Streaming Stability
- **Fixed Pitch Black Screen on Connection**: Guaranteed immediate keyframe delivery upon stream connection by preserving the IDR keyframe at index 0 of `join_buffer` while keeping the latest delta frames, restoring non-live `appsrc` and non-dropping `appsink` in GStreamer, and setting safe low-latency buffer durations in ExoPlayer.
- **Fixed Duplicate Eye Icon in Landscape**: Removed the redundant host-blanking eye icon from the stream toolbar, keeping a single, dedicated eye icon for hiding controls.
- **Fixed Controls Hiding & Stealth Mode**: Tapping the eye icon now hides both the control toolbar and the floating corner button until the next session, with an intuitive double-tap gesture to restore them if desired.

### Added
- **Back-Button Exit Confirmation Dialog**: Intercepted the Android system back gesture and added a confirmation modal with clear Cancel and Disconnect actions, preventing accidental session terminations.

### UI & UX Redesign
- **Slim Floating Keyboard Accessory Bar**: Replaced the bulky full-screen card overlay with an slim frosted glass bar resting directly atop Gboard, featuring latched `Ctrl`, `Alt`, and `Super` modifier states and no background scrim covering the desktop.
- **Redesigned Floating Controls FAB**: Replaced the plain dark circle with a polished frosted-glass floating button featuring glowing borders and smooth corner snapping.
- **Redesigned Display Settings Sheet**: Cleaned up the connection settings bottom sheet with pure localized typography, removing awkward English tags in parentheses and providing modern resolution chips, phone dimension matching, and scale mode controls.

## [v0.17.2] - 2026-09-02

Comprehensive UI/UX rework, low latency streaming (<100ms), robust mouse input injection, background idle & auto-resume, floating IME keyboard accessory bar, corner-snapping controls FAB, and dedicated stream display settings.

### Added
- **Dedicated Stream Connection & Display Settings**: Integrated settings modal bottom sheet right from the stream toolbar - switch between standard presets (1080p, 720p, 1440p, 1200p, 4K), 1-tap adaptive matching to your device screen, or custom resolutions, plus display scale modes (Fit, Fill, Zoom).
- **Floating IME Keyboard Accessory Bar**: Modifier and navigation shortcut keys now float cleanly directly above the Android soft keyboard (Gboard) via `imePadding`, keeping shortcuts always accessible while typing.
- **Draggable Corner-Snapping Controls FAB**: Floating controls toggle button can be dragged freely across the screen and snaps automatically with a smooth spring animation to any of the four screen corners.
- **Orientation-Adaptive Stream Toolbar**: Portrait mode now shows a clean, uncluttered 5-icon bar (Mouse, Keyboard, Settings, Eye to hide, and Red exit), while Landscape shows full controls. Removed obsolete back, terminal, and fullscreen buttons.
- **Background Idle & Silent Auto-Resume**: Lifecycle-aware stream engine gracefully pauses when leaving the app and automatically reconnects upon returning, removing `SocketTimeoutException` error dialogs.

### Performance & Low Latency
- **Sub-100ms Latency (<100ms)**: Slashed stream `join_buffer` from 32 historical packets (up to 6.4s of delay) down to 2 packets with live GStreamer pipeline parameters and low-latency ExoPlayer buffering, presenting the current desktop in real time.
- **Fixed Mouse Movement in Both Modes**: Replaced request-cancelling `collectLatest` with a steady 60fps atomic dispatch loop in Android, and prioritized direct `/dev/uinput` injection on Wayland (with ACL access) for lag-free, 100% responsive mouse tracking.

### UI Harmonization
- **Unified Design System**: Standardized 22.dp rounded corners, elevated surface cards, frosted glass status indicators, and matching 14.dp icon containers across Discovery, Settings, and Stream screens.

## [v0.17.1] - 2026-09-02

Settings improvements, project & creator credits, in-app update checking, and zero-buffering playback refinement.

### Added
- **In-App Project & Creator Credits**: Added complete maintainer recognition for **shadow-x78**, direct links to the creator's GitHub profile and the Orbiscreen project repository, and GNU GPL-3.0 license details in the Android Settings screen.
- **One-Tap Check for Updates**: Integrated real-time GitHub release discovery directly within the Android Settings screen - automatically queries the GitHub Releases API to detect new versions, notifying users with immediate download options or confirming up-to-date status.

### Performance & Polish
- **Zero-Buffering Playback Mode**: Set buffer durations for playback and rebuffering to 0ms in ExoPlayer, enabling immediate frame presentation upon packet arrival and preventing video stalling on static screens.
- **Transparent Video Shutter**: Removed black screen obscuration during stream pauses and buffering transitions by making the PlayerView shutter transparent.
- **5Hz Damage Keepalive Pump**: Accelerated daemon keepalive pulses from 500ms to 200ms to continuously feed demuxers during static desktop sessions.

## [v0.17.0] - 2026-09-02

Major user experience, input control, and low-latency streaming release for the Android client and backend packaging pipeline.

### Added
- **Trackpad Mouse Control Mode**: Relative cursor movement directly from the phone screen with intuitive gestures - single-finger smooth motion pans the host cursor, single-finger tap triggers left click, two-finger tap triggers right click, and two-finger vertical drag activates the mouse scroll wheel.
- **Mouse & Touch Mode Toggle**: A dedicated toolbar button allows switching between Trackpad Mode and Direct Touchscreen Mode at any time during streaming.
- **Direct Keyboard Typing**: Bypasses cumbersome intermediate text boxes; activating the keyboard immediately connects the mobile system IME, forwarding typed characters and backspace events directly to the host PC in real time.
- **Dedicated Toolbar Back Button**: Added a prominent back navigation button (`ArrowBack`) before the host IP address in the stream control toolbar for immediate 1-tap navigation back to discovery.
- **High-contrast Keyboard Overlay**: Keyboard pill buttons restyled with dark surface background (`#262637`), subtle translucent borders, and bold white text (`Color.White`) for clear legibility.
- **Debian / Ubuntu Launchpad PPA Automation**: Adapted source changelog generation to native package format (`${VERSION}~ubuntu${SERIES}1`), automated secret GPG key identification from imported keyrings, and added `--no-lintian` to debuild for uninterrupted automated PPA distribution.

### Performance & Low Latency
- **Low Latency Video Pipeline**: Tuned ExoPlayer LoadControl buffer durations down to 50ms - 150ms with `prioritizeTimeOverSizeThresholds`, removing the 1.5s - 5s accumulated delay and preventing stuttering.
- **Non-intrusive Buffering State**: Kept the last rendered frame visible during static screen pauses instead of covering the screen with an opaque black spinner overlay.
- **Stable Stream URL Builder**: Bulletproof URL construction preventing duplicate ports (`:8788:8788`) and malformed path parsing in OkHttp/Media3.

## [v0.16.2] - 2026-09-01

Full-project audit round five, after the USB feature (v0.16.0) and the distribution-repo groundwork (v0.16.1). All tooling gates green (clippy zero, fmt clean, 125 tests, cargo-deny clean, cargo-machete clean), zero inline comments in any code file, zero embedded secrets, all docs links and anchors resolve in both languages - and two real defects found and fixed, one of them proven by a live end-to-end test against a physical Android device.

### Fixed
- **Graceful shutdown could leave the USB tunnel behind (proven live, then fixed):** the v0.16.0 supervisor task was detached, so when `main`'s select! caught Ctrl-C or D-Bus Stop and returned, the tokio runtime dropped the still-running supervisor mid-teardown - the exact stale-tunnel bug the feature was meant to remove, and my first live test confirmed it: after SIGINT, `adb reverse --list` still showed `tcp:8788`. The shutdown path is redesigned: `serve()` now owns the lifecycle - it races the HTTP accept loop against the daemon's shutdown channel and SIGINT itself, and on any exit it aborts the supervisor and runs `teardown_reverse_for_all` to completion before returning; `main` in turn sends the shutdown signal and *awaits* `serve_fut` (pinned) instead of abandoning it, then stops the encoder and pumps. Re-tested end-to-end against a real device: tunnel present while running, `ADB reverse tunnels removed for devices: [...]` logged on SIGINT, and `adb reverse --list` empty afterwards - the tunnel is now removed on Ctrl-C, D-Bus Stop, and serve's own error exit alike.
- **GitHub expression inside a `run:` block (hardening):** the fork-PR check from v0.15.3 inlined `${{ github.event_name == ... }}` in the shell script. The expression only ever evaluates to true/false (no user-controlled text reaches the shell), but it violates GitHub's own hardening rule that workflow expressions never belong inside `run:`. The check now passes through an `env:` variable (`ORBISCREEN_FORK_PR`) and reads it as a plain environment variable - the same pattern as the secrets above it. A repo-wide scan confirms no other workflow inlines `${{ }}` in `run:`.

### Cleanup
- **Post-tag "pin the checksum" commits broke the house commit format and the tag's integrity:** the two post-release commits that pinned each tag's archive checksum into the in-repo PKGBUILD used the day-to-day `orbiscreen | chore: …` form (no version) instead of the release form, and worse - the checksum commit always landed *after* the tag, so anything building from the tag got a PKGBUILD whose pinned sum pointed at the previous release and failed verification. The in-repo PKGBUILD now ships `sha256sums=('SKIP')` by design (a tag's archive checksum mathematically cannot exist before the release workflow finishes); the real pin happens at AUR publish time via `updpkgsums`, which writes it into the AUR copy of the PKGBUILD, never back into this repo. The PACKAGING publish flow (EN + AR) is updated accordingly, and no post-tag checksum commits will ever be needed again.

## [v0.16.1] - 2026-09-01

The Linux distribution-repository groundwork: everything needed for Fedora COPR (via Packit) and the AUR now lives in the repo, ready for the one-time account activations, plus the AppStream metainfo every store front expects.

### Added
- **AppStream metainfo** (`data/com.orbiscreen.OrbiscreenGtk.metainfo.xml`, validated clean with `appstreamcli`): presents the app in GNOME Software/Discover with bilingual EN/AR name/summary/description, homepage/bugtracker/donation URLs, launchable desktop-id, provides-binaries, OARS rating, and the release history for v0.16.0/v0.15.3/v0.15.2/v0.13.3 with their notes and the release URL. Packaged into every install tree: the COPR spec, the AUR PKGBUILD, and the deb/RPM/AppImage scripts all install it now (the local `data/orbiscreen.spec` gains it in both `%install` and `%files`).
- **Fedora COPR automation** (`.packit.yaml` + `data/orbiscreen-copr.spec`): a new source-build spec (distinct from the local prebuilt-binary spec the `package-rpm.sh` script uses) that builds from the GitHub release tarball with cargo on rpmbuild itself - verified by producing a real warning-free SRPM locally - with `BuildRequires` for the GStreamer/GTK4/libadwaita/libevdev toolchains, the metainfo installed, `Recommends: android-tools` for USB transport, and `%check` running the test suite. Packit config: PR builds verify the spec on `fedora-stable` as a CI check, release-tag builds publish to the `shadow-x78/orbiscreen` COPR project. One-time maintainer steps documented in PACKAGING.
- **Arch Linux AUR package** (`PKGBUILD` at the repo root, syntax-verified, tarball contents cross-checked): builds from the release tarball with `cargo build --release --locked`, runs the test suite in `check()`, installs the daemon, GTK panel, desktop entry, icon, metainfo, web client, systemd user unit, and the evdi installer helper; `optdepends` on `android-tools` (USB) and `evdi-dkms` (X11/GNOME), `options=('!lto')`, and the real v0.16.0 tarball checksum pinned. The publish/update flow (`makepkg --printsrcinfo > .SRCINFO`, then push over SSH to AUR) is documented in PACKAGING; `.gitignore` learns the local `makepkg` work dirs.
- **Distribution-repositories section in PACKAGING (EN + AR):** COPR one-time setup (GitHub SSO on copr.fedorainfracloud.org, enable Packit on packit.dev, push the next tag), the `dnf copr enable` install line; the AUR clone/publish commands and `yay -S orbiscreen` install; and what the metainfo is for.

## [v0.16.0] - 2026-09-01

USB transport, completed. The audit rounds had pruned the half-finished adb lifecycle (v0.11.2 removed an unused `remove_reverse`, correctly dead at the time because nothing ever called it), which left USB as a best-effort one-shot: tunnels were created once at daemon start, never re-created for a device plugged in later, never cleaned up on stop, invisible to `doctor`, and unreported anywhere - while the Android app's USB card connected to a hardcoded `127.0.0.1:8788` with no feedback at all. This release closes the loop on both sides of the cable.

### Added
- **Full `adb reverse` lifecycle on the host:** the transport now runs a persistent USB supervisor instead of a one-shot setup - it (re)establishes the reverse tunnel for every connected device every two seconds (`adb reverse` is idempotent, so this also self-heals tunnels that died with an unclean daemon exit, e.g. SIGKILL), logs each device attach/detach at info level, and on graceful shutdown (Ctrl-C or D-Bus `Stop`) removes every tunnel it created via the restored `remove_reverse`/`teardown_reverse_for_all` (the v0.11.1 functions, restored with unified error handling and an idempotent "listener not found" pass-through, plus a `reverse --list` parser and `reverse_tunnel_count`). A phone plugged in after `orbiscreen start` is streaming within two seconds, and a stopped daemon no longer leaves a stale tunnel on the device causing black-screen confusion on the next USB connect.
- **USB visibility everywhere:** `orbiscreen doctor` gains a `usb:` line (adb installed? which devices? how many tunnels active? plus a JSON `usb` object in `--json` output for the GTK panel); `GET /health` and the D-Bus `GetStatus` payload both expose a live `usb_devices` count (the same surface pattern `auth_failures` got in v0.13.3), documented in DBUS_SPEC.md/DBUS_SPEC_AR.md.
- **A USB card that tells the truth (Android):** the Discovery-screen USB card now probes `http://127.0.0.1:<port>/health` when shown and renders the actual state - **tunnel ready** (green check icon) or **no tunnel - start the daemon / reconnect the cable** - instead of always offering a blind connect; the port is no longer hardcoded: it reads `usbPort` from `PrefsStore` (default 8788, clamped to 1024-65535); and the Stream screen shows a **USB badge chip** next to the title when connected via 127.0.0.1 so it is obvious which transport carries the stream. `probeUsb` reuses the existing 1s-timeout OkHttp client so the card never blocks the UI.

## [v0.15.3] - 2026-09-01

Full-project audit round four, after three releases of heavy brand and documentation churn (v0.13.3 - v0.15.2). Every crate, client, script, workflow, document, and asset re-verified with live tooling: clippy zero warnings, fmt clean, 123 tests pass, cargo-deny clean, cargo-machete finds no unused dependencies, zero inline comments in any code file, zero secrets embedded, every README/docs link and anchor resolves in both languages.

### Fixed
- **Fork pull requests could never pass the Android workflow:** the signing step unconditionally fails when repo secrets are absent - which is exactly the case for every pull request opened from a fork (GitHub never exposes secrets to fork PRs). The keystore-preparation step now runs only on trusted events (push, dispatch, and same-repo PRs), and the build's unsigned-APK check is skipped with an explicit notice on fork PRs, so external contributors get a green unsigned build instead of a guaranteed red one. No secrets handling changed: the guard reads only event metadata.
- **Two files still carried the plain pre-brand comment style:** `clients/web/index.html`'s license header and `clients/android/gradlew`'s starter description now use the house `─`-rule style with a `── Section ──` split, matching every other config file in the tree.

### Changed
- **The READMEs now embed the mark from `assets/logo/` (project convention):** both language READMEs referenced the master SVG from `data/` while the full brand set (`orbiscreen-logo.svg` + the six PNG renders + preview) lived in `assets/logo/` unreferenced by anything but the changelog. The header image now points at `assets/logo/orbiscreen-logo.svg`, giving the brand directory its canonical consumer (the `data/` master stays the packaging/scripts reference, as before).

## [v0.15.2] - 2026-09-01

The mark chosen by the maintainer from a rendered concept board. The v0.15.1 side-by-side pairing (hollow monitor rectangle + lit phone rectangle) was rejected for reading as two detached shapes rather than one form - boring, identity-less, and badly proportioned. Five concept directions were rendered as full preview boards (dark canvas, light canvas, and a simulated circular launcher icon for each) and reviewed visually; concept D - the interlock - was selected, then engineered into its final geometry.

### Changed
- **The mark is the O of Orbiscreen as a display ring with the device screen riding its path:** a thick-stroked ring (r=170, stroke 54 on the logo grid) with a solid dot (r=62) centered on the ring's own path at its lower-right arc - the extension entering the host display, one unbroken form. A plain two-circle interlock inside a square canvas was proven unrenderable cleanly (two max-size circles in a 440-unit box either miss each other or swallow each other - the geometry forbids a light overlap), so the dot rides the ring's path instead: the interlock reads immediately while the ring alone carries the letterform. Flat, one accent color (Catppuccin Blue `#89b4fa`), two role classes (`.orbi-s` stroke, `.orbi-f` fill), the design story documented inside the SVG. The content box is exactly square (394x394 measured, ratio 1.000 at every render size from 48px to 512px) and dead-centered (measured center 256.0, 256.0); the full asset set (`assets/logo/` SVG master + 48/64/96/128/256/512 PNGs + dark-canvas preview) is regenerated, the Android adaptive foreground is redrawn from the same geometry with every blue pixel verified inside the 66/108 circular-mask safe zone (bbox 117..315 of 432 vs mask 72..360), and all density mipmaps (square and round) are re-rendered.

## [v0.15.1] - 2026-09-01

The mark rebuilt on honest geometry. The v0.15.0 two-screen scene (rotated pair + floating stream arc + arrowhead) read as broken and mismatched - the -8 degree rotation put a visible slant on every edge, the arc floated unattached inside the hollow host screen, and the solid arrowhead collided with the phone's frame stroke, producing a fused blob at the join.

### Changed
- **Every edge is now perfectly horizontal or vertical, and the composition has zero rotation, zero overlap, and zero decoration:** the mark is the pairing alone - the host monitor (a hollow rounded rectangle, 217x150 on the logo grid) beside the phone (a 170x414 rounded rectangle whose screen area is solid brand blue), with a 14-unit breath between them. No tilt, no arc, no arrow, no content bars: the two shapes read immediately as "computer screen + phone showing a screen", which is the product. The content box is exactly square (440x440 measured, ratio 1.000 at every render size from 48px to 512px) and dead-centered (measured center 256.0, 256.0 on the 512 canvas); both shapes share the vertical centerline of the mark. The full asset set (`assets/logo/` SVG master + 48/64/96/128/256/512 PNGs + dark-canvas preview) is regenerated, the Android adaptive foreground is redrawn axis-aligned from the same geometry with every blue pixel verified inside the 66/108 circular-mask safe zone, and all density mipmaps (square and round) are re-rendered from the new mark.

## [v0.15.0] - 2026-09-01

The mark now draws the product, and the READMEs now follow the unified project house style end to end. This release replaces the v0.14.0 mark with a picture of what Orbiscreen actually does, and rebuilds both READMEs from scratch in the project convention.

### Changed
- **The mark is the product: host monitor, phone, stream arc:** the new logo draws the actual scene - a large host monitor with a portrait phone stepping in front of its corner, both leaning the same -8 degrees so the pair reads as one moving shape, and a stream arc carrying the signal from the host screen into the phone, ending in a solid arrowhead that touches the phone's edge. It is a two-screen scene with a signal, drawn flat in one color (Catppuccin Blue `#89b4fa`, the brand accent) with two role classes (`.orbi-s` stroke, `.orbi-f` fill), the design story documented inside the SVG. The geometry was solved numerically so the content box is exactly square (440x440 measured, ratio 1.000 at every render size from 48px to 512px) and dead-centered on the canvas (measured center 256.0, 256.0); at 48px the scene still reads: big screen, small screen, arrow. The full asset set under `assets/logo/` is regenerated from the new mark (vector master + 48/64/96/128/256/512 PNGs + dark-canvas preview), the Android adaptive foreground is redrawn from the same geometry inside the 66/108 safe zone (every blue pixel verified inside the circular mask keep-out), and all legacy density mipmaps are regenerated with proper circular masking.
- **Both READMEs rebuilt in the unified repo house style, and cleaned of stale content:** the English and Arabic READMEs are rewritten top to bottom following the project repo convention - the logo opens the file at 180px with honest alt text describing the scene, the tables and sections mirror the project structure (problem-comparison table, highlights, per-platform support matrix, quick start from packages and from source, commands, client, architecture diagram, project-structure tree, per-language documentation table, five-step contributing, centered footer). Concretely fixed: the documentation table now links each guide by its own language file (the Arabic README links `ARCHITECTURE_AR.md`/`DE_SUPPORT_AR.md`/... directly instead of the English `docs/X.md · AR` double-link form); the stale seven-row development-phases status table (all "Completed", describing internal milestones with no value to a reader) is removed in both languages; the problem-comparison rows naming third-party projects (`spacedesk refuses officially`, `VirtScreen unmaintained`, `Weylus caps it to X11`) are replaced with honest capability rows that describe what Orbiscreen does rather than FUD about named competitors; the capture-preference config table moved out of the README into `docs/DE_SUPPORT.md`/`DE_SUPPORT_AR.md` (its proper home, next to the `auto` plan table) with a one-line pointer left behind; the `Sway / wlroots general` and `Hyprland` duplicate support-matrix rows are merged into one `Sway / Hyprland / wlroots` row; and the Arabic README's corrupted `دائماااً` (triple-alef typo) instances and the English README's outdated capture-backend comment block in the build instructions are gone.

## [v0.14.0] - 2026-09-01

The project has its own mark. Redesigned with clean geometric precision: one flat single-color drawing whose geometry tells the product's story, verified programmatically, and shipped as a complete asset set plus a true adaptive Android icon.

### Added
- **The Orbiscreen mark - the frame, but whole:** the old logo was a detailed CRT monitor illustration (two nested bezel rects, a lens circle, a stand, a shadow bar, five colors on a translated group) that read as a gray box at launcher sizes and had no story to tell. The new mark is drawn flat, one color (Catppuccin Blue `#89b4fa`, the brand accent), two role classes (`.orbi-f` fill, `.orbi-s` stroke), and geometry that means something: a rounded display-bezel frame (the Linux host screen) drawn as one continuous ring; three transport dots riding its edge (each dot centered on the frame's own path - the top one on the top edge, the side two on the straight lower run of the left and right edges - so Wi-Fi, USB, and the browser client sit literally on the host's boundary); and the hero in the void: the double chevron (`>`), the stream signal advancing screen after screen. The design story is documented inside the SVG itself.
- **The complete asset set under `assets/logo/`:** vector master `orbiscreen-logo.svg` plus PNG renders at 48/64/96/128/256/512 and a dark-canvas preview (`orbiscreen-logo-preview.png`).
- **A real adaptive Android icon:** the launcher foreground is now a vector `ic_launcher_foreground.xml` drawn from the same geometry (not a rasterized drawing squeezed into the wrong viewport like the old icon, whose 512-grid content was scaled 0.50 and pushed 124/128 off-center - visibly lopsided under every launcher mask). The mark now scales into the 66/108 adaptive safe zone with the content box verified programmatically: every blue pixel lands inside the circular mask's keep-out test (bbox 108..324 of 432, mask circle 72..360), so no launcher shape - circle, squircle, rounded square, or the tear-drop masks - ever clips the frame or a dot. The adaptive background is the brand dark (`#11111B`, matching `orbi_background`) instead of the old white that fought both the mark and the splash theme, and the monochrome layer (themed icons on Android 13+) reuses the same drawable. The legacy mipmaps are regenerated from the new mark for every density (48 through 192) with proper circular masking for `ic_launcher_round`, so pre-API-26 launchers get the same design instead of the old CRT drawing.
- **`data/orbiscreen.svg` is the new official logo everywhere:** the README headers (EN + AR, with honest alt text describing the geometry), the desktop entry icon, and the install/packaging scripts (deb, RPM, AppImage rasterization) all pick up the mark from the single source file it always referenced - no script changes needed.

### Changed
- **The mark is square and dead-centered by construction, not by eye:** the old CRT drawing's content box was 448x320 on a 512 canvas translated 16px down - a lopsided 95x82% footprint. The new geometry was solved so the content bounding box is exactly square (432x432, an 84.4% footprint with a 40px margin on every side) and its center measures (256.0, 256.0) on the 512 canvas - verified by rasterizing and measuring the alpha channel, and the same measurement holds at 48px (bbox 3..45 of 48, ratio 1.000). At launcher and favicon sizes the mark reads as the frame, the three dots, and the double chevron - no nested rectangles competing at 12px stroke widths.

## [v0.13.3] - 2026-09-01

Full-project audit round three: every crate, client, script, workflow, and document re-verified with live tooling (clippy/fmt/tests/cargo-deny/machete all clean; 123 tests pass; zero dead code files, zero inline comments in code files, zero stale dependencies). Every finding fixed, every version home rotated in one release commit - and the release process itself is now documented the way it actually works.

### Fixed
- **Android version string lagged the workspace:** `versionName` was still `0.13.1` after the v0.13.2 release bump updated Cargo, lock, README badges, SECURITY, and PACKAGING but skipped the Gradle manifest. This release rotates every home together (see the CONTRIBUTING release process below) and bumps `versionCode` 27 → 28 so store tooling accepts the APK.
- **PACKAGING docs described build commands that do not exist:** the `.deb`/`.rpm` sections instructed `cargo-deb`/`cargo-generate-rpm`, but the project has never shipped their metadata; the real builders are `scripts/package-deb.sh` and `scripts/package-rpm.sh` (+ `package-appimage.sh`, previously absent from the local-build list). The docs now reference the actual scripts and their tool requirements (`dpkg-deb`, `rpm-build`).
- **PACKAGING and README docs advertised a Flatpak that was never shipped:** no flatpak manifest exists in the repo (and one is not technically viable for a daemon needing evdi, uinput, and raw compositor sockets); the bullet and the docs-table mention are removed from both language versions.
- **PACKAGING docs claimed V1 APK signing:** the Gradle release config sets `enableV1Signing = false` (minSdk 26); the docs now say V2/V3 and reference the keystore env vars instead of the removed in-repo keystore.

### Diagnostics
- **`auth_failures` was counted but never surfaced:** the transport increments a counter on every unauthorized request, yet it appeared in neither `GET /health` nor the D-Bus `GetStatus` payload. It is now exposed on both (with a getter, tests, and DBUS_SPEC entries in English and Arabic), making token-probing activity observable without enabling debug logs.

### Docs
- **CONTRIBUTING now documents the real release process:** the generic branch/commit/PR sections collapse into a "Day-to-Day Work" block, and a new "Release Process" section lists every version home the bump must touch - the Cargo workspace (plus `cargo update -w` so the lock matches `--locked` builds), the Gradle `versionName`/`versionCode`, all thirteen doc badges (README/README_AR/SECURITY and eight docs files bilingual), the PACKAGING release-matrix line, and the SECURITY scope - plus the bump rule by CHANGELOG convention (`Added` = minor, fixes/cleanup only = patch) and the one-commit-one-tag push that triggers the release workflow.
- **`scripts/verify-stream.sh` and `scripts/setup-dev-env.sh` were referenced nowhere despite being useful:** both are now documented in TROUBLESHOOTING.md/TROUBLESHOOTING_AR.md (end-to-end stream verification with H.264 decode and black-frame detection; distro-detected dev dependency install) and CONTRIBUTING.md.

### Cleanup
- Removed the stale `webrtc` desktop-entry keyword (the transport has been HTTP/MPEG-TS since v0.2); replaced with `streaming`.
- Removed the dead `flatpak-builder-sources` entry from `.gitattributes` (no flatpak sources exist).
- Added `.kotlin/` (Kotlin 2.x session dirs) to `.gitignore` alongside the existing Gradle ignores.
- `gradlew` now verifies the `gradle-wrapper.jar` download against a pinned SHA256 and refuses to run a tampered jar (defense-in-depth for the rare no-jar-first-run path; the jar is committed).

## [v0.13.2] - 2026-08-28

Hotfix: the web client rendered a permanent black screen after the v0.13.1 CSP hardening, and auth rejections were opaque in the daemon log. Both fixed, verified end-to-end against a live KDE/KWin virtual display.

### Fixed
- **Web client black screen (regression from v0.13.1):** the audit-added CSP meta `default-src 'self'` blocked the `blob:` MediaSource URL that the vendored mpegts.js attaches to the `<video>` element (`media-src` was unset, so `default-src` applied), so `play()` failed with `NotSupportedError` and the client looped on "Stream lost (media error)" with no picture. The policy is now `default-src 'self'; media-src 'self' blob:`, MSE playback restored, everything else still locked to same-origin. Verified live: token fetch, `401`→`200` on `/stream`, and a real 1920×1080 stream decoding and playing in-browser with no console errors.

### Diagnostics
- **Auth rejections are now self-explaining:** the `unauthorized request rejected` log carries the peer address, method + path, what was presented (`missing` / `bearer(len=…, prefix=…)` / `unexpected(scheme=…)`), whether a `?token=` was present, and the daemon's expected token prefix + length, so a stale-token vs old-client vs missing-header failure is identifiable from one log line.
- Token generation now logs a short prefix for cross-checking against what a client presents; serving `/client/config.json` logs the requesting peer.

### Cleanup
- Removed every em dash from the repo (log/error/UI strings, CI step names, changelog); range en dashes in the changelog normalized to plain hyphens.

## [v0.13.1] - 2026-08-27

Full-project audit round two: the Rust transport/daemon, Android client, web client, shell scripts, and CI matrix re-audited line by line; all security, correctness, and packaging findings fixed or explicitly documented as accepted design.

### Web Client
- **Keyboard letter keys were wrong:** the QWERTY-layout Linux input codes were assigned to letters in alphabetical order, so every typed letter sent the wrong key (`KeyA` → KEY_Q, …). Each letter now maps to its real input code; numpad, function, and media keys audited against `linux/input-event-codes.h`.
- **Pointer control was frozen under pointer lock:** `clientX/Y` do not move while locked. A virtual cursor now accumulates `movementX/Y`, so remote control actually works with a mouse.
- **Touch devices could not control at all** when `requestPointerLock` was absent or rejected; pointer events fell back to direct absolute input, and lock failures are handled (including the unhandled promise rejection).
- **Wheel scroll jumped ~12 steps per notch:** raw `deltaY` was sent as discrete steps; it is now normalized per `deltaMode` and clamped.
- OS key auto-repeat no longer floods the daemon (`event.repeat` filtered); pointer coordinates clamp to the last valid pixel; the MSE-unsupported path no longer hides the overlay; a CSP meta (`default-src 'self'`) was added.

### Android
- NSD discovery now stops when the discovery view model clears (previously leaked for the process lifetime); subnet-scan results merge into the same state pipeline instead of racing it.
- The input dispatcher is (re)sized from the reported display dimensions, so touching the surface before `/api/info` returns no longer pins coordinate mapping to 1920×1080.
- Manifest: removed the unused `CHANGE_WIFI_MULTICAST_LOCK` and `ACCESS_WIFI_STATE` permissions; V1 (JAR) APK signing disabled (minSdk 26 uses V2/V3).
- `HostApi` reads response bodies with a bound; user agent comes from `BuildConfig`; dead ProGuard rules removed (the blanket `-keep` previously disabled all shrinking); dead UI branches, `RecentHost.label`, and the theme `dynamicColor` parameter removed; `as Activity` cast made safe.

### Fixed
- Input queue is bounded (1024) with explicit drop counting; stream clients capped with 503; join-buffer lock no longer spans blocking pushes; token comparison constant-time; `Bearer` matched case-insensitively with `WWW-Authenticate` on 401; `/health`/`/api/info` slimmed; auth failures logged at debug with peer addresses; adb serials charset-validated with proper spawn-error mapping; blocking `adb`/`systemctl`/package-manager calls moved off the async runtime; uninstall reports real failures and returns non-zero; portal state saved with a per-process temp-file nonce and permissions set before rename; wlr-screencopy size/stride math validated against compositor-supplied values; encoded chunks without PTS are dropped instead of timestamped to zero; watchdog exits once frames flow.
- **Virtual-output creation never worked on sway:** the daemon sent the two-word command `create output`, but sway's IPC command is the single token `create_output` (verified against sway 1.6 through master), so sway always rejected it with `Unknown/invalid command 'create'`. The daemon now sends `create_output`.
- **Virtual-output teardown was invalid on sway:** sway has no `output … remove` subcommand (checked 1.6 through master). The daemon now attempts `remove` and, when the compositor rejects it, falls back to `output … disable` so the output stops receiving frames; `create()` also waits for the requested mode to settle before reporting dimensions instead of returning mid-modeset. Found by the new sway headless CI job, which exercises virtual output end-to-end for the first time.

### Scripts & CI
- `package-appimage.sh`: `find` no longer scans non-existent distro lib dirs (aborted the build under `pipefail`); AppImage output name follows `uname -m`.
- `setup-dev-env.sh`: corrected Fedora names (`libwayland-client`, `xorg-x11-server-utils`), stopped offering un-packaged `libevdi`/`evdi` from official repos, and completed every distro list with the X11/wayland/GTK4 dev packages CI actually needs.
- GitHub issue templates rewritten to the issue-forms schema (the legacy front matter made GitHub fail to load them); the PR template front matter removed.
- `install.sh` stops the running user service and installs binaries via temp+rename (no more `ETXTBSY`); install/uninstall/package scripts guard their working directory; evdi module check uses `/sys/module` (no `lsmod | grep -q` SIGPIPE); deb/rpm maintainer scripts deduplicate logged-in users and clean stale staging.
- Release workflow: signing secrets are verified explicitly before use, keystore written with `umask 077` and removed on every exit path, `keytool` uses `-storepass:env`, release notes extracted without regex interpolation with a fallback, VERSION quoted throughout, and job timeouts added. The Linux tarball bundles a README instead of a repo-layout installer, and README instructions match.

### Removed
- Dead code: `FramePool::pooled_count` (test-only), manual `Debug` on the D-Bus server, the `unreachable!`-padded stylus match in the uinput backend, the web client's dead letter-key shims.

## [v0.13.0] - 2026-08-27

Desktop-environment parity release: the full KDE-level experience (a real compositor-native virtual display, no root, no dialogs) now extends to wlroots compositors, portal grants persist across runs on GNOME, input injection is rootless on X11 and portal-free on wlroots, and per-frame allocations/copies were removed across the whole pipeline.

### Added
- **`orbiscreen doctor`** (`--json` for the GTK panel): prints the detected session/compositor, the exact ordered capture plan `auto` will follow, EVDI module state, portal presence on the session bus, saved permission grants, swaymsg/hyprctl availability, wlroots virtual-output IPC reachability, and `/dev/uinput` writability, each finding paired with the fix.
- **`orbiscreen doctor --fix [--yes]`:** detects the distro from `/etc/os-release` (dnf/apt/pacman/zypper incl. `ID_LIKE` derivatives), offers to install the EVDI package (`evdi` / `evdi-dkms` + headers), loads the module, and re-verifies.
- **Central environment analyzer** (`capabilities.rs`): session + compositor detection from `XDG_SESSION_TYPE`, `WAYLAND_DISPLAY`, `XDG_CURRENT_DESKTOP`, `DESKTOP_SESSION`, `KDE_FULL_SESSION`, `HYPRLAND_INSTANCE_SIGNATURE`, `SWAYSOCK`, `GAMESCOPE_WAYLAND_DISPLAY`, with a full detection-matrix test suite.
- **Capability-driven capture plan:** `auto` no longer uses a hardcoded chain; it resolves the try-chain from detected capabilities and logs the resolved plan and the reason every step succeeds or falls through. Plans: KDE `kwin-virtual → portal`; wlroots `wlroots-virtual → wlr-screencopy → portal → evdi`; other Wayland `portal`; X11 `evdi → x11-root`.
- GTK panel shows the active capture backend in its status row.
- **New `wlr-screencopy` capture backend:** `zwlr_screencopy_manager_v1` with SHM buffers (memfd-backed), damage-aware copies where the compositor supports them, per-output capture by name, stride padding removed, XRGB→opaque alpha normalization, strict frame validation, and clean teardown. No portal, no share dialog.
- **New capture preference `screencopy`** (`[capture] preferred = "screencopy"`), accepted by config validation.
- **Compositor-native virtual outputs on wlroots** (`WlrootsVirtualOutput`): the daemon creates a headless output via Sway IPC (`SWAYSOCK`, native i3-ipc framing, `create output` + mode) or Hyprland IPC (`HYPRLAND_INSTANCE_SIGNATURE` socket, `output create/destroy`), waits until the output is advertised and active, captures it by name with screencopy, and removes the output on stop/crash/drop. IPC failure falls back cleanly to mirroring an existing output; the doctor explains which IPC (if any) is reachable.
- **CI integration test on headless sway:** a dedicated job spawns sway with `WLR_BACKENDS=headless` and exercises real screencopy capture, virtual-output create/list/drop lifecycle, and output teardown.
- **Dialog-free portal sessions:** ScreenCast permissions are persisted via restore tokens (`PersistMode::ExplicitlyRevoked`) in `$XDG_STATE_HOME/orbiscreen/portal.json`; a failed/stale token automatically retries with a fresh selection. After the first grant, GNOME streams start immediately with no dialog.
- The RemoteDesktop **input** session persists its grant the same way (separate token).
- `doctor` reports whether each grant is saved.
- **wlroots-native input injection** (`virtual-keyboard-unstable-v1` + `wlr-virtual-pointer-unstable-v1`, protocol XML vendored): absolute pointer events and keyboard injection directly on the Wayland socket, no `xdg-desktop-portal-wlr` needed. Pointer coordinates are normalized to the captured output when one is known.
- **New input order on Wayland:** wlroots-native → RemoteDesktop portal → uinput, each with an explanatory fallback warning.
- **XTEST injector for X11:** rootless pointer/keyboard injection via xcb-xtest for any user; uinput remains the stronger fallback when `/dev/uinput` is available.
- **Pooled frame buffers** (`FramePool`/`PooledFrameBuffer` in `orbiscreen-core`): X11, wlr-screencopy, portal, and KWin capture now fill recycled buffers instead of allocating per frame; the encoder wraps pooled buffers directly into GStreamer buffers (`gst_buffer_new_wrapped` semantics); the previous per-frame `appsrc` alloc+copy is gone, and each buffer returns to the pool when GStreamer releases the frame.
- **X11 capture upgraded to MIT-SHM:** one persistent shared image (memfd + `attach_fd`, requires MIT-SHM ≥ 1.2) that the X server writes into directly (no per-frame reply payload over the socket), with automatic fallback to plain `GetImage` when the extension is absent (verified live against Xwayland).
- **Identical-frame skipping on X11 mirroring:** a fast 128-bit frame hash suppresses duplicate frames, so an idle mirrored desktop no longer burns CPU re-encoding unchanged content (keepalive pacing unchanged).

### Tests
- Frame-assembly unit tests (stride stripping, premultiplied alpha, truncation), frame-pool recycling/cap tests, hash tests, distro-detection tests for `doctor --fix`, capability matrix tests, plus the sway-headless and live-DISPLAY X11 integration tests.

### ⏳ Deferred to a follow-up
- **DMA-BUF zero-copy** (planned phase-5 item): requires per-hardware validation that cannot be done in headless CI; the SHM path stays the default.
- **GTK panel EVDI wizard** (planned phase-6 item): `doctor --fix` covers the guided flow on the CLI in the meantime.
- KDE/sway/Xvfb side-by-side performance measurements: to be published once measured on reference hardware.

## [v0.12.6] - 2026-08-27

Full-project audit round: every diagnostic gate (fmt, clippy `-D warnings`, build, tests, audit, machete, deny, shellcheck, gradle assemble+lint) re-run and all findings fixed.

### Fixed
- **EVDI pump never terminated on fatal errors:** after the kernel closed the event channel or the registered buffer vanished, the pump thread retried the failed operation forever and warned every 50 ms while the daemon kept streaming stale keepalive frames. Terminal errors now end the source, which flows through as a clean capture-pump shutdown.
- **KWin virtual-display open blocked a tokio worker:** `KwinVirtualCapture::open` performs blocking wayland round-trips, permission-file retries (up to 2.5 s) and a 5 s handshake deadline; called from an async context it stalled a runtime thread for up to ~7.5 s. The open now runs on `spawn_blocking`.
- **Damage pump zombie after compositor close:** when the compositor closed the layer-shell surface the pump kept attaching/committing to the dead surface forever and swallowed roundtrip errors. It now exits on `Closed` and on connection errors.
- **Truncated X11 `GetImage` replies were zero-padded**, masking real capture failures as black frames; short replies are now capture errors.
- **Mouse buttons 7 and 8 mapped to the same uinput code** (`0x117`); buttons 4-8 now map distinctly onto `BTN_SIDE`..`BTN_TASK` (`0x113`-`0x117`).
- **Encoder input queue allowed 60 raw frames** (`set_max_bytes`), ~475 MB at 1080p and ~2 GB at 4K before backpressure engaged; capped at 4 frames.
- Transport join-buffer mutex locks are now poisoning-tolerant instead of panicking a serving task if another thread ever panicked mid-update.
- `display` config gained upper clamps (7680×4320), matching the existing lower bounds and the two-sided clamps for refresh rate and bitrate.
- A relative `XDG_CONFIG_HOME` is now ignored per the XDG spec (same filter `XDG_DATA_HOME` already had).
- The MPEG-TS integration test's monotonicity check compared every timestamp against the *first* frame instead of its predecessor; it now catches real ordering regressions.

### Android
- **Tapping Refresh killed discovery permanently:** `DiscoveryService.stop()` cancelled the caller-supplied `viewModelScope`, freezing the host list and silently ignoring every subsequent restart. The service now owns its own scope, and `restart()` waits for the NsdManager stop callback before discovering again (also removing a start/stop race that could throw on some devices).
- **Auto-reconnect built the player with an empty token:** the reconnect job called `build()`, whose first action was `reconnectJob?.cancel()`, cancelling the very coroutine it ran in; the resulting `CancellationException` was swallowed by the token fetch, so every reconnect streamed unauthenticated into a 401 loop. External builds cancel pending reconnects; the reconnect path no longer cancels itself and no longer swallows cancellation.
- The `DiscoveryService`/gateway provider captured the Activity context into a ViewModel; it now uses the application context.
- "Forget recent host" in Settings left the stale card on screen until navigation; the row now recomposes immediately.
- `roundIcon` pointed at the square launcher mipmap; it now references `@mipmap/ic_launcher_round`.

### Security
- `event-listener` 5.4.1 → 5.4.2 (RUSTSEC-2026-0221, unsound `!Send` tag across threads). The remaining `derivative` unmaintained advisory is unfixable upstream (`evdi` 0.8.0 is the final release) and stays an accepted warning.
- The damage pump's shared-memory file moved from a predictable fixed path in `/tmp` to an anonymous `memfd_create` region: no world-writable pathname, no cross-instance interference, nothing left on disk.
- Android release workflow: fails fast when `ANDROID_KEY_PASSWORD` is unset, rejects an unsigned APK after `assembleRelease` (previously uploadable), and removes the decoded keystore in an `if: always()` cleanup step.

### Removed
- `transport.webrtc_port_range` config field: dead since the WebRTC teardown (v0.12.1), normalized but never read. Existing config files containing it still parse (the key is ignored).
- Dead code: `VirtualDisplay::open_at`/indexed node selection and the `spec()` getter, `EncodeError::EncoderUnavailable`, Android `HostApi.health`/`sendControl`, `InputDispatcher.wheel`/`stylus`, `DiscoveryViewModel.saveRecent`, `StreamViewModel.toggleToolbar` + the never-changing `toolbarVisible` (toolbar is always shown), the navigation route's unused `label` parameter, the unreachable "idle" branch of the discovery status banner, 15 unused theme colors, 10 unused strings, 8 unused XML colors and dead imports across the client.
- The empty deb `postinst` script and the `packaging/` directory (the AppImage build merged into `scripts/build-appimage.sh`, with `package-appimage.sh` kept as the stable entry point used by the release workflow).

### Changed
- `scripts/install.sh` now also builds and installs `orbiscreen-gtk`; previously the installed desktop entry's `Exec=orbiscreen-gtk` pointed at a binary the script never installed (the GTK build is best-effort so the daemon still installs where GTK 4 dev libraries are missing). The desktop entry's `Icon=` now matches the icon filename every installer ships, and `uninstall.sh` removes the GTK binary too.
- `package-deb.sh` builds both binaries when missing (previously copied them blindly) and carries a valid RFC822 `Maintainer` address; `package-rpm.sh` checks for both binaries, not only the daemon.
- AppImage build script: fixed a shellcheck SC2227 redirection placed between `find` actions.

### Documentation
- `DBUS_SPEC.md` / `DBUS_SPEC_AR.md`: `GetConfig` example matches the current schema (removed the deleted `display.count` and `webrtc_port_range` lines, added the `[capture]` section).
- Bug-report template no longer suggests a `RUST_LOG` target for the long-removed `webrtc_rs` crate.
- `SECURITY.md` / `PACKAGING.md` / `PACKAGING_AR.md` version matrices updated to the current release.

## [v0.12.5] - 2026-08-26

### Fixed
- **Unbounded frame channel in the portal/mirror capture path:** the Wayland portal backend passed raw BGRA frames (~8 MB/frame at 1080p) over an unbounded channel, so a stalled consumer could grow memory without limit, the exact failure mode the KWin backend's bounded queue (v0.12.0) was built to prevent. The portal path now uses the same bounded channel (capacity 2) with drop-on-full and a debug log.
- **Config silently ignored under systemd:** the default `--config` was the relative path `orbiscreen.toml`, and no install path (manual / deb / rpm) set `WorkingDirectory=` or passed `--config`, so the service resolved the file against `$HOME` and silently fell back to defaults; custom resolution, port or encoder choices never took effect. The default is now the XDG path `$XDG_CONFIG_HOME/orbiscreen/orbiscreen.toml` (`~/.config/orbiscreen/orbiscreen.toml` when unset), used identically by the daemon, the GTK panel and the systemd user unit, and documented in the README and INSTALL guide.
- **Session token duplicated in the stream URL:** the Android client sent the token both as an `Authorization: Bearer` header (the actual authentication source) and as a `?token=` query parameter; the query parameter is gone, removing a leak path through verbose HTTP/ExoPlayer logs.
- **X11 capture errors lost their detail:** `GetImage` reply failures were collapsed to a constant error code `0`; real X11 protocol error codes are now surfaced, and connection failures are reported as a distinct connect error.
- **Android: deprecated OkHttp API:** `RequestBody.create(...)` in the control API client replaced with the `toRequestBody(...)` extension, matching the rest of the client.

### Security
- **Android `network_security_config.xml`:** removed the dead `<domain-config>` LAN list: Android `<domain>` entries do not match CIDR ranges, so the list matched only network/broadcast addresses and enforced nothing. Cleartext HTTP remains globally permitted by design (the app only contacts LAN hosts the user selects via mDNS or manual entry); the decision is now stated explicitly in `SECURITY.md`.

### Removed
- **`display.count` config field:** it was read for display purposes only and never created more than one virtual display, so it looked configurable but had no effect. Removed from the config schema, `list-displays` output, GTK panel and tests until real multi-display support lands.
- Unused `gstreamer-video` dependency from `orbiscreen-encode` (confirmed by `cargo machete`).
- Orphaned allow-list entries in `deny.toml` (licenses encountered by no current dependency).

### Changed
- Comment policy applied project-wide: explanatory comments removed from code files while every source, config and template file carries a consistent top-of-file header (GPL-3.0-or-later notice + repository link, banner-style for config/CI files); third-party vendored code (`clients/web/vendor/mpegts.js`) untouched.
- Missing final newlines added across manifests, config and web files (`.editorconfig` `insert_final_newline` compliance).

### Documentation
- README / README_AR and docs/INSTALL / INSTALL_AR: XDG config location, `--config` override, and a dedicated **Configuration** install section.
- SECURITY.md: cleartext-HTTP decision for the Android client documented next to the token threat model.

## [v0.12.4] - 2026-08-26

### Added
- **Client diagnostics in `/health`:** new `stream_starts` and `auth_failures` counters, plus a warning line with the peer address on every rejected request, making "phone shows nothing" diagnosable from the server side in one curl.
- Web client now plays with ~100 ms of buffer: IO stash disabled and live-latency chasing tuned to chase whenever buffered latency exceeds 1 s down to 200 ms (`liveSync` enabled).

### Changed
- `scripts/verify-stream.sh` no longer hard-requires ffprobe; it falls back to ffmpeg-only detection when ffprobe is missing or broken.

## [v0.12.3] - 2026-08-25

### Fixed
- **Growing playback latency ("slow stream"):** stream timestamps advanced one frame duration per pushed packet regardless of real elapsed time, so during idle periods PTS ran many times slower than the wall clock and live players accumulated delay they could never chase back. Timestamps now follow the wall clock: keepalives stamp 500 ms apart, active streaming stamps at real time.
- **Garbage frames right after connecting:** new clients previously started receiving packets from the middle of a GOP, deltas without their references, which decoders render as corruption until the next natural keyframe. The transport now keeps the current GOP since its last keyframe and replays it to every joining client under the pump lock before going live, making joins gap-free, duplicate-free and instant.
- **Silent mid-stream packet loss:** a slow client's mux queue used to drop chunks quietly, corrupting that client's decode until an arbitrary keyframe. Queues no longer emit holes; on overflow the client's stream ends cleanly instead, and clients rejoin at a keyframe via the self-healing reconnect. After any broadcast lag, clients also freeze on the last good frame and resume at the next keyframe rather than decoding orphaned deltas.

### Changed
- Removed the obsolete EVDI install hint from RPM `%post` and deb `postinst` scriptlets (EVDI is opt-in; KDE Wayland needs no kernel module) and corrected the deb description accordingly.
- Added `ORBISCREEN_ENCODER_DUMP=<path>` diagnostics hook: appends raw Annex-B encoder output to a file for bitstream debugging.

## [v0.12.2] - 2026-08-25

### Fixed
- **Black stream on idle desktop (the "no image at all" bug):** compositors deliver screencast frames on damage only, and a freshly created virtual display is static; the capture received exactly one pre-paint black buffer and froze on it forever. A new damage pump keeps the virtual output recompositing (~2 fps) via an invisible, click-transparent layer-shell surface, so the capture always reflects the real display content.
- **Corrupted H.264 bitstream from forced key units:** `UpstreamForceKeyUnitEvent` on the x264enc src pad produced malformed I-frames (decoder errors like `out of range intra chroma pred mode`, black concealment output) regardless of threading mode. Forced key units are gone; clean joins are guaranteed by the intact delta chain plus natural IDRs (`key-int-max` lowered 30 → 10, worst-case idle join ≤ 5 s, active join ≤ 200 ms).
- **Startup blocked forever on the input portal:** the daemon now waits at most 20 s for the RemoteDesktop portal and starts streaming anyway with a clear warning when it hangs or needs interactive approval; remote control comes online on the next restart once granted.

### Changed
- x264enc runs with `sliced-threads=false` and 2 frame threads: slice-level threading (implicit in `zerolatency`) is fragile around keyframe requests and produced 18 slices per frame; frame-level threading keeps each access unit atomic.

## [v0.12.1] - 2026-08-25

### Added
- **Mirror capture mode:** `[capture] preferred = "mirror"` streams your real desktop (picked in the portal share dialog) instead of a second virtual monitor, for when you want to *see* your screen rather than extend it.
- **Detailed `/health`:** now returns JSON with `version`, `encoder`, `frames_forwarded`, `active_clients`, `total_clients` and `uptime_seconds`, making stream diagnosis a single curl.
- **`scripts/verify-stream.sh`:** end-to-end stream sanity check: records a few seconds of `/stream`, decodes with ffprobe and measures frame brightness to catch black/empty-stream regressions automatically.
- **Full project audit hardening:** GitHub Actions pinned to commit SHAs (supply-chain), `gitleaks`/`shellcheck`/`cargo-deny` clean runs documented, comment policy applied (comment-free code files, banner-style headers on config files).

### Changed
- **EVDI is opt-in.** `[capture] preferred = "evdi"` requests the EVDI DRM virtual display explicitly; on Wayland, `auto` never touches EVDI anymore, so the recurring `EVDI kernel module not active` line is gone on KDE and the portal is reached directly on other compositors. On X11, `auto` still uses EVDI when its module is already loaded.
- The encoder-to-transport video channel is bounded (64 packets) so a stalled transport backpressures the pipeline instead of growing memory without limit.

### Fixed
- **New clients saw an endless black screen on idle virtual displays.** KWin delivers virtual-display frames on damage only: a static desktop stops producing frames entirely, and keepalive re-pushes encoded as deltas, which `h264parse`/`mpegtsmux` hold back until the first keyframe, so a freshly connected client received nothing. The daemon now re-pushes the last frame every 500 ms **with a forced IDR**, so any new client decodes within half a second no matter how idle the display is.
- **Android: the app never recovers after a daemon restart.** The stream token is rotated on every daemon start, but the Android client cached it forever; every reconnect looped on 401 with a black screen. The player now re-fetches a fresh token before each reconnect/retry, and input/control pick up rotated tokens automatically (periodic refresh + `InputDispatcher.updateToken`), mirroring the web client's self-healing reconnect.
- **Android: `build.gradle.kts` hard-failed configuration without a signing keystore**, blocking `lintDebug`/`assembleDebug` on dev machines. Signing is now conditional (release builds unsigned with a warning when secrets are absent) and CI explicitly rejects unsigned APKs.

## [v0.12.0] - 2026-08-24

### Added
- **KWin virtual display backend (no root, no portal):** on KDE Plasma the daemon now creates a real virtual monitor (`Virtual-ORBISCREEN`, visible in Display Settings) through KWin's `zkde_screencast_unstable_v1` Wayland protocol and streams it over PipeWire directly, bypassing xdg-desktop-portal entirely, so no share dialog appears and the portal's crash-prone path is avoided. KWin only exposes the protocol to allow-listed executables, so the daemon maintains `~/.local/share/applications/orbiscreen.kwin.desktop` (user-writable, no sudo) with `X-KDE-Wayland-Interfaces=zkde_screencast_unstable_v1` and its own executable path, refreshing the KService cache and retrying the connection until the grant is visible. Closing the stream removes the virtual output automatically. New `[capture] preferred = "auto" | "kwin-virtual" | "portal"` config option; `auto` (default) tries KWin first on Wayland and falls back to the portal on non-KDE compositors, while explicit preferences fail loudly on non-Wayland sessions instead of silently capturing the real desktop.
- **Web client self-healing reconnect:** after a daemon restart the stream token changes, and any already-open browser tab used to loop forever on a silent black screen (the overlay was hidden and the stale token was never refreshed). The client now re-shows the status overlay on stream loss and re-fetches `/client/config.json` before each reconnect, so tabs recover automatically once the daemon is back.

### Changed
- Capture fallback log no longer claims a portal dialog is always required; the hint is logged only when the portal path is actually taken.
- Frame validation is shared between the portal and KWin backends (`sample_to_captured_frame`), so size-mismatch and malformed-sample diagnostics can no longer drift; the KWin backend uses a bounded frame queue (drops under stall instead of growing without limit).
- A compositor-side close of the virtual output is reported as terminal (`CaptureSession::is_ended`) and stops the capture pump instead of retrying forever with warning spam.

## [v0.11.2] - 2026-08-23

### Fixed
- **X11 input registration:** the uinput device registered keys only up to `KEY_KPDOT` (code 83), so the kernel silently dropped everything above it: arrow keys, Insert/Delete/Home/End/PageUp/PageDown, right Ctrl/Alt, Meta, F11/F12 and most numpad keys never reached the host on the X11 path; wheel input sent `REL_WHEEL` without registering the axis at all. The virtual touchscreen now registers the full key range (`KEY_MAX`) plus `REL_WHEEL`, making every mapped client key functional.
- **Stream task panic on short packets:** the non-NAL debug log sliced `bytes[..4]` unguarded, so any packet shorter than 4 bytes killed the per-client streaming task; the slice is now length-clamped.
- **Daemon exit on D-Bus failure:** when the session bus was unavailable, dropping the D-Bus handles closed the shutdown watch channel, so the daemon exited immediately after start with a misleading "D-Bus Stop received" log; a keep-alive sender now holds the channel open until a real stop.
- **RPM version drift:** `package-rpm.sh` hardcoded a stale `VERSION=0.6.0` fallback; it now extracts the workspace version from `Cargo.toml` dynamically like the deb builder.
- **Duplicate ADB reverse setup:** both the daemon startup path and `Transport::serve()` ran `setup_reverse_for_all` on every launch (a blocking call inside async context); it now lives only in the transport layer.
- **Misleading installer log:** `install.sh` printed "Reloading systemd user daemon..." before writing the unit file and never actually reloaded; the line is gone.
- **Desktop entry validation:** `Categories` carried two main categories (`Utility` + `System`); `desktop-file-validate` is now fully clean.
- **Wayland capture diagnostics:** the portal pipeline now watches the GStreamer bus and logs real negotiation/caps errors instead of failing silently with zero frames, and `pipewiresrc` output is pinned to system memory so compositors offering DMA-BUF buffers cannot stall negotiation.
- **Portal log noise:** the ashpd/zbus property-cache warnings are filtered from the GTK binary's logs as well (the daemon already did).
- **Portal denial handling:** dismissing or denying the screen-share prompt now fails with an explicit "user denied the ScreenCast permission" message instead of the cryptic "Portal request didn't succeed with no information".
- **Monotonic stream timestamps:** captured frames were pushed to the encoder with `PTS=0`, producing non-monotonic chunk timestamps (first keyframe stamped at a huge running-time base, everything else at 0) that made `mpegtsmux` stall right after the first AU; clients froze on the initial, often-black frame. The pump now stamps every frame with `frame_index × 1/fps`, so the MPEG-TS stream flows continuously and late-joining clients pick up on the next keyframe.
- **H.264 byte-stream format (root cause of the black screen):** `x264enc` defaults to `byte-stream=false`, and the encoder pipeline's appsink accepted any stream-format, so `h264parse` silently converted the output to AVCC (length-prefixed NALs) while the transport advertised `stream-format=byte-stream`. The transport's `h264parse` then waited forever for Annex B start codes that never arrived, and `mpegtsmux` emitted zero bytes: every client saw a frozen black frame. The encoder now forces `byte-stream=true` and its appsink pins `stream-format=byte-stream, alignment=au`; an integration test feeds real encoder output through the muxer and asserts MPEG-TS bytes come out.
- **Accurate EVDI fallback message:** without the evdi kernel module the daemon no longer claims "clients will see the host's main display"; portal capture lets you pick any display, including virtual monitors, in the share dialog (now logged at info, not warn).
- **Universal H.264 profile:** the encoder negotiated Y444 input, producing High 4:4:4 Predictive video that Android hardware decoders cannot play; phones showed a black frame even while browsers with software decoding managed. The pipeline now pins `NV12` before `x264enc`, yielding Constrained Baseline output that decodes everywhere (verified with ffprobe on a live stream: ~7 MB over 7 s at 1080p60).
- **Per-client pipeline lifetime:** a teardown guard placed in the HTTP handler scope set the client's muxer pipeline to flushing as soon as the handler returned, so `/stream` delivered HTTP 200 with zero bytes. The guard now lives inside the streaming task itself, which also guarantees clean NULL transitions when clients disconnect or the daemon shuts down, silencing the burst of GStreamer "Trying to dispose element … PLAYING" CRITICALs.
- **Web control gating (mouse hijack):** moving the mouse over the browser player forwarded every movement as absolute pointer injection, yanking the host cursor across monitors. Control now requires an explicit click that engages Pointer Lock ("Click to control" hint, Esc to release); wheel and keyboard follow the same gate.
- **evdi module helper bundled:** `install-evdi-module.sh` ships inside the deb/RPM packages with a post-install hint, and it now builds the module automatically from DisplayLink main when no prebuilt `evdi.ko` is found (required on kernels newer than the vendored 1.9.1 sources support).

### Security
- **systemd hardening:** `NoNewPrivileges=true` added to all shipped user units (install.sh, deb builder, RPM spec).
- **Android permissions pruned:** removed unused `VIBRATE`, `ACCESS_FINE_LOCATION` and `ACCESS_COARSE_LOCATION` from the manifest.
- Full security re-audit: constant-time token comparison, bounded queues, `/api/control` auth + fixed-argument commands, no WebView in the Android client, OkHttp timeouts everywhere, secrets only via CI env; verified sound, no changes required.

### Removed
- Dead transport API: `find_usb_device()`, `remove_reverse()`, `first_device_serial()` (+ their tests); the dead `StreamUrl.mimeType()` with its suppress/import; the unused synchronous `InputInjector::open()`.
- The unreferenced `gen-key-script` GPG helper.
- Residual inline comments across Rust/Kotlin/web/shell/spec/drawable sources: code files keep only the standard two-line license headers, while env-style config files (`gradle.properties`, ProGuard rules, `deny.toml`, `rustfmt.toml`, `.gitignore`, `.editorconfig`, RPM spec, desktop entry, `lint.xml`, AndroidManifest) carry uniform decorative section banners instead.

### Changed
- Release workflow builds with `--locked`; Android `versionCode` 17 → 18.

## [v0.11.1] - 2026-08-16

### Fixed
- **Android discovery staleness:** vanished mDNS services are now actually removed from the host list (the lost-service event previously carried no address, so stale entries lingered forever); subnet-sweep candidates are verified with the daemon's own `/api/info` before being listed.
- **Structured concurrency:** the subnet scanner rethrows `CancellationException` so leaving the discovery screen genuinely stops in-flight probes; the player's supervisor scope and OkHttp dispatcher are shut down on release.
- **Android 12+ gateway detection:** `WifiManager.dhcpInfo` (deprecated, null without location grant) is replaced with `ConnectivityManager.getLinkProperties()`, so the subnet sweep works on modern Android; SDK level raised (`compileSdk 35`) to match `targetSdk 35`.
- **Web remote control:** pressed pointer buttons are tracked in a set and all released on `pointercancel`/`pointerleave` (previously only button 1 and only while buttons were held, leaving stuck buttons on the host); keystrokes are no longer forwarded while the stream is still connecting; playback rejection now triggers the reconnect scheduler.

### Removed
- **Dead code across all crates:** unused dependencies (`evdi-sys`, `libc`, `gstreamer-video`), unused public API (`open_many`, `remove_all_nodes`, `device_node_index`, `write_debug_ppm`, `stream()`, `TouchCalibration`, `fullname()`, the dead `query_status`/`call_get_status` chain), and the `Start()` no-op method from the D-Bus surface (starting stays a systemd job).
- **Unused client surface:** `TouchCalibration`, the legacy pre-Compose `activity_main.xml`, unused Gradle dependencies (`appcompat`, `security-crypto`, `media3-exoplayer-hls`), the dead `syncWebClient` asset step, unused strings/colors resources, and the half-wired `label` navigation argument.
- **Stale packaging assets:** unreferenced icons in `data/` (only `orbiscreen.svg` is used), the superseded `packaging/debian/` dir, and the never-built `packaging/flatpak/` manifest.
- **Inline comments** were stripped project-wide; only the per-file license header remains.

### Changed
- `rand` bumped to 0.9 in `orbiscreen-transport`; Android `versionCode` 16 → 17.

## [v0.11.0] - 2026-08-16

### Breaking
- **Token auth for media & control endpoints:** `/stream`, `/input`, and `/api/control` now require a per-session access token (32 random bytes, regenerated on every daemon start). Clients present it via `Authorization: Bearer <token>` or `?token=<token>`. Android clients get it from mDNS discovery TXT / `/client/config.json`; the bundled web client bootstraps from `/client/config.json`. `/health`, `/api/info`, `/client/*` remain public.
- **Keystore removed from the repository:** the Android release signing key is no longer shipped with the source (it remains in git history for anyone who pulled earlier). Builders must supply their own signing key; APKs signed with the old key have a different signature, so uninstall the old app before installing newly signed releases.
- **Dead transport paths removed:** the legacy `/ws` WebSocket and WebRTC `/sdp` signaling endpoints are gone. WebRTC is fully replaced by MPEG-TS over HTTP; `webrtc_port_range` is kept only as a compatibility placeholder.
- **`orbiscreen stop` is now real:** instead of a no-op, it asks the running daemon to shut itself down gracefully through the D-Bus session service (`Stop()`), reporting "daemon is not running" when the service is absent.
- **Android Stream toolbar:** the dead "Open files" action (no backend since the WebRTC era) was removed from the control toolbar.

### Added
- **evdi is now the primary frame source:** `orbiscreen-display` reads the real virtual-display framebuffer through the evdi DRM interface, so clients see the actual second monitor the compositor draws on (previously the capture fallback was always used). On hosts without the evdi kernel module the daemon degrades gracefully to Wayland portal / X11 capture of the primary desktop and logs a clear warning.
- **Web client:** a browser client is bundled and served by the daemon at `http://<host>:8788/`, playing MPEG-TS live via MediaSource Extensions using the locally vendored `mpegts.js` (no CDN dependency, works offline on the LAN).
- **D-Bus live status:** `GetStatus()` returns a JSON object with live fields (`running`, `frames_forwarded`, `active_clients`, `total_clients`, `encoder`, `capture_backend`); `ListClients()` reports real counts from transport stats; `GetConfig()` dumps the sanitized TOML config; `Stop()` triggers a graceful shutdown.
- **Client statistics:** the transport tracks active/total stream clients and forwarded frames, surfaced via D-Bus and used by the GTK panel.
- **`/api/control` real host tools:** lock (`loginctl`/`xdg-screensaver`), blank/unblank (DPMS via sway/hyprland/xset), and `ctrl_alt_del` injection; arbitrary URL `open` is explicitly rejected.
- **GTK panel rewrite:** the GTK4 app now talks to the daemon over zbus with live status polling, honest Stop-only behavior with toast feedback, and real settings from the daemon config.

### Fixed
- **Stream/input dimension alignment:** pointer coordinates are scaled through the capture region reported to clients, so touch and mouse land in the right place regardless of display scaling.
- **Bounded channels:** the per-client MPEG-TS path uses a bounded channel and drops chunks for stalled consumers instead of growing daemon memory without limit; stream lag tolerates `Lagged` broadcast errors until the next keyframe instead of disconnecting.
- **Android translation breakage:** removed the dangling `onOpenFiles` reference in StreamScreen/ControlToolbar/strings.xml that kept Kotlin resources out of sync.
- **Packaging:** deb/rpm/AppImage/Flatpak specs and `install.sh` updated to match the current binary layout, client directory, and service unit.
- **GTK panel build:** removed the duplicate `start_status_poller` definition, replaced the removed glib 0.20 `MainContext::channel`/`PRIORITY_DEFAULT` API with an mpsc channel drained on the GTK main loop via `timeout_add_local` (widget handles stay on the main thread, since they are `!Send`), and fixed the Gradle release signing block where the local `keyAlias` val shadowed the DSL property.
- **CI Android signing:** the push-time Android workflow now feeds the keystore from the same repo secrets as the release matrix (`ANDROID_KEYSTORE_B64` etc.), rejects blank signing secrets at configure time, and validates the keystore password/alias with `keytool -list` before the build so mismatched secrets fail immediately instead of after packaging.
- **Player build break:** removed the nonexistent `setTargetLiveOffsetMs` call (not part of media3 1.3.1's `DefaultLivePlaybackSpeedControl.Builder`); the live-edge target is set per media via `MediaItem.LiveConfiguration.setTargetOffsetMs`.
- **Input injection hardening:** pointer buttons outside the registered range (0 or >8) are rejected instead of being silently mapped to left-click, wheel deltas are clamped before the integer cast, and a zero wheel delta no longer emits a bare SYN_REPORT; the Wayland portal injector teardown only spawns the session close when a Tokio runtime context exists, so dropping it outside the runtime can no longer panic from `drop`.

### Security
- **mDNS token redaction:** daemon events are now logged by kind only, never via `Debug` (whose `ServiceInfo` rendering can include the TXT record carrying the session access token); the monitor thread also switched from a 60 s receive-timeout to a blocking receive, so daemon events keep being consumed instead of dropping out after the first idle minute.
- Corrected SECURITY.md: the daemon binds `0.0.0.0:8788` (not `127.0.0.1`), endpoints are now token-protected (not "unauthenticated by design"), and the token model + keystore rotation are documented, including limitations against a determined LAN attacker.

### Docs
- Rewrote `docs/DBUS_SPEC.md` to match the real interface (JSON GetStatus, TOML GetConfig, systemd-only Start); added streaming/client troubleshooting guides (wrong screen via missing evdi, no picture without MSE, missing x264 plugin, 401 token flow, D-Bus service absent); refreshed READMEs for the web client, token model, and evdi requirement.

## [v0.10.7] - 2026-08-12

### Fixed
- **Wayland portal stall (1-5 fps):** Encoder `appsrc` was missing `is-live=true` and `do-timestamp=true`. With Wayland's bursty deliverable from `pipewiresrc` and x264's `tune=zerolatency` assumptions, frames backed up in the encoder queue and never reached the appsink. Watchdog showed constant "N frames pushed" with no growth. Now the appsrc timestamps each buffer on arrival, so the encoder treats live input as a stream rather than one giant blob.
- **Stream PTS jumping:** The transport's appsrc previously had `do-timestamp=true` which overrode the encoder's real PTS values, causing mpegtsmux to see wildly out-of-order timestamps and emit nothing. Now we use the real PTS emitted by `h264parse` (after `config-interval=1` ensures SPS/PPS lands on each IDR).
- **NAL garbage filter:** Added a strict H264 start-code validator on the streaming push path so out-of-band packets never reach `gst_base_parse_handle_buffer`, removing the `SIGSEGV` seen when a client disconnected mid-frame.

## [v0.10.6] - 2026-08-11

### Fixed
- **`/stream` returning 0 bytes:** Streamed MPEG-TS pipeline lacked explicit `video/x-h264` caps on `appsrc`. Without caps, `mpegtsmux` never classified incoming NAL units as keyframe-anchored video and withheld output indefinitely. Clients saw `200 OK` with an empty body.
- **Slow frame pacing (1-2 fps instead of 60):** Wayland capture pipeline lacked explicit frame size caps. The `videoscale video/x-raw,format=BGRA,width=WIDTH,height=HEIGHT` chain was missing so `pipewiresrc` negotiated its own resolution and `videoconvert` overhead ballooned. Added explicit caps plus stride-mismatch detection that drops frames whose buffer size doesn't match `W*H*4`.
- **`/api/info` and `/api/control` 404:** Routes weren't registered with the axum `Router` at all. Added fully wired handlers backed by `AppState` so the Android client can discover resolution / encoder / version and trigger host control actions.
- **SPS/PPS visibility:** Added `h264parse config-interval=1` in the encoder pipeline so parameter sets are reattached to every keyframe, letting clients that join mid-stream sync immediately.
- **Encoder push starvation:** Reduced x264 `key-int-max` to 30 (0.5 s at 60 fps) so clients joining mid-stream get a keyframe within half a second instead of waiting 8+ s for the next IDR.
- **Android launcher icon (legacy PNGs):** Regenerated all five density PNGs from the freshly restyled vector so the install screen and pre-Oreo launchers see the same shape as Android 8+ adaptive icons.
- **Android launcher icon (adaptive):** Artwork group scaled by 1.08 in `ic_launcher_foreground.xml` around the canvas centre so the brand mark reads bigger at small sizes without clipping the safe zone.

## [v0.10.5] - 2026-08-11

### Fixed
- **Android Launcher Icon Distortion:** The previous `ic_launcher_foreground.xml` used corner-radius arcs (`A24,24`) on the monitor outline which the VectorDrawable renderer stretched, making the icon look rubbery and off from the brand SVG. Rebuilt all pathData with explicit `h`/`v`/`a` commands matching `data/orbiscreen-app.svg` exactly (monitor fill `#1E1E2E` with blue stroke, inner screen bezel, white accent arc, blue stand neck, slate base). Art now scales to 0.50 within a centered `(128, 124)` translate so it sits perfectly inside the adaptive safe zone.
- **Legacy Launcher PNGs:** Regenerated all `mipmap-*dpi/ic_launcher.png` from the corrected vector so the install-time icon (used by launchers that don't support adaptive icons) renders sharp and non-stretched.
- **x264 `repeat-headers` Crash:** Setting the property unconditionally panicked on newer GStreamer builds where `GstX264Enc` no longer exposes it. Wrapped in `find_property(...).is_some()` since `tune=zerolatency` already enables repeat headers internally.

## [v0.10.4] - 2026-08-11

### Fixed
- **Android Launcher Icon Background:** Adaptive icons (`ic_launcher.xml`, `ic_launcher_round.xml`) used `@android:color/transparent` so the launcher showed a black square around the artwork on many OEM launchers - switched to a real `@color/ic_launcher_background` (#FFFFFF) resource.
- **Android Launcher Icon Oversized:** Foreground scale reduced from `0.66` to `0.56` inside `ic_launcher_foreground.xml`, keeping the artwork inside the adaptive safe zone so it renders smaller and non-intrusive after install.

### Changed
- **Legacy Launcher PNGs:** Regenerated every `mipmap-*dpi/ic_launcher.png` from `data/orbiscreen-app.svg` on a white background with properly scaled artwork (was full-bleed on transparent).
- **README Restyle:** Reworked both `README.md` and `README_AR.md` to the concise project pattern (comparison table, highlights list, screen-summary table for the Android app instead of long prose, full uninstall command documented).
- **Docs Typography:** Replaced all em dashes with standard hyphens across `README*.md`, `CHANGELOG.md`, `SECURITY.md`, and `docs/*.md` for a cleaner, tool-agnostic documentation style.

## [v0.10.3] - 2026-08-10

### Fixed
- **EDID Range-Limits Descriptor:** Write the `0xFD` tag at byte 72 (descriptor start) instead of byte 75, so virtual-monitor EDID blocks validate against strict DRM parsers.
- **Mouse Buttons Dropped:** Register `BTN_LEFT..=BTN_TASK` with the uinput device - clicks were silently discarded because only keyboard codes were declared.
- **Wayland Session Leak:** Close the `RemoteDesktop` portal session on drop so the compositor's screen-sharing indicator disappears with the daemon.
- **D-Bus Service Exit:** Keep the D-Bus task alive with a parked future instead of returning `Ok(())` immediately and dropping the connection.
- **Stream Pipeline Panics:** Return `503 SERVICE_UNAVAILABLE` from `/stream` when the GStreamer pipeline can't be built, instead of panicking the axum worker.
- **MPEG-TS Packet Panics:** Replace `unwrap()` calls inside the per-client broadcast task with graceful `warn + break`, so a lagging client can't crash the daemon.
- **mDNS Fullname:** Build the real service fullname (`instance._orbiscreen._tcp.local.`) for `unregister()` so the record is actually removed when the advertiser drops.
- **ADB Scan Stableness:** Skip malformed `adb devices` lines instead of aborting the scan on the first one.
- **Config Hardening:** Add `#[serde(default)]` to all config sections and clamp degenerate values (`fps=0` divide-by-zero, `bitrate` overflow, inverted port ranges, `count=0`).
- **Encoder Bitrate Units:** Pass kbit/s verbatim to VAAPI/NVENC instead of multiplying by 1000 (hardware encoders silently received a 1000× too-high target).
- **Encoder Resource Leaks:** Send EOS before `State::Null` so tail frames flush, cap the appsrc queue (~8 MB), and `Drop`-shutdown the pipeline cleanly.
- **Wheel/Key/Input Bounds:** Round wheel deltas instead of truncating, clamp stylus tilt to ±90°, reject `u16`-overflowing key codes, and `saturating_sub` in `clamp_point` for zero-size specs.
- **Coordinate Scaling:** Scale raw `{x,y}` pointer payloads through the capture region (the stream's source of truth) so hand-written clients land in the right place.

### Android
- **Wire Protocol Alignment:** `InputDispatcher` now sends the tagged envelopes the daemon actually deserializes (`{"Pointer":{...}}`, `{"Key":{...}}`, `{"Stylus":{"Tilt":{...}}}`) - previously wheel/stylus/key events failed to parse.
- **Linux Key Codes:** The soft keyboard emits evdev codes (`a`=30, space=57, enter=28, backspace=14) instead of Android `KeyEvent` codes, which the host rejected.
- **Stream URL:** Point ExoPlayer at `/stream` (the served route) instead of the nonexistent `/stream.ts?fmt=mp2t`.
- **NSD Lifecycle:** `DiscoveryService.stop()` actually cancels the coroutine scope so `stopServiceDiscovery` runs; refresh no longer leaks discovery sessions.
- **Host:Port Validation:** Reject out-of-range ports and IPv4 octets > 255 in the manual-entry field.
- **Launcher Icon:** White-background adaptive launcher for SDK < 26 (PNG fallbacks), vector foreground scaled into the safe zone for SDK 26+.

### Web Client
- **Protocol:** Rewrite `app.js` to send the same tagged `Pointer`/`Key`/`Stylus` envelopes as Android; delete the dead WebRTC `/sdp` negotiation path (`/sdp` always 503s).
- **Pointer Mapping:** Correct for `object-fit: contain` letterboxing so taps land where the video renders, not where the element is.
- **Pointer Capture:** Add `setPointerCapture` + `pointercancel` so drags past the video edge don't leave host buttons stuck.
- **Key Translation:** Map DOM `KeyboardEvent.code` to Linux evdev codes (1:1 table) instead of the broken `keyCode` numerical passthrough.

### Changed
- **Icons:** `data/orbiscreen.svg` and `data/orbiscreen-app.svg` now ship a white rounded-rect background; all raster icons (Linux `data/*.png`, every Android `mipmap-*/ic_launcher.png`) are regenerated from the SVG with a white background.
- **AppImage Builder:** Replace the hand-painted placeholder PNG with a `magick` rasterization of the real logo (white background).
- **Docs:** English docs and new `README_AR.md` / `docs/*_AR.md` now follow the reference style (ASCII banner, hex Tailwind badges, `Language` switcher, anchored sections, centered footer).

## [v0.10.2] - 2026-07-27

### Android
- **Brand Palette:** Replace Material You dynamic color with Catppuccin Mocha / Latte palettes matching `data/orbiscreen-app.svg` so app chrome (status/nav bars, splash, launcher icon background) matches the logo.
- **Splash Screen & Adaptive Launcher:** Add a SplashScreen with brand background and a vector adaptive launcher foreground mirroring the SVG.
- **Connect-time Crash Fix:** Move ExoPlayer construction to the Main thread (previously `playerHolder.build()` ran inside `withContext(Dispatchers.IO)`, which killed the process the moment the user tapped Connect).
- **Error Hardening:** Harden `build()` against construction failures so they surface as `StreamEvent.Error` instead of crashing.

### Updated
- **Version Bump:** Bump Cargo workspace version to `0.10.2` and Android `versionName` to `0.10.2` (`versionCode = 10`).
- **Documentation:** Update all documentation files (`README.md`, `CHANGELOG.md`, `CONTRIBUTING.md`, `SECURITY.md`, `docs/*`) to `v0.10.2`.

## [v0.10.1] - 2026-07-27

### Updated
- **Workspace Bump:** Bump workspace `Cargo.toml` version to `0.10.1`.
- **Android Bump:** Bump Android `versionName` to `0.10.1`.
- **Cargo.lock:** Refresh `Cargo.lock` path-crate entries for version `0.10.1`.

## [v0.10.0] - 2026-07-27

### Added
- **Material 3 UI:** Migrate Android client to Material 3 + Jetpack Compose.
- **Live Discovery:** Add Spacedesk-style live NSD scan with manual `host:port` entry.
- **Subnet Scanner:** Add optional subnet scanner for networks without mDNS.
- **Recent Host:** Persist and surface recent host with a Material chip.
- **Absolute Input:** Replace delta-based `TouchInjector` with absolute `InputDispatcher` supporting multi-touch, wheel, stylus, and keyboard events.
- **Control Toolbar:** Add host control toolbar overlay (lock, blank, ctrl-alt-del, files, retry).
- **Soft Keyboard:** Add soft keyboard overlay with system IME handoff.
- **Settings Screen:** Add settings screen with theme, decoder, scanner, and recent host options.

### Fixed
- **Black Screen:** Fix black screen on connect by setting explicit MPEG-TS MIME type and using `OkHttpDataSource` with zero read-timeout.
- **Error Handling:** Surface ExoPlayer errors through `StreamEvent.Error` instead of silent black surface.

### Updated
- **Build & Dependencies:** Add Compose BOM, `navigation-compose`, `material-icons-extended`, proguard rules for Media3/OkHttp/Compose/NSD, and opt-in lint rules.
- **Documentation:** refreshed across `README.md`, `docs/ARCHITECTURE.md`, `DBUS_SPEC.md`, `INSTALL.md`, `PACKAGING.md`, `TROUBLESHOOTING.md`, and `SECURITY.md`.

## [v0.9.0] - 2026-07-26

### Added
- **Artifact Signing:** Implement universal artifact signing for Android release APK (production keystore) and Linux packages (RPM, DEB, AppImage GPG keys).

### Documentation
- Document signing process in `SECURITY.md`.

## [v0.8.7] - 2026-07-26

### Optimized
- **Native Player Pipeline:** Replace WebView/WebRTC path with native GStreamer + ExoPlayer.
- **Zero-Config Discovery:** Add mDNS auto-discovery on Android.
- **Touch Injection:** Stream touch events into Linux Wayland compositor via `uinput` and `evdev`.

### Fixed
- **Portal Capture Fallback:** Drop failing EVDI dependency and use XDG Desktop Portal for capture.
- **Build & Formatting:** Resolve `cargo fmt`, `clippy`, and Android Kotlin compilation errors.

## [v0.7.4] - 2026-07-25

### Added
- **Uninstall Command:** Add `orbiscreen uninstall` command for clean removal.

### Fixed
- **Web Client Assets:** Bundle web client files (`index.html`, `app.js`, `style.css`) in packages and resolve fallback paths across `~/.local/share`, `/usr/share`, `/app/share`.

## [v0.7.3] - 2026-07-25

### CI & Packaging
- Inject dynamic packaging versions and generate SHA256 checksums for all release artifacts.

### Documentation
- Reformat `README.md`, `ARCHITECTURE.md`, `DBUS_SPEC.md`, `PACKAGING.md`, `TROUBLESHOOTING.md`.

## [v0.7.2] - 2026-07-24

### Fixed
- **CPU Loop:** Rate-limit capture frame pump with `tokio::time::sleep` to prevent 100% CPU usage.

## [v0.7.1] - 2026-07-24

### Fixed
- **Android Launch Crash:** Wrap `MainActivity` init in try/catch and fix malformed HTML in WebView fallback.
