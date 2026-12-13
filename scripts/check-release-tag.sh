#!/usr/bin/env bash
# ─────────────────────────────────────────────
# Orbiscreen - Release Tag Check
# https://github.com/shadow-x78/orbiscreen
# ─────────────────────────────────────────────

set -euo pipefail
cd "$(dirname "$0")/.."

tag="${1:?usage: check-release-tag.sh TAG}"
if [ -f version.json ] && [ -x scripts/version.sh ]; then
    actual="$(scripts/version.sh tag)"
else
    version="$(grep -m1 -oE '^version = "[^"]+"' Cargo.toml | sed 's/.*"\(.*\)"/\1/')"
    actual="v$version"
fi

if [ "$actual" != "$tag" ]; then
    echo "check-release-tag: checked-out version $actual does not match $tag" >&2
    exit 1
fi
