# Packaging and store submissions

This directory holds the packaging that is submitted outside the repository.
The release workflows still build the `.deb`, `.rpm`, AppImage, tarball, and
APK from the same tag, and the native packages install the shared AppStream
metadata.

## Status

| Channel | Package | Account needed | State |
| --- | --- | --- | --- |
| GitHub Releases | AppImage, `.deb`, `.rpm`, tarball, APK | — | Automated |
| Ubuntu PPA | `orbiscreen` for noble | Launchpad | Automated |
| Fedora COPR | `orbiscreen` for Fedora | Fedora account | Automated |
| AUR | `orbiscreen` | Arch GitLab | PKGBUILD and `.SRCINFO` ready; AUR RPC has no package yet |
| Flathub | `com.orbiscreen.host` | GitHub | Manifest builds clean and passes the linter |
| Snap Store | `orbiscreen` | Ubuntu One | snapcraft file targets core24; `snapcraft` not installed here |
| Nixpkgs | `orbiscreen` | GitHub | Prepared in `nix/` |
| F-Droid | `com.orbiscreen.android` | GitLab | Prepared in `fdroid/` |
| Google Play | `com.orbiscreen.android` (store flavor) | Play Console | Listing in `play/` |
| AppImageHub | AppImage | GitHub | Entry in `appimagehub/` |
| openSUSE OBS | `orbiscreen` | openSUSE | Notes in `opensuse/` |

## Flatpak / Flathub

The manifest targets `org.kde.Platform` 6.11 and builds both the daemon and the
Qt control panel against the runtime. `cargo-sources.json` vendors every crate
from `Cargo.lock`, so the build is offline. The Flatpak-aware autostart is in
v0.47.0, so the manifest needs no patch.

Requirements and caveats:

- The app ID `com.orbiscreen.host` needs the domain verification for
  `orbiscreen.com`. If that is not possible, rename the ID to
  `io.github.shadow_x78.Orbiscreen` in the manifest, desktop file, metainfo, and
  Flathub repository.
- `--device=all` is needed for `/dev/uinput`, USB accessory mode, and the EVDI
  device node. The KDE virtual-output path works without it; Flathub review may
  ask for the justification.
- The EVDI kernel module cannot be installed from a Flatpak. On GNOME and X11,
  use the host `orbiscreen` package when EVDI is required; KDE Plasma Wayland
  and the portal path work from the Flatpak.
- The udev rule is installed in `/app/share/orbiscreen/`; copy it to
  `/etc/udev/rules.d/` (or install the host package) for USB without root.
- `kscreen-doctor` is not in the KDE runtime. The daemon still streams without
  it, but enabling and positioning the virtual output needs the host
  `kscreen-doctor`, so the Flatpak documents that step or the user installs the
  host package.
- Software H.264 needs the `org.freedesktop.Platform.codecs-extra` runtime;
  VA-API and NVENC come from the KDE runtime and the host driver.

Build locally:

```sh
flatpak install --user flathub org.kde.Sdk//6.11 org.kde.Platform//6.11 \
  org.freedesktop.Sdk.Extension.rust-stable//25.08
flatpak-builder --user --install --force-clean build-dir \
  packaging/flatpak/com.orbiscreen.host.yml
flatpak run com.orbiscreen.host
```

Submit to Flathub:

1. Fork `https://github.com/flathub/flathub` and create a branch.
2. Copy `com.orbiscreen.host.yml`, `flathub.json`,
   `cargo-sources.json`, `com.orbiscreen.host.desktop`,
   `com.orbiscreen.host.metainfo.xml` to the repository root.
3. Open a pull request with the manifest at the root. The Flathub bot builds
   the app and runs `flatpak-builder-lint`; fix any report before review.
4. After merge, releases update by bumping the `tag` and `commit` in the
   manifest and regenerating `cargo-sources.json`.

Flathub requires the submission itself to be authored by a human. The files in
this directory are a technical reference, not a ready-to-submit pull request:
review and rewrite the manifest, the commit message, and the PR description
yourself instead of submitting generated text.

The `flatpak.yml` workflow builds the manifest on every change to this
directory, so a broken manifest is caught before submission.

## Snap

`../snap/snapcraft.yaml` uses classic confinement because the daemon needs the
host Wayland/X11 session, USB, uinput, and the host `kscreen-doctor`. The snap
builds from source with Rust 1.92 and the core24 Qt 6 and GStreamer packages.

```sh
cd /path/to/orbiscreen
snapcraft
sudo snap install --dangerous orbiscreen_0.47.0_amd64.snap
```

Submit with `snapcraft login` and `snapcraft upload --release=stable
orbiscreen_0.47.0_amd64.snap`. The Snap Store review handles classic
confinement; mention the display-server, uinput, and USB requirements in the
review notes.

## AUR

