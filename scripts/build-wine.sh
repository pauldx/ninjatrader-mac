#!/bin/bash
# Builds Wine from source with the patches in wine-patches/ and installs it into wine/.
# Intel Macs only. Takes about 20 minutes on a 10-core iMac and needs about 6 GB.
set -euo pipefail
. "$(dirname "${BASH_SOURCE[0]}")/env.sh"
WINE_REPO="${WINE_REPO:-https://github.com/wine-mirror/wine.git}"
WINE_COMMIT=4b6832c74120862389b8a273a68a00efd1fbc288
SRC="$ROOT/wine-src"; BUILD="$ROOT/build"
die() { echo "ERROR: $*" >&2; exit 1; }

[ "$(uname -m)" = x86_64 ] || die "Wine can only be built from source on an Intel Mac. Use the ready-made Wine package instead (see README.md)."
xcode-select -p >/dev/null 2>&1 || die "Apple's command line tools are missing. Run: xcode-select --install"
command -v brew >/dev/null || die "Homebrew is missing. Install it from https://brew.sh first."
missing=()
for p in mingw-w64 bison pkgconf freetype gnutls molten-vk winetricks cabextract; do
  brew list --versions "$p" >/dev/null 2>&1 || missing+=("$p")
done
[ ${#missing[@]} -eq 0 ] || die "Missing Homebrew packages. Run: brew install ${missing[*]}"
[ ! -e "$ROOT/wine" ] || die "$ROOT/wine already exists. Move it away first to rebuild."

mkdir -p "$ROOT/logs" "$BUILD"
if [ ! -f "$SRC/.patched" ]; then
  echo "Getting the Wine source ..."
  mkdir -p "$SRC"
  git -C "$SRC" init -q
  git -C "$SRC" fetch -q --depth 1 "$WINE_REPO" "$WINE_COMMIT"
  git -C "$SRC" -c advice.detachedHead=false checkout -q -f FETCH_HEAD
  for p in "$ROOT"/wine-patches/*.patch; do git -C "$SRC" apply "$p"; echo "  applied $(basename "$p")"; done
  touch "$SRC/.patched"
fi

BREW="$(brew --prefix)"
export PATH="$BREW/opt/bison/bin:$PATH" MACOSX_DEPLOYMENT_TARGET="${MACOSX_DEPLOYMENT_TARGET:-15.0}"
cd "$BUILD"
echo "Configuring ... (logs/configure.log)"
# Optional libraries are switched off so the result does not depend on what else is installed.
"$SRC/configure" --prefix="$ROOT/wine" --enable-archs=i386,x86_64 --disable-tests --without-x --without-ffmpeg \
  --without-gstreamer --without-sdl --without-usb --without-odbc --without-sane --without-gphoto --without-pcap \
  CFLAGS=-O2 CROSSCFLAGS=-O2 CPPFLAGS="-I$BREW/include" LDFLAGS="-L$BREW/lib" > "$ROOT/logs/configure.log" 2>&1 \
  || die "configure failed, see logs/configure.log"
for lib in FREETYPE GNUTLS MOLTENVK; do
  grep -q "define SONAME_LIB$lib " include/config.h || die "configure did not find $lib, see logs/configure.log"
done
echo "Building ... (logs/make.log)"
nice -n 10 make -j"${JOBS:-$(sysctl -n hw.ncpu)}" > "$ROOT/logs/make.log" 2>&1 || die "build failed, see logs/make.log"
make install > "$ROOT/logs/install.log" 2>&1 || die "install failed, see logs/install.log"
echo "Wine is built: $("$ROOT/wine/bin/wine" --version)"
