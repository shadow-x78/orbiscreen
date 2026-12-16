#!/usr/bin/env bash
# ─────────────────────────────────────────────
# Orbiscreen - Application Icon Generator
# https://github.com/shadow-x78/orbiscreen
# ─────────────────────────────────────────────

# Renders the committed PNG icon set from the SVG masters, at each target size instead of
# downscaling one large raster. Every size therefore gets the same crisp rounded Ink tile and
# Orbit Blue mark.
#
#   scripts/generate-icons.sh           # rewrite the PNGs
#   scripts/generate-icons.sh --check   # verify the committed PNGs only, write nothing
#
# Sources:
#   data/orbiscreen.svg                          app icon master (identical copy in assets/logo/)
#   assets/logo/orbiscreen-app-icon-square.svg   full-bleed square plate (touch/hosts)
#   assets/logo/orbiscreen-app-icon-maskable.svg maskable plate with the 66% safe-zone mark
#   assets/logo/orbiscreen-favicon.svg           Ink-on-Frost favicon (web client + site)
#
# Outputs:
#   gui/icons/{16,22,24,32,48,64,128,256,512}x*.png, gui/icons/icon.png,
#   gui/icons/128x128@2x.png, gui/icons/icon.ico, the Android legacy mipmaps,
#   clients/web/favicon.png, clients/web/apple-touch-icon.png, and the site PWA icons.

set -euo pipefail

cd "$(dirname "$0")/.."
REPO_ROOT="$(pwd)"

CHECK=0
for arg in "$@"; do
    case "$arg" in
    --check) CHECK=1 ;;
    -h | --help)
        sed -n '2,20p' "$0" | sed 's/^# \{0,1\}//'
        exit 0
        ;;
    *)
        echo "error: unknown argument '$arg' (try --check)" >&2
        exit 1
        ;;
    esac
done

MAIN_SVG="$REPO_ROOT/data/orbiscreen.svg"
MIRROR_SVG="$REPO_ROOT/assets/logo/orbiscreen-logo.svg"
SQUARE_SVG="$REPO_ROOT/assets/logo/orbiscreen-app-icon-square.svg"
MASKABLE_SVG="$REPO_ROOT/assets/logo/orbiscreen-app-icon-maskable.svg"
FAVICON_SVG="$REPO_ROOT/assets/logo/orbiscreen-favicon.svg"
WEB_FAVICON="$REPO_ROOT/clients/web/favicon.svg"
WEB_FAVICON_PNG="$REPO_ROOT/clients/web/favicon.png"
WEB_TOUCH_PNG="$REPO_ROOT/clients/web/apple-touch-icon.png"
SITE_PUBLIC="$REPO_ROOT/site/public"
SITE_FAVICON="$REPO_ROOT/site/public/favicon.svg"
ICON_DIR="$REPO_ROOT/gui/icons"
ANDROID_RES="$REPO_ROOT/clients/android/app/src/main/res"

# Coverage window for the tile's alpha bounding box: 99-100% of the canvas. The app icon is a
# rounded Ink tile that reaches every edge, so anything lower means a master was edited by
# accident. Coverage is measured on a high-resolution render, never on a small PNG.
MIN_COVER=99
MAX_COVER=100
MEASURE_SIZE=1024

fail() {
    echo "error: $*" >&2
    exit 1
}

for svg in "$MAIN_SVG" "$MIRROR_SVG" "$SQUARE_SVG" "$MASKABLE_SVG" "$FAVICON_SVG"; do
    [ -f "$svg" ] || fail "missing $svg"
done

# The two copies of the app icon must stay byte-identical; drift silently splits the branding.
cmp -s "$MAIN_SVG" "$MIRROR_SVG" \
    || fail "data/orbiscreen.svg and assets/logo/orbiscreen-logo.svg differ; keep them identical"

cmp -s "$FAVICON_SVG" "$WEB_FAVICON" \
    || fail "clients/web/favicon.svg differs from assets/logo/orbiscreen-favicon.svg"
cmp -s "$FAVICON_SVG" "$SITE_FAVICON" \
    || fail "site/public/favicon.svg differs from assets/logo/orbiscreen-favicon.svg"

# ── Rasterizer ──
# rsvg-convert renders these files most faithfully; ImageMagick's internal MSVG delegate gets
# the geometry subtly wrong, so it is the second choice and is verified by the coverage check.
if command -v rsvg-convert >/dev/null 2>&1; then
    RASTERIZER=rsvg
elif command -v magick >/dev/null 2>&1; then
    RASTERIZER=magick
elif command -v convert >/dev/null 2>&1; then
    RASTERIZER=convert
else
    fail "no SVG rasterizer found (need 'rsvg-convert', 'magick' or 'convert')"
fi

