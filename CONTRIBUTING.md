<div align="center">

# Contributing to Orbiscreen

[![Version](https://img.shields.io/badge/version-0.53.5-2563eb?style=flat-square&logo=semver)](CHANGELOG.md)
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

Contributions to Orbiscreen are welcome. This project follows the [Contributor Code of Conduct](CODE_OF_CONDUCT.md); by participating you agree to abide by its terms.

## Day-to-Day Work

- **Branches:** `feature/`, `fix/`, `docs/`, `chore/`, branched from `main`.
- **Commits:** `orbiscreen | <type>: <summary>` for work and `orbiscreen | vX.Y.Z | <type>: <summary>` for releases. Allowed types: `feat`, `fix`, `chore`, `docs`, `build`, `refactor`, `test`. Enable the local hook with `git config core.hooksPath .githooks`; CI enforces the same rule.
- **Code style:** Rust is formatted with `cargo fmt --all` and must be clean under `cargo clippy --workspace --all-targets`. Keep the no-comments-in-code policy checked by `scripts/check-comments.sh` and `site/scripts/check-comments.mjs`.
- **Toolchain:** run `./scripts/setup-dev-env.sh` to install Rust and dependencies, or use the packaging scripts under `scripts/`.
- **Pull requests:** target `main`, keep changes focused, add or update tests, update `CHANGELOG.md` for user-facing changes, and make sure all checks pass.

## Release Process (maintainers)

Each release is **one commit** on `main` plus a signed tag: `orbiscreen | vX.Y.Z | <type>: <summary>`.

1. Bump all version locations with `scripts/set-version.sh <version> <versionCode> "<summary>"`.
2. Update the `CHANGELOG.md` release section and `data/com.orbiscreen.host.metainfo.xml` release notes.
3. Refresh the source checksum with `scripts/package-source.sh` and update `PKGBUILD` / `.SRCINFO`.
4. Keep the in-repo Flatpak manifest on the release tag; commit pins belong in the external Flatpak/Flathub submission. Keep the in-repo Nix expression on the local source tree; Nixpkgs source hashes belong in the external Nixpkgs PR.
5. Verify (see checklist), commit all release changes together, create a signed tag, and push `main` plus the tag. Do not push a follow-up metadata commit for the release.

```bash
git tag -s vX.Y.Z -m "vX.Y.Z - <one-line summary>"
git push origin main
git push origin refs/tags/vX.Y.Z
```

## Verification Checklist

```bash
cargo fmt --all -- --check
cargo clippy --workspace --all-targets
cargo test --workspace
bash scripts/check-versions.sh
bash scripts/check-comments.sh
node site/scripts/check-comments.mjs
node scripts/build-site.mjs
npm run check --prefix site
```

---

<div align="center">

Maintained by <a href="https://github.com/shadow-x78">shadow-x78</a> ·
[Code of Conduct](CODE_OF_CONDUCT.md) ·
[Back to README](README.md)

<sub>&copy; 2026 Orbiscreen (shadow-x78)</sub>

</div>
