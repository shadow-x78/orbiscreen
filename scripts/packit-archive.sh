#!/usr/bin/env bash
# ─────────────────────────────────────────────
# Orbiscreen - Packit SRPM Archive Generator
# https://github.com/shadow-x78/orbiscreen
# ─────────────────────────────────────────────

set -euo pipefail

VERSION="$(scripts/version.sh version)"
ARCHIVE="orbiscreen-${VERSION}.tar.gz"
VENDOR_ARCHIVE="orbiscreen-vendor-${VERSION}.tar.zst"

cargo vendor vendor >/dev/null 2>&1
tar --use-compress-program="zstd -19 -T0" -cf "${VENDOR_ARCHIVE}" vendor
rm -rf vendor

mkdir -p data
cp -f "${VENDOR_ARCHIVE}" data/

ARCHIVE_TMP="$(mktemp)"
tar -czf "${ARCHIVE_TMP}" \
    --transform "s,^\.,orbiscreen-${VERSION}/," \
    --exclude=.git \
    --exclude=target \
    --exclude=build-gui \
    --exclude=vendor \
    --exclude=.gradle \
    --exclude=clients/android/.gradle \
    --exclude=clients/android/app/build \
    --exclude='orbiscreen-*.tar.gz' \
    --exclude='orbiscreen-vendor-*.tar.zst' \
    --exclude='./data/orbiscreen-vendor-*.tar.zst' \
    --exclude='data/orbiscreen-vendor-*.tar.zst' \
    .
mv -f "${ARCHIVE_TMP}" "${ARCHIVE}"

echo "${ARCHIVE}"
