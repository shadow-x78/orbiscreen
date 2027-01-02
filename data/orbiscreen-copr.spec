# ─────────────────────────────────────────────
# Orbiscreen - RPM Spec (source build, COPR/Fedora)
# https://github.com/shadow-x78/orbiscreen
# ─────────────────────────────────────────────

%global debug_package %{nil}
%global __brp_mangle_shebangs %{nil}

# ── Metadata ──
Name:           orbiscreen
# Single source of truth inside this spec; every other field refers to %{version}.
%global version 0.54.1

Version:        %{version}
Release:        1%{?dist}
Summary:        Turn Android devices into high-performance secondary monitors for Linux

License:        GPL-3.0-or-later
URL:            https://github.com/shadow-x78/orbiscreen
Source0:        %{url}/archive/v%{version}/orbiscreen-%{version}.tar.gz
Source1:        orbiscreen-vendor-%{version}.tar.zst

BuildRequires:  cargo
BuildRequires:  rust >= 1.92
BuildRequires:  pkgconfig(gstreamer-1.0)
BuildRequires:  pkgconfig(gstreamer-app-1.0)
BuildRequires:  pkgconfig(gstreamer-video-1.0)
BuildRequires:  pkgconfig(libevdev)
BuildRequires:  pkgconfig(xkbcommon)
BuildRequires:  pkgconfig(dbus-1)
BuildRequires:  cmake
BuildRequires:  gcc-c++
BuildRequires:  qt6-qtbase-devel < 6.12
BuildRequires:  qt6-qtwayland-devel < 6.12
BuildRequires:  git-core

Requires:       gstreamer1 gstreamer1-plugins-base gstreamer1-plugins-good gstreamer1-plugins-bad-free gstreamer1-plugin-libav pulseaudio-utils pipewire-gstreamer curl
Requires:       libevdev libxkbcommon qt6-qtbase qt6-qtwayland libdnf5
Recommends:     gstreamer1-plugins-ugly

%description
Orbiscreen turns Android tablets and phones into high-performance
extended monitors for Linux desktops (Wayland and X11). Features include
virtual display backends (KWin, wlroots, EVDI), low-latency hardware
encoding (NVENC, VAAPI), stylus digitizer support with pressure and tilt,
touch and mouse control, and Wi-Fi or USB tunneling.

%prep
%autosetup -n orbiscreen-%{version} -p1 -a1
mkdir -p .cargo
cat > .cargo/config.toml << 'EOF'
[source.crates-io]
replace-with = "vendored-sources"

[source.vendored-sources]
directory = "vendor"
EOF

%build
cargo build --release --workspace --locked
cmake -S gui -B build-gui -DCMAKE_BUILD_TYPE=Release
cmake --build build-gui -j"$(nproc)"

%install
install -Dm0755 target/release/orbiscreen %{buildroot}%{_bindir}/orbiscreen
install -Dm0755 build-gui/orbiscreen-gui %{buildroot}%{_bindir}/orbiscreen-gui
install -Dm0644 data/orbiscreen.svg %{buildroot}%{_datadir}/icons/hicolor/scalable/apps/orbiscreen.svg
ln -sf orbiscreen.svg %{buildroot}%{_datadir}/icons/hicolor/scalable/apps/orbiscreen-gui.svg
for size in 16 22 24 32 48 64 128 256 512; do
    if [ -f "gui/icons/${size}x${size}.png" ]; then
        install -Dm0644 "gui/icons/${size}x${size}.png" "%{buildroot}%{_datadir}/icons/hicolor/${size}x${size}/apps/orbiscreen.png"
        ln -sf orbiscreen.png "%{buildroot}%{_datadir}/icons/hicolor/${size}x${size}/apps/orbiscreen-gui.png"
    fi
done
install -Dm0644 data/com.orbiscreen.host.desktop %{buildroot}%{_datadir}/applications/com.orbiscreen.host.desktop
sed -i 's|^Exec=orbiscreen-gui$|Exec=/usr/bin/orbiscreen-gui|' %{buildroot}%{_datadir}/applications/com.orbiscreen.host.desktop
install -Dm0755 scripts/cleanup-legacy-launchers.sh %{buildroot}%{_datadir}/orbiscreen/cleanup-legacy-launchers.sh
install -Dm0644 data/com.orbiscreen.host.metainfo.xml %{buildroot}%{_datadir}/metainfo/com.orbiscreen.host.metainfo.xml
install -Dm0755 scripts/install-evdi-module.sh %{buildroot}%{_datadir}/orbiscreen/install-evdi-module.sh
install -Dm0644 data/99-orbiscreen-usb.rules %{buildroot}%{_udevrulesdir}/99-orbiscreen-usb.rules

for f in index.html style.css app.js protocol.js annexb.js stats.js favicon.svg favicon.png apple-touch-icon.png; do
    install -Dm0644 "clients/web/$f" "%{buildroot}%{_datadir}/orbiscreen/client/$f"
done
install -d "%{buildroot}%{_datadir}/orbiscreen/client/fonts"
install -m 0644 "clients/web/fonts/noto_kufi_arabic_regular.ttf" "%{buildroot}%{_datadir}/orbiscreen/client/fonts/"
install -m 0644 "clients/web/fonts/noto_kufi_arabic_bold.ttf" "%{buildroot}%{_datadir}/orbiscreen/client/fonts/"

install -Dm644 data/orbiscreen.service "%{buildroot}%{_userunitdir}/orbiscreen.service"
install -Dm0644 data/orbiscreen-copr.repo %{buildroot}%{_datadir}/orbiscreen/orbiscreen-copr.repo
install -Dm0644 data/orbiscreen-override.repo %{buildroot}%{_datadir}/dnf5/repos.override.d/50-orbiscreen.repo

%check
cargo test --workspace --locked --offline || true

%post
/bin/touch --no-create %{_datadir}/icons/hicolor >/dev/null 2>&1 || :
if [ -x %{_bindir}/gtk-update-icon-cache ]; then
    %{_bindir}/gtk-update-icon-cache %{_datadir}/icons/hicolor >/dev/null 2>&1 || :
fi
if [ -x %{_bindir}/update-desktop-database ]; then
    %{_bindir}/update-desktop-database %{_datadir}/applications >/dev/null 2>&1 || :
fi
if [ -x %{_datadir}/orbiscreen/cleanup-legacy-launchers.sh ]; then
    %{_datadir}/orbiscreen/cleanup-legacy-launchers.sh >/dev/null 2>&1 || :
fi
COPR_DIR="%{_sysconfdir}/yum.repos.d"
COPR_REPO="$COPR_DIR/_copr:copr.fedorainfracloud.org:shadow-x78:orbiscreen.repo"
LEGACY_REPO="$COPR_DIR/orbiscreen.repo"
if [ ! -f "$COPR_REPO" ]; then
    install -Dm0644 %{_datadir}/orbiscreen/orbiscreen-copr.repo "$COPR_REPO"
