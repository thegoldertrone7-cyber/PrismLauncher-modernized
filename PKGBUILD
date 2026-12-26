# Maintainer: thegoldertrone7-cyber
pkgname=prismlauncher-modernized
pkgver=0.1.0
pkgrel=1
pkgdesc="Modernized Prism Launcher fork with a rounded Fusion stylesheet and Catppuccin themes"
arch=('x86_64' 'aarch64')
url="https://github.com/thegoldertrone7-cyber/PrismLauncher-modernized"
license=('GPL-3.0-only')
depends=(
    'qt6-base'
    'qt6-networkauth'
    'qt6-svg'
    'qt6-wayland'
    'cmark'
    'libarchive'
    'qrencode'
    'tomlplusplus'
    'zlib'
    'gamemode'
    'libxcb-cursor'
    'hicolor-icon-theme'
    'shared-mime-info'
)
makedepends=(
    'cmake'
    'extra-cmake-modules'
    'git'
    'ninja'
    'pkgconf'
    'scdoc'
)
optdepends=(
    'java-runtime: running Minecraft instances'
    'qt6-imageformats: additional icon formats'
)
provides=('prismlauncher')
conflicts=('prismlauncher')
source=("git+${url}.git#tag=v${pkgver}")
sha256sums=('SKIP')

prepare() {
    cd "${srcdir}/${pkgname}"
    # Only libnbtplusplus is needed for Linux builds; cmake/vcpkg is Windows/macOS only.
    git submodule update --init --recursive libraries/libnbtplusplus
}

build() {
    cmake -S "${srcdir}/${pkgname}" -B "${srcdir}/build" -G Ninja \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_INSTALL_PREFIX=/usr \
        -DLauncher_ENABLE_JAVA_DOWNLOADER=OFF \
        -DLauncher_USE_PCH=ON
    cmake --build "${srcdir}/build"
}

package() {
    DESTDIR="${pkgdir}" cmake --install "${srcdir}/build"
    install -Dm644 "${srcdir}/${pkgname}/LICENSE" "${pkgdir}/usr/share/licenses/${pkgname}/LICENSE"
}
