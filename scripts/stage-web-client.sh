#!/usr/bin/env bash
# ─────────────────────────────────────────────
# Orbiscreen - Web Client Stager
# https://github.com/shadow-x78/orbiscreen
# ─────────────────────────────────────────────

set -euo pipefail
cd "$(dirname "$0")/.."

dest="${1:?usage: stage-web-client.sh DESTINATION}"
mkdir -p "$dest"

while IFS= read -r asset || [ -n "$asset" ]; do
    [ -z "$asset" ] && continue
    case "$asset" in
        \#*) continue ;;
        fonts/*)
            install -d "$dest/fonts"
            for font in clients/web/fonts/*.ttf; do
                install -m 644 "$font" "$dest/fonts/"
            done
            ;;
        *)
            install -Dm 644 "clients/web/$asset" "$dest/$asset"
            ;;
    esac
done < clients/web/assets.txt