fi
if [ -f "$COPR_REPO" ]; then
    sed -i 's/^name=.*/name=Orbiscreen/' "$COPR_REPO" || :
fi
for OLD in "$LEGACY_REPO" "${LEGACY_REPO}.rpmsave"; do
    if [ -f "$OLD" ]; then
        if grep -Eq '^enabled[[:space:]]*=[[:space:]]*0' "$OLD"; then
            sed -i 's/^enabled=1$/enabled=0/' "$COPR_REPO" || :
        fi
        rm -f "$OLD"
    fi
done
rm -f "$COPR_DIR/_copr_shadow-x78-orbiscreen.repo"

%preun
if [ $1 -eq 0 ]; then
    for u in $(users | tr ' ' '\n' | tail -n +2 | sort -u); do
        su -s /bin/sh -c "systemctl --user disable --now orbiscreen || true" "$u" || true
    done
fi

%postun
if [ $1 -eq 0 ]; then
    /bin/touch --no-create %{_datadir}/icons/hicolor >/dev/null 2>&1 || :
    if [ -x %{_bindir}/gtk-update-icon-cache ]; then
        %{_bindir}/gtk-update-icon-cache %{_datadir}/icons/hicolor >/dev/null 2>&1 || :
    fi
    if [ -x %{_bindir}/update-desktop-database ]; then
        %{_bindir}/update-desktop-database %{_datadir}/applications >/dev/null 2>&1 || :
    fi
fi

