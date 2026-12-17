#!/usr/bin/env bash
# ─────────────────────────────────────────────
# Orbiscreen - Code Comment Policy Guard
# https://github.com/shadow-x78/orbiscreen
# ─────────────────────────────────────────────

set -u

root="$(cd "$(dirname "$0")/.." && pwd)"
status=0

# shellcheck disable=SC2016
skip_banner='
BEGIN { state = 0 }
state == 0 {
    if ($0 ~ /^[[:space:]]*$/) next
    if ($0 ~ /^[[:space:]]*<![Dd][Oo][Cc][Tt][Yy][Pp][Ee]/) next
    if ($0 ~ /^[[:space:]]*\/\//) next
    if ($0 ~ /^[[:space:]]*\/\*/ || $0 ~ /^[[:space:]]*\*/) {
        if ($0 ~ /\*\//) next
        state = 2
        next
    }
    if ($0 ~ /^[[:space:]]*<!--/) {
        if ($0 ~ /-->/) next
        state = 3
        next
    }
    state = 1
}
state == 2 { if ($0 ~ /\*\//) state = 0; next }
state == 3 { if ($0 ~ /-->/) state = 0; next }
state == 1 { print }
'

while IFS= read -r file; do
    hits=$(awk "$skip_banner" "$file" 2>/dev/null \
        | grep -Pn '(^\s*//)|([^:"/]\s+//)|(^\s*/\*)|([^:"/]\s+/\*)|(^\s*<!--)' \
        | grep -Pv '(@ts-|@ts\b|eslint|istanbul|prettier|@license|@preserve|@jsx|@flow|sourceMappingURL|@vite|@vitest|@jest|v8 ignore|c8 ignore|#region|#endregion|shellcheck)')
    if [ -n "$hits" ]; then
        echo "::error file=${file#"$root"/}::code comments are not allowed"
        status=1
    fi
done < <(find \
    "$root/crates" \
    "$root/clients/web" \
    "$root/clients/android/app/src" \
    "$root/gui/src" \
    "$root/gui/tests" \
    -type f \( -name '*.rs' -o -name '*.kt' -o -name '*.kts' \
        -o -name '*.js' -o -name '*.ts' -o -name '*.html' \
        -o -name '*.cpp' -o -name '*.h' \) \
    ! -path '*/build/*' \
    ! -path '*/gen/*' \
    ! -path '*/target/*' \
    ! -path '*/node_modules/*' 2>/dev/null)

if [ "$status" -eq 0 ]; then
    echo "comment policy holds"
fi
exit "$status"
