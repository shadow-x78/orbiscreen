<div align="center">

<a href="https://github.com/shadow-x78/orbiscreen">
  <img src="https://raw.githubusercontent.com/shadow-x78/orbiscreen/main/assets/logo/orbiscreen-banner.png" alt="Orbiscreen banner" width="100%" />
</a>

# Orbiscreen

Secondary monitor for Linux, powered by an Android tablet or phone.

[![Version](https://img.shields.io/badge/version-0.53.5-2563eb?style=for-the-badge&logo=semver)](CHANGELOG.md)
[![License](https://img.shields.io/badge/license-GPL--3.0-dc2626?style=for-the-badge&logo=gnu)](LICENSE)
![Rust](https://img.shields.io/badge/rust-1.92%2B-16a34a?style=for-the-badge&logo=rust)
![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20Android-9333ea?style=for-the-badge&logo=linux)

</div>

---

## Language

<a href="README.md">🇬🇧 English</a> · <a href="README_AR.md">🇸🇦 العربية</a>

**Website:** [orbiscreen.com](https://orbiscreen.com) · **Documentation:** [orbiscreen.com/docs](https://orbiscreen.com/docs)

---

## Table of Contents

- [Overview](#overview)
- [Comparison](#comparison)
- [Use cases](#use-cases)
- [Features](#features)
- [Desktop support](#desktop-support)
- [Installation](#installation)
- [Usage](#usage)
- [FAQ](#faq)
- [Documentation](#documentation)
- [License](#license)

---

<a id="overview"></a>
## Overview

Orbiscreen turns a spare Android tablet or phone into a secondary display for a Linux desktop. The host creates a virtual monitor, either as a kernel display through DisplayLink's `evdi` (COSMIC, GNOME, X11) or as a compositor-native output on KDE Plasma and wlroots compositors, with no root and no share dialog. The display is encoded as H.264 and streamed to Android or to a web browser, with reverse control from touch, mouse, keyboard, and a pressure-sensitive stylus.

https://github.com/user-attachments/assets/cc0c2614-3328-4869-a2e1-7b332290ccb5

<a id="comparison"></a>
## Comparison

| Capability | Spacedesk | Deskreen | Weylus | Sidecar | **Orbiscreen** |
| :--- | :---: | :---: | :---: | :---: | :---: |
| Linux host | ❌ Windows only | ✅ Web based | ✅ Web based | ❌ macOS only | ✅ |
| Wayland and X11 | ❌ | ⚠️ dummy plug | ⚠️ mirror only | ❌ | ✅ native |
| Extended display | ✅ Windows only | ❌ HDMI dummy | ❌ mirror only | ✅ Apple only | ✅ virtual monitor |
| Native Android client | ✅ | ❌ browser | ❌ browser | ❌ iPad | ✅ Compose |
| Hardware encoding | ✅ | ❌ | ⚠️ | ✅ | ✅ NVENC, VA-API |
| Measured latency | ~50-80 ms | ~150-300 ms | ~80-120 ms | ~30 ms | ~25-40 ms |
| Stylus pressure and tilt | ❌ | ❌ | ⚠️ pen only | ✅ | ✅ 4095 levels |
| Reverse touch and mouse | ✅ | ❌ | ⚠️ pen only | ✅ | ✅ multi-touch |
| Rootless on KDE, wlroots | N/A | ✅ | ❌ | N/A | ✅ |
| Open source | ❌ | ✅ GPL-3.0 | ✅ AGPL-3.0 | ❌ | ✅ GPL-3.0 |

<a id="use-cases"></a>
## Use cases

- Second screen for an Android tablet (Samsung Galaxy Tab, Xiaomi Pad, Lenovo Tab) without buying a portable monitor.
- Drawing tablet with pressure and tilt in Krita, GIMP, Blender, and Inkscape.
- Portrait monitor, rotated with the device, for terminals, documentation, and chat.
- Wired operation: USB carries the stream over Android Open Accessory, with no Wi-Fi and no `adb reverse`.

<a id="features"></a>
## Features

- Virtual display creation through the XDG Desktop Portal on GNOME 46+ and KDE Plasma 6+, through compositor IPC on wlroots, and through EVDI on X11 and COSMIC
- Stylus support: 4095 pressure levels, tilt, and in-air hover, exposed as a Linux input tablet through `uinput`
- Touchpad mode with double-tap drag, constrained to the virtual display bounds
- Low-latency encoding: H.264 via NVENC, VA-API, or x264, with GOP and rate control tuned for LAN play
- Transports: UDP Annex-B with Reed-Solomon FEC, WebTransport for browsers, USB AOA bulk, and HTTP MPEG-TS as fallback
- Discovery with mDNS, manual entry, and an optional subnet scanner
- Web client: no install, runs in Chromium browsers over WebTransport and WebCodecs
- Material 3 Android client with light and dark themes
- Host control over an authenticated API: lock, blank, unblank, Ctrl+Alt+Del
- D-Bus service and CLI (`orbiscreen start`, `stop`, `doctor`) with a systemd user unit
- Cryptographic signing of Linux and Android release artifacts

<a id="desktop-support"></a>
## Desktop support

| Environment | Virtual second display | Capture | Input |
|-------------|------------------------|---------|-------|
| KDE Plasma (Wayland) | ✅ native, Portal Virtual or zkde-screencast, no root | ✅ PipeWire | ✅ RemoteDesktop portal, uinput |
| COSMIC (Wayland) | ⚠️ via EVDI (`doctor --fix`) | ✅ Portal ScreenCast (PipeWire) | ✅ uinput, RemoteDesktop |
| Sway / Hyprland / wlroots | ✅ headless output via compositor IPC, no root | ✅ wlr-screencopy | ✅ virtual-pointer, virtual-keyboard |
| GNOME (Wayland) | ✅ Portal Virtual (GNOME 46+) or EVDI | ✅ Portal ScreenCast (PipeWire) | ✅ RemoteDesktop portal, persisted |
| XFCE / MATE / LXQt / Cinnamon (X11) | ✅ via EVDI | ✅ XShm root mirror | ✅ XTEST, uinput |
| Anything else | ✅ via EVDI | best available | best available |

`orbiscreen doctor` prints the detected compositor, the capture plan, and anything missing. `orbiscreen doctor --fix` installs the EVDI kernel module on detected distributions. Details: [Desktop Environment Support](docs/DE_SUPPORT.md).

<a id="installation"></a>
## Installation

**Ubuntu, Pop!_OS, Linux Mint (PPA):**

```bash
sudo add-apt-repository ppa:shadow-x78/ppa -y
sudo apt update && sudo apt install orbiscreen -y
```

**Fedora (COPR):**

```bash
sudo dnf copr enable shadow-x78/orbiscreen -y
sudo dnf install orbiscreen -y
```

**Arch Linux, Manjaro (PKGBUILD):**

```bash
git clone https://github.com/shadow-x78/orbiscreen.git
cd orbiscreen
makepkg -si
```

**AppImage:** download `orbiscreen-x86_64.AppImage` from [GitHub Releases](https://github.com/shadow-x78/orbiscreen/releases) and run it.

**Flatpak:** download `orbiscreen-x86_64.flatpak` from [GitHub Releases](https://github.com/shadow-x78/orbiscreen/releases) and install it with `flatpak install --user orbiscreen-x86_64.flatpak`.

**From source:**

```bash
git clone https://github.com/shadow-x78/orbiscreen.git ~/Orbiscreen
cd ~/Orbiscreen && ./scripts/install.sh
```

**Android:** install `orbiscreen-android-release.apk` from [GitHub Releases](https://github.com/shadow-x78/orbiscreen/releases). This is the recommended direct build with in-app updates; F-Droid is still under review. If you installed the F-Droid APK earlier, install the GitHub APK over it: no uninstall is needed and your data is preserved.

**Other packages:** Flatpak, Nixpkgs, Google Play, and AppImageHub metadata are prepared in `packaging/`; F-Droid is under review, and the existing PPA, COPR, AUR, and release builds are automated.

<a id="usage"></a>
## Usage

Start the daemon in the foreground, or enable the systemd user service:

```bash
orbiscreen start
systemctl --user enable --now orbiscreen
```

Commands:

```bash
orbiscreen start                              # run with auto environment detection
orbiscreen start --width 1920 --height 1080 --fps 60
orbiscreen display set 1920x1080@60            # persist a display size
orbiscreen doctor                             # diagnostics
orbiscreen doctor --fix                       # install missing dependencies
orbiscreen pair list                          # review device pairing requests
orbiscreen pair approve                       # accept the newest pairing request
orbiscreen profile list                       # list saved display profiles
orbiscreen profile save Desk                  # save the current virtual display layout
orbiscreen profile mirror Drawing --source primary
orbiscreen profile apply Desk                 # switch the active device to a profile
orbiscreen stop                               # stop a running daemon
orbiscreen update                             # check for a newer release
orbiscreen update --json                      # same, machine-readable
```

Run `orbiscreen version` or `orbiscreen update` to see whether a newer release
exists. Set `ORBISCREEN_NO_UPDATE_CHECK=1` to disable the check, for example in
offline or metered environments.

The encoder is chosen in the config file rather than on the command line:

```toml
[encode]
preferred_encoder = "auto"   # auto, nvenc, vaapi, or x264
```

Open the Android app, pick the discovered host, and enter the session token (delivered over mDNS or read with `orbiscreen doctor`).

### Display Profiles

On KDE Plasma Wayland (per-client KWin displays), Orbiscreen can save per-device display profiles. A profile stores the capture mode (`extended` or `mirror`), resolution/refresh rate, scale, rotation, and the virtual display's placement relative to a physical reference monitor. Profiles also record a fingerprint of the device and the current host monitor topology, so a matching profile can be applied automatically when the device reconnects. Profiles can be managed from the host GUI (Display → Display Profiles), the CLI, or selected from the Android and web settings sheets.

```bash
orbiscreen profile save Portable --no-auto     # save the currently active virtual layout
orbiscreen profile mirror Drawing --source eDP-1
orbiscreen profile list
orbiscreen profile apply Portable
```

Mirror profiles use KWin output replication (`kscreen-doctor output.<virtual>.mirror.<source>`), which requires KDE Plasma 6.7 or newer. Other desktop backends (GNOME/portal, evdi, wlroots, X11) do not support profiles and report `profiles_unsupported`. `orbiscreen profile delete` and `orbiscreen profile rename` manage saved entries. Profiles are stored in `~/.config/orbiscreen/profiles.toml`.

### Desktop window options

The host GUI uses the custom rounded Orbiscreen frame by default. When a tiling window manager or KDE tiling script (such as Krohnkite, Polonium, Sway, Hyprland or Niri) is detected, it automatically switches to the desktop's native frame instead. Open the `...` **More** menu and choose **Window** to override the choice:

- **Use System Window Frame**: drops the custom title bar, shadow margin and rounded border and uses the desktop's native decoration. This is enabled automatically in tiling environments so tiled windows sit edge to edge without gaps.
The custom title bar keeps the window controls on the right in English (left-to-right), mirrored to the left in right-to-left layouts such as Arabic. The window-frame option is saved in `~/.config/orbiscreen/gui.json` and applies immediately without restarting the GUI. Both title bars and the More menu follow the interface language.

### Android screen off when the host sleeps

When the host session is locked, idle, or suspended (detected through logind `Lock`/`IdleHint`/`PrepareForSleep` and the freedesktop ScreenSaver D-Bus interface), connected Android clients can dim their display: the app covers the screen in black, sets its window brightness to 0, and blocks touch/pen input while keeping the stream and Surface alive. When the host becomes active again, the overlay and brightness are restored and the stream resumes immediately (reconnecting if the host was suspended). This can be toggled in the Android app under Settings → Display Session → **Turn screen off when host sleeps** (enabled by default).

Android does not allow a normal app to power off the panel in hardware without locking the device, so this uses a black overlay with brightness 0: on AMOLED tablets the display appears off, while LCD backlights remain at minimum brightness. The `/api/host-state` endpoint exposes the host state to authenticated clients; older hosts return 404 and the Android app treats the host as active.

<a id="faq"></a>
## FAQ

<details>
<summary><b>Is this a true extended display or a mirror?</b></summary>
<br>
It is an independent virtual monitor placed next to your physical displays. Windows can be moved onto it, and the resolution is configurable up to 7680x4320 (8K).
</details>

<details>
<summary><b>Does it work on Wayland without root?</b></summary>
<br>
On KDE Plasma and wlroots compositors the virtual monitor is created by the compositor itself, with no root and no kernel module. On GNOME, COSMIC, and X11 the EVDI kernel module provides the virtual display.
</details>

<details>
<summary><b>Can I draw in Krita or GIMP with a stylus?</b></summary>
<br>
Stylus pressure (up to 4095 levels), tilt, and hover are injected as a Linux input tablet through `uinput`, so applications see a real drawing device.
</details>

<details>
<summary><b>Can I connect over USB instead of Wi-Fi?</b></summary>
<br>
Plug in the cable and accept the accessory permission dialog. The host switches the device to Android Open Accessory mode and streams H.264 over USB bulk endpoints. USB debugging and `adb reverse` are not required.
</details>

<details>
<summary><b>What latency should I expect?</b></summary>
<br>
On a 5 GHz network with hardware encoding, transport delay measures 2 to 4 ms between host send and client assemble. End to end (glass to glass) is typically 25 to 40 ms on a tuned Wi-Fi connection.
</details>

<a id="documentation"></a>
## Documentation

These guides are also published at [orbiscreen.com/docs](https://orbiscreen.com/docs) with search, language switching, and per-page Markdown mirrors. For bugs and questions, open a [GitHub Issue](https://github.com/shadow-x78/orbiscreen/issues).

| Document | Description |
|----------|-------------|
| [DE_SUPPORT.md](docs/DE_SUPPORT.md) | Per-desktop support matrix and capture plans |
| [TROUBLESHOOTING.md](docs/TROUBLESHOOTING.md) | Common issues and fixes |
| [CONTRIBUTING.md](CONTRIBUTING.md) | Development workflow, commit conventions and release process |

### Commit and release conventions

Every commit subject starts with `orbiscreen | `:

- Regular change: `orbiscreen | <type>: <summary>`
- Release commit: `orbiscreen | vX.Y.Z | <type>: <summary>` (add `(#issue)` when applicable)

Allowed types are `feat`, `fix`, `chore`, `docs`, `build`, `refactor`, and `test`. Enable the local hook once per clone with `git config core.hooksPath .githooks`; CI validates the same rule for new commits.

Each release is one commit on `main` containing the version bump, changelog, metainfo, checksums, and tag-based Flatpak update. Do not push a follow-up metadata commit after the release commit: the in-repo Flatpak manifest tracks the release tag, and the Nix source hash is added only in the external Nixpkgs submission copy.

<a id="license"></a>
## License

Distributed under the [GPL-3.0 License](LICENSE).

---

<div align="center">

Built by <a href="https://github.com/shadow-x78">shadow-x78</a> ·
[Changelog](CHANGELOG.md) ·
[Security](SECURITY.md)

<sub>&copy; 2026 Orbiscreen</sub>

</div>