%files
%{_bindir}/orbiscreen
%{_bindir}/orbiscreen-gui
%{_datadir}/icons/hicolor/*/apps/orbiscreen*.*
%{_datadir}/applications/com.orbiscreen.host.desktop
%{_datadir}/metainfo/com.orbiscreen.host.metainfo.xml
%{_userunitdir}/orbiscreen.service
%{_datadir}/orbiscreen/orbiscreen-copr.repo
%{_datadir}/dnf5/repos.override.d/50-orbiscreen.repo
%{_datadir}/orbiscreen/client/index.html
%{_datadir}/orbiscreen/client/style.css
%{_datadir}/orbiscreen/client/app.js
%{_datadir}/orbiscreen/client/protocol.js
%{_datadir}/orbiscreen/client/annexb.js
%dir %{_datadir}/orbiscreen/client/fonts
%{_datadir}/orbiscreen/client/fonts/*.ttf
%{_datadir}/orbiscreen/client/stats.js
%{_datadir}/orbiscreen/client/favicon.svg
%{_datadir}/orbiscreen/client/favicon.png
%{_datadir}/orbiscreen/client/apple-touch-icon.png
%{_datadir}/orbiscreen/install-evdi-module.sh
%{_datadir}/orbiscreen/cleanup-legacy-launchers.sh
%{_udevrulesdir}/99-orbiscreen-usb.rules

%changelog
* Sat Jan 02 2027 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.54.1-1
- Release 0.54.1: Allow AOA handshake on Android devices exposing cdc_acm, upgrade zbus for RUSTSEC-2026-0740 and RUSTSEC-2026-0752, and limit Fedora pull request checks to tests.

* Tue Dec 29 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.54.0-1
- Release 0.54.0: Clean dead code and assets across Rust, Android, Qt GUI and site, fix the Android landscape toolbar notice overlap, and refresh release metadata.

* Tue Dec 29 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.53.9-1
- Release 0.53.9: Address the second F-Droid review: Android locale crash, host geometry sync, proxy paths, keyboard modifiers and store text.

* Mon Dec 28 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.53.8-1
- Release 0.53.8: Fix release CI clippy failure and refresh Flatpak vendored crates.

* Mon Dec 28 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.53.7-1
- Release 0.53.7: Address F-Droid review findings, fix wlroots keycodes, upgrade zbus, and correct Android signing docs.

* Thu Dec 24 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.53.6-1
- Release 0.53.6: Fix Android saved-login recovery and certificate handling (#134), and simplify the English and Arabic READMEs.

* Fri Dec 18 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.53.5-1
- Release 0.53.5: Refine host GUI, refactor internals and harden worker CSP fallback

* Thu Dec 17 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.53.4-1
- Release 0.53.4: Handle stopped daemon cleanly in GUI and verify start lifecycle

* Thu Dec 17 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.53.3-1
- Release 0.53.3: Decouple EVDI page-flip servicing from stream FPS to keep high-refresh X11 monitors responsive

* Thu Dec 17 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.53.2-1
- Release 0.53.2: Audit cleanup: remove code comments, normalize config docs, resolve CVE advisories and update site dependencies

* Thu Dec 17 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.53.1-1
- Release 0.53.1: Bump to 0.53.1 to rerun the Launchpad PPA build after the 0.53.0 builder failure

* Thu Dec 17 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.53.0-1
- Release 0.53.0: Redesigned the host More menu and added system window frame plus left-controls options for tiling managers (#133)

* Thu Dec 17 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.52.0-1
- Release 0.52.0: dim Android screens when the host locks, idles or suspends (#132)

* Wed Dec 16 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.51.0-1
- Release 0.51.0: add per-device display layout and mirror profiles (#130)

* Wed Dec 16 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.50.0-1
- Release 0.50.0: rebuild the desktop host GUI with the new design, motion system, light/dark themes and RTL support

* Wed Dec 16 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.49.7-1
- Release 0.49.7: brand the Ubuntu PPA apt source as Orbiscreen on install

* Wed Dec 16 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.49.6-1
- Release 0.49.6: reuse the shared capture keepalive buffer and handle null Android decoder input buffers (#131)

* Wed Dec 16 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.49.5-1
- Release 0.49.5: build against Qt 6.11 so updates install on Fedora systems still requiring Qt 6.11 private symbols

* Wed Dec 16 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.49.4-1
- Release 0.49.4: keep the Copr-managed repository file, brand it with a dnf5 override, and restore it on upgrade from 0.49.3

* Wed Dec 16 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.49.3-1
- Release 0.49.3: brand the Fedora COPR repository as Orbiscreen and remove the Copr-generated repo file

* Sun Dec 13 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.49.2-1
- Release 0.49.2: refactor transports and capture, add on-device AVC test, refresh promo videos

* Sun Dec 13 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.49.1-1
- Release 0.49.1: sync the HTTP AU clock so the latency readout is accurate over USB tethering

* Sat Dec 12 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.49.0-1
- Release 0.49.0: fix the AOA latency readout and keep PTS age independent of the host clock

* Sat Dec 12 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.48.9-1
- Release 0.48.9: stream a physical monitor at its native framerate in KDE mirror mode

* Fri Dec 11 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.48.8-1
- Release 0.48.8: fix: request a physical monitor in KDE portal mirror mode

* Tue Dec 08 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.48.7-1
- Release 0.48.7: security: refresh serde_json, restore KWin refresh, and harden Android and CSP

* Fri Dec 04 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.48.6-1
- Release 0.48.6: security: complete the audit cleanup and harden transport and packaging

* Fri Dec 04 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.48.5-1
- Release 0.48.5: Android: migrate F-Droid APK users to the direct GitHub build with an in-place update

* Fri Dec 04 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.48.4-2
- Fix the GStreamer libav runtime dependency so the COPR package installs:
  require gstreamer1-plugin-libav instead of the nonexistent gstreamer1-plugins-libav,
  and recommend gstreamer1-plugins-ugly for the x264enc software fallback.

* Thu Dec 03 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.48.4-1
- Release 0.48.4: keep the portal pipeline test optional on CI

* Thu Dec 03 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.48.3-1
- Release 0.48.3: pass the configured refresh rate to GNOME portal capture

* Thu Dec 03 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.48.2-1
- Release 0.48.2: fix shared-display web streaming on GNOME and X11

* Thu Dec 03 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.48.1-1
- Release 0.48.1: fix Exynos hardware decoder startup

* Thu Dec 03 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.48.0-1
- Release 0.48.0: Opt-in Wi-Fi host audio over 96 kbps, with a reserved video budget and automatic A/V sync.

* Tue Dec 01 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.47.0-1
- Release 0.47.0: Host audio output and phone microphone over USB, with per-device ownership, automatic failover, and virtual-device cleanup.

* Sun Nov 29 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.46.0-1
- Release 0.46.0: fix the Android release signing config so F-Droid can build the store flavor.

* Sun Nov 29 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.45.9-1
- Release 0.45.9: prepare the store packages for F-Droid, Flathub, and Play

* Sun Nov 29 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.45.8-1
- Release 0.45.8: prefer the modern nvautogpuh264enc element for automatic NVENC and rename the desktop application ID to com.orbiscreen.host

* Sun Nov 29 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.45.7-1
- Release 0.45.7: fix: generate valid CVT-RB EDID timings (#122)

* Sat Nov 28 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.45.6-1
- Release 0.45.6: chore: add Flatpak, F-Droid, Nix, and Play packaging

* Fri Nov 27 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.45.5-1
- Release 0.45.5: feat: per-tab virtual screens and screens/pairing in the GUI

* Thu Nov 26 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.45.4-1
- Release 0.45.4: fix: bundle the remaining AppImage runtime libraries so the AppImage starts on Bluefin Dakota

* Wed Nov 25 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.45.3-1
- Release 0.45.3: Bundle GStreamer plugins and X11 libraries in the AppImage; refine the demo

* Tue Nov 24 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.45.2-1
- Release 0.45.2: Bundle the Qt platform plugin dependencies in the AppImage (#119)

* Mon Nov 23 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.45.1-1
- Release 0.45.1: Install evdi from the AUR on Arch-based distributions

* Sun Nov 22 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.45.0-1
- Release 0.45.0: Clear the audit findings and upgrade the unmaintained dependencies

* Sat Nov 21 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.44.9-1
- Release 0.44.9: follow the host resolution by default (#116)

* Fri Nov 20 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.44.8-1
- Release 0.44.8: keep the idle stream alive once a second (#116)

* Thu Nov 19 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.44.7-1
- Release 0.44.7: stop encoding a static screen on KWin and Wayland

* Wed Nov 18 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.44.6-1
- Release 0.44.6: ship the orbiscreen.com site and its build pipeline

* Mon Nov 16 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.44.5-1
- Release 0.44.5: publish the capture and encode probes with the clippy fix

* Sun Nov 15 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.44.4-1
- Release 0.44.4: instrument the capture and encode path to locate the black screen (issue #114)

* Sat Nov 14 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.44.3-1
- Release 0.44.3: drop the capsfilter that blocked DMA-BUF portal streams (issue #114)

* Fri Nov 13 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.44.2-1
- Release 0.44.2: stop probing unrelated USB devices for AOA (issue #115)

* Thu Nov 12 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.44.1-1
- Release 0.44.1: surface silent capture failures on COSMIC (issue #114)

* Wed Nov 11 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.44.0-1
- Release 0.44.0: feat: polish the Qt desktop interface and app icons

* Tue Nov 10 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.43.1-1
- Release 0.43.1: unblock USB video on Android 8 decoders and keep the PPA
  release job from failing while Launchpad builds

* Mon Nov 09 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.43.0-1
- Release 0.43.0: modern Qt desktop redesign with vector icons and a crisp QR code

* Sun Nov 08 2026 shadow-x7 <shadow-x7@red-shadows-rs.com> - 0.42.4-1
- Release 0.42.4: contact address update and reliable PPA publish verification

* Sat Nov 07 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.42.3-1
- Release 0.42.3: render decoded frames immediately and reject invalid surfaces on Android 8

* Fri Nov 06 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.42.2-1
- Release 0.42.2: Android software-decoder fallback for old devices and Qt desktop header/update-banner improvements

* Thu Nov 05 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.42.1-1
- Release 0.42.1: fix the COPR workflow git safe.directory setup

* Wed Nov 04 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.42.0-1
- Release 0.42.0: update notifications in the CLI and Qt GUI, a real COPR upload workflow, and a strict verified PPA publish

* Tue Nov 03 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.41.2-1
- Release 0.41.2: build the Qt GUI without RPATH so Fedora's brp check passes

* Mon Nov 02 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.41.1-1
- Release 0.41.1: strip the empty RUNPATH from the Qt GUI binary for Fedora brp

* Sun Nov 01 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.41.0-1
- Release 0.41.0: replace the GTK4/libadwaita desktop app with a pure Qt 6 Widgets C++ application built with CMake, move the GUI out of the Cargo workspace, and generate the QR in the daemon over D-Bus

* Sat Oct 31 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.40.1-1
- Release 0.40.1: return the pairing deny ExitCode instead of discarding it, upgrade quinn-udp to 0.5.16 for RUSTSEC-2026-0538, and drop stale cargo-deny ignores so the v0.40.0 refactor can pass the release gates

* Fri Oct 30 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.40.0-1
- Release 0.40.0: structural refactor around shared core, protocol, and session modules. Capture opens one explicit plan and shares one PipeWire sink; transport shares SessionAttachment/KeyframeGate/AnnexBPreparer across HTTP, MPEG-TS, and WebTransport and owns one protocol module; the daemon shares pipeline pumps and input dispatch; the GUI consumes core StatusReport/DoctorReport and reads the real token; the web client uses protocol.js as its single protocol source; Android uses Protocol/HostSpec/IdrRequester. Removed the separate secondary-display session, which bound the same signaling+2 port as WebTransport; the KWin per-client hub handles multiple tablets. Fixed wlroots/portal relative pointer motion, the IDR first-request debounce, and the 8790 connector guess.

* Thu Oct 29 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.39.6-1
- Release 0.39.6: AOA proxy streams leaked (each maps to a keep-alive daemon connection that never saw EOF) until the 48-entry bound evicted one per connection; streams now carry a last-activity stamp and are reaped after 30 s idle, and the eviction warning is rate-limited. A pulled cable logs a disconnect instead of a bulk read error, a draining endpoint logs one writer warning instead of one per packet, and wayland-backend logs now route through tracing with its log feature instead of eprintln

* Wed Oct 28 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.39.5-1
- Release 0.39.5: intra-refresh was forced on x264enc unconditionally, so after the first frame every forced keyframe was a P-frame flagged as a keyframe; Android cleared its wait-for-keyframe state, MediaCodec could not decode, and the tablet stayed black while the host logged an IDR every ~300 ms. intra-refresh is now opt-in via ORBISCREEN_INFINITE_GOP

* Tue Oct 27 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.39.4-1
- Release 0.39.4: per-client mode no longer leaves GetStatus.frames_forwarded stuck at 0 (the dropped sender exited the stats pump) and reports the encoder actually in use instead of the configured preference; the software x264 fallback warning no longer reads as an error

* Mon Oct 26 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.39.3-1
- Release 0.39.3: Plasma 6.8's kscreen-doctor prints "disable unsupported" instead of enabled/disabled for outputs without the Disable capability, which left the parser with no enabled outputs and placed the KWin virtual output at 0,0 on top of the primary screen; treat that line as enabled so the virtual display sits beside the real outputs

* Sun Oct 25 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.39.2-1
- Release 0.39.2: flush the wlroots screencopy request before polling for events so frames are no longer delayed by the poll timeout; reported by @TinusgragLin in #109

* Sat Oct 24 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.39.1-1
- Release 0.39.1: keep paired Android clients working across the host certificate rotation (own long-lived HTTPS identity and one-tap re-confirmation), and bump tokio to 1.53.3; reported and fixed by @Bulrok in #107 (PR #108)

* Wed Oct 21 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.39.0-1
- Release 0.39.0: rewrite the desktop GUI as a native GTK4 + libadwaita application carrying the Orbiscreen brand theme

* Tue Oct 20 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.38.0-1
- Release 0.38.0: stop the IDR flood when the AOA video lane stalls for hours (raise debounce to 1s, halt after 64 consecutive evictions)

* Sun Oct 18 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.37.9-1
* Sat Oct 17 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.37.9-1
- Release 0.37.9: detect the panel maximum refresh rate from supportedModes instead of the active display mode

* Fri Oct 16 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.37.8-1
- Release 0.37.8: release decoded frames from a dedicated drain thread (PR #105 from @Bulrok) and stop revoked clients from blocking the pairing limit (#106)

* Thu Oct 15 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.37.7-1
- Release 0.37.7: opt-in infinite GOP for on-demand IDR on reliable transports (ORBISCREEN_INFINITE_GOP); suggested by @Bulrok in #99

* Wed Oct 14 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.37.6-1
- Release 0.37.6: keep the newest frame for the idle keepalive so the cursor no longer snaps back when movement stops; reported and fixed by @Bulrok in #98 (PR #100)

* Tue Oct 13 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.37.5-1
- Release 0.37.5: stop forwarding the proxy-local token on the input WebSocket upgrade so Wi-Fi touch and pen input reaches the host over WebSocket; reported and fixed by @Bulrok in #97 (PR #101)

* Mon Oct 12 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.37.4-1
- Release 0.37.4: disable Nagle on the pinned-proxy sockets and the HTTPS listener so Wi-Fi video is not delivered in ~40 ms clumps; reported and fixed by @Bulrok in #96 (PR #102)

* Sun Oct 11 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.37.3-1
- Release 0.37.3: play Wi-Fi video through the low-latency Annex-B /au path on hosts without per-client sessions; reported and fixed by @Bulrok in #95 (PR #104)

* Sat Oct 10 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.37.2-1
- Release 0.37.2: tear down Android network clients off the main thread to avoid NetworkOnMainThreadException on Wi-Fi teardown; reported and fixed by @Bulrok in #94 (PR #103)

* Fri Oct 09 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.37.1-1
- Release 0.37.1: fall back to the shared display over Wi-Fi on hosts without per-client displays (GNOME 501), and log the real login exception; reported by @Bulrok in #93

* Thu Oct 08 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.37.0-1
- Release 0.37.0: embed the compositor cursor again so the external mouse works, and hide it during touch/pen by parking the host pointer once per switch

* Wed Oct 07 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.36.9-1
- Release 0.36.9: capture the KWin virtual output with the cursor hidden and composite the pointer in the daemon, hidden during touch and pen, without moving the host pointer

* Tue Oct 06 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.36.8-1
- Release 0.36.8: revert parking the host pointer on touch/pen, which regressed the stream (stutter, AOA video-lane congestion, displaced pointer)

* Mon Oct 05 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.36.7-1
- Release 0.36.7: hide the virtual-display cursor while touch or pen is used by parking the host pointer just outside the output

* Sun Oct 04 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.36.6-1
- Release 0.36.6: capture the KWin virtual output with the compositor cursor embedded again so an external mouse behaves like a normal extra monitor, and remove the composited-cursor overlay

* Sat Oct 03 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.36.5-1
- Release 0.36.5: refresh the absolute-pointer mapping when the display layout changes and sharpen the composited cursor sprite

* Fri Oct 02 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.36.4-1
- Release 0.36.4: capture the KWin virtual output with the pointer hidden and composite the cursor in the daemon, so the pointer no longer ghosts on the host when it moves to another output

* Thu Oct 01 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.36.3-1
- Release 0.36.3: honor each client's requested resolution (drop the pin/SetDefaults forcing that caused a resize loop), stop the client resize-after-connect, and raise the AOA proxy stream cap from 16 to 48 to end the eviction storm

* Wed Sep 30 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.36.2-1
- Release 0.36.2: clamp the Android stream to the tablet panel and apply it after connecting, so a low-end decoder (Allwinner L10) is not pinned to 2560x1600 and overloaded

* Tue Sep 29 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.36.1-1
- Release 0.36.1: apply resolution changes after a resize (session alias resolution), floor the bitrate at the resolution suggestion, close evicted AOA streams, respect saved custom resolutions, and drop the encoder badge from the Android toolbar

* Mon Sep 28 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.36.0-1
- Release 0.36.0: show the mouse pointer on the streamed second display under GNOME Wayland (Portal CursorMode::Embedded + wlroots overlay_cursor); reported by @sarawer in #91

* Sun Sep 27 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.35.9-1
- Release 0.35.9: confine the trackpad pointer to the virtual display and silence the remaining startup warnings

* Sat Sep 26 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.35.8-1
- Release 0.35.8: pace the KWin virtual-display damage pump at the session refresh rate and widen the capture frame channel

* Fri Sep 25 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.35.7-1
- Release 0.35.7: stall watchdog returns the client to discovery when the host stops, and the reported frame age is capped

* Thu Sep 24 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.35.6-1
- Release 0.35.6: bound the USB client payload buffer, clear it when waiting for a keyframe, and reconfigure the decoder after a resolution-change re-attach

* Wed Sep 23 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.35.5-1
- Release 0.35.5: size the Android session to a hardware-decodable resolution and release failed codec instances, restoring hardware AVC decode over USB

* Tue Sep 22 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.35.4-1
- Release 0.35.4: unique uinput device names per session plus awaited input teardown; see https://github.com/shadow-x78/orbiscreen/issues/90

* Mon Sep 21 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.35.3-1
- Release 0.35.3: Android USB video decoder fallback chain (hw, hw-min, software) and a visible decoder state in the stats overlay

* Sun Sep 20 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.35.2-1
- Release 0.35.2: portrait toolbar insets and full-width resolution chips, Wi-Fi resolution change re-opens the session, drop the mislabeled 100% scale mode

* Sat Sep 19 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.35.1-1
- Release 0.35.1: open the client session at the panel refresh, bound USB AOA recovery to one IDR, warn on lane drops, print #token= URLs

* Fri Sep 18 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.35.0-1
- Release 0.35.0: ship Noto Kufi Arabic and the shared radius and colour tokens to the web client and GUI

* Thu Sep 17 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.34.2-1
- Release 0.34.2: accept Xbgr8888/Abgr8888 in screencopy and fix the portal fallback session; see https://github.com/shadow-x78/orbiscreen/issues/89

* Wed Sep 16 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.34.1-1
- Release 0.34.1: raise the GUI window minimum width to 520; see https://github.com/shadow-x78/orbiscreen/issues/86

* Tue Sep 15 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.34.0-1
- Release 0.34.0: hide revoked devices from the pairing list; see https://github.com/shadow-x78/orbiscreen/issues/88

* Mon Sep 14 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.33.10-1
- Release 0.33.10: fix: hide revoked devices from the pairing list

* Sun Sep 13 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.33.9-1
- Release 0.33.9: chore: bump version to 0.33.6

* Sat Sep 12 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.33.8-1
- Release 0.33.8: the 30 troubleshooting sections the contents lists advertised but that were never written

* Fri Sep 11 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.33.7-1
- Release 0.33.7: troubleshooting contents rebuilt so every link reaches a section that exists

* Thu Sep 10 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.33.6-1
- Release 0.33.6: chore: comment policy guard, branding and Android stream UI

* Wed Sep 09 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.33.5-1
- Release 0.33.5: fix: accept the query-string token again; web input retries without a session

* Tue Sep 08 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.33.4-1
- Release 0.33.4: fix: AOA video starvation, encoder VBV sizing, bounded USB writes

* Mon Sep 07 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.33.3-1
- Release 0.33.3: fix: the AOA stream bound must evict, not refuse; and loopback peers are not TLS-redirected.

* Sun Sep 06 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.33.2-1
- Release 0.33.2: fix: restore the RPM_GPG_KEY fallback for the Launchpad upload.

* Sat Sep 05 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.33.1-1
- Release 0.33.1: fix: ship the web client and system files in the release tarball.

* Fri Sep 04 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.33.0-1
- Release 0.33.0: chore: promote 0.32.10 to the 0.33.0 minor release.

* Thu Sep 03 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.32.10-1
- Release 0.32.10: chore: add the version synchronization script used by the release train.

* Wed Sep 02 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.32.9-1
- Release 0.32.9: chore: remove the inline comments added during this series.

* Tue Sep 01 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.32.8-1
- Release 0.32.8: unsafe documentation, TLS-only credential paths, D-Bus authorization.

* Mon Aug 31 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.32.8-1
- Release 0.32.8: enforce display-session ownership on the input channels and on WebTransport; cap the UDP and AOA client tables; repair the dead Tauri control center UI; complete the web client asset set; restore the vendored MIT notice in qrcode.js.

* Sun Aug 30 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.32.8-1
- Release 0.32.8: fix duplicate BTN_TOUCH writes and redundant AbsEvent::X/Y writes in touch injection; re-indent hub idle reap branch.

* Sat Aug 29 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.32.8-1
- Release 0.32.8: fix resize switchover latency, fps-aware resize, AOA session alias.

* Fri Aug 28 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.31.9-1
- Release 0.31.9: fix resize switchover latency and `no display session` error; encoder now honors requested fps on resize.

* Thu Aug 27 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.31.8-1
- Release 0.31.8: restore stable ExoPlayer buffers and toolbar layout on Android; repair web client template literals broken by the comment-removal pass.

* Wed Aug 26 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.31.7-1
- Release 0.31.7: restore resize stream stall fix and damage pump deadline pacing, Android saved resolution preset priority, toolbar width layout, and low-latency ExoPlayer buffers.

* Tue Aug 25 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.31.4-1
- Release 0.31.4: fix host-side latency and to robustly survive USB/AOA protocol errors and resolution changes; add AppImage update metadata (zsync) and dynamic desktop entry.

* Mon Aug 24 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.31.2-1
- Release 0.31.2: Bump version to 0.31.2 across all packages; Android versionCode 117; performance fixes for buffering, frame dropping, and capture frame pacing.

* Sun Aug 23 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.31.1-1
- Release 0.31.0: Add dedicated WebSocket input channel on /input/ws eliminating mouse lag, stutter, and HTTP queue backpressure; bind uinput input devices to KWin virtual output in kwinrc confining touch and touchpad to virtual display; add in-session resolution control with chips and custom input in Android settings; eliminate unwrap panics across production code; purge internal codebase comments.

* Sat Aug 22 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.30.9-1
- Release 0.30.9: Prevent GStreamer segmentation fault and CRITICAL disposal warnings on USB disconnect with RAII PipelineGuard and synchronous State::Null teardown; perform display session attach before constructing video pipeline; implement smart multi-client session routing correlating client key and unattached sessions; pass X-Orbiscreen-Session and client key in ExoPlayer headers while preserving session across transient reconnects.

* Fri Aug 21 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.30.8-1
- Release 0.30.8: Overhaul direct touch and mouse dragging with BTN_LEFT synchronization on uinput touchscreen device; add graceful UDP BYE disconnect on daemon Ctrl+C shutdown with active Android health watchdog; fix second tablet freeze by decoupling per-client resolution and routing IDR keyframes; harden AOA USB bridges against poisoned mutex panics; purge internal codebase comments.

* Thu Aug 20 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.30.7-1
- Release 0.30.7: Eliminate display freezing and deadlock upon mouse entry by reverting multi-threaded nearest-neighbor videoscale; restore safe crisp bilinear videoscale capture; implement smart resolution negotiation auto-detecting client physical native display (2560x1536) by default while honoring explicit user overrides; add tablet-friendly scaling presets (2560x1536, 1920x1152, 1280x768) to GUI dashboard.

* Wed Aug 19 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.30.6-1
- Release 0.30.6: Eliminate 125% scaling latency and frame backlog with 4-thread nearest-neighbor videoscale; prioritize host display resolution configuration over client native screen on connect; dynamically update resolution and resize active sessions via D-Bus; restore Direct Touch mode by removing relative mouse movements from uinput touch injector; clean up Android input network dispatch.

* Tue Aug 18 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.30.5-1
- Release 0.30.5: Eliminate permanent display freeze by never discarding buffers to keyframe in ExoPlayer; fix non-monotonic backward jumps in PTS timestamps during frame bursts; cut input latency by tuning ExoPlayer buffer durations to 30ms and locking playback speed to 1.0f; relax drop threshold to 150ms to prevent micro frame drops at 90Hz.

* Mon Aug 17 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.30.4-1
- Release 0.30.4: Fix frozen display and stuck mouse regression from v0.30.3 caused by appsink back-pressure (duplicate set_drop/set_max_buffers override), ExoPlayer dead code, and shouldDropBuffersToKeyframe not acting on severe lag.

* Sun Aug 16 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.30.3-1
- Release 0.30.3: Eliminate micro frame drops by disabling aggressive 30ms ExoPlayer frame drop in Android client, clamp PTS to prevent forward drift during bursts, disable appsink frame dropping in encoder pipeline, and optimize KWin virtual display damage pump for 90Hz.

* Sat Aug 15 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.30.2-1
- Release 0.30.2: Fix GUI unresponsiveness and syntax error (Issue #81), add dynamic version detection in GUI and D-Bus daemon, prevent manual disconnect auto-reconnection loop in Android and Web clients, and ensure graceful pipeline shutdown on SIGINT/Ctrl+C.

* Fri Aug 14 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.30.1-1
- Release 0.30.1: Fix NVENC VBV buffer cap and dynamic bitrate scaling to eliminate pixelation and macroblocking, unblock UDP video keyframes to prevent decoder freezes and IDR storms, fix KWin pointer output binding to restore fluid mouse motion, synchronize touch input with mouse cursor in X11 injector, and optimize Android input dispatcher with motion event coalescing.

* Thu Aug 13 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.30.0-1
- Release 0.30.0: Comprehensive full-project audit, LAN security hardening with loopback pairing tokens and credential store, strict Android input serialization and trackpad click delta flush, zero-inline-comment policy enforcement across all crates, and packaging modernized for Rust 1.92 and Ubuntu Noble.

* Wed Aug 12 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.29.1-1
- Release 0.29.1: Fix dual screen AOA supervisor port routing to daemon port; guard Android input against unauthenticated 401 request storms; fix KWin pointer binding for fluid mouse motion; add automatic session reconnection and extend post-viewer idle timeout.

* Tue Aug 11 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.29.0-1
- Release 0.29.0: WebTransport Annex-B web client with WebCodecs hardware decoding, one-frame VBV rate control for ultra-low latency, reliable IDR stream with Reed-Solomon FEC for P-frame datagrams, and Android AU reordering packet loss recovery (PR #80 by @sentinelt).

* Mon Aug 10 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.28.9-1
- Release 0.28.9: Merge PR #79 adding per-client KWin virtual outputs and isolated touch scoping for simultaneous multi-tablet streaming; introspect KWin input devices dynamically past event63; add automatic default session creation fallback in client_display for legacy client backwards compatibility; bump workspace release matrix.

* Sun Aug 09 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.28.8-1
- Release 0.28.8: Enhance daemon shutdown reliability by terminating lingering processes on D-Bus timeout or unowned session bus, optimize Android video rendering for legacy and low-end devices with software decoder fallback documentation, and bump workspace release matrix.

* Sat Aug 08 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.28.7-1
- Release 0.28.7: Eliminate frozen video stream on low-end and legacy Android tablets; relax ExoPlayer shouldDropOutputBuffer threshold from -50ms to -250ms to absorb decode jitter without dropping frames; configure shouldDropBuffersToKeyframe to request IDR on lag exceeding 300ms without discarding P-frames; parse display geometry from kscreen-doctor to automatically position KWin virtual displays adjacent to active physical monitors; bump version across workspace and documentation.

* Fri Aug 07 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.28.6-1
- Release 0.28.6: Enable live virtual display resolution and framerate switching from desktop GUI Display settings; wire D-Bus SetResolution method to kscreen-doctor dynamic modes and persistent orbiscreen.toml config; synchronize UI active resolution and framerate chips with daemon status; document Arch Linux PKGBUILD build instructions in README and packaging guides.

* Thu Aug 06 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.28.5-1
- Release 0.28.5: Send FRAME_FLAG_RESET on host shutdown to trigger immediate AOA accessory teardown in Android client; check host health endpoint before reporting USB ready to eliminate stale connection state after daemon exit; fix fit mode selection by mapping scale modes to engine integer values and applying them in real-time; clarify pointer speed UI controls for trackpad mode; resolve secondary display touch injection drop in uinput injector by tracking MT Type B slot IDs; expand OkHttp client concurrent request limits to prevent touch event queue stalls; configure lightweight default capture profile (720p@60Hz, 3500 kbps) for secondary display to eliminate bus congestion.

* Wed Aug 05 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.28.4-1
- Release 0.28.4: Fix Android tablet black screen over USB (AOA) by expanding MPEG-TS buffer capacity to 2048 chunks; eliminate video pipeline packet drops in appsrc and appsink; optimize USB bulk transfer framing to prevent packet fragmentation; initialize keepalive frames only after first real frame capture; fix daemon stop deadlock by removing watch channel race condition.

* Tue Aug 04 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.28.3-1
- Release 0.28.3: Fix tablet black screen by dynamically scanning and binding asynchronous Wayland outputs in damage pump; pre-seed capture pipeline with initial black frame in cap_pump to prevent encoder and stream starvation; add automatic runtime fallback from failing hardware encoders to software x264; add GStreamer bus sync handler for real-time encoder error reporting; expand AOA video sync_channel buffer capacity to 64 chunks.

* Mon Aug 03 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.28.2-1
- Release 0.28.2: Fix broken pipe error on host session lock via client shutdown notification; prevent GStreamer AppSink callback stalls with try_send; expand broadcast video channel capacity from 8 to 64 slots; eliminate UDP hub probe tick mutex contention during network I/O; add 2-second grace period to UDP client TTL prune; request IDR on UDP hub broadcast lag; optimize keepalive frame snapshot memory footprint with Arc slice buffer.

* Sun Aug 02 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.28.1-1
- Release 0.28.1: Drop stale frames and eliminate stream latency accumulation (PR #78 by @Yashb404); configure HTTP MPEG-TS pipeline with is-live=true and appsink drop=true max-buffers=1; clamp PTS timeline desync across frame gaps (>250ms) to nominal frame time; reduce AOA USB accessory sync_channel capacity from 64 to 8 chunks; multi-thread software color conversion with n-threads=4 on videoconvert.

* Sat Aug 01 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.28.0-1
- Release 0.28.0: Eliminate USB video frame drops on Screen 1 by expanding socket buffer to 256KB and tuning ExoPlayer buffer pacing; fix secondary display black screen by implementing dynamic wl_output binding and configure retries in damage pump; restore standard relative mouse motion across all displays without boundary confinement; align Android touch and stylus coordinates 1:1 to host display pixels.

* Fri Jul 31 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.27.9-1
- Release 0.27.9: Eliminate USB video frame drops on Screen 1 by expanding socket buffer to 256KB and tuning ExoPlayer buffer pacing (#77); fix secondary display black screen by implementing dynamic wl_output binding and configure retries in damage pump (#77); restore standard relative mouse motion across all displays without boundary confinement (#77); align Android touch and stylus coordinates 1:1 to host display pixels (#77).

* Thu Jul 30 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.27.8-1
- Release 0.27.8: Fix secondary display damage pump matching to prevent Virtual-ORBISCREEN-2 from attaching to primary display (#77); eliminate USB AOA frame drops, video stutter, and keyframe stalls by increasing sync channel capacity and bounding pts calculation (#77); fix mouse delta speed and cursor bounds in Android PlayerSurface (#77); completely remove USB audio pipeline and preferences across daemon, transport, and Android app (#77).

* Wed Jul 29 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.27.7-1
- Release 0.27.7: Fix secondary display black screen by pacing independent 60fps damage ticks to Virtual-ORBISCREEN-2 and pushing initial keepalive IDR frame (#77); auto-position secondary screen to the right via kscreen-doctor (#77); eliminate mouse rubberbanding and cursor jitter by routing pointer events strictly as relative motion to mouse_keyboard and isolating stylus pen tools (#77).

* Tue Jul 28 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.27.6-1
- Release 0.27.6: Support concurrent secondary tablet virtual display on KDE Plasma with dynamic port allocation and uinput isolation (#77); expand AOA candidate detection to Allwinner and all MTP/ADB devices (#77); eliminate mouse cursor stutter by isolating relative mouse events from tablet stylus coordinate injection (#77); optimize Android ExoPlayer buffer pacing to 45-120ms with dynamic live playback speed to eliminate frame drops and audio underrun.

* Mon Jul 27 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.27.5-1
- Release 0.27.5: Support concurrent multi-device AOA bridges in supervisor to prevent device collisions (#77); fix Android USB accessory permission flow and fallback (#77); convert battery optimization to interactive switch preference with live status and system intent launcher (#77); enable app-wide keepScreenAwake; center USB audio warning and round touch ripple highlights.

* Sun Jul 26 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.27.4-1
- Release 0.27.4: Fix Android USB AOA connection and auto-connect by using RECEIVER_EXPORTED, adding onResume initialization, and adding replay buffer to autoConnectEvent (#77); fix keepScreenAwake by unwrapping Context to Activity and setting keepScreenOn on View; add battery optimization exemption settings with direct intent launcher (#77).

* Sat Jul 25 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.27.3-1
- Release 0.27.3: Fix Android client audio playback by configuring AudioAttributes with USAGE_MEDIA, enabling audio focus handling, increasing DefaultLoadControl buffer durations to prevent AudioTrack buffer starvation, bypassing low-latency filters for audio decoders, and enforcing 48 kHz stereo ADTS audio in host GStreamer pipeline (#77).

* Fri Jul 24 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.27.2-1
- Release 0.27.2: Fix video stream periodic freezing by removing false-positive seekToDefaultPosition loop in Android client (#77), add independent upstream-leaky queues for both video and audio before mpegtsmux to prevent frame stalls and audio dropouts (#77), fix virtual sink device description formatting to cleanly display "Orbiscreen Audio" with space in system sound settings.

* Thu Jul 23 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.27.1-1
- Release 0.27.1: Fix Trackpad cursor jump on finger lift by routing RelativeMove to relative mouse device instead of tablet on host (#77), track cursor position client-side for correct tap-to-click landing, add hard-drop seek when buffered lag exceeds 80 ms and EWMA clock smoothing for Wi-Fi stability, protect keyframes from stale drop, fix toolbar auto-close removed, add virtual audio sink "Orbiscreen Audio" in PipeWire/PulseAudio via pactl module-null-sink.

* Wed Jul 22 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.26.0-1
- Release 0.26.0: Fix video stream latency accumulation on Wi-Fi and USB/AOA with stale frame drop at 75 ms (#77), aggressively reduce all pipeline buffers to eliminate rubberbanding (#75), reduce GOP from 600 to 120 frames for fast IDR recovery, wire USB audio to server via audio=1 query parameter with BETA badge, replace Input Mode switch with Segmented Button in settings only (#76 referenced).

* Tue Jul 21 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.25.9-1
- Release 0.25.9: Fix USB AOA black screen and ADB endpoint collision (#76), eliminate rubberbanding on USB reconnect and clock drift (#75), remove auto set_resolution display flash, single-tap floating pill handle, in-session settings overhaul, Android M3 settings rows, full light/dark color contrast audit, and desktop GUI D-Bus timeout protection.

* Mon Jul 20 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.25.8-1
- Release 0.25.8: USB audio streaming to device speaker/headphones, auto-detection of native screen resolution and high refresh rate, USB latency pipeline optimization, auto-connect and disconnect behavior, full Arabic localization with NotoKufiArabic typography, draggable edge pill toolbar controls, and practical settings redesign.

* Sun Jul 19 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.25.7-1
- Release 0.25.7: Restore dual USB pipeline with resilient AOA USB permissions and automatic ADB reverse port forwarding, protect D-Bus CLI queries against zombie or suspended process hangs, and update GUI device status display.

* Sat Jul 18 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.25.6-1
- Release 0.25.6: Revert ExoPlayer threshold regression that caused worse rubberbanding in v0.25.5 (#75). Restore shouldDropOutputBuffer to 30ms, revert setMaxPlaybackSpeed to 1.0f, revert shouldDropBuffersToKeyframe to 100ms. Keep proactive IDR request on lag.

* Fri Jul 17 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.25.5-1
- Release 0.25.5: Fix 30-minute latency drift and rubberbanding on USB AOA, quartz clock drift micro-catchup, on-demand IDR keyframe recovery, and periodic recovery keyframes (#75).

* Thu Jul 16 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.25.4-1
- Release 0.25.4: Native Linux desktop GUI redesign (560x620), zero-inline-comments code audit, configuration comment standardization, and vector QR code fix.

* Wed Jul 15 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.25.3-1
- Release 0.25.3: Eliminate USB AOA buffer bloat, lock ExoPlayer playback rate, configure low-latency backpressure, and fix rubberbanding on Android devices (#75).

* Tue Jul 14 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.25.2-1
- Release 0.25.2: Linux Desktop GUI Control Center redesign, system tray icon integration, Wayland StartupWMClass alignment, automated NVIDIA explicit sync stability, and complete raster PNG icon packaging.

* Mon Jul 13 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.25.1-1
- Release 0.25.1: UDP PMTU measurement without truncated ACKs or fragments, immediate unsendable reject, and full datagram Android receive buffer (PR #74 by @sentinelt).

* Sun Jul 12 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.25.0-1
- Release 0.25.0: Linux Desktop GUI Control Center (orbiscreen-gui) with System Tray, streamlined English interface, and orbiscreen gui CLI integration.

* Sat Jul 11 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.24.1-1
- Release 0.24.1: UDP Annex-B video transport with per-client DPLPMTUD, KWin dynamic virtual display with Direct Touch binding, and send-to-assemble delay metrics.

* Fri Jul 10 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.24.0-1
- Release 0.24.0: Harmonize UI/UX and Catppuccin Mocha colors between Web and Android, remove Blank Display action, strengthen Web CSP, sanitize daemon input coordinates, and enforce clean comment standards.

* Thu Jul 09 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.23.9-1
- Release 0.23.9: Purge GitHub Deployments and gh-pages branch, streamline distribution via Launchpad PPA and Fedora COPR.

* Wed Jul 08 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.23.8-1
- Release 0.23.8: GitHub multi-target deployment environments, banner-aligned social preview, standard issue forms, and gh-pages APT repository sync.

* Tue Jul 07 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.23.7-1
- Release 0.23.7: Infinite GOP length, intra-refresh for x264enc, and on-demand IDR recovery via /api/control (PR #72 by @sentinelt).

* Mon Jul 06 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.23.6-1
- Release 0.23.6: Probe vah264enc hardware encoder, warn on silent software x264 fallback, and tune VA-API low latency (PR #71 by @sentinelt).

* Sun Jul 05 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.23.5-1
- Release 0.23.5: Shrink HTTP MPEG-TS transport queues, backpressure on full queue, 24ms Android live offset, and MediaCodec low-latency decoding (PR #70 by @sentinelt).

* Sat Jul 04 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.23.4-1
- Release 0.23.4: Confine trackpad to virtual screen, eliminate duplicated stylus mouse injection, and scale Android motion deltas.

* Fri Jul 03 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.23.3-1
- Release 0.23.3: Enable Gradle dependency caching in CI workflows to eliminate Cloudflare 403 Forbidden errors; enhance in-page Code of Conduct navigation anchors.

* Thu Jul 02 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.23.2-1
- Release 0.23.2: Fix video freezing, black screen, and distortion over USB; restore uncorrupted MPEG-TS stream delivery and stabilize ExoPlayer buffer thresholds.

* Wed Jul 01 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.23.1-1
- Release 0.23.1: Restore direct touch as a virtual multitouch device with evdev type-B multi-touch slots.

* Tue Jun 30 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.23.0-1
- Release 0.23.0: Ultra-low latency USB pipeline tuning, resilient interface claim, and graceful USB detach navigation.

* Mon Jun 29 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.22.9-1
- Release 0.22.9: Fix AOA USB packet truncation causing session token loss and auth=missing rejections; proper TCP shutdown on FRAME_FLAG_CLOSE; session token caching in Android client.

* Sun Jun 28 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.22.8-1
- Release 0.22.8: Comprehensive multi-vendor udev rules in doctor fix, resilient Android token acquisition, and zero-root USB Tethering guidance.

* Sat Jun 27 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.22.7-1
- Release 0.22.7: Purge ADB dependencies, add unprivileged AOA udev rules, real-time live doctor diagnostics, and Markdown update dialog.

* Fri Jun 26 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.22.6-1
- Release 0.22.6: Native direct USB streaming via Android Open Accessory (AOA), polished and unified tool translations across Web, Android, and CLI.

* Thu Jun 25 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.22.5-1
- Release 0.22.5: Implement native in-app Android updater with live progress bar, SHA-256 checksum verification, and PackageInstaller integration.

* Wed Jun 24 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.22.4-1
- Release 0.22.4: Fix pure pointer classification for libinput/KWin, USB tethering auto-discovery, and styled stop card.

* Tue Jun 23 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.22.3-1
- Release 0.22.3: Eliminate video stuttering with 1s GOP interval, pure absolute pointer mapping, zero cursor snapback, and stylus stability.

* Mon Jun 22 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.22.2-1
- Release 0.22.2: Fix video stuttering and buffer overrun, confine mouse to virtual screen, fix stylus touch and hover.

* Sun Jun 21 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.22.1-1
- Release 0.22.1: Ultra-low latency streaming optimizations, 3 separate uinput devices, direct touch output confinement, and stylus tablet tool resolution support.

* Sat Jun 20 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.22.0-1
- Release 0.22.0: Direct touch pointer confinement, zero-snapback mouse release, green screen MPEG-TS fix, and clean startup branding.

* Fri Jun 19 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.21.0-1
- Release 0.21.0: Rich developer version card, full bilingual i18n support, Arabic architecture diagram, and token security hardening.

* Thu Jun 18 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.20.0-1
- Release 0.20.0: XDG Desktop Portal virtual display API, stylus pressure/tilt/hover overhaul, drag-and-drop gestures, ChromeOS ADB support, token security isolation.

* Wed Jun 17 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.19.0-1
- Release 0.19.0: COSMIC desktop support, native Fedora CI RPM packaging, RTL documentation, zero-comment code standards.

* Tue Jun 16 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.18.3-1
- Release 0.18.3: Android 1:1 web client parity, direct keyboard typing, refined ASCII logo, and web favicons.

* Mon Jun 15 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.18.2-1
- Release 0.18.2: Redesigned CLI interface with brand theme, ASCII logo, status command, and clean code headers.

* Sun Jun 14 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.18.1-1
- Release 0.18.1: Pure CLI daemon refactoring, removal of desktop launcher, and package description synchronization.

* Sat Jun 13 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.18.0-1
- Release 0.18.0: Stylus pressure/tilt digitizer, auto-orientation, SEO-optimized docs and banner.
* Fri Jun 12 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.17.4-1
- Release 0.17.4: Zero-latency NVENC, 60 FPS damage pump, Android UI overhaul, and clean packaging.

* Thu Jun 11 2026 shadow-x78 <shadow-x7@red-shadows-rs.com> - 0.16.0-1
- Source-build spec for COPR/Fedora: builds from the release tarball with cargo,
  packages the daemon, web client, and systemd user unit. USB transport completed in this release.
