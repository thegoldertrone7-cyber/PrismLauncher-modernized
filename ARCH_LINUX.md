# Arch Linux / CachyOS installation

The [`PKGBUILD`](PKGBUILD) and [`install-arch.sh`](install-arch.sh) live at the repository root. The package provides and conflicts with the stock `prismlauncher` package, so it cleanly replaces the system Prism Launcher (same `prismlauncher` binary and desktop entry).

## Option 0: Download the AppImage (no build required)

Grab `PrismLauncher-modernized-Linux-x86_64.AppImage` (or `aarch64`) from the [Releases](https://github.com/thegoldertrone7-cyber/PrismLauncher-modernized/releases) page:

```bash
chmod +x PrismLauncher-modernized-Linux-x86_64.AppImage
./PrismLauncher-modernized-Linux-x86_64.AppImage
```

On CachyOS/Hyprland, if FUSE2 isn't installed, install `fuse2` or run with `./PrismLauncher-modernized-Linux-x86_64.AppImage --appimage-extract-and-run`. For native Wayland, set `QT_QPA_PLATFORM=wayland`.

## Quick install (Arch Linux or CachyOS)

One command, as your normal user (not root):

```bash
curl -fsSL https://raw.githubusercontent.com/thegoldertrone7-cyber/PrismLauncher-modernized/main/install-arch.sh | bash
```

Or download and inspect it first:

```bash
curl -fsSLO https://raw.githubusercontent.com/thegoldertrone7-cyber/PrismLauncher-modernized/main/install-arch.sh
chmod +x install-arch.sh
./install-arch.sh --help
./install-arch.sh
```

The script installs `base-devel` if needed, clones the repository to `~/.cache/prismlauncher-modernized`, and runs `makepkg -si` in the directory containing `PKGBUILD` (which resolves all dependencies via pacman). Pass `-- --noconfirm` to skip confirmation prompts.

## Build from a local checkout

```bash
git clone --recurse-submodules https://github.com/thegoldertrone7-cyber/PrismLauncher-modernized.git
cd PrismLauncher-modernized
makepkg -si
```

`makepkg` fetches the tagged source and initializes the `libnbtplusplus` submodule in `prepare()` (the `vcpkg` submodule is only used for Windows/macOS builds, so it is skipped). You can also hand the PKGBUILD to an AUR helper such as `yay -U PKGBUILD` or `paru -U PKGBUILD`.

After installation, start it with `prismlauncher` or from your application menu ("Prism Launcher").

## CachyOS and Hyprland notes

- **CachyOS:** fully Arch-compatible — use `pacman`/`makepkg` as usual. If CachyOS's own repositories provide `prismlauncher`, pacman will offer to replace it because this package declares `provides=('prismlauncher')` and `conflicts=('prismlauncher')`. Your existing `~/.local/share/PrismLauncher` instances and settings are kept.
- **Hyprland / Wayland:** `qt6-wayland` and `qt6-svg` are included as dependencies so Qt6 renders natively on Wayland with SVG icons. Qt6 normally detects Wayland automatically; you can force it with `QT_QPA_PLATFORM=wayland prismlauncher`, or force XWayland with `QT_QPA_PLATFORM=xcb prismlauncher` (`libxcb-cursor` is included for X11/XWayland).
- **GameMode:** `gamemode` is a dependency, so Feral GameMode support is enabled at configure time.
- **Qt version:** CMake requires Qt 6.8 or newer; current Arch/CachyOS `qt6-base` satisfies this.

### Troubleshooting

| Error | Fix |
| --- | --- |
| `Could not find a package configuration file provided by "Qt6"` | `sudo pacman -S qt6-base qt6-networkauth` |
| `Could not find ECMQtDeclareLoggingCategory` | `sudo pacman -S extra-cmake-modules` |
| `CMake Error ... libraries/libnbtplusplus` | Ensure submodules are present: `git submodule update --init --recursive` |
| `Could not load the Qt platform plugin "wayland"` | `sudo pacman -S qt6-wayland` (or use `QT_QPA_PLATFORM=xcb`) |
| `makepkg` refuses to run as root | Run as a regular user; the script uses `sudo` only for `pacman` |

## Package details

- Source: `git+https://github.com/thegoldertrone7-cyber/PrismLauncher-modernized.git#tag=v0.1.0`
- Build: CMake + Ninja, Release, PCH enabled, Java downloader disabled (as recommended for Linux distro packages)
- Installed files: `/usr/bin/prismlauncher`, desktop entry, AppStream metadata, MIME info, icon, man page, and `share/prismlauncher` resources
- License: GPL-3.0-only (`LICENSE`)
