pkgname=miku
pkgver=1.0.1
pkgrel=1
pkgdesc="Miku jumpscares your Linux desktop."
arch=("x86_64")
url="https://github.com/MoxieColonThree/miku"
depends=("sdl3_layer")
makedepends=("cmake" "meson")
source=("https://github.com/MoxieColonThree/miku/archive/refs/heads/main.zip")
sha256sums=("SKIP")

build() {
    arch-meson "miku-main" build
    ninja -C build
}

package() {
    DESTDIR="/usr/local/bin" ninja -C build install
    sudo cp miku-main/assets/miku.png /opt/miku/miku.png
    sudo cp miku-main/assets/miku.desktop /usr/share/applications/miku.desktop
}