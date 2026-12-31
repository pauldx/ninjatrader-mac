#!/bin/bash
# Sets up NinjaTrader 8 on this Mac. Safe to run again: finished steps are skipped.
#   ./setup.sh [path to NinjaTrader.Install.msi]
set -euo pipefail
. "$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd -P)/scripts/env.sh"
WINE="$ROOT/scripts/wine"; PKG="$ROOT/release/wine-macos-x86_64.tar.xz"; LOGS="$ROOT/logs"
# The ready-made Wine package on GitHub, and the checksum it must have.
PKG_URL=https://github.com/pauldx/ninjatrader-mac/releases/download/wine-1/wine-macos-x86_64.tar.xz
PKG_SHA256=a463b574253ea77cc40635ed25b6ac6fbfd75abc755b6c83047bce839afe8060
step() { printf '\n== %s\n' "$*"; }
die() { echo "ERROR: $*" >&2; exit 1; }
ask() { local a; read -r -p "$1 [y/N] " a || a=n; case "$a" in y|Y|yes|YES) return 0;; *) return 1;; esac; }

step "Checking this Mac"
[ "$(uname -s)" = Darwin ] || die "This is for macOS."
case "$ROOT" in *[[:space:]]*) die "The folder path contains a space: $ROOT. Move the folder, for example to $HOME/ninjatrader-mac.";; esac
os="$(sw_vers -productVersion)"; [ "${os%%.*}" -ge 15 ] || die "macOS 15 or later is needed; this is $os."
if [ "$(uname -m)" = arm64 ]; then
  echo "NOTE: Apple silicon is untested. It needs Rosetta and the ready-made Wine package."
  arch -x86_64 /usr/bin/true 2>/dev/null || die "Rosetta is missing. Run: softwareupdate --install-rosetta"
fi
free=$(df -g "$ROOT" | awk 'NR==2 {print $4}'); [ "$free" -ge 12 ] || die "12 GB of free disk space is needed; $free GB is free."
mkdir -p "$LOGS" "$ROOT/cache"
echo "macOS $os, $free GB free"

step "Wine"
if [ ! -x "$ROOT/wine/bin/wine" ] && [ ! -f "$PKG" ] && [ -z "${BUILD_WINE:-}" ]; then
  echo "Downloading the ready-made Wine package (about 100 MB) ..."
  mkdir -p "$ROOT/release"
  if curl -fL --progress-bar --connect-timeout 20 -o "$PKG.part" "$PKG_URL"; then
    echo "$PKG_SHA256  $PKG.part" | shasum -a 256 -c --status || { rm -f "$PKG.part"; die "The downloaded Wine package is damaged or not the expected one. Run this again."; }
    echo "$PKG_SHA256  $(basename "$PKG")" > "$PKG.sha256"; mv "$PKG.part" "$PKG"
  else rm -f "$PKG.part"; echo "The download did not work."; fi
fi
if [ -x "$ROOT/wine/bin/wine" ]; then echo "already there"
elif [ -f "$PKG" ]; then
  [ -f "$PKG.sha256" ] || die "$PKG.sha256 is missing; copy both files."
  (cd "$ROOT/release" && shasum -a 256 -c "$(basename "$PKG").sha256") || die "The Wine package is damaged. Copy it again."
  tar -xJf "$PKG" -C "$ROOT"
else
  [ "$(uname -m)" = x86_64 ] || die "Apple silicon needs the ready-made Wine package. See README.md."
  echo "There is no ready-made package in release/, so Wine must be built from source."
  ask "Build it now (about 20 to 60 minutes, 6 GB)?" || die "Stopped. See README.md for the ready-made package."
  "$ROOT/scripts/build-wine.sh"
fi
"$WINE" --version

step "Windows folder"
if [ -f "$WINEPREFIX/system.reg" ]; then echo "already there"
else
  WINEDLLOVERRIDES="mscoree,mshtml=" "$WINE" wineboot -i > "$LOGS/wineboot.log" 2>&1 || die "wineboot failed, see logs/wineboot.log"
  "$ROOT/wine/bin/wineserver" -w
  echo "created $WINEPREFIX"
