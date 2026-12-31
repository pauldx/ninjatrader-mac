#!/bin/bash
# Packs wine/ and every library it needs into release/wine-macos-x86_64.tar.xz.
# With that file in release/, setup.sh works on another Mac without Homebrew and without building.
# Contains no NinjaTrader, no Microsoft files and no personal data.
set -euo pipefail
. "$(dirname "${BASH_SOURCE[0]}")/env.sh"
. "$ROOT/scripts/package-parts.sh"
die() { echo "ERROR: $*" >&2; exit 1; }
[ -x "$ROOT/wine/bin/wine" ] || die "Build Wine first: scripts/build-wine.sh"
SRC="${WINE_GIT:-$ROOT/wine-src}"; COMMIT="$(sed -n 's/^WINE_COMMIT=//p' "$ROOT/scripts/build-wine.sh")"
git -C "$SRC" cat-file -e "$COMMIT^{commit}" 2>/dev/null || die "Wine commit $COMMIT is not in $SRC. Set WINE_GIT to a Wine clone that has it."
BREW="$(brew --prefix)"; NAME=wine-macos-x86_64
OUT="$ROOT/release"; mkdir -p "$OUT"
STAGE="$(mktemp -d "$OUT/stage.XXXXXX")"; W="$STAGE/wine"; EXT="$W/lib/external"
mkdir -p "$W/bin" "$EXT" "$W/tools" "$W/licenses"

for b in wine wineserver wineboot winecfg msiexec regedit regsvr32 winepath; do cp -P "$ROOT/wine/bin/$b" "$W/bin/"; done
# Import libraries are only needed for compiling.
(cd "$ROOT/wine" && tar -cf - --exclude '*.a' --exclude 'lib/external' --exclude '*.def' lib share) | tar -xf - -C "$W"

# Copy each library with everything it depends on, and make them refer to each other instead of Homebrew.
add_lib() {
  local src="$1" name dep; name="$(basename "$src")"
  [ -e "$EXT/$name" ] && return
  cp -L "$src" "$EXT/$name"; chmod u+w "$EXT/$name"
  install_name_tool -id "@loader_path/$name" "$EXT/$name" 2>/dev/null
  for dep in $(otool -L "$src" | awk -v b="$BREW" 'NR>1 && index($1,b)==1 {print $1}'); do
    [ "$(basename "$dep")" = "$name" ] && continue
    add_lib "$dep"
    install_name_tool -change "$dep" "@loader_path/$(basename "$dep")" "$EXT/$name" 2>/dev/null
  done
  codesign -f -s - "$EXT/$name" 2>/dev/null
}
for l in libfreetype.6 libgnutls.30 libMoltenVK; do add_lib "$BREW/lib/$l.dylib"; done
left="$(find "$W" -type f \( -name '*.so' -o -name '*.dylib' -o -path '*/bin/*' \) -exec otool -L {} + 2>/dev/null | grep -E "^[[:space:]]+($BREW|/opt/)" || true)"
[ -z "$left" ] || die "still refers to Homebrew:
$left"

cp -L "$(command -v winetricks)" "$W/tools/winetricks"
cp -L "$(command -v cabextract)" "$W/tools/cabextract"
chmod 755 "$W/tools/"*

# Every bundled library must be in PARTS, so that its licence and source code are included.
for l in "$EXT"/*.dylib; do
  ok=; for f in $PARTS; do [ ! -e "$(brew --prefix "$f")/lib/$(basename "$l")" ] || ok=1; done
  [ -n "$ok" ] || die "$(basename "$l") belongs to no library in scripts/package-parts.sh"
done
for f in $PARTS; do
  d="$(brew --prefix "$f")"; mkdir -p "$W/licenses/$f"
  find -L "$d" -maxdepth 1 -type f \( -iname 'COPYING*' -o -iname 'LICENSE*' \) -exec cp {} "$W/licenses/$f/" \;
  echo "$f $(basename "$(cd "$d" && pwd -P)")" > "$W/licenses/$f/VERSION"
done
mkdir -p "$W/licenses/wine"
for f in LICENSE COPYING.LIB; do git -C "$SRC" show "$COMMIT:$f" > "$W/licenses/wine/$f"; done
cp "$ROOT"/wine-patches/*.patch "$W/licenses/wine/"
grep '^WINE_COMMIT=' "$ROOT/scripts/build-wine.sh" > "$W/licenses/wine/SOURCE"
echo "https://github.com/wine-mirror/wine at this commit, plus the patches in this folder. The source code of all parts is in wine-macos-x86_64-sources.tar, offered next to this package." >> "$W/licenses/wine/SOURCE"

mv "$OUT/$NAME.tar.xz" "$OUT/$NAME.previous.tar.xz" 2>/dev/null || true
tar -C "$STAGE" --uid 0 --gid 0 --uname root --gname wheel -cf - wine | xz -T0 -6 > "$OUT/$NAME.tar.xz"
(cd "$OUT" && shasum -a 256 "$NAME.tar.xz" > "$NAME.tar.xz.sha256")
ls -lh "$OUT/$NAME.tar.xz"
echo "The unpacked copy is in $STAGE and can be deleted."
"$ROOT/scripts/collect-sources.sh"