render() {
    local svg="$1" size="$2" out="$3"
    case "$RASTERIZER" in
    rsvg) rsvg-convert -w "$size" -h "$size" "$svg" -o "$out" ;;
    magick) magick -background none -density 1152 "$svg" -resize "${size}x${size}" "$out" ;;
    convert) convert -background none -density 1152 "$svg" -resize "${size}x${size}" "$out" ;;
    esac
    strip_metadata "$out"
}

# PNG encoders embed tIME/text chunks that change on every run, so a regeneration would always
# show a diff even when the pixels match. -strip plus defining the tIME chunk away makes the
# output reproducible: two runs produce identical bytes.
strip_metadata() {
    local file="$1"
    if command -v magick >/dev/null 2>&1; then
        magick "$file" -strip -define png:exclude-chunks=date,time "$file"
    elif command -v convert >/dev/null 2>&1; then
        convert "$file" -strip -define png:exclude-chunks=date,time "$file"
    fi
}

# Coverage of an SVG master: render it large, trim the transparent border, compare the widest
# remaining side with the canvas. The new app icon is a rounded Ink tile that fills its canvas,
# so the tile must measure 99-100%. Rendering large keeps the result independent of rounding.
master_coverage() {
    local svg="$1" what="$2" tmp trimmed width height longest cover
    tmp="$(mktemp --suffix=.png)"
    render "$svg" "$MEASURE_SIZE" "$tmp"
    trimmed="$(magick "$tmp" -alpha extract -threshold 50% -bordercolor black -border 1 -trim -format "%w %h" info:)"
    rm -f "$tmp"
    width="${trimmed%% *}"
    height="${trimmed##* }"
    if [ -z "$width" ] || [ -z "$height" ]; then
        fail "cannot measure the coverage of $what"
    fi
    longest="$width"
    [ "$height" -gt "$longest" ] && longest="$height"
    cover=$((100 * longest / MEASURE_SIZE))
    if [ "$cover" -lt "$MIN_COVER" ] || [ "$cover" -gt "$MAX_COVER" ]; then
        fail "$what covers ${cover}% of the canvas, expected ${MIN_COVER}-${MAX_COVER}%"
    fi
    echo "$what covers ${cover}% of the canvas"
}

# A committed PNG must exist, be exactly square at the requested size, draw something, and keep
# its ink centred (or be exactly the canvas for the opaque plates).
verify() {
    local file="$1" size="$2" what="$3" opaque="${4:-0}" dimensions box
    [ -f "$file" ] || fail "$what missing: ${file#"$REPO_ROOT"/} (run scripts/generate-icons.sh)"
    dimensions="$(magick identify -format "%wx%h" "$file" 2>/dev/null)" \
        || fail "$what is not a readable image: ${file#"$REPO_ROOT"/}"
    [ "$dimensions" = "${size}x${size}" ] \
        || fail "$what is $dimensions, expected ${size}x${size}: ${file#"$REPO_ROOT"/}"

    if [ "$opaque" -eq 1 ]; then
        # Opaque plates (apple-touch-icon) bake the brand background, so an alpha box says nothing.
        return 0
    fi

    # "WxH+X+Y" of the alpha bounding box at half opacity.
    box="$(magick "$file" -alpha extract -threshold 50% -format "%@" info: 2>/dev/null)" \
        || fail "cannot measure $what"
    if [ -z "$box" ] || [ "$box" = "0x0" ]; then
        fail "$what draws nothing: ${file#"$REPO_ROOT"/}"
    fi

    local w="${box%%x*}"
    local rest="${box#*x}"
    local h="${rest%%+*}"
    local x="${rest#*+}"
    local y="${x#*+}"
    x="${x%%+*}"
    local left="$x"
    local right=$((size - x - w))
    local top="$y"
    local bottom=$((size - y - h))
    local tolerance=$((size / 8 + 1))
    local dx=$((left - right)) dy=$((top - bottom))
    if [ "${dx#-}" -gt "$tolerance" ] || [ "${dy#-}" -gt "$tolerance" ]; then
        fail "$what is off-centre (margins L$left R$right T$top B$bottom): ${file#"$REPO_ROOT"/}"
    fi
}

# Every size renders the same app-icon master at its target size; the master's ring stays crisp
# and the rounded Ink tile keeps its proportions from 16px to 512px.
icon_sizes="16 22 24 32 48 64 128 256 512"

