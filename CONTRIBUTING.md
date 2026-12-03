<div align="center">

# Contributing to Orbiscreen

[![Version](https://img.shields.io/badge/version-0.48.1-2563eb?style=flat-square&logo=semver)](CHANGELOG.md)
[![License](https://img.shields.io/badge/license-GPL--3.0-dc2626?style=flat-square)](LICENSE)
![Rust](https://img.shields.io/badge/rust-1.92%2B-16a34a?style=flat-square&logo=rust)
![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20Android-9333ea?style=flat-square&logo=linux)

</div>

---

## Table of Contents

- [Contributing to Orbiscreen](#contributing-to-orbiscreen)
- [Day-to-Day Work](#day-to-day-work)
- [Release Process (maintainers)](#release-process-maintainers)
- [Verification Checklist](#verification-checklist)

---

Contributions to Orbiscreen are welcome. Please note that this project is released with a [Contributor Code of Conduct](CODE_OF_CONDUCT.md). By participating in this project you agree to abide by its terms.

## Day-to-Day Work

- **Branches:** `feature/`, `fix/`, `docs/`, `chore/` prefixes (e.g. `feature/wayland-clipboard`), branched from `main`.
- **Commits:** `orbiscreen | <type>: <description>` for work, `orbiscreen | vX.Y.Z | <type>: <description>` for release commits. Types: `feat`, `fix`, `docs`, `style`, `refactor`, `test`, `chore`.
- **Style:** All Rust code formatted with `cargo fmt --all` and clean under `cargo clippy --workspace --all-targets --locked -- -D warnings` (GTK excluded on hosts without the gtk4 system libraries). Kotlin code follows the existing Compose idioms. Every file header follows the Orbiscreen style:

```rust
// Orbiscreen - <module name> (GPL-3.0-or-later)
// https://github.com/shadow-x78/orbiscreen
```

- **Comments:** the policy guard rejects comments in Rust, Kotlin, JavaScript/TypeScript, HTML, C++, the site sources, and the worker. Shell scripts and configuration files keep their comments for packaging context; the file-top credit banner and tool directives (eslint, `@ts-`, shellcheck, ...) are the only tolerated code comments.
- **Toolchain:** to install Rust and all build dependencies on Fedora-, Debian-, or Arch-based distros: `./scripts/setup-dev-env.sh`
- **Pull requests:** from a fork, targeting `main`, with tests green, a `CHANGELOG.md` entry, and the PR template checklist filled in.

## Release Process (maintainers)

A release is ONE commit containing the pending work plus the version bump:

1. Bump the version in **all version homes** so nothing can disagree with the tag:
   - `Cargo.toml` (`[workspace.package]`) followed by `cargo update -w` so `Cargo.lock` matches (the release workflow builds `--locked`)
   - `clients/android/app/build.gradle.kts`: `versionName` and `versionCode` (+1 every release; both are checked by the Play/F-Droid tooling)
   - the version badges in `README.md`, `README_AR.md` (`version-X.Y.Z`), and the badge lines in every doc: `docs/ARCHITECTURE.md`(+AR), `docs/DBUS_SPEC.md`(+AR), `docs/DE_SUPPORT.md`(+AR), `docs/PACKAGING.md`(+AR), `docs/TROUBLESHOOTING.md`(+AR), and `SECURITY.md`
   - the release-matrix line in `docs/PACKAGING.md`/`docs/PACKAGING_AR.md` and the scope heading in `SECURITY.md`
2. Rotate the pending `CHANGELOG.md` entry into a `## [vX.Y.Z] - <date>` block dated today (the release notes are extracted from this heading by the workflow).
3. Pick the bump by CHANGELOG convention: `Added` work = minor (`0.14.0`); `Fixed`/`Changed`/`Cleanup` only = patch (`0.13.3`).
4. Keep patch versions within 0-9: `0.46.9` is followed by `0.48.1`, never `0.46.10`. `scripts/set-version.sh` and `scripts/check-versions.sh` reject a patch outside that range.
5. Verify locally, commit everything as one release commit, and tag it (see [Verification Checklist](#verification-checklist)):

```bash
git add -A
git commit -m "orbiscreen | vX.Y.Z | <type>: one-line summary of the release"
git tag -a vX.Y.Z -m "vX.Y.Z - <one-line summary>"
```

Then push the result:

```bash
git push origin main vX.Y.Z
```

The tag push triggers the [release workflow](.github/workflows/release.yml), which gates on fmt/clippy/tests/cargo-deny, then builds, signs, and attaches the tarball, `.deb`, `.rpm`, AppImage, and Android APK (each with a SHA256 checksum) to the GitHub release.

## Verification Checklist

```bash
cargo fmt --all --check
cargo clippy --workspace --all-targets --locked -- -D warnings
cargo test --workspace --locked
cargo deny check
```

---

<div align="center">

Built by <a href="https://github.com/shadow-x78">shadow-x78</a> ·
[Code of Conduct](CODE_OF_CONDUCT.md) ·
[Back to README](README.md)

<sub>&copy; 2026 Orbiscreen (shadow-x78)</sub>

</div>
