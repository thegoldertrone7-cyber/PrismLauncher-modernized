#!/usr/bin/env bash
# Install PrismLauncher-modernized on Arch Linux / CachyOS using makepkg.
set -euo pipefail

REPO="https://github.com/thegoldertrone7-cyber/PrismLauncher-modernized.git"
WORKDIR="${HOME}/.cache/prismlauncher-modernized"
SKIP_DEPS=0

usage() {
    cat <<'EOF'
Usage: install-arch.sh [options] [-- makepkg-args...]

Builds and installs prismlauncher-modernized from the GitHub repository via makepkg.
Run as a normal user (makepkg refuses to run as root); sudo is used only for pacman.

Options:
  --no-deps       Skip automatic dependency resolution (pass -i instead of -si to makepkg)
  --dir PATH      Directory to clone the PKGBUILD into (default: ~/.cache/prismlauncher-modernized)
  -h, --help      Show this help

Extra arguments after -- are forwarded to makepkg, e.g.:
  install-arch.sh -- --noconfirm
EOF
}

while (($#)); do
    case "$1" in
        --no-deps) SKIP_DEPS=1; shift ;;
        --dir)
            if (($# < 2)); then echo "Error: --dir needs a path" >&2; exit 1; fi
            WORKDIR="$2"; shift 2 ;;
        -h|--help) usage; exit 0 ;;
        --) shift; break ;;
        *) echo "Unknown option: $1" >&2; usage >&2; exit 1 ;;
    esac
done

MAKEPKG_ARGS=("$@")

if [[ "$(uname -s)" != Linux ]]; then
    echo "Error: this installer is for Arch Linux / CachyOS only." >&2
    exit 1
fi
if (( EUID == 0 )); then
    echo "Error: run this script as a normal user; makepkg cannot run as root." >&2
    exit 1
fi
if ! command -v pacman >/dev/null || ! command -v makepkg >/dev/null; then
    echo "Error: pacman and makepkg are required (Arch Linux / CachyOS)." >&2
    exit 1
fi

# Prefer a PKGBUILD from the current checkout when run from inside the repo.
if [[ -f ./packaging/arch/PKGBUILD ]]; then
    PKGBUILD_DIR="$(pwd)/packaging/arch"
else
    mkdir -p "$WORKDIR"
    if [[ -d "${WORKDIR}/.git" ]]; then
        git -C "$WORKDIR" pull --ff-only
    else
        git clone --depth 1 "$REPO" "$WORKDIR"
    fi
    PKGBUILD_DIR="${WORKDIR}/packaging/arch"
fi

if (( ! SKIP_DEPS )); then
    if ! pacman -Q base-devel >/dev/null 2>&1; then
        sudo pacman -S --needed base-devel
    fi
    (cd "$PKGBUILD_DIR" && makepkg -si "${MAKEPKG_ARGS[@]}")
else
    (cd "$PKGBUILD_DIR" && makepkg -i "${MAKEPKG_ARGS[@]}")
fi