if [ "$CHECK" -eq 0 ]; then
    mkdir -p "$ICON_DIR"
    for size in $icon_sizes; do
        render "$MAIN_SVG" "$size" "$ICON_DIR/${size}x${size}.png"
    done
    # HiDPI pair used by Windows/macOS bundles and by the AppImage desktop entry.
    cp -f "$ICON_DIR/256x256.png" "$ICON_DIR/128x128@2x.png"
    cp -f "$ICON_DIR/512x512.png" "$ICON_DIR/icon.png"

    if command -v magick >/dev/null 2>&1; then
        magick "$ICON_DIR/16x16.png" "$ICON_DIR/24x24.png" "$ICON_DIR/32x32.png" \
            "$ICON_DIR/48x48.png" "$ICON_DIR/64x64.png" "$ICON_DIR/256x256.png" \
            "$ICON_DIR/icon.ico"
    elif command -v convert >/dev/null 2>&1; then
        convert "$ICON_DIR/16x16.png" "$ICON_DIR/24x24.png" "$ICON_DIR/32x32.png" \
            "$ICON_DIR/48x48.png" "$ICON_DIR/64x64.png" "$ICON_DIR/256x256.png" \
            "$ICON_DIR/icon.ico"
    else
        echo "warning: ImageMagick missing, leaving icon.ico untouched" >&2
    fi
fi

# ── Verify the masters and the Linux icon set ──
master_coverage "$MAIN_SVG" "the app icon master"
master_coverage "$SQUARE_SVG" "the square app icon master"

for size in $icon_sizes; do
    verify "$ICON_DIR/${size}x${size}.png" "$size" "icon ${size}px"
done
verify "$ICON_DIR/icon.png" 512 "icon.png"

# The web client ships the Ink-on-Frost favicon plus a full-bleed touch icon.
if [ "$CHECK" -eq 0 ]; then
    render "$WEB_FAVICON" 32 "$WEB_FAVICON_PNG"
    render "$SQUARE_SVG" 256 "$WEB_TOUCH_PNG"
fi
verify "$WEB_FAVICON_PNG" 32 "web favicon"
verify "$WEB_TOUCH_PNG" 256 "web apple-touch-icon" 1

# ── Site favicons and PWA icons ──
if [ "$CHECK" -eq 0 ]; then
    for size in 16 32 48 96 144; do
        render "$FAVICON_SVG" "$size" "$SITE_PUBLIC/favicon-$size.png"
    done
    magick "$SITE_PUBLIC/favicon-16.png" "$SITE_PUBLIC/favicon-32.png" \
        "$SITE_PUBLIC/favicon-48.png" "$SITE_PUBLIC/favicon.ico"
    render "$MAIN_SVG" 192 "$SITE_PUBLIC/icon-192.png"
    render "$MAIN_SVG" 256 "$SITE_PUBLIC/icon-256.png"
    render "$MAIN_SVG" 512 "$SITE_PUBLIC/icon-512.png"
    render "$MASKABLE_SVG" 512 "$SITE_PUBLIC/icon-maskable-512.png"
    render "$SQUARE_SVG" 180 "$SITE_PUBLIC/apple-touch-icon.png"
fi
for size in 16 32 48 96 144; do
    verify "$SITE_PUBLIC/favicon-$size.png" "$size" "site favicon ${size}px"
done
for size in 192 256 512; do
    verify "$SITE_PUBLIC/icon-$size.png" "$size" "site icon ${size}px"
done
verify "$SITE_PUBLIC/icon-maskable-512.png" 512 "site maskable icon" 1
verify "$SITE_PUBLIC/apple-touch-icon.png" 180 "site apple-touch-icon" 1

# ── Android legacy mipmaps ──
# Density buckets and their launcher icon size; the adaptive icon (API 26+) is vector and shares
# the same geometry, so these only serve older launchers and the round fallback.
android_sizes="mdpi:48 hdpi:72 xhdpi:96 xxhdpi:144 xxxhdpi:192"
for entry in $android_sizes; do
    bucket="${entry%%:*}"
    size="${entry##*:}"
    dir="$ANDROID_RES/mipmap-$bucket"
    [ -d "$dir" ] || continue
    for name in ic_launcher ic_launcher_round; do
        file="$dir/$name.png"
        if [ "$CHECK" -eq 0 ]; then
            if [ "$name" = "ic_launcher_round" ]; then
                render "$SQUARE_SVG" "$size" "$dir/.tmp-$name.png"
                magick "$dir/.tmp-$name.png" \
                    \( -size "${size}x${size}" "xc:none" -fill white \
                    -draw "circle $((size / 2)),$((size / 2)) $((size / 2)),0" \) \
                    -alpha off -compose copy_opacity -composite "$file"
            else
                render "$MAIN_SVG" "$size" "$file"
            fi
            strip_metadata "$file"
            rm -f "$dir/.tmp-$name.png"
        fi
        verify "$file" "$size" "Android $bucket/$name"
    done
done

if [ "$CHECK" -eq 1 ]; then
    echo "icons: all committed assets match the masters"
else
    echo "icons: regenerated $(find "$ICON_DIR" -name '*.png' | wc -l) PNG files and the Android mipmaps"
fi
