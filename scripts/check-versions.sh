#!/usr/bin/env bash
# ─────────────────────────────────────────────
# Orbiscreen - Version Consistency Check
# https://github.com/shadow-x78/orbiscreen
# ─────────────────────────────────────────────

set -euo pipefail

cd "$(dirname "$0")/.."

expected="$(scripts/version.sh version)"
expected_code="$(scripts/version.sh code)"
expected_tag="$(scripts/version.sh tag)"

if [ -z "$expected" ] || [ -z "$expected_code" ] || [ -z "$expected_tag" ]; then
    echo "check-versions: version.json is incomplete" >&2
    exit 1
fi

if [[ ! "$expected" =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
    echo "check-versions: version '$expected' is not X.Y.Z with numeric components" >&2
    exit 1
fi

if [ "$expected_tag" != "v$expected" ]; then
    echo "check-versions: tag '$expected_tag' does not match v$expected" >&2
    exit 1
fi

patch="${expected##*.}"
if (( patch > 9 )); then
    echo "check-versions: patch ${patch} is outside 0-9; the release after x.y.9 is x.(y+1).0" >&2
    exit 1
fi

workspace_version="$(grep -m1 -oE '^version = "[^"]+"' Cargo.toml | sed 's/.*"\(.*\)"/\1/')"
if [ "$workspace_version" != "$expected" ]; then
    echo "check-versions: Cargo.toml says $workspace_version, version.json says $expected" >&2
    exit 1
fi

failures=0

check() {
    local file="$1" pattern="$2" extract="$3"
    local found
    found="$(grep -m1 -oE "$pattern" "$file" 2>/dev/null | head -1 | sed -n "$extract" || true)"
    if [ -z "$found" ]; then
        printf 'check-versions: %-46s no version found\n' "$file" >&2
        failures=$((failures + 1))
    elif [ "$found" != "$expected" ]; then
        printf 'check-versions: %-46s %s (version.json says %s)\n' "$file" "$found" "$expected" >&2
        failures=$((failures + 1))
    fi
}

check "gui/CMakeLists.txt" 'project\(orbiscreen-gui VERSION [0-9.]+' 's/.*VERSION \([0-9.]*\).*/\1/p'
check "PKGBUILD" '^pkgver=[0-9.]+' 's/^pkgver=//p'
check "data/orbiscreen-copr.spec" '^%global version [0-9.]+' 's/^%global version *//p'
check "clients/android/app/build.gradle.kts" 'versionName = "[0-9.]+"' 's/.*"\([0-9.]*\)".*/\1/p'
check "packaging/nix/default.nix" 'version = "[0-9.]+"' 's/.*"\([0-9.]*\)".*/\1/p'
check "data/com.orbiscreen.host.metainfo.xml" '<release version="[0-9.]+"' 's/.*"\([0-9.]*\)".*/\1/p'
check "packaging/flatpak/com.orbiscreen.host.metainfo.xml" '<release version="[0-9.]+"' 's/.*"\([0-9.]*\)".*/\1/p'

android_code="$(grep -m1 -oE 'versionCode = [0-9]+' clients/android/app/build.gradle.kts | grep -oE '[0-9]+')"
if [ "$android_code" != "$expected_code" ]; then
    printf 'check-versions: %-46s %s (version.json says %s)\n' "build.gradle.kts" "$android_code" "$expected_code" >&2
    failures=$((failures + 1))
fi

if ! python3 - "$expected" <<'PY'
import sys
import tomllib

expected = sys.argv[1]
data = tomllib.load(open("Cargo.lock", "rb"))
packages = [p for p in data.get("package", []) if p.get("name", "").startswith("orbiscreen")]
if not packages:
    raise SystemExit(1)
raise SystemExit(0 if all(p.get("version") == expected for p in packages) else 1)
PY
then
    printf 'check-versions: %-46s does not contain orbiscreen packages at %s\n' "Cargo.lock" "$expected" >&2
    failures=$((failures + 1))
fi

for doc in README.md README_AR.md SECURITY.md CODE_OF_CONDUCT.md docs/*.md; do
    if grep -q 'img.shields.io/badge/version-' "$doc" &&
        ! grep -q "img.shields.io/badge/version-$expected-" "$doc"; then
        printf 'check-versions: %-46s badge is not %s\n' "$doc" "$expected" >&2
        failures=$((failures + 1))
    fi
done

for doc in docs/PACKAGING.md docs/PACKAGING_AR.md; do
    if grep -q 'versionCode' "$doc" && ! grep -q "$expected_code" "$doc"; then
        printf 'check-versions: %-46s quotes a versionCode other than %s\n' \
            "$doc" "$expected_code" >&2
        failures=$((failures + 1))
    fi
done

if [ "$failures" -ne 0 ]; then
    echo "check-versions: $failures mismatch(es) against version.json $expected" >&2
    exit 1
fi

echo "check-versions: all version locations agree on $expected (Android versionCode $expected_code)"