fi

step "Microsoft .NET Framework 4.8"
if [ -f "$WINEPREFIX/drive_c/windows/dotnet48.installed.workaround" ]; then echo "already installed"
else
  echo "NinjaTrader needs it. It is downloaded from Microsoft (about 170 MB) and installed without further questions."
  echo "Licence: https://dotnet.microsoft.com/en-us/dotnet_library_license.htm"
  ask "Do you accept Microsoft's licence and want to install it?" || die "Stopped. Nothing from Microsoft was installed."
  tricks="$ROOT/wine/tools/winetricks"; [ -x "$tricks" ] || tricks="$(command -v winetricks)" || die "winetricks is missing. Run: brew install winetricks"
  echo "Installing, this takes about 10 to 20 minutes ... (logs/dotnet48.log)"
  PATH="$ROOT/scripts:$ROOT/wine/tools:$PATH" WINE="$WINE" WINESERVER="$ROOT/wine/bin/wineserver" WINE_BIN="$ROOT/wine/bin/wine" \
    WINESERVER_BIN="$ROOT/wine/bin/wineserver" XDG_CACHE_HOME="$ROOT/cache" W_CACHE="$ROOT/cache" LANG=en_US.UTF-8 \
    "$tricks" -q dotnet48 > "$LOGS/dotnet48.log" 2>&1 || die ".NET installation failed, see logs/dotnet48.log"
fi
"$WINE" reg query 'HKLM\Software\Microsoft\NET Framework Setup\NDP\v4\Full' /v Release 2>/dev/null | grep -qi 0x80eb1 \
  || die ".NET 4.8 is not registered correctly, see logs/dotnet48.log"

step "Settings"
"$WINE" winecfg -v win10
# Let WPF draw windows in software; charts still use the graphics card.
"$WINE" reg add 'HKCU\Software\Microsoft\Avalon.Graphics' /v DisableHWAcceleration /t REG_DWORD /d 1 /f > /dev/null
# Draw at the full resolution of a Retina screen (sharp text). Both are needed: without the second, everything is half size.
if system_profiler SPDisplaysDataType 2>/dev/null | grep -q Retina; then
  "$WINE" reg add 'HKCU\Software\Wine\Mac Driver' /v RetinaMode /d y /f > /dev/null
  "$WINE" reg add 'HKCU\Control Panel\Desktop' /v LogPixels /t REG_DWORD /d 192 /f > /dev/null
fi
"$ROOT/wine/bin/wineserver" -w
echo "done"

step "NinjaTrader"
EXE="$WINEPREFIX/drive_c/Program Files/NinjaTrader 8/bin/NinjaTrader.exe"
if [ -f "$EXE" ]; then echo "already installed"
else
  MSI="${1:-$HOME/Downloads/NinjaTrader.Install.msi}"
  if [ ! -f "$MSI" ]; then
    echo "Download NinjaTrader.Install.msi from your account at https://ninjatrader.com, then run:"
    echo "  $ROOT/setup.sh /path/to/NinjaTrader.Install.msi"
    exit 0
  fi
  MSI="$(cd "$(dirname "$MSI")" && pwd -P)/$(basename "$MSI")"
  echo "The NinjaTrader installer opens now. Keep the suggested folder."
  "$WINE" msiexec /i "Z:$MSI" /l\*v "Z:$LOGS/msi.log" > "$LOGS/msi-wine.log" 2>&1 || true
  [ -f "$EXE" ] || die "NinjaTrader was not installed, see logs/msi.log"
fi
[ -n "$(find "$WINEPREFIX/drive_c/Program Files (x86)/Microsoft" -iname msedgewebview2.exe -print -quit 2>/dev/null)" ] \
  || echo "WARNING: Microsoft WebView2 is missing, so the login window will not work. Install it from https://developer.microsoft.com/microsoft-edge/webview2 with: $WINE <file>"

step "Ready"
echo "Start it with: open \"$ROOT/dist/NinJaTrader_UnCorked_MacOS.app\""
