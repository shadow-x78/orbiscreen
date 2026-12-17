#!/bin/sh
set -u

root="${1:-}"
if [ -n "$root" ]; then
    src="$root/usr/bin/orbiscreen-gui"
    sysbin="$root/usr/bin/orbiscreen"
    homebase="$root/home"
    root_home="$root/root"
else
    src="/usr/bin/orbiscreen-gui"
    sysbin="/usr/bin/orbiscreen"
    homebase="/home"
    root_home="/root"
fi
[ -e "$src" ] || exit 0
src_real="$(readlink -f "$src" 2>/dev/null || printf '%s' "$src")"

update_db() {
    if command -v update-desktop-database >/dev/null 2>&1 && [ -d "$1" ]; then
        update-desktop-database "$1" >/dev/null 2>&1 || :
    fi
}

for home in "$homebase"/* "$root_home"; do
    [ -d "$home" ] || continue
    appdir="$home/.local/share/applications"
    if [ -d "$appdir" ]; then
        for name in orbiscreen.gui.desktop orbiscreen.desktop com.orbiscreen.host.desktop; do
            f="$appdir/$name"
            [ -f "$f" ] || continue
            case "$name" in
                com.orbiscreen.host.desktop)
                    rm -f "$f"
                    ;;
                *)
                    if grep -qE 'Exec=.*(orbiscreen-gui|orbiscreen start)' "$f" 2>/dev/null; then
                        rm -f "$f"
                    fi
                    ;;
            esac
        done
        update_db "$appdir"
    fi
    localbin="$home/.local/bin"
    for binary in orbiscreen-gui orbiscreen; do
        legacy="$localbin/$binary"
        [ -e "$legacy" ] || [ -L "$legacy" ] || continue
        if [ "$binary" = "orbiscreen-gui" ]; then
            package_bin="$src"
            package_real="$src_real"
        else
            package_bin="$sysbin"
            package_real="$(readlink -f "$package_bin" 2>/dev/null || printf '%s' "$package_bin")"
        fi
        legacy_real="$(readlink -f "$legacy" 2>/dev/null || printf '%s' "$legacy")"
        if [ "$legacy_real" != "$package_real" ]; then
            mv -f "$legacy" "$legacy.legacy-bak" 2>/dev/null || rm -f "$legacy" 2>/dev/null || :
        fi
    done
done
exit 0