`../PKGBUILD` and `../.SRCINFO` are the AUR source. The PKGBUILD pins the
`v0.47.0` GitHub archive checksum, so `makepkg` verifies the download.

Submit:

1. Register the SSH key `~/.ssh/aur.pub` in the AUR account. The key currently
   gets `Permission denied (publickey)` from `aur@aur.archlinux.org`.
2. Push the two files to a new package repository:
   `git clone ssh://aur@aur.archlinux.org/orbiscreen.git`.
3. Regenerate `.SRCINFO` with `makepkg --printsrcinfo > .SRCINFO` after every
   version bump.

`makepkg -f` needs `qt6-base-devel`, `qt6-wayland-devel`, and `gcc-c++` on
Fedora; the release PPA and COPR builds supply the same headers.

## Nixpkgs

`nix/default.nix` builds the workspace, the Qt GUI, installs the web client,
desktop file, AppStream metadata, udev rule, and wraps the daemon with the
GStreamer plugin path. A flake entry is not added to the repository because
Nixpkgs is the intended consumer.

Submit:

1. Copy `nix/default.nix` to
   `pkgs/by-name/or/orbiscreen/package.nix` in a Nixpkgs checkout.
2. Replace the `src` argument with
   `src = fetchFromGitHub { owner = "shadow-x78"; repo = "orbiscreen"; tag = "v0.47.0"; hash = "..."; };`
   and keep `cargoLock.lockFile = "${src}/Cargo.lock"`, or set `cargoHash` and
   remove `cargoLock`.
3. Add a maintainer entry and open a pull request. `nix-build -A orbiscreen`
   must pass.

The package is `x86_64-linux` and `aarch64-linux` compatible.

## F-Droid

`fdroid/com.orbiscreen.android.yml` builds the `store` flavor from the
`clients/android` subdirectory for `v0.47.0`. The store flavor disables the
GitHub update check and removes `REQUEST_INSTALL_PACKAGES`, so F-Droid can
reproduce and sign it directly; the `github` APK on the release page keeps the
in-app updater.

Submit:

1. Fork `https://gitlab.com/fdroid/fdroiddata`.
2. Add `metadata/com.orbiscreen.android.yml` and the
   `metadata/com.orbiscreen.android/en-US/` tree (summary, description,
   changelog, 192 px icon, feature graphic, and phone screenshots).
3. Open a merge request. The F-Droid buildserver builds
   `assembleStoreRelease` and signs the APK with the F-Droid key.

The app has no analytics, ads, or proprietary dependencies. Only the GitHub
build contacts the project’s GitHub releases API for update checks; the store
flavor used by Play and F-Droid disables that check and removes the install
permission.

## Google Play

`play/listing/en-US/` contains the store listing text plus
`images/icon.png` (512x512), `images/featureGraphic.png` (1024x500, 24-bit
PNG with no alpha), and `images/phoneScreenshots/`
(1080x1920 captures of the discovery, manual connection, and settings screens).
Build the store flavor as an Android App Bundle:

```sh
cd clients/android
export ORBISCREEN_KEYSTORE_PATH=...
export ORBISCREEN_STORE_PASSWORD=...
export ORBISCREEN_KEY_ALIAS=...
export ORBISCREEN_KEY_PASSWORD=...
./gradlew bundleStoreRelease
```

Upload `app/build/outputs/bundle/storeRelease/app-store-release.aab` in the Play
Console, add the privacy policy URL `https://orbiscreen.com/privacy`, and
upload the feature graphic and phone screenshots. The store flavor has no
self-update UI, no `REQUEST_INSTALL_PACKAGES` permission, and no battery
optimization exemption. It targets API 36 with `versionCode` 220. The
release workflow attaches the signed AAB as the `orbiscreen-android-play`
artifact and the GitHub release carries the `github` APK.

## AppImageHub

`appimagehub/orbiscreen` is the data file format used by
`AppImage/appimage.github.io`. Submit it by forking that repository, adding the
file under `data/orbiscreen`, and opening a pull request. The AppImage asset is
already attached to every GitHub release.

## openSUSE OBS

The COPR spec in `data/orbiscreen-copr.spec` is the starting point. OBS needs a
`_service` file that fetches the GitHub tag, the vendor tarball produced by the
COPR workflow, and a project with `cargo`, `rust >= 1.92`, Qt 6, and GStreamer
development packages. See `opensuse/README.md` for the exact steps and the
openSUSE package names.

## Account restrictions

Flathub, Nixpkgs, and AppImageHub use a GitHub account. F-Droid uses GitLab.
Snap and the Ubuntu PPA use Ubuntu One/Launchpad. Google Play requires a Play
Console account with the one-time registration fee. openSUSE OBS uses an
openSUSE account. If new registrations are closed on a channel, the files here
are ready to hand to an existing maintainer or to submit from an account that
already has access.
