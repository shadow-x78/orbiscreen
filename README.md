<div align="center">

<a href="https://github.com/shadow-x78/orbiscreen">
  <img src="https://raw.githubusercontent.com/shadow-x78/orbiscreen/main/assets/logo/orbiscreen-banner.png" alt="Orbiscreen banner" width="100%" />
</a>

# Orbiscreen

Secondary monitor for Linux, powered by an Android tablet or phone.

[![Version](https://img.shields.io/badge/version-0.53.6-2563eb?style=for-the-badge&logo=semver)](CHANGELOG.md)
[![License](https://img.shields.io/badge/license-GPL--3.0-dc2626?style=for-the-badge&logo=gnu)](LICENSE)
![Rust](https://img.shields.io/badge/rust-1.92%2B-16a34a?style=for-the-badge&logo=rust)
![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20Android-9333ea?style=for-the-badge&logo=linux)

</div>

<a href="README.md">🇬🇧 English</a> · <a href="README_AR.md">🇸🇦 العربية</a>

**Website:** [orbiscreen.com](https://orbiscreen.com) · **Documentation:** [orbiscreen.com/docs](https://orbiscreen.com/docs)

## Overview

Orbiscreen turns an Android tablet or phone into a second display for a Linux desktop. It creates a virtual monitor with EVDI or as a compositor-native output on KDE Plasma and wlroots, then encodes the display in H.264 and streams it to Android or a web browser. Touch, mouse, keyboard and pressure-sensitive stylus input are sent back to the host.

[Demo video](https://github.com/user-attachments/assets/cc0c2614-3328-4869-a2e1-7b332290ccb5)

The virtual display can be configured up to 7680x4320 (8K). On a tuned Wi-Fi connection with hardware encoding, glass-to-glass latency is typically 25 to 40 ms.

## Features

- Virtual display through XDG Desktop Portal on GNOME 46+ and KDE Plasma 6+, compositor IPC on wlroots, and EVDI on X11 and COSMIC
- H.264 encoding through NVENC, VA-API or x264, with GOP and rate control tuned for LAN streaming
- Transports: UDP Annex-B with Reed-Solomon FEC, WebTransport, USB AOA bulk and HTTP MPEG-TS fallback
- Android client with Material 3 light and dark themes, plus a browser client using WebTransport and WebCodecs
- Stylus input with 4095 pressure levels, tilt and hover, exposed as a Linux tablet through `uinput`
- Touchpad mode with double-tap drag, constrained to the virtual display bounds
- Discovery over mDNS, manual host entry and an optional subnet scanner
- D-Bus service, CLI and systemd user unit
- Host controls for lock, blank, unblank and Ctrl+Alt+Del, with signed Linux and Android release artifacts

## Desktop support

| Environment | Virtual second display | Capture | Input |
|-------------|------------------------|---------|-------|
| KDE Plasma (Wayland) | ✅ native, Portal Virtual or zkde-screencast, no root | ✅ PipeWire | ✅ RemoteDesktop portal, uinput |
| COSMIC (Wayland) | ⚠️ via EVDI (`doctor --fix`) | ✅ Portal ScreenCast (PipeWire) | ✅ uinput, RemoteDesktop |
| Sway / Hyprland / wlroots | ✅ headless output via compositor IPC, no root | ✅ wlr-screencopy | ✅ virtual-pointer, virtual-keyboard |
| GNOME (Wayland) | ✅ Portal Virtual (GNOME 46+) or EVDI | ✅ Portal ScreenCast (PipeWire) | ✅ RemoteDesktop portal, persisted |
| XFCE / MATE / LXQt / Cinnamon (X11) | ✅ via EVDI | ✅ XShm root mirror | ✅ XTEST, uinput |
| Anything else | ✅ via EVDI | best available | best available |

`orbiscreen doctor` prints the detected compositor, capture plan and missing dependencies. `orbiscreen doctor --fix` installs the EVDI kernel module on detected distributions. Details: [Desktop Environment Support](docs/DE_SUPPORT.md).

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

**Android:** install `orbiscreen-android-release.apk` from [GitHub Releases](https://github.com/shadow-x78/orbiscreen/releases). This is the recommended direct build with in-app updates; F-Droid is still under review. The GitHub APK and the F-Droid build are signed with different keys, so they cannot be installed over each other. Switching between them requires uninstalling the old app first, which clears its local app data.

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
orbiscreen stop                               # stop a running daemon
orbiscreen update                             # check for a newer release
```

Run `orbiscreen version` or `orbiscreen update` to see whether a newer release exists. Set `ORBISCREEN_NO_UPDATE_CHECK=1` to disable the check, for example in offline or metered environments.

The encoder is chosen in the config file rather than on the command line:

```toml
[encode]
preferred_encoder = "auto"   # auto, nvenc, vaapi, or x264
```

Open the Android app, pick the discovered host, and enter the session token (delivered over mDNS or read with `orbiscreen doctor`).

### Display profiles

On KDE Plasma Wayland, Orbiscreen can save per-device display profiles with the capture mode (`extended` or `mirror`), resolution, refresh rate, scale, rotation and position relative to a reference monitor. Profiles store device and host monitor fingerprints, so a matching profile can be applied automatically when the device reconnects. Manage profiles from the host GUI (Display → Display Profiles), the CLI, or the Android and web settings sheets.

Mirror profiles use KWin output replication (`kscreen-doctor output.<virtual>.mirror.<source>`) and require KDE Plasma 6.7 or newer. Other backends (GNOME/portal, evdi, wlroots, X11) do not support profiles and return `profiles_unsupported`. Profiles are stored in `~/.config/orbiscreen/profiles.toml` and can be deleted or renamed with `orbiscreen profile delete` and `orbiscreen profile rename`.

```bash
orbiscreen profile save Portable --no-auto
orbiscreen profile mirror Drawing --source eDP-1
orbiscreen profile list
orbiscreen profile apply Portable
```

### Desktop window options

The host GUI uses the custom rounded Orbiscreen frame by default. When a tiling window manager or KDE tiling script (such as Krohnkite, Polonium, Sway, Hyprland or Niri) is detected, it switches automatically to the desktop's native frame. Open the `...` **More** menu and choose **Window** to override the choice:

- **Use System Window Frame**: removes the custom title bar, shadow margin and rounded border and uses the desktop's native decoration. It is enabled automatically in tiling environments so tiled windows sit edge to edge without gaps.

The custom title bar keeps window controls on the right in left-to-right languages and mirrors them to the left in right-to-left languages such as Arabic. The window-frame option is saved in `~/.config/orbiscreen/gui.json` and applies immediately without restarting the GUI. Both title bars and the More menu follow the interface language.

### Android screen off when the host sleeps

When the host session is locked, idle or suspended (detected through logind `Lock`, `IdleHint`, `PrepareForSleep` and the freedesktop ScreenSaver D-Bus interface), connected Android clients can dim their display: the app covers the screen in black, sets window brightness to 0 and blocks touch and pen input while keeping the stream and Surface alive. When the host becomes active again, the overlay and brightness are restored and the stream resumes immediately, reconnecting if the host was suspended. Toggle it in the Android app under Settings → Display Session → **Turn screen off when host sleeps** (enabled by default).

Android does not allow a normal app to power off the panel in hardware without locking the device, so this uses a black overlay at brightness 0. On AMOLED tablets the display appears off; LCD backlights remain at minimum brightness. The `/api/host-state` endpoint exposes host state to authenticated clients. Older hosts return 404, which the Android app treats as active.

## Documentation

These guides are also published at [orbiscreen.com/docs](https://orbiscreen.com/docs) with search, language switching and per-page Markdown mirrors. For bugs and questions, open a [GitHub Issue](https://github.com/shadow-x78/orbiscreen/issues).

| Document | Description |
|----------|-------------|
| [DE_SUPPORT.md](docs/DE_SUPPORT.md) | Per-desktop support matrix and capture plans |
| [TROUBLESHOOTING.md](docs/TROUBLESHOOTING.md) | Common issues and fixes |

### Commit and release conventions

Every commit subject starts with `orbiscreen | `:

- Regular change: `orbiscreen | <type>: <summary>`
- Release commit: `orbiscreen | vX.Y.Z | <type>: <summary>` (add `(#issue)` when applicable)

Allowed types are `feat`, `fix`, `chore`, `docs`, `build`, `refactor` and `test`. Enable the local hook once per clone with `git config core.hooksPath .githooks`; CI validates the same rule for new commits.

Each release is one commit on `main` containing the version bump, changelog, metainfo, checksums and tag-based Flatpak update. Do not push a follow-up metadata commit after the release commit: the in-repo Flatpak manifest tracks the release tag, and the Nix source hash is added only in the external Nixpkgs submission copy.

## License

Distributed under the [GPL-3.0 License](LICENSE).

---

<div align="center">

Built by <a href="https://github.com/shadow-x78">shadow-x78</a> ·
[Changelog](CHANGELOG.md) ·
[Security](SECURITY.md)

<sub>&copy; 2026 Orbiscreen</sub>

</div>
