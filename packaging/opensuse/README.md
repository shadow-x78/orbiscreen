# openSUSE OBS

The Fedora spec in `data/orbiscreen-copr.spec` is the base. OBS needs the Rust
1.92 toolchain from `devel:languages:rust`, the vendored crate tarball that the
COPR workflow produces, and the Qt 6/GStreamer development packages.

1. Create an OBS project, for example `home:shadow-x78:orbiscreen`.
2. Add a `_service` file that downloads
   `https://github.com/shadow-x78/orbiscreen/archive/v0.49.0.tar.gz` (or use
   `obs_scm`) and the `orbiscreen-vendor-0.49.0.tar.zst` produced by the COPR
   workflow.
3. Copy the spec and change the openSUSE package names:
   - `gcc-c++` -> `gcc-c++`
   - `qt6-qtbase-devel` -> `qt6-base-devel`
   - `qt6-qtwayland-devel` -> `qt6-wayland-devel`
   - `pipewire-gstreamer` -> `gstreamer-plugins-pipewire`
   - `%{_userunitdir}` is available from `systemd-rpm-macros`.
4. Build for `openSUSE_Tumbleweed` first. Leap needs a newer Rust than the
   distribution ships, so use the `devel:languages:rust` repository.
5. Submit with `osc submitreq` after the build succeeds.

The runtime packages are `gstreamer`, `gstreamer-plugins-base`,
`gstreamer-plugins-good`, `gstreamer-plugins-bad`, `gstreamer-plugins-ugly`,
`gstreamer-plugins-libav`, `libxkbcommon0`, `qt6-base`, and `qt6-wayland`.
EVDI is optional and comes from the kernel module package on the host; the KDE
Plasma Wayland path does not need it.
