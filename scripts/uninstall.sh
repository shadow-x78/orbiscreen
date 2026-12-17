#!/usr/bin/env bash
# ─────────────────────────────────────────────
# Orbiscreen - Uninstallation Script
# https://github.com/shadow-x78/orbiscreen
# ─────────────────────────────────────────────

# ── Environment & Directory ──
set -euo pipefail
cd "$(dirname "$0")/.."

echo "[Orbiscreen] Uninstalling..."

# ── Stop & Disable User Service ──
if systemctl --user is-active --quiet orbiscreen; then
    echo "[Orbiscreen] Stopping service..."
    systemctl --user stop orbiscreen || true
fi

if systemctl --user is-enabled --quiet orbiscreen; then
    echo "[Orbiscreen] Disabling service..."
    systemctl --user disable orbiscreen || true
fi
systemctl --user daemon-reload || true

# ── Remove User Files ──
echo "[Orbiscreen] Removing binary and service files..."
rm -f "$HOME/.local/bin/orbiscreen"
rm -f "$HOME/.local/bin/orbiscreen-gui"
rm -f "$HOME/.config/systemd/user/orbiscreen.service"

rm -f "$HOME/.local/share/applications/orbiscreen.desktop" \
    "$HOME/.local/share/applications/orbiscreen.gui.desktop" \
    "$HOME/.local/share/applications/com.orbiscreen.host.desktop"
rm -f "$HOME/.local/share/icons/hicolor/"*/apps/orbiscreen*.*

case "$HOME/.local/share/orbiscreen" in
    "$HOME"/.local/share/orbiscreen) rm -rf "$HOME/.local/share/orbiscreen" ;;
esac

if [ -x /usr/bin/gtk-update-icon-cache ]; then
    gtk-update-icon-cache "$HOME/.local/share/icons/hicolor" >/dev/null 2>&1 || true
fi
if [ -x /usr/bin/update-desktop-database ]; then
    update-desktop-database "$HOME/.local/share/applications" >/dev/null 2>&1 || true
fi

# ── Remove System Files (if root) ──
if [ "$EUID" -eq 0 ]; then
    echo "[Orbiscreen] Removing system-wide files..."
    rm -f /usr/bin/orbiscreen
    rm -f /usr/bin/orbiscreen-gui
    rm -f /usr/share/applications/orbiscreen.desktop /usr/share/applications/com.orbiscreen.host.desktop
    rm -f /usr/share/icons/hicolor/*/apps/orbiscreen*.*
    rm -rf /usr/share/orbiscreen

    if [ -x /usr/bin/gtk-update-icon-cache ]; then
        gtk-update-icon-cache /usr/share/icons/hicolor >/dev/null 2>&1 || true
    fi
    if [ -x /usr/bin/update-desktop-database ]; then
        update-desktop-database /usr/share/applications >/dev/null 2>&1 || true
    fi
fi

echo "[Orbiscreen] Uninstallation complete."
