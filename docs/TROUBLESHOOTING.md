<div align="center">

# Troubleshooting - Orbiscreen

[![Version](https://img.shields.io/badge/version-0.53.0-2563eb?style=flat-square&logo=semver)](../CHANGELOG.md)
[![License](https://img.shields.io/badge/license-GPL--3.0-dc2626?style=flat-square)](../LICENSE)
![Rust](https://img.shields.io/badge/rust-1.92%2B-16a34a?style=flat-square&logo=rust)
![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20Android-9333ea?style=flat-square&logo=linux)

</div>

---

## Language

<a href="TROUBLESHOOTING.md">🇬🇧 English</a> · <a href="TROUBLESHOOTING_AR.md">🇸🇦 العربية</a>

---

This guide covers common problems while running Orbiscreen: setup, desktop compositors, networking, Android, the web client, streaming, and the daemon. For supported desktops and capture paths, see [DE_SUPPORT.md](DE_SUPPORT.md).

## Table of Contents

- [Setup Issues](#setup-issues)
  - [uinput permission denied](#uinput-permission-denied)
  - [Runtime: `orbiscreen start` fails - `kernel module is not installed`](#runtime-orbiscreen-start-fails---kernel-module-is-not-installed)
  - [GStreamer plugins missing](#gstreamer-plugins-missing)
- [Network & Connection Issues](#network--connection-issues)
  - [mDNS discovery finds no host](#mdns-discovery-finds-no-host)
  - [Connection refused or timed out](#connection-refused-or-timed-out)
  - [Bandwidth saturation on a wireless link](#bandwidth-saturation-on-a-wireless-link)
  - [UDP video stutters while HTTP video is fine](#udp-video-stutters-while-http-video-is-fine)
  - [Cannot pair: the request arrives with no way to accept it](#cannot-pair-the-request-arrives-with-no-way-to-accept-it)
- [Compositor-Specific Issues](#compositor-specific-issues)
  - [GNOME / Wayland (Mutter) shows no picture](#gnome--wayland-mutter-shows-no-picture)
  - [GNOME portal capture stays at 60 Hz](#gnome-portal-capture-stays-at-60-hz)
  - [sway / Hyprland reports a capture backend that never starts](#sway--hyprland-reports-a-capture-backend-that-never-starts)
  - [COSMIC (cosmic-comp) does not offer a capture backend](#cosmic-cosmic-comp-does-not-offer-a-capture-backend)
  - [X11: the cursor escapes the virtual display](#x11-the-cursor-escapes-the-virtual-display)
- [Runtime Behaviour](#runtime-behaviour)
  - [No screen displayed on the client](#no-screen-displayed-on-the-client)
  - [Mouse or touch does nothing](#mouse-or-touch-does-nothing)
  - [Host daemon exits immediately](#host-daemon-exits-immediately)
  - [Runtime: KDE Plasma (virtual display without evdi or root)](#runtime-kde-plasma-virtual-display-without-evdi-or-root)
  - [Host window leaves gaps in a tiling manager or has buttons on the wrong side](#host-window-leaves-gaps-in-a-tiling-manager-or-has-buttons-on-the-wrong-side)
- [Android Client](#android-client)
  - [Decoder falls back to software, or the picture never appears](#decoder-falls-back-to-software-or-the-picture-never-appears)
  - [App crashes immediately on launch](#app-crashes-immediately-on-launch)
  - [USB connection shows "Looking for host…" forever](#usb-connection-shows-looking-for-host-forever)
  - [ADB connection fails on ASUS Chromebook CM3001](#adb-connection-fails-on-asus-chromebook-cm3001)
  - [Dragging windows or selecting text in Touchpad mode](#dragging-windows-or-selecting-text-in-touchpad-mode)
  - [Touch is rotated or misaligned](#touch-is-rotated-or-misaligned)
  - [Control toolbar actions return 404](#control-toolbar-actions-return-404)
  - [Discovery list is empty though hosts are on the same Wi-Fi](#discovery-list-is-empty-though-hosts-are-on-the-same-wi-fi)
- [Streaming, Web & Daemon](#streaming-web--daemon)
  - [Streaming: High latency, stutter, or slow mouse movement on 5GHz Wi-Fi](#streaming-high-latency-stutter-or-slow-mouse-movement-on-5ghz-wi-fi)
  - [Streaming: Stream error causes infinite reconnect flicker instead of detecting disconnect](#streaming-stream-error-causes-infinite-reconnect-flicker-instead-of-detecting-disconnect)
  - [Multi-Monitor / X11: Mouse cursor escapes virtual display to other physical screens](#multi-monitor--x11-mouse-cursor-escapes-virtual-display-to-other-physical-screens)
  - [Client shows the wrong screen (primary desktop instead of virtual display)](#client-shows-the-wrong-screen-primary-desktop-instead-of-virtual-display)
  - [Web client shows "Session unavailable" on GNOME or X11](#web-client-shows-session-unavailable-on-gnome-or-x11)
  - [Web client loads but shows no picture](#web-client-loads-but-shows-no-picture)
  - [No encoder available - stream starts but errors out (x264 missing)](#no-encoder-available---stream-starts-but-errors-out-x264-missing)
  - [401 Unauthorized from `/stream`, `/input` or `/api/control` (token)](#401-unauthorized-from-stream-input-or-apicontrol-token)
  - [Daemon not found on D-Bus](#daemon-not-found-on-d-bus)
  - [Daemon: 100% CPU usage or freeze](#daemon-100-cpu-usage-or-freeze)
  - [Still Stuck?](#still-stuck)

# Setup Issues

<a id="local-uinput"></a>
## uinput permission denied

**Symptom:**
```
no usable input injector found (uinput and portal both failed)
```
or, when the daemon starts:
```
orbiscreen_input: permission denied on /dev/uinput
```

**Cause:**
Input injection goes through kernel `uinput` devices, and `/dev/uinput`
normally belongs to `root:input` with mode `0660`. A user outside the
`input` group cannot open it.

**Fix:**
Add the user to the group and start a new login session:
```bash
sudo usermod -aG input "$USER"
# log out and back in, then verify
id -nG | tr ' ' '\n' | grep -x input
ls -l /dev/uinput
```
`scripts/install.sh` and the systemd unit rely on the same group, and the
udev rules grant console-user access to the USB nodes. Do not run the daemon
as root to work around this: it would put the injected input outside the
session's ACLs.

<a id="runtime-evdi"></a>
## Runtime: `orbiscreen start` fails - `kernel module is not installed`

**Symptom:**
```
Error: evdi kernel module is not installed
```

**Fix:**
1. Install `evdi` (DKMS build) on the host:
   ```bash
   # Fedora / Nobara
   sudo dnf install dkms gcc make kernel-devel-$(uname -r) displaylink
   sudo modprobe evdi
   ```
   ```bash
   # Ubuntu / Pop!_OS
   sudo apt install dkms
   git clone https://github.com/DisplayLink/evdi.git
   cd evdi && sudo make dkms-install
   sudo modprobe evdi
   ```
2. Verify:
   ```bash
   lsmod | grep evdi
   ls /dev/dri/card*
   ```

**Kernel compatibility.** The distro `evdi-dkms` packages lag behind new kernels: on
Pop!_OS 24.04 / Ubuntu 24.04 with a 7.x kernel the packaged 1.14.x fails DKMS with
"kernel package linux-headers-... is not supported". Build the current upstream release
instead, which is what the EVDI path is tested against:

```bash
git clone https://github.com/DisplayLink/evdi.git
cd evdi
sudo make install_dkms          # installs as a DKMS module, not a one-off build
sudo modprobe evdi
```

`orbiscreen doctor` reports the loaded version; anything older than 1.15 on a kernel
newer than 6.12 is likely to fail the same way.

<a id="local-gst"></a>
## GStreamer plugins missing

**Symptom:**
```
ERROR ... no element found: nvh264enc
```
or the build stops at `vaapih264enc`.

**Cause:**
H.264 lives in the `good`, `bad` and `ugly` plugin sets, and the hardware
encoders need `bad`. Without them the pipeline cannot be assembled.

**Fix:**
```bash
# Fedora / Nobara
sudo dnf install gstreamer1-plugins-good gstreamer1-plugins-bad-free gstreamer1-plugins-ugly
# Ubuntu / Debian
sudo apt install gstreamer1.0-plugins-good gstreamer1.0-plugins-bad gstreamer1.0-plugins-ugly
gst-inspect-1.0 nvh264enc || gst-inspect-1.0 x264enc
```
See [No encoder available](#no-encoder) for the full symptom list.

# Network & Connection Issues

<a id="net-mdns"></a>
## mDNS discovery finds no host

**Symptom:**
The Android client shows an empty host list even though host and device are
on the same subnet. The daemon logs:
```
orbiscreen_transport::mdns: Advertised Orbiscreen service via mDNS instance=... port=8788
```
yet nothing appears on the device.

**Cause:**
Discovery relies on multicast, which does not cross a routed network, and
which many Wi-Fi access points, VPNs and container bridges drop or filter.
A client and host on different subnets will never see each other this way.

**Fix:**
Confirm the daemon advertised itself, then check the path:
```bash
avahi-browse -rt _orbiscreen._tcp
ping -c 3 <host-lan-ip>
```
If multicast is filtered, connect by address instead: the client accepts a
host typed in, or a LAN IP passed on the command line. Nothing else needs
changing. `docs/DE_SUPPORT.md` covers the capture backend; discovery is a
separate concern and does not depend on it.

<a id="net-timeout"></a>
## Connection refused or timed out

**Symptom:**
```
curl: (7) Failed to connect to 192.168.1.10 port 8788: Connection refused
```
or the client sits on `Looking for host…` without an error.

**Cause:**
Either nothing is listening, or a firewall is in between. The daemon binds
all interfaces, so a refusal means the process is not running.

**Fix:**
Check what the host reports, from the host itself:
```bash
curl -s http://127.0.0.1:8788/health
ss -tlnp | grep -E ':(8788|8790)'
```
If the loopback probe answers but a client does not, the path is blocked:
```bash
sudo firewall-cmd --list-ports    # Fedora
sudo ufw status                   # Debian, Ubuntu
```
Ports `8788` (signalling and control), `8789` (UDP video) and `8790`
(HTTPS client and WebTransport) must be reachable, and UDP `5353` for
discovery.

<a id="net-bandwidth"></a>
## Bandwidth saturation on a wireless link

**Symptom:**
The stream works on a wired link and stutters over Wi-Fi. Latency climbs
while the picture is still moving, and dropping the resolution helps.

**Cause:**
A 2560x1600 stream at 90 fps needs well over a gigabit per second, which a
5 GHz link in a busy radio cannot deliver. The encoder then fills its own
buffers, and what the viewer sees is the queue draining rather than the live
screen.

**Fix:**
Lower the resolution or the framerate on the client. The delay figures assume a link that keeps up; on a saturated link
measure with the picture paused to separate transport delay from queueing.

<a id="net-udp"></a>
## UDP video stutters while HTTP video is fine

**Symptom:**
Switching a client from HTTP Annex-B to UDP video removes the stutter, or
the reverse.

**Cause:**
The UDP path runs its own path-MTU search and congestion handling, and the
tuning hooks apply to it only. A path that
cannot hold the datagram size is forced back down, which shows up as jitter
rather than as a failure.

**Fix:**
Set the hooks and re-measure:
```bash
export ORBISCREEN_UDP_MAX_DATAGRAM=1200
export ORBISCREEN_UDP_MAX_CLIENTS=8
```

## Cannot pair: the request arrives with no way to accept it

**Symptom:**
The Android or web client waits on "awaiting host approval", and the PC receives
the pairing request, but nothing on the desktop offers an accept action.

**Cause:**
The approval endpoint existed, but nothing on the host called it: the only reachable
surface was the web client's host-approvals modal, which requires pasting the host
admin token by hand. The daemon now exposes the queue over D-Bus and `orbiscreen
pair` manages it.

**Fix:**
1. Review what is waiting:
   ```bash
   orbiscreen pair list
   ```
   The daemon also logs every incoming request with the device label, its IP, and
   the same command hint.
2. Accept it:
   ```bash
   orbiscreen pair approve          # newest pending request
   orbiscreen pair approve <id>     # a specific id from the list
   ```
   The device picks up its credential automatically on its next status poll.
3. Requests expire after 10 minutes. `orbiscreen pair deny [id]` rejects one, and
   `orbiscreen pair revoke <client id>` removes an already paired device.

# Compositor-Specific Issues

<a id="comp-mutter"></a>
## GNOME / Wayland (Mutter) shows no picture

**Symptom:**
The stream connects and the virtual display is created, but the client
receives no frames, and the daemon logs a capture backend line for GNOME
without a matching first frame.

**Cause:**
GNOME needs the screen-cast portal, and the portal prompt is per session.
A prompt answered once for the login session still applies, but a daemon
started before the prompt was answered keeps the un-granted handle.

**Fix:**
Start the daemon after granting the prompt, and confirm the session has a
wayland display of its own:
```bash
echo "$WAYLAND_DISPLAY" "$XDG_SESSION_TYPE"
```
See the GNOME section of `docs/DE_SUPPORT.md` for the portal flow.

<a id="gnome-portal-refresh"></a>
## GNOME portal capture stays at 60 Hz

**Symptom:**
`orbiscreen display set 2560x1600@90` and the daemon log shows 90 Hz, but
Mutter's virtual monitor is created at 60 Hz and capture stays near 60 fps.
`pw-dump` shows the Orbiscreen input node with no maximum framerate, and
Mutter negotiates `maxFramerate 60/1`.

**Cause:**
The portal PipeWire pipeline did not pass the configured refresh rate into
caps negotiation. Without a `max-framerate` constraint, Mutter kept its
default of 60 Hz.

**Fix:**
- Upgrade to Orbiscreen 0.49.2 or later. The portal pipeline now negotiates
  `video/x-raw,max-framerate=<hz>/1` before `videoconvert`, without pinning
  the format and breaking DMA-BUF capture.
- Mirror mode in 0.49.2 and later does not add that cap: it streams an
  existing monitor at the monitor's own rate, so a 120 Hz output works even
  when `[display]` `refresh_rate_hz` is lower.
- Restart the daemon and reconnect the client after changing the display mode.
- Confirm the mode and the negotiated stream:
```bash
orbiscreen doctor
pw-dump | grep -A5 'Stream/Input/Video'
```

<a id="comp-wlroots"></a>
## sway / Hyprland reports a capture backend that never starts

**Symptom:**
`sway` starts, the output is created, and then nothing is encoded.

**Cause:**
wlroots compositors need the screencopy protocol advertised by the session.
A nested or headless session (`sway --headless` under another compositor)
usually does not provide it.

**Fix:**
Confirm the protocol is present before blaming the encoder:
```bash
swaymsg -t get_outputs | head -40
```
The sway and Hyprland sections of `docs/DE_SUPPORT.md` describe what a
working session reports.

<a id="comp-cosmic"></a>
## COSMIC (cosmic-comp) does not offer a capture backend

**Symptom:**
The daemon starts, reports `capture_backend` as `auto`, and never opens a
capture.

**Cause:**
COSMIC support depends on the compositor exposing the screencast interface
`orbiscreen` looks for. When it does not, `auto` has nothing to pick.

**Fix:**
Check what the compositor advertises, then read the COSMIC section of
`docs/DE_SUPPORT.md` for the current support status before assuming a bug.

<a id="comp-x11"></a>
## X11: the cursor escapes the virtual display

**Symptom:**
Moving the mouse over the virtual screen moves it onto a physical monitor,
and clicks land on the wrong display.

**Cause:**
The X11 input path maps the injected pointer through the server, and a
cursor that leaves the virtual screen's bounds is grabbed by whichever
physical output is under the physical pointer position.

**Fix:**
Reposition the virtual output so it does not overlap a physical one, and
verify the scaling the daemon applied:
```bash
xrandr --listmonitors
```
See [Multi-Monitor / X11](#cursor-clamping) for the cursor behaviour itself.

# Runtime Behaviour

<a id="runtime-no-screen"></a>
## No screen displayed on the client

**Symptom:**
The client connects, reports a session, and shows nothing at all.

**Cause:**
Usually one of three things: the capture backend produced no frames, the
encoder has no element, or the client is showing the wrong output.

**Fix:**
Work through them in order:
1. Confirm frames exist: `busctl --user call com.orbiscreen.Daemon /com/orbiscreen/Daemon com.orbiscreen.Daemon GetStatus`
   and look at `frames_forwarded`
2. Confirm the encoder resolved: the same output reports `encoder`
3. Confirm the client targets the virtual screen: see
   [Client shows the wrong screen](#wrong-screen)

<a id="runtime-input"></a>
## Mouse or touch does nothing

**Symptom:**
Video streams, but input has no effect on the host.

**Cause:**
Input needs `/dev/uinput`, and the injector is opened once when a session
starts. A daemon started without the permission opens no injector at all.

**Fix:**
Look for the injector line at startup:
```bash
journalctl --user -u orbiscreen | grep -i 'input injector'
```
If it is missing, see [uinput permission denied](#local-uinput). If it is
present and input still does nothing, the session header may not be
addressing the display you are clicking on; see
[401 Unauthorized](#token-401).

<a id="runtime-exits"></a>
## Host daemon exits immediately

**Symptom:**
`orbiscreen start` prints the banner and the process is gone before any
client connects.

**Cause:**
A failed `systemd` unit is reported by the journal rather than the
terminal, and a missing capture backend is fatal at start.

**Fix:**
Ask the daemon what it recorded, and read the unit log for the reason:
```bash
journalctl --user -u orbiscreen -n 40
busctl --user call com.orbiscreen.Daemon /com/orbiscreen/Daemon com.orbiscreen.Daemon GetStatus
```

<a id="runtime-kwin"></a>
## Runtime: KDE Plasma (virtual display without evdi or root)

**Symptom:** `orbiscreen start` logs `EVDI kernel module not active` and you do not want to build a kernel module.

**Fix:** on KDE Plasma Wayland nothing else is needed. With the default `[capture] preferred = "auto"`, a connecting client asks the daemon to create a KWin virtual monitor through the `zkde_screencast_unstable_v1` Wayland protocol (description is the device name, connector `Virtual-Orbi-<key>`) and streams it over PipeWire, no root, no share dialog. KWin only exposes that protocol to allow-listed executables, so the daemon maintains `~/.local/share/applications/orbiscreen.kwin.desktop` (user-writable) and refreshes the KService cache automatically; the first run may take a few extra seconds while the grant becomes visible.

Notes:
- Force the path with `[capture] preferred = "kwin-virtual"` (fail loudly if unavailable) or `"portal"` (always show the share dialog).
- The output for a client disappears when that client disconnects; all of them disappear when the daemon stops.
- **You see only the desktop wallpaper in the stream?** That is correct: the virtual monitor is a *second, empty* screen. Drag windows onto that client's output (`Virtual-Orbi-<device>`), or set `[capture] preferred = "mirror"` to stream your real screen instead.
- On GNOME / wlroots compositors the protocol does not exist and `auto` falls back to the portal share dialog.
- EVDI is now opt-in (`preferred = "evdi"`); `auto` on Wayland never touches it, so the old `EVDI kernel module not active` line no longer appears on KDE.

# Android Client

<a id="android-decoder"></a>
## Decoder falls back to software, or the picture never appears

**Symptom:**
The client logs
```
AOA Annex-B video up 2560x1600
MediaCodec configured 2560x1600
codec input full; hold until IDR
```
and then stays on the waiting message instead of showing a picture.

**Cause:**
The decoder is configured and fed, but no keyframe has arrived yet. The
codec cannot start without one, so this is a symptom of the transport rather
than of the decoder.

**Fix:**
Confirm the host actually sent one:
```bash
journalctl --user -u orbiscreen | grep -i 'IDR requested from encoder'
```
If IDRs are requested but the device still waits, the frames are not
reaching it. Over USB that means the link cannot keep up:
```bash
for d in /sys/bus/usb/devices/*; do cat "$d/speed" 2>/dev/null && echo " <- $d"; done
```
A High-Speed link reports `12`. Lower the resolution or the framerate until
it fits; the ceiling is the link, not the encoder.

<a id="android-app-crash-launch"></a>
## App crashes immediately on launch

**Symptom:**
Tapping the icon shows a brief window and nothing else.

**Cause:**
Usually a stale install whose native libraries do not match the APK, or a
build signed with a different key than the installed copy, which Android
refuses to replace.

**Fix:**
Read the crash, then reinstall cleanly:
```bash
adb logcat -c && adb shell am start -n com.orbiscreen.android/.MainActivity
adb logcat -d | grep -i orbiscreen
adb uninstall com.orbiscreen.android
adb install orbiscreen-android-release.apk
```

<a id="android-usb-host"></a>
## USB connection shows "Looking for host…" forever

**Symptom:**
The host claims the device and logs
```
AOA accessory claimed on "...", in_ep=0x81, out_ep=0x01
```
but the client never leaves "Looking for host…".

**Cause:**
The host has the accessory role, but the client has not been granted
permission to open it. Android shows its own prompt for this; until it is
answered the client can only wait.

**Fix:**
Accept the USB permission dialog on the device, and confirm the accessory is
actually attached rather than merely claimed:
```bash
adb shell dumpsys usb | grep -i current_functions
```
`ACCESSORY` means the role is active. If the prompt never appears, the
installed app is not the one whose accessory filter matches the host; compare
the `usb-manufacturer`, `usb-model` and `usb-version` it advertises against
what the daemon logs.

<a id="android-evdi-host"></a>
## ADB connection fails on ASUS Chromebook CM3001

**Symptom:**
`adb devices` lists nothing on a CM3001 or another ChromeOS device, while
the host and the device are on the same network.

**Cause:**
ChromeOS runs the host-side adb over a network transport, and that transport
has to be allowed separately from USB.

**Fix:**
Use the network form, once the device is reachable:
```bash
adb connect <device-lan-ip>:5555
adb devices
```
The Chromebook-specific path is described in `docs/DE_SUPPORT.md`.

<a id="android-touchpad-drag"></a>
## Dragging windows or selecting text in Touchpad mode

**Symptom:**
A click-and-drag selects text or moves a window instead of drawing.

**Cause:**
A pen or finger reports as a touch, and the host injects it as one. Touchpad
mode on the device layer reports button events the compositor already acts
on, so the gesture is consumed before it reaches the virtual screen.

**Fix:**
Use the dedicated tablet or stylus tool in the toolbar rather than a direct
finger contact, and check which device the host bound:
```bash
journalctl --user -u orbiscreen | grep 'bound KWin input device'
```
The daemon binds the mouse, touch and pen devices separately, so the log
tells you which one a gesture arrived through.

<a id="android-touch-offset"></a>
## Touch is rotated or misaligned

**Symptom:**
Drawing lands offset from the finger, or on the wrong side, while video is
correct.

**Cause:**
The capture rotation and the injected touch rotation are decided separately.
When the output is scaled, the touch coordinates need the same transform as
the picture.

**Fix:**
Confirm the scale the daemon applied, then change one thing at a time:
```bash
journalctl --user -u orbiscreen | grep 'Enabled and scaled KWin output'
```
Restarting the client after a resolution change re-attaches the stream and
rebinds the input devices, which usually clears a stale transform.

<a id="android-control-404"></a>
## Control toolbar actions return 404

**Symptom:**
Tapping a control in the client produces a 404 in the daemon log.

**Cause:**
The toolbar posts to `/api/control`, which requires the session token. A
client that never fetched it sends no credential, and the route rejects it.

**Fix:**
Confirm the client obtained the token:
```bash
adb logcat -d | grep -i 'token fetch'
```
A successful line reports `available=true`. If it fails, the session cannot
authenticate at all; see [401 Unauthorized](#token-401).

<a id="android-discovery-empty"></a>
## Discovery list is empty though hosts are on the same Wi-Fi

**Symptom:**
No hosts appear in the client's list, while a host typed in by hand works.

**Cause:**
Discovery is multicast based, and multicast is commonly filtered on
Wi-Fi. A manually entered address takes a different path, which is why it
can still work.

**Fix:**
Verify from the host that the service is advertised:
```bash
avahi-browse -rt _orbiscreen._tcp
```
Then see [mDNS discovery finds no host](#net-mdns).

# Streaming, Web & Daemon

<a id="streaming-wifi-latency"></a>
## Streaming: High latency, stutter, or slow mouse movement on 5GHz Wi-Fi

**Symptom:**
When connected over 5GHz Wi-Fi (e.g. from a Lenovo Tab or phone), mouse movements feel sluggish or delayed by hundreds of milliseconds, or the stream lags behind the host.

**Cause:**
1. Traditional video pipelines buffer multiple seconds of video to smooth playback, introducing noticeable display latency.
2. Infrequent keyframes (GOP) force clients to wait for the next keyframe if any network packet drops over Wi-Fi.
3. Mouse input batching was queued at long intervals.

**Fix:**
- Orbiscreen v0.31.3 tunes the pipeline for low latency:
  - **6-frame GOP:** Hardware encoders emit a keyframe every 100ms, enabling recovery from packet loss without added buffering.
  - **40-120ms load control:** ExoPlayer buffers are tuned down to 40ms minimum and 120ms maximum.
  - **8ms input loop:** Mouse movement batching interval is reduced to 8ms for 120Hz-class responsiveness.
- Ensure your Wi-Fi router uses 5GHz with an 80MHz channel width and low channel congestion.
- On USB AOA, v0.49.2 and later sync the latency readout with a 1 Hz host clock frame. A multi-second reading on a stream that feels responsive was a clock-domain bug, not transport delay.

<a id="stream-disconnect-retry"></a>
## Streaming: Stream error causes infinite reconnect flicker instead of detecting disconnect

**Symptom:**
When the Linux daemon stops or the network drops, the Android app repeatedly flickers and attempts to reconnect indefinitely instead of showing a clean disconnected state.

**Cause:**
Older versions lacked explicit lifecycle states for server disconnection and retried without bounds.

**Fix:**
- In v0.31.3, `PlayerHolder` introduces `StreamEvent.Disconnected`.
- On network errors, an immediate 500ms `/health` probe checks if the daemon is alive.
- Reconnection attempts are capped at 3 retries. If the host is unreachable, the app cleanly shows the disconnected card with manual retry options.

<a id="cursor-clamping"></a>
## Multi-Monitor / X11: Mouse cursor escapes virtual display to other physical screens

**Symptom:**
When moving the mouse or stylus on the tablet, the cursor jumps outside the virtual display area onto your physical laptop/desktop monitors.

**Cause:**
XTEST coordinate injection without output geometry boundaries spans the entire X11 root desktop dimensions.

**Fix:**
- In v0.31.3, Orbiscreen queries XRandR output geometry and clamps cursor and stylus coordinates strictly within the virtual output rectangle (`InputProp::DIRECT`).
- The cursor is strictly confined to the tablet's virtual display screen.

<a id="wrong-screen"></a>
## Client shows the wrong screen (primary desktop instead of virtual display)

**Symptom:**
The Android/web client connects and displays video, but it mirrors the host's main desktop instead of a clean second monitor. Dragging windows "ac" onto a second screen does nothing.

**Cause:**
The `evdi` kernel module is not loaded, so Orbiscreen falls back to primary-desktop capture (Wayland portal or X11 root window). This degraded mode is intentional: `GetStatus.capture_backend` reports `wayland-portal-fallback` or `x11-portal-fallback` instead of `evdi`, and the daemon logs a `EVDI kernel module missing/inactive ... Falling back` warning at start.

**Fix:**
1. Install and load `evdi` (DKMS) - see [Runtime: `orbiscreen start` fails](#runtime-kde-plasma-virtual-display-without-evdi-or-root), then:
   ```bash
   sudo modprobe evdi && lsmod | grep evdi
   ```
2. Restart the daemon (`orbiscreen stop && orbiscreen start`) and verify:
   ```bash
   busctl --user call com.orbiscreen.Daemon /com/orbiscreen/Daemon com.orbiscreen.Daemon GetStatus
   # "capture_backend":"evdi"
   ```
3. Move a window onto the Orbiscreen output (`EVDI-0`) in your compositor's display settings.

<a id="web-no-picture"></a>
## Web client shows "Session unavailable" on GNOME or X11

**Symptom:**
The browser pairs successfully, then stops with "Session unavailable" and
`POST /api/session` returns 501 with `per-client displays are not available`.
The native Android app still streams the shared display.

**Cause:**
Shared-display backends do not create a per-client display session. The web
client treated the 501 as fatal. A second failure existed in the WebTransport
path: a paired browser with an empty session was rejected by the host, and
when the transport dropped the page reconnected instead of using `/au`.

**Fix:**
- Upgrade to Orbiscreen 0.49.2 or later. The web client continues without a
  display session, the host accepts a session-less WebTransport stream on
  shared-display backends, and a dropped WebTransport falls back to `/au`
  immediately.
- The client also uses `/au` when WebTransport is unavailable or not
  advertised.
- If it still fails, check the browser console and
  `journalctl --user -u orbiscreen` for `au attach failed` or
  `unauthorized attachment`.

## Web client loads but shows no picture

**Symptom:**
`https://<host>:8790/client/` loads, the overlay stays on "Connecting", or it reports "Unsupported browser" and asks for Chrome, Brave, or Edge.

**Cause:**
The web client opens WebTransport and decodes Annex-B with WebCodecs `VideoDecoder` onto a canvas. HTTP `/` and `/client/` on the signaling port redirect there. Accept the self-signed certificate once; the HTTPS page is served with the long-lived `$XDG_CONFIG_HOME/orbiscreen/https-cert.pem` (and `https-key.pem`), while the QUIC endpoint uses the 14-day `wt-cert.pem` / `wt-key.pem` advertised as `cert_sha256`; both are reused across restarts. Browsers without `VideoDecoder` (Firefox Mobile is one) never decode the stream. There is no MSE or WebRTC path.

**Fix:**
1. Open the page in Chrome, Brave, Edge, or another Chromium browser. Firefox Mobile does not implement WebCodecs `VideoDecoder`.
2. Confirm the tab was served over HTTPS on the WebTransport port (`signaling_port + 2`, usually 8790) and that you accepted the certificate.
3. Check DevTools console/network: a 401 on `/au` or a failed Hello means the token flow failed - see [401 Unauthorized](#401-unauthorized-from-stream-input-or-apicontrol-token).

<a id="no-encoder"></a>
## No encoder available - stream starts but errors out (x264 missing)

**Symptom:**
The daemon starts, clients connect, but video never arrives or the log shows GStreamer element link errors mentioning `x264enc` / `no element found`.

**Cause:**
Encoding goes through GStreamer. The software fallback element `x264enc` ships in the `ugly` plugin set; hardware encoders need `vaapih264enc` (`bad`) or `nvh264enc` (`bad`). Without them, no H.264 is produced.

**Fix:**
```bash
# Fedora / Nobara
sudo dnf install gstreamer1-plugins-ugly gstreamer1-plugins-bad-free gstreamer1-plugins-good

# Ubuntu / Debian
sudo apt install gstreamer1.0-plugins-ugly gstreamer1.0-plugins-bad gstreamer1.0-plugins-good

# Verify the encoder element exists
gst-inspect-1.0 x264enc
```
Then restart the daemon; `GetStatus.encoder` reports which encoder is actually in use.

<a id="token-401"></a>
## 401 Unauthorized from `/stream`, `/input` or `/api/control` (token)

**Symptom:**
Clients (Android, web, or hand-written scripts) get `401 Unauthorized`. `curl http://host:8788/health` works fine, but `/stream`, `/input` and `/api/control` all reject the request.

**Cause:**
These routes require the per-session access token generated when the daemon starts.
- **Token Validation:** Make sure the client is providing the correct session token matching the daemon's active session. If connecting via browser, `/client/config.json` automatically bootstraps the token, or you can supply it via `#token=` in the URL.
- Remote browsers connecting across the local network must provide the token in the URL.

**Fix:**
1. For remote web browsers, append the token via URL hash or query string:
   ```
   http://<host-ip>:8788/#token=<SECRET_TOKEN>
   ```
   Or:
   ```
   http://<host-ip>:8788/?token=<SECRET_TOKEN>
   ```
   The query form is disabled by default; set `ORBISCREEN_ALLOW_QUERY_TOKEN=1` on the host to enable it.
2. Retrieve the session token from the host machine:
   ```bash
   orbiscreen doctor
   # Or read the token file directly (stored with 0o600 permissions):
   cat ~/.config/orbiscreen/token
   ```
3. Android clients receive the token automatically via mDNS discovery (`token=...` TXT record). If adding a host manually, enter the token in the host connection settings.
4. Pass the token via Authorization header or query parameter in custom scripts:
   ```bash
   curl -H "Authorization: Bearer $TOKEN" http://host:8788/stream --output - | head -c 1000
   # or: curl "http://host:8788/stream?token=***"  # requires ORBISCREEN_ALLOW_QUERY_TOKEN=1
   ```

<a id="dbus-missing"></a>
## Daemon not found on D-Bus

**Symptom:**
`orbiscreen stop` prints `daemon is not running (no com.orbiscreen.Daemon on the session bus)`

**Cause:**
The D-Bus service (`com.orbiscreen.Daemon`) is registered on the **user session bus** by the daemon process only while it runs. Common reasons it is absent:
- The daemon was never started (or crashed) in the current user session.
- `orbiscreen start` was started as a different user or with `sudo` - the system/other user's bus is not your session bus.
- `DBUS_SESSION_BUS_ADDRESS` is unset/overridden in the shell where you run `orbiscreen stop`.

**Fix:**
1. Check the service and status:
   ```bash
   busctl --user status com.orbiscreen.Daemon 2>&1 || echo "not on the bus"
   systemctl --user status orbiscreen
   ```
2. Start it as your normal user: `orbiscreen start` (without `sudo`) or `systemctl --user start orbiscreen`.
3. If started under systemd, prefer `systemctl --user stop orbiscreen` to stop it (`orbiscreen stop` also works and falls back to the D-Bus `Stop` method).

<a id="daemon-cpu"></a>
## Daemon: 100% CPU usage or freeze

**Cause:**
Capture loop running without yielding or unbounded queue backlog.

**Fix:**
Update to the latest release (v0.31.3 or newer).

<a id="still-stuck"></a>
## Still Stuck?

If none of these fixed it, open a [GitHub Issue](https://github.com/shadow-x78/orbiscreen/issues/new/choose) and include:

- The output of `orbiscreen doctor` and `orbiscreen --version`.
- Your desktop environment or compositor (KDE Plasma, GNOME, Sway, X11, ...).
- The relevant lines from `journalctl --user -u orbiscreen -n 100`.
- For Android, `adb logcat *:E` output if available.

## Display profiles

- Profiles require KDE Plasma Wayland with per-client KWin displays. Other compositors report `profiles_unsupported`.
- Mirror profiles (`orbiscreen profile mirror`) need KDE Plasma 6.7 or newer and a connected physical monitor. If the source monitor is missing, Orbiscreen falls back to the primary monitor.
- If a saved profile's reference monitor is not connected, its offset is applied relative to the current primary monitor. Re-apply the profile after changing the monitor layout.
- A corrupt `~/.config/orbiscreen/profiles.toml` makes profiles read-only until fixed; existing sessions keep working.
- Use `orbiscreen profile list` and `journalctl --user -u orbiscreen -n 100` for diagnostics.

## Host window leaves gaps in a tiling manager or has buttons on the wrong side

**Symptom:** with a tiling manager such as Krohnkite, the Orbiscreen GUI does not tile edge to edge and leaves a transparent margin around the window; or the custom title bar puts Minimize/Maximize/Close on the wrong side for your desktop.

**Cause:** the default custom frame keeps a 32 px shadow margin inside the window rectangle for its rounded corners and drop shadow.

**Fix:** Orbiscreen detects tiling window managers and KDE tiling scripts (including Krohnkite and Polonium) and automatically uses the native system frame so tiled windows sit edge to edge. You can change the choice in the `...` **More** menu under **Window**:
- Enable **Use System Window Frame** to use the compositor's native decoration and remove the custom shadow margin, rounded border and custom title bar. The window then tiles edge to edge.
- Enable **Window Controls on Left** to move the custom title bar buttons to the left (positions x=8/38/68 with the logo and title following). The first launch reads the button side from KDE (`~/.config/kdeglobals`) or GNOME (`button-layout`); changing the option manually is remembered.

Both options are stored in `~/.config/orbiscreen/gui.json` and apply without restarting. With the system frame enabled, the desktop's own decoration controls button placement.

## Host sleep dimming on Android

- Host state comes from logind (`Lock`/`Unlock`/`IdleHint`/`LockedHint` and `PrepareForSleep`) plus the freedesktop ScreenSaver interface when the desktop exposes it. If a compositor does not emit an idle/blank signal without locking, dimming triggers on lock or suspend only.
- On a tablet the app shows a full black overlay with window brightness 0 and keeps the stream alive; it does not power off the panel or lock the device. Touch and pen input are blocked while dimmed; hardware volume keys still work.
- If the host suspends, the tablet keeps the black overlay and retries quietly when the network returns; the app reconnects and requests a fresh keyframe after the host wakes.
- Disable **Turn screen off when host sleeps** in the Android app settings if you want the screen to stay on while the host is locked.
- Diagnose host detection with `journalctl --user -u orbiscreen -n 100` (look for `host sleep watcher` lines) and verify `curl --fail --header "Authorization: Bearer <token>" "http://127.0.0.1:8788/api/host-state"` on the host loopback.

---

<div align="center">

Built by <a href="https://github.com/shadow-x78">shadow-x78</a> ·
[Back to README](../README.md)

<sub>&copy; 2026 Orbiscreen (shadow-x78)</sub>

</div>
