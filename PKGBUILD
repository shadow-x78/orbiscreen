# ─────────────────────────────────────────────
# Orbiscreen - AUR PKGBUILD
# https://github.com/shadow-x78/orbiscreen
# ─────────────────────────────────────────────

# Maintainer: shadow-x78 <shadow-x7@red-shadows-rs.com>

pkgname=orbiscreen
pkgver=0.53.2
pkgrel=1
pkgdesc="Turn Android devices into high-performance secondary monitors for Linux (Wayland & X11)"
arch=('x86_64')
url="https://orbiscreen.com"
_repo="https://github.com/shadow-x78/orbiscreen"
license=('GPL-3.0-or-later')
depends=(
    'gstreamer'
    'gst-plugins-base'
    'gst-plugins-good'
    'gst-plugins-bad'
    'gst-plugins-ugly'
    'gst-libav'
    'gst-plugin-pipewire'
    'libpulse'
    'libevdev'
    'libxkbcommon'
    'hicolor-icon-theme'
    'qt6-base'
    'qt6-wayland'
)
makedepends=('cargo' 'git' 'pkgconf' 'python' 'cmake' 'qt6-base')
optdepends=(
    'android-tools: USB transport via adb reverse'
    'evdi-dkms: kernel-level virtual display on X11/GNOME (not needed on KDE Plasma Wayland or wlroots)'
)
provides=('orbiscreen')
conflicts=('orbiscreen-bin')
source=("${pkgname}-${pkgver}.tar.gz::${_repo}/releases/download/v${pkgver}/${pkgname}-${pkgver}.tar.gz")
sha256sums=('7e343204c303bd0291f07a36905b4e6f4faace36587d76f2233b7571ac61e4ef')

options=('!lto')

build() {
    cd "${pkgname}-${pkgver}"
    cargo build --release --workspace --locked
    cmake -S gui -B build-gui -DCMAKE_BUILD_TYPE=Release
    cmake --build build-gui -j"$(nproc)"
}

check() {
    cd "${pkgname}-${pkgver}"
    cargo test --workspace --locked
    ctest --test-dir build-gui --output-on-failure
}

post_install() {
    /usr/share/orbiscreen/cleanup-legacy-launchers.sh || true
}

post_upgrade() {
    /usr/share/orbiscreen/cleanup-legacy-launchers.sh || true
}

package() {
    cd "${pkgname}-${pkgver}"

    install -Dm0755 target/release/orbiscreen "${pkgdir}/usr/bin/orbiscreen"
    install -Dm0755 build-gui/orbiscreen-gui "${pkgdir}/usr/bin/orbiscreen-gui"
    install -Dm0644 data/orbiscreen.svg "${pkgdir}/usr/share/icons/hicolor/scalable/apps/orbiscreen.svg"
    ln -sf orbiscreen.svg "${pkgdir}/usr/share/icons/hicolor/scalable/apps/orbiscreen-gui.svg"
    for size in 16 22 24 32 48 64 128 256 512; do
        if [ -f "gui/icons/${size}x${size}.png" ]; then
            install -Dm0644 "gui/icons/${size}x${size}.png" "${pkgdir}/usr/share/icons/hicolor/${size}x${size}/apps/orbiscreen.png"
            ln -sf orbiscreen.png "${pkgdir}/usr/share/icons/hicolor/${size}x${size}/apps/orbiscreen-gui.png"
        fi
    done
    install -Dm0644 data/com.orbiscreen.host.desktop "${pkgdir}/usr/share/applications/com.orbiscreen.host.desktop"
    sed -i 's|^Exec=orbiscreen-gui$|Exec=/usr/bin/orbiscreen-gui|' "${pkgdir}/usr/share/applications/com.orbiscreen.host.desktop"
    install -Dm0755 scripts/cleanup-legacy-launchers.sh "${pkgdir}/usr/share/orbiscreen/cleanup-legacy-launchers.sh"
    install -Dm0644 data/com.orbiscreen.host.metainfo.xml "${pkgdir}/usr/share/metainfo/com.orbiscreen.host.metainfo.xml"
    install -Dm0755 scripts/install-evdi-module.sh "${pkgdir}/usr/share/orbiscreen/install-evdi-module.sh"
    install -Dm0644 data/99-orbiscreen-usb.rules "${pkgdir}/usr/lib/udev/rules.d/99-orbiscreen-usb.rules"

    for f in index.html style.css app.js protocol.js annexb.js stats.js favicon.svg favicon.png apple-touch-icon.png; do
        install -Dm0644 "clients/web/${f}" "${pkgdir}/usr/share/orbiscreen/client/${f}"
    done
    mkdir -p "$pkgdir"/usr/share/orbiscreen/client/fonts
    cp clients/web/fonts/*.ttf "$pkgdir"/usr/share/orbiscreen/client/fonts/

    install -Dm0644 /dev/null "${pkgdir}/usr/lib/systemd/user/orbiscreen.service"
    cat > "${pkgdir}/usr/lib/systemd/user/orbiscreen.service" << 'EOF'
[Unit]
Description=Orbiscreen Virtual Secondary Display Service
Documentation=https://github.com/shadow-x78/orbiscreen
After=graphical-session.target

[Service]
Type=exec
ExecStart=/usr/bin/orbiscreen start
NoNewPrivileges=true
Restart=on-failure
RestartSec=3s

[Install]
WantedBy=graphical-session.target
EOF
}
