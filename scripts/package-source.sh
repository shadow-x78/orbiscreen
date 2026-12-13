#!/usr/bin/env bash
# ─────────────────────────────────────────────
# Orbiscreen - Deterministic Source Archive
# https://github.com/shadow-x78/orbiscreen
# ─────────────────────────────────────────────

set -euo pipefail
cd "${REPO_ROOT:-$PWD}"

version="${1:?usage: package-source.sh <version> [output-dir]}"
out_dir="${2:-.}"
archive="${out_dir}/orbiscreen-${version}.tar.gz"

mkdir -p "$out_dir"

LC_ALL=C git ls-files -z \
    | grep -zv -E '^(PKGBUILD|\.SRCINFO)$' \
    | LC_ALL=C sort -z \
    | tar --null --files-from=- \
        --format=gnu \
        --mode='u+rwX,go+rX' \
        --mtime='@0' \
        --owner=0 --group=0 --numeric-owner \
        --sort=name \
        --transform="s|^|orbiscreen-${version}/|" \
        -cf - \
    | gzip -n -9 > "$archive"

sha256sum "$archive"
