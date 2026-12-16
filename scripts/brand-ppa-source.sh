#!/bin/sh
set -eu

dir="${1:-/etc/apt/sources.list.d}"
[ -d "$dir" ] || exit 0

for f in "$dir"/*.sources; do
    [ -f "$f" ] || continue
    grep -qE 'ppa\.launchpad(content)?\.net/shadow-x78/ppa' "$f" || continue
    tmp="$f.orbiscreen.tmp"
    {
        printf '# Orbiscreen\nX-Repolib-Name: Orbiscreen\n'
        grep -v -e '^# Orbiscreen$' -e '^X-Repolib-Name:' "$f" || true
    } > "$tmp"
    chmod 0644 "$tmp"
    mv -f "$tmp" "$f"
    target="$dir/orbiscreen.sources"
    if [ "$f" != "$target" ]; then
        if [ -e "$target" ]; then
            rm -f "$f"
        else
            mv -f "$f" "$target"
        fi
    fi
done

for f in "$dir"/*.list; do
    [ -f "$f" ] || continue
    grep -qE 'ppa\.launchpad(content)?\.net/shadow-x78/ppa' "$f" || continue
    tmp="$f.orbiscreen.tmp"
    {
        printf '# Orbiscreen\n'
        grep -v -e '^# Orbiscreen$' "$f" || true
    } > "$tmp"
    chmod 0644 "$tmp"
    mv -f "$tmp" "$f"
    target="$dir/orbiscreen.list"
    if [ "$f" != "$target" ]; then
        if [ -e "$target" ]; then
            rm -f "$f"
        else
            mv -f "$f" "$target"
        fi
    fi
done
